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

__attribute__((hot)) ProofEmitResult* ProofEmitResult_fail(TrStr msg) {
#line 51 "src/proof_emit.tr"
    ProofEmitResult* r = ((ProofEmitResult*)_tr_obj_alloc(sizeof(ProofEmitResult)));
#line 52 "src/proof_emit.tr"
    r->ok = false;
#line 53 "src/proof_emit.tr"
    TrStr _sfo_t19547 = r->lean;
    r->lean = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t19547);
#line 54 "src/proof_emit.tr"
    TrStr _sfo_t19548 = r->error;
    r->error = _tr_str_retain(msg);
    _tr_str_release(_sfo_t19548);
#line 55 "src/proof_emit.tr"
    r->n_fns = 0LL;
#line 56 "src/proof_emit.tr"
    r->n_stmts = 0LL;
#line 57 "src/proof_emit.tr"
    r->frame_size = 0LL;
#line 58 "src/proof_emit.tr"
    return r;
}

__attribute__((malloc,returns_nonnull,hot)) LowerCtx* LowerCtx_init(TrStr fn_name, bool is_fn, bool is_throws, List_TrStr* fn_names, List_i64* fn_param_cnt, List_i64* fn_modes, List_TrStr* cls_names, List_TrStr* cls_own_fld, List_bool* cls_has_own) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 372 "src/proof_emit.tr"
    LowerCtx* c = ((LowerCtx*)_tr_obj_alloc(sizeof(LowerCtx)));
#line 373 "src/proof_emit.tr"
    TrStr _sfo_t19549 = c->fn_name;
    c->fn_name = _tr_str_retain(fn_name);
    _tr_str_release(_sfo_t19549);
#line 374 "src/proof_emit.tr"
    c->is_fn = is_fn;
#line 375 "src/proof_emit.tr"
    c->is_throws = is_throws;
#line 376 "src/proof_emit.tr"
    { void* _cfn_t19551 = (void*)((void*)List_TrStr_new()); void* _cfo_t19551 = (void*)(c->proven_borrows); c->proven_borrows = (List_TrStr*)_cfn_t19551; _tr_ar_coll(_cfo_t19551, ({ static const _TrDropDesc _tdd_t19550 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t19550; })); }
#line 377 "src/proof_emit.tr"
    { void* _cfn_t19553 = (void*)((void*)List_TrStr_new()); void* _cfo_t19553 = (void*)(c->var_names); c->var_names = (List_TrStr*)_cfn_t19553; _tr_ar_coll(_cfo_t19553, ({ static const _TrDropDesc _tdd_t19552 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t19552; })); }
#line 378 "src/proof_emit.tr"
    { void* _cfn_t19555 = (void*)((void*)List_i64_new()); void* _cfo_t19555 = (void*)(c->var_slots); c->var_slots = (List_i64*)_cfn_t19555; _tr_ar_coll(_cfo_t19555, ({ static const _TrDropDesc _tdd_t19554 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19554; })); }
#line 379 "src/proof_emit.tr"
    { void* _cfn_t19557 = (void*)((void*)List_TrStr_new()); void* _cfo_t19557 = (void*)(c->var_cls); c->var_cls = (List_TrStr*)_cfn_t19557; _tr_ar_coll(_cfo_t19557, ({ static const _TrDropDesc _tdd_t19556 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t19556; })); }
#line 380 "src/proof_emit.tr"
    { void* _cfn_t19559 = (void*)((void*)List_i64_new()); void* _cfo_t19559 = (void*)(c->slot_state); c->slot_state = (List_i64*)_cfn_t19559; _tr_ar_coll(_cfo_t19559, ({ static const _TrDropDesc _tdd_t19558 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19558; })); }
#line 381 "src/proof_emit.tr"
    { void* _cfn_t19561 = (void*)((void*)List_i64_new()); void* _cfo_t19561 = (void*)(c->slot_lender); c->slot_lender = (List_i64*)_cfn_t19561; _tr_ar_coll(_cfo_t19561, ({ static const _TrDropDesc _tdd_t19560 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19560; })); }
#line 382 "src/proof_emit.tr"
    { void* _cfn_t19563 = (void*)((void*)List_bool_new()); void* _cfo_t19563 = (void*)(c->slot_is_tmp); c->slot_is_tmp = (List_bool*)_cfn_t19563; _tr_ar_coll(_cfo_t19563, ({ static const _TrDropDesc _tdd_t19562 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19562; })); }
#line 383 "src/proof_emit.tr"
    { void* _cfn_t19565 = (void*)((void*)List_TrStr_new()); void* _cfo_t19565 = (void*)(c->slot_owner_name); c->slot_owner_name = (List_TrStr*)_cfn_t19565; _tr_ar_coll(_cfo_t19565, ({ static const _TrDropDesc _tdd_t19564 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t19564; })); }
#line 384 "src/proof_emit.tr"
    c->next_slot = 0LL;
#line 385 "src/proof_emit.tr"
    c->max_slot = 0LL;
#line 386 "src/proof_emit.tr"
    { void* _cfn_t19567 = (void*)((void*)List_i64_new()); void* _cfo_t19567 = (void*)(c->scope_vars); c->scope_vars = (List_i64*)_cfn_t19567; _tr_ar_coll(_cfo_t19567, ({ static const _TrDropDesc _tdd_t19566 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19566; })); }
#line 387 "src/proof_emit.tr"
    { void* _cfn_t19569 = (void*)((void*)List_i64_new()); void* _cfo_t19569 = (void*)(c->loop_base_stack); c->loop_base_stack = (List_i64*)_cfn_t19569; _tr_ar_coll(_cfo_t19569, ({ static const _TrDropDesc _tdd_t19568 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19568; })); }
#line 388 "src/proof_emit.tr"
    { void* _cfn_t19571 = (void*)((void*)List_i64_new()); void* _cfo_t19571 = (void*)(c->loop_cond_slot_stack); c->loop_cond_slot_stack = (List_i64*)_cfn_t19571; _tr_ar_coll(_cfo_t19571, ({ static const _TrDropDesc _tdd_t19570 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19570; })); }
#line 389 "src/proof_emit.tr"
    { void* _cfn_t19573 = (void*)((void*)List_bool_new()); void* _cfo_t19573 = (void*)(c->loop_cond_is_tmp_stack); c->loop_cond_is_tmp_stack = (List_bool*)_cfn_t19573; _tr_ar_coll(_cfo_t19573, ({ static const _TrDropDesc _tdd_t19572 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19572; })); }
#line 390 "src/proof_emit.tr"
    { void* _cfn_t19575 = (void*)((void*)List_i64_new()); void* _cfo_t19575 = (void*)(c->loop_entry_sts); c->loop_entry_sts = (List_i64*)_cfn_t19575; _tr_ar_coll(_cfo_t19575, ({ static const _TrDropDesc _tdd_t19574 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19574; })); }
#line 391 "src/proof_emit.tr"
    c->loop_depth = 0LL;
#line 392 "src/proof_emit.tr"
    c->exited = false;
#line 393 "src/proof_emit.tr"
    c->has_store = false;
#line 394 "src/proof_emit.tr"
    c->n_stmts = 0LL;
#line 395 "src/proof_emit.tr"
    TrStr _sfo_t19576 = c->err;
    c->err = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t19576);
#line 396 "src/proof_emit.tr"
    { void* _cfn_t19578 = (void*)(((List_TrStr*)_tr_coll_retain(fn_names))); void* _cfo_t19578 = (void*)(c->fn_names); c->fn_names = (List_TrStr*)_cfn_t19578; _tr_ar_coll(_cfo_t19578, ({ static const _TrDropDesc _tdd_t19577 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t19577; })); }
#line 397 "src/proof_emit.tr"
    { void* _cfn_t19580 = (void*)(((List_i64*)_tr_coll_retain(fn_param_cnt))); void* _cfo_t19580 = (void*)(c->fn_param_cnt); c->fn_param_cnt = (List_i64*)_cfn_t19580; _tr_ar_coll(_cfo_t19580, ({ static const _TrDropDesc _tdd_t19579 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19579; })); }
#line 398 "src/proof_emit.tr"
    { void* _cfn_t19582 = (void*)(((List_i64*)_tr_coll_retain(fn_modes))); void* _cfo_t19582 = (void*)(c->fn_modes); c->fn_modes = (List_i64*)_cfn_t19582; _tr_ar_coll(_cfo_t19582, ({ static const _TrDropDesc _tdd_t19581 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19581; })); }
#line 399 "src/proof_emit.tr"
    { void* _cfn_t19584 = (void*)(((List_TrStr*)_tr_coll_retain(cls_names))); void* _cfo_t19584 = (void*)(c->cls_names); c->cls_names = (List_TrStr*)_cfn_t19584; _tr_ar_coll(_cfo_t19584, ({ static const _TrDropDesc _tdd_t19583 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t19583; })); }
#line 400 "src/proof_emit.tr"
    { void* _cfn_t19586 = (void*)(((List_TrStr*)_tr_coll_retain(cls_own_fld))); void* _cfo_t19586 = (void*)(c->cls_own_fld); c->cls_own_fld = (List_TrStr*)_cfn_t19586; _tr_ar_coll(_cfo_t19586, ({ static const _TrDropDesc _tdd_t19585 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t19585; })); }
#line 401 "src/proof_emit.tr"
    { void* _cfn_t19588 = (void*)(((List_bool*)_tr_coll_retain(cls_has_own))); void* _cfo_t19588 = (void*)(c->cls_has_own); c->cls_has_own = (List_bool*)_cfn_t19588; _tr_ar_coll(_cfo_t19588, ({ static const _TrDropDesc _tdd_t19587 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t19587; })); }
#line 402 "src/proof_emit.tr"
    return c;
}

__attribute__((hot)) void LowerCtx_fail(LowerCtx* self, TrStr msg) {
#line 405 "src/proof_emit.tr"
    if (_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))) {
#line 406 "src/proof_emit.tr"
        TrStr _sfo_t19589 = self->err;
        self->err = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((msg), (_tr_str_lit_len(" (in ", 5LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (self->fn_name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        _tr_str_release(_sfo_t19589);
    }
}

__attribute__((hot)) void LowerCtx_ensure_slot(LowerCtx* self, long long s) {
#line 409 "src/proof_emit.tr"
    while ((self->slot_state->len <= s)) {
#line 410 "src/proof_emit.tr"
        ({ __auto_type _ord_t19590 = (_ST_NONE()); List_i64_append(self->slot_state, _ord_t19590); });
#line 411 "src/proof_emit.tr"
        List_i64_append(self->slot_lender, (-1LL));
#line 412 "src/proof_emit.tr"
        List_bool_append(self->slot_is_tmp, true);
#line 413 "src/proof_emit.tr"
        List_TrStr_append(self->slot_owner_name, _tr_str_lit_len("", 0LL));
    }
#line 414 "src/proof_emit.tr"
    if (((s + 1LL) > self->max_slot)) {
#line 415 "src/proof_emit.tr"
        self->max_slot = (s + 1LL);
    }
}

__attribute__((hot)) bool LowerCtx__is_named_slot(LowerCtx* self, long long s) {
#line 418 "src/proof_emit.tr"
    long long i = 0LL;
#line 419 "src/proof_emit.tr"
    while ((i < self->var_slots->len)) {
#line 420 "src/proof_emit.tr"
        if ((List_i64_get(self->var_slots, i) == s)) {
#line 421 "src/proof_emit.tr"
            return true;
        }
#line 422 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 423 "src/proof_emit.tr"
    return false;
}

__attribute__((hot)) long long LowerCtx_alloc_tmp(LowerCtx* self) {
#line 426 "src/proof_emit.tr"
    long long i = 0LL;
#line 427 "src/proof_emit.tr"
    while ((i < self->slot_state->len)) {
#line 428 "src/proof_emit.tr"
        if (((List_bool_get(self->slot_is_tmp, i) && ({ __auto_type _ord_t19591 = (List_i64_get(self->slot_state, i)); __auto_type _wr = ((_ord_t19591 == _ST_NONE())); _wr; })) && (!LowerCtx__is_named_slot(self, i)))) {
#line 429 "src/proof_emit.tr"
            return i;
        }
#line 430 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 431 "src/proof_emit.tr"
    long long s = self->next_slot;
#line 432 "src/proof_emit.tr"
    self->next_slot = (self->next_slot + 1LL);
#line 433 "src/proof_emit.tr"
    LowerCtx_ensure_slot(self, s);
#line 434 "src/proof_emit.tr"
    List_bool_set(self->slot_is_tmp, s, true);
#line 435 "src/proof_emit.tr"
    return s;
}

__attribute__((hot)) long long LowerCtx_find_var(LowerCtx* self, TrStr name) {
#line 438 "src/proof_emit.tr"
    long long i = (self->var_names->len - 1LL);
#line 439 "src/proof_emit.tr"
    while ((i >= 0LL)) {
#line 440 "src/proof_emit.tr"
        if (({ TrStr _cmpa_t19592 = (List_TrStr_get(self->var_names, i)); TrStr _cmpb_t19593 = (name); _Bool _cmpr_t19594 = _tr_str_eqv(_cmpa_t19592, _cmpb_t19593); _tr_str_release(_cmpa_t19592); _cmpr_t19594; })) {
#line 441 "src/proof_emit.tr"
            return List_i64_get(self->var_slots, i);
        }
#line 442 "src/proof_emit.tr"
        i = (i - 1LL);
    }
#line 443 "src/proof_emit.tr"
    return (-1LL);
}

__attribute__((hot)) TrStr LowerCtx_find_var_cls(LowerCtx* self, TrStr name) {
#line 446 "src/proof_emit.tr"
    long long i = (self->var_names->len - 1LL);
#line 447 "src/proof_emit.tr"
    while ((i >= 0LL)) {
#line 448 "src/proof_emit.tr"
        if (({ TrStr _cmpa_t19595 = (List_TrStr_get(self->var_names, i)); TrStr _cmpb_t19596 = (name); _Bool _cmpr_t19597 = _tr_str_eqv(_cmpa_t19595, _cmpb_t19596); _tr_str_release(_cmpa_t19595); _cmpr_t19597; })) {
#line 449 "src/proof_emit.tr"
            return List_TrStr_get(self->var_cls, i);
        }
#line 450 "src/proof_emit.tr"
        i = (i - 1LL);
    }
#line 451 "src/proof_emit.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) long long LowerCtx_bind_var(LowerCtx* self, TrStr name, TrStr cls_name, bool is_param) {
#line 454 "src/proof_emit.tr"
    long long existing = LowerCtx_find_var(self, name);
#line 455 "src/proof_emit.tr"
    if (((existing >= 0LL) && (!is_param))) {
#line 456 "src/proof_emit.tr"
        long long vi = (self->var_names->len - 1LL);
#line 457 "src/proof_emit.tr"
        while ((vi >= 0LL)) {
#line 458 "src/proof_emit.tr"
            if (({ TrStr _cmpa_t19598 = (List_TrStr_get(self->var_names, vi)); TrStr _cmpb_t19599 = (name); _Bool _cmpr_t19600 = _tr_str_eqv(_cmpa_t19598, _cmpb_t19599); _tr_str_release(_cmpa_t19598); _cmpr_t19600; })) {
#line 459 "src/proof_emit.tr"
                List_TrStr_set(self->var_cls, vi, cls_name);
#line 460 "src/proof_emit.tr"
                return existing;
            }
#line 461 "src/proof_emit.tr"
            vi = (vi - 1LL);
        }
#line 462 "src/proof_emit.tr"
        return existing;
    }
#line 463 "src/proof_emit.tr"
    long long s = self->next_slot;
#line 464 "src/proof_emit.tr"
    self->next_slot = (self->next_slot + 1LL);
#line 465 "src/proof_emit.tr"
    LowerCtx_ensure_slot(self, s);
#line 466 "src/proof_emit.tr"
    List_bool_set(self->slot_is_tmp, s, false);
#line 467 "src/proof_emit.tr"
    List_TrStr_set(self->slot_owner_name, s, name);
#line 468 "src/proof_emit.tr"
    List_TrStr_append(self->var_names, name);
#line 469 "src/proof_emit.tr"
    List_i64_append(self->var_slots, s);
#line 470 "src/proof_emit.tr"
    List_TrStr_append(self->var_cls, cls_name);
#line 471 "src/proof_emit.tr"
    if ((!is_param)) {
#line 472 "src/proof_emit.tr"
        List_i64_append(self->scope_vars, s);
    }
#line 473 "src/proof_emit.tr"
    return s;
}

__attribute__((hot)) bool LowerCtx_has_borrow_of(LowerCtx* self, long long target_slot) {
#line 476 "src/proof_emit.tr"
    long long i = 0LL;
#line 477 "src/proof_emit.tr"
    while ((i < self->slot_state->len)) {
#line 478 "src/proof_emit.tr"
        if ((({ __auto_type _ord_t19601 = (List_i64_get(self->slot_state, i)); __auto_type _wr = ((_ord_t19601 == _ST_BOR())); _wr; }) && (List_i64_get(self->slot_lender, i) == target_slot))) {
#line 479 "src/proof_emit.tr"
            return true;
        }
#line 480 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 481 "src/proof_emit.tr"
    return false;
}

__attribute__((hot)) bool LowerCtx_has_any_local_borrow(LowerCtx* self) {
#line 484 "src/proof_emit.tr"
    long long i = 0LL;
#line 485 "src/proof_emit.tr"
    while ((i < self->slot_state->len)) {
#line 486 "src/proof_emit.tr"
        if (({ __auto_type _ord_t19602 = (List_i64_get(self->slot_state, i)); __auto_type _wr = ((_ord_t19602 == _ST_BOR())); _wr; })) {
#line 487 "src/proof_emit.tr"
            return true;
        }
#line 488 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 489 "src/proof_emit.tr"
    return false;
}

__attribute__((hot)) bool LowerCtx_is_usable(LowerCtx* self, long long s) {
#line 492 "src/proof_emit.tr"
    if (((s < 0LL) || (s >= self->slot_state->len))) {
#line 492 "src/proof_emit.tr"
        return false;
    }
#line 493 "src/proof_emit.tr"
    long long st = List_i64_get(self->slot_state, s);
#line 494 "src/proof_emit.tr"
    return (((st == _ST_OWN()) || (st == _ST_BOR())) || (st == _ST_PAR()));
}

__attribute__((hot)) void LowerCtx_emit_stmt(LowerCtx* self, List_TrStr* out, TrStr text) {
#line 497 "src/proof_emit.tr"
    List_TrStr_append(out, text);
#line 498 "src/proof_emit.tr"
    self->n_stmts = (self->n_stmts + 1LL);
}

__attribute__((hot)) void LowerCtx_close_borrows_of(LowerCtx* self, long long target_slot, List_TrStr* out, List_ptr* rest_stmts, long long rest_idx) {
#line 501 "src/proof_emit.tr"
    long long i = (self->slot_state->len - 1LL);
#line 502 "src/proof_emit.tr"
    while ((i >= 0LL)) {
#line 503 "src/proof_emit.tr"
        if ((({ __auto_type _ord_t19603 = (List_i64_get(self->slot_state, i)); __auto_type _wr = ((_ord_t19603 == _ST_BOR())); _wr; }) && (List_i64_get(self->slot_lender, i) == target_slot))) {
#line 504 "src/proof_emit.tr"
            TrStr bname = List_TrStr_get(self->slot_owner_name, i);
#line 505 "src/proof_emit.tr"
            if ((_tr_str_eqv((bname), (_tr_str_lit_len("", 0LL))) || (!_stmts_use(rest_stmts, rest_idx, bname)))) {
#line 506 "src/proof_emit.tr"
                ({ TrStr _at_t19604 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(i)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19604); _tr_str_release(_at_t19604); });
#line 507 "src/proof_emit.tr"
                ({ __auto_type _ord_t19605 = (_ST_NONE()); List_i64_set(self->slot_state, i, _ord_t19605); });
#line 508 "src/proof_emit.tr"
                List_i64_set(self->slot_lender, i, (-1LL));
            }
            _tr_str_release(bname);
        }
#line 509 "src/proof_emit.tr"
        i = (i - 1LL);
    }
}

__attribute__((hot)) void LowerCtx_close_all_borrows(LowerCtx* self, List_TrStr* out) {
#line 512 "src/proof_emit.tr"
    long long i = (self->slot_state->len - 1LL);
#line 513 "src/proof_emit.tr"
    while ((i >= 0LL)) {
#line 514 "src/proof_emit.tr"
        if (({ __auto_type _ord_t19606 = (List_i64_get(self->slot_state, i)); __auto_type _wr = ((_ord_t19606 == _ST_BOR())); _wr; })) {
#line 515 "src/proof_emit.tr"
            ({ TrStr _at_t19607 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(i)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19607); _tr_str_release(_at_t19607); });
#line 516 "src/proof_emit.tr"
            ({ __auto_type _ord_t19608 = (_ST_NONE()); List_i64_set(self->slot_state, i, _ord_t19608); });
#line 517 "src/proof_emit.tr"
            List_i64_set(self->slot_lender, i, (-1LL));
        }
#line 518 "src/proof_emit.tr"
        i = (i - 1LL);
    }
}

__attribute__((hot)) void LowerCtx_close_scope(LowerCtx* self, long long base, List_TrStr* out) {
#line 521 "src/proof_emit.tr"
    long long i = (self->scope_vars->len - 1LL);
#line 522 "src/proof_emit.tr"
    while ((i >= base)) {
#line 523 "src/proof_emit.tr"
        long long s = List_i64_get(self->scope_vars, i);
#line 524 "src/proof_emit.tr"
        if ((((s >= 0LL) && (s < self->slot_state->len)) && ({ __auto_type _ord_t19609 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19609 == _ST_BOR())); _wr; }))) {
#line 525 "src/proof_emit.tr"
            ({ TrStr _at_t19610 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19610); _tr_str_release(_at_t19610); });
#line 526 "src/proof_emit.tr"
            ({ __auto_type _ord_t19611 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19611); });
#line 527 "src/proof_emit.tr"
            List_i64_set(self->slot_lender, s, (-1LL));
        }
#line 528 "src/proof_emit.tr"
        i = (i - 1LL);
    }
#line 529 "src/proof_emit.tr"
    long long j = (self->scope_vars->len - 1LL);
#line 530 "src/proof_emit.tr"
    while ((j >= base)) {
#line 531 "src/proof_emit.tr"
        long long s = List_i64_get(self->scope_vars, j);
#line 532 "src/proof_emit.tr"
        if (((s >= 0LL) && (s < self->slot_state->len))) {
#line 533 "src/proof_emit.tr"
            long long st = List_i64_get(self->slot_state, s);
#line 534 "src/proof_emit.tr"
            if ((st == _ST_OWN())) {
#line 535 "src/proof_emit.tr"
                ({ TrStr _at_t19612 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19612); _tr_str_release(_at_t19612); });
#line 536 "src/proof_emit.tr"
                ({ __auto_type _ord_t19613 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19613); });
            } else if ((st == _ST_MAY())) {
#line 538 "src/proof_emit.tr"
                ({ TrStr _at_t19614 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dropf ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19614); _tr_str_release(_at_t19614); });
#line 539 "src/proof_emit.tr"
                ({ __auto_type _ord_t19615 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19615); });
            }
        }
#line 540 "src/proof_emit.tr"
        j = (j - 1LL);
    }
#line 541 "src/proof_emit.tr"
    while ((self->scope_vars->len > base)) {
#line 542 "src/proof_emit.tr"
        List_i64_pop(self->scope_vars);
    }
}

__attribute__((hot)) List_i64* LowerCtx_snap_states(LowerCtx* self) {
#line 545 "src/proof_emit.tr"
    List_i64* v = (void*)List_i64_new();
#line 546 "src/proof_emit.tr"
    long long i = 0LL;
#line 547 "src/proof_emit.tr"
    while ((i < self->slot_state->len)) {
#line 548 "src/proof_emit.tr"
        List_i64_append(v, List_i64_get(self->slot_state, i));
#line 549 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 550 "src/proof_emit.tr"
    return v;
}

__attribute__((hot)) List_i64* LowerCtx_snap_lenders(LowerCtx* self) {
#line 553 "src/proof_emit.tr"
    List_i64* v = (void*)List_i64_new();
#line 554 "src/proof_emit.tr"
    long long i = 0LL;
#line 555 "src/proof_emit.tr"
    while ((i < self->slot_lender->len)) {
#line 556 "src/proof_emit.tr"
        List_i64_append(v, List_i64_get(self->slot_lender, i));
#line 557 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 558 "src/proof_emit.tr"
    return v;
}

__attribute__((hot)) void LowerCtx_restore_snap(LowerCtx* self, List_i64* sts, List_i64* lnds) {
#line 561 "src/proof_emit.tr"
    long long i = 0LL;
#line 562 "src/proof_emit.tr"
    while ((i < self->slot_state->len)) {
#line 563 "src/proof_emit.tr"
        if ((i < sts->len)) {
#line 564 "src/proof_emit.tr"
            ({ __auto_type _ord_t19616 = (List_i64_get(sts, i)); List_i64_set(self->slot_state, i, _ord_t19616); });
#line 565 "src/proof_emit.tr"
            ({ __auto_type _ord_t19617 = (List_i64_get(lnds, i)); List_i64_set(self->slot_lender, i, _ord_t19617); });
        } else {
#line 567 "src/proof_emit.tr"
            ({ __auto_type _ord_t19618 = (_ST_NONE()); List_i64_set(self->slot_state, i, _ord_t19618); });
#line 568 "src/proof_emit.tr"
            List_i64_set(self->slot_lender, i, (-1LL));
        }
#line 569 "src/proof_emit.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) long long LowerCtx_find_cls(LowerCtx* self, TrStr nm) {
#line 572 "src/proof_emit.tr"
    return _find_str(self->cls_names, nm);
}

__attribute__((hot)) void LowerCtx_drop_if_tmp(LowerCtx* self, long long s, bool is_tmp, List_TrStr* out) {
#line 575 "src/proof_emit.tr"
    if (((is_tmp && (s >= 0LL)) && (s < self->slot_state->len))) {
#line 576 "src/proof_emit.tr"
        if (({ __auto_type _ord_t19619 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19619 == _ST_OWN())); _wr; })) {
#line 577 "src/proof_emit.tr"
            ({ TrStr _at_t19620 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19620); _tr_str_release(_at_t19620); });
#line 578 "src/proof_emit.tr"
            ({ __auto_type _ord_t19621 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19621); });
        } else if (({ __auto_type _ord_t19622 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19622 == _ST_BOR())); _wr; })) {
#line 580 "src/proof_emit.tr"
            ({ TrStr _at_t19623 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19623); _tr_str_release(_at_t19623); });
#line 581 "src/proof_emit.tr"
            ({ __auto_type _ord_t19624 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19624); });
#line 582 "src/proof_emit.tr"
            List_i64_set(self->slot_lender, s, (-1LL));
        }
    }
}

