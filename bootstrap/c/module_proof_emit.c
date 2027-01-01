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
    TrStr _sfo_t20508 = r->lean;
    r->lean = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t20508);
#line 66 "src/proof_emit.tr"
    TrStr _sfo_t20509 = r->error;
    r->error = _tr_str_retain(msg);
    _tr_str_release(_sfo_t20509);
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
    TrStr _sfo_t20510 = c->fn_name;
    c->fn_name = _tr_str_retain(fn_name);
    _tr_str_release(_sfo_t20510);
#line 446 "src/proof_emit.tr"
    c->is_fn = is_fn;
#line 447 "src/proof_emit.tr"
    c->is_throws = is_throws;
#line 448 "src/proof_emit.tr"
    { void* _cfn_t20512 = (void*)((void*)List_TrStr_new()); void* _cfo_t20512 = (void*)(c->proven_borrows); c->proven_borrows = (List_TrStr*)_cfn_t20512; _tr_ar_coll(_cfo_t20512, ({ static const _TrDropDesc _tdd_t20511 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20511; })); }
#line 449 "src/proof_emit.tr"
    { void* _cfn_t20514 = (void*)((void*)List_TrStr_new()); void* _cfo_t20514 = (void*)(c->var_names); c->var_names = (List_TrStr*)_cfn_t20514; _tr_ar_coll(_cfo_t20514, ({ static const _TrDropDesc _tdd_t20513 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20513; })); }
#line 450 "src/proof_emit.tr"
    { void* _cfn_t20516 = (void*)((void*)List_i64_new()); void* _cfo_t20516 = (void*)(c->var_slots); c->var_slots = (List_i64*)_cfn_t20516; _tr_ar_coll(_cfo_t20516, ({ static const _TrDropDesc _tdd_t20515 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20515; })); }
#line 451 "src/proof_emit.tr"
    { void* _cfn_t20518 = (void*)((void*)List_TrStr_new()); void* _cfo_t20518 = (void*)(c->var_cls); c->var_cls = (List_TrStr*)_cfn_t20518; _tr_ar_coll(_cfo_t20518, ({ static const _TrDropDesc _tdd_t20517 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20517; })); }
#line 452 "src/proof_emit.tr"
    { void* _cfn_t20520 = (void*)((void*)List_i64_new()); void* _cfo_t20520 = (void*)(c->slot_state); c->slot_state = (List_i64*)_cfn_t20520; _tr_ar_coll(_cfo_t20520, ({ static const _TrDropDesc _tdd_t20519 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20519; })); }
#line 453 "src/proof_emit.tr"
    { void* _cfn_t20522 = (void*)((void*)List_i64_new()); void* _cfo_t20522 = (void*)(c->slot_lender); c->slot_lender = (List_i64*)_cfn_t20522; _tr_ar_coll(_cfo_t20522, ({ static const _TrDropDesc _tdd_t20521 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20521; })); }
#line 454 "src/proof_emit.tr"
    { void* _cfn_t20524 = (void*)((void*)List_bool_new()); void* _cfo_t20524 = (void*)(c->slot_is_tmp); c->slot_is_tmp = (List_bool*)_cfn_t20524; _tr_ar_coll(_cfo_t20524, ({ static const _TrDropDesc _tdd_t20523 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20523; })); }
#line 455 "src/proof_emit.tr"
    { void* _cfn_t20526 = (void*)((void*)List_TrStr_new()); void* _cfo_t20526 = (void*)(c->slot_owner_name); c->slot_owner_name = (List_TrStr*)_cfn_t20526; _tr_ar_coll(_cfo_t20526, ({ static const _TrDropDesc _tdd_t20525 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20525; })); }
#line 456 "src/proof_emit.tr"
    c->next_slot = 0LL;
#line 457 "src/proof_emit.tr"
    c->max_slot = 0LL;
#line 458 "src/proof_emit.tr"
    { void* _cfn_t20528 = (void*)((void*)List_i64_new()); void* _cfo_t20528 = (void*)(c->scope_vars); c->scope_vars = (List_i64*)_cfn_t20528; _tr_ar_coll(_cfo_t20528, ({ static const _TrDropDesc _tdd_t20527 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20527; })); }
#line 459 "src/proof_emit.tr"
    { void* _cfn_t20530 = (void*)((void*)List_i64_new()); void* _cfo_t20530 = (void*)(c->loop_base_stack); c->loop_base_stack = (List_i64*)_cfn_t20530; _tr_ar_coll(_cfo_t20530, ({ static const _TrDropDesc _tdd_t20529 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20529; })); }
#line 460 "src/proof_emit.tr"
    { void* _cfn_t20532 = (void*)((void*)List_i64_new()); void* _cfo_t20532 = (void*)(c->loop_cond_slot_stack); c->loop_cond_slot_stack = (List_i64*)_cfn_t20532; _tr_ar_coll(_cfo_t20532, ({ static const _TrDropDesc _tdd_t20531 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20531; })); }
#line 461 "src/proof_emit.tr"
    { void* _cfn_t20534 = (void*)((void*)List_bool_new()); void* _cfo_t20534 = (void*)(c->loop_cond_is_tmp_stack); c->loop_cond_is_tmp_stack = (List_bool*)_cfn_t20534; _tr_ar_coll(_cfo_t20534, ({ static const _TrDropDesc _tdd_t20533 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20533; })); }
#line 462 "src/proof_emit.tr"
    { void* _cfn_t20536 = (void*)((void*)List_i64_new()); void* _cfo_t20536 = (void*)(c->loop_entry_sts); c->loop_entry_sts = (List_i64*)_cfn_t20536; _tr_ar_coll(_cfo_t20536, ({ static const _TrDropDesc _tdd_t20535 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20535; })); }
#line 463 "src/proof_emit.tr"
    c->loop_depth = 0LL;
#line 464 "src/proof_emit.tr"
    c->exited = false;
#line 465 "src/proof_emit.tr"
    c->has_store = false;
#line 466 "src/proof_emit.tr"
    c->n_stmts = 0LL;
#line 467 "src/proof_emit.tr"
    TrStr _sfo_t20537 = c->err;
    c->err = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t20537);
#line 468 "src/proof_emit.tr"
    { void* _cfn_t20539 = (void*)(((List_TrStr*)_tr_coll_retain(fn_names))); void* _cfo_t20539 = (void*)(c->fn_names); c->fn_names = (List_TrStr*)_cfn_t20539; _tr_ar_coll(_cfo_t20539, ({ static const _TrDropDesc _tdd_t20538 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20538; })); }
#line 469 "src/proof_emit.tr"
    { void* _cfn_t20541 = (void*)(((List_i64*)_tr_coll_retain(fn_param_cnt))); void* _cfo_t20541 = (void*)(c->fn_param_cnt); c->fn_param_cnt = (List_i64*)_cfn_t20541; _tr_ar_coll(_cfo_t20541, ({ static const _TrDropDesc _tdd_t20540 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20540; })); }
#line 470 "src/proof_emit.tr"
    { void* _cfn_t20543 = (void*)(((List_i64*)_tr_coll_retain(fn_modes))); void* _cfo_t20543 = (void*)(c->fn_modes); c->fn_modes = (List_i64*)_cfn_t20543; _tr_ar_coll(_cfo_t20543, ({ static const _TrDropDesc _tdd_t20542 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20542; })); }
#line 471 "src/proof_emit.tr"
    { void* _cfn_t20545 = (void*)(((List_TrStr*)_tr_coll_retain(cls_names))); void* _cfo_t20545 = (void*)(c->cls_names); c->cls_names = (List_TrStr*)_cfn_t20545; _tr_ar_coll(_cfo_t20545, ({ static const _TrDropDesc _tdd_t20544 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20544; })); }
#line 472 "src/proof_emit.tr"
    { void* _cfn_t20547 = (void*)(((List_TrStr*)_tr_coll_retain(cls_own_fld))); void* _cfo_t20547 = (void*)(c->cls_own_fld); c->cls_own_fld = (List_TrStr*)_cfn_t20547; _tr_ar_coll(_cfo_t20547, ({ static const _TrDropDesc _tdd_t20546 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20546; })); }
#line 473 "src/proof_emit.tr"
    { void* _cfn_t20549 = (void*)(((List_bool*)_tr_coll_retain(cls_has_own))); void* _cfo_t20549 = (void*)(c->cls_has_own); c->cls_has_own = (List_bool*)_cfn_t20549; _tr_ar_coll(_cfo_t20549, ({ static const _TrDropDesc _tdd_t20548 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20548; })); }
#line 474 "src/proof_emit.tr"
    { void* _cfn_t20552 = (void*)((void*)List_ptr_new()); void* _cfo_t20552 = (void*)(c->fin_stack); c->fin_stack = (List_ptr*)_cfn_t20552; _tr_ar_coll(_cfo_t20552, ({ static const _TrDropDesc _tdd_t20550 = {_TR_DK_OBJ, 0, _trdrop_HirBlock}; static const _TrDropDesc _tdd_t20551 = {_TR_DK_LIST_PTR, &_tdd_t20550, 0}; &_tdd_t20551; })); }
#line 475 "src/proof_emit.tr"
    { void* _cfn_t20554 = (void*)((void*)List_i64_new()); void* _cfo_t20554 = (void*)(c->fin_loop_depth); c->fin_loop_depth = (List_i64*)_cfn_t20554; _tr_ar_coll(_cfo_t20554, ({ static const _TrDropDesc _tdd_t20553 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20553; })); }
#line 476 "src/proof_emit.tr"
    { void* _cfn_t20556 = (void*)((void*)List_ptr_new()); void* _cfo_t20556 = (void*)(c->defer_stack); c->defer_stack = (List_ptr*)_cfn_t20556; _tr_ar_coll(_cfo_t20556, ({ static const _TrDropDesc _tdd_t20555 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t20555; })); }
#line 477 "src/proof_emit.tr"
    c->in_cleanup = 0LL;
#line 478 "src/proof_emit.tr"
    return c;
}

__attribute__((hot)) void LowerCtx_fail(LowerCtx* self, TrStr msg) {
#line 481 "src/proof_emit.tr"
    if (_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))) {
#line 482 "src/proof_emit.tr"
        TrStr _sfo_t20557 = self->err;
        self->err = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((msg), (_tr_str_lit_len(" (in ", 5LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (self->fn_name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        _tr_str_release(_sfo_t20557);
    }
}

__attribute__((hot)) void LowerCtx_ensure_slot(LowerCtx* self, long long s) {
#line 485 "src/proof_emit.tr"
    while ((self->slot_state->len <= s)) {
#line 486 "src/proof_emit.tr"
        ({ __auto_type _ord_t20558 = (_ST_NONE()); List_i64_append(self->slot_state, _ord_t20558); });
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
        if (((List_bool_get(self->slot_is_tmp, i) && ({ __auto_type _ord_t20559 = (List_i64_get(self->slot_state, i)); __auto_type _wr = ((_ord_t20559 == _ST_NONE())); _wr; })) && (!LowerCtx__is_named_slot(self, i)))) {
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
        if (({ TrStr _cmpa_t20560 = (List_TrStr_get(self->var_names, i)); TrStr _cmpb_t20561 = (name); _Bool _cmpr_t20562 = _tr_str_eqv(_cmpa_t20560, _cmpb_t20561); _tr_str_release(_cmpa_t20560); _cmpr_t20562; })) {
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
        if (({ TrStr _cmpa_t20563 = (List_TrStr_get(self->var_names, i)); TrStr _cmpb_t20564 = (name); _Bool _cmpr_t20565 = _tr_str_eqv(_cmpa_t20563, _cmpb_t20564); _tr_str_release(_cmpa_t20563); _cmpr_t20565; })) {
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
            if (({ TrStr _cmpa_t20566 = (List_TrStr_get(self->var_names, vi)); TrStr _cmpb_t20567 = (name); _Bool _cmpr_t20568 = _tr_str_eqv(_cmpa_t20566, _cmpb_t20567); _tr_str_release(_cmpa_t20566); _cmpr_t20568; })) {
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
        if ((({ __auto_type _ord_t20569 = (List_i64_get(self->slot_state, i)); __auto_type _wr = ((_ord_t20569 == _ST_BOR())); _wr; }) && (List_i64_get(self->slot_lender, i) == target_slot))) {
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
        if (({ __auto_type _ord_t20570 = (List_i64_get(self->slot_state, i)); __auto_type _wr = ((_ord_t20570 == _ST_BOR())); _wr; })) {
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
        if ((({ __auto_type _ord_t20571 = (List_i64_get(self->slot_state, i)); __auto_type _wr = ((_ord_t20571 == _ST_BOR())); _wr; }) && (List_i64_get(self->slot_lender, i) == target_slot))) {
#line 580 "src/proof_emit.tr"
            TrStr bname = List_TrStr_get(self->slot_owner_name, i);
#line 581 "src/proof_emit.tr"
            if ((_tr_str_eqv((bname), (_tr_str_lit_len("", 0LL))) || (!_stmts_use(rest_stmts, rest_idx, bname)))) {
#line 582 "src/proof_emit.tr"
                ({ TrStr _at_t20572 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(i)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20572); _tr_str_release(_at_t20572); });
#line 583 "src/proof_emit.tr"
                ({ __auto_type _ord_t20573 = (_ST_NONE()); List_i64_set(self->slot_state, i, _ord_t20573); });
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
        if (({ __auto_type _ord_t20574 = (List_i64_get(self->slot_state, i)); __auto_type _wr = ((_ord_t20574 == _ST_BOR())); _wr; })) {
#line 591 "src/proof_emit.tr"
            ({ TrStr _at_t20575 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(i)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20575); _tr_str_release(_at_t20575); });
#line 592 "src/proof_emit.tr"
            ({ __auto_type _ord_t20576 = (_ST_NONE()); List_i64_set(self->slot_state, i, _ord_t20576); });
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
        if ((((s >= 0LL) && (s < self->slot_state->len)) && ({ __auto_type _ord_t20577 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t20577 == _ST_BOR())); _wr; }))) {
#line 601 "src/proof_emit.tr"
            ({ TrStr _at_t20578 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20578); _tr_str_release(_at_t20578); });
#line 602 "src/proof_emit.tr"
            ({ __auto_type _ord_t20579 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20579); });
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
                ({ TrStr _at_t20580 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20580); _tr_str_release(_at_t20580); });
#line 612 "src/proof_emit.tr"
                ({ __auto_type _ord_t20581 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20581); });
            } else if ((st == _ST_MAY())) {
#line 614 "src/proof_emit.tr"
                ({ TrStr _at_t20582 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dropf ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20582); _tr_str_release(_at_t20582); });
#line 615 "src/proof_emit.tr"
                ({ __auto_type _ord_t20583 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20583); });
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
            ({ __auto_type _ord_t20584 = (List_i64_get(sts, i)); List_i64_set(self->slot_state, i, _ord_t20584); });
#line 641 "src/proof_emit.tr"
            ({ __auto_type _ord_t20585 = (List_i64_get(lnds, i)); List_i64_set(self->slot_lender, i, _ord_t20585); });
        } else {
#line 643 "src/proof_emit.tr"
            ({ __auto_type _ord_t20586 = (_ST_NONE()); List_i64_set(self->slot_state, i, _ord_t20586); });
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
        if (({ __auto_type _ord_t20587 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t20587 == _ST_OWN())); _wr; })) {
#line 653 "src/proof_emit.tr"
            ({ TrStr _at_t20588 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20588); _tr_str_release(_at_t20588); });
#line 654 "src/proof_emit.tr"
            ({ __auto_type _ord_t20589 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20589); });
        } else if (({ __auto_type _ord_t20590 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t20590 == _ST_BOR())); _wr; })) {
#line 656 "src/proof_emit.tr"
            ({ TrStr _at_t20591 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20591); _tr_str_release(_at_t20591); });
#line 657 "src/proof_emit.tr"
            ({ __auto_type _ord_t20592 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20592); });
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
    __auto_type _t20593 = _TR_PTR_DEREF(obj);
    if (_t20593.tag == HirExpr_EIdent) {
        __auto_type nm = _t20593.data.EIdent.name;
__auto_type ty = _t20593.data.EIdent.ty;
#line 664 "src/proof_emit.tr"
        if ((!_tr_str_eqv((ty->name), (_tr_str_lit_len("", 0LL))))) {
#line 664 "src/proof_emit.tr"
            TrStr _trret3426 = _tr_str_retain(ty->name);
            return _trret3426;
        }
#line 665 "src/proof_emit.tr"
        TrStr _trret3427 = LowerCtx_find_var_cls(self, nm);
        return _trret3427;
    } else if (1) {
        __auto_type _ = _t20593;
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
    __auto_type _t20594 = _TR_PTR_DEREF(e);
    if (_t20594.tag == HirExpr_ELitInt) {
        /* pass */
    } else if (_t20594.tag == HirExpr_ELitBool) {
        /* pass */
    } else if (_t20594.tag == HirExpr_ELitChar) {
        /* pass */
    } else if (_t20594.tag == HirExpr_ELitNone) {
        __auto_type _ = _t20594.data.ELitNone.ty;
        /* pass */
    } else if (_t20594.tag == HirExpr_ELitStr) {
        /* pass */
    } else if (_t20594.tag == HirExpr_ERawStr) {
        /* pass */
    } else if (_t20594.tag == HirExpr_EIdent) {
        __auto_type nm = _t20594.data.EIdent.name;
#line 679 "src/proof_emit.tr"
        long long s = LowerCtx_find_var(self, nm);
#line 680 "src/proof_emit.tr"
        if ((s < 0LL)) {
#line 681 "src/proof_emit.tr"
            ({ TrStr _at_t20595 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unknown variable '", 18LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20595); _tr_str_release(_at_t20595); });
#line 682 "src/proof_emit.tr"
            return;
        }
#line 683 "src/proof_emit.tr"
        if ((!LowerCtx_is_usable(self, s))) {
#line 684 "src/proof_emit.tr"
            ({ TrStr _at_t20596 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("use of moved/uninitialized variable '", 37LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20596); _tr_str_release(_at_t20596); });
#line 685 "src/proof_emit.tr"
            return;
        }
#line 686 "src/proof_emit.tr"
        long long t = LowerCtx_alloc_tmp(self);
#line 687 "src/proof_emit.tr"
        ({ __auto_type _ord_t20597 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dup ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20598 = (({ TrStr _tr_cl = (_ord_t20597); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20598); _tr_str_release(_at_t20598); });
#line 688 "src/proof_emit.tr"
        ({ TrStr _at_t20599 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20599); _tr_str_release(_at_t20599); });
    } else if (_t20594.tag == HirExpr_EBinOp) {
        __auto_type l = _t20594.data.EBinOp.left;
__auto_type r = _t20594.data.EBinOp.right;
#line 690 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, l, out);
#line 691 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, r, out);
    } else if (_t20594.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t20594.data.EUnaryOp.expr;
#line 693 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, x, out);
    } else if (_t20594.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t20594.data.EPropAccess.obj;
__auto_type prop = _t20594.data.EPropAccess.prop;
#line 695 "src/proof_emit.tr"
        TrStr cls_nm = LowerCtx_resolve_obj_cls(self, obj);
#line 696 "src/proof_emit.tr"
        long long ci = LowerCtx_find_cls(self, cls_nm);
#line 697 "src/proof_emit.tr"
        if (((ci >= 0LL) && ({ TrStr _cmpa_t20600 = (List_TrStr_get(self->cls_own_fld, ci)); TrStr _cmpb_t20601 = (prop); _Bool _cmpr_t20602 = _tr_str_eqv(_cmpa_t20600, _cmpb_t20601); _tr_str_release(_cmpa_t20600); _cmpr_t20602; }))) {
#line 698 "src/proof_emit.tr"
            long long os = ({ List_ptr* _act_t20604 = ((void*)List_ptr_new()); __auto_type _wr = (LowerCtx_eval_expr_into_new(self, obj, out, _act_t20604, 0LL, false)); _tr_drop_val((void*)_act_t20604, ({ static const _TrDropDesc _tdd_t20605 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t20605; })); _wr; });
#line 699 "src/proof_emit.tr"
            if (((os >= 0LL) && _tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 700 "src/proof_emit.tr"
                long long t = LowerCtx_alloc_tmp(self);
#line 701 "src/proof_emit.tr"
                ({ __auto_type _ord_t20606 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("load ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20607 = (({ TrStr _tr_cl = (_ord_t20606); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(os)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20607); _tr_str_release(_at_t20607); });
#line 702 "src/proof_emit.tr"
                ({ TrStr _at_t20608 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20608); _tr_str_release(_at_t20608); });
#line 703 "src/proof_emit.tr"
                LowerCtx_drop_if_tmp(self, os, true, out);
            }
        } else {
#line 705 "src/proof_emit.tr"
            LowerCtx_emit_read_uses(self, obj, out);
        }
        _tr_str_release(cls_nm);
    } else if (_t20594.tag == HirExpr_ECall) {
        __auto_type callee = _t20594.data.ECall.callee;
__auto_type args = _t20594.data.ECall.args;
#line 707 "src/proof_emit.tr"
        __auto_type _t20609 = _TR_PTR_DEREF(callee);
        if (_t20609.tag == HirExpr_EIdent) {
            __auto_type cn = _t20609.data.EIdent.name;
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
            if (({ List_ptr* _act_t20611 = ((void*)List_ptr_new()); __auto_type _wr = (LowerCtx_lower_call_into(self, t, cn, args, out, _act_t20611, 0LL)); _tr_drop_val((void*)_act_t20611, ({ static const _TrDropDesc _tdd_t20612 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t20612; })); _wr; })) {
#line 716 "src/proof_emit.tr"
                ({ TrStr _at_t20613 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20613); _tr_str_release(_at_t20613); });
#line 717 "src/proof_emit.tr"
                ({ __auto_type _ord_t20614 = (_ST_NONE()); List_i64_set(self->slot_state, t, _ord_t20614); });
            }
        } else if (1) {
            __auto_type _ = _t20609;
#line 719 "src/proof_emit.tr"
            LowerCtx_fail(self, _tr_str_lit_len("indirect/higher-order call is outside Tauraro.Core", 50LL));
        }
    } else if (_t20594.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t20594.data.EMethodCall.obj;
__auto_type m = _t20594.data.EMethodCall.method;
__auto_type args = _t20594.data.EMethodCall.args;
#line 721 "src/proof_emit.tr"
        if ((((_tr_str_eqv((m), (_tr_str_lit_len("len", 3LL))) || _tr_str_eqv((m), (_tr_str_lit_len("to_str", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("to_string", 9LL)))) && (args->len == 0LL))) {
#line 722 "src/proof_emit.tr"
            LowerCtx_emit_read_uses(self, obj, out);
        } else {
#line 724 "src/proof_emit.tr"
            ({ TrStr _at_t20615 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("method call '.", 14LL)), (m))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("()' is outside Tauraro.Core", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20615); _tr_str_release(_at_t20615); });
        }
    } else if (_t20594.tag == HirExpr_ECast) {
        __auto_type x = _t20594.data.ECast.expr;
#line 726 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, x, out);
    } else if (1) {
        __auto_type _ = _t20594;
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
            ({ TrStr _at_t20616 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("class constructor '", 19LL)), (cn))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("(...)' with arguments is outside Tauraro.Core (use ", 51LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("() and assign fields)", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20616); _tr_str_release(_at_t20616); });
#line 743 "src/proof_emit.tr"
            return false;
        }
#line 744 "src/proof_emit.tr"
        ({ TrStr _at_t20617 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20617); _tr_str_release(_at_t20617); });
#line 745 "src/proof_emit.tr"
        ({ __auto_type _ord_t20618 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t20618); });
#line 746 "src/proof_emit.tr"
        return true;
    }
#line 747 "src/proof_emit.tr"
    long long fid = _find_str(self->fn_names, cn);
#line 748 "src/proof_emit.tr"
    if ((fid < 0LL)) {
#line 749 "src/proof_emit.tr"
        ({ TrStr _at_t20619 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("call to unknown/external function '", 35LL)), (cn))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20619); _tr_str_release(_at_t20619); });
#line 750 "src/proof_emit.tr"
        return false;
    }
#line 751 "src/proof_emit.tr"
    if (({ __auto_type _ord_t20620 = (args->len); __auto_type _wr = ((_ord_t20620 != List_i64_get(self->fn_param_cnt, fid))); _wr; })) {
#line 752 "src/proof_emit.tr"
        ({ TrStr _at_t20621 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("arity mismatch calling '", 24LL)), (cn))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20621); _tr_str_release(_at_t20621); });
#line 753 "src/proof_emit.tr"
        return false;
    }
#line 754 "src/proof_emit.tr"
    long long prev_dst_st = List_i64_get(self->slot_state, dst);
#line 755 "src/proof_emit.tr"
    ({ __auto_type _ord_t20622 = (_ST_RES()); List_i64_set(self->slot_state, dst, _ord_t20622); });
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
        __auto_type _t20625 = _TR_PTR_DEREF(ae);
        if (_t20625.tag == HirExpr_EIdent) {
            __auto_type an = _t20625.data.EIdent.name;
__auto_type is_mv = _t20625.data.EIdent.is_move;
#line 766 "src/proof_emit.tr"
            long long s = LowerCtx_find_var(self, an);
#line 767 "src/proof_emit.tr"
            if ((s < 0LL)) {
#line 768 "src/proof_emit.tr"
                ({ TrStr _at_t20626 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unknown variable '", 18LL)), (an))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in call to '", 14LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20626); _tr_str_release(_at_t20626); });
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
                if (((({ __auto_type _ord_t20627 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t20627 == _ST_OWN())); _wr; }) && (!dup_in_args)) && (is_mv || (!later_used)))) {
#line 779 "src/proof_emit.tr"
                    LowerCtx_close_borrows_of(self, s, out, rest_stmts, rest_idx);
                }
#line 780 "src/proof_emit.tr"
                if ((((({ __auto_type _ord_t20628 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t20628 == _ST_OWN())); _wr; }) && (!LowerCtx_has_borrow_of(self, s))) && (!dup_in_args)) && (is_mv || (!later_used)))) {
#line 781 "src/proof_emit.tr"
                    slot = s;
#line 782 "src/proof_emit.tr"
                    is_tmp = false;
                } else {
#line 784 "src/proof_emit.tr"
                    if ((!LowerCtx_is_usable(self, s))) {
#line 785 "src/proof_emit.tr"
                        ({ TrStr _at_t20629 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("use of moved/uninitialized variable '", 37LL)), (an))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in call to '", 14LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20629); _tr_str_release(_at_t20629); });
#line 786 "src/proof_emit.tr"
                        List_i64_free(arg_slots);
                        List_bool_free(arg_tmps);
                        return false;
                    }
#line 787 "src/proof_emit.tr"
                    long long t = LowerCtx_alloc_tmp(self);
#line 788 "src/proof_emit.tr"
                    ({ __auto_type _ord_t20630 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dup ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20631 = (({ TrStr _tr_cl = (_ord_t20630); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20631); _tr_str_release(_at_t20631); });
#line 789 "src/proof_emit.tr"
                    ({ __auto_type _ord_t20632 = (_ST_OWN()); List_i64_set(self->slot_state, t, _ord_t20632); });
#line 790 "src/proof_emit.tr"
                    slot = t;
#line 791 "src/proof_emit.tr"
                    is_tmp = true;
                }
            } else {
#line 793 "src/proof_emit.tr"
                if ((!LowerCtx_is_usable(self, s))) {
#line 794 "src/proof_emit.tr"
                    ({ TrStr _at_t20633 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("use of moved/uninitialized variable '", 37LL)), (an))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in call to '", 14LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20633); _tr_str_release(_at_t20633); });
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
                    if (({ __auto_type _ord_t20634 = (List_i64_get(self->fn_modes, ((fid * 64LL) + k))); __auto_type _wr = ((_ord_t20634 == _MODE_MOV())); _wr; })) {
#line 800 "src/proof_emit.tr"
                        __auto_type _t20635 = _TR_PTR_DEREF(((HirExpr*)List_ptr_get(args, k)));
                        if (_t20635.tag == HirExpr_EIdent) {
                            __auto_type kn = _t20635.data.EIdent.name;
#line 802 "src/proof_emit.tr"
                            long long ks = LowerCtx_find_var(self, kn);
#line 803 "src/proof_emit.tr"
                            if ((ks == s)) {
#line 804 "src/proof_emit.tr"
                                will_move = true;
                            }
#line 805 "src/proof_emit.tr"
                            if ((({ __auto_type _ord_t20636 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t20636 == _ST_BOR())); _wr; }) && (List_i64_get(self->slot_lender, s) == ks))) {
#line 806 "src/proof_emit.tr"
                                will_move = true;
                            }
                        } else if (1) {
                            __auto_type _ = _t20635;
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
                    ({ __auto_type _ord_t20637 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dup ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20638 = (({ TrStr _tr_cl = (_ord_t20637); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20638); _tr_str_release(_at_t20638); });
#line 812 "src/proof_emit.tr"
                    ({ __auto_type _ord_t20639 = (_ST_OWN()); List_i64_set(self->slot_state, t, _ord_t20639); });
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
            __auto_type _ = _t20625;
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
    ({ TrStr _sbt_t20640 = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); StringBuilder_append(sb, _sbt_t20640); _tr_str_release(_sbt_t20640); });
#line 830 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len(" ", 1LL));
#line 831 "src/proof_emit.tr"
    ({ TrStr _sbt_t20641 = (_tr_str_wrap(_tr_int_to_str((long long)(fid)))); StringBuilder_append(sb, _sbt_t20641); _tr_str_release(_sbt_t20641); });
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
        ({ TrStr _sbt_t20642 = (_tr_str_wrap(_tr_int_to_str((long long)(List_i64_get(arg_slots, ai))))); StringBuilder_append(sb, _sbt_t20642); _tr_str_release(_sbt_t20642); });
#line 837 "src/proof_emit.tr"
        ai = (ai + 1LL);
    }
#line 838 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 839 "src/proof_emit.tr"
    ({ StringObj* _uf_t20643 = (StringBuilder_to_string(sb)); TrStr _at_t20644 = (StringObj_as_str(_uf_t20643)); LowerCtx_emit_stmt(self, out, _at_t20644); _tr_str_release(_at_t20644); { if (_uf_t20643) { if (_uf_t20643->data) _tr_free(_uf_t20643->data); _tr_free(_uf_t20643); } } });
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
            ({ __auto_type _ord_t20645 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20645); });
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
            if (({ __auto_type _ord_t20646 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t20646 == _ST_OWN())); _wr; })) {
#line 852 "src/proof_emit.tr"
                ({ TrStr _at_t20647 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20647); _tr_str_release(_at_t20647); });
