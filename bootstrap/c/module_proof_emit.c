#include "tauraro_types.h"

long long _ST_NONE();
long long _ST_OWN();
long long _ST_BOR();
long long _ST_PAR();
long long _ST_MAY();
long long _ST_RES();
long long _MODE_BOR();
long long _MODE_CPY();
long long _MODE_MOV();
bool _is_scalar_ty_name(TrStr nm);
bool _is_unsupported_ty_name(TrStr nm);
long long _find_str(List_TrStr* xs, TrStr target);
bool _has_str(List_TrStr* xs, TrStr target);
bool _has_int(List_i64* xs, long long target);
TrStr _sanitize_comment(TrStr s);
bool _expr_uses(HirExpr* e, TrStr name);
bool _block_uses(HirBlock* b, TrStr name);
bool _stmt_uses(HirStmt* sp, TrStr name);
bool _stmts_use(List_ptr* stmts, long long start, TrStr name);
TrStr _expr_cls_name(HirExpr* e);
bool _expr_is_direct_ident(HirExpr* e, TrStr name);
bool _expr_needs_own(HirExpr* e, TrStr pname, List_TrStr* cls_names, List_TrStr* cls_own_fld, List_TrStr* fn_names, List_i64* fn_param_cnt, List_i64* needs_own);
bool _stmt_needs_own(HirStmt* sp, TrStr pname, List_TrStr* cls_names, List_TrStr* cls_own_fld, List_TrStr* fn_names, List_i64* fn_param_cnt, List_i64* needs_own);
bool _block_needs_own(HirBlock* b, TrStr pname, List_TrStr* cls_names, List_TrStr* cls_own_fld, List_TrStr* fn_names, List_i64* fn_param_cnt, List_i64* needs_own);
bool _scan_call_reuse_expr(HirExpr* e, List_ptr* rest_stmts, long long rest_idx, bool in_loop, List_TrStr* param_names, List_TrStr* fn_names, List_i64* fn_param_cnt, List_i64* force_cpy);
void _scan_call_reuse_stmts(List_ptr* stmts, bool in_loop, List_TrStr* param_names, List_TrStr* fn_names, List_i64* fn_param_cnt, List_i64* force_cpy);
TrStr _format_lean_stmt_list(List_TrStr* stmts, TrStr indent);
TrStr _mode_str(long long m);
long long _mir_place_id(List_TrStr* names, TrStr nm);
TrStr _format_nat_list(List_i64* xs);
bool _mir_bag_eq(List_i64* a, List_i64* b);
bool _mir_rm_one(List_i64* xs, long long target);
List_i64* _mir_clone_ints(List_i64* xs);
bool _mir_apply_uses(List_i64* owned_ids, List_i64* cons, List_i64* borr, List_i64* live, List_i64* dup, List_TrStr* err_out, TrStr ctx);
MirEmitStats* _emit_mir_program_lean(PerceusProgram* pprog, MirSummary* msum);

__attribute__((hot)) ProofEmitResult* ProofEmitResult_fail(TrStr msg) {
#line 63 "src/proof_emit.tr"
    ProofEmitResult* r = ((ProofEmitResult*)_tr_obj_alloc(sizeof(ProofEmitResult)));
#line 64 "src/proof_emit.tr"
    r->ok = false;
#line 65 "src/proof_emit.tr"
    TrStr _sfo_t19806 = r->lean;
    r->lean = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t19806);
#line 66 "src/proof_emit.tr"
    TrStr _sfo_t19807 = r->error;
    r->error = _tr_str_retain(msg);
    _tr_str_release(_sfo_t19807);
#line 67 "src/proof_emit.tr"
    r->n_fns = 0LL;
#line 68 "src/proof_emit.tr"
    r->n_stmts = 0LL;
#line 69 "src/proof_emit.tr"
    r->frame_size = 0LL;
#line 70 "src/proof_emit.tr"
    r->n_mir_blocks = 0LL;
#line 71 "src/proof_emit.tr"
    r->n_mir_ops = 0LL;
#line 72 "src/proof_emit.tr"
    r->n_mir_edge_drops = 0LL;
#line 73 "src/proof_emit.tr"
    return r;
}

__attribute__((malloc,returns_nonnull,hot)) LowerCtx* LowerCtx_init(TrStr fn_name, bool is_fn, bool is_throws, List_TrStr* fn_names, List_i64* fn_param_cnt, List_i64* fn_modes, List_TrStr* cls_names, List_TrStr* cls_own_fld, List_bool* cls_has_own) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 444 "src/proof_emit.tr"
    LowerCtx* c = ((LowerCtx*)_tr_obj_alloc(sizeof(LowerCtx)));
#line 445 "src/proof_emit.tr"
    TrStr _sfo_t19808 = c->fn_name;
    c->fn_name = _tr_str_retain(fn_name);
    _tr_str_release(_sfo_t19808);
#line 446 "src/proof_emit.tr"
    c->is_fn = is_fn;
#line 447 "src/proof_emit.tr"
    c->is_throws = is_throws;
#line 448 "src/proof_emit.tr"
    { void* _cfn_t19810 = (void*)((void*)List_TrStr_new()); void* _cfo_t19810 = (void*)(c->proven_borrows); c->proven_borrows = (List_TrStr*)_cfn_t19810; _tr_ar_coll(_cfo_t19810, ({ static const _TrDropDesc _tdd_t19809 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t19809; })); }
#line 449 "src/proof_emit.tr"
    { void* _cfn_t19812 = (void*)((void*)List_TrStr_new()); void* _cfo_t19812 = (void*)(c->var_names); c->var_names = (List_TrStr*)_cfn_t19812; _tr_ar_coll(_cfo_t19812, ({ static const _TrDropDesc _tdd_t19811 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t19811; })); }
#line 450 "src/proof_emit.tr"
    { void* _cfn_t19814 = (void*)((void*)List_i64_new()); void* _cfo_t19814 = (void*)(c->var_slots); c->var_slots = (List_i64*)_cfn_t19814; _tr_ar_coll(_cfo_t19814, ({ static const _TrDropDesc _tdd_t19813 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19813; })); }
#line 451 "src/proof_emit.tr"
    { void* _cfn_t19816 = (void*)((void*)List_TrStr_new()); void* _cfo_t19816 = (void*)(c->var_cls); c->var_cls = (List_TrStr*)_cfn_t19816; _tr_ar_coll(_cfo_t19816, ({ static const _TrDropDesc _tdd_t19815 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t19815; })); }
#line 452 "src/proof_emit.tr"
    { void* _cfn_t19818 = (void*)((void*)List_i64_new()); void* _cfo_t19818 = (void*)(c->slot_state); c->slot_state = (List_i64*)_cfn_t19818; _tr_ar_coll(_cfo_t19818, ({ static const _TrDropDesc _tdd_t19817 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19817; })); }
#line 453 "src/proof_emit.tr"
    { void* _cfn_t19820 = (void*)((void*)List_i64_new()); void* _cfo_t19820 = (void*)(c->slot_lender); c->slot_lender = (List_i64*)_cfn_t19820; _tr_ar_coll(_cfo_t19820, ({ static const _TrDropDesc _tdd_t19819 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19819; })); }
#line 454 "src/proof_emit.tr"
    { void* _cfn_t19822 = (void*)((void*)List_bool_new()); void* _cfo_t19822 = (void*)(c->slot_is_tmp); c->slot_is_tmp = (List_bool*)_cfn_t19822; _tr_ar_coll(_cfo_t19822, ({ static const _TrDropDesc _tdd_t19821 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19821; })); }
#line 455 "src/proof_emit.tr"
    { void* _cfn_t19824 = (void*)((void*)List_TrStr_new()); void* _cfo_t19824 = (void*)(c->slot_owner_name); c->slot_owner_name = (List_TrStr*)_cfn_t19824; _tr_ar_coll(_cfo_t19824, ({ static const _TrDropDesc _tdd_t19823 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t19823; })); }
#line 456 "src/proof_emit.tr"
    c->next_slot = 0LL;
#line 457 "src/proof_emit.tr"
    c->max_slot = 0LL;
#line 458 "src/proof_emit.tr"
    { void* _cfn_t19826 = (void*)((void*)List_i64_new()); void* _cfo_t19826 = (void*)(c->scope_vars); c->scope_vars = (List_i64*)_cfn_t19826; _tr_ar_coll(_cfo_t19826, ({ static const _TrDropDesc _tdd_t19825 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19825; })); }
#line 459 "src/proof_emit.tr"
    { void* _cfn_t19828 = (void*)((void*)List_i64_new()); void* _cfo_t19828 = (void*)(c->loop_base_stack); c->loop_base_stack = (List_i64*)_cfn_t19828; _tr_ar_coll(_cfo_t19828, ({ static const _TrDropDesc _tdd_t19827 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19827; })); }
#line 460 "src/proof_emit.tr"
    { void* _cfn_t19830 = (void*)((void*)List_i64_new()); void* _cfo_t19830 = (void*)(c->loop_cond_slot_stack); c->loop_cond_slot_stack = (List_i64*)_cfn_t19830; _tr_ar_coll(_cfo_t19830, ({ static const _TrDropDesc _tdd_t19829 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19829; })); }
#line 461 "src/proof_emit.tr"
    { void* _cfn_t19832 = (void*)((void*)List_bool_new()); void* _cfo_t19832 = (void*)(c->loop_cond_is_tmp_stack); c->loop_cond_is_tmp_stack = (List_bool*)_cfn_t19832; _tr_ar_coll(_cfo_t19832, ({ static const _TrDropDesc _tdd_t19831 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19831; })); }
#line 462 "src/proof_emit.tr"
    { void* _cfn_t19834 = (void*)((void*)List_i64_new()); void* _cfo_t19834 = (void*)(c->loop_entry_sts); c->loop_entry_sts = (List_i64*)_cfn_t19834; _tr_ar_coll(_cfo_t19834, ({ static const _TrDropDesc _tdd_t19833 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19833; })); }
#line 463 "src/proof_emit.tr"
    c->loop_depth = 0LL;
#line 464 "src/proof_emit.tr"
    c->exited = false;
#line 465 "src/proof_emit.tr"
    c->has_store = false;
#line 466 "src/proof_emit.tr"
    c->n_stmts = 0LL;
#line 467 "src/proof_emit.tr"
    TrStr _sfo_t19835 = c->err;
    c->err = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t19835);
#line 468 "src/proof_emit.tr"
    { void* _cfn_t19837 = (void*)(((List_TrStr*)_tr_coll_retain(fn_names))); void* _cfo_t19837 = (void*)(c->fn_names); c->fn_names = (List_TrStr*)_cfn_t19837; _tr_ar_coll(_cfo_t19837, ({ static const _TrDropDesc _tdd_t19836 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t19836; })); }
#line 469 "src/proof_emit.tr"
    { void* _cfn_t19839 = (void*)(((List_i64*)_tr_coll_retain(fn_param_cnt))); void* _cfo_t19839 = (void*)(c->fn_param_cnt); c->fn_param_cnt = (List_i64*)_cfn_t19839; _tr_ar_coll(_cfo_t19839, ({ static const _TrDropDesc _tdd_t19838 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19838; })); }
#line 470 "src/proof_emit.tr"
    { void* _cfn_t19841 = (void*)(((List_i64*)_tr_coll_retain(fn_modes))); void* _cfo_t19841 = (void*)(c->fn_modes); c->fn_modes = (List_i64*)_cfn_t19841; _tr_ar_coll(_cfo_t19841, ({ static const _TrDropDesc _tdd_t19840 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19840; })); }
#line 471 "src/proof_emit.tr"
    { void* _cfn_t19843 = (void*)(((List_TrStr*)_tr_coll_retain(cls_names))); void* _cfo_t19843 = (void*)(c->cls_names); c->cls_names = (List_TrStr*)_cfn_t19843; _tr_ar_coll(_cfo_t19843, ({ static const _TrDropDesc _tdd_t19842 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t19842; })); }
#line 472 "src/proof_emit.tr"
    { void* _cfn_t19845 = (void*)(((List_TrStr*)_tr_coll_retain(cls_own_fld))); void* _cfo_t19845 = (void*)(c->cls_own_fld); c->cls_own_fld = (List_TrStr*)_cfn_t19845; _tr_ar_coll(_cfo_t19845, ({ static const _TrDropDesc _tdd_t19844 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t19844; })); }
#line 473 "src/proof_emit.tr"
    { void* _cfn_t19847 = (void*)(((List_bool*)_tr_coll_retain(cls_has_own))); void* _cfo_t19847 = (void*)(c->cls_has_own); c->cls_has_own = (List_bool*)_cfn_t19847; _tr_ar_coll(_cfo_t19847, ({ static const _TrDropDesc _tdd_t19846 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19846; })); }
#line 474 "src/proof_emit.tr"
    { void* _cfn_t19850 = (void*)((void*)List_ptr_new()); void* _cfo_t19850 = (void*)(c->fin_stack); c->fin_stack = (List_ptr*)_cfn_t19850; _tr_ar_coll(_cfo_t19850, ({ static const _TrDropDesc _tdd_t19848 = {_TR_DK_OBJ, 0, _trdrop_HirBlock}; static const _TrDropDesc _tdd_t19849 = {_TR_DK_LIST_PTR, &_tdd_t19848, 0}; &_tdd_t19849; })); }
#line 475 "src/proof_emit.tr"
    { void* _cfn_t19852 = (void*)((void*)List_i64_new()); void* _cfo_t19852 = (void*)(c->fin_loop_depth); c->fin_loop_depth = (List_i64*)_cfn_t19852; _tr_ar_coll(_cfo_t19852, ({ static const _TrDropDesc _tdd_t19851 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19851; })); }
#line 476 "src/proof_emit.tr"
    { void* _cfn_t19854 = (void*)((void*)List_ptr_new()); void* _cfo_t19854 = (void*)(c->defer_stack); c->defer_stack = (List_ptr*)_cfn_t19854; _tr_ar_coll(_cfo_t19854, ({ static const _TrDropDesc _tdd_t19853 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t19853; })); }
#line 477 "src/proof_emit.tr"
    c->in_cleanup = 0LL;
#line 478 "src/proof_emit.tr"
    return c;
}

__attribute__((hot)) void LowerCtx_fail(LowerCtx* self, TrStr msg) {
#line 481 "src/proof_emit.tr"
    if (_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))) {
#line 482 "src/proof_emit.tr"
        TrStr _sfo_t19855 = self->err;
        self->err = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((msg), (_tr_str_lit_len(" (in ", 5LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (self->fn_name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        _tr_str_release(_sfo_t19855);
    }
}

__attribute__((hot)) void LowerCtx_ensure_slot(LowerCtx* self, long long s) {
#line 485 "src/proof_emit.tr"
    while ((self->slot_state->len <= s)) {
#line 486 "src/proof_emit.tr"
        ({ __auto_type _ord_t19856 = (_ST_NONE()); List_i64_append(self->slot_state, _ord_t19856); });
#line 487 "src/proof_emit.tr"
        List_i64_append(self->slot_lender, (-1LL));
#line 488 "src/proof_emit.tr"
        List_bool_append(self->slot_is_tmp, true);
#line 489 "src/proof_emit.tr"
        List_TrStr_append(self->slot_owner_name, _tr_str_lit_len("", 0LL));
    }
#line 490 "src/proof_emit.tr"
    if (((s + 1LL) > self->max_slot)) {
#line 491 "src/proof_emit.tr"
        self->max_slot = (s + 1LL);
    }
}

__attribute__((hot)) bool LowerCtx__is_named_slot(LowerCtx* self, long long s) {
#line 494 "src/proof_emit.tr"
    long long i = 0LL;
#line 495 "src/proof_emit.tr"
    while ((i < self->var_slots->len)) {
#line 496 "src/proof_emit.tr"
        if ((List_i64_get(self->var_slots, i) == s)) {
#line 497 "src/proof_emit.tr"
            return true;
        }
#line 498 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 499 "src/proof_emit.tr"
    return false;
}

__attribute__((hot)) long long LowerCtx_alloc_tmp(LowerCtx* self) {
#line 502 "src/proof_emit.tr"
    long long i = 0LL;
#line 503 "src/proof_emit.tr"
    while ((i < self->slot_state->len)) {
#line 504 "src/proof_emit.tr"
        if (((List_bool_get(self->slot_is_tmp, i) && ({ __auto_type _ord_t19857 = (List_i64_get(self->slot_state, i)); __auto_type _wr = ((_ord_t19857 == _ST_NONE())); _wr; })) && (!LowerCtx__is_named_slot(self, i)))) {
#line 505 "src/proof_emit.tr"
            return i;
        }
#line 506 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 507 "src/proof_emit.tr"
    long long s = self->next_slot;
#line 508 "src/proof_emit.tr"
    self->next_slot = (self->next_slot + 1LL);
#line 509 "src/proof_emit.tr"
    LowerCtx_ensure_slot(self, s);
#line 510 "src/proof_emit.tr"
    List_bool_set(self->slot_is_tmp, s, true);
#line 511 "src/proof_emit.tr"
    return s;
}

__attribute__((hot)) long long LowerCtx_find_var(LowerCtx* self, TrStr name) {
#line 514 "src/proof_emit.tr"
    long long i = (self->var_names->len - 1LL);
#line 515 "src/proof_emit.tr"
    while ((i >= 0LL)) {
#line 516 "src/proof_emit.tr"
        if (({ TrStr _cmpa_t19858 = (List_TrStr_get(self->var_names, i)); TrStr _cmpb_t19859 = (name); _Bool _cmpr_t19860 = _tr_str_eqv(_cmpa_t19858, _cmpb_t19859); _tr_str_release(_cmpa_t19858); _cmpr_t19860; })) {
#line 517 "src/proof_emit.tr"
            return List_i64_get(self->var_slots, i);
        }
#line 518 "src/proof_emit.tr"
        i = (i - 1LL);
    }
#line 519 "src/proof_emit.tr"
    return (-1LL);
}

__attribute__((hot)) TrStr LowerCtx_find_var_cls(LowerCtx* self, TrStr name) {
#line 522 "src/proof_emit.tr"
    long long i = (self->var_names->len - 1LL);
#line 523 "src/proof_emit.tr"
    while ((i >= 0LL)) {
#line 524 "src/proof_emit.tr"
        if (({ TrStr _cmpa_t19861 = (List_TrStr_get(self->var_names, i)); TrStr _cmpb_t19862 = (name); _Bool _cmpr_t19863 = _tr_str_eqv(_cmpa_t19861, _cmpb_t19862); _tr_str_release(_cmpa_t19861); _cmpr_t19863; })) {
#line 525 "src/proof_emit.tr"
            return List_TrStr_get(self->var_cls, i);
        }
#line 526 "src/proof_emit.tr"
        i = (i - 1LL);
    }
#line 527 "src/proof_emit.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) long long LowerCtx_bind_var(LowerCtx* self, TrStr name, TrStr cls_name, bool is_param) {
#line 530 "src/proof_emit.tr"
    long long existing = LowerCtx_find_var(self, name);
#line 531 "src/proof_emit.tr"
    if (((existing >= 0LL) && (!is_param))) {
#line 532 "src/proof_emit.tr"
        long long vi = (self->var_names->len - 1LL);
#line 533 "src/proof_emit.tr"
        while ((vi >= 0LL)) {
#line 534 "src/proof_emit.tr"
            if (({ TrStr _cmpa_t19864 = (List_TrStr_get(self->var_names, vi)); TrStr _cmpb_t19865 = (name); _Bool _cmpr_t19866 = _tr_str_eqv(_cmpa_t19864, _cmpb_t19865); _tr_str_release(_cmpa_t19864); _cmpr_t19866; })) {
#line 535 "src/proof_emit.tr"
                List_TrStr_set(self->var_cls, vi, cls_name);
#line 536 "src/proof_emit.tr"
                return existing;
            }
#line 537 "src/proof_emit.tr"
            vi = (vi - 1LL);
        }
#line 538 "src/proof_emit.tr"
        return existing;
    }
#line 539 "src/proof_emit.tr"
    long long s = self->next_slot;
#line 540 "src/proof_emit.tr"
    self->next_slot = (self->next_slot + 1LL);
#line 541 "src/proof_emit.tr"
    LowerCtx_ensure_slot(self, s);
#line 542 "src/proof_emit.tr"
    List_bool_set(self->slot_is_tmp, s, false);
#line 543 "src/proof_emit.tr"
    List_TrStr_set(self->slot_owner_name, s, name);
#line 544 "src/proof_emit.tr"
    List_TrStr_append(self->var_names, name);
#line 545 "src/proof_emit.tr"
    List_i64_append(self->var_slots, s);
#line 546 "src/proof_emit.tr"
    List_TrStr_append(self->var_cls, cls_name);
#line 547 "src/proof_emit.tr"
    if ((!is_param)) {
#line 548 "src/proof_emit.tr"
        List_i64_append(self->scope_vars, s);
    }
#line 549 "src/proof_emit.tr"
    return s;
}

__attribute__((hot)) bool LowerCtx_has_borrow_of(LowerCtx* self, long long target_slot) {
#line 552 "src/proof_emit.tr"
    long long i = 0LL;
#line 553 "src/proof_emit.tr"
    while ((i < self->slot_state->len)) {
#line 554 "src/proof_emit.tr"
        if ((({ __auto_type _ord_t19867 = (List_i64_get(self->slot_state, i)); __auto_type _wr = ((_ord_t19867 == _ST_BOR())); _wr; }) && (List_i64_get(self->slot_lender, i) == target_slot))) {
#line 555 "src/proof_emit.tr"
            return true;
        }
#line 556 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 557 "src/proof_emit.tr"
    return false;
}

__attribute__((hot)) bool LowerCtx_has_any_local_borrow(LowerCtx* self) {
#line 560 "src/proof_emit.tr"
    long long i = 0LL;
#line 561 "src/proof_emit.tr"
    while ((i < self->slot_state->len)) {
#line 562 "src/proof_emit.tr"
        if (({ __auto_type _ord_t19868 = (List_i64_get(self->slot_state, i)); __auto_type _wr = ((_ord_t19868 == _ST_BOR())); _wr; })) {
#line 563 "src/proof_emit.tr"
            return true;
        }
#line 564 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 565 "src/proof_emit.tr"
    return false;
}

__attribute__((hot)) bool LowerCtx_is_usable(LowerCtx* self, long long s) {
#line 568 "src/proof_emit.tr"
    if (((s < 0LL) || (s >= self->slot_state->len))) {
#line 568 "src/proof_emit.tr"
        return false;
    }
#line 569 "src/proof_emit.tr"
    long long st = List_i64_get(self->slot_state, s);
#line 570 "src/proof_emit.tr"
    return (((st == _ST_OWN()) || (st == _ST_BOR())) || (st == _ST_PAR()));
}

__attribute__((hot)) void LowerCtx_emit_stmt(LowerCtx* self, List_TrStr* out, TrStr text) {
#line 573 "src/proof_emit.tr"
    List_TrStr_append(out, text);
#line 574 "src/proof_emit.tr"
    self->n_stmts = (self->n_stmts + 1LL);
}

__attribute__((hot)) void LowerCtx_close_borrows_of(LowerCtx* self, long long target_slot, List_TrStr* out, List_ptr* rest_stmts, long long rest_idx) {
#line 577 "src/proof_emit.tr"
    long long i = (self->slot_state->len - 1LL);
#line 578 "src/proof_emit.tr"
    while ((i >= 0LL)) {
#line 579 "src/proof_emit.tr"
        if ((({ __auto_type _ord_t19869 = (List_i64_get(self->slot_state, i)); __auto_type _wr = ((_ord_t19869 == _ST_BOR())); _wr; }) && (List_i64_get(self->slot_lender, i) == target_slot))) {
#line 580 "src/proof_emit.tr"
            TrStr bname = List_TrStr_get(self->slot_owner_name, i);
#line 581 "src/proof_emit.tr"
            if ((_tr_str_eqv((bname), (_tr_str_lit_len("", 0LL))) || (!_stmts_use(rest_stmts, rest_idx, bname)))) {
#line 582 "src/proof_emit.tr"
                ({ TrStr _at_t19870 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(i)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19870); _tr_str_release(_at_t19870); });
#line 583 "src/proof_emit.tr"
                ({ __auto_type _ord_t19871 = (_ST_NONE()); List_i64_set(self->slot_state, i, _ord_t19871); });
#line 584 "src/proof_emit.tr"
                List_i64_set(self->slot_lender, i, (-1LL));
            }
            _tr_str_release(bname);
        }
#line 585 "src/proof_emit.tr"
        i = (i - 1LL);
    }
}

__attribute__((hot)) void LowerCtx_close_all_borrows(LowerCtx* self, List_TrStr* out) {
#line 588 "src/proof_emit.tr"
    long long i = (self->slot_state->len - 1LL);
#line 589 "src/proof_emit.tr"
    while ((i >= 0LL)) {
#line 590 "src/proof_emit.tr"
        if (({ __auto_type _ord_t19872 = (List_i64_get(self->slot_state, i)); __auto_type _wr = ((_ord_t19872 == _ST_BOR())); _wr; })) {
#line 591 "src/proof_emit.tr"
            ({ TrStr _at_t19873 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(i)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19873); _tr_str_release(_at_t19873); });
#line 592 "src/proof_emit.tr"
            ({ __auto_type _ord_t19874 = (_ST_NONE()); List_i64_set(self->slot_state, i, _ord_t19874); });
#line 593 "src/proof_emit.tr"
            List_i64_set(self->slot_lender, i, (-1LL));
        }
#line 594 "src/proof_emit.tr"
        i = (i - 1LL);
    }
}

__attribute__((hot)) void LowerCtx_close_scope(LowerCtx* self, long long base, List_TrStr* out) {
#line 597 "src/proof_emit.tr"
    long long i = (self->scope_vars->len - 1LL);
#line 598 "src/proof_emit.tr"
    while ((i >= base)) {
#line 599 "src/proof_emit.tr"
        long long s = List_i64_get(self->scope_vars, i);
#line 600 "src/proof_emit.tr"
        if ((((s >= 0LL) && (s < self->slot_state->len)) && ({ __auto_type _ord_t19875 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19875 == _ST_BOR())); _wr; }))) {
#line 601 "src/proof_emit.tr"
            ({ TrStr _at_t19876 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19876); _tr_str_release(_at_t19876); });
#line 602 "src/proof_emit.tr"
            ({ __auto_type _ord_t19877 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19877); });
#line 603 "src/proof_emit.tr"
            List_i64_set(self->slot_lender, s, (-1LL));
        }
#line 604 "src/proof_emit.tr"
        i = (i - 1LL);
    }
#line 605 "src/proof_emit.tr"
    long long j = (self->scope_vars->len - 1LL);
#line 606 "src/proof_emit.tr"
    while ((j >= base)) {
#line 607 "src/proof_emit.tr"
        long long s = List_i64_get(self->scope_vars, j);
#line 608 "src/proof_emit.tr"
        if (((s >= 0LL) && (s < self->slot_state->len))) {
#line 609 "src/proof_emit.tr"
            long long st = List_i64_get(self->slot_state, s);
#line 610 "src/proof_emit.tr"
            if ((st == _ST_OWN())) {
#line 611 "src/proof_emit.tr"
                ({ TrStr _at_t19878 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19878); _tr_str_release(_at_t19878); });
#line 612 "src/proof_emit.tr"
                ({ __auto_type _ord_t19879 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19879); });
            } else if ((st == _ST_MAY())) {
#line 614 "src/proof_emit.tr"
                ({ TrStr _at_t19880 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dropf ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19880); _tr_str_release(_at_t19880); });
#line 615 "src/proof_emit.tr"
                ({ __auto_type _ord_t19881 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19881); });
            }
        }
#line 616 "src/proof_emit.tr"
        j = (j - 1LL);
    }
#line 617 "src/proof_emit.tr"
    while ((self->scope_vars->len > base)) {
#line 618 "src/proof_emit.tr"
        List_i64_pop(self->scope_vars);
    }
}

__attribute__((hot)) List_i64* LowerCtx_snap_states(LowerCtx* self) {
#line 621 "src/proof_emit.tr"
    List_i64* v = (void*)List_i64_new();
#line 622 "src/proof_emit.tr"
    long long i = 0LL;
#line 623 "src/proof_emit.tr"
    while ((i < self->slot_state->len)) {
#line 624 "src/proof_emit.tr"
        List_i64_append(v, List_i64_get(self->slot_state, i));
#line 625 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 626 "src/proof_emit.tr"
    return v;
}

__attribute__((hot)) List_i64* LowerCtx_snap_lenders(LowerCtx* self) {
#line 629 "src/proof_emit.tr"
    List_i64* v = (void*)List_i64_new();
#line 630 "src/proof_emit.tr"
    long long i = 0LL;
#line 631 "src/proof_emit.tr"
    while ((i < self->slot_lender->len)) {
#line 632 "src/proof_emit.tr"
        List_i64_append(v, List_i64_get(self->slot_lender, i));
#line 633 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 634 "src/proof_emit.tr"
    return v;
}

__attribute__((hot)) void LowerCtx_restore_snap(LowerCtx* self, List_i64* sts, List_i64* lnds) {
#line 637 "src/proof_emit.tr"
    long long i = 0LL;
#line 638 "src/proof_emit.tr"
    while ((i < self->slot_state->len)) {
#line 639 "src/proof_emit.tr"
        if ((i < sts->len)) {
#line 640 "src/proof_emit.tr"
            ({ __auto_type _ord_t19882 = (List_i64_get(sts, i)); List_i64_set(self->slot_state, i, _ord_t19882); });
#line 641 "src/proof_emit.tr"
            ({ __auto_type _ord_t19883 = (List_i64_get(lnds, i)); List_i64_set(self->slot_lender, i, _ord_t19883); });
        } else {
#line 643 "src/proof_emit.tr"
            ({ __auto_type _ord_t19884 = (_ST_NONE()); List_i64_set(self->slot_state, i, _ord_t19884); });
#line 644 "src/proof_emit.tr"
            List_i64_set(self->slot_lender, i, (-1LL));
        }
#line 645 "src/proof_emit.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) long long LowerCtx_find_cls(LowerCtx* self, TrStr nm) {
#line 648 "src/proof_emit.tr"
    return _find_str(self->cls_names, nm);
}

__attribute__((hot)) void LowerCtx_drop_if_tmp(LowerCtx* self, long long s, bool is_tmp, List_TrStr* out) {
#line 651 "src/proof_emit.tr"
    if (((is_tmp && (s >= 0LL)) && (s < self->slot_state->len))) {
#line 652 "src/proof_emit.tr"
        if (({ __auto_type _ord_t19885 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19885 == _ST_OWN())); _wr; })) {
#line 653 "src/proof_emit.tr"
            ({ TrStr _at_t19886 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19886); _tr_str_release(_at_t19886); });
#line 654 "src/proof_emit.tr"
            ({ __auto_type _ord_t19887 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19887); });
        } else if (({ __auto_type _ord_t19888 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19888 == _ST_BOR())); _wr; })) {
#line 656 "src/proof_emit.tr"
            ({ TrStr _at_t19889 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19889); _tr_str_release(_at_t19889); });
#line 657 "src/proof_emit.tr"
            ({ __auto_type _ord_t19890 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19890); });
#line 658 "src/proof_emit.tr"
            List_i64_set(self->slot_lender, s, (-1LL));
        }
    }
}

__attribute__((hot)) TrStr LowerCtx_resolve_obj_cls(LowerCtx* self, HirExpr* obj) {
#line 661 "src/proof_emit.tr"
    if ((((unsigned long long)(obj)) == ((unsigned long long)(0LL)))) {
#line 661 "src/proof_emit.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 662 "src/proof_emit.tr"
    __auto_type _t19891 = _TR_PTR_DEREF(obj);
    if (_t19891.tag == HirExpr_EIdent) {
        __auto_type nm = _t19891.data.EIdent.name;
__auto_type ty = _t19891.data.EIdent.ty;
#line 664 "src/proof_emit.tr"
        if ((!_tr_str_eqv((ty->name), (_tr_str_lit_len("", 0LL))))) {
#line 664 "src/proof_emit.tr"
            TrStr _trret3340 = _tr_str_retain(ty->name);
            return _trret3340;
        }
#line 665 "src/proof_emit.tr"
        TrStr _trret3341 = LowerCtx_find_var_cls(self, nm);
        return _trret3341;
    } else if (1) {
        __auto_type _ = _t19891;
#line 667 "src/proof_emit.tr"
        return _expr_cls_name(obj);
    }
}

__attribute__((hot)) void LowerCtx_emit_read_uses(LowerCtx* self, HirExpr* e, List_TrStr* out) {
#line 670 "src/proof_emit.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 670 "src/proof_emit.tr"
        return;
    }
#line 671 "src/proof_emit.tr"
    __auto_type _t19892 = _TR_PTR_DEREF(e);
    if (_t19892.tag == HirExpr_ELitInt) {
        /* pass */
    } else if (_t19892.tag == HirExpr_ELitBool) {
        /* pass */
    } else if (_t19892.tag == HirExpr_ELitChar) {
        /* pass */
    } else if (_t19892.tag == HirExpr_ELitNone) {
        __auto_type _ = _t19892.data.ELitNone.ty;
        /* pass */
    } else if (_t19892.tag == HirExpr_ELitStr) {
        /* pass */
    } else if (_t19892.tag == HirExpr_ERawStr) {
        /* pass */
    } else if (_t19892.tag == HirExpr_EIdent) {
        __auto_type nm = _t19892.data.EIdent.name;
#line 679 "src/proof_emit.tr"
        long long s = LowerCtx_find_var(self, nm);
#line 680 "src/proof_emit.tr"
        if ((s < 0LL)) {
#line 681 "src/proof_emit.tr"
            ({ TrStr _at_t19893 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unknown variable '", 18LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19893); _tr_str_release(_at_t19893); });
#line 682 "src/proof_emit.tr"
            return;
        }
#line 683 "src/proof_emit.tr"
        if ((!LowerCtx_is_usable(self, s))) {
#line 684 "src/proof_emit.tr"
            ({ TrStr _at_t19894 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("use of moved/uninitialized variable '", 37LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19894); _tr_str_release(_at_t19894); });
#line 685 "src/proof_emit.tr"
            return;
        }
#line 686 "src/proof_emit.tr"
        long long t = LowerCtx_alloc_tmp(self);
#line 687 "src/proof_emit.tr"
        ({ __auto_type _ord_t19895 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dup ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19896 = (({ TrStr _tr_cl = (_ord_t19895); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19896); _tr_str_release(_at_t19896); });
#line 688 "src/proof_emit.tr"
        ({ TrStr _at_t19897 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19897); _tr_str_release(_at_t19897); });
    } else if (_t19892.tag == HirExpr_EBinOp) {
        __auto_type l = _t19892.data.EBinOp.left;
__auto_type r = _t19892.data.EBinOp.right;
#line 690 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, l, out);
#line 691 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, r, out);
    } else if (_t19892.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t19892.data.EUnaryOp.expr;
#line 693 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, x, out);
    } else if (_t19892.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t19892.data.EPropAccess.obj;
__auto_type prop = _t19892.data.EPropAccess.prop;
#line 695 "src/proof_emit.tr"
        TrStr cls_nm = LowerCtx_resolve_obj_cls(self, obj);
#line 696 "src/proof_emit.tr"
        long long ci = LowerCtx_find_cls(self, cls_nm);
#line 697 "src/proof_emit.tr"
        if (((ci >= 0LL) && ({ TrStr _cmpa_t19898 = (List_TrStr_get(self->cls_own_fld, ci)); TrStr _cmpb_t19899 = (prop); _Bool _cmpr_t19900 = _tr_str_eqv(_cmpa_t19898, _cmpb_t19899); _tr_str_release(_cmpa_t19898); _cmpr_t19900; }))) {
#line 698 "src/proof_emit.tr"
            long long os = ({ List_ptr* _act_t19902 = ((void*)List_ptr_new()); __auto_type _wr = (LowerCtx_eval_expr_into_new(self, obj, out, _act_t19902, 0LL, false)); _tr_drop_val((void*)_act_t19902, ({ static const _TrDropDesc _tdd_t19903 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t19903; })); _wr; });
#line 699 "src/proof_emit.tr"
            if (((os >= 0LL) && _tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 700 "src/proof_emit.tr"
                long long t = LowerCtx_alloc_tmp(self);
#line 701 "src/proof_emit.tr"
                ({ __auto_type _ord_t19904 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("load ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19905 = (({ TrStr _tr_cl = (_ord_t19904); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(os)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19905); _tr_str_release(_at_t19905); });
#line 702 "src/proof_emit.tr"
                ({ TrStr _at_t19906 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19906); _tr_str_release(_at_t19906); });
#line 703 "src/proof_emit.tr"
                LowerCtx_drop_if_tmp(self, os, true, out);
            }
        } else {
#line 705 "src/proof_emit.tr"
            LowerCtx_emit_read_uses(self, obj, out);
        }
        _tr_str_release(cls_nm);
    } else if (_t19892.tag == HirExpr_ECall) {
        __auto_type callee = _t19892.data.ECall.callee;
__auto_type args = _t19892.data.ECall.args;
#line 707 "src/proof_emit.tr"
        __auto_type _t19907 = _TR_PTR_DEREF(callee);
        if (_t19907.tag == HirExpr_EIdent) {
            __auto_type cn = _t19907.data.EIdent.name;
#line 709 "src/proof_emit.tr"
            if ((_tr_str_eqv((cn), (_tr_str_lit_len("_tr_move_from", 13LL))) && (args->len == 1LL))) {
#line 710 "src/proof_emit.tr"
                LowerCtx_emit_read_uses(self, ((HirExpr*)List_ptr_get(args, 0LL)), out);
#line 711 "src/proof_emit.tr"
                return;
            }
#line 712 "src/proof_emit.tr"
            if (((LowerCtx_find_cls(self, cn) >= 0LL) && (args->len == 0LL))) {
#line 713 "src/proof_emit.tr"
                return;
            }
#line 714 "src/proof_emit.tr"
            long long t = LowerCtx_alloc_tmp(self);
#line 715 "src/proof_emit.tr"
            if (({ List_ptr* _act_t19909 = ((void*)List_ptr_new()); __auto_type _wr = (LowerCtx_lower_call_into(self, t, cn, args, out, _act_t19909, 0LL)); _tr_drop_val((void*)_act_t19909, ({ static const _TrDropDesc _tdd_t19910 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t19910; })); _wr; })) {
#line 716 "src/proof_emit.tr"
                ({ TrStr _at_t19911 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19911); _tr_str_release(_at_t19911); });
#line 717 "src/proof_emit.tr"
                ({ __auto_type _ord_t19912 = (_ST_NONE()); List_i64_set(self->slot_state, t, _ord_t19912); });
            }
        } else if (1) {
            __auto_type _ = _t19907;
#line 719 "src/proof_emit.tr"
            LowerCtx_fail(self, _tr_str_lit_len("indirect/higher-order call is outside Tauraro.Core", 50LL));
        }
    } else if (_t19892.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t19892.data.EMethodCall.obj;
__auto_type m = _t19892.data.EMethodCall.method;
__auto_type args = _t19892.data.EMethodCall.args;
#line 721 "src/proof_emit.tr"
        if ((((_tr_str_eqv((m), (_tr_str_lit_len("len", 3LL))) || _tr_str_eqv((m), (_tr_str_lit_len("to_str", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("to_string", 9LL)))) && (args->len == 0LL))) {
#line 722 "src/proof_emit.tr"
            LowerCtx_emit_read_uses(self, obj, out);
        } else {
#line 724 "src/proof_emit.tr"
            ({ TrStr _at_t19913 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("method call '.", 14LL)), (m))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("()' is outside Tauraro.Core", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19913); _tr_str_release(_at_t19913); });
        }
    } else if (_t19892.tag == HirExpr_ECast) {
        __auto_type x = _t19892.data.ECast.expr;
#line 726 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, x, out);
    } else if (1) {
        __auto_type _ = _t19892;
#line 728 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("expression form is outside Tauraro.Core", 39LL));
    }
}

__attribute__((hot)) long long LowerCtx_eval_expr_into_new(LowerCtx* self, HirExpr* e, List_TrStr* out, List_ptr* rest_stmts, long long rest_idx, bool allow_borrow_tmp) {
#line 731 "src/proof_emit.tr"
    long long t = LowerCtx_alloc_tmp(self);
#line 732 "src/proof_emit.tr"
    if (LowerCtx_lower_expr_into(self, t, e, false, out, rest_stmts, rest_idx, allow_borrow_tmp)) {
#line 733 "src/proof_emit.tr"
        return t;
    }
#line 734 "src/proof_emit.tr"
    return (-1LL);
}

__attribute__((hot)) bool LowerCtx_lower_call_into(LowerCtx* self, long long dst, TrStr cn, List_ptr* args, List_TrStr* out, List_ptr* rest_stmts, long long rest_idx) {
#line 737 "src/proof_emit.tr"
    if ((_tr_str_eqv((cn), (_tr_str_lit_len("_tr_move_from", 13LL))) && (args->len == 1LL))) {
#line 738 "src/proof_emit.tr"
        return LowerCtx_lower_expr_into(self, dst, ((HirExpr*)List_ptr_get(args, 0LL)), false, out, rest_stmts, rest_idx, false);
    }
#line 739 "src/proof_emit.tr"
    long long ci = LowerCtx_find_cls(self, cn);
#line 740 "src/proof_emit.tr"
    if ((ci >= 0LL)) {
#line 741 "src/proof_emit.tr"
        if ((args->len != 0LL)) {
#line 742 "src/proof_emit.tr"
            ({ TrStr _at_t19914 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("class constructor '", 19LL)), (cn))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("(...)' with arguments is outside Tauraro.Core (use ", 51LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("() and assign fields)", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19914); _tr_str_release(_at_t19914); });
#line 743 "src/proof_emit.tr"
            return false;
        }
#line 744 "src/proof_emit.tr"
        ({ TrStr _at_t19915 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19915); _tr_str_release(_at_t19915); });
#line 745 "src/proof_emit.tr"
        ({ __auto_type _ord_t19916 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19916); });
#line 746 "src/proof_emit.tr"
        return true;
    }
#line 747 "src/proof_emit.tr"
    long long fid = _find_str(self->fn_names, cn);
#line 748 "src/proof_emit.tr"
    if ((fid < 0LL)) {
#line 749 "src/proof_emit.tr"
        ({ TrStr _at_t19917 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("call to unknown/external function '", 35LL)), (cn))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19917); _tr_str_release(_at_t19917); });
#line 750 "src/proof_emit.tr"
        return false;
    }
#line 751 "src/proof_emit.tr"
    if (({ __auto_type _ord_t19918 = (args->len); __auto_type _wr = ((_ord_t19918 != List_i64_get(self->fn_param_cnt, fid))); _wr; })) {
#line 752 "src/proof_emit.tr"
        ({ TrStr _at_t19919 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("arity mismatch calling '", 24LL)), (cn))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19919); _tr_str_release(_at_t19919); });
#line 753 "src/proof_emit.tr"
        return false;
    }
#line 754 "src/proof_emit.tr"
    long long prev_dst_st = List_i64_get(self->slot_state, dst);
#line 755 "src/proof_emit.tr"
    ({ __auto_type _ord_t19920 = (_ST_RES()); List_i64_set(self->slot_state, dst, _ord_t19920); });
#line 756 "src/proof_emit.tr"
    List_i64* arg_slots = (void*)List_i64_new();
#line 757 "src/proof_emit.tr"
    List_bool* arg_tmps = (void*)List_bool_new();
#line 758 "src/proof_emit.tr"
    long long i = 0LL;
#line 759 "src/proof_emit.tr"
    while ((i < args->len)) {
#line 760 "src/proof_emit.tr"
        long long mode = List_i64_get(self->fn_modes, ((fid * 64LL) + i));
#line 761 "src/proof_emit.tr"
        HirExpr* ae = ((HirExpr*)List_ptr_get(args, i));
#line 762 "src/proof_emit.tr"
        long long slot = (-1LL);
#line 763 "src/proof_emit.tr"
        bool is_tmp = false;
#line 764 "src/proof_emit.tr"
        __auto_type _t19923 = _TR_PTR_DEREF(ae);
        if (_t19923.tag == HirExpr_EIdent) {
            __auto_type an = _t19923.data.EIdent.name;
__auto_type is_mv = _t19923.data.EIdent.is_move;
#line 766 "src/proof_emit.tr"
            long long s = LowerCtx_find_var(self, an);
#line 767 "src/proof_emit.tr"
            if ((s < 0LL)) {
#line 768 "src/proof_emit.tr"
                ({ TrStr _at_t19924 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unknown variable '", 18LL)), (an))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in call to '", 14LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19924); _tr_str_release(_at_t19924); });
#line 769 "src/proof_emit.tr"
                List_i64_free(arg_slots);
                List_bool_free(arg_tmps);
                return false;
            }
#line 770 "src/proof_emit.tr"
            if ((mode == _MODE_MOV())) {
#line 771 "src/proof_emit.tr"
                bool dup_in_args = false;
#line 772 "src/proof_emit.tr"
                long long k = 0LL;
#line 773 "src/proof_emit.tr"
                while ((k < args->len)) {
#line 774 "src/proof_emit.tr"
                    if (((k != i) && _expr_uses(((HirExpr*)List_ptr_get(args, k)), an))) {
#line 775 "src/proof_emit.tr"
                        dup_in_args = true;
                    }
#line 776 "src/proof_emit.tr"
                    k = (k + 1LL);
                }
#line 777 "src/proof_emit.tr"
                bool later_used = ((self->loop_depth > 0LL) || _stmts_use(rest_stmts, rest_idx, an));
#line 778 "src/proof_emit.tr"
                if (((({ __auto_type _ord_t19925 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19925 == _ST_OWN())); _wr; }) && (!dup_in_args)) && (is_mv || (!later_used)))) {
#line 779 "src/proof_emit.tr"
                    LowerCtx_close_borrows_of(self, s, out, rest_stmts, rest_idx);
                }
#line 780 "src/proof_emit.tr"
                if ((((({ __auto_type _ord_t19926 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19926 == _ST_OWN())); _wr; }) && (!LowerCtx_has_borrow_of(self, s))) && (!dup_in_args)) && (is_mv || (!later_used)))) {
#line 781 "src/proof_emit.tr"
                    slot = s;
#line 782 "src/proof_emit.tr"
                    is_tmp = false;
                } else {
#line 784 "src/proof_emit.tr"
                    if ((!LowerCtx_is_usable(self, s))) {
#line 785 "src/proof_emit.tr"
                        ({ TrStr _at_t19927 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("use of moved/uninitialized variable '", 37LL)), (an))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in call to '", 14LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19927); _tr_str_release(_at_t19927); });
#line 786 "src/proof_emit.tr"
                        List_i64_free(arg_slots);
                        List_bool_free(arg_tmps);
                        return false;
                    }
#line 787 "src/proof_emit.tr"
                    long long t = LowerCtx_alloc_tmp(self);
#line 788 "src/proof_emit.tr"
                    ({ __auto_type _ord_t19928 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dup ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19929 = (({ TrStr _tr_cl = (_ord_t19928); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19929); _tr_str_release(_at_t19929); });
#line 789 "src/proof_emit.tr"
                    ({ __auto_type _ord_t19930 = (_ST_OWN()); List_i64_set(self->slot_state, t, _ord_t19930); });
#line 790 "src/proof_emit.tr"
                    slot = t;
#line 791 "src/proof_emit.tr"
                    is_tmp = true;
                }
            } else {
#line 793 "src/proof_emit.tr"
                if ((!LowerCtx_is_usable(self, s))) {
#line 794 "src/proof_emit.tr"
                    ({ TrStr _at_t19931 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("use of moved/uninitialized variable '", 37LL)), (an))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in call to '", 14LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19931); _tr_str_release(_at_t19931); });
#line 795 "src/proof_emit.tr"
                    List_i64_free(arg_slots);
                    List_bool_free(arg_tmps);
                    return false;
                }
#line 796 "src/proof_emit.tr"
                bool will_move = false;
#line 797 "src/proof_emit.tr"
                long long k = (i + 1LL);
#line 798 "src/proof_emit.tr"
                while ((k < args->len)) {
#line 799 "src/proof_emit.tr"
                    if (({ __auto_type _ord_t19932 = (List_i64_get(self->fn_modes, ((fid * 64LL) + k))); __auto_type _wr = ((_ord_t19932 == _MODE_MOV())); _wr; })) {
#line 800 "src/proof_emit.tr"
                        __auto_type _t19933 = _TR_PTR_DEREF(((HirExpr*)List_ptr_get(args, k)));
                        if (_t19933.tag == HirExpr_EIdent) {
                            __auto_type kn = _t19933.data.EIdent.name;
#line 802 "src/proof_emit.tr"
                            long long ks = LowerCtx_find_var(self, kn);
#line 803 "src/proof_emit.tr"
                            if ((ks == s)) {
#line 804 "src/proof_emit.tr"
                                will_move = true;
                            }
#line 805 "src/proof_emit.tr"
                            if ((({ __auto_type _ord_t19934 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19934 == _ST_BOR())); _wr; }) && (List_i64_get(self->slot_lender, s) == ks))) {
#line 806 "src/proof_emit.tr"
                                will_move = true;
                            }
                        } else if (1) {
                            __auto_type _ = _t19933;
                            /* pass */
                        }
                    }
#line 808 "src/proof_emit.tr"
                    k = (k + 1LL);
                }
#line 809 "src/proof_emit.tr"
                if (will_move) {
#line 810 "src/proof_emit.tr"
                    long long t = LowerCtx_alloc_tmp(self);
#line 811 "src/proof_emit.tr"
                    ({ __auto_type _ord_t19935 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dup ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19936 = (({ TrStr _tr_cl = (_ord_t19935); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19936); _tr_str_release(_at_t19936); });
#line 812 "src/proof_emit.tr"
                    ({ __auto_type _ord_t19937 = (_ST_OWN()); List_i64_set(self->slot_state, t, _ord_t19937); });
#line 813 "src/proof_emit.tr"
                    slot = t;
#line 814 "src/proof_emit.tr"
                    is_tmp = true;
                } else {
#line 816 "src/proof_emit.tr"
                    slot = s;
#line 817 "src/proof_emit.tr"
                    is_tmp = false;
                }
            }
        } else if (1) {
            __auto_type _ = _t19923;
#line 819 "src/proof_emit.tr"
            slot = LowerCtx_eval_expr_into_new(self, ae, out, rest_stmts, rest_idx, false);
#line 820 "src/proof_emit.tr"
            if (((slot < 0LL) || (!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))))) {
#line 821 "src/proof_emit.tr"
                List_i64_free(arg_slots);
                List_bool_free(arg_tmps);
                return false;
            }
#line 822 "src/proof_emit.tr"
            is_tmp = true;
        }
#line 823 "src/proof_emit.tr"
        List_i64_append(arg_slots, slot);
#line 824 "src/proof_emit.tr"
        List_bool_append(arg_tmps, is_tmp);
#line 825 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 826 "src/proof_emit.tr"
    List_i64_set(self->slot_state, dst, prev_dst_st);
#line 827 "src/proof_emit.tr"
    StringBuilder* sb = StringBuilder_init(64LL);
#line 828 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("call ", 5LL));
#line 829 "src/proof_emit.tr"
    ({ TrStr _sbt_t19938 = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); StringBuilder_append(sb, _sbt_t19938); _tr_str_release(_sbt_t19938); });
#line 830 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len(" ", 1LL));
#line 831 "src/proof_emit.tr"
    ({ TrStr _sbt_t19939 = (_tr_str_wrap(_tr_int_to_str((long long)(fid)))); StringBuilder_append(sb, _sbt_t19939); _tr_str_release(_sbt_t19939); });
#line 832 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len(" [", 2LL));
#line 833 "src/proof_emit.tr"
    long long ai = 0LL;
#line 834 "src/proof_emit.tr"
    while ((ai < arg_slots->len)) {
#line 835 "src/proof_emit.tr"
        if ((ai > 0LL)) {
#line 835 "src/proof_emit.tr"
            StringBuilder_append(sb, _tr_str_lit_len(", ", 2LL));
        }
#line 836 "src/proof_emit.tr"
        ({ TrStr _sbt_t19940 = (_tr_str_wrap(_tr_int_to_str((long long)(List_i64_get(arg_slots, ai))))); StringBuilder_append(sb, _sbt_t19940); _tr_str_release(_sbt_t19940); });
#line 837 "src/proof_emit.tr"
        ai = (ai + 1LL);
    }
#line 838 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 839 "src/proof_emit.tr"
    ({ StringObj* _uf_t19941 = (StringBuilder_to_string(sb)); TrStr _at_t19942 = (StringObj_as_str(_uf_t19941)); LowerCtx_emit_stmt(self, out, _at_t19942); _tr_str_release(_at_t19942); { if (_uf_t19941) { if (_uf_t19941->data) _tr_free(_uf_t19941->data); _tr_free(_uf_t19941); } } });
#line 840 "src/proof_emit.tr"
    long long ui = 0LL;
#line 841 "src/proof_emit.tr"
    while ((ui < args->len)) {
#line 842 "src/proof_emit.tr"
        long long mode = List_i64_get(self->fn_modes, ((fid * 64LL) + ui));
#line 843 "src/proof_emit.tr"
        long long s = List_i64_get(arg_slots, ui);
#line 844 "src/proof_emit.tr"
        if ((mode == _MODE_MOV())) {
#line 845 "src/proof_emit.tr"
            ({ __auto_type _ord_t19943 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19943); });
        }
#line 846 "src/proof_emit.tr"
        ui = (ui + 1LL);
    }
#line 847 "src/proof_emit.tr"
    long long di = (args->len - 1LL);
#line 848 "src/proof_emit.tr"
    while ((di >= 0LL)) {
#line 849 "src/proof_emit.tr"
        if (List_bool_get(arg_tmps, di)) {
#line 850 "src/proof_emit.tr"
            long long s = List_i64_get(arg_slots, di);
#line 851 "src/proof_emit.tr"
            if (({ __auto_type _ord_t19944 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19944 == _ST_OWN())); _wr; })) {
#line 852 "src/proof_emit.tr"
                ({ TrStr _at_t19945 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19945); _tr_str_release(_at_t19945); });
#line 853 "src/proof_emit.tr"
                ({ __auto_type _ord_t19946 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19946); });
            }
        }
#line 854 "src/proof_emit.tr"
        di = (di - 1LL);
    }
#line 855 "src/proof_emit.tr"
    ({ __auto_type _ord_t19947 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19947); });
#line 856 "src/proof_emit.tr"
    List_i64_free(arg_slots);
    List_bool_free(arg_tmps);
    StringBuilder__tr_fn_free(sb);
    return true;
}

__attribute__((hot)) bool LowerCtx_lower_expr_into(LowerCtx* self, long long dst, HirExpr* e, bool want_borrow, List_TrStr* out, List_ptr* rest_stmts, long long rest_idx, bool allow_borrow_tmp) {
#line 859 "src/proof_emit.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 860 "src/proof_emit.tr"
        ({ TrStr _at_t19948 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19948); _tr_str_release(_at_t19948); });
#line 861 "src/proof_emit.tr"
        ({ __auto_type _ord_t19949 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19949); });
#line 862 "src/proof_emit.tr"
        return true;
    }
#line 863 "src/proof_emit.tr"
    __auto_type _t19950 = _TR_PTR_DEREF(e);
    if (_t19950.tag == HirExpr_ELitInt) {
        __auto_type v = _t19950.data.ELitInt.val;
#line 865 "src/proof_emit.tr"
        long long nv = v;
#line 866 "src/proof_emit.tr"
        if ((nv < 0LL)) {
#line 866 "src/proof_emit.tr"
            nv = 0LL;
        }
#line 867 "src/proof_emit.tr"
        ({ __auto_type _ord_t19951 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19952 = (({ TrStr _tr_cl = (_ord_t19951); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(nv)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19952); _tr_str_release(_at_t19952); });
#line 868 "src/proof_emit.tr"
        ({ __auto_type _ord_t19953 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19953); });
#line 869 "src/proof_emit.tr"
        return true;
    } else if (_t19950.tag == HirExpr_ELitBool) {
        __auto_type b = _t19950.data.ELitBool.val;
#line 871 "src/proof_emit.tr"
        long long bv = ((b) ? (({
#line 871 "src/proof_emit.tr"
__auto_type _dores = (1LL);
_dores;
})) : (({
#line 871 "src/proof_emit.tr"
__auto_type _dores = (0LL);
_dores;
})));
#line 872 "src/proof_emit.tr"
        ({ __auto_type _ord_t19954 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19955 = (({ TrStr _tr_cl = (_ord_t19954); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bv)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19955); _tr_str_release(_at_t19955); });
#line 873 "src/proof_emit.tr"
        ({ __auto_type _ord_t19956 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19956); });
#line 874 "src/proof_emit.tr"
        return true;
    } else if (_t19950.tag == HirExpr_ELitChar) {
        __auto_type ch = _t19950.data.ELitChar.val;
#line 876 "src/proof_emit.tr"
        long long cv = ch;
#line 877 "src/proof_emit.tr"
        if ((cv < 0LL)) {
#line 877 "src/proof_emit.tr"
            cv = 0LL;
        }
#line 878 "src/proof_emit.tr"
        ({ __auto_type _ord_t19957 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19958 = (({ TrStr _tr_cl = (_ord_t19957); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cv)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19958); _tr_str_release(_at_t19958); });
#line 879 "src/proof_emit.tr"
        ({ __auto_type _ord_t19959 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19959); });
#line 880 "src/proof_emit.tr"
        return true;
    } else if (_t19950.tag == HirExpr_ELitNone) {
        __auto_type _ = _t19950.data.ELitNone.ty;
#line 882 "src/proof_emit.tr"
        ({ TrStr _at_t19960 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19960); _tr_str_release(_at_t19960); });
#line 883 "src/proof_emit.tr"
        ({ __auto_type _ord_t19961 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19961); });
#line 884 "src/proof_emit.tr"
        return true;
    } else if (_t19950.tag == HirExpr_ELitStr) {
        __auto_type blen = _t19950.data.ELitStr.blen;
#line 886 "src/proof_emit.tr"
        ({ __auto_type _ord_t19962 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19963 = (({ TrStr _tr_cl = (_ord_t19962); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(blen)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19963); _tr_str_release(_at_t19963); });
#line 887 "src/proof_emit.tr"
        ({ __auto_type _ord_t19964 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19964); });
#line 888 "src/proof_emit.tr"
        return true;
    } else if (_t19950.tag == HirExpr_ERawStr) {
        __auto_type blen = _t19950.data.ERawStr.blen;
#line 890 "src/proof_emit.tr"
        ({ __auto_type _ord_t19965 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19966 = (({ TrStr _tr_cl = (_ord_t19965); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(blen)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19966); _tr_str_release(_at_t19966); });
#line 891 "src/proof_emit.tr"
        ({ __auto_type _ord_t19967 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19967); });
#line 892 "src/proof_emit.tr"
        return true;
    } else if (_t19950.tag == HirExpr_EIdent) {
        __auto_type nm = _t19950.data.EIdent.name;
__auto_type is_mv = _t19950.data.EIdent.is_move;
#line 894 "src/proof_emit.tr"
        long long s = LowerCtx_find_var(self, nm);
#line 895 "src/proof_emit.tr"
        if ((s < 0LL)) {
#line 896 "src/proof_emit.tr"
            ({ TrStr _at_t19968 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unknown variable '", 18LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19968); _tr_str_release(_at_t19968); });
#line 897 "src/proof_emit.tr"
            return false;
        }
#line 898 "src/proof_emit.tr"
        if ((!LowerCtx_is_usable(self, s))) {
#line 899 "src/proof_emit.tr"
            ({ TrStr _at_t19969 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("use of moved/uninitialized variable '", 37LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19969); _tr_str_release(_at_t19969); });
#line 900 "src/proof_emit.tr"
            return false;
        }
#line 901 "src/proof_emit.tr"
        if (((want_borrow && ({ __auto_type _ord_t19970 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19970 == _ST_OWN())); _wr; })) && (s != dst))) {
#line 902 "src/proof_emit.tr"
            ({ __auto_type _ord_t19971 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("borrow ", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19972 = (({ TrStr _tr_cl = (_ord_t19971); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19972); _tr_str_release(_at_t19972); });
#line 903 "src/proof_emit.tr"
            ({ __auto_type _ord_t19973 = (_ST_BOR()); List_i64_set(self->slot_state, dst, _ord_t19973); });
#line 904 "src/proof_emit.tr"
            List_i64_set(self->slot_lender, dst, s);
#line 905 "src/proof_emit.tr"
            return true;
        }
#line 906 "src/proof_emit.tr"
        if (((is_mv && (s != dst)) && ({ __auto_type _ord_t19974 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19974 == _ST_OWN())); _wr; }))) {
#line 907 "src/proof_emit.tr"
            LowerCtx_close_borrows_of(self, s, out, rest_stmts, rest_idx);
#line 908 "src/proof_emit.tr"
            if ((!LowerCtx_has_borrow_of(self, s))) {
#line 909 "src/proof_emit.tr"
                ({ __auto_type _ord_t19975 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("mov ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19976 = (({ TrStr _tr_cl = (_ord_t19975); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19976); _tr_str_release(_at_t19976); });
#line 910 "src/proof_emit.tr"
                ({ __auto_type _ord_t19977 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19977); });
#line 911 "src/proof_emit.tr"
                ({ __auto_type _ord_t19978 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19978); });
#line 912 "src/proof_emit.tr"
                return true;
            }
        }
#line 913 "src/proof_emit.tr"
        if (((((s != dst) && ({ __auto_type _ord_t19979 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19979 == _ST_OWN())); _wr; })) && (self->loop_depth == 0LL)) && (!_stmts_use(rest_stmts, rest_idx, nm)))) {
#line 914 "src/proof_emit.tr"
            LowerCtx_close_borrows_of(self, s, out, rest_stmts, rest_idx);
#line 915 "src/proof_emit.tr"
            if ((!LowerCtx_has_borrow_of(self, s))) {
#line 916 "src/proof_emit.tr"
                ({ __auto_type _ord_t19980 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("mov ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19981 = (({ TrStr _tr_cl = (_ord_t19980); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19981); _tr_str_release(_at_t19981); });
#line 917 "src/proof_emit.tr"
                ({ __auto_type _ord_t19982 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19982); });
#line 918 "src/proof_emit.tr"
                ({ __auto_type _ord_t19983 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19983); });
#line 919 "src/proof_emit.tr"
                return true;
            }
        }
#line 920 "src/proof_emit.tr"
        ({ __auto_type _ord_t19984 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dup ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19985 = (({ TrStr _tr_cl = (_ord_t19984); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19985); _tr_str_release(_at_t19985); });
#line 921 "src/proof_emit.tr"
        ({ __auto_type _ord_t19986 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19986); });
#line 922 "src/proof_emit.tr"
        return true;
    } else if (_t19950.tag == HirExpr_EBinOp) {
        __auto_type l = _t19950.data.EBinOp.left;
__auto_type r = _t19950.data.EBinOp.right;
#line 924 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, l, out);
#line 925 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, r, out);
#line 926 "src/proof_emit.tr"
        if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 926 "src/proof_emit.tr"
            return false;
        }
#line 927 "src/proof_emit.tr"
        ({ TrStr _at_t19987 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19987); _tr_str_release(_at_t19987); });
#line 928 "src/proof_emit.tr"
        ({ __auto_type _ord_t19988 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19988); });
#line 929 "src/proof_emit.tr"
        return true;
    } else if (_t19950.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t19950.data.EUnaryOp.expr;
#line 931 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, x, out);
#line 932 "src/proof_emit.tr"
        if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 932 "src/proof_emit.tr"
            return false;
        }
#line 933 "src/proof_emit.tr"
        ({ TrStr _at_t19989 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19989); _tr_str_release(_at_t19989); });
#line 934 "src/proof_emit.tr"
        ({ __auto_type _ord_t19990 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19990); });
#line 935 "src/proof_emit.tr"
        return true;
    } else if (_t19950.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t19950.data.EPropAccess.obj;
__auto_type prop = _t19950.data.EPropAccess.prop;
#line 937 "src/proof_emit.tr"
        TrStr cls_nm = LowerCtx_resolve_obj_cls(self, obj);
#line 938 "src/proof_emit.tr"
        long long ci = LowerCtx_find_cls(self, cls_nm);
#line 939 "src/proof_emit.tr"
        if (((ci >= 0LL) && ({ TrStr _cmpa_t19991 = (List_TrStr_get(self->cls_own_fld, ci)); TrStr _cmpb_t19992 = (prop); _Bool _cmpr_t19993 = _tr_str_eqv(_cmpa_t19991, _cmpb_t19992); _tr_str_release(_cmpa_t19991); _cmpr_t19993; }))) {
#line 940 "src/proof_emit.tr"
            __auto_type _t19994 = _TR_PTR_DEREF(obj);
            if (_t19994.tag == HirExpr_EIdent) {
                __auto_type onm = _t19994.data.EIdent.name;
#line 942 "src/proof_emit.tr"
                long long os = LowerCtx_find_var(self, onm);
#line 943 "src/proof_emit.tr"
                if (((os < 0LL) || (!LowerCtx_is_usable(self, os)))) {
#line 944 "src/proof_emit.tr"
                    ({ TrStr _at_t19995 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("invalid field load base '", 25LL)), (onm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19995); _tr_str_release(_at_t19995); });
#line 945 "src/proof_emit.tr"
                    _tr_str_release(cls_nm);
                    return false;
                }
#line 946 "src/proof_emit.tr"
                ({ __auto_type _ord_t19996 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("load ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19997 = (({ TrStr _tr_cl = (_ord_t19996); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(os)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19997); _tr_str_release(_at_t19997); });
#line 947 "src/proof_emit.tr"
                ({ __auto_type _ord_t19998 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19998); });
#line 948 "src/proof_emit.tr"
                _tr_str_release(cls_nm);
                return true;
            } else if (1) {
                __auto_type _ = _t19994;
#line 950 "src/proof_emit.tr"
                long long os = LowerCtx_eval_expr_into_new(self, obj, out, rest_stmts, rest_idx, false);
#line 951 "src/proof_emit.tr"
                if (((os < 0LL) || (!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))))) {
#line 951 "src/proof_emit.tr"
                    _tr_str_release(cls_nm);
                    return false;
                }
#line 952 "src/proof_emit.tr"
                ({ __auto_type _ord_t19999 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("load ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20000 = (({ TrStr _tr_cl = (_ord_t19999); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(os)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20000); _tr_str_release(_at_t20000); });
#line 953 "src/proof_emit.tr"
                LowerCtx_drop_if_tmp(self, os, true, out);
#line 954 "src/proof_emit.tr"
                ({ __auto_type _ord_t20001 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t20001); });
#line 955 "src/proof_emit.tr"
                _tr_str_release(cls_nm);
                return true;
            }
        } else {
#line 957 "src/proof_emit.tr"
            LowerCtx_emit_read_uses(self, obj, out);
#line 958 "src/proof_emit.tr"
            if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 958 "src/proof_emit.tr"
                _tr_str_release(cls_nm);
                return false;
            }
#line 959 "src/proof_emit.tr"
            ({ TrStr _at_t20002 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20002); _tr_str_release(_at_t20002); });
#line 960 "src/proof_emit.tr"
            ({ __auto_type _ord_t20003 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t20003); });
#line 961 "src/proof_emit.tr"
            _tr_str_release(cls_nm);
            return true;
        }
        _tr_str_release(cls_nm);
    } else if (_t19950.tag == HirExpr_ECall) {
        __auto_type callee = _t19950.data.ECall.callee;
__auto_type args = _t19950.data.ECall.args;
#line 963 "src/proof_emit.tr"
        __auto_type _t20004 = _TR_PTR_DEREF(callee);
        if (_t20004.tag == HirExpr_EIdent) {
            __auto_type cn = _t20004.data.EIdent.name;
#line 965 "src/proof_emit.tr"
            if ((_tr_str_eqv((cn), (_tr_str_lit_len("_tr_move_from", 13LL))) && (args->len == 1LL))) {
#line 966 "src/proof_emit.tr"
                bool _trret3342 = LowerCtx_lower_expr_into(self, dst, ((HirExpr*)List_ptr_get(args, 0LL)), want_borrow, out, rest_stmts, rest_idx, allow_borrow_tmp);
                return _trret3342;
            }
#line 967 "src/proof_emit.tr"
            bool _trret3343 = LowerCtx_lower_call_into(self, dst, cn, args, out, rest_stmts, rest_idx);
            return _trret3343;
        } else if (1) {
            __auto_type _ = _t20004;
#line 969 "src/proof_emit.tr"
            LowerCtx_fail(self, _tr_str_lit_len("indirect/higher-order call is outside Tauraro.Core", 50LL));
#line 970 "src/proof_emit.tr"
            return false;
        }
    } else if (_t19950.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t19950.data.EMethodCall.obj;
__auto_type m = _t19950.data.EMethodCall.method;
__auto_type args = _t19950.data.EMethodCall.args;
#line 972 "src/proof_emit.tr"
        if ((((_tr_str_eqv((m), (_tr_str_lit_len("len", 3LL))) || _tr_str_eqv((m), (_tr_str_lit_len("to_str", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("to_string", 9LL)))) && (args->len == 0LL))) {
#line 973 "src/proof_emit.tr"
            LowerCtx_emit_read_uses(self, obj, out);
#line 974 "src/proof_emit.tr"
            if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 974 "src/proof_emit.tr"
                return false;
            }
#line 975 "src/proof_emit.tr"
            ({ TrStr _at_t20005 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20005); _tr_str_release(_at_t20005); });
#line 976 "src/proof_emit.tr"
            ({ __auto_type _ord_t20006 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t20006); });
#line 977 "src/proof_emit.tr"
            return true;
        }
#line 978 "src/proof_emit.tr"
        ({ TrStr _at_t20007 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("method call '.", 14LL)), (m))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("()' is outside Tauraro.Core", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20007); _tr_str_release(_at_t20007); });
#line 979 "src/proof_emit.tr"
        return false;
    } else if (_t19950.tag == HirExpr_ETryExpr) {
        __auto_type inner = _t19950.data.ETryExpr.expr;
#line 981 "src/proof_emit.tr"
        if ((!self->is_throws)) {
#line 982 "src/proof_emit.tr"
            LowerCtx_fail(self, _tr_str_lit_len("'?' error propagation outside a 'throws' function", 49LL));
#line 983 "src/proof_emit.tr"
            return false;
        }
#line 984 "src/proof_emit.tr"
        if ((!LowerCtx_lower_expr_into(self, dst, inner, false, out, rest_stmts, rest_idx, false))) {
#line 985 "src/proof_emit.tr"
            return false;
        }
#line 986 "src/proof_emit.tr"
        if (LowerCtx_has_any_local_borrow(self)) {
#line 987 "src/proof_emit.tr"
            long long bi = (self->slot_state->len - 1LL);
#line 988 "src/proof_emit.tr"
            while ((bi >= 0LL)) {
#line 989 "src/proof_emit.tr"
                if (({ __auto_type _ord_t20008 = (List_i64_get(self->slot_state, bi)); __auto_type _wr = ((_ord_t20008 == _ST_BOR())); _wr; })) {
#line 990 "src/proof_emit.tr"
                    TrStr bnm = List_TrStr_get(self->slot_owner_name, bi);
#line 991 "src/proof_emit.tr"
                    if ((_tr_str_eqv((bnm), (_tr_str_lit_len("", 0LL))) || (!_stmts_use(rest_stmts, rest_idx, bnm)))) {
#line 992 "src/proof_emit.tr"
                        ({ TrStr _at_t20009 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20009); _tr_str_release(_at_t20009); });
#line 993 "src/proof_emit.tr"
                        ({ __auto_type _ord_t20010 = (_ST_NONE()); List_i64_set(self->slot_state, bi, _ord_t20010); });
#line 994 "src/proof_emit.tr"
                        List_i64_set(self->slot_lender, bi, (-1LL));
                    } else {
#line 996 "src/proof_emit.tr"
                        ({ TrStr _at_t20011 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("live local borrow '", 19LL)), (bnm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' across '?' is outside Tauraro.Core qm rule", 44LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20011); _tr_str_release(_at_t20011); });
#line 997 "src/proof_emit.tr"
                        _tr_str_release(bnm);
                        return false;
                    }
                    _tr_str_release(bnm);
                }
#line 998 "src/proof_emit.tr"
                bi = (bi - 1LL);
            }
        }
#line 999 "src/proof_emit.tr"
        ({ TrStr _at_t20012 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("qm ", 3LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20012); _tr_str_release(_at_t20012); });
#line 1000 "src/proof_emit.tr"
        return true;
    } else if (_t19950.tag == HirExpr_ECast) {
        __auto_type x = _t19950.data.ECast.expr;
#line 1002 "src/proof_emit.tr"
        return LowerCtx_lower_expr_into(self, dst, x, want_borrow, out, rest_stmts, rest_idx, allow_borrow_tmp);
    } else if (_t19950.tag == HirExpr_EClosure) {
#line 1004 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("closure/lambda is outside Tauraro.Core", 38LL));
#line 1005 "src/proof_emit.tr"
        return false;
    } else if (_t19950.tag == HirExpr_EList) {
#line 1007 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("list literal is outside Tauraro.Core (G-04/collections)", 55LL));
#line 1008 "src/proof_emit.tr"
        return false;
    } else if (_t19950.tag == HirExpr_ESet) {
#line 1010 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("set literal is outside Tauraro.Core (G-04/collections)", 54LL));
#line 1011 "src/proof_emit.tr"
        return false;
    } else if (_t19950.tag == HirExpr_EDict) {
#line 1013 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("dict literal is outside Tauraro.Core (G-04/collections)", 55LL));
#line 1014 "src/proof_emit.tr"
        return false;
    } else if (_t19950.tag == HirExpr_ETuple) {
#line 1016 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("tuple literal is outside Tauraro.Core", 37LL));
#line 1017 "src/proof_emit.tr"
        return false;
    } else if (_t19950.tag == HirExpr_EIndex) {
#line 1019 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("indexing is outside Tauraro.Core (collections)", 46LL));
#line 1020 "src/proof_emit.tr"
        return false;
    } else if (_t19950.tag == HirExpr_ETry) {
#line 1022 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("try-expression is outside Tauraro.Core (see proof/Tauraro/TryFinally.lean)", 74LL));
#line 1023 "src/proof_emit.tr"
        return false;
    } else if (_t19950.tag == HirExpr_EFString) {
#line 1025 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("f-string formatting is outside Tauraro.Core", 43LL));
#line 1026 "src/proof_emit.tr"
        return false;
    } else if (_t19950.tag == HirExpr_EAwait) {
#line 1028 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("await/async is outside Tauraro.Core", 35LL));
#line 1029 "src/proof_emit.tr"
        return false;
    } else if (_t19950.tag == HirExpr_EAwaitTimeout) {
#line 1031 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("await is outside Tauraro.Core", 29LL));
#line 1032 "src/proof_emit.tr"
        return false;
    } else if (_t19950.tag == HirExpr_EYield) {
#line 1034 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("yield/generator is outside Tauraro.Core", 39LL));
#line 1035 "src/proof_emit.tr"
        return false;
    } else if (_t19950.tag == HirExpr_EMatchExpr) {
#line 1037 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("match expression is outside Tauraro.Core", 40LL));
#line 1038 "src/proof_emit.tr"
        return false;
    } else if (_t19950.tag == HirExpr_EListComp) {
#line 1040 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("list comprehension is outside Tauraro.Core", 42LL));
#line 1041 "src/proof_emit.tr"
        return false;
    } else if (_t19950.tag == HirExpr_EGeneratorExpr) {
#line 1043 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("generator expression is outside Tauraro.Core", 44LL));
#line 1044 "src/proof_emit.tr"
        return false;
    } else if (_t19950.tag == HirExpr_ESuperMethodCall) {
#line 1046 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("super method call is outside Tauraro.Core", 41LL));
#line 1047 "src/proof_emit.tr"
        return false;
    } else if (_t19950.tag == HirExpr_ESuperPropAccess) {
#line 1049 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("super property access is outside Tauraro.Core", 45LL));
#line 1050 "src/proof_emit.tr"
        return false;
    } else if (_t19950.tag == HirExpr_ERange) {
#line 1052 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("range expression is outside Tauraro.Core", 40LL));
#line 1053 "src/proof_emit.tr"
        return false;
    } else if (1) {
        __auto_type _ = _t19950;
#line 1055 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("expression form is outside Tauraro.Core", 39LL));
#line 1056 "src/proof_emit.tr"
        return false;
    }
}

__attribute__((hot)) bool LowerCtx_is_ident_cond(LowerCtx* self, HirExpr* cond) {
#line 1059 "src/proof_emit.tr"
    __auto_type _t20013 = _TR_PTR_DEREF(cond);
    if (_t20013.tag == HirExpr_EIdent) {
        __auto_type nm = _t20013.data.EIdent.name;
#line 1061 "src/proof_emit.tr"
        long long s = LowerCtx_find_var(self, nm);
#line 1062 "src/proof_emit.tr"
        bool _trret3344 = ((s >= 0LL) && LowerCtx_is_usable(self, s));
        return _trret3344;
    } else if (1) {
        __auto_type _ = _t20013;
        return false;
    }
}

__attribute__((hot)) long long LowerCtx_lower_cond(LowerCtx* self, HirExpr* cond, List_TrStr* out, List_ptr* rest_stmts, long long rest_idx) {
#line 1066 "src/proof_emit.tr"
    __auto_type _t20014 = _TR_PTR_DEREF(cond);
    if (_t20014.tag == HirExpr_EIdent) {
        __auto_type nm = _t20014.data.EIdent.name;
#line 1068 "src/proof_emit.tr"
        long long s = LowerCtx_find_var(self, nm);
#line 1069 "src/proof_emit.tr"
        if (((s >= 0LL) && LowerCtx_is_usable(self, s))) {
#line 1070 "src/proof_emit.tr"
            long long _trret3345 = s;
            return _trret3345;
        }
    } else if (1) {
        __auto_type _ = _t20014;
        /* pass */
    }
#line 1072 "src/proof_emit.tr"
    return LowerCtx_eval_expr_into_new(self, cond, out, rest_stmts, rest_idx, false);
}

__attribute__((hot)) void LowerCtx_emit_cleanups_for_exit(LowerCtx* self, List_TrStr* out, long long min_loop_depth, bool include_defers) {
#line 1075 "src/proof_emit.tr"
    if ((self->in_cleanup > 0LL)) {
#line 1075 "src/proof_emit.tr"
        return;
    }
#line 1076 "src/proof_emit.tr"
    self->in_cleanup = (self->in_cleanup + 1LL);
#line 1077 "src/proof_emit.tr"
    long long fi = (self->fin_stack->len - 1LL);
#line 1078 "src/proof_emit.tr"
    while ((fi >= 0LL)) {
#line 1079 "src/proof_emit.tr"
        if ((List_i64_get(self->fin_loop_depth, fi) >= min_loop_depth)) {
#line 1080 "src/proof_emit.tr"
            HirBlock* fb = ((HirBlock*)List_ptr_get(self->fin_stack, fi));
#line 1081 "src/proof_emit.tr"
            if ((fb->stmts->len > 0LL)) {
#line 1082 "src/proof_emit.tr"
                List_i64* sv_sts = LowerCtx_snap_states(self);
#line 1083 "src/proof_emit.tr"
                List_i64* sv_lnds = LowerCtx_snap_lenders(self);
#line 1084 "src/proof_emit.tr"
                long long sv_base = self->scope_vars->len;
#line 1085 "src/proof_emit.tr"
                bool sv_ex = self->exited;
#line 1086 "src/proof_emit.tr"
                self->exited = false;
#line 1087 "src/proof_emit.tr"
                LowerCtx_lower_stmts(self, fb->stmts, out);
#line 1088 "src/proof_emit.tr"
                if ((!self->exited)) {
#line 1089 "src/proof_emit.tr"
                    LowerCtx_close_scope(self, sv_base, out);
                } else {
#line 1091 "src/proof_emit.tr"
                    while ((self->scope_vars->len > sv_base)) {
#line 1092 "src/proof_emit.tr"
                        List_i64_pop(self->scope_vars);
                    }
                }
#line 1093 "src/proof_emit.tr"
                self->exited = sv_ex;
#line 1094 "src/proof_emit.tr"
                LowerCtx_restore_snap(self, sv_sts, sv_lnds);
#line 1095 "src/proof_emit.tr"
                if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1096 "src/proof_emit.tr"
                    self->in_cleanup = (self->in_cleanup - 1LL);
#line 1097 "src/proof_emit.tr"
                    List_i64_free(sv_sts);
                    List_i64_free(sv_lnds);
                    return;
                }
                List_i64_free(sv_sts);
                List_i64_free(sv_lnds);
            }
        }
#line 1098 "src/proof_emit.tr"
        fi = (fi - 1LL);
    }
#line 1099 "src/proof_emit.tr"
    if ((include_defers && (self->defer_stack->len > 0LL))) {
#line 1100 "src/proof_emit.tr"
        long long di = (self->defer_stack->len - 1LL);
#line 1101 "src/proof_emit.tr"
        while ((di >= 0LL)) {
#line 1102 "src/proof_emit.tr"
            List_i64* sv_sts2 = LowerCtx_snap_states(self);
#line 1103 "src/proof_emit.tr"
            List_i64* sv_lnds2 = LowerCtx_snap_lenders(self);
#line 1104 "src/proof_emit.tr"
            long long sv_base2 = self->scope_vars->len;
#line 1105 "src/proof_emit.tr"
            bool sv_ex2 = self->exited;
#line 1106 "src/proof_emit.tr"
            self->exited = false;
#line 1107 "src/proof_emit.tr"
            ({ __auto_type _ord_t20019 = (((HirStmt*)List_ptr_get(self->defer_stack, di))); __auto_type _ord_t20020 = (self->defer_stack); LowerCtx_lower_stmt(self, _ord_t20019, _ord_t20020, (di + 1LL), out); });
#line 1108 "src/proof_emit.tr"
            if ((!self->exited)) {
#line 1109 "src/proof_emit.tr"
                LowerCtx_close_scope(self, sv_base2, out);
            } else {
#line 1111 "src/proof_emit.tr"
                while ((self->scope_vars->len > sv_base2)) {
#line 1112 "src/proof_emit.tr"
                    List_i64_pop(self->scope_vars);
                }
            }
#line 1113 "src/proof_emit.tr"
            self->exited = sv_ex2;
#line 1114 "src/proof_emit.tr"
            LowerCtx_restore_snap(self, sv_sts2, sv_lnds2);
#line 1115 "src/proof_emit.tr"
            if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1116 "src/proof_emit.tr"
                self->in_cleanup = (self->in_cleanup - 1LL);
#line 1117 "src/proof_emit.tr"
                List_i64_free(sv_sts2);
                List_i64_free(sv_lnds2);
                return;
            }
#line 1118 "src/proof_emit.tr"
            di = (di - 1LL);
            List_i64_free(sv_sts2);
            List_i64_free(sv_lnds2);
        }
    }
#line 1119 "src/proof_emit.tr"
    self->in_cleanup = (self->in_cleanup - 1LL);
}

__attribute__((hot)) bool LowerCtx__check_core_pat(LowerCtx* self, Pattern pat) {
#line 1122 "src/proof_emit.tr"
    __auto_type _t20021 = pat;
    if (_t20021.tag == Pattern_PWild) {
        return true;
    } else if (_t20021.tag == Pattern_PBind) {
        __auto_type _ = _t20021.data.PBind.name;
        return true;
    } else if (_t20021.tag == Pattern_PLitInt) {
        __auto_type _ = _t20021.data.PLitInt.val;
        return true;
    } else if (_t20021.tag == Pattern_PLitBool) {
        __auto_type _ = _t20021.data.PLitBool.val;
        return true;
    } else if (_t20021.tag == Pattern_PLitStr) {
        return true;
    } else if (_t20021.tag == Pattern_POr) {
        __auto_type ps = _t20021.data.POr.patterns;
#line 1129 "src/proof_emit.tr"
        long long pi = 0LL;
#line 1130 "src/proof_emit.tr"
        while ((pi < ps->len)) {
#line 1131 "src/proof_emit.tr"
            if ((!LowerCtx__check_core_pat(self, List_Pattern_get(ps, pi)))) {
#line 1131 "src/proof_emit.tr"
                return false;
            }
#line 1132 "src/proof_emit.tr"
            pi = (pi + 1LL);
        }
#line 1133 "src/proof_emit.tr"
        return true;
    } else if (1) {
        __auto_type _ = _t20021;
        return false;
    }
}

__attribute__((hot)) TrStr LowerCtx__pat_bind_name(LowerCtx* self, Pattern pat) {
#line 1137 "src/proof_emit.tr"
    __auto_type _t20022 = pat;
    if (_t20022.tag == Pattern_PBind) {
        __auto_type nm = _t20022.data.PBind.name;
        TrStr _trret3346 = _tr_str_retain(nm);
        return _trret3346;
    } else if (1) {
        __auto_type _ = _t20022;
        return _tr_str_lit_len("", 0LL);
    }
}

__attribute__((hot)) bool LowerCtx__is_irrefutable_pat(LowerCtx* self, Pattern pat) {
#line 1142 "src/proof_emit.tr"
    __auto_type _t20023 = pat;
    if (_t20023.tag == Pattern_PWild) {
        return true;
    } else if (_t20023.tag == Pattern_PBind) {
        __auto_type _ = _t20023.data.PBind.name;
        return true;
    } else if (_t20023.tag == Pattern_POr) {
        __auto_type ps = _t20023.data.POr.patterns;
#line 1146 "src/proof_emit.tr"
        long long pi = 0LL;
#line 1147 "src/proof_emit.tr"
        while ((pi < ps->len)) {
#line 1148 "src/proof_emit.tr"
            if (LowerCtx__is_irrefutable_pat(self, List_Pattern_get(ps, pi))) {
#line 1148 "src/proof_emit.tr"
                return true;
            }
#line 1149 "src/proof_emit.tr"
            pi = (pi + 1LL);
        }
#line 1150 "src/proof_emit.tr"
        return false;
    } else if (1) {
        __auto_type _ = _t20023;
        return false;
    }
}

__attribute__((hot)) void LowerCtx__lower_match_arms(LowerCtx* self, List_ptr* arms, long long idx, List_TrStr* out) {
#line 1154 "src/proof_emit.tr"
    if ((idx >= arms->len)) {
#line 1154 "src/proof_emit.tr"
        return;
    }
#line 1155 "src/proof_emit.tr"
    HirMatchArm* arm = ((HirMatchArm*)List_ptr_get(arms, idx));
#line 1156 "src/proof_emit.tr"
    if ((!LowerCtx__check_core_pat(self, arm->pat))) {
#line 1157 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("match pattern outside Tauraro.Core (only wildcard/bind/literal/or supported)", 76LL));
#line 1158 "src/proof_emit.tr"
        return;
    }
#line 1159 "src/proof_emit.tr"
    bool has_guard = (((unsigned long long)(arm->guard)) != ((unsigned long long)(0LL)));
#line 1160 "src/proof_emit.tr"
    if ((LowerCtx__is_irrefutable_pat(self, arm->pat) && (!has_guard))) {
#line 1161 "src/proof_emit.tr"
        long long abase = self->scope_vars->len;
#line 1162 "src/proof_emit.tr"
        TrStr bnm = LowerCtx__pat_bind_name(self, arm->pat);
#line 1163 "src/proof_emit.tr"
        if (((!_tr_str_eqv((bnm), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((bnm), (_tr_str_lit_len("_", 1LL)))))) {
#line 1164 "src/proof_emit.tr"
            long long bs = LowerCtx_bind_var(self, bnm, _tr_str_lit_len("int", 3LL), false);
#line 1165 "src/proof_emit.tr"
            ({ TrStr _at_t20024 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20024); _tr_str_release(_at_t20024); });
#line 1166 "src/proof_emit.tr"
            ({ __auto_type _ord_t20025 = (_ST_OWN()); List_i64_set(self->slot_state, bs, _ord_t20025); });
        }
#line 1167 "src/proof_emit.tr"
        LowerCtx_lower_stmts(self, arm->body->stmts, out);
#line 1168 "src/proof_emit.tr"
        if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1168 "src/proof_emit.tr"
            _tr_str_release(bnm);
            return;
        }
#line 1169 "src/proof_emit.tr"
        if ((!self->exited)) {
#line 1170 "src/proof_emit.tr"
            LowerCtx_close_scope(self, abase, out);
        } else {
#line 1172 "src/proof_emit.tr"
            while ((self->scope_vars->len > abase)) {
#line 1173 "src/proof_emit.tr"
                List_i64_pop(self->scope_vars);
            }
        }
#line 1174 "src/proof_emit.tr"
        _tr_str_release(bnm);
        return;
    }
#line 1175 "src/proof_emit.tr"
    long long cs = LowerCtx_alloc_tmp(self);
#line 1176 "src/proof_emit.tr"
    ({ TrStr _at_t20026 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20026); _tr_str_release(_at_t20026); });
#line 1177 "src/proof_emit.tr"
    ({ __auto_type _ord_t20027 = (_ST_OWN()); List_i64_set(self->slot_state, cs, _ord_t20027); });
#line 1178 "src/proof_emit.tr"
    if (has_guard) {
#line 1179 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, arm->guard, out);
#line 1180 "src/proof_emit.tr"
        if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1180 "src/proof_emit.tr"
            return;
        }
    }
#line 1181 "src/proof_emit.tr"
    List_i64* pre_sts = LowerCtx_snap_states(self);
#line 1182 "src/proof_emit.tr"
    List_i64* pre_lnds = LowerCtx_snap_lenders(self);
#line 1183 "src/proof_emit.tr"
    long long base = self->scope_vars->len;
#line 1184 "src/proof_emit.tr"
    bool pre_exit = self->exited;
#line 1185 "src/proof_emit.tr"
    List_TrStr* then_out = (void*)List_TrStr_new();
#line 1186 "src/proof_emit.tr"
    self->exited = false;
#line 1187 "src/proof_emit.tr"
    TrStr bnm2 = LowerCtx__pat_bind_name(self, arm->pat);
#line 1188 "src/proof_emit.tr"
    if (((!_tr_str_eqv((bnm2), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((bnm2), (_tr_str_lit_len("_", 1LL)))))) {
#line 1189 "src/proof_emit.tr"
        long long bs2 = LowerCtx_bind_var(self, bnm2, _tr_str_lit_len("int", 3LL), false);
#line 1190 "src/proof_emit.tr"
        ({ TrStr _at_t20031 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bs2)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, then_out, _at_t20031); _tr_str_release(_at_t20031); });
#line 1191 "src/proof_emit.tr"
        ({ __auto_type _ord_t20032 = (_ST_OWN()); List_i64_set(self->slot_state, bs2, _ord_t20032); });
    }
#line 1192 "src/proof_emit.tr"
    LowerCtx_lower_stmts(self, arm->body->stmts, then_out);
#line 1193 "src/proof_emit.tr"
    if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1193 "src/proof_emit.tr"
        List_i64_free(pre_sts);
        List_i64_free(pre_lnds);
        List_TrStr_free(then_out);
        _tr_str_release(bnm2);
        return;
    }
#line 1194 "src/proof_emit.tr"
    bool then_exited = self->exited;
#line 1195 "src/proof_emit.tr"
    if ((!then_exited)) {
#line 1196 "src/proof_emit.tr"
        LowerCtx_close_scope(self, base, then_out);
    } else {
#line 1198 "src/proof_emit.tr"
        while ((self->scope_vars->len > base)) {
#line 1199 "src/proof_emit.tr"
            List_i64_pop(self->scope_vars);
        }
    }
#line 1200 "src/proof_emit.tr"
    List_i64* then_sts = LowerCtx_snap_states(self);
#line 1201 "src/proof_emit.tr"
    List_i64* then_lnds = LowerCtx_snap_lenders(self);
#line 1202 "src/proof_emit.tr"
    LowerCtx_restore_snap(self, pre_sts, pre_lnds);
#line 1203 "src/proof_emit.tr"
    List_TrStr* else_out = (void*)List_TrStr_new();
#line 1204 "src/proof_emit.tr"
    self->exited = false;
#line 1205 "src/proof_emit.tr"
    LowerCtx__lower_match_arms(self, arms, (idx + 1LL), else_out);
#line 1206 "src/proof_emit.tr"
    if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1206 "src/proof_emit.tr"
        List_i64_free(pre_sts);
        List_i64_free(pre_lnds);
        List_TrStr_free(then_out);
        _tr_str_release(bnm2);
        List_i64_free(then_sts);
        List_i64_free(then_lnds);
        List_TrStr_free(else_out);
        return;
    }
#line 1207 "src/proof_emit.tr"
    bool else_exited = self->exited;
#line 1208 "src/proof_emit.tr"
    if ((!else_exited)) {
#line 1209 "src/proof_emit.tr"
        LowerCtx_close_scope(self, base, else_out);
    } else {
#line 1211 "src/proof_emit.tr"
        while ((self->scope_vars->len > base)) {
#line 1212 "src/proof_emit.tr"
            List_i64_pop(self->scope_vars);
        }
    }
#line 1213 "src/proof_emit.tr"
    List_i64* else_sts = LowerCtx_snap_states(self);
#line 1214 "src/proof_emit.tr"
    List_i64* else_lnds = LowerCtx_snap_lenders(self);
#line 1215 "src/proof_emit.tr"
    StringBuilder* sb = StringBuilder_init(64LL);
#line 1216 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("ite ", 4LL));
#line 1217 "src/proof_emit.tr"
    ({ TrStr _sbt_t20038 = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); StringBuilder_append(sb, _sbt_t20038); _tr_str_release(_sbt_t20038); });
#line 1218 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len(" [", 2LL));
#line 1219 "src/proof_emit.tr"
    long long ti = 0LL;
#line 1220 "src/proof_emit.tr"
    while ((ti < then_out->len)) {
#line 1221 "src/proof_emit.tr"
        if ((ti > 0LL)) {
#line 1221 "src/proof_emit.tr"
            StringBuilder_append(sb, _tr_str_lit_len(", ", 2LL));
        }
#line 1222 "src/proof_emit.tr"
        ({ TrStr _sbt_t20039 = (List_TrStr_get(then_out, ti)); StringBuilder_append(sb, _sbt_t20039); _tr_str_release(_sbt_t20039); });
#line 1223 "src/proof_emit.tr"
        ti = (ti + 1LL);
    }
#line 1224 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("] [", 3LL));
#line 1225 "src/proof_emit.tr"
    long long ei = 0LL;
#line 1226 "src/proof_emit.tr"
    while ((ei < else_out->len)) {
#line 1227 "src/proof_emit.tr"
        if ((ei > 0LL)) {
#line 1227 "src/proof_emit.tr"
            StringBuilder_append(sb, _tr_str_lit_len(", ", 2LL));
        }
#line 1228 "src/proof_emit.tr"
        ({ TrStr _sbt_t20040 = (List_TrStr_get(else_out, ei)); StringBuilder_append(sb, _sbt_t20040); _tr_str_release(_sbt_t20040); });
#line 1229 "src/proof_emit.tr"
        ei = (ei + 1LL);
    }
#line 1230 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 1231 "src/proof_emit.tr"
    ({ StringObj* _uf_t20041 = (StringBuilder_to_string(sb)); TrStr _at_t20042 = (StringObj_as_str(_uf_t20041)); LowerCtx_emit_stmt(self, out, _at_t20042); _tr_str_release(_at_t20042); { if (_uf_t20041) { if (_uf_t20041->data) _tr_free(_uf_t20041->data); _tr_free(_uf_t20041); } } });
#line 1232 "src/proof_emit.tr"
    self->exited = pre_exit;
#line 1233 "src/proof_emit.tr"
    if ((then_exited && else_exited)) {
#line 1234 "src/proof_emit.tr"
        self->exited = true;
    } else if (then_exited) {
#line 1236 "src/proof_emit.tr"
        LowerCtx_restore_snap(self, else_sts, else_lnds);
#line 1237 "src/proof_emit.tr"
        LowerCtx_drop_if_tmp(self, cs, true, out);
    } else if (else_exited) {
#line 1239 "src/proof_emit.tr"
        LowerCtx_restore_snap(self, then_sts, then_lnds);
#line 1240 "src/proof_emit.tr"
        LowerCtx_drop_if_tmp(self, cs, true, out);
    } else {
#line 1242 "src/proof_emit.tr"
        long long ji = 0LL;
#line 1243 "src/proof_emit.tr"
        while ((ji < self->slot_state->len)) {
#line 1244 "src/proof_emit.tr"
            long long a = (((ji < then_sts->len)) ? (({
#line 1244 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(then_sts, ji));
_dores;
})) : (({
#line 1244 "src/proof_emit.tr"
__auto_type _dores = (_ST_NONE());
_dores;
})));
#line 1245 "src/proof_emit.tr"
            long long b = (((ji < else_sts->len)) ? (({
#line 1245 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(else_sts, ji));
_dores;
})) : (({
#line 1245 "src/proof_emit.tr"
__auto_type _dores = (_ST_NONE());
_dores;
})));
#line 1246 "src/proof_emit.tr"
            long long al = (((ji < then_lnds->len)) ? (({
#line 1246 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(then_lnds, ji));
_dores;
})) : (({
#line 1246 "src/proof_emit.tr"
__auto_type _dores = ((-1LL));
_dores;
})));
#line 1247 "src/proof_emit.tr"
            long long bl = (((ji < else_lnds->len)) ? (({
#line 1247 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(else_lnds, ji));
_dores;
})) : (({
#line 1247 "src/proof_emit.tr"
__auto_type _dores = ((-1LL));
_dores;
})));
#line 1248 "src/proof_emit.tr"
            if (((a == b) && ((a != _ST_BOR()) || (al == bl)))) {
#line 1249 "src/proof_emit.tr"
                List_i64_set(self->slot_state, ji, a);
#line 1250 "src/proof_emit.tr"
                List_i64_set(self->slot_lender, ji, al);
            } else if (((((a == _ST_OWN()) || (a == _ST_NONE())) || (a == _ST_MAY())) && (((b == _ST_OWN()) || (b == _ST_NONE())) || (b == _ST_MAY())))) {
#line 1252 "src/proof_emit.tr"
                ({ __auto_type _ord_t20043 = (_ST_MAY()); List_i64_set(self->slot_state, ji, _ord_t20043); });
#line 1253 "src/proof_emit.tr"
                List_i64_set(self->slot_lender, ji, (-1LL));
            } else {
#line 1255 "src/proof_emit.tr"
                LowerCtx_fail(self, _tr_str_lit_len("incompatible borrow states across 'match' arm join", 50LL));
#line 1256 "src/proof_emit.tr"
                List_i64_free(pre_sts);
                List_i64_free(pre_lnds);
                List_TrStr_free(then_out);
                _tr_str_release(bnm2);
                List_i64_free(then_sts);
                List_i64_free(then_lnds);
                List_TrStr_free(else_out);
                List_i64_free(else_sts);
                List_i64_free(else_lnds);
                StringBuilder__tr_fn_free(sb);
                return;
            }
#line 1257 "src/proof_emit.tr"
            ji = (ji + 1LL);
        }
#line 1258 "src/proof_emit.tr"
        LowerCtx_drop_if_tmp(self, cs, true, out);
    }
    List_i64_free(pre_sts);
    List_i64_free(pre_lnds);
    List_TrStr_free(then_out);
    _tr_str_release(bnm2);
    List_i64_free(then_sts);
    List_i64_free(then_lnds);
    List_TrStr_free(else_out);
    List_i64_free(else_sts);
    List_i64_free(else_lnds);
    StringBuilder__tr_fn_free(sb);
}

__attribute__((hot)) bool LowerCtx__is_range_iter(LowerCtx* self, HirExpr* it) {
#line 1261 "src/proof_emit.tr"
    if ((((unsigned long long)(it)) == ((unsigned long long)(0LL)))) {
#line 1261 "src/proof_emit.tr"
        return false;
    }
#line 1262 "src/proof_emit.tr"
    __auto_type _t20044 = _TR_PTR_DEREF(it);
    if (_t20044.tag == HirExpr_ERange) {
        return true;
    } else if (_t20044.tag == HirExpr_ECall) {
        __auto_type callee = _t20044.data.ECall.callee;
#line 1265 "src/proof_emit.tr"
        __auto_type _t20045 = _TR_PTR_DEREF(callee);
        if (_t20045.tag == HirExpr_EIdent) {
            __auto_type nm = _t20045.data.EIdent.name;
            bool _trret3347 = _tr_str_eqv((nm), (_tr_str_lit_len("range", 5LL)));
            return _trret3347;
        } else if (1) {
            __auto_type _ = _t20045;
            return false;
        }
    } else if (1) {
        __auto_type _ = _t20044;
        return false;
    }
}

__attribute__((hot)) void LowerCtx_lower_stmts(LowerCtx* self, List_ptr* stmts, List_TrStr* out) {
#line 1271 "src/proof_emit.tr"
    long long i = 0LL;
#line 1272 "src/proof_emit.tr"
    while ((i < stmts->len)) {
#line 1273 "src/proof_emit.tr"
        if (((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))) || self->exited)) {
#line 1274 "src/proof_emit.tr"
            return;
        }
#line 1275 "src/proof_emit.tr"
        LowerCtx_lower_stmt(self, ((HirStmt*)List_ptr_get(stmts, i)), stmts, (i + 1LL), out);
#line 1276 "src/proof_emit.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void LowerCtx_lower_stmt(LowerCtx* self, HirStmt* sp, List_ptr* stmts, long long next_idx, List_TrStr* out) {
#line 1279 "src/proof_emit.tr"
    if ((((unsigned long long)(sp)) == ((unsigned long long)(0LL)))) {
#line 1279 "src/proof_emit.tr"
        return;
    }
#line 1280 "src/proof_emit.tr"
    __auto_type _t20046 = _TR_PTR_DEREF(sp);
    if (_t20046.tag == HirStmt_SPass) {
        /* pass */
    } else if (_t20046.tag == HirStmt_SLineMarker) {
        __auto_type _ = _t20046.data.SLineMarker.n;
        /* pass */
    } else if (_t20046.tag == HirStmt_SLet) {
        __auto_type name = _t20046.data.SLet.name;
__auto_type ownership = _t20046.data.SLet.ownership;
__auto_type ty = _t20046.data.SLet.ty;
__auto_type val = _t20046.data.SLet.val;
#line 1284 "src/proof_emit.tr"
        if (({ TrStr _apt_t20047 = _tr_str_retain(ty->name); __auto_type _wr = (_is_unsupported_ty_name(_apt_t20047)); _tr_str_release(_apt_t20047); _wr; })) {
#line 1285 "src/proof_emit.tr"
            ({ TrStr _at_t20048 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("type '", 6LL)), (ty->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' for local '", 13LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20048); _tr_str_release(_at_t20048); });
#line 1286 "src/proof_emit.tr"
            return;
        }
#line 1287 "src/proof_emit.tr"
        bool want_bor = ((ty->is_borrow || (ownership.tag == Ownership_make_Shared().tag)) || _has_str(self->proven_borrows, name));
#line 1288 "src/proof_emit.tr"
        TrStr val_cls = _expr_cls_name(val);
#line 1289 "src/proof_emit.tr"
        if (_tr_str_eqv((val_cls), (_tr_str_lit_len("", 0LL)))) {
#line 1289 "src/proof_emit.tr"
            TrStr _strtmp_t20049 = _tr_str_retain(ty->name);
            _tr_str_release(val_cls);
            val_cls = _strtmp_t20049;
        }
#line 1290 "src/proof_emit.tr"
        long long slot = LowerCtx_bind_var(self, name, val_cls, false);
#line 1291 "src/proof_emit.tr"
        long long old_st = List_i64_get(self->slot_state, slot);
#line 1292 "src/proof_emit.tr"
        if ((old_st == _ST_OWN())) {
#line 1293 "src/proof_emit.tr"
            LowerCtx_close_borrows_of(self, slot, out, stmts, next_idx);
#line 1294 "src/proof_emit.tr"
            if (LowerCtx_has_borrow_of(self, slot)) {
#line 1295 "src/proof_emit.tr"
                ({ TrStr _at_t20050 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot rebind '", 15LL)), (name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' while borrowed ([B-1])", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20050); _tr_str_release(_at_t20050); });
#line 1296 "src/proof_emit.tr"
                _tr_str_release(val_cls);
                return;
            }
#line 1297 "src/proof_emit.tr"
            ({ TrStr _at_t20051 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(slot)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20051); _tr_str_release(_at_t20051); });
#line 1298 "src/proof_emit.tr"
            ({ __auto_type _ord_t20052 = (_ST_NONE()); List_i64_set(self->slot_state, slot, _ord_t20052); });
        } else if ((old_st == _ST_MAY())) {
#line 1300 "src/proof_emit.tr"
            LowerCtx_close_borrows_of(self, slot, out, stmts, next_idx);
#line 1301 "src/proof_emit.tr"
            ({ TrStr _at_t20053 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(slot)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dropf ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20053); _tr_str_release(_at_t20053); });
#line 1302 "src/proof_emit.tr"
            ({ __auto_type _ord_t20054 = (_ST_NONE()); List_i64_set(self->slot_state, slot, _ord_t20054); });
        } else if ((old_st == _ST_BOR())) {
#line 1304 "src/proof_emit.tr"
            ({ TrStr _at_t20055 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(slot)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20055); _tr_str_release(_at_t20055); });
#line 1305 "src/proof_emit.tr"
            ({ __auto_type _ord_t20056 = (_ST_NONE()); List_i64_set(self->slot_state, slot, _ord_t20056); });
#line 1306 "src/proof_emit.tr"
            List_i64_set(self->slot_lender, slot, (-1LL));
        }
#line 1307 "src/proof_emit.tr"
        LowerCtx_lower_expr_into(self, slot, val, want_bor, out, stmts, next_idx, want_bor);
        _tr_str_release(val_cls);
    } else if (_t20046.tag == HirStmt_SAssign) {
        __auto_type tgt = _t20046.data.SAssign.target;
__auto_type val = _t20046.data.SAssign.val;
#line 1309 "src/proof_emit.tr"
        __auto_type _t20057 = _TR_PTR_DEREF(tgt);
        if (_t20057.tag == HirExpr_EIdent) {
            __auto_type nm = _t20057.data.EIdent.name;
#line 1311 "src/proof_emit.tr"
            long long s = LowerCtx_find_var(self, nm);
#line 1312 "src/proof_emit.tr"
            if ((s < 0LL)) {
#line 1313 "src/proof_emit.tr"
                ({ TrStr _at_t20058 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("assignment to unknown variable '", 32LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20058); _tr_str_release(_at_t20058); });
#line 1314 "src/proof_emit.tr"
                return;
            }
#line 1315 "src/proof_emit.tr"
            long long st = List_i64_get(self->slot_state, s);
#line 1316 "src/proof_emit.tr"
            if ((st == _ST_PAR())) {
#line 1317 "src/proof_emit.tr"
                ({ TrStr _at_t20059 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot reassign borrowed parameter '", 36LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20059); _tr_str_release(_at_t20059); });
#line 1318 "src/proof_emit.tr"
                return;
            }
#line 1319 "src/proof_emit.tr"
            if (((_expr_uses(val, nm) || (st == _ST_OWN())) || (st == _ST_MAY()))) {
#line 1320 "src/proof_emit.tr"
                long long t = LowerCtx_eval_expr_into_new(self, val, out, stmts, next_idx, false);
#line 1321 "src/proof_emit.tr"
                if (((t < 0LL) || (!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))))) {
#line 1321 "src/proof_emit.tr"
                    return;
                }
#line 1322 "src/proof_emit.tr"
                LowerCtx_close_borrows_of(self, s, out, stmts, next_idx);
#line 1323 "src/proof_emit.tr"
                if (LowerCtx_has_borrow_of(self, s)) {
#line 1324 "src/proof_emit.tr"
                    ({ TrStr _at_t20060 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot overwrite '", 18LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' while borrowed ([B-1])", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20060); _tr_str_release(_at_t20060); });
#line 1325 "src/proof_emit.tr"
                    return;
                }
#line 1326 "src/proof_emit.tr"
                if (({ __auto_type _ord_t20061 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t20061 == _ST_OWN())); _wr; })) {
#line 1327 "src/proof_emit.tr"
                    ({ TrStr _at_t20062 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20062); _tr_str_release(_at_t20062); });
#line 1328 "src/proof_emit.tr"
                    ({ __auto_type _ord_t20063 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20063); });
                } else if (({ __auto_type _ord_t20064 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t20064 == _ST_MAY())); _wr; })) {
#line 1330 "src/proof_emit.tr"
                    ({ TrStr _at_t20065 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dropf ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20065); _tr_str_release(_at_t20065); });
#line 1331 "src/proof_emit.tr"
                    ({ __auto_type _ord_t20066 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20066); });
                } else if (({ __auto_type _ord_t20067 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t20067 == _ST_BOR())); _wr; })) {
#line 1333 "src/proof_emit.tr"
                    ({ TrStr _at_t20068 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20068); _tr_str_release(_at_t20068); });
#line 1334 "src/proof_emit.tr"
                    ({ __auto_type _ord_t20069 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20069); });
#line 1335 "src/proof_emit.tr"
                    List_i64_set(self->slot_lender, s, (-1LL));
                }
#line 1336 "src/proof_emit.tr"
                ({ __auto_type _ord_t20070 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("mov ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20071 = (({ TrStr _tr_cl = (_ord_t20070); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20071); _tr_str_release(_at_t20071); });
#line 1337 "src/proof_emit.tr"
                ({ __auto_type _ord_t20072 = (_ST_NONE()); List_i64_set(self->slot_state, t, _ord_t20072); });
#line 1338 "src/proof_emit.tr"
                ({ __auto_type _ord_t20073 = (_ST_OWN()); List_i64_set(self->slot_state, s, _ord_t20073); });
            } else {
#line 1340 "src/proof_emit.tr"
                if ((st == _ST_BOR())) {
#line 1341 "src/proof_emit.tr"
                    ({ TrStr _at_t20074 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20074); _tr_str_release(_at_t20074); });
#line 1342 "src/proof_emit.tr"
                    ({ __auto_type _ord_t20075 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20075); });
#line 1343 "src/proof_emit.tr"
                    List_i64_set(self->slot_lender, s, (-1LL));
                }
#line 1344 "src/proof_emit.tr"
                LowerCtx_lower_expr_into(self, s, val, false, out, stmts, next_idx, false);
            }
        } else if (_t20057.tag == HirExpr_EPropAccess) {
            __auto_type obj = _t20057.data.EPropAccess.obj;
__auto_type prop = _t20057.data.EPropAccess.prop;
#line 1346 "src/proof_emit.tr"
            __auto_type _t20076 = _TR_PTR_DEREF(obj);
            if (_t20076.tag == HirExpr_EIdent) {
                __auto_type onm = _t20076.data.EIdent.name;
#line 1348 "src/proof_emit.tr"
                long long os = LowerCtx_find_var(self, onm);
#line 1349 "src/proof_emit.tr"
                if ((os < 0LL)) {
#line 1350 "src/proof_emit.tr"
                    ({ TrStr _at_t20077 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("field write on unknown variable '", 33LL)), (onm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20077); _tr_str_release(_at_t20077); });
#line 1351 "src/proof_emit.tr"
                    return;
                }
#line 1352 "src/proof_emit.tr"
                if (({ __auto_type _ord_t20078 = (List_i64_get(self->slot_state, os)); __auto_type _wr = ((_ord_t20078 != _ST_OWN())); _wr; })) {
#line 1353 "src/proof_emit.tr"
                    ({ TrStr _at_t20079 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("field write on non-owned variable '", 35LL)), (onm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' (outside Core.write/store)", 28LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20079); _tr_str_release(_at_t20079); });
#line 1354 "src/proof_emit.tr"
                    return;
                }
#line 1355 "src/proof_emit.tr"
                LowerCtx_close_borrows_of(self, os, out, stmts, next_idx);
#line 1356 "src/proof_emit.tr"
                if (LowerCtx_has_borrow_of(self, os)) {
#line 1357 "src/proof_emit.tr"
                    ({ TrStr _at_t20080 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot mutate '", 15LL)), (onm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (prop)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' while borrowed ([B-1])", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20080); _tr_str_release(_at_t20080); });
#line 1358 "src/proof_emit.tr"
                    return;
                }
#line 1359 "src/proof_emit.tr"
                long long ci = ({ TrStr _at_t20081 = (LowerCtx_resolve_obj_cls(self, obj)); __auto_type _wr = (LowerCtx_find_cls(self, _at_t20081)); _tr_str_release(_at_t20081); _wr; });
#line 1360 "src/proof_emit.tr"
                bool is_own_fld = ((ci >= 0LL) && ({ TrStr _cmpa_t20082 = (List_TrStr_get(self->cls_own_fld, ci)); TrStr _cmpb_t20083 = (prop); _Bool _cmpr_t20084 = _tr_str_eqv(_cmpa_t20082, _cmpb_t20083); _tr_str_release(_cmpa_t20082); _cmpr_t20084; }));
#line 1361 "src/proof_emit.tr"
                if (is_own_fld) {
#line 1362 "src/proof_emit.tr"
                    self->has_store = true;
#line 1363 "src/proof_emit.tr"
                    bool moved = false;
#line 1364 "src/proof_emit.tr"
                    __auto_type _t20085 = _TR_PTR_DEREF(val);
                    if (_t20085.tag == HirExpr_EIdent) {
                        __auto_type vnm = _t20085.data.EIdent.name;
__auto_type is_mv = _t20085.data.EIdent.is_move;
#line 1366 "src/proof_emit.tr"
                        long long vs = LowerCtx_find_var(self, vnm);
#line 1367 "src/proof_emit.tr"
                        if ((((((vs >= 0LL) && ({ __auto_type _ord_t20086 = (List_i64_get(self->slot_state, vs)); __auto_type _wr = ((_ord_t20086 == _ST_OWN())); _wr; })) && (vs != os)) && (self->loop_depth == 0LL)) && (is_mv || (!_stmts_use(stmts, next_idx, vnm))))) {
#line 1368 "src/proof_emit.tr"
                            LowerCtx_close_borrows_of(self, vs, out, stmts, next_idx);
#line 1369 "src/proof_emit.tr"
                            if ((!LowerCtx_has_borrow_of(self, vs))) {
#line 1370 "src/proof_emit.tr"
                                ({ __auto_type _ord_t20087 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(os)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("store ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20088 = (({ TrStr _tr_cl = (_ord_t20087); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(vs)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20088); _tr_str_release(_at_t20088); });
#line 1371 "src/proof_emit.tr"
                                ({ __auto_type _ord_t20089 = (_ST_NONE()); List_i64_set(self->slot_state, vs, _ord_t20089); });
#line 1372 "src/proof_emit.tr"
                                moved = true;
                            }
                        }
                    } else if (1) {
                        __auto_type _ = _t20085;
                        /* pass */
                    }
#line 1374 "src/proof_emit.tr"
                    if ((!moved)) {
#line 1375 "src/proof_emit.tr"
                        long long t = LowerCtx_eval_expr_into_new(self, val, out, stmts, next_idx, false);
#line 1376 "src/proof_emit.tr"
                        if (((t < 0LL) || (!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))))) {
#line 1376 "src/proof_emit.tr"
                            return;
                        }
#line 1377 "src/proof_emit.tr"
                        ({ __auto_type _ord_t20090 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(os)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("store ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20091 = (({ TrStr _tr_cl = (_ord_t20090); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20091); _tr_str_release(_at_t20091); });
#line 1378 "src/proof_emit.tr"
                        ({ __auto_type _ord_t20092 = (_ST_NONE()); List_i64_set(self->slot_state, t, _ord_t20092); });
                    }
                } else {
#line 1380 "src/proof_emit.tr"
                    long long wval = 0LL;
#line 1381 "src/proof_emit.tr"
                    __auto_type _t20093 = _TR_PTR_DEREF(val);
                    if (_t20093.tag == HirExpr_ELitInt) {
                        __auto_type iv = _t20093.data.ELitInt.val;
#line 1383 "src/proof_emit.tr"
                        if ((iv >= 0LL)) {
#line 1383 "src/proof_emit.tr"
                            wval = iv;
                        }
                    } else if (_t20093.tag == HirExpr_ELitBool) {
                        __auto_type bv = _t20093.data.ELitBool.val;
#line 1385 "src/proof_emit.tr"
                        wval = ((bv) ? (({
#line 1385 "src/proof_emit.tr"
__auto_type _dores = (1LL);
_dores;
})) : (({
#line 1385 "src/proof_emit.tr"
__auto_type _dores = (0LL);
_dores;
})));
                    } else if (1) {
                        __auto_type _ = _t20093;
#line 1387 "src/proof_emit.tr"
                        LowerCtx_emit_read_uses(self, val, out);
                    }
#line 1388 "src/proof_emit.tr"
                    if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1388 "src/proof_emit.tr"
                        return;
                    }
#line 1389 "src/proof_emit.tr"
                    ({ __auto_type _ord_t20094 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(os)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("write ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20095 = (({ TrStr _tr_cl = (_ord_t20094); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(wval)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20095); _tr_str_release(_at_t20095); });
                }
            } else if (1) {
                __auto_type _ = _t20076;
#line 1391 "src/proof_emit.tr"
                LowerCtx_fail(self, _tr_str_lit_len("nested field assignment is outside Tauraro.Core", 47LL));
            }
        } else if (1) {
            __auto_type _ = _t20057;
#line 1393 "src/proof_emit.tr"
            LowerCtx_fail(self, _tr_str_lit_len("assignment target is outside Tauraro.Core", 41LL));
        }
    } else if (_t20046.tag == HirStmt_SExpr) {
        __auto_type e = _t20046.data.SExpr.expr;
#line 1395 "src/proof_emit.tr"
        __auto_type _t20096 = _TR_PTR_DEREF(e);
        if (_t20096.tag == HirExpr_ECall) {
            __auto_type callee = _t20096.data.ECall.callee;
__auto_type args = _t20096.data.ECall.args;
#line 1397 "src/proof_emit.tr"
            __auto_type _t20097 = _TR_PTR_DEREF(callee);
            if (_t20097.tag == HirExpr_EIdent) {
                __auto_type cn = _t20097.data.EIdent.name;
#line 1399 "src/proof_emit.tr"
                if (_tr_str_eqv((cn), (_tr_str_lit_len("print", 5LL)))) {
#line 1400 "src/proof_emit.tr"
                    long long pi = 0LL;
#line 1401 "src/proof_emit.tr"
                    while ((pi < args->len)) {
#line 1402 "src/proof_emit.tr"
                        HirExpr* ae = ((HirExpr*)List_ptr_get(args, pi));
#line 1403 "src/proof_emit.tr"
                        bool direct = false;
#line 1404 "src/proof_emit.tr"
                        __auto_type _t20098 = _TR_PTR_DEREF(ae);
                        if (_t20098.tag == HirExpr_EIdent) {
                            __auto_type an = _t20098.data.EIdent.name;
#line 1406 "src/proof_emit.tr"
                            long long s = LowerCtx_find_var(self, an);
#line 1407 "src/proof_emit.tr"
                            if (((s >= 0LL) && LowerCtx_is_usable(self, s))) {
#line 1408 "src/proof_emit.tr"
                                ({ TrStr _at_t20099 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("print ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20099); _tr_str_release(_at_t20099); });
#line 1409 "src/proof_emit.tr"
                                direct = true;
                            }
                        } else if (1) {
                            __auto_type _ = _t20098;
                            /* pass */
                        }
#line 1411 "src/proof_emit.tr"
                        if ((!direct)) {
#line 1412 "src/proof_emit.tr"
                            long long t = LowerCtx_eval_expr_into_new(self, ae, out, stmts, next_idx, false);
#line 1413 "src/proof_emit.tr"
                            if (((t < 0LL) || (!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))))) {
#line 1413 "src/proof_emit.tr"
                                return;
                            }
#line 1414 "src/proof_emit.tr"
                            ({ TrStr _at_t20100 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("print ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20100); _tr_str_release(_at_t20100); });
#line 1415 "src/proof_emit.tr"
                            ({ TrStr _at_t20101 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20101); _tr_str_release(_at_t20101); });
#line 1416 "src/proof_emit.tr"
                            ({ __auto_type _ord_t20102 = (_ST_NONE()); List_i64_set(self->slot_state, t, _ord_t20102); });
                        }
#line 1417 "src/proof_emit.tr"
                        pi = (pi + 1LL);
                    }
                } else {
#line 1419 "src/proof_emit.tr"
                    long long t = LowerCtx_alloc_tmp(self);
#line 1420 "src/proof_emit.tr"
                    if (LowerCtx_lower_call_into(self, t, cn, args, out, stmts, next_idx)) {
#line 1421 "src/proof_emit.tr"
                        ({ TrStr _at_t20103 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20103); _tr_str_release(_at_t20103); });
#line 1422 "src/proof_emit.tr"
                        ({ __auto_type _ord_t20104 = (_ST_NONE()); List_i64_set(self->slot_state, t, _ord_t20104); });
                    }
                }
            } else if (1) {
                __auto_type _ = _t20097;
#line 1424 "src/proof_emit.tr"
                LowerCtx_fail(self, _tr_str_lit_len("indirect/higher-order call is outside Tauraro.Core", 50LL));
            }
        } else if (_t20096.tag == HirExpr_EMethodCall) {
            __auto_type obj = _t20096.data.EMethodCall.obj;
__auto_type m = _t20096.data.EMethodCall.method;
__auto_type args = _t20096.data.EMethodCall.args;
#line 1426 "src/proof_emit.tr"
            if ((_tr_str_eqv((m), (_tr_str_lit_len("free", 4LL))) && (args->len == 0LL))) {
#line 1427 "src/proof_emit.tr"
                __auto_type _t20105 = _TR_PTR_DEREF(obj);
                if (_t20105.tag == HirExpr_EIdent) {
                    __auto_type nm = _t20105.data.EIdent.name;
#line 1429 "src/proof_emit.tr"
                    long long s = LowerCtx_find_var(self, nm);
#line 1430 "src/proof_emit.tr"
                    if (((s >= 0LL) && ({ __auto_type _ord_t20106 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t20106 == _ST_OWN())); _wr; }))) {
#line 1431 "src/proof_emit.tr"
                        LowerCtx_close_borrows_of(self, s, out, stmts, next_idx);
#line 1432 "src/proof_emit.tr"
                        if (LowerCtx_has_borrow_of(self, s)) {
#line 1433 "src/proof_emit.tr"
                            ({ TrStr _at_t20107 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot free '", 13LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' while borrowed ([B-1])", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20107); _tr_str_release(_at_t20107); });
#line 1434 "src/proof_emit.tr"
                            return;
                        }
#line 1435 "src/proof_emit.tr"
                        ({ TrStr _at_t20108 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20108); _tr_str_release(_at_t20108); });
#line 1436 "src/proof_emit.tr"
                        ({ __auto_type _ord_t20109 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20109); });
                    }
                } else if (1) {
                    __auto_type _ = _t20105;
#line 1438 "src/proof_emit.tr"
                    LowerCtx_fail(self, _tr_str_lit_len("method call '.free()' on non-local is outside Tauraro.Core", 58LL));
                }
            } else {
#line 1440 "src/proof_emit.tr"
                ({ TrStr _at_t20110 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("method call '.", 14LL)), (m))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("()' is outside Tauraro.Core", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20110); _tr_str_release(_at_t20110); });
            }
        } else if (1) {
            __auto_type _ = _t20096;
#line 1442 "src/proof_emit.tr"
            LowerCtx_emit_read_uses(self, e, out);
        }
    } else if (_t20046.tag == HirStmt_SAutoDrop) {
        __auto_type nm = _t20046.data.SAutoDrop.name;
#line 1444 "src/proof_emit.tr"
        long long s = LowerCtx_find_var(self, nm);
#line 1445 "src/proof_emit.tr"
        if ((s < 0LL)) {
#line 1445 "src/proof_emit.tr"
            return;
        }
#line 1446 "src/proof_emit.tr"
        long long st = List_i64_get(self->slot_state, s);
#line 1447 "src/proof_emit.tr"
        if ((st == _ST_OWN())) {
#line 1448 "src/proof_emit.tr"
            LowerCtx_close_borrows_of(self, s, out, stmts, next_idx);
#line 1449 "src/proof_emit.tr"
            if ((!LowerCtx_has_borrow_of(self, s))) {
#line 1450 "src/proof_emit.tr"
                ({ TrStr _at_t20111 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20111); _tr_str_release(_at_t20111); });
#line 1451 "src/proof_emit.tr"
                ({ __auto_type _ord_t20112 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20112); });
            }
        } else if ((st == _ST_MAY())) {
#line 1453 "src/proof_emit.tr"
            LowerCtx_close_borrows_of(self, s, out, stmts, next_idx);
#line 1454 "src/proof_emit.tr"
            ({ TrStr _at_t20113 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dropf ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20113); _tr_str_release(_at_t20113); });
#line 1455 "src/proof_emit.tr"
            ({ __auto_type _ord_t20114 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20114); });
        } else if ((st == _ST_BOR())) {
#line 1457 "src/proof_emit.tr"
            ({ TrStr _at_t20115 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20115); _tr_str_release(_at_t20115); });
#line 1458 "src/proof_emit.tr"
            ({ __auto_type _ord_t20116 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20116); });
#line 1459 "src/proof_emit.tr"
            List_i64_set(self->slot_lender, s, (-1LL));
        }
    } else if (_t20046.tag == HirStmt_SFree) {
        __auto_type nm = _t20046.data.SFree.name;
#line 1461 "src/proof_emit.tr"
        long long s = LowerCtx_find_var(self, nm);
#line 1462 "src/proof_emit.tr"
        if ((s < 0LL)) {
#line 1462 "src/proof_emit.tr"
            return;
        }
#line 1463 "src/proof_emit.tr"
        long long st = List_i64_get(self->slot_state, s);
#line 1464 "src/proof_emit.tr"
        if ((st == _ST_OWN())) {
#line 1465 "src/proof_emit.tr"
            LowerCtx_close_borrows_of(self, s, out, stmts, next_idx);
#line 1466 "src/proof_emit.tr"
            if (LowerCtx_has_borrow_of(self, s)) {
#line 1467 "src/proof_emit.tr"
                ({ TrStr _at_t20117 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot free '", 13LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' while borrowed ([B-1])", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20117); _tr_str_release(_at_t20117); });
#line 1468 "src/proof_emit.tr"
                return;
            }
#line 1469 "src/proof_emit.tr"
            ({ TrStr _at_t20118 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20118); _tr_str_release(_at_t20118); });
#line 1470 "src/proof_emit.tr"
            ({ __auto_type _ord_t20119 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20119); });
        } else if ((st == _ST_MAY())) {
#line 1472 "src/proof_emit.tr"
            ({ TrStr _at_t20120 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dropf ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20120); _tr_str_release(_at_t20120); });
#line 1473 "src/proof_emit.tr"
            ({ __auto_type _ord_t20121 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20121); });
        }
    } else if (_t20046.tag == HirStmt_SIf) {
        __auto_type cond = _t20046.data.SIf.cond;
__auto_type then_b = _t20046.data.SIf.then_b;
__auto_type else_b = _t20046.data.SIf.else_b;
#line 1475 "src/proof_emit.tr"
        bool c_is_tmp = (!LowerCtx_is_ident_cond(self, cond));
#line 1476 "src/proof_emit.tr"
        long long cs = LowerCtx_lower_cond(self, cond, out, stmts, next_idx);
#line 1477 "src/proof_emit.tr"
        if (((cs < 0LL) || (!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))))) {
#line 1477 "src/proof_emit.tr"
            return;
        }
#line 1478 "src/proof_emit.tr"
        List_i64* pre_sts = LowerCtx_snap_states(self);
#line 1479 "src/proof_emit.tr"
        List_i64* pre_lnds = LowerCtx_snap_lenders(self);
#line 1480 "src/proof_emit.tr"
        long long base = self->scope_vars->len;
#line 1481 "src/proof_emit.tr"
        bool pre_exit = self->exited;
#line 1482 "src/proof_emit.tr"
        List_TrStr* then_out = (void*)List_TrStr_new();
#line 1483 "src/proof_emit.tr"
        self->exited = false;
#line 1484 "src/proof_emit.tr"
        LowerCtx_lower_stmts(self, then_b->stmts, then_out);
#line 1485 "src/proof_emit.tr"
        if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1485 "src/proof_emit.tr"
            List_i64_free(pre_sts);
            List_i64_free(pre_lnds);
            List_TrStr_free(then_out);
            return;
        }
#line 1486 "src/proof_emit.tr"
        bool then_exited = self->exited;
#line 1487 "src/proof_emit.tr"
        if ((!then_exited)) {
#line 1488 "src/proof_emit.tr"
            LowerCtx_close_scope(self, base, then_out);
        } else {
#line 1490 "src/proof_emit.tr"
            while ((self->scope_vars->len > base)) {
#line 1491 "src/proof_emit.tr"
                List_i64_pop(self->scope_vars);
            }
        }
#line 1492 "src/proof_emit.tr"
        List_i64* then_sts = LowerCtx_snap_states(self);
#line 1493 "src/proof_emit.tr"
        List_i64* then_lnds = LowerCtx_snap_lenders(self);
#line 1494 "src/proof_emit.tr"
        LowerCtx_restore_snap(self, pre_sts, pre_lnds);
#line 1495 "src/proof_emit.tr"
        List_TrStr* else_out = (void*)List_TrStr_new();
#line 1496 "src/proof_emit.tr"
        self->exited = false;
#line 1497 "src/proof_emit.tr"
        LowerCtx_lower_stmts(self, else_b->stmts, else_out);
#line 1498 "src/proof_emit.tr"
        if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1498 "src/proof_emit.tr"
            List_i64_free(pre_sts);
            List_i64_free(pre_lnds);
            List_TrStr_free(then_out);
            List_i64_free(then_sts);
            List_i64_free(then_lnds);
            List_TrStr_free(else_out);
            return;
        }
#line 1499 "src/proof_emit.tr"
        bool else_exited = self->exited;
#line 1500 "src/proof_emit.tr"
        if ((!else_exited)) {
#line 1501 "src/proof_emit.tr"
            LowerCtx_close_scope(self, base, else_out);
        } else {
#line 1503 "src/proof_emit.tr"
            while ((self->scope_vars->len > base)) {
#line 1504 "src/proof_emit.tr"
                List_i64_pop(self->scope_vars);
            }
        }
#line 1505 "src/proof_emit.tr"
        List_i64* else_sts = LowerCtx_snap_states(self);
#line 1506 "src/proof_emit.tr"
        List_i64* else_lnds = LowerCtx_snap_lenders(self);
#line 1507 "src/proof_emit.tr"
        StringBuilder* sb = StringBuilder_init(64LL);
#line 1508 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("ite ", 4LL));
#line 1509 "src/proof_emit.tr"
        ({ TrStr _sbt_t20130 = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); StringBuilder_append(sb, _sbt_t20130); _tr_str_release(_sbt_t20130); });
#line 1510 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len(" [", 2LL));
#line 1511 "src/proof_emit.tr"
        long long ti = 0LL;
#line 1512 "src/proof_emit.tr"
        while ((ti < then_out->len)) {
#line 1513 "src/proof_emit.tr"
            if ((ti > 0LL)) {
#line 1513 "src/proof_emit.tr"
                StringBuilder_append(sb, _tr_str_lit_len(", ", 2LL));
            }
#line 1514 "src/proof_emit.tr"
            ({ TrStr _sbt_t20131 = (List_TrStr_get(then_out, ti)); StringBuilder_append(sb, _sbt_t20131); _tr_str_release(_sbt_t20131); });
#line 1515 "src/proof_emit.tr"
            ti = (ti + 1LL);
        }
#line 1516 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("] [", 3LL));
#line 1517 "src/proof_emit.tr"
        long long ei = 0LL;
#line 1518 "src/proof_emit.tr"
        while ((ei < else_out->len)) {
#line 1519 "src/proof_emit.tr"
            if ((ei > 0LL)) {
#line 1519 "src/proof_emit.tr"
                StringBuilder_append(sb, _tr_str_lit_len(", ", 2LL));
            }
#line 1520 "src/proof_emit.tr"
            ({ TrStr _sbt_t20132 = (List_TrStr_get(else_out, ei)); StringBuilder_append(sb, _sbt_t20132); _tr_str_release(_sbt_t20132); });
#line 1521 "src/proof_emit.tr"
            ei = (ei + 1LL);
        }
#line 1522 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 1523 "src/proof_emit.tr"
        ({ StringObj* _uf_t20133 = (StringBuilder_to_string(sb)); TrStr _at_t20134 = (StringObj_as_str(_uf_t20133)); LowerCtx_emit_stmt(self, out, _at_t20134); _tr_str_release(_at_t20134); { if (_uf_t20133) { if (_uf_t20133->data) _tr_free(_uf_t20133->data); _tr_free(_uf_t20133); } } });
#line 1524 "src/proof_emit.tr"
        self->exited = pre_exit;
#line 1525 "src/proof_emit.tr"
        if ((then_exited && else_exited)) {
#line 1526 "src/proof_emit.tr"
            self->exited = true;
        } else if (then_exited) {
#line 1528 "src/proof_emit.tr"
            LowerCtx_restore_snap(self, else_sts, else_lnds);
#line 1529 "src/proof_emit.tr"
            LowerCtx_drop_if_tmp(self, cs, c_is_tmp, out);
        } else if (else_exited) {
#line 1531 "src/proof_emit.tr"
            LowerCtx_restore_snap(self, then_sts, then_lnds);
#line 1532 "src/proof_emit.tr"
            LowerCtx_drop_if_tmp(self, cs, c_is_tmp, out);
        } else {
#line 1534 "src/proof_emit.tr"
            long long ji = 0LL;
#line 1535 "src/proof_emit.tr"
            while ((ji < self->slot_state->len)) {
#line 1536 "src/proof_emit.tr"
                long long a = (((ji < then_sts->len)) ? (({
#line 1536 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(then_sts, ji));
_dores;
})) : (({
#line 1536 "src/proof_emit.tr"
__auto_type _dores = (_ST_NONE());
_dores;
})));
#line 1537 "src/proof_emit.tr"
                long long b = (((ji < else_sts->len)) ? (({
#line 1537 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(else_sts, ji));
_dores;
})) : (({
#line 1537 "src/proof_emit.tr"
__auto_type _dores = (_ST_NONE());
_dores;
})));
#line 1538 "src/proof_emit.tr"
                long long al = (((ji < then_lnds->len)) ? (({
#line 1538 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(then_lnds, ji));
_dores;
})) : (({
#line 1538 "src/proof_emit.tr"
__auto_type _dores = ((-1LL));
_dores;
})));
#line 1539 "src/proof_emit.tr"
                long long bl = (((ji < else_lnds->len)) ? (({
#line 1539 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(else_lnds, ji));
_dores;
})) : (({
#line 1539 "src/proof_emit.tr"
__auto_type _dores = ((-1LL));
_dores;
})));
#line 1540 "src/proof_emit.tr"
                if (((a == b) && ((a != _ST_BOR()) || (al == bl)))) {
#line 1541 "src/proof_emit.tr"
                    List_i64_set(self->slot_state, ji, a);
#line 1542 "src/proof_emit.tr"
                    List_i64_set(self->slot_lender, ji, al);
                } else if (((((a == _ST_OWN()) || (a == _ST_NONE())) || (a == _ST_MAY())) && (((b == _ST_OWN()) || (b == _ST_NONE())) || (b == _ST_MAY())))) {
#line 1544 "src/proof_emit.tr"
                    ({ __auto_type _ord_t20135 = (_ST_MAY()); List_i64_set(self->slot_state, ji, _ord_t20135); });
#line 1545 "src/proof_emit.tr"
                    List_i64_set(self->slot_lender, ji, (-1LL));
                } else {
#line 1547 "src/proof_emit.tr"
                    LowerCtx_fail(self, _tr_str_lit_len("incompatible borrow states across 'if'/'else' join", 50LL));
#line 1548 "src/proof_emit.tr"
                    List_i64_free(pre_sts);
                    List_i64_free(pre_lnds);
                    List_TrStr_free(then_out);
                    List_i64_free(then_sts);
                    List_i64_free(then_lnds);
                    List_TrStr_free(else_out);
                    List_i64_free(else_sts);
                    List_i64_free(else_lnds);
                    StringBuilder__tr_fn_free(sb);
                    return;
                }
#line 1549 "src/proof_emit.tr"
                ji = (ji + 1LL);
            }
#line 1550 "src/proof_emit.tr"
            LowerCtx_drop_if_tmp(self, cs, c_is_tmp, out);
        }
        List_i64_free(pre_sts);
        List_i64_free(pre_lnds);
        List_TrStr_free(then_out);
        List_i64_free(then_sts);
        List_i64_free(then_lnds);
        List_TrStr_free(else_out);
        List_i64_free(else_sts);
        List_i64_free(else_lnds);
        StringBuilder__tr_fn_free(sb);
    } else if (_t20046.tag == HirStmt_SWhile) {
        __auto_type cond = _t20046.data.SWhile.cond;
__auto_type body = _t20046.data.SWhile.body;
#line 1552 "src/proof_emit.tr"
        bool c_is_tmp = (!LowerCtx_is_ident_cond(self, cond));
#line 1553 "src/proof_emit.tr"
        long long cs = LowerCtx_lower_cond(self, cond, out, stmts, next_idx);
#line 1554 "src/proof_emit.tr"
        if (((cs < 0LL) || (!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))))) {
#line 1554 "src/proof_emit.tr"
            return;
        }
#line 1555 "src/proof_emit.tr"
        List_i64* pre_sts = LowerCtx_snap_states(self);
#line 1556 "src/proof_emit.tr"
        List_i64* pre_lnds = LowerCtx_snap_lenders(self);
#line 1557 "src/proof_emit.tr"
        long long base = self->scope_vars->len;
#line 1558 "src/proof_emit.tr"
        List_i64_append(self->loop_base_stack, base);
#line 1559 "src/proof_emit.tr"
        List_i64_append(self->loop_cond_slot_stack, cs);
#line 1560 "src/proof_emit.tr"
        List_bool_append(self->loop_cond_is_tmp_stack, c_is_tmp);
#line 1561 "src/proof_emit.tr"
        long long le_base = (self->loop_depth * 256LL);
#line 1562 "src/proof_emit.tr"
        while ((self->loop_entry_sts->len < (le_base + 256LL))) {
#line 1563 "src/proof_emit.tr"
            ({ __auto_type _ord_t20138 = (_ST_NONE()); List_i64_append(self->loop_entry_sts, _ord_t20138); });
        }
#line 1564 "src/proof_emit.tr"
        long long le_i = 0LL;
#line 1565 "src/proof_emit.tr"
        while (((le_i < self->slot_state->len) && (le_i < 256LL))) {
#line 1566 "src/proof_emit.tr"
            ({ __auto_type _ord_t20139 = (List_i64_get(self->slot_state, le_i)); List_i64_set(self->loop_entry_sts, (le_base + le_i), _ord_t20139); });
#line 1567 "src/proof_emit.tr"
            le_i = (le_i + 1LL);
        }
#line 1568 "src/proof_emit.tr"
        while ((le_i < 256LL)) {
#line 1569 "src/proof_emit.tr"
            ({ __auto_type _ord_t20140 = (_ST_NONE()); List_i64_set(self->loop_entry_sts, (le_base + le_i), _ord_t20140); });
#line 1570 "src/proof_emit.tr"
            le_i = (le_i + 1LL);
        }
#line 1571 "src/proof_emit.tr"
        self->loop_depth = (self->loop_depth + 1LL);
#line 1572 "src/proof_emit.tr"
        bool pre_exit = self->exited;
#line 1573 "src/proof_emit.tr"
        self->exited = false;
#line 1574 "src/proof_emit.tr"
        List_TrStr* body_out = (void*)List_TrStr_new();
#line 1575 "src/proof_emit.tr"
        LowerCtx_lower_stmts(self, body->stmts, body_out);
#line 1576 "src/proof_emit.tr"
        if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1576 "src/proof_emit.tr"
            List_i64_free(pre_sts);
            List_i64_free(pre_lnds);
            List_TrStr_free(body_out);
            return;
        }
#line 1577 "src/proof_emit.tr"
        bool body_exited = self->exited;
#line 1578 "src/proof_emit.tr"
        if ((!body_exited)) {
#line 1579 "src/proof_emit.tr"
            LowerCtx_close_scope(self, base, body_out);
#line 1580 "src/proof_emit.tr"
            if (c_is_tmp) {
#line 1581 "src/proof_emit.tr"
                LowerCtx_emit_read_uses(self, cond, body_out);
#line 1582 "src/proof_emit.tr"
                if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1582 "src/proof_emit.tr"
                    List_i64_free(pre_sts);
                    List_i64_free(pre_lnds);
                    List_TrStr_free(body_out);
                    return;
                }
#line 1583 "src/proof_emit.tr"
                ({ TrStr _at_t20142 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, body_out, _at_t20142); _tr_str_release(_at_t20142); });
#line 1584 "src/proof_emit.tr"
                ({ TrStr _at_t20143 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, body_out, _at_t20143); _tr_str_release(_at_t20143); });
#line 1585 "src/proof_emit.tr"
                ({ __auto_type _ord_t20144 = (_ST_OWN()); List_i64_set(self->slot_state, cs, _ord_t20144); });
            }
        } else {
#line 1587 "src/proof_emit.tr"
            while ((self->scope_vars->len > base)) {
#line 1588 "src/proof_emit.tr"
                List_i64_pop(self->scope_vars);
            }
        }
#line 1589 "src/proof_emit.tr"
        self->loop_depth = (self->loop_depth - 1LL);
#line 1590 "src/proof_emit.tr"
        List_i64_pop(self->loop_base_stack);
#line 1591 "src/proof_emit.tr"
        List_i64_pop(self->loop_cond_slot_stack);
#line 1592 "src/proof_emit.tr"
        List_bool_pop(self->loop_cond_is_tmp_stack);
#line 1593 "src/proof_emit.tr"
        self->exited = pre_exit;
#line 1594 "src/proof_emit.tr"
        StringBuilder* sb = StringBuilder_init(64LL);
#line 1595 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("loop ", 5LL));
#line 1596 "src/proof_emit.tr"
        ({ TrStr _sbt_t20145 = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); StringBuilder_append(sb, _sbt_t20145); _tr_str_release(_sbt_t20145); });
#line 1597 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len(" [", 2LL));
#line 1598 "src/proof_emit.tr"
        long long bi = 0LL;
#line 1599 "src/proof_emit.tr"
        while ((bi < body_out->len)) {
#line 1600 "src/proof_emit.tr"
            if ((bi > 0LL)) {
#line 1600 "src/proof_emit.tr"
                StringBuilder_append(sb, _tr_str_lit_len(", ", 2LL));
            }
#line 1601 "src/proof_emit.tr"
            ({ TrStr _sbt_t20146 = (List_TrStr_get(body_out, bi)); StringBuilder_append(sb, _sbt_t20146); _tr_str_release(_sbt_t20146); });
#line 1602 "src/proof_emit.tr"
            bi = (bi + 1LL);
        }
#line 1603 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 1604 "src/proof_emit.tr"
        ({ StringObj* _uf_t20147 = (StringBuilder_to_string(sb)); TrStr _at_t20148 = (StringObj_as_str(_uf_t20147)); LowerCtx_emit_stmt(self, out, _at_t20148); _tr_str_release(_at_t20148); { if (_uf_t20147) { if (_uf_t20147->data) _tr_free(_uf_t20147->data); _tr_free(_uf_t20147); } } });
#line 1605 "src/proof_emit.tr"
        if ((!body_exited)) {
#line 1606 "src/proof_emit.tr"
            long long ji = 0LL;
#line 1607 "src/proof_emit.tr"
            while ((ji < self->slot_state->len)) {
#line 1608 "src/proof_emit.tr"
                long long a = (((ji < pre_sts->len)) ? (({
#line 1608 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(pre_sts, ji));
_dores;
})) : (({
#line 1608 "src/proof_emit.tr"
__auto_type _dores = (_ST_NONE());
_dores;
})));
#line 1609 "src/proof_emit.tr"
                long long b = List_i64_get(self->slot_state, ji);
#line 1610 "src/proof_emit.tr"
                long long al = (((ji < pre_lnds->len)) ? (({
#line 1610 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(pre_lnds, ji));
_dores;
})) : (({
#line 1610 "src/proof_emit.tr"
__auto_type _dores = ((-1LL));
_dores;
})));
#line 1611 "src/proof_emit.tr"
                long long bl = List_i64_get(self->slot_lender, ji);
#line 1612 "src/proof_emit.tr"
                if (((a == b) && ((a != _ST_BOR()) || (al == bl)))) {
#line 1613 "src/proof_emit.tr"
                    List_i64_set(self->slot_state, ji, a);
#line 1614 "src/proof_emit.tr"
                    List_i64_set(self->slot_lender, ji, al);
                } else if (((((a == _ST_OWN()) || (a == _ST_NONE())) || (a == _ST_MAY())) && (((b == _ST_OWN()) || (b == _ST_NONE())) || (b == _ST_MAY())))) {
#line 1616 "src/proof_emit.tr"
                    ({ __auto_type _ord_t20149 = (_ST_MAY()); List_i64_set(self->slot_state, ji, _ord_t20149); });
#line 1617 "src/proof_emit.tr"
                    List_i64_set(self->slot_lender, ji, (-1LL));
                } else {
#line 1619 "src/proof_emit.tr"
                    LowerCtx_fail(self, _tr_str_lit_len("incompatible borrow states across loop back-edge", 48LL));
#line 1620 "src/proof_emit.tr"
                    List_i64_free(pre_sts);
                    List_i64_free(pre_lnds);
                    List_TrStr_free(body_out);
                    StringBuilder__tr_fn_free(sb);
                    return;
                }
#line 1621 "src/proof_emit.tr"
                ji = (ji + 1LL);
            }
        } else {
#line 1623 "src/proof_emit.tr"
            LowerCtx_restore_snap(self, pre_sts, pre_lnds);
        }
#line 1624 "src/proof_emit.tr"
        LowerCtx_drop_if_tmp(self, cs, c_is_tmp, out);
        List_i64_free(pre_sts);
        List_i64_free(pre_lnds);
        List_TrStr_free(body_out);
        StringBuilder__tr_fn_free(sb);
    } else if (_t20046.tag == HirStmt_SBreak) {
        __auto_type bval = _t20046.data.SBreak.val;
#line 1626 "src/proof_emit.tr"
        if ((((unsigned long long)(bval)) != ((unsigned long long)(0LL)))) {
#line 1627 "src/proof_emit.tr"
            LowerCtx_fail(self, _tr_str_lit_len("break-with-value is outside Tauraro.Core", 40LL));
#line 1628 "src/proof_emit.tr"
            return;
        }
#line 1629 "src/proof_emit.tr"
        if ((self->loop_depth <= 0LL)) {
#line 1630 "src/proof_emit.tr"
            LowerCtx_fail(self, _tr_str_lit_len("'break' outside loop", 20LL));
#line 1631 "src/proof_emit.tr"
            return;
        }
#line 1632 "src/proof_emit.tr"
        long long base = List_i64_get(self->loop_base_stack, (self->loop_base_stack->len - 1LL));
#line 1633 "src/proof_emit.tr"
        long long bi = (self->scope_vars->len - 1LL);
#line 1634 "src/proof_emit.tr"
        while ((bi >= base)) {
#line 1635 "src/proof_emit.tr"
            long long bs = List_i64_get(self->scope_vars, bi);
#line 1636 "src/proof_emit.tr"
            if ((((bs >= 0LL) && (bs < self->slot_state->len)) && ({ __auto_type _ord_t20150 = (List_i64_get(self->slot_state, bs)); __auto_type _wr = ((_ord_t20150 == _ST_BOR())); _wr; }))) {
#line 1637 "src/proof_emit.tr"
                ({ TrStr _at_t20151 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20151); _tr_str_release(_at_t20151); });
#line 1638 "src/proof_emit.tr"
                ({ __auto_type _ord_t20152 = (_ST_NONE()); List_i64_set(self->slot_state, bs, _ord_t20152); });
#line 1639 "src/proof_emit.tr"
                List_i64_set(self->slot_lender, bs, (-1LL));
            }
#line 1640 "src/proof_emit.tr"
            bi = (bi - 1LL);
        }
#line 1641 "src/proof_emit.tr"
        if (LowerCtx_has_any_local_borrow(self)) {
#line 1642 "src/proof_emit.tr"
            LowerCtx_fail(self, _tr_str_lit_len("active local borrow across 'break' is outside Tauraro.Core", 58LL));
#line 1643 "src/proof_emit.tr"
            return;
        }
#line 1644 "src/proof_emit.tr"
        List_i64* ds = (void*)List_i64_new();
#line 1645 "src/proof_emit.tr"
        long long le_off = ((self->loop_depth - 1LL) * 256LL);
#line 1646 "src/proof_emit.tr"
        long long di = (self->slot_state->len - 1LL);
#line 1647 "src/proof_emit.tr"
        while ((di >= 0LL)) {
#line 1648 "src/proof_emit.tr"
            long long dst = List_i64_get(self->slot_state, di);
#line 1649 "src/proof_emit.tr"
            long long entry_st = (((di < 256LL)) ? (({
#line 1649 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(self->loop_entry_sts, (le_off + di)));
_dores;
})) : (({
#line 1649 "src/proof_emit.tr"
__auto_type _dores = (_ST_NONE());
_dores;
})));
#line 1650 "src/proof_emit.tr"
            if ((((dst == _ST_OWN()) || (dst == _ST_MAY())) && (entry_st == _ST_NONE()))) {
#line 1651 "src/proof_emit.tr"
                List_i64_append(ds, di);
            }
#line 1652 "src/proof_emit.tr"
            di = (di - 1LL);
        }
#line 1653 "src/proof_emit.tr"
        StringBuilder* sb = StringBuilder_init(32LL);
#line 1654 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("brk [", 5LL));
#line 1655 "src/proof_emit.tr"
        long long ki = 0LL;
#line 1656 "src/proof_emit.tr"
        while ((ki < ds->len)) {
#line 1657 "src/proof_emit.tr"
            if ((ki > 0LL)) {
#line 1657 "src/proof_emit.tr"
                StringBuilder_append(sb, _tr_str_lit_len(", ", 2LL));
            }
#line 1658 "src/proof_emit.tr"
            ({ TrStr _sbt_t20154 = (_tr_str_wrap(_tr_int_to_str((long long)(List_i64_get(ds, ki))))); StringBuilder_append(sb, _sbt_t20154); _tr_str_release(_sbt_t20154); });
#line 1659 "src/proof_emit.tr"
            ki = (ki + 1LL);
        }
#line 1660 "src/proof_emit.tr"
        LowerCtx_emit_cleanups_for_exit(self, out, self->loop_depth, false);
#line 1661 "src/proof_emit.tr"
        if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1661 "src/proof_emit.tr"
            List_i64_free(ds);
            StringBuilder__tr_fn_free(sb);
            return;
        }
#line 1662 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 1663 "src/proof_emit.tr"
        ({ StringObj* _uf_t20155 = (StringBuilder_to_string(sb)); TrStr _at_t20156 = (StringObj_as_str(_uf_t20155)); LowerCtx_emit_stmt(self, out, _at_t20156); _tr_str_release(_at_t20156); { if (_uf_t20155) { if (_uf_t20155->data) _tr_free(_uf_t20155->data); _tr_free(_uf_t20155); } } });
#line 1664 "src/proof_emit.tr"
        self->exited = true;
        List_i64_free(ds);
        StringBuilder__tr_fn_free(sb);
    } else if (_t20046.tag == HirStmt_SContinue) {
#line 1666 "src/proof_emit.tr"
        if ((self->loop_depth <= 0LL)) {
#line 1667 "src/proof_emit.tr"
            LowerCtx_fail(self, _tr_str_lit_len("'continue' outside loop", 23LL));
#line 1668 "src/proof_emit.tr"
            return;
        }
#line 1669 "src/proof_emit.tr"
        long long base = List_i64_get(self->loop_base_stack, (self->loop_base_stack->len - 1LL));
#line 1670 "src/proof_emit.tr"
        long long bi = (self->scope_vars->len - 1LL);
#line 1671 "src/proof_emit.tr"
        while ((bi >= base)) {
#line 1672 "src/proof_emit.tr"
            long long bs = List_i64_get(self->scope_vars, bi);
#line 1673 "src/proof_emit.tr"
            if ((((bs >= 0LL) && (bs < self->slot_state->len)) && ({ __auto_type _ord_t20157 = (List_i64_get(self->slot_state, bs)); __auto_type _wr = ((_ord_t20157 == _ST_BOR())); _wr; }))) {
#line 1674 "src/proof_emit.tr"
                ({ TrStr _at_t20158 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20158); _tr_str_release(_at_t20158); });
#line 1675 "src/proof_emit.tr"
                ({ __auto_type _ord_t20159 = (_ST_NONE()); List_i64_set(self->slot_state, bs, _ord_t20159); });
#line 1676 "src/proof_emit.tr"
                List_i64_set(self->slot_lender, bs, (-1LL));
            }
#line 1677 "src/proof_emit.tr"
            bi = (bi - 1LL);
        }
#line 1678 "src/proof_emit.tr"
        if (LowerCtx_has_any_local_borrow(self)) {
#line 1679 "src/proof_emit.tr"
            LowerCtx_fail(self, _tr_str_lit_len("active local borrow across 'continue' is outside Tauraro.Core", 61LL));
#line 1680 "src/proof_emit.tr"
            return;
        }
#line 1681 "src/proof_emit.tr"
        List_i64* ds = (void*)List_i64_new();
#line 1682 "src/proof_emit.tr"
        long long le_off = ((self->loop_depth - 1LL) * 256LL);
#line 1683 "src/proof_emit.tr"
        long long di = (self->slot_state->len - 1LL);
#line 1684 "src/proof_emit.tr"
        while ((di >= 0LL)) {
#line 1685 "src/proof_emit.tr"
            long long dst = List_i64_get(self->slot_state, di);
#line 1686 "src/proof_emit.tr"
            long long entry_st = (((di < 256LL)) ? (({
#line 1686 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(self->loop_entry_sts, (le_off + di)));
_dores;
})) : (({
#line 1686 "src/proof_emit.tr"
__auto_type _dores = (_ST_NONE());
_dores;
})));
#line 1687 "src/proof_emit.tr"
            if ((((dst == _ST_OWN()) || (dst == _ST_MAY())) && (entry_st == _ST_NONE()))) {
#line 1688 "src/proof_emit.tr"
                List_i64_append(ds, di);
            }
#line 1689 "src/proof_emit.tr"
            di = (di - 1LL);
        }
#line 1690 "src/proof_emit.tr"
        StringBuilder* sb = StringBuilder_init(32LL);
#line 1691 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("cont [", 6LL));
#line 1692 "src/proof_emit.tr"
        long long ki = 0LL;
#line 1693 "src/proof_emit.tr"
        while ((ki < ds->len)) {
#line 1694 "src/proof_emit.tr"
            if ((ki > 0LL)) {
#line 1694 "src/proof_emit.tr"
                StringBuilder_append(sb, _tr_str_lit_len(", ", 2LL));
            }
#line 1695 "src/proof_emit.tr"
            ({ TrStr _sbt_t20161 = (_tr_str_wrap(_tr_int_to_str((long long)(List_i64_get(ds, ki))))); StringBuilder_append(sb, _sbt_t20161); _tr_str_release(_sbt_t20161); });
#line 1696 "src/proof_emit.tr"
            ki = (ki + 1LL);
        }
#line 1697 "src/proof_emit.tr"
        LowerCtx_emit_cleanups_for_exit(self, out, self->loop_depth, false);
#line 1698 "src/proof_emit.tr"
        if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1698 "src/proof_emit.tr"
            List_i64_free(ds);
            StringBuilder__tr_fn_free(sb);
            return;
        }
#line 1699 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 1700 "src/proof_emit.tr"
        ({ StringObj* _uf_t20162 = (StringBuilder_to_string(sb)); TrStr _at_t20163 = (StringObj_as_str(_uf_t20162)); LowerCtx_emit_stmt(self, out, _at_t20163); _tr_str_release(_at_t20163); { if (_uf_t20162) { if (_uf_t20162->data) _tr_free(_uf_t20162->data); _tr_free(_uf_t20162); } } });
#line 1701 "src/proof_emit.tr"
        self->exited = true;
        List_i64_free(ds);
        StringBuilder__tr_fn_free(sb);
    } else if (_t20046.tag == HirStmt_SReturn) {
        __auto_type val = _t20046.data.SReturn.val;
#line 1703 "src/proof_emit.tr"
        long long rs = (-1LL);
#line 1704 "src/proof_emit.tr"
        if ((((unsigned long long)(val)) == ((unsigned long long)(0LL)))) {
#line 1705 "src/proof_emit.tr"
            rs = LowerCtx_alloc_tmp(self);
#line 1706 "src/proof_emit.tr"
            ({ TrStr _at_t20164 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(rs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20164); _tr_str_release(_at_t20164); });
#line 1707 "src/proof_emit.tr"
            ({ __auto_type _ord_t20165 = (_ST_OWN()); List_i64_set(self->slot_state, rs, _ord_t20165); });
        } else {
#line 1709 "src/proof_emit.tr"
            bool direct_own = false;
#line 1710 "src/proof_emit.tr"
            __auto_type _t20166 = _TR_PTR_DEREF(val);
            if (_t20166.tag == HirExpr_EIdent) {
                __auto_type nm = _t20166.data.EIdent.name;
#line 1712 "src/proof_emit.tr"
                long long s = LowerCtx_find_var(self, nm);
#line 1713 "src/proof_emit.tr"
                if (((s >= 0LL) && ({ __auto_type _ord_t20167 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t20167 == _ST_OWN())); _wr; }))) {
#line 1714 "src/proof_emit.tr"
                    rs = s;
#line 1715 "src/proof_emit.tr"
                    direct_own = true;
                }
            } else if (1) {
                __auto_type _ = _t20166;
                /* pass */
            }
#line 1717 "src/proof_emit.tr"
            if ((!direct_own)) {
#line 1718 "src/proof_emit.tr"
                rs = LowerCtx_eval_expr_into_new(self, val, out, stmts, next_idx, false);
#line 1719 "src/proof_emit.tr"
                if (((rs < 0LL) || (!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))))) {
#line 1719 "src/proof_emit.tr"
                    return;
                }
            }
        }
#line 1720 "src/proof_emit.tr"
        LowerCtx_emit_cleanups_for_exit(self, out, 0LL, true);
#line 1721 "src/proof_emit.tr"
        if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1721 "src/proof_emit.tr"
            return;
        }
#line 1722 "src/proof_emit.tr"
        LowerCtx_close_all_borrows(self, out);
#line 1723 "src/proof_emit.tr"
        ({ TrStr _at_t20168 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(rs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("ret ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20168); _tr_str_release(_at_t20168); });
#line 1724 "src/proof_emit.tr"
        self->exited = true;
    } else if (_t20046.tag == HirStmt_SRaise) {
        __auto_type val = _t20046.data.SRaise.val;
#line 1726 "src/proof_emit.tr"
        self->has_store = true;
#line 1727 "src/proof_emit.tr"
        long long xs = LowerCtx_eval_expr_into_new(self, val, out, stmts, next_idx, false);
#line 1728 "src/proof_emit.tr"
        if (((xs < 0LL) || (!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))))) {
#line 1728 "src/proof_emit.tr"
            return;
        }
#line 1729 "src/proof_emit.tr"
        LowerCtx_emit_cleanups_for_exit(self, out, 0LL, true);
#line 1730 "src/proof_emit.tr"
        if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1730 "src/proof_emit.tr"
            return;
        }
#line 1731 "src/proof_emit.tr"
        LowerCtx_close_all_borrows(self, out);
#line 1732 "src/proof_emit.tr"
        long long es = LowerCtx_alloc_tmp(self);
#line 1733 "src/proof_emit.tr"
        ({ __auto_type _ord_t20169 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(es)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("raise ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20170 = (({ TrStr _tr_cl = (_ord_t20169); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(xs)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20170); _tr_str_release(_at_t20170); });
#line 1734 "src/proof_emit.tr"
        self->exited = true;
    } else if (_t20046.tag == HirStmt_SAssert) {
        __auto_type cond = _t20046.data.SAssert.cond;
#line 1736 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, cond, out);
    } else if (_t20046.tag == HirStmt_STry) {
        __auto_type try_body = _t20046.data.STry.try_body;
__auto_type catches = _t20046.data.STry.catches;
__auto_type finally_b = _t20046.data.STry.finally_b;
#line 1739 "src/proof_emit.tr"
        bool has_fin = (finally_b->stmts->len > 0LL);
#line 1740 "src/proof_emit.tr"
        if (has_fin) {
#line 1741 "src/proof_emit.tr"
            List_ptr_append(self->fin_stack, _tr_obj_retain(finally_b));
#line 1742 "src/proof_emit.tr"
            List_i64_append(self->fin_loop_depth, self->loop_depth);
        }
#line 1743 "src/proof_emit.tr"
        if ((catches->len == 0LL)) {
#line 1744 "src/proof_emit.tr"
            long long tbase = self->scope_vars->len;
#line 1745 "src/proof_emit.tr"
            LowerCtx_lower_stmts(self, try_body->stmts, out);
#line 1746 "src/proof_emit.tr"
            if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1746 "src/proof_emit.tr"
                return;
            }
#line 1747 "src/proof_emit.tr"
            if ((!self->exited)) {
#line 1748 "src/proof_emit.tr"
                LowerCtx_close_scope(self, tbase, out);
            } else {
#line 1750 "src/proof_emit.tr"
                while ((self->scope_vars->len > tbase)) {
#line 1751 "src/proof_emit.tr"
                    List_i64_pop(self->scope_vars);
                }
            }
        } else {
#line 1753 "src/proof_emit.tr"
            long long cs = LowerCtx_alloc_tmp(self);
#line 1754 "src/proof_emit.tr"
            ({ TrStr _at_t20171 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20171); _tr_str_release(_at_t20171); });
#line 1755 "src/proof_emit.tr"
            ({ __auto_type _ord_t20172 = (_ST_OWN()); List_i64_set(self->slot_state, cs, _ord_t20172); });
#line 1756 "src/proof_emit.tr"
            List_i64* pre_sts = LowerCtx_snap_states(self);
#line 1757 "src/proof_emit.tr"
            List_i64* pre_lnds = LowerCtx_snap_lenders(self);
#line 1758 "src/proof_emit.tr"
            long long base = self->scope_vars->len;
#line 1759 "src/proof_emit.tr"
            bool pre_exit = self->exited;
#line 1760 "src/proof_emit.tr"
            List_TrStr* try_out = (void*)List_TrStr_new();
#line 1761 "src/proof_emit.tr"
            self->exited = false;
#line 1762 "src/proof_emit.tr"
            LowerCtx_lower_stmts(self, try_body->stmts, try_out);
#line 1763 "src/proof_emit.tr"
            if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1763 "src/proof_emit.tr"
                List_i64_free(pre_sts);
                List_i64_free(pre_lnds);
                List_TrStr_free(try_out);
                return;
            }
#line 1764 "src/proof_emit.tr"
            bool try_exited = self->exited;
#line 1765 "src/proof_emit.tr"
            if ((!try_exited)) {
#line 1766 "src/proof_emit.tr"
                LowerCtx_close_scope(self, base, try_out);
            } else {
#line 1768 "src/proof_emit.tr"
                while ((self->scope_vars->len > base)) {
#line 1769 "src/proof_emit.tr"
                    List_i64_pop(self->scope_vars);
                }
            }
#line 1770 "src/proof_emit.tr"
            List_i64* try_sts = LowerCtx_snap_states(self);
#line 1771 "src/proof_emit.tr"
            List_i64* try_lnds = LowerCtx_snap_lenders(self);
#line 1772 "src/proof_emit.tr"
            LowerCtx_restore_snap(self, pre_sts, pre_lnds);
#line 1773 "src/proof_emit.tr"
            List_TrStr* catch_out = (void*)List_TrStr_new();
#line 1774 "src/proof_emit.tr"
            self->exited = false;
#line 1775 "src/proof_emit.tr"
            long long ci = 0LL;
#line 1776 "src/proof_emit.tr"
            while ((ci < catches->len)) {
#line 1777 "src/proof_emit.tr"
                HirCatchClause* cc = _TR_PTR_DEREF(((HirCatchClause**)List_ptr_get(catches, ci)));
#line 1778 "src/proof_emit.tr"
                long long cbase = self->scope_vars->len;
#line 1779 "src/proof_emit.tr"
                if (((!_tr_str_eqv((cc->err_name), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((cc->err_name), (_tr_str_lit_len("_", 1LL)))))) {
#line 1780 "src/proof_emit.tr"
                    long long es = ({ TrStr _apt_t20179 = _tr_str_retain(cc->err_name); TrStr _apt_t20180 = _tr_str_retain(cc->err_type->name); __auto_type _wr = (LowerCtx_bind_var(self, _apt_t20179, _apt_t20180, false)); _tr_str_release(_apt_t20179); _tr_str_release(_apt_t20180); _wr; });
#line 1781 "src/proof_emit.tr"
                    ({ TrStr _at_t20181 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(es)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, catch_out, _at_t20181); _tr_str_release(_at_t20181); });
#line 1782 "src/proof_emit.tr"
                    ({ __auto_type _ord_t20182 = (_ST_OWN()); List_i64_set(self->slot_state, es, _ord_t20182); });
                }
#line 1783 "src/proof_emit.tr"
                LowerCtx_lower_stmts(self, cc->body->stmts, catch_out);
#line 1784 "src/proof_emit.tr"
                if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1784 "src/proof_emit.tr"
                    List_i64_free(pre_sts);
                    List_i64_free(pre_lnds);
                    List_TrStr_free(try_out);
                    List_i64_free(try_sts);
                    List_i64_free(try_lnds);
                    List_TrStr_free(catch_out);
                    return;
                }
#line 1785 "src/proof_emit.tr"
                if ((!self->exited)) {
#line 1786 "src/proof_emit.tr"
                    LowerCtx_close_scope(self, cbase, catch_out);
                } else {
#line 1788 "src/proof_emit.tr"
                    while ((self->scope_vars->len > cbase)) {
#line 1789 "src/proof_emit.tr"
                        List_i64_pop(self->scope_vars);
                    }
                }
#line 1790 "src/proof_emit.tr"
                self->exited = false;
#line 1791 "src/proof_emit.tr"
                LowerCtx_restore_snap(self, pre_sts, pre_lnds);
#line 1792 "src/proof_emit.tr"
                ci = (ci + 1LL);
            }
#line 1793 "src/proof_emit.tr"
            bool catch_exited = false;
#line 1794 "src/proof_emit.tr"
            StringBuilder* sb = StringBuilder_init(64LL);
#line 1795 "src/proof_emit.tr"
            StringBuilder_append(sb, _tr_str_lit_len("ite ", 4LL));
#line 1796 "src/proof_emit.tr"
            ({ TrStr _sbt_t20183 = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); StringBuilder_append(sb, _sbt_t20183); _tr_str_release(_sbt_t20183); });
#line 1797 "src/proof_emit.tr"
            StringBuilder_append(sb, _tr_str_lit_len(" [", 2LL));
#line 1798 "src/proof_emit.tr"
            long long ti = 0LL;
#line 1799 "src/proof_emit.tr"
            while ((ti < try_out->len)) {
#line 1800 "src/proof_emit.tr"
                if ((ti > 0LL)) {
#line 1800 "src/proof_emit.tr"
                    StringBuilder_append(sb, _tr_str_lit_len(", ", 2LL));
                }
#line 1801 "src/proof_emit.tr"
                ({ TrStr _sbt_t20184 = (List_TrStr_get(try_out, ti)); StringBuilder_append(sb, _sbt_t20184); _tr_str_release(_sbt_t20184); });
#line 1802 "src/proof_emit.tr"
                ti = (ti + 1LL);
            }
#line 1803 "src/proof_emit.tr"
            StringBuilder_append(sb, _tr_str_lit_len("] [", 3LL));
#line 1804 "src/proof_emit.tr"
            long long ei = 0LL;
#line 1805 "src/proof_emit.tr"
            while ((ei < catch_out->len)) {
#line 1806 "src/proof_emit.tr"
                if ((ei > 0LL)) {
#line 1806 "src/proof_emit.tr"
                    StringBuilder_append(sb, _tr_str_lit_len(", ", 2LL));
                }
#line 1807 "src/proof_emit.tr"
                ({ TrStr _sbt_t20185 = (List_TrStr_get(catch_out, ei)); StringBuilder_append(sb, _sbt_t20185); _tr_str_release(_sbt_t20185); });
#line 1808 "src/proof_emit.tr"
                ei = (ei + 1LL);
            }
#line 1809 "src/proof_emit.tr"
            StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 1810 "src/proof_emit.tr"
            ({ StringObj* _uf_t20186 = (StringBuilder_to_string(sb)); TrStr _at_t20187 = (StringObj_as_str(_uf_t20186)); LowerCtx_emit_stmt(self, out, _at_t20187); _tr_str_release(_at_t20187); { if (_uf_t20186) { if (_uf_t20186->data) _tr_free(_uf_t20186->data); _tr_free(_uf_t20186); } } });
#line 1811 "src/proof_emit.tr"
            self->exited = pre_exit;
#line 1812 "src/proof_emit.tr"
            if ((try_exited && catch_exited)) {
#line 1813 "src/proof_emit.tr"
                self->exited = true;
            } else if (try_exited) {
#line 1815 "src/proof_emit.tr"
                LowerCtx_restore_snap(self, pre_sts, pre_lnds);
#line 1816 "src/proof_emit.tr"
                LowerCtx_drop_if_tmp(self, cs, true, out);
            } else {
#line 1818 "src/proof_emit.tr"
                long long ji = 0LL;
#line 1819 "src/proof_emit.tr"
                while ((ji < self->slot_state->len)) {
#line 1820 "src/proof_emit.tr"
                    long long a = (((ji < try_sts->len)) ? (({
#line 1820 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(try_sts, ji));
_dores;
})) : (({
#line 1820 "src/proof_emit.tr"
__auto_type _dores = (_ST_NONE());
_dores;
})));
#line 1821 "src/proof_emit.tr"
                    long long b = (((ji < pre_sts->len)) ? (({
#line 1821 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(pre_sts, ji));
_dores;
})) : (({
#line 1821 "src/proof_emit.tr"
__auto_type _dores = (_ST_NONE());
_dores;
})));
#line 1822 "src/proof_emit.tr"
                    long long al = (((ji < try_lnds->len)) ? (({
#line 1822 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(try_lnds, ji));
_dores;
})) : (({
#line 1822 "src/proof_emit.tr"
__auto_type _dores = ((-1LL));
_dores;
})));
#line 1823 "src/proof_emit.tr"
                    long long bl = (((ji < pre_lnds->len)) ? (({
#line 1823 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(pre_lnds, ji));
_dores;
})) : (({
#line 1823 "src/proof_emit.tr"
__auto_type _dores = ((-1LL));
_dores;
})));
#line 1824 "src/proof_emit.tr"
                    if (((a == b) && ((a != _ST_BOR()) || (al == bl)))) {
#line 1825 "src/proof_emit.tr"
                        List_i64_set(self->slot_state, ji, a);
#line 1826 "src/proof_emit.tr"
                        List_i64_set(self->slot_lender, ji, al);
                    } else if (((((a == _ST_OWN()) || (a == _ST_NONE())) || (a == _ST_MAY())) && (((b == _ST_OWN()) || (b == _ST_NONE())) || (b == _ST_MAY())))) {
#line 1828 "src/proof_emit.tr"
                        ({ __auto_type _ord_t20188 = (_ST_MAY()); List_i64_set(self->slot_state, ji, _ord_t20188); });
#line 1829 "src/proof_emit.tr"
                        List_i64_set(self->slot_lender, ji, (-1LL));
                    } else {
#line 1831 "src/proof_emit.tr"
                        LowerCtx_fail(self, _tr_str_lit_len("incompatible borrow states across 'try'/'except' join", 53LL));
#line 1832 "src/proof_emit.tr"
                        List_i64_free(pre_sts);
                        List_i64_free(pre_lnds);
                        List_TrStr_free(try_out);
                        List_i64_free(try_sts);
                        List_i64_free(try_lnds);
                        List_TrStr_free(catch_out);
                        StringBuilder__tr_fn_free(sb);
                        return;
                    }
#line 1833 "src/proof_emit.tr"
                    ji = (ji + 1LL);
                }
#line 1834 "src/proof_emit.tr"
                LowerCtx_drop_if_tmp(self, cs, true, out);
            }
            List_i64_free(pre_sts);
            List_i64_free(pre_lnds);
            List_TrStr_free(try_out);
            List_i64_free(try_sts);
            List_i64_free(try_lnds);
            List_TrStr_free(catch_out);
            StringBuilder__tr_fn_free(sb);
        }
#line 1835 "src/proof_emit.tr"
        if (has_fin) {
#line 1836 "src/proof_emit.tr"
            { __auto_type _ds_t20189 = ((HirBlock*)List_ptr_pop(self->fin_stack)); _tr_obj_release(_ds_t20189, _trdrop_HirBlock); }
#line 1837 "src/proof_emit.tr"
            List_i64_pop(self->fin_loop_depth);
#line 1838 "src/proof_emit.tr"
            if ((!self->exited)) {
#line 1839 "src/proof_emit.tr"
                long long fbase = self->scope_vars->len;
#line 1840 "src/proof_emit.tr"
                LowerCtx_lower_stmts(self, finally_b->stmts, out);
#line 1841 "src/proof_emit.tr"
                if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1841 "src/proof_emit.tr"
                    return;
                }
#line 1842 "src/proof_emit.tr"
                if ((!self->exited)) {
#line 1843 "src/proof_emit.tr"
                    LowerCtx_close_scope(self, fbase, out);
                } else {
#line 1845 "src/proof_emit.tr"
                    while ((self->scope_vars->len > fbase)) {
#line 1846 "src/proof_emit.tr"
                        List_i64_pop(self->scope_vars);
                    }
                }
            }
        }
    } else if (_t20046.tag == HirStmt_SWith) {
        __auto_type items = _t20046.data.SWith.items;
__auto_type aliases = _t20046.data.SWith.aliases;
__auto_type body = _t20046.data.SWith.body;
#line 1849 "src/proof_emit.tr"
        long long wbase = self->scope_vars->len;
#line 1850 "src/proof_emit.tr"
        long long wi = 0LL;
#line 1851 "src/proof_emit.tr"
        while ((wi < items->len)) {
#line 1852 "src/proof_emit.tr"
            HirExpr* it = ((HirExpr*)List_ptr_get(items, wi));
#line 1853 "src/proof_emit.tr"
            TrStr al = (((wi < aliases->len)) ? (({
#line 1853 "src/proof_emit.tr"
__auto_type _dores = (List_TrStr_get(aliases, wi));
_dores;
})) : (({
#line 1853 "src/proof_emit.tr"
TrStr _dores = (_tr_str_lit_len("", 0LL)); _tr_str_retain(_dores);
_dores;
})));
#line 1854 "src/proof_emit.tr"
            if (((!_tr_str_eqv((al), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((al), (_tr_str_lit_len("_", 1LL)))))) {
#line 1855 "src/proof_emit.tr"
                long long ws = LowerCtx_bind_var(self, al, _tr_str_lit_len("", 0LL), false);
#line 1856 "src/proof_emit.tr"
                if ((!LowerCtx_lower_expr_into(self, ws, it, false, out, stmts, next_idx, false))) {
#line 1857 "src/proof_emit.tr"
                    if (_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))) {
#line 1857 "src/proof_emit.tr"
                        LowerCtx_fail(self, _tr_str_lit_len("with-item expression outside Tauraro.Core", 41LL));
                    }
#line 1858 "src/proof_emit.tr"
                    _tr_str_release(al);
                    return;
                }
#line 1859 "src/proof_emit.tr"
                ({ __auto_type _ord_t20190 = (_ST_OWN()); List_i64_set(self->slot_state, ws, _ord_t20190); });
            } else {
#line 1861 "src/proof_emit.tr"
                long long wt = LowerCtx_eval_expr_into_new(self, it, out, stmts, next_idx, false);
#line 1862 "src/proof_emit.tr"
                if (((wt < 0LL) || (!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))))) {
#line 1862 "src/proof_emit.tr"
                    _tr_str_release(al);
                    return;
                }
#line 1863 "src/proof_emit.tr"
                ({ TrStr _at_t20191 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(wt)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20191); _tr_str_release(_at_t20191); });
#line 1864 "src/proof_emit.tr"
                ({ __auto_type _ord_t20192 = (_ST_NONE()); List_i64_set(self->slot_state, wt, _ord_t20192); });
            }
#line 1865 "src/proof_emit.tr"
            wi = (wi + 1LL);
            _tr_str_release(al);
        }
#line 1866 "src/proof_emit.tr"
        LowerCtx_lower_stmts(self, body->stmts, out);
#line 1867 "src/proof_emit.tr"
        if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1867 "src/proof_emit.tr"
            return;
        }
#line 1868 "src/proof_emit.tr"
        if ((!self->exited)) {
#line 1869 "src/proof_emit.tr"
            LowerCtx_close_scope(self, wbase, out);
        } else {
#line 1871 "src/proof_emit.tr"
            while ((self->scope_vars->len > wbase)) {
#line 1872 "src/proof_emit.tr"
                List_i64_pop(self->scope_vars);
            }
        }
    } else if (_t20046.tag == HirStmt_SFor) {
        __auto_type vname = _t20046.data.SFor.var;
__auto_type iter = _t20046.data.SFor.iter;
__auto_type body = _t20046.data.SFor.body;
#line 1874 "src/proof_emit.tr"
        if ((!LowerCtx__is_range_iter(self, iter))) {
#line 1875 "src/proof_emit.tr"
            LowerCtx_fail(self, _tr_str_lit_len("for-loop over non-range iterator is outside Tauraro.Core (use range() or while)", 79LL));
#line 1876 "src/proof_emit.tr"
            return;
        }
#line 1877 "src/proof_emit.tr"
        __auto_type _t20193 = _TR_PTR_DEREF(iter);
        if (_t20193.tag == HirExpr_ERange) {
            __auto_type rs = _t20193.data.ERange.start;
__auto_type re = _t20193.data.ERange.end;
#line 1879 "src/proof_emit.tr"
            LowerCtx_emit_read_uses(self, rs, out);
#line 1880 "src/proof_emit.tr"
            LowerCtx_emit_read_uses(self, re, out);
        } else if (_t20193.tag == HirExpr_ECall) {
            __auto_type rargs = _t20193.data.ECall.args;
#line 1882 "src/proof_emit.tr"
            long long rai = 0LL;
#line 1883 "src/proof_emit.tr"
            while ((rai < rargs->len)) {
#line 1884 "src/proof_emit.tr"
                LowerCtx_emit_read_uses(self, ((HirExpr*)List_ptr_get(rargs, rai)), out);
#line 1885 "src/proof_emit.tr"
                rai = (rai + 1LL);
            }
        } else if (1) {
            __auto_type _ = _t20193;
            /* pass */
        }
#line 1887 "src/proof_emit.tr"
        if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1887 "src/proof_emit.tr"
            return;
        }
#line 1888 "src/proof_emit.tr"
        long long cs = LowerCtx_alloc_tmp(self);
#line 1889 "src/proof_emit.tr"
        ({ TrStr _at_t20194 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20194); _tr_str_release(_at_t20194); });
#line 1890 "src/proof_emit.tr"
        ({ __auto_type _ord_t20195 = (_ST_OWN()); List_i64_set(self->slot_state, cs, _ord_t20195); });
#line 1891 "src/proof_emit.tr"
        List_i64* pre_sts = LowerCtx_snap_states(self);
#line 1892 "src/proof_emit.tr"
        List_i64* pre_lnds = LowerCtx_snap_lenders(self);
#line 1893 "src/proof_emit.tr"
        long long base = self->scope_vars->len;
#line 1894 "src/proof_emit.tr"
        List_i64_append(self->loop_base_stack, base);
#line 1895 "src/proof_emit.tr"
        List_i64_append(self->loop_cond_slot_stack, cs);
#line 1896 "src/proof_emit.tr"
        List_bool_append(self->loop_cond_is_tmp_stack, true);
#line 1897 "src/proof_emit.tr"
        long long le_base = (self->loop_depth * 256LL);
#line 1898 "src/proof_emit.tr"
        while ((self->loop_entry_sts->len < (le_base + 256LL))) {
#line 1899 "src/proof_emit.tr"
            ({ __auto_type _ord_t20198 = (_ST_NONE()); List_i64_append(self->loop_entry_sts, _ord_t20198); });
        }
#line 1900 "src/proof_emit.tr"
        long long le_i = 0LL;
#line 1901 "src/proof_emit.tr"
        while (((le_i < self->slot_state->len) && (le_i < 256LL))) {
#line 1902 "src/proof_emit.tr"
            ({ __auto_type _ord_t20199 = (List_i64_get(self->slot_state, le_i)); List_i64_set(self->loop_entry_sts, (le_base + le_i), _ord_t20199); });
#line 1903 "src/proof_emit.tr"
            le_i = (le_i + 1LL);
        }
#line 1904 "src/proof_emit.tr"
        while ((le_i < 256LL)) {
#line 1905 "src/proof_emit.tr"
            ({ __auto_type _ord_t20200 = (_ST_NONE()); List_i64_set(self->loop_entry_sts, (le_base + le_i), _ord_t20200); });
#line 1906 "src/proof_emit.tr"
            le_i = (le_i + 1LL);
        }
#line 1907 "src/proof_emit.tr"
        self->loop_depth = (self->loop_depth + 1LL);
#line 1908 "src/proof_emit.tr"
        bool pre_exit = self->exited;
#line 1909 "src/proof_emit.tr"
        self->exited = false;
#line 1910 "src/proof_emit.tr"
        List_TrStr* body_out = (void*)List_TrStr_new();
#line 1911 "src/proof_emit.tr"
        if (((!_tr_str_eqv((vname), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((vname), (_tr_str_lit_len("_", 1LL)))))) {
#line 1912 "src/proof_emit.tr"
            long long vs = LowerCtx_bind_var(self, vname, _tr_str_lit_len("int", 3LL), false);
#line 1913 "src/proof_emit.tr"
            ({ TrStr _at_t20202 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(vs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, body_out, _at_t20202); _tr_str_release(_at_t20202); });
#line 1914 "src/proof_emit.tr"
            ({ __auto_type _ord_t20203 = (_ST_OWN()); List_i64_set(self->slot_state, vs, _ord_t20203); });
        }
#line 1915 "src/proof_emit.tr"
        LowerCtx_lower_stmts(self, body->stmts, body_out);
#line 1916 "src/proof_emit.tr"
        if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1916 "src/proof_emit.tr"
            List_i64_free(pre_sts);
            List_i64_free(pre_lnds);
            List_TrStr_free(body_out);
            return;
        }
#line 1917 "src/proof_emit.tr"
        bool body_exited = self->exited;
#line 1918 "src/proof_emit.tr"
        if ((!body_exited)) {
#line 1919 "src/proof_emit.tr"
            LowerCtx_close_scope(self, base, body_out);
#line 1920 "src/proof_emit.tr"
            ({ TrStr _at_t20204 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, body_out, _at_t20204); _tr_str_release(_at_t20204); });
#line 1921 "src/proof_emit.tr"
            ({ TrStr _at_t20205 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, body_out, _at_t20205); _tr_str_release(_at_t20205); });
#line 1922 "src/proof_emit.tr"
            ({ __auto_type _ord_t20206 = (_ST_OWN()); List_i64_set(self->slot_state, cs, _ord_t20206); });
        } else {
#line 1924 "src/proof_emit.tr"
            while ((self->scope_vars->len > base)) {
#line 1925 "src/proof_emit.tr"
                List_i64_pop(self->scope_vars);
            }
        }
#line 1926 "src/proof_emit.tr"
        self->loop_depth = (self->loop_depth - 1LL);
#line 1927 "src/proof_emit.tr"
        List_i64_pop(self->loop_base_stack);
#line 1928 "src/proof_emit.tr"
        List_i64_pop(self->loop_cond_slot_stack);
#line 1929 "src/proof_emit.tr"
        List_bool_pop(self->loop_cond_is_tmp_stack);
#line 1930 "src/proof_emit.tr"
        self->exited = pre_exit;
#line 1931 "src/proof_emit.tr"
        StringBuilder* sb = StringBuilder_init(64LL);
#line 1932 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("loop ", 5LL));
#line 1933 "src/proof_emit.tr"
        ({ TrStr _sbt_t20207 = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); StringBuilder_append(sb, _sbt_t20207); _tr_str_release(_sbt_t20207); });
#line 1934 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len(" [", 2LL));
#line 1935 "src/proof_emit.tr"
        long long bi = 0LL;
#line 1936 "src/proof_emit.tr"
        while ((bi < body_out->len)) {
#line 1937 "src/proof_emit.tr"
            if ((bi > 0LL)) {
#line 1937 "src/proof_emit.tr"
                StringBuilder_append(sb, _tr_str_lit_len(", ", 2LL));
            }
#line 1938 "src/proof_emit.tr"
            ({ TrStr _sbt_t20208 = (List_TrStr_get(body_out, bi)); StringBuilder_append(sb, _sbt_t20208); _tr_str_release(_sbt_t20208); });
#line 1939 "src/proof_emit.tr"
            bi = (bi + 1LL);
        }
#line 1940 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 1941 "src/proof_emit.tr"
        ({ StringObj* _uf_t20209 = (StringBuilder_to_string(sb)); TrStr _at_t20210 = (StringObj_as_str(_uf_t20209)); LowerCtx_emit_stmt(self, out, _at_t20210); _tr_str_release(_at_t20210); { if (_uf_t20209) { if (_uf_t20209->data) _tr_free(_uf_t20209->data); _tr_free(_uf_t20209); } } });
#line 1942 "src/proof_emit.tr"
        if ((!body_exited)) {
#line 1943 "src/proof_emit.tr"
            long long ji = 0LL;
#line 1944 "src/proof_emit.tr"
            while ((ji < self->slot_state->len)) {
#line 1945 "src/proof_emit.tr"
                long long a = (((ji < pre_sts->len)) ? (({
#line 1945 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(pre_sts, ji));
_dores;
})) : (({
#line 1945 "src/proof_emit.tr"
__auto_type _dores = (_ST_NONE());
_dores;
})));
#line 1946 "src/proof_emit.tr"
                long long b = List_i64_get(self->slot_state, ji);
#line 1947 "src/proof_emit.tr"
                long long al = (((ji < pre_lnds->len)) ? (({
#line 1947 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(pre_lnds, ji));
_dores;
})) : (({
#line 1947 "src/proof_emit.tr"
__auto_type _dores = ((-1LL));
_dores;
})));
#line 1948 "src/proof_emit.tr"
                long long bl = List_i64_get(self->slot_lender, ji);
#line 1949 "src/proof_emit.tr"
                if (((a == b) && ((a != _ST_BOR()) || (al == bl)))) {
#line 1950 "src/proof_emit.tr"
                    List_i64_set(self->slot_state, ji, a);
#line 1951 "src/proof_emit.tr"
                    List_i64_set(self->slot_lender, ji, al);
                } else if (((((a == _ST_OWN()) || (a == _ST_NONE())) || (a == _ST_MAY())) && (((b == _ST_OWN()) || (b == _ST_NONE())) || (b == _ST_MAY())))) {
#line 1953 "src/proof_emit.tr"
                    ({ __auto_type _ord_t20211 = (_ST_MAY()); List_i64_set(self->slot_state, ji, _ord_t20211); });
#line 1954 "src/proof_emit.tr"
                    List_i64_set(self->slot_lender, ji, (-1LL));
                } else {
#line 1956 "src/proof_emit.tr"
                    LowerCtx_fail(self, _tr_str_lit_len("incompatible borrow states across for-loop back-edge", 52LL));
#line 1957 "src/proof_emit.tr"
                    List_i64_free(pre_sts);
                    List_i64_free(pre_lnds);
                    List_TrStr_free(body_out);
                    StringBuilder__tr_fn_free(sb);
                    return;
                }
#line 1958 "src/proof_emit.tr"
                ji = (ji + 1LL);
            }
        } else {
#line 1960 "src/proof_emit.tr"
            LowerCtx_restore_snap(self, pre_sts, pre_lnds);
        }
#line 1961 "src/proof_emit.tr"
        LowerCtx_drop_if_tmp(self, cs, true, out);
        List_i64_free(pre_sts);
        List_i64_free(pre_lnds);
        List_TrStr_free(body_out);
        StringBuilder__tr_fn_free(sb);
    } else if (_t20046.tag == HirStmt_SForUnpack) {
#line 1963 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("for-unpack loop is outside Tauraro.Core", 39LL));
    } else if (_t20046.tag == HirStmt_SMatch) {
        __auto_type expr = _t20046.data.SMatch.expr;
__auto_type arms = _t20046.data.SMatch.arms;
#line 1965 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, expr, out);
#line 1966 "src/proof_emit.tr"
        if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1966 "src/proof_emit.tr"
            return;
        }
#line 1967 "src/proof_emit.tr"
        LowerCtx__lower_match_arms(self, arms, 0LL, out);
    } else if (_t20046.tag == HirStmt_SUnsafe) {
        __auto_type _ = _t20046.data.SUnsafe.body;
#line 1969 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("unsafe block is outside Tauraro.Core (§8 A5)", 45LL));
    } else if (_t20046.tag == HirStmt_SAsm) {
#line 1971 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("inline asm is outside Tauraro.Core (§8 A5)", 43LL));
    } else if (_t20046.tag == HirStmt_SSpawn) {
        __auto_type _ = _t20046.data.SSpawn.expr;
#line 1973 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("spawn/concurrency is outside Tauraro.Core (proved separately in proof/Tauraro/Threads.lean)", 91LL));
    } else if (_t20046.tag == HirStmt_STaskGroup) {
        __auto_type _ = _t20046.data.STaskGroup.body;
#line 1975 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("task_group is outside Tauraro.Core", 34LL));
    } else if (_t20046.tag == HirStmt_SGpuBlock) {
        __auto_type _ = _t20046.data.SGpuBlock.body;
#line 1977 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("gpu block is outside Tauraro.Core (§8 A5)", 42LL));
    } else if (_t20046.tag == HirStmt_SChanSelect) {
        __auto_type _ = _t20046.data.SChanSelect.cases;
#line 1979 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("chan select is outside Tauraro.Core", 35LL));
    } else if (_t20046.tag == HirStmt_SDefer) {
        __auto_type dstmt = _t20046.data.SDefer.stmt;
#line 1981 "src/proof_emit.tr"
        List_ptr_append(self->defer_stack, dstmt);
    } else if (_t20046.tag == HirStmt_SMultiLet) {
#line 1983 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("tuple destructuring let is outside Tauraro.Core", 47LL));
    } else if (1) {
        __auto_type _ = _t20046;
#line 1985 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("statement form is outside Tauraro.Core", 38LL));
    }
}

__attribute__((hot)) long long _ST_NONE() {
#line 38 "src/proof_emit.tr"
    return 0LL;
}

__attribute__((hot)) long long _ST_OWN() {
#line 39 "src/proof_emit.tr"
    return 1LL;
}

__attribute__((hot)) long long _ST_BOR() {
#line 40 "src/proof_emit.tr"
    return 2LL;
}

__attribute__((hot)) long long _ST_PAR() {
#line 41 "src/proof_emit.tr"
    return 3LL;
}

__attribute__((hot)) long long _ST_MAY() {
#line 42 "src/proof_emit.tr"
    return 4LL;
}

__attribute__((hot)) long long _ST_RES() {
#line 43 "src/proof_emit.tr"
    return 5LL;
}

__attribute__((hot)) long long _MODE_BOR() {
#line 46 "src/proof_emit.tr"
    return 0LL;
}

__attribute__((hot)) long long _MODE_CPY() {
#line 47 "src/proof_emit.tr"
    return 1LL;
}

__attribute__((hot)) long long _MODE_MOV() {
#line 48 "src/proof_emit.tr"
    return 2LL;
}

__attribute__((hot)) bool _is_scalar_ty_name(TrStr nm) {
#line 76 "src/proof_emit.tr"
    return ((((((((((((((((_tr_str_eqv((nm), (_tr_str_lit_len("int", 3LL))) || _tr_str_eqv((nm), (_tr_str_lit_len("bool", 4LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("char", 4LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("i8", 2LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("i16", 3LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("i32", 3LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("i64", 3LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("u8", 2LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("u16", 3LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("u32", 3LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("u64", 3LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("usize", 5LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("isize", 5LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("unit", 4LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("None", 4LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("void", 4LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("", 0LL))));
}

__attribute__((hot)) bool _is_unsupported_ty_name(TrStr nm) {
#line 79 "src/proof_emit.tr"
    return (((((((((((((_tr_str_eqv((nm), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((nm), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("Map", 3LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("Set", 3LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("Tuple", 5LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("Pointer", 7LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("float", 5LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("f32", 3LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("f64", 3LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("bytes", 5LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("Future", 6LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("Chan", 4LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("Mutex", 5LL))));
}

__attribute__((hot)) long long _find_str(List_TrStr* xs, TrStr target) {
#line 82 "src/proof_emit.tr"
    long long i = 0LL;
#line 83 "src/proof_emit.tr"
    while ((i < xs->len)) {
#line 84 "src/proof_emit.tr"
        if (({ TrStr _cmpa_t20212 = (List_TrStr_get(xs, i)); TrStr _cmpb_t20213 = (target); _Bool _cmpr_t20214 = _tr_str_eqv(_cmpa_t20212, _cmpb_t20213); _tr_str_release(_cmpa_t20212); _cmpr_t20214; })) {
#line 85 "src/proof_emit.tr"
            return i;
        }
#line 86 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 87 "src/proof_emit.tr"
    return (-1LL);
}

__attribute__((hot)) bool _has_str(List_TrStr* xs, TrStr target) {
#line 90 "src/proof_emit.tr"
    return (_find_str(xs, target) >= 0LL);
}

__attribute__((hot)) bool _has_int(List_i64* xs, long long target) {
#line 93 "src/proof_emit.tr"
    long long i = 0LL;
#line 94 "src/proof_emit.tr"
    while ((i < xs->len)) {
#line 95 "src/proof_emit.tr"
        if ((List_i64_get(xs, i) == target)) {
#line 96 "src/proof_emit.tr"
            return true;
        }
#line 97 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 98 "src/proof_emit.tr"
    return false;
}

__attribute__((hot)) TrStr _sanitize_comment(TrStr s) {
#line 101 "src/proof_emit.tr"
    long long n = _tr_str_lenv((s));
#line 102 "src/proof_emit.tr"
    StringBuilder* sb = StringBuilder_init((n + 8LL));
#line 103 "src/proof_emit.tr"
    long long i = 0LL;
#line 104 "src/proof_emit.tr"
    char* p = ((char*)(_tr_strz(s)));
#line 105 "src/proof_emit.tr"
    while ((i < n)) {
#line 106 "src/proof_emit.tr"
        char ch = _TR_PTR_DEREF(_TR_PTR_OFF(p, i));
#line 107 "src/proof_emit.tr"
        long long code = ((long long)(ch));
#line 108 "src/proof_emit.tr"
        if ((((code == 10LL) || (code == 13LL)) || (code == 9LL))) {
#line 109 "src/proof_emit.tr"
            StringBuilder_append(sb, _tr_str_lit_len(" ", 1LL));
        } else {
#line 111 "src/proof_emit.tr"
            ({ TrStr _sbt_t20215 = (_tr_str_slicev((s), i, (i + 1LL))); StringBuilder_append(sb, _sbt_t20215); _tr_str_release(_sbt_t20215); });
        }
#line 112 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 113 "src/proof_emit.tr"
    return ({ StringObj* _uf_t20216 = (StringBuilder_to_string(sb)); __auto_type _wr = (StringObj_as_str(_uf_t20216)); { if (_uf_t20216) { if (_uf_t20216->data) _tr_free(_uf_t20216->data); _tr_free(_uf_t20216); } } _wr; });
}

__attribute__((hot)) bool _expr_uses(HirExpr* e, TrStr name) {
#line 116 "src/proof_emit.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 116 "src/proof_emit.tr"
        return false;
    }
#line 117 "src/proof_emit.tr"
    __auto_type _t20217 = _TR_PTR_DEREF(e);
    if (_t20217.tag == HirExpr_EIdent) {
        __auto_type nm = _t20217.data.EIdent.name;
#line 119 "src/proof_emit.tr"
        bool _trret3323 = _tr_str_eqv((nm), (name));
        return _trret3323;
    } else if (_t20217.tag == HirExpr_EBinOp) {
        __auto_type l = _t20217.data.EBinOp.left;
__auto_type r = _t20217.data.EBinOp.right;
#line 121 "src/proof_emit.tr"
        return (_expr_uses(l, name) || _expr_uses(r, name));
    } else if (_t20217.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t20217.data.EUnaryOp.expr;
#line 123 "src/proof_emit.tr"
        return _expr_uses(x, name);
    } else if (_t20217.tag == HirExpr_ECall) {
        __auto_type callee = _t20217.data.ECall.callee;
__auto_type args = _t20217.data.ECall.args;
#line 125 "src/proof_emit.tr"
        if (_expr_uses(callee, name)) {
#line 125 "src/proof_emit.tr"
            return true;
        }
#line 126 "src/proof_emit.tr"
        long long i = 0LL;
#line 127 "src/proof_emit.tr"
        while ((i < args->len)) {
#line 128 "src/proof_emit.tr"
            if (_expr_uses(((HirExpr*)List_ptr_get(args, i)), name)) {
#line 128 "src/proof_emit.tr"
                return true;
            }
#line 129 "src/proof_emit.tr"
            i = (i + 1LL);
        }
#line 130 "src/proof_emit.tr"
        return false;
    } else if (_t20217.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t20217.data.EMethodCall.obj;
__auto_type args = _t20217.data.EMethodCall.args;
#line 132 "src/proof_emit.tr"
        if (_expr_uses(obj, name)) {
#line 132 "src/proof_emit.tr"
            return true;
        }
#line 133 "src/proof_emit.tr"
        long long i = 0LL;
#line 134 "src/proof_emit.tr"
        while ((i < args->len)) {
#line 135 "src/proof_emit.tr"
            if (_expr_uses(((HirExpr*)List_ptr_get(args, i)), name)) {
#line 135 "src/proof_emit.tr"
                return true;
            }
#line 136 "src/proof_emit.tr"
            i = (i + 1LL);
        }
#line 137 "src/proof_emit.tr"
        return false;
    } else if (_t20217.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t20217.data.EPropAccess.obj;
#line 139 "src/proof_emit.tr"
        return _expr_uses(obj, name);
    } else if (_t20217.tag == HirExpr_EIndex) {
        __auto_type obj = _t20217.data.EIndex.obj;
__auto_type ix = _t20217.data.EIndex._tr_v_index;
#line 141 "src/proof_emit.tr"
        return (_expr_uses(obj, name) || _expr_uses(ix, name));
    } else if (_t20217.tag == HirExpr_ECast) {
        __auto_type x = _t20217.data.ECast.expr;
#line 143 "src/proof_emit.tr"
        return _expr_uses(x, name);
    } else if (_t20217.tag == HirExpr_ETryExpr) {
        __auto_type x = _t20217.data.ETryExpr.expr;
#line 145 "src/proof_emit.tr"
        return _expr_uses(x, name);
    } else if (_t20217.tag == HirExpr_EIfElse) {
        __auto_type c = _t20217.data.EIfElse.cond;
__auto_type t = _t20217.data.EIfElse.then_e;
__auto_type el = _t20217.data.EIfElse.else_e;
#line 147 "src/proof_emit.tr"
        return ((_expr_uses(c, name) || _expr_uses(t, name)) || _expr_uses(el, name));
    } else if (_t20217.tag == HirExpr_ESizeOf) {
#line 149 "src/proof_emit.tr"
        return false;
    } else if (1) {
        __auto_type _ = _t20217;
#line 151 "src/proof_emit.tr"
        return false;
    }
}

__attribute__((hot)) bool _block_uses(HirBlock* b, TrStr name) {
#line 154 "src/proof_emit.tr"
    return _stmts_use(b->stmts, 0LL, name);
}

__attribute__((hot)) bool _stmt_uses(HirStmt* sp, TrStr name) {
#line 157 "src/proof_emit.tr"
    if ((((unsigned long long)(sp)) == ((unsigned long long)(0LL)))) {
#line 157 "src/proof_emit.tr"
        return false;
    }
#line 158 "src/proof_emit.tr"
    __auto_type _t20218 = _TR_PTR_DEREF(sp);
    if (_t20218.tag == HirStmt_SExpr) {
        __auto_type e = _t20218.data.SExpr.expr;
#line 160 "src/proof_emit.tr"
        return _expr_uses(e, name);
    } else if (_t20218.tag == HirStmt_SLet) {
        __auto_type val = _t20218.data.SLet.val;
#line 162 "src/proof_emit.tr"
        return _expr_uses(val, name);
    } else if (_t20218.tag == HirStmt_SAssign) {
        __auto_type tgt = _t20218.data.SAssign.target;
__auto_type val = _t20218.data.SAssign.val;
#line 164 "src/proof_emit.tr"
        return (_expr_uses(tgt, name) || _expr_uses(val, name));
    } else if (_t20218.tag == HirStmt_SReturn) {
        __auto_type val = _t20218.data.SReturn.val;
#line 166 "src/proof_emit.tr"
        return _expr_uses(val, name);
    } else if (_t20218.tag == HirStmt_SBreak) {
        __auto_type val = _t20218.data.SBreak.val;
#line 168 "src/proof_emit.tr"
        return _expr_uses(val, name);
    } else if (_t20218.tag == HirStmt_SRaise) {
        __auto_type val = _t20218.data.SRaise.val;
#line 170 "src/proof_emit.tr"
        return _expr_uses(val, name);
    } else if (_t20218.tag == HirStmt_SIf) {
        __auto_type c = _t20218.data.SIf.cond;
__auto_type tb = _t20218.data.SIf.then_b;
__auto_type eb = _t20218.data.SIf.else_b;
#line 172 "src/proof_emit.tr"
        bool _trret3324 = ((_expr_uses(c, name) || _block_uses(tb, name)) || _block_uses(eb, name));
        return _trret3324;
    } else if (_t20218.tag == HirStmt_SWhile) {
        __auto_type c = _t20218.data.SWhile.cond;
__auto_type body = _t20218.data.SWhile.body;
#line 174 "src/proof_emit.tr"
        bool _trret3325 = (_expr_uses(c, name) || _block_uses(body, name));
        return _trret3325;
    } else if (_t20218.tag == HirStmt_SAssert) {
        __auto_type c = _t20218.data.SAssert.cond;
__auto_type msg = _t20218.data.SAssert.msg;
#line 176 "src/proof_emit.tr"
        return (_expr_uses(c, name) || _expr_uses(msg, name));
    } else if (_t20218.tag == HirStmt_SFree) {
        __auto_type nm = _t20218.data.SFree.name;
#line 178 "src/proof_emit.tr"
        bool _trret3326 = _tr_str_eqv((nm), (name));
        return _trret3326;
    } else if (_t20218.tag == HirStmt_SAutoDrop) {
#line 180 "src/proof_emit.tr"
        return false;
    } else if (_t20218.tag == HirStmt_STry) {
        __auto_type tb = _t20218.data.STry.try_body;
__auto_type catches = _t20218.data.STry.catches;
__auto_type fb = _t20218.data.STry.finally_b;
#line 182 "src/proof_emit.tr"
        if ((_block_uses(tb, name) || _block_uses(fb, name))) {
#line 182 "src/proof_emit.tr"
            return true;
        }
#line 183 "src/proof_emit.tr"
        long long ci = 0LL;
#line 184 "src/proof_emit.tr"
        while ((ci < catches->len)) {
#line 185 "src/proof_emit.tr"
            if (_block_uses(_TR_PTR_DEREF(((HirCatchClause**)List_ptr_get(catches, ci)))->body, name)) {
#line 185 "src/proof_emit.tr"
                return true;
            }
#line 186 "src/proof_emit.tr"
            ci = (ci + 1LL);
        }
#line 187 "src/proof_emit.tr"
        return false;
    } else if (_t20218.tag == HirStmt_SWith) {
        __auto_type items = _t20218.data.SWith.items;
__auto_type body = _t20218.data.SWith.body;
#line 189 "src/proof_emit.tr"
        long long ii = 0LL;
#line 190 "src/proof_emit.tr"
        while ((ii < items->len)) {
#line 191 "src/proof_emit.tr"
            if (_expr_uses(((HirExpr*)List_ptr_get(items, ii)), name)) {
#line 191 "src/proof_emit.tr"
                return true;
            }
#line 192 "src/proof_emit.tr"
            ii = (ii + 1LL);
        }
#line 193 "src/proof_emit.tr"
        bool _trret3327 = _block_uses(body, name);
        return _trret3327;
    } else if (_t20218.tag == HirStmt_SFor) {
        __auto_type it = _t20218.data.SFor.iter;
__auto_type body = _t20218.data.SFor.body;
#line 195 "src/proof_emit.tr"
        bool _trret3328 = (_expr_uses(it, name) || _block_uses(body, name));
        return _trret3328;
    } else if (_t20218.tag == HirStmt_SMatch) {
        __auto_type e = _t20218.data.SMatch.expr;
__auto_type arms = _t20218.data.SMatch.arms;
#line 197 "src/proof_emit.tr"
        if (_expr_uses(e, name)) {
#line 197 "src/proof_emit.tr"
            return true;
        }
#line 198 "src/proof_emit.tr"
        long long ai = 0LL;
#line 199 "src/proof_emit.tr"
        while ((ai < arms->len)) {
#line 200 "src/proof_emit.tr"
            HirMatchArm* arm = ((HirMatchArm*)List_ptr_get(arms, ai));
#line 201 "src/proof_emit.tr"
            if ((_expr_uses(arm->guard, name) || _block_uses(arm->body, name))) {
#line 201 "src/proof_emit.tr"
                return true;
            }
#line 202 "src/proof_emit.tr"
            ai = (ai + 1LL);
        }
#line 203 "src/proof_emit.tr"
        return false;
    } else if (_t20218.tag == HirStmt_SDefer) {
        __auto_type ds = _t20218.data.SDefer.stmt;
#line 205 "src/proof_emit.tr"
        return _stmt_uses(ds, name);
    } else if (1) {
        __auto_type _ = _t20218;
#line 207 "src/proof_emit.tr"
        return false;
    }
}

__attribute__((hot)) bool _stmts_use(List_ptr* stmts, long long start, TrStr name) {
#line 210 "src/proof_emit.tr"
    long long i = start;
#line 211 "src/proof_emit.tr"
    while ((i < stmts->len)) {
#line 212 "src/proof_emit.tr"
        if (_stmt_uses(((HirStmt*)List_ptr_get(stmts, i)), name)) {
#line 213 "src/proof_emit.tr"
            return true;
        }
#line 214 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 215 "src/proof_emit.tr"
    return false;
}

__attribute__((hot)) TrStr _expr_cls_name(HirExpr* e) {
#line 218 "src/proof_emit.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 218 "src/proof_emit.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 219 "src/proof_emit.tr"
    __auto_type _t20219 = _TR_PTR_DEREF(e);
    if (_t20219.tag == HirExpr_EIdent) {
        __auto_type ty = _t20219.data.EIdent.ty;
        TrStr _trret3329 = _tr_str_retain(ty->name);
        return _trret3329;
    } else if (_t20219.tag == HirExpr_ECall) {
        __auto_type ty = _t20219.data.ECall.ty;
        TrStr _trret3330 = _tr_str_retain(ty->name);
        return _trret3330;
    } else if (_t20219.tag == HirExpr_EPropAccess) {
        __auto_type ty = _t20219.data.EPropAccess.ty;
        TrStr _trret3331 = _tr_str_retain(ty->name);
        return _trret3331;
    } else if (_t20219.tag == HirExpr_ETryExpr) {
        __auto_type ty = _t20219.data.ETryExpr.ty;
        TrStr _trret3332 = _tr_str_retain(ty->name);
        return _trret3332;
    } else if (_t20219.tag == HirExpr_ECast) {
        __auto_type ty = _t20219.data.ECast.target_ty;
        TrStr _trret3333 = _tr_str_retain(ty->name);
        return _trret3333;
    } else if (1) {
        __auto_type _ = _t20219;
        return _tr_str_lit_len("", 0LL);
    }
}

__attribute__((hot)) bool _expr_is_direct_ident(HirExpr* e, TrStr name) {
#line 228 "src/proof_emit.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 228 "src/proof_emit.tr"
        return false;
    }
#line 229 "src/proof_emit.tr"
    __auto_type _t20220 = _TR_PTR_DEREF(e);
    if (_t20220.tag == HirExpr_EIdent) {
        __auto_type nm = _t20220.data.EIdent.name;
        bool _trret3334 = _tr_str_eqv((nm), (name));
        return _trret3334;
    } else if (1) {
        __auto_type _ = _t20220;
        return false;
    }
}

__attribute__((hot)) bool _expr_needs_own(HirExpr* e, TrStr pname, List_TrStr* cls_names, List_TrStr* cls_own_fld, List_TrStr* fn_names, List_i64* fn_param_cnt, List_i64* needs_own) {
#line 234 "src/proof_emit.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 234 "src/proof_emit.tr"
        return false;
    }
#line 235 "src/proof_emit.tr"
    __auto_type _t20221 = _TR_PTR_DEREF(e);
    if (_t20221.tag == HirExpr_ECall) {
        __auto_type callee = _t20221.data.ECall.callee;
__auto_type args = _t20221.data.ECall.args;
#line 237 "src/proof_emit.tr"
        __auto_type _t20222 = _TR_PTR_DEREF(callee);
        if (_t20222.tag == HirExpr_EIdent) {
            __auto_type cn = _t20222.data.EIdent.name;
#line 239 "src/proof_emit.tr"
            long long fid = _find_str(fn_names, cn);
#line 240 "src/proof_emit.tr"
            if ((fid >= 0LL)) {
#line 241 "src/proof_emit.tr"
                long long i = 0LL;
#line 242 "src/proof_emit.tr"
                while (((i < args->len) && (i < List_i64_get(fn_param_cnt, fid)))) {
#line 243 "src/proof_emit.tr"
                    __auto_type _t20223 = _TR_PTR_DEREF(((HirExpr*)List_ptr_get(args, i)));
                    if (_t20223.tag == HirExpr_EIdent) {
                        __auto_type an = _t20223.data.EIdent.name;
#line 245 "src/proof_emit.tr"
                        if ((_tr_str_eqv((an), (pname)) && (List_i64_get(needs_own, ((fid * 64LL) + i)) != 0LL))) {
#line 246 "src/proof_emit.tr"
                            return true;
                        }
                    } else if (1) {
                        __auto_type _ = _t20223;
                        /* pass */
                    }
#line 248 "src/proof_emit.tr"
                    if (_expr_needs_own(((HirExpr*)List_ptr_get(args, i)), pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)) {
#line 249 "src/proof_emit.tr"
                        return true;
                    }
#line 250 "src/proof_emit.tr"
                    i = (i + 1LL);
                }
#line 251 "src/proof_emit.tr"
                return false;
            }
        } else if (1) {
            __auto_type _ = _t20222;
            /* pass */
        }
#line 253 "src/proof_emit.tr"
        long long i = 0LL;
#line 254 "src/proof_emit.tr"
        while ((i < args->len)) {
#line 255 "src/proof_emit.tr"
            if (_expr_needs_own(((HirExpr*)List_ptr_get(args, i)), pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)) {
#line 256 "src/proof_emit.tr"
                return true;
            }
#line 257 "src/proof_emit.tr"
            i = (i + 1LL);
        }
#line 258 "src/proof_emit.tr"
        return false;
    } else if (_t20221.tag == HirExpr_EBinOp) {
        __auto_type l = _t20221.data.EBinOp.left;
__auto_type r = _t20221.data.EBinOp.right;
#line 260 "src/proof_emit.tr"
        return (_expr_needs_own(l, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own) || _expr_needs_own(r, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own));
    } else if (_t20221.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t20221.data.EUnaryOp.expr;
#line 262 "src/proof_emit.tr"
        return _expr_needs_own(x, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
    } else if (_t20221.tag == HirExpr_ETryExpr) {
        __auto_type x = _t20221.data.ETryExpr.expr;
#line 264 "src/proof_emit.tr"
        return _expr_needs_own(x, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
    } else if (1) {
        __auto_type _ = _t20221;
#line 266 "src/proof_emit.tr"
        return false;
    }
}

__attribute__((hot)) bool _stmt_needs_own(HirStmt* sp, TrStr pname, List_TrStr* cls_names, List_TrStr* cls_own_fld, List_TrStr* fn_names, List_i64* fn_param_cnt, List_i64* needs_own) {
#line 269 "src/proof_emit.tr"
    if ((((unsigned long long)(sp)) == ((unsigned long long)(0LL)))) {
#line 269 "src/proof_emit.tr"
        return false;
    }
#line 270 "src/proof_emit.tr"
    __auto_type _t20224 = _TR_PTR_DEREF(sp);
    if (_t20224.tag == HirStmt_SReturn) {
        __auto_type val = _t20224.data.SReturn.val;
#line 272 "src/proof_emit.tr"
        if (_expr_is_direct_ident(val, pname)) {
#line 272 "src/proof_emit.tr"
            return true;
        }
#line 273 "src/proof_emit.tr"
        return _expr_needs_own(val, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
    } else if (_t20224.tag == HirStmt_SRaise) {
        __auto_type val = _t20224.data.SRaise.val;
#line 275 "src/proof_emit.tr"
        if (_expr_is_direct_ident(val, pname)) {
#line 275 "src/proof_emit.tr"
            return true;
        }
#line 276 "src/proof_emit.tr"
        return _expr_needs_own(val, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
    } else if (_t20224.tag == HirStmt_SAssign) {
        __auto_type tgt = _t20224.data.SAssign.target;
__auto_type val = _t20224.data.SAssign.val;
#line 278 "src/proof_emit.tr"
        __auto_type _t20225 = _TR_PTR_DEREF(tgt);
        if (_t20225.tag == HirExpr_EIdent) {
            __auto_type tn = _t20225.data.EIdent.name;
#line 280 "src/proof_emit.tr"
            if (_tr_str_eqv((tn), (pname))) {
#line 280 "src/proof_emit.tr"
                return true;
            }
        } else if (_t20225.tag == HirExpr_EPropAccess) {
            __auto_type obj = _t20225.data.EPropAccess.obj;
__auto_type prop = _t20225.data.EPropAccess.prop;
#line 282 "src/proof_emit.tr"
            if (_expr_is_direct_ident(obj, pname)) {
#line 283 "src/proof_emit.tr"
                return true;
            }
#line 284 "src/proof_emit.tr"
            long long ci = ({ TrStr _at_t20226 = (_expr_cls_name(obj)); __auto_type _wr = (_find_str(cls_names, _at_t20226)); _tr_str_release(_at_t20226); _wr; });
#line 285 "src/proof_emit.tr"
            if ((((ci >= 0LL) && ({ TrStr _cmpa_t20227 = (List_TrStr_get(cls_own_fld, ci)); TrStr _cmpb_t20228 = (prop); _Bool _cmpr_t20229 = _tr_str_eqv(_cmpa_t20227, _cmpb_t20228); _tr_str_release(_cmpa_t20227); _cmpr_t20229; })) && _expr_is_direct_ident(val, pname))) {
#line 286 "src/proof_emit.tr"
                return true;
            }
        } else if (1) {
            __auto_type _ = _t20225;
            /* pass */
        }
#line 288 "src/proof_emit.tr"
        return _expr_needs_own(val, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
    } else if (_t20224.tag == HirStmt_SLet) {
        __auto_type val = _t20224.data.SLet.val;
#line 290 "src/proof_emit.tr"
        return _expr_needs_own(val, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
    } else if (_t20224.tag == HirStmt_SExpr) {
        __auto_type e = _t20224.data.SExpr.expr;
#line 292 "src/proof_emit.tr"
        return _expr_needs_own(e, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
    } else if (_t20224.tag == HirStmt_SFree) {
        __auto_type nm = _t20224.data.SFree.name;
#line 294 "src/proof_emit.tr"
        bool _trret3335 = _tr_str_eqv((nm), (pname));
        return _trret3335;
    } else if (_t20224.tag == HirStmt_SIf) {
        __auto_type c = _t20224.data.SIf.cond;
__auto_type tb = _t20224.data.SIf.then_b;
__auto_type eb = _t20224.data.SIf.else_b;
#line 296 "src/proof_emit.tr"
        if (_expr_needs_own(c, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)) {
#line 296 "src/proof_emit.tr"
            return true;
        }
#line 297 "src/proof_emit.tr"
        bool _trret3336 = (_block_needs_own(tb, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own) || _block_needs_own(eb, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own));
        return _trret3336;
    } else if (_t20224.tag == HirStmt_SWhile) {
        __auto_type c = _t20224.data.SWhile.cond;
__auto_type body = _t20224.data.SWhile.body;
#line 299 "src/proof_emit.tr"
        if (_expr_needs_own(c, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)) {
#line 299 "src/proof_emit.tr"
            return true;
        }
#line 300 "src/proof_emit.tr"
        bool _trret3337 = _block_needs_own(body, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
        return _trret3337;
    } else if (_t20224.tag == HirStmt_STry) {
        __auto_type tb = _t20224.data.STry.try_body;
__auto_type catches = _t20224.data.STry.catches;
__auto_type fb = _t20224.data.STry.finally_b;
#line 302 "src/proof_emit.tr"
        if (_block_needs_own(tb, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)) {
#line 302 "src/proof_emit.tr"
            return true;
        }
#line 303 "src/proof_emit.tr"
        if (_block_needs_own(fb, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)) {
#line 303 "src/proof_emit.tr"
            return true;
        }
#line 304 "src/proof_emit.tr"
        long long ci = 0LL;
#line 305 "src/proof_emit.tr"
        while ((ci < catches->len)) {
#line 306 "src/proof_emit.tr"
            if (_block_needs_own(_TR_PTR_DEREF(((HirCatchClause**)List_ptr_get(catches, ci)))->body, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)) {
#line 306 "src/proof_emit.tr"
                return true;
            }
#line 307 "src/proof_emit.tr"
            ci = (ci + 1LL);
        }
#line 308 "src/proof_emit.tr"
        return false;
    } else if (_t20224.tag == HirStmt_SWith) {
        __auto_type items = _t20224.data.SWith.items;
__auto_type body = _t20224.data.SWith.body;
#line 310 "src/proof_emit.tr"
        long long ii = 0LL;
#line 311 "src/proof_emit.tr"
        while ((ii < items->len)) {
#line 312 "src/proof_emit.tr"
            if (_expr_needs_own(((HirExpr*)List_ptr_get(items, ii)), pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)) {
#line 312 "src/proof_emit.tr"
                return true;
            }
#line 313 "src/proof_emit.tr"
            ii = (ii + 1LL);
        }
#line 314 "src/proof_emit.tr"
        bool _trret3338 = _block_needs_own(body, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
        return _trret3338;
    } else if (_t20224.tag == HirStmt_SFor) {
        __auto_type it = _t20224.data.SFor.iter;
__auto_type body = _t20224.data.SFor.body;
#line 316 "src/proof_emit.tr"
        if (_expr_needs_own(it, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)) {
#line 316 "src/proof_emit.tr"
            return true;
        }
#line 317 "src/proof_emit.tr"
        bool _trret3339 = _block_needs_own(body, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
        return _trret3339;
    } else if (_t20224.tag == HirStmt_SMatch) {
        __auto_type e = _t20224.data.SMatch.expr;
__auto_type arms = _t20224.data.SMatch.arms;
#line 319 "src/proof_emit.tr"
        if (_expr_needs_own(e, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)) {
#line 319 "src/proof_emit.tr"
            return true;
        }
#line 320 "src/proof_emit.tr"
        long long ai = 0LL;
#line 321 "src/proof_emit.tr"
        while ((ai < arms->len)) {
#line 322 "src/proof_emit.tr"
            HirMatchArm* arm = ((HirMatchArm*)List_ptr_get(arms, ai));
#line 323 "src/proof_emit.tr"
            if (_expr_needs_own(arm->guard, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)) {
#line 323 "src/proof_emit.tr"
                return true;
            }
#line 324 "src/proof_emit.tr"
            if (_block_needs_own(arm->body, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)) {
#line 324 "src/proof_emit.tr"
                return true;
            }
#line 325 "src/proof_emit.tr"
            ai = (ai + 1LL);
        }
#line 326 "src/proof_emit.tr"
        return false;
    } else if (_t20224.tag == HirStmt_SDefer) {
        __auto_type ds = _t20224.data.SDefer.stmt;
#line 328 "src/proof_emit.tr"
        return _stmt_needs_own(ds, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
    } else if (1) {
        __auto_type _ = _t20224;
#line 330 "src/proof_emit.tr"
        return false;
    }
}

__attribute__((hot)) bool _block_needs_own(HirBlock* b, TrStr pname, List_TrStr* cls_names, List_TrStr* cls_own_fld, List_TrStr* fn_names, List_i64* fn_param_cnt, List_i64* needs_own) {
#line 333 "src/proof_emit.tr"
    long long i = 0LL;
#line 334 "src/proof_emit.tr"
    while ((i < b->stmts->len)) {
#line 335 "src/proof_emit.tr"
        if (_stmt_needs_own(((HirStmt*)List_ptr_get(b->stmts, i)), pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)) {
#line 336 "src/proof_emit.tr"
            return true;
        }
#line 337 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 338 "src/proof_emit.tr"
    return false;
}

__attribute__((hot)) bool _scan_call_reuse_expr(HirExpr* e, List_ptr* rest_stmts, long long rest_idx, bool in_loop, List_TrStr* param_names, List_TrStr* fn_names, List_i64* fn_param_cnt, List_i64* force_cpy) {
#line 341 "src/proof_emit.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 341 "src/proof_emit.tr"
        return false;
    }
#line 342 "src/proof_emit.tr"
    __auto_type _t20230 = _TR_PTR_DEREF(e);
    if (_t20230.tag == HirExpr_ECall) {
        __auto_type callee = _t20230.data.ECall.callee;
__auto_type args = _t20230.data.ECall.args;
#line 344 "src/proof_emit.tr"
        long long i = 0LL;
#line 345 "src/proof_emit.tr"
        while ((i < args->len)) {
#line 346 "src/proof_emit.tr"
            _scan_call_reuse_expr(((HirExpr*)List_ptr_get(args, i)), rest_stmts, rest_idx, in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
#line 347 "src/proof_emit.tr"
            i = (i + 1LL);
        }
#line 348 "src/proof_emit.tr"
        __auto_type _t20231 = _TR_PTR_DEREF(callee);
        if (_t20231.tag == HirExpr_EIdent) {
            __auto_type cn = _t20231.data.EIdent.name;
#line 350 "src/proof_emit.tr"
            long long fid = _find_str(fn_names, cn);
#line 351 "src/proof_emit.tr"
            if ((fid >= 0LL)) {
#line 352 "src/proof_emit.tr"
                long long j = 0LL;
#line 353 "src/proof_emit.tr"
                while (((j < args->len) && (j < List_i64_get(fn_param_cnt, fid)))) {
#line 354 "src/proof_emit.tr"
                    __auto_type _t20232 = _TR_PTR_DEREF(((HirExpr*)List_ptr_get(args, j)));
                    if (_t20232.tag == HirExpr_EIdent) {
                        __auto_type an = _t20232.data.EIdent.name;
__auto_type aty = _t20232.data.EIdent.ty;
__auto_type is_mv = _t20232.data.EIdent.is_move;
#line 356 "src/proof_emit.tr"
                        if ((aty->is_borrow || _has_str(param_names, an))) {
#line 357 "src/proof_emit.tr"
                            List_i64_set(force_cpy, ((fid * 64LL) + j), 1LL);
                        } else if (((!is_mv) && (in_loop || _stmts_use(rest_stmts, rest_idx, an)))) {
#line 359 "src/proof_emit.tr"
                            List_i64_set(force_cpy, ((fid * 64LL) + j), 1LL);
                        } else {
#line 361 "src/proof_emit.tr"
                            long long k = (j + 1LL);
#line 362 "src/proof_emit.tr"
                            while ((k < args->len)) {
#line 363 "src/proof_emit.tr"
                                if (_expr_uses(((HirExpr*)List_ptr_get(args, k)), an)) {
#line 364 "src/proof_emit.tr"
                                    List_i64_set(force_cpy, ((fid * 64LL) + j), 1LL);
                                }
#line 365 "src/proof_emit.tr"
                                k = (k + 1LL);
                            }
                        }
                    } else if (1) {
                        __auto_type _ = _t20232;
                        /* pass */
                    }
#line 367 "src/proof_emit.tr"
                    j = (j + 1LL);
                }
            }
        } else if (1) {
            __auto_type _ = _t20231;
            /* pass */
        }
#line 369 "src/proof_emit.tr"
        return true;
    } else if (_t20230.tag == HirExpr_EBinOp) {
        __auto_type l = _t20230.data.EBinOp.left;
__auto_type r = _t20230.data.EBinOp.right;
#line 371 "src/proof_emit.tr"
        _scan_call_reuse_expr(l, rest_stmts, rest_idx, in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
#line 372 "src/proof_emit.tr"
        _scan_call_reuse_expr(r, rest_stmts, rest_idx, in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
#line 373 "src/proof_emit.tr"
        return true;
    } else if (_t20230.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t20230.data.EUnaryOp.expr;
#line 375 "src/proof_emit.tr"
        return _scan_call_reuse_expr(x, rest_stmts, rest_idx, in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
    } else if (_t20230.tag == HirExpr_ETryExpr) {
        __auto_type x = _t20230.data.ETryExpr.expr;
#line 377 "src/proof_emit.tr"
        return _scan_call_reuse_expr(x, rest_stmts, rest_idx, in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
    } else if (1) {
        __auto_type _ = _t20230;
#line 379 "src/proof_emit.tr"
        return false;
    }
}

__attribute__((hot)) void _scan_call_reuse_stmts(List_ptr* stmts, bool in_loop, List_TrStr* param_names, List_TrStr* fn_names, List_i64* fn_param_cnt, List_i64* force_cpy) {
#line 382 "src/proof_emit.tr"
    long long i = 0LL;
#line 383 "src/proof_emit.tr"
    while ((i < stmts->len)) {
#line 384 "src/proof_emit.tr"
        HirStmt* sp = ((HirStmt*)List_ptr_get(stmts, i));
#line 385 "src/proof_emit.tr"
        if ((((unsigned long long)(sp)) != ((unsigned long long)(0LL)))) {
#line 386 "src/proof_emit.tr"
            __auto_type _t20233 = _TR_PTR_DEREF(sp);
            if (_t20233.tag == HirStmt_SExpr) {
                __auto_type e = _t20233.data.SExpr.expr;
#line 388 "src/proof_emit.tr"
                _scan_call_reuse_expr(e, stmts, (i + 1LL), in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
            } else if (_t20233.tag == HirStmt_SLet) {
                __auto_type val = _t20233.data.SLet.val;
#line 390 "src/proof_emit.tr"
                _scan_call_reuse_expr(val, stmts, (i + 1LL), in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
            } else if (_t20233.tag == HirStmt_SAssign) {
                __auto_type val = _t20233.data.SAssign.val;
#line 392 "src/proof_emit.tr"
                _scan_call_reuse_expr(val, stmts, (i + 1LL), in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
            } else if (_t20233.tag == HirStmt_SReturn) {
                __auto_type val = _t20233.data.SReturn.val;
#line 394 "src/proof_emit.tr"
                _scan_call_reuse_expr(val, stmts, (i + 1LL), in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
            } else if (_t20233.tag == HirStmt_SRaise) {
                __auto_type val = _t20233.data.SRaise.val;
#line 396 "src/proof_emit.tr"
                _scan_call_reuse_expr(val, stmts, (i + 1LL), in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
            } else if (_t20233.tag == HirStmt_SIf) {
                __auto_type c = _t20233.data.SIf.cond;
__auto_type tb = _t20233.data.SIf.then_b;
__auto_type eb = _t20233.data.SIf.else_b;
#line 398 "src/proof_emit.tr"
                _scan_call_reuse_expr(c, stmts, (i + 1LL), in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
#line 399 "src/proof_emit.tr"
                _scan_call_reuse_stmts(tb->stmts, in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
#line 400 "src/proof_emit.tr"
                _scan_call_reuse_stmts(eb->stmts, in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
            } else if (_t20233.tag == HirStmt_SWhile) {
                __auto_type c = _t20233.data.SWhile.cond;
__auto_type body = _t20233.data.SWhile.body;
#line 402 "src/proof_emit.tr"
                _scan_call_reuse_expr(c, stmts, (i + 1LL), true, param_names, fn_names, fn_param_cnt, force_cpy);
#line 403 "src/proof_emit.tr"
                _scan_call_reuse_stmts(body->stmts, true, param_names, fn_names, fn_param_cnt, force_cpy);
            } else if (1) {
                __auto_type _ = _t20233;
                /* pass */
            }
        }
#line 405 "src/proof_emit.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) TrStr _format_lean_stmt_list(List_TrStr* stmts, TrStr indent) {
#line 1988 "src/proof_emit.tr"
    if ((stmts->len == 0LL)) {
#line 1989 "src/proof_emit.tr"
        return _tr_str_lit_len("[]", 2LL);
    }
#line 1990 "src/proof_emit.tr"
    StringBuilder* sb = StringBuilder_init(((stmts->len * 24LL) + 16LL));
#line 1991 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("[", 1LL));
#line 1992 "src/proof_emit.tr"
    long long i = 0LL;
#line 1993 "src/proof_emit.tr"
    while ((i < stmts->len)) {
#line 1994 "src/proof_emit.tr"
        if ((i > 0LL)) {
#line 1995 "src/proof_emit.tr"
            StringBuilder_append(sb, _tr_str_lit_len(",\n", 2LL));
#line 1996 "src/proof_emit.tr"
            StringBuilder_append(sb, indent);
        }
#line 1997 "src/proof_emit.tr"
        ({ TrStr _sbt_t20234 = (List_TrStr_get(stmts, i)); StringBuilder_append(sb, _sbt_t20234); _tr_str_release(_sbt_t20234); });
#line 1998 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 1999 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 2000 "src/proof_emit.tr"
    return ({ StringObj* _uf_t20235 = (StringBuilder_to_string(sb)); __auto_type _wr = (StringObj_as_str(_uf_t20235)); { if (_uf_t20235) { if (_uf_t20235->data) _tr_free(_uf_t20235->data); _tr_free(_uf_t20235); } } _wr; });
}

__attribute__((hot)) TrStr _mode_str(long long m) {
#line 2003 "src/proof_emit.tr"
    if ((m == _MODE_BOR())) {
#line 2003 "src/proof_emit.tr"
        return _tr_str_lit_len(".bor", 4LL);
    }
#line 2004 "src/proof_emit.tr"
    if ((m == _MODE_CPY())) {
#line 2004 "src/proof_emit.tr"
        return _tr_str_lit_len(".cpy", 4LL);
    }
#line 2005 "src/proof_emit.tr"
    return _tr_str_lit_len(".mov", 4LL);
}

__attribute__((hot)) long long _mir_place_id(List_TrStr* names, TrStr nm) {
#line 2010 "src/proof_emit.tr"
    long long idx = _find_str(names, nm);
#line 2011 "src/proof_emit.tr"
    if ((idx >= 0LL)) {
#line 2011 "src/proof_emit.tr"
        return idx;
    }
#line 2012 "src/proof_emit.tr"
    List_TrStr_append(names, nm);
#line 2013 "src/proof_emit.tr"
    return (names->len - 1LL);
}

__attribute__((hot)) TrStr _format_nat_list(List_i64* xs) {
#line 2016 "src/proof_emit.tr"
    StringBuilder* sb = StringBuilder_init(((xs->len * 4LL) + 4LL));
#line 2017 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("[", 1LL));
#line 2018 "src/proof_emit.tr"
    long long i = 0LL;
#line 2019 "src/proof_emit.tr"
    while ((i < xs->len)) {
#line 2020 "src/proof_emit.tr"
        if ((i > 0LL)) {
#line 2020 "src/proof_emit.tr"
            StringBuilder_append(sb, _tr_str_lit_len(", ", 2LL));
        }
#line 2021 "src/proof_emit.tr"
        ({ TrStr _sbt_t20236 = (_tr_str_wrap(_tr_int_to_str((long long)(List_i64_get(xs, i))))); StringBuilder_append(sb, _sbt_t20236); _tr_str_release(_sbt_t20236); });
#line 2022 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 2023 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 2024 "src/proof_emit.tr"
    return ({ StringObj* _uf_t20237 = (StringBuilder_to_string(sb)); __auto_type _wr = (StringObj_as_str(_uf_t20237)); { if (_uf_t20237) { if (_uf_t20237->data) _tr_free(_uf_t20237->data); _tr_free(_uf_t20237); } } _wr; });
}

__attribute__((hot)) bool _mir_bag_eq(List_i64* a, List_i64* b) {
#line 2027 "src/proof_emit.tr"
    if ((a->len != b->len)) {
#line 2027 "src/proof_emit.tr"
        return false;
    }
#line 2028 "src/proof_emit.tr"
    long long i = 0LL;
#line 2029 "src/proof_emit.tr"
    while ((i < a->len)) {
#line 2030 "src/proof_emit.tr"
        long long x = List_i64_get(a, i);
#line 2031 "src/proof_emit.tr"
        long long ca = 0LL;
#line 2032 "src/proof_emit.tr"
        long long cb = 0LL;
#line 2033 "src/proof_emit.tr"
        long long j = 0LL;
#line 2034 "src/proof_emit.tr"
        while ((j < a->len)) {
#line 2035 "src/proof_emit.tr"
            if ((List_i64_get(a, j) == x)) {
#line 2035 "src/proof_emit.tr"
                ca = (ca + 1LL);
            }
#line 2036 "src/proof_emit.tr"
            j = (j + 1LL);
        }
#line 2037 "src/proof_emit.tr"
        j = 0LL;
#line 2038 "src/proof_emit.tr"
        while ((j < b->len)) {
#line 2039 "src/proof_emit.tr"
            if ((List_i64_get(b, j) == x)) {
#line 2039 "src/proof_emit.tr"
                cb = (cb + 1LL);
            }
#line 2040 "src/proof_emit.tr"
            j = (j + 1LL);
        }
#line 2041 "src/proof_emit.tr"
        if ((ca != cb)) {
#line 2041 "src/proof_emit.tr"
            return false;
        }
#line 2042 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 2043 "src/proof_emit.tr"
    return true;
}

__attribute__((hot)) bool _mir_rm_one(List_i64* xs, long long target) {
#line 2046 "src/proof_emit.tr"
    long long i = 0LL;
#line 2047 "src/proof_emit.tr"
    while ((i < xs->len)) {
#line 2048 "src/proof_emit.tr"
        if ((List_i64_get(xs, i) == target)) {
#line 2049 "src/proof_emit.tr"
            List_i64_set(xs, i, List_i64_get(xs, (xs->len - 1LL)));
#line 2050 "src/proof_emit.tr"
            List_i64_pop(xs);
#line 2051 "src/proof_emit.tr"
            return true;
        }
#line 2052 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 2053 "src/proof_emit.tr"
    return false;
}

__attribute__((hot)) List_i64* _mir_clone_ints(List_i64* xs) {
#line 2056 "src/proof_emit.tr"
    List_i64* out = (void*)List_i64_new();
#line 2057 "src/proof_emit.tr"
    long long i = 0LL;
#line 2058 "src/proof_emit.tr"
    while ((i < xs->len)) {
#line 2059 "src/proof_emit.tr"
        List_i64_append(out, List_i64_get(xs, i));
#line 2060 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 2061 "src/proof_emit.tr"
    return out;
}

__attribute__((hot)) bool _mir_apply_uses(List_i64* owned_ids, List_i64* cons, List_i64* borr, List_i64* live, List_i64* dup, List_TrStr* err_out, TrStr ctx) {
#line 2064 "src/proof_emit.tr"
    long long bi = 0LL;
#line 2065 "src/proof_emit.tr"
    while ((bi < borr->len)) {
#line 2066 "src/proof_emit.tr"
        long long b = List_i64_get(borr, bi);
#line 2067 "src/proof_emit.tr"
        if ((_has_int(owned_ids, b) && (!_has_int(live, b)))) {
#line 2068 "src/proof_emit.tr"
            ({ TrStr _at_t20238 = (_tr_strx_concatv((_tr_str_lit_len("MIR borrow use-after-drop in ", 29LL)), (ctx))); List_TrStr_append(err_out, _at_t20238); _tr_str_release(_at_t20238); });
#line 2069 "src/proof_emit.tr"
            return false;
        }
#line 2070 "src/proof_emit.tr"
        bi = (bi + 1LL);
    }
#line 2071 "src/proof_emit.tr"
    long long ci = 0LL;
#line 2072 "src/proof_emit.tr"
    while ((ci < cons->len)) {
#line 2073 "src/proof_emit.tr"
        long long c = List_i64_get(cons, ci);
#line 2074 "src/proof_emit.tr"
        if (_has_int(owned_ids, c)) {
#line 2075 "src/proof_emit.tr"
            if (_has_int(dup, c)) {
#line 2076 "src/proof_emit.tr"
                bool _r1 = _mir_rm_one(dup, c);
            } else if (_has_int(live, c)) {
#line 2078 "src/proof_emit.tr"
                bool _r2 = _mir_rm_one(live, c);
            } else {
#line 2080 "src/proof_emit.tr"
                ({ TrStr _at_t20239 = (_tr_strx_concatv((_tr_str_lit_len("MIR consume use-after-drop in ", 30LL)), (ctx))); List_TrStr_append(err_out, _at_t20239); _tr_str_release(_at_t20239); });
#line 2081 "src/proof_emit.tr"
                return false;
            }
        }
#line 2082 "src/proof_emit.tr"
        ci = (ci + 1LL);
    }
#line 2083 "src/proof_emit.tr"
    return true;
}

__attribute__((hot)) MirEmitStats* _emit_mir_program_lean(PerceusProgram* pprog, MirSummary* msum) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 2095 "src/proof_emit.tr"
    MirEmitStats* st = ((MirEmitStats*)_tr_obj_alloc(sizeof(MirEmitStats)));
#line 2096 "src/proof_emit.tr"
    st->ok = false;
#line 2097 "src/proof_emit.tr"
    TrStr _sfo_t20240 = st->error;
    st->error = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t20240);
#line 2098 "src/proof_emit.tr"
    TrStr _sfo_t20241 = st->lean;
    st->lean = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t20241);
#line 2099 "src/proof_emit.tr"
    st->n_fns = 0LL;
#line 2100 "src/proof_emit.tr"
    st->n_blocks = 0LL;
#line 2101 "src/proof_emit.tr"
    st->n_ops = 0LL;
#line 2102 "src/proof_emit.tr"
    st->n_edge_drops = 0LL;
#line 2104 "src/proof_emit.tr"
    List_TrStr* fn_defs = (void*)List_TrStr_new();
#line 2105 "src/proof_emit.tr"
    long long fn_i = 0LL;
#line 2106 "src/proof_emit.tr"
    while ((fn_i < pprog->functions->len)) {
#line 2107 "src/proof_emit.tr"
        PerceusFunction* pf = ((PerceusFunction*)List_ptr_get(pprog->functions, fn_i));
#line 2108 "src/proof_emit.tr"
        if ((!pf->total)) {
#line 2109 "src/proof_emit.tr"
            TrStr _sfo_t20243 = st->error;
            st->error = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR function '", 14LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is not total: ", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (pf->non_total_reason)); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(_sfo_t20243);
#line 2110 "src/proof_emit.tr"
            List_TrStr_free(fn_defs);
            return st;
        }
#line 2111 "src/proof_emit.tr"
        if ((pf->violations->len > 0LL)) {
#line 2112 "src/proof_emit.tr"
            TrStr _sfo_t20245 = st->error;
            st->error = ({ __auto_type _ord_t20244 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("Perceus violation in '", 22LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("': ", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20244); TrStr _tr_cr = (List_TrStr_get(pf->violations, 0LL)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
            _tr_str_release(_sfo_t20245);
#line 2113 "src/proof_emit.tr"
            List_TrStr_free(fn_defs);
            return st;
        }
#line 2114 "src/proof_emit.tr"
        if ((pf->blocks->len == 0LL)) {
#line 2115 "src/proof_emit.tr"
            fn_i = (fn_i + 1LL);
#line 2116 "src/proof_emit.tr"
            continue;
        }
#line 2118 "src/proof_emit.tr"
        List_TrStr* names = (void*)List_TrStr_new();
#line 2119 "src/proof_emit.tr"
        long long ri = 0LL;
#line 2120 "src/proof_emit.tr"
        while ((ri < pf->rc_places->items->len)) {
#line 2121 "src/proof_emit.tr"
            long long _pid = ({ TrStr _at_t20247 = (List_TrStr_get(pf->rc_places->items, ri)); __auto_type _wr = (_mir_place_id(names, _at_t20247)); _tr_str_release(_at_t20247); _wr; });
#line 2122 "src/proof_emit.tr"
            ri = (ri + 1LL);
        }
#line 2123 "src/proof_emit.tr"
        List_i64* owned_ids = (void*)List_i64_new();
#line 2124 "src/proof_emit.tr"
        ri = 0LL;
#line 2125 "src/proof_emit.tr"
        while ((ri < pf->rc_places->items->len)) {
#line 2126 "src/proof_emit.tr"
            TrStr nm = List_TrStr_get(pf->rc_places->items, ri);
#line 2127 "src/proof_emit.tr"
            if ((!LiveSet_has(pf->borrowed_params, nm))) {
#line 2128 "src/proof_emit.tr"
                List_i64_append(owned_ids, _mir_place_id(names, nm));
            }
#line 2129 "src/proof_emit.tr"
            ri = (ri + 1LL);
            _tr_str_release(nm);
        }
#line 2130 "src/proof_emit.tr"
        List_i64* init_live = (void*)List_i64_new();
#line 2131 "src/proof_emit.tr"
        ri = 0LL;
#line 2132 "src/proof_emit.tr"
        while ((ri < pf->consumed_params->items->len)) {
#line 2133 "src/proof_emit.tr"
            TrStr nm = List_TrStr_get(pf->consumed_params->items, ri);
#line 2134 "src/proof_emit.tr"
            if ((!LiveSet_has(pf->borrowed_params, nm))) {
#line 2135 "src/proof_emit.tr"
                long long id = _mir_place_id(names, nm);
#line 2136 "src/proof_emit.tr"
                if ((!_has_int(owned_ids, id))) {
#line 2137 "src/proof_emit.tr"
                    List_i64_append(owned_ids, id);
                }
#line 2138 "src/proof_emit.tr"
                if ((!_has_int(init_live, id))) {
#line 2139 "src/proof_emit.tr"
                    List_i64_append(init_live, id);
                }
            }
#line 2140 "src/proof_emit.tr"
            ri = (ri + 1LL);
            _tr_str_release(nm);
        }
#line 2142 "src/proof_emit.tr"
        long long n = pf->blocks->len;
#line 2143 "src/proof_emit.tr"
        List_bool* inv_seen = (void*)List_bool_new();
#line 2144 "src/proof_emit.tr"
        List_ptr* inv_sets = (void*)List_ptr_new();
#line 2145 "src/proof_emit.tr"
        long long bi = 0LL;
#line 2146 "src/proof_emit.tr"
        while ((bi < n)) {
#line 2147 "src/proof_emit.tr"
            List_bool_append(inv_seen, false);
#line 2148 "src/proof_emit.tr"
            List_ptr_append(inv_sets, (void*)List_i64_new());
#line 2149 "src/proof_emit.tr"
            bi = (bi + 1LL);
        }
#line 2151 "src/proof_emit.tr"
        List_bool_set(inv_seen, 0LL, true);
#line 2152 "src/proof_emit.tr"
        ({ List_ptr* _sl = inv_sets; long long _si = (long long)(0LL); void* _sn = _mir_clone_ints(init_live); void* _so = (_sl && _si >= 0 && (size_t)_si < _sl->len) ? _sl->data[_si] : (void*)0; List_ptr_set(_sl, _si, _sn); if (_so) _tr_ar_coll(_so, ({ static const _TrDropDesc _tdd_t20253 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20253; })); });
#line 2153 "src/proof_emit.tr"
        List_i64* work = (void*)List_i64_new();
#line 2154 "src/proof_emit.tr"
        List_i64_append(work, 0LL);
#line 2155 "src/proof_emit.tr"
        List_TrStr* err_out = (void*)List_TrStr_new();
#line 2157 "src/proof_emit.tr"
        List_TrStr* blk_leans = (void*)List_TrStr_new();
#line 2158 "src/proof_emit.tr"
        List_bool* blk_done = (void*)List_bool_new();
#line 2159 "src/proof_emit.tr"
        bi = 0LL;
#line 2160 "src/proof_emit.tr"
        { long long _ar_n_t20258 = (long long)(n); if (bi >= 0LL && bi < _ar_n_t20258 && (unsigned long long)(_ar_n_t20258 - bi) <= 16000000ULL) { if (blk_leans) List_TrStr_reserve(blk_leans, (long long)blk_leans->len + (_ar_n_t20258 - bi)); } }
        while ((bi < n)) {
#line 2161 "src/proof_emit.tr"
            List_TrStr_append(blk_leans, _tr_str_lit_len("", 0LL));
#line 2162 "src/proof_emit.tr"
            List_bool_append(blk_done, false);
#line 2163 "src/proof_emit.tr"
            bi = (bi + 1LL);
        }
#line 2165 "src/proof_emit.tr"
        while ((work->len > 0LL)) {
#line 2166 "src/proof_emit.tr"
            long long cur = List_i64_get(work, (work->len - 1LL));
#line 2167 "src/proof_emit.tr"
            List_i64_pop(work);
#line 2168 "src/proof_emit.tr"
            if (List_bool_get(blk_done, cur)) {
#line 2168 "src/proof_emit.tr"
                continue;
            }
#line 2169 "src/proof_emit.tr"
            List_bool_set(blk_done, cur, true);
#line 2170 "src/proof_emit.tr"
            PerceusBlock* blk = ((PerceusBlock*)List_ptr_get(pf->blocks, cur));
#line 2171 "src/proof_emit.tr"
            List_i64* live = _mir_clone_ints(List_ptr_get(inv_sets, cur));
#line 2172 "src/proof_emit.tr"
            List_i64* dup = (void*)List_i64_new();
#line 2173 "src/proof_emit.tr"
            List_TrStr* ops_lean = (void*)List_TrStr_new();
#line 2175 "src/proof_emit.tr"
            long long si = 0LL;
#line 2176 "src/proof_emit.tr"
            while ((si < blk->stmts->len)) {
#line 2177 "src/proof_emit.tr"
                MirStmt* sp = ((MirStmt*)List_ptr_get(blk->stmts, si));
#line 2178 "src/proof_emit.tr"
                __auto_type _t20262 = _TR_PTR_DEREF(sp);
                if (_t20262.tag == MirStmt_MDup) {
                    __auto_type p = _t20262.data.MDup.place;
#line 2180 "src/proof_emit.tr"
                    long long pid = _mir_place_id(names, p);
#line 2181 "src/proof_emit.tr"
                    if (_has_int(owned_ids, pid)) {
#line 2182 "src/proof_emit.tr"
                        if ((!_has_int(live, pid))) {
#line 2183 "src/proof_emit.tr"
                            TrStr _sfo_t20264 = st->error;
                            st->error = ({ __auto_type _ord_t20263 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR dup-after-drop of '", 23LL)), (p))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in ", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (pf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20263); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                            _tr_str_release(_sfo_t20264);
#line 2184 "src/proof_emit.tr"
                            List_TrStr_free(fn_defs);
                            _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20265 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20266 = {_TR_DK_LIST_PTR, &_tdd_t20265, 0}; &_tdd_t20266; }));
                            { MirEmitStats* _pr_ret_t20267 = (st); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20261; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20260 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20260; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20259 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20259; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20257 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20257; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20256 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20256; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20255 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20255; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20254 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20254; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20250 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20250; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20249 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20249; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20248 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20248; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20246 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20246; })); return _pr_ret_t20267; }
                        }
#line 2185 "src/proof_emit.tr"
                        List_i64_append(dup, pid);
                    }
#line 2186 "src/proof_emit.tr"
                    ({ TrStr _at_t20268 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pid)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("MirOp.mDup ", 11LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(ops_lean, _at_t20268); _tr_str_release(_at_t20268); });
                } else if (_t20262.tag == MirStmt_MDrop) {
                    __auto_type p = _t20262.data.MDrop.place;
#line 2188 "src/proof_emit.tr"
                    long long pid = _mir_place_id(names, p);
#line 2189 "src/proof_emit.tr"
                    if (((!_has_int(owned_ids, pid)) || (!_mir_rm_one(live, pid)))) {
#line 2190 "src/proof_emit.tr"
                        TrStr _sfo_t20270 = st->error;
                        st->error = ({ __auto_type _ord_t20269 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR double-drop or unowned drop of '", 36LL)), (p))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in ", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (pf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20269); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                        _tr_str_release(_sfo_t20270);
#line 2191 "src/proof_emit.tr"
                        List_TrStr_free(fn_defs);
                        _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20271 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20272 = {_TR_DK_LIST_PTR, &_tdd_t20271, 0}; &_tdd_t20272; }));
                        { MirEmitStats* _pr_ret_t20273 = (st); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20261; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20260 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20260; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20259 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20259; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20257 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20257; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20256 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20256; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20255 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20255; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20254 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20254; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20250 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20250; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20249 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20249; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20248 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20248; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20246 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20246; })); return _pr_ret_t20273; }
                    }
#line 2192 "src/proof_emit.tr"
                    ({ TrStr _at_t20274 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pid)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("MirOp.mDrop ", 12LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(ops_lean, _at_t20274); _tr_str_release(_at_t20274); });
                } else if (_t20262.tag == MirStmt_MDeclare) {
                    __auto_type p = _t20262.data.MDeclare.place;
__auto_type val = _t20262.data.MDeclare.value;
#line 2194 "src/proof_emit.tr"
                    List_TrStr* cons_s = (void*)List_TrStr_new();
#line 2195 "src/proof_emit.tr"
                    List_TrStr* borr_s = (void*)List_TrStr_new();
#line 2196 "src/proof_emit.tr"
                    _perceus_val_uses(val, msum, pf->rc_places, cons_s, borr_s);
#line 2197 "src/proof_emit.tr"
                    List_i64* cons = (void*)List_i64_new();
#line 2198 "src/proof_emit.tr"
                    List_i64* borr = (void*)List_i64_new();
#line 2199 "src/proof_emit.tr"
                    long long ui = 0LL;
#line 2200 "src/proof_emit.tr"
                    while ((ui < cons_s->len)) {
#line 2201 "src/proof_emit.tr"
                        ({ TrStr _at_t20279 = (List_TrStr_get(cons_s, ui)); List_i64_append(cons, _mir_place_id(names, _at_t20279)); _tr_str_release(_at_t20279); });
#line 2202 "src/proof_emit.tr"
                        ui = (ui + 1LL);
                    }
#line 2203 "src/proof_emit.tr"
                    ui = 0LL;
#line 2204 "src/proof_emit.tr"
                    while ((ui < borr_s->len)) {
#line 2205 "src/proof_emit.tr"
                        ({ TrStr _at_t20280 = (List_TrStr_get(borr_s, ui)); List_i64_append(borr, _mir_place_id(names, _at_t20280)); _tr_str_release(_at_t20280); });
#line 2206 "src/proof_emit.tr"
                        ui = (ui + 1LL);
                    }
#line 2207 "src/proof_emit.tr"
                    if (({ __auto_type _ord_t20281 = (_tr_strx_concatv((pf->name), (_tr_str_lit_len(".bb", 3LL)))); TrStr _at_t20282 = (({ TrStr _tr_cl = (_ord_t20281); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = ((!_mir_apply_uses(owned_ids, cons, borr, live, dup, err_out, _at_t20282))); _tr_str_release(_at_t20282); _wr; })) {
#line 2208 "src/proof_emit.tr"
                        TrStr _sfo_t20283 = st->error;
                        st->error = List_TrStr_get(err_out, 0LL);
                        _tr_str_release(_sfo_t20283);
#line 2209 "src/proof_emit.tr"
                        List_TrStr_free(cons_s);
                        List_TrStr_free(borr_s);
                        List_i64_free(cons);
                        List_i64_free(borr);
                        List_TrStr_free(fn_defs);
                        _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20284 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20285 = {_TR_DK_LIST_PTR, &_tdd_t20284, 0}; &_tdd_t20285; }));
                        { MirEmitStats* _pr_ret_t20286 = (st); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20261; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20260 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20260; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20259 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20259; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20257 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20257; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20256 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20256; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20255 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20255; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20254 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20254; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20250 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20250; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20249 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20249; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20248 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20248; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20246 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20246; })); return _pr_ret_t20286; }
                    }
#line 2210 "src/proof_emit.tr"
                    if ((dup->len != 0LL)) {
#line 2211 "src/proof_emit.tr"
                        TrStr _sfo_t20288 = st->error;
                        st->error = ({ __auto_type _ord_t20287 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR unmatched dup before decl '", 31LL)), (p))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in ", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (pf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20287); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                        _tr_str_release(_sfo_t20288);
#line 2212 "src/proof_emit.tr"
                        List_TrStr_free(cons_s);
                        List_TrStr_free(borr_s);
                        List_i64_free(cons);
                        List_i64_free(borr);
                        List_TrStr_free(fn_defs);
                        _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20289 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20290 = {_TR_DK_LIST_PTR, &_tdd_t20289, 0}; &_tdd_t20290; }));
                        { MirEmitStats* _pr_ret_t20291 = (st); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20261; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20260 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20260; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20259 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20259; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20257 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20257; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20256 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20256; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20255 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20255; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20254 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20254; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20250 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20250; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20249 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20249; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20248 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20248; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20246 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20246; })); return _pr_ret_t20291; }
                    }
#line 2213 "src/proof_emit.tr"
                    long long dst_id = _mir_place_id(names, p);
#line 2214 "src/proof_emit.tr"
                    if (_has_int(owned_ids, dst_id)) {
#line 2215 "src/proof_emit.tr"
                        if (_has_int(live, dst_id)) {
#line 2216 "src/proof_emit.tr"
                            TrStr _sfo_t20293 = st->error;
                            st->error = ({ __auto_type _ord_t20292 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR overwrite leak on '", 23LL)), (p))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in ", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (pf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20292); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                            _tr_str_release(_sfo_t20293);
#line 2217 "src/proof_emit.tr"
                            List_TrStr_free(cons_s);
                            List_TrStr_free(borr_s);
                            List_i64_free(cons);
                            List_i64_free(borr);
                            List_TrStr_free(fn_defs);
                            _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20294 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20295 = {_TR_DK_LIST_PTR, &_tdd_t20294, 0}; &_tdd_t20295; }));
                            { MirEmitStats* _pr_ret_t20296 = (st); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20261; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20260 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20260; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20259 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20259; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20257 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20257; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20256 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20256; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20255 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20255; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20254 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20254; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20250 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20250; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20249 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20249; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20248 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20248; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20246 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20246; })); return _pr_ret_t20296; }
                        }
#line 2218 "src/proof_emit.tr"
                        List_i64_append(live, dst_id);
                    }
#line 2219 "src/proof_emit.tr"
                    ({ __auto_type _ord_t20297 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst_id)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("MirOp.mDecl ", 12LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t20298 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t20297); TrStr _tr_cr = (_format_nat_list(cons)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20299 = (({ TrStr _tr_cl = (_ord_t20298); TrStr _tr_cr = (_format_nat_list(borr)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(ops_lean, _at_t20299); _tr_str_release(_at_t20299); });
                    List_TrStr_free(cons_s);
                    List_TrStr_free(borr_s);
                    List_i64_free(cons);
                    List_i64_free(borr);
                } else if (_t20262.tag == MirStmt_MAssign) {
                    __auto_type p = _t20262.data.MAssign.place;
__auto_type val = _t20262.data.MAssign.value;
#line 2221 "src/proof_emit.tr"
                    List_TrStr* cons_s = (void*)List_TrStr_new();
#line 2222 "src/proof_emit.tr"
                    List_TrStr* borr_s = (void*)List_TrStr_new();
#line 2223 "src/proof_emit.tr"
                    _perceus_val_uses(val, msum, pf->rc_places, cons_s, borr_s);
#line 2224 "src/proof_emit.tr"
                    List_i64* cons = (void*)List_i64_new();
#line 2225 "src/proof_emit.tr"
                    List_i64* borr = (void*)List_i64_new();
#line 2226 "src/proof_emit.tr"
                    long long ui = 0LL;
#line 2227 "src/proof_emit.tr"
                    while ((ui < cons_s->len)) {
#line 2228 "src/proof_emit.tr"
                        ({ TrStr _at_t20304 = (List_TrStr_get(cons_s, ui)); List_i64_append(cons, _mir_place_id(names, _at_t20304)); _tr_str_release(_at_t20304); });
#line 2229 "src/proof_emit.tr"
                        ui = (ui + 1LL);
                    }
#line 2230 "src/proof_emit.tr"
                    ui = 0LL;
#line 2231 "src/proof_emit.tr"
                    while ((ui < borr_s->len)) {
#line 2232 "src/proof_emit.tr"
                        ({ TrStr _at_t20305 = (List_TrStr_get(borr_s, ui)); List_i64_append(borr, _mir_place_id(names, _at_t20305)); _tr_str_release(_at_t20305); });
#line 2233 "src/proof_emit.tr"
                        ui = (ui + 1LL);
                    }
#line 2234 "src/proof_emit.tr"
                    if (({ __auto_type _ord_t20306 = (_tr_strx_concatv((pf->name), (_tr_str_lit_len(".bb", 3LL)))); TrStr _at_t20307 = (({ TrStr _tr_cl = (_ord_t20306); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = ((!_mir_apply_uses(owned_ids, cons, borr, live, dup, err_out, _at_t20307))); _tr_str_release(_at_t20307); _wr; })) {
#line 2235 "src/proof_emit.tr"
                        TrStr _sfo_t20308 = st->error;
                        st->error = List_TrStr_get(err_out, 0LL);
                        _tr_str_release(_sfo_t20308);
#line 2236 "src/proof_emit.tr"
                        List_TrStr_free(cons_s);
                        List_TrStr_free(borr_s);
                        List_i64_free(cons);
                        List_i64_free(borr);
                        List_TrStr_free(fn_defs);
                        _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20309 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20310 = {_TR_DK_LIST_PTR, &_tdd_t20309, 0}; &_tdd_t20310; }));
                        { MirEmitStats* _pr_ret_t20311 = (st); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20261; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20260 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20260; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20259 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20259; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20257 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20257; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20256 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20256; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20255 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20255; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20254 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20254; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20250 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20250; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20249 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20249; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20248 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20248; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20246 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20246; })); return _pr_ret_t20311; }
                    }
#line 2237 "src/proof_emit.tr"
                    if ((dup->len != 0LL)) {
#line 2238 "src/proof_emit.tr"
                        TrStr _sfo_t20313 = st->error;
                        st->error = ({ __auto_type _ord_t20312 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR unmatched dup before assign '", 33LL)), (p))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in ", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (pf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20312); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                        _tr_str_release(_sfo_t20313);
#line 2239 "src/proof_emit.tr"
                        List_TrStr_free(cons_s);
                        List_TrStr_free(borr_s);
                        List_i64_free(cons);
                        List_i64_free(borr);
                        List_TrStr_free(fn_defs);
                        _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20314 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20315 = {_TR_DK_LIST_PTR, &_tdd_t20314, 0}; &_tdd_t20315; }));
                        { MirEmitStats* _pr_ret_t20316 = (st); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20261; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20260 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20260; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20259 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20259; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20257 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20257; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20256 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20256; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20255 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20255; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20254 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20254; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20250 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20250; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20249 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20249; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20248 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20248; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20246 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20246; })); return _pr_ret_t20316; }
                    }
#line 2240 "src/proof_emit.tr"
                    long long dst_id = _mir_place_id(names, p);
#line 2241 "src/proof_emit.tr"
                    if (_has_int(owned_ids, dst_id)) {
#line 2242 "src/proof_emit.tr"
                        if (_has_int(live, dst_id)) {
#line 2243 "src/proof_emit.tr"
                            TrStr _sfo_t20318 = st->error;
                            st->error = ({ __auto_type _ord_t20317 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR overwrite leak on '", 23LL)), (p))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in ", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (pf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20317); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                            _tr_str_release(_sfo_t20318);
#line 2244 "src/proof_emit.tr"
                            List_TrStr_free(cons_s);
                            List_TrStr_free(borr_s);
                            List_i64_free(cons);
                            List_i64_free(borr);
                            List_TrStr_free(fn_defs);
                            _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20319 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20320 = {_TR_DK_LIST_PTR, &_tdd_t20319, 0}; &_tdd_t20320; }));
                            { MirEmitStats* _pr_ret_t20321 = (st); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20261; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20260 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20260; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20259 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20259; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20257 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20257; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20256 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20256; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20255 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20255; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20254 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20254; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20250 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20250; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20249 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20249; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20248 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20248; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20246 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20246; })); return _pr_ret_t20321; }
                        }
#line 2245 "src/proof_emit.tr"
                        List_i64_append(live, dst_id);
                    }
#line 2246 "src/proof_emit.tr"
                    ({ __auto_type _ord_t20322 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst_id)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("MirOp.mAssign ", 14LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t20323 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t20322); TrStr _tr_cr = (_format_nat_list(cons)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20324 = (({ TrStr _tr_cl = (_ord_t20323); TrStr _tr_cr = (_format_nat_list(borr)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(ops_lean, _at_t20324); _tr_str_release(_at_t20324); });
                    List_TrStr_free(cons_s);
                    List_TrStr_free(borr_s);
                    List_i64_free(cons);
                    List_i64_free(borr);
                } else if (_t20262.tag == MirStmt_MEval) {
                    __auto_type val = _t20262.data.MEval.value;
#line 2248 "src/proof_emit.tr"
                    List_TrStr* cons_s = (void*)List_TrStr_new();
#line 2249 "src/proof_emit.tr"
                    List_TrStr* borr_s = (void*)List_TrStr_new();
#line 2250 "src/proof_emit.tr"
                    _perceus_expr_uses(val, msum, pf->rc_places, cons_s, borr_s);
#line 2251 "src/proof_emit.tr"
                    List_i64* cons = (void*)List_i64_new();
#line 2252 "src/proof_emit.tr"
                    List_i64* borr = (void*)List_i64_new();
#line 2253 "src/proof_emit.tr"
                    long long ui = 0LL;
#line 2254 "src/proof_emit.tr"
                    while ((ui < cons_s->len)) {
#line 2255 "src/proof_emit.tr"
                        ({ TrStr _at_t20329 = (List_TrStr_get(cons_s, ui)); List_i64_append(cons, _mir_place_id(names, _at_t20329)); _tr_str_release(_at_t20329); });
#line 2256 "src/proof_emit.tr"
                        ui = (ui + 1LL);
                    }
#line 2257 "src/proof_emit.tr"
                    ui = 0LL;
#line 2258 "src/proof_emit.tr"
                    while ((ui < borr_s->len)) {
#line 2259 "src/proof_emit.tr"
                        ({ TrStr _at_t20330 = (List_TrStr_get(borr_s, ui)); List_i64_append(borr, _mir_place_id(names, _at_t20330)); _tr_str_release(_at_t20330); });
#line 2260 "src/proof_emit.tr"
                        ui = (ui + 1LL);
                    }
#line 2261 "src/proof_emit.tr"
                    if (({ __auto_type _ord_t20331 = (_tr_strx_concatv((pf->name), (_tr_str_lit_len(".bb", 3LL)))); TrStr _at_t20332 = (({ TrStr _tr_cl = (_ord_t20331); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = ((!_mir_apply_uses(owned_ids, cons, borr, live, dup, err_out, _at_t20332))); _tr_str_release(_at_t20332); _wr; })) {
#line 2262 "src/proof_emit.tr"
                        TrStr _sfo_t20333 = st->error;
                        st->error = List_TrStr_get(err_out, 0LL);
                        _tr_str_release(_sfo_t20333);
#line 2263 "src/proof_emit.tr"
                        List_TrStr_free(cons_s);
                        List_TrStr_free(borr_s);
                        List_i64_free(cons);
                        List_i64_free(borr);
                        List_TrStr_free(fn_defs);
                        _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20334 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20335 = {_TR_DK_LIST_PTR, &_tdd_t20334, 0}; &_tdd_t20335; }));
                        { MirEmitStats* _pr_ret_t20336 = (st); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20261; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20260 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20260; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20259 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20259; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20257 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20257; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20256 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20256; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20255 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20255; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20254 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20254; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20250 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20250; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20249 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20249; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20248 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20248; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20246 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20246; })); return _pr_ret_t20336; }
                    }
#line 2264 "src/proof_emit.tr"
                    if ((dup->len != 0LL)) {
#line 2265 "src/proof_emit.tr"
                        TrStr _sfo_t20338 = st->error;
                        st->error = ({ __auto_type _ord_t20337 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR unmatched dup at eval in ", 29LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20337); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                        _tr_str_release(_sfo_t20338);
#line 2266 "src/proof_emit.tr"
                        List_TrStr_free(cons_s);
                        List_TrStr_free(borr_s);
                        List_i64_free(cons);
                        List_i64_free(borr);
                        List_TrStr_free(fn_defs);
                        _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20339 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20340 = {_TR_DK_LIST_PTR, &_tdd_t20339, 0}; &_tdd_t20340; }));
                        { MirEmitStats* _pr_ret_t20341 = (st); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20261; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20260 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20260; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20259 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20259; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20257 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20257; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20256 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20256; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20255 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20255; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20254 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20254; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20250 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20250; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20249 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20249; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20248 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20248; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20246 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20246; })); return _pr_ret_t20341; }
                    }
#line 2267 "src/proof_emit.tr"
                    ({ __auto_type _ord_t20342 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_format_nat_list(cons)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("MirOp.mEval ", 12LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20343 = (({ TrStr _tr_cl = (_ord_t20342); TrStr _tr_cr = (_format_nat_list(borr)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(ops_lean, _at_t20343); _tr_str_release(_at_t20343); });
                    List_TrStr_free(cons_s);
                    List_TrStr_free(borr_s);
                    List_i64_free(cons);
                    List_i64_free(borr);
                }
#line 2268 "src/proof_emit.tr"
                si = (si + 1LL);
            }
#line 2269 "src/proof_emit.tr"
            st->n_ops = (st->n_ops + ops_lean->len);
#line 2271 "src/proof_emit.tr"
            TrStr term_lean = _tr_str_lit_len("MirTerm.tReturnVoid", 19LL);
#line 2272 "src/proof_emit.tr"
            List_i64* succs = (void*)List_i64_new();
#line 2273 "src/proof_emit.tr"
            __auto_type _t20345 = _TR_PTR_DEREF(blk->term);
            if (_t20345.tag == MirTerm_TGoto) {
                __auto_type tgt = _t20345.data.TGoto.target;
#line 2275 "src/proof_emit.tr"
                if ((dup->len != 0LL)) {
#line 2276 "src/proof_emit.tr"
                    TrStr _sfo_t20347 = st->error;
                    st->error = ({ __auto_type _ord_t20346 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR unmatched dup at goto in ", 29LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20346); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                    _tr_str_release(_sfo_t20347);
#line 2277 "src/proof_emit.tr"
                    List_TrStr_free(fn_defs);
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20348 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20349 = {_TR_DK_LIST_PTR, &_tdd_t20348, 0}; &_tdd_t20349; }));
                    { MirEmitStats* _pr_ret_t20350 = (st); _tr_drop_val((void*)(succs), ({ static const _TrDropDesc _tdd_t20344 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20344; })); _tr_str_release(term_lean); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20261; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20260 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20260; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20259 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20259; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20257 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20257; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20256 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20256; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20255 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20255; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20254 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20254; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20250 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20250; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20249 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20249; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20248 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20248; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20246 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20246; })); return _pr_ret_t20350; }
                }
#line 2278 "src/proof_emit.tr"
                TrStr _strtmp_t20351 = ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(tgt)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("MirTerm.tGoto ", 14LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
                _tr_str_release(term_lean);
                term_lean = _strtmp_t20351;
#line 2279 "src/proof_emit.tr"
                List_i64_append(succs, tgt);
            } else if (_t20345.tag == MirTerm_TBranch) {
                __auto_type cond = _t20345.data.TBranch.cond;
__auto_type tb = _t20345.data.TBranch.t;
__auto_type eb = _t20345.data.TBranch.e;
#line 2281 "src/proof_emit.tr"
                List_TrStr* cons_s = (void*)List_TrStr_new();
#line 2282 "src/proof_emit.tr"
                List_TrStr* borr_s = (void*)List_TrStr_new();
#line 2283 "src/proof_emit.tr"
                _perceus_expr_uses(cond, msum, pf->rc_places, cons_s, borr_s);
#line 2284 "src/proof_emit.tr"
                List_i64* cons = (void*)List_i64_new();
#line 2285 "src/proof_emit.tr"
                List_i64* borr = (void*)List_i64_new();
#line 2286 "src/proof_emit.tr"
                long long ui = 0LL;
#line 2287 "src/proof_emit.tr"
                while ((ui < cons_s->len)) {
#line 2288 "src/proof_emit.tr"
                    ({ TrStr _at_t20356 = (List_TrStr_get(cons_s, ui)); List_i64_append(cons, _mir_place_id(names, _at_t20356)); _tr_str_release(_at_t20356); });
#line 2289 "src/proof_emit.tr"
                    ui = (ui + 1LL);
                }
#line 2290 "src/proof_emit.tr"
                ui = 0LL;
#line 2291 "src/proof_emit.tr"
                while ((ui < borr_s->len)) {
#line 2292 "src/proof_emit.tr"
                    ({ TrStr _at_t20357 = (List_TrStr_get(borr_s, ui)); List_i64_append(borr, _mir_place_id(names, _at_t20357)); _tr_str_release(_at_t20357); });
#line 2293 "src/proof_emit.tr"
                    ui = (ui + 1LL);
                }
#line 2294 "src/proof_emit.tr"
                if (({ __auto_type _ord_t20358 = (_tr_strx_concatv((pf->name), (_tr_str_lit_len(".bb", 3LL)))); TrStr _at_t20359 = (({ TrStr _tr_cl = (_ord_t20358); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = ((!_mir_apply_uses(owned_ids, cons, borr, live, dup, err_out, _at_t20359))); _tr_str_release(_at_t20359); _wr; })) {
#line 2295 "src/proof_emit.tr"
                    TrStr _sfo_t20360 = st->error;
                    st->error = List_TrStr_get(err_out, 0LL);
                    _tr_str_release(_sfo_t20360);
#line 2296 "src/proof_emit.tr"
                    List_TrStr_free(cons_s);
                    List_TrStr_free(borr_s);
                    List_i64_free(cons);
                    List_i64_free(borr);
                    List_TrStr_free(fn_defs);
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20361 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20362 = {_TR_DK_LIST_PTR, &_tdd_t20361, 0}; &_tdd_t20362; }));
                    { MirEmitStats* _pr_ret_t20363 = (st); _tr_drop_val((void*)(succs), ({ static const _TrDropDesc _tdd_t20344 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20344; })); _tr_str_release(term_lean); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20261; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20260 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20260; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20259 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20259; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20257 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20257; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20256 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20256; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20255 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20255; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20254 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20254; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20250 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20250; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20249 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20249; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20248 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20248; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20246 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20246; })); return _pr_ret_t20363; }
                }
#line 2297 "src/proof_emit.tr"
                if ((dup->len != 0LL)) {
#line 2298 "src/proof_emit.tr"
                    TrStr _sfo_t20365 = st->error;
                    st->error = ({ __auto_type _ord_t20364 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR unmatched dup at branch in ", 31LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20364); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                    _tr_str_release(_sfo_t20365);
#line 2299 "src/proof_emit.tr"
                    List_TrStr_free(cons_s);
                    List_TrStr_free(borr_s);
                    List_i64_free(cons);
                    List_i64_free(borr);
                    List_TrStr_free(fn_defs);
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20366 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20367 = {_TR_DK_LIST_PTR, &_tdd_t20366, 0}; &_tdd_t20367; }));
                    { MirEmitStats* _pr_ret_t20368 = (st); _tr_drop_val((void*)(succs), ({ static const _TrDropDesc _tdd_t20344 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20344; })); _tr_str_release(term_lean); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20261; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20260 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20260; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20259 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20259; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20257 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20257; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20256 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20256; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20255 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20255; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20254 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20254; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20250 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20250; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20249 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20249; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20248 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20248; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20246 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20246; })); return _pr_ret_t20368; }
                }
#line 2300 "src/proof_emit.tr"
                TrStr _strtmp_t20372 = ({ __auto_type _ord_t20369 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_format_nat_list(cons)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("MirTerm.tBranch ", 16LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t20370 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t20369); TrStr _tr_cr = (_format_nat_list(borr)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t20371 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t20370); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(tb)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20371); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(eb)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                _tr_str_release(term_lean);
                term_lean = _strtmp_t20372;
#line 2301 "src/proof_emit.tr"
                List_i64_append(succs, tb);
#line 2302 "src/proof_emit.tr"
                List_i64_append(succs, eb);
                List_TrStr_free(cons_s);
                List_TrStr_free(borr_s);
                List_i64_free(cons);
                List_i64_free(borr);
            } else if (_t20345.tag == MirTerm_TUnwindBranch) {
                __auto_type expr = _t20345.data.TUnwindBranch.expr;
__auto_type ok_b = _t20345.data.TUnwindBranch.ok_bb;
__auto_type err_b = _t20345.data.TUnwindBranch.err_bb;
#line 2304 "src/proof_emit.tr"
                List_TrStr* cons_s = (void*)List_TrStr_new();
#line 2305 "src/proof_emit.tr"
                List_TrStr* borr_s = (void*)List_TrStr_new();
#line 2306 "src/proof_emit.tr"
                _perceus_expr_uses(expr, msum, pf->rc_places, cons_s, borr_s);
#line 2307 "src/proof_emit.tr"
                List_i64* cons = (void*)List_i64_new();
#line 2308 "src/proof_emit.tr"
                List_i64* borr = (void*)List_i64_new();
#line 2309 "src/proof_emit.tr"
                long long ui = 0LL;
#line 2310 "src/proof_emit.tr"
                while ((ui < cons_s->len)) {
#line 2311 "src/proof_emit.tr"
                    ({ TrStr _at_t20377 = (List_TrStr_get(cons_s, ui)); List_i64_append(cons, _mir_place_id(names, _at_t20377)); _tr_str_release(_at_t20377); });
#line 2312 "src/proof_emit.tr"
                    ui = (ui + 1LL);
                }
#line 2313 "src/proof_emit.tr"
                ui = 0LL;
#line 2314 "src/proof_emit.tr"
                while ((ui < borr_s->len)) {
#line 2315 "src/proof_emit.tr"
                    ({ TrStr _at_t20378 = (List_TrStr_get(borr_s, ui)); List_i64_append(borr, _mir_place_id(names, _at_t20378)); _tr_str_release(_at_t20378); });
#line 2316 "src/proof_emit.tr"
                    ui = (ui + 1LL);
                }
#line 2317 "src/proof_emit.tr"
                if (({ __auto_type _ord_t20379 = (_tr_strx_concatv((pf->name), (_tr_str_lit_len(".bb", 3LL)))); TrStr _at_t20380 = (({ TrStr _tr_cl = (_ord_t20379); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = ((!_mir_apply_uses(owned_ids, cons, borr, live, dup, err_out, _at_t20380))); _tr_str_release(_at_t20380); _wr; })) {
#line 2318 "src/proof_emit.tr"
                    TrStr _sfo_t20381 = st->error;
                    st->error = List_TrStr_get(err_out, 0LL);
                    _tr_str_release(_sfo_t20381);
#line 2319 "src/proof_emit.tr"
                    List_TrStr_free(cons_s);
                    List_TrStr_free(borr_s);
                    List_i64_free(cons);
                    List_i64_free(borr);
                    List_TrStr_free(fn_defs);
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20382 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20383 = {_TR_DK_LIST_PTR, &_tdd_t20382, 0}; &_tdd_t20383; }));
                    { MirEmitStats* _pr_ret_t20384 = (st); _tr_drop_val((void*)(succs), ({ static const _TrDropDesc _tdd_t20344 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20344; })); _tr_str_release(term_lean); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20261; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20260 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20260; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20259 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20259; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20257 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20257; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20256 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20256; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20255 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20255; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20254 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20254; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20250 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20250; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20249 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20249; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20248 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20248; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20246 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20246; })); return _pr_ret_t20384; }
                }
#line 2320 "src/proof_emit.tr"
                if ((dup->len != 0LL)) {
#line 2321 "src/proof_emit.tr"
                    TrStr _sfo_t20386 = st->error;
                    st->error = ({ __auto_type _ord_t20385 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR unmatched dup at unwind in ", 31LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20385); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                    _tr_str_release(_sfo_t20386);
#line 2322 "src/proof_emit.tr"
                    List_TrStr_free(cons_s);
                    List_TrStr_free(borr_s);
                    List_i64_free(cons);
                    List_i64_free(borr);
                    List_TrStr_free(fn_defs);
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20387 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20388 = {_TR_DK_LIST_PTR, &_tdd_t20387, 0}; &_tdd_t20388; }));
                    { MirEmitStats* _pr_ret_t20389 = (st); _tr_drop_val((void*)(succs), ({ static const _TrDropDesc _tdd_t20344 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20344; })); _tr_str_release(term_lean); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20261; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20260 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20260; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20259 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20259; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20257 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20257; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20256 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20256; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20255 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20255; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20254 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20254; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20250 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20250; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20249 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20249; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20248 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20248; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20246 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20246; })); return _pr_ret_t20389; }
                }
#line 2323 "src/proof_emit.tr"
                TrStr _strtmp_t20393 = ({ __auto_type _ord_t20390 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_format_nat_list(cons)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("MirTerm.tUnwind ", 16LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t20391 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t20390); TrStr _tr_cr = (_format_nat_list(borr)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t20392 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t20391); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ok_b)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20392); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(err_b)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                _tr_str_release(term_lean);
                term_lean = _strtmp_t20393;
#line 2324 "src/proof_emit.tr"
                List_i64_append(succs, ok_b);
#line 2325 "src/proof_emit.tr"
                List_i64_append(succs, err_b);
                List_TrStr_free(cons_s);
                List_TrStr_free(borr_s);
                List_i64_free(cons);
                List_i64_free(borr);
            } else if (_t20345.tag == MirTerm_TReturn) {
                __auto_type rv = _t20345.data.TReturn.value;
#line 2327 "src/proof_emit.tr"
                List_TrStr* cons_s = (void*)List_TrStr_new();
#line 2328 "src/proof_emit.tr"
                List_TrStr* borr_s = (void*)List_TrStr_new();
#line 2329 "src/proof_emit.tr"
                _perceus_val_uses(rv, msum, pf->rc_places, cons_s, borr_s);
#line 2330 "src/proof_emit.tr"
                List_i64* cons = (void*)List_i64_new();
#line 2331 "src/proof_emit.tr"
                List_i64* borr = (void*)List_i64_new();
#line 2332 "src/proof_emit.tr"
                long long ui = 0LL;
#line 2333 "src/proof_emit.tr"
                while ((ui < cons_s->len)) {
#line 2334 "src/proof_emit.tr"
                    ({ TrStr _at_t20398 = (List_TrStr_get(cons_s, ui)); List_i64_append(cons, _mir_place_id(names, _at_t20398)); _tr_str_release(_at_t20398); });
#line 2335 "src/proof_emit.tr"
                    ui = (ui + 1LL);
                }
#line 2336 "src/proof_emit.tr"
                ui = 0LL;
#line 2337 "src/proof_emit.tr"
                while ((ui < borr_s->len)) {
#line 2338 "src/proof_emit.tr"
                    ({ TrStr _at_t20399 = (List_TrStr_get(borr_s, ui)); List_i64_append(borr, _mir_place_id(names, _at_t20399)); _tr_str_release(_at_t20399); });
#line 2339 "src/proof_emit.tr"
                    ui = (ui + 1LL);
                }
#line 2340 "src/proof_emit.tr"
                if (({ __auto_type _ord_t20400 = (_tr_strx_concatv((pf->name), (_tr_str_lit_len(".bb", 3LL)))); TrStr _at_t20401 = (({ TrStr _tr_cl = (_ord_t20400); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = ((!_mir_apply_uses(owned_ids, cons, borr, live, dup, err_out, _at_t20401))); _tr_str_release(_at_t20401); _wr; })) {
#line 2341 "src/proof_emit.tr"
                    TrStr _sfo_t20402 = st->error;
                    st->error = List_TrStr_get(err_out, 0LL);
                    _tr_str_release(_sfo_t20402);
#line 2342 "src/proof_emit.tr"
                    List_TrStr_free(cons_s);
                    List_TrStr_free(borr_s);
                    List_i64_free(cons);
                    List_i64_free(borr);
                    List_TrStr_free(fn_defs);
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20403 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20404 = {_TR_DK_LIST_PTR, &_tdd_t20403, 0}; &_tdd_t20404; }));
                    { MirEmitStats* _pr_ret_t20405 = (st); _tr_drop_val((void*)(succs), ({ static const _TrDropDesc _tdd_t20344 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20344; })); _tr_str_release(term_lean); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20261; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20260 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20260; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20259 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20259; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20257 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20257; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20256 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20256; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20255 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20255; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20254 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20254; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20250 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20250; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20249 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20249; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20248 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20248; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20246 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20246; })); return _pr_ret_t20405; }
                }
#line 2343 "src/proof_emit.tr"
                if (((dup->len != 0LL) || (live->len != 0LL))) {
#line 2344 "src/proof_emit.tr"
                    TrStr _sfo_t20407 = st->error;
                    st->error = ({ __auto_type _ord_t20406 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR leak or unmatched dup at return in ", 39LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20406); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                    _tr_str_release(_sfo_t20407);
#line 2345 "src/proof_emit.tr"
                    List_TrStr_free(cons_s);
                    List_TrStr_free(borr_s);
                    List_i64_free(cons);
                    List_i64_free(borr);
                    List_TrStr_free(fn_defs);
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20408 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20409 = {_TR_DK_LIST_PTR, &_tdd_t20408, 0}; &_tdd_t20409; }));
                    { MirEmitStats* _pr_ret_t20410 = (st); _tr_drop_val((void*)(succs), ({ static const _TrDropDesc _tdd_t20344 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20344; })); _tr_str_release(term_lean); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20261; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20260 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20260; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20259 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20259; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20257 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20257; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20256 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20256; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20255 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20255; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20254 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20254; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20250 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20250; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20249 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20249; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20248 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20248; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20246 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20246; })); return _pr_ret_t20410; }
                }
#line 2346 "src/proof_emit.tr"
                TrStr _strtmp_t20412 = ({ __auto_type _ord_t20411 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_format_nat_list(cons)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("MirTerm.tReturn ", 16LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20411); TrStr _tr_cr = (_format_nat_list(borr)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                _tr_str_release(term_lean);
                term_lean = _strtmp_t20412;
                List_TrStr_free(cons_s);
                List_TrStr_free(borr_s);
                List_i64_free(cons);
                List_i64_free(borr);
            } else if (_t20345.tag == MirTerm_TRaise) {
                __auto_type rv = _t20345.data.TRaise.value;
#line 2348 "src/proof_emit.tr"
                List_TrStr* cons_s = (void*)List_TrStr_new();
#line 2349 "src/proof_emit.tr"
                List_TrStr* borr_s = (void*)List_TrStr_new();
#line 2350 "src/proof_emit.tr"
                _perceus_val_uses(rv, msum, pf->rc_places, cons_s, borr_s);
#line 2351 "src/proof_emit.tr"
                List_i64* cons = (void*)List_i64_new();
#line 2352 "src/proof_emit.tr"
                List_i64* borr = (void*)List_i64_new();
#line 2353 "src/proof_emit.tr"
                long long ui = 0LL;
#line 2354 "src/proof_emit.tr"
                while ((ui < cons_s->len)) {
#line 2355 "src/proof_emit.tr"
                    ({ TrStr _at_t20417 = (List_TrStr_get(cons_s, ui)); List_i64_append(cons, _mir_place_id(names, _at_t20417)); _tr_str_release(_at_t20417); });
#line 2356 "src/proof_emit.tr"
                    ui = (ui + 1LL);
                }
#line 2357 "src/proof_emit.tr"
                ui = 0LL;
#line 2358 "src/proof_emit.tr"
                while ((ui < borr_s->len)) {
#line 2359 "src/proof_emit.tr"
                    ({ TrStr _at_t20418 = (List_TrStr_get(borr_s, ui)); List_i64_append(borr, _mir_place_id(names, _at_t20418)); _tr_str_release(_at_t20418); });
#line 2360 "src/proof_emit.tr"
                    ui = (ui + 1LL);
                }
#line 2361 "src/proof_emit.tr"
                if (({ __auto_type _ord_t20419 = (_tr_strx_concatv((pf->name), (_tr_str_lit_len(".bb", 3LL)))); TrStr _at_t20420 = (({ TrStr _tr_cl = (_ord_t20419); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = ((!_mir_apply_uses(owned_ids, cons, borr, live, dup, err_out, _at_t20420))); _tr_str_release(_at_t20420); _wr; })) {
#line 2362 "src/proof_emit.tr"
                    TrStr _sfo_t20421 = st->error;
                    st->error = List_TrStr_get(err_out, 0LL);
                    _tr_str_release(_sfo_t20421);
#line 2363 "src/proof_emit.tr"
                    List_TrStr_free(cons_s);
                    List_TrStr_free(borr_s);
                    List_i64_free(cons);
                    List_i64_free(borr);
                    List_TrStr_free(fn_defs);
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20422 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20423 = {_TR_DK_LIST_PTR, &_tdd_t20422, 0}; &_tdd_t20423; }));
                    { MirEmitStats* _pr_ret_t20424 = (st); _tr_drop_val((void*)(succs), ({ static const _TrDropDesc _tdd_t20344 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20344; })); _tr_str_release(term_lean); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20261; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20260 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20260; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20259 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20259; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20257 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20257; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20256 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20256; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20255 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20255; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20254 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20254; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20250 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20250; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20249 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20249; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20248 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20248; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20246 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20246; })); return _pr_ret_t20424; }
                }
#line 2364 "src/proof_emit.tr"
                if (((dup->len != 0LL) || (live->len != 0LL))) {
#line 2365 "src/proof_emit.tr"
                    TrStr _sfo_t20426 = st->error;
                    st->error = ({ __auto_type _ord_t20425 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR leak or unmatched dup at raise in ", 38LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20425); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                    _tr_str_release(_sfo_t20426);
#line 2366 "src/proof_emit.tr"
                    List_TrStr_free(cons_s);
                    List_TrStr_free(borr_s);
                    List_i64_free(cons);
                    List_i64_free(borr);
                    List_TrStr_free(fn_defs);
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20427 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20428 = {_TR_DK_LIST_PTR, &_tdd_t20427, 0}; &_tdd_t20428; }));
                    { MirEmitStats* _pr_ret_t20429 = (st); _tr_drop_val((void*)(succs), ({ static const _TrDropDesc _tdd_t20344 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20344; })); _tr_str_release(term_lean); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20261; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20260 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20260; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20259 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20259; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20257 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20257; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20256 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20256; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20255 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20255; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20254 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20254; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20250 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20250; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20249 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20249; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20248 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20248; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20246 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20246; })); return _pr_ret_t20429; }
                }
#line 2367 "src/proof_emit.tr"
                TrStr _strtmp_t20431 = ({ __auto_type _ord_t20430 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_format_nat_list(cons)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("MirTerm.tRaise ", 15LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20430); TrStr _tr_cr = (_format_nat_list(borr)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                _tr_str_release(term_lean);
                term_lean = _strtmp_t20431;
                List_TrStr_free(cons_s);
                List_TrStr_free(borr_s);
                List_i64_free(cons);
                List_i64_free(borr);
            } else if (_t20345.tag == MirTerm_TReturnVoid) {
#line 2369 "src/proof_emit.tr"
                if (((dup->len != 0LL) || (live->len != 0LL))) {
#line 2370 "src/proof_emit.tr"
                    TrStr _sfo_t20433 = st->error;
                    st->error = ({ __auto_type _ord_t20432 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR leak or unmatched dup at return void in ", 44LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20432); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                    _tr_str_release(_sfo_t20433);
#line 2371 "src/proof_emit.tr"
                    List_TrStr_free(fn_defs);
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20434 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20435 = {_TR_DK_LIST_PTR, &_tdd_t20434, 0}; &_tdd_t20435; }));
                    { MirEmitStats* _pr_ret_t20436 = (st); _tr_drop_val((void*)(succs), ({ static const _TrDropDesc _tdd_t20344 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20344; })); _tr_str_release(term_lean); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20261; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20260 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20260; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20259 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20259; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20257 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20257; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20256 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20256; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20255 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20255; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20254 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20254; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20250 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20250; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20249 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20249; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20248 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20248; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20246 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20246; })); return _pr_ret_t20436; }
                }
#line 2372 "src/proof_emit.tr"
                TrStr _strtmp_t20437 = _tr_str_lit_len("MirTerm.tReturnVoid", 19LL);
                _tr_str_release(term_lean);
                term_lean = _strtmp_t20437;
            } else if (1) {
                __auto_type _ = _t20345;
#line 2374 "src/proof_emit.tr"
                TrStr _sfo_t20439 = st->error;
                st->error = ({ __auto_type _ord_t20438 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR unset terminator in ", 24LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20438); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                _tr_str_release(_sfo_t20439);
#line 2375 "src/proof_emit.tr"
                List_TrStr_free(fn_defs);
                _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20440 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20441 = {_TR_DK_LIST_PTR, &_tdd_t20440, 0}; &_tdd_t20441; }));
                { MirEmitStats* _pr_ret_t20442 = (st); _tr_drop_val((void*)(succs), ({ static const _TrDropDesc _tdd_t20344 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20344; })); _tr_str_release(term_lean); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20261; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20260 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20260; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20259 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20259; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20257 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20257; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20256 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20256; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20255 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20255; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20254 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20254; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20250 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20250; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20249 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20249; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20248 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20248; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20246 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20246; })); return _pr_ret_t20442; }
            }
#line 2377 "src/proof_emit.tr"
            long long sci = 0LL;
#line 2378 "src/proof_emit.tr"
            while ((sci < succs->len)) {
#line 2379 "src/proof_emit.tr"
                long long sc = List_i64_get(succs, sci);
#line 2380 "src/proof_emit.tr"
                if (((sc < 0LL) || (sc >= n))) {
#line 2381 "src/proof_emit.tr"
                    TrStr _sfo_t20445 = st->error;
                    st->error = ({ __auto_type _ord_t20443 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(sc)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("MIR dangling edge target bb", 27LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" in ", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t20444 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t20443); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (pf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20444); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                    _tr_str_release(_sfo_t20445);
#line 2382 "src/proof_emit.tr"
                    List_TrStr_free(fn_defs);
                    List_TrStr_free(names);
                    List_i64_free(owned_ids);
                    List_i64_free(init_live);
                    List_bool_free(inv_seen);
                    List_i64_free(work);
                    List_TrStr_free(err_out);
                    List_TrStr_free(blk_leans);
                    List_bool_free(blk_done);
                    List_i64_free(live);
                    List_i64_free(dup);
                    List_TrStr_free(ops_lean);
                    _tr_str_release(term_lean);
                    List_i64_free(succs);
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20446 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20447 = {_TR_DK_LIST_PTR, &_tdd_t20446, 0}; &_tdd_t20447; }));
                    return st;
                }
#line 2383 "src/proof_emit.tr"
                List_i64* elive = _mir_clone_ints(live);
#line 2384 "src/proof_emit.tr"
                long long eidx = _perceus_find_edge_drop(pf, cur, sc);
#line 2385 "src/proof_emit.tr"
                if ((eidx >= 0LL)) {
#line 2386 "src/proof_emit.tr"
                    PerceusEdgeDrop* ed = ((PerceusEdgeDrop*)List_ptr_get(pf->edge_drops, eidx));
#line 2387 "src/proof_emit.tr"
                    long long edi = 0LL;
#line 2388 "src/proof_emit.tr"
                    while ((edi < ed->places->len)) {
#line 2389 "src/proof_emit.tr"
                        long long ep = ({ TrStr _at_t20449 = (List_TrStr_get(ed->places, edi)); __auto_type _wr = (_mir_place_id(names, _at_t20449)); _tr_str_release(_at_t20449); _wr; });
#line 2390 "src/proof_emit.tr"
                        if (((!_has_int(owned_ids, ep)) || (!_mir_rm_one(elive, ep)))) {
#line 2391 "src/proof_emit.tr"
                            TrStr _sfo_t20452 = st->error;
                            st->error = ({ __auto_type _ord_t20450 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR edge double-drop in ", 24LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t20451 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t20450); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("->bb", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20451); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(sc)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                            _tr_str_release(_sfo_t20452);
#line 2392 "src/proof_emit.tr"
                            List_TrStr_free(fn_defs);
                            List_TrStr_free(names);
                            List_i64_free(owned_ids);
                            List_i64_free(init_live);
                            List_bool_free(inv_seen);
                            List_i64_free(work);
                            List_TrStr_free(err_out);
                            List_TrStr_free(blk_leans);
                            List_bool_free(blk_done);
                            List_i64_free(live);
                            List_i64_free(dup);
                            List_TrStr_free(ops_lean);
                            _tr_str_release(term_lean);
                            List_i64_free(succs);
                            List_i64_free(elive);
                            _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20453 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20454 = {_TR_DK_LIST_PTR, &_tdd_t20453, 0}; &_tdd_t20454; }));
                            return st;
                        }
#line 2393 "src/proof_emit.tr"
                        edi = (edi + 1LL);
                    }
                }
#line 2394 "src/proof_emit.tr"
                if ((!List_bool_get(inv_seen, sc))) {
#line 2395 "src/proof_emit.tr"
                    List_bool_set(inv_seen, sc, true);
#line 2396 "src/proof_emit.tr"
                    ({ List_ptr* _sl = inv_sets; long long _si = (long long)(sc); void* _sn = _tr_coll_retain((void*)(elive)); void* _so = (_sl && _si >= 0 && (size_t)_si < _sl->len) ? _sl->data[_si] : (void*)0; List_ptr_set(_sl, _si, _sn); if (_so) _tr_ar_coll(_so, ({ static const _TrDropDesc _tdd_t20455 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20455; })); });
#line 2397 "src/proof_emit.tr"
                    List_i64_append(work, sc);
                } else if ((!_mir_bag_eq(List_ptr_get(inv_sets, sc), elive))) {
#line 2399 "src/proof_emit.tr"
                    TrStr _sfo_t20458 = st->error;
                    st->error = ({ __auto_type _ord_t20456 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR unbalanced join at ", 23LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t20457 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t20456); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("->bb", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20457); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(sc)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                    _tr_str_release(_sfo_t20458);
#line 2400 "src/proof_emit.tr"
                    List_TrStr_free(fn_defs);
                    List_TrStr_free(names);
                    List_i64_free(owned_ids);
                    List_i64_free(init_live);
                    List_bool_free(inv_seen);
                    List_i64_free(work);
                    List_TrStr_free(err_out);
                    List_TrStr_free(blk_leans);
                    List_bool_free(blk_done);
                    List_i64_free(live);
                    List_i64_free(dup);
                    List_TrStr_free(ops_lean);
                    _tr_str_release(term_lean);
                    List_i64_free(succs);
                    List_i64_free(elive);
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20459 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20460 = {_TR_DK_LIST_PTR, &_tdd_t20459, 0}; &_tdd_t20460; }));
                    return st;
                }
#line 2401 "src/proof_emit.tr"
                sci = (sci + 1LL);
                List_i64_free(elive);
            }
#line 2403 "src/proof_emit.tr"
            StringBuilder* bsb = StringBuilder_init(128LL);
#line 2404 "src/proof_emit.tr"
            StringBuilder_append(bsb, _tr_str_lit_len("⟨", 3LL));
#line 2405 "src/proof_emit.tr"
            ({ TrStr _sbt_t20461 = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); StringBuilder_append(bsb, _sbt_t20461); _tr_str_release(_sbt_t20461); });
#line 2406 "src/proof_emit.tr"
            StringBuilder_append(bsb, _tr_str_lit_len(", ", 2LL));
#line 2407 "src/proof_emit.tr"
            ({ TrStr _sbt_t20462 = (_format_lean_stmt_list(ops_lean, _tr_str_lit_len("      ", 6LL))); StringBuilder_append(bsb, _sbt_t20462); _tr_str_release(_sbt_t20462); });
#line 2408 "src/proof_emit.tr"
            StringBuilder_append(bsb, _tr_str_lit_len(", ", 2LL));
#line 2409 "src/proof_emit.tr"
            StringBuilder_append(bsb, term_lean);
#line 2410 "src/proof_emit.tr"
            StringBuilder_append(bsb, _tr_str_lit_len("⟩", 3LL));
#line 2411 "src/proof_emit.tr"
            ({ StringObj* _uf_t20463 = (StringBuilder_to_string(bsb)); TrStr _at_t20464 = (StringObj_as_str(_uf_t20463)); List_TrStr_set(blk_leans, cur, _at_t20464); _tr_str_release(_at_t20464); { if (_uf_t20463) { if (_uf_t20463->data) _tr_free(_uf_t20463->data); _tr_free(_uf_t20463); } } });
#line 2412 "src/proof_emit.tr"
            st->n_blocks = (st->n_blocks + 1LL);
            List_i64_free(live);
            List_i64_free(dup);
            List_TrStr_free(ops_lean);
            _tr_str_release(term_lean);
            List_i64_free(succs);
            StringBuilder__tr_fn_free(bsb);
        }
#line 2414 "src/proof_emit.tr"
        List_TrStr* eds_lean = (void*)List_TrStr_new();
#line 2415 "src/proof_emit.tr"
        long long edi2 = 0LL;
#line 2416 "src/proof_emit.tr"
        while ((edi2 < pf->edge_drops->len)) {
#line 2417 "src/proof_emit.tr"
            PerceusEdgeDrop* ed = ((PerceusEdgeDrop*)List_ptr_get(pf->edge_drops, edi2));
#line 2418 "src/proof_emit.tr"
            if (((((((ed->from_bb >= 0LL) && (ed->from_bb < n)) && List_bool_get(blk_done, ed->from_bb)) && (ed->to_bb >= 0LL)) && (ed->to_bb < n)) && List_bool_get(blk_done, ed->to_bb))) {
#line 2419 "src/proof_emit.tr"
                List_i64* pids = (void*)List_i64_new();
#line 2420 "src/proof_emit.tr"
                long long pi2 = 0LL;
#line 2421 "src/proof_emit.tr"
                while ((pi2 < ed->places->len)) {
#line 2422 "src/proof_emit.tr"
                    ({ TrStr _at_t20466 = (List_TrStr_get(ed->places, pi2)); List_i64_append(pids, _mir_place_id(names, _at_t20466)); _tr_str_release(_at_t20466); });
#line 2423 "src/proof_emit.tr"
                    pi2 = (pi2 + 1LL);
                }
#line 2424 "src/proof_emit.tr"
                TrStr is_err_s = ((ed->is_err_edge) ? (({
#line 2424 "src/proof_emit.tr"
TrStr _dores = (_tr_str_lit_len("true", 4LL)); _tr_str_retain(_dores);
_dores;
})) : (({
#line 2424 "src/proof_emit.tr"
TrStr _dores = (_tr_str_lit_len("false", 5LL)); _tr_str_retain(_dores);
_dores;
})));
#line 2425 "src/proof_emit.tr"
                ({ __auto_type _ord_t20467 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ed->from_bb)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("⟨", 3LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(", ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t20468 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t20467); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ed->to_bb)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(", ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (is_err_s)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(", ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20469 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t20468); TrStr _tr_cr = (_format_nat_list(pids)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("⟩", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(eds_lean, _at_t20469); _tr_str_release(_at_t20469); });
#line 2426 "src/proof_emit.tr"
                st->n_edge_drops = (st->n_edge_drops + pids->len);
                List_i64_free(pids);
                _tr_str_release(is_err_s);
            }
#line 2427 "src/proof_emit.tr"
            edi2 = (edi2 + 1LL);
        }
#line 2429 "src/proof_emit.tr"
        List_TrStr* blks_out = (void*)List_TrStr_new();
#line 2430 "src/proof_emit.tr"
        List_TrStr* invs_out = (void*)List_TrStr_new();
#line 2431 "src/proof_emit.tr"
        bi = 0LL;
#line 2432 "src/proof_emit.tr"
        while ((bi < n)) {
#line 2433 "src/proof_emit.tr"
            if (List_bool_get(blk_done, bi)) {
#line 2434 "src/proof_emit.tr"
                ({ TrStr _at_t20470 = (List_TrStr_get(blk_leans, bi)); List_TrStr_append(blks_out, _at_t20470); _tr_str_release(_at_t20470); });
#line 2435 "src/proof_emit.tr"
                ({ __auto_type _ord_t20471 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("(", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(", ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20472 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t20471); TrStr _tr_cr = (_format_nat_list(List_ptr_get(inv_sets, bi))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(invs_out, _at_t20472); _tr_str_release(_at_t20472); });
            }
#line 2436 "src/proof_emit.tr"
            bi = (bi + 1LL);
        }
#line 2438 "src/proof_emit.tr"
        StringBuilder* fsb = StringBuilder_init(256LL);
#line 2439 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len("-- live OC-MIR: ", 16LL));
#line 2440 "src/proof_emit.tr"
        ({ TrStr _apt_t20473 = _tr_str_retain(pf->name); TrStr _sbt_t20474 = (_sanitize_comment(_apt_t20473)); StringBuilder_append(fsb, _sbt_t20474); _tr_str_release(_apt_t20473); _tr_str_release(_sbt_t20474); });
#line 2441 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(" (dups=", 7LL));
#line 2442 "src/proof_emit.tr"
        ({ TrStr _sbt_t20475 = (_tr_str_wrap(_tr_int_to_str((long long)(pf->n_dups)))); StringBuilder_append(fsb, _sbt_t20475); _tr_str_release(_sbt_t20475); });
#line 2443 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(", drops=", 8LL));
#line 2444 "src/proof_emit.tr"
        ({ TrStr _sbt_t20476 = (_tr_str_wrap(_tr_int_to_str((long long)(pf->n_drops)))); StringBuilder_append(fsb, _sbt_t20476); _tr_str_release(_sbt_t20476); });
#line 2445 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(", edge_drops=", 13LL));
#line 2446 "src/proof_emit.tr"
        ({ TrStr _sbt_t20477 = (_tr_str_wrap(_tr_int_to_str((long long)(pf->n_edge_drops)))); StringBuilder_append(fsb, _sbt_t20477); _tr_str_release(_sbt_t20477); });
#line 2447 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(", err_drops=", 12LL));
#line 2448 "src/proof_emit.tr"
        ({ TrStr _sbt_t20478 = (_tr_str_wrap(_tr_int_to_str((long long)(pf->n_err_edge_drops)))); StringBuilder_append(fsb, _sbt_t20478); _tr_str_release(_sbt_t20478); });
#line 2449 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(", moves=", 8LL));
#line 2450 "src/proof_emit.tr"
        ({ TrStr _sbt_t20479 = (_tr_str_wrap(_tr_int_to_str((long long)(pf->n_last_use_moves)))); StringBuilder_append(fsb, _sbt_t20479); _tr_str_release(_sbt_t20479); });
#line 2451 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(")\ndef mirFn_", 12LL));
#line 2453 "src/proof_emit.tr"
        ({ TrStr _sbt_t20480 = (_tr_str_wrap(_tr_int_to_str((long long)(fn_defs->len)))); StringBuilder_append(fsb, _sbt_t20480); _tr_str_release(_sbt_t20480); });
#line 2454 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(" : MirFn :=\n  ⟨", 17LL));
#line 2456 "src/proof_emit.tr"
        ({ TrStr _sbt_t20481 = (_tr_str_wrap(_tr_int_to_str((long long)(fn_defs->len)))); StringBuilder_append(fsb, _sbt_t20481); _tr_str_release(_sbt_t20481); });
#line 2457 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(", ", 2LL));
#line 2458 "src/proof_emit.tr"
        ({ TrStr _sbt_t20482 = (_format_nat_list(owned_ids)); StringBuilder_append(fsb, _sbt_t20482); _tr_str_release(_sbt_t20482); });
#line 2459 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(", ", 2LL));
#line 2460 "src/proof_emit.tr"
        ({ TrStr _sbt_t20483 = (_format_nat_list(init_live)); StringBuilder_append(fsb, _sbt_t20483); _tr_str_release(_sbt_t20483); });
#line 2461 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(",\n   ", 5LL));
#line 2463 "src/proof_emit.tr"
        ({ TrStr _sbt_t20484 = (_format_lean_stmt_list(blks_out, _tr_str_lit_len("    ", 4LL))); StringBuilder_append(fsb, _sbt_t20484); _tr_str_release(_sbt_t20484); });
#line 2464 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(",\n   ", 5LL));
#line 2466 "src/proof_emit.tr"
        ({ TrStr _sbt_t20485 = (_format_lean_stmt_list(eds_lean, _tr_str_lit_len("    ", 4LL))); StringBuilder_append(fsb, _sbt_t20485); _tr_str_release(_sbt_t20485); });
#line 2467 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(",\n   ", 5LL));
#line 2469 "src/proof_emit.tr"
        ({ TrStr _sbt_t20486 = (_format_lean_stmt_list(invs_out, _tr_str_lit_len("    ", 4LL))); StringBuilder_append(fsb, _sbt_t20486); _tr_str_release(_sbt_t20486); });
#line 2470 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len("⟩", 3LL));
#line 2471 "src/proof_emit.tr"
        ({ StringObj* _uf_t20487 = (StringBuilder_to_string(fsb)); TrStr _at_t20488 = (StringObj_as_str(_uf_t20487)); List_TrStr_append(fn_defs, _at_t20488); _tr_str_release(_at_t20488); { if (_uf_t20487) { if (_uf_t20487->data) _tr_free(_uf_t20487->data); _tr_free(_uf_t20487); } } });
#line 2472 "src/proof_emit.tr"
        fn_i = (fn_i + 1LL);
        List_TrStr_free(names);
        List_i64_free(owned_ids);
        List_i64_free(init_live);
        List_bool_free(inv_seen);
        List_i64_free(work);
        List_TrStr_free(err_out);
        List_TrStr_free(blk_leans);
        List_bool_free(blk_done);
        List_TrStr_free(eds_lean);
        List_TrStr_free(blks_out);
        List_TrStr_free(invs_out);
        _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20489 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20490 = {_TR_DK_LIST_PTR, &_tdd_t20489, 0}; &_tdd_t20490; }));
        StringBuilder__tr_fn_free(fsb);
    }
#line 2474 "src/proof_emit.tr"
    StringBuilder* sb = StringBuilder_init(2048LL);
#line 2475 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("\nnamespace Tauraro.Emitted.Mir\n\n", 32LL));
#line 2476 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("open Tauraro.MirValidate\n\n", 26LL));
#line 2477 "src/proof_emit.tr"
    long long di = 0LL;
#line 2478 "src/proof_emit.tr"
    while ((di < fn_defs->len)) {
#line 2479 "src/proof_emit.tr"
        ({ TrStr _sbt_t20491 = (List_TrStr_get(fn_defs, di)); StringBuilder_append(sb, _sbt_t20491); _tr_str_release(_sbt_t20491); });
#line 2480 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("\n\n", 2LL));
#line 2481 "src/proof_emit.tr"
        di = (di + 1LL);
    }
#line 2482 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("def emittedMirFns : MirProg := [", 32LL));
#line 2483 "src/proof_emit.tr"
    long long ti = 0LL;
#line 2484 "src/proof_emit.tr"
    while ((ti < fn_defs->len)) {
#line 2485 "src/proof_emit.tr"
        if ((ti > 0LL)) {
#line 2485 "src/proof_emit.tr"
            StringBuilder_append(sb, _tr_str_lit_len(", ", 2LL));
        }
#line 2486 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("mirFn_", 6LL));
#line 2487 "src/proof_emit.tr"
        ({ TrStr _sbt_t20492 = (_tr_str_wrap(_tr_int_to_str((long long)(ti)))); StringBuilder_append(sb, _sbt_t20492); _tr_str_release(_sbt_t20492); });
#line 2488 "src/proof_emit.tr"
        ti = (ti + 1LL);
    }
#line 2489 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("]\n\n", 3LL));
#line 2490 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("local macro \"emitted_mirnorm\" : tactic => `(tactic| (\n", 54LL));
#line 2491 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("  simp (config := { decide := true }) only [\n", 45LL));
#line 2492 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    checkMirProg, checkMirFn, checkBlock, checkTerm, checkEdge,\n", 64LL));
#line 2493 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    aStepOps, aStepOp, aCheckBorr, aApplyCons, aApplyDrops, aApplyDef,\n", 71LL));
#line 2494 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    lookupBlock, lookupInv, lookupEdgeDrops, bagEq, cnt, removeOne,\n", 68LL));
#line 2495 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    emittedMirFns", 17LL));
#line 2496 "src/proof_emit.tr"
    long long ui = 0LL;
#line 2497 "src/proof_emit.tr"
    while ((ui < fn_defs->len)) {
#line 2498 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len(", mirFn_", 8LL));
#line 2499 "src/proof_emit.tr"
        ({ TrStr _sbt_t20493 = (_tr_str_wrap(_tr_int_to_str((long long)(ui)))); StringBuilder_append(sb, _sbt_t20493); _tr_str_release(_sbt_t20493); });
#line 2500 "src/proof_emit.tr"
        ui = (ui + 1LL);
    }
#line 2501 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len(",\n", 2LL));
#line 2502 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    List.all, List.contains, List.elem, List.append, List.isEmpty,\n", 67LL));
#line 2503 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    Bool.true_and, Bool.and_true, Bool.false_and, Bool.and_false,\n", 66LL));
#line 2504 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    Bool.true_or, Bool.or_true, Bool.false_or, Bool.or_false,\n", 62LL));
#line 2505 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    Bool.not_true, Bool.not_false, beq_iff_eq, bne_iff_ne, ne_eq,\n", 66LL));
#line 2506 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    decide_true, decide_false, reduceIte, reduceCtorEq, eq_self]\n", 65LL));
#line 2507 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("  try rfl\n", 10LL));
#line 2508 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("  try decide))\n\n", 16LL));
#line 2509 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("theorem emitted_mir_valid : checkMirProg emittedMirFns = true := by\n", 68LL));
#line 2510 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("  emitted_mirnorm\n\n", 19LL));
#line 2511 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("theorem emitted_mir_no_error {fn : MirFn} (hf : fn ∈ emittedMirFns) (choices : List Nat) :\n", 93LL));
#line 2512 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    mirRun fn choices (MirConf.init fn) ≠ MirConf.err :=\n", 59LL));
#line 2513 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("  (checkMirProg_sound emitted_mir_valid hf).1 choices\n\n", 55LL));
#line 2514 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("theorem emitted_mir_no_leak {fn : MirFn} (hf : fn ∈ emittedMirFns) (choices : List Nat)\n", 90LL));
#line 2515 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    {m : OwnMap} (hd : mirRun fn choices (MirConf.init fn) = MirConf.done m) :\n", 79LL));
#line 2516 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    ∀ x, m x = 0 :=\n", 22LL));
#line 2517 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("  (checkMirProg_sound emitted_mir_valid hf).2.1 choices m hd\n\n", 62LL));
#line 2518 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("theorem emitted_mir_balanced_join {fn : MirFn} (hf : fn ∈ emittedMirFns) (choices : List Nat)\n", 96LL));
#line 2519 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    {pc : Nat} {m : OwnMap} (hr : mirRun fn choices (MirConf.init fn) = MirConf.run pc 0 m) :\n", 94LL));
#line 2520 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    ∃ invPc, lookupInv fn.inv pc = some invPc ∧ ownEq m (fun x => cnt invPc x) :=\n", 86LL));
#line 2521 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("  (checkMirProg_sound emitted_mir_valid hf).2.2 choices pc m hr\n\n", 65LL));
#line 2522 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("end Tauraro.Emitted.Mir\n", 24LL));
#line 2524 "src/proof_emit.tr"
    st->ok = true;
#line 2525 "src/proof_emit.tr"
    TrStr _sfo_t20495 = st->lean;
    st->lean = ({ StringObj* _uf_t20494 = (StringBuilder_to_string(sb)); __auto_type _wr = (StringObj_as_str(_uf_t20494)); { if (_uf_t20494) { if (_uf_t20494->data) _tr_free(_uf_t20494->data); _tr_free(_uf_t20494); } } _wr; });
    _tr_str_release(_sfo_t20495);
#line 2526 "src/proof_emit.tr"
    st->n_fns = fn_defs->len;
#line 2527 "src/proof_emit.tr"
    List_TrStr_free(fn_defs);
    return st;
}

__attribute__((hot)) ProofEmitResult* emit_lean_proof(HirProgram* hir, MirSummary* msum, PerceusProgram* pprog, TrStr src_path) {
#line 2530 "src/proof_emit.tr"
    if ((hir->extern_funcs->len > 0LL)) {
#line 2531 "src/proof_emit.tr"
        return ({ TrStr _at_t20496 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("extern function declaration '", 29LL)), (((HirFunction*)List_ptr_get(hir->extern_funcs, 0LL))->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core (§8 A5)", 34LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t20496)); _tr_str_release(_at_t20496); _wr; });
    }
#line 2532 "src/proof_emit.tr"
    if ((hir->enums->len > 0LL)) {
#line 2533 "src/proof_emit.tr"
        return ({ TrStr _at_t20497 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("enum declaration '", 18LL)), (((HirEnum*)List_ptr_get(hir->enums, 0LL))->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t20497)); _tr_str_release(_at_t20497); _wr; });
    }
#line 2534 "src/proof_emit.tr"
    if ((hir->interfaces->len > 0LL)) {
#line 2535 "src/proof_emit.tr"
        return ({ TrStr _at_t20498 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("interface declaration '", 23LL)), (((HirInterface*)List_ptr_get(hir->interfaces, 0LL))->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t20498)); _tr_str_release(_at_t20498); _wr; });
    }
#line 2536 "src/proof_emit.tr"
    if ((hir->decorator_defs->len > 0LL)) {
#line 2537 "src/proof_emit.tr"
        return ({ TrStr _at_t20499 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("decorator definition '", 22LL)), (((HirFunction*)List_ptr_get(hir->decorator_defs, 0LL))->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t20499)); _tr_str_release(_at_t20499); _wr; });
    }
#line 2539 "src/proof_emit.tr"
    List_TrStr* cls_names = (void*)List_TrStr_new();
#line 2540 "src/proof_emit.tr"
    List_TrStr* cls_own_fld = (void*)List_TrStr_new();
#line 2541 "src/proof_emit.tr"
    List_bool* cls_has_own = (void*)List_bool_new();
#line 2542 "src/proof_emit.tr"
    long long ci = 0LL;
#line 2543 "src/proof_emit.tr"
    while ((ci < hir->classes->len)) {
#line 2544 "src/proof_emit.tr"
        HirClass* cls = ((HirClass*)List_ptr_get(hir->classes, ci));
#line 2545 "src/proof_emit.tr"
        if ((cls->base_classes->len > 0LL)) {
#line 2546 "src/proof_emit.tr"
            ProofEmitResult* _trret3356 = ({ TrStr _at_t20503 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("class inheritance on '", 22LL)), (cls->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t20503)); _tr_str_release(_at_t20503); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            return _trret3356;
        }
#line 2547 "src/proof_emit.tr"
        if ((cls->iface_names->len > 0LL)) {
#line 2548 "src/proof_emit.tr"
            ProofEmitResult* _trret3357 = ({ TrStr _at_t20504 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("interface impl on '", 19LL)), (cls->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t20504)); _tr_str_release(_at_t20504); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            return _trret3357;
        }
#line 2549 "src/proof_emit.tr"
        if ((cls->methods->len > 0LL)) {
#line 2550 "src/proof_emit.tr"
            ProofEmitResult* _trret3358 = ({ __auto_type _ord_t20505 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("method '", 8LL)), (cls->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20506 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t20505); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (((HirFunction*)List_ptr_get(cls->methods, 0LL))->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t20506)); _tr_str_release(_at_t20506); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            return _trret3358;
        }
#line 2551 "src/proof_emit.tr"
        TrStr own_fld = _tr_str_lit_len("", 0LL);
#line 2552 "src/proof_emit.tr"
        long long own_cnt = 0LL;
#line 2553 "src/proof_emit.tr"
        long long fi = 0LL;
#line 2554 "src/proof_emit.tr"
        while ((fi < cls->fields->len)) {
#line 2555 "src/proof_emit.tr"
            HirField* f = ((HirField*)List_ptr_get(cls->fields, fi));
#line 2556 "src/proof_emit.tr"
            if (({ TrStr _apt_t20507 = _tr_str_retain(f->ty->name); __auto_type _wr = (_is_unsupported_ty_name(_apt_t20507)); _tr_str_release(_apt_t20507); _wr; })) {
#line 2557 "src/proof_emit.tr"
                ProofEmitResult* _trret3359 = ({ TrStr _at_t20508 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("field '", 7LL)), (cls->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (f->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' of type '", 11LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (f->ty->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t20508)); _tr_str_release(_at_t20508); _wr; });
                List_TrStr_free(cls_names);
                List_TrStr_free(cls_own_fld);
                List_bool_free(cls_has_own);
                _tr_str_release(own_fld);
                return _trret3359;
            }
#line 2558 "src/proof_emit.tr"
            if (({ TrStr _apt_t20509 = _tr_str_retain(f->ty->name); __auto_type _wr = ((!_is_scalar_ty_name(_apt_t20509))); _tr_str_release(_apt_t20509); _wr; })) {
#line 2559 "src/proof_emit.tr"
                own_cnt = (own_cnt + 1LL);
#line 2560 "src/proof_emit.tr"
                TrStr _strtmp_t20510 = _tr_str_retain(f->name);
                _tr_str_release(own_fld);
                own_fld = _strtmp_t20510;
            }
#line 2561 "src/proof_emit.tr"
            fi = (fi + 1LL);
        }
#line 2562 "src/proof_emit.tr"
        if ((own_cnt > 1LL)) {
#line 2563 "src/proof_emit.tr"
            ProofEmitResult* _trret3360 = ({ __auto_type _ord_t20511 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("class '", 7LL)), (cls->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' has ", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20512 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t20511); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(own_cnt)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" owned heap fields; Tauraro.Core.Cell models at most 1 owning field (fld)", 73LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t20512)); _tr_str_release(_at_t20512); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            _tr_str_release(own_fld);
            return _trret3360;
        }
#line 2564 "src/proof_emit.tr"
        ({ TrStr _apt_t20513 = _tr_str_retain(cls->name); List_TrStr_append(cls_names, _apt_t20513); _tr_str_release(_apt_t20513); });
#line 2565 "src/proof_emit.tr"
        List_TrStr_append(cls_own_fld, own_fld);
#line 2566 "src/proof_emit.tr"
        List_bool_append(cls_has_own, (own_cnt == 1LL));
#line 2567 "src/proof_emit.tr"
        ci = (ci + 1LL);
        _tr_str_release(own_fld);
    }
#line 2569 "src/proof_emit.tr"
    List_TrStr* fn_names = (void*)List_TrStr_new();
#line 2570 "src/proof_emit.tr"
    List_i64* fn_param_cnt = (void*)List_i64_new();
#line 2571 "src/proof_emit.tr"
    long long main_idx = (-1LL);
#line 2572 "src/proof_emit.tr"
    long long fni = 0LL;
#line 2573 "src/proof_emit.tr"
    while ((fni < hir->functions->len)) {
#line 2574 "src/proof_emit.tr"
        HirFunction* hf = ((HirFunction*)List_ptr_get(hir->functions, fni));
#line 2575 "src/proof_emit.tr"
        if (hf->is_unsafe) {
#line 2576 "src/proof_emit.tr"
            ProofEmitResult* _trret3361 = ({ TrStr _at_t20516 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unsafe function '", 17LL)), (hf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core (§8 A5)", 34LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t20516)); _tr_str_release(_at_t20516); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            return _trret3361;
        }
#line 2577 "src/proof_emit.tr"
        if (hf->is_extern) {
#line 2578 "src/proof_emit.tr"
            ProofEmitResult* _trret3362 = ({ TrStr _at_t20517 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("extern function '", 17LL)), (hf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core (§8 A5)", 34LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t20517)); _tr_str_release(_at_t20517); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            return _trret3362;
        }
#line 2579 "src/proof_emit.tr"
        if (hf->is_async) {
#line 2580 "src/proof_emit.tr"
            ProofEmitResult* _trret3363 = ({ TrStr _at_t20518 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("async function '", 16LL)), (hf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t20518)); _tr_str_release(_at_t20518); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            return _trret3363;
        }
#line 2581 "src/proof_emit.tr"
        if (hf->is_variadic) {
#line 2582 "src/proof_emit.tr"
            ProofEmitResult* _trret3364 = ({ TrStr _at_t20519 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("variadic function '", 19LL)), (hf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t20519)); _tr_str_release(_at_t20519); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            return _trret3364;
        }
#line 2583 "src/proof_emit.tr"
        if (hf->is_decorator) {
#line 2584 "src/proof_emit.tr"
            ProofEmitResult* _trret3365 = ({ TrStr _at_t20520 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("decorator function '", 20LL)), (hf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t20520)); _tr_str_release(_at_t20520); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            return _trret3365;
        }
#line 2585 "src/proof_emit.tr"
        if ((hf->generics->len > 0LL)) {
#line 2586 "src/proof_emit.tr"
            ProofEmitResult* _trret3366 = ({ TrStr _at_t20521 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("generic function '", 18LL)), (hf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t20521)); _tr_str_release(_at_t20521); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            return _trret3366;
        }
#line 2587 "src/proof_emit.tr"
        if ((hf->params->len > 64LL)) {
#line 2588 "src/proof_emit.tr"
            ProofEmitResult* _trret3367 = ({ TrStr _at_t20522 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("function '", 10LL)), (hf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' has > 64 parameters", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t20522)); _tr_str_release(_at_t20522); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            return _trret3367;
        }
#line 2589 "src/proof_emit.tr"
        long long pi = 0LL;
#line 2590 "src/proof_emit.tr"
        while ((pi < hf->params->len)) {
#line 2591 "src/proof_emit.tr"
            AstType* pty = ((HirParam*)List_ptr_get(hf->params, pi))->ty;
#line 2592 "src/proof_emit.tr"
            if (({ TrStr _apt_t20523 = _tr_str_retain(pty->name); __auto_type _wr = (_is_unsupported_ty_name(_apt_t20523)); _tr_str_release(_apt_t20523); _wr; })) {
#line 2593 "src/proof_emit.tr"
                ProofEmitResult* _trret3368 = ({ __auto_type _ord_t20524 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("parameter '", 11LL)), (((HirParam*)List_ptr_get(hf->params, pi))->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' of type '", 11LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t20525 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t20524); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (pty->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in '", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20526 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t20525); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (hf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t20526)); _tr_str_release(_at_t20526); _wr; });
                List_TrStr_free(cls_names);
                List_TrStr_free(cls_own_fld);
                List_bool_free(cls_has_own);
                List_TrStr_free(fn_names);
                List_i64_free(fn_param_cnt);
                return _trret3368;
            }
#line 2594 "src/proof_emit.tr"
            pi = (pi + 1LL);
        }
#line 2595 "src/proof_emit.tr"
        if (_tr_str_eqv((hf->name), (_tr_str_lit_len("main", 4LL)))) {
#line 2596 "src/proof_emit.tr"
            main_idx = fni;
        }
#line 2597 "src/proof_emit.tr"
        ({ TrStr _apt_t20527 = _tr_str_retain(hf->name); List_TrStr_append(fn_names, _apt_t20527); _tr_str_release(_apt_t20527); });
#line 2598 "src/proof_emit.tr"
        List_i64_append(fn_param_cnt, hf->params->len);
#line 2599 "src/proof_emit.tr"
        fni = (fni + 1LL);
    }
#line 2601 "src/proof_emit.tr"
    long long total_slots = (hir->functions->len * 64LL);
#line 2602 "src/proof_emit.tr"
    List_i64* needs_own = (void*)List_i64_new();
#line 2603 "src/proof_emit.tr"
    List_i64* force_cpy = (void*)List_i64_new();
#line 2604 "src/proof_emit.tr"
    List_i64* fn_modes = (void*)List_i64_new();
#line 2605 "src/proof_emit.tr"
    long long zi = 0LL;
#line 2606 "src/proof_emit.tr"
    { long long _ar_n_t20531 = (long long)(total_slots); if (zi >= 0LL && zi < _ar_n_t20531 && (unsigned long long)(_ar_n_t20531 - zi) <= 16000000ULL) { if (needs_own) List_i64_reserve(needs_own, (long long)needs_own->len + (_ar_n_t20531 - zi)); if (force_cpy) List_i64_reserve(force_cpy, (long long)force_cpy->len + (_ar_n_t20531 - zi)); if (fn_modes) List_i64_reserve(fn_modes, (long long)fn_modes->len + (_ar_n_t20531 - zi)); } }
    while ((zi < total_slots)) {
#line 2607 "src/proof_emit.tr"
        List_i64_append(needs_own, 0LL);
#line 2608 "src/proof_emit.tr"
        List_i64_append(force_cpy, 0LL);
#line 2609 "src/proof_emit.tr"
        List_i64_append(fn_modes, _MODE_BOR());
#line 2610 "src/proof_emit.tr"
        zi = (zi + 1LL);
    }
#line 2612 "src/proof_emit.tr"
    long long si = 0LL;
#line 2613 "src/proof_emit.tr"
    while ((si < hir->functions->len)) {
#line 2614 "src/proof_emit.tr"
        HirFunction* hf = ((HirFunction*)List_ptr_get(hir->functions, si));
#line 2615 "src/proof_emit.tr"
        long long pi = 0LL;
#line 2616 "src/proof_emit.tr"
        while ((pi < hf->params->len)) {
#line 2617 "src/proof_emit.tr"
            HirParam* p = ((HirParam*)List_ptr_get(hf->params, pi));
#line 2618 "src/proof_emit.tr"
            if ((!p->ty->is_borrow)) {
#line 2619 "src/proof_emit.tr"
                TrStr mk = ({ __auto_type _ord_t20532 = (_tr_strx_concatv((hf->name), (_tr_str_lit_len("#", 1LL)))); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20532); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pi)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
#line 2620 "src/proof_emit.tr"
                if ((_tr_dict_containsv(msum->consumes, mk) && ((bool)(uintptr_t)_tr_dict_getv(msum->consumes, mk)))) {
#line 2621 "src/proof_emit.tr"
                    List_i64_set(needs_own, ((si * 64LL) + pi), 1LL);
                }
#line 2622 "src/proof_emit.tr"
                if (({ __auto_type _ord_t20534 = (hf->body); TrStr _apt_t20533 = _tr_str_retain(p->name); __auto_type _wr = (_block_needs_own(_ord_t20534, _apt_t20533, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)); _tr_str_release(_apt_t20533); _wr; })) {
#line 2623 "src/proof_emit.tr"
                    List_i64_set(needs_own, ((si * 64LL) + pi), 1LL);
                }
                _tr_str_release(mk);
            }
#line 2624 "src/proof_emit.tr"
            pi = (pi + 1LL);
        }
#line 2625 "src/proof_emit.tr"
        si = (si + 1LL);
    }
#line 2627 "src/proof_emit.tr"
    bool changed = true;
#line 2628 "src/proof_emit.tr"
    long long iters = 0LL;
#line 2629 "src/proof_emit.tr"
    while ((changed && (iters < 8LL))) {
#line 2630 "src/proof_emit.tr"
        changed = false;
#line 2631 "src/proof_emit.tr"
        iters = (iters + 1LL);
#line 2632 "src/proof_emit.tr"
        long long fi = 0LL;
#line 2633 "src/proof_emit.tr"
        while ((fi < hir->functions->len)) {
#line 2634 "src/proof_emit.tr"
            HirFunction* hf = ((HirFunction*)List_ptr_get(hir->functions, fi));
#line 2635 "src/proof_emit.tr"
            long long pi = 0LL;
#line 2636 "src/proof_emit.tr"
            while ((pi < hf->params->len)) {
#line 2637 "src/proof_emit.tr"
                HirParam* p = ((HirParam*)List_ptr_get(hf->params, pi));
#line 2638 "src/proof_emit.tr"
                if (((!p->ty->is_borrow) && (List_i64_get(needs_own, ((fi * 64LL) + pi)) == 0LL))) {
#line 2639 "src/proof_emit.tr"
                    if (({ __auto_type _ord_t20536 = (hf->body); TrStr _apt_t20535 = _tr_str_retain(p->name); __auto_type _wr = (_block_needs_own(_ord_t20536, _apt_t20535, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)); _tr_str_release(_apt_t20535); _wr; })) {
#line 2640 "src/proof_emit.tr"
                        List_i64_set(needs_own, ((fi * 64LL) + pi), 1LL);
#line 2641 "src/proof_emit.tr"
                        changed = true;
                    }
                }
#line 2642 "src/proof_emit.tr"
                pi = (pi + 1LL);
            }
#line 2643 "src/proof_emit.tr"
            fi = (fi + 1LL);
        }
    }
#line 2645 "src/proof_emit.tr"
    long long ri = 0LL;
#line 2646 "src/proof_emit.tr"
    while ((ri < hir->functions->len)) {
#line 2647 "src/proof_emit.tr"
        HirFunction* hf = ((HirFunction*)List_ptr_get(hir->functions, ri));
#line 2648 "src/proof_emit.tr"
        List_TrStr* pnames = (void*)List_TrStr_new();
#line 2649 "src/proof_emit.tr"
        long long pi = 0LL;
#line 2650 "src/proof_emit.tr"
        while ((pi < hf->params->len)) {
#line 2651 "src/proof_emit.tr"
            ({ TrStr _apt_t20537 = _tr_str_retain(((HirParam*)List_ptr_get(hf->params, pi))->name); List_TrStr_append(pnames, _apt_t20537); _tr_str_release(_apt_t20537); });
#line 2652 "src/proof_emit.tr"
            pi = (pi + 1LL);
        }
#line 2653 "src/proof_emit.tr"
        _scan_call_reuse_stmts(hf->body->stmts, false, pnames, fn_names, fn_param_cnt, force_cpy);
#line 2654 "src/proof_emit.tr"
        ri = (ri + 1LL);
        List_TrStr_free(pnames);
    }
#line 2655 "src/proof_emit.tr"
    ({ __auto_type _ord_t20541 = (hir->top_level_stmts); List_TrStr* _act_t20539 = ((void*)List_TrStr_new()); _scan_call_reuse_stmts(_ord_t20541, false, _act_t20539, fn_names, fn_param_cnt, force_cpy); _tr_drop_val((void*)_act_t20539, ({ static const _TrDropDesc _tdd_t20540 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20540; })); });
#line 2657 "src/proof_emit.tr"
    long long mi = 0LL;
#line 2658 "src/proof_emit.tr"
    while ((mi < hir->functions->len)) {
#line 2659 "src/proof_emit.tr"
        HirFunction* hf = ((HirFunction*)List_ptr_get(hir->functions, mi));
#line 2660 "src/proof_emit.tr"
        long long pi = 0LL;
#line 2661 "src/proof_emit.tr"
        while ((pi < hf->params->len)) {
#line 2662 "src/proof_emit.tr"
            HirParam* p = ((HirParam*)List_ptr_get(hf->params, pi));
#line 2663 "src/proof_emit.tr"
            if (p->ty->is_borrow) {
#line 2664 "src/proof_emit.tr"
                List_i64_set(fn_modes, ((mi * 64LL) + pi), _MODE_BOR());
            } else if ((List_i64_get(needs_own, ((mi * 64LL) + pi)) != 0LL)) {
#line 2666 "src/proof_emit.tr"
                if ((List_i64_get(force_cpy, ((mi * 64LL) + pi)) != 0LL)) {
#line 2667 "src/proof_emit.tr"
                    List_i64_set(fn_modes, ((mi * 64LL) + pi), _MODE_CPY());
                } else {
#line 2669 "src/proof_emit.tr"
                    List_i64_set(fn_modes, ((mi * 64LL) + pi), _MODE_MOV());
                }
            } else {
#line 2671 "src/proof_emit.tr"
                List_i64_set(fn_modes, ((mi * 64LL) + pi), _MODE_BOR());
            }
#line 2672 "src/proof_emit.tr"
            pi = (pi + 1LL);
        }
#line 2673 "src/proof_emit.tr"
        mi = (mi + 1LL);
    }
#line 2675 "src/proof_emit.tr"
    long long max_n = 1LL;
#line 2676 "src/proof_emit.tr"
    long long total_stmts = 0LL;
#line 2677 "src/proof_emit.tr"
    bool any_store = false;
#line 2678 "src/proof_emit.tr"
    List_TrStr* fn_defs_lean = (void*)List_TrStr_new();
#line 2680 "src/proof_emit.tr"
    long long li = 0LL;
#line 2681 "src/proof_emit.tr"
    while ((li < hir->functions->len)) {
#line 2682 "src/proof_emit.tr"
        HirFunction* hf = ((HirFunction*)List_ptr_get(hir->functions, li));
#line 2683 "src/proof_emit.tr"
        bool is_th = (!_tr_str_eqv((hf->throws_ty->name), (_tr_str_lit_len("", 0LL))));
#line 2684 "src/proof_emit.tr"
        LowerCtx* ctx = ({ TrStr _apt_t20543 = _tr_str_retain(hf->name); __auto_type _wr = (LowerCtx_init(_apt_t20543, true, is_th, fn_names, fn_param_cnt, fn_modes, cls_names, cls_own_fld, cls_has_own)); _tr_str_release(_apt_t20543); _wr; });
#line 2685 "src/proof_emit.tr"
        long long pbi = 0LL;
#line 2686 "src/proof_emit.tr"
        while ((pbi < hf->proven_borrows->len)) {
#line 2687 "src/proof_emit.tr"
            ({ TrStr _ord_t20544 = (List_TrStr_get(hf->proven_borrows, pbi)); List_TrStr_append(ctx->proven_borrows, _ord_t20544); _tr_str_release(_ord_t20544); });
#line 2688 "src/proof_emit.tr"
            pbi = (pbi + 1LL);
        }
#line 2689 "src/proof_emit.tr"
        StringBuilder* psb = StringBuilder_init(64LL);
#line 2690 "src/proof_emit.tr"
        StringBuilder_append(psb, _tr_str_lit_len("[", 1LL));
#line 2691 "src/proof_emit.tr"
        long long pi = 0LL;
#line 2692 "src/proof_emit.tr"
        while ((pi < hf->params->len)) {
#line 2693 "src/proof_emit.tr"
            HirParam* p = ((HirParam*)List_ptr_get(hf->params, pi));
#line 2694 "src/proof_emit.tr"
            long long m = List_i64_get(fn_modes, ((li * 64LL) + pi));
#line 2695 "src/proof_emit.tr"
            long long ps = ({ TrStr _apt_t20545 = _tr_str_retain(p->name); TrStr _apt_t20546 = _tr_str_retain(p->ty->name); __auto_type _wr = (LowerCtx_bind_var(ctx, _apt_t20545, _apt_t20546, true)); _tr_str_release(_apt_t20545); _tr_str_release(_apt_t20546); _wr; });
#line 2696 "src/proof_emit.tr"
            if ((m == _MODE_BOR())) {
#line 2697 "src/proof_emit.tr"
                ({ __auto_type _ord_t20547 = (_ST_PAR()); List_i64_set(ctx->slot_state, ps, _ord_t20547); });
            } else {
#line 2699 "src/proof_emit.tr"
                ({ __auto_type _ord_t20548 = (_ST_OWN()); List_i64_set(ctx->slot_state, ps, _ord_t20548); });
            }
#line 2700 "src/proof_emit.tr"
            if ((pi > 0LL)) {
#line 2700 "src/proof_emit.tr"
                StringBuilder_append(psb, _tr_str_lit_len(", ", 2LL));
            }
#line 2701 "src/proof_emit.tr"
            StringBuilder_append(psb, _tr_str_lit_len("(", 1LL));
#line 2702 "src/proof_emit.tr"
            ({ TrStr _sbt_t20549 = (_tr_str_wrap(_tr_int_to_str((long long)(ps)))); StringBuilder_append(psb, _sbt_t20549); _tr_str_release(_sbt_t20549); });
#line 2703 "src/proof_emit.tr"
            StringBuilder_append(psb, _tr_str_lit_len(", ", 2LL));
#line 2704 "src/proof_emit.tr"
            ({ TrStr _sbt_t20550 = (_mode_str(m)); StringBuilder_append(psb, _sbt_t20550); _tr_str_release(_sbt_t20550); });
#line 2705 "src/proof_emit.tr"
            StringBuilder_append(psb, _tr_str_lit_len(")", 1LL));
#line 2706 "src/proof_emit.tr"
            pi = (pi + 1LL);
        }
#line 2707 "src/proof_emit.tr"
        StringBuilder_append(psb, _tr_str_lit_len("]", 1LL));
#line 2709 "src/proof_emit.tr"
        List_TrStr* body_out = (void*)List_TrStr_new();
#line 2710 "src/proof_emit.tr"
        LowerCtx_lower_stmts(ctx, hf->body->stmts, body_out);
#line 2711 "src/proof_emit.tr"
        if ((!_tr_str_eqv((ctx->err), (_tr_str_lit_len("", 0LL))))) {
#line 2712 "src/proof_emit.tr"
            ProofEmitResult* _trret3369 = ({ TrStr _apt_t20552 = _tr_str_retain(ctx->err); __auto_type _wr = (ProofEmitResult_fail(_apt_t20552)); _tr_str_release(_apt_t20552); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            List_i64_free(needs_own);
            List_i64_free(force_cpy);
            List_i64_free(fn_modes);
            List_TrStr_free(fn_defs_lean);
            _tr_obj_release(ctx, _trdrop_LowerCtx);
            List_TrStr_free(body_out);
            StringBuilder__tr_fn_free(psb);
            return _trret3369;
        }
#line 2713 "src/proof_emit.tr"
        if ((!ctx->exited)) {
#line 2714 "src/proof_emit.tr"
            LowerCtx_emit_cleanups_for_exit(ctx, body_out, 0LL, true);
#line 2715 "src/proof_emit.tr"
            if ((!_tr_str_eqv((ctx->err), (_tr_str_lit_len("", 0LL))))) {
#line 2716 "src/proof_emit.tr"
                ProofEmitResult* _trret3370 = ({ TrStr _apt_t20553 = _tr_str_retain(ctx->err); __auto_type _wr = (ProofEmitResult_fail(_apt_t20553)); _tr_str_release(_apt_t20553); _wr; });
                List_TrStr_free(cls_names);
                List_TrStr_free(cls_own_fld);
                List_bool_free(cls_has_own);
                List_TrStr_free(fn_names);
                List_i64_free(fn_param_cnt);
                List_i64_free(needs_own);
                List_i64_free(force_cpy);
                List_i64_free(fn_modes);
                List_TrStr_free(fn_defs_lean);
                _tr_obj_release(ctx, _trdrop_LowerCtx);
                List_TrStr_free(body_out);
                StringBuilder__tr_fn_free(psb);
                return _trret3370;
            }
#line 2717 "src/proof_emit.tr"
            long long rs = LowerCtx_alloc_tmp(ctx);
#line 2718 "src/proof_emit.tr"
            ({ TrStr _at_t20554 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(rs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(ctx, body_out, _at_t20554); _tr_str_release(_at_t20554); });
#line 2719 "src/proof_emit.tr"
            ({ __auto_type _ord_t20555 = (_ST_OWN()); List_i64_set(ctx->slot_state, rs, _ord_t20555); });
#line 2720 "src/proof_emit.tr"
            LowerCtx_close_all_borrows(ctx, body_out);
#line 2721 "src/proof_emit.tr"
            ({ TrStr _at_t20556 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(rs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("ret ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(ctx, body_out, _at_t20556); _tr_str_release(_at_t20556); });
        }
#line 2723 "src/proof_emit.tr"
        if ((ctx->max_slot > max_n)) {
#line 2723 "src/proof_emit.tr"
            max_n = ctx->max_slot;
        }
#line 2724 "src/proof_emit.tr"
        total_stmts = (total_stmts + ctx->n_stmts);
#line 2725 "src/proof_emit.tr"
        if (ctx->has_store) {
#line 2725 "src/proof_emit.tr"
            any_store = true;
        }
#line 2727 "src/proof_emit.tr"
        StringBuilder* fsb = StringBuilder_init(128LL);
#line 2728 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len("def fn_", 7LL));
#line 2729 "src/proof_emit.tr"
        ({ TrStr _sbt_t20557 = (_tr_str_wrap(_tr_int_to_str((long long)(li)))); StringBuilder_append(fsb, _sbt_t20557); _tr_str_release(_sbt_t20557); });
#line 2730 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(" : FnDef :=\n  ⟨", 17LL));
#line 2731 "src/proof_emit.tr"
        ({ StringObj* _uf_t20558 = (StringBuilder_to_string(psb)); TrStr _sbt_t20559 = (StringObj_as_str(_uf_t20558)); StringBuilder_append(fsb, _sbt_t20559); _tr_str_release(_sbt_t20559); { if (_uf_t20558) { if (_uf_t20558->data) _tr_free(_uf_t20558->data); _tr_free(_uf_t20558); } } });
#line 2732 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(",\n   ", 5LL));
#line 2733 "src/proof_emit.tr"
        ({ TrStr _sbt_t20560 = (_format_lean_stmt_list(body_out, _tr_str_lit_len("    ", 4LL))); StringBuilder_append(fsb, _sbt_t20560); _tr_str_release(_sbt_t20560); });
#line 2734 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len("⟩", 3LL));
#line 2735 "src/proof_emit.tr"
        ({ StringObj* _uf_t20561 = (StringBuilder_to_string(fsb)); TrStr _at_t20562 = (StringObj_as_str(_uf_t20561)); List_TrStr_append(fn_defs_lean, _at_t20562); _tr_str_release(_at_t20562); { if (_uf_t20561) { if (_uf_t20561->data) _tr_free(_uf_t20561->data); _tr_free(_uf_t20561); } } });
#line 2736 "src/proof_emit.tr"
        li = (li + 1LL);
        _tr_obj_release(ctx, _trdrop_LowerCtx);
        List_TrStr_free(body_out);
        StringBuilder__tr_fn_free(psb);
        StringBuilder__tr_fn_free(fsb);
    }
#line 2738 "src/proof_emit.tr"
    LowerCtx* mctx = LowerCtx_init(_tr_str_lit_len("<main>", 6LL), false, false, fn_names, fn_param_cnt, fn_modes, cls_names, cls_own_fld, cls_has_own);
#line 2739 "src/proof_emit.tr"
    List_TrStr* main_out = (void*)List_TrStr_new();
#line 2740 "src/proof_emit.tr"
    if ((hir->top_level_stmts->len > 0LL)) {
#line 2741 "src/proof_emit.tr"
        LowerCtx_lower_stmts(mctx, hir->top_level_stmts, main_out);
#line 2742 "src/proof_emit.tr"
        if ((!_tr_str_eqv((mctx->err), (_tr_str_lit_len("", 0LL))))) {
#line 2743 "src/proof_emit.tr"
            ProofEmitResult* _trret3371 = ({ TrStr _apt_t20564 = _tr_str_retain(mctx->err); __auto_type _wr = (ProofEmitResult_fail(_apt_t20564)); _tr_str_release(_apt_t20564); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            List_i64_free(needs_own);
            List_i64_free(force_cpy);
            List_i64_free(fn_modes);
            List_TrStr_free(fn_defs_lean);
            _tr_obj_release(mctx, _trdrop_LowerCtx);
            List_TrStr_free(main_out);
            return _trret3371;
        }
#line 2744 "src/proof_emit.tr"
        if ((!mctx->exited)) {
#line 2745 "src/proof_emit.tr"
            LowerCtx_close_scope(mctx, 0LL, main_out);
#line 2746 "src/proof_emit.tr"
            LowerCtx_close_all_borrows(mctx, main_out);
        }
    } else if ((main_idx >= 0LL)) {
#line 2748 "src/proof_emit.tr"
        if ((List_i64_get(fn_param_cnt, main_idx) != 0LL)) {
#line 2749 "src/proof_emit.tr"
            ProofEmitResult* _trret3372 = ProofEmitResult_fail(_tr_str_lit_len("main() with parameters is outside Tauraro.Core entry model", 58LL));
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            List_i64_free(needs_own);
            List_i64_free(force_cpy);
            List_i64_free(fn_modes);
            List_TrStr_free(fn_defs_lean);
            _tr_obj_release(mctx, _trdrop_LowerCtx);
            List_TrStr_free(main_out);
            return _trret3372;
        }
#line 2750 "src/proof_emit.tr"
        long long rt = LowerCtx_alloc_tmp(mctx);
#line 2751 "src/proof_emit.tr"
        ({ __auto_type _ord_t20565 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(rt)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("call ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20566 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t20565); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(main_idx)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" []", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(mctx, main_out, _at_t20566); _tr_str_release(_at_t20566); });
#line 2752 "src/proof_emit.tr"
        ({ __auto_type _ord_t20567 = (_ST_OWN()); List_i64_set(mctx->slot_state, rt, _ord_t20567); });
#line 2753 "src/proof_emit.tr"
        ({ TrStr _at_t20568 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(rt)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(mctx, main_out, _at_t20568); _tr_str_release(_at_t20568); });
#line 2754 "src/proof_emit.tr"
        ({ __auto_type _ord_t20569 = (_ST_NONE()); List_i64_set(mctx->slot_state, rt, _ord_t20569); });
    }
#line 2755 "src/proof_emit.tr"
    if ((mctx->max_slot > max_n)) {
#line 2755 "src/proof_emit.tr"
        max_n = mctx->max_slot;
    }
#line 2756 "src/proof_emit.tr"
    total_stmts = (total_stmts + mctx->n_stmts);
#line 2757 "src/proof_emit.tr"
    if (mctx->has_store) {
#line 2757 "src/proof_emit.tr"
        any_store = true;
    }
#line 2759 "src/proof_emit.tr"
    StringBuilder* lean = StringBuilder_init(4096LL);
#line 2760 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("-- Generated by tauraroc --emit-proof from ", 43LL));
#line 2761 "src/proof_emit.tr"
    ({ TrStr _sbt_t20570 = (_sanitize_comment(src_path)); StringBuilder_append(lean, _sbt_t20570); _tr_str_release(_sbt_t20570); });
#line 2762 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("\n", 1LL));
#line 2763 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("-- Verified by Lean 4.15.0 kernel against Tauraro.Validate (12_formal_core.md §8 A1).\n", 87LL));
#line 2764 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("-- Pure kernel reduction only: no sorry, no admit, no custom axioms, no native_decide.\n", 87LL));
#line 2765 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("import Tauraro.Validate\n", 24LL));
#line 2766 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("import Tauraro.MirValidate\n\n", 28LL));
#line 2767 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("namespace Tauraro.Emitted\n\n", 27LL));
#line 2768 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("open Tauraro\n", 13LL));
#line 2769 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("open Stmt\n\n", 11LL));
#line 2770 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("def emittedN : Nat := ", 22LL));
#line 2771 "src/proof_emit.tr"
    ({ TrStr _sbt_t20571 = (_tr_str_wrap(_tr_int_to_str((long long)(max_n)))); StringBuilder_append(lean, _sbt_t20571); _tr_str_release(_sbt_t20571); });
#line 2772 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("\n\n", 2LL));
#line 2774 "src/proof_emit.tr"
    long long di = 0LL;
#line 2775 "src/proof_emit.tr"
    while ((di < fn_defs_lean->len)) {
#line 2776 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("-- ", 3LL));
#line 2777 "src/proof_emit.tr"
        ({ TrStr _at_t20572 = (List_TrStr_get(fn_names, di)); TrStr _sbt_t20573 = (_sanitize_comment(_at_t20572)); StringBuilder_append(lean, _sbt_t20573); _tr_str_release(_at_t20572); _tr_str_release(_sbt_t20573); });
#line 2778 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("\n", 1LL));
#line 2779 "src/proof_emit.tr"
        ({ TrStr _sbt_t20574 = (List_TrStr_get(fn_defs_lean, di)); StringBuilder_append(lean, _sbt_t20574); _tr_str_release(_sbt_t20574); });
#line 2780 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("\n\n", 2LL));
#line 2781 "src/proof_emit.tr"
        di = (di + 1LL);
    }
#line 2783 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("def emittedFns : FnList := [", 28LL));
#line 2784 "src/proof_emit.tr"
    long long ti = 0LL;
#line 2785 "src/proof_emit.tr"
    while ((ti < fn_defs_lean->len)) {
#line 2786 "src/proof_emit.tr"
        if ((ti > 0LL)) {
#line 2786 "src/proof_emit.tr"
            StringBuilder_append(lean, _tr_str_lit_len(", ", 2LL));
        }
#line 2787 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("(", 1LL));
#line 2788 "src/proof_emit.tr"
        ({ TrStr _sbt_t20575 = (_tr_str_wrap(_tr_int_to_str((long long)(ti)))); StringBuilder_append(lean, _sbt_t20575); _tr_str_release(_sbt_t20575); });
#line 2789 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len(", fn_", 5LL));
#line 2790 "src/proof_emit.tr"
        ({ TrStr _sbt_t20576 = (_tr_str_wrap(_tr_int_to_str((long long)(ti)))); StringBuilder_append(lean, _sbt_t20576); _tr_str_release(_sbt_t20576); });
#line 2791 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len(")", 1LL));
#line 2792 "src/proof_emit.tr"
        ti = (ti + 1LL);
    }
#line 2793 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("]\n\n", 3LL));
#line 2795 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("def emittedMain : List Stmt :=\n  ", 33LL));
#line 2796 "src/proof_emit.tr"
    ({ TrStr _sbt_t20577 = (_format_lean_stmt_list(main_out, _tr_str_lit_len("   ", 3LL))); StringBuilder_append(lean, _sbt_t20577); _tr_str_release(_sbt_t20577); });
#line 2797 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("\n\n", 2LL));
#line 2799 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("local macro \"emitted_valnorm\" : tactic => `(tactic| (\n", 54LL));
#line 2800 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  simp (config := { decide := true }) only [\n", 45LL));
#line 2801 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    checkProgEmpty, checkProg, checkFns, checkFnOK, checkWTL, listFuel, checkWTLF,\n", 83LL));
#line 2802 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    findLoopInv, emittedFns, emittedMain, emittedN", 50LL));
#line 2803 "src/proof_emit.tr"
    long long ui = 0LL;
#line 2804 "src/proof_emit.tr"
    while ((ui < fn_defs_lean->len)) {
#line 2805 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len(", fn_", 5LL));
#line 2806 "src/proof_emit.tr"
        ({ TrStr _sbt_t20578 = (_tr_str_wrap(_tr_int_to_str((long long)(ui)))); StringBuilder_append(lean, _sbt_t20578); _tr_str_release(_sbt_t20578); });
#line 2807 "src/proof_emit.tr"
        ui = (ui + 1LL);
    }
#line 2808 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len(",\n", 2LL));
#line 2809 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    FnList.toTab, dEmpty, dParamCtx, dParamCtxAux, modeTy, dGet, dSet, dClr, dAfterArgs,\n", 89LL));
#line 2810 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    dArgsOK, noBorB, noLocalBorB, usableB, subB, subTyB, mayOKB, joinCtx, joinTy,\n", 82LL));
#line 2811 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    checkDropfTy, checkAllNotPar, noLend, Stmt.isLend, movArgs,\n", 64LL));
#line 2812 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    List.range, List.range.loop, List.all, List.zip, List.zipWith, List.replicate,\n", 83LL));
#line 2813 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    List.map, List.contains, List.getD, List.get?, Option.getD, List.set, List.isEmpty,\n", 88LL));
#line 2814 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    Bool.true_and, Bool.and_true, Bool.false_and, Bool.and_false,\n", 66LL));
#line 2815 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    Bool.true_or, Bool.or_true, Bool.false_or, Bool.or_false,\n", 62LL));
#line 2816 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    Bool.not_true, Bool.not_false, beq_iff_eq, bne_iff_ne, ne_eq,\n", 66LL));
#line 2817 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    decide_true, decide_false, reduceIte, reduceCtorEq, eq_self]\n", 65LL));
#line 2818 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  try rfl\n", 10LL));
#line 2819 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  try decide))\n\n", 16LL));
#line 2821 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("theorem emitted_valid : checkProgEmpty emittedFns emittedN emittedMain = true := by\n", 84LL));
#line 2822 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  emitted_valnorm\n\n", 19LL));
#line 2824 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("theorem emitted_no_memory_error (n : Nat) :\n", 44LL));
#line 2825 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    stepN emittedFns.toTab emittedN n (Conf.init emittedMain) ≠ Conf.err :=\n", 78LL));
#line 2826 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  no_memory_error (checkProgEmpty_sound emitted_valid).1 (checkProgEmpty_sound emitted_valid).2 n\n\n", 99LL));
#line 2828 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("theorem emitted_rc_invariant (n : Nat) {s : St} {k : List Stmt}\n", 64LL));
#line 2829 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    (hr : stepN emittedFns.toTab emittedN n (Conf.init emittedMain) = Conf.run s k) :\n", 86LL));
#line 2830 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    (∀ a c, s.H a = some c → c.rc = refs emittedN s a ∧ 1 ≤ c.rc) ∧\n", 78LL));
#line 2831 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    (∀ x a β, s.R x = some (a, β) → ∃ c, s.H a = some c) ∧\n", 69LL));
#line 2832 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    (∀ f ∈ s.stk, ∀ x a β, f.R x = some (a, β) → ∃ c, s.H a = some c) :=\n", 85LL));
#line 2833 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  rc_invariant (checkProgEmpty_sound emitted_valid).1 (checkProgEmpty_sound emitted_valid).2 n hr\n\n", 99LL));
#line 2835 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("theorem emitted_leak_only_cycles (n : Nat) {s : St} {k : List Stmt}\n", 68LL));
#line 2836 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    (hr : stepN emittedFns.toTab emittedN n (Conf.init emittedMain) = Conf.run s k)\n", 84LL));
#line 2837 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    (hfin : k = [] ∧ s.pend = []) :\n", 38LL));
#line 2838 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    ∀ a c, s.H a = some c →\n", 32LL));
#line 2839 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("      ∃ r m j, 0 < m ∧ fldIter s.H m r = some r ∧ fldIter s.H j r = some a :=\n", 84LL));
#line 2840 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  validated_leak_only_cycles emitted_valid n hr hfin\n\n", 54LL));
#line 2842 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("theorem emitted_elision_sound (n : Nat) :\n", 42LL));
#line 2843 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    (stepN emittedFns.toTab emittedN n (Conf.init emittedMain)).obs =\n", 70LL));
#line 2844 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("      (stepN (arcF emittedFns.toTab) emittedN n (Conf.init (arcL emittedMain))).obs ∧\n", 88LL));
#line 2845 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    stepN (arcF emittedFns.toTab) emittedN n (Conf.init (arcL emittedMain)) ≠ Conf.err :=\n", 92LL));
#line 2846 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  elision_sound (checkProgEmpty_sound emitted_valid).1 (checkProgEmpty_sound emitted_valid).2 n\n", 96LL));
#line 2848 "src/proof_emit.tr"
    if ((!any_store)) {
#line 2849 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("\ntheorem emitted_no_leak_store_free (n : Nat) {s : St} {k : List Stmt}\n", 71LL));
#line 2850 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("    (hr : stepN emittedFns.toTab emittedN n (Conf.init emittedMain) = Conf.run s k)\n", 84LL));
#line 2851 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("    (hfin : k = [] ∧ s.pend = []) :\n", 38LL));
#line 2852 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("    ∀ a, s.H a = none := by\n", 30LL));
#line 2853 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("  have hFs : SFtab emittedFns.toTab := by\n", 42LL));
#line 2854 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("    intro f fd hf\n", 18LL));
#line 2855 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("    simp only [emittedFns, FnList.toTab] at hf\n", 47LL));
#line 2856 "src/proof_emit.tr"
        if ((fn_defs_lean->len == 0LL)) {
#line 2857 "src/proof_emit.tr"
            StringBuilder_append(lean, _tr_str_lit_len("    cases hf\n", 13LL));
        } else {
#line 2859 "src/proof_emit.tr"
            long long sf_i = 0LL;
#line 2860 "src/proof_emit.tr"
            while ((sf_i < fn_defs_lean->len)) {
#line 2861 "src/proof_emit.tr"
                StringBuilder_append(lean, _tr_str_lit_len("    split at hf\n", 16LL));
#line 2862 "src/proof_emit.tr"
                StringBuilder_append(lean, _tr_str_lit_len("    · cases hf; simp only [fn_", 31LL));
#line 2863 "src/proof_emit.tr"
                ({ TrStr _sbt_t20579 = (_tr_str_wrap(_tr_int_to_str((long long)(sf_i)))); StringBuilder_append(lean, _sbt_t20579); _tr_str_release(_sbt_t20579); });
#line 2864 "src/proof_emit.tr"
                StringBuilder_append(lean, _tr_str_lit_len("]; decide\n", 10LL));
#line 2865 "src/proof_emit.tr"
                sf_i = (sf_i + 1LL);
            }
#line 2866 "src/proof_emit.tr"
            StringBuilder_append(lean, _tr_str_lit_len("    cases hf\n", 13LL));
        }
#line 2867 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("  exact validated_no_leak_store_free emitted_valid hFs (by decide) n hr hfin\n", 77LL));
    }
#line 2869 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("\nend Tauraro.Emitted\n", 21LL));
#line 2871 "src/proof_emit.tr"
    MirEmitStats* mir_st = _emit_mir_program_lean(pprog, msum);
#line 2872 "src/proof_emit.tr"
    if ((!mir_st->ok)) {
#line 2873 "src/proof_emit.tr"
        ProofEmitResult* _trret3373 = ({ TrStr _apt_t20580 = _tr_str_retain(mir_st->error); __auto_type _wr = (ProofEmitResult_fail(_apt_t20580)); _tr_str_release(_apt_t20580); _wr; });
        List_TrStr_free(cls_names);
        List_TrStr_free(cls_own_fld);
        List_bool_free(cls_has_own);
        List_TrStr_free(fn_names);
        List_i64_free(fn_param_cnt);
        List_i64_free(needs_own);
        List_i64_free(force_cpy);
        List_i64_free(fn_modes);
        List_TrStr_free(fn_defs_lean);
        _tr_obj_release(mctx, _trdrop_LowerCtx);
        List_TrStr_free(main_out);
        _tr_obj_release(mir_st, _trdrop_MirEmitStats);
        return _trret3373;
    }
#line 2874 "src/proof_emit.tr"
    StringBuilder_append(lean, mir_st->lean);
#line 2876 "src/proof_emit.tr"
    ProofEmitResult* res = ((ProofEmitResult*)_tr_obj_alloc(sizeof(ProofEmitResult)));
#line 2877 "src/proof_emit.tr"
    res->ok = true;
#line 2878 "src/proof_emit.tr"
    TrStr _sfo_t20582 = res->lean;
    res->lean = ({ StringObj* _uf_t20581 = (StringBuilder_to_string(lean)); __auto_type _wr = (StringObj_as_str(_uf_t20581)); { if (_uf_t20581) { if (_uf_t20581->data) _tr_free(_uf_t20581->data); _tr_free(_uf_t20581); } } _wr; });
    _tr_str_release(_sfo_t20582);
#line 2879 "src/proof_emit.tr"
    TrStr _sfo_t20583 = res->error;
    res->error = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t20583);
#line 2880 "src/proof_emit.tr"
    res->n_fns = fn_defs_lean->len;
#line 2881 "src/proof_emit.tr"
    res->n_stmts = total_stmts;
#line 2882 "src/proof_emit.tr"
    res->frame_size = max_n;
#line 2883 "src/proof_emit.tr"
    res->n_mir_blocks = mir_st->n_blocks;
#line 2884 "src/proof_emit.tr"
    res->n_mir_ops = mir_st->n_ops;
#line 2885 "src/proof_emit.tr"
    res->n_mir_edge_drops = mir_st->n_edge_drops;
#line 2886 "src/proof_emit.tr"
    List_TrStr_free(cls_names);
    List_TrStr_free(cls_own_fld);
    List_bool_free(cls_has_own);
    List_TrStr_free(fn_names);
    List_i64_free(fn_param_cnt);
    List_i64_free(needs_own);
    List_i64_free(force_cpy);
    List_i64_free(fn_modes);
    List_TrStr_free(fn_defs_lean);
    _tr_obj_release(mctx, _trdrop_LowerCtx);
    List_TrStr_free(main_out);
    _tr_obj_release(mir_st, _trdrop_MirEmitStats);
    return res;
}