__attribute__((hot)) TrStr LowerCtx_resolve_obj_cls(LowerCtx* self, HirExpr* obj) {
#line 585 "src/proof_emit.tr"
    if ((((unsigned long long)(obj)) == ((unsigned long long)(0LL)))) {
#line 585 "src/proof_emit.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 586 "src/proof_emit.tr"
    __auto_type _t19625 = _TR_PTR_DEREF(obj);
    if (_t19625.tag == HirExpr_EIdent) {
        __auto_type nm = _t19625.data.EIdent.name;
__auto_type ty = _t19625.data.EIdent.ty;
#line 588 "src/proof_emit.tr"
        if ((!_tr_str_eqv((ty->name), (_tr_str_lit_len("", 0LL))))) {
#line 588 "src/proof_emit.tr"
            TrStr _trret3318 = _tr_str_retain(ty->name);
            return _trret3318;
        }
#line 589 "src/proof_emit.tr"
        TrStr _trret3319 = LowerCtx_find_var_cls(self, nm);
        return _trret3319;
    } else if (1) {
        __auto_type _ = _t19625;
#line 591 "src/proof_emit.tr"
        return _expr_cls_name(obj);
    }
}

__attribute__((hot)) void LowerCtx_emit_read_uses(LowerCtx* self, HirExpr* e, List_TrStr* out) {
#line 594 "src/proof_emit.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 594 "src/proof_emit.tr"
        return;
    }
#line 595 "src/proof_emit.tr"
    __auto_type _t19626 = _TR_PTR_DEREF(e);
    if (_t19626.tag == HirExpr_ELitInt) {
        /* pass */
    } else if (_t19626.tag == HirExpr_ELitBool) {
        /* pass */
    } else if (_t19626.tag == HirExpr_ELitChar) {
        /* pass */
    } else if (_t19626.tag == HirExpr_ELitNone) {
        __auto_type _ = _t19626.data.ELitNone.ty;
        /* pass */
    } else if (_t19626.tag == HirExpr_ELitStr) {
        /* pass */
    } else if (_t19626.tag == HirExpr_ERawStr) {
        /* pass */
    } else if (_t19626.tag == HirExpr_EIdent) {
        __auto_type nm = _t19626.data.EIdent.name;
#line 603 "src/proof_emit.tr"
        long long s = LowerCtx_find_var(self, nm);
#line 604 "src/proof_emit.tr"
        if ((s < 0LL)) {
#line 605 "src/proof_emit.tr"
            ({ TrStr _at_t19627 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unknown variable '", 18LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19627); _tr_str_release(_at_t19627); });
#line 606 "src/proof_emit.tr"
            return;
        }
#line 607 "src/proof_emit.tr"
        if ((!LowerCtx_is_usable(self, s))) {
#line 608 "src/proof_emit.tr"
            ({ TrStr _at_t19628 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("use of moved/uninitialized variable '", 37LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19628); _tr_str_release(_at_t19628); });
#line 609 "src/proof_emit.tr"
            return;
        }
#line 610 "src/proof_emit.tr"
        long long t = LowerCtx_alloc_tmp(self);
#line 611 "src/proof_emit.tr"
        ({ __auto_type _ord_t19629 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dup ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19630 = (({ TrStr _tr_cl = (_ord_t19629); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19630); _tr_str_release(_at_t19630); });
#line 612 "src/proof_emit.tr"
        ({ TrStr _at_t19631 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19631); _tr_str_release(_at_t19631); });
    } else if (_t19626.tag == HirExpr_EBinOp) {
        __auto_type l = _t19626.data.EBinOp.left;
__auto_type r = _t19626.data.EBinOp.right;
#line 614 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, l, out);
#line 615 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, r, out);
    } else if (_t19626.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t19626.data.EUnaryOp.expr;
#line 617 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, x, out);
    } else if (_t19626.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t19626.data.EPropAccess.obj;
__auto_type prop = _t19626.data.EPropAccess.prop;
#line 619 "src/proof_emit.tr"
        TrStr cls_nm = LowerCtx_resolve_obj_cls(self, obj);
#line 620 "src/proof_emit.tr"
        long long ci = LowerCtx_find_cls(self, cls_nm);
#line 621 "src/proof_emit.tr"
        if (((ci >= 0LL) && ({ TrStr _cmpa_t19632 = (List_TrStr_get(self->cls_own_fld, ci)); TrStr _cmpb_t19633 = (prop); _Bool _cmpr_t19634 = _tr_str_eqv(_cmpa_t19632, _cmpb_t19633); _tr_str_release(_cmpa_t19632); _cmpr_t19634; }))) {
#line 622 "src/proof_emit.tr"
            long long os = ({ List_ptr* _act_t19636 = ((void*)List_ptr_new()); __auto_type _wr = (LowerCtx_eval_expr_into_new(self, obj, out, _act_t19636, 0LL, false)); _tr_drop_val((void*)_act_t19636, ({ static const _TrDropDesc _tdd_t19637 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t19637; })); _wr; });
#line 623 "src/proof_emit.tr"
            if (((os >= 0LL) && _tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 624 "src/proof_emit.tr"
                long long t = LowerCtx_alloc_tmp(self);
#line 625 "src/proof_emit.tr"
                ({ __auto_type _ord_t19638 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("load ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19639 = (({ TrStr _tr_cl = (_ord_t19638); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(os)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19639); _tr_str_release(_at_t19639); });
#line 626 "src/proof_emit.tr"
                ({ TrStr _at_t19640 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19640); _tr_str_release(_at_t19640); });
#line 627 "src/proof_emit.tr"
                LowerCtx_drop_if_tmp(self, os, true, out);
            }
        } else {
#line 629 "src/proof_emit.tr"
            LowerCtx_emit_read_uses(self, obj, out);
        }
        _tr_str_release(cls_nm);
    } else if (_t19626.tag == HirExpr_ECall) {
        __auto_type callee = _t19626.data.ECall.callee;
__auto_type args = _t19626.data.ECall.args;
#line 631 "src/proof_emit.tr"
        __auto_type _t19641 = _TR_PTR_DEREF(callee);
        if (_t19641.tag == HirExpr_EIdent) {
            __auto_type cn = _t19641.data.EIdent.name;
#line 633 "src/proof_emit.tr"
            if ((_tr_str_eqv((cn), (_tr_str_lit_len("_tr_move_from", 13LL))) && (args->len == 1LL))) {
#line 634 "src/proof_emit.tr"
                LowerCtx_emit_read_uses(self, ((HirExpr*)List_ptr_get(args, 0LL)), out);
#line 635 "src/proof_emit.tr"
                return;
            }
#line 636 "src/proof_emit.tr"
            if (((LowerCtx_find_cls(self, cn) >= 0LL) && (args->len == 0LL))) {
#line 637 "src/proof_emit.tr"
                return;
            }
#line 638 "src/proof_emit.tr"
            long long t = LowerCtx_alloc_tmp(self);
#line 639 "src/proof_emit.tr"
            if (({ List_ptr* _act_t19643 = ((void*)List_ptr_new()); __auto_type _wr = (LowerCtx_lower_call_into(self, t, cn, args, out, _act_t19643, 0LL)); _tr_drop_val((void*)_act_t19643, ({ static const _TrDropDesc _tdd_t19644 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t19644; })); _wr; })) {
#line 640 "src/proof_emit.tr"
                ({ TrStr _at_t19645 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19645); _tr_str_release(_at_t19645); });
#line 641 "src/proof_emit.tr"
                ({ __auto_type _ord_t19646 = (_ST_NONE()); List_i64_set(self->slot_state, t, _ord_t19646); });
            }
        } else if (1) {
            __auto_type _ = _t19641;
#line 643 "src/proof_emit.tr"
            LowerCtx_fail(self, _tr_str_lit_len("indirect/higher-order call is outside Tauraro.Core", 50LL));
        }
    } else if (_t19626.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t19626.data.EMethodCall.obj;
__auto_type m = _t19626.data.EMethodCall.method;
__auto_type args = _t19626.data.EMethodCall.args;
#line 645 "src/proof_emit.tr"
        if ((((_tr_str_eqv((m), (_tr_str_lit_len("len", 3LL))) || _tr_str_eqv((m), (_tr_str_lit_len("to_str", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("to_string", 9LL)))) && (args->len == 0LL))) {
#line 646 "src/proof_emit.tr"
            LowerCtx_emit_read_uses(self, obj, out);
        } else {
#line 648 "src/proof_emit.tr"
            ({ TrStr _at_t19647 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("method call '.", 14LL)), (m))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("()' is outside Tauraro.Core", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19647); _tr_str_release(_at_t19647); });
        }
    } else if (_t19626.tag == HirExpr_ECast) {
        __auto_type x = _t19626.data.ECast.expr;
#line 650 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, x, out);
    } else if (1) {
        __auto_type _ = _t19626;
#line 652 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("expression form is outside Tauraro.Core", 39LL));
    }
}

__attribute__((hot)) long long LowerCtx_eval_expr_into_new(LowerCtx* self, HirExpr* e, List_TrStr* out, List_ptr* rest_stmts, long long rest_idx, bool allow_borrow_tmp) {
#line 655 "src/proof_emit.tr"
    long long t = LowerCtx_alloc_tmp(self);
#line 656 "src/proof_emit.tr"
    if (LowerCtx_lower_expr_into(self, t, e, false, out, rest_stmts, rest_idx, allow_borrow_tmp)) {
#line 657 "src/proof_emit.tr"
        return t;
    }
#line 658 "src/proof_emit.tr"
    return (-1LL);
}

__attribute__((hot)) bool LowerCtx_lower_call_into(LowerCtx* self, long long dst, TrStr cn, List_ptr* args, List_TrStr* out, List_ptr* rest_stmts, long long rest_idx) {
#line 661 "src/proof_emit.tr"
    if ((_tr_str_eqv((cn), (_tr_str_lit_len("_tr_move_from", 13LL))) && (args->len == 1LL))) {
#line 662 "src/proof_emit.tr"
        return LowerCtx_lower_expr_into(self, dst, ((HirExpr*)List_ptr_get(args, 0LL)), false, out, rest_stmts, rest_idx, false);
    }
#line 663 "src/proof_emit.tr"
    long long ci = LowerCtx_find_cls(self, cn);
#line 664 "src/proof_emit.tr"
    if ((ci >= 0LL)) {
#line 665 "src/proof_emit.tr"
        if ((args->len != 0LL)) {
#line 666 "src/proof_emit.tr"
            ({ TrStr _at_t19648 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("class constructor '", 19LL)), (cn))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("(...)' with arguments is outside Tauraro.Core (use ", 51LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("() and assign fields)", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19648); _tr_str_release(_at_t19648); });
#line 667 "src/proof_emit.tr"
            return false;
        }
#line 668 "src/proof_emit.tr"
        ({ TrStr _at_t19649 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19649); _tr_str_release(_at_t19649); });
#line 669 "src/proof_emit.tr"
        ({ __auto_type _ord_t19650 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19650); });
#line 670 "src/proof_emit.tr"
        return true;
    }
#line 671 "src/proof_emit.tr"
    long long fid = _find_str(self->fn_names, cn);
#line 672 "src/proof_emit.tr"
    if ((fid < 0LL)) {
#line 673 "src/proof_emit.tr"
        ({ TrStr _at_t19651 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("call to unknown/external function '", 35LL)), (cn))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19651); _tr_str_release(_at_t19651); });
#line 674 "src/proof_emit.tr"
        return false;
    }
#line 675 "src/proof_emit.tr"
    if (({ __auto_type _ord_t19652 = (args->len); __auto_type _wr = ((_ord_t19652 != List_i64_get(self->fn_param_cnt, fid))); _wr; })) {
#line 676 "src/proof_emit.tr"
        ({ TrStr _at_t19653 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("arity mismatch calling '", 24LL)), (cn))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19653); _tr_str_release(_at_t19653); });
#line 677 "src/proof_emit.tr"
        return false;
    }
#line 678 "src/proof_emit.tr"
    long long prev_dst_st = List_i64_get(self->slot_state, dst);
#line 679 "src/proof_emit.tr"
    ({ __auto_type _ord_t19654 = (_ST_RES()); List_i64_set(self->slot_state, dst, _ord_t19654); });
#line 680 "src/proof_emit.tr"
    List_i64* arg_slots = (void*)List_i64_new();
#line 681 "src/proof_emit.tr"
    List_bool* arg_tmps = (void*)List_bool_new();
#line 682 "src/proof_emit.tr"
    long long i = 0LL;
#line 683 "src/proof_emit.tr"
    while ((i < args->len)) {
#line 684 "src/proof_emit.tr"
        long long mode = List_i64_get(self->fn_modes, ((fid * 64LL) + i));
#line 685 "src/proof_emit.tr"
        HirExpr* ae = ((HirExpr*)List_ptr_get(args, i));
#line 686 "src/proof_emit.tr"
        long long slot = (-1LL);
#line 687 "src/proof_emit.tr"
        bool is_tmp = false;
#line 688 "src/proof_emit.tr"
        __auto_type _t19657 = _TR_PTR_DEREF(ae);
        if (_t19657.tag == HirExpr_EIdent) {
            __auto_type an = _t19657.data.EIdent.name;
__auto_type is_mv = _t19657.data.EIdent.is_move;
#line 690 "src/proof_emit.tr"
            long long s = LowerCtx_find_var(self, an);
#line 691 "src/proof_emit.tr"
            if ((s < 0LL)) {
#line 692 "src/proof_emit.tr"
                ({ TrStr _at_t19658 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unknown variable '", 18LL)), (an))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in call to '", 14LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19658); _tr_str_release(_at_t19658); });
#line 693 "src/proof_emit.tr"
                List_i64_free(arg_slots);
                List_bool_free(arg_tmps);
                return false;
            }
#line 694 "src/proof_emit.tr"
            if ((mode == _MODE_MOV())) {
#line 695 "src/proof_emit.tr"
                bool dup_in_args = false;
#line 696 "src/proof_emit.tr"
                long long k = 0LL;
#line 697 "src/proof_emit.tr"
                while ((k < args->len)) {
#line 698 "src/proof_emit.tr"
                    if (((k != i) && _expr_uses(((HirExpr*)List_ptr_get(args, k)), an))) {
#line 699 "src/proof_emit.tr"
                        dup_in_args = true;
                    }
#line 700 "src/proof_emit.tr"
                    k = (k + 1LL);
                }
#line 701 "src/proof_emit.tr"
                bool later_used = ((self->loop_depth > 0LL) || _stmts_use(rest_stmts, rest_idx, an));
#line 702 "src/proof_emit.tr"
                if (((({ __auto_type _ord_t19659 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19659 == _ST_OWN())); _wr; }) && (!dup_in_args)) && (is_mv || (!later_used)))) {
#line 703 "src/proof_emit.tr"
                    LowerCtx_close_borrows_of(self, s, out, rest_stmts, rest_idx);
                }
#line 704 "src/proof_emit.tr"
                if ((((({ __auto_type _ord_t19660 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19660 == _ST_OWN())); _wr; }) && (!LowerCtx_has_borrow_of(self, s))) && (!dup_in_args)) && (is_mv || (!later_used)))) {
#line 705 "src/proof_emit.tr"
                    slot = s;
#line 706 "src/proof_emit.tr"
                    is_tmp = false;
                } else {
#line 708 "src/proof_emit.tr"
                    if ((!LowerCtx_is_usable(self, s))) {
#line 709 "src/proof_emit.tr"
                        ({ TrStr _at_t19661 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("use of moved/uninitialized variable '", 37LL)), (an))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in call to '", 14LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19661); _tr_str_release(_at_t19661); });
#line 710 "src/proof_emit.tr"
                        List_i64_free(arg_slots);
                        List_bool_free(arg_tmps);
                        return false;
                    }
#line 711 "src/proof_emit.tr"
                    long long t = LowerCtx_alloc_tmp(self);
#line 712 "src/proof_emit.tr"
                    ({ __auto_type _ord_t19662 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dup ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19663 = (({ TrStr _tr_cl = (_ord_t19662); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19663); _tr_str_release(_at_t19663); });
#line 713 "src/proof_emit.tr"
                    ({ __auto_type _ord_t19664 = (_ST_OWN()); List_i64_set(self->slot_state, t, _ord_t19664); });
#line 714 "src/proof_emit.tr"
                    slot = t;
#line 715 "src/proof_emit.tr"
                    is_tmp = true;
                }
            } else {
#line 717 "src/proof_emit.tr"
                if ((!LowerCtx_is_usable(self, s))) {
#line 718 "src/proof_emit.tr"
                    ({ TrStr _at_t19665 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("use of moved/uninitialized variable '", 37LL)), (an))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in call to '", 14LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19665); _tr_str_release(_at_t19665); });
#line 719 "src/proof_emit.tr"
                    List_i64_free(arg_slots);
                    List_bool_free(arg_tmps);
                    return false;
                }
#line 720 "src/proof_emit.tr"
                bool will_move = false;
#line 721 "src/proof_emit.tr"
                long long k = (i + 1LL);
#line 722 "src/proof_emit.tr"
                while ((k < args->len)) {
#line 723 "src/proof_emit.tr"
                    if (({ __auto_type _ord_t19666 = (List_i64_get(self->fn_modes, ((fid * 64LL) + k))); __auto_type _wr = ((_ord_t19666 == _MODE_MOV())); _wr; })) {
#line 724 "src/proof_emit.tr"
                        __auto_type _t19667 = _TR_PTR_DEREF(((HirExpr*)List_ptr_get(args, k)));
                        if (_t19667.tag == HirExpr_EIdent) {
                            __auto_type kn = _t19667.data.EIdent.name;
#line 726 "src/proof_emit.tr"
                            long long ks = LowerCtx_find_var(self, kn);
#line 727 "src/proof_emit.tr"
                            if ((ks == s)) {
#line 728 "src/proof_emit.tr"
                                will_move = true;
                            }
#line 729 "src/proof_emit.tr"
                            if ((({ __auto_type _ord_t19668 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19668 == _ST_BOR())); _wr; }) && (List_i64_get(self->slot_lender, s) == ks))) {
#line 730 "src/proof_emit.tr"
                                will_move = true;
                            }
                        } else if (1) {
                            __auto_type _ = _t19667;
                            /* pass */
                        }
                    }
#line 732 "src/proof_emit.tr"
                    k = (k + 1LL);
                }
#line 733 "src/proof_emit.tr"
                if (will_move) {
#line 734 "src/proof_emit.tr"
                    long long t = LowerCtx_alloc_tmp(self);
#line 735 "src/proof_emit.tr"
                    ({ __auto_type _ord_t19669 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dup ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19670 = (({ TrStr _tr_cl = (_ord_t19669); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19670); _tr_str_release(_at_t19670); });
#line 736 "src/proof_emit.tr"
                    ({ __auto_type _ord_t19671 = (_ST_OWN()); List_i64_set(self->slot_state, t, _ord_t19671); });
#line 737 "src/proof_emit.tr"
                    slot = t;
#line 738 "src/proof_emit.tr"
                    is_tmp = true;
                } else {
#line 740 "src/proof_emit.tr"
                    slot = s;
#line 741 "src/proof_emit.tr"
                    is_tmp = false;
                }
            }
        } else if (1) {
            __auto_type _ = _t19657;
#line 743 "src/proof_emit.tr"
            slot = LowerCtx_eval_expr_into_new(self, ae, out, rest_stmts, rest_idx, false);
#line 744 "src/proof_emit.tr"
            if (((slot < 0LL) || (!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))))) {
#line 745 "src/proof_emit.tr"
                List_i64_free(arg_slots);
                List_bool_free(arg_tmps);
                return false;
            }
#line 746 "src/proof_emit.tr"
            is_tmp = true;
        }
#line 747 "src/proof_emit.tr"
        List_i64_append(arg_slots, slot);
#line 748 "src/proof_emit.tr"
        List_bool_append(arg_tmps, is_tmp);
#line 749 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 750 "src/proof_emit.tr"
    List_i64_set(self->slot_state, dst, prev_dst_st);
#line 751 "src/proof_emit.tr"
    StringBuilder* sb = StringBuilder_init(64LL);
#line 752 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("call ", 5LL));
#line 753 "src/proof_emit.tr"
    ({ TrStr _sbt_t19672 = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); StringBuilder_append(sb, _sbt_t19672); _tr_str_release(_sbt_t19672); });
#line 754 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len(" ", 1LL));
#line 755 "src/proof_emit.tr"
    ({ TrStr _sbt_t19673 = (_tr_str_wrap(_tr_int_to_str((long long)(fid)))); StringBuilder_append(sb, _sbt_t19673); _tr_str_release(_sbt_t19673); });
#line 756 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len(" [", 2LL));
#line 757 "src/proof_emit.tr"
    long long ai = 0LL;
#line 758 "src/proof_emit.tr"
    while ((ai < arg_slots->len)) {
#line 759 "src/proof_emit.tr"
        if ((ai > 0LL)) {
#line 759 "src/proof_emit.tr"
            StringBuilder_append(sb, _tr_str_lit_len(", ", 2LL));
        }
#line 760 "src/proof_emit.tr"
        ({ TrStr _sbt_t19674 = (_tr_str_wrap(_tr_int_to_str((long long)(List_i64_get(arg_slots, ai))))); StringBuilder_append(sb, _sbt_t19674); _tr_str_release(_sbt_t19674); });
#line 761 "src/proof_emit.tr"
        ai = (ai + 1LL);
    }
#line 762 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 763 "src/proof_emit.tr"
    ({ StringObj* _uf_t19675 = (StringBuilder_to_string(sb)); TrStr _at_t19676 = (StringObj_as_str(_uf_t19675)); LowerCtx_emit_stmt(self, out, _at_t19676); _tr_str_release(_at_t19676); { if (_uf_t19675) { if (_uf_t19675->data) _tr_free(_uf_t19675->data); _tr_free(_uf_t19675); } } });
#line 764 "src/proof_emit.tr"
    long long ui = 0LL;
#line 765 "src/proof_emit.tr"
    while ((ui < args->len)) {
#line 766 "src/proof_emit.tr"
        long long mode = List_i64_get(self->fn_modes, ((fid * 64LL) + ui));
#line 767 "src/proof_emit.tr"
        long long s = List_i64_get(arg_slots, ui);
#line 768 "src/proof_emit.tr"
        if ((mode == _MODE_MOV())) {
#line 769 "src/proof_emit.tr"
            ({ __auto_type _ord_t19677 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19677); });
        }
#line 770 "src/proof_emit.tr"
        ui = (ui + 1LL);
    }
#line 771 "src/proof_emit.tr"
    long long di = (args->len - 1LL);
#line 772 "src/proof_emit.tr"
    while ((di >= 0LL)) {
#line 773 "src/proof_emit.tr"
        if (List_bool_get(arg_tmps, di)) {
#line 774 "src/proof_emit.tr"
            long long s = List_i64_get(arg_slots, di);
#line 775 "src/proof_emit.tr"
            if (({ __auto_type _ord_t19678 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19678 == _ST_OWN())); _wr; })) {
#line 776 "src/proof_emit.tr"
                ({ TrStr _at_t19679 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19679); _tr_str_release(_at_t19679); });
#line 777 "src/proof_emit.tr"
                ({ __auto_type _ord_t19680 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19680); });
            }
        }
#line 778 "src/proof_emit.tr"
        di = (di - 1LL);
    }
#line 779 "src/proof_emit.tr"
    ({ __auto_type _ord_t19681 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19681); });
#line 780 "src/proof_emit.tr"
    List_i64_free(arg_slots);
    List_bool_free(arg_tmps);
    StringBuilder__tr_fn_free(sb);
    return true;
}

__attribute__((hot)) bool LowerCtx_lower_expr_into(LowerCtx* self, long long dst, HirExpr* e, bool want_borrow, List_TrStr* out, List_ptr* rest_stmts, long long rest_idx, bool allow_borrow_tmp) {
#line 783 "src/proof_emit.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 784 "src/proof_emit.tr"
        ({ TrStr _at_t19682 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19682); _tr_str_release(_at_t19682); });
#line 785 "src/proof_emit.tr"
        ({ __auto_type _ord_t19683 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19683); });
#line 786 "src/proof_emit.tr"
        return true;
    }
#line 787 "src/proof_emit.tr"
    __auto_type _t19684 = _TR_PTR_DEREF(e);
    if (_t19684.tag == HirExpr_ELitInt) {
        __auto_type v = _t19684.data.ELitInt.val;
#line 789 "src/proof_emit.tr"
        long long nv = v;
#line 790 "src/proof_emit.tr"
        if ((nv < 0LL)) {
#line 790 "src/proof_emit.tr"
            nv = 0LL;
        }
#line 791 "src/proof_emit.tr"
        ({ __auto_type _ord_t19685 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19686 = (({ TrStr _tr_cl = (_ord_t19685); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(nv)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19686); _tr_str_release(_at_t19686); });
#line 792 "src/proof_emit.tr"
        ({ __auto_type _ord_t19687 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19687); });
#line 793 "src/proof_emit.tr"
        return true;
    } else if (_t19684.tag == HirExpr_ELitBool) {
        __auto_type b = _t19684.data.ELitBool.val;
#line 795 "src/proof_emit.tr"
        long long bv = ((b) ? (({
#line 795 "src/proof_emit.tr"
__auto_type _dores = (1LL);
_dores;
})) : (({
#line 795 "src/proof_emit.tr"
__auto_type _dores = (0LL);
_dores;
})));
#line 796 "src/proof_emit.tr"
        ({ __auto_type _ord_t19688 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19689 = (({ TrStr _tr_cl = (_ord_t19688); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bv)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19689); _tr_str_release(_at_t19689); });
#line 797 "src/proof_emit.tr"
        ({ __auto_type _ord_t19690 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19690); });
#line 798 "src/proof_emit.tr"
        return true;
    } else if (_t19684.tag == HirExpr_ELitChar) {
        __auto_type ch = _t19684.data.ELitChar.val;
#line 800 "src/proof_emit.tr"
        long long cv = ch;
#line 801 "src/proof_emit.tr"
        if ((cv < 0LL)) {
#line 801 "src/proof_emit.tr"
            cv = 0LL;
        }
#line 802 "src/proof_emit.tr"
        ({ __auto_type _ord_t19691 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19692 = (({ TrStr _tr_cl = (_ord_t19691); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cv)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19692); _tr_str_release(_at_t19692); });
#line 803 "src/proof_emit.tr"
        ({ __auto_type _ord_t19693 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19693); });
#line 804 "src/proof_emit.tr"
        return true;
    } else if (_t19684.tag == HirExpr_ELitNone) {
        __auto_type _ = _t19684.data.ELitNone.ty;
#line 806 "src/proof_emit.tr"
        ({ TrStr _at_t19694 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19694); _tr_str_release(_at_t19694); });
#line 807 "src/proof_emit.tr"
        ({ __auto_type _ord_t19695 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19695); });