#line 853 "src/proof_emit.tr"
                ({ __auto_type _ord_t20648 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20648); });
            }
        }
#line 854 "src/proof_emit.tr"
        di = (di - 1LL);
    }
#line 855 "src/proof_emit.tr"
    ({ __auto_type _ord_t20649 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t20649); });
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
        ({ TrStr _at_t20650 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20650); _tr_str_release(_at_t20650); });
#line 861 "src/proof_emit.tr"
        ({ __auto_type _ord_t20651 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t20651); });
#line 862 "src/proof_emit.tr"
        return true;
    }
#line 863 "src/proof_emit.tr"
    __auto_type _t20652 = _TR_PTR_DEREF(e);
    if (_t20652.tag == HirExpr_ELitInt) {
        __auto_type v = _t20652.data.ELitInt.val;
#line 865 "src/proof_emit.tr"
        long long nv = v;
#line 866 "src/proof_emit.tr"
        if ((nv < 0LL)) {
#line 866 "src/proof_emit.tr"
            nv = 0LL;
        }
#line 867 "src/proof_emit.tr"
        ({ __auto_type _ord_t20653 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20654 = (({ TrStr _tr_cl = (_ord_t20653); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(nv)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20654); _tr_str_release(_at_t20654); });
#line 868 "src/proof_emit.tr"
        ({ __auto_type _ord_t20655 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t20655); });
#line 869 "src/proof_emit.tr"
        return true;
    } else if (_t20652.tag == HirExpr_ELitBool) {
        __auto_type b = _t20652.data.ELitBool.val;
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
        ({ __auto_type _ord_t20656 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20657 = (({ TrStr _tr_cl = (_ord_t20656); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bv)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20657); _tr_str_release(_at_t20657); });
#line 873 "src/proof_emit.tr"
        ({ __auto_type _ord_t20658 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t20658); });
#line 874 "src/proof_emit.tr"
        return true;
    } else if (_t20652.tag == HirExpr_ELitChar) {
        __auto_type ch = _t20652.data.ELitChar.val;
#line 876 "src/proof_emit.tr"
        long long cv = ch;
#line 877 "src/proof_emit.tr"
        if ((cv < 0LL)) {
#line 877 "src/proof_emit.tr"
            cv = 0LL;
        }
#line 878 "src/proof_emit.tr"
        ({ __auto_type _ord_t20659 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20660 = (({ TrStr _tr_cl = (_ord_t20659); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cv)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20660); _tr_str_release(_at_t20660); });
#line 879 "src/proof_emit.tr"
        ({ __auto_type _ord_t20661 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t20661); });
#line 880 "src/proof_emit.tr"
        return true;
    } else if (_t20652.tag == HirExpr_ELitNone) {
        __auto_type _ = _t20652.data.ELitNone.ty;
#line 882 "src/proof_emit.tr"
        ({ TrStr _at_t20662 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20662); _tr_str_release(_at_t20662); });
#line 883 "src/proof_emit.tr"
        ({ __auto_type _ord_t20663 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t20663); });
#line 884 "src/proof_emit.tr"
        return true;
    } else if (_t20652.tag == HirExpr_ELitStr) {
        __auto_type blen = _t20652.data.ELitStr.blen;
#line 886 "src/proof_emit.tr"
        ({ __auto_type _ord_t20664 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20665 = (({ TrStr _tr_cl = (_ord_t20664); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(blen)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20665); _tr_str_release(_at_t20665); });
#line 887 "src/proof_emit.tr"
        ({ __auto_type _ord_t20666 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t20666); });
#line 888 "src/proof_emit.tr"
        return true;
    } else if (_t20652.tag == HirExpr_ERawStr) {
        __auto_type blen = _t20652.data.ERawStr.blen;
#line 890 "src/proof_emit.tr"
        ({ __auto_type _ord_t20667 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20668 = (({ TrStr _tr_cl = (_ord_t20667); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(blen)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20668); _tr_str_release(_at_t20668); });
#line 891 "src/proof_emit.tr"
        ({ __auto_type _ord_t20669 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t20669); });
#line 892 "src/proof_emit.tr"
        return true;
    } else if (_t20652.tag == HirExpr_EIdent) {
        __auto_type nm = _t20652.data.EIdent.name;
__auto_type is_mv = _t20652.data.EIdent.is_move;
#line 894 "src/proof_emit.tr"
        long long s = LowerCtx_find_var(self, nm);
#line 895 "src/proof_emit.tr"
        if ((s < 0LL)) {
#line 896 "src/proof_emit.tr"
            ({ TrStr _at_t20670 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unknown variable '", 18LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20670); _tr_str_release(_at_t20670); });
#line 897 "src/proof_emit.tr"
            return false;
        }
#line 898 "src/proof_emit.tr"
        if ((!LowerCtx_is_usable(self, s))) {
#line 899 "src/proof_emit.tr"
            ({ TrStr _at_t20671 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("use of moved/uninitialized variable '", 37LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20671); _tr_str_release(_at_t20671); });
#line 900 "src/proof_emit.tr"
            return false;
        }
#line 901 "src/proof_emit.tr"
        if (((want_borrow && ({ __auto_type _ord_t20672 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t20672 == _ST_OWN())); _wr; })) && (s != dst))) {
#line 902 "src/proof_emit.tr"
            ({ __auto_type _ord_t20673 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("borrow ", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20674 = (({ TrStr _tr_cl = (_ord_t20673); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20674); _tr_str_release(_at_t20674); });
#line 903 "src/proof_emit.tr"
            ({ __auto_type _ord_t20675 = (_ST_BOR()); List_i64_set(self->slot_state, dst, _ord_t20675); });
#line 904 "src/proof_emit.tr"
            List_i64_set(self->slot_lender, dst, s);
#line 905 "src/proof_emit.tr"
            return true;
        }
#line 906 "src/proof_emit.tr"
        if (((is_mv && (s != dst)) && ({ __auto_type _ord_t20676 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t20676 == _ST_OWN())); _wr; }))) {
#line 907 "src/proof_emit.tr"
            LowerCtx_close_borrows_of(self, s, out, rest_stmts, rest_idx);
#line 908 "src/proof_emit.tr"
            if ((!LowerCtx_has_borrow_of(self, s))) {
#line 909 "src/proof_emit.tr"
                ({ __auto_type _ord_t20677 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("mov ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20678 = (({ TrStr _tr_cl = (_ord_t20677); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20678); _tr_str_release(_at_t20678); });
#line 910 "src/proof_emit.tr"
                ({ __auto_type _ord_t20679 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20679); });
#line 911 "src/proof_emit.tr"
                ({ __auto_type _ord_t20680 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t20680); });
#line 912 "src/proof_emit.tr"
                return true;
            }
        }
#line 913 "src/proof_emit.tr"
        if (((((s != dst) && ({ __auto_type _ord_t20681 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t20681 == _ST_OWN())); _wr; })) && (self->loop_depth == 0LL)) && (!_stmts_use(rest_stmts, rest_idx, nm)))) {
#line 914 "src/proof_emit.tr"
            LowerCtx_close_borrows_of(self, s, out, rest_stmts, rest_idx);
#line 915 "src/proof_emit.tr"
            if ((!LowerCtx_has_borrow_of(self, s))) {
#line 916 "src/proof_emit.tr"
                ({ __auto_type _ord_t20682 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("mov ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20683 = (({ TrStr _tr_cl = (_ord_t20682); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20683); _tr_str_release(_at_t20683); });
#line 917 "src/proof_emit.tr"
                ({ __auto_type _ord_t20684 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20684); });
#line 918 "src/proof_emit.tr"
                ({ __auto_type _ord_t20685 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t20685); });
#line 919 "src/proof_emit.tr"
                return true;
            }
        }
#line 920 "src/proof_emit.tr"
        ({ __auto_type _ord_t20686 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dup ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20687 = (({ TrStr _tr_cl = (_ord_t20686); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20687); _tr_str_release(_at_t20687); });
#line 921 "src/proof_emit.tr"
        ({ __auto_type _ord_t20688 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t20688); });
#line 922 "src/proof_emit.tr"
        return true;
    } else if (_t20652.tag == HirExpr_EBinOp) {
        __auto_type l = _t20652.data.EBinOp.left;
__auto_type r = _t20652.data.EBinOp.right;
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
        ({ TrStr _at_t20689 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20689); _tr_str_release(_at_t20689); });
#line 928 "src/proof_emit.tr"
        ({ __auto_type _ord_t20690 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t20690); });
#line 929 "src/proof_emit.tr"
        return true;
    } else if (_t20652.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t20652.data.EUnaryOp.expr;
#line 931 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, x, out);
#line 932 "src/proof_emit.tr"
        if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 932 "src/proof_emit.tr"
            return false;
        }
#line 933 "src/proof_emit.tr"
        ({ TrStr _at_t20691 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20691); _tr_str_release(_at_t20691); });
#line 934 "src/proof_emit.tr"
        ({ __auto_type _ord_t20692 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t20692); });
#line 935 "src/proof_emit.tr"
        return true;
    } else if (_t20652.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t20652.data.EPropAccess.obj;
__auto_type prop = _t20652.data.EPropAccess.prop;
#line 937 "src/proof_emit.tr"
        TrStr cls_nm = LowerCtx_resolve_obj_cls(self, obj);
#line 938 "src/proof_emit.tr"
        long long ci = LowerCtx_find_cls(self, cls_nm);
#line 939 "src/proof_emit.tr"
        if (((ci >= 0LL) && ({ TrStr _cmpa_t20693 = (List_TrStr_get(self->cls_own_fld, ci)); TrStr _cmpb_t20694 = (prop); _Bool _cmpr_t20695 = _tr_str_eqv(_cmpa_t20693, _cmpb_t20694); _tr_str_release(_cmpa_t20693); _cmpr_t20695; }))) {
#line 940 "src/proof_emit.tr"
            __auto_type _t20696 = _TR_PTR_DEREF(obj);
            if (_t20696.tag == HirExpr_EIdent) {
                __auto_type onm = _t20696.data.EIdent.name;
#line 942 "src/proof_emit.tr"
                long long os = LowerCtx_find_var(self, onm);
#line 943 "src/proof_emit.tr"
                if (((os < 0LL) || (!LowerCtx_is_usable(self, os)))) {
#line 944 "src/proof_emit.tr"
                    ({ TrStr _at_t20697 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("invalid field load base '", 25LL)), (onm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20697); _tr_str_release(_at_t20697); });
#line 945 "src/proof_emit.tr"
                    _tr_str_release(cls_nm);
                    return false;
                }
#line 946 "src/proof_emit.tr"
                ({ __auto_type _ord_t20698 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("load ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20699 = (({ TrStr _tr_cl = (_ord_t20698); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(os)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20699); _tr_str_release(_at_t20699); });
#line 947 "src/proof_emit.tr"
                ({ __auto_type _ord_t20700 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t20700); });
#line 948 "src/proof_emit.tr"
                _tr_str_release(cls_nm);
                return true;
            } else if (1) {
                __auto_type _ = _t20696;
#line 950 "src/proof_emit.tr"
                long long os = LowerCtx_eval_expr_into_new(self, obj, out, rest_stmts, rest_idx, false);
#line 951 "src/proof_emit.tr"
                if (((os < 0LL) || (!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))))) {
#line 951 "src/proof_emit.tr"
                    _tr_str_release(cls_nm);
                    return false;
                }
#line 952 "src/proof_emit.tr"
                ({ __auto_type _ord_t20701 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("load ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20702 = (({ TrStr _tr_cl = (_ord_t20701); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(os)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20702); _tr_str_release(_at_t20702); });
#line 953 "src/proof_emit.tr"
                LowerCtx_drop_if_tmp(self, os, true, out);
#line 954 "src/proof_emit.tr"
                ({ __auto_type _ord_t20703 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t20703); });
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
            ({ TrStr _at_t20704 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20704); _tr_str_release(_at_t20704); });
#line 960 "src/proof_emit.tr"
            ({ __auto_type _ord_t20705 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t20705); });
#line 961 "src/proof_emit.tr"
            _tr_str_release(cls_nm);
            return true;
        }
        _tr_str_release(cls_nm);
    } else if (_t20652.tag == HirExpr_ECall) {
        __auto_type callee = _t20652.data.ECall.callee;
__auto_type args = _t20652.data.ECall.args;
#line 963 "src/proof_emit.tr"
        __auto_type _t20706 = _TR_PTR_DEREF(callee);
        if (_t20706.tag == HirExpr_EIdent) {
            __auto_type cn = _t20706.data.EIdent.name;
#line 965 "src/proof_emit.tr"
            if ((_tr_str_eqv((cn), (_tr_str_lit_len("_tr_move_from", 13LL))) && (args->len == 1LL))) {
#line 966 "src/proof_emit.tr"
                bool _trret3428 = LowerCtx_lower_expr_into(self, dst, ((HirExpr*)List_ptr_get(args, 0LL)), want_borrow, out, rest_stmts, rest_idx, allow_borrow_tmp);
                return _trret3428;
            }
#line 967 "src/proof_emit.tr"
            bool _trret3429 = LowerCtx_lower_call_into(self, dst, cn, args, out, rest_stmts, rest_idx);
            return _trret3429;
        } else if (1) {
            __auto_type _ = _t20706;
#line 969 "src/proof_emit.tr"
            LowerCtx_fail(self, _tr_str_lit_len("indirect/higher-order call is outside Tauraro.Core", 50LL));
#line 970 "src/proof_emit.tr"
            return false;
        }
    } else if (_t20652.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t20652.data.EMethodCall.obj;
__auto_type m = _t20652.data.EMethodCall.method;
__auto_type args = _t20652.data.EMethodCall.args;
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
            ({ TrStr _at_t20707 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20707); _tr_str_release(_at_t20707); });
#line 976 "src/proof_emit.tr"
            ({ __auto_type _ord_t20708 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t20708); });
#line 977 "src/proof_emit.tr"
            return true;
        }
#line 978 "src/proof_emit.tr"
        ({ TrStr _at_t20709 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("method call '.", 14LL)), (m))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("()' is outside Tauraro.Core", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20709); _tr_str_release(_at_t20709); });
#line 979 "src/proof_emit.tr"
        return false;
    } else if (_t20652.tag == HirExpr_ETryExpr) {
        __auto_type inner = _t20652.data.ETryExpr.expr;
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
                if (({ __auto_type _ord_t20710 = (List_i64_get(self->slot_state, bi)); __auto_type _wr = ((_ord_t20710 == _ST_BOR())); _wr; })) {
#line 990 "src/proof_emit.tr"
                    TrStr bnm = List_TrStr_get(self->slot_owner_name, bi);
#line 991 "src/proof_emit.tr"
                    if ((_tr_str_eqv((bnm), (_tr_str_lit_len("", 0LL))) || (!_stmts_use(rest_stmts, rest_idx, bnm)))) {
#line 992 "src/proof_emit.tr"
                        ({ TrStr _at_t20711 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20711); _tr_str_release(_at_t20711); });
#line 993 "src/proof_emit.tr"
                        ({ __auto_type _ord_t20712 = (_ST_NONE()); List_i64_set(self->slot_state, bi, _ord_t20712); });
#line 994 "src/proof_emit.tr"
                        List_i64_set(self->slot_lender, bi, (-1LL));
                    } else {
#line 996 "src/proof_emit.tr"
                        ({ TrStr _at_t20713 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("live local borrow '", 19LL)), (bnm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' across '?' is outside Tauraro.Core qm rule", 44LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20713); _tr_str_release(_at_t20713); });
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
        ({ TrStr _at_t20714 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("qm ", 3LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20714); _tr_str_release(_at_t20714); });
#line 1000 "src/proof_emit.tr"
        return true;
    } else if (_t20652.tag == HirExpr_ECast) {
        __auto_type x = _t20652.data.ECast.expr;
#line 1002 "src/proof_emit.tr"
        return LowerCtx_lower_expr_into(self, dst, x, want_borrow, out, rest_stmts, rest_idx, allow_borrow_tmp);
    } else if (_t20652.tag == HirExpr_EClosure) {
#line 1004 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("closure/lambda is outside Tauraro.Core", 38LL));
#line 1005 "src/proof_emit.tr"
        return false;
    } else if (_t20652.tag == HirExpr_EList) {
#line 1007 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("list literal is outside Tauraro.Core (G-04/collections)", 55LL));
#line 1008 "src/proof_emit.tr"
        return false;
    } else if (_t20652.tag == HirExpr_ESet) {
#line 1010 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("set literal is outside Tauraro.Core (G-04/collections)", 54LL));
#line 1011 "src/proof_emit.tr"
        return false;
    } else if (_t20652.tag == HirExpr_EDict) {
#line 1013 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("dict literal is outside Tauraro.Core (G-04/collections)", 55LL));
#line 1014 "src/proof_emit.tr"
        return false;
    } else if (_t20652.tag == HirExpr_ETuple) {
#line 1016 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("tuple literal is outside Tauraro.Core", 37LL));
#line 1017 "src/proof_emit.tr"
        return false;
    } else if (_t20652.tag == HirExpr_EIndex) {
#line 1019 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("indexing is outside Tauraro.Core (collections)", 46LL));
#line 1020 "src/proof_emit.tr"
        return false;
    } else if (_t20652.tag == HirExpr_ETry) {
#line 1022 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("try-expression is outside Tauraro.Core (see proof/Tauraro/TryFinally.lean)", 74LL));
#line 1023 "src/proof_emit.tr"
        return false;
    } else if (_t20652.tag == HirExpr_EFString) {
#line 1025 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("f-string formatting is outside Tauraro.Core", 43LL));
#line 1026 "src/proof_emit.tr"
        return false;
    } else if (_t20652.tag == HirExpr_EAwait) {
#line 1028 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("await/async is outside Tauraro.Core", 35LL));
#line 1029 "src/proof_emit.tr"
        return false;
    } else if (_t20652.tag == HirExpr_EAwaitTimeout) {
#line 1031 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("await is outside Tauraro.Core", 29LL));
#line 1032 "src/proof_emit.tr"
        return false;
    } else if (_t20652.tag == HirExpr_EYield) {
#line 1034 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("yield/generator is outside Tauraro.Core", 39LL));
#line 1035 "src/proof_emit.tr"
        return false;
    } else if (_t20652.tag == HirExpr_EMatchExpr) {
#line 1037 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("match expression is outside Tauraro.Core", 40LL));
#line 1038 "src/proof_emit.tr"
        return false;
    } else if (_t20652.tag == HirExpr_EListComp) {
#line 1040 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("list comprehension is outside Tauraro.Core", 42LL));
#line 1041 "src/proof_emit.tr"
        return false;
    } else if (_t20652.tag == HirExpr_EGeneratorExpr) {
#line 1043 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("generator expression is outside Tauraro.Core", 44LL));
#line 1044 "src/proof_emit.tr"
        return false;
    } else if (_t20652.tag == HirExpr_ESuperMethodCall) {
#line 1046 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("super method call is outside Tauraro.Core", 41LL));
#line 1047 "src/proof_emit.tr"
        return false;
    } else if (_t20652.tag == HirExpr_ESuperPropAccess) {
#line 1049 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("super property access is outside Tauraro.Core", 45LL));
#line 1050 "src/proof_emit.tr"
        return false;
    } else if (_t20652.tag == HirExpr_ERange) {
#line 1052 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("range expression is outside Tauraro.Core", 40LL));
#line 1053 "src/proof_emit.tr"
        return false;
    } else if (1) {
        __auto_type _ = _t20652;
#line 1055 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("expression form is outside Tauraro.Core", 39LL));
#line 1056 "src/proof_emit.tr"
        return false;
    }
}

__attribute__((hot)) bool LowerCtx_is_ident_cond(LowerCtx* self, HirExpr* cond) {
#line 1059 "src/proof_emit.tr"
    __auto_type _t20715 = _TR_PTR_DEREF(cond);
    if (_t20715.tag == HirExpr_EIdent) {
        __auto_type nm = _t20715.data.EIdent.name;
#line 1061 "src/proof_emit.tr"
        long long s = LowerCtx_find_var(self, nm);
#line 1062 "src/proof_emit.tr"
        bool _trret3430 = ((s >= 0LL) && LowerCtx_is_usable(self, s));
        return _trret3430;
    } else if (1) {
        __auto_type _ = _t20715;
        return false;
    }
}

__attribute__((hot)) long long LowerCtx_lower_cond(LowerCtx* self, HirExpr* cond, List_TrStr* out, List_ptr* rest_stmts, long long rest_idx) {
#line 1066 "src/proof_emit.tr"
    __auto_type _t20716 = _TR_PTR_DEREF(cond);
    if (_t20716.tag == HirExpr_EIdent) {
        __auto_type nm = _t20716.data.EIdent.name;
#line 1068 "src/proof_emit.tr"
        long long s = LowerCtx_find_var(self, nm);
#line 1069 "src/proof_emit.tr"
        if (((s >= 0LL) && LowerCtx_is_usable(self, s))) {
#line 1070 "src/proof_emit.tr"
            long long _trret3431 = s;
            return _trret3431;
        }
    } else if (1) {
        __auto_type _ = _t20716;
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
            ({ __auto_type _ord_t20721 = (((HirStmt*)List_ptr_get(self->defer_stack, di))); __auto_type _ord_t20722 = (self->defer_stack); LowerCtx_lower_stmt(self, _ord_t20721, _ord_t20722, (di + 1LL), out); });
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
    __auto_type _t20723 = pat;
    if (_t20723.tag == Pattern_PWild) {
        return true;
    } else if (_t20723.tag == Pattern_PBind) {
        __auto_type _ = _t20723.data.PBind.name;
        return true;
    } else if (_t20723.tag == Pattern_PLitInt) {
        __auto_type _ = _t20723.data.PLitInt.val;
        return true;
    } else if (_t20723.tag == Pattern_PLitBool) {
        __auto_type _ = _t20723.data.PLitBool.val;
        return true;
    } else if (_t20723.tag == Pattern_PLitStr) {
        return true;
    } else if (_t20723.tag == Pattern_POr) {
        __auto_type ps = _t20723.data.POr.patterns;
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
        __auto_type _ = _t20723;
        return false;
    }
}

__attribute__((hot)) TrStr LowerCtx__pat_bind_name(LowerCtx* self, Pattern pat) {
#line 1137 "src/proof_emit.tr"
    __auto_type _t20724 = pat;
    if (_t20724.tag == Pattern_PBind) {
        __auto_type nm = _t20724.data.PBind.name;
        TrStr _trret3432 = _tr_str_retain(nm);
        return _trret3432;
    } else if (1) {
        __auto_type _ = _t20724;
        return _tr_str_lit_len("", 0LL);
    }
}

__attribute__((hot)) bool LowerCtx__is_irrefutable_pat(LowerCtx* self, Pattern pat) {
#line 1142 "src/proof_emit.tr"
    __auto_type _t20725 = pat;
    if (_t20725.tag == Pattern_PWild) {
        return true;
    } else if (_t20725.tag == Pattern_PBind) {
        __auto_type _ = _t20725.data.PBind.name;
        return true;
    } else if (_t20725.tag == Pattern_POr) {
        __auto_type ps = _t20725.data.POr.patterns;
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
        __auto_type _ = _t20725;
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
            ({ TrStr _at_t20726 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20726); _tr_str_release(_at_t20726); });
#line 1166 "src/proof_emit.tr"
            ({ __auto_type _ord_t20727 = (_ST_OWN()); List_i64_set(self->slot_state, bs, _ord_t20727); });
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
    ({ TrStr _at_t20728 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20728); _tr_str_release(_at_t20728); });
#line 1177 "src/proof_emit.tr"
    ({ __auto_type _ord_t20729 = (_ST_OWN()); List_i64_set(self->slot_state, cs, _ord_t20729); });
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
        ({ TrStr _at_t20733 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bs2)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, then_out, _at_t20733); _tr_str_release(_at_t20733); });
#line 1191 "src/proof_emit.tr"
        ({ __auto_type _ord_t20734 = (_ST_OWN()); List_i64_set(self->slot_state, bs2, _ord_t20734); });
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
    ({ TrStr _sbt_t20740 = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); StringBuilder_append(sb, _sbt_t20740); _tr_str_release(_sbt_t20740); });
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
        ({ TrStr _sbt_t20741 = (List_TrStr_get(then_out, ti)); StringBuilder_append(sb, _sbt_t20741); _tr_str_release(_sbt_t20741); });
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
        ({ TrStr _sbt_t20742 = (List_TrStr_get(else_out, ei)); StringBuilder_append(sb, _sbt_t20742); _tr_str_release(_sbt_t20742); });
#line 1229 "src/proof_emit.tr"
        ei = (ei + 1LL);
    }