#line 808 "src/proof_emit.tr"
        return true;
    } else if (_t19684.tag == HirExpr_ELitStr) {
        __auto_type blen = _t19684.data.ELitStr.blen;
#line 810 "src/proof_emit.tr"
        ({ __auto_type _ord_t19696 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19697 = (({ TrStr _tr_cl = (_ord_t19696); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(blen)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19697); _tr_str_release(_at_t19697); });
#line 811 "src/proof_emit.tr"
        ({ __auto_type _ord_t19698 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19698); });
#line 812 "src/proof_emit.tr"
        return true;
    } else if (_t19684.tag == HirExpr_ERawStr) {
        __auto_type blen = _t19684.data.ERawStr.blen;
#line 814 "src/proof_emit.tr"
        ({ __auto_type _ord_t19699 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19700 = (({ TrStr _tr_cl = (_ord_t19699); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(blen)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19700); _tr_str_release(_at_t19700); });
#line 815 "src/proof_emit.tr"
        ({ __auto_type _ord_t19701 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19701); });
#line 816 "src/proof_emit.tr"
        return true;
    } else if (_t19684.tag == HirExpr_EIdent) {
        __auto_type nm = _t19684.data.EIdent.name;
__auto_type is_mv = _t19684.data.EIdent.is_move;
#line 818 "src/proof_emit.tr"
        long long s = LowerCtx_find_var(self, nm);
#line 819 "src/proof_emit.tr"
        if ((s < 0LL)) {
#line 820 "src/proof_emit.tr"
            ({ TrStr _at_t19702 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unknown variable '", 18LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19702); _tr_str_release(_at_t19702); });
#line 821 "src/proof_emit.tr"
            return false;
        }
#line 822 "src/proof_emit.tr"
        if ((!LowerCtx_is_usable(self, s))) {
#line 823 "src/proof_emit.tr"
            ({ TrStr _at_t19703 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("use of moved/uninitialized variable '", 37LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19703); _tr_str_release(_at_t19703); });
#line 824 "src/proof_emit.tr"
            return false;
        }
#line 825 "src/proof_emit.tr"
        if (((want_borrow && ({ __auto_type _ord_t19704 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19704 == _ST_OWN())); _wr; })) && (s != dst))) {
#line 826 "src/proof_emit.tr"
            ({ __auto_type _ord_t19705 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("borrow ", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19706 = (({ TrStr _tr_cl = (_ord_t19705); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19706); _tr_str_release(_at_t19706); });
#line 827 "src/proof_emit.tr"
            ({ __auto_type _ord_t19707 = (_ST_BOR()); List_i64_set(self->slot_state, dst, _ord_t19707); });
#line 828 "src/proof_emit.tr"
            List_i64_set(self->slot_lender, dst, s);
#line 829 "src/proof_emit.tr"
            return true;
        }
#line 830 "src/proof_emit.tr"
        if (((is_mv && (s != dst)) && ({ __auto_type _ord_t19708 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19708 == _ST_OWN())); _wr; }))) {
#line 831 "src/proof_emit.tr"
            LowerCtx_close_borrows_of(self, s, out, rest_stmts, rest_idx);
#line 832 "src/proof_emit.tr"
            if ((!LowerCtx_has_borrow_of(self, s))) {
#line 833 "src/proof_emit.tr"
                ({ __auto_type _ord_t19709 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("mov ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19710 = (({ TrStr _tr_cl = (_ord_t19709); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19710); _tr_str_release(_at_t19710); });
#line 834 "src/proof_emit.tr"
                ({ __auto_type _ord_t19711 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19711); });
#line 835 "src/proof_emit.tr"
                ({ __auto_type _ord_t19712 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19712); });
#line 836 "src/proof_emit.tr"
                return true;
            }
        }
#line 837 "src/proof_emit.tr"
        if (((((s != dst) && ({ __auto_type _ord_t19713 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19713 == _ST_OWN())); _wr; })) && (self->loop_depth == 0LL)) && (!_stmts_use(rest_stmts, rest_idx, nm)))) {
#line 838 "src/proof_emit.tr"
            LowerCtx_close_borrows_of(self, s, out, rest_stmts, rest_idx);
#line 839 "src/proof_emit.tr"
            if ((!LowerCtx_has_borrow_of(self, s))) {
#line 840 "src/proof_emit.tr"
                ({ __auto_type _ord_t19714 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("mov ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19715 = (({ TrStr _tr_cl = (_ord_t19714); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19715); _tr_str_release(_at_t19715); });
#line 841 "src/proof_emit.tr"
                ({ __auto_type _ord_t19716 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19716); });
#line 842 "src/proof_emit.tr"
                ({ __auto_type _ord_t19717 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19717); });
#line 843 "src/proof_emit.tr"
                return true;
            }
        }
#line 844 "src/proof_emit.tr"
        ({ __auto_type _ord_t19718 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dup ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19719 = (({ TrStr _tr_cl = (_ord_t19718); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19719); _tr_str_release(_at_t19719); });
#line 845 "src/proof_emit.tr"
        ({ __auto_type _ord_t19720 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19720); });
#line 846 "src/proof_emit.tr"
        return true;
    } else if (_t19684.tag == HirExpr_EBinOp) {
        __auto_type l = _t19684.data.EBinOp.left;
__auto_type r = _t19684.data.EBinOp.right;
#line 848 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, l, out);
#line 849 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, r, out);
#line 850 "src/proof_emit.tr"
        if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 850 "src/proof_emit.tr"
            return false;
        }
#line 851 "src/proof_emit.tr"
        ({ TrStr _at_t19721 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19721); _tr_str_release(_at_t19721); });
#line 852 "src/proof_emit.tr"
        ({ __auto_type _ord_t19722 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19722); });
#line 853 "src/proof_emit.tr"
        return true;
    } else if (_t19684.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t19684.data.EUnaryOp.expr;
#line 855 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, x, out);
#line 856 "src/proof_emit.tr"
        if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 856 "src/proof_emit.tr"
            return false;
        }
#line 857 "src/proof_emit.tr"
        ({ TrStr _at_t19723 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19723); _tr_str_release(_at_t19723); });
#line 858 "src/proof_emit.tr"
        ({ __auto_type _ord_t19724 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19724); });
#line 859 "src/proof_emit.tr"
        return true;
    } else if (_t19684.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t19684.data.EPropAccess.obj;
__auto_type prop = _t19684.data.EPropAccess.prop;
#line 861 "src/proof_emit.tr"
        TrStr cls_nm = LowerCtx_resolve_obj_cls(self, obj);
#line 862 "src/proof_emit.tr"
        long long ci = LowerCtx_find_cls(self, cls_nm);
#line 863 "src/proof_emit.tr"
        if (((ci >= 0LL) && ({ TrStr _cmpa_t19725 = (List_TrStr_get(self->cls_own_fld, ci)); TrStr _cmpb_t19726 = (prop); _Bool _cmpr_t19727 = _tr_str_eqv(_cmpa_t19725, _cmpb_t19726); _tr_str_release(_cmpa_t19725); _cmpr_t19727; }))) {
#line 864 "src/proof_emit.tr"
            __auto_type _t19728 = _TR_PTR_DEREF(obj);
            if (_t19728.tag == HirExpr_EIdent) {
                __auto_type onm = _t19728.data.EIdent.name;
#line 866 "src/proof_emit.tr"
                long long os = LowerCtx_find_var(self, onm);
#line 867 "src/proof_emit.tr"
                if (((os < 0LL) || (!LowerCtx_is_usable(self, os)))) {
#line 868 "src/proof_emit.tr"
                    ({ TrStr _at_t19729 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("invalid field load base '", 25LL)), (onm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19729); _tr_str_release(_at_t19729); });
#line 869 "src/proof_emit.tr"
                    _tr_str_release(cls_nm);
                    return false;
                }
#line 870 "src/proof_emit.tr"
                ({ __auto_type _ord_t19730 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("load ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19731 = (({ TrStr _tr_cl = (_ord_t19730); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(os)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19731); _tr_str_release(_at_t19731); });
#line 871 "src/proof_emit.tr"
                ({ __auto_type _ord_t19732 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19732); });
#line 872 "src/proof_emit.tr"
                _tr_str_release(cls_nm);
                return true;
            } else if (1) {
                __auto_type _ = _t19728;
#line 874 "src/proof_emit.tr"
                long long os = LowerCtx_eval_expr_into_new(self, obj, out, rest_stmts, rest_idx, false);
#line 875 "src/proof_emit.tr"
                if (((os < 0LL) || (!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))))) {
#line 875 "src/proof_emit.tr"
                    _tr_str_release(cls_nm);
                    return false;
                }
#line 876 "src/proof_emit.tr"
                ({ __auto_type _ord_t19733 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("load ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19734 = (({ TrStr _tr_cl = (_ord_t19733); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(os)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19734); _tr_str_release(_at_t19734); });
#line 877 "src/proof_emit.tr"
                LowerCtx_drop_if_tmp(self, os, true, out);
#line 878 "src/proof_emit.tr"
                ({ __auto_type _ord_t19735 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19735); });
#line 879 "src/proof_emit.tr"
                _tr_str_release(cls_nm);
                return true;
            }
        } else {
#line 881 "src/proof_emit.tr"
            LowerCtx_emit_read_uses(self, obj, out);
#line 882 "src/proof_emit.tr"
            if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 882 "src/proof_emit.tr"
                _tr_str_release(cls_nm);
                return false;
            }
#line 883 "src/proof_emit.tr"
            ({ TrStr _at_t19736 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19736); _tr_str_release(_at_t19736); });
#line 884 "src/proof_emit.tr"
            ({ __auto_type _ord_t19737 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19737); });
#line 885 "src/proof_emit.tr"
            _tr_str_release(cls_nm);
            return true;
        }
        _tr_str_release(cls_nm);
    } else if (_t19684.tag == HirExpr_ECall) {
        __auto_type callee = _t19684.data.ECall.callee;
__auto_type args = _t19684.data.ECall.args;
#line 887 "src/proof_emit.tr"
        __auto_type _t19738 = _TR_PTR_DEREF(callee);
        if (_t19738.tag == HirExpr_EIdent) {
            __auto_type cn = _t19738.data.EIdent.name;
#line 889 "src/proof_emit.tr"
            if ((_tr_str_eqv((cn), (_tr_str_lit_len("_tr_move_from", 13LL))) && (args->len == 1LL))) {
#line 890 "src/proof_emit.tr"
                bool _trret3320 = LowerCtx_lower_expr_into(self, dst, ((HirExpr*)List_ptr_get(args, 0LL)), want_borrow, out, rest_stmts, rest_idx, allow_borrow_tmp);
                return _trret3320;
            }
#line 891 "src/proof_emit.tr"
            bool _trret3321 = LowerCtx_lower_call_into(self, dst, cn, args, out, rest_stmts, rest_idx);
            return _trret3321;
        } else if (1) {
            __auto_type _ = _t19738;
#line 893 "src/proof_emit.tr"
            LowerCtx_fail(self, _tr_str_lit_len("indirect/higher-order call is outside Tauraro.Core", 50LL));
#line 894 "src/proof_emit.tr"
            return false;
        }
    } else if (_t19684.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t19684.data.EMethodCall.obj;
__auto_type m = _t19684.data.EMethodCall.method;
__auto_type args = _t19684.data.EMethodCall.args;
#line 896 "src/proof_emit.tr"
        if ((((_tr_str_eqv((m), (_tr_str_lit_len("len", 3LL))) || _tr_str_eqv((m), (_tr_str_lit_len("to_str", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("to_string", 9LL)))) && (args->len == 0LL))) {
#line 897 "src/proof_emit.tr"
            LowerCtx_emit_read_uses(self, obj, out);
#line 898 "src/proof_emit.tr"
            if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 898 "src/proof_emit.tr"
                return false;
            }
#line 899 "src/proof_emit.tr"
            ({ TrStr _at_t19739 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19739); _tr_str_release(_at_t19739); });
#line 900 "src/proof_emit.tr"
            ({ __auto_type _ord_t19740 = (_ST_OWN()); List_i64_set(self->slot_state, dst, _ord_t19740); });
#line 901 "src/proof_emit.tr"
            return true;
        }
#line 902 "src/proof_emit.tr"
        ({ TrStr _at_t19741 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("method call '.", 14LL)), (m))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("()' is outside Tauraro.Core", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19741); _tr_str_release(_at_t19741); });
#line 903 "src/proof_emit.tr"
        return false;
    } else if (_t19684.tag == HirExpr_ETryExpr) {
        __auto_type inner = _t19684.data.ETryExpr.expr;
#line 905 "src/proof_emit.tr"
        if ((!self->is_throws)) {
#line 906 "src/proof_emit.tr"
            LowerCtx_fail(self, _tr_str_lit_len("'?' error propagation outside a 'throws' function", 49LL));
#line 907 "src/proof_emit.tr"
            return false;
        }
#line 908 "src/proof_emit.tr"
        if ((!LowerCtx_lower_expr_into(self, dst, inner, false, out, rest_stmts, rest_idx, false))) {
#line 909 "src/proof_emit.tr"
            return false;
        }
#line 910 "src/proof_emit.tr"
        if (LowerCtx_has_any_local_borrow(self)) {
#line 911 "src/proof_emit.tr"
            long long bi = (self->slot_state->len - 1LL);
#line 912 "src/proof_emit.tr"
            while ((bi >= 0LL)) {
#line 913 "src/proof_emit.tr"
                if (({ __auto_type _ord_t19742 = (List_i64_get(self->slot_state, bi)); __auto_type _wr = ((_ord_t19742 == _ST_BOR())); _wr; })) {
#line 914 "src/proof_emit.tr"
                    TrStr bnm = List_TrStr_get(self->slot_owner_name, bi);
#line 915 "src/proof_emit.tr"
                    if ((_tr_str_eqv((bnm), (_tr_str_lit_len("", 0LL))) || (!_stmts_use(rest_stmts, rest_idx, bnm)))) {
#line 916 "src/proof_emit.tr"
                        ({ TrStr _at_t19743 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19743); _tr_str_release(_at_t19743); });
#line 917 "src/proof_emit.tr"
                        ({ __auto_type _ord_t19744 = (_ST_NONE()); List_i64_set(self->slot_state, bi, _ord_t19744); });
#line 918 "src/proof_emit.tr"
                        List_i64_set(self->slot_lender, bi, (-1LL));
                    } else {
#line 920 "src/proof_emit.tr"
                        ({ TrStr _at_t19745 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("live local borrow '", 19LL)), (bnm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' across '?' is outside Tauraro.Core qm rule", 44LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19745); _tr_str_release(_at_t19745); });
#line 921 "src/proof_emit.tr"
                        _tr_str_release(bnm);
                        return false;
                    }
                    _tr_str_release(bnm);
                }
#line 922 "src/proof_emit.tr"
                bi = (bi - 1LL);
            }
        }
#line 923 "src/proof_emit.tr"
        ({ TrStr _at_t19746 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(dst)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("qm ", 3LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19746); _tr_str_release(_at_t19746); });
#line 924 "src/proof_emit.tr"
        return true;
    } else if (_t19684.tag == HirExpr_ECast) {
        __auto_type x = _t19684.data.ECast.expr;
#line 926 "src/proof_emit.tr"
        return LowerCtx_lower_expr_into(self, dst, x, want_borrow, out, rest_stmts, rest_idx, allow_borrow_tmp);
    } else if (_t19684.tag == HirExpr_EClosure) {
#line 928 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("closure/lambda is outside Tauraro.Core", 38LL));
#line 929 "src/proof_emit.tr"
        return false;
    } else if (_t19684.tag == HirExpr_EList) {
#line 931 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("list literal is outside Tauraro.Core (G-04/collections)", 55LL));
#line 932 "src/proof_emit.tr"
        return false;
    } else if (_t19684.tag == HirExpr_ESet) {
#line 934 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("set literal is outside Tauraro.Core (G-04/collections)", 54LL));
#line 935 "src/proof_emit.tr"
        return false;
    } else if (_t19684.tag == HirExpr_EDict) {
#line 937 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("dict literal is outside Tauraro.Core (G-04/collections)", 55LL));
#line 938 "src/proof_emit.tr"
        return false;
    } else if (_t19684.tag == HirExpr_ETuple) {
#line 940 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("tuple literal is outside Tauraro.Core", 37LL));
#line 941 "src/proof_emit.tr"
        return false;
    } else if (_t19684.tag == HirExpr_EIndex) {
#line 943 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("indexing is outside Tauraro.Core (collections)", 46LL));
#line 944 "src/proof_emit.tr"
        return false;
    } else if (_t19684.tag == HirExpr_ETry) {
#line 946 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("try-expression is outside Tauraro.Core (see proof/Tauraro/TryFinally.lean)", 74LL));
#line 947 "src/proof_emit.tr"
        return false;
    } else if (_t19684.tag == HirExpr_EFString) {
#line 949 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("f-string formatting is outside Tauraro.Core", 43LL));
#line 950 "src/proof_emit.tr"
        return false;
    } else if (_t19684.tag == HirExpr_EAwait) {
#line 952 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("await/async is outside Tauraro.Core", 35LL));
#line 953 "src/proof_emit.tr"
        return false;
    } else if (_t19684.tag == HirExpr_EAwaitTimeout) {
#line 955 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("await is outside Tauraro.Core", 29LL));
#line 956 "src/proof_emit.tr"
        return false;
    } else if (_t19684.tag == HirExpr_EYield) {
#line 958 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("yield/generator is outside Tauraro.Core", 39LL));
#line 959 "src/proof_emit.tr"
        return false;
    } else if (_t19684.tag == HirExpr_EMatchExpr) {
#line 961 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("match expression is outside Tauraro.Core", 40LL));
#line 962 "src/proof_emit.tr"
        return false;
    } else if (_t19684.tag == HirExpr_EListComp) {
#line 964 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("list comprehension is outside Tauraro.Core", 42LL));
#line 965 "src/proof_emit.tr"
        return false;
    } else if (_t19684.tag == HirExpr_EGeneratorExpr) {
#line 967 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("generator expression is outside Tauraro.Core", 44LL));
#line 968 "src/proof_emit.tr"
        return false;
    } else if (_t19684.tag == HirExpr_ESuperMethodCall) {
#line 970 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("super method call is outside Tauraro.Core", 41LL));
#line 971 "src/proof_emit.tr"
        return false;
    } else if (_t19684.tag == HirExpr_ESuperPropAccess) {
#line 973 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("super property access is outside Tauraro.Core", 45LL));
#line 974 "src/proof_emit.tr"
        return false;
    } else if (_t19684.tag == HirExpr_ERange) {
#line 976 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("range expression is outside Tauraro.Core", 40LL));
#line 977 "src/proof_emit.tr"
        return false;
    } else if (1) {
        __auto_type _ = _t19684;
#line 979 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("expression form is outside Tauraro.Core", 39LL));
#line 980 "src/proof_emit.tr"
        return false;
    }
}

__attribute__((hot)) bool LowerCtx_is_ident_cond(LowerCtx* self, HirExpr* cond) {
#line 983 "src/proof_emit.tr"
    __auto_type _t19747 = _TR_PTR_DEREF(cond);
    if (_t19747.tag == HirExpr_EIdent) {
        __auto_type nm = _t19747.data.EIdent.name;
#line 985 "src/proof_emit.tr"
        long long s = LowerCtx_find_var(self, nm);
#line 986 "src/proof_emit.tr"
        bool _trret3322 = ((s >= 0LL) && LowerCtx_is_usable(self, s));
        return _trret3322;
    } else if (1) {
        __auto_type _ = _t19747;
        return false;
    }
}

__attribute__((hot)) long long LowerCtx_lower_cond(LowerCtx* self, HirExpr* cond, List_TrStr* out, List_ptr* rest_stmts, long long rest_idx) {
#line 990 "src/proof_emit.tr"
    __auto_type _t19748 = _TR_PTR_DEREF(cond);
    if (_t19748.tag == HirExpr_EIdent) {
        __auto_type nm = _t19748.data.EIdent.name;
#line 992 "src/proof_emit.tr"
        long long s = LowerCtx_find_var(self, nm);
#line 993 "src/proof_emit.tr"
        if (((s >= 0LL) && LowerCtx_is_usable(self, s))) {
#line 994 "src/proof_emit.tr"
            long long _trret3323 = s;
            return _trret3323;
        }
    } else if (1) {
        __auto_type _ = _t19748;
        /* pass */
    }
#line 996 "src/proof_emit.tr"
    return LowerCtx_eval_expr_into_new(self, cond, out, rest_stmts, rest_idx, false);
}

__attribute__((hot)) void LowerCtx_lower_stmts(LowerCtx* self, List_ptr* stmts, List_TrStr* out) {
#line 999 "src/proof_emit.tr"
    long long i = 0LL;
#line 1000 "src/proof_emit.tr"
    while ((i < stmts->len)) {
#line 1001 "src/proof_emit.tr"
        if (((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))) || self->exited)) {
#line 1002 "src/proof_emit.tr"
            return;
        }
#line 1003 "src/proof_emit.tr"
        LowerCtx_lower_stmt(self, ((HirStmt*)List_ptr_get(stmts, i)), stmts, (i + 1LL), out);
#line 1004 "src/proof_emit.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void LowerCtx_lower_stmt(LowerCtx* self, HirStmt* sp, List_ptr* stmts, long long next_idx, List_TrStr* out) {
#line 1007 "src/proof_emit.tr"
    if ((((unsigned long long)(sp)) == ((unsigned long long)(0LL)))) {
#line 1007 "src/proof_emit.tr"
        return;
    }
#line 1008 "src/proof_emit.tr"
    __auto_type _t19749 = _TR_PTR_DEREF(sp);
    if (_t19749.tag == HirStmt_SPass) {
        /* pass */
    } else if (_t19749.tag == HirStmt_SLineMarker) {
        __auto_type _ = _t19749.data.SLineMarker.n;
        /* pass */
    } else if (_t19749.tag == HirStmt_SLet) {
        __auto_type name = _t19749.data.SLet.name;
__auto_type ownership = _t19749.data.SLet.ownership;
__auto_type ty = _t19749.data.SLet.ty;
__auto_type val = _t19749.data.SLet.val;
#line 1012 "src/proof_emit.tr"
        if (({ TrStr _apt_t19750 = _tr_str_retain(ty->name); __auto_type _wr = (_is_unsupported_ty_name(_apt_t19750)); _tr_str_release(_apt_t19750); _wr; })) {
#line 1013 "src/proof_emit.tr"
            ({ TrStr _at_t19751 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("type '", 6LL)), (ty->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' for local '", 13LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19751); _tr_str_release(_at_t19751); });
#line 1014 "src/proof_emit.tr"
            return;
        }
#line 1015 "src/proof_emit.tr"
        bool want_bor = ((ty->is_borrow || (ownership.tag == Ownership_make_Shared().tag)) || _has_str(self->proven_borrows, name));
#line 1016 "src/proof_emit.tr"
        TrStr val_cls = _expr_cls_name(val);
#line 1017 "src/proof_emit.tr"
        if (_tr_str_eqv((val_cls), (_tr_str_lit_len("", 0LL)))) {
#line 1017 "src/proof_emit.tr"
            TrStr _strtmp_t19752 = _tr_str_retain(ty->name);
            _tr_str_release(val_cls);
            val_cls = _strtmp_t19752;
        }
#line 1018 "src/proof_emit.tr"
        long long slot = LowerCtx_bind_var(self, name, val_cls, false);
#line 1019 "src/proof_emit.tr"
        long long old_st = List_i64_get(self->slot_state, slot);
#line 1020 "src/proof_emit.tr"
        if ((old_st == _ST_OWN())) {
#line 1021 "src/proof_emit.tr"
            LowerCtx_close_borrows_of(self, slot, out, stmts, next_idx);
#line 1022 "src/proof_emit.tr"
            if (LowerCtx_has_borrow_of(self, slot)) {
#line 1023 "src/proof_emit.tr"
                ({ TrStr _at_t19753 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot rebind '", 15LL)), (name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' while borrowed ([B-1])", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19753); _tr_str_release(_at_t19753); });
#line 1024 "src/proof_emit.tr"
                _tr_str_release(val_cls);
                return;
            }
#line 1025 "src/proof_emit.tr"
            ({ TrStr _at_t19754 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(slot)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19754); _tr_str_release(_at_t19754); });
#line 1026 "src/proof_emit.tr"
            ({ __auto_type _ord_t19755 = (_ST_NONE()); List_i64_set(self->slot_state, slot, _ord_t19755); });
        } else if ((old_st == _ST_MAY())) {
#line 1028 "src/proof_emit.tr"
            LowerCtx_close_borrows_of(self, slot, out, stmts, next_idx);
#line 1029 "src/proof_emit.tr"
            ({ TrStr _at_t19756 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(slot)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dropf ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19756); _tr_str_release(_at_t19756); });
#line 1030 "src/proof_emit.tr"
            ({ __auto_type _ord_t19757 = (_ST_NONE()); List_i64_set(self->slot_state, slot, _ord_t19757); });
        } else if ((old_st == _ST_BOR())) {
#line 1032 "src/proof_emit.tr"
            ({ TrStr _at_t19758 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(slot)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19758); _tr_str_release(_at_t19758); });
#line 1033 "src/proof_emit.tr"
            ({ __auto_type _ord_t19759 = (_ST_NONE()); List_i64_set(self->slot_state, slot, _ord_t19759); });
#line 1034 "src/proof_emit.tr"
            List_i64_set(self->slot_lender, slot, (-1LL));
        }
#line 1035 "src/proof_emit.tr"
        LowerCtx_lower_expr_into(self, slot, val, want_bor, out, stmts, next_idx, want_bor);
        _tr_str_release(val_cls);
    } else if (_t19749.tag == HirStmt_SAssign) {
        __auto_type tgt = _t19749.data.SAssign.target;
__auto_type val = _t19749.data.SAssign.val;
#line 1037 "src/proof_emit.tr"
        __auto_type _t19760 = _TR_PTR_DEREF(tgt);
        if (_t19760.tag == HirExpr_EIdent) {
            __auto_type nm = _t19760.data.EIdent.name;
#line 1039 "src/proof_emit.tr"
            long long s = LowerCtx_find_var(self, nm);
#line 1040 "src/proof_emit.tr"
            if ((s < 0LL)) {
#line 1041 "src/proof_emit.tr"
                ({ TrStr _at_t19761 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("assignment to unknown variable '", 32LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19761); _tr_str_release(_at_t19761); });
#line 1042 "src/proof_emit.tr"
                return;
            }
#line 1043 "src/proof_emit.tr"
            long long st = List_i64_get(self->slot_state, s);
#line 1044 "src/proof_emit.tr"
            if ((st == _ST_PAR())) {
#line 1045 "src/proof_emit.tr"
                ({ TrStr _at_t19762 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot reassign borrowed parameter '", 36LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19762); _tr_str_release(_at_t19762); });
#line 1046 "src/proof_emit.tr"
                return;
            }
#line 1047 "src/proof_emit.tr"
            if (((_expr_uses(val, nm) || (st == _ST_OWN())) || (st == _ST_MAY()))) {
#line 1048 "src/proof_emit.tr"
                long long t = LowerCtx_eval_expr_into_new(self, val, out, stmts, next_idx, false);
#line 1049 "src/proof_emit.tr"
                if (((t < 0LL) || (!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))))) {
#line 1049 "src/proof_emit.tr"
                    return;
                }
#line 1050 "src/proof_emit.tr"
                LowerCtx_close_borrows_of(self, s, out, stmts, next_idx);
#line 1051 "src/proof_emit.tr"
                if (LowerCtx_has_borrow_of(self, s)) {
#line 1052 "src/proof_emit.tr"
                    ({ TrStr _at_t19763 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot overwrite '", 18LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' while borrowed ([B-1])", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19763); _tr_str_release(_at_t19763); });
#line 1053 "src/proof_emit.tr"
                    return;
                }
#line 1054 "src/proof_emit.tr"
                if (({ __auto_type _ord_t19764 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19764 == _ST_OWN())); _wr; })) {
#line 1055 "src/proof_emit.tr"
                    ({ TrStr _at_t19765 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19765); _tr_str_release(_at_t19765); });
#line 1056 "src/proof_emit.tr"
                    ({ __auto_type _ord_t19766 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19766); });
                } else if (({ __auto_type _ord_t19767 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19767 == _ST_MAY())); _wr; })) {
#line 1058 "src/proof_emit.tr"
                    ({ TrStr _at_t19768 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dropf ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19768); _tr_str_release(_at_t19768); });
#line 1059 "src/proof_emit.tr"
                    ({ __auto_type _ord_t19769 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19769); });
                } else if (({ __auto_type _ord_t19770 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19770 == _ST_BOR())); _wr; })) {
#line 1061 "src/proof_emit.tr"
                    ({ TrStr _at_t19771 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19771); _tr_str_release(_at_t19771); });
#line 1062 "src/proof_emit.tr"
                    ({ __auto_type _ord_t19772 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19772); });
#line 1063 "src/proof_emit.tr"
                    List_i64_set(self->slot_lender, s, (-1LL));
                }
#line 1064 "src/proof_emit.tr"
                ({ __auto_type _ord_t19773 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("mov ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19774 = (({ TrStr _tr_cl = (_ord_t19773); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19774); _tr_str_release(_at_t19774); });
#line 1065 "src/proof_emit.tr"
                ({ __auto_type _ord_t19775 = (_ST_NONE()); List_i64_set(self->slot_state, t, _ord_t19775); });
#line 1066 "src/proof_emit.tr"
                ({ __auto_type _ord_t19776 = (_ST_OWN()); List_i64_set(self->slot_state, s, _ord_t19776); });
            } else {
#line 1068 "src/proof_emit.tr"
                if ((st == _ST_BOR())) {
#line 1069 "src/proof_emit.tr"
                    ({ TrStr _at_t19777 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19777); _tr_str_release(_at_t19777); });
#line 1070 "src/proof_emit.tr"
                    ({ __auto_type _ord_t19778 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19778); });
#line 1071 "src/proof_emit.tr"
                    List_i64_set(self->slot_lender, s, (-1LL));
                }
#line 1072 "src/proof_emit.tr"
                LowerCtx_lower_expr_into(self, s, val, false, out, stmts, next_idx, false);
            }
        } else if (_t19760.tag == HirExpr_EPropAccess) {
            __auto_type obj = _t19760.data.EPropAccess.obj;
__auto_type prop = _t19760.data.EPropAccess.prop;
#line 1074 "src/proof_emit.tr"
            __auto_type _t19779 = _TR_PTR_DEREF(obj);
            if (_t19779.tag == HirExpr_EIdent) {
                __auto_type onm = _t19779.data.EIdent.name;
#line 1076 "src/proof_emit.tr"
                long long os = LowerCtx_find_var(self, onm);
#line 1077 "src/proof_emit.tr"
                if ((os < 0LL)) {
#line 1078 "src/proof_emit.tr"
                    ({ TrStr _at_t19780 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("field write on unknown variable '", 33LL)), (onm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19780); _tr_str_release(_at_t19780); });
#line 1079 "src/proof_emit.tr"
                    return;
                }
#line 1080 "src/proof_emit.tr"
                if (({ __auto_type _ord_t19781 = (List_i64_get(self->slot_state, os)); __auto_type _wr = ((_ord_t19781 != _ST_OWN())); _wr; })) {
#line 1081 "src/proof_emit.tr"
                    ({ TrStr _at_t19782 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("field write on non-owned variable '", 35LL)), (onm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' (outside Core.write/store)", 28LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19782); _tr_str_release(_at_t19782); });
#line 1082 "src/proof_emit.tr"
                    return;
                }
#line 1083 "src/proof_emit.tr"
                LowerCtx_close_borrows_of(self, os, out, stmts, next_idx);
#line 1084 "src/proof_emit.tr"
                if (LowerCtx_has_borrow_of(self, os)) {
#line 1085 "src/proof_emit.tr"
                    ({ TrStr _at_t19783 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot mutate '", 15LL)), (onm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (prop)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' while borrowed ([B-1])", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19783); _tr_str_release(_at_t19783); });
#line 1086 "src/proof_emit.tr"
                    return;
                }
#line 1087 "src/proof_emit.tr"
                long long ci = ({ TrStr _at_t19784 = (LowerCtx_resolve_obj_cls(self, obj)); __auto_type _wr = (LowerCtx_find_cls(self, _at_t19784)); _tr_str_release(_at_t19784); _wr; });
#line 1088 "src/proof_emit.tr"
                bool is_own_fld = ((ci >= 0LL) && ({ TrStr _cmpa_t19785 = (List_TrStr_get(self->cls_own_fld, ci)); TrStr _cmpb_t19786 = (prop); _Bool _cmpr_t19787 = _tr_str_eqv(_cmpa_t19785, _cmpb_t19786); _tr_str_release(_cmpa_t19785); _cmpr_t19787; }));
#line 1089 "src/proof_emit.tr"
                if (is_own_fld) {
#line 1090 "src/proof_emit.tr"
                    self->has_store = true;
#line 1091 "src/proof_emit.tr"
                    bool moved = false;
#line 1092 "src/proof_emit.tr"
                    __auto_type _t19788 = _TR_PTR_DEREF(val);
                    if (_t19788.tag == HirExpr_EIdent) {
                        __auto_type vnm = _t19788.data.EIdent.name;
__auto_type is_mv = _t19788.data.EIdent.is_move;
#line 1094 "src/proof_emit.tr"
                        long long vs = LowerCtx_find_var(self, vnm);
#line 1095 "src/proof_emit.tr"
                        if ((((((vs >= 0LL) && ({ __auto_type _ord_t19789 = (List_i64_get(self->slot_state, vs)); __auto_type _wr = ((_ord_t19789 == _ST_OWN())); _wr; })) && (vs != os)) && (self->loop_depth == 0LL)) && (is_mv || (!_stmts_use(stmts, next_idx, vnm))))) {
#line 1096 "src/proof_emit.tr"
                            LowerCtx_close_borrows_of(self, vs, out, stmts, next_idx);
#line 1097 "src/proof_emit.tr"
                            if ((!LowerCtx_has_borrow_of(self, vs))) {
#line 1098 "src/proof_emit.tr"
                                ({ __auto_type _ord_t19790 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(os)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("store ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19791 = (({ TrStr _tr_cl = (_ord_t19790); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(vs)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19791); _tr_str_release(_at_t19791); });
#line 1099 "src/proof_emit.tr"
                                ({ __auto_type _ord_t19792 = (_ST_NONE()); List_i64_set(self->slot_state, vs, _ord_t19792); });
#line 1100 "src/proof_emit.tr"
                                moved = true;
                            }
                        }
                    } else if (1) {
                        __auto_type _ = _t19788;
                        /* pass */
                    }
#line 1102 "src/proof_emit.tr"
                    if ((!moved)) {
#line 1103 "src/proof_emit.tr"
                        long long t = LowerCtx_eval_expr_into_new(self, val, out, stmts, next_idx, false);
#line 1104 "src/proof_emit.tr"
                        if (((t < 0LL) || (!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))))) {
#line 1104 "src/proof_emit.tr"
                            return;
                        }
#line 1105 "src/proof_emit.tr"
                        ({ __auto_type _ord_t19793 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(os)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("store ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19794 = (({ TrStr _tr_cl = (_ord_t19793); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19794); _tr_str_release(_at_t19794); });
#line 1106 "src/proof_emit.tr"
                        ({ __auto_type _ord_t19795 = (_ST_NONE()); List_i64_set(self->slot_state, t, _ord_t19795); });
                    }
                } else {
#line 1108 "src/proof_emit.tr"
                    long long wval = 0LL;
#line 1109 "src/proof_emit.tr"
                    __auto_type _t19796 = _TR_PTR_DEREF(val);
                    if (_t19796.tag == HirExpr_ELitInt) {
                        __auto_type iv = _t19796.data.ELitInt.val;
#line 1111 "src/proof_emit.tr"
                        if ((iv >= 0LL)) {
#line 1111 "src/proof_emit.tr"
                            wval = iv;
                        }
                    } else if (_t19796.tag == HirExpr_ELitBool) {
                        __auto_type bv = _t19796.data.ELitBool.val;
#line 1113 "src/proof_emit.tr"
                        wval = ((bv) ? (({
#line 1113 "src/proof_emit.tr"
__auto_type _dores = (1LL);
_dores;
})) : (({
#line 1113 "src/proof_emit.tr"
__auto_type _dores = (0LL);
_dores;
})));
                    } else if (1) {
                        __auto_type _ = _t19796;
#line 1115 "src/proof_emit.tr"
                        LowerCtx_emit_read_uses(self, val, out);
                    }
#line 1116 "src/proof_emit.tr"
                    if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1116 "src/proof_emit.tr"
                        return;
                    }
#line 1117 "src/proof_emit.tr"
                    ({ __auto_type _ord_t19797 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(os)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("write ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19798 = (({ TrStr _tr_cl = (_ord_t19797); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(wval)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19798); _tr_str_release(_at_t19798); });
                }
            } else if (1) {
                __auto_type _ = _t19779;
#line 1119 "src/proof_emit.tr"
                LowerCtx_fail(self, _tr_str_lit_len("nested field assignment is outside Tauraro.Core", 47LL));
            }
        } else if (1) {
            __auto_type _ = _t19760;
#line 1121 "src/proof_emit.tr"
            LowerCtx_fail(self, _tr_str_lit_len("assignment target is outside Tauraro.Core", 41LL));
        }
    } else if (_t19749.tag == HirStmt_SExpr) {
        __auto_type e = _t19749.data.SExpr.expr;
#line 1123 "src/proof_emit.tr"
        __auto_type _t19799 = _TR_PTR_DEREF(e);
        if (_t19799.tag == HirExpr_ECall) {
            __auto_type callee = _t19799.data.ECall.callee;
__auto_type args = _t19799.data.ECall.args;
#line 1125 "src/proof_emit.tr"
            __auto_type _t19800 = _TR_PTR_DEREF(callee);
            if (_t19800.tag == HirExpr_EIdent) {
                __auto_type cn = _t19800.data.EIdent.name;
#line 1127 "src/proof_emit.tr"
                if (_tr_str_eqv((cn), (_tr_str_lit_len("print", 5LL)))) {
#line 1128 "src/proof_emit.tr"
                    long long pi = 0LL;
#line 1129 "src/proof_emit.tr"
                    while ((pi < args->len)) {
#line 1130 "src/proof_emit.tr"
                        HirExpr* ae = ((HirExpr*)List_ptr_get(args, pi));
#line 1131 "src/proof_emit.tr"
                        bool direct = false;
#line 1132 "src/proof_emit.tr"
                        __auto_type _t19801 = _TR_PTR_DEREF(ae);
                        if (_t19801.tag == HirExpr_EIdent) {
                            __auto_type an = _t19801.data.EIdent.name;
#line 1134 "src/proof_emit.tr"
                            long long s = LowerCtx_find_var(self, an);
#line 1135 "src/proof_emit.tr"
                            if (((s >= 0LL) && LowerCtx_is_usable(self, s))) {
#line 1136 "src/proof_emit.tr"
                                ({ TrStr _at_t19802 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("print ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19802); _tr_str_release(_at_t19802); });
#line 1137 "src/proof_emit.tr"
                                direct = true;
                            }
                        } else if (1) {
                            __auto_type _ = _t19801;
                            /* pass */
                        }
#line 1139 "src/proof_emit.tr"
                        if ((!direct)) {
#line 1140 "src/proof_emit.tr"
                            long long t = LowerCtx_eval_expr_into_new(self, ae, out, stmts, next_idx, false);
#line 1141 "src/proof_emit.tr"
                            if (((t < 0LL) || (!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))))) {
#line 1141 "src/proof_emit.tr"
                                return;
                            }
#line 1142 "src/proof_emit.tr"
                            ({ TrStr _at_t19803 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("print ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19803); _tr_str_release(_at_t19803); });
#line 1143 "src/proof_emit.tr"
                            ({ TrStr _at_t19804 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19804); _tr_str_release(_at_t19804); });
#line 1144 "src/proof_emit.tr"
                            ({ __auto_type _ord_t19805 = (_ST_NONE()); List_i64_set(self->slot_state, t, _ord_t19805); });
                        }
#line 1145 "src/proof_emit.tr"
                        pi = (pi + 1LL);
                    }
                } else {
#line 1147 "src/proof_emit.tr"
                    long long t = LowerCtx_alloc_tmp(self);
#line 1148 "src/proof_emit.tr"
                    if (LowerCtx_lower_call_into(self, t, cn, args, out, stmts, next_idx)) {
#line 1149 "src/proof_emit.tr"
                        ({ TrStr _at_t19806 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19806); _tr_str_release(_at_t19806); });
#line 1150 "src/proof_emit.tr"
                        ({ __auto_type _ord_t19807 = (_ST_NONE()); List_i64_set(self->slot_state, t, _ord_t19807); });
                    }
                }
            } else if (1) {
                __auto_type _ = _t19800;
#line 1152 "src/proof_emit.tr"
                LowerCtx_fail(self, _tr_str_lit_len("indirect/higher-order call is outside Tauraro.Core", 50LL));
            }
        } else if (_t19799.tag == HirExpr_EMethodCall) {
            __auto_type obj = _t19799.data.EMethodCall.obj;
__auto_type m = _t19799.data.EMethodCall.method;
__auto_type args = _t19799.data.EMethodCall.args;
#line 1154 "src/proof_emit.tr"
            if ((_tr_str_eqv((m), (_tr_str_lit_len("free", 4LL))) && (args->len == 0LL))) {
#line 1155 "src/proof_emit.tr"
                __auto_type _t19808 = _TR_PTR_DEREF(obj);
                if (_t19808.tag == HirExpr_EIdent) {
                    __auto_type nm = _t19808.data.EIdent.name;
#line 1157 "src/proof_emit.tr"
                    long long s = LowerCtx_find_var(self, nm);
#line 1158 "src/proof_emit.tr"
                    if (((s >= 0LL) && ({ __auto_type _ord_t19809 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19809 == _ST_OWN())); _wr; }))) {
#line 1159 "src/proof_emit.tr"
                        LowerCtx_close_borrows_of(self, s, out, stmts, next_idx);
#line 1160 "src/proof_emit.tr"
                        if (LowerCtx_has_borrow_of(self, s)) {
#line 1161 "src/proof_emit.tr"
                            ({ TrStr _at_t19810 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot free '", 13LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' while borrowed ([B-1])", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19810); _tr_str_release(_at_t19810); });
#line 1162 "src/proof_emit.tr"
                            return;
                        }
#line 1163 "src/proof_emit.tr"
                        ({ TrStr _at_t19811 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19811); _tr_str_release(_at_t19811); });
#line 1164 "src/proof_emit.tr"
                        ({ __auto_type _ord_t19812 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19812); });
                    }
                } else if (1) {
                    __auto_type _ = _t19808;
#line 1166 "src/proof_emit.tr"
                    LowerCtx_fail(self, _tr_str_lit_len("method call '.free()' on non-local is outside Tauraro.Core", 58LL));
                }
            } else {
#line 1168 "src/proof_emit.tr"
                ({ TrStr _at_t19813 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("method call '.", 14LL)), (m))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("()' is outside Tauraro.Core", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19813); _tr_str_release(_at_t19813); });
            }
        } else if (1) {
            __auto_type _ = _t19799;
#line 1170 "src/proof_emit.tr"
            LowerCtx_emit_read_uses(self, e, out);
        }
    } else if (_t19749.tag == HirStmt_SAutoDrop) {
        __auto_type nm = _t19749.data.SAutoDrop.name;
#line 1172 "src/proof_emit.tr"
        long long s = LowerCtx_find_var(self, nm);
#line 1173 "src/proof_emit.tr"
        if ((s < 0LL)) {
#line 1173 "src/proof_emit.tr"
            return;
        }
#line 1174 "src/proof_emit.tr"
        long long st = List_i64_get(self->slot_state, s);
#line 1175 "src/proof_emit.tr"
        if ((st == _ST_OWN())) {
#line 1176 "src/proof_emit.tr"
            LowerCtx_close_borrows_of(self, s, out, stmts, next_idx);
#line 1177 "src/proof_emit.tr"
            if ((!LowerCtx_has_borrow_of(self, s))) {
#line 1178 "src/proof_emit.tr"
                ({ TrStr _at_t19814 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19814); _tr_str_release(_at_t19814); });
#line 1179 "src/proof_emit.tr"
                ({ __auto_type _ord_t19815 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19815); });
            }
        } else if ((st == _ST_MAY())) {
#line 1181 "src/proof_emit.tr"
            LowerCtx_close_borrows_of(self, s, out, stmts, next_idx);
#line 1182 "src/proof_emit.tr"
            ({ TrStr _at_t19816 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dropf ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19816); _tr_str_release(_at_t19816); });
#line 1183 "src/proof_emit.tr"
            ({ __auto_type _ord_t19817 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19817); });
        } else if ((st == _ST_BOR())) {
#line 1185 "src/proof_emit.tr"
            ({ TrStr _at_t19818 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19818); _tr_str_release(_at_t19818); });
#line 1186 "src/proof_emit.tr"
            ({ __auto_type _ord_t19819 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19819); });
#line 1187 "src/proof_emit.tr"
            List_i64_set(self->slot_lender, s, (-1LL));
        }
    } else if (_t19749.tag == HirStmt_SFree) {
        __auto_type nm = _t19749.data.SFree.name;
#line 1189 "src/proof_emit.tr"
        long long s = LowerCtx_find_var(self, nm);
#line 1190 "src/proof_emit.tr"
        if ((s < 0LL)) {
#line 1190 "src/proof_emit.tr"
            return;
        }
#line 1191 "src/proof_emit.tr"
        long long st = List_i64_get(self->slot_state, s);
#line 1192 "src/proof_emit.tr"
        if ((st == _ST_OWN())) {
#line 1193 "src/proof_emit.tr"
            LowerCtx_close_borrows_of(self, s, out, stmts, next_idx);
#line 1194 "src/proof_emit.tr"
            if (LowerCtx_has_borrow_of(self, s)) {
#line 1195 "src/proof_emit.tr"
                ({ TrStr _at_t19820 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot free '", 13LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' while borrowed ([B-1])", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_fail(self, _at_t19820); _tr_str_release(_at_t19820); });
#line 1196 "src/proof_emit.tr"
                return;
            }
#line 1197 "src/proof_emit.tr"
            ({ TrStr _at_t19821 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19821); _tr_str_release(_at_t19821); });
#line 1198 "src/proof_emit.tr"
            ({ __auto_type _ord_t19822 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19822); });
        } else if ((st == _ST_MAY())) {
#line 1200 "src/proof_emit.tr"
            ({ TrStr _at_t19823 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("dropf ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19823); _tr_str_release(_at_t19823); });
#line 1201 "src/proof_emit.tr"
            ({ __auto_type _ord_t19824 = (_ST_NONE()); List_i64_set(self->slot_state, s, _ord_t19824); });
        }
    } else if (_t19749.tag == HirStmt_SIf) {
        __auto_type cond = _t19749.data.SIf.cond;
__auto_type then_b = _t19749.data.SIf.then_b;
__auto_type else_b = _t19749.data.SIf.else_b;
#line 1203 "src/proof_emit.tr"
        bool c_is_tmp = (!LowerCtx_is_ident_cond(self, cond));
#line 1204 "src/proof_emit.tr"
        long long cs = LowerCtx_lower_cond(self, cond, out, stmts, next_idx);
#line 1205 "src/proof_emit.tr"
        if (((cs < 0LL) || (!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))))) {
#line 1205 "src/proof_emit.tr"
            return;
        }
#line 1206 "src/proof_emit.tr"
        List_i64* pre_sts = LowerCtx_snap_states(self);
#line 1207 "src/proof_emit.tr"
        List_i64* pre_lnds = LowerCtx_snap_lenders(self);
#line 1208 "src/proof_emit.tr"
        long long base = self->scope_vars->len;
#line 1209 "src/proof_emit.tr"
        bool pre_exit = self->exited;
#line 1210 "src/proof_emit.tr"
        List_TrStr* then_out = (void*)List_TrStr_new();
#line 1211 "src/proof_emit.tr"
        self->exited = false;
#line 1212 "src/proof_emit.tr"
        LowerCtx_lower_stmts(self, then_b->stmts, then_out);
#line 1213 "src/proof_emit.tr"
        if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1213 "src/proof_emit.tr"
            List_i64_free(pre_sts);
            List_i64_free(pre_lnds);
            List_TrStr_free(then_out);
            return;
        }
#line 1214 "src/proof_emit.tr"
        bool then_exited = self->exited;
#line 1215 "src/proof_emit.tr"
        if ((!then_exited)) {
#line 1216 "src/proof_emit.tr"
            LowerCtx_close_scope(self, base, then_out);
        } else {
#line 1218 "src/proof_emit.tr"
            while ((self->scope_vars->len > base)) {
#line 1219 "src/proof_emit.tr"
                List_i64_pop(self->scope_vars);
            }
        }
#line 1220 "src/proof_emit.tr"
        List_i64* then_sts = LowerCtx_snap_states(self);
#line 1221 "src/proof_emit.tr"
        List_i64* then_lnds = LowerCtx_snap_lenders(self);
#line 1222 "src/proof_emit.tr"
        LowerCtx_restore_snap(self, pre_sts, pre_lnds);
#line 1223 "src/proof_emit.tr"
        List_TrStr* else_out = (void*)List_TrStr_new();
#line 1224 "src/proof_emit.tr"
        self->exited = false;
#line 1225 "src/proof_emit.tr"
        LowerCtx_lower_stmts(self, else_b->stmts, else_out);
#line 1226 "src/proof_emit.tr"
        if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1226 "src/proof_emit.tr"
            List_i64_free(pre_sts);
            List_i64_free(pre_lnds);
            List_TrStr_free(then_out);
            List_i64_free(then_sts);
            List_i64_free(then_lnds);
            List_TrStr_free(else_out);
            return;
        }
#line 1227 "src/proof_emit.tr"
        bool else_exited = self->exited;
#line 1228 "src/proof_emit.tr"
        if ((!else_exited)) {
#line 1229 "src/proof_emit.tr"
            LowerCtx_close_scope(self, base, else_out);
        } else {
#line 1231 "src/proof_emit.tr"
            while ((self->scope_vars->len > base)) {
#line 1232 "src/proof_emit.tr"
                List_i64_pop(self->scope_vars);
            }
        }
#line 1233 "src/proof_emit.tr"
        List_i64* else_sts = LowerCtx_snap_states(self);
#line 1234 "src/proof_emit.tr"
        List_i64* else_lnds = LowerCtx_snap_lenders(self);
#line 1235 "src/proof_emit.tr"
        StringBuilder* sb = StringBuilder_init(64LL);
#line 1236 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("ite ", 4LL));
#line 1237 "src/proof_emit.tr"
        ({ TrStr _sbt_t19833 = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); StringBuilder_append(sb, _sbt_t19833); _tr_str_release(_sbt_t19833); });
#line 1238 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len(" [", 2LL));
#line 1239 "src/proof_emit.tr"
        long long ti = 0LL;
#line 1240 "src/proof_emit.tr"
        while ((ti < then_out->len)) {
#line 1241 "src/proof_emit.tr"
            if ((ti > 0LL)) {
#line 1241 "src/proof_emit.tr"
                StringBuilder_append(sb, _tr_str_lit_len(", ", 2LL));
            }
#line 1242 "src/proof_emit.tr"
            ({ TrStr _sbt_t19834 = (List_TrStr_get(then_out, ti)); StringBuilder_append(sb, _sbt_t19834); _tr_str_release(_sbt_t19834); });
#line 1243 "src/proof_emit.tr"
            ti = (ti + 1LL);
        }
#line 1244 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("] [", 3LL));
#line 1245 "src/proof_emit.tr"
        long long ei = 0LL;
#line 1246 "src/proof_emit.tr"
        while ((ei < else_out->len)) {
#line 1247 "src/proof_emit.tr"
            if ((ei > 0LL)) {
#line 1247 "src/proof_emit.tr"
                StringBuilder_append(sb, _tr_str_lit_len(", ", 2LL));
            }
#line 1248 "src/proof_emit.tr"
            ({ TrStr _sbt_t19835 = (List_TrStr_get(else_out, ei)); StringBuilder_append(sb, _sbt_t19835); _tr_str_release(_sbt_t19835); });
#line 1249 "src/proof_emit.tr"
            ei = (ei + 1LL);
        }
#line 1250 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 1251 "src/proof_emit.tr"
        ({ StringObj* _uf_t19836 = (StringBuilder_to_string(sb)); TrStr _at_t19837 = (StringObj_as_str(_uf_t19836)); LowerCtx_emit_stmt(self, out, _at_t19837); _tr_str_release(_at_t19837); { if (_uf_t19836) { if (_uf_t19836->data) _tr_free(_uf_t19836->data); _tr_free(_uf_t19836); } } });
#line 1252 "src/proof_emit.tr"
        self->exited = pre_exit;