#line 1230 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 1231 "src/proof_emit.tr"
    ({ StringObj* _uf_t20743 = (StringBuilder_to_string(sb)); TrStr _at_t20744 = (StringObj_as_str(_uf_t20743)); LowerCtx_emit_stmt(self, out, _at_t20744); _tr_str_release(_at_t20744); { if (_uf_t20743) { if (_uf_t20743->data) _tr_free(_uf_t20743->data); _tr_free(_uf_t20743); } } });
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
                ({ __auto_type _ord_t20745 = (_ST_MAY()); List_i64_set(self->slot_state, ji, _ord_t20745); });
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
    __auto_type _t20746 = _TR_PTR_DEREF(it);
    if (_t20746.tag == HirExpr_ERange) {
        return true;
    } else if (_t20746.tag == HirExpr_ECall) {
        __auto_type callee = _t20746.data.ECall.callee;
#line 1265 "src/proof_emit.tr"
        __auto_type _t20747 = _TR_PTR_DEREF(callee);
        if (_t20747.tag == HirExpr_EIdent) {
            __auto_type nm = _t20747.data.EIdent.name;
            bool _trret3433 = _tr_str_eqv((nm), (_tr_str_lit_len("range", 5LL)));
            return _trret3433;
        } else if (1) {
            __auto_type _ = _t20747;
            return false;
        }
    } else if (1) {
        __auto_type _ = _t20746;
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
    __auto_type _t20748 = _TR_PTR_DEREF(sp);
    if (_t20748.tag == HirStmt_SPass) {
        /* pass */
    } else if (_t20748.tag == HirStmt_SLineMarker) {
        __auto_type _ = _t20748.data.SLineMarker.n;
        /* pass */
    } else if (_t20748.tag == HirStmt_SLet) {
        __auto_type name = _t20748.data.SLet.name;
__auto_type ownership = _t20748.data.SLet.ownership;
__auto_type ty = _t20748.data.SLet.ty;
__auto_type val = _t20748.data.SLet.val;
#line 1284 "src/proof_emit.tr"
        if (({ TrStr _apt_t20749 = _tr_str_retain(ty->name); __auto_type _wr = (_is_unsupported_ty_name(_apt_t20749)); _tr_str_release(_apt_t20749); _wr; })) {
#line 1285 "src/proof_emit.tr"
            ({ TrStr _at_t20750 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("type '", 6LL)), (ty->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' for local '", 13LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20750); _tr_str_release(_at_t20750); });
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
            TrStr _strtmp_t20751 = _tr_str_retain(ty->name);
            _tr_str_release(val_cls);
            val_cls = _strtmp_t20751;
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
                ({ TrStr _at_t20752 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot rebind '", 15LL)), (name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' while borrowed ([B-1])", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20752); _tr_str_release(_at_t20752); });
#line 1296 "src/proof_emit.tr"
                _tr_str_release(val_cls);
                return;
            }
#line 1297 "src/proof_emit.tr"
            ({ TrStr _at_t20753 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(slot)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20753); _tr_str_release(_at_t20753); });
#line 1298 "src/proof_emit.tr"
            ({ __auto_type _ord_t20754 = (_ST_NONE()); List_i64_set(self->slot_state, slot, _ord_t20754); });
        } else if ((old_st == _ST_MAY())) {
#line 1300 "src/proof_emit.tr"
            LowerCtx_close_borrows_of(self, slot, out, stmts, next_idx);
#line 1301 "src/proof_emit.tr"
            ({ TrStr _at_t20755 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(slot)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dropf ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20755); _tr_str_release(_at_t20755); });
#line 1302 "src/proof_emit.tr"
            ({ __auto_type _ord_t20756 = (_ST_NONE()); List_i64_set(self->slot_state, slot, _ord_t20756); });
        } else if ((old_st == _ST_BOR())) {
#line 1304 "src/proof_emit.tr"
            ({ TrStr _at_t20757 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(slot)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20757); _tr_str_release(_at_t20757); });
#line 1305 "src/proof_emit.tr"
            ({ __auto_type _ord_t20758 = (_ST_NONE()); List_i64_set(self->slot_state, slot, _ord_t20758); });
#line 1306 "src/proof_emit.tr"
            List_i64_set(self->slot_lender, slot, (-1LL));
        }
#line 1307 "src/proof_emit.tr"
        LowerCtx_lower_expr_into(self, slot, val, want_bor, out, stmts, next_idx, want_bor);
        _tr_str_release(val_cls);
    } else if (_t20748.tag == HirStmt_SAssign) {
        __auto_type tgt = _t20748.data.SAssign.target;
__auto_type val = _t20748.data.SAssign.val;
#line 1309 "src/proof_emit.tr"
        __auto_type _t20759 = _TR_PTR_DEREF(tgt);
        if (_t20759.tag == HirExpr_EIdent) {
            __auto_type nm = _t20759.data.EIdent.name;
#line 1311 "src/proof_emit.tr"
            long long s = LowerCtx_find_var(self, nm);
#line 1312 "src/proof_emit.tr"
            if ((s < 0LL)) {
#line 1313 "src/proof_emit.tr"
                ({ TrStr _at_t20760 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("assignment to unknown variable '", 32LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20760); _tr_str_release(_at_t20760); });
#line 1314 "src/proof_emit.tr"
                return;
            }
#line 1315 "src/proof_emit.tr"
            long long st = List_i64_get(self->slot_state, s);
#line 1316 "src/proof_emit.tr"
            if ((st == _ST_PAR())) {
#line 1317 "src/proof_emit.tr"
                ({ TrStr _at_t20761 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot reassign borrowed parameter '", 36LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20761); _tr_str_release(_at_t20761); });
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
                    ({ TrStr _at_t20762 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot overwrite '", 18LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' while borrowed ([B-1])", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20762); _tr_str_release(_at_t20762); });
#line 1325 "src/proof_emit.tr"
                    return;
                }
#line 1326 "src/proof_emit.tr"
                if (({ __auto_type _ord_t20763 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t20763 == _ST_OWN())); _wr; })) {
#line 1327 "src/proof_emit.tr"
                    ({ TrStr _at_t20764 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20764); _tr_str_release(_at_t20764); });
#line 1328 "src/proof_emit.tr"
                    ({ __auto_type _ord_t20765 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20765); });
                } else if (({ __auto_type _ord_t20766 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t20766 == _ST_MAY())); _wr; })) {
#line 1330 "src/proof_emit.tr"
                    ({ TrStr _at_t20767 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dropf ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20767); _tr_str_release(_at_t20767); });
#line 1331 "src/proof_emit.tr"
                    ({ __auto_type _ord_t20768 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20768); });
                } else if (({ __auto_type _ord_t20769 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t20769 == _ST_BOR())); _wr; })) {
#line 1333 "src/proof_emit.tr"
                    ({ TrStr _at_t20770 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20770); _tr_str_release(_at_t20770); });
#line 1334 "src/proof_emit.tr"
                    ({ __auto_type _ord_t20771 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20771); });
#line 1335 "src/proof_emit.tr"
                    List_i64_set(self->slot_lender, s, (-1LL));
                }
#line 1336 "src/proof_emit.tr"
                ({ __auto_type _ord_t20772 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("mov ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20773 = (({ TrStr _tr_cl = (_ord_t20772); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20773); _tr_str_release(_at_t20773); });
#line 1337 "src/proof_emit.tr"
                ({ __auto_type _ord_t20774 = (_ST_NONE()); List_i64_set(self->slot_state, t, _ord_t20774); });
#line 1338 "src/proof_emit.tr"
                ({ __auto_type _ord_t20775 = (_ST_OWN()); List_i64_set(self->slot_state, s, _ord_t20775); });
            } else {
#line 1340 "src/proof_emit.tr"
                if ((st == _ST_BOR())) {
#line 1341 "src/proof_emit.tr"
                    ({ TrStr _at_t20776 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20776); _tr_str_release(_at_t20776); });
#line 1342 "src/proof_emit.tr"
                    ({ __auto_type _ord_t20777 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20777); });
#line 1343 "src/proof_emit.tr"
                    List_i64_set(self->slot_lender, s, (-1LL));
                }
#line 1344 "src/proof_emit.tr"
                LowerCtx_lower_expr_into(self, s, val, false, out, stmts, next_idx, false);
            }
        } else if (_t20759.tag == HirExpr_EPropAccess) {
            __auto_type obj = _t20759.data.EPropAccess.obj;
__auto_type prop = _t20759.data.EPropAccess.prop;
#line 1346 "src/proof_emit.tr"
            __auto_type _t20778 = _TR_PTR_DEREF(obj);
            if (_t20778.tag == HirExpr_EIdent) {
                __auto_type onm = _t20778.data.EIdent.name;
#line 1348 "src/proof_emit.tr"
                long long os = LowerCtx_find_var(self, onm);
#line 1349 "src/proof_emit.tr"
                if ((os < 0LL)) {
#line 1350 "src/proof_emit.tr"
                    ({ TrStr _at_t20779 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("field write on unknown variable '", 33LL)), (onm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20779); _tr_str_release(_at_t20779); });
#line 1351 "src/proof_emit.tr"
                    return;
                }
#line 1352 "src/proof_emit.tr"
                if (({ __auto_type _ord_t20780 = (List_i64_get(self->slot_state, os)); __auto_type _wr = ((_ord_t20780 != _ST_OWN())); _wr; })) {
#line 1353 "src/proof_emit.tr"
                    ({ TrStr _at_t20781 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("field write on non-owned variable '", 35LL)), (onm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' (outside Core.write/store)", 28LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20781); _tr_str_release(_at_t20781); });
#line 1354 "src/proof_emit.tr"
                    return;
                }
#line 1355 "src/proof_emit.tr"
                LowerCtx_close_borrows_of(self, os, out, stmts, next_idx);
#line 1356 "src/proof_emit.tr"
                if (LowerCtx_has_borrow_of(self, os)) {
#line 1357 "src/proof_emit.tr"
                    ({ TrStr _at_t20782 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot mutate '", 15LL)), (onm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (prop)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' while borrowed ([B-1])", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20782); _tr_str_release(_at_t20782); });
#line 1358 "src/proof_emit.tr"
                    return;
                }
#line 1359 "src/proof_emit.tr"
                long long ci = ({ TrStr _at_t20783 = (LowerCtx_resolve_obj_cls(self, obj)); __auto_type _wr = (LowerCtx_find_cls(self, _at_t20783)); _tr_str_release(_at_t20783); _wr; });
#line 1360 "src/proof_emit.tr"
                bool is_own_fld = ((ci >= 0LL) && ({ TrStr _cmpa_t20784 = (List_TrStr_get(self->cls_own_fld, ci)); TrStr _cmpb_t20785 = (prop); _Bool _cmpr_t20786 = _tr_str_eqv(_cmpa_t20784, _cmpb_t20785); _tr_str_release(_cmpa_t20784); _cmpr_t20786; }));
#line 1361 "src/proof_emit.tr"
                if (is_own_fld) {
#line 1362 "src/proof_emit.tr"
                    self->has_store = true;
#line 1363 "src/proof_emit.tr"
                    bool moved = false;
#line 1364 "src/proof_emit.tr"
                    __auto_type _t20787 = _TR_PTR_DEREF(val);
                    if (_t20787.tag == HirExpr_EIdent) {
                        __auto_type vnm = _t20787.data.EIdent.name;
__auto_type is_mv = _t20787.data.EIdent.is_move;
#line 1366 "src/proof_emit.tr"
                        long long vs = LowerCtx_find_var(self, vnm);
#line 1367 "src/proof_emit.tr"
                        if ((((((vs >= 0LL) && ({ __auto_type _ord_t20788 = (List_i64_get(self->slot_state, vs)); __auto_type _wr = ((_ord_t20788 == _ST_OWN())); _wr; })) && (vs != os)) && (self->loop_depth == 0LL)) && (is_mv || (!_stmts_use(stmts, next_idx, vnm))))) {
#line 1368 "src/proof_emit.tr"
                            LowerCtx_close_borrows_of(self, vs, out, stmts, next_idx);
#line 1369 "src/proof_emit.tr"
                            if ((!LowerCtx_has_borrow_of(self, vs))) {
#line 1370 "src/proof_emit.tr"
                                ({ __auto_type _ord_t20789 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(os)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("store ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20790 = (({ TrStr _tr_cl = (_ord_t20789); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(vs)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20790); _tr_str_release(_at_t20790); });
#line 1371 "src/proof_emit.tr"
                                ({ __auto_type _ord_t20791 = (_ST_NONE()); List_i64_set(self->slot_state, vs, _ord_t20791); });
#line 1372 "src/proof_emit.tr"
                                moved = true;
                            }
                        }
                    } else if (1) {
                        __auto_type _ = _t20787;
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
                        ({ __auto_type _ord_t20792 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(os)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("store ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20793 = (({ TrStr _tr_cl = (_ord_t20792); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20793); _tr_str_release(_at_t20793); });
#line 1378 "src/proof_emit.tr"
                        ({ __auto_type _ord_t20794 = (_ST_NONE()); List_i64_set(self->slot_state, t, _ord_t20794); });
                    }
                } else {
#line 1380 "src/proof_emit.tr"
                    long long wval = 0LL;
#line 1381 "src/proof_emit.tr"
                    __auto_type _t20795 = _TR_PTR_DEREF(val);
                    if (_t20795.tag == HirExpr_ELitInt) {
                        __auto_type iv = _t20795.data.ELitInt.val;
#line 1383 "src/proof_emit.tr"
                        if ((iv >= 0LL)) {
#line 1383 "src/proof_emit.tr"
                            wval = iv;
                        }
                    } else if (_t20795.tag == HirExpr_ELitBool) {
                        __auto_type bv = _t20795.data.ELitBool.val;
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
                        __auto_type _ = _t20795;
#line 1387 "src/proof_emit.tr"
                        LowerCtx_emit_read_uses(self, val, out);
                    }
#line 1388 "src/proof_emit.tr"
                    if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1388 "src/proof_emit.tr"
                        return;
                    }
#line 1389 "src/proof_emit.tr"
                    ({ __auto_type _ord_t20796 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(os)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("write ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20797 = (({ TrStr _tr_cl = (_ord_t20796); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(wval)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20797); _tr_str_release(_at_t20797); });
                }
            } else if (1) {
                __auto_type _ = _t20778;
#line 1391 "src/proof_emit.tr"
                LowerCtx_fail(self, _tr_str_lit_len("nested field assignment is outside Tauraro.Core", 47LL));
            }
        } else if (1) {
            __auto_type _ = _t20759;
#line 1393 "src/proof_emit.tr"
            LowerCtx_fail(self, _tr_str_lit_len("assignment target is outside Tauraro.Core", 41LL));
        }
    } else if (_t20748.tag == HirStmt_SExpr) {
        __auto_type e = _t20748.data.SExpr.expr;
#line 1395 "src/proof_emit.tr"
        __auto_type _t20798 = _TR_PTR_DEREF(e);
        if (_t20798.tag == HirExpr_ECall) {
            __auto_type callee = _t20798.data.ECall.callee;
__auto_type args = _t20798.data.ECall.args;
#line 1397 "src/proof_emit.tr"
            __auto_type _t20799 = _TR_PTR_DEREF(callee);
            if (_t20799.tag == HirExpr_EIdent) {
                __auto_type cn = _t20799.data.EIdent.name;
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
                        __auto_type _t20800 = _TR_PTR_DEREF(ae);
                        if (_t20800.tag == HirExpr_EIdent) {
                            __auto_type an = _t20800.data.EIdent.name;
#line 1406 "src/proof_emit.tr"
                            long long s = LowerCtx_find_var(self, an);
#line 1407 "src/proof_emit.tr"
                            if (((s >= 0LL) && LowerCtx_is_usable(self, s))) {
#line 1408 "src/proof_emit.tr"
                                ({ TrStr _at_t20801 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("print ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20801); _tr_str_release(_at_t20801); });
#line 1409 "src/proof_emit.tr"
                                direct = true;
                            }
                        } else if (1) {
                            __auto_type _ = _t20800;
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
                            ({ TrStr _at_t20802 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("print ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20802); _tr_str_release(_at_t20802); });
#line 1415 "src/proof_emit.tr"
                            ({ TrStr _at_t20803 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20803); _tr_str_release(_at_t20803); });
#line 1416 "src/proof_emit.tr"
                            ({ __auto_type _ord_t20804 = (_ST_NONE()); List_i64_set(self->slot_state, t, _ord_t20804); });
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
                        ({ TrStr _at_t20805 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20805); _tr_str_release(_at_t20805); });
#line 1422 "src/proof_emit.tr"
                        ({ __auto_type _ord_t20806 = (_ST_NONE()); List_i64_set(self->slot_state, t, _ord_t20806); });
                    }
                }
            } else if (1) {
                __auto_type _ = _t20799;
#line 1424 "src/proof_emit.tr"
                LowerCtx_fail(self, _tr_str_lit_len("indirect/higher-order call is outside Tauraro.Core", 50LL));
            }
        } else if (_t20798.tag == HirExpr_EMethodCall) {
            __auto_type obj = _t20798.data.EMethodCall.obj;
__auto_type m = _t20798.data.EMethodCall.method;
__auto_type args = _t20798.data.EMethodCall.args;
#line 1426 "src/proof_emit.tr"
            if ((_tr_str_eqv((m), (_tr_str_lit_len("free", 4LL))) && (args->len == 0LL))) {
#line 1427 "src/proof_emit.tr"
                __auto_type _t20807 = _TR_PTR_DEREF(obj);
                if (_t20807.tag == HirExpr_EIdent) {
                    __auto_type nm = _t20807.data.EIdent.name;
#line 1429 "src/proof_emit.tr"
                    long long s = LowerCtx_find_var(self, nm);
#line 1430 "src/proof_emit.tr"
                    if (((s >= 0LL) && ({ __auto_type _ord_t20808 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t20808 == _ST_OWN())); _wr; }))) {
#line 1431 "src/proof_emit.tr"
                        LowerCtx_close_borrows_of(self, s, out, stmts, next_idx);
#line 1432 "src/proof_emit.tr"
                        if (LowerCtx_has_borrow_of(self, s)) {
#line 1433 "src/proof_emit.tr"
                            ({ TrStr _at_t20809 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot free '", 13LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' while borrowed ([B-1])", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20809); _tr_str_release(_at_t20809); });
#line 1434 "src/proof_emit.tr"
                            return;
                        }
#line 1435 "src/proof_emit.tr"
                        ({ TrStr _at_t20810 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20810); _tr_str_release(_at_t20810); });
#line 1436 "src/proof_emit.tr"
                        ({ __auto_type _ord_t20811 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20811); });
                    }
                } else if (1) {
                    __auto_type _ = _t20807;
#line 1438 "src/proof_emit.tr"
                    LowerCtx_fail(self, _tr_str_lit_len("method call '.free()' on non-local is outside Tauraro.Core", 58LL));
                }
            } else {
#line 1440 "src/proof_emit.tr"
                ({ TrStr _at_t20812 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("method call '.", 14LL)), (m))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("()' is outside Tauraro.Core", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20812); _tr_str_release(_at_t20812); });
            }
        } else if (1) {
            __auto_type _ = _t20798;
#line 1442 "src/proof_emit.tr"
            LowerCtx_emit_read_uses(self, e, out);
        }
    } else if (_t20748.tag == HirStmt_SAutoDrop) {
        __auto_type nm = _t20748.data.SAutoDrop.name;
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
                ({ TrStr _at_t20813 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20813); _tr_str_release(_at_t20813); });
#line 1451 "src/proof_emit.tr"
                ({ __auto_type _ord_t20814 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20814); });
            }
        } else if ((st == _ST_MAY())) {
#line 1453 "src/proof_emit.tr"
            LowerCtx_close_borrows_of(self, s, out, stmts, next_idx);
#line 1454 "src/proof_emit.tr"
            ({ TrStr _at_t20815 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dropf ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20815); _tr_str_release(_at_t20815); });
#line 1455 "src/proof_emit.tr"
            ({ __auto_type _ord_t20816 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20816); });
        } else if ((st == _ST_BOR())) {
#line 1457 "src/proof_emit.tr"
            ({ TrStr _at_t20817 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20817); _tr_str_release(_at_t20817); });
#line 1458 "src/proof_emit.tr"
            ({ __auto_type _ord_t20818 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20818); });
#line 1459 "src/proof_emit.tr"
            List_i64_set(self->slot_lender, s, (-1LL));
        }
    } else if (_t20748.tag == HirStmt_SFree) {
        __auto_type nm = _t20748.data.SFree.name;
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
                ({ TrStr _at_t20819 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot free '", 13LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' while borrowed ([B-1])", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t20819); _tr_str_release(_at_t20819); });
#line 1468 "src/proof_emit.tr"
                return;
            }
#line 1469 "src/proof_emit.tr"
            ({ TrStr _at_t20820 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20820); _tr_str_release(_at_t20820); });
#line 1470 "src/proof_emit.tr"
            ({ __auto_type _ord_t20821 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20821); });
        } else if ((st == _ST_MAY())) {
#line 1472 "src/proof_emit.tr"
            ({ TrStr _at_t20822 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dropf ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20822); _tr_str_release(_at_t20822); });
#line 1473 "src/proof_emit.tr"
            ({ __auto_type _ord_t20823 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t20823); });
        }
    } else if (_t20748.tag == HirStmt_SIf) {
        __auto_type cond = _t20748.data.SIf.cond;
__auto_type then_b = _t20748.data.SIf.then_b;
__auto_type else_b = _t20748.data.SIf.else_b;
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
        ({ TrStr _sbt_t20832 = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); StringBuilder_append(sb, _sbt_t20832); _tr_str_release(_sbt_t20832); });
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
            ({ TrStr _sbt_t20833 = (List_TrStr_get(then_out, ti)); StringBuilder_append(sb, _sbt_t20833); _tr_str_release(_sbt_t20833); });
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
            ({ TrStr _sbt_t20834 = (List_TrStr_get(else_out, ei)); StringBuilder_append(sb, _sbt_t20834); _tr_str_release(_sbt_t20834); });
#line 1521 "src/proof_emit.tr"
            ei = (ei + 1LL);
        }
#line 1522 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 1523 "src/proof_emit.tr"
        ({ StringObj* _uf_t20835 = (StringBuilder_to_string(sb)); TrStr _at_t20836 = (StringObj_as_str(_uf_t20835)); LowerCtx_emit_stmt(self, out, _at_t20836); _tr_str_release(_at_t20836); { if (_uf_t20835) { if (_uf_t20835->data) _tr_free(_uf_t20835->data); _tr_free(_uf_t20835); } } });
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
                    ({ __auto_type _ord_t20837 = (_ST_MAY()); List_i64_set(self->slot_state, ji, _ord_t20837); });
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
    } else if (_t20748.tag == HirStmt_SWhile) {
        __auto_type cond = _t20748.data.SWhile.cond;
__auto_type body = _t20748.data.SWhile.body;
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
            ({ __auto_type _ord_t20840 = (_ST_NONE()); List_i64_append(self->loop_entry_sts, _ord_t20840); });
        }
#line 1564 "src/proof_emit.tr"
        long long le_i = 0LL;
#line 1565 "src/proof_emit.tr"
        while (((le_i < self->slot_state->len) && (le_i < 256LL))) {
#line 1566 "src/proof_emit.tr"
            ({ __auto_type _ord_t20841 = (List_i64_get(self->slot_state, le_i)); List_i64_set(self->loop_entry_sts, (le_base + le_i), _ord_t20841); });
#line 1567 "src/proof_emit.tr"
            le_i = (le_i + 1LL);
        }
#line 1568 "src/proof_emit.tr"
        while ((le_i < 256LL)) {
#line 1569 "src/proof_emit.tr"
            ({ __auto_type _ord_t20842 = (_ST_NONE()); List_i64_set(self->loop_entry_sts, (le_base + le_i), _ord_t20842); });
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
                ({ TrStr _at_t20844 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, body_out, _at_t20844); _tr_str_release(_at_t20844); });
#line 1584 "src/proof_emit.tr"
                ({ TrStr _at_t20845 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, body_out, _at_t20845); _tr_str_release(_at_t20845); });
#line 1585 "src/proof_emit.tr"
                ({ __auto_type _ord_t20846 = (_ST_OWN()); List_i64_set(self->slot_state, cs, _ord_t20846); });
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
        ({ TrStr _sbt_t20847 = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); StringBuilder_append(sb, _sbt_t20847); _tr_str_release(_sbt_t20847); });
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
            ({ TrStr _sbt_t20848 = (List_TrStr_get(body_out, bi)); StringBuilder_append(sb, _sbt_t20848); _tr_str_release(_sbt_t20848); });
#line 1602 "src/proof_emit.tr"
            bi = (bi + 1LL);
        }