#line 1253 "src/proof_emit.tr"
        if ((then_exited && else_exited)) {
#line 1254 "src/proof_emit.tr"
            self->exited = true;
        } else if (then_exited) {
#line 1256 "src/proof_emit.tr"
            LowerCtx_restore_snap(self, else_sts, else_lnds);
#line 1257 "src/proof_emit.tr"
            LowerCtx_drop_if_tmp(self, cs, c_is_tmp, out);
        } else if (else_exited) {
#line 1259 "src/proof_emit.tr"
            LowerCtx_restore_snap(self, then_sts, then_lnds);
#line 1260 "src/proof_emit.tr"
            LowerCtx_drop_if_tmp(self, cs, c_is_tmp, out);
        } else {
#line 1262 "src/proof_emit.tr"
            long long ji = 0LL;
#line 1263 "src/proof_emit.tr"
            while ((ji < self->slot_state->len)) {
#line 1264 "src/proof_emit.tr"
                long long a = (((ji < then_sts->len)) ? (({
#line 1264 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(then_sts, ji));
_dores;
})) : (({
#line 1264 "src/proof_emit.tr"
__auto_type _dores = (_ST_NONE());
_dores;
})));
#line 1265 "src/proof_emit.tr"
                long long b = (((ji < else_sts->len)) ? (({
#line 1265 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(else_sts, ji));
_dores;
})) : (({
#line 1265 "src/proof_emit.tr"
__auto_type _dores = (_ST_NONE());
_dores;
})));
#line 1266 "src/proof_emit.tr"
                long long al = (((ji < then_lnds->len)) ? (({
#line 1266 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(then_lnds, ji));
_dores;
})) : (({
#line 1266 "src/proof_emit.tr"
__auto_type _dores = ((-1LL));
_dores;
})));
#line 1267 "src/proof_emit.tr"
                long long bl = (((ji < else_lnds->len)) ? (({
#line 1267 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(else_lnds, ji));
_dores;
})) : (({
#line 1267 "src/proof_emit.tr"
__auto_type _dores = ((-1LL));
_dores;
})));
#line 1268 "src/proof_emit.tr"
                if (((a == b) && ((a != _ST_BOR()) || (al == bl)))) {
#line 1269 "src/proof_emit.tr"
                    List_i64_set(self->slot_state, ji, a);
#line 1270 "src/proof_emit.tr"
                    List_i64_set(self->slot_lender, ji, al);
                } else if (((((a == _ST_OWN()) || (a == _ST_NONE())) || (a == _ST_MAY())) && (((b == _ST_OWN()) || (b == _ST_NONE())) || (b == _ST_MAY())))) {
#line 1272 "src/proof_emit.tr"
                    ({ __auto_type _ord_t19838 = (_ST_MAY()); List_i64_set(self->slot_state, ji, _ord_t19838); });
#line 1273 "src/proof_emit.tr"
                    List_i64_set(self->slot_lender, ji, (-1LL));
                } else {
#line 1275 "src/proof_emit.tr"
                    LowerCtx_fail(self, _tr_str_lit_len("incompatible borrow states across 'if'/'else' join", 50LL));
#line 1276 "src/proof_emit.tr"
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
#line 1277 "src/proof_emit.tr"
                ji = (ji + 1LL);
            }
#line 1278 "src/proof_emit.tr"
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
    } else if (_t19749.tag == HirStmt_SWhile) {
        __auto_type cond = _t19749.data.SWhile.cond;
__auto_type body = _t19749.data.SWhile.body;
#line 1280 "src/proof_emit.tr"
        bool c_is_tmp = (!LowerCtx_is_ident_cond(self, cond));
#line 1281 "src/proof_emit.tr"
        long long cs = LowerCtx_lower_cond(self, cond, out, stmts, next_idx);
#line 1282 "src/proof_emit.tr"
        if (((cs < 0LL) || (!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))))) {
#line 1282 "src/proof_emit.tr"
            return;
        }
#line 1283 "src/proof_emit.tr"
        List_i64* pre_sts = LowerCtx_snap_states(self);
#line 1284 "src/proof_emit.tr"
        List_i64* pre_lnds = LowerCtx_snap_lenders(self);
#line 1285 "src/proof_emit.tr"
        long long base = self->scope_vars->len;
#line 1286 "src/proof_emit.tr"
        List_i64_append(self->loop_base_stack, base);
#line 1287 "src/proof_emit.tr"
        List_i64_append(self->loop_cond_slot_stack, cs);
#line 1288 "src/proof_emit.tr"
        List_bool_append(self->loop_cond_is_tmp_stack, c_is_tmp);
#line 1289 "src/proof_emit.tr"
        long long le_base = (self->loop_depth * 256LL);
#line 1290 "src/proof_emit.tr"
        while ((self->loop_entry_sts->len < (le_base + 256LL))) {
#line 1291 "src/proof_emit.tr"
            ({ __auto_type _ord_t19841 = (_ST_NONE()); List_i64_append(self->loop_entry_sts, _ord_t19841); });
        }
#line 1292 "src/proof_emit.tr"
        long long le_i = 0LL;
#line 1293 "src/proof_emit.tr"
        while (((le_i < self->slot_state->len) && (le_i < 256LL))) {
#line 1294 "src/proof_emit.tr"
            ({ __auto_type _ord_t19842 = (List_i64_get(self->slot_state, le_i)); List_i64_set(self->loop_entry_sts, (le_base + le_i), _ord_t19842); });
#line 1295 "src/proof_emit.tr"
            le_i = (le_i + 1LL);
        }
#line 1296 "src/proof_emit.tr"
        while ((le_i < 256LL)) {
#line 1297 "src/proof_emit.tr"
            ({ __auto_type _ord_t19843 = (_ST_NONE()); List_i64_set(self->loop_entry_sts, (le_base + le_i), _ord_t19843); });
#line 1298 "src/proof_emit.tr"
            le_i = (le_i + 1LL);
        }
#line 1299 "src/proof_emit.tr"
        self->loop_depth = (self->loop_depth + 1LL);
#line 1300 "src/proof_emit.tr"
        bool pre_exit = self->exited;
#line 1301 "src/proof_emit.tr"
        self->exited = false;
#line 1302 "src/proof_emit.tr"
        List_TrStr* body_out = (void*)List_TrStr_new();
#line 1303 "src/proof_emit.tr"
        LowerCtx_lower_stmts(self, body->stmts, body_out);
#line 1304 "src/proof_emit.tr"
        if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1304 "src/proof_emit.tr"
            List_i64_free(pre_sts);
            List_i64_free(pre_lnds);
            List_TrStr_free(body_out);
            return;
        }
#line 1305 "src/proof_emit.tr"
        bool body_exited = self->exited;
#line 1306 "src/proof_emit.tr"
        if ((!body_exited)) {
#line 1307 "src/proof_emit.tr"
            LowerCtx_close_scope(self, base, body_out);
#line 1308 "src/proof_emit.tr"
            if (c_is_tmp) {
#line 1309 "src/proof_emit.tr"
                LowerCtx_emit_read_uses(self, cond, body_out);
#line 1310 "src/proof_emit.tr"
                if ((!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL))))) {
#line 1310 "src/proof_emit.tr"
                    List_i64_free(pre_sts);
                    List_i64_free(pre_lnds);
                    List_TrStr_free(body_out);
                    return;
                }
#line 1311 "src/proof_emit.tr"
                ({ TrStr _at_t19845 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, body_out, _at_t19845); _tr_str_release(_at_t19845); });
#line 1312 "src/proof_emit.tr"
                ({ TrStr _at_t19846 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, body_out, _at_t19846); _tr_str_release(_at_t19846); });
#line 1313 "src/proof_emit.tr"
                ({ __auto_type _ord_t19847 = (_ST_OWN()); List_i64_set(self->slot_state, cs, _ord_t19847); });
            }
        } else {
#line 1315 "src/proof_emit.tr"
            while ((self->scope_vars->len > base)) {
#line 1316 "src/proof_emit.tr"
                List_i64_pop(self->scope_vars);
            }
        }
#line 1317 "src/proof_emit.tr"
        self->loop_depth = (self->loop_depth - 1LL);
#line 1318 "src/proof_emit.tr"
        List_i64_pop(self->loop_base_stack);
#line 1319 "src/proof_emit.tr"
        List_i64_pop(self->loop_cond_slot_stack);
#line 1320 "src/proof_emit.tr"
        List_bool_pop(self->loop_cond_is_tmp_stack);
#line 1321 "src/proof_emit.tr"
        self->exited = pre_exit;
#line 1322 "src/proof_emit.tr"
        StringBuilder* sb = StringBuilder_init(64LL);
#line 1323 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("loop ", 5LL));
#line 1324 "src/proof_emit.tr"
        ({ TrStr _sbt_t19848 = (_tr_str_wrap(_tr_int_to_str((long long)(cs)))); StringBuilder_append(sb, _sbt_t19848); _tr_str_release(_sbt_t19848); });
#line 1325 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len(" [", 2LL));
#line 1326 "src/proof_emit.tr"
        long long bi = 0LL;
#line 1327 "src/proof_emit.tr"
        while ((bi < body_out->len)) {
#line 1328 "src/proof_emit.tr"
            if ((bi > 0LL)) {
#line 1328 "src/proof_emit.tr"
                StringBuilder_append(sb, _tr_str_lit_len(", ", 2LL));
            }
#line 1329 "src/proof_emit.tr"
            ({ TrStr _sbt_t19849 = (List_TrStr_get(body_out, bi)); StringBuilder_append(sb, _sbt_t19849); _tr_str_release(_sbt_t19849); });
#line 1330 "src/proof_emit.tr"
            bi = (bi + 1LL);
        }
#line 1331 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 1332 "src/proof_emit.tr"
        ({ StringObj* _uf_t19850 = (StringBuilder_to_string(sb)); TrStr _at_t19851 = (StringObj_as_str(_uf_t19850)); LowerCtx_emit_stmt(self, out, _at_t19851); _tr_str_release(_at_t19851); { if (_uf_t19850) { if (_uf_t19850->data) _tr_free(_uf_t19850->data); _tr_free(_uf_t19850); } } });
#line 1333 "src/proof_emit.tr"
        if ((!body_exited)) {
#line 1334 "src/proof_emit.tr"
            long long ji = 0LL;
#line 1335 "src/proof_emit.tr"
            while ((ji < self->slot_state->len)) {
#line 1336 "src/proof_emit.tr"
                long long a = (((ji < pre_sts->len)) ? (({
#line 1336 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(pre_sts, ji));
_dores;
})) : (({
#line 1336 "src/proof_emit.tr"
__auto_type _dores = (_ST_NONE());
_dores;
})));
#line 1337 "src/proof_emit.tr"
                long long b = List_i64_get(self->slot_state, ji);
#line 1338 "src/proof_emit.tr"
                long long al = (((ji < pre_lnds->len)) ? (({
#line 1338 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(pre_lnds, ji));
_dores;
})) : (({
#line 1338 "src/proof_emit.tr"
__auto_type _dores = ((-1LL));
_dores;
})));
#line 1339 "src/proof_emit.tr"
                long long bl = List_i64_get(self->slot_lender, ji);
#line 1340 "src/proof_emit.tr"
                if (((a == b) && ((a != _ST_BOR()) || (al == bl)))) {
#line 1341 "src/proof_emit.tr"
                    List_i64_set(self->slot_state, ji, a);
#line 1342 "src/proof_emit.tr"
                    List_i64_set(self->slot_lender, ji, al);
                } else if (((((a == _ST_OWN()) || (a == _ST_NONE())) || (a == _ST_MAY())) && (((b == _ST_OWN()) || (b == _ST_NONE())) || (b == _ST_MAY())))) {
#line 1344 "src/proof_emit.tr"
                    ({ __auto_type _ord_t19852 = (_ST_MAY()); List_i64_set(self->slot_state, ji, _ord_t19852); });
#line 1345 "src/proof_emit.tr"
                    List_i64_set(self->slot_lender, ji, (-1LL));
                } else {
#line 1347 "src/proof_emit.tr"
                    LowerCtx_fail(self, _tr_str_lit_len("incompatible borrow states across loop back-edge", 48LL));
#line 1348 "src/proof_emit.tr"
                    List_i64_free(pre_sts);
                    List_i64_free(pre_lnds);
                    List_TrStr_free(body_out);
                    StringBuilder__tr_fn_free(sb);
                    return;
                }
#line 1349 "src/proof_emit.tr"
                ji = (ji + 1LL);
            }
        } else {
#line 1351 "src/proof_emit.tr"
            LowerCtx_restore_snap(self, pre_sts, pre_lnds);
        }
#line 1352 "src/proof_emit.tr"
        LowerCtx_drop_if_tmp(self, cs, c_is_tmp, out);
        List_i64_free(pre_sts);
        List_i64_free(pre_lnds);
        List_TrStr_free(body_out);
        StringBuilder__tr_fn_free(sb);
    } else if (_t19749.tag == HirStmt_SBreak) {
        __auto_type bval = _t19749.data.SBreak.val;
#line 1354 "src/proof_emit.tr"
        if ((((unsigned long long)(bval)) != ((unsigned long long)(0LL)))) {
#line 1355 "src/proof_emit.tr"
            LowerCtx_fail(self, _tr_str_lit_len("break-with-value is outside Tauraro.Core", 40LL));
#line 1356 "src/proof_emit.tr"
            return;
        }
#line 1357 "src/proof_emit.tr"
        if ((self->loop_depth <= 0LL)) {
#line 1358 "src/proof_emit.tr"
            LowerCtx_fail(self, _tr_str_lit_len("'break' outside loop", 20LL));
#line 1359 "src/proof_emit.tr"
            return;
        }
#line 1360 "src/proof_emit.tr"
        long long base = List_i64_get(self->loop_base_stack, (self->loop_base_stack->len - 1LL));
#line 1361 "src/proof_emit.tr"
        long long bi = (self->scope_vars->len - 1LL);
#line 1362 "src/proof_emit.tr"
        while ((bi >= base)) {
#line 1363 "src/proof_emit.tr"
            long long bs = List_i64_get(self->scope_vars, bi);
#line 1364 "src/proof_emit.tr"
            if ((((bs >= 0LL) && (bs < self->slot_state->len)) && ({ __auto_type _ord_t19853 = (List_i64_get(self->slot_state, bs)); __auto_type _wr = ((_ord_t19853 == _ST_BOR())); _wr; }))) {
#line 1365 "src/proof_emit.tr"
                ({ TrStr _at_t19854 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19854); _tr_str_release(_at_t19854); });
#line 1366 "src/proof_emit.tr"
                ({ __auto_type _ord_t19855 = (_ST_NONE()); List_i64_set(self->slot_state, bs, _ord_t19855); });
#line 1367 "src/proof_emit.tr"
                List_i64_set(self->slot_lender, bs, (-1LL));
            }
#line 1368 "src/proof_emit.tr"
            bi = (bi - 1LL);
        }
#line 1369 "src/proof_emit.tr"
        if (LowerCtx_has_any_local_borrow(self)) {
#line 1370 "src/proof_emit.tr"
            LowerCtx_fail(self, _tr_str_lit_len("active local borrow across 'break' is outside Tauraro.Core", 58LL));
#line 1371 "src/proof_emit.tr"
            return;
        }
#line 1372 "src/proof_emit.tr"
        List_i64* ds = (void*)List_i64_new();
#line 1373 "src/proof_emit.tr"
        long long le_off = ((self->loop_depth - 1LL) * 256LL);
#line 1374 "src/proof_emit.tr"
        long long di = (self->slot_state->len - 1LL);
#line 1375 "src/proof_emit.tr"
        while ((di >= 0LL)) {
#line 1376 "src/proof_emit.tr"
            long long dst = List_i64_get(self->slot_state, di);
#line 1377 "src/proof_emit.tr"
            long long entry_st = (((di < 256LL)) ? (({
#line 1377 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(self->loop_entry_sts, (le_off + di)));
_dores;
})) : (({
#line 1377 "src/proof_emit.tr"
__auto_type _dores = (_ST_NONE());
_dores;
})));
#line 1378 "src/proof_emit.tr"
            if ((((dst == _ST_OWN()) || (dst == _ST_MAY())) && (entry_st == _ST_NONE()))) {
#line 1379 "src/proof_emit.tr"
                List_i64_append(ds, di);
            }
#line 1380 "src/proof_emit.tr"
            di = (di - 1LL);
        }
#line 1381 "src/proof_emit.tr"
        StringBuilder* sb = StringBuilder_init(32LL);
#line 1382 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("brk [", 5LL));
#line 1383 "src/proof_emit.tr"
        long long ki = 0LL;
#line 1384 "src/proof_emit.tr"
        while ((ki < ds->len)) {
#line 1385 "src/proof_emit.tr"
            if ((ki > 0LL)) {
#line 1385 "src/proof_emit.tr"
                StringBuilder_append(sb, _tr_str_lit_len(", ", 2LL));
            }
#line 1386 "src/proof_emit.tr"
            ({ TrStr _sbt_t19857 = (_tr_str_wrap(_tr_int_to_str((long long)(List_i64_get(ds, ki))))); StringBuilder_append(sb, _sbt_t19857); _tr_str_release(_sbt_t19857); });
#line 1387 "src/proof_emit.tr"
            ki = (ki + 1LL);
        }
#line 1388 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 1389 "src/proof_emit.tr"
        ({ StringObj* _uf_t19858 = (StringBuilder_to_string(sb)); TrStr _at_t19859 = (StringObj_as_str(_uf_t19858)); LowerCtx_emit_stmt(self, out, _at_t19859); _tr_str_release(_at_t19859); { if (_uf_t19858) { if (_uf_t19858->data) _tr_free(_uf_t19858->data); _tr_free(_uf_t19858); } } });