#line 1603 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 1604 "src/proof_emit.tr"
        ({ StringObj* _uf_t20849 = (StringBuilder_to_string(sb)); TrStr _at_t20850 = (StringObj_as_str(_uf_t20849)); LowerCtx_emit_stmt(self, out, _at_t20850); _tr_str_release(_at_t20850); { if (_uf_t20849) { if (_uf_t20849->data) _tr_free(_uf_t20849->data); _tr_free(_uf_t20849); } } });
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
                    ({ __auto_type _ord_t20851 = (_ST_MAY()); List_i64_set(self->slot_state, ji, _ord_t20851); });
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
    } else if (_t20748.tag == HirStmt_SBreak) {
        __auto_type bval = _t20748.data.SBreak.val;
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
            if ((((bs >= 0LL) && (bs < self->slot_state->len)) && ({ __auto_type _ord_t20852 = (List_i64_get(self->slot_state, bs)); __auto_type _wr = ((_ord_t20852 == _ST_BOR())); _wr; }))) {
#line 1637 "src/proof_emit.tr"
                ({ TrStr _at_t20853 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20853); _tr_str_release(_at_t20853); });
#line 1638 "src/proof_emit.tr"
                ({ __auto_type _ord_t20854 = (_ST_NONE()); List_i64_set(self->slot_state, bs, _ord_t20854); });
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
            ({ TrStr _sbt_t20856 = (_tr_str_wrap(_tr_int_to_str((long long)(List_i64_get(ds, ki))))); StringBuilder_append(sb, _sbt_t20856); _tr_str_release(_sbt_t20856); });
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
        ({ StringObj* _uf_t20857 = (StringBuilder_to_string(sb)); TrStr _at_t20858 = (StringObj_as_str(_uf_t20857)); LowerCtx_emit_stmt(self, out, _at_t20858); _tr_str_release(_at_t20858); { if (_uf_t20857) { if (_uf_t20857->data) _tr_free(_uf_t20857->data); _tr_free(_uf_t20857); } } });
#line 1664 "src/proof_emit.tr"
        self->exited = true;
        List_i64_free(ds);
        StringBuilder__tr_fn_free(sb);
    } else if (_t20748.tag == HirStmt_SContinue) {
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
            if ((((bs >= 0LL) && (bs < self->slot_state->len)) && ({ __auto_type _ord_t20859 = (List_i64_get(self->slot_state, bs)); __auto_type _wr = ((_ord_t20859 == _ST_BOR())); _wr; }))) {
#line 1674 "src/proof_emit.tr"
                ({ TrStr _at_t20860 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20860); _tr_str_release(_at_t20860); });
#line 1675 "src/proof_emit.tr"
                ({ __auto_type _ord_t20861 = (_ST_NONE()); List_i64_set(self->slot_state, bs, _ord_t20861); });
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
            ({ TrStr _sbt_t20863 = (_tr_str_wrap(_tr_int_to_str((long long)(List_i64_get(ds, ki))))); StringBuilder_append(sb, _sbt_t20863); _tr_str_release(_sbt_t20863); });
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
        ({ StringObj* _uf_t20864 = (StringBuilder_to_string(sb)); TrStr _at_t20865 = (StringObj_as_str(_uf_t20864)); LowerCtx_emit_stmt(self, out, _at_t20865); _tr_str_release(_at_t20865); { if (_uf_t20864) { if (_uf_t20864->data) _tr_free(_uf_t20864->data); _tr_free(_uf_t20864); } } });
#line 1701 "src/proof_emit.tr"
        self->exited = true;
        List_i64_free(ds);
        StringBuilder__tr_fn_free(sb);
    } else if (_t20748.tag == HirStmt_SReturn) {
        __auto_type val = _t20748.data.SReturn.val;
#line 1703 "src/proof_emit.tr"
        long long rs = (-1LL);
#line 1704 "src/proof_emit.tr"
        if ((((unsigned long long)(val)) == ((unsigned long long)(0LL)))) {
#line 1705 "src/proof_emit.tr"
            rs = LowerCtx_alloc_tmp(self);
#line 1706 "src/proof_emit.tr"
            ({ TrStr _at_t20866 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(rs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20866); _tr_str_release(_at_t20866); });
#line 1707 "src/proof_emit.tr"
            ({ __auto_type _ord_t20867 = (_ST_OWN()); List_i64_set(self->slot_state, rs, _ord_t20867); });
        } else {
#line 1709 "src/proof_emit.tr"
            bool direct_own = false;
#line 1710 "src/proof_emit.tr"
            __auto_type _t20868 = _TR_PTR_DEREF(val);
            if (_t20868.tag == HirExpr_EIdent) {
                __auto_type nm = _t20868.data.EIdent.name;
#line 1712 "src/proof_emit.tr"
                long long s = LowerCtx_find_var(self, nm);
#line 1713 "src/proof_emit.tr"
                if (((s >= 0LL) && ({ __auto_type _ord_t20869 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t20869 == _ST_OWN())); _wr; }))) {
#line 1714 "src/proof_emit.tr"
                    rs = s;
#line 1715 "src/proof_emit.tr"
                    direct_own = true;
                }
            } else if (1) {
                __auto_type _ = _t20868;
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
        ({ TrStr _at_t20870 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(rs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("ret ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20870); _tr_str_release(_at_t20870); });
#line 1724 "src/proof_emit.tr"
        self->exited = true;
    } else if (_t20748.tag == HirStmt_SRaise) {
        __auto_type val = _t20748.data.SRaise.val;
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
        ({ __auto_type _ord_t20871 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(es)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("raise ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t20872 = (({ TrStr _tr_cl = (_ord_t20871); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(xs)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20872); _tr_str_release(_at_t20872); });
#line 1734 "src/proof_emit.tr"
        self->exited = true;
    } else if (_t20748.tag == HirStmt_SAssert) {
        __auto_type cond = _t20748.data.SAssert.cond;
#line 1736 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, cond, out);
    } else if (_t20748.tag == HirStmt_STry) {
        __auto_type try_body = _t20748.data.STry.try_body;
__auto_type catches = _t20748.data.STry.catches;
__auto_type finally_b = _t20748.data.STry.finally_b;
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
            ({ TrStr _at_t20873 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20873); _tr_str_release(_at_t20873); });
#line 1755 "src/proof_emit.tr"
            ({ __auto_type _ord_t20874 = (_ST_OWN()); List_i64_set(self->slot_state, cs, _ord_t20874); });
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
                    long long es = ({ TrStr _apt_t20881 = _tr_str_retain(cc->err_name); TrStr _apt_t20882 = _tr_str_retain(cc->err_type->name); __auto_type _wr = (LowerCtx_bind_var(self, _apt_t20881, _apt_t20882, false)); _tr_str_release(_apt_t20881); _tr_str_release(_apt_t20882); _wr; });
#line 1781 "src/proof_emit.tr"
                    ({ TrStr _at_t20883 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(es)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, catch_out, _at_t20883); _tr_str_release(_at_t20883); });
#line 1782 "src/proof_emit.tr"
                    ({ __auto_type _ord_t20884 = (_ST_OWN()); List_i64_set(self->slot_state, es, _ord_t20884); });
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
            ({ TrStr _sbt_t20885 = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); StringBuilder_append(sb, _sbt_t20885); _tr_str_release(_sbt_t20885); });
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
                ({ TrStr _sbt_t20886 = (List_TrStr_get(try_out, ti)); StringBuilder_append(sb, _sbt_t20886); _tr_str_release(_sbt_t20886); });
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
                ({ TrStr _sbt_t20887 = (List_TrStr_get(catch_out, ei)); StringBuilder_append(sb, _sbt_t20887); _tr_str_release(_sbt_t20887); });
#line 1808 "src/proof_emit.tr"
                ei = (ei + 1LL);
            }
#line 1809 "src/proof_emit.tr"
            StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 1810 "src/proof_emit.tr"
            ({ StringObj* _uf_t20888 = (StringBuilder_to_string(sb)); TrStr _at_t20889 = (StringObj_as_str(_uf_t20888)); LowerCtx_emit_stmt(self, out, _at_t20889); _tr_str_release(_at_t20889); { if (_uf_t20888) { if (_uf_t20888->data) _tr_free(_uf_t20888->data); _tr_free(_uf_t20888); } } });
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
                        ({ __auto_type _ord_t20890 = (_ST_MAY()); List_i64_set(self->slot_state, ji, _ord_t20890); });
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
            { __auto_type _ds_t20891 = ((HirBlock*)List_ptr_pop(self->fin_stack)); _tr_obj_release(_ds_t20891, _trdrop_HirBlock); }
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
    } else if (_t20748.tag == HirStmt_SWith) {
        __auto_type items = _t20748.data.SWith.items;
__auto_type aliases = _t20748.data.SWith.aliases;
__auto_type body = _t20748.data.SWith.body;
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
                ({ __auto_type _ord_t20892 = (_ST_OWN()); List_i64_set(self->slot_state, ws, _ord_t20892); });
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
                ({ TrStr _at_t20893 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(wt)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20893); _tr_str_release(_at_t20893); });
#line 1864 "src/proof_emit.tr"
                ({ __auto_type _ord_t20894 = (_ST_NONE()); List_i64_set(self->slot_state, wt, _ord_t20894); });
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
    } else if (_t20748.tag == HirStmt_SFor) {
        __auto_type vname = _t20748.data.SFor.var;
__auto_type iter = _t20748.data.SFor.iter;
__auto_type body = _t20748.data.SFor.body;
#line 1874 "src/proof_emit.tr"
        if ((!LowerCtx__is_range_iter(self, iter))) {
#line 1875 "src/proof_emit.tr"
            LowerCtx_fail(self, _tr_str_lit_len("for-loop over non-range iterator is outside Tauraro.Core (use range() or while)", 79LL));
#line 1876 "src/proof_emit.tr"
            return;
        }
#line 1877 "src/proof_emit.tr"
        __auto_type _t20895 = _TR_PTR_DEREF(iter);
        if (_t20895.tag == HirExpr_ERange) {
            __auto_type rs = _t20895.data.ERange.start;
__auto_type re = _t20895.data.ERange.end;
#line 1879 "src/proof_emit.tr"
            LowerCtx_emit_read_uses(self, rs, out);
#line 1880 "src/proof_emit.tr"
            LowerCtx_emit_read_uses(self, re, out);
        } else if (_t20895.tag == HirExpr_ECall) {
            __auto_type rargs = _t20895.data.ECall.args;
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
            __auto_type _ = _t20895;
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
        ({ TrStr _at_t20896 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t20896); _tr_str_release(_at_t20896); });
#line 1890 "src/proof_emit.tr"
        ({ __auto_type _ord_t20897 = (_ST_OWN()); List_i64_set(self->slot_state, cs, _ord_t20897); });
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
            ({ __auto_type _ord_t20900 = (_ST_NONE()); List_i64_append(self->loop_entry_sts, _ord_t20900); });
        }
#line 1900 "src/proof_emit.tr"
        long long le_i = 0LL;
#line 1901 "src/proof_emit.tr"
        while (((le_i < self->slot_state->len) && (le_i < 256LL))) {
#line 1902 "src/proof_emit.tr"
            ({ __auto_type _ord_t20901 = (List_i64_get(self->slot_state, le_i)); List_i64_set(self->loop_entry_sts, (le_base + le_i), _ord_t20901); });
#line 1903 "src/proof_emit.tr"
            le_i = (le_i + 1LL);
        }
#line 1904 "src/proof_emit.tr"
        while ((le_i < 256LL)) {
#line 1905 "src/proof_emit.tr"
            ({ __auto_type _ord_t20902 = (_ST_NONE()); List_i64_set(self->loop_entry_sts, (le_base + le_i), _ord_t20902); });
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
            ({ TrStr _at_t20904 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(vs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, body_out, _at_t20904); _tr_str_release(_at_t20904); });
#line 1914 "src/proof_emit.tr"
            ({ __auto_type _ord_t20905 = (_ST_OWN()); List_i64_set(self->slot_state, vs, _ord_t20905); });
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
            ({ TrStr _at_t20906 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, body_out, _at_t20906); _tr_str_release(_at_t20906); });
#line 1921 "src/proof_emit.tr"
            ({ TrStr _at_t20907 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, body_out, _at_t20907); _tr_str_release(_at_t20907); });
#line 1922 "src/proof_emit.tr"
            ({ __auto_type _ord_t20908 = (_ST_OWN()); List_i64_set(self->slot_state, cs, _ord_t20908); });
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
        ({ TrStr _sbt_t20909 = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); StringBuilder_append(sb, _sbt_t20909); _tr_str_release(_sbt_t20909); });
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
            ({ TrStr _sbt_t20910 = (List_TrStr_get(body_out, bi)); StringBuilder_append(sb, _sbt_t20910); _tr_str_release(_sbt_t20910); });
#line 1939 "src/proof_emit.tr"
            bi = (bi + 1LL);
        }
#line 1940 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 1941 "src/proof_emit.tr"
        ({ StringObj* _uf_t20911 = (StringBuilder_to_string(sb)); TrStr _at_t20912 = (StringObj_as_str(_uf_t20911)); LowerCtx_emit_stmt(self, out, _at_t20912); _tr_str_release(_at_t20912); { if (_uf_t20911) { if (_uf_t20911->data) _tr_free(_uf_t20911->data); _tr_free(_uf_t20911); } } });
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
                    ({ __auto_type _ord_t20913 = (_ST_MAY()); List_i64_set(self->slot_state, ji, _ord_t20913); });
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
    } else if (_t20748.tag == HirStmt_SForUnpack) {
#line 1963 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("for-unpack loop is outside Tauraro.Core", 39LL));
    } else if (_t20748.tag == HirStmt_SMatch) {
        __auto_type expr = _t20748.data.SMatch.expr;
__auto_type arms = _t20748.data.SMatch.arms;
#line 1965 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, expr, out);
#line 1966 "src/proof_emit.tr"
        if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1966 "src/proof_emit.tr"
            return;
        }
#line 1967 "src/proof_emit.tr"
        LowerCtx__lower_match_arms(self, arms, 0LL, out);
    } else if (_t20748.tag == HirStmt_SUnsafe) {
        __auto_type _ = _t20748.data.SUnsafe.body;
#line 1969 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("unsafe block is outside Tauraro.Core (§8 A5)", 45LL));
    } else if (_t20748.tag == HirStmt_SAsm) {
#line 1971 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("inline asm is outside Tauraro.Core (§8 A5)", 43LL));
    } else if (_t20748.tag == HirStmt_SSpawn) {
        __auto_type _ = _t20748.data.SSpawn.expr;
#line 1973 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("spawn/concurrency is outside Tauraro.Core (proved separately in proof/Tauraro/Threads.lean)", 91LL));
    } else if (_t20748.tag == HirStmt_STaskGroup) {
        __auto_type _ = _t20748.data.STaskGroup.body;
#line 1975 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("task_group is outside Tauraro.Core", 34LL));
    } else if (_t20748.tag == HirStmt_SGpuBlock) {
        __auto_type _ = _t20748.data.SGpuBlock.body;
#line 1977 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("gpu block is outside Tauraro.Core (§8 A5)", 42LL));
    } else if (_t20748.tag == HirStmt_SChanSelect) {
        __auto_type _ = _t20748.data.SChanSelect.cases;
#line 1979 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("chan select is outside Tauraro.Core", 35LL));
    } else if (_t20748.tag == HirStmt_SDefer) {
        __auto_type dstmt = _t20748.data.SDefer.stmt;
#line 1981 "src/proof_emit.tr"
        List_ptr_append(self->defer_stack, dstmt);
    } else if (_t20748.tag == HirStmt_SMultiLet) {
#line 1983 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("tuple destructuring let is outside Tauraro.Core", 47LL));
    } else if (1) {
        __auto_type _ = _t20748;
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
        if (({ TrStr _cmpa_t20914 = (List_TrStr_get(xs, i)); TrStr _cmpb_t20915 = (target); _Bool _cmpr_t20916 = _tr_str_eqv(_cmpa_t20914, _cmpb_t20915); _tr_str_release(_cmpa_t20914); _cmpr_t20916; })) {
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
            ({ TrStr _sbt_t20917 = (_tr_str_slicev((s), i, (i + 1LL))); StringBuilder_append(sb, _sbt_t20917); _tr_str_release(_sbt_t20917); });
        }
#line 112 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 113 "src/proof_emit.tr"
    return ({ StringObj* _uf_t20918 = (StringBuilder_to_string(sb)); __auto_type _wr = (StringObj_as_str(_uf_t20918)); { if (_uf_t20918) { if (_uf_t20918->data) _tr_free(_uf_t20918->data); _tr_free(_uf_t20918); } } _wr; });
}

__attribute__((hot)) bool _expr_uses(HirExpr* e, TrStr name) {
#line 116 "src/proof_emit.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 116 "src/proof_emit.tr"
        return false;
    }
#line 117 "src/proof_emit.tr"
    __auto_type _t20919 = _TR_PTR_DEREF(e);
    if (_t20919.tag == HirExpr_EIdent) {
        __auto_type nm = _t20919.data.EIdent.name;
#line 119 "src/proof_emit.tr"
        bool _trret3409 = _tr_str_eqv((nm), (name));
        return _trret3409;
    } else if (_t20919.tag == HirExpr_EBinOp) {
        __auto_type l = _t20919.data.EBinOp.left;
__auto_type r = _t20919.data.EBinOp.right;
#line 121 "src/proof_emit.tr"
        return (_expr_uses(l, name) || _expr_uses(r, name));
    } else if (_t20919.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t20919.data.EUnaryOp.expr;
#line 123 "src/proof_emit.tr"
        return _expr_uses(x, name);
    } else if (_t20919.tag == HirExpr_ECall) {
        __auto_type callee = _t20919.data.ECall.callee;
__auto_type args = _t20919.data.ECall.args;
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
    } else if (_t20919.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t20919.data.EMethodCall.obj;
__auto_type args = _t20919.data.EMethodCall.args;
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
    } else if (_t20919.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t20919.data.EPropAccess.obj;
#line 139 "src/proof_emit.tr"
        return _expr_uses(obj, name);
    } else if (_t20919.tag == HirExpr_EIndex) {
        __auto_type obj = _t20919.data.EIndex.obj;
__auto_type ix = _t20919.data.EIndex._tr_v_index;
#line 141 "src/proof_emit.tr"
        return (_expr_uses(obj, name) || _expr_uses(ix, name));
    } else if (_t20919.tag == HirExpr_ECast) {
        __auto_type x = _t20919.data.ECast.expr;
#line 143 "src/proof_emit.tr"
        return _expr_uses(x, name);
    } else if (_t20919.tag == HirExpr_ETryExpr) {
        __auto_type x = _t20919.data.ETryExpr.expr;
#line 145 "src/proof_emit.tr"
        return _expr_uses(x, name);
    } else if (_t20919.tag == HirExpr_EIfElse) {
        __auto_type c = _t20919.data.EIfElse.cond;
__auto_type t = _t20919.data.EIfElse.then_e;
__auto_type el = _t20919.data.EIfElse.else_e;
#line 147 "src/proof_emit.tr"
        return ((_expr_uses(c, name) || _expr_uses(t, name)) || _expr_uses(el, name));
    } else if (_t20919.tag == HirExpr_ESizeOf) {
#line 149 "src/proof_emit.tr"
        return false;
    } else if (1) {
        __auto_type _ = _t20919;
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
    __auto_type _t20920 = _TR_PTR_DEREF(sp);
    if (_t20920.tag == HirStmt_SExpr) {
        __auto_type e = _t20920.data.SExpr.expr;
#line 160 "src/proof_emit.tr"
        return _expr_uses(e, name);
    } else if (_t20920.tag == HirStmt_SLet) {
        __auto_type val = _t20920.data.SLet.val;
#line 162 "src/proof_emit.tr"
        return _expr_uses(val, name);
    } else if (_t20920.tag == HirStmt_SAssign) {
        __auto_type tgt = _t20920.data.SAssign.target;
__auto_type val = _t20920.data.SAssign.val;
#line 164 "src/proof_emit.tr"
        return (_expr_uses(tgt, name) || _expr_uses(val, name));
    } else if (_t20920.tag == HirStmt_SReturn) {
        __auto_type val = _t20920.data.SReturn.val;
#line 166 "src/proof_emit.tr"
        return _expr_uses(val, name);
    } else if (_t20920.tag == HirStmt_SBreak) {
        __auto_type val = _t20920.data.SBreak.val;
#line 168 "src/proof_emit.tr"
        return _expr_uses(val, name);
    } else if (_t20920.tag == HirStmt_SRaise) {
        __auto_type val = _t20920.data.SRaise.val;
#line 170 "src/proof_emit.tr"
        return _expr_uses(val, name);
    } else if (_t20920.tag == HirStmt_SIf) {
        __auto_type c = _t20920.data.SIf.cond;
__auto_type tb = _t20920.data.SIf.then_b;
__auto_type eb = _t20920.data.SIf.else_b;
#line 172 "src/proof_emit.tr"
        bool _trret3410 = ((_expr_uses(c, name) || _block_uses(tb, name)) || _block_uses(eb, name));
        return _trret3410;
    } else if (_t20920.tag == HirStmt_SWhile) {
        __auto_type c = _t20920.data.SWhile.cond;
__auto_type body = _t20920.data.SWhile.body;
#line 174 "src/proof_emit.tr"
        bool _trret3411 = (_expr_uses(c, name) || _block_uses(body, name));
        return _trret3411;
    } else if (_t20920.tag == HirStmt_SAssert) {
        __auto_type c = _t20920.data.SAssert.cond;
__auto_type msg = _t20920.data.SAssert.msg;
#line 176 "src/proof_emit.tr"
        return (_expr_uses(c, name) || _expr_uses(msg, name));
    } else if (_t20920.tag == HirStmt_SFree) {
        __auto_type nm = _t20920.data.SFree.name;
#line 178 "src/proof_emit.tr"
        bool _trret3412 = _tr_str_eqv((nm), (name));
        return _trret3412;
    } else if (_t20920.tag == HirStmt_SAutoDrop) {
#line 180 "src/proof_emit.tr"
        return false;
    } else if (_t20920.tag == HirStmt_STry) {
        __auto_type tb = _t20920.data.STry.try_body;
__auto_type catches = _t20920.data.STry.catches;
__auto_type fb = _t20920.data.STry.finally_b;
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
    } else if (_t20920.tag == HirStmt_SWith) {
        __auto_type items = _t20920.data.SWith.items;
__auto_type body = _t20920.data.SWith.body;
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
        bool _trret3413 = _block_uses(body, name);
        return _trret3413;
    } else if (_t20920.tag == HirStmt_SFor) {
        __auto_type it = _t20920.data.SFor.iter;
__auto_type body = _t20920.data.SFor.body;
#line 195 "src/proof_emit.tr"
        bool _trret3414 = (_expr_uses(it, name) || _block_uses(body, name));
        return _trret3414;
    } else if (_t20920.tag == HirStmt_SMatch) {
        __auto_type e = _t20920.data.SMatch.expr;
__auto_type arms = _t20920.data.SMatch.arms;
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
    } else if (_t20920.tag == HirStmt_SDefer) {
        __auto_type ds = _t20920.data.SDefer.stmt;
#line 205 "src/proof_emit.tr"
        return _stmt_uses(ds, name);
    } else if (1) {
        __auto_type _ = _t20920;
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
    __auto_type _t20921 = _TR_PTR_DEREF(e);
    if (_t20921.tag == HirExpr_EIdent) {
        __auto_type ty = _t20921.data.EIdent.ty;
        TrStr _trret3415 = _tr_str_retain(ty->name);
        return _trret3415;
    } else if (_t20921.tag == HirExpr_ECall) {
        __auto_type ty = _t20921.data.ECall.ty;
        TrStr _trret3416 = _tr_str_retain(ty->name);
        return _trret3416;
    } else if (_t20921.tag == HirExpr_EPropAccess) {
        __auto_type ty = _t20921.data.EPropAccess.ty;
        TrStr _trret3417 = _tr_str_retain(ty->name);
        return _trret3417;
    } else if (_t20921.tag == HirExpr_ETryExpr) {
        __auto_type ty = _t20921.data.ETryExpr.ty;
        TrStr _trret3418 = _tr_str_retain(ty->name);
        return _trret3418;
    } else if (_t20921.tag == HirExpr_ECast) {
        __auto_type ty = _t20921.data.ECast.target_ty;
        TrStr _trret3419 = _tr_str_retain(ty->name);
        return _trret3419;
    } else if (1) {
        __auto_type _ = _t20921;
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
    __auto_type _t20922 = _TR_PTR_DEREF(e);
    if (_t20922.tag == HirExpr_EIdent) {
        __auto_type nm = _t20922.data.EIdent.name;
        bool _trret3420 = _tr_str_eqv((nm), (name));
        return _trret3420;
    } else if (1) {
        __auto_type _ = _t20922;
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
    __auto_type _t20923 = _TR_PTR_DEREF(e);
    if (_t20923.tag == HirExpr_ECall) {
        __auto_type callee = _t20923.data.ECall.callee;
__auto_type args = _t20923.data.ECall.args;
#line 237 "src/proof_emit.tr"
        __auto_type _t20924 = _TR_PTR_DEREF(callee);
        if (_t20924.tag == HirExpr_EIdent) {
            __auto_type cn = _t20924.data.EIdent.name;
#line 239 "src/proof_emit.tr"
            long long fid = _find_str(fn_names, cn);
#line 240 "src/proof_emit.tr"
            if ((fid >= 0LL)) {
#line 241 "src/proof_emit.tr"
                long long i = 0LL;
#line 242 "src/proof_emit.tr"
                while (((i < args->len) && (i < List_i64_get(fn_param_cnt, fid)))) {
#line 243 "src/proof_emit.tr"
                    __auto_type _t20925 = _TR_PTR_DEREF(((HirExpr*)List_ptr_get(args, i)));
                    if (_t20925.tag == HirExpr_EIdent) {
                        __auto_type an = _t20925.data.EIdent.name;
#line 245 "src/proof_emit.tr"
                        if ((_tr_str_eqv((an), (pname)) && (List_i64_get(needs_own, ((fid * 64LL) + i)) != 0LL))) {
#line 246 "src/proof_emit.tr"
                            return true;
                        }
                    } else if (1) {
                        __auto_type _ = _t20925;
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
            __auto_type _ = _t20924;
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
    } else if (_t20923.tag == HirExpr_EBinOp) {
        __auto_type l = _t20923.data.EBinOp.left;
__auto_type r = _t20923.data.EBinOp.right;
#line 260 "src/proof_emit.tr"
        return (_expr_needs_own(l, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own) || _expr_needs_own(r, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own));
    } else if (_t20923.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t20923.data.EUnaryOp.expr;
#line 262 "src/proof_emit.tr"
        return _expr_needs_own(x, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
    } else if (_t20923.tag == HirExpr_ETryExpr) {
        __auto_type x = _t20923.data.ETryExpr.expr;
#line 264 "src/proof_emit.tr"
        return _expr_needs_own(x, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
    } else if (1) {
        __auto_type _ = _t20923;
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
    __auto_type _t20926 = _TR_PTR_DEREF(sp);
    if (_t20926.tag == HirStmt_SReturn) {
        __auto_type val = _t20926.data.SReturn.val;
#line 272 "src/proof_emit.tr"
        if (_expr_is_direct_ident(val, pname)) {
#line 272 "src/proof_emit.tr"
            return true;
        }
#line 273 "src/proof_emit.tr"
        return _expr_needs_own(val, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
    } else if (_t20926.tag == HirStmt_SRaise) {
        __auto_type val = _t20926.data.SRaise.val;
#line 275 "src/proof_emit.tr"
        if (_expr_is_direct_ident(val, pname)) {
#line 275 "src/proof_emit.tr"
            return true;
        }
#line 276 "src/proof_emit.tr"
        return _expr_needs_own(val, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
    } else if (_t20926.tag == HirStmt_SAssign) {
        __auto_type tgt = _t20926.data.SAssign.target;
__auto_type val = _t20926.data.SAssign.val;
#line 278 "src/proof_emit.tr"
        __auto_type _t20927 = _TR_PTR_DEREF(tgt);
        if (_t20927.tag == HirExpr_EIdent) {
            __auto_type tn = _t20927.data.EIdent.name;
#line 280 "src/proof_emit.tr"
            if (_tr_str_eqv((tn), (pname))) {
#line 280 "src/proof_emit.tr"
                return true;
            }
        } else if (_t20927.tag == HirExpr_EPropAccess) {
            __auto_type obj = _t20927.data.EPropAccess.obj;
__auto_type prop = _t20927.data.EPropAccess.prop;
#line 282 "src/proof_emit.tr"
            if (_expr_is_direct_ident(obj, pname)) {
#line 283 "src/proof_emit.tr"
                return true;
            }
#line 284 "src/proof_emit.tr"
            long long ci = ({ TrStr _at_t20928 = (_expr_cls_name(obj)); __auto_type _wr = (_find_str(cls_names, _at_t20928)); _tr_str_release(_at_t20928); _wr; });
#line 285 "src/proof_emit.tr"
            if ((((ci >= 0LL) && ({ TrStr _cmpa_t20929 = (List_TrStr_get(cls_own_fld, ci)); TrStr _cmpb_t20930 = (prop); _Bool _cmpr_t20931 = _tr_str_eqv(_cmpa_t20929, _cmpb_t20930); _tr_str_release(_cmpa_t20929); _cmpr_t20931; })) && _expr_is_direct_ident(val, pname))) {
#line 286 "src/proof_emit.tr"
                return true;
            }
        } else if (1) {
            __auto_type _ = _t20927;
            /* pass */
        }
#line 288 "src/proof_emit.tr"
        return _expr_needs_own(val, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
    } else if (_t20926.tag == HirStmt_SLet) {
        __auto_type val = _t20926.data.SLet.val;
#line 290 "src/proof_emit.tr"
        return _expr_needs_own(val, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
    } else if (_t20926.tag == HirStmt_SExpr) {
        __auto_type e = _t20926.data.SExpr.expr;
#line 292 "src/proof_emit.tr"
        return _expr_needs_own(e, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
    } else if (_t20926.tag == HirStmt_SFree) {
        __auto_type nm = _t20926.data.SFree.name;
#line 294 "src/proof_emit.tr"
        bool _trret3421 = _tr_str_eqv((nm), (pname));
        return _trret3421;
    } else if (_t20926.tag == HirStmt_SIf) {
        __auto_type c = _t20926.data.SIf.cond;
__auto_type tb = _t20926.data.SIf.then_b;
__auto_type eb = _t20926.data.SIf.else_b;
#line 296 "src/proof_emit.tr"
        if (_expr_needs_own(c, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)) {
#line 296 "src/proof_emit.tr"
            return true;
        }
#line 297 "src/proof_emit.tr"
        bool _trret3422 = (_block_needs_own(tb, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own) || _block_needs_own(eb, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own));
        return _trret3422;
    } else if (_t20926.tag == HirStmt_SWhile) {
        __auto_type c = _t20926.data.SWhile.cond;
__auto_type body = _t20926.data.SWhile.body;
#line 299 "src/proof_emit.tr"
        if (_expr_needs_own(c, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)) {
#line 299 "src/proof_emit.tr"
            return true;
        }
#line 300 "src/proof_emit.tr"
        bool _trret3423 = _block_needs_own(body, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
        return _trret3423;
    } else if (_t20926.tag == HirStmt_STry) {
        __auto_type tb = _t20926.data.STry.try_body;
__auto_type catches = _t20926.data.STry.catches;
__auto_type fb = _t20926.data.STry.finally_b;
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
    } else if (_t20926.tag == HirStmt_SWith) {
        __auto_type items = _t20926.data.SWith.items;
__auto_type body = _t20926.data.SWith.body;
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
        bool _trret3424 = _block_needs_own(body, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
        return _trret3424;
    } else if (_t20926.tag == HirStmt_SFor) {
        __auto_type it = _t20926.data.SFor.iter;
__auto_type body = _t20926.data.SFor.body;
#line 316 "src/proof_emit.tr"
        if (_expr_needs_own(it, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)) {
#line 316 "src/proof_emit.tr"
            return true;
        }
#line 317 "src/proof_emit.tr"
        bool _trret3425 = _block_needs_own(body, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
        return _trret3425;
    } else if (_t20926.tag == HirStmt_SMatch) {
        __auto_type e = _t20926.data.SMatch.expr;
__auto_type arms = _t20926.data.SMatch.arms;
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
    } else if (_t20926.tag == HirStmt_SDefer) {
        __auto_type ds = _t20926.data.SDefer.stmt;
#line 328 "src/proof_emit.tr"
        return _stmt_needs_own(ds, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
    } else if (1) {
        __auto_type _ = _t20926;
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
    __auto_type _t20932 = _TR_PTR_DEREF(e);
    if (_t20932.tag == HirExpr_ECall) {
        __auto_type callee = _t20932.data.ECall.callee;
__auto_type args = _t20932.data.ECall.args;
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
        __auto_type _t20933 = _TR_PTR_DEREF(callee);
        if (_t20933.tag == HirExpr_EIdent) {
            __auto_type cn = _t20933.data.EIdent.name;
#line 350 "src/proof_emit.tr"
            long long fid = _find_str(fn_names, cn);
#line 351 "src/proof_emit.tr"
            if ((fid >= 0LL)) {
#line 352 "src/proof_emit.tr"
                long long j = 0LL;
#line 353 "src/proof_emit.tr"
                while (((j < args->len) && (j < List_i64_get(fn_param_cnt, fid)))) {
#line 354 "src/proof_emit.tr"
                    __auto_type _t20934 = _TR_PTR_DEREF(((HirExpr*)List_ptr_get(args, j)));
                    if (_t20934.tag == HirExpr_EIdent) {
                        __auto_type an = _t20934.data.EIdent.name;
__auto_type aty = _t20934.data.EIdent.ty;
__auto_type is_mv = _t20934.data.EIdent.is_move;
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
                        __auto_type _ = _t20934;
                        /* pass */
                    }
#line 367 "src/proof_emit.tr"
                    j = (j + 1LL);
                }
            }
        } else if (1) {
            __auto_type _ = _t20933;
            /* pass */
        }
#line 369 "src/proof_emit.tr"
        return true;
    } else if (_t20932.tag == HirExpr_EBinOp) {
        __auto_type l = _t20932.data.EBinOp.left;
__auto_type r = _t20932.data.EBinOp.right;
#line 371 "src/proof_emit.tr"
        _scan_call_reuse_expr(l, rest_stmts, rest_idx, in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
#line 372 "src/proof_emit.tr"
        _scan_call_reuse_expr(r, rest_stmts, rest_idx, in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
#line 373 "src/proof_emit.tr"
        return true;
    } else if (_t20932.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t20932.data.EUnaryOp.expr;
#line 375 "src/proof_emit.tr"
        return _scan_call_reuse_expr(x, rest_stmts, rest_idx, in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
    } else if (_t20932.tag == HirExpr_ETryExpr) {
        __auto_type x = _t20932.data.ETryExpr.expr;
#line 377 "src/proof_emit.tr"
        return _scan_call_reuse_expr(x, rest_stmts, rest_idx, in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
    } else if (1) {
        __auto_type _ = _t20932;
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
            __auto_type _t20935 = _TR_PTR_DEREF(sp);
            if (_t20935.tag == HirStmt_SExpr) {
                __auto_type e = _t20935.data.SExpr.expr;
#line 388 "src/proof_emit.tr"
                _scan_call_reuse_expr(e, stmts, (i + 1LL), in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
            } else if (_t20935.tag == HirStmt_SLet) {
                __auto_type val = _t20935.data.SLet.val;
#line 390 "src/proof_emit.tr"
                _scan_call_reuse_expr(val, stmts, (i + 1LL), in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
            } else if (_t20935.tag == HirStmt_SAssign) {
                __auto_type val = _t20935.data.SAssign.val;
#line 392 "src/proof_emit.tr"
                _scan_call_reuse_expr(val, stmts, (i + 1LL), in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
            } else if (_t20935.tag == HirStmt_SReturn) {
                __auto_type val = _t20935.data.SReturn.val;
#line 394 "src/proof_emit.tr"
                _scan_call_reuse_expr(val, stmts, (i + 1LL), in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
            } else if (_t20935.tag == HirStmt_SRaise) {
                __auto_type val = _t20935.data.SRaise.val;
#line 396 "src/proof_emit.tr"
                _scan_call_reuse_expr(val, stmts, (i + 1LL), in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
            } else if (_t20935.tag == HirStmt_SIf) {
                __auto_type c = _t20935.data.SIf.cond;
__auto_type tb = _t20935.data.SIf.then_b;
__auto_type eb = _t20935.data.SIf.else_b;
#line 398 "src/proof_emit.tr"
                _scan_call_reuse_expr(c, stmts, (i + 1LL), in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
#line 399 "src/proof_emit.tr"
                _scan_call_reuse_stmts(tb->stmts, in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
#line 400 "src/proof_emit.tr"
                _scan_call_reuse_stmts(eb->stmts, in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
            } else if (_t20935.tag == HirStmt_SWhile) {
                __auto_type c = _t20935.data.SWhile.cond;
__auto_type body = _t20935.data.SWhile.body;
#line 402 "src/proof_emit.tr"
                _scan_call_reuse_expr(c, stmts, (i + 1LL), true, param_names, fn_names, fn_param_cnt, force_cpy);
#line 403 "src/proof_emit.tr"
                _scan_call_reuse_stmts(body->stmts, true, param_names, fn_names, fn_param_cnt, force_cpy);
            } else if (1) {
                __auto_type _ = _t20935;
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
        ({ TrStr _sbt_t20936 = (List_TrStr_get(stmts, i)); StringBuilder_append(sb, _sbt_t20936); _tr_str_release(_sbt_t20936); });
#line 1998 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 1999 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 2000 "src/proof_emit.tr"
    return ({ StringObj* _uf_t20937 = (StringBuilder_to_string(sb)); __auto_type _wr = (StringObj_as_str(_uf_t20937)); { if (_uf_t20937) { if (_uf_t20937->data) _tr_free(_uf_t20937->data); _tr_free(_uf_t20937); } } _wr; });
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
        ({ TrStr _sbt_t20938 = (_tr_str_wrap(_tr_int_to_str((long long)(List_i64_get(xs, i))))); StringBuilder_append(sb, _sbt_t20938); _tr_str_release(_sbt_t20938); });
#line 2022 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 2023 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 2024 "src/proof_emit.tr"
    return ({ StringObj* _uf_t20939 = (StringBuilder_to_string(sb)); __auto_type _wr = (StringObj_as_str(_uf_t20939)); { if (_uf_t20939) { if (_uf_t20939->data) _tr_free(_uf_t20939->data); _tr_free(_uf_t20939); } } _wr; });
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
            ({ TrStr _at_t20940 = (_tr_strx_concatv((_tr_str_lit_len("MIR borrow use-after-drop in ", 29LL)), (ctx))); List_TrStr_append(err_out, _at_t20940); _tr_str_release(_at_t20940); });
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
                ({ TrStr _at_t20941 = (_tr_strx_concatv((_tr_str_lit_len("MIR consume use-after-drop in ", 30LL)), (ctx))); List_TrStr_append(err_out, _at_t20941); _tr_str_release(_at_t20941); });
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
    TrStr _sfo_t20942 = st->error;
    st->error = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t20942);
#line 2098 "src/proof_emit.tr"
    TrStr _sfo_t20943 = st->lean;
    st->lean = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t20943);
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
            TrStr _sfo_t20945 = st->error;
            st->error = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR function '", 14LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is not total: ", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (pf->non_total_reason)); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(_sfo_t20945);
#line 2110 "src/proof_emit.tr"
            List_TrStr_free(fn_defs);
            return st;
        }
#line 2111 "src/proof_emit.tr"
        if ((pf->violations->len > 0LL)) {
#line 2112 "src/proof_emit.tr"
            TrStr _sfo_t20947 = st->error;
            st->error = ({ __auto_type _ord_t20946 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("Perceus violation in '", 22LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("': ", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20946); TrStr _tr_cr = (List_TrStr_get(pf->violations, 0LL)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
            _tr_str_release(_sfo_t20947);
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
            long long _pid = ({ TrStr _at_t20949 = (List_TrStr_get(pf->rc_places->items, ri)); __auto_type _wr = (_mir_place_id(names, _at_t20949)); _tr_str_release(_at_t20949); _wr; });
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
        ({ List_ptr* _sl = inv_sets; long long _si = (long long)(0LL); void* _sn = _mir_clone_ints(init_live); void* _so = (_sl && _si >= 0 && (size_t)_si < _sl->len) ? _sl->data[_si] : (void*)0; List_ptr_set(_sl, _si, _sn); if (_so) _tr_ar_coll(_so, ({ static const _TrDropDesc _tdd_t20955 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20955; })); });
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
        { long long _ar_n_t20960 = (long long)(n); if (bi >= 0LL && bi < _ar_n_t20960 && (unsigned long long)(_ar_n_t20960 - bi) <= 16000000ULL) { if (blk_leans) List_TrStr_reserve(blk_leans, (long long)blk_leans->len + (_ar_n_t20960 - bi)); } }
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
                __auto_type _t20964 = _TR_PTR_DEREF(sp);
                if (_t20964.tag == MirStmt_MDup) {
                    __auto_type p = _t20964.data.MDup.place;
#line 2180 "src/proof_emit.tr"
                    long long pid = _mir_place_id(names, p);
#line 2181 "src/proof_emit.tr"
                    if (_has_int(owned_ids, pid)) {
#line 2182 "src/proof_emit.tr"
                        if ((!_has_int(live, pid))) {
#line 2183 "src/proof_emit.tr"
                            TrStr _sfo_t20966 = st->error;
                            st->error = ({ __auto_type _ord_t20965 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR dup-after-drop of '", 23LL)), (p))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in ", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (pf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20965); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                            _tr_str_release(_sfo_t20966);
#line 2184 "src/proof_emit.tr"
                            List_TrStr_free(fn_defs);
                            _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20967 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20968 = {_TR_DK_LIST_PTR, &_tdd_t20967, 0}; &_tdd_t20968; }));
                            { MirEmitStats* _pr_ret_t20969 = (st); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20963 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20963; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20962 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20962; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20961 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20961; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20959 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20959; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20958 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20958; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20957 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20957; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20956 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20956; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20952 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20952; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20951 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20951; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20950 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20950; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20948 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20948; })); return _pr_ret_t20969; }
                        }
#line 2185 "src/proof_emit.tr"
                        List_i64_append(dup, pid);
                    }
#line 2186 "src/proof_emit.tr"
                    ({ TrStr _at_t20970 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pid)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("MirOp.mDup ", 11LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(ops_lean, _at_t20970); _tr_str_release(_at_t20970); });
                } else if (_t20964.tag == MirStmt_MDrop) {
                    __auto_type p = _t20964.data.MDrop.place;
#line 2188 "src/proof_emit.tr"
                    long long pid = _mir_place_id(names, p);
#line 2189 "src/proof_emit.tr"
                    if (((!_has_int(owned_ids, pid)) || (!_mir_rm_one(live, pid)))) {
#line 2190 "src/proof_emit.tr"
                        TrStr _sfo_t20972 = st->error;
                        st->error = ({ __auto_type _ord_t20971 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR double-drop or unowned drop of '", 36LL)), (p))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in ", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (pf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20971); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                        _tr_str_release(_sfo_t20972);
#line 2191 "src/proof_emit.tr"
                        List_TrStr_free(fn_defs);
                        _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20973 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20974 = {_TR_DK_LIST_PTR, &_tdd_t20973, 0}; &_tdd_t20974; }));
                        { MirEmitStats* _pr_ret_t20975 = (st); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20963 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20963; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20962 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20962; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20961 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20961; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20959 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20959; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20958 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20958; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20957 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20957; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20956 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20956; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20952 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20952; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20951 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20951; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20950 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20950; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20948 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20948; })); return _pr_ret_t20975; }
                    }
#line 2192 "src/proof_emit.tr"
                    ({ TrStr _at_t20976 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pid)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("MirOp.mDrop ", 12LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(ops_lean, _at_t20976); _tr_str_release(_at_t20976); });
                } else if (_t20964.tag == MirStmt_MDeclare) {
                    __auto_type p = _t20964.data.MDeclare.place;
__auto_type val = _t20964.data.MDeclare.value;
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
                        ({ TrStr _at_t20981 = (List_TrStr_get(cons_s, ui)); List_i64_append(cons, _mir_place_id(names, _at_t20981)); _tr_str_release(_at_t20981); });
#line 2202 "src/proof_emit.tr"
                        ui = (ui + 1LL);
                    }
#line 2203 "src/proof_emit.tr"
                    ui = 0LL;
#line 2204 "src/proof_emit.tr"
                    while ((ui < borr_s->len)) {
#line 2205 "src/proof_emit.tr"
                        ({ TrStr _at_t20982 = (List_TrStr_get(borr_s, ui)); List_i64_append(borr, _mir_place_id(names, _at_t20982)); _tr_str_release(_at_t20982); });
#line 2206 "src/proof_emit.tr"
                        ui = (ui + 1LL);
                    }
#line 2207 "src/proof_emit.tr"
                    if (({ __auto_type _ord_t20983 = (_tr_strx_concatv((pf->name), (_tr_str_lit_len(".bb", 3LL)))); TrStr _at_t20984 = (({ TrStr _tr_cl = (_ord_t20983); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = ((!_mir_apply_uses(owned_ids, cons, borr, live, dup, err_out, _at_t20984))); _tr_str_release(_at_t20984); _wr; })) {
#line 2208 "src/proof_emit.tr"
                        TrStr _sfo_t20985 = st->error;
                        st->error = List_TrStr_get(err_out, 0LL);
                        _tr_str_release(_sfo_t20985);
#line 2209 "src/proof_emit.tr"
                        List_TrStr_free(cons_s);
                        List_TrStr_free(borr_s);
                        List_i64_free(cons);
                        List_i64_free(borr);
                        List_TrStr_free(fn_defs);
                        _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20986 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20987 = {_TR_DK_LIST_PTR, &_tdd_t20986, 0}; &_tdd_t20987; }));
                        { MirEmitStats* _pr_ret_t20988 = (st); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20963 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20963; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20962 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20962; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20961 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20961; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20959 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20959; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20958 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20958; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20957 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20957; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20956 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20956; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20952 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20952; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20951 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20951; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20950 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20950; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20948 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20948; })); return _pr_ret_t20988; }
                    }
#line 2210 "src/proof_emit.tr"
                    if ((dup->len != 0LL)) {
#line 2211 "src/proof_emit.tr"
                        TrStr _sfo_t20990 = st->error;
                        st->error = ({ __auto_type _ord_t20989 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR unmatched dup before decl '", 31LL)), (p))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in ", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (pf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20989); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                        _tr_str_release(_sfo_t20990);
#line 2212 "src/proof_emit.tr"
                        List_TrStr_free(cons_s);
                        List_TrStr_free(borr_s);
                        List_i64_free(cons);
                        List_i64_free(borr);
                        List_TrStr_free(fn_defs);
                        _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20991 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20992 = {_TR_DK_LIST_PTR, &_tdd_t20991, 0}; &_tdd_t20992; }));
                        { MirEmitStats* _pr_ret_t20993 = (st); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20963 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20963; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20962 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20962; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20961 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20961; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20959 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20959; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20958 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20958; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20957 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20957; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20956 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20956; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20952 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20952; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20951 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20951; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20950 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20950; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20948 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20948; })); return _pr_ret_t20993; }
                    }
#line 2213 "src/proof_emit.tr"
                    long long dst_id = _mir_place_id(names, p);
#line 2214 "src/proof_emit.tr"
                    if (_has_int(owned_ids, dst_id)) {
#line 2215 "src/proof_emit.tr"
                        if (_has_int(live, dst_id)) {
#line 2216 "src/proof_emit.tr"
                            TrStr _sfo_t20995 = st->error;
                            st->error = ({ __auto_type _ord_t20994 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR overwrite leak on '", 23LL)), (p))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in ", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (pf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t20994); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                            _tr_str_release(_sfo_t20995);
#line 2217 "src/proof_emit.tr"
                            List_TrStr_free(cons_s);
                            List_TrStr_free(borr_s);
                            List_i64_free(cons);
                            List_i64_free(borr);
                            List_TrStr_free(fn_defs);
                            _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t20996 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t20997 = {_TR_DK_LIST_PTR, &_tdd_t20996, 0}; &_tdd_t20997; }));
                            { MirEmitStats* _pr_ret_t20998 = (st); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20963 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20963; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20962 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20962; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20961 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20961; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20959 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20959; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20958 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20958; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20957 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20957; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20956 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20956; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20952 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20952; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20951 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20951; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20950 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20950; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20948 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20948; })); return _pr_ret_t20998; }
                        }
#line 2218 "src/proof_emit.tr"
                        List_i64_append(live, dst_id);
                    }
#line 2219 "src/proof_emit.tr"
                    ({ __auto_type _ord_t20999 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst_id)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("MirOp.mDecl ", 12LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t21000 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t20999); TrStr _tr_cr = (_format_nat_list(cons)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t21001 = (({ TrStr _tr_cl = (_ord_t21000); TrStr _tr_cr = (_format_nat_list(borr)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(ops_lean, _at_t21001); _tr_str_release(_at_t21001); });
                    List_TrStr_free(cons_s);
                    List_TrStr_free(borr_s);
                    List_i64_free(cons);
                    List_i64_free(borr);
                } else if (_t20964.tag == MirStmt_MAssign) {
                    __auto_type p = _t20964.data.MAssign.place;
__auto_type val = _t20964.data.MAssign.value;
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
                        ({ TrStr _at_t21006 = (List_TrStr_get(cons_s, ui)); List_i64_append(cons, _mir_place_id(names, _at_t21006)); _tr_str_release(_at_t21006); });
#line 2229 "src/proof_emit.tr"
                        ui = (ui + 1LL);
                    }
#line 2230 "src/proof_emit.tr"
                    ui = 0LL;
#line 2231 "src/proof_emit.tr"
                    while ((ui < borr_s->len)) {
#line 2232 "src/proof_emit.tr"
                        ({ TrStr _at_t21007 = (List_TrStr_get(borr_s, ui)); List_i64_append(borr, _mir_place_id(names, _at_t21007)); _tr_str_release(_at_t21007); });
#line 2233 "src/proof_emit.tr"
                        ui = (ui + 1LL);
                    }
#line 2234 "src/proof_emit.tr"
                    if (({ __auto_type _ord_t21008 = (_tr_strx_concatv((pf->name), (_tr_str_lit_len(".bb", 3LL)))); TrStr _at_t21009 = (({ TrStr _tr_cl = (_ord_t21008); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = ((!_mir_apply_uses(owned_ids, cons, borr, live, dup, err_out, _at_t21009))); _tr_str_release(_at_t21009); _wr; })) {
#line 2235 "src/proof_emit.tr"
                        TrStr _sfo_t21010 = st->error;
                        st->error = List_TrStr_get(err_out, 0LL);
                        _tr_str_release(_sfo_t21010);
#line 2236 "src/proof_emit.tr"
                        List_TrStr_free(cons_s);
                        List_TrStr_free(borr_s);
                        List_i64_free(cons);
                        List_i64_free(borr);
                        List_TrStr_free(fn_defs);
                        _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t21011 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t21012 = {_TR_DK_LIST_PTR, &_tdd_t21011, 0}; &_tdd_t21012; }));
                        { MirEmitStats* _pr_ret_t21013 = (st); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20963 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20963; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20962 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20962; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20961 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20961; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20959 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20959; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20958 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20958; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20957 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20957; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20956 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20956; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20952 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20952; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20951 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20951; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20950 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20950; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20948 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20948; })); return _pr_ret_t21013; }
                    }
#line 2237 "src/proof_emit.tr"
                    if ((dup->len != 0LL)) {
#line 2238 "src/proof_emit.tr"
                        TrStr _sfo_t21015 = st->error;
                        st->error = ({ __auto_type _ord_t21014 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR unmatched dup before assign '", 33LL)), (p))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in ", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (pf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t21014); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                        _tr_str_release(_sfo_t21015);
#line 2239 "src/proof_emit.tr"
                        List_TrStr_free(cons_s);
                        List_TrStr_free(borr_s);
                        List_i64_free(cons);
                        List_i64_free(borr);
                        List_TrStr_free(fn_defs);
                        _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t21016 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t21017 = {_TR_DK_LIST_PTR, &_tdd_t21016, 0}; &_tdd_t21017; }));
                        { MirEmitStats* _pr_ret_t21018 = (st); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20963 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20963; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20962 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20962; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20961 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20961; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20959 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20959; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20958 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20958; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20957 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20957; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20956 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20956; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20952 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20952; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20951 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20951; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20950 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20950; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20948 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20948; })); return _pr_ret_t21018; }
                    }
#line 2240 "src/proof_emit.tr"
                    long long dst_id = _mir_place_id(names, p);
#line 2241 "src/proof_emit.tr"
                    if (_has_int(owned_ids, dst_id)) {
#line 2242 "src/proof_emit.tr"
                        if (_has_int(live, dst_id)) {
#line 2243 "src/proof_emit.tr"
                            TrStr _sfo_t21020 = st->error;
                            st->error = ({ __auto_type _ord_t21019 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR overwrite leak on '", 23LL)), (p))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in ", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (pf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t21019); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                            _tr_str_release(_sfo_t21020);
#line 2244 "src/proof_emit.tr"
                            List_TrStr_free(cons_s);
                            List_TrStr_free(borr_s);
                            List_i64_free(cons);
                            List_i64_free(borr);
                            List_TrStr_free(fn_defs);
                            _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t21021 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t21022 = {_TR_DK_LIST_PTR, &_tdd_t21021, 0}; &_tdd_t21022; }));
                            { MirEmitStats* _pr_ret_t21023 = (st); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20963 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20963; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20962 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20962; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20961 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20961; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20959 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20959; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20958 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20958; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20957 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20957; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20956 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20956; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20952 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20952; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20951 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20951; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20950 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20950; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20948 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20948; })); return _pr_ret_t21023; }
                        }
#line 2245 "src/proof_emit.tr"
                        List_i64_append(live, dst_id);
                    }
#line 2246 "src/proof_emit.tr"
                    ({ __auto_type _ord_t21024 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst_id)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("MirOp.mAssign ", 14LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t21025 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t21024); TrStr _tr_cr = (_format_nat_list(cons)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t21026 = (({ TrStr _tr_cl = (_ord_t21025); TrStr _tr_cr = (_format_nat_list(borr)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(ops_lean, _at_t21026); _tr_str_release(_at_t21026); });
                    List_TrStr_free(cons_s);
                    List_TrStr_free(borr_s);
                    List_i64_free(cons);
                    List_i64_free(borr);
                } else if (_t20964.tag == MirStmt_MEval) {
                    __auto_type val = _t20964.data.MEval.value;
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
                        ({ TrStr _at_t21031 = (List_TrStr_get(cons_s, ui)); List_i64_append(cons, _mir_place_id(names, _at_t21031)); _tr_str_release(_at_t21031); });
#line 2256 "src/proof_emit.tr"
                        ui = (ui + 1LL);
                    }
#line 2257 "src/proof_emit.tr"
                    ui = 0LL;
#line 2258 "src/proof_emit.tr"
                    while ((ui < borr_s->len)) {
#line 2259 "src/proof_emit.tr"
                        ({ TrStr _at_t21032 = (List_TrStr_get(borr_s, ui)); List_i64_append(borr, _mir_place_id(names, _at_t21032)); _tr_str_release(_at_t21032); });
#line 2260 "src/proof_emit.tr"
                        ui = (ui + 1LL);
                    }
#line 2261 "src/proof_emit.tr"
                    if (({ __auto_type _ord_t21033 = (_tr_strx_concatv((pf->name), (_tr_str_lit_len(".bb", 3LL)))); TrStr _at_t21034 = (({ TrStr _tr_cl = (_ord_t21033); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = ((!_mir_apply_uses(owned_ids, cons, borr, live, dup, err_out, _at_t21034))); _tr_str_release(_at_t21034); _wr; })) {
#line 2262 "src/proof_emit.tr"
                        TrStr _sfo_t21035 = st->error;
                        st->error = List_TrStr_get(err_out, 0LL);
                        _tr_str_release(_sfo_t21035);
#line 2263 "src/proof_emit.tr"
                        List_TrStr_free(cons_s);
                        List_TrStr_free(borr_s);
                        List_i64_free(cons);
                        List_i64_free(borr);
                        List_TrStr_free(fn_defs);
                        _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t21036 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t21037 = {_TR_DK_LIST_PTR, &_tdd_t21036, 0}; &_tdd_t21037; }));
                        { MirEmitStats* _pr_ret_t21038 = (st); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20963 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20963; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20962 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20962; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20961 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20961; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20959 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20959; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20958 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20958; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20957 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20957; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20956 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20956; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20952 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20952; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20951 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20951; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20950 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20950; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20948 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20948; })); return _pr_ret_t21038; }
                    }
#line 2264 "src/proof_emit.tr"
                    if ((dup->len != 0LL)) {
#line 2265 "src/proof_emit.tr"
                        TrStr _sfo_t21040 = st->error;
                        st->error = ({ __auto_type _ord_t21039 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR unmatched dup at eval in ", 29LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t21039); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                        _tr_str_release(_sfo_t21040);
#line 2266 "src/proof_emit.tr"
                        List_TrStr_free(cons_s);
                        List_TrStr_free(borr_s);
                        List_i64_free(cons);
                        List_i64_free(borr);
                        List_TrStr_free(fn_defs);
                        _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t21041 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t21042 = {_TR_DK_LIST_PTR, &_tdd_t21041, 0}; &_tdd_t21042; }));
                        { MirEmitStats* _pr_ret_t21043 = (st); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20963 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20963; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20962 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20962; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20961 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20961; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20959 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20959; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20958 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20958; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20957 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20957; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20956 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20956; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20952 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20952; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20951 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20951; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20950 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20950; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20948 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20948; })); return _pr_ret_t21043; }
                    }
#line 2267 "src/proof_emit.tr"
                    ({ __auto_type _ord_t21044 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_format_nat_list(cons)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("MirOp.mEval ", 12LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t21045 = (({ TrStr _tr_cl = (_ord_t21044); TrStr _tr_cr = (_format_nat_list(borr)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(ops_lean, _at_t21045); _tr_str_release(_at_t21045); });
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
            __auto_type _t21047 = _TR_PTR_DEREF(blk->term);
            if (_t21047.tag == MirTerm_TGoto) {
                __auto_type tgt = _t21047.data.TGoto.target;
#line 2275 "src/proof_emit.tr"
                if ((dup->len != 0LL)) {
#line 2276 "src/proof_emit.tr"
                    TrStr _sfo_t21049 = st->error;
                    st->error = ({ __auto_type _ord_t21048 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR unmatched dup at goto in ", 29LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t21048); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                    _tr_str_release(_sfo_t21049);
#line 2277 "src/proof_emit.tr"
                    List_TrStr_free(fn_defs);
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t21050 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t21051 = {_TR_DK_LIST_PTR, &_tdd_t21050, 0}; &_tdd_t21051; }));
                    { MirEmitStats* _pr_ret_t21052 = (st); _tr_drop_val((void*)(succs), ({ static const _TrDropDesc _tdd_t21046 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t21046; })); _tr_str_release(term_lean); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20963 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20963; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20962 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20962; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20961 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20961; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20959 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20959; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20958 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20958; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20957 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20957; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20956 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20956; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20952 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20952; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20951 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20951; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20950 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20950; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20948 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20948; })); return _pr_ret_t21052; }
                }
#line 2278 "src/proof_emit.tr"
                TrStr _strtmp_t21053 = ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(tgt)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("MirTerm.tGoto ", 14LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
                _tr_str_release(term_lean);
                term_lean = _strtmp_t21053;
#line 2279 "src/proof_emit.tr"
                List_i64_append(succs, tgt);
            } else if (_t21047.tag == MirTerm_TBranch) {
                __auto_type cond = _t21047.data.TBranch.cond;
__auto_type tb = _t21047.data.TBranch.t;
__auto_type eb = _t21047.data.TBranch.e;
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
                    ({ TrStr _at_t21058 = (List_TrStr_get(cons_s, ui)); List_i64_append(cons, _mir_place_id(names, _at_t21058)); _tr_str_release(_at_t21058); });
#line 2289 "src/proof_emit.tr"
                    ui = (ui + 1LL);
                }
#line 2290 "src/proof_emit.tr"
                ui = 0LL;
#line 2291 "src/proof_emit.tr"
                while ((ui < borr_s->len)) {
#line 2292 "src/proof_emit.tr"
                    ({ TrStr _at_t21059 = (List_TrStr_get(borr_s, ui)); List_i64_append(borr, _mir_place_id(names, _at_t21059)); _tr_str_release(_at_t21059); });
#line 2293 "src/proof_emit.tr"
                    ui = (ui + 1LL);
                }
#line 2294 "src/proof_emit.tr"
                if (({ __auto_type _ord_t21060 = (_tr_strx_concatv((pf->name), (_tr_str_lit_len(".bb", 3LL)))); TrStr _at_t21061 = (({ TrStr _tr_cl = (_ord_t21060); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = ((!_mir_apply_uses(owned_ids, cons, borr, live, dup, err_out, _at_t21061))); _tr_str_release(_at_t21061); _wr; })) {
#line 2295 "src/proof_emit.tr"
                    TrStr _sfo_t21062 = st->error;
                    st->error = List_TrStr_get(err_out, 0LL);
                    _tr_str_release(_sfo_t21062);
#line 2296 "src/proof_emit.tr"
                    List_TrStr_free(cons_s);
                    List_TrStr_free(borr_s);
                    List_i64_free(cons);
                    List_i64_free(borr);
                    List_TrStr_free(fn_defs);
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t21063 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t21064 = {_TR_DK_LIST_PTR, &_tdd_t21063, 0}; &_tdd_t21064; }));
                    { MirEmitStats* _pr_ret_t21065 = (st); _tr_drop_val((void*)(succs), ({ static const _TrDropDesc _tdd_t21046 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t21046; })); _tr_str_release(term_lean); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20963 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20963; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20962 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20962; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20961 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20961; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20959 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20959; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20958 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20958; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20957 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20957; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20956 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20956; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20952 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20952; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20951 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20951; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20950 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20950; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20948 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20948; })); return _pr_ret_t21065; }
                }
#line 2297 "src/proof_emit.tr"
                if ((dup->len != 0LL)) {
#line 2298 "src/proof_emit.tr"
                    TrStr _sfo_t21067 = st->error;
                    st->error = ({ __auto_type _ord_t21066 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR unmatched dup at branch in ", 31LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t21066); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                    _tr_str_release(_sfo_t21067);
#line 2299 "src/proof_emit.tr"
                    List_TrStr_free(cons_s);
                    List_TrStr_free(borr_s);
                    List_i64_free(cons);
                    List_i64_free(borr);
                    List_TrStr_free(fn_defs);
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t21068 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t21069 = {_TR_DK_LIST_PTR, &_tdd_t21068, 0}; &_tdd_t21069; }));
                    { MirEmitStats* _pr_ret_t21070 = (st); _tr_drop_val((void*)(succs), ({ static const _TrDropDesc _tdd_t21046 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t21046; })); _tr_str_release(term_lean); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20963 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20963; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20962 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20962; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20961 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20961; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20959 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20959; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20958 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20958; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20957 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20957; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20956 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20956; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20952 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20952; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20951 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20951; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20950 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20950; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20948 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20948; })); return _pr_ret_t21070; }
                }
#line 2300 "src/proof_emit.tr"
                TrStr _strtmp_t21074 = ({ __auto_type _ord_t21071 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_format_nat_list(cons)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("MirTerm.tBranch ", 16LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t21072 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t21071); TrStr _tr_cr = (_format_nat_list(borr)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t21073 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t21072); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(tb)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t21073); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(eb)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                _tr_str_release(term_lean);
                term_lean = _strtmp_t21074;
#line 2301 "src/proof_emit.tr"
                List_i64_append(succs, tb);
#line 2302 "src/proof_emit.tr"
                List_i64_append(succs, eb);
                List_TrStr_free(cons_s);
                List_TrStr_free(borr_s);
                List_i64_free(cons);
                List_i64_free(borr);
            } else if (_t21047.tag == MirTerm_TUnwindBranch) {
                __auto_type expr = _t21047.data.TUnwindBranch.expr;
__auto_type ok_b = _t21047.data.TUnwindBranch.ok_bb;
__auto_type err_b = _t21047.data.TUnwindBranch.err_bb;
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
                    ({ TrStr _at_t21079 = (List_TrStr_get(cons_s, ui)); List_i64_append(cons, _mir_place_id(names, _at_t21079)); _tr_str_release(_at_t21079); });
#line 2312 "src/proof_emit.tr"
                    ui = (ui + 1LL);
                }
#line 2313 "src/proof_emit.tr"
                ui = 0LL;
#line 2314 "src/proof_emit.tr"
                while ((ui < borr_s->len)) {
#line 2315 "src/proof_emit.tr"
                    ({ TrStr _at_t21080 = (List_TrStr_get(borr_s, ui)); List_i64_append(borr, _mir_place_id(names, _at_t21080)); _tr_str_release(_at_t21080); });
#line 2316 "src/proof_emit.tr"
                    ui = (ui + 1LL);
                }
#line 2317 "src/proof_emit.tr"
                if (({ __auto_type _ord_t21081 = (_tr_strx_concatv((pf->name), (_tr_str_lit_len(".bb", 3LL)))); TrStr _at_t21082 = (({ TrStr _tr_cl = (_ord_t21081); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = ((!_mir_apply_uses(owned_ids, cons, borr, live, dup, err_out, _at_t21082))); _tr_str_release(_at_t21082); _wr; })) {
#line 2318 "src/proof_emit.tr"
                    TrStr _sfo_t21083 = st->error;
                    st->error = List_TrStr_get(err_out, 0LL);
                    _tr_str_release(_sfo_t21083);
#line 2319 "src/proof_emit.tr"
                    List_TrStr_free(cons_s);
                    List_TrStr_free(borr_s);
                    List_i64_free(cons);
                    List_i64_free(borr);
                    List_TrStr_free(fn_defs);
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t21084 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t21085 = {_TR_DK_LIST_PTR, &_tdd_t21084, 0}; &_tdd_t21085; }));
                    { MirEmitStats* _pr_ret_t21086 = (st); _tr_drop_val((void*)(succs), ({ static const _TrDropDesc _tdd_t21046 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t21046; })); _tr_str_release(term_lean); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20963 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20963; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20962 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20962; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20961 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20961; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20959 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20959; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20958 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20958; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20957 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20957; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20956 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20956; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20952 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20952; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20951 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20951; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20950 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20950; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20948 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20948; })); return _pr_ret_t21086; }
                }