#line 1390 "src/proof_emit.tr"
        self->exited = true;
        List_i64_free(ds);
        StringBuilder__tr_fn_free(sb);
    } else if (_t19749.tag == HirStmt_SContinue) {
#line 1392 "src/proof_emit.tr"
        if ((self->loop_depth <= 0LL)) {
#line 1393 "src/proof_emit.tr"
            LowerCtx_fail(self, _tr_str_lit_len("'continue' outside loop", 23LL));
#line 1394 "src/proof_emit.tr"
            return;
        }
#line 1395 "src/proof_emit.tr"
        long long base = List_i64_get(self->loop_base_stack, (self->loop_base_stack->len - 1LL));
#line 1396 "src/proof_emit.tr"
        long long bi = (self->scope_vars->len - 1LL);
#line 1397 "src/proof_emit.tr"
        while ((bi >= base)) {
#line 1398 "src/proof_emit.tr"
            long long bs = List_i64_get(self->scope_vars, bi);
#line 1399 "src/proof_emit.tr"
            if ((((bs >= 0LL) && (bs < self->slot_state->len)) && ({ __auto_type _ord_t19860 = (List_i64_get(self->slot_state, bs)); __auto_type _wr = ((_ord_t19860 == _ST_BOR())); _wr; }))) {
#line 1400 "src/proof_emit.tr"
                ({ TrStr _at_t19861 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("endb ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19861); _tr_str_release(_at_t19861); });
#line 1401 "src/proof_emit.tr"
                ({ __auto_type _ord_t19862 = (_ST_NONE()); List_i64_set(self->slot_state, bs, _ord_t19862); });
#line 1402 "src/proof_emit.tr"
                List_i64_set(self->slot_lender, bs, (-1LL));
            }
#line 1403 "src/proof_emit.tr"
            bi = (bi - 1LL);
        }
#line 1404 "src/proof_emit.tr"
        if (LowerCtx_has_any_local_borrow(self)) {
#line 1405 "src/proof_emit.tr"
            LowerCtx_fail(self, _tr_str_lit_len("active local borrow across 'continue' is outside Tauraro.Core", 61LL));
#line 1406 "src/proof_emit.tr"
            return;
        }
#line 1407 "src/proof_emit.tr"
        List_i64* ds = (void*)List_i64_new();
#line 1408 "src/proof_emit.tr"
        long long le_off = ((self->loop_depth - 1LL) * 256LL);
#line 1409 "src/proof_emit.tr"
        long long di = (self->slot_state->len - 1LL);
#line 1410 "src/proof_emit.tr"
        while ((di >= 0LL)) {
#line 1411 "src/proof_emit.tr"
            long long dst = List_i64_get(self->slot_state, di);
#line 1412 "src/proof_emit.tr"
            long long entry_st = (((di < 256LL)) ? (({
#line 1412 "src/proof_emit.tr"
__auto_type _dores = (List_i64_get(self->loop_entry_sts, (le_off + di)));
_dores;
})) : (({
#line 1412 "src/proof_emit.tr"
__auto_type _dores = (_ST_NONE());
_dores;
})));
#line 1413 "src/proof_emit.tr"
            if ((((dst == _ST_OWN()) || (dst == _ST_MAY())) && (entry_st == _ST_NONE()))) {
#line 1414 "src/proof_emit.tr"
                List_i64_append(ds, di);
            }
#line 1415 "src/proof_emit.tr"
            di = (di - 1LL);
        }
#line 1416 "src/proof_emit.tr"
        StringBuilder* sb = StringBuilder_init(32LL);
#line 1417 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("cont [", 6LL));
#line 1418 "src/proof_emit.tr"
        long long ki = 0LL;
#line 1419 "src/proof_emit.tr"
        while ((ki < ds->len)) {
#line 1420 "src/proof_emit.tr"
            if ((ki > 0LL)) {
#line 1420 "src/proof_emit.tr"
                StringBuilder_append(sb, _tr_str_lit_len(", ", 2LL));
            }
#line 1421 "src/proof_emit.tr"
            ({ TrStr _sbt_t19864 = (_tr_str_wrap(_tr_int_to_str((long long)(List_i64_get(ds, ki))))); StringBuilder_append(sb, _sbt_t19864); _tr_str_release(_sbt_t19864); });
#line 1422 "src/proof_emit.tr"
            ki = (ki + 1LL);
        }
#line 1423 "src/proof_emit.tr"
        StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 1424 "src/proof_emit.tr"
        ({ StringObj* _uf_t19865 = (StringBuilder_to_string(sb)); TrStr _at_t19866 = (StringObj_as_str(_uf_t19865)); LowerCtx_emit_stmt(self, out, _at_t19866); _tr_str_release(_at_t19866); { if (_uf_t19865) { if (_uf_t19865->data) _tr_free(_uf_t19865->data); _tr_free(_uf_t19865); } } });
#line 1425 "src/proof_emit.tr"
        self->exited = true;
        List_i64_free(ds);
        StringBuilder__tr_fn_free(sb);
    } else if (_t19749.tag == HirStmt_SReturn) {
        __auto_type val = _t19749.data.SReturn.val;
#line 1427 "src/proof_emit.tr"
        long long rs = (-1LL);
#line 1428 "src/proof_emit.tr"
        if ((((unsigned long long)(val)) == ((unsigned long long)(0LL)))) {
#line 1429 "src/proof_emit.tr"
            rs = LowerCtx_alloc_tmp(self);
#line 1430 "src/proof_emit.tr"
            ({ TrStr _at_t19867 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(rs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19867); _tr_str_release(_at_t19867); });
#line 1431 "src/proof_emit.tr"
            ({ __auto_type _ord_t19868 = (_ST_OWN()); List_i64_set(self->slot_state, rs, _ord_t19868); });
        } else {
#line 1433 "src/proof_emit.tr"
            bool direct_own = false;
#line 1434 "src/proof_emit.tr"
            __auto_type _t19869 = _TR_PTR_DEREF(val);
            if (_t19869.tag == HirExpr_EIdent) {
                __auto_type nm = _t19869.data.EIdent.name;
#line 1436 "src/proof_emit.tr"
                long long s = LowerCtx_find_var(self, nm);
#line 1437 "src/proof_emit.tr"
                if (((s >= 0LL) && ({ __auto_type _ord_t19870 = (List_i64_get(self->slot_state, s)); __auto_type _wr = ((_ord_t19870 == _ST_OWN())); _wr; }))) {
#line 1438 "src/proof_emit.tr"
                    rs = s;
#line 1439 "src/proof_emit.tr"
                    direct_own = true;
                }
            } else if (1) {
                __auto_type _ = _t19869;
                /* pass */
            }
#line 1441 "src/proof_emit.tr"
            if ((!direct_own)) {
#line 1442 "src/proof_emit.tr"
                rs = LowerCtx_eval_expr_into_new(self, val, out, stmts, next_idx, false);
#line 1443 "src/proof_emit.tr"
                if (((rs < 0LL) || (!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))))) {
#line 1443 "src/proof_emit.tr"
                    return;
                }
            }
        }
#line 1444 "src/proof_emit.tr"
        LowerCtx_close_all_borrows(self, out);
#line 1445 "src/proof_emit.tr"
        ({ TrStr _at_t19871 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(rs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("ret ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19871); _tr_str_release(_at_t19871); });
#line 1446 "src/proof_emit.tr"
        self->exited = true;
    } else if (_t19749.tag == HirStmt_SRaise) {
        __auto_type val = _t19749.data.SRaise.val;
#line 1448 "src/proof_emit.tr"
        self->has_store = true;
#line 1449 "src/proof_emit.tr"
        long long xs = LowerCtx_eval_expr_into_new(self, val, out, stmts, next_idx, false);
#line 1450 "src/proof_emit.tr"
        if (((xs < 0LL) || (!_tr_str_eqv((self->err), (_tr_str_lit_len("", 0LL)))))) {
#line 1450 "src/proof_emit.tr"
            return;
        }
#line 1451 "src/proof_emit.tr"
        LowerCtx_close_all_borrows(self, out);
#line 1452 "src/proof_emit.tr"
        long long es = LowerCtx_alloc_tmp(self);
#line 1453 "src/proof_emit.tr"
        ({ __auto_type _ord_t19872 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(es)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("raise ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19873 = (({ TrStr _tr_cl = (_ord_t19872); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(xs)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(self, out, _at_t19873); _tr_str_release(_at_t19873); });
#line 1454 "src/proof_emit.tr"
        self->exited = true;
    } else if (_t19749.tag == HirStmt_SAssert) {
        __auto_type cond = _t19749.data.SAssert.cond;
#line 1456 "src/proof_emit.tr"
        LowerCtx_emit_read_uses(self, cond, out);
    } else if (_t19749.tag == HirStmt_STry) {
#line 1458 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("try/except/finally is outside Tauraro.Core (lowering proved separately in proof/Tauraro/TryFinally.lean)", 104LL));
    } else if (_t19749.tag == HirStmt_SWith) {
#line 1460 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("with statement is outside Tauraro.Core (lowering proved separately in proof/Tauraro/TryFinally.lean)", 100LL));
    } else if (_t19749.tag == HirStmt_SFor) {
#line 1462 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("for-loop is outside Tauraro.Core (use while loop)", 49LL));
    } else if (_t19749.tag == HirStmt_SForUnpack) {
#line 1464 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("for-unpack loop is outside Tauraro.Core", 39LL));
    } else if (_t19749.tag == HirStmt_SMatch) {
#line 1466 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("match statement is outside Tauraro.Core", 39LL));
    } else if (_t19749.tag == HirStmt_SUnsafe) {
        __auto_type _ = _t19749.data.SUnsafe.body;
#line 1468 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("unsafe block is outside Tauraro.Core (§8 A5)", 45LL));
    } else if (_t19749.tag == HirStmt_SAsm) {
#line 1470 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("inline asm is outside Tauraro.Core (§8 A5)", 43LL));
    } else if (_t19749.tag == HirStmt_SSpawn) {
        __auto_type _ = _t19749.data.SSpawn.expr;
#line 1472 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("spawn/concurrency is outside Tauraro.Core (proved separately in proof/Tauraro/Threads.lean)", 91LL));
    } else if (_t19749.tag == HirStmt_STaskGroup) {
        __auto_type _ = _t19749.data.STaskGroup.body;
#line 1474 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("task_group is outside Tauraro.Core", 34LL));
    } else if (_t19749.tag == HirStmt_SGpuBlock) {
        __auto_type _ = _t19749.data.SGpuBlock.body;
#line 1476 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("gpu block is outside Tauraro.Core (§8 A5)", 42LL));
    } else if (_t19749.tag == HirStmt_SChanSelect) {
        __auto_type _ = _t19749.data.SChanSelect.cases;
#line 1478 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("chan select is outside Tauraro.Core", 35LL));
    } else if (_t19749.tag == HirStmt_SDefer) {
        __auto_type _ = _t19749.data.SDefer.stmt;
#line 1480 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("defer statement is outside Tauraro.Core", 39LL));
    } else if (_t19749.tag == HirStmt_SMultiLet) {
#line 1482 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("tuple destructuring let is outside Tauraro.Core", 47LL));
    } else if (1) {
        __auto_type _ = _t19749;
#line 1484 "src/proof_emit.tr"
        LowerCtx_fail(self, _tr_str_lit_len("statement form is outside Tauraro.Core", 38LL));
    }
}

__attribute__((hot)) long long _ST_NONE() {
#line 29 "src/proof_emit.tr"
    return 0LL;
}

__attribute__((hot)) long long _ST_OWN() {
#line 30 "src/proof_emit.tr"
    return 1LL;
}

__attribute__((hot)) long long _ST_BOR() {
#line 31 "src/proof_emit.tr"
    return 2LL;
}

__attribute__((hot)) long long _ST_PAR() {
#line 32 "src/proof_emit.tr"
    return 3LL;
}

__attribute__((hot)) long long _ST_MAY() {
#line 33 "src/proof_emit.tr"
    return 4LL;
}

__attribute__((hot)) long long _ST_RES() {
#line 34 "src/proof_emit.tr"
    return 5LL;
}

__attribute__((hot)) long long _MODE_BOR() {
#line 37 "src/proof_emit.tr"
    return 0LL;
}

__attribute__((hot)) long long _MODE_CPY() {
#line 38 "src/proof_emit.tr"
    return 1LL;
}

__attribute__((hot)) long long _MODE_MOV() {
#line 39 "src/proof_emit.tr"
    return 2LL;
}

__attribute__((hot)) bool _is_scalar_ty_name(TrStr nm) {
#line 61 "src/proof_emit.tr"
    return ((((((((((((((((_tr_str_eqv((nm), (_tr_str_lit_len("int", 3LL))) || _tr_str_eqv((nm), (_tr_str_lit_len("bool", 4LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("char", 4LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("i8", 2LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("i16", 3LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("i32", 3LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("i64", 3LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("u8", 2LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("u16", 3LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("u32", 3LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("u64", 3LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("usize", 5LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("isize", 5LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("unit", 4LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("None", 4LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("void", 4LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("", 0LL))));
}

__attribute__((hot)) bool _is_unsupported_ty_name(TrStr nm) {
#line 64 "src/proof_emit.tr"
    return (((((((((((((_tr_str_eqv((nm), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((nm), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("Map", 3LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("Set", 3LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("Tuple", 5LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("Pointer", 7LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("float", 5LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("f32", 3LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("f64", 3LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("bytes", 5LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("Future", 6LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("Chan", 4LL)))) || _tr_str_eqv((nm), (_tr_str_lit_len("Mutex", 5LL))));
}

__attribute__((hot)) long long _find_str(List_TrStr* xs, TrStr target) {
#line 67 "src/proof_emit.tr"
    long long i = 0LL;
#line 68 "src/proof_emit.tr"
    while ((i < xs->len)) {
#line 69 "src/proof_emit.tr"
        if (({ TrStr _cmpa_t19874 = (List_TrStr_get(xs, i)); TrStr _cmpb_t19875 = (target); _Bool _cmpr_t19876 = _tr_str_eqv(_cmpa_t19874, _cmpb_t19875); _tr_str_release(_cmpa_t19874); _cmpr_t19876; })) {
#line 70 "src/proof_emit.tr"
            return i;
        }
#line 71 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 72 "src/proof_emit.tr"
    return (-1LL);
}

__attribute__((hot)) bool _has_str(List_TrStr* xs, TrStr target) {
#line 75 "src/proof_emit.tr"
    return (_find_str(xs, target) >= 0LL);
}

__attribute__((hot)) bool _has_int(List_i64* xs, long long target) {
#line 78 "src/proof_emit.tr"
    long long i = 0LL;
#line 79 "src/proof_emit.tr"
    while ((i < xs->len)) {
#line 80 "src/proof_emit.tr"
        if ((List_i64_get(xs, i) == target)) {
#line 81 "src/proof_emit.tr"
            return true;
        }
#line 82 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 83 "src/proof_emit.tr"
    return false;
}

__attribute__((hot)) TrStr _sanitize_comment(TrStr s) {
#line 86 "src/proof_emit.tr"
    long long n = _tr_str_lenv((s));
#line 87 "src/proof_emit.tr"
    StringBuilder* sb = StringBuilder_init((n + 8LL));
#line 88 "src/proof_emit.tr"
    long long i = 0LL;
#line 89 "src/proof_emit.tr"
    char* p = ((char*)(_tr_strz(s)));
#line 90 "src/proof_emit.tr"
    while ((i < n)) {
#line 91 "src/proof_emit.tr"
        char ch = _TR_PTR_DEREF(_TR_PTR_OFF(p, i));
#line 92 "src/proof_emit.tr"
        long long code = ((long long)(ch));
#line 93 "src/proof_emit.tr"
        if ((((code == 10LL) || (code == 13LL)) || (code == 9LL))) {
#line 94 "src/proof_emit.tr"
            StringBuilder_append(sb, _tr_str_lit_len(" ", 1LL));
        } else {
#line 96 "src/proof_emit.tr"
            ({ TrStr _sbt_t19877 = (_tr_str_slicev((s), i, (i + 1LL))); StringBuilder_append(sb, _sbt_t19877); _tr_str_release(_sbt_t19877); });
        }
#line 97 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 98 "src/proof_emit.tr"
    return ({ StringObj* _uf_t19878 = (StringBuilder_to_string(sb)); __auto_type _wr = (StringObj_as_str(_uf_t19878)); { if (_uf_t19878) { if (_uf_t19878->data) _tr_free(_uf_t19878->data); _tr_free(_uf_t19878); } } _wr; });
}

__attribute__((hot)) bool _expr_uses(HirExpr* e, TrStr name) {
#line 101 "src/proof_emit.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 101 "src/proof_emit.tr"
        return false;
    }
#line 102 "src/proof_emit.tr"
    __auto_type _t19879 = _TR_PTR_DEREF(e);
    if (_t19879.tag == HirExpr_EIdent) {
        __auto_type nm = _t19879.data.EIdent.name;
#line 104 "src/proof_emit.tr"
        bool _trret3305 = _tr_str_eqv((nm), (name));
        return _trret3305;
    } else if (_t19879.tag == HirExpr_EBinOp) {
        __auto_type l = _t19879.data.EBinOp.left;
__auto_type r = _t19879.data.EBinOp.right;
#line 106 "src/proof_emit.tr"
        return (_expr_uses(l, name) || _expr_uses(r, name));
    } else if (_t19879.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t19879.data.EUnaryOp.expr;
#line 108 "src/proof_emit.tr"
        return _expr_uses(x, name);
    } else if (_t19879.tag == HirExpr_ECall) {
        __auto_type callee = _t19879.data.ECall.callee;
__auto_type args = _t19879.data.ECall.args;
#line 110 "src/proof_emit.tr"
        if (_expr_uses(callee, name)) {
#line 110 "src/proof_emit.tr"
            return true;
        }
#line 111 "src/proof_emit.tr"
        long long i = 0LL;
#line 112 "src/proof_emit.tr"
        while ((i < args->len)) {
#line 113 "src/proof_emit.tr"
            if (_expr_uses(((HirExpr*)List_ptr_get(args, i)), name)) {
#line 113 "src/proof_emit.tr"
                return true;
            }
#line 114 "src/proof_emit.tr"
            i = (i + 1LL);
        }
#line 115 "src/proof_emit.tr"
        return false;
    } else if (_t19879.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t19879.data.EMethodCall.obj;
__auto_type args = _t19879.data.EMethodCall.args;
#line 117 "src/proof_emit.tr"
        if (_expr_uses(obj, name)) {
#line 117 "src/proof_emit.tr"
            return true;
        }
#line 118 "src/proof_emit.tr"
        long long i = 0LL;
#line 119 "src/proof_emit.tr"
        while ((i < args->len)) {
#line 120 "src/proof_emit.tr"
            if (_expr_uses(((HirExpr*)List_ptr_get(args, i)), name)) {
#line 120 "src/proof_emit.tr"
                return true;
            }
#line 121 "src/proof_emit.tr"
            i = (i + 1LL);
        }
#line 122 "src/proof_emit.tr"
        return false;
    } else if (_t19879.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t19879.data.EPropAccess.obj;
#line 124 "src/proof_emit.tr"
        return _expr_uses(obj, name);
    } else if (_t19879.tag == HirExpr_EIndex) {
        __auto_type obj = _t19879.data.EIndex.obj;
__auto_type ix = _t19879.data.EIndex._tr_v_index;
#line 126 "src/proof_emit.tr"
        return (_expr_uses(obj, name) || _expr_uses(ix, name));
    } else if (_t19879.tag == HirExpr_ECast) {
        __auto_type x = _t19879.data.ECast.expr;
#line 128 "src/proof_emit.tr"
        return _expr_uses(x, name);
    } else if (_t19879.tag == HirExpr_ETryExpr) {
        __auto_type x = _t19879.data.ETryExpr.expr;
#line 130 "src/proof_emit.tr"
        return _expr_uses(x, name);
    } else if (_t19879.tag == HirExpr_EIfElse) {
        __auto_type c = _t19879.data.EIfElse.cond;
__auto_type t = _t19879.data.EIfElse.then_e;
__auto_type el = _t19879.data.EIfElse.else_e;
#line 132 "src/proof_emit.tr"
        return ((_expr_uses(c, name) || _expr_uses(t, name)) || _expr_uses(el, name));
    } else if (_t19879.tag == HirExpr_ESizeOf) {
#line 134 "src/proof_emit.tr"
        return false;
    } else if (1) {
        __auto_type _ = _t19879;
#line 136 "src/proof_emit.tr"
        return false;
    }
}

__attribute__((hot)) bool _block_uses(HirBlock* b, TrStr name) {
#line 139 "src/proof_emit.tr"
    return _stmts_use(b->stmts, 0LL, name);
}

__attribute__((hot)) bool _stmt_uses(HirStmt* sp, TrStr name) {
#line 142 "src/proof_emit.tr"
    if ((((unsigned long long)(sp)) == ((unsigned long long)(0LL)))) {
#line 142 "src/proof_emit.tr"
        return false;
    }
#line 143 "src/proof_emit.tr"
    __auto_type _t19880 = _TR_PTR_DEREF(sp);
    if (_t19880.tag == HirStmt_SExpr) {
        __auto_type e = _t19880.data.SExpr.expr;
#line 145 "src/proof_emit.tr"
        return _expr_uses(e, name);
    } else if (_t19880.tag == HirStmt_SLet) {
        __auto_type val = _t19880.data.SLet.val;
#line 147 "src/proof_emit.tr"
        return _expr_uses(val, name);
    } else if (_t19880.tag == HirStmt_SAssign) {
        __auto_type tgt = _t19880.data.SAssign.target;
__auto_type val = _t19880.data.SAssign.val;
#line 149 "src/proof_emit.tr"
        return (_expr_uses(tgt, name) || _expr_uses(val, name));
    } else if (_t19880.tag == HirStmt_SReturn) {
        __auto_type val = _t19880.data.SReturn.val;
#line 151 "src/proof_emit.tr"
        return _expr_uses(val, name);
    } else if (_t19880.tag == HirStmt_SBreak) {
        __auto_type val = _t19880.data.SBreak.val;
#line 153 "src/proof_emit.tr"
        return _expr_uses(val, name);
    } else if (_t19880.tag == HirStmt_SRaise) {
        __auto_type val = _t19880.data.SRaise.val;
#line 155 "src/proof_emit.tr"
        return _expr_uses(val, name);
    } else if (_t19880.tag == HirStmt_SIf) {
        __auto_type c = _t19880.data.SIf.cond;
__auto_type tb = _t19880.data.SIf.then_b;
__auto_type eb = _t19880.data.SIf.else_b;
#line 157 "src/proof_emit.tr"
        bool _trret3306 = ((_expr_uses(c, name) || _block_uses(tb, name)) || _block_uses(eb, name));
        return _trret3306;
    } else if (_t19880.tag == HirStmt_SWhile) {
        __auto_type c = _t19880.data.SWhile.cond;
__auto_type body = _t19880.data.SWhile.body;
#line 159 "src/proof_emit.tr"
        bool _trret3307 = (_expr_uses(c, name) || _block_uses(body, name));
        return _trret3307;
    } else if (_t19880.tag == HirStmt_SAssert) {
        __auto_type c = _t19880.data.SAssert.cond;
__auto_type msg = _t19880.data.SAssert.msg;
#line 161 "src/proof_emit.tr"
        return (_expr_uses(c, name) || _expr_uses(msg, name));
    } else if (_t19880.tag == HirStmt_SFree) {
        __auto_type nm = _t19880.data.SFree.name;
#line 163 "src/proof_emit.tr"
        bool _trret3308 = _tr_str_eqv((nm), (name));
        return _trret3308;
    } else if (_t19880.tag == HirStmt_SAutoDrop) {
#line 165 "src/proof_emit.tr"
        return false;
    } else if (1) {
        __auto_type _ = _t19880;
#line 167 "src/proof_emit.tr"
        return false;
    }
}

__attribute__((hot)) bool _stmts_use(List_ptr* stmts, long long start, TrStr name) {
#line 170 "src/proof_emit.tr"
    long long i = start;
#line 171 "src/proof_emit.tr"
    while ((i < stmts->len)) {
#line 172 "src/proof_emit.tr"
        if (_stmt_uses(((HirStmt*)List_ptr_get(stmts, i)), name)) {
#line 173 "src/proof_emit.tr"
            return true;
        }
#line 174 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 175 "src/proof_emit.tr"
    return false;
}

__attribute__((hot)) TrStr _expr_cls_name(HirExpr* e) {
#line 178 "src/proof_emit.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 178 "src/proof_emit.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 179 "src/proof_emit.tr"
    __auto_type _t19881 = _TR_PTR_DEREF(e);
    if (_t19881.tag == HirExpr_EIdent) {
        __auto_type ty = _t19881.data.EIdent.ty;
        TrStr _trret3309 = _tr_str_retain(ty->name);
        return _trret3309;
    } else if (_t19881.tag == HirExpr_ECall) {
        __auto_type ty = _t19881.data.ECall.ty;
        TrStr _trret3310 = _tr_str_retain(ty->name);
        return _trret3310;
    } else if (_t19881.tag == HirExpr_EPropAccess) {
        __auto_type ty = _t19881.data.EPropAccess.ty;
        TrStr _trret3311 = _tr_str_retain(ty->name);
        return _trret3311;
    } else if (_t19881.tag == HirExpr_ETryExpr) {
        __auto_type ty = _t19881.data.ETryExpr.ty;
        TrStr _trret3312 = _tr_str_retain(ty->name);
        return _trret3312;
    } else if (_t19881.tag == HirExpr_ECast) {
        __auto_type ty = _t19881.data.ECast.target_ty;
        TrStr _trret3313 = _tr_str_retain(ty->name);
        return _trret3313;
    } else if (1) {
        __auto_type _ = _t19881;
        return _tr_str_lit_len("", 0LL);
    }
}

__attribute__((hot)) bool _expr_is_direct_ident(HirExpr* e, TrStr name) {
#line 188 "src/proof_emit.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 188 "src/proof_emit.tr"
        return false;
    }
#line 189 "src/proof_emit.tr"
    __auto_type _t19882 = _TR_PTR_DEREF(e);
    if (_t19882.tag == HirExpr_EIdent) {
        __auto_type nm = _t19882.data.EIdent.name;
        bool _trret3314 = _tr_str_eqv((nm), (name));
        return _trret3314;
    } else if (1) {
        __auto_type _ = _t19882;
        return false;
    }
}

__attribute__((hot)) bool _expr_needs_own(HirExpr* e, TrStr pname, List_TrStr* cls_names, List_TrStr* cls_own_fld, List_TrStr* fn_names, List_i64* fn_param_cnt, List_i64* needs_own) {
#line 194 "src/proof_emit.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 194 "src/proof_emit.tr"
        return false;
    }
#line 195 "src/proof_emit.tr"
    __auto_type _t19883 = _TR_PTR_DEREF(e);
    if (_t19883.tag == HirExpr_ECall) {
        __auto_type callee = _t19883.data.ECall.callee;
__auto_type args = _t19883.data.ECall.args;
#line 197 "src/proof_emit.tr"
        __auto_type _t19884 = _TR_PTR_DEREF(callee);
        if (_t19884.tag == HirExpr_EIdent) {
            __auto_type cn = _t19884.data.EIdent.name;
#line 199 "src/proof_emit.tr"
            long long fid = _find_str(fn_names, cn);
#line 200 "src/proof_emit.tr"
            if ((fid >= 0LL)) {
#line 201 "src/proof_emit.tr"
                long long i = 0LL;
#line 202 "src/proof_emit.tr"
                while (((i < args->len) && (i < List_i64_get(fn_param_cnt, fid)))) {
#line 203 "src/proof_emit.tr"
                    __auto_type _t19885 = _TR_PTR_DEREF(((HirExpr*)List_ptr_get(args, i)));
                    if (_t19885.tag == HirExpr_EIdent) {
                        __auto_type an = _t19885.data.EIdent.name;
#line 205 "src/proof_emit.tr"
                        if ((_tr_str_eqv((an), (pname)) && (List_i64_get(needs_own, ((fid * 64LL) + i)) != 0LL))) {
#line 206 "src/proof_emit.tr"
                            return true;
                        }
                    } else if (1) {
                        __auto_type _ = _t19885;
                        /* pass */
                    }
#line 208 "src/proof_emit.tr"
                    if (_expr_needs_own(((HirExpr*)List_ptr_get(args, i)), pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)) {
#line 209 "src/proof_emit.tr"
                        return true;
                    }
#line 210 "src/proof_emit.tr"
                    i = (i + 1LL);
                }
#line 211 "src/proof_emit.tr"
                return false;
            }
        } else if (1) {
            __auto_type _ = _t19884;
            /* pass */
        }
#line 213 "src/proof_emit.tr"
        long long i = 0LL;
#line 214 "src/proof_emit.tr"
        while ((i < args->len)) {
#line 215 "src/proof_emit.tr"
            if (_expr_needs_own(((HirExpr*)List_ptr_get(args, i)), pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)) {
#line 216 "src/proof_emit.tr"
                return true;
            }
#line 217 "src/proof_emit.tr"
            i = (i + 1LL);
        }
#line 218 "src/proof_emit.tr"
        return false;
    } else if (_t19883.tag == HirExpr_EBinOp) {
        __auto_type l = _t19883.data.EBinOp.left;
__auto_type r = _t19883.data.EBinOp.right;
#line 220 "src/proof_emit.tr"
        return (_expr_needs_own(l, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own) || _expr_needs_own(r, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own));
    } else if (_t19883.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t19883.data.EUnaryOp.expr;
#line 222 "src/proof_emit.tr"
        return _expr_needs_own(x, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
    } else if (_t19883.tag == HirExpr_ETryExpr) {
        __auto_type x = _t19883.data.ETryExpr.expr;
#line 224 "src/proof_emit.tr"
        return _expr_needs_own(x, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
    } else if (1) {
        __auto_type _ = _t19883;
#line 226 "src/proof_emit.tr"
        return false;
    }
}

__attribute__((hot)) bool _stmt_needs_own(HirStmt* sp, TrStr pname, List_TrStr* cls_names, List_TrStr* cls_own_fld, List_TrStr* fn_names, List_i64* fn_param_cnt, List_i64* needs_own) {
#line 229 "src/proof_emit.tr"
    if ((((unsigned long long)(sp)) == ((unsigned long long)(0LL)))) {
#line 229 "src/proof_emit.tr"
        return false;
    }
#line 230 "src/proof_emit.tr"
    __auto_type _t19886 = _TR_PTR_DEREF(sp);
    if (_t19886.tag == HirStmt_SReturn) {
        __auto_type val = _t19886.data.SReturn.val;
#line 232 "src/proof_emit.tr"
        if (_expr_is_direct_ident(val, pname)) {
#line 232 "src/proof_emit.tr"
            return true;
        }
#line 233 "src/proof_emit.tr"
        return _expr_needs_own(val, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
    } else if (_t19886.tag == HirStmt_SRaise) {
        __auto_type val = _t19886.data.SRaise.val;
#line 235 "src/proof_emit.tr"
        if (_expr_is_direct_ident(val, pname)) {
#line 235 "src/proof_emit.tr"
            return true;
        }
#line 236 "src/proof_emit.tr"
        return _expr_needs_own(val, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
    } else if (_t19886.tag == HirStmt_SAssign) {
        __auto_type tgt = _t19886.data.SAssign.target;
__auto_type val = _t19886.data.SAssign.val;
#line 238 "src/proof_emit.tr"
        __auto_type _t19887 = _TR_PTR_DEREF(tgt);
        if (_t19887.tag == HirExpr_EIdent) {
            __auto_type tn = _t19887.data.EIdent.name;
#line 240 "src/proof_emit.tr"
            if (_tr_str_eqv((tn), (pname))) {
#line 240 "src/proof_emit.tr"
                return true;
            }
        } else if (_t19887.tag == HirExpr_EPropAccess) {
            __auto_type obj = _t19887.data.EPropAccess.obj;
__auto_type prop = _t19887.data.EPropAccess.prop;
#line 242 "src/proof_emit.tr"
            if (_expr_is_direct_ident(obj, pname)) {
#line 243 "src/proof_emit.tr"
                return true;
            }
#line 244 "src/proof_emit.tr"
            long long ci = ({ TrStr _at_t19888 = (_expr_cls_name(obj)); __auto_type _wr = (_find_str(cls_names, _at_t19888)); _tr_str_release(_at_t19888); _wr; });
#line 245 "src/proof_emit.tr"
            if ((((ci >= 0LL) && ({ TrStr _cmpa_t19889 = (List_TrStr_get(cls_own_fld, ci)); TrStr _cmpb_t19890 = (prop); _Bool _cmpr_t19891 = _tr_str_eqv(_cmpa_t19889, _cmpb_t19890); _tr_str_release(_cmpa_t19889); _cmpr_t19891; })) && _expr_is_direct_ident(val, pname))) {
#line 246 "src/proof_emit.tr"
                return true;
            }
        } else if (1) {
            __auto_type _ = _t19887;
            /* pass */
        }
#line 248 "src/proof_emit.tr"
        return _expr_needs_own(val, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
    } else if (_t19886.tag == HirStmt_SLet) {
        __auto_type val = _t19886.data.SLet.val;
#line 250 "src/proof_emit.tr"
        return _expr_needs_own(val, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
    } else if (_t19886.tag == HirStmt_SExpr) {
        __auto_type e = _t19886.data.SExpr.expr;
#line 252 "src/proof_emit.tr"
        return _expr_needs_own(e, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
    } else if (_t19886.tag == HirStmt_SFree) {
        __auto_type nm = _t19886.data.SFree.name;
#line 254 "src/proof_emit.tr"
        bool _trret3315 = _tr_str_eqv((nm), (pname));
        return _trret3315;
    } else if (_t19886.tag == HirStmt_SIf) {
        __auto_type c = _t19886.data.SIf.cond;
__auto_type tb = _t19886.data.SIf.then_b;
__auto_type eb = _t19886.data.SIf.else_b;
#line 256 "src/proof_emit.tr"
        if (_expr_needs_own(c, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)) {
#line 256 "src/proof_emit.tr"
            return true;
        }
#line 257 "src/proof_emit.tr"
        bool _trret3316 = (_block_needs_own(tb, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own) || _block_needs_own(eb, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own));
        return _trret3316;
    } else if (_t19886.tag == HirStmt_SWhile) {
        __auto_type c = _t19886.data.SWhile.cond;
__auto_type body = _t19886.data.SWhile.body;
#line 259 "src/proof_emit.tr"
        if (_expr_needs_own(c, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)) {
#line 259 "src/proof_emit.tr"
            return true;
        }
#line 260 "src/proof_emit.tr"
        bool _trret3317 = _block_needs_own(body, pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own);
        return _trret3317;
    } else if (1) {
        __auto_type _ = _t19886;
#line 262 "src/proof_emit.tr"
        return false;
    }
}

__attribute__((hot)) bool _block_needs_own(HirBlock* b, TrStr pname, List_TrStr* cls_names, List_TrStr* cls_own_fld, List_TrStr* fn_names, List_i64* fn_param_cnt, List_i64* needs_own) {
#line 265 "src/proof_emit.tr"
    long long i = 0LL;
#line 266 "src/proof_emit.tr"
    while ((i < b->stmts->len)) {
#line 267 "src/proof_emit.tr"
        if (_stmt_needs_own(((HirStmt*)List_ptr_get(b->stmts, i)), pname, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)) {
#line 268 "src/proof_emit.tr"
            return true;
        }
#line 269 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 270 "src/proof_emit.tr"
    return false;
}

__attribute__((hot)) bool _scan_call_reuse_expr(HirExpr* e, List_ptr* rest_stmts, long long rest_idx, bool in_loop, List_TrStr* param_names, List_TrStr* fn_names, List_i64* fn_param_cnt, List_i64* force_cpy) {
#line 273 "src/proof_emit.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 273 "src/proof_emit.tr"
        return false;
    }
#line 274 "src/proof_emit.tr"
    __auto_type _t19892 = _TR_PTR_DEREF(e);
    if (_t19892.tag == HirExpr_ECall) {
        __auto_type callee = _t19892.data.ECall.callee;
__auto_type args = _t19892.data.ECall.args;
#line 276 "src/proof_emit.tr"
        long long i = 0LL;
#line 277 "src/proof_emit.tr"
        while ((i < args->len)) {
#line 278 "src/proof_emit.tr"
            _scan_call_reuse_expr(((HirExpr*)List_ptr_get(args, i)), rest_stmts, rest_idx, in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
#line 279 "src/proof_emit.tr"
            i = (i + 1LL);
        }
#line 280 "src/proof_emit.tr"
        __auto_type _t19893 = _TR_PTR_DEREF(callee);
        if (_t19893.tag == HirExpr_EIdent) {
            __auto_type cn = _t19893.data.EIdent.name;
#line 282 "src/proof_emit.tr"
            long long fid = _find_str(fn_names, cn);
#line 283 "src/proof_emit.tr"
            if ((fid >= 0LL)) {
#line 284 "src/proof_emit.tr"
                long long j = 0LL;
#line 285 "src/proof_emit.tr"
                while (((j < args->len) && (j < List_i64_get(fn_param_cnt, fid)))) {
#line 286 "src/proof_emit.tr"
                    __auto_type _t19894 = _TR_PTR_DEREF(((HirExpr*)List_ptr_get(args, j)));
                    if (_t19894.tag == HirExpr_EIdent) {
                        __auto_type an = _t19894.data.EIdent.name;
__auto_type aty = _t19894.data.EIdent.ty;
__auto_type is_mv = _t19894.data.EIdent.is_move;
#line 288 "src/proof_emit.tr"
                        if ((aty->is_borrow || _has_str(param_names, an))) {
#line 289 "src/proof_emit.tr"
                            List_i64_set(force_cpy, ((fid * 64LL) + j), 1LL);
                        } else if (((!is_mv) && (in_loop || _stmts_use(rest_stmts, rest_idx, an)))) {
#line 291 "src/proof_emit.tr"
                            List_i64_set(force_cpy, ((fid * 64LL) + j), 1LL);
                        } else {
#line 293 "src/proof_emit.tr"
                            long long k = (j + 1LL);
#line 294 "src/proof_emit.tr"
                            while ((k < args->len)) {
#line 295 "src/proof_emit.tr"
                                if (_expr_uses(((HirExpr*)List_ptr_get(args, k)), an)) {
#line 296 "src/proof_emit.tr"
                                    List_i64_set(force_cpy, ((fid * 64LL) + j), 1LL);
                                }
#line 297 "src/proof_emit.tr"
                                k = (k + 1LL);
                            }
                        }
                    } else if (1) {
                        __auto_type _ = _t19894;
                        /* pass */
                    }
#line 299 "src/proof_emit.tr"
                    j = (j + 1LL);
                }
            }
        } else if (1) {
            __auto_type _ = _t19893;
            /* pass */
        }
#line 301 "src/proof_emit.tr"
        return true;
    } else if (_t19892.tag == HirExpr_EBinOp) {
        __auto_type l = _t19892.data.EBinOp.left;
__auto_type r = _t19892.data.EBinOp.right;
#line 303 "src/proof_emit.tr"
        _scan_call_reuse_expr(l, rest_stmts, rest_idx, in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
#line 304 "src/proof_emit.tr"
        _scan_call_reuse_expr(r, rest_stmts, rest_idx, in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
#line 305 "src/proof_emit.tr"
        return true;
    } else if (_t19892.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t19892.data.EUnaryOp.expr;
#line 307 "src/proof_emit.tr"
        return _scan_call_reuse_expr(x, rest_stmts, rest_idx, in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
    } else if (_t19892.tag == HirExpr_ETryExpr) {
        __auto_type x = _t19892.data.ETryExpr.expr;
#line 309 "src/proof_emit.tr"
        return _scan_call_reuse_expr(x, rest_stmts, rest_idx, in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
    } else if (1) {
        __auto_type _ = _t19892;
#line 311 "src/proof_emit.tr"
        return false;
    }
}

__attribute__((hot)) void _scan_call_reuse_stmts(List_ptr* stmts, bool in_loop, List_TrStr* param_names, List_TrStr* fn_names, List_i64* fn_param_cnt, List_i64* force_cpy) {
#line 314 "src/proof_emit.tr"
    long long i = 0LL;
#line 315 "src/proof_emit.tr"
    while ((i < stmts->len)) {
#line 316 "src/proof_emit.tr"
        HirStmt* sp = ((HirStmt*)List_ptr_get(stmts, i));
#line 317 "src/proof_emit.tr"
        if ((((unsigned long long)(sp)) != ((unsigned long long)(0LL)))) {
#line 318 "src/proof_emit.tr"
            __auto_type _t19895 = _TR_PTR_DEREF(sp);
            if (_t19895.tag == HirStmt_SExpr) {
                __auto_type e = _t19895.data.SExpr.expr;
#line 320 "src/proof_emit.tr"
                _scan_call_reuse_expr(e, stmts, (i + 1LL), in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
            } else if (_t19895.tag == HirStmt_SLet) {
                __auto_type val = _t19895.data.SLet.val;
#line 322 "src/proof_emit.tr"
                _scan_call_reuse_expr(val, stmts, (i + 1LL), in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
            } else if (_t19895.tag == HirStmt_SAssign) {
                __auto_type val = _t19895.data.SAssign.val;
#line 324 "src/proof_emit.tr"
                _scan_call_reuse_expr(val, stmts, (i + 1LL), in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
            } else if (_t19895.tag == HirStmt_SReturn) {
                __auto_type val = _t19895.data.SReturn.val;
#line 326 "src/proof_emit.tr"
                _scan_call_reuse_expr(val, stmts, (i + 1LL), in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
            } else if (_t19895.tag == HirStmt_SRaise) {
                __auto_type val = _t19895.data.SRaise.val;
#line 328 "src/proof_emit.tr"
                _scan_call_reuse_expr(val, stmts, (i + 1LL), in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
            } else if (_t19895.tag == HirStmt_SIf) {
                __auto_type c = _t19895.data.SIf.cond;
__auto_type tb = _t19895.data.SIf.then_b;
__auto_type eb = _t19895.data.SIf.else_b;
#line 330 "src/proof_emit.tr"
                _scan_call_reuse_expr(c, stmts, (i + 1LL), in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
#line 331 "src/proof_emit.tr"
                _scan_call_reuse_stmts(tb->stmts, in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
#line 332 "src/proof_emit.tr"
                _scan_call_reuse_stmts(eb->stmts, in_loop, param_names, fn_names, fn_param_cnt, force_cpy);
            } else if (_t19895.tag == HirStmt_SWhile) {
                __auto_type c = _t19895.data.SWhile.cond;
__auto_type body = _t19895.data.SWhile.body;
#line 334 "src/proof_emit.tr"
                _scan_call_reuse_expr(c, stmts, (i + 1LL), true, param_names, fn_names, fn_param_cnt, force_cpy);
#line 335 "src/proof_emit.tr"
                _scan_call_reuse_stmts(body->stmts, true, param_names, fn_names, fn_param_cnt, force_cpy);
            } else if (1) {
                __auto_type _ = _t19895;
                /* pass */
            }
        }
#line 337 "src/proof_emit.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) TrStr _format_lean_stmt_list(List_TrStr* stmts, TrStr indent) {
#line 1487 "src/proof_emit.tr"
    if ((stmts->len == 0LL)) {
#line 1488 "src/proof_emit.tr"
        return _tr_str_lit_len("[]", 2LL);
    }
#line 1489 "src/proof_emit.tr"
    StringBuilder* sb = StringBuilder_init(((stmts->len * 24LL) + 16LL));
#line 1490 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("[", 1LL));
#line 1491 "src/proof_emit.tr"
    long long i = 0LL;
#line 1492 "src/proof_emit.tr"
    while ((i < stmts->len)) {
#line 1493 "src/proof_emit.tr"
        if ((i > 0LL)) {
#line 1494 "src/proof_emit.tr"
            StringBuilder_append(sb, _tr_str_lit_len(",\n", 2LL));
#line 1495 "src/proof_emit.tr"
            StringBuilder_append(sb, indent);
        }
#line 1496 "src/proof_emit.tr"
        ({ TrStr _sbt_t19896 = (List_TrStr_get(stmts, i)); StringBuilder_append(sb, _sbt_t19896); _tr_str_release(_sbt_t19896); });
#line 1497 "src/proof_emit.tr"
        i = (i + 1LL);
    }
#line 1498 "src/proof_emit.tr"
    StringBuilder_append(sb, _tr_str_lit_len("]", 1LL));
#line 1499 "src/proof_emit.tr"
    return ({ StringObj* _uf_t19897 = (StringBuilder_to_string(sb)); __auto_type _wr = (StringObj_as_str(_uf_t19897)); { if (_uf_t19897) { if (_uf_t19897->data) _tr_free(_uf_t19897->data); _tr_free(_uf_t19897); } } _wr; });
}

__attribute__((hot)) TrStr _mode_str(long long m) {
#line 1502 "src/proof_emit.tr"
    if ((m == _MODE_BOR())) {
#line 1502 "src/proof_emit.tr"
        return _tr_str_lit_len(".bor", 4LL);
    }
#line 1503 "src/proof_emit.tr"
    if ((m == _MODE_CPY())) {
#line 1503 "src/proof_emit.tr"
        return _tr_str_lit_len(".cpy", 4LL);
    }
#line 1504 "src/proof_emit.tr"
    return _tr_str_lit_len(".mov", 4LL);
}

__attribute__((hot)) ProofEmitResult* emit_lean_proof(HirProgram* hir, MirSummary* msum, TrStr src_path) {
#line 1507 "src/proof_emit.tr"
    if ((hir->extern_funcs->len > 0LL)) {
#line 1508 "src/proof_emit.tr"
        return ({ TrStr _at_t19898 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("extern function declaration '", 29LL)), (((HirFunction*)List_ptr_get(hir->extern_funcs, 0LL))->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core (§8 A5)", 34LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t19898)); _tr_str_release(_at_t19898); _wr; });
    }
#line 1509 "src/proof_emit.tr"
    if ((hir->enums->len > 0LL)) {
#line 1510 "src/proof_emit.tr"
        return ({ TrStr _at_t19899 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("enum declaration '", 18LL)), (((HirEnum*)List_ptr_get(hir->enums, 0LL))->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t19899)); _tr_str_release(_at_t19899); _wr; });
    }
#line 1511 "src/proof_emit.tr"
    if ((hir->interfaces->len > 0LL)) {
#line 1512 "src/proof_emit.tr"
        return ({ TrStr _at_t19900 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("interface declaration '", 23LL)), (((HirInterface*)List_ptr_get(hir->interfaces, 0LL))->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t19900)); _tr_str_release(_at_t19900); _wr; });
    }
#line 1513 "src/proof_emit.tr"
    if ((hir->decorator_defs->len > 0LL)) {
#line 1514 "src/proof_emit.tr"
        return ({ TrStr _at_t19901 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("decorator definition '", 22LL)), (((HirFunction*)List_ptr_get(hir->decorator_defs, 0LL))->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t19901)); _tr_str_release(_at_t19901); _wr; });
    }
#line 1516 "src/proof_emit.tr"
    List_TrStr* cls_names = (void*)List_TrStr_new();
#line 1517 "src/proof_emit.tr"
    List_TrStr* cls_own_fld = (void*)List_TrStr_new();
#line 1518 "src/proof_emit.tr"
    List_bool* cls_has_own = (void*)List_bool_new();
#line 1519 "src/proof_emit.tr"
    long long ci = 0LL;
#line 1520 "src/proof_emit.tr"
    while ((ci < hir->classes->len)) {
#line 1521 "src/proof_emit.tr"
        HirClass* cls = ((HirClass*)List_ptr_get(hir->classes, ci));
#line 1522 "src/proof_emit.tr"
        if ((cls->base_classes->len > 0LL)) {
#line 1523 "src/proof_emit.tr"
            ProofEmitResult* _trret3330 = ({ TrStr _at_t19905 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("class inheritance on '", 22LL)), (cls->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t19905)); _tr_str_release(_at_t19905); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            return _trret3330;
        }
#line 1524 "src/proof_emit.tr"
        if ((cls->iface_names->len > 0LL)) {
#line 1525 "src/proof_emit.tr"
            ProofEmitResult* _trret3331 = ({ TrStr _at_t19906 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("interface impl on '", 19LL)), (cls->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t19906)); _tr_str_release(_at_t19906); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            return _trret3331;
        }
#line 1526 "src/proof_emit.tr"
        if ((cls->methods->len > 0LL)) {
#line 1527 "src/proof_emit.tr"
            ProofEmitResult* _trret3332 = ({ __auto_type _ord_t19907 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("method '", 8LL)), (cls->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19908 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t19907); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (((HirFunction*)List_ptr_get(cls->methods, 0LL))->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t19908)); _tr_str_release(_at_t19908); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            return _trret3332;
        }
#line 1528 "src/proof_emit.tr"
        TrStr own_fld = _tr_str_lit_len("", 0LL);
#line 1529 "src/proof_emit.tr"
        long long own_cnt = 0LL;
#line 1530 "src/proof_emit.tr"
        long long fi = 0LL;
#line 1531 "src/proof_emit.tr"
        while ((fi < cls->fields->len)) {
#line 1532 "src/proof_emit.tr"
            HirField* f = ((HirField*)List_ptr_get(cls->fields, fi));
#line 1533 "src/proof_emit.tr"
            if (({ TrStr _apt_t19909 = _tr_str_retain(f->ty->name); __auto_type _wr = (_is_unsupported_ty_name(_apt_t19909)); _tr_str_release(_apt_t19909); _wr; })) {
#line 1534 "src/proof_emit.tr"
                ProofEmitResult* _trret3333 = ({ TrStr _at_t19910 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("field '", 7LL)), (cls->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (f->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' of type '", 11LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (f->ty->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t19910)); _tr_str_release(_at_t19910); _wr; });
                List_TrStr_free(cls_names);
                List_TrStr_free(cls_own_fld);
                List_bool_free(cls_has_own);
                _tr_str_release(own_fld);
                return _trret3333;
            }
#line 1535 "src/proof_emit.tr"
            if (({ TrStr _apt_t19911 = _tr_str_retain(f->ty->name); __auto_type _wr = ((!_is_scalar_ty_name(_apt_t19911))); _tr_str_release(_apt_t19911); _wr; })) {
#line 1536 "src/proof_emit.tr"
                own_cnt = (own_cnt + 1LL);
#line 1537 "src/proof_emit.tr"
                TrStr _strtmp_t19912 = _tr_str_retain(f->name);
                _tr_str_release(own_fld);
                own_fld = _strtmp_t19912;
            }
#line 1538 "src/proof_emit.tr"
            fi = (fi + 1LL);
        }
#line 1539 "src/proof_emit.tr"
        if ((own_cnt > 1LL)) {
#line 1540 "src/proof_emit.tr"
            ProofEmitResult* _trret3334 = ({ __auto_type _ord_t19913 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("class '", 7LL)), (cls->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' has ", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19914 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t19913); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(own_cnt)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" owned heap fields; Tauraro.Core.Cell models at most 1 owning field (fld)", 73LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t19914)); _tr_str_release(_at_t19914); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            _tr_str_release(own_fld);
            return _trret3334;
        }
#line 1541 "src/proof_emit.tr"
        ({ TrStr _apt_t19915 = _tr_str_retain(cls->name); List_TrStr_append(cls_names, _apt_t19915); _tr_str_release(_apt_t19915); });
#line 1542 "src/proof_emit.tr"
        List_TrStr_append(cls_own_fld, own_fld);
#line 1543 "src/proof_emit.tr"
        List_bool_append(cls_has_own, (own_cnt == 1LL));
#line 1544 "src/proof_emit.tr"
        ci = (ci + 1LL);
        _tr_str_release(own_fld);
    }
#line 1546 "src/proof_emit.tr"
    List_TrStr* fn_names = (void*)List_TrStr_new();
#line 1547 "src/proof_emit.tr"
    List_i64* fn_param_cnt = (void*)List_i64_new();
#line 1548 "src/proof_emit.tr"
    long long main_idx = (-1LL);
#line 1549 "src/proof_emit.tr"
    long long fni = 0LL;
#line 1550 "src/proof_emit.tr"
    while ((fni < hir->functions->len)) {
#line 1551 "src/proof_emit.tr"
        HirFunction* hf = ((HirFunction*)List_ptr_get(hir->functions, fni));
#line 1552 "src/proof_emit.tr"
        if (hf->is_unsafe) {
#line 1553 "src/proof_emit.tr"
            ProofEmitResult* _trret3335 = ({ TrStr _at_t19918 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unsafe function '", 17LL)), (hf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core (§8 A5)", 34LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t19918)); _tr_str_release(_at_t19918); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            return _trret3335;
        }
#line 1554 "src/proof_emit.tr"
        if (hf->is_extern) {
#line 1555 "src/proof_emit.tr"
            ProofEmitResult* _trret3336 = ({ TrStr _at_t19919 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("extern function '", 17LL)), (hf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core (§8 A5)", 34LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t19919)); _tr_str_release(_at_t19919); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            return _trret3336;
        }
#line 1556 "src/proof_emit.tr"
        if (hf->is_async) {
#line 1557 "src/proof_emit.tr"
            ProofEmitResult* _trret3337 = ({ TrStr _at_t19920 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("async function '", 16LL)), (hf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t19920)); _tr_str_release(_at_t19920); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            return _trret3337;
        }
#line 1558 "src/proof_emit.tr"
        if (hf->is_variadic) {
#line 1559 "src/proof_emit.tr"
            ProofEmitResult* _trret3338 = ({ TrStr _at_t19921 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("variadic function '", 19LL)), (hf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t19921)); _tr_str_release(_at_t19921); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            return _trret3338;
        }
#line 1560 "src/proof_emit.tr"
        if (hf->is_decorator) {
#line 1561 "src/proof_emit.tr"
            ProofEmitResult* _trret3339 = ({ TrStr _at_t19922 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("decorator function '", 20LL)), (hf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t19922)); _tr_str_release(_at_t19922); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            return _trret3339;
        }
#line 1562 "src/proof_emit.tr"
        if ((hf->generics->len > 0LL)) {
#line 1563 "src/proof_emit.tr"
            ProofEmitResult* _trret3340 = ({ TrStr _at_t19923 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("generic function '", 18LL)), (hf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t19923)); _tr_str_release(_at_t19923); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            return _trret3340;
        }
#line 1564 "src/proof_emit.tr"
        if ((hf->params->len > 64LL)) {
#line 1565 "src/proof_emit.tr"
            ProofEmitResult* _trret3341 = ({ TrStr _at_t19924 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("function '", 10LL)), (hf->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' has > 64 parameters", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t19924)); _tr_str_release(_at_t19924); _wr; });
            List_TrStr_free(cls_names);
            List_TrStr_free(cls_own_fld);
            List_bool_free(cls_has_own);
            List_TrStr_free(fn_names);
            List_i64_free(fn_param_cnt);
            return _trret3341;
        }
#line 1566 "src/proof_emit.tr"
        long long pi = 0LL;
#line 1567 "src/proof_emit.tr"
        while ((pi < hf->params->len)) {
#line 1568 "src/proof_emit.tr"
            AstType* pty = ((HirParam*)List_ptr_get(hf->params, pi))->ty;
#line 1569 "src/proof_emit.tr"
            if (({ TrStr _apt_t19925 = _tr_str_retain(pty->name); __auto_type _wr = (_is_unsupported_ty_name(_apt_t19925)); _tr_str_release(_apt_t19925); _wr; })) {
#line 1570 "src/proof_emit.tr"
                ProofEmitResult* _trret3342 = ({ __auto_type _ord_t19926 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("parameter '", 11LL)), (((HirParam*)List_ptr_get(hf->params, pi))->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' of type '", 11LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t19927 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t19926); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (pty->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' in '", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19928 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t19927); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (hf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is outside Tauraro.Core", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ProofEmitResult_fail(_at_t19928)); _tr_str_release(_at_t19928); _wr; });
                List_TrStr_free(cls_names);
                List_TrStr_free(cls_own_fld);
                List_bool_free(cls_has_own);
                List_TrStr_free(fn_names);
                List_i64_free(fn_param_cnt);
                return _trret3342;
            }
#line 1571 "src/proof_emit.tr"
            pi = (pi + 1LL);
        }
#line 1572 "src/proof_emit.tr"
        if (_tr_str_eqv((hf->name), (_tr_str_lit_len("main", 4LL)))) {
#line 1573 "src/proof_emit.tr"
            main_idx = fni;
        }
#line 1574 "src/proof_emit.tr"
        ({ TrStr _apt_t19929 = _tr_str_retain(hf->name); List_TrStr_append(fn_names, _apt_t19929); _tr_str_release(_apt_t19929); });
#line 1575 "src/proof_emit.tr"
        List_i64_append(fn_param_cnt, hf->params->len);
#line 1576 "src/proof_emit.tr"
        fni = (fni + 1LL);
    }
#line 1578 "src/proof_emit.tr"
    long long total_slots = (hir->functions->len * 64LL);
#line 1579 "src/proof_emit.tr"
    List_i64* needs_own = (void*)List_i64_new();
#line 1580 "src/proof_emit.tr"
    List_i64* force_cpy = (void*)List_i64_new();
#line 1581 "src/proof_emit.tr"
    List_i64* fn_modes = (void*)List_i64_new();
#line 1582 "src/proof_emit.tr"
    long long zi = 0LL;
#line 1583 "src/proof_emit.tr"
    { long long _ar_n_t19933 = (long long)(total_slots); if (zi >= 0LL && zi < _ar_n_t19933 && (unsigned long long)(_ar_n_t19933 - zi) <= 16000000ULL) { if (needs_own) List_i64_reserve(needs_own, (long long)needs_own->len + (_ar_n_t19933 - zi)); if (force_cpy) List_i64_reserve(force_cpy, (long long)force_cpy->len + (_ar_n_t19933 - zi)); if (fn_modes) List_i64_reserve(fn_modes, (long long)fn_modes->len + (_ar_n_t19933 - zi)); } }
    while ((zi < total_slots)) {
#line 1584 "src/proof_emit.tr"
        List_i64_append(needs_own, 0LL);
#line 1585 "src/proof_emit.tr"
        List_i64_append(force_cpy, 0LL);
#line 1586 "src/proof_emit.tr"
        List_i64_append(fn_modes, _MODE_BOR());
#line 1587 "src/proof_emit.tr"
        zi = (zi + 1LL);
    }
#line 1589 "src/proof_emit.tr"
    long long si = 0LL;
#line 1590 "src/proof_emit.tr"
    while ((si < hir->functions->len)) {
#line 1591 "src/proof_emit.tr"
        HirFunction* hf = ((HirFunction*)List_ptr_get(hir->functions, si));
#line 1592 "src/proof_emit.tr"
        long long pi = 0LL;
#line 1593 "src/proof_emit.tr"
        while ((pi < hf->params->len)) {
#line 1594 "src/proof_emit.tr"
            HirParam* p = ((HirParam*)List_ptr_get(hf->params, pi));
#line 1595 "src/proof_emit.tr"
            if ((!p->ty->is_borrow)) {
#line 1596 "src/proof_emit.tr"
                TrStr mk = ({ __auto_type _ord_t19934 = (_tr_strx_concatv((hf->name), (_tr_str_lit_len("#", 1LL)))); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t19934); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pi)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
#line 1597 "src/proof_emit.tr"
                if ((_tr_dict_containsv(msum->consumes, mk) && ((bool)(uintptr_t)_tr_dict_getv(msum->consumes, mk)))) {
#line 1598 "src/proof_emit.tr"
                    List_i64_set(needs_own, ((si * 64LL) + pi), 1LL);
                }
#line 1599 "src/proof_emit.tr"
                if (({ __auto_type _ord_t19936 = (hf->body); TrStr _apt_t19935 = _tr_str_retain(p->name); __auto_type _wr = (_block_needs_own(_ord_t19936, _apt_t19935, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)); _tr_str_release(_apt_t19935); _wr; })) {
#line 1600 "src/proof_emit.tr"
                    List_i64_set(needs_own, ((si * 64LL) + pi), 1LL);
                }
                _tr_str_release(mk);
            }
#line 1601 "src/proof_emit.tr"
            pi = (pi + 1LL);
        }
#line 1602 "src/proof_emit.tr"
        si = (si + 1LL);
    }
#line 1604 "src/proof_emit.tr"
    bool changed = true;
#line 1605 "src/proof_emit.tr"
    long long iters = 0LL;
#line 1606 "src/proof_emit.tr"
    while ((changed && (iters < 8LL))) {
#line 1607 "src/proof_emit.tr"
        changed = false;
#line 1608 "src/proof_emit.tr"
        iters = (iters + 1LL);
#line 1609 "src/proof_emit.tr"
        long long fi = 0LL;
#line 1610 "src/proof_emit.tr"
        while ((fi < hir->functions->len)) {
#line 1611 "src/proof_emit.tr"
            HirFunction* hf = ((HirFunction*)List_ptr_get(hir->functions, fi));
#line 1612 "src/proof_emit.tr"
            long long pi = 0LL;
#line 1613 "src/proof_emit.tr"
            while ((pi < hf->params->len)) {
#line 1614 "src/proof_emit.tr"
                HirParam* p = ((HirParam*)List_ptr_get(hf->params, pi));
#line 1615 "src/proof_emit.tr"
                if (((!p->ty->is_borrow) && (List_i64_get(needs_own, ((fi * 64LL) + pi)) == 0LL))) {
#line 1616 "src/proof_emit.tr"
                    if (({ __auto_type _ord_t19938 = (hf->body); TrStr _apt_t19937 = _tr_str_retain(p->name); __auto_type _wr = (_block_needs_own(_ord_t19938, _apt_t19937, cls_names, cls_own_fld, fn_names, fn_param_cnt, needs_own)); _tr_str_release(_apt_t19937); _wr; })) {
#line 1617 "src/proof_emit.tr"
                        List_i64_set(needs_own, ((fi * 64LL) + pi), 1LL);
#line 1618 "src/proof_emit.tr"
                        changed = true;
                    }
                }
#line 1619 "src/proof_emit.tr"
                pi = (pi + 1LL);
            }
#line 1620 "src/proof_emit.tr"
            fi = (fi + 1LL);
        }
    }
#line 1622 "src/proof_emit.tr"
    long long ri = 0LL;
#line 1623 "src/proof_emit.tr"
    while ((ri < hir->functions->len)) {
#line 1624 "src/proof_emit.tr"
        HirFunction* hf = ((HirFunction*)List_ptr_get(hir->functions, ri));
#line 1625 "src/proof_emit.tr"
        List_TrStr* pnames = (void*)List_TrStr_new();
#line 1626 "src/proof_emit.tr"
        long long pi = 0LL;
#line 1627 "src/proof_emit.tr"
        while ((pi < hf->params->len)) {
#line 1628 "src/proof_emit.tr"
            ({ TrStr _apt_t19939 = _tr_str_retain(((HirParam*)List_ptr_get(hf->params, pi))->name); List_TrStr_append(pnames, _apt_t19939); _tr_str_release(_apt_t19939); });
#line 1629 "src/proof_emit.tr"
            pi = (pi + 1LL);
        }
#line 1630 "src/proof_emit.tr"
        _scan_call_reuse_stmts(hf->body->stmts, false, pnames, fn_names, fn_param_cnt, force_cpy);
#line 1631 "src/proof_emit.tr"
        ri = (ri + 1LL);
        List_TrStr_free(pnames);
    }
#line 1632 "src/proof_emit.tr"
    ({ __auto_type _ord_t19943 = (hir->top_level_stmts); List_TrStr* _act_t19941 = ((void*)List_TrStr_new()); _scan_call_reuse_stmts(_ord_t19943, false, _act_t19941, fn_names, fn_param_cnt, force_cpy); _tr_drop_val((void*)_act_t19941, ({ static const _TrDropDesc _tdd_t19942 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t19942; })); });
#line 1634 "src/proof_emit.tr"
    long long mi = 0LL;
#line 1635 "src/proof_emit.tr"
    while ((mi < hir->functions->len)) {
#line 1636 "src/proof_emit.tr"
        HirFunction* hf = ((HirFunction*)List_ptr_get(hir->functions, mi));
#line 1637 "src/proof_emit.tr"
        long long pi = 0LL;
#line 1638 "src/proof_emit.tr"
        while ((pi < hf->params->len)) {
#line 1639 "src/proof_emit.tr"
            HirParam* p = ((HirParam*)List_ptr_get(hf->params, pi));
#line 1640 "src/proof_emit.tr"
            if (p->ty->is_borrow) {
#line 1641 "src/proof_emit.tr"
                List_i64_set(fn_modes, ((mi * 64LL) + pi), _MODE_BOR());
            } else if ((List_i64_get(needs_own, ((mi * 64LL) + pi)) != 0LL)) {
#line 1643 "src/proof_emit.tr"
                if ((List_i64_get(force_cpy, ((mi * 64LL) + pi)) != 0LL)) {
#line 1644 "src/proof_emit.tr"
                    List_i64_set(fn_modes, ((mi * 64LL) + pi), _MODE_CPY());
                } else {
#line 1646 "src/proof_emit.tr"
                    List_i64_set(fn_modes, ((mi * 64LL) + pi), _MODE_MOV());
                }
            } else {
#line 1648 "src/proof_emit.tr"
                List_i64_set(fn_modes, ((mi * 64LL) + pi), _MODE_BOR());
            }
#line 1649 "src/proof_emit.tr"
            pi = (pi + 1LL);
        }
#line 1650 "src/proof_emit.tr"
        mi = (mi + 1LL);
    }
#line 1652 "src/proof_emit.tr"
    long long max_n = 1LL;
#line 1653 "src/proof_emit.tr"
    long long total_stmts = 0LL;
#line 1654 "src/proof_emit.tr"
    bool any_store = false;
#line 1655 "src/proof_emit.tr"
    List_TrStr* fn_defs_lean = (void*)List_TrStr_new();
#line 1657 "src/proof_emit.tr"
    long long li = 0LL;
#line 1658 "src/proof_emit.tr"
    while ((li < hir->functions->len)) {
#line 1659 "src/proof_emit.tr"
        HirFunction* hf = ((HirFunction*)List_ptr_get(hir->functions, li));
#line 1660 "src/proof_emit.tr"
        bool is_th = (!_tr_str_eqv((hf->throws_ty->name), (_tr_str_lit_len("", 0LL))));
#line 1661 "src/proof_emit.tr"
        LowerCtx* ctx = ({ TrStr _apt_t19945 = _tr_str_retain(hf->name); __auto_type _wr = (LowerCtx_init(_apt_t19945, true, is_th, fn_names, fn_param_cnt, fn_modes, cls_names, cls_own_fld, cls_has_own)); _tr_str_release(_apt_t19945); _wr; });
#line 1662 "src/proof_emit.tr"
        long long pbi = 0LL;
#line 1663 "src/proof_emit.tr"
        while ((pbi < hf->proven_borrows->len)) {
#line 1664 "src/proof_emit.tr"
            ({ TrStr _ord_t19946 = (List_TrStr_get(hf->proven_borrows, pbi)); List_TrStr_append(ctx->proven_borrows, _ord_t19946); _tr_str_release(_ord_t19946); });
#line 1665 "src/proof_emit.tr"
            pbi = (pbi + 1LL);
        }
#line 1666 "src/proof_emit.tr"
        StringBuilder* psb = StringBuilder_init(64LL);
#line 1667 "src/proof_emit.tr"
        StringBuilder_append(psb, _tr_str_lit_len("[", 1LL));
#line 1668 "src/proof_emit.tr"
        long long pi = 0LL;
#line 1669 "src/proof_emit.tr"
        while ((pi < hf->params->len)) {
#line 1670 "src/proof_emit.tr"
            HirParam* p = ((HirParam*)List_ptr_get(hf->params, pi));
#line 1671 "src/proof_emit.tr"
            long long m = List_i64_get(fn_modes, ((li * 64LL) + pi));
#line 1672 "src/proof_emit.tr"
            long long ps = ({ TrStr _apt_t19947 = _tr_str_retain(p->name); TrStr _apt_t19948 = _tr_str_retain(p->ty->name); __auto_type _wr = (LowerCtx_bind_var(ctx, _apt_t19947, _apt_t19948, true)); _tr_str_release(_apt_t19947); _tr_str_release(_apt_t19948); _wr; });
#line 1673 "src/proof_emit.tr"
            if ((m == _MODE_BOR())) {
#line 1674 "src/proof_emit.tr"
                ({ __auto_type _ord_t19949 = (_ST_PAR()); List_i64_set(ctx->slot_state, ps, _ord_t19949); });
            } else {
#line 1676 "src/proof_emit.tr"
                ({ __auto_type _ord_t19950 = (_ST_OWN()); List_i64_set(ctx->slot_state, ps, _ord_t19950); });
            }
#line 1677 "src/proof_emit.tr"
            if ((pi > 0LL)) {
#line 1677 "src/proof_emit.tr"
                StringBuilder_append(psb, _tr_str_lit_len(", ", 2LL));
            }
#line 1678 "src/proof_emit.tr"
            StringBuilder_append(psb, _tr_str_lit_len("(", 1LL));
#line 1679 "src/proof_emit.tr"
            ({ TrStr _sbt_t19951 = (_tr_str_wrap(_tr_int_to_str((long long)(ps)))); StringBuilder_append(psb, _sbt_t19951); _tr_str_release(_sbt_t19951); });
#line 1680 "src/proof_emit.tr"
            StringBuilder_append(psb, _tr_str_lit_len(", ", 2LL));
#line 1681 "src/proof_emit.tr"
            ({ TrStr _sbt_t19952 = (_mode_str(m)); StringBuilder_append(psb, _sbt_t19952); _tr_str_release(_sbt_t19952); });
#line 1682 "src/proof_emit.tr"
            StringBuilder_append(psb, _tr_str_lit_len(")", 1LL));
#line 1683 "src/proof_emit.tr"
            pi = (pi + 1LL);
        }
#line 1684 "src/proof_emit.tr"
        StringBuilder_append(psb, _tr_str_lit_len("]", 1LL));
#line 1686 "src/proof_emit.tr"
        List_TrStr* body_out = (void*)List_TrStr_new();
#line 1687 "src/proof_emit.tr"
        LowerCtx_lower_stmts(ctx, hf->body->stmts, body_out);
#line 1688 "src/proof_emit.tr"
        if ((!_tr_str_eqv((ctx->err), (_tr_str_lit_len("", 0LL))))) {
#line 1689 "src/proof_emit.tr"
            ProofEmitResult* _trret3343 = ({ TrStr _apt_t19954 = _tr_str_retain(ctx->err); __auto_type _wr = (ProofEmitResult_fail(_apt_t19954)); _tr_str_release(_apt_t19954); _wr; });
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
            return _trret3343;
        }
#line 1690 "src/proof_emit.tr"
        if ((!ctx->exited)) {
#line 1691 "src/proof_emit.tr"
            long long rs = LowerCtx_alloc_tmp(ctx);
#line 1692 "src/proof_emit.tr"
            ({ TrStr _at_t19955 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(rs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("alloc ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" 0", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(ctx, body_out, _at_t19955); _tr_str_release(_at_t19955); });
#line 1693 "src/proof_emit.tr"
            ({ __auto_type _ord_t19956 = (_ST_OWN()); List_i64_set(ctx->slot_state, rs, _ord_t19956); });
#line 1694 "src/proof_emit.tr"
            LowerCtx_close_all_borrows(ctx, body_out);
#line 1695 "src/proof_emit.tr"
            ({ TrStr _at_t19957 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(rs)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("ret ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(ctx, body_out, _at_t19957); _tr_str_release(_at_t19957); });
        }
#line 1697 "src/proof_emit.tr"
        if ((ctx->max_slot > max_n)) {
#line 1697 "src/proof_emit.tr"
            max_n = ctx->max_slot;
        }
#line 1698 "src/proof_emit.tr"
        total_stmts = (total_stmts + ctx->n_stmts);
#line 1699 "src/proof_emit.tr"
        if (ctx->has_store) {
#line 1699 "src/proof_emit.tr"
            any_store = true;
        }
#line 1701 "src/proof_emit.tr"
        StringBuilder* fsb = StringBuilder_init(128LL);
#line 1702 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len("def fn_", 7LL));
#line 1703 "src/proof_emit.tr"
        ({ TrStr _sbt_t19958 = (_tr_str_wrap(_tr_int_to_str((long long)(li)))); StringBuilder_append(fsb, _sbt_t19958); _tr_str_release(_sbt_t19958); });
#line 1704 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(" : FnDef :=\n  ⟨", 17LL));
#line 1705 "src/proof_emit.tr"
        ({ StringObj* _uf_t19959 = (StringBuilder_to_string(psb)); TrStr _sbt_t19960 = (StringObj_as_str(_uf_t19959)); StringBuilder_append(fsb, _sbt_t19960); _tr_str_release(_sbt_t19960); { if (_uf_t19959) { if (_uf_t19959->data) _tr_free(_uf_t19959->data); _tr_free(_uf_t19959); } } });
#line 1706 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len(",\n   ", 5LL));
#line 1707 "src/proof_emit.tr"
        ({ TrStr _sbt_t19961 = (_format_lean_stmt_list(body_out, _tr_str_lit_len("    ", 4LL))); StringBuilder_append(fsb, _sbt_t19961); _tr_str_release(_sbt_t19961); });
#line 1708 "src/proof_emit.tr"
        StringBuilder_append(fsb, _tr_str_lit_len("⟩", 3LL));
#line 1709 "src/proof_emit.tr"
        ({ StringObj* _uf_t19962 = (StringBuilder_to_string(fsb)); TrStr _at_t19963 = (StringObj_as_str(_uf_t19962)); List_TrStr_append(fn_defs_lean, _at_t19963); _tr_str_release(_at_t19963); { if (_uf_t19962) { if (_uf_t19962->data) _tr_free(_uf_t19962->data); _tr_free(_uf_t19962); } } });
#line 1710 "src/proof_emit.tr"
        li = (li + 1LL);
        _tr_obj_release(ctx, _trdrop_LowerCtx);
        List_TrStr_free(body_out);
        StringBuilder__tr_fn_free(psb);
        StringBuilder__tr_fn_free(fsb);
    }
#line 1712 "src/proof_emit.tr"
    LowerCtx* mctx = LowerCtx_init(_tr_str_lit_len("<main>", 6LL), false, false, fn_names, fn_param_cnt, fn_modes, cls_names, cls_own_fld, cls_has_own);
#line 1713 "src/proof_emit.tr"
    List_TrStr* main_out = (void*)List_TrStr_new();
#line 1714 "src/proof_emit.tr"
    if ((hir->top_level_stmts->len > 0LL)) {
#line 1715 "src/proof_emit.tr"
        LowerCtx_lower_stmts(mctx, hir->top_level_stmts, main_out);
#line 1716 "src/proof_emit.tr"
        if ((!_tr_str_eqv((mctx->err), (_tr_str_lit_len("", 0LL))))) {
#line 1717 "src/proof_emit.tr"
            ProofEmitResult* _trret3344 = ({ TrStr _apt_t19965 = _tr_str_retain(mctx->err); __auto_type _wr = (ProofEmitResult_fail(_apt_t19965)); _tr_str_release(_apt_t19965); _wr; });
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
            return _trret3344;
        }
#line 1718 "src/proof_emit.tr"
        if ((!mctx->exited)) {
#line 1719 "src/proof_emit.tr"
            LowerCtx_close_scope(mctx, 0LL, main_out);
#line 1720 "src/proof_emit.tr"
            LowerCtx_close_all_borrows(mctx, main_out);
        }
    } else if ((main_idx >= 0LL)) {
#line 1722 "src/proof_emit.tr"
        if ((List_i64_get(fn_param_cnt, main_idx) != 0LL)) {
#line 1723 "src/proof_emit.tr"
            ProofEmitResult* _trret3345 = ProofEmitResult_fail(_tr_str_lit_len("main() with parameters is outside Tauraro.Core entry model", 58LL));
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
            return _trret3345;
        }
#line 1724 "src/proof_emit.tr"
        long long rt = LowerCtx_alloc_tmp(mctx);
#line 1725 "src/proof_emit.tr"
        ({ __auto_type _ord_t19966 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(rt)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("call ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t19967 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t19966); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(main_idx)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" []", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); LowerCtx_emit_stmt(mctx, main_out, _at_t19967); _tr_str_release(_at_t19967); });
#line 1726 "src/proof_emit.tr"
        ({ __auto_type _ord_t19968 = (_ST_OWN()); List_i64_set(mctx->slot_state, rt, _ord_t19968); });
#line 1727 "src/proof_emit.tr"
        ({ TrStr _at_t19969 = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(rt)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); LowerCtx_emit_stmt(mctx, main_out, _at_t19969); _tr_str_release(_at_t19969); });
#line 1728 "src/proof_emit.tr"
        ({ __auto_type _ord_t19970 = (_ST_NONE()); List_i64_set(mctx->slot_state, rt, _ord_t19970); });
    }
#line 1729 "src/proof_emit.tr"
    if ((mctx->max_slot > max_n)) {
#line 1729 "src/proof_emit.tr"
        max_n = mctx->max_slot;
    }
#line 1730 "src/proof_emit.tr"
    total_stmts = (total_stmts + mctx->n_stmts);
#line 1731 "src/proof_emit.tr"
    if (mctx->has_store) {
#line 1731 "src/proof_emit.tr"
        any_store = true;
    }
#line 1733 "src/proof_emit.tr"
    StringBuilder* lean = StringBuilder_init(4096LL);
#line 1734 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("-- Generated by tauraroc --emit-proof from ", 43LL));
#line 1735 "src/proof_emit.tr"
    ({ TrStr _sbt_t19971 = (_sanitize_comment(src_path)); StringBuilder_append(lean, _sbt_t19971); _tr_str_release(_sbt_t19971); });
#line 1736 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("\n", 1LL));
#line 1737 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("-- Verified by Lean 4.15.0 kernel against Tauraro.Validate (12_formal_core.md §8 A1).\n", 87LL));
#line 1738 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("-- Pure kernel reduction only: no sorry, no admit, no custom axioms, no native_decide.\n", 87LL));
#line 1739 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("import Tauraro.Validate\n\n", 25LL));
#line 1740 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("namespace Tauraro.Emitted\n\n", 27LL));
#line 1741 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("open Tauraro\n", 13LL));
#line 1742 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("open Stmt\n\n", 11LL));
#line 1743 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("def emittedN : Nat := ", 22LL));
#line 1744 "src/proof_emit.tr"
    ({ TrStr _sbt_t19972 = (_tr_str_wrap(_tr_int_to_str((long long)(max_n)))); StringBuilder_append(lean, _sbt_t19972); _tr_str_release(_sbt_t19972); });
#line 1745 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("\n\n", 2LL));
#line 1747 "src/proof_emit.tr"
    long long di = 0LL;
#line 1748 "src/proof_emit.tr"
    while ((di < fn_defs_lean->len)) {
#line 1749 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("-- ", 3LL));
#line 1750 "src/proof_emit.tr"
        ({ TrStr _at_t19973 = (List_TrStr_get(fn_names, di)); TrStr _sbt_t19974 = (_sanitize_comment(_at_t19973)); StringBuilder_append(lean, _sbt_t19974); _tr_str_release(_at_t19973); _tr_str_release(_sbt_t19974); });
#line 1751 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("\n", 1LL));
#line 1752 "src/proof_emit.tr"
        ({ TrStr _sbt_t19975 = (List_TrStr_get(fn_defs_lean, di)); StringBuilder_append(lean, _sbt_t19975); _tr_str_release(_sbt_t19975); });
#line 1753 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("\n\n", 2LL));
#line 1754 "src/proof_emit.tr"
        di = (di + 1LL);
    }
#line 1756 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("def emittedFns : FnList := [", 28LL));
#line 1757 "src/proof_emit.tr"
    long long ti = 0LL;
#line 1758 "src/proof_emit.tr"
    while ((ti < fn_defs_lean->len)) {
#line 1759 "src/proof_emit.tr"
        if ((ti > 0LL)) {
#line 1759 "src/proof_emit.tr"
            StringBuilder_append(lean, _tr_str_lit_len(", ", 2LL));
        }
#line 1760 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("(", 1LL));
#line 1761 "src/proof_emit.tr"
        ({ TrStr _sbt_t19976 = (_tr_str_wrap(_tr_int_to_str((long long)(ti)))); StringBuilder_append(lean, _sbt_t19976); _tr_str_release(_sbt_t19976); });
#line 1762 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len(", fn_", 5LL));
#line 1763 "src/proof_emit.tr"
        ({ TrStr _sbt_t19977 = (_tr_str_wrap(_tr_int_to_str((long long)(ti)))); StringBuilder_append(lean, _sbt_t19977); _tr_str_release(_sbt_t19977); });
#line 1764 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len(")", 1LL));
#line 1765 "src/proof_emit.tr"
        ti = (ti + 1LL);
    }
#line 1766 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("]\n\n", 3LL));
#line 1768 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("def emittedMain : List Stmt :=\n  ", 33LL));
#line 1769 "src/proof_emit.tr"
    ({ TrStr _sbt_t19978 = (_format_lean_stmt_list(main_out, _tr_str_lit_len("   ", 3LL))); StringBuilder_append(lean, _sbt_t19978); _tr_str_release(_sbt_t19978); });
#line 1770 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("\n\n", 2LL));
#line 1772 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("local macro \"emitted_valnorm\" : tactic => `(tactic| (\n", 54LL));
#line 1773 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  simp (config := { decide := true }) only [\n", 45LL));
#line 1774 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    checkProgEmpty, checkProg, checkFns, checkFnOK, checkWTL, listFuel, checkWTLF,\n", 83LL));
#line 1775 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    findLoopInv, emittedFns, emittedMain, emittedN", 50LL));
#line 1776 "src/proof_emit.tr"
    long long ui = 0LL;
#line 1777 "src/proof_emit.tr"
    while ((ui < fn_defs_lean->len)) {
#line 1778 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len(", fn_", 5LL));
#line 1779 "src/proof_emit.tr"
        ({ TrStr _sbt_t19979 = (_tr_str_wrap(_tr_int_to_str((long long)(ui)))); StringBuilder_append(lean, _sbt_t19979); _tr_str_release(_sbt_t19979); });
#line 1780 "src/proof_emit.tr"
        ui = (ui + 1LL);
    }
#line 1781 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len(",\n", 2LL));
#line 1782 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    FnList.toTab, dEmpty, dParamCtx, dParamCtxAux, modeTy, dGet, dSet, dClr, dAfterArgs,\n", 89LL));
#line 1783 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    dArgsOK, noBorB, noLocalBorB, usableB, subB, subTyB, mayOKB, joinCtx, joinTy,\n", 82LL));
#line 1784 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    checkDropfTy, checkAllNotPar, noLend, Stmt.isLend, movArgs,\n", 64LL));
#line 1785 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    List.range, List.range.loop, List.all, List.zip, List.zipWith, List.replicate,\n", 83LL));
#line 1786 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    List.map, List.contains, List.getD, List.get?, Option.getD, List.set, List.isEmpty,\n", 88LL));
#line 1787 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    Bool.true_and, Bool.and_true, Bool.false_and, Bool.and_false,\n", 66LL));
#line 1788 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    Bool.true_or, Bool.or_true, Bool.false_or, Bool.or_false,\n", 62LL));
#line 1789 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    Bool.not_true, Bool.not_false, beq_iff_eq, bne_iff_ne, ne_eq,\n", 66LL));
#line 1790 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    decide_true, decide_false, reduceIte, reduceCtorEq, eq_self]\n", 65LL));
#line 1791 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  try rfl\n", 10LL));
#line 1792 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  try decide))\n\n", 16LL));
#line 1794 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("theorem emitted_valid : checkProgEmpty emittedFns emittedN emittedMain = true := by\n", 84LL));
#line 1795 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  emitted_valnorm\n\n", 19LL));
#line 1797 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("theorem emitted_no_memory_error (n : Nat) :\n", 44LL));
#line 1798 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    stepN emittedFns.toTab emittedN n (Conf.init emittedMain) ≠ Conf.err :=\n", 78LL));
#line 1799 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  no_memory_error (checkProgEmpty_sound emitted_valid).1 (checkProgEmpty_sound emitted_valid).2 n\n\n", 99LL));
#line 1801 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("theorem emitted_rc_invariant (n : Nat) {s : St} {k : List Stmt}\n", 64LL));
#line 1802 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    (hr : stepN emittedFns.toTab emittedN n (Conf.init emittedMain) = Conf.run s k) :\n", 86LL));
#line 1803 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    (∀ a c, s.H a = some c → c.rc = refs emittedN s a ∧ 1 ≤ c.rc) ∧\n", 78LL));
#line 1804 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    (∀ x a β, s.R x = some (a, β) → ∃ c, s.H a = some c) ∧\n", 69LL));
#line 1805 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    (∀ f ∈ s.stk, ∀ x a β, f.R x = some (a, β) → ∃ c, s.H a = some c) :=\n", 85LL));
#line 1806 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  rc_invariant (checkProgEmpty_sound emitted_valid).1 (checkProgEmpty_sound emitted_valid).2 n hr\n\n", 99LL));
#line 1808 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("theorem emitted_leak_only_cycles (n : Nat) {s : St} {k : List Stmt}\n", 68LL));
#line 1809 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    (hr : stepN emittedFns.toTab emittedN n (Conf.init emittedMain) = Conf.run s k)\n", 84LL));
#line 1810 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    (hfin : k = [] ∧ s.pend = []) :\n", 38LL));
#line 1811 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    ∀ a c, s.H a = some c →\n", 32LL));
#line 1812 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("      ∃ r m j, 0 < m ∧ fldIter s.H m r = some r ∧ fldIter s.H j r = some a :=\n", 84LL));
#line 1813 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  validated_leak_only_cycles emitted_valid n hr hfin\n\n", 54LL));
#line 1815 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("theorem emitted_elision_sound (n : Nat) :\n", 42LL));
#line 1816 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    (stepN emittedFns.toTab emittedN n (Conf.init emittedMain)).obs =\n", 70LL));
#line 1817 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("      (stepN (arcF emittedFns.toTab) emittedN n (Conf.init (arcL emittedMain))).obs ∧\n", 88LL));
#line 1818 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("    stepN (arcF emittedFns.toTab) emittedN n (Conf.init (arcL emittedMain)) ≠ Conf.err :=\n", 92LL));
#line 1819 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("  elision_sound (checkProgEmpty_sound emitted_valid).1 (checkProgEmpty_sound emitted_valid).2 n\n", 96LL));
#line 1821 "src/proof_emit.tr"
    if ((!any_store)) {
#line 1822 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("\ntheorem emitted_no_leak_store_free (n : Nat) {s : St} {k : List Stmt}\n", 71LL));
#line 1823 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("    (hr : stepN emittedFns.toTab emittedN n (Conf.init emittedMain) = Conf.run s k)\n", 84LL));
#line 1824 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("    (hfin : k = [] ∧ s.pend = []) :\n", 38LL));
#line 1825 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("    ∀ a, s.H a = none := by\n", 30LL));
#line 1826 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("  have hFs : SFtab emittedFns.toTab := by\n", 42LL));
#line 1827 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("    intro f fd hf\n", 18LL));
#line 1828 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("    simp only [emittedFns, FnList.toTab] at hf\n", 47LL));
#line 1829 "src/proof_emit.tr"
        if ((fn_defs_lean->len == 0LL)) {
#line 1830 "src/proof_emit.tr"
            StringBuilder_append(lean, _tr_str_lit_len("    cases hf\n", 13LL));
        } else {
#line 1832 "src/proof_emit.tr"
            long long sf_i = 0LL;
#line 1833 "src/proof_emit.tr"
            while ((sf_i < fn_defs_lean->len)) {
#line 1834 "src/proof_emit.tr"
                StringBuilder_append(lean, _tr_str_lit_len("    split at hf\n", 16LL));
#line 1835 "src/proof_emit.tr"
                StringBuilder_append(lean, _tr_str_lit_len("    · cases hf; simp only [fn_", 31LL));
#line 1836 "src/proof_emit.tr"
                ({ TrStr _sbt_t19980 = (_tr_str_wrap(_tr_int_to_str((long long)(sf_i)))); StringBuilder_append(lean, _sbt_t19980); _tr_str_release(_sbt_t19980); });
#line 1837 "src/proof_emit.tr"
                StringBuilder_append(lean, _tr_str_lit_len("]; decide\n", 10LL));
#line 1838 "src/proof_emit.tr"
                sf_i = (sf_i + 1LL);
            }
#line 1839 "src/proof_emit.tr"
            StringBuilder_append(lean, _tr_str_lit_len("    cases hf\n", 13LL));
        }
#line 1840 "src/proof_emit.tr"
        StringBuilder_append(lean, _tr_str_lit_len("  exact validated_no_leak_store_free emitted_valid hFs (by decide) n hr hfin\n", 77LL));
    }
#line 1842 "src/proof_emit.tr"
    StringBuilder_append(lean, _tr_str_lit_len("\nend Tauraro.Emitted\n", 21LL));
#line 1844 "src/proof_emit.tr"
    ProofEmitResult* res = ((ProofEmitResult*)_tr_obj_alloc(sizeof(ProofEmitResult)));
#line 1845 "src/proof_emit.tr"
    res->ok = true;
#line 1846 "src/proof_emit.tr"
    TrStr _sfo_t19982 = res->lean;
    res->lean = ({ StringObj* _uf_t19981 = (StringBuilder_to_string(lean)); __auto_type _wr = (StringObj_as_str(_uf_t19981)); { if (_uf_t19981) { if (_uf_t19981->data) _tr_free(_uf_t19981->data); _tr_free(_uf_t19981); } } _wr; });
    _tr_str_release(_sfo_t19982);
#line 1847 "src/proof_emit.tr"
    TrStr _sfo_t19983 = res->error;
    res->error = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t19983);
#line 1848 "src/proof_emit.tr"
    res->n_fns = fn_defs_lean->len;
#line 1849 "src/proof_emit.tr"
    res->n_stmts = total_stmts;
#line 1850 "src/proof_emit.tr"
    res->frame_size = max_n;
#line 1851 "src/proof_emit.tr"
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
    return res;
}