#line 2320 "src/proof_emit.tr"
                if ((dup->len != 0LL)) {
#line 2321 "src/proof_emit.tr"
                    TrStr _sfo_t21088 = st->error;
                    st->error = ({ __auto_type _ord_t21087 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR unmatched dup at unwind in ", 31LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t21087); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                    _tr_str_release(_sfo_t21088);
#line 2322 "src/proof_emit.tr"
                    List_TrStr_free(cons_s);
                    List_TrStr_free(borr_s);
                    List_i64_free(cons);
                    List_i64_free(borr);
                    List_TrStr_free(fn_defs);
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t21089 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t21090 = {_TR_DK_LIST_PTR, &_tdd_t21089, 0}; &_tdd_t21090; }));
                    { MirEmitStats* _pr_ret_t21091 = (st); _tr_drop_val((void*)(succs), ({ static const _TrDropDesc _tdd_t21046 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t21046; })); _tr_str_release(term_lean); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20963 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20963; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20962 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20962; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20961 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20961; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20959 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20959; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20958 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20958; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20957 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20957; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20956 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20956; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20952 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20952; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20951 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20951; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20950 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20950; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20948 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20948; })); return _pr_ret_t21091; }
                }
#line 2323 "src/proof_emit.tr"
                TrStr _strtmp_t21095 = ({ __auto_type _ord_t21092 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_format_nat_list(cons)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("MirTerm.tUnwind ", 16LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t21093 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t21092); TrStr _tr_cr = (_format_nat_list(borr)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t21094 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t21093); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ok_b)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t21094); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(err_b)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                _tr_str_release(term_lean);
                term_lean = _strtmp_t21095;
#line 2324 "src/proof_emit.tr"
                List_i64_append(succs, ok_b);
#line 2325 "src/proof_emit.tr"
                List_i64_append(succs, err_b);
                List_TrStr_free(cons_s);
                List_TrStr_free(borr_s);
                List_i64_free(cons);
                List_i64_free(borr);
            } else if (_t21047.tag == MirTerm_TReturn) {
                __auto_type rv = _t21047.data.TReturn.value;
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
                    ({ TrStr _at_t21100 = (List_TrStr_get(cons_s, ui)); List_i64_append(cons, _mir_place_id(names, _at_t21100)); _tr_str_release(_at_t21100); });
#line 2335 "src/proof_emit.tr"
                    ui = (ui + 1LL);
                }
#line 2336 "src/proof_emit.tr"
                ui = 0LL;
#line 2337 "src/proof_emit.tr"
                while ((ui < borr_s->len)) {
#line 2338 "src/proof_emit.tr"
                    ({ TrStr _at_t21101 = (List_TrStr_get(borr_s, ui)); List_i64_append(borr, _mir_place_id(names, _at_t21101)); _tr_str_release(_at_t21101); });
#line 2339 "src/proof_emit.tr"
                    ui = (ui + 1LL);
                }
#line 2340 "src/proof_emit.tr"
                if (({ __auto_type _ord_t21102 = (_tr_strx_concatv((pf->name), (_tr_str_lit_len(".bb", 3LL)))); TrStr _at_t21103 = (({ TrStr _tr_cl = (_ord_t21102); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = ((!_mir_apply_uses(owned_ids, cons, borr, live, dup, err_out, _at_t21103))); _tr_str_release(_at_t21103); _wr; })) {
#line 2341 "src/proof_emit.tr"
                    TrStr _sfo_t21104 = st->error;
                    st->error = List_TrStr_get(err_out, 0LL);
                    _tr_str_release(_sfo_t21104);
#line 2342 "src/proof_emit.tr"
                    List_TrStr_free(cons_s);
                    List_TrStr_free(borr_s);
                    List_i64_free(cons);
                    List_i64_free(borr);
                    List_TrStr_free(fn_defs);
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t21105 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t21106 = {_TR_DK_LIST_PTR, &_tdd_t21105, 0}; &_tdd_t21106; }));
                    { MirEmitStats* _pr_ret_t21107 = (st); _tr_drop_val((void*)(succs), ({ static const _TrDropDesc _tdd_t21046 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t21046; })); _tr_str_release(term_lean); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20963 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20963; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20962 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20962; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20961 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20961; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20959 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20959; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20958 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20958; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20957 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20957; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20956 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20956; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20952 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20952; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20951 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20951; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20950 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20950; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20948 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20948; })); return _pr_ret_t21107; }
                }
#line 2343 "src/proof_emit.tr"
                if (((dup->len != 0LL) || (live->len != 0LL))) {
#line 2344 "src/proof_emit.tr"
                    TrStr _sfo_t21109 = st->error;
                    st->error = ({ __auto_type _ord_t21108 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR leak or unmatched dup at return in ", 39LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t21108); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                    _tr_str_release(_sfo_t21109);
#line 2345 "src/proof_emit.tr"
                    List_TrStr_free(cons_s);
                    List_TrStr_free(borr_s);
                    List_i64_free(cons);
                    List_i64_free(borr);
                    List_TrStr_free(fn_defs);
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t21110 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t21111 = {_TR_DK_LIST_PTR, &_tdd_t21110, 0}; &_tdd_t21111; }));
                    { MirEmitStats* _pr_ret_t21112 = (st); _tr_drop_val((void*)(succs), ({ static const _TrDropDesc _tdd_t21046 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t21046; })); _tr_str_release(term_lean); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20963 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20963; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20962 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20962; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20961 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20961; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20959 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20959; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20958 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20958; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20957 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20957; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20956 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20956; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20952 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20952; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20951 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20951; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20950 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20950; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20948 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20948; })); return _pr_ret_t21112; }
                }
#line 2346 "src/proof_emit.tr"
                TrStr _strtmp_t21114 = ({ __auto_type _ord_t21113 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_format_nat_list(cons)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("MirTerm.tReturn ", 16LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t21113); TrStr _tr_cr = (_format_nat_list(borr)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                _tr_str_release(term_lean);
                term_lean = _strtmp_t21114;
                List_TrStr_free(cons_s);
                List_TrStr_free(borr_s);
                List_i64_free(cons);
                List_i64_free(borr);
            } else if (_t21047.tag == MirTerm_TRaise) {
                __auto_type rv = _t21047.data.TRaise.value;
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
                    ({ TrStr _at_t21119 = (List_TrStr_get(cons_s, ui)); List_i64_append(cons, _mir_place_id(names, _at_t21119)); _tr_str_release(_at_t21119); });
#line 2356 "src/proof_emit.tr"
                    ui = (ui + 1LL);
                }
#line 2357 "src/proof_emit.tr"
                ui = 0LL;
#line 2358 "src/proof_emit.tr"
                while ((ui < borr_s->len)) {
#line 2359 "src/proof_emit.tr"
                    ({ TrStr _at_t21120 = (List_TrStr_get(borr_s, ui)); List_i64_append(borr, _mir_place_id(names, _at_t21120)); _tr_str_release(_at_t21120); });
#line 2360 "src/proof_emit.tr"
                    ui = (ui + 1LL);
                }
#line 2361 "src/proof_emit.tr"
                if (({ __auto_type _ord_t21121 = (_tr_strx_concatv((pf->name), (_tr_str_lit_len(".bb", 3LL)))); TrStr _at_t21122 = (({ TrStr _tr_cl = (_ord_t21121); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = ((!_mir_apply_uses(owned_ids, cons, borr, live, dup, err_out, _at_t21122))); _tr_str_release(_at_t21122); _wr; })) {
#line 2362 "src/proof_emit.tr"
                    TrStr _sfo_t21123 = st->error;
                    st->error = List_TrStr_get(err_out, 0LL);
                    _tr_str_release(_sfo_t21123);
#line 2363 "src/proof_emit.tr"
                    List_TrStr_free(cons_s);
                    List_TrStr_free(borr_s);
                    List_i64_free(cons);
                    List_i64_free(borr);
                    List_TrStr_free(fn_defs);
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t21124 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t21125 = {_TR_DK_LIST_PTR, &_tdd_t21124, 0}; &_tdd_t21125; }));
                    { MirEmitStats* _pr_ret_t21126 = (st); _tr_drop_val((void*)(succs), ({ static const _TrDropDesc _tdd_t21046 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t21046; })); _tr_str_release(term_lean); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20963 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20963; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20962 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20962; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20961 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20961; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20959 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20959; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20958 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20958; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20957 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20957; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20956 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20956; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20952 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20952; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20951 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20951; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20950 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20950; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20948 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20948; })); return _pr_ret_t21126; }
                }
#line 2364 "src/proof_emit.tr"
                if (((dup->len != 0LL) || (live->len != 0LL))) {
#line 2365 "src/proof_emit.tr"
                    TrStr _sfo_t21128 = st->error;
                    st->error = ({ __auto_type _ord_t21127 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR leak or unmatched dup at raise in ", 38LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t21127); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                    _tr_str_release(_sfo_t21128);
#line 2366 "src/proof_emit.tr"
                    List_TrStr_free(cons_s);
                    List_TrStr_free(borr_s);
                    List_i64_free(cons);
                    List_i64_free(borr);
                    List_TrStr_free(fn_defs);
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t21129 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t21130 = {_TR_DK_LIST_PTR, &_tdd_t21129, 0}; &_tdd_t21130; }));
                    { MirEmitStats* _pr_ret_t21131 = (st); _tr_drop_val((void*)(succs), ({ static const _TrDropDesc _tdd_t21046 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t21046; })); _tr_str_release(term_lean); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20963 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20963; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20962 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20962; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20961 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20961; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20959 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20959; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20958 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20958; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20957 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20957; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20956 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20956; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20952 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20952; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20951 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20951; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20950 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20950; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20948 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20948; })); return _pr_ret_t21131; }
                }
#line 2367 "src/proof_emit.tr"
                TrStr _strtmp_t21133 = ({ __auto_type _ord_t21132 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_format_nat_list(cons)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("MirTerm.tRaise ", 15LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t21132); TrStr _tr_cr = (_format_nat_list(borr)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                _tr_str_release(term_lean);
                term_lean = _strtmp_t21133;
                List_TrStr_free(cons_s);
                List_TrStr_free(borr_s);
                List_i64_free(cons);
                List_i64_free(borr);
            } else if (_t21047.tag == MirTerm_TReturnVoid) {
#line 2369 "src/proof_emit.tr"
                if (((dup->len != 0LL) || (live->len != 0LL))) {
#line 2370 "src/proof_emit.tr"
                    TrStr _sfo_t21135 = st->error;
                    st->error = ({ __auto_type _ord_t21134 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR leak or unmatched dup at return void in ", 44LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t21134); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                    _tr_str_release(_sfo_t21135);
#line 2371 "src/proof_emit.tr"
                    List_TrStr_free(fn_defs);
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t21136 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t21137 = {_TR_DK_LIST_PTR, &_tdd_t21136, 0}; &_tdd_t21137; }));
                    { MirEmitStats* _pr_ret_t21138 = (st); _tr_drop_val((void*)(succs), ({ static const _TrDropDesc _tdd_t21046 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t21046; })); _tr_str_release(term_lean); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20963 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20963; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20962 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20962; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20961 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20961; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20959 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20959; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20958 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20958; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20957 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20957; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20956 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20956; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20952 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20952; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20951 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20951; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20950 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20950; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20948 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20948; })); return _pr_ret_t21138; }
                }
#line 2372 "src/proof_emit.tr"
                TrStr _strtmp_t21139 = _tr_str_lit_len("MirTerm.tReturnVoid", 19LL);
                _tr_str_release(term_lean);
                term_lean = _strtmp_t21139;
            } else if (1) {
                __auto_type _ = _t21047;
#line 2374 "src/proof_emit.tr"
                TrStr _sfo_t21141 = st->error;
                st->error = ({ __auto_type _ord_t21140 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR unset terminator in ", 24LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t21140); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                _tr_str_release(_sfo_t21141);
#line 2375 "src/proof_emit.tr"
                List_TrStr_free(fn_defs);
                _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t21142 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t21143 = {_TR_DK_LIST_PTR, &_tdd_t21142, 0}; &_tdd_t21143; }));
                { MirEmitStats* _pr_ret_t21144 = (st); _tr_drop_val((void*)(succs), ({ static const _TrDropDesc _tdd_t21046 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t21046; })); _tr_str_release(term_lean); _tr_drop_val((void*)(ops_lean), ({ static const _TrDropDesc _tdd_t20963 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20963; })); _tr_drop_val((void*)(dup), ({ static const _TrDropDesc _tdd_t20962 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20962; })); _tr_drop_val((void*)(live), ({ static const _TrDropDesc _tdd_t20961 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20961; })); _tr_drop_val((void*)(blk_done), ({ static const _TrDropDesc _tdd_t20959 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20959; })); _tr_drop_val((void*)(blk_leans), ({ static const _TrDropDesc _tdd_t20958 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20958; })); _tr_drop_val((void*)(err_out), ({ static const _TrDropDesc _tdd_t20957 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20957; })); _tr_drop_val((void*)(work), ({ static const _TrDropDesc _tdd_t20956 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20956; })); _tr_drop_val((void*)(inv_seen), ({ static const _TrDropDesc _tdd_t20952 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20952; })); _tr_drop_val((void*)(init_live), ({ static const _TrDropDesc _tdd_t20951 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20951; })); _tr_drop_val((void*)(owned_ids), ({ static const _TrDropDesc _tdd_t20950 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t20950; })); _tr_drop_val((void*)(names), ({ static const _TrDropDesc _tdd_t20948 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t20948; })); return _pr_ret_t21144; }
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
                    TrStr _sfo_t21147 = st->error;
                    st->error = ({ __auto_type _ord_t21145 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(sc)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("MIR dangling edge target bb", 27LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" in ", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t21146 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t21145); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (pf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t21146); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                    _tr_str_release(_sfo_t21147);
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
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t21148 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t21149 = {_TR_DK_LIST_PTR, &_tdd_t21148, 0}; &_tdd_t21149; }));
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
                        long long ep = ({ TrStr _at_t21151 = (List_TrStr_get(ed->places, edi)); __auto_type _wr = (_mir_place_id(names, _at_t21151)); _tr_str_release(_at_t21151); _wr; });
#line 2390 "src/proof_emit.tr"
                        if (((!_has_int(owned_ids, ep)) || (!_mir_rm_one(elive, ep)))) {
#line 2391 "src/proof_emit.tr"
                            TrStr _sfo_t21154 = st->error;
                            st->error = ({ __auto_type _ord_t21152 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR edge double-drop in ", 24LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t21153 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t21152); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("->bb", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t21153); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(sc)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                            _tr_str_release(_sfo_t21154);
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
                            _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t21155 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t21156 = {_TR_DK_LIST_PTR, &_tdd_t21155, 0}; &_tdd_t21156; }));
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
                    ({ List_ptr* _sl = inv_sets; long long _si = (long long)(sc); void* _sn = _tr_coll_retain((void*)(elive)); void* _so = (_sl && _si >= 0 && (size_t)_si < _sl->len) ? _sl->data[_si] : (void*)0; List_ptr_set(_sl, _si, _sn); if (_so) _tr_ar_coll(_so, ({ static const _TrDropDesc _tdd_t21157 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t21157; })); });
#line 2397 "src/proof_emit.tr"
                    List_i64_append(work, sc);
                } else if ((!_mir_bag_eq(List_ptr_get(inv_sets, sc), elive))) {
#line 2399 "src/proof_emit.tr"
                    TrStr _sfo_t21160 = st->error;
                    st->error = ({ __auto_type _ord_t21158 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("MIR unbalanced join at ", 23LL)), (pf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".bb", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t21159 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t21158); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("->bb", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t21159); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(sc)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                    _tr_str_release(_sfo_t21160);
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
                    _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t21161 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t21162 = {_TR_DK_LIST_PTR, &_tdd_t21161, 0}; &_tdd_t21162; }));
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
            ({ TrStr _sbt_t21163 = (_tr_str_wrap(_tr_int_to_str((long long)(cur)))); StringBuilder_append(bsb, _sbt_t21163); _tr_str_release(_sbt_t21163); });
#line 2406 "src/proof_emit.tr"
            StringBuilder_append(bsb, _tr_str_lit_len(", ", 2LL));
#line 2407 "src/proof_emit.tr"
            ({ TrStr _sbt_t21164 = (_format_lean_stmt_list(ops_lean, _tr_str_lit_len("      ", 6LL))); StringBuilder_append(bsb, _sbt_t21164); _tr_str_release(_sbt_t21164); });
#line 2408 "src/proof_emit.tr"
            StringBuilder_append(bsb, _tr_str_lit_len(", ", 2LL));
#line 2409 "src/proof_emit.tr"
            StringBuilder_append(bsb, term_lean);
#line 2410 "src/proof_emit.tr"
            StringBuilder_append(bsb, _tr_str_lit_len("⟩", 3LL));
#line 2411 "src/proof_emit.tr"
            ({ StringObj* _uf_t21165 = (StringBuilder_to_string(bsb)); TrStr _at_t21166 = (StringObj_as_str(_uf_t21165)); List_TrStr_set(blk_leans, cur, _at_t21166); _tr_str_release(_at_t21166); { if (_uf_t21165) { if (_uf_t21165->data) _tr_free(_uf_t21165->data); _tr_free(_uf_t21165); } } });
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
                    ({ TrStr _at_t21168 = (List_TrStr_get(ed->places, pi2)); List_i64_append(pids, _mir_place_id(names, _at_t21168)); _tr_str_release(_at_t21168); });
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
                ({ __auto_type _ord_t21169 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ed->from_bb)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("⟨", 3LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(", ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t21170 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t21169); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ed->to_bb)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(", ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (is_err_s)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(", ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t21171 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t21170); TrStr _tr_cr = (_format_nat_list(pids)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("⟩", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(eds_lean, _at_t21171); _tr_str_release(_at_t21171); });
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
                ({ TrStr _at_t21172 = (List_TrStr_get(blk_leans, bi)); List_TrStr_append(blks_out, _at_t21172); _tr_str_release(_at_t21172); });
#line 2435 "src/proof_emit.tr"
                ({ __auto_type _ord_t21173 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("(", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(", ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t21174 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t21173); TrStr _tr_cr = (_format_nat_list(List_ptr_get(inv_sets, bi))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(invs_out, _at_t21174); _tr_str_release(_at_t21174); });
            }
#line 2436 "src/proof_emit.tr"
            bi = (bi + 1LL);
        }
#line 2438 "src/proof_emit.tr"
        StringBuilder* fsb = StringBuilder_init(256LL);
#line 2439 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len("-- live OC-MIR: ", 16LL));
#line 2440 "src/proof_emit.tr"
        ({ TrStr _apt_t21175 = _tr_str_retain(pf->name); TrStr _sbt_t21176 = (_sanitize_comment(_apt_t21175)); StringBuilder_append(fsb, _sbt_t21176); _tr_str_release(_apt_t21175); _tr_str_release(_sbt_t21176); });
#line 2441 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(" (dups=", 7LL));
#line 2442 "src/proof_emit.tr"
        ({ TrStr _sbt_t21177 = (_tr_str_wrap(_tr_int_to_str((long long)(pf->n_dups)))); StringBuilder_append(fsb, _sbt_t21177); _tr_str_release(_sbt_t21177); });
#line 2443 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(", drops=", 8LL));
#line 2444 "src/proof_emit.tr"
        ({ TrStr _sbt_t21178 = (_tr_str_wrap(_tr_int_to_str((long long)(pf->n_drops)))); StringBuilder_append(fsb, _sbt_t21178); _tr_str_release(_sbt_t21178); });
#line 2445 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(", edge_drops=", 13LL));
#line 2446 "src/proof_emit.tr"
        ({ TrStr _sbt_t21179 = (_tr_str_wrap(_tr_int_to_str((long long)(pf->n_edge_drops)))); StringBuilder_append(fsb, _sbt_t21179); _tr_str_release(_sbt_t21179); });
#line 2447 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(", err_drops=", 12LL));
#line 2448 "src/proof_emit.tr"
        ({ TrStr _sbt_t21180 = (_tr_str_wrap(_tr_int_to_str((long long)(pf->n_err_edge_drops)))); StringBuilder_append(fsb, _sbt_t21180); _tr_str_release(_sbt_t21180); });
#line 2449 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(", moves=", 8LL));
#line 2450 "src/proof_emit.tr"
        ({ TrStr _sbt_t21181 = (_tr_str_wrap(_tr_int_to_str((long long)(pf->n_last_use_moves)))); StringBuilder_append(fsb, _sbt_t21181); _tr_str_release(_sbt_t21181); });
#line 2451 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(")\ndef mirFn_", 12LL));
#line 2452 "src/proof_emit.tr"
        ({ TrStr _sbt_t21182 = (_tr_str_wrap(_tr_int_to_str((long long)(fn_defs->len)))); StringBuilder_append(fsb, _sbt_t21182); _tr_str_release(_sbt_t21182); });
#line 2453 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(" : MirFn :=\n  ⟨", 17LL));
#line 2454 "src/proof_emit.tr"
        ({ TrStr _sbt_t21183 = (_tr_str_wrap(_tr_int_to_str((long long)(fn_defs->len)))); StringBuilder_append(fsb, _sbt_t21183); _tr_str_release(_sbt_t21183); });
#line 2455 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(", ", 2LL));
#line 2456 "src/proof_emit.tr"
        ({ TrStr _sbt_t21184 = (_format_nat_list(owned_ids)); StringBuilder_append(fsb, _sbt_t21184); _tr_str_release(_sbt_t21184); });
#line 2457 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(", ", 2LL));
#line 2458 "src/proof_emit.tr"
        ({ TrStr _sbt_t21185 = (_format_nat_list(init_live)); StringBuilder_append(fsb, _sbt_t21185); _tr_str_release(_sbt_t21185); });
#line 2459 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(",\n   ", 5LL));
#line 2460 "src/proof_emit.tr"
        ({ TrStr _sbt_t21186 = (_format_lean_stmt_list(blks_out, _tr_str_lit_len("    ", 4LL))); StringBuilder_append(fsb, _sbt_t21186); _tr_str_release(_sbt_t21186); });
#line 2461 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(",\n   ", 5LL));
#line 2462 "src/proof_emit.tr"
        ({ TrStr _sbt_t21187 = (_format_lean_stmt_list(eds_lean, _tr_str_lit_len("    ", 4LL))); StringBuilder_append(fsb, _sbt_t21187); _tr_str_release(_sbt_t21187); });
#line 2463 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(",\n   ", 5LL));
#line 2464 "src/proof_emit.tr"
        ({ TrStr _sbt_t21188 = (_format_lean_stmt_list(invs_out, _tr_str_lit_len("    ", 4LL))); StringBuilder_append(fsb, _sbt_t21188); _tr_str_release(_sbt_t21188); });
#line 2465 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len("⟩", 3LL));
#line 2466 "src/proof_emit.tr"
        ({ StringObj* _uf_t21189 = (StringBuilder_to_string(fsb)); TrStr _at_t21190 = (StringObj_as_str(_uf_t21189)); List_TrStr_append(fn_defs, _at_t21190); _tr_str_release(_at_t21190); { if (_uf_t21189) { if (_uf_t21189->data) _tr_free(_uf_t21189->data); _tr_free(_uf_t21189); } } });
#line 2467 "src/proof_emit.tr"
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
        _tr_drop_val((void*)(inv_sets), ({ static const _TrDropDesc _tdd_t21191 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t21192 = {_TR_DK_LIST_PTR, &_tdd_t21191, 0}; &_tdd_t21192; }));
        StringBuilder__tr_fn_free(fsb);
    }
#line 2469 "src/proof_emit.tr"
    StringBuilder* sb = StringBuilder_init(2048LL);
#line 2470 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("\nnamespace Tauraro.Emitted.Mir\n\n", 32LL));
#line 2471 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("open Tauraro.MirValidate\n\n", 26LL));
#line 2472 "src/proof_emit.tr"
    long long di = 0LL;
#line 2473 "src/proof_emit.tr"
    while ((di < fn_defs->len)) {
#line 2474 "src/proof_emit.tr"
        ({ TrStr _sbt_t21193 = (List_TrStr_get(fn_defs, di)); StringBuilder_append(sb, _sbt_t21193); _tr_str_release(_sbt_t21193); });
#line 2475 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("\n\n", 2LL));
#line 2476 "src/proof_emit.tr"
        di = (di + 1LL);
    }
#line 2477 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("def emittedMirFns : MirProg := [", 32LL));
#line 2478 "src/proof_emit.tr"
    long long ti = 0LL;
#line 2479 "src/proof_emit.tr"
    while ((ti < fn_defs->len)) {
#line 2480 "src/proof_emit.tr"
        if ((ti > 0LL)) {
#line 2480 "src/proof_emit.tr"
            StringBuilder_append(sb, _tr_str_lit_len(", ", 2LL));
        }
#line 2481 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("mirFn_", 6LL));
#line 2482 "src/proof_emit.tr"
        ({ TrStr _sbt_t21194 = (_tr_str_wrap(_tr_int_to_str((long long)(ti)))); StringBuilder_append(sb, _sbt_t21194); _tr_str_release(_sbt_t21194); });
#line 2483 "src/proof_emit.tr"
        ti = (ti + 1LL);
    }
#line 2484 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("]\n\n", 3LL));
#line 2485 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("local macro \"emitted_mirnorm\" : tactic => `(tactic| (\n", 54LL));
#line 2486 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("  simp (config := { decide := true }) only [\n", 45LL));
#line 2487 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    checkMirProg, checkMirFn, checkBlock, checkTerm, checkEdge,\n", 64LL));
#line 2488 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    aStepOps, aStepOp, aCheckBorr, aApplyCons, aApplyDrops, aApplyDef,\n", 71LL));
#line 2489 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    lookupBlock, lookupInv, lookupEdgeDrops, bagEq, cnt, removeOne,\n", 68LL));
#line 2490 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    emittedMirFns", 17LL));
#line 2491 "src/proof_emit.tr"
    long long ui = 0LL;
#line 2492 "src/proof_emit.tr"
    while ((ui < fn_defs->len)) {
#line 2493 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len(", mirFn_", 8LL));
#line 2494 "src/proof_emit.tr"
        ({ TrStr _sbt_t21195 = (_tr_str_wrap(_tr_int_to_str((long long)(ui)))); StringBuilder_append(sb, _sbt_t21195); _tr_str_release(_sbt_t21195); });
#line 2495 "src/proof_emit.tr"
        ui = (ui + 1LL);
    }
#line 2496 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len(",\n", 2LL));
#line 2497 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    List.all, List.contains, List.elem, List.append, List.isEmpty,\n", 67LL));
#line 2498 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    Bool.true_and, Bool.and_true, Bool.false_and, Bool.and_false,\n", 66LL));
#line 2499 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    Bool.true_or, Bool.or_true, Bool.false_or, Bool.or_false,\n", 62LL));
#line 2500 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    Bool.not_true, Bool.not_false, beq_iff_eq, bne_iff_ne, ne_eq,\n", 66LL));
#line 2501 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    decide_true, decide_false, reduceIte, reduceCtorEq, eq_self]\n", 65LL));
#line 2502 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("  try rfl\n", 10LL));
#line 2503 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("  try decide))\n\n", 16LL));
#line 2504 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("theorem emitted_mir_valid : checkMirProg emittedMirFns = true := by\n", 68LL));
#line 2505 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("  emitted_mirnorm\n\n", 19LL));
#line 2506 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("theorem emitted_mir_no_error {fn : MirFn} (hf : fn ∈ emittedMirFns) (choices : List Nat) :\n", 93LL));
#line 2507 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    mirRun fn choices (MirConf.init fn) ≠ MirConf.err :=\n", 59LL));
#line 2508 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("  (checkMirProg_sound emitted_mir_valid hf).1 choices\n\n", 55LL));
#line 2509 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("theorem emitted_mir_no_leak {fn : MirFn} (hf : fn ∈ emittedMirFns) (choices : List Nat)\n", 90LL));
#line 2510 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    {m : OwnMap} (hd : mirRun fn choices (MirConf.init fn) = MirConf.done m) :\n", 79LL));
#line 2511 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    ∀ x, m x = 0 :=\n", 22LL));
#line 2512 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("  (checkMirProg_sound emitted_mir_valid hf).2.1 choices m hd\n\n", 62LL));
#line 2513 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("theorem emitted_mir_balanced_join {fn : MirFn} (hf : fn ∈ emittedMirFns) (choices : List Nat)\n", 96LL));
#line 2514 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    {pc : Nat} {m : OwnMap} (hr : mirRun fn choices (MirConf.init fn) = MirConf.run pc 0 m) :\n", 94LL));
#line 2515 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("    ∃ invPc, lookupInv fn.inv pc = some invPc ∧ ownEq m (fun x => cnt invPc x) :=\n", 86LL));
#line 2516 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("  (checkMirProg_sound emitted_mir_valid hf).2.2 choices pc m hr\n\n", 65LL));
#line 2517 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("end Tauraro.Emitted.Mir\n", 24LL));
#line 2519 "src/proof_emit.tr"
    st->ok = true;
#line 2520 "src/proof_emit.tr"
    TrStr _sfo_t21197 = st->lean;
    st->lean = ({ StringObj* _uf_t21196 = (StringBuilder_to_string(sb)); __auto_type _wr = (StringObj_as_str(_uf_t21196)); { if (_uf_t21196) { if (_uf_t21196->data) _tr_free(_uf_t21196->data); _tr_free(_uf_t21196); } } _wr; });
    _tr_str_release(_sfo_t21197);
#line 2521 "src/proof_emit.tr"
    st->n_fns = fn_defs->len;
#line 2522 "src/proof_emit.tr"
    List_TrStr_free(fn_defs);
    return st;
}

__attribute__((hot)) ProofEmitResult* emit_lean_proof(HirProgram* hir, MirSummary* msum, PerceusProgram* pprog, TrStr src_path) {
#line 2525 "src/proof_emit.tr"
    if ((hir->extern_funcs->len > 0LL)) {
#line 2526 "src/proof_emit.tr"
        return ({ TrStr _at_t21198 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("extern function declaration '", 29LL)), (((HirFunction*)List_ptr_get(hir->extern_funcs, 0LL))->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core (§8 A5)", 34LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t21198)); _tr_str_release(_at_t21198); _wr; });
    }
#line 2527 "src/proof_emit.tr"
    if ((hir->enums->len > 0LL)) {
#line 2528 "src/proof_emit.tr"
        return ({ TrStr _at_t21199 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("enum declaration '", 18LL)), (((HirEnum*)List_ptr_get(hir->enums, 0LL))->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t21199)); _tr_str_release(_at_t21199); _wr; });
    }
#line 2529 "src/proof_emit.tr"
    if ((hir->interfaces->len > 0LL)) {
#line 2530 "src/proof_emit.tr"
        return ({ TrStr _at_t21200 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("interface declaration '", 23LL)), (((HirInterface*)List_ptr_get(hir->interfaces, 0LL))->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t21200)); _tr_str_release(_at_t21200); _wr; });
    }
#line 2531 "src/proof_emit.tr"
    if ((hir->decorator_defs->len > 0LL)) {
#line 2532 "src/proof_emit.tr"
        return ({ TrStr _at_t21201 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("decorator definition '", 22LL)), (((HirFunction*)List_ptr_get(hir->decorator_defs, 0LL))->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t21201)); _tr_str_release(_at_t21201); _wr; });
    }
#line 2534 "src/proof_emit.tr"
    List_TrStr* cls_names = (void*)List_TrStr_new();
#line 2535 "src/proof_emit.tr"
    List_TrStr* cls_own_fld = (void*)List_TrStr_new();
#line 2536 "src/proof_emit.tr"
    List_bool* cls_has_own = (void*)List_bool_new();
#line 2537 "src/proof_emit.tr"
    long long ci = 0LL;
#line 2538 "src/proof_emit.tr"
    while ((ci < hir->classes->len)) {
#line 2539 "src/proof_emit.tr"
        HirClass* cls = ((HirClass*)List_ptr_get(hir->classes, ci));
#line 2540 "src/proof_emit.tr"
        if ((cls->base_classes->len > 0LL)) {
#line 2541 "src/proof_emit.tr"
            ProofEmitResult* _trret3442 = ({ TrStr _at_t21205 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("class inheritance on '", 22LL)), (cls->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t21205)); _tr_str_release(_at_t21205); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            return _trret3442;
        }
#line 2542 "src/proof_emit.tr"
        if ((cls->iface_names->len > 0LL)) {
#line 2543 "src/proof_emit.tr"
            ProofEmitResult* _trret3443 = ({ TrStr _at_t21206 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("interface impl on '", 19LL)), (cls->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t21206)); _tr_str_release(_at_t21206); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            return _trret3443;
        }
#line 2544 "src/proof_emit.tr"
        if ((cls->methods->len > 0LL)) {
#line 2545 "src/proof_emit.tr"
            ProofEmitResult* _trret3444 = ({ __auto_type _ord_t21207 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("method '", 8LL)), (cls->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t21208 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t21207); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (((HirFunction*)List_ptr_get(cls->methods, 0LL))->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t21208)); _tr_str_release(_at_t21208); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            return _trret3444;
        }
#line 2546 "src/proof_emit.tr"
        TrStr own_fld = _tr_str_lit_len("", 0LL);
#line 2547 "src/proof_emit.tr"
        long long own_cnt = 0LL;
#line 2548 "src/proof_emit.tr"
        long long fi = 0LL;
#line 2549 "src/proof_emit.tr"
        while ((fi < cls->fields->len)) {
#line 2550 "src/proof_emit.tr"
            HirField* f = ((HirField*)List_ptr_get(cls->fields, fi));
#line 2551 "src/proof_emit.tr"
            if (({ TrStr _apt_t21209 = _tr_str_retain(f->ty->name); __auto_type _wr = (_is_unsupported_ty_name(_apt_t21209)); _tr_str_release(_apt_t21209); _wr; })) {
#line 2552 "src/proof_emit.tr"
                ProofEmitResult* _trret3445 = ({ TrStr _at_t21210 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("field '", 7LL)), (cls->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (f->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' of type '", 11LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (f->ty->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t21210)); _tr_str_release(_at_t21210); _wr; });
                List_TrStr_free(cls_names);
                List_TrStr_free(cls_own_fld);
                List_bool_free(cls_has_own);
                _tr_str_release(own_fld);
                return _trret3445;
            }
#line 2553 "src/proof_emit.tr"
            if (({ TrStr _apt_t21211 = _tr_str_retain(f->ty->name); __auto_type _wr = ((!_is_scalar_ty_name(_apt_t21211))); _tr_str_release(_apt_t21211); _wr; })) {
#line 2554 "src/proof_emit.tr"
                own_cnt = (own_cnt + 1LL);
#line 2555 "src/proof_emit.tr"
                TrStr _strtmp_t21212 = _tr_str_retain(f->name);
                _tr_str_release(own_fld);
                own_fld = _strtmp_t21212;
            }
#line 2556 "src/proof_emit.tr"
            fi = (fi + 1LL);
        }
#line 2557 "src/proof_emit.tr"
        if ((own_cnt > 1LL)) {
#line 2558 "src/proof_emit.tr"
            ProofEmitResult* _trret3446 = ({ __auto_type _ord_t21213 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("class '", 7LL)), (cls->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' has ", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t21214 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t21213); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(own_cnt)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" owned heap fields; Tauraro.Core.Cell models at most 1 owning field (fld)", 73LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t21214)); _tr_str_release(_at_t21214); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            _tr_str_release(own_fld);
            return _trret3446;
        }
#line 2559 "src/proof_emit.tr"
        ({ TrStr _apt_t21215 = _tr_str_retain(cls->name); List_TrStr_append(cls_names, _apt_t21215); _tr_str_release(_apt_t21215); });
#line 2560 "src/proof_emit.tr"
        List_TrStr_append(cls_own_fld, own_fld);
#line 2561 "src/proof_emit.tr"
        List_bool_append(cls_has_own, (own_cnt == 1LL));
#line 2562 "src/proof_emit.tr"
        ci = (ci + 1LL);
        _tr_str_release(own_fld);
    }
#line 2564 "src/proof_emit.tr"
    List_TrStr* fn_names = (void*)List_TrStr_new();
#line 2565 "src/proof_emit.tr"
    List_i64* fn_param_cnt = (void*)List_i64_new();
#line 2566 "src/proof_emit.tr"
    long long main_idx = (-1LL);
#line 2567 "src/proof_emit.tr"
    long long fni = 0LL;
#line 2568 "src/proof_emit.tr"
    while ((fni < hir->functions->len)) {
#line 2569 "src/proof_emit.tr"
        HirFunction* hf = ((HirFunction*)List_ptr_get(hir->functions, fni));
#line 2570 "src/proof_emit.tr"
        if (hf->is_unsafe) {
#line 2571 "src/proof_emit.tr"
            ProofEmitResult* _trret3447 = ({ TrStr _at_t21218 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unsafe function '", 17LL)), (hf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core (§8 A5)", 34LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t21218)); _tr_str_release(_at_t21218); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            return _trret3447;
        }
#line 2572 "src/proof_emit.tr"
        if (hf->is_extern) {
#line 2573 "src/proof_emit.tr"
            ProofEmitResult* _trret3448 = ({ TrStr _at_t21219 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("extern function '", 17LL)), (hf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core (§8 A5)", 34LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t21219)); _tr_str_release(_at_t21219); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            return _trret3448;
        }
#line 2574 "src/proof_emit.tr"
        if (hf->is_async) {
#line 2575 "src/proof_emit.tr"
            ProofEmitResult* _trret3449 = ({ TrStr _at_t21220 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("async function '", 16LL)), (hf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t21220)); _tr_str_release(_at_t21220); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            return _trret3449;
        }
#line 2576 "src/proof_emit.tr"
        if (hf->is_variadic) {
#line 2577 "src/proof_emit.tr"
            ProofEmitResult* _trret3450 = ({ TrStr _at_t21221 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("variadic function '", 19LL)), (hf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t21221)); _tr_str_release(_at_t21221); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            return _trret3450;
        }
#line 2578 "src/proof_emit.tr"
        if (hf->is_decorator) {
#line 2579 "src/proof_emit.tr"
            ProofEmitResult* _trret3451 = ({ TrStr _at_t21222 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("decorator function '", 20LL)), (hf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t21222)); _tr_str_release(_at_t21222); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            return _trret3451;
        }
#line 2580 "src/proof_emit.tr"
        if ((hf->generics->len > 0LL)) {
#line 2581 "src/proof_emit.tr"
            ProofEmitResult* _trret3452 = ({ TrStr _at_t21223 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("generic function '", 18LL)), (hf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t21223)); _tr_str_release(_at_t21223); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            return _trret3452;
        }
#line 2582 "src/proof_emit.tr"
        if ((hf->params->len > 64LL)) {
#line 2583 "src/proof_emit.tr"
            ProofEmitResult* _trret3453 = ({ TrStr _at_t21224 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("function '", 10LL)), (hf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' has > 64 parameters", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t21224)); _tr_str_release(_at_t21224); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            return _trret3453;
        }
#line 2584 "src/proof_emit.tr"
        long long pi = 0LL;
#line 2585 "src/proof_emit.tr"
        while ((pi < hf->params->len)) {
#line 2586 "src/proof_emit.tr"
            AstType* pty = ((HirParam*)List_ptr_get(hf->params, pi))->ty;
#line 2587 "src/proof_emit.tr"
            if (({ TrStr _apt_t21225 = _tr_str_retain(pty->name); __auto_type _wr = (_is_unsupported_ty_name(_apt_t21225)); _tr_str_release(_apt_t21225); _wr; })) {
#line 2588 "src/proof_emit.tr"
                ProofEmitResult* _trret3454 = ({ __auto_type _ord_t21226 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("parameter '", 11LL)), (((HirParam*)List_ptr_get(hf->params, pi))->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' of type '", 11LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t21227 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t21226); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (pty->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in '", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t21228 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t21227); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (hf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t21228)); _tr_str_release(_at_t21228); _wr; });
                List_TrStr_free(cls_names);
                List_TrStr_free(cls_own_fld);
                List_bool_free(cls_has_own);
                List_TrStr_free(fn_names);
                List_i64_free(fn_param_cnt);
                return _trret3454;
            }
#line 2589 "src/proof_emit.tr"
            pi = (pi + 1LL);
        }
#line 2590 "src/proof_emit.tr"
        if (_tr_str_eqv((hf->name), (_tr_str_lit_len("main", 4LL)))) {
#line 2591 "src/proof_emit.tr"
            main_idx = fni;
        }
#line 2592 "src/proof_emit.tr"
        ({ TrStr _apt_t21229 = _tr_str_retain(hf->name); List_TrStr_append(fn_names, _apt_t21229); _tr_str_release(_apt_t21229); });
#line 2593 "src/proof_emit.tr"
        List_i64_append(fn_param_cnt, hf->params->len);
#line 2594 "src/proof_emit.tr"
        fni = (fni + 1LL);
    }
#line 2596 "src/proof_emit.tr"
    long long total_slots = (hir->functions->len * 64LL);
#line 2597 "src/proof_emit.tr"
    List_i64* needs_own = (void*)List_i64_new();
#line 2598 "src/proof_emit.tr"
    List_i64* force_cpy = (void*)List_i64_new();
#line 2599 "src/proof_emit.tr"
    List_i64* fn_modes = (void*)List_i64_new();
#line 2600 "src/proof_emit.tr"
    long long zi = 0LL;
#line 2601 "src/proof_emit.tr"
    { long long _ar_n_t21233 = (long long)(total_slots); if (zi >= 0LL && zi < _ar_n_t21233 && (unsigned long long)(_ar_n_t21233 - zi) <= 16000000ULL) { if (needs_own) List_i64_reserve(needs_own, (long long)needs_own->len + (_ar_n_t21233 - zi)); if (force_cpy) List_i64_reserve(force_cpy, (long long)force_cpy->len + (_ar_n_t21233 - zi)); if (fn_modes) List_i64_reserve(fn_modes, (long long)fn_modes->len + (_ar_n_t21233 - zi)); } }
    while ((zi < total_slots)) {
#line 2602 "src/proof_emit.tr"
        List_i64_append(needs_own, 0LL);
#line 2603 "src/proof_emit.tr"
        List_i64_append(force_cpy, 0LL);
#line 2604 "src/proof_emit.tr"
        List_i64_append(fn_modes, _MODE_BOR());
#line 2605 "src/proof_emit.tr"
        zi = (zi + 1LL);
    }
#line 2607 "src/proof_emit.tr"
    long long si = 0LL;
#line 2608 "src/proof_emit.tr"
    while ((si < hir->functions->len)) {
#line 2609 "src/proof_emit.tr"
        HirFunction* hf = ((HirFunction*)List_ptr_get(hir->functions, si));
#line 2610 "src/proof_emit.tr"
        long long pi = 0LL;
#line 2611 "src/proof_emit.tr"
        while ((pi < hf->params->len)) {
#line 2612 "src/proof_emit.tr"
            HirParam* p = ((HirParam*)List_ptr_get(hf->params, pi));
#line 2613 "src/proof_emit.tr"
            if ((!p->ty->is_borrow)) {
#line 2614 "src/proof_emit.tr"
                TrStr mk = ({ __auto_type _ord_t21234 = (_tr_strx_concatv((hf->name), (_tr_str_lit_len("#", 1LL)))); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t21234); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pi)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
#line 2615 "src/proof_emit.tr"
                if ((_tr_dict_containsv(msum->consumes, mk) && ((bool)(uintptr_t)_tr_dict_getv(msum->consumes, mk)))) {
#line 2616 "src/proof_emit.tr"
                    List_i64_set(needs_own, ((si * 64LL) + pi), 1LL);
                }
#line 2617 "src/proof_emit.tr"
                if (({ __auto_type _ord_t21236 = (hf->body); TrStr _apt_t21235 = _tr_str_retain(p->name); __auto_type _wr = (_block_needs_own(_ord_t21236, _apt_t21235, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)); _tr_str_release(_apt_t21235); _wr; })) {
#line 2618 "src/proof_emit.tr"
                    List_i64_set(needs_own, ((si * 64LL) + pi), 1LL);
                }
                _tr_str_release(mk);
            }
#line 2619 "src/proof_emit.tr"
            pi = (pi + 1LL);
        }
#line 2620 "src/proof_emit.tr"
        si = (si + 1LL);
    }
#line 2622 "src/proof_emit.tr"
    bool changed = true;
#line 2623 "src/proof_emit.tr"
    long long iters = 0LL;
#line 2624 "src/proof_emit.tr"
    while ((changed && (iters < 8LL))) {
#line 2625 "src/proof_emit.tr"
        changed = false;
#line 2626 "src/proof_emit.tr"
        iters = (iters + 1LL);
#line 2627 "src/proof_emit.tr"
        long long fi = 0LL;
#line 2628 "src/proof_emit.tr"
        while ((fi < hir->functions->len)) {
#line 2629 "src/proof_emit.tr"
            HirFunction* hf = ((HirFunction*)List_ptr_get(hir->functions, fi));
#line 2630 "src/proof_emit.tr"
            long long pi = 0LL;
#line 2631 "src/proof_emit.tr"
            while ((pi < hf->params->len)) {
#line 2632 "src/proof_emit.tr"
                HirParam* p = ((HirParam*)List_ptr_get(hf->params, pi));
#line 2633 "src/proof_emit.tr"
                if (((!p->ty->is_borrow) && (List_i64_get(needs_own, ((fi * 64LL) + pi)) == 0LL))) {
#line 2634 "src/proof_emit.tr"
                    if (({ __auto_type _ord_t21238 = (hf->body); TrStr _apt_t21237 = _tr_str_retain(p->name); __auto_type _wr = (_block_needs_own(_ord_t21238, _apt_t21237, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)); _tr_str_release(_apt_t21237); _wr; })) {
#line 2635 "src/proof_emit.tr"
                        List_i64_set(needs_own, ((fi * 64LL) + pi), 1LL);
#line 2636 "src/proof_emit.tr"
                        changed = true;
                    }
                }
#line 2637 "src/proof_emit.tr"
                pi = (pi + 1LL);
            }
#line 2638 "src/proof_emit.tr"
            fi = (fi + 1LL);
        }
    }
#line 2640 "src/proof_emit.tr"
    long long ri = 0LL;
#line 2641 "src/proof_emit.tr"
    while ((ri < hir->functions->len)) {
#line 2642 "src/proof_emit.tr"
        HirFunction* hf = ((HirFunction*)List_ptr_get(hir->functions, ri));
#line 2643 "src/proof_emit.tr"
        List_TrStr* pnames = (void*)List_TrStr_new();
#line 2644 "src/proof_emit.tr"
        long long pi = 0LL;
#line 2645 "src/proof_emit.tr"
        while ((pi < hf->params->len)) {
#line 2646 "src/proof_emit.tr"
            ({ TrStr _apt_t21239 = _tr_str_retain(((HirParam*)List_ptr_get(hf->params, pi))->name); List_TrStr_append(pnames, _apt_t21239); _tr_str_release(_apt_t21239); });
#line 2647 "src/proof_emit.tr"
            pi = (pi + 1LL);
        }
#line 2648 "src/proof_emit.tr"
        _scan_call_reuse_stmts(hf->body->stmts, false, pnames, fn_names, fn_param_cnt, force_cpy);
#line 2649 "src/proof_emit.tr"
        ri = (ri + 1LL);
        List_TrStr_free(pnames);
    }
#line 2650 "src/proof_emit.tr"
    ({ __auto_type _ord_t21243 = (hir->top_level_stmts); List_TrStr* _act_t21241 = ((void*)List_TrStr_new()); _scan_call_reuse_stmts(_ord_t21243, false, _act_t21241, fn_names, fn_param_cnt, force_cpy); _tr_drop_val((void*)_act_t21241, ({ static const _TrDropDesc _tdd_t21242 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t21242; })); });
#line 2652 "src/proof_emit.tr"
    long long mi = 0LL;
#line 2653 "src/proof_emit.tr"
    while ((mi < hir->functions->len)) {
#line 2654 "src/proof_emit.tr"
        HirFunction* hf = ((HirFunction*)List_ptr_get(hir->functions, mi));
#line 2655 "src/proof_emit.tr"
        long long pi = 0LL;
#line 2656 "src/proof_emit.tr"
        while ((pi < hf->params->len)) {
#line 2657 "src/proof_emit.tr"
            HirParam* p = ((HirParam*)List_ptr_get(hf->params, pi));
#line 2658 "src/proof_emit.tr"
            if (p->ty->is_borrow) {
#line 2659 "src/proof_emit.tr"
                List_i64_set(fn_modes, ((mi * 64LL) + pi), _MODE_BOR());
            } else if ((List_i64_get(needs_own, ((mi * 64LL) + pi)) != 0LL)) {
#line 2661 "src/proof_emit.tr"
                if ((List_i64_get(force_cpy, ((mi * 64LL) + pi)) != 0LL)) {
#line 2662 "src/proof_emit.tr"
                    List_i64_set(fn_modes, ((mi * 64LL) + pi), _MODE_CPY());
                } else {
#line 2664 "src/proof_emit.tr"
                    List_i64_set(fn_modes, ((mi * 64LL) + pi), _MODE_MOV());
                }
            } else {
#line 2666 "src/proof_emit.tr"
                List_i64_set(fn_modes, ((mi * 64LL) + pi), _MODE_BOR());
            }
#line 2667 "src/proof_emit.tr"
            pi = (pi + 1LL);
        }
#line 2668 "src/proof_emit.tr"
        mi = (mi + 1LL);
    }
#line 2670 "src/proof_emit.tr"
    long long max_n = 1LL;
#line 2671 "src/proof_emit.tr"
    long long total_stmts = 0LL;
#line 2672 "src/proof_emit.tr"
    bool any_store = false;
#line 2673 "src/proof_emit.tr"
    List_TrStr* fn_defs_lean = (void*)List_TrStr_new();
#line 2675 "src/proof_emit.tr"
    long long li = 0LL;
#line 2676 "src/proof_emit.tr"
    while ((li < hir->functions->len)) {
#line 2677 "src/proof_emit.tr"
        HirFunction* hf = ((HirFunction*)List_ptr_get(hir->functions, li));
#line 2678 "src/proof_emit.tr"
        bool is_th = (!_tr_str_eqv((hf->throws_ty->name), (_tr_str_lit_len("", 0LL))));
#line 2679 "src/proof_emit.tr"
        LowerCtx* ctx = ({ TrStr _apt_t21245 = _tr_str_retain(hf->name); __auto_type _wr = (LowerCtx_init(_apt_t21245, true, is_th, fn_names, fn_param_cnt, fn_modes, cls_names, cls_own_fld, cls_has_own)); _tr_str_release(_apt_t21245); _wr; });
#line 2680 "src/proof_emit.tr"
        long long pbi = 0LL;
#line 2681 "src/proof_emit.tr"
        while ((pbi < hf->proven_borrows->len)) {
#line 2682 "src/proof_emit.tr"
            ({ TrStr _ord_t21246 = (List_TrStr_get(hf->proven_borrows, pbi)); List_TrStr_append(ctx->proven_borrows, _ord_t21246); _tr_str_release(_ord_t21246); });
#line 2683 "src/proof_emit.tr"
            pbi = (pbi + 1LL);
        }
#line 2684 "src/proof_emit.tr"
        StringBuilder* psb = StringBuilder_init(64LL);
#line 2685 "src/proof_emit.tr"
        StringBuilder_append(psb, _tr_str_lit_len("[", 1LL));
#line 2686 "src/proof_emit.tr"
        long long pi = 0LL;
#line 2687 "src/proof_emit.tr"
        while ((pi < hf->params->len)) {
#line 2688 "src/proof_emit.tr"
            HirParam* p = ((HirParam*)List_ptr_get(hf->params, pi));
#line 2689 "src/proof_emit.tr"
            long long m = List_i64_get(fn_modes, ((li * 64LL) + pi));
#line 2690 "src/proof_emit.tr"
            long long ps = ({ TrStr _apt_t21247 = _tr_str_retain(p->name); TrStr _apt_t21248 = _tr_str_retain(p->ty->name); __auto_type _wr = (LowerCtx_bind_var(ctx, _apt_t21247, _apt_t21248, true)); _tr_str_release(_apt_t21247); _tr_str_release(_apt_t21248); _wr; });
#line 2691 "src/proof_emit.tr"
            if ((m == _MODE_BOR())) {
#line 2692 "src/proof_emit.tr"
                ({ __auto_type _ord_t21249 = (_ST_PAR()); List_i64_set(ctx->slot_state, ps, _ord_t21249); });
            } else {
#line 2694 "src/proof_emit.tr"
                ({ __auto_type _ord_t21250 = (_ST_OWN()); List_i64_set(ctx->slot_state, ps, _ord_t21250); });
            }
#line 2695 "src/proof_emit.tr"
            if ((pi > 0LL)) {
#line 2695 "src/proof_emit.tr"
                StringBuilder_append(psb, _tr_str_lit_len(", ", 2LL));
            }
#line 2696 "src/proof_emit.tr"
            StringBuilder_append(psb, _tr_str_lit_len("(", 1LL));
#line 2697 "src/proof_emit.tr"
            ({ TrStr _sbt_t21251 = (_tr_str_wrap(_tr_int_to_str((long long)(ps)))); StringBuilder_append(psb, _sbt_t21251); _tr_str_release(_sbt_t21251); });
#line 2698 "src/proof_emit.tr"
            StringBuilder_append(psb, _tr_str_lit_len(", ", 2LL));
#line 2699 "src/proof_emit.tr"
            ({ TrStr _sbt_t21252 = (_mode_str(m)); StringBuilder_append(psb, _sbt_t21252); _tr_str_release(_sbt_t21252); });
#line 2700 "src/proof_emit.tr"
            StringBuilder_append(psb, _tr_str_lit_len(")", 1LL));
#line 2701 "src/proof_emit.tr"
            pi = (pi + 1LL);
        }
#line 2702 "src/proof_emit.tr"
        StringBuilder_append(psb, _tr_str_lit_len("]", 1LL));
#line 2704 "src/proof_emit.tr"
        List_TrStr* body_out = (void*)List_TrStr_new();
#line 2705 "src/proof_emit.tr"
        LowerCtx_lower_stmts(ctx, hf->body->stmts, body_out);
#line 2706 "src/proof_emit.tr"
        if ((!_tr_str_eqv((ctx->err), (_tr_str_lit_len("", 0LL))))) {
#line 2707 "src/proof_emit.tr"
            ProofEmitResult* _trret3455 = ({ TrStr _apt_t21254 = _tr_str_retain(ctx->err); __auto_type _wr = (ProofEmitResult_fail(_apt_t21254)); _tr_str_release(_apt_t21254); _wr; });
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
            return _trret3455;
        }
#line 2708 "src/proof_emit.tr"
        if ((!ctx->exited)) {
#line 2709 "src/proof_emit.tr"
            LowerCtx_emit_cleanups_for_exit(ctx, body_out, 0LL, true);
#line 2710 "src/proof_emit.tr"
            if ((!_tr_str_eqv((ctx->err), (_tr_str_lit_len("", 0LL))))) {
#line 2711 "src/proof_emit.tr"
                ProofEmitResult* _trret3456 = ({ TrStr _apt_t21255 = _tr_str_retain(ctx->err); __auto_type _wr = (ProofEmitResult_fail(_apt_t21255)); _tr_str_release(_apt_t21255); _wr; });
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
                return _trret3456;
            }
#line 2712 "src/proof_emit.tr"
            long long rs = LowerCtx_alloc_tmp(ctx);
#line 2713 "src/proof_emit.tr"
            ({ TrStr _at_t21256 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(rs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(ctx, body_out, _at_t21256); _tr_str_release(_at_t21256); });
#line 2714 "src/proof_emit.tr"
            ({ __auto_type _ord_t21257 = (_ST_OWN()); List_i64_set(ctx->slot_state, rs, _ord_t21257); });
#line 2715 "src/proof_emit.tr"
            LowerCtx_close_all_borrows(ctx, body_out);
#line 2716 "src/proof_emit.tr"
            ({ TrStr _at_t21258 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(rs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("ret ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(ctx, body_out, _at_t21258); _tr_str_release(_at_t21258); });
        }
#line 2718 "src/proof_emit.tr"
        if ((ctx->max_slot > max_n)) {
#line 2718 "src/proof_emit.tr"
            max_n = ctx->max_slot;
        }
#line 2719 "src/proof_emit.tr"
        total_stmts = (total_stmts + ctx->n_stmts);
#line 2720 "src/proof_emit.tr"
        if (ctx->has_store) {
#line 2720 "src/proof_emit.tr"
            any_store = true;
        }
#line 2722 "src/proof_emit.tr"
        StringBuilder* fsb = StringBuilder_init(128LL);
#line 2723 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len("def fn_", 7LL));
#line 2724 "src/proof_emit.tr"
        ({ TrStr _sbt_t21259 = (_tr_str_wrap(_tr_int_to_str((long long)(li)))); StringBuilder_append(fsb, _sbt_t21259); _tr_str_release(_sbt_t21259); });
#line 2725 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(" : FnDef :=\n  ⟨", 17LL));
#line 2726 "src/proof_emit.tr"
        ({ StringObj* _uf_t21260 = (StringBuilder_to_string(psb)); TrStr _sbt_t21261 = (StringObj_as_str(_uf_t21260)); StringBuilder_append(fsb, _sbt_t21261); _tr_str_release(_sbt_t21261); { if (_uf_t21260) { if (_uf_t21260->data) _tr_free(_uf_t21260->data); _tr_free(_uf_t21260); } } });
#line 2727 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(",\n   ", 5LL));
#line 2728 "src/proof_emit.tr"
        ({ TrStr _sbt_t21262 = (_format_lean_stmt_list(body_out, _tr_str_lit_len("    ", 4LL))); StringBuilder_append(fsb, _sbt_t21262); _tr_str_release(_sbt_t21262); });
#line 2729 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len("⟩", 3LL));
#line 2730 "src/proof_emit.tr"
        ({ StringObj* _uf_t21263 = (StringBuilder_to_string(fsb)); TrStr _at_t21264 = (StringObj_as_str(_uf_t21263)); List_TrStr_append(fn_defs_lean, _at_t21264); _tr_str_release(_at_t21264); { if (_uf_t21263) { if (_uf_t21263->data) _tr_free(_uf_t21263->data); _tr_free(_uf_t21263); } } });
#line 2731 "src/proof_emit.tr"
        li = (li + 1LL);
        _tr_obj_release(ctx, _trdrop_LowerCtx);
        List_TrStr_free(body_out);
        StringBuilder__tr_fn_free(psb);
        StringBuilder__tr_fn_free(fsb);
    }
#line 2733 "src/proof_emit.tr"
    LowerCtx* mctx = LowerCtx_init(_tr_str_lit_len("<main>", 6LL), false, false, fn_names, fn_param_cnt, fn_modes, cls_names, cls_own_fld, cls_has_own);
#line 2734 "src/proof_emit.tr"
    List_TrStr* main_out = (void*)List_TrStr_new();
#line 2735 "src/proof_emit.tr"
    if ((hir->top_level_stmts->len > 0LL)) {
#line 2736 "src/proof_emit.tr"
        LowerCtx_lower_stmts(mctx, hir->top_level_stmts, main_out);
#line 2737 "src/proof_emit.tr"
        if ((!_tr_str_eqv((mctx->err), (_tr_str_lit_len("", 0LL))))) {
#line 2738 "src/proof_emit.tr"
            ProofEmitResult* _trret3457 = ({ TrStr _apt_t21266 = _tr_str_retain(mctx->err); __auto_type _wr = (ProofEmitResult_fail(_apt_t21266)); _tr_str_release(_apt_t21266); _wr; });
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
            return _trret3457;
        }
#line 2739 "src/proof_emit.tr"
        if ((!mctx->exited)) {
#line 2740 "src/proof_emit.tr"
            LowerCtx_close_scope(mctx, 0LL, main_out);
#line 2741 "src/proof_emit.tr"
            LowerCtx_close_all_borrows(mctx, main_out);
        }
    } else if ((main_idx >= 0LL)) {
#line 2743 "src/proof_emit.tr"
        if ((List_i64_get(fn_param_cnt, main_idx) != 0LL)) {
#line 2744 "src/proof_emit.tr"
            ProofEmitResult* _trret3458 = ProofEmitResult_fail(_tr_str_lit_len("main() with parameters is outside Tauraro.Core entry model", 58LL));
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
            return _trret3458;
        }
#line 2745 "src/proof_emit.tr"
        long long rt = LowerCtx_alloc_tmp(mctx);
#line 2746 "src/proof_emit.tr"
        ({ __auto_type _ord_t21267 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(rt)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("call ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t21268 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t21267); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(main_idx)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" []", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(mctx, main_out, _at_t21268); _tr_str_release(_at_t21268); });
#line 2747 "src/proof_emit.tr"
        ({ __auto_type _ord_t21269 = (_ST_OWN()); List_i64_set(mctx->slot_state, rt, _ord_t21269); });
#line 2748 "src/proof_emit.tr"
        ({ TrStr _at_t21270 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(rt)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(mctx, main_out, _at_t21270); _tr_str_release(_at_t21270); });
#line 2749 "src/proof_emit.tr"
        ({ __auto_type _ord_t21271 = (_ST_NONE()); List_i64_set(mctx->slot_state, rt, _ord_t21271); });
    }
#line 2750 "src/proof_emit.tr"
    if ((mctx->max_slot > max_n)) {
#line 2750 "src/proof_emit.tr"
        max_n = mctx->max_slot;
    }
#line 2751 "src/proof_emit.tr"
    total_stmts = (total_stmts + mctx->n_stmts);
#line 2752 "src/proof_emit.tr"
    if (mctx->has_store) {
#line 2752 "src/proof_emit.tr"
        any_store = true;
    }
#line 2754 "src/proof_emit.tr"
    StringBuilder* lean = StringBuilder_init(4096LL);
#line 2755 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("-- Generated by tauraroc --emit-proof from ", 43LL));
#line 2756 "src/proof_emit.tr"
    ({ TrStr _sbt_t21272 = (_sanitize_comment(src_path)); StringBuilder_append(lean, _sbt_t21272); _tr_str_release(_sbt_t21272); });
#line 2757 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("\n", 1LL));
#line 2758 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("-- Verified by Lean 4.15.0 kernel against Tauraro.Validate (12_formal_core.md §8 A1).\n", 87LL));
#line 2759 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("-- Pure kernel reduction only: no sorry, no admit, no custom axioms, no native_decide.\n", 87LL));
#line 2760 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("import Tauraro.Validate\n", 24LL));
#line 2761 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("import Tauraro.MirValidate\n\n", 28LL));
#line 2762 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("namespace Tauraro.Emitted\n\n", 27LL));
#line 2763 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("open Tauraro\n", 13LL));
#line 2764 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("open Stmt\n\n", 11LL));
#line 2765 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("def emittedN : Nat := ", 22LL));
#line 2766 "src/proof_emit.tr"
    ({ TrStr _sbt_t21273 = (_tr_str_wrap(_tr_int_to_str((long long)(max_n)))); StringBuilder_append(lean, _sbt_t21273); _tr_str_release(_sbt_t21273); });
#line 2767 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("\n\n", 2LL));
#line 2769 "src/proof_emit.tr"
    long long di = 0LL;
#line 2770 "src/proof_emit.tr"
    while ((di < fn_defs_lean->len)) {
#line 2771 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("-- ", 3LL));
#line 2772 "src/proof_emit.tr"
        ({ TrStr _at_t21274 = (List_TrStr_get(fn_names, di)); TrStr _sbt_t21275 = (_sanitize_comment(_at_t21274)); StringBuilder_append(lean, _sbt_t21275); _tr_str_release(_at_t21274); _tr_str_release(_sbt_t21275); });
#line 2773 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("\n", 1LL));
#line 2774 "src/proof_emit.tr"
        ({ TrStr _sbt_t21276 = (List_TrStr_get(fn_defs_lean, di)); StringBuilder_append(lean, _sbt_t21276); _tr_str_release(_sbt_t21276); });
#line 2775 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("\n\n", 2LL));
#line 2776 "src/proof_emit.tr"
        di = (di + 1LL);
    }
#line 2778 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("def emittedFns : FnList := [", 28LL));
#line 2779 "src/proof_emit.tr"
    long long ti = 0LL;
#line 2780 "src/proof_emit.tr"
    while ((ti < fn_defs_lean->len)) {
#line 2781 "src/proof_emit.tr"
        if ((ti > 0LL)) {
#line 2781 "src/proof_emit.tr"
            StringBuilder_append(lean, _tr_str_lit_len(", ", 2LL));
        }
#line 2782 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("(", 1LL));
#line 2783 "src/proof_emit.tr"
        ({ TrStr _sbt_t21277 = (_tr_str_wrap(_tr_int_to_str((long long)(ti)))); StringBuilder_append(lean, _sbt_t21277); _tr_str_release(_sbt_t21277); });
#line 2784 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len(", fn_", 5LL));
#line 2785 "src/proof_emit.tr"
        ({ TrStr _sbt_t21278 = (_tr_str_wrap(_tr_int_to_str((long long)(ti)))); StringBuilder_append(lean, _sbt_t21278); _tr_str_release(_sbt_t21278); });
#line 2786 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len(")", 1LL));
#line 2787 "src/proof_emit.tr"
        ti = (ti + 1LL);
    }
#line 2788 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("]\n\n", 3LL));
#line 2790 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("def emittedMain : List Stmt :=\n  ", 33LL));
#line 2791 "src/proof_emit.tr"
    ({ TrStr _sbt_t21279 = (_format_lean_stmt_list(main_out, _tr_str_lit_len("   ", 3LL))); StringBuilder_append(lean, _sbt_t21279); _tr_str_release(_sbt_t21279); });
#line 2792 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("\n\n", 2LL));
#line 2794 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("local macro \"emitted_valnorm\" : tactic => `(tactic| (\n", 54LL));
#line 2795 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  simp (config := { decide := true }) only [\n", 45LL));
#line 2796 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    checkProgEmpty, checkProg, checkFns, checkFnOK, checkWTL, listFuel, checkWTLF,\n", 83LL));
#line 2797 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    findLoopInv, emittedFns, emittedMain, emittedN", 50LL));
#line 2798 "src/proof_emit.tr"
    long long ui = 0LL;
#line 2799 "src/proof_emit.tr"
    while ((ui < fn_defs_lean->len)) {
#line 2800 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len(", fn_", 5LL));
#line 2801 "src/proof_emit.tr"
        ({ TrStr _sbt_t21280 = (_tr_str_wrap(_tr_int_to_str((long long)(ui)))); StringBuilder_append(lean, _sbt_t21280); _tr_str_release(_sbt_t21280); });
#line 2802 "src/proof_emit.tr"
        ui = (ui + 1LL);
    }
#line 2803 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len(",\n", 2LL));
#line 2804 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    FnList.toTab, dEmpty, dParamCtx, dParamCtxAux, modeTy, dGet, dSet, dClr, dAfterArgs,\n", 89LL));
#line 2805 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    dArgsOK, noBorB, noLocalBorB, usableB, subB, subTyB, mayOKB, joinCtx, joinTy,\n", 82LL));
#line 2806 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    checkDropfTy, checkAllNotPar, noLend, Stmt.isLend, movArgs,\n", 64LL));
#line 2807 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    List.range, List.range.loop, List.all, List.zip, List.zipWith, List.replicate,\n", 83LL));
#line 2808 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    List.map, List.contains, List.getD, List.get?, Option.getD, List.set, List.isEmpty,\n", 88LL));
#line 2809 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    Bool.true_and, Bool.and_true, Bool.false_and, Bool.and_false,\n", 66LL));
#line 2810 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    Bool.true_or, Bool.or_true, Bool.false_or, Bool.or_false,\n", 62LL));
#line 2811 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    Bool.not_true, Bool.not_false, beq_iff_eq, bne_iff_ne, ne_eq,\n", 66LL));
#line 2812 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    decide_true, decide_false, reduceIte, reduceCtorEq, eq_self]\n", 65LL));
#line 2813 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  try rfl\n", 10LL));
#line 2814 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  try decide))\n\n", 16LL));
#line 2816 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("theorem emitted_valid : checkProgEmpty emittedFns emittedN emittedMain = true := by\n", 84LL));
#line 2817 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  emitted_valnorm\n\n", 19LL));
#line 2819 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("theorem emitted_no_memory_error (n : Nat) :\n", 44LL));
#line 2820 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    stepN emittedFns.toTab emittedN n (Conf.init emittedMain) ≠ Conf.err :=\n", 78LL));
#line 2821 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  no_memory_error (checkProgEmpty_sound emitted_valid).1 (checkProgEmpty_sound emitted_valid).2 n\n\n", 99LL));
#line 2823 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("theorem emitted_rc_invariant (n : Nat) {s : St} {k : List Stmt}\n", 64LL));
#line 2824 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    (hr : stepN emittedFns.toTab emittedN n (Conf.init emittedMain) = Conf.run s k) :\n", 86LL));
#line 2825 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    (∀ a c, s.H a = some c → c.rc = refs emittedN s a ∧ 1 ≤ c.rc) ∧\n", 78LL));
#line 2826 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    (∀ x a β, s.R x = some (a, β) → ∃ c, s.H a = some c) ∧\n", 69LL));
#line 2827 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    (∀ f ∈ s.stk, ∀ x a β, f.R x = some (a, β) → ∃ c, s.H a = some c) :=\n", 85LL));
#line 2828 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  rc_invariant (checkProgEmpty_sound emitted_valid).1 (checkProgEmpty_sound emitted_valid).2 n hr\n\n", 99LL));
#line 2830 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("theorem emitted_leak_only_cycles (n : Nat) {s : St} {k : List Stmt}\n", 68LL));
#line 2831 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    (hr : stepN emittedFns.toTab emittedN n (Conf.init emittedMain) = Conf.run s k)\n", 84LL));
#line 2832 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    (hfin : k = [] ∧ s.pend = []) :\n", 38LL));
#line 2833 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    ∀ a c, s.H a = some c →\n", 32LL));
#line 2834 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("      ∃ r m j, 0 < m ∧ HeapPath s.H m r r ∧ HeapPath s.H j r a :=\n", 72LL));
#line 2835 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  validated_leak_only_cycles emitted_valid n hr hfin\n\n", 54LL));
#line 2837 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("theorem emitted_elision_sound (n : Nat) :\n", 42LL));
#line 2838 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    (stepN emittedFns.toTab emittedN n (Conf.init emittedMain)).obs =\n", 70LL));
#line 2839 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("      (stepN (arcF emittedFns.toTab) emittedN n (Conf.init (arcL emittedMain))).obs ∧\n", 88LL));
#line 2840 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    stepN (arcF emittedFns.toTab) emittedN n (Conf.init (arcL emittedMain)) ≠ Conf.err :=\n", 92LL));
#line 2841 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  elision_sound (checkProgEmpty_sound emitted_valid).1 (checkProgEmpty_sound emitted_valid).2 n\n", 96LL));
#line 2843 "src/proof_emit.tr"
    if ((!any_store)) {
#line 2844 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("\ntheorem emitted_no_leak_store_free (n : Nat) {s : St} {k : List Stmt}\n", 71LL));
#line 2845 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("    (hr : stepN emittedFns.toTab emittedN n (Conf.init emittedMain) = Conf.run s k)\n", 84LL));
#line 2846 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("    (hfin : k = [] ∧ s.pend = []) :\n", 38LL));
#line 2847 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("    ∀ a, s.H a = none := by\n", 30LL));
#line 2848 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("  have hFs : SFtab emittedFns.toTab := by\n", 42LL));
#line 2849 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("    intro f fd hf\n", 18LL));
#line 2850 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("    simp only [emittedFns, FnList.toTab] at hf\n", 47LL));
#line 2851 "src/proof_emit.tr"
        if ((fn_defs_lean->len == 0LL)) {
#line 2852 "src/proof_emit.tr"
            StringBuilder_append(lean, _tr_str_lit_len("    cases hf\n", 13LL));
        } else {
#line 2854 "src/proof_emit.tr"
            long long sf_i = 0LL;
#line 2855 "src/proof_emit.tr"
            while ((sf_i < fn_defs_lean->len)) {
#line 2856 "src/proof_emit.tr"
                StringBuilder_append(lean, _tr_str_lit_len("    split at hf\n", 16LL));
#line 2857 "src/proof_emit.tr"
                StringBuilder_append(lean, _tr_str_lit_len("    · cases hf; simp only [fn_", 31LL));
#line 2858 "src/proof_emit.tr"
                ({ TrStr _sbt_t21281 = (_tr_str_wrap(_tr_int_to_str((long long)(sf_i)))); StringBuilder_append(lean, _sbt_t21281); _tr_str_release(_sbt_t21281); });
#line 2859 "src/proof_emit.tr"
                StringBuilder_append(lean, _tr_str_lit_len("]; decide\n", 10LL));
#line 2860 "src/proof_emit.tr"
                sf_i = (sf_i + 1LL);
            }
#line 2861 "src/proof_emit.tr"
            StringBuilder_append(lean, _tr_str_lit_len("    cases hf\n", 13LL));
        }
#line 2862 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("  exact validated_no_leak_store_free emitted_valid hFs (by decide) n hr hfin\n", 77LL));
    }
#line 2864 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("\nend Tauraro.Emitted\n", 21LL));
#line 2866 "src/proof_emit.tr"
    MirEmitStats* mir_st = _emit_mir_program_lean(pprog, msum);
#line 2867 "src/proof_emit.tr"
    if ((!mir_st->ok)) {
#line 2868 "src/proof_emit.tr"
        ProofEmitResult* _trret3459 = ({ TrStr _apt_t21282 = _tr_str_retain(mir_st->error); __auto_type _wr = (ProofEmitResult_fail(_apt_t21282)); _tr_str_release(_apt_t21282); _wr; });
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
        return _trret3459;
    }
#line 2869 "src/proof_emit.tr"
    StringBuilder_append(lean, mir_st->lean);
#line 2871 "src/proof_emit.tr"
    ProofEmitResult* res = ((ProofEmitResult*)_tr_obj_alloc(sizeof(ProofEmitResult)));
#line 2872 "src/proof_emit.tr"
    res->ok = true;
#line 2873 "src/proof_emit.tr"
    TrStr _sfo_t21284 = res->lean;
    res->lean = ({ StringObj* _uf_t21283 = (StringBuilder_to_string(lean)); __auto_type _wr = (StringObj_as_str(_uf_t21283)); { if (_uf_t21283) { if (_uf_t21283->data) _tr_free(_uf_t21283->data); _tr_free(_uf_t21283); } } _wr; });
    _tr_str_release(_sfo_t21284);
#line 2874 "src/proof_emit.tr"
    TrStr _sfo_t21285 = res->error;
    res->error = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t21285);
#line 2875 "src/proof_emit.tr"
    res->n_fns = fn_defs_lean->len;
#line 2876 "src/proof_emit.tr"
    res->n_stmts = total_stmts;
#line 2877 "src/proof_emit.tr"
    res->frame_size = max_n;
#line 2878 "src/proof_emit.tr"
    res->n_mir_blocks = mir_st->n_blocks;
#line 2879 "src/proof_emit.tr"
    res->n_mir_ops = mir_st->n_ops;
#line 2880 "src/proof_emit.tr"
    res->n_mir_edge_drops = mir_st->n_edge_drops;
#line 2881 "src/proof_emit.tr"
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

