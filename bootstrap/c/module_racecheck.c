#include "tauraro_types.h"

bool _rc_spawned(RcCk* ck, TrStr name);
RcFn* _rc_new_fn(TrStr name, TrStr file, long long line, bool is_lib);
bool _rc_sync_ty(TrStr n);
bool _rc_mut_method(TrStr m);
bool _rc_idx_has(List_i64* v, long long x);
bool _rc_has(List_TrStr* v, TrStr s);
bool _rc_nul(Expr* p);
TrStr _rc_root(Expr* e);
TrStr _rc_first_prop(Expr* e);
TrStr _rc_ctor_name(Expr* v);
TrStr _rc_ctor_arg(Expr* v);
long long _rc_dot(TrStr n);
bool _rc_is_thread_spawn(Expr* v);
bool _rc_is_lambda(Expr* v);
bool _rc_path_lib(TrStr p);
bool _rc_ifaces_sendable(ClassDef* c);
TrStr _rc_site_lock(RcCk* ck, RcFn* f, RcSite* s, TrStr key, long long off);
TrStr _rc_lock_show(TrStr n);
void _rc_param_lock_order(RcCk* ck);
void _pcw_fn(FunctionDef* f, TrStr cls, TrMap* out);
TrStr _pcw_cls(List_TrStr* vn, List_TrStr* vt, TrStr n);
void _pcw_bind(TrStr n, Expr* v, List_TrStr* fresh, List_TrStr* vn, List_TrStr* vt);
void _pcw_block(Block* b, List_TrStr* fresh, List_TrStr* vn, List_TrStr* vt, bool ctor, TrMap* out);
void _pcw_pblock(Block** pb, List_TrStr* fresh, List_TrStr* vn, List_TrStr* vt, bool ctor, TrMap* out);
void _pcw_stmt(Stmt* sp, List_TrStr* fresh, List_TrStr* vn, List_TrStr* vt, bool ctor, TrMap* out);

__attribute__((hot)) void RcCk_ty_check(RcCk* self, AstType** t, TrStr file, long long line) {
#line 260 "src/racecheck.tr"
    if ((((unsigned long long)(t)) == ((unsigned long long)(0LL)))) {
#line 260 "src/racecheck.tr"
        return;
    }
#line 261 "src/racecheck.tr"
    AstType* ty = (*t);
#line 262 "src/racecheck.tr"
    bool coll = ((((_tr_str_eqv((ty->name), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((ty->name), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((ty->name), (_tr_str_lit_len("Set", 3LL)))) || _tr_str_eqv((ty->name), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((ty->name), (_tr_str_lit_len("Map", 3LL))));
#line 263 "src/racecheck.tr"
    long long i = 0LL;
#line 264 "src/racecheck.tr"
    while ((i < ty->args->len)) {
#line 265 "src/racecheck.tr"
        AstType** a = ((AstType**)List_ptr_get(ty->args, i));
#line 266 "src/racecheck.tr"
        if (((((coll && (!_tr_str_eqv((ty->name), (_tr_str_lit_len("List", 4LL))))) && (!_tr_str_eqv((ty->name), (_tr_str_lit_len("Vec", 3LL))))) && (((unsigned long long)(a)) != ((unsigned long long)(0LL)))) && (_tr_str_eqv(((*a)->name), (_tr_str_lit_len("Shared", 6LL))) || _tr_str_eqv(((*a)->name), (_tr_str_lit_len("Weak", 4LL)))))) {
#line 267 "src/racecheck.tr"
            ({ __auto_type _ord_t5589 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((file), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(line)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [T-11] '", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5590 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5589); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (ty->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' cannot hold '", 15LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5591 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5590); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, ((*a)->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[..]' elements: reference-counted shared handles are supported as `List`/`Vec` elements only.\n      FIX: use a `List[", 117LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5592 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5591); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, ((*a)->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[..]]`, or wrap the handle in a small class (`class Handle: pub inner: Shared[T]`) and store that.", 98LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t5592); _tr_str_release(_ord_t5592); });
#line 268 "src/racecheck.tr"
            return;
        }
#line 269 "src/racecheck.tr"
        RcCk_ty_check(self, a, file, line);
#line 270 "src/racecheck.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) TrStr RcCk_where(RcCk* self, long long line) {
#line 273 "src/racecheck.tr"
    long long l = line;
#line 274 "src/racecheck.tr"
    if ((l <= 0LL)) {
#line 274 "src/racecheck.tr"
        l = self->cur->line;
    }
#line 275 "src/racecheck.tr"
    return ({ __auto_type _ord_t5593 = (_tr_strx_concatv((self->cur->file), (_tr_str_lit_len(":", 1LL)))); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5593); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(l)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
}

__attribute__((hot)) TrStr RcCk_ltype(RcCk* self, RcFn* f, TrStr name) {
#line 278 "src/racecheck.tr"
    long long i = (f->params->len - 1LL);
#line 279 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 280 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5594 = (List_TrStr_get(f->params, i)); TrStr _cmpb_t5595 = (name); _Bool _cmpr_t5596 = _tr_str_eqv(_cmpa_t5594, _cmpb_t5595); _tr_str_release(_cmpa_t5594); _cmpr_t5596; })) {
#line 280 "src/racecheck.tr"
            return List_TrStr_get(f->ptypes, i);
        }
#line 281 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 282 "src/racecheck.tr"
    i = (f->ltn->len - 1LL);
#line 283 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 284 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5597 = (List_TrStr_get(f->ltn, i)); TrStr _cmpb_t5598 = (name); _Bool _cmpr_t5599 = _tr_str_eqv(_cmpa_t5597, _cmpb_t5598); _tr_str_release(_cmpa_t5597); _cmpr_t5599; })) {
#line 284 "src/racecheck.tr"
            return List_TrStr_get(f->ltt, i);
        }
#line 285 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 286 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr RcCk_ltarg_of(RcCk* self, RcFn* f, TrStr name) {
#line 289 "src/racecheck.tr"
    long long i = (f->params->len - 1LL);
#line 290 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 291 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5600 = (List_TrStr_get(f->params, i)); TrStr _cmpb_t5601 = (name); _Bool _cmpr_t5602 = _tr_str_eqv(_cmpa_t5600, _cmpb_t5601); _tr_str_release(_cmpa_t5600); _cmpr_t5602; })) {
#line 291 "src/racecheck.tr"
            return List_TrStr_get(f->pinner, i);
        }
#line 292 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 293 "src/racecheck.tr"
    i = (f->ltn->len - 1LL);
#line 294 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 295 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5603 = (List_TrStr_get(f->ltn, i)); TrStr _cmpb_t5604 = (name); _Bool _cmpr_t5605 = _tr_str_eqv(_cmpa_t5603, _cmpb_t5604); _tr_str_release(_cmpa_t5603); _cmpr_t5605; })) {
#line 295 "src/racecheck.tr"
            return List_TrStr_get(f->ltarg, i);
        }
#line 296 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 297 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr RcCk_lclass(RcCk* self, RcFn* f, TrStr name) {
#line 301 "src/racecheck.tr"
    TrStr t = RcCk_ltype(self, f, name);
#line 302 "src/racecheck.tr"
    if (_tr_str_eqv((t), (_tr_str_lit_len("Shared", 6LL)))) {
#line 302 "src/racecheck.tr"
        TrStr _trret788 = RcCk_ltarg_of(self, f, name);
        _tr_str_release(t);
        return _trret788;
    }
#line 303 "src/racecheck.tr"
    TrStr _trret789 = _tr_str_retain(t);
    _tr_str_release(t);
    return _trret789;
}

__attribute__((hot)) long long RcCk_ldepth_of(RcCk* self, RcFn* f, TrStr name) {
#line 306 "src/racecheck.tr"
    if (_rc_has(f->params, name)) {
#line 306 "src/racecheck.tr"
        return 0LL;
    }
#line 307 "src/racecheck.tr"
    long long i = (f->ltn->len - 1LL);
#line 308 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 309 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5606 = (List_TrStr_get(f->ltn, i)); TrStr _cmpb_t5607 = (name); _Bool _cmpr_t5608 = _tr_str_eqv(_cmpa_t5606, _cmpb_t5607); _tr_str_release(_cmpa_t5606); _cmpr_t5608; })) {
#line 309 "src/racecheck.tr"
            return List_i64_get(f->ldepth, i);
        }
#line 310 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 311 "src/racecheck.tr"
    return (0LL - 1LL);
}

__attribute__((hot)) bool RcCk_mentions(RcCk* self, Stmt* sp, TrStr name) {
#line 315 "src/racecheck.tr"
    RcFn* tmp = ({ TrStr _apt_t5609 = _tr_str_retain(self->cur->file); __auto_type _wr = (_rc_new_fn(_tr_str_lit_len("", 0LL), _apt_t5609, self->cur->line, true)); _tr_str_release(_apt_t5609); _wr; });
#line 316 "src/racecheck.tr"
    RcFn* saved = _tr_obj_retain(self->cur);
#line 317 "src/racecheck.tr"
    long long sl = self->cur_line;
#line 318 "src/racecheck.tr"
    bool ss = self->seen_spawn;
#line 319 "src/racecheck.tr"
    RcFn* _cltmp_t5610 = _tr_obj_retain(tmp);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t5610;
#line 320 "src/racecheck.tr"
    RcCk_stmt(self, sp);
#line 321 "src/racecheck.tr"
    RcFn* _cltmp_t5611 = _tr_obj_retain(saved);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t5611;
#line 322 "src/racecheck.tr"
    self->cur_line = sl;
#line 323 "src/racecheck.tr"
    self->seen_spawn = ss;
#line 324 "src/racecheck.tr"
    bool _trret790 = _rc_has(tmp->idents, name);
    _tr_obj_release(tmp, _trdrop_RcFn);
    _tr_obj_release(saved, _trdrop_RcFn);
    return _trret790;
}

__attribute__((hot)) bool RcCk_stmt_awaits(RcCk* self, Stmt* sp) {
#line 328 "src/racecheck.tr"
    RcFn* tmp = ({ TrStr _apt_t5612 = _tr_str_retain(self->cur->file); __auto_type _wr = (_rc_new_fn(_tr_str_lit_len("", 0LL), _apt_t5612, self->cur->line, true)); _tr_str_release(_apt_t5612); _wr; });
#line 329 "src/racecheck.tr"
    RcFn* saved = _tr_obj_retain(self->cur);
#line 330 "src/racecheck.tr"
    long long sl = self->cur_line;
#line 331 "src/racecheck.tr"
    bool ss = self->seen_spawn;
#line 332 "src/racecheck.tr"
    RcFn* _cltmp_t5613 = _tr_obj_retain(tmp);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t5613;
#line 333 "src/racecheck.tr"
    RcCk_stmt(self, sp);
#line 334 "src/racecheck.tr"
    RcFn* _cltmp_t5614 = _tr_obj_retain(saved);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t5614;
#line 335 "src/racecheck.tr"
    self->cur_line = sl;
#line 336 "src/racecheck.tr"
    self->seen_spawn = ss;
#line 337 "src/racecheck.tr"
    bool _trret791 = (tmp->awaits > 0LL);
    _tr_obj_release(tmp, _trdrop_RcFn);
    _tr_obj_release(saved, _trdrop_RcFn);
    return _trret791;
}

__attribute__((hot)) void RcCk_note(RcCk* self, TrStr name, bool w) {
#line 340 "src/racecheck.tr"
    if ((_rc_has(self->cur->locals, name) || _rc_has(self->cur->params, name))) {
#line 340 "src/racecheck.tr"
        return;
    }
#line 341 "src/racecheck.tr"
    List_TrStr_append(self->cur->touched, name);
#line 342 "src/racecheck.tr"
    List_bool_append(self->cur->touched_w, w);
#line 343 "src/racecheck.tr"
    List_bool_append(self->cur->touched_after, self->seen_spawn);
#line 344 "src/racecheck.tr"
    List_i64_append(self->cur->touched_line, self->cur_line);
}

__attribute__((hot)) void RcCk_wpath(RcCk* self, Expr* target) {
#line 347 "src/racecheck.tr"
    TrStr r = _rc_root(target);
#line 348 "src/racecheck.tr"
    if (_tr_str_eqv((r), (_tr_str_lit_len("", 0LL)))) {
#line 348 "src/racecheck.tr"
        _tr_str_release(r);
        return;
    }
#line 349 "src/racecheck.tr"
    List_TrStr_append(self->cur->wroot, r);
#line 350 "src/racecheck.tr"
    ({ TrStr _ord_t5615 = (_rc_first_prop(target)); List_TrStr_append(self->cur->wprop, _ord_t5615); _tr_str_release(_ord_t5615); });
#line 351 "src/racecheck.tr"
    List_bool_append(self->cur->wafter, self->seen_spawn);
#line 352 "src/racecheck.tr"
    RcCk_note(self, r, true);
    _tr_str_release(r);
}

__attribute__((hot)) void RcCk_block(RcCk* self, Block* b) {
#line 355 "src/racecheck.tr"
    long long i = 0LL;
#line 356 "src/racecheck.tr"
    while ((i < b->stmts->len)) {
#line 357 "src/racecheck.tr"
        RcCk_stmt(self, ((Stmt*)List_ptr_get(b->stmts, i)));
#line 358 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 359 "src/racecheck.tr"
    RcCk_lock_scan(self, b);
}

__attribute__((hot)) void RcCk_pblock(RcCk* self, Block** pb) {
#line 362 "src/racecheck.tr"
    if ((((unsigned long long)(pb)) == ((unsigned long long)(0LL)))) {
#line 362 "src/racecheck.tr"
        return;
    }
#line 363 "src/racecheck.tr"
    RcCk_block(self, (*pb));
}

__attribute__((hot)) void RcCk_declare(RcCk* self, TrStr name) {
#line 366 "src/racecheck.tr"
    List_TrStr_append(self->cur->locals, name);
}

__attribute__((hot)) void RcCk_inherit_held(RcCk* self, Stmt* sp, List_TrStr* held) {
#line 372 "src/racecheck.tr"
    __auto_type _t5616 = (*sp);
    if (_t5616.tag == Stmt_SIf) {
        __auto_type tb = _t5616.data.SIf.then_b;
__auto_type elifs = _t5616.data.SIf.elifs;
__auto_type eb = _t5616.data.SIf.else_b;
#line 374 "src/racecheck.tr"
        RcCk_rescan_held(self, tb, held);
#line 375 "src/racecheck.tr"
        RcCk_rescan_held(self, eb, held);
#line 376 "src/racecheck.tr"
        long long ei = 0LL;
#line 377 "src/racecheck.tr"
        while ((ei < elifs->len)) {
#line 378 "src/racecheck.tr"
            if ((((unsigned long long)(((ElifClause*)List_ptr_get(elifs, ei))->body)) != ((unsigned long long)(0LL)))) {
#line 378 "src/racecheck.tr"
                RcCk_rescan_held(self, (*((ElifClause*)List_ptr_get(elifs, ei))->body), held);
            }
#line 379 "src/racecheck.tr"
            ei = (ei + 1LL);
        }
    } else if (_t5616.tag == Stmt_SWhile) {
        __auto_type wb = _t5616.data.SWhile.body;
        RcCk_rescan_held(self, wb, held);
    } else if (_t5616.tag == Stmt_SFor) {
        __auto_type fb = _t5616.data.SFor.body;
        RcCk_rescan_held(self, fb, held);
    } else if (_t5616.tag == Stmt_SForUnpack) {
        __auto_type fub = _t5616.data.SForUnpack.body;
        RcCk_rescan_held(self, fub, held);
    } else if (_t5616.tag == Stmt_SUnsafe) {
        __auto_type ub = _t5616.data.SUnsafe.body;
        RcCk_rescan_held(self, ub, held);
    } else if (_t5616.tag == Stmt_SWith) {
        __auto_type wb2 = _t5616.data.SWith.body;
        RcCk_rescan_held(self, wb2, held);
    } else if (_t5616.tag == Stmt_STry) {
        __auto_type tb2 = _t5616.data.STry.try_body;
        RcCk_rescan_held(self, tb2, held);
    } else if (1) {
        __auto_type _ = _t5616;
        /* pass */
    }
}

__attribute__((hot)) void RcCk_rescan_held(RcCk* self, Block* nb, List_TrStr* held) {
#line 389 "src/racecheck.tr"
    TrStr key = _tr_str_wrap(_tr_uint_to_str((unsigned long long)(((unsigned long long)(nb)))));
#line 390 "src/racecheck.tr"
    _tr_dict_set(self->held_for, _tr_strz(key), held);
#line 391 "src/racecheck.tr"
    long long n0 = self->cur->msgs->len;
#line 392 "src/racecheck.tr"
    RcCk_lock_scan(self, nb);
#line 393 "src/racecheck.tr"
    while ((self->cur->msgs->len > n0)) {
#line 393 "src/racecheck.tr"
        List_TrStr_pop(self->cur->msgs);
    }
#line 394 "src/racecheck.tr"
    _tr_dict_remove(self->held_for, _tr_strz(key));
    _tr_str_release(key);
}

__attribute__((hot)) TrStr RcCk_lock_key(RcCk* self, TrStr n) {
#line 399 "src/racecheck.tr"
    long long pi = (self->cur->params->len - 1LL);
#line 400 "src/racecheck.tr"
    while ((pi >= 0LL)) {
#line 401 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5617 = (List_TrStr_get(self->cur->params, pi)); TrStr _cmpb_t5618 = (n); _Bool _cmpr_t5619 = _tr_str_eqv(_cmpa_t5617, _cmpb_t5618); _tr_str_release(_cmpa_t5617); _cmpr_t5619; })) {
#line 401 "src/racecheck.tr"
            return ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("@", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        }
#line 402 "src/racecheck.tr"
        pi = (pi - 1LL);
    }
#line 403 "src/racecheck.tr"
    if (_rc_has(self->cur->locals, n)) {
#line 403 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 404 "src/racecheck.tr"
    return _tr_str_retain(n);
}

__attribute__((hot)) void RcCk_lock_scan(RcCk* self, Block* b) {
#line 407 "src/racecheck.tr"
    List_TrStr* names = (void*)List_TrStr_new();
#line 408 "src/racecheck.tr"
    List_i64* state = (void*)List_i64_new();
#line 409 "src/racecheck.tr"
    List_TrStr* kinds = (void*)List_TrStr_new();
#line 410 "src/racecheck.tr"
    TrStr bkey = _tr_str_wrap(_tr_uint_to_str((unsigned long long)(((unsigned long long)(b)))));
#line 411 "src/racecheck.tr"
    if (_tr_dict_contains(self->held_for, _tr_strz(bkey))) {
#line 412 "src/racecheck.tr"
        List_TrStr* hv = ((List_TrStr*)_tr_coll_retain(((List_TrStr*)(uintptr_t)_tr_dict_get(self->held_for, _tr_strz(bkey)))));
#line 413 "src/racecheck.tr"
        long long hk = 0LL;
#line 414 "src/racecheck.tr"
        while ((hk < hv->len)) {
#line 415 "src/racecheck.tr"
            ({ TrStr _at_t5620 = (List_TrStr_get(hv, hk)); List_TrStr_append(names, _at_t5620); _tr_str_release(_at_t5620); });
#line 416 "src/racecheck.tr"
            List_i64_append(state, 1LL);
#line 417 "src/racecheck.tr"
            List_TrStr_append(kinds, _tr_str_lit_len("Mutex", 5LL));
#line 418 "src/racecheck.tr"
            hk = (hk + 1LL);
        }
        List_TrStr_free(hv);
    }
#line 419 "src/racecheck.tr"
    List_TrStr* guards = (void*)List_TrStr_new();
#line 420 "src/racecheck.tr"
    List_TrStr* gmx = (void*)List_TrStr_new();
#line 421 "src/racecheck.tr"
    List_bool* grel = (void*)List_bool_new();
#line 422 "src/racecheck.tr"
    List_TrStr* aw_warned = (void*)List_TrStr_new();
#line 423 "src/racecheck.tr"
    long long line = self->cur->line;
#line 424 "src/racecheck.tr"
    long long i = 0LL;
#line 425 "src/racecheck.tr"
    while ((i < b->stmts->len)) {
#line 426 "src/racecheck.tr"
        Stmt* sp = ((Stmt*)List_ptr_get(b->stmts, i));
#line 427 "src/racecheck.tr"
        i = (i + 1LL);
#line 428 "src/racecheck.tr"
        Expr* call = (Expr*)(0LL);
#line 429 "src/racecheck.tr"
        bool simple = true;
#line 430 "src/racecheck.tr"
        bool is_line = false;
#line 431 "src/racecheck.tr"
        TrStr letname = _tr_str_lit_len("", 0LL);
#line 432 "src/racecheck.tr"
        __auto_type _t5621 = (*sp);
        if (_t5621.tag == Stmt_SLine) {
            __auto_type n = _t5621.data.SLine.n;
#line 434 "src/racecheck.tr"
            line = n;
#line 435 "src/racecheck.tr"
            is_line = true;
        } else if (_t5621.tag == Stmt_SExpr) {
            __auto_type e = _t5621.data.SExpr.expr;
            call = e;
        } else if (_t5621.tag == Stmt_SLet) {
            __auto_type lnm = _t5621.data.SLet.name;
__auto_type v = _t5621.data.SLet.val;
#line 438 "src/racecheck.tr"
            call = v;
#line 439 "src/racecheck.tr"
            TrStr _strtmp_t5622 = _tr_str_retain(lnm);
            _tr_str_release(letname);
            letname = _strtmp_t5622;
        } else if (_t5621.tag == Stmt_SAssign) {
            __auto_type tg2 = _t5621.data.SAssign.target;
__auto_type v2 = _t5621.data.SAssign.val;
#line 441 "src/racecheck.tr"
            call = v2;
#line 443 "src/racecheck.tr"
            if ((!_rc_nul(tg2))) {
#line 444 "src/racecheck.tr"
                __auto_type _t5623 = (*tg2);
                if (_t5623.tag == Expr_EIdent) {
                    __auto_type tgn = _t5623.data.EIdent.name;
#line 446 "src/racecheck.tr"
                    if ((!_rc_has(self->cur->params, tgn))) {
#line 446 "src/racecheck.tr"
                        TrStr _strtmp_t5624 = _tr_str_retain(tgn);
                        _tr_str_release(letname);
                        letname = _strtmp_t5624;
                    }
                } else if (1) {
                    __auto_type _ = _t5623;
                    /* pass */
                }
            }
        } else if (1) {
            __auto_type _ = _t5621;
            simple = false;
        }
#line 449 "src/racecheck.tr"
        if (is_line) {
#line 449 "src/racecheck.tr"
            _tr_str_release(letname);
            continue;
        }
#line 452 "src/racecheck.tr"
        long long aw_k = 0LL;
#line 453 "src/racecheck.tr"
        bool aw_any = false;
#line 454 "src/racecheck.tr"
        while ((aw_k < names->len)) {
#line 455 "src/racecheck.tr"
            if ((({ TrStr _cmpa_t5625 = (List_TrStr_get(kinds, aw_k)); TrStr _cmpb_t5626 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t5627 = _tr_str_eqv(_cmpa_t5625, _cmpb_t5626); _tr_str_release(_cmpa_t5625); _cmpr_t5627; }) && (List_i64_get(state, aw_k) == 1LL))) {
#line 455 "src/racecheck.tr"
                aw_any = true;
            }
#line 456 "src/racecheck.tr"
            aw_k = (aw_k + 1LL);
        }
#line 457 "src/racecheck.tr"
        if ((aw_any && RcCk_stmt_awaits(self, sp))) {
#line 458 "src/racecheck.tr"
            aw_k = 0LL;
#line 459 "src/racecheck.tr"
            while ((aw_k < names->len)) {
#line 460 "src/racecheck.tr"
                if (((({ TrStr _cmpa_t5628 = (List_TrStr_get(kinds, aw_k)); TrStr _cmpb_t5629 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t5630 = _tr_str_eqv(_cmpa_t5628, _cmpb_t5629); _tr_str_release(_cmpa_t5628); _cmpr_t5630; }) && (List_i64_get(state, aw_k) == 1LL)) && ({ TrStr _at_t5631 = (List_TrStr_get(names, aw_k)); __auto_type _wr = ((!_rc_has(aw_warned, _at_t5631))); _tr_str_release(_at_t5631); _wr; }))) {
#line 461 "src/racecheck.tr"
                    ({ TrStr _at_t5632 = (List_TrStr_get(names, aw_k)); List_TrStr_append(aw_warned, _at_t5632); _tr_str_release(_at_t5632); });
#line 462 "src/racecheck.tr"
                    TrStr aw_pre = _tr_str_lit_len("W|", 2LL);
#line 463 "src/racecheck.tr"
                    if (self->strict) {
#line 463 "src/racecheck.tr"
                        TrStr _strtmp_t5633 = _tr_str_lit_len("", 0LL);
                        _tr_str_release(aw_pre);
                        aw_pre = _strtmp_t5633;
                    }
#line 464 "src/racecheck.tr"
                    ({ __auto_type _ord_t5634 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv((aw_pre), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5635 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5634); TrStr _tr_cr = (List_TrStr_get(names, aw_k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is still locked (by `", 23LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5636 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5635); TrStr _tr_cr = (List_TrStr_get(names, aw_k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".get()`) across this `await`: the coroutine suspends holding the lock, so any other task that locks '", 101LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5637 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5636); TrStr _tr_cr = (List_TrStr_get(names, aw_k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' meanwhile blocks the whole thread (a deadlock on a single-threaded scheduler).\n      FIX: release it with `", 109LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5638 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5637); TrStr _tr_cr = (List_TrStr_get(names, aw_k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".set(..)` / `", 13LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5639 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5638); TrStr _tr_cr = (List_TrStr_get(names, aw_k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".unlock()` before the `await`, or copy the data out and lock again afterwards.", 78LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5639); _tr_str_release(_ord_t5639); });
                }
#line 465 "src/racecheck.tr"
                aw_k = (aw_k + 1LL);
            }
        }
#line 466 "src/racecheck.tr"
        long long gk = 0LL;
#line 467 "src/racecheck.tr"
        while ((gk < guards->len)) {
#line 468 "src/racecheck.tr"
            if (((List_bool_get(grel, gk) && ({ TrStr _cmpa_t5640 = (List_TrStr_get(guards, gk)); TrStr _cmpb_t5641 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t5642 = !_tr_str_eqv(_cmpa_t5640, _cmpb_t5641); _tr_str_release(_cmpa_t5640); _cmpr_t5642; })) && ({ TrStr _at_t5643 = (List_TrStr_get(guards, gk)); __auto_type _wr = (RcCk_mentions(self, sp, _at_t5643)); _tr_str_release(_at_t5643); _wr; }))) {
#line 469 "src/racecheck.tr"
                ({ __auto_type _ord_t5644 = (({ TrStr _tr_cl = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5645 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5644); TrStr _tr_cr = (List_TrStr_get(guards, gk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' was obtained from `", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5646 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5645); TrStr _tr_cr = (List_TrStr_get(gmx, gk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".get()` and is used after the lock was released: the guarded object is then reachable by other threads while this one still reads/writes it (a data race).\n      FIX: keep every use of '", 185LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5647 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5646); TrStr _tr_cr = (List_TrStr_get(guards, gk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' before `", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5648 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5647); TrStr _tr_cr = (List_TrStr_get(gmx, gk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".unlock()` / `", 14LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5649 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5648); TrStr _tr_cr = (List_TrStr_get(gmx, gk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".set(..)`, or copy the data out while the lock is held.", 55LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5649); _tr_str_release(_ord_t5649); });
#line 470 "src/racecheck.tr"
                List_TrStr_set(guards, gk, _tr_str_lit_len("", 0LL));
            }
#line 471 "src/racecheck.tr"
            gk = (gk + 1LL);
        }
#line 472 "src/racecheck.tr"
        if ((!simple)) {
#line 475 "src/racecheck.tr"
            __auto_type _t5650 = (*sp);
            if (_t5650.tag == Stmt_SWith) {
                __auto_type wl_items = _t5650.data.SWith.items;
__auto_type wl_body = _t5650.data.SWith.body;
#line 477 "src/racecheck.tr"
                if (((wl_items->len == 1LL) && (!_rc_nul(((Expr*)List_ptr_get(wl_items, 0LL)))))) {
#line 478 "src/racecheck.tr"
                    __auto_type _t5651 = (*((Expr*)List_ptr_get(wl_items, 0LL)));
                    if (_t5651.tag == Expr_EMethodCall) {
                        __auto_type wl_o = _t5651.data.EMethodCall.obj;
__auto_type wl_m = _t5651.data.EMethodCall.method;
#line 480 "src/racecheck.tr"
                        TrStr wl_r = _rc_root(wl_o);
#line 481 "src/racecheck.tr"
                        if ((_tr_str_eqv((wl_m), (_tr_str_lit_len("lock", 4LL))) && (!_tr_str_eqv((wl_r), (_tr_str_lit_len("", 0LL)))))) {
#line 482 "src/racecheck.tr"
                            if (RcCk_stmt_awaits(self, sp)) {
#line 483 "src/racecheck.tr"
                                TrStr wl_pre = _tr_str_lit_len("W|", 2LL);
#line 484 "src/racecheck.tr"
                                if (self->strict) {
#line 484 "src/racecheck.tr"
                                    TrStr _strtmp_t5652 = _tr_str_lit_len("", 0LL);
                                    _tr_str_release(wl_pre);
                                    wl_pre = _strtmp_t5652;
                                }
#line 485 "src/racecheck.tr"
                                ({ TrStr _ord_t5653 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv((wl_pre), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wl_r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is locked by `with ", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wl_r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".lock()` across an `await` in the block: the coroutine suspends holding the lock, so any other task that locks '", 112LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wl_r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' meanwhile blocks the whole thread (a deadlock on a single-threaded scheduler).\n      FIX: move the `await` out of the `with` block (copy what you need out of the guard first).", 177LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5653); _tr_str_release(_ord_t5653); });
                            }
#line 486 "src/racecheck.tr"
                            List_TrStr* wl_held = (void*)List_TrStr_new();
#line 487 "src/racecheck.tr"
                            long long wl_j = 0LL;
#line 488 "src/racecheck.tr"
                            while ((wl_j < names->len)) {
#line 489 "src/racecheck.tr"
                                if ((({ TrStr _cmpa_t5654 = (List_TrStr_get(kinds, wl_j)); TrStr _cmpb_t5655 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t5656 = _tr_str_eqv(_cmpa_t5654, _cmpb_t5655); _tr_str_release(_cmpa_t5654); _cmpr_t5656; }) && (List_i64_get(state, wl_j) == 1LL))) {
#line 489 "src/racecheck.tr"
                                    ({ TrStr _at_t5657 = (List_TrStr_get(names, wl_j)); List_TrStr_append(wl_held, _at_t5657); _tr_str_release(_at_t5657); });
                                }
#line 490 "src/racecheck.tr"
                                wl_j = (wl_j + 1LL);
                            }
#line 491 "src/racecheck.tr"
                            List_TrStr_append(wl_held, wl_r);
#line 492 "src/racecheck.tr"
                            RcCk_rescan_held(self, wl_body, wl_held);
                        }
                        _tr_str_release(wl_r);
                    } else if (1) {
                        __auto_type _ = _t5651;
                        /* pass */
                    }
                }
            } else if (1) {
                __auto_type _ = _t5650;
                /* pass */
            }
#line 497 "src/racecheck.tr"
            List_TrStr* heldv = (void*)List_TrStr_new();
#line 498 "src/racecheck.tr"
            long long hj = 0LL;
#line 499 "src/racecheck.tr"
            while ((hj < names->len)) {
#line 500 "src/racecheck.tr"
                if ((({ TrStr _cmpa_t5658 = (List_TrStr_get(kinds, hj)); TrStr _cmpb_t5659 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t5660 = _tr_str_eqv(_cmpa_t5658, _cmpb_t5659); _tr_str_release(_cmpa_t5658); _cmpr_t5660; }) && (List_i64_get(state, hj) == 1LL))) {
#line 500 "src/racecheck.tr"
                    ({ TrStr _at_t5661 = (List_TrStr_get(names, hj)); List_TrStr_append(heldv, _at_t5661); _tr_str_release(_at_t5661); });
                }
#line 501 "src/racecheck.tr"
                hj = (hj + 1LL);
            }
#line 502 "src/racecheck.tr"
            if ((heldv->len > 0LL)) {
#line 502 "src/racecheck.tr"
                RcCk_inherit_held(self, sp, heldv);
            }
#line 503 "src/racecheck.tr"
            names = (void*)List_TrStr_new();
#line 504 "src/racecheck.tr"
            state = (void*)List_i64_new();
#line 505 "src/racecheck.tr"
            kinds = (void*)List_TrStr_new();
#line 506 "src/racecheck.tr"
            _tr_str_release(letname);
            continue;
        }
#line 507 "src/racecheck.tr"
        if (_rc_nul(call)) {
#line 507 "src/racecheck.tr"
            _tr_str_release(letname);
            continue;
        }
#line 510 "src/racecheck.tr"
        if ((!_tr_str_eqv((letname), (_tr_str_lit_len("", 0LL))))) {
#line 511 "src/racecheck.tr"
            __auto_type _t5662 = (*call);
            if (_t5662.tag == Expr_EIdent) {
                __auto_type gsrc = _t5662.data.EIdent.name;
#line 513 "src/racecheck.tr"
                long long ga = 0LL;
#line 514 "src/racecheck.tr"
                long long gn0 = guards->len;
#line 515 "src/racecheck.tr"
                while ((ga < gn0)) {
#line 516 "src/racecheck.tr"
                    if (((({ TrStr _cmpa_t5663 = (List_TrStr_get(guards, ga)); TrStr _cmpb_t5664 = (gsrc); _Bool _cmpr_t5665 = _tr_str_eqv(_cmpa_t5663, _cmpb_t5664); _tr_str_release(_cmpa_t5663); _cmpr_t5665; }) && (!List_bool_get(grel, ga))) && (!_tr_str_eqv((gsrc), (letname))))) {
#line 517 "src/racecheck.tr"
                        List_TrStr_append(guards, letname);
#line 518 "src/racecheck.tr"
                        ({ TrStr _at_t5666 = (List_TrStr_get(gmx, ga)); List_TrStr_append(gmx, _at_t5666); _tr_str_release(_at_t5666); });
#line 519 "src/racecheck.tr"
                        List_bool_append(grel, false);
#line 520 "src/racecheck.tr"
                        break;
                    }
#line 521 "src/racecheck.tr"
                    ga = (ga + 1LL);
                }
            } else if (1) {
                __auto_type _ = _t5662;
                /* pass */
            }
        }
#line 523 "src/racecheck.tr"
        __auto_type _t5667 = (*call);
        if (_t5667.tag == Expr_EMethodCall) {
            __auto_type o = _t5667.data.EMethodCall.obj;
__auto_type m = _t5667.data.EMethodCall.method;
__auto_type margs = _t5667.data.EMethodCall.args;
#line 525 "src/racecheck.tr"
            TrStr r = _tr_str_lit_len("", 0LL);
#line 526 "src/racecheck.tr"
            if ((!_rc_nul(o))) {
#line 527 "src/racecheck.tr"
                __auto_type _t5668 = (*o);
                if (_t5668.tag == Expr_EIdent) {
                    __auto_type rn = _t5668.data.EIdent.name;
                    TrStr _strtmp_t5669 = _tr_str_retain(rn);
                    _tr_str_release(r);
                    r = _strtmp_t5669;
                } else if (1) {
                    __auto_type _ = _t5668;
                    /* pass */
                }
            }
#line 530 "src/racecheck.tr"
            if (_tr_str_eqv((r), (_tr_str_lit_len("", 0LL)))) {
#line 530 "src/racecheck.tr"
                _tr_str_release(r);
                _tr_str_release(letname);
                continue;
            }
#line 531 "src/racecheck.tr"
            TrStr k = RcCk_ltype(self, self->cur, r);
#line 532 "src/racecheck.tr"
            if (((_tr_str_eqv((k), (_tr_str_lit_len("", 0LL))) && (!_rc_has(self->cur->locals, r))) && (!_rc_has(self->cur->params, r)))) {
#line 533 "src/racecheck.tr"
                long long gq = 0LL;
#line 534 "src/racecheck.tr"
                while ((gq < self->gnames->len)) {
#line 535 "src/racecheck.tr"
                    if (({ TrStr _cmpa_t5670 = (List_TrStr_get(self->gnames, gq)); TrStr _cmpb_t5671 = (r); _Bool _cmpr_t5672 = _tr_str_eqv(_cmpa_t5670, _cmpb_t5671); _tr_str_release(_cmpa_t5670); _cmpr_t5672; })) {
#line 535 "src/racecheck.tr"
                        TrStr _strtmp_t5673 = List_TrStr_get(self->gtn, gq);
                        _tr_str_release(k);
                        k = _strtmp_t5673;
                    }
#line 536 "src/racecheck.tr"
                    gq = (gq + 1LL);
                }
            }
#line 537 "src/racecheck.tr"
            if ((!((_tr_str_eqv((k), (_tr_str_lit_len("Mutex", 5LL))) || _tr_str_eqv((k), (_tr_str_lit_len("RwLock", 6LL)))) || _tr_str_eqv((k), (_tr_str_lit_len("Thread", 6LL)))))) {
#line 537 "src/racecheck.tr"
                _tr_str_release(r);
                _tr_str_release(k);
                _tr_str_release(letname);
                continue;
            }
#line 538 "src/racecheck.tr"
            if ((((margs->len != 0LL) && (!_tr_str_eqv((m), (_tr_str_lit_len("set", 3LL))))) && (!_tr_str_eqv((m), (_tr_str_lit_len("write_set", 9LL)))))) {
#line 538 "src/racecheck.tr"
                _tr_str_release(r);
                _tr_str_release(k);
                _tr_str_release(letname);
                continue;
            }
#line 539 "src/racecheck.tr"
            long long idx = (0LL - 1LL);
#line 540 "src/racecheck.tr"
            long long j = 0LL;
#line 541 "src/racecheck.tr"
            while ((j < names->len)) {
#line 542 "src/racecheck.tr"
                if (({ TrStr _cmpa_t5674 = (List_TrStr_get(names, j)); TrStr _cmpb_t5675 = (r); _Bool _cmpr_t5676 = _tr_str_eqv(_cmpa_t5674, _cmpb_t5675); _tr_str_release(_cmpa_t5674); _cmpr_t5676; })) {
#line 542 "src/racecheck.tr"
                    idx = j;
                }
#line 543 "src/racecheck.tr"
                j = (j + 1LL);
            }
#line 544 "src/racecheck.tr"
            if ((idx < 0LL)) {
#line 545 "src/racecheck.tr"
                List_TrStr_append(names, r);
#line 546 "src/racecheck.tr"
                List_i64_append(state, 0LL);
#line 547 "src/racecheck.tr"
                List_TrStr_append(kinds, k);
#line 548 "src/racecheck.tr"
                idx = (names->len - 1LL);
            }
#line 549 "src/racecheck.tr"
            long long st = List_i64_get(state, idx);
#line 550 "src/racecheck.tr"
            if (_tr_str_eqv((k), (_tr_str_lit_len("Mutex", 5LL)))) {
#line 551 "src/racecheck.tr"
                if (_tr_str_eqv((m), (_tr_str_lit_len("get", 3LL)))) {
#line 552 "src/racecheck.tr"
                    long long gj2 = 0LL;
#line 553 "src/racecheck.tr"
                    while ((gj2 < names->len)) {
#line 554 "src/racecheck.tr"
                        if (((({ TrStr _cmpa_t5677 = (List_TrStr_get(kinds, gj2)); TrStr _cmpb_t5678 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t5679 = _tr_str_eqv(_cmpa_t5677, _cmpb_t5678); _tr_str_release(_cmpa_t5677); _cmpr_t5679; }) && (List_i64_get(state, gj2) == 1LL)) && ({ TrStr _cmpa_t5680 = (List_TrStr_get(names, gj2)); TrStr _cmpb_t5681 = (r); _Bool _cmpr_t5682 = !_tr_str_eqv(_cmpa_t5680, _cmpb_t5681); _tr_str_release(_cmpa_t5680); _cmpr_t5682; }))) {
#line 557 "src/racecheck.tr"
                            TrStr lk_a = ({ TrStr _at_t5683 = (List_TrStr_get(names, gj2)); __auto_type _wr = (RcCk_lock_key(self, _at_t5683)); _tr_str_release(_at_t5683); _wr; });
#line 558 "src/racecheck.tr"
                            TrStr lk_b = RcCk_lock_key(self, r);
#line 559 "src/racecheck.tr"
                            if (((!_tr_str_eqv((lk_a), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((lk_b), (_tr_str_lit_len("", 0LL)))))) {
#line 560 "src/racecheck.tr"
                                bool pdup = false;
#line 561 "src/racecheck.tr"
                                long long pdk = 0LL;
#line 562 "src/racecheck.tr"
                                while ((pdk < self->cur->pairs_a->len)) {
#line 563 "src/racecheck.tr"
                                    if ((({ TrStr _cmpa_t5684 = (List_TrStr_get(self->cur->pairs_a, pdk)); TrStr _cmpb_t5685 = (lk_a); _Bool _cmpr_t5686 = _tr_str_eqv(_cmpa_t5684, _cmpb_t5685); _tr_str_release(_cmpa_t5684); _cmpr_t5686; }) && ({ TrStr _cmpa_t5687 = (List_TrStr_get(self->cur->pairs_b, pdk)); TrStr _cmpb_t5688 = (lk_b); _Bool _cmpr_t5689 = _tr_str_eqv(_cmpa_t5687, _cmpb_t5688); _tr_str_release(_cmpa_t5687); _cmpr_t5689; }))) {
#line 563 "src/racecheck.tr"
                                        pdup = true;
                                    }
#line 564 "src/racecheck.tr"
                                    pdk = (pdk + 1LL);
                                }
#line 565 "src/racecheck.tr"
                                if ((!pdup)) {
#line 566 "src/racecheck.tr"
                                    List_TrStr_append(self->cur->pairs_a, lk_a);
#line 567 "src/racecheck.tr"
                                    List_TrStr_append(self->cur->pairs_b, lk_b);
                                }
                            }
                        }
#line 568 "src/racecheck.tr"
                        gj2 = (gj2 + 1LL);
                    }
#line 569 "src/racecheck.tr"
                    TrStr pa = RcCk_ltarg_of(self, self->cur, r);
#line 570 "src/racecheck.tr"
                    long long ci0 = RcCk_find_class(self, pa);
#line 571 "src/racecheck.tr"
                    if (((!_tr_str_eqv((letname), (_tr_str_lit_len("", 0LL)))) && (((((_tr_str_eqv((pa), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((pa), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((pa), (_tr_str_lit_len("Set", 3LL)))) || _tr_str_eqv((pa), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((pa), (_tr_str_lit_len("Map", 3LL)))) || ((ci0 >= 0LL) && (!List_bool_get(self->class_lib, ci0)))))) {
#line 572 "src/racecheck.tr"
                        List_TrStr_append(guards, letname);
#line 573 "src/racecheck.tr"
                        List_TrStr_append(gmx, r);
#line 574 "src/racecheck.tr"
                        List_bool_append(grel, false);
                    }
#line 575 "src/racecheck.tr"
                    if ((st == 1LL)) {
#line 575 "src/racecheck.tr"
                        ({ TrStr _ord_t5690 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".get()' acquires the lock again while this thread already holds it (no `set()`/`unlock()` since the previous `get()`): the second call blocks forever.\n      FIX: finish with `", 175LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".set(v)` or `", 13LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".unlock()` before locking again, or reuse the first value.", 58LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5690); _tr_str_release(_ord_t5690); });
                    }
#line 576 "src/racecheck.tr"
                    List_i64_set(state, idx, 1LL);
                } else if ((_tr_str_eqv((m), (_tr_str_lit_len("unlock", 6LL))) || _tr_str_eqv((m), (_tr_str_lit_len("set", 3LL))))) {
#line 578 "src/racecheck.tr"
                    List_i64_set(state, idx, 0LL);
#line 579 "src/racecheck.tr"
                    long long gr = 0LL;
#line 580 "src/racecheck.tr"
                    while ((gr < guards->len)) {
#line 581 "src/racecheck.tr"
                        if (({ TrStr _cmpa_t5691 = (List_TrStr_get(gmx, gr)); TrStr _cmpb_t5692 = (r); _Bool _cmpr_t5693 = _tr_str_eqv(_cmpa_t5691, _cmpb_t5692); _tr_str_release(_cmpa_t5691); _cmpr_t5693; })) {
#line 581 "src/racecheck.tr"
                            List_bool_set(grel, gr, true);
                        }
#line 582 "src/racecheck.tr"
                        gr = (gr + 1LL);
                    }
                }
            } else if (_tr_str_eqv((k), (_tr_str_lit_len("RwLock", 6LL)))) {
#line 584 "src/racecheck.tr"
                if (_tr_str_eqv((m), (_tr_str_lit_len("read", 4LL)))) {
#line 584 "src/racecheck.tr"
                    List_i64_set(state, idx, 1LL);
                } else if ((_tr_str_eqv((m), (_tr_str_lit_len("read_unlock", 11LL))) || _tr_str_eqv((m), (_tr_str_lit_len("write_set", 9LL))))) {
#line 585 "src/racecheck.tr"
                    List_i64_set(state, idx, 0LL);
                } else if (_tr_str_eqv((m), (_tr_str_lit_len("write", 5LL)))) {
#line 587 "src/racecheck.tr"
                    if ((st == 1LL)) {
#line 587 "src/racecheck.tr"
                        ({ TrStr _ord_t5694 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".write()' takes the write lock while this thread still holds the read lock from `", 81LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".read()`: the write waits for readers (itself included) to leave, which never happens (deadlock).\n      FIX: call `", 115LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".read_unlock()` before `", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".write()`.", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5694); _tr_str_release(_ord_t5694); });
                    }
#line 588 "src/racecheck.tr"
                    List_i64_set(state, idx, 2LL);
                }
            } else if (_tr_str_eqv((k), (_tr_str_lit_len("Thread", 6LL)))) {
#line 590 "src/racecheck.tr"
                if (_tr_str_eqv((m), (_tr_str_lit_len("join", 4LL)))) {
#line 591 "src/racecheck.tr"
                    if ((st == 1LL)) {
#line 591 "src/racecheck.tr"
                        ({ TrStr _ord_t5695 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] thread '", 14LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is joined twice: joining an already-joined thread handle is undefined behaviour.\n      FIX: join each thread exactly once.", 124LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5695); _tr_str_release(_ord_t5695); });
                    }
#line 592 "src/racecheck.tr"
                    List_i64_set(state, idx, 1LL);
                }
            }
            _tr_str_release(r);
            _tr_str_release(k);
        } else if (1) {
            __auto_type _ = _t5667;
            /* pass */
        }
        _tr_str_release(letname);
    }
    List_TrStr_free(names);
    List_i64_free(state);
    List_TrStr_free(kinds);
    _tr_str_release(bkey);
    List_TrStr_free(guards);
    List_TrStr_free(gmx);
    if (grel) { _tr_free(grel->data); _tr_free(grel); }
    List_TrStr_free(aw_warned);
}

__attribute__((hot)) void RcCk_stmt(RcCk* self, Stmt* sp) {
#line 596 "src/racecheck.tr"
    if ((((unsigned long long)(sp)) == ((unsigned long long)(0LL)))) {
#line 596 "src/racecheck.tr"
        return;
    }
#line 597 "src/racecheck.tr"
    __auto_type _t5696 = (*sp);
    if (_t5696.tag == Stmt_SLine) {
        __auto_type n = _t5696.data.SLine.n;
        self->cur_line = n;
    } else if (_t5696.tag == Stmt_SExpr) {
        __auto_type e = _t5696.data.SExpr.expr;
        RcCk_expr(self, e);
    } else if (_t5696.tag == Stmt_SLet) {
        __auto_type name = _t5696.data.SLet.name;
__auto_type is_sh = _t5696.data.SLet.is_shared;
__auto_type ty = _t5696.data.SLet.ty;
__auto_type v = _t5696.data.SLet.val;
#line 601 "src/racecheck.tr"
        ({ TrStr _apt_t5697 = _tr_str_retain(self->cur->file); RcCk_ty_check(self, ty, _apt_t5697, self->cur_line); _tr_str_release(_apt_t5697); });
#line 602 "src/racecheck.tr"
        RcCk_expr(self, v);
#line 603 "src/racecheck.tr"
        RcCk_declare(self, name);
#line 604 "src/racecheck.tr"
        TrStr tn = _tr_str_lit_len("", 0LL);
#line 605 "src/racecheck.tr"
        if ((((unsigned long long)(ty)) != ((unsigned long long)(0LL)))) {
#line 605 "src/racecheck.tr"
            TrStr _strtmp_t5698 = _tr_str_retain((*ty)->name);
            _tr_str_release(tn);
            tn = _strtmp_t5698;
        }
#line 606 "src/racecheck.tr"
        if (_tr_str_eqv((tn), (_tr_str_lit_len("", 0LL)))) {
#line 606 "src/racecheck.tr"
            TrStr _strtmp_t5699 = _rc_ctor_name(v);
            _tr_str_release(tn);
            tn = _strtmp_t5699;
        }
#line 607 "src/racecheck.tr"
        TrStr targ = _rc_ctor_arg(v);
#line 608 "src/racecheck.tr"
        if (((((unsigned long long)(ty)) != ((unsigned long long)(0LL))) && ((*ty)->args->len > 0LL))) {
#line 608 "src/racecheck.tr"
            TrStr _strtmp_t5700 = _tr_str_retain((*((AstType**)List_ptr_get((*ty)->args, 0LL)))->name);
            _tr_str_release(targ);
            targ = _strtmp_t5700;
        }
#line 609 "src/racecheck.tr"
        if ((is_sh && (!_rc_nul(v)))) {
#line 610 "src/racecheck.tr"
            __auto_type _t5701 = (*v);
            if (_t5701.tag == Expr_EIdent) {
                __auto_type src = _t5701.data.EIdent.name;
#line 612 "src/racecheck.tr"
                TrStr _strtmp_t5702 = RcCk_ltype(self, self->cur, src);
                _tr_str_release(tn);
                tn = _strtmp_t5702;
#line 613 "src/racecheck.tr"
                TrStr _strtmp_t5703 = RcCk_ltarg_of(self, self->cur, src);
                _tr_str_release(targ);
                targ = _strtmp_t5703;
            } else if (1) {
                __auto_type _ = _t5701;
                /* pass */
            }
        }
#line 615 "src/racecheck.tr"
        List_TrStr_append(self->cur->ltn, name);
#line 616 "src/racecheck.tr"
        List_TrStr_append(self->cur->ltt, tn);
#line 617 "src/racecheck.tr"
        List_TrStr_append(self->cur->ltarg, targ);
#line 618 "src/racecheck.tr"
        List_i64_append(self->cur->ldepth, self->loop_depth);
#line 619 "src/racecheck.tr"
        if (_rc_is_thread_spawn(v)) {
#line 620 "src/racecheck.tr"
            List_TrStr_append(self->cur->thr_made, name);
#line 621 "src/racecheck.tr"
            List_i64_append(self->cur->thr_line, self->cur_line);
        }
#line 622 "src/racecheck.tr"
        if (is_sh) {
#line 622 "src/racecheck.tr"
            List_TrStr_append(self->cur->shvars, name);
        }
#line 623 "src/racecheck.tr"
        if (_rc_is_lambda(v)) {
#line 623 "src/racecheck.tr"
            List_TrStr_append(self->cur->closures, name);
        }
        _tr_str_release(tn);
        _tr_str_release(targ);
    } else if (_t5696.tag == Stmt_SMultiLet) {
        __auto_type names = _t5696.data.SMultiLet.names;
__auto_type v = _t5696.data.SMultiLet.val;
#line 625 "src/racecheck.tr"
        RcCk_expr(self, v);
#line 626 "src/racecheck.tr"
        long long mi = 0LL;
#line 627 "src/racecheck.tr"
        while ((mi < names->len)) {
#line 628 "src/racecheck.tr"
            ({ TrStr _at_t5704 = (List_TrStr_get(names, mi)); RcCk_declare(self, _at_t5704); _tr_str_release(_at_t5704); });
#line 629 "src/racecheck.tr"
            mi = (mi + 1LL);
        }
    } else if (_t5696.tag == Stmt_SAssign) {
        __auto_type t = _t5696.data.SAssign.target;
__auto_type v = _t5696.data.SAssign.val;
#line 631 "src/racecheck.tr"
        RcCk_expr(self, v);
#line 632 "src/racecheck.tr"
        RcCk_expr(self, t);
#line 633 "src/racecheck.tr"
        RcCk_wpath(self, t);
#line 635 "src/racecheck.tr"
        if ((!_rc_nul(t))) {
#line 636 "src/racecheck.tr"
            __auto_type _t5705 = (*t);
            if (_t5705.tag == Expr_EIdent) {
                __auto_type bn = _t5705.data.EIdent.name;
#line 638 "src/racecheck.tr"
                if ((({ TrStr _cmpa_t5706 = (RcCk_ltype(self, self->cur, bn)); TrStr _cmpb_t5707 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t5708 = _tr_str_eqv(_cmpa_t5706, _cmpb_t5707); _tr_str_release(_cmpa_t5706); _cmpr_t5708; }) && (!_rc_has(self->cur->params, bn)))) {
#line 639 "src/racecheck.tr"
                    List_TrStr_append(self->cur->ltn, bn);
#line 640 "src/racecheck.tr"
                    ({ TrStr _ord_t5709 = (_rc_ctor_name(v)); List_TrStr_append(self->cur->ltt, _ord_t5709); _tr_str_release(_ord_t5709); });
#line 641 "src/racecheck.tr"
                    ({ TrStr _ord_t5710 = (_rc_ctor_arg(v)); List_TrStr_append(self->cur->ltarg, _ord_t5710); _tr_str_release(_ord_t5710); });
#line 642 "src/racecheck.tr"
                    List_i64_append(self->cur->ldepth, self->loop_depth);
                }
            } else if (1) {
                __auto_type _ = _t5705;
                /* pass */
            }
        }
    } else if (_t5696.tag == Stmt_SReturn) {
        __auto_type v = _t5696.data.SReturn.val;
        RcCk_expr(self, v);
    } else if (_t5696.tag == Stmt_SBreak) {
        __auto_type v = _t5696.data.SBreak.val;
        RcCk_expr(self, v);
    } else if (_t5696.tag == Stmt_SRaise) {
        __auto_type v = _t5696.data.SRaise.val;
        RcCk_expr(self, v);
    } else if (_t5696.tag == Stmt_SUnsafe) {
        __auto_type b = _t5696.data.SUnsafe.body;
        RcCk_block(self, b);
    } else if (_t5696.tag == Stmt_SIf) {
        __auto_type c = _t5696.data.SIf.cond;
__auto_type tb = _t5696.data.SIf.then_b;
__auto_type elifs = _t5696.data.SIf.elifs;
__auto_type eb = _t5696.data.SIf.else_b;
#line 649 "src/racecheck.tr"
        RcCk_expr(self, c);
#line 650 "src/racecheck.tr"
        RcCk_block(self, tb);
#line 651 "src/racecheck.tr"
        long long ei = 0LL;
#line 652 "src/racecheck.tr"
        while ((ei < elifs->len)) {
#line 653 "src/racecheck.tr"
            RcCk_expr(self, ((ElifClause*)List_ptr_get(elifs, ei))->cond);
#line 654 "src/racecheck.tr"
            RcCk_pblock(self, ((ElifClause*)List_ptr_get(elifs, ei))->body);
#line 655 "src/racecheck.tr"
            ei = (ei + 1LL);
        }
#line 656 "src/racecheck.tr"
        RcCk_block(self, eb);
    } else if (_t5696.tag == Stmt_SWhile) {
        __auto_type c = _t5696.data.SWhile.cond;
__auto_type b = _t5696.data.SWhile.body;
#line 658 "src/racecheck.tr"
        RcCk_expr(self, c);
#line 659 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth + 1LL);
#line 660 "src/racecheck.tr"
        RcCk_block(self, b);
#line 661 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth - 1LL);
    } else if (_t5696.tag == Stmt_SFor) {
        __auto_type v = _t5696.data.SFor.var;
__auto_type it = _t5696.data.SFor.iter;
__auto_type b = _t5696.data.SFor.body;
#line 663 "src/racecheck.tr"
        RcCk_expr(self, it);
#line 664 "src/racecheck.tr"
        RcCk_declare(self, v);
#line 665 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth + 1LL);
#line 666 "src/racecheck.tr"
        RcCk_block(self, b);
#line 667 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth - 1LL);
    } else if (_t5696.tag == Stmt_SForUnpack) {
        __auto_type vs = _t5696.data.SForUnpack.vars;
__auto_type it = _t5696.data.SForUnpack.iter;
__auto_type b = _t5696.data.SForUnpack.body;
#line 669 "src/racecheck.tr"
        RcCk_expr(self, it);
#line 670 "src/racecheck.tr"
        long long fi = 0LL;
#line 671 "src/racecheck.tr"
        while ((fi < vs->len)) {
#line 672 "src/racecheck.tr"
            ({ TrStr _at_t5711 = (List_TrStr_get(vs, fi)); RcCk_declare(self, _at_t5711); _tr_str_release(_at_t5711); });
#line 673 "src/racecheck.tr"
            fi = (fi + 1LL);
        }
#line 674 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth + 1LL);
#line 675 "src/racecheck.tr"
        RcCk_block(self, b);
#line 676 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth - 1LL);
    } else if (_t5696.tag == Stmt_SMatch) {
        __auto_type e = _t5696.data.SMatch.expr;
__auto_type arms = _t5696.data.SMatch.arms;
#line 678 "src/racecheck.tr"
        RcCk_expr(self, e);
#line 679 "src/racecheck.tr"
        long long ai = 0LL;
#line 680 "src/racecheck.tr"
        while ((ai < arms->len)) {
#line 681 "src/racecheck.tr"
            RcCk_expr(self, ((MatchArm*)List_ptr_get(arms, ai))->guard);
#line 682 "src/racecheck.tr"
            RcCk_pblock(self, ((MatchArm*)List_ptr_get(arms, ai))->body);
#line 683 "src/racecheck.tr"
            ai = (ai + 1LL);
        }
    } else if (_t5696.tag == Stmt_STry) {
        __auto_type tb = _t5696.data.STry.try_body;
__auto_type catches = _t5696.data.STry.catches;
__auto_type fb = _t5696.data.STry.finally_b;
#line 685 "src/racecheck.tr"
        RcCk_block(self, tb);
#line 686 "src/racecheck.tr"
        long long ci = 0LL;
#line 687 "src/racecheck.tr"
        while ((ci < catches->len)) {
#line 688 "src/racecheck.tr"
            ({ TrStr _apt_t5712 = _tr_str_retain((*((CatchClause**)List_ptr_get(catches, ci)))->err_name); RcCk_declare(self, _apt_t5712); _tr_str_release(_apt_t5712); });
#line 689 "src/racecheck.tr"
            RcCk_pblock(self, (*((CatchClause**)List_ptr_get(catches, ci)))->body);
#line 690 "src/racecheck.tr"
            ci = (ci + 1LL);
        }
#line 691 "src/racecheck.tr"
        RcCk_block(self, fb);
    } else if (_t5696.tag == Stmt_SAssert) {
        __auto_type c = _t5696.data.SAssert.cond;
__auto_type m = _t5696.data.SAssert.msg;
#line 693 "src/racecheck.tr"
        RcCk_expr(self, c);
#line 694 "src/racecheck.tr"
        RcCk_expr(self, m);
    } else if (_t5696.tag == Stmt_SWith) {
        __auto_type items = _t5696.data.SWith.items;
__auto_type aliases = _t5696.data.SWith.aliases;
__auto_type b = _t5696.data.SWith.body;
#line 696 "src/racecheck.tr"
        long long wi = 0LL;
#line 697 "src/racecheck.tr"
        while ((wi < items->len)) {
#line 698 "src/racecheck.tr"
            RcCk_expr(self, ((Expr*)List_ptr_get(items, wi)));
#line 699 "src/racecheck.tr"
            wi = (wi + 1LL);
        }
#line 700 "src/racecheck.tr"
        wi = 0LL;
#line 701 "src/racecheck.tr"
        while ((wi < aliases->len)) {
#line 702 "src/racecheck.tr"
            ({ TrStr _at_t5713 = (List_TrStr_get(aliases, wi)); RcCk_declare(self, _at_t5713); _tr_str_release(_at_t5713); });
#line 703 "src/racecheck.tr"
            wi = (wi + 1LL);
        }
#line 704 "src/racecheck.tr"
        RcCk_block(self, b);
    } else if (_t5696.tag == Stmt_SSpawn) {
        __auto_type e = _t5696.data.SSpawn.expr;
#line 706 "src/racecheck.tr"
        RcCk_spawn_expr(self, e);
    } else if (_t5696.tag == Stmt_STaskGroup) {
        __auto_type b = _t5696.data.STaskGroup.body;
#line 708 "src/racecheck.tr"
        RcCk_block(self, b);
#line 709 "src/racecheck.tr"
        self->seen_spawn = false;
    } else if (_t5696.tag == Stmt_SGpuBlock) {
        __auto_type b = _t5696.data.SGpuBlock.body;
        RcCk_block(self, b);
    } else if (_t5696.tag == Stmt_SDefer) {
        __auto_type s = _t5696.data.SDefer.stmt;
        RcCk_stmt(self, s);
    } else if (_t5696.tag == Stmt_SLocalDecl) {
        __auto_type d = _t5696.data.SLocalDecl.decl;
#line 713 "src/racecheck.tr"
        __auto_type _t5714 = (*d);
        if (_t5714.tag == Decl_DFunction) {
            __auto_type f = _t5714.data.DFunction.func;
#line 715 "src/racecheck.tr"
            long long nidx = self->fns->len;
#line 716 "src/racecheck.tr"
            ({ TrStr _apt_t5715 = _tr_str_retain(self->cur->file); RcCk_add_fn(self, f, _apt_t5715, self->cur->is_lib); _tr_str_release(_apt_t5715); });
#line 717 "src/racecheck.tr"
            if (((nidx < self->fns->len) && (!self->cur->is_lib))) {
#line 718 "src/racecheck.tr"
                RcFn* nf = ((RcFn*)List_ptr_get(self->fns, nidx));
#line 719 "src/racecheck.tr"
                long long nk = 0LL;
#line 720 "src/racecheck.tr"
                while ((nk < nf->touched->len)) {
#line 721 "src/racecheck.tr"
                    TrStr nn = List_TrStr_get(nf->touched, nk);
#line 722 "src/racecheck.tr"
                    if ((_rc_has(self->cur->locals, nn) || _rc_has(self->cur->params, nn))) {
#line 723 "src/racecheck.tr"
                        ({ __auto_type _ord_t5716 = (({ TrStr _tr_cl = (RcCk_where(self, self->cur_line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[N-3] the nested function '", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5717 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5716); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (f->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' uses '", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' from the enclosing function '", 31LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5718 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5717); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (self->cur->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', but a nested `def` does not capture the enclosing function's locals (it is an ordinary function).\n      FIX: pass '", 118LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' as a parameter, or use a `lambda` (which does capture), or move the value to module level.", 92LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5718); _tr_str_release(_ord_t5718); });
#line 724 "src/racecheck.tr"
                        _tr_str_release(nn);
                        break;
                    }
#line 725 "src/racecheck.tr"
                    nk = (nk + 1LL);
                    _tr_str_release(nn);
                }
            }
        } else if (1) {
            __auto_type _ = _t5714;
            /* pass */
        }
    } else if (1) {
        __auto_type _ = _t5696;
        /* pass */
    }
}

__attribute__((hot)) void RcCk_spawn_expr(RcCk* self, Expr* e) {
#line 731 "src/racecheck.tr"
    if (_rc_nul(e)) {
#line 731 "src/racecheck.tr"
        return;
    }
#line 732 "src/racecheck.tr"
    __auto_type _t5719 = (*e);
    if (_t5719.tag == Expr_ECall) {
        __auto_type c = _t5719.data.ECall.callee;
__auto_type args = _t5719.data.ECall.args;
#line 734 "src/racecheck.tr"
        TrStr tn = _tr_str_lit_len("", 0LL);
#line 735 "src/racecheck.tr"
        if ((!_rc_nul(c))) {
#line 736 "src/racecheck.tr"
            __auto_type _t5720 = (*c);
            if (_t5720.tag == Expr_EIdent) {
                __auto_type n = _t5720.data.EIdent.name;
                TrStr _strtmp_t5721 = _tr_str_retain(n);
                _tr_str_release(tn);
                tn = _strtmp_t5721;
            } else if (1) {
                __auto_type _ = _t5720;
                /* pass */
            }
        }
#line 739 "src/racecheck.tr"
        RcCk_record_site(self, tn, args, 0LL);
#line 740 "src/racecheck.tr"
        RcCk_expr(self, e);
        _tr_str_release(tn);
    } else if (_t5719.tag == Expr_EMethodCall) {
        __auto_type o = _t5719.data.EMethodCall.obj;
__auto_type m = _t5719.data.EMethodCall.method;
__auto_type margs = _t5719.data.EMethodCall.args;
#line 742 "src/racecheck.tr"
        TrStr r = _tr_str_lit_len("", 0LL);
#line 743 "src/racecheck.tr"
        if ((!_rc_nul(o))) {
#line 744 "src/racecheck.tr"
            __auto_type _t5722 = (*o);
            if (_t5722.tag == Expr_EIdent) {
                __auto_type rn = _t5722.data.EIdent.name;
                TrStr _strtmp_t5723 = _tr_str_retain(rn);
                _tr_str_release(r);
                r = _strtmp_t5723;
            } else if (1) {
                __auto_type _ = _t5722;
                /* pass */
            }
        }
#line 747 "src/racecheck.tr"
        if ((!_tr_str_eqv((r), (_tr_str_lit_len("", 0LL))))) {
#line 748 "src/racecheck.tr"
            RcCk_record_site(self, _tr_str_lit_len("", 0LL), margs, 0LL);
#line 749 "src/racecheck.tr"
            ((RcSite*)List_ptr_get(self->cur->sites, (self->cur->sites->len - 1LL)))->recv = _tr_str_retain(r);
#line 750 "src/racecheck.tr"
            ((RcSite*)List_ptr_get(self->cur->sites, (self->cur->sites->len - 1LL)))->meth = _tr_str_retain(m);
        }
#line 751 "src/racecheck.tr"
        RcCk_expr(self, e);
        _tr_str_release(r);
    } else if (1) {
        __auto_type _ = _t5719;
        RcCk_expr(self, e);
    }
}

__attribute__((hot)) void RcCk_record_site(RcCk* self, TrStr target, List_ptr* args, long long skip) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 755 "src/racecheck.tr"
    RcSite* s = ((RcSite*)_tr_obj_alloc(sizeof(RcSite)));
#line 756 "src/racecheck.tr"
    TrStr _sfo_t5724 = s->target;
    s->target = _tr_str_retain(target);
    _tr_str_release(_sfo_t5724);
#line 757 "src/racecheck.tr"
    { void* _cfn_t5726 = (void*)((void*)List_ptr_new()); void* _cfo_t5726 = (void*)(s->args); s->args = (List_ptr*)_cfn_t5726; _tr_ar_coll(_cfo_t5726, ({ static const _TrDropDesc _tdd_t5725 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t5725; })); }
#line 758 "src/racecheck.tr"
    long long i = skip;
#line 759 "src/racecheck.tr"
    while ((i < args->len)) {
#line 760 "src/racecheck.tr"
        ({ __auto_type _ord_t5727 = (((Expr*)List_ptr_get(args, i))); List_ptr_append(s->args, _ord_t5727); });
#line 761 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 762 "src/racecheck.tr"
    s->line = self->cur_line;
#line 763 "src/racecheck.tr"
    s->in_loop = (self->loop_depth > 0LL);
#line 764 "src/racecheck.tr"
    s->depth = self->loop_depth;
#line 765 "src/racecheck.tr"
    TrStr _sfo_t5728 = s->recv;
    s->recv = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t5728);
#line 766 "src/racecheck.tr"
    TrStr _sfo_t5729 = s->meth;
    s->meth = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t5729);
#line 767 "src/racecheck.tr"
    List_ptr_append(self->cur->sites, _tr_obj_retain(s));
#line 768 "src/racecheck.tr"
    self->seen_spawn = true;
    _tr_obj_release(s, _trdrop_RcSite);
}

__attribute__((hot)) void RcCk_exprs(RcCk* self, List_ptr* v) {
#line 771 "src/racecheck.tr"
    long long i = 0LL;
#line 772 "src/racecheck.tr"
    while ((i < v->len)) {
#line 773 "src/racecheck.tr"
        RcCk_expr(self, ((Expr*)List_ptr_get(v, i)));
#line 774 "src/racecheck.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void RcCk_comps(RcCk* self, Expr* element, List_ptr* gens) {
#line 777 "src/racecheck.tr"
    long long i = 0LL;
#line 778 "src/racecheck.tr"
    while ((i < gens->len)) {
#line 779 "src/racecheck.tr"
        ({ TrStr _apt_t5730 = _tr_str_retain((*((Comprehension**)List_ptr_get(gens, i)))->target); RcCk_declare(self, _apt_t5730); _tr_str_release(_apt_t5730); });
#line 780 "src/racecheck.tr"
        RcCk_expr(self, (*((Comprehension**)List_ptr_get(gens, i)))->iter);
#line 781 "src/racecheck.tr"
        RcCk_exprs(self, (*((Comprehension**)List_ptr_get(gens, i)))->ifs);
#line 782 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 783 "src/racecheck.tr"
    RcCk_expr(self, element);
}

__attribute__((hot)) void RcCk_expr(RcCk* self, Expr* e) {
#line 786 "src/racecheck.tr"
    if (_rc_nul(e)) {
#line 786 "src/racecheck.tr"
        return;
    }
#line 787 "src/racecheck.tr"
    __auto_type _t5731 = (*e);
    if (_t5731.tag == Expr_EIdent) {
        __auto_type n = _t5731.data.EIdent.name;
#line 789 "src/racecheck.tr"
        List_TrStr_append(self->cur->idents, n);
#line 790 "src/racecheck.tr"
        RcCk_note(self, n, false);
    } else if (_t5731.tag == Expr_EBinOp) {
        __auto_type l = _t5731.data.EBinOp.left;
__auto_type r = _t5731.data.EBinOp.right;
#line 792 "src/racecheck.tr"
        RcCk_expr(self, l);
#line 793 "src/racecheck.tr"
        RcCk_expr(self, r);
    } else if (_t5731.tag == Expr_EUnaryOp) {
        __auto_type x = _t5731.data.EUnaryOp.expr;
        RcCk_expr(self, x);
    } else if (_t5731.tag == Expr_ECall) {
        __auto_type c = _t5731.data.ECall.callee;
__auto_type args = _t5731.data.ECall.args;
#line 796 "src/racecheck.tr"
        if ((!_rc_nul(c))) {
#line 797 "src/racecheck.tr"
            __auto_type _t5732 = (*c);
            if (_t5732.tag == Expr_EIdent) {
                __auto_type fnm = _t5732.data.EIdent.name;
#line 799 "src/racecheck.tr"
                List_TrStr_append(self->cur->calls, fnm);
#line 801 "src/racecheck.tr"
                if (((_rc_has(self->cur->locals, fnm) || _rc_has(self->cur->params, fnm)) || _rc_has(self->gnames, fnm))) {
#line 801 "src/racecheck.tr"
                    List_TrStr_append(self->cur->vcalls, fnm);
                }
#line 802 "src/racecheck.tr"
                long long cai = 0LL;
#line 803 "src/racecheck.tr"
                while ((cai < args->len)) {
#line 804 "src/racecheck.tr"
                    __auto_type _t5733 = (*((Expr*)List_ptr_get(args, cai)));
                    if (_t5733.tag == Expr_EIdent) {
                        __auto_type can = _t5733.data.EIdent.name;
#line 806 "src/racecheck.tr"
                        List_TrStr_append(self->cur->ca_fn, fnm);
#line 807 "src/racecheck.tr"
                        List_i64_append(self->cur->ca_idx, cai);
#line 808 "src/racecheck.tr"
                        List_TrStr_append(self->cur->ca_name, can);
#line 809 "src/racecheck.tr"
                        List_i64_append(self->cur->ca_line, self->cur_line);
                    } else if (1) {
                        __auto_type _ = _t5733;
                        /* pass */
                    }
#line 811 "src/racecheck.tr"
                    cai = (cai + 1LL);
                }
#line 812 "src/racecheck.tr"
                if (_tr_str_eqv((fnm), (_tr_str_lit_len("await_all", 9LL)))) {
#line 813 "src/racecheck.tr"
                    long long ai = 0LL;
#line 814 "src/racecheck.tr"
                    while ((ai < args->len)) {
#line 815 "src/racecheck.tr"
                        __auto_type _t5734 = (*((Expr*)List_ptr_get(args, ai)));
                        if (_t5734.tag == Expr_ECall) {
                            __auto_type c2 = _t5734.data.ECall.callee;
__auto_type a2 = _t5734.data.ECall.args;
#line 817 "src/racecheck.tr"
                            TrStr t2 = _tr_str_lit_len("", 0LL);
#line 818 "src/racecheck.tr"
                            if ((!_rc_nul(c2))) {
#line 819 "src/racecheck.tr"
                                __auto_type _t5735 = (*c2);
                                if (_t5735.tag == Expr_EIdent) {
                                    __auto_type n2 = _t5735.data.EIdent.name;
                                    TrStr _strtmp_t5736 = _tr_str_retain(n2);
                                    _tr_str_release(t2);
                                    t2 = _strtmp_t5736;
                                } else if (1) {
                                    __auto_type _ = _t5735;
                                    /* pass */
                                }
                            }
#line 822 "src/racecheck.tr"
                            RcCk_record_site(self, t2, a2, 0LL);
                            _tr_str_release(t2);
                        } else if (1) {
                            __auto_type _ = _t5734;
                            /* pass */
                        }
#line 824 "src/racecheck.tr"
                        ai = (ai + 1LL);
                    }
                }
            } else if (1) {
                __auto_type _ = _t5732;
#line 828 "src/racecheck.tr"
                TrStr gen_direct = _tr_str_lit_len("", 0LL);
#line 829 "src/racecheck.tr"
                __auto_type _t5737 = (*c);
                if (_t5737.tag == Expr_EIndex) {
                    __auto_type gc = _t5737.data.EIndex.obj;
#line 831 "src/racecheck.tr"
                    if ((!_rc_nul(gc))) {
#line 832 "src/racecheck.tr"
                        __auto_type _t5738 = (*gc);
                        if (_t5738.tag == Expr_EIdent) {
                            __auto_type gcn = _t5738.data.EIdent.name;
#line 834 "src/racecheck.tr"
                            if ((!((_rc_has(self->cur->locals, gcn) || _rc_has(self->cur->params, gcn)) || _rc_has(self->gnames, gcn)))) {
#line 834 "src/racecheck.tr"
                                TrStr _strtmp_t5739 = _tr_str_retain(gcn);
                                _tr_str_release(gen_direct);
                                gen_direct = _strtmp_t5739;
                            }
                        } else if (1) {
                            __auto_type _ = _t5738;
                            /* pass */
                        }
                    }
                } else if (1) {
                    __auto_type _ = _t5737;
                    /* pass */
                }
#line 837 "src/racecheck.tr"
                if ((!_tr_str_eqv((gen_direct), (_tr_str_lit_len("", 0LL))))) {
#line 837 "src/racecheck.tr"
                    List_TrStr_append(self->cur->calls, gen_direct);
                } else {
#line 839 "src/racecheck.tr"
                    List_TrStr_append(self->cur->vcalls, _tr_str_lit_len("", 0LL));
#line 840 "src/racecheck.tr"
                    RcCk_expr(self, c);
                }
                _tr_str_release(gen_direct);
            }
        }
#line 841 "src/racecheck.tr"
        RcCk_exprs(self, args);
    } else if (_t5731.tag == Expr_EMethodCall) {
        __auto_type o = _t5731.data.EMethodCall.obj;
__auto_type m = _t5731.data.EMethodCall.method;
__auto_type args = _t5731.data.EMethodCall.args;
#line 843 "src/racecheck.tr"
        RcCk_expr(self, o);
#line 844 "src/racecheck.tr"
        RcCk_exprs(self, args);
#line 845 "src/racecheck.tr"
        TrStr _tr_v_recv = _rc_root(o);
#line 846 "src/racecheck.tr"
        TrStr direct = _tr_str_lit_len("", 0LL);
#line 847 "src/racecheck.tr"
        if ((!_rc_nul(o))) {
#line 848 "src/racecheck.tr"
            __auto_type _t5740 = (*o);
            if (_t5740.tag == Expr_EIdent) {
                __auto_type dn = _t5740.data.EIdent.name;
                TrStr _strtmp_t5741 = _tr_str_retain(dn);
                _tr_str_release(direct);
                direct = _strtmp_t5741;
            } else if (1) {
                __auto_type _ = _t5740;
                /* pass */
            }
        }
#line 851 "src/racecheck.tr"
        if ((!_tr_str_eqv((direct), (_tr_str_lit_len("", 0LL))))) {
#line 852 "src/racecheck.tr"
            List_TrStr_append(self->cur->mcrecv, direct);
#line 853 "src/racecheck.tr"
            List_TrStr_append(self->cur->mcname, m);
        }
#line 854 "src/racecheck.tr"
        if ((((_tr_str_eqv((m), (_tr_str_lit_len("join", 4LL))) || _tr_str_eqv((m), (_tr_str_lit_len("wait", 4LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("free", 4LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("await", 5LL))))) {
#line 854 "src/racecheck.tr"
            self->seen_spawn = false;
        }
#line 855 "src/racecheck.tr"
        if ((_tr_str_eqv((m), (_tr_str_lit_len("spawn", 5LL))) && (args->len > 0LL))) {
#line 856 "src/racecheck.tr"
            TrStr t = _tr_str_lit_len("", 0LL);
#line 857 "src/racecheck.tr"
            __auto_type _t5742 = (*((Expr*)List_ptr_get(args, 0LL)));
            if (_t5742.tag == Expr_EIdent) {
                __auto_type tn2 = _t5742.data.EIdent.name;
                TrStr _strtmp_t5743 = _tr_str_retain(tn2);
                _tr_str_release(t);
                t = _strtmp_t5743;
            } else if (_t5742.tag == Expr_EClosure) {
                __auto_type cps = _t5742.data.EClosure.params;
__auto_type cbody = _t5742.data.EClosure.body;
#line 861 "src/racecheck.tr"
                RcFn* tmp = ({ TrStr _apt_t5744 = _tr_str_retain(self->cur->file); __auto_type _wr = (_rc_new_fn(_tr_str_lit_len("", 0LL), _apt_t5744, self->cur->line, true)); _tr_str_release(_apt_t5744); _wr; });
#line 862 "src/racecheck.tr"
                long long ci = 0LL;
#line 863 "src/racecheck.tr"
                while ((ci < cps->len)) {
#line 864 "src/racecheck.tr"
                    ({ __auto_type _ord_t5745 = (((Param*)List_ptr_get(cps, ci))->name); List_TrStr_append(tmp->params, _ord_t5745); });
#line 865 "src/racecheck.tr"
                    ci = (ci + 1LL);
                }
#line 866 "src/racecheck.tr"
                RcFn* saved = _tr_obj_retain(self->cur);
#line 867 "src/racecheck.tr"
                RcFn* _cltmp_t5746 = _tr_obj_retain(tmp);
                _tr_obj_release(self->cur, _trdrop_RcFn);
                self->cur = _cltmp_t5746;
#line 868 "src/racecheck.tr"
                RcCk_block(self, cbody);
#line 869 "src/racecheck.tr"
                RcFn* _cltmp_t5747 = _tr_obj_retain(saved);
                _tr_obj_release(self->cur, _trdrop_RcFn);
                self->cur = _cltmp_t5747;
#line 870 "src/racecheck.tr"
                long long ck = 0LL;
#line 871 "src/racecheck.tr"
                while ((ck < tmp->touched->len)) {
#line 872 "src/racecheck.tr"
                    if ((({ __auto_type _ord_t5749 = (self->cur->locals); TrStr _at_t5748 = (List_TrStr_get(tmp->touched, ck)); __auto_type _wr = (_rc_has(_ord_t5749, _at_t5748)); _tr_str_release(_at_t5748); _wr; }) || ({ __auto_type _ord_t5751 = (self->cur->params); TrStr _at_t5750 = (List_TrStr_get(tmp->touched, ck)); __auto_type _wr = (_rc_has(_ord_t5751, _at_t5750)); _tr_str_release(_at_t5750); _wr; }))) {
#line 873 "src/racecheck.tr"
                        ({ __auto_type _ord_t5752 = (({ TrStr _tr_cl = (RcCk_where(self, self->cur_line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-6] the closure passed to `spawn` captures '", 46LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5753 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5752); TrStr _tr_cr = (List_TrStr_get(tmp->touched, ck)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' from the spawning function by reference: the new thread would race on it and outlive it.\n      FIX: spawn a named `def` and pass '", 132LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5754 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5753); TrStr _tr_cr = (List_TrStr_get(tmp->touched, ck)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' as an argument (an owned value, a `Shared[T]`, or a `Mutex[T]`/`Atomic[T]` handle).", 85LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5754); _tr_str_release(_ord_t5754); });
#line 874 "src/racecheck.tr"
                        break;
                    }
#line 875 "src/racecheck.tr"
                    ck = (ck + 1LL);
                }
                _tr_obj_release(tmp, _trdrop_RcFn);
                _tr_obj_release(saved, _trdrop_RcFn);
            } else if (1) {
                __auto_type _ = _t5742;
                /* pass */
            }
#line 877 "src/racecheck.tr"
            if ((!_tr_str_eqv((t), (_tr_str_lit_len("", 0LL))))) {
#line 877 "src/racecheck.tr"
                RcCk_record_site(self, t, args, 1LL);
            }
        }
#line 878 "src/racecheck.tr"
        if (((!_tr_str_eqv((_tr_v_recv), (_tr_str_lit_len("", 0LL)))) && _rc_mut_method(m))) {
#line 879 "src/racecheck.tr"
            List_TrStr_append(self->cur->wroot, _tr_v_recv);
#line 880 "src/racecheck.tr"
            ({ TrStr _ord_t5755 = (_rc_first_prop(o)); List_TrStr_append(self->cur->wprop, _ord_t5755); _tr_str_release(_ord_t5755); });
#line 881 "src/racecheck.tr"
            List_bool_append(self->cur->wafter, self->seen_spawn);
#line 882 "src/racecheck.tr"
            RcCk_note(self, _tr_v_recv, true);
        }
        _tr_str_release(_tr_v_recv);
        _tr_str_release(direct);
    } else if (_t5731.tag == Expr_EPropAccess) {
        __auto_type o = _t5731.data.EPropAccess.obj;
        RcCk_expr(self, o);
    } else if (_t5731.tag == Expr_EIndex) {
        __auto_type o = _t5731.data.EIndex.obj;
__auto_type i = _t5731.data.EIndex._tr_v_index;
#line 885 "src/racecheck.tr"
        RcCk_expr(self, o);
#line 886 "src/racecheck.tr"
        RcCk_expr(self, i);
    } else if (_t5731.tag == Expr_ECast) {
        __auto_type x = _t5731.data.ECast.expr;
        RcCk_expr(self, x);
    } else if (_t5731.tag == Expr_EFString) {
        __auto_type parts = _t5731.data.EFString.parts;
#line 889 "src/racecheck.tr"
        long long pi = 0LL;
#line 890 "src/racecheck.tr"
        while ((pi < parts->len)) {
#line 891 "src/racecheck.tr"
            if (((FStringPart*)List_ptr_get(parts, pi))->is_expr) {
#line 891 "src/racecheck.tr"
                RcCk_expr(self, ((FStringPart*)List_ptr_get(parts, pi))->expr);
            }
#line 892 "src/racecheck.tr"
            pi = (pi + 1LL);
        }
    } else if (_t5731.tag == Expr_ETryExpr) {
        __auto_type x = _t5731.data.ETryExpr.expr;
        RcCk_expr(self, x);
    } else if (_t5731.tag == Expr_EClosure) {
        __auto_type params = _t5731.data.EClosure.params;
__auto_type body = _t5731.data.EClosure.body;
#line 895 "src/racecheck.tr"
        long long ci = 0LL;
#line 896 "src/racecheck.tr"
        while ((ci < params->len)) {
#line 897 "src/racecheck.tr"
            ({ TrStr _apt_t5756 = _tr_str_retain(((Param*)List_ptr_get(params, ci))->name); RcCk_declare(self, _apt_t5756); _tr_str_release(_apt_t5756); });
#line 898 "src/racecheck.tr"
            ci = (ci + 1LL);
        }
#line 899 "src/racecheck.tr"
        RcCk_block(self, body);
    } else if (_t5731.tag == Expr_ESuperMethodCall) {
        __auto_type args = _t5731.data.ESuperMethodCall.args;
        RcCk_exprs(self, args);
    } else if (_t5731.tag == Expr_EList) {
        __auto_type items = _t5731.data.EList.items;
        RcCk_exprs(self, items);
    } else if (_t5731.tag == Expr_ESet) {
        __auto_type items = _t5731.data.ESet.items;
        RcCk_exprs(self, items);
    } else if (_t5731.tag == Expr_ETuple) {
        __auto_type items = _t5731.data.ETuple.items;
        RcCk_exprs(self, items);
    } else if (_t5731.tag == Expr_EDict) {
        __auto_type ks = _t5731.data.EDict.keys;
__auto_type vs = _t5731.data.EDict.vals;
#line 905 "src/racecheck.tr"
        RcCk_exprs(self, ks);
#line 906 "src/racecheck.tr"
        RcCk_exprs(self, vs);
    } else if (_t5731.tag == Expr_EListComp) {
        __auto_type el = _t5731.data.EListComp.element;
__auto_type gens = _t5731.data.EListComp.generators;
        RcCk_comps(self, el, gens);
    } else if (_t5731.tag == Expr_EGeneratorExpr) {
        __auto_type el = _t5731.data.EGeneratorExpr.element;
__auto_type gens = _t5731.data.EGeneratorExpr.generators;
        RcCk_comps(self, el, gens);
    } else if (_t5731.tag == Expr_ESlice) {
        __auto_type a = _t5731.data.ESlice.start;
__auto_type b = _t5731.data.ESlice.stop;
__auto_type c = _t5731.data.ESlice.step;
#line 910 "src/racecheck.tr"
        RcCk_expr(self, a);
#line 911 "src/racecheck.tr"
        RcCk_expr(self, b);
#line 912 "src/racecheck.tr"
        RcCk_expr(self, c);
    } else if (_t5731.tag == Expr_EAwait) {
        __auto_type x = _t5731.data.EAwait.expr;
#line 914 "src/racecheck.tr"
        self->cur->awaits = (self->cur->awaits + 1LL);
#line 915 "src/racecheck.tr"
        RcCk_expr(self, x);
    } else if (_t5731.tag == Expr_EYield) {
        __auto_type x = _t5731.data.EYield.expr;
        RcCk_expr(self, x);
    } else if (_t5731.tag == Expr_ETry) {
        __auto_type tb = _t5731.data.ETry.try_body;
__auto_type catches = _t5731.data.ETry.catches;
__auto_type fb = _t5731.data.ETry.finally_b;
#line 918 "src/racecheck.tr"
        RcCk_block(self, tb);
#line 919 "src/racecheck.tr"
        long long ci2 = 0LL;
#line 920 "src/racecheck.tr"
        while ((ci2 < catches->len)) {
#line 921 "src/racecheck.tr"
            RcCk_pblock(self, (*((CatchClause**)List_ptr_get(catches, ci2)))->body);
#line 922 "src/racecheck.tr"
            ci2 = (ci2 + 1LL);
        }
#line 923 "src/racecheck.tr"
        RcCk_block(self, fb);
    } else if (_t5731.tag == Expr_ERange) {
        __auto_type a = _t5731.data.ERange.start;
__auto_type b = _t5731.data.ERange.end;
#line 925 "src/racecheck.tr"
        RcCk_expr(self, a);
#line 926 "src/racecheck.tr"
        RcCk_expr(self, b);
    } else if (_t5731.tag == Expr_EIfElse) {
        __auto_type c = _t5731.data.EIfElse.cond;
__auto_type a = _t5731.data.EIfElse.then_expr;
__auto_type b = _t5731.data.EIfElse.else_expr;
#line 928 "src/racecheck.tr"
        RcCk_expr(self, c);
#line 929 "src/racecheck.tr"
        RcCk_expr(self, a);
#line 930 "src/racecheck.tr"
        RcCk_expr(self, b);
    } else if (_t5731.tag == Expr_EDo) {
        __auto_type b = _t5731.data.EDo.body;
        RcCk_block(self, b);
    } else if (_t5731.tag == Expr_EMatch) {
        __auto_type s = _t5731.data.EMatch.subj;
__auto_type arms = _t5731.data.EMatch.arms;
#line 933 "src/racecheck.tr"
        RcCk_expr(self, s);
#line 934 "src/racecheck.tr"
        long long mi = 0LL;
#line 935 "src/racecheck.tr"
        while ((mi < arms->len)) {
#line 936 "src/racecheck.tr"
            RcCk_expr(self, ((MatchArm*)List_ptr_get(arms, mi))->guard);
#line 937 "src/racecheck.tr"
            RcCk_pblock(self, ((MatchArm*)List_ptr_get(arms, mi))->body);
#line 938 "src/racecheck.tr"
            mi = (mi + 1LL);
        }
    } else if (_t5731.tag == Expr_EMacroCall) {
        __auto_type args = _t5731.data.EMacroCall.args;
        RcCk_exprs(self, args);
    } else if (_t5731.tag == Expr_ELoop) {
        __auto_type b = _t5731.data.ELoop.body;
        RcCk_block(self, b);
    } else if (_t5731.tag == Expr_EWhileExpr) {
        __auto_type c = _t5731.data.EWhileExpr.cond;
__auto_type b = _t5731.data.EWhileExpr.body;
__auto_type eb = _t5731.data.EWhileExpr.else_body;
#line 942 "src/racecheck.tr"
        RcCk_expr(self, c);
#line 943 "src/racecheck.tr"
        RcCk_block(self, b);
#line 944 "src/racecheck.tr"
        RcCk_block(self, eb);
    } else if (1) {
        __auto_type _ = _t5731;
        /* pass */
    }
}

__attribute__((hot)) void RcCk_add_method(RcCk* self, FunctionDef* f, TrStr cls, TrStr file, bool lib) {
#line 948 "src/racecheck.tr"
    ({ TrStr _at_t5757 = (({ TrStr _tr_cl = (_tr_strx_concatv((cls), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (f->name)); _tr_str_release(_tr_cl); _tr_cres; })); RcCk_add_fn_named(self, f, _at_t5757, file, lib); _tr_str_release(_at_t5757); });
}

__attribute__((hot)) void RcCk_add_fn(RcCk* self, FunctionDef* f, TrStr file, bool lib) {
#line 951 "src/racecheck.tr"
    ({ TrStr _apt_t5758 = _tr_str_retain(f->name); RcCk_add_fn_named(self, f, _apt_t5758, file, lib); _tr_str_release(_apt_t5758); });
}

__attribute__((hot)) void RcCk_add_fn_named(RcCk* self, FunctionDef* f, TrStr nm, TrStr file, bool lib) {
#line 954 "src/racecheck.tr"
    RcFn* rf = _rc_new_fn(nm, file, f->line, (lib || f->is_lib));
#line 955 "src/racecheck.tr"
    long long pi = 0LL;
#line 956 "src/racecheck.tr"
    while ((pi < f->params->len)) {
#line 957 "src/racecheck.tr"
        ({ __auto_type _ord_t5759 = (((Param*)List_ptr_get(f->params, pi))->name); List_TrStr_append(rf->params, _ord_t5759); });
#line 958 "src/racecheck.tr"
        if ((!rf->is_lib)) {
#line 958 "src/racecheck.tr"
            ({ __auto_type _ord_t5760 = (((Param*)List_ptr_get(f->params, pi))->ty); __auto_type _ord_t5761 = (f->line); RcCk_ty_check(self, _ord_t5760, file, _ord_t5761); });
        }
#line 959 "src/racecheck.tr"
        AstType** pt = ((Param*)List_ptr_get(f->params, pi))->ty;
#line 960 "src/racecheck.tr"
        if ((((unsigned long long)(pt)) != ((unsigned long long)(0LL)))) {
#line 961 "src/racecheck.tr"
            ({ __auto_type _ord_t5762 = ((*pt)->name); List_TrStr_append(rf->ptypes, _ord_t5762); });
#line 962 "src/racecheck.tr"
            if (((*pt)->args->len > 0LL)) {
#line 962 "src/racecheck.tr"
                ({ __auto_type _ord_t5763 = ((*((AstType**)List_ptr_get((*pt)->args, 0LL)))->name); List_TrStr_append(rf->pinner, _ord_t5763); });
            } else {
#line 963 "src/racecheck.tr"
                List_TrStr_append(rf->pinner, _tr_str_lit_len("", 0LL));
            }
        } else {
#line 965 "src/racecheck.tr"
            List_TrStr_append(rf->ptypes, _tr_str_lit_len("", 0LL));
#line 966 "src/racecheck.tr"
            List_TrStr_append(rf->pinner, _tr_str_lit_len("", 0LL));
        }
#line 967 "src/racecheck.tr"
        pi = (pi + 1LL);
    }
#line 968 "src/racecheck.tr"
    List_ptr_append(self->fns, _tr_obj_retain(rf));
#line 969 "src/racecheck.tr"
    if (rf->is_lib) {
#line 969 "src/racecheck.tr"
        _tr_obj_release(rf, _trdrop_RcFn);
        return;
    }
#line 970 "src/racecheck.tr"
    RcFn* saved = _tr_obj_retain(self->cur);
#line 971 "src/racecheck.tr"
    long long saved_line = self->cur_line;
#line 972 "src/racecheck.tr"
    long long saved_ld = self->loop_depth;
#line 973 "src/racecheck.tr"
    bool saved_sp = self->seen_spawn;
#line 974 "src/racecheck.tr"
    RcFn* _cltmp_t5764 = _tr_obj_retain(rf);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t5764;
#line 975 "src/racecheck.tr"
    self->cur_line = f->line;
#line 976 "src/racecheck.tr"
    self->loop_depth = 0LL;
#line 977 "src/racecheck.tr"
    self->seen_spawn = false;
#line 978 "src/racecheck.tr"
    RcCk_block(self, f->body);
#line 979 "src/racecheck.tr"
    long long tw = 0LL;
#line 980 "src/racecheck.tr"
    while ((tw < rf->thr_made->len)) {
#line 981 "src/racecheck.tr"
        if (({ __auto_type _ord_t5766 = (rf->idents); TrStr _at_t5765 = (List_TrStr_get(rf->thr_made, tw)); __auto_type _wr = ((!_rc_has(_ord_t5766, _at_t5765))); _tr_str_release(_at_t5765); _wr; })) {
#line 982 "src/racecheck.tr"
            ({ __auto_type _ord_t5767 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("W|", 2LL)), (file))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(List_i64_get(rf->thr_line, tw))))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [T-9] the Thread handle '", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5768 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5767); TrStr _tr_cr = (List_TrStr_get(rf->thr_made, tw)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is never joined, detached or used: the thread runs unsupervised and the program may exit while it is still working.\n      FIX: call `", 135LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5769 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5768); TrStr _tr_cr = (List_TrStr_get(rf->thr_made, tw)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".join()` (wait for it) or `", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5770 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5769); TrStr _tr_cr = (List_TrStr_get(rf->thr_made, tw)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".detach()` (run independently).", 31LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(rf->msgs, _ord_t5770); _tr_str_release(_ord_t5770); });
        }
#line 983 "src/racecheck.tr"
        tw = (tw + 1LL);
    }
#line 984 "src/racecheck.tr"
    RcFn* _cltmp_t5771 = _tr_obj_retain(saved);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t5771;
#line 985 "src/racecheck.tr"
    self->cur_line = saved_line;
#line 986 "src/racecheck.tr"
    self->loop_depth = saved_ld;
#line 987 "src/racecheck.tr"
    self->seen_spawn = saved_sp;
    _tr_obj_release(rf, _trdrop_RcFn);
    _tr_obj_release(saved, _trdrop_RcFn);
}

__attribute__((hot)) void RcCk_add_global(RcCk* self, TrStr name, bool is_mut, bool is_const, AstType** ty, Expr* v, TrStr df) {
#line 990 "src/racecheck.tr"
    List_TrStr_append(self->gnames, name);
#line 991 "src/racecheck.tr"
    List_TrStr_append(self->gfiles, df);
#line 992 "src/racecheck.tr"
    TrStr tn = _tr_str_lit_len("", 0LL);
#line 993 "src/racecheck.tr"
    if ((((unsigned long long)(ty)) != ((unsigned long long)(0LL)))) {
#line 993 "src/racecheck.tr"
        TrStr _strtmp_t5772 = _tr_str_retain((*ty)->name);
        _tr_str_release(tn);
        tn = _strtmp_t5772;
    }
#line 994 "src/racecheck.tr"
    if (_tr_str_eqv((tn), (_tr_str_lit_len("", 0LL)))) {
#line 994 "src/racecheck.tr"
        TrStr _strtmp_t5773 = _rc_ctor_name(v);
        _tr_str_release(tn);
        tn = _strtmp_t5773;
    }
#line 995 "src/racecheck.tr"
    bool sync = _rc_sync_ty(tn);
#line 996 "src/racecheck.tr"
    if (((!sync) && (!_tr_str_eqv((tn), (_tr_str_lit_len("", 0LL)))))) {
#line 997 "src/racecheck.tr"
        long long ci0 = RcCk_find_class(self, tn);
#line 998 "src/racecheck.tr"
        if (((ci0 >= 0LL) && List_bool_get(self->class_lib, ci0))) {
#line 998 "src/racecheck.tr"
            sync = true;
        }
    }
#line 999 "src/racecheck.tr"
    if ((_tr_str_eqv((tn), (_tr_str_lit_len("", 0LL))) && (!_rc_nul(v)))) {
#line 1000 "src/racecheck.tr"
        __auto_type _t5774 = (*v);
        if (_t5774.tag == Expr_ELitInt) {
            __auto_type _ = _t5774.data.ELitInt.val;
            /* pass */
        } else if (_t5774.tag == Expr_ELitFloat) {
            __auto_type _ = _t5774.data.ELitFloat.val;
            /* pass */
        } else if (_t5774.tag == Expr_ELitStr) {
            /* pass */
        } else if (_t5774.tag == Expr_ELitBool) {
            __auto_type _ = _t5774.data.ELitBool.val;
            /* pass */
        } else if (_t5774.tag == Expr_EList) {
            __auto_type _ = _t5774.data.EList.items;
            /* pass */
        } else if (_t5774.tag == Expr_EDict) {
            /* pass */
        } else if (1) {
            __auto_type _ = _t5774;
            sync = true;
        }
    }
#line 1008 "src/racecheck.tr"
    if ((!(is_mut && (!is_const)))) {
#line 1010 "src/racecheck.tr"
        bool content_mut = (((((_tr_str_eqv((tn), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Set", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Map", 3LL)))) || (RcCk_find_class(self, tn) >= 0LL));
#line 1011 "src/racecheck.tr"
        if ((_tr_str_eqv((tn), (_tr_str_lit_len("", 0LL))) && (!_rc_nul(v)))) {
#line 1012 "src/racecheck.tr"
            __auto_type _t5775 = (*v);
            if (_t5775.tag == Expr_EList) {
                __auto_type _ = _t5775.data.EList.items;
                content_mut = true;
            } else if (_t5775.tag == Expr_EDict) {
                content_mut = true;
            } else if (_t5775.tag == Expr_ESet) {
                __auto_type _ = _t5775.data.ESet.items;
                content_mut = true;
            } else if (1) {
                __auto_type _ = _t5775;
                /* pass */
            }
        }
#line 1017 "src/racecheck.tr"
        if ((!content_mut)) {
#line 1017 "src/racecheck.tr"
            sync = true;
        }
    }
#line 1018 "src/racecheck.tr"
    List_bool_append(self->gsync, sync);
#line 1019 "src/racecheck.tr"
    List_TrStr_append(self->gtn, tn);
    _tr_str_release(tn);
}

__attribute__((hot)) long long RcCk_find_fn(RcCk* self, TrStr name) {
#line 1022 "src/racecheck.tr"
    long long i = 0LL;
#line 1023 "src/racecheck.tr"
    while ((i < self->fns->len)) {
#line 1024 "src/racecheck.tr"
        if ((_tr_str_eqv((((RcFn*)List_ptr_get(self->fns, i))->name), (name)) && (!((RcFn*)List_ptr_get(self->fns, i))->is_lib))) {
#line 1024 "src/racecheck.tr"
            return i;
        }
#line 1025 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1026 "src/racecheck.tr"
    return (0LL - 1LL);
}

__attribute__((hot)) long long RcCk_find_class(RcCk* self, TrStr name) {
#line 1029 "src/racecheck.tr"
    long long i = 0LL;
#line 1030 "src/racecheck.tr"
    while ((i < self->classes->len)) {
#line 1031 "src/racecheck.tr"
        if (_tr_str_eqv((((ClassDef*)List_ptr_get(self->classes, i))->name), (name))) {
#line 1031 "src/racecheck.tr"
            return i;
        }
#line 1032 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1033 "src/racecheck.tr"
    return (0LL - 1LL);
}

__attribute__((hot)) bool RcCk_field_plain(RcCk* self, TrStr cn, TrStr prop) {
#line 1037 "src/racecheck.tr"
    long long ci = RcCk_find_class(self, cn);
#line 1038 "src/racecheck.tr"
    if ((ci < 0LL)) {
#line 1038 "src/racecheck.tr"
        return false;
    }
#line 1039 "src/racecheck.tr"
    ClassDef* cls = ((ClassDef*)List_ptr_get(self->classes, ci));
#line 1040 "src/racecheck.tr"
    long long i = 0LL;
#line 1041 "src/racecheck.tr"
    while ((i < cls->fields->len)) {
#line 1042 "src/racecheck.tr"
        if (_tr_str_eqv((((FieldDef*)List_ptr_get(cls->fields, i))->name), (prop))) {
#line 1043 "src/racecheck.tr"
            AstType** ft = ((FieldDef*)List_ptr_get(cls->fields, i))->ty;
#line 1044 "src/racecheck.tr"
            if ((((unsigned long long)(ft)) == ((unsigned long long)(0LL)))) {
#line 1044 "src/racecheck.tr"
                return false;
            }
#line 1045 "src/racecheck.tr"
            TrStr tn = _tr_str_retain((*ft)->name);
#line 1046 "src/racecheck.tr"
            if (_rc_sync_ty(tn)) {
#line 1046 "src/racecheck.tr"
                _tr_str_release(tn);
                return false;
            }
#line 1047 "src/racecheck.tr"
            long long ni = RcCk_find_class(self, tn);
#line 1048 "src/racecheck.tr"
            if (((ni >= 0LL) && List_bool_get(self->class_lib, ni))) {
#line 1048 "src/racecheck.tr"
                _tr_str_release(tn);
                return false;
            }
#line 1049 "src/racecheck.tr"
            _tr_str_release(tn);
            return true;
        }
#line 1050 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1051 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) long long RcCk_fn_index(RcCk* self, TrStr name) {
#line 1055 "src/racecheck.tr"
    if ((!self->vtaken_ok)) {
#line 1055 "src/racecheck.tr"
        RcCk_value_taken(self);
    }
#line 1056 "src/racecheck.tr"
    if (_tr_dict_contains(self->fnmap, _tr_strz(name))) {
#line 1056 "src/racecheck.tr"
        return ((long long)(uintptr_t)_tr_dict_get(self->fnmap, _tr_strz(name)));
    }
#line 1057 "src/racecheck.tr"
    return (0LL - 1LL);
}

__attribute__((hot)) List_i64* RcCk_value_taken(RcCk* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1062 "src/racecheck.tr"
    if (self->vtaken_ok) {
#line 1062 "src/racecheck.tr"
        return self->vtaken;
    }
#line 1063 "src/racecheck.tr"
    self->vtaken_ok = true;
#line 1064 "src/racecheck.tr"
    { void* _cfn_t5777 = (void*)(_tr_dict_new(64LL)); void* _cfo_t5777 = (void*)(self->fnmap); self->fnmap = (TrMap*)_cfn_t5777; _tr_ar_coll(_cfo_t5777, ({ static const _TrDropDesc _tdd_t5776 = {_TR_DK_DICT, 0, 0}; &_tdd_t5776; })); }
#line 1065 "src/racecheck.tr"
    long long fi = (self->fns->len - 1LL);
#line 1066 "src/racecheck.tr"
    while ((fi >= 0LL)) {
#line 1067 "src/racecheck.tr"
        if ((!((RcFn*)List_ptr_get(self->fns, fi))->is_lib)) {
#line 1067 "src/racecheck.tr"
            ({ __auto_type _ord_t5778 = (((RcFn*)List_ptr_get(self->fns, fi))->name); _tr_dict_set(self->fnmap, _tr_strz(_ord_t5778), fi); });
        }
#line 1068 "src/racecheck.tr"
        fi = (fi - 1LL);
    }
#line 1069 "src/racecheck.tr"
    { void* _cfn_t5780 = (void*)((void*)List_i64_new()); void* _cfo_t5780 = (void*)(self->vtaken); self->vtaken = (List_i64*)_cfn_t5780; _tr_ar_coll(_cfo_t5780, ({ static const _TrDropDesc _tdd_t5779 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t5779; })); }
#line 1070 "src/racecheck.tr"
    long long i = 0LL;
#line 1071 "src/racecheck.tr"
    while ((i < self->fns->len)) {
#line 1072 "src/racecheck.tr"
        RcFn* f = ((RcFn*)List_ptr_get(self->fns, i));
#line 1073 "src/racecheck.tr"
        if ((!f->is_lib)) {
#line 1074 "src/racecheck.tr"
            long long j = 0LL;
#line 1075 "src/racecheck.tr"
            while ((j < f->idents->len)) {
#line 1076 "src/racecheck.tr"
                TrStr nm = List_TrStr_get(f->idents, j);
#line 1077 "src/racecheck.tr"
                if (((_tr_dict_contains(self->fnmap, _tr_strz(nm)) && (!_rc_has(f->locals, nm))) && (!_rc_has(f->params, nm)))) {
#line 1078 "src/racecheck.tr"
                    long long ni = ((long long)(uintptr_t)_tr_dict_get(self->fnmap, _tr_strz(nm)));
#line 1079 "src/racecheck.tr"
                    if ((!_rc_idx_has(self->vtaken, ni))) {
#line 1079 "src/racecheck.tr"
                        List_i64_append(self->vtaken, ni);
                    }
                }
#line 1080 "src/racecheck.tr"
                j = (j + 1LL);
                _tr_str_release(nm);
            }
        }
#line 1081 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1082 "src/racecheck.tr"
    long long tj = 0LL;
#line 1083 "src/racecheck.tr"
    while ((tj < self->top_idents->len)) {
#line 1084 "src/racecheck.tr"
        TrStr tn = List_TrStr_get(self->top_idents, tj);
#line 1085 "src/racecheck.tr"
        if (_tr_dict_contains(self->fnmap, _tr_strz(tn))) {
#line 1086 "src/racecheck.tr"
            long long tni = ((long long)(uintptr_t)_tr_dict_get(self->fnmap, _tr_strz(tn)));
#line 1087 "src/racecheck.tr"
            if ((!_rc_idx_has(self->vtaken, tni))) {
#line 1087 "src/racecheck.tr"
                List_i64_append(self->vtaken, tni);
            }
        }
#line 1088 "src/racecheck.tr"
        tj = (tj + 1LL);
        _tr_str_release(tn);
    }
#line 1089 "src/racecheck.tr"
    return self->vtaken;
}

__attribute__((hot)) bool RcCk_has_field(RcCk* self, TrStr cn, TrStr m) {
#line 1093 "src/racecheck.tr"
    long long ci = RcCk_find_class(self, cn);
#line 1094 "src/racecheck.tr"
    if ((ci < 0LL)) {
#line 1094 "src/racecheck.tr"
        return false;
    }
#line 1095 "src/racecheck.tr"
    ClassDef* cls = ((ClassDef*)List_ptr_get(self->classes, ci));
#line 1096 "src/racecheck.tr"
    long long i = 0LL;
#line 1097 "src/racecheck.tr"
    while ((i < cls->fields->len)) {
#line 1098 "src/racecheck.tr"
        if (_tr_str_eqv((((FieldDef*)List_ptr_get(cls->fields, i))->name), (m))) {
#line 1098 "src/racecheck.tr"
            return true;
        }
#line 1099 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1100 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) void RcCk_reach_add(RcCk* self, List_i64* seen, long long ni, TrStr note) {
#line 1103 "src/racecheck.tr"
    if (((ni < 0LL) || _rc_idx_has(seen, ni))) {
#line 1103 "src/racecheck.tr"
        return;
    }
#line 1104 "src/racecheck.tr"
    List_i64_append(seen, ni);
#line 1105 "src/racecheck.tr"
    List_TrStr_append(self->rnote, note);
}

__attribute__((hot)) List_i64* RcCk_reach(RcCk* self, long long ti) {
#line 1111 "src/racecheck.tr"
    List_i64* seeds = (void*)List_i64_new();
#line 1112 "src/racecheck.tr"
    List_i64_append(seeds, ti);
#line 1113 "src/racecheck.tr"
    return RcCk_reach_from(self, seeds, _tr_str_lit_len("", 0LL));
}

__attribute__((hot)) List_i64* RcCk_reach_from(RcCk* self, List_i64* seeds, TrStr note0) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1116 "src/racecheck.tr"
    List_i64* seen = (void*)List_i64_new();
#line 1117 "src/racecheck.tr"
    { void* _cfn_t5782 = (void*)((void*)List_TrStr_new()); void* _cfo_t5782 = (void*)(self->rnote); self->rnote = (List_TrStr*)_cfn_t5782; _tr_ar_coll(_cfo_t5782, ({ static const _TrDropDesc _tdd_t5781 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5781; })); }
#line 1118 "src/racecheck.tr"
    long long si = 0LL;
#line 1119 "src/racecheck.tr"
    while ((si < seeds->len)) {
#line 1120 "src/racecheck.tr"
        RcCk_reach_add(self, seen, List_i64_get(seeds, si), note0);
#line 1121 "src/racecheck.tr"
        si = (si + 1LL);
    }
#line 1122 "src/racecheck.tr"
    long long k = 0LL;
#line 1123 "src/racecheck.tr"
    while ((k < seen->len)) {
#line 1124 "src/racecheck.tr"
        RcFn* f = ({ __auto_type _ord_t5783 = (List_i64_get(seen, k)); __auto_type _wr = (((RcFn*)List_ptr_get(self->fns, _ord_t5783))); _wr; });
#line 1125 "src/racecheck.tr"
        TrStr pnote = List_TrStr_get(self->rnote, k);
#line 1126 "src/racecheck.tr"
        long long ci = 0LL;
#line 1127 "src/racecheck.tr"
        while ((ci < f->calls->len)) {
#line 1128 "src/racecheck.tr"
            ({ TrStr _at_t5784 = (List_TrStr_get(f->calls, ci)); RcCk_reach_add(self, seen, RcCk_fn_index(self, _at_t5784), pnote); _tr_str_release(_at_t5784); });
#line 1129 "src/racecheck.tr"
            ci = (ci + 1LL);
        }
#line 1134 "src/racecheck.tr"
        TrStr vname = _tr_str_lit_len("", 0LL);
#line 1135 "src/racecheck.tr"
        bool has_v = false;
#line 1136 "src/racecheck.tr"
        long long vci = 0LL;
#line 1137 "src/racecheck.tr"
        while ((vci < f->vcalls->len)) {
#line 1138 "src/racecheck.tr"
            if (({ __auto_type _ord_t5786 = (f->params); TrStr _at_t5785 = (List_TrStr_get(f->vcalls, vci)); __auto_type _wr = ((!_rc_has(_ord_t5786, _at_t5785))); _tr_str_release(_at_t5785); _wr; })) {
#line 1139 "src/racecheck.tr"
                if ((!has_v)) {
#line 1139 "src/racecheck.tr"
                    TrStr _strtmp_t5787 = List_TrStr_get(f->vcalls, vci);
                    _tr_str_release(vname);
                    vname = _strtmp_t5787;
                }
#line 1140 "src/racecheck.tr"
                has_v = true;
            }
#line 1141 "src/racecheck.tr"
            vci = (vci + 1LL);
        }
#line 1142 "src/racecheck.tr"
        long long mci = 0LL;
#line 1143 "src/racecheck.tr"
        while ((mci < f->mcrecv->len)) {
#line 1144 "src/racecheck.tr"
            TrStr rcv = List_TrStr_get(f->mcrecv, mci);
#line 1145 "src/racecheck.tr"
            TrStr rcn = _tr_str_lit_len("", 0LL);
#line 1146 "src/racecheck.tr"
            if (_tr_str_eqv((rcv), (_tr_str_lit_len("self", 4LL)))) {
#line 1147 "src/racecheck.tr"
                long long dot = ({ TrStr _apt_t5788 = _tr_str_retain(f->name); __auto_type _wr = (_rc_dot(_apt_t5788)); _tr_str_release(_apt_t5788); _wr; });
#line 1148 "src/racecheck.tr"
                if ((dot > 0LL)) {
#line 1148 "src/racecheck.tr"
                    TrStr _strtmp_t5789 = _tr_str_slicev((f->name), 0LL, dot);
                    _tr_str_release(rcn);
                    rcn = _strtmp_t5789;
                }
            } else {
#line 1150 "src/racecheck.tr"
                TrStr _strtmp_t5790 = RcCk_lclass(self, f, rcv);
                _tr_str_release(rcn);
                rcn = _strtmp_t5790;
#line 1151 "src/racecheck.tr"
                if (_tr_str_eqv((rcn), (_tr_str_lit_len("", 0LL)))) {
#line 1152 "src/racecheck.tr"
                    long long gj = 0LL;
#line 1153 "src/racecheck.tr"
                    while ((gj < self->gnames->len)) {
#line 1154 "src/racecheck.tr"
                        if (({ TrStr _cmpa_t5791 = (List_TrStr_get(self->gnames, gj)); TrStr _cmpb_t5792 = (rcv); _Bool _cmpr_t5793 = _tr_str_eqv(_cmpa_t5791, _cmpb_t5792); _tr_str_release(_cmpa_t5791); _cmpr_t5793; })) {
#line 1154 "src/racecheck.tr"
                            TrStr _strtmp_t5794 = List_TrStr_get(self->gtn, gj);
                            _tr_str_release(rcn);
                            rcn = _strtmp_t5794;
                        }
#line 1155 "src/racecheck.tr"
                        gj = (gj + 1LL);
                    }
                }
            }
#line 1156 "src/racecheck.tr"
            if ((!_tr_str_eqv((rcn), (_tr_str_lit_len("", 0LL))))) {
#line 1157 "src/racecheck.tr"
                long long mni = ({ TrStr _at_t5795 = (({ TrStr _tr_cl = (_tr_strx_concatv((rcn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cr = (List_TrStr_get(f->mcname, mci)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = (RcCk_fn_index(self, _at_t5795)); _tr_str_release(_at_t5795); _wr; });
#line 1158 "src/racecheck.tr"
                if ((mni >= 0LL)) {
#line 1158 "src/racecheck.tr"
                    RcCk_reach_add(self, seen, mni, pnote);
                } else if (({ TrStr _at_t5796 = (List_TrStr_get(f->mcname, mci)); __auto_type _wr = (RcCk_has_field(self, rcn, _at_t5796)); _tr_str_release(_at_t5796); _wr; })) {
#line 1161 "src/racecheck.tr"
                    if ((!has_v)) {
#line 1161 "src/racecheck.tr"
                        TrStr _strtmp_t5797 = ({ TrStr _tr_cl = (_tr_strx_concatv((rcv), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cr = (List_TrStr_get(f->mcname, mci)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
                        _tr_str_release(vname);
                        vname = _strtmp_t5797;
                    }
#line 1162 "src/racecheck.tr"
                    has_v = true;
                }
            }
#line 1163 "src/racecheck.tr"
            mci = (mci + 1LL);
            _tr_str_release(rcv);
            _tr_str_release(rcn);
        }
#line 1165 "src/racecheck.tr"
        long long ii = 0LL;
#line 1166 "src/racecheck.tr"
        while ((ii < f->idents->len)) {
#line 1167 "src/racecheck.tr"
            TrStr nm = List_TrStr_get(f->idents, ii);
#line 1168 "src/racecheck.tr"
            long long ni = RcCk_fn_index(self, nm);
#line 1169 "src/racecheck.tr"
            if ((((ni >= 0LL) && (!_rc_has(f->locals, nm))) && (!_rc_has(f->params, nm)))) {
#line 1170 "src/racecheck.tr"
                TrStr n2 = _tr_str_retain(pnote);
#line 1171 "src/racecheck.tr"
                if (_tr_str_eqv((n2), (_tr_str_lit_len("", 0LL)))) {
#line 1171 "src/racecheck.tr"
                    TrStr _strtmp_t5798 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (f->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' uses the function '", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' as a value, so the thread may call it", 39LL))); _tr_str_release(_tr_cl); _tr_cres; });
                    _tr_str_release(n2);
                    n2 = _strtmp_t5798;
                }
#line 1172 "src/racecheck.tr"
                RcCk_reach_add(self, seen, ni, n2);
                _tr_str_release(n2);
            }
#line 1173 "src/racecheck.tr"
            ii = (ii + 1LL);
            _tr_str_release(nm);
        }
#line 1174 "src/racecheck.tr"
        if (has_v) {
#line 1177 "src/racecheck.tr"
            List_i64* vt = RcCk_value_taken(self);
#line 1178 "src/racecheck.tr"
            long long vi = 0LL;
#line 1179 "src/racecheck.tr"
            while ((vi < vt->len)) {
#line 1180 "src/racecheck.tr"
                TrStr n3 = _tr_str_retain(pnote);
#line 1181 "src/racecheck.tr"
                if (_tr_str_eqv((n3), (_tr_str_lit_len("", 0LL)))) {
#line 1182 "src/racecheck.tr"
                    TrStr shown = _tr_str_retain(vname);
#line 1183 "src/racecheck.tr"
                    if (_tr_str_eqv((shown), (_tr_str_lit_len("", 0LL)))) {
#line 1183 "src/racecheck.tr"
                        TrStr _strtmp_t5799 = _tr_str_lit_len("a computed callee", 17LL);
                        _tr_str_release(shown);
                        shown = _strtmp_t5799;
                    } else {
#line 1184 "src/racecheck.tr"
                        TrStr _strtmp_t5800 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (shown))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
                        _tr_str_release(shown);
                        shown = _strtmp_t5800;
                    }
#line 1185 "src/racecheck.tr"
                    TrStr _strtmp_t5803 = ({ __auto_type _ord_t5802 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (f->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' calls the function value ", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (shown)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(", which may be '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5801 = (List_i64_get(vt, vi)); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5802); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (((RcFn*)List_ptr_get(self->fns, _ord_t5801))->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
                    _tr_str_release(n3);
                    n3 = _strtmp_t5803;
                    _tr_str_release(shown);
                }
#line 1186 "src/racecheck.tr"
                RcCk_reach_add(self, seen, List_i64_get(vt, vi), n3);
#line 1187 "src/racecheck.tr"
                vi = (vi + 1LL);
                _tr_str_release(n3);
            }
        }
#line 1188 "src/racecheck.tr"
        k = (k + 1LL);
        _tr_str_release(pnote);
        _tr_str_release(vname);
    }
#line 1189 "src/racecheck.tr"
    return seen;
}

__attribute__((hot)) void RcCk_analyze_site(RcCk* self, RcFn* f, RcSite* s) {
#line 1193 "src/racecheck.tr"
    if (((!_tr_str_eqv((s->target), (_tr_str_lit_len("", 0LL)))) && ({ __auto_type _ord_t5805 = (f->closures); TrStr _apt_t5804 = _tr_str_retain(s->target); __auto_type _wr = (_rc_has(_ord_t5805, _apt_t5804)); _tr_str_release(_apt_t5804); _wr; }))) {
#line 1194 "src/racecheck.tr"
        ({ __auto_type _ord_t5806 = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-6] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5807 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5806); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->target)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is a closure value: it captures its surrounding locals by reference into this stack frame, so a spawned thread would race on them and outlive them.\n      FIX: spawn a named `def` and pass the data it needs as arguments (an owned value, a `Shared[T]`, or a `Mutex[T]`/`Atomic[T]` handle).", 289LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t5807); _tr_str_release(_ord_t5807); });
#line 1195 "src/racecheck.tr"
        return;
    }
#line 1196 "src/racecheck.tr"
    if ((!_tr_str_eqv((s->recv), (_tr_str_lit_len("", 0LL))))) {
#line 1197 "src/racecheck.tr"
        RcCk_analyze_method_site(self, f, s);
#line 1198 "src/racecheck.tr"
        return;
    }
#line 1199 "src/racecheck.tr"
    long long ti = ({ TrStr _apt_t5808 = _tr_str_retain(s->target); __auto_type _wr = (RcCk_find_fn(self, _apt_t5808)); _tr_str_release(_apt_t5808); _wr; });
#line 1200 "src/racecheck.tr"
    if ((ti < 0LL)) {
#line 1204 "src/racecheck.tr"
        if ((((!_tr_str_eqv((s->target), (_tr_str_lit_len("", 0LL)))) && (({ __auto_type _ord_t5810 = (f->locals); TrStr _apt_t5809 = _tr_str_retain(s->target); __auto_type _wr = (_rc_has(_ord_t5810, _apt_t5809)); _tr_str_release(_apt_t5809); _wr; }) || ({ __auto_type _ord_t5812 = (self->gnames); TrStr _apt_t5811 = _tr_str_retain(s->target); __auto_type _wr = (_rc_has(_ord_t5812, _apt_t5811)); _tr_str_release(_apt_t5811); _wr; }))) && ({ __auto_type _ord_t5814 = (f->params); TrStr _apt_t5813 = _tr_str_retain(s->target); __auto_type _wr = ((!_rc_has(_ord_t5814, _apt_t5813))); _tr_str_release(_apt_t5813); _wr; }))) {
#line 1205 "src/racecheck.tr"
            List_i64* vt = RcCk_value_taken(self);
#line 1206 "src/racecheck.tr"
            long long vi = 0LL;
#line 1207 "src/racecheck.tr"
            while ((vi < vt->len)) {
#line 1208 "src/racecheck.tr"
                List_i64* one = (void*)List_i64_new();
#line 1209 "src/racecheck.tr"
                List_i64_append(one, List_i64_get(vt, vi));
#line 1210 "src/racecheck.tr"
                ({ __auto_type _ord_t5816 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("the spawned function value '", 28LL)), (s->target))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' may be '", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5815 = (List_i64_get(vt, vi)); TrStr _at_t5817 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5816); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (((RcFn*)List_ptr_get(self->fns, _ord_t5815))->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5818 = (RcCk_reach_from(self, one, _at_t5817)); __auto_type _ord_t5819 = (s->target); RcCk_check_globals_reach(self, f, s, _ord_t5818, _ord_t5819); _tr_str_release(_at_t5817); });
#line 1211 "src/racecheck.tr"
                vi = (vi + 1LL);
            }
        }
#line 1212 "src/racecheck.tr"
        return;
    }
#line 1213 "src/racecheck.tr"
    ({ TrStr _apt_t5820 = _tr_str_retain(s->target); RcCk_check_globals(self, f, s, ti, _apt_t5820); _tr_str_release(_apt_t5820); });
#line 1215 "src/racecheck.tr"
    RcFn* tf = ((RcFn*)List_ptr_get(self->fns, ti));
#line 1216 "src/racecheck.tr"
    long long ai = 0LL;
#line 1217 "src/racecheck.tr"
    while (((ai < s->args->len) && (ai < tf->params->len))) {
#line 1218 "src/racecheck.tr"
        TrStr an = _tr_str_lit_len("", 0LL);
#line 1219 "src/racecheck.tr"
        __auto_type _t5821 = (*((Expr*)List_ptr_get(s->args, ai)));
        if (_t5821.tag == Expr_EIdent) {
            __auto_type nn = _t5821.data.EIdent.name;
            TrStr _strtmp_t5822 = _tr_str_retain(nn);
            _tr_str_release(an);
            an = _strtmp_t5822;
        } else if (1) {
            __auto_type _ = _t5821;
            /* pass */
        }
#line 1222 "src/racecheck.tr"
        TrStr ptn = List_TrStr_get(tf->ptypes, ai);
#line 1223 "src/racecheck.tr"
        if ((!_tr_str_eqv((an), (_tr_str_lit_len("", 0LL))))) {
#line 1224 "src/racecheck.tr"
            long long cnt = 0LL;
#line 1225 "src/racecheck.tr"
            long long si = 0LL;
#line 1226 "src/racecheck.tr"
            while ((si < f->sites->len)) {
#line 1227 "src/racecheck.tr"
                long long oa = 0LL;
#line 1228 "src/racecheck.tr"
                while ((oa < ((RcSite*)List_ptr_get(f->sites, si))->args->len)) {
#line 1229 "src/racecheck.tr"
                    __auto_type _t5823 = (*((Expr*)List_ptr_get(((RcSite*)List_ptr_get(f->sites, si))->args, oa)));
                    if (_t5823.tag == Expr_EIdent) {
                        __auto_type on = _t5823.data.EIdent.name;
#line 1231 "src/racecheck.tr"
                        if (_tr_str_eqv((on), (an))) {
#line 1231 "src/racecheck.tr"
                            cnt = (cnt + 1LL);
                        }
                    } else if (1) {
                        __auto_type _ = _t5823;
                        /* pass */
                    }
#line 1233 "src/racecheck.tr"
                    oa = (oa + 1LL);
                }
#line 1234 "src/racecheck.tr"
                si = (si + 1LL);
            }
#line 1235 "src/racecheck.tr"
            bool is_sh = (_rc_has(f->shvars, an) || ({ TrStr _cmpa_t5824 = (RcCk_ltype(self, f, an)); TrStr _cmpb_t5825 = (_tr_str_lit_len("Shared", 6LL)); _Bool _cmpr_t5826 = _tr_str_eqv(_cmpa_t5824, _cmpb_t5825); _tr_str_release(_cmpa_t5824); _cmpr_t5826; }));
#line 1236 "src/racecheck.tr"
            if (((is_sh && (!_tr_str_eqv((ptn), (_tr_str_lit_len("Shared", 6LL))))) && (!_tr_str_eqv((ptn), (_tr_str_lit_len("", 0LL)))))) {
#line 1237 "src/racecheck.tr"
                ({ __auto_type _ord_t5827 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-10] '", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (an)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is a `Shared` handle but '", 28LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5828 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5827); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->target)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' declares parameter '", 22LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5829 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5828); TrStr _tr_cr = (List_TrStr_get(tf->params, ai)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (ptn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("': the thread would be handed the shared control block where it expects the object itself (a type confusion).\n      FIX: declare the worker's parameter as `", 156LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5830 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5829); TrStr _tr_cr = (List_TrStr_get(tf->params, ai)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": Shared[", 9LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (ptn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("]`.", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t5830); _tr_str_release(_ord_t5830); });
#line 1238 "src/racecheck.tr"
                ai = (ai + 1LL);
#line 1239 "src/racecheck.tr"
                _tr_str_release(an);
                _tr_str_release(ptn);
                continue;
            }
#line 1240 "src/racecheck.tr"
            long long dd = RcCk_ldepth_of(self, f, an);
#line 1241 "src/racecheck.tr"
            bool multi = ((((cnt >= 2LL) || is_sh) || _tr_str_eqv((ptn), (_tr_str_lit_len("Shared", 6LL)))) || ((dd >= 0LL) && (s->depth > dd)));
#line 1242 "src/racecheck.tr"
            if (multi) {
#line 1243 "src/racecheck.tr"
                RcCk_check_shared_writes(self, f, s, tf, ai, an);
#line 1244 "src/racecheck.tr"
                if ((is_sh || _tr_str_eqv((ptn), (_tr_str_lit_len("Shared", 6LL))))) {
#line 1244 "src/racecheck.tr"
                    RcCk_check_parent_writes(self, f, s, an);
                }
            }
        } else if (_tr_str_eqv((ptn), (_tr_str_lit_len("Shared", 6LL)))) {
#line 1247 "src/racecheck.tr"
            RcCk_check_shared_writes(self, f, s, tf, ai, _tr_str_lit_len("a shared handle", 15LL));
        }
#line 1248 "src/racecheck.tr"
        ai = (ai + 1LL);
        _tr_str_release(an);
        _tr_str_release(ptn);
    }
}

__attribute__((hot)) void RcCk_analyze_method_site(RcCk* self, RcFn* f, RcSite* s) {
#line 1252 "src/racecheck.tr"
    TrStr cn = ({ TrStr _apt_t5831 = _tr_str_retain(s->recv); __auto_type _wr = (RcCk_lclass(self, f, _apt_t5831)); _tr_str_release(_apt_t5831); _wr; });
#line 1253 "src/racecheck.tr"
    if (_tr_str_eqv((cn), (_tr_str_lit_len("", 0LL)))) {
#line 1253 "src/racecheck.tr"
        _tr_str_release(cn);
        return;
    }
#line 1254 "src/racecheck.tr"
    long long mi = ({ TrStr _at_t5832 = (({ TrStr _tr_cl = (_tr_strx_concatv((cn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->meth)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (RcCk_find_fn(self, _at_t5832)); _tr_str_release(_at_t5832); _wr; });
#line 1255 "src/racecheck.tr"
    if ((mi < 0LL)) {
#line 1255 "src/racecheck.tr"
        _tr_str_release(cn);
        return;
    }
#line 1256 "src/racecheck.tr"
    ({ TrStr _at_t5833 = (({ TrStr _tr_cl = (_tr_strx_concatv((cn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->meth)); _tr_str_release(_tr_cl); _tr_cres; })); RcCk_check_globals(self, f, s, mi, _at_t5833); _tr_str_release(_at_t5833); });
#line 1257 "src/racecheck.tr"
    long long cnt = 0LL;
#line 1258 "src/racecheck.tr"
    long long si = 0LL;
#line 1259 "src/racecheck.tr"
    while ((si < f->sites->len)) {
#line 1260 "src/racecheck.tr"
        if (({ __auto_type _ord_t5834 = (((RcSite*)List_ptr_get(f->sites, si))->recv); __auto_type _wr = (_tr_str_eqv((_ord_t5834), (s->recv))); _wr; })) {
#line 1260 "src/racecheck.tr"
            cnt = (cnt + 1LL);
        }
#line 1261 "src/racecheck.tr"
        si = (si + 1LL);
    }
#line 1262 "src/racecheck.tr"
    bool is_sh = (({ __auto_type _ord_t5836 = (f->shvars); TrStr _apt_t5835 = _tr_str_retain(s->recv); __auto_type _wr = (_rc_has(_ord_t5836, _apt_t5835)); _tr_str_release(_apt_t5835); _wr; }) || ({ TrStr _apt_t5837 = _tr_str_retain(s->recv); __auto_type _wr = (({ TrStr _cmpa_t5838 = (RcCk_ltype(self, f, _apt_t5837)); TrStr _cmpb_t5839 = (_tr_str_lit_len("Shared", 6LL)); _Bool _cmpr_t5840 = _tr_str_eqv(_cmpa_t5838, _cmpb_t5839); _tr_str_release(_cmpa_t5838); _cmpr_t5840; })); _tr_str_release(_apt_t5837); _wr; }));
#line 1263 "src/racecheck.tr"
    long long dd = ({ TrStr _apt_t5841 = _tr_str_retain(s->recv); __auto_type _wr = (RcCk_ldepth_of(self, f, _apt_t5841)); _tr_str_release(_apt_t5841); _wr; });
#line 1264 "src/racecheck.tr"
    if ((!(((cnt >= 2LL) || is_sh) || ((dd >= 0LL) && (s->depth > dd))))) {
#line 1264 "src/racecheck.tr"
        _tr_str_release(cn);
        return;
    }
#line 1265 "src/racecheck.tr"
    RcFn* mf = ((RcFn*)List_ptr_get(self->fns, mi));
#line 1266 "src/racecheck.tr"
    long long k = 0LL;
#line 1267 "src/racecheck.tr"
    while ((k < mf->wroot->len)) {
#line 1268 "src/racecheck.tr"
        if (((({ TrStr _cmpa_t5842 = (List_TrStr_get(mf->wroot, k)); TrStr _cmpb_t5843 = (_tr_str_lit_len("self", 4LL)); _Bool _cmpr_t5844 = _tr_str_eqv(_cmpa_t5842, _cmpb_t5843); _tr_str_release(_cmpa_t5842); _cmpr_t5844; }) && ({ TrStr _cmpa_t5845 = (List_TrStr_get(mf->wprop, k)); TrStr _cmpb_t5846 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t5847 = !_tr_str_eqv(_cmpa_t5845, _cmpb_t5846); _tr_str_release(_cmpa_t5845); _cmpr_t5847; })) && ({ TrStr _at_t5848 = (List_TrStr_get(mf->wprop, k)); __auto_type _wr = (RcCk_field_plain(self, cn, _at_t5848)); _tr_str_release(_at_t5848); _wr; }))) {
#line 1269 "src/racecheck.tr"
            ({ TrStr _ord_t5849 = (List_TrStr_get(mf->wprop, k)); __auto_type _ord_t5850 = (s->recv); RcCk_shared_msg(self, f, s, mf, cn, _ord_t5849, _ord_t5850); _tr_str_release(_ord_t5849); });
#line 1270 "src/racecheck.tr"
            _tr_str_release(cn);
            return;
        }
#line 1271 "src/racecheck.tr"
        k = (k + 1LL);
    }
#line 1272 "src/racecheck.tr"
    if (is_sh) {
#line 1272 "src/racecheck.tr"
        ({ TrStr _apt_t5851 = _tr_str_retain(s->recv); RcCk_check_parent_writes(self, f, s, _apt_t5851); _tr_str_release(_apt_t5851); });
    }
    _tr_str_release(cn);
}

__attribute__((hot)) void RcCk_check_parent_writes(RcCk* self, RcFn* f, RcSite* s, TrStr an) {
#line 1276 "src/racecheck.tr"
    TrStr cn = RcCk_lclass(self, f, an);
#line 1277 "src/racecheck.tr"
    if (_tr_str_eqv((cn), (_tr_str_lit_len("", 0LL)))) {
#line 1277 "src/racecheck.tr"
        _tr_str_release(cn);
        return;
    }
#line 1278 "src/racecheck.tr"
    long long k = 0LL;
#line 1279 "src/racecheck.tr"
    while ((k < f->wroot->len)) {
#line 1280 "src/racecheck.tr"
        if ((((({ TrStr _cmpa_t5852 = (List_TrStr_get(f->wroot, k)); TrStr _cmpb_t5853 = (an); _Bool _cmpr_t5854 = _tr_str_eqv(_cmpa_t5852, _cmpb_t5853); _tr_str_release(_cmpa_t5852); _cmpr_t5854; }) && List_bool_get(f->wafter, k)) && ({ TrStr _cmpa_t5855 = (List_TrStr_get(f->wprop, k)); TrStr _cmpb_t5856 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t5857 = !_tr_str_eqv(_cmpa_t5855, _cmpb_t5856); _tr_str_release(_cmpa_t5855); _cmpr_t5857; })) && ({ TrStr _at_t5858 = (List_TrStr_get(f->wprop, k)); __auto_type _wr = (RcCk_field_plain(self, cn, _at_t5858)); _tr_str_release(_at_t5858); _wr; }))) {
#line 1281 "src/racecheck.tr"
            ({ __auto_type _ord_t5859 = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-8] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5860 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5859); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (f->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' writes the plain field '", 26LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5861 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5860); TrStr _tr_cr = (List_TrStr_get(f->wprop, k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' of '", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (an)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' while a spawned thread holds the same shared object: the two threads race on that field.\n      FIX: make '", 108LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5862 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5861); TrStr _tr_cr = (List_TrStr_get(f->wprop, k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' an `Atomic[T]` or guard the object with a `Mutex[T]`, or finish the writes before spawning / after the threads are joined.", 124LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t5862); _tr_str_release(_ord_t5862); });
#line 1282 "src/racecheck.tr"
            _tr_str_release(cn);
            return;
        }
#line 1283 "src/racecheck.tr"
        k = (k + 1LL);
    }
    _tr_str_release(cn);
}

__attribute__((hot)) void RcCk_check_globals(RcCk* self, RcFn* f, RcSite* s, long long ti, TrStr label) {
#line 1286 "src/racecheck.tr"
    RcCk_check_globals_reach(self, f, s, RcCk_reach(self, ti), label);
}

__attribute__((hot)) void RcCk_check_globals_reach(RcCk* self, RcFn* f, RcSite* s, List_i64* reach, TrStr label) {
#line 1290 "src/racecheck.tr"
    long long gi = 0LL;
#line 1291 "src/racecheck.tr"
    while ((gi < self->gnames->len)) {
#line 1292 "src/racecheck.tr"
        if ((!List_bool_get(self->gsync, gi))) {
#line 1293 "src/racecheck.tr"
            TrStr g = List_TrStr_get(self->gnames, gi);
#line 1294 "src/racecheck.tr"
            bool wr = false;
#line 1295 "src/racecheck.tr"
            bool rd = false;
#line 1296 "src/racecheck.tr"
            bool called = false;
#line 1297 "src/racecheck.tr"
            bool mwrites = false;
#line 1298 "src/racecheck.tr"
            bool wdirect = false;
#line 1299 "src/racecheck.tr"
            TrStr wnote = _tr_str_lit_len("", 0LL);
#line 1300 "src/racecheck.tr"
            TrStr wfn = _tr_str_lit_len("", 0LL);
#line 1301 "src/racecheck.tr"
            long long ri = 0LL;
#line 1302 "src/racecheck.tr"
            while ((ri < reach->len)) {
#line 1303 "src/racecheck.tr"
                RcFn* rf = ({ __auto_type _ord_t5863 = (List_i64_get(reach, ri)); __auto_type _wr = (((RcFn*)List_ptr_get(self->fns, _ord_t5863))); _wr; });
#line 1304 "src/racecheck.tr"
                long long ti2 = 0LL;
#line 1305 "src/racecheck.tr"
                while ((ti2 < rf->touched->len)) {
#line 1306 "src/racecheck.tr"
                    if (({ TrStr _cmpa_t5864 = (List_TrStr_get(rf->touched, ti2)); TrStr _cmpb_t5865 = (g); _Bool _cmpr_t5866 = _tr_str_eqv(_cmpa_t5864, _cmpb_t5865); _tr_str_release(_cmpa_t5864); _cmpr_t5866; })) {
#line 1307 "src/racecheck.tr"
                        if (List_bool_get(rf->touched_w, ti2)) {
#line 1308 "src/racecheck.tr"
                            wr = true;
#line 1309 "src/racecheck.tr"
                            if (((ri < self->rnote->len) && ({ TrStr _cmpa_t5867 = (List_TrStr_get(self->rnote, ri)); TrStr _cmpb_t5868 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t5869 = !_tr_str_eqv(_cmpa_t5867, _cmpb_t5868); _tr_str_release(_cmpa_t5867); _cmpr_t5869; }))) {
#line 1310 "src/racecheck.tr"
                                if (_tr_str_eqv((wnote), (_tr_str_lit_len("", 0LL)))) {
#line 1311 "src/racecheck.tr"
                                    TrStr _strtmp_t5870 = List_TrStr_get(self->rnote, ri);
                                    _tr_str_release(wnote);
                                    wnote = _strtmp_t5870;
#line 1312 "src/racecheck.tr"
                                    TrStr _strtmp_t5871 = _tr_str_retain(rf->name);
                                    _tr_str_release(wfn);
                                    wfn = _strtmp_t5871;
                                }
                            } else {
#line 1313 "src/racecheck.tr"
                                wdirect = true;
                            }
                        } else {
#line 1314 "src/racecheck.tr"
                            rd = true;
                        }
                    }
#line 1315 "src/racecheck.tr"
                    ti2 = (ti2 + 1LL);
                }
#line 1316 "src/racecheck.tr"
                if (({ TrStr _at_t5872 = (List_TrStr_get(self->gtn, gi)); __auto_type _wr = ((RcCk_find_class(self, _at_t5872) >= 0LL)); _tr_str_release(_at_t5872); _wr; })) {
#line 1318 "src/racecheck.tr"
                    long long mq = 0LL;
#line 1319 "src/racecheck.tr"
                    while ((mq < rf->mcrecv->len)) {
#line 1320 "src/racecheck.tr"
                        if (((({ TrStr _cmpa_t5873 = (List_TrStr_get(rf->mcrecv, mq)); TrStr _cmpb_t5874 = (g); _Bool _cmpr_t5875 = _tr_str_eqv(_cmpa_t5873, _cmpb_t5874); _tr_str_release(_cmpa_t5873); _cmpr_t5875; }) && (!_rc_has(rf->locals, g))) && (!_rc_has(rf->params, g)))) {
#line 1320 "src/racecheck.tr"
                            called = true;
                        }
#line 1321 "src/racecheck.tr"
                        mq = (mq + 1LL);
                    }
#line 1322 "src/racecheck.tr"
                    TrStr pre = ({ TrStr _tr_cl = (List_TrStr_get(self->gtn, gi)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 1323 "src/racecheck.tr"
                    if ((({ __auto_type _ord_t5876 = (_tr_str_lenv((rf->name))); __auto_type _wr = ((_ord_t5876 > _tr_str_lenv((pre)))); _wr; }) && ({ __auto_type _ord_t5877 = (_tr_str_lenv((pre))); __auto_type _wr = (({ TrStr _cmpa_t5878 = (_tr_str_slicev((rf->name), 0LL, _ord_t5877)); TrStr _cmpb_t5879 = (pre); _Bool _cmpr_t5880 = _tr_str_eqv(_cmpa_t5878, _cmpb_t5879); _tr_str_release(_cmpa_t5878); _cmpr_t5880; })); _wr; }))) {
#line 1324 "src/racecheck.tr"
                        long long mk = 0LL;
#line 1325 "src/racecheck.tr"
                        while ((mk < rf->wroot->len)) {
#line 1326 "src/racecheck.tr"
                            if (((({ TrStr _cmpa_t5881 = (List_TrStr_get(rf->wroot, mk)); TrStr _cmpb_t5882 = (_tr_str_lit_len("self", 4LL)); _Bool _cmpr_t5883 = _tr_str_eqv(_cmpa_t5881, _cmpb_t5882); _tr_str_release(_cmpa_t5881); _cmpr_t5883; }) && ({ TrStr _cmpa_t5884 = (List_TrStr_get(rf->wprop, mk)); TrStr _cmpb_t5885 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t5886 = !_tr_str_eqv(_cmpa_t5884, _cmpb_t5885); _tr_str_release(_cmpa_t5884); _cmpr_t5886; })) && ({ TrStr _ord_t5887 = (List_TrStr_get(self->gtn, gi)); TrStr _ord_t5888 = (List_TrStr_get(rf->wprop, mk)); __auto_type _wr = (RcCk_field_plain(self, _ord_t5887, _ord_t5888)); _tr_str_release(_ord_t5887); _tr_str_release(_ord_t5888); _wr; }))) {
#line 1326 "src/racecheck.tr"
                                mwrites = true;
                            }
#line 1327 "src/racecheck.tr"
                            mk = (mk + 1LL);
                        }
                    }
                }
#line 1328 "src/racecheck.tr"
                ri = (ri + 1LL);
            }
#line 1329 "src/racecheck.tr"
            if ((called && mwrites)) {
#line 1329 "src/racecheck.tr"
                wr = true;
            }
#line 1330 "src/racecheck.tr"
            if ((rd && (!wr))) {
#line 1331 "src/racecheck.tr"
                long long fi = 0LL;
#line 1332 "src/racecheck.tr"
                while ((fi < self->fns->len)) {
#line 1333 "src/racecheck.tr"
                    RcFn* of = ((RcFn*)List_ptr_get(self->fns, fi));
#line 1334 "src/racecheck.tr"
                    if ((!of->is_lib)) {
#line 1335 "src/racecheck.tr"
                        long long oi = 0LL;
#line 1336 "src/racecheck.tr"
                        while ((oi < of->touched->len)) {
#line 1337 "src/racecheck.tr"
                            if (((({ TrStr _cmpa_t5889 = (List_TrStr_get(of->touched, oi)); TrStr _cmpb_t5890 = (g); _Bool _cmpr_t5891 = _tr_str_eqv(_cmpa_t5889, _cmpb_t5890); _tr_str_release(_cmpa_t5889); _cmpr_t5891; }) && List_bool_get(of->touched_w, oi)) && List_bool_get(of->touched_after, oi))) {
#line 1337 "src/racecheck.tr"
                                wr = true;
                            }
#line 1338 "src/racecheck.tr"
                            oi = (oi + 1LL);
                        }
                    }
#line 1339 "src/racecheck.tr"
                    fi = (fi + 1LL);
                }
            }
#line 1340 "src/racecheck.tr"
            if (((wr && (!wdirect)) && (!_tr_str_eqv((wnote), (_tr_str_lit_len("", 0LL)))))) {
#line 1341 "src/racecheck.tr"
                ({ TrStr _ord_t5892 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-8] the spawned function '", 28LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (label)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' may write the module-level mutable '", 38LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (g)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' through a function value: ", 28LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wnote)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(", and '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wfn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' writes '", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (g)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which is plain data shared by every thread (a data race).\n      FIX: make '", 78LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (g)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' an `Atomic[T]` or a `Mutex[T]`/`RwLock[T]`, or call '", 55LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wfn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' directly instead of through a function value so the race checker can follow it.", 81LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t5892); _tr_str_release(_ord_t5892); });
            } else if (wr) {
#line 1343 "src/racecheck.tr"
                ({ TrStr _ord_t5893 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-8] the spawned function '", 28LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (label)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' uses the module-level mutable '", 33LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (g)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which is plain data shared by every thread: concurrent access is a data race.\n      FIX: make '", 98LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (g)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' an `Atomic[T]` (counters/flags), a `Mutex[T]`/`RwLock[T]` (compound state), or pass the state to the thread explicitly.", 121LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t5893); _tr_str_release(_ord_t5893); });
            } else if (rd) {
#line 1345 "src/racecheck.tr"
                /* pass */
            }
        }
#line 1346 "src/racecheck.tr"
        gi = (gi + 1LL);
    }
}

__attribute__((hot)) TrStr RcCk_param_write_prop(RcCk* self, long long fi, TrStr pname, TrStr cn, long long depth) {
#line 1351 "src/racecheck.tr"
    RcFn* tf = ((RcFn*)List_ptr_get(self->fns, fi));
#line 1352 "src/racecheck.tr"
    long long wi = 0LL;
#line 1353 "src/racecheck.tr"
    while ((wi < tf->wroot->len)) {
#line 1354 "src/racecheck.tr"
        if (((({ TrStr _cmpa_t5894 = (List_TrStr_get(tf->wroot, wi)); TrStr _cmpb_t5895 = (pname); _Bool _cmpr_t5896 = _tr_str_eqv(_cmpa_t5894, _cmpb_t5895); _tr_str_release(_cmpa_t5894); _cmpr_t5896; }) && ({ TrStr _cmpa_t5897 = (List_TrStr_get(tf->wprop, wi)); TrStr _cmpb_t5898 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t5899 = !_tr_str_eqv(_cmpa_t5897, _cmpb_t5898); _tr_str_release(_cmpa_t5897); _cmpr_t5899; })) && ({ TrStr _at_t5900 = (List_TrStr_get(tf->wprop, wi)); __auto_type _wr = (RcCk_field_plain(self, cn, _at_t5900)); _tr_str_release(_at_t5900); _wr; }))) {
#line 1354 "src/racecheck.tr"
            TrStr _trret792 = List_TrStr_get(tf->wprop, wi);
            return _trret792;
        }
#line 1355 "src/racecheck.tr"
        wi = (wi + 1LL);
    }
#line 1356 "src/racecheck.tr"
    long long mi = 0LL;
#line 1357 "src/racecheck.tr"
    while ((mi < tf->mcrecv->len)) {
#line 1358 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5901 = (List_TrStr_get(tf->mcrecv, mi)); TrStr _cmpb_t5902 = (pname); _Bool _cmpr_t5903 = _tr_str_eqv(_cmpa_t5901, _cmpb_t5902); _tr_str_release(_cmpa_t5901); _cmpr_t5903; })) {
#line 1359 "src/racecheck.tr"
            long long mf = ({ TrStr _at_t5904 = (({ TrStr _tr_cl = (_tr_strx_concatv((cn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cr = (List_TrStr_get(tf->mcname, mi)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = (RcCk_find_fn(self, _at_t5904)); _tr_str_release(_at_t5904); _wr; });
#line 1360 "src/racecheck.tr"
            if ((mf >= 0LL)) {
#line 1361 "src/racecheck.tr"
                RcFn* mfn = ((RcFn*)List_ptr_get(self->fns, mf));
#line 1362 "src/racecheck.tr"
                long long k = 0LL;
#line 1363 "src/racecheck.tr"
                while ((k < mfn->wroot->len)) {
#line 1364 "src/racecheck.tr"
                    if (((({ TrStr _cmpa_t5905 = (List_TrStr_get(mfn->wroot, k)); TrStr _cmpb_t5906 = (_tr_str_lit_len("self", 4LL)); _Bool _cmpr_t5907 = _tr_str_eqv(_cmpa_t5905, _cmpb_t5906); _tr_str_release(_cmpa_t5905); _cmpr_t5907; }) && ({ TrStr _cmpa_t5908 = (List_TrStr_get(mfn->wprop, k)); TrStr _cmpb_t5909 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t5910 = !_tr_str_eqv(_cmpa_t5908, _cmpb_t5909); _tr_str_release(_cmpa_t5908); _cmpr_t5910; })) && ({ TrStr _at_t5911 = (List_TrStr_get(mfn->wprop, k)); __auto_type _wr = (RcCk_field_plain(self, cn, _at_t5911)); _tr_str_release(_at_t5911); _wr; }))) {
#line 1364 "src/racecheck.tr"
                        TrStr _trret793 = List_TrStr_get(mfn->wprop, k);
                        return _trret793;
                    }
#line 1365 "src/racecheck.tr"
                    k = (k + 1LL);
                }
            }
        }
#line 1366 "src/racecheck.tr"
        mi = (mi + 1LL);
    }
#line 1367 "src/racecheck.tr"
    if ((depth < 4LL)) {
#line 1368 "src/racecheck.tr"
        long long ci = 0LL;
#line 1369 "src/racecheck.tr"
        while ((ci < tf->ca_fn->len)) {
#line 1370 "src/racecheck.tr"
            if (({ TrStr _cmpa_t5912 = (List_TrStr_get(tf->ca_name, ci)); TrStr _cmpb_t5913 = (pname); _Bool _cmpr_t5914 = _tr_str_eqv(_cmpa_t5912, _cmpb_t5913); _tr_str_release(_cmpa_t5912); _cmpr_t5914; })) {
#line 1371 "src/racecheck.tr"
                long long ni = ({ TrStr _at_t5915 = (List_TrStr_get(tf->ca_fn, ci)); __auto_type _wr = (RcCk_find_fn(self, _at_t5915)); _tr_str_release(_at_t5915); _wr; });
#line 1372 "src/racecheck.tr"
                if (((ni >= 0LL) && ({ __auto_type _ord_t5916 = (List_i64_get(tf->ca_idx, ci)); __auto_type _wr = ((_ord_t5916 < ((RcFn*)List_ptr_get(self->fns, ni))->params->len)); _wr; }))) {
#line 1373 "src/racecheck.tr"
                    TrStr r = ({ __auto_type _ord_t5917 = (List_i64_get(tf->ca_idx, ci)); TrStr _at_t5918 = (List_TrStr_get(((RcFn*)List_ptr_get(self->fns, ni))->params, _ord_t5917)); __auto_type _wr = (RcCk_param_write_prop(self, ni, _at_t5918, cn, (depth + 1LL))); _tr_str_release(_at_t5918); _wr; });
#line 1374 "src/racecheck.tr"
                    if ((!_tr_str_eqv((r), (_tr_str_lit_len("", 0LL))))) {
#line 1374 "src/racecheck.tr"
                        TrStr _trret794 = _tr_str_retain(r);
                        _tr_str_release(r);
                        return _trret794;
                    }
                }
            }
#line 1375 "src/racecheck.tr"
            ci = (ci + 1LL);
        }
    }
#line 1376 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) void RcCk_check_shared_writes(RcCk* self, RcFn* f, RcSite* s, RcFn* tf, long long ai, TrStr an) {
#line 1379 "src/racecheck.tr"
    TrStr pn = List_TrStr_get(tf->params, ai);
#line 1380 "src/racecheck.tr"
    TrStr cn = List_TrStr_get(tf->ptypes, ai);
#line 1381 "src/racecheck.tr"
    if (_tr_str_eqv((cn), (_tr_str_lit_len("Shared", 6LL)))) {
#line 1381 "src/racecheck.tr"
        TrStr _strtmp_t5919 = List_TrStr_get(tf->pinner, ai);
        _tr_str_release(cn);
        cn = _strtmp_t5919;
    }
#line 1382 "src/racecheck.tr"
    if (_tr_str_eqv((cn), (_tr_str_lit_len("", 0LL)))) {
#line 1383 "src/racecheck.tr"
        _tr_str_release(pn);
        _tr_str_release(cn);
        return;
    }
#line 1384 "src/racecheck.tr"
    long long ti = ({ TrStr _apt_t5920 = _tr_str_retain(s->target); __auto_type _wr = (RcCk_find_fn(self, _apt_t5920)); _tr_str_release(_apt_t5920); _wr; });
#line 1385 "src/racecheck.tr"
    if ((ti < 0LL)) {
#line 1385 "src/racecheck.tr"
        _tr_str_release(pn);
        _tr_str_release(cn);
        return;
    }
#line 1386 "src/racecheck.tr"
    TrStr pr = RcCk_param_write_prop(self, ti, pn, cn, 0LL);
#line 1387 "src/racecheck.tr"
    if ((!_tr_str_eqv((pr), (_tr_str_lit_len("", 0LL))))) {
#line 1387 "src/racecheck.tr"
        RcCk_shared_msg(self, f, s, tf, cn, pr, an);
    }
    _tr_str_release(pn);
    _tr_str_release(cn);
    _tr_str_release(pr);
}

__attribute__((hot)) void RcCk_shared_msg(RcCk* self, RcFn* f, RcSite* s, RcFn* tf, TrStr cn, TrStr prop, TrStr an) {
#line 1390 "src/racecheck.tr"
    ({ __auto_type _ord_t5921 = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-8] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5922 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5921); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->target)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' mutates the plain field '", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (prop)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' of '", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (an)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which is shared by several threads: `Shared[T]` only makes the reference COUNT atomic, not the fields, so the concurrent writes race.\n      FIX: make '", 154LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (prop)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' an `Atomic[T]` (or guard the whole object with `Mutex[", 56LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("]`), or give each thread its own value.", 39LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t5922); _tr_str_release(_ord_t5922); });
}

__attribute__((hot)) TrStr RcCk_tp_key(RcCk* self, long long fi, long long idx) {
#line 1400 "src/racecheck.tr"
    return ({ __auto_type _ord_t5923 = (({ TrStr _tr_cl = (_tr_str_wrap(_tr_int_to_str((long long)(fi)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("#", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t5923); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(idx)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
}

__attribute__((hot)) bool RcCk_tp_mark(RcCk* self, long long fi, TrStr pname) {
#line 1403 "src/racecheck.tr"
    RcFn* f = ((RcFn*)List_ptr_get(self->fns, fi));
#line 1404 "src/racecheck.tr"
    long long pi = 0LL;
#line 1405 "src/racecheck.tr"
    while ((pi < f->params->len)) {
#line 1406 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5924 = (List_TrStr_get(f->params, pi)); TrStr _cmpb_t5925 = (pname); _Bool _cmpr_t5926 = _tr_str_eqv(_cmpa_t5924, _cmpb_t5925); _tr_str_release(_cmpa_t5924); _cmpr_t5926; })) {
#line 1407 "src/racecheck.tr"
            TrStr k = RcCk_tp_key(self, fi, pi);
#line 1408 "src/racecheck.tr"
            if (_tr_dict_contains(self->tparam, _tr_strz(k))) {
#line 1408 "src/racecheck.tr"
                _tr_str_release(k);
                return false;
            }
#line 1409 "src/racecheck.tr"
            _tr_dict_set(self->tparam, _tr_strz(k), true);
#line 1410 "src/racecheck.tr"
            _tr_str_release(k);
            return true;
        }
#line 1411 "src/racecheck.tr"
        pi = (pi + 1LL);
    }
#line 1412 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) void RcCk_thread_params(RcCk* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1415 "src/racecheck.tr"
    { void* _cfn_t5928 = (void*)(_tr_dict_new(8LL)); void* _cfo_t5928 = (void*)(self->tparam); self->tparam = (TrMap*)_cfn_t5928; _tr_ar_coll(_cfo_t5928, ({ static const _TrDropDesc _tdd_t5927 = {_TR_DK_DICT, 0, 0}; &_tdd_t5927; })); }
#line 1417 "src/racecheck.tr"
    List_i64* thr = (void*)List_i64_new();
#line 1418 "src/racecheck.tr"
    long long i = 0LL;
#line 1419 "src/racecheck.tr"
    while ((i < self->fns->len)) {
#line 1420 "src/racecheck.tr"
        RcFn* f = ((RcFn*)List_ptr_get(self->fns, i));
#line 1421 "src/racecheck.tr"
        if ((!f->is_lib)) {
#line 1422 "src/racecheck.tr"
            long long sj = 0LL;
#line 1423 "src/racecheck.tr"
            while ((sj < f->sites->len)) {
#line 1424 "src/racecheck.tr"
                RcSite* s = ((RcSite*)List_ptr_get(f->sites, sj));
#line 1425 "src/racecheck.tr"
                long long ti = (0LL - 1LL);
#line 1426 "src/racecheck.tr"
                if (_tr_str_eqv((s->recv), (_tr_str_lit_len("", 0LL)))) {
#line 1426 "src/racecheck.tr"
                    ti = ({ TrStr _apt_t5929 = _tr_str_retain(s->target); __auto_type _wr = (RcCk_find_fn(self, _apt_t5929)); _tr_str_release(_apt_t5929); _wr; });
                } else {
#line 1428 "src/racecheck.tr"
                    TrStr cn = ({ TrStr _apt_t5930 = _tr_str_retain(s->recv); __auto_type _wr = (RcCk_lclass(self, f, _apt_t5930)); _tr_str_release(_apt_t5930); _wr; });
#line 1429 "src/racecheck.tr"
                    if ((!_tr_str_eqv((cn), (_tr_str_lit_len("", 0LL))))) {
#line 1429 "src/racecheck.tr"
                        ti = ({ TrStr _at_t5931 = (({ TrStr _tr_cl = (_tr_strx_concatv((cn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->meth)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (RcCk_find_fn(self, _at_t5931)); _tr_str_release(_at_t5931); _wr; });
                    }
                }
#line 1430 "src/racecheck.tr"
                if ((ti >= 0LL)) {
#line 1431 "src/racecheck.tr"
                    List_i64* rs = RcCk_reach(self, ti);
#line 1432 "src/racecheck.tr"
                    long long ri = 0LL;
#line 1433 "src/racecheck.tr"
                    while ((ri < rs->len)) {
#line 1434 "src/racecheck.tr"
                        if ((!_rc_idx_has(thr, List_i64_get(rs, ri)))) {
#line 1434 "src/racecheck.tr"
                            List_i64_append(thr, List_i64_get(rs, ri));
                        }
#line 1435 "src/racecheck.tr"
                        ri = (ri + 1LL);
                    }
                } else if ((_tr_str_eqv((s->recv), (_tr_str_lit_len("", 0LL))) && ({ __auto_type _ord_t5933 = (f->params); TrStr _apt_t5932 = _tr_str_retain(s->target); __auto_type _wr = (_rc_has(_ord_t5933, _apt_t5932)); _tr_str_release(_apt_t5932); _wr; }))) {
#line 1436 "src/racecheck.tr"
                    ({ TrStr _apt_t5934 = _tr_str_retain(s->target); RcCk_tp_mark(self, i, _apt_t5934); _tr_str_release(_apt_t5934); });
                }
#line 1437 "src/racecheck.tr"
                sj = (sj + 1LL);
            }
        }
#line 1438 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1439 "src/racecheck.tr"
    long long ti2 = 0LL;
#line 1440 "src/racecheck.tr"
    while ((ti2 < thr->len)) {
#line 1441 "src/racecheck.tr"
        RcFn* tf = ({ __auto_type _ord_t5935 = (List_i64_get(thr, ti2)); __auto_type _wr = (((RcFn*)List_ptr_get(self->fns, _ord_t5935))); _wr; });
#line 1442 "src/racecheck.tr"
        long long vi = 0LL;
#line 1443 "src/racecheck.tr"
        while ((vi < tf->vcalls->len)) {
#line 1444 "src/racecheck.tr"
            if (({ __auto_type _ord_t5937 = (tf->params); TrStr _at_t5936 = (List_TrStr_get(tf->vcalls, vi)); __auto_type _wr = (_rc_has(_ord_t5937, _at_t5936)); _tr_str_release(_at_t5936); _wr; })) {
#line 1444 "src/racecheck.tr"
                ({ __auto_type _ord_t5938 = (List_i64_get(thr, ti2)); TrStr _ord_t5939 = (List_TrStr_get(tf->vcalls, vi)); RcCk_tp_mark(self, _ord_t5938, _ord_t5939); _tr_str_release(_ord_t5939); });
            }
#line 1445 "src/racecheck.tr"
            vi = (vi + 1LL);
        }
#line 1446 "src/racecheck.tr"
        ti2 = (ti2 + 1LL);
    }
#line 1448 "src/racecheck.tr"
    bool changed = true;
#line 1449 "src/racecheck.tr"
    long long rounds = 0LL;
#line 1450 "src/racecheck.tr"
    while ((changed && (rounds < 32LL))) {
#line 1451 "src/racecheck.tr"
        changed = false;
#line 1452 "src/racecheck.tr"
        rounds = (rounds + 1LL);
#line 1453 "src/racecheck.tr"
        long long fi = 0LL;
#line 1454 "src/racecheck.tr"
        while ((fi < self->fns->len)) {
#line 1455 "src/racecheck.tr"
            RcFn* f2 = ((RcFn*)List_ptr_get(self->fns, fi));
#line 1456 "src/racecheck.tr"
            if ((!f2->is_lib)) {
#line 1457 "src/racecheck.tr"
                long long ci = 0LL;
#line 1458 "src/racecheck.tr"
                while ((ci < f2->ca_fn->len)) {
#line 1459 "src/racecheck.tr"
                    TrStr cn2 = List_TrStr_get(f2->ca_name, ci);
#line 1460 "src/racecheck.tr"
                    if (_rc_has(f2->params, cn2)) {
#line 1461 "src/racecheck.tr"
                        long long gi = ({ TrStr _at_t5940 = (List_TrStr_get(f2->ca_fn, ci)); __auto_type _wr = (RcCk_find_fn(self, _at_t5940)); _tr_str_release(_at_t5940); _wr; });
#line 1462 "src/racecheck.tr"
                        if (((gi >= 0LL) && ({ TrStr _ord_t5941 = (RcCk_tp_key(self, gi, List_i64_get(f2->ca_idx, ci))); __auto_type _wr = (_tr_dict_contains(self->tparam, _tr_strz(_ord_t5941))); _tr_str_release(_ord_t5941); _wr; }))) {
#line 1463 "src/racecheck.tr"
                            if (RcCk_tp_mark(self, fi, cn2)) {
#line 1463 "src/racecheck.tr"
                                changed = true;
                            }
                        }
                    }
#line 1464 "src/racecheck.tr"
                    ci = (ci + 1LL);
                    _tr_str_release(cn2);
                }
#line 1465 "src/racecheck.tr"
                long long sk = 0LL;
#line 1466 "src/racecheck.tr"
                while ((sk < f2->sites->len)) {
#line 1467 "src/racecheck.tr"
                    RcSite* st = ((RcSite*)List_ptr_get(f2->sites, sk));
#line 1468 "src/racecheck.tr"
                    long long sgi = (0LL - 1LL);
#line 1469 "src/racecheck.tr"
                    if (_tr_str_eqv((st->recv), (_tr_str_lit_len("", 0LL)))) {
#line 1469 "src/racecheck.tr"
                        sgi = ({ TrStr _apt_t5942 = _tr_str_retain(st->target); __auto_type _wr = (RcCk_find_fn(self, _apt_t5942)); _tr_str_release(_apt_t5942); _wr; });
                    }
#line 1470 "src/racecheck.tr"
                    if ((sgi >= 0LL)) {
#line 1471 "src/racecheck.tr"
                        long long ak = 0LL;
#line 1472 "src/racecheck.tr"
                        while ((ak < st->args->len)) {
#line 1473 "src/racecheck.tr"
                            __auto_type _t5943 = (*((Expr*)List_ptr_get(st->args, ak)));
                            if (_t5943.tag == Expr_EIdent) {
                                __auto_type an = _t5943.data.EIdent.name;
#line 1475 "src/racecheck.tr"
                                if ((_rc_has(f2->params, an) && ({ TrStr _ord_t5944 = (RcCk_tp_key(self, sgi, ak)); __auto_type _wr = (_tr_dict_contains(self->tparam, _tr_strz(_ord_t5944))); _tr_str_release(_ord_t5944); _wr; }))) {
#line 1476 "src/racecheck.tr"
                                    if (RcCk_tp_mark(self, fi, an)) {
#line 1476 "src/racecheck.tr"
                                        changed = true;
                                    }
                                }
                            } else if (1) {
                                __auto_type _ = _t5943;
                                /* pass */
                            }
#line 1478 "src/racecheck.tr"
                            ak = (ak + 1LL);
                        }
                    }
#line 1479 "src/racecheck.tr"
                    sk = (sk + 1LL);
                }
            }
#line 1480 "src/racecheck.tr"
            fi = (fi + 1LL);
        }
    }
    List_i64_free(thr);
}

__attribute__((hot)) List_i64* RcCk_fn_value_targets(RcCk* self, RcFn* f, TrStr n) {
#line 1485 "src/racecheck.tr"
    List_i64* out = (void*)List_i64_new();
#line 1486 "src/racecheck.tr"
    if (_rc_has(f->params, n)) {
#line 1486 "src/racecheck.tr"
        return out;
    }
#line 1487 "src/racecheck.tr"
    if (_rc_has(f->locals, n)) {
#line 1488 "src/racecheck.tr"
        long long ii = 0LL;
#line 1489 "src/racecheck.tr"
        while ((ii < f->idents->len)) {
#line 1490 "src/racecheck.tr"
            TrStr nm = List_TrStr_get(f->idents, ii);
#line 1491 "src/racecheck.tr"
            long long ni = RcCk_fn_index(self, nm);
#line 1492 "src/racecheck.tr"
            if (((((ni >= 0LL) && (!_rc_has(f->locals, nm))) && (!_rc_has(f->params, nm))) && (!_rc_idx_has(out, ni)))) {
#line 1492 "src/racecheck.tr"
                List_i64_append(out, ni);
            }
#line 1493 "src/racecheck.tr"
            ii = (ii + 1LL);
            _tr_str_release(nm);
        }
#line 1494 "src/racecheck.tr"
        return out;
    }
#line 1495 "src/racecheck.tr"
    long long di = RcCk_fn_index(self, n);
#line 1496 "src/racecheck.tr"
    if ((di >= 0LL)) {
#line 1496 "src/racecheck.tr"
        List_i64_append(out, di);
    }
#line 1497 "src/racecheck.tr"
    return out;
}

__attribute__((hot)) void RcCk_check_fn_arg(RcCk* self, RcFn* f, TrStr n, TrStr callee, long long line) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1500 "src/racecheck.tr"
    TrStr seen_k = ({ __auto_type _ord_t5945 = (_tr_strx_concatv((f->file), (_tr_str_lit_len(":", 1LL)))); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5945); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(line)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (callee)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (n)); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
#line 1501 "src/racecheck.tr"
    if (_tr_dict_contains(self->fa_seen, _tr_strz(seen_k))) {
#line 1501 "src/racecheck.tr"
        _tr_str_release(seen_k);
        return;
    }
#line 1502 "src/racecheck.tr"
    _tr_dict_set(self->fa_seen, _tr_strz(seen_k), true);
#line 1503 "src/racecheck.tr"
    List_i64* ts = RcCk_fn_value_targets(self, f, n);
#line 1504 "src/racecheck.tr"
    long long k = 0LL;
#line 1505 "src/racecheck.tr"
    while ((k < ts->len)) {
#line 1506 "src/racecheck.tr"
        List_i64* one = (void*)List_i64_new();
#line 1507 "src/racecheck.tr"
        List_i64_append(one, List_i64_get(ts, k));
#line 1508 "src/racecheck.tr"
        RcSite* s = ((RcSite*)_tr_obj_alloc(sizeof(RcSite)));
#line 1509 "src/racecheck.tr"
        TrStr _sfo_t5946 = s->target;
        s->target = _tr_str_retain(callee);
        _tr_str_release(_sfo_t5946);
#line 1510 "src/racecheck.tr"
        { void* _cfn_t5948 = (void*)((void*)List_ptr_new()); void* _cfo_t5948 = (void*)(s->args); s->args = (List_ptr*)_cfn_t5948; _tr_ar_coll(_cfo_t5948, ({ static const _TrDropDesc _tdd_t5947 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t5947; })); }
#line 1511 "src/racecheck.tr"
        s->line = line;
#line 1512 "src/racecheck.tr"
        s->in_loop = false;
#line 1513 "src/racecheck.tr"
        s->depth = 0LL;
#line 1514 "src/racecheck.tr"
        TrStr _sfo_t5949 = s->recv;
        s->recv = _tr_str_lit_len("", 0LL);
        _tr_str_release(_sfo_t5949);
#line 1515 "src/racecheck.tr"
        TrStr _sfo_t5950 = s->meth;
        s->meth = _tr_str_lit_len("", 0LL);
        _tr_str_release(_sfo_t5950);
#line 1516 "src/racecheck.tr"
        long long before = self->msgs->len;
#line 1517 "src/racecheck.tr"
        ({ __auto_type _ord_t5951 = (RcCk_reach_from(self, one, _tr_str_lit_len("", 0LL))); __auto_type _ord_t5952 = (List_i64_get(ts, k)); __auto_type _ord_t5953 = (((RcFn*)List_ptr_get(self->fns, _ord_t5952))->name); RcCk_check_globals_reach(self, f, s, _ord_t5951, _ord_t5953); });
#line 1518 "src/racecheck.tr"
        if ((self->msgs->len > before)) {
#line 1518 "src/racecheck.tr"
            _tr_str_release(seen_k);
            _tr_obj_release(s, _trdrop_RcSite);
            return;
        }
#line 1519 "src/racecheck.tr"
        k = (k + 1LL);
        _tr_obj_release(s, _trdrop_RcSite);
    }
    _tr_str_release(seen_k);
}

__attribute__((hot)) void RcCk_check_thread_fn_args(RcCk* self) {
#line 1522 "src/racecheck.tr"
    long long fi = 0LL;
#line 1523 "src/racecheck.tr"
    while ((fi < self->fns->len)) {
#line 1524 "src/racecheck.tr"
        RcFn* f = ((RcFn*)List_ptr_get(self->fns, fi));
#line 1525 "src/racecheck.tr"
        if ((!f->is_lib)) {
#line 1526 "src/racecheck.tr"
            long long ci = 0LL;
#line 1527 "src/racecheck.tr"
            while ((ci < f->ca_fn->len)) {
#line 1528 "src/racecheck.tr"
                long long gi = ({ TrStr _at_t5954 = (List_TrStr_get(f->ca_fn, ci)); __auto_type _wr = (RcCk_find_fn(self, _at_t5954)); _tr_str_release(_at_t5954); _wr; });
#line 1529 "src/racecheck.tr"
                if (((gi >= 0LL) && ({ TrStr _ord_t5955 = (RcCk_tp_key(self, gi, List_i64_get(f->ca_idx, ci))); __auto_type _wr = (_tr_dict_contains(self->tparam, _tr_strz(_ord_t5955))); _tr_str_release(_ord_t5955); _wr; }))) {
#line 1530 "src/racecheck.tr"
                    long long ln = 0LL;
#line 1531 "src/racecheck.tr"
                    if ((ci < f->ca_line->len)) {
#line 1531 "src/racecheck.tr"
                        ln = List_i64_get(f->ca_line, ci);
                    }
#line 1532 "src/racecheck.tr"
                    ({ TrStr _ord_t5956 = (List_TrStr_get(f->ca_name, ci)); TrStr _ord_t5957 = (List_TrStr_get(f->ca_fn, ci)); RcCk_check_fn_arg(self, f, _ord_t5956, _ord_t5957, ln); _tr_str_release(_ord_t5956); _tr_str_release(_ord_t5957); });
                }
#line 1533 "src/racecheck.tr"
                ci = (ci + 1LL);
            }
#line 1534 "src/racecheck.tr"
            long long sk = 0LL;
#line 1535 "src/racecheck.tr"
            while ((sk < f->sites->len)) {
#line 1536 "src/racecheck.tr"
                RcSite* st = ((RcSite*)List_ptr_get(f->sites, sk));
#line 1537 "src/racecheck.tr"
                if (_tr_str_eqv((st->recv), (_tr_str_lit_len("", 0LL)))) {
#line 1538 "src/racecheck.tr"
                    long long sgi = ({ TrStr _apt_t5958 = _tr_str_retain(st->target); __auto_type _wr = (RcCk_find_fn(self, _apt_t5958)); _tr_str_release(_apt_t5958); _wr; });
#line 1539 "src/racecheck.tr"
                    if ((sgi >= 0LL)) {
#line 1540 "src/racecheck.tr"
                        long long ak = 0LL;
#line 1541 "src/racecheck.tr"
                        while ((ak < st->args->len)) {
#line 1542 "src/racecheck.tr"
                            __auto_type _t5959 = (*((Expr*)List_ptr_get(st->args, ak)));
                            if (_t5959.tag == Expr_EIdent) {
                                __auto_type an = _t5959.data.EIdent.name;
#line 1544 "src/racecheck.tr"
                                if (({ TrStr _ord_t5960 = (RcCk_tp_key(self, sgi, ak)); __auto_type _wr = (_tr_dict_contains(self->tparam, _tr_strz(_ord_t5960))); _tr_str_release(_ord_t5960); _wr; })) {
#line 1544 "src/racecheck.tr"
                                    ({ TrStr _apt_t5961 = _tr_str_retain(st->target); RcCk_check_fn_arg(self, f, an, _apt_t5961, st->line); _tr_str_release(_apt_t5961); });
                                }
                            } else if (1) {
                                __auto_type _ = _t5959;
                                /* pass */
                            }
#line 1546 "src/racecheck.tr"
                            ak = (ak + 1LL);
                        }
                    }
                }
#line 1547 "src/racecheck.tr"
                sk = (sk + 1LL);
            }
        }
#line 1548 "src/racecheck.tr"
        fi = (fi + 1LL);
    }
}

__attribute__((hot)) TrStr RcCk_where2(RcCk* self, RcFn* f, long long line) {
#line 1551 "src/racecheck.tr"
    long long l = line;
#line 1552 "src/racecheck.tr"
    if ((l <= 0LL)) {
#line 1552 "src/racecheck.tr"
        l = f->line;
    }
#line 1553 "src/racecheck.tr"
    return ({ __auto_type _ord_t5962 = (_tr_strx_concatv((f->file), (_tr_str_lit_len(":", 1LL)))); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5962); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(l)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
}

__attribute__((hot)) long long TxCk_vi(TxCk* self, TrStr n) {
#line 1807 "src/racecheck.tr"
    long long i = (self->vars->len - 1LL);
#line 1808 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 1809 "src/racecheck.tr"
        if (_tr_str_eqv((((TxVar*)List_ptr_get(self->vars, i))->name), (n))) {
#line 1809 "src/racecheck.tr"
            return i;
        }
#line 1810 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 1811 "src/racecheck.tr"
    return (0LL - 1LL);
}

__attribute__((hot)) void TxCk_mention(TxCk* self, TrStr n, bool bare) {
#line 1814 "src/racecheck.tr"
    long long i = TxCk_vi(self, n);
#line 1815 "src/racecheck.tr"
    if ((i < 0LL)) {
#line 1815 "src/racecheck.tr"
        return;
    }
#line 1816 "src/racecheck.tr"
    TxVar* v = ((TxVar*)List_ptr_get(self->vars, i));
#line 1817 "src/racecheck.tr"
    if ((v->last == self->line)) {
#line 1817 "src/racecheck.tr"
        v->nlast = (v->nlast + 1LL);
    } else {
#line 1819 "src/racecheck.tr"
        v->last = self->line;
#line 1820 "src/racecheck.tr"
        v->nlast = 1LL;
    }
#line 1821 "src/racecheck.tr"
    if (bare) {
#line 1821 "src/racecheck.tr"
        v->conn = true;
    }
}

__attribute__((hot)) void TxCk_exprs(TxCk* self, List_ptr* v) {
#line 1824 "src/racecheck.tr"
    long long i = 0LL;
#line 1825 "src/racecheck.tr"
    while ((i < v->len)) {
#line 1826 "src/racecheck.tr"
        TxCk_expr(self, ((Expr*)List_ptr_get(v, i)), true);
#line 1827 "src/racecheck.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void TxCk_expr(TxCk* self, Expr* e, bool bare) {
#line 1831 "src/racecheck.tr"
    if (_rc_nul(e)) {
#line 1831 "src/racecheck.tr"
        return;
    }
#line 1832 "src/racecheck.tr"
    __auto_type _t5963 = (*e);
    if (_t5963.tag == Expr_EIdent) {
        __auto_type n = _t5963.data.EIdent.name;
        TxCk_mention(self, n, bare);
    } else if (_t5963.tag == Expr_EBinOp) {
        __auto_type l = _t5963.data.EBinOp.left;
__auto_type r = _t5963.data.EBinOp.right;
#line 1835 "src/racecheck.tr"
        TxCk_expr(self, l, true);
#line 1836 "src/racecheck.tr"
        TxCk_expr(self, r, true);
    } else if (_t5963.tag == Expr_EUnaryOp) {
        __auto_type x = _t5963.data.EUnaryOp.expr;
        TxCk_expr(self, x, true);
    } else if (_t5963.tag == Expr_ECall) {
        __auto_type c = _t5963.data.ECall.callee;
__auto_type args = _t5963.data.ECall.args;
#line 1839 "src/racecheck.tr"
        TxCk_expr(self, c, false);
#line 1840 "src/racecheck.tr"
        TxCk_exprs(self, args);
    } else if (_t5963.tag == Expr_EMethodCall) {
        __auto_type o = _t5963.data.EMethodCall.obj;
__auto_type m = _t5963.data.EMethodCall.method;
__auto_type args = _t5963.data.EMethodCall.args;
#line 1842 "src/racecheck.tr"
        bool recv_bare = true;
#line 1843 "src/racecheck.tr"
        if ((!_rc_nul(o))) {
#line 1844 "src/racecheck.tr"
            __auto_type _t5964 = (*o);
            if (_t5964.tag == Expr_EIdent) {
                __auto_type rn = _t5964.data.EIdent.name;
#line 1846 "src/racecheck.tr"
                long long ri = TxCk_vi(self, rn);
#line 1847 "src/racecheck.tr"
                if (((ri >= 0LL) && ((TxVar*)List_ptr_get(self->vars, ri))->coll)) {
#line 1847 "src/racecheck.tr"
                    recv_bare = false;
                }
            } else if (1) {
                __auto_type _ = _t5964;
                /* pass */
            }
        }
#line 1849 "src/racecheck.tr"
        if ((_tr_str_eqv((m), (_tr_str_lit_len("spawn", 5LL))) && (args->len > 1LL))) {
#line 1850 "src/racecheck.tr"
            TxCk_expr(self, o, false);
#line 1851 "src/racecheck.tr"
            TxCk_spawn_args(self, args, 1LL);
        } else {
#line 1853 "src/racecheck.tr"
            TxCk_expr(self, o, recv_bare);
#line 1854 "src/racecheck.tr"
            TxCk_exprs(self, args);
        }
    } else if (_t5963.tag == Expr_EPropAccess) {
        __auto_type o = _t5963.data.EPropAccess.obj;
        TxCk_expr(self, o, false);
    } else if (_t5963.tag == Expr_EIndex) {
        __auto_type o = _t5963.data.EIndex.obj;
__auto_type ix = _t5963.data.EIndex._tr_v_index;
#line 1857 "src/racecheck.tr"
        TxCk_expr(self, o, false);
#line 1858 "src/racecheck.tr"
        TxCk_expr(self, ix, true);
    } else if (_t5963.tag == Expr_ECast) {
        __auto_type x = _t5963.data.ECast.expr;
        TxCk_expr(self, x, true);
    } else if (_t5963.tag == Expr_EFString) {
        __auto_type parts = _t5963.data.EFString.parts;
#line 1861 "src/racecheck.tr"
        long long pi = 0LL;
#line 1862 "src/racecheck.tr"
        while ((pi < parts->len)) {
#line 1863 "src/racecheck.tr"
            if (((FStringPart*)List_ptr_get(parts, pi))->is_expr) {
#line 1863 "src/racecheck.tr"
                TxCk_expr(self, ((FStringPart*)List_ptr_get(parts, pi))->expr, true);
            }
#line 1864 "src/racecheck.tr"
            pi = (pi + 1LL);
        }
    } else if (_t5963.tag == Expr_ETryExpr) {
        __auto_type x = _t5963.data.ETryExpr.expr;
        TxCk_expr(self, x, true);
    } else if (_t5963.tag == Expr_EList) {
        __auto_type items = _t5963.data.EList.items;
        TxCk_exprs(self, items);
    } else if (_t5963.tag == Expr_ESet) {
        __auto_type items = _t5963.data.ESet.items;
        TxCk_exprs(self, items);
    } else if (_t5963.tag == Expr_ETuple) {
        __auto_type items = _t5963.data.ETuple.items;
        TxCk_exprs(self, items);
    } else if (_t5963.tag == Expr_EDict) {
        __auto_type ks = _t5963.data.EDict.keys;
__auto_type vs = _t5963.data.EDict.vals;
#line 1870 "src/racecheck.tr"
        TxCk_exprs(self, ks);
#line 1871 "src/racecheck.tr"
        TxCk_exprs(self, vs);
    } else if (_t5963.tag == Expr_EAwait) {
        __auto_type x = _t5963.data.EAwait.expr;
        TxCk_expr(self, x, true);
    } else if (_t5963.tag == Expr_EIfElse) {
        __auto_type c = _t5963.data.EIfElse.cond;
__auto_type a = _t5963.data.EIfElse.then_expr;
__auto_type b = _t5963.data.EIfElse.else_expr;
#line 1874 "src/racecheck.tr"
        TxCk_expr(self, c, true);
#line 1875 "src/racecheck.tr"
        TxCk_expr(self, a, true);
#line 1876 "src/racecheck.tr"
        TxCk_expr(self, b, true);
    } else if (_t5963.tag == Expr_ELitInt) {
        __auto_type _ = _t5963.data.ELitInt.val;
        /* pass */
    } else if (_t5963.tag == Expr_ELitFloat) {
        __auto_type _ = _t5963.data.ELitFloat.val;
        /* pass */
    } else if (_t5963.tag == Expr_ELitStr) {
        /* pass */
    } else if (_t5963.tag == Expr_ELitBool) {
        __auto_type _ = _t5963.data.ELitBool.val;
        /* pass */
    } else if (_t5963.tag == Expr_ELitNone) {
        /* pass */
    } else if (1) {
        __auto_type _ = _t5963;
#line 1885 "src/racecheck.tr"
        long long ai = 0LL;
#line 1886 "src/racecheck.tr"
        while ((ai < self->vars->len)) {
#line 1887 "src/racecheck.tr"
            ({ TrStr _apt_t5965 = _tr_str_retain(((TxVar*)List_ptr_get(self->vars, ai))->name); TxCk_mention(self, _apt_t5965, true); _tr_str_release(_apt_t5965); });
#line 1888 "src/racecheck.tr"
            ai = (ai + 1LL);
        }
    }
}

__attribute__((hot)) void TxCk_spawn_args(TxCk* self, List_ptr* args, long long first) {
#line 1891 "src/racecheck.tr"
    long long i = first;
#line 1892 "src/racecheck.tr"
    while ((i < args->len)) {
#line 1893 "src/racecheck.tr"
        TrStr an = _tr_str_lit_len("", 0LL);
#line 1894 "src/racecheck.tr"
        __auto_type _t5966 = (*((Expr*)List_ptr_get(args, i)));
        if (_t5966.tag == Expr_EIdent) {
            __auto_type n = _t5966.data.EIdent.name;
            TrStr _strtmp_t5967 = _tr_str_retain(n);
            _tr_str_release(an);
            an = _strtmp_t5967;
        } else if (1) {
            __auto_type _ = _t5966;
            /* pass */
        }
#line 1897 "src/racecheck.tr"
        if (((!_tr_str_eqv((an), (_tr_str_lit_len("", 0LL)))) && (TxCk_vi(self, an) >= 0LL))) {
#line 1898 "src/racecheck.tr"
            List_TrStr_append(self->sites, an);
#line 1899 "src/racecheck.tr"
            List_i64_append(self->slines, self->line);
#line 1900 "src/racecheck.tr"
            List_i64_append(self->sdepth, self->depth);
#line 1901 "src/racecheck.tr"
            TxCk_mention(self, an, false);
        } else {
#line 1902 "src/racecheck.tr"
            TxCk_expr(self, ((Expr*)List_ptr_get(args, i)), true);
        }
#line 1903 "src/racecheck.tr"
        i = (i + 1LL);
        _tr_str_release(an);
    }
}

__attribute__((hot)) void TxCk__tr_fn_bind(TxCk* self, TrStr n, Expr* v) {
#line 1906 "src/racecheck.tr"
    long long i = TxCk_vi(self, n);
#line 1907 "src/racecheck.tr"
    if ((i >= 0LL)) {
#line 1909 "src/racecheck.tr"
        ((TxVar*)List_ptr_get(self->vars, i))->conn = true;
#line 1910 "src/racecheck.tr"
        ((TxVar*)List_ptr_get(self->vars, i))->fresh = false;
#line 1911 "src/racecheck.tr"
        TxCk_mention(self, n, true);
#line 1912 "src/racecheck.tr"
        return;
    }
#line 1913 "src/racecheck.tr"
    TxVar* t = ((TxVar*)_tr_obj_alloc(sizeof(TxVar)));
#line 1914 "src/racecheck.tr"
    TrStr _sfo_t5968 = t->name;
    t->name = _tr_str_retain(n);
    _tr_str_release(_sfo_t5968);
#line 1915 "src/racecheck.tr"
    t->depth = self->depth;
#line 1916 "src/racecheck.tr"
    t->fresh = false;
#line 1917 "src/racecheck.tr"
    t->coll = false;
#line 1918 "src/racecheck.tr"
    t->conn = false;
#line 1919 "src/racecheck.tr"
    t->last = self->line;
#line 1920 "src/racecheck.tr"
    t->nlast = 0LL;
#line 1921 "src/racecheck.tr"
    if ((!_rc_nul(v))) {
#line 1922 "src/racecheck.tr"
        __auto_type _t5969 = (*v);
        if (_t5969.tag == Expr_ECall) {
            t->fresh = true;
        } else if (_t5969.tag == Expr_EMethodCall) {
            t->fresh = true;
        } else if (_t5969.tag == Expr_ELitStr) {
            t->fresh = true;
        } else if (_t5969.tag == Expr_EFString) {
            __auto_type _ = _t5969.data.EFString.parts;
            t->fresh = true;
        } else if (_t5969.tag == Expr_EBinOp) {
            t->fresh = true;
        } else if (_t5969.tag == Expr_EList) {
            __auto_type _ = _t5969.data.EList.items;
#line 1929 "src/racecheck.tr"
            t->fresh = true;
#line 1930 "src/racecheck.tr"
            t->coll = true;
        } else if (_t5969.tag == Expr_EDict) {
#line 1932 "src/racecheck.tr"
            t->fresh = true;
#line 1933 "src/racecheck.tr"
            t->coll = true;
        } else if (_t5969.tag == Expr_ESet) {
            __auto_type _ = _t5969.data.ESet.items;
#line 1935 "src/racecheck.tr"
            t->fresh = true;
#line 1936 "src/racecheck.tr"
            t->coll = true;
        } else if (_t5969.tag == Expr_EListComp) {
#line 1938 "src/racecheck.tr"
            t->fresh = true;
#line 1939 "src/racecheck.tr"
            t->coll = true;
        } else if (1) {
            __auto_type _ = _t5969;
            /* pass */
        }
    }
#line 1941 "src/racecheck.tr"
    List_ptr_append(self->vars, _tr_obj_retain(t));
    _tr_obj_release(t, _trdrop_TxVar);
}

__attribute__((hot)) void TxCk_block(TxCk* self, Block* b) {
#line 1944 "src/racecheck.tr"
    long long i = 0LL;
#line 1945 "src/racecheck.tr"
    while ((i < b->stmts->len)) {
#line 1946 "src/racecheck.tr"
        TxCk_stmt(self, ((Stmt*)List_ptr_get(b->stmts, i)));
#line 1947 "src/racecheck.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void TxCk_pblock(TxCk* self, Block** pb) {
#line 1950 "src/racecheck.tr"
    if ((((unsigned long long)(pb)) == ((unsigned long long)(0LL)))) {
#line 1950 "src/racecheck.tr"
        return;
    }
#line 1951 "src/racecheck.tr"
    TxCk_block(self, (*pb));
}

__attribute__((hot)) void TxCk_stmt(TxCk* self, Stmt* sp) {
#line 1954 "src/racecheck.tr"
    if ((((unsigned long long)(sp)) == ((unsigned long long)(0LL)))) {
#line 1954 "src/racecheck.tr"
        return;
    }
#line 1955 "src/racecheck.tr"
    __auto_type _t5970 = (*sp);
    if (_t5970.tag == Stmt_SLine) {
        __auto_type n = _t5970.data.SLine.n;
        self->line = n;
    } else if (_t5970.tag == Stmt_SExpr) {
        __auto_type e = _t5970.data.SExpr.expr;
        TxCk_expr(self, e, true);
    } else if (_t5970.tag == Stmt_SLet) {
        __auto_type name = _t5970.data.SLet.name;
__auto_type is_sh = _t5970.data.SLet.is_shared;
__auto_type v = _t5970.data.SLet.val;
#line 1959 "src/racecheck.tr"
        TxCk_expr(self, v, true);
#line 1960 "src/racecheck.tr"
        if (is_sh) {
#line 1960 "src/racecheck.tr"
            TxCk__tr_fn_bind(self, name, (Expr*)(0LL));
        } else {
#line 1961 "src/racecheck.tr"
            TxCk__tr_fn_bind(self, name, v);
        }
    } else if (_t5970.tag == Stmt_SMultiLet) {
        __auto_type names = _t5970.data.SMultiLet.names;
__auto_type v = _t5970.data.SMultiLet.val;
#line 1963 "src/racecheck.tr"
        TxCk_expr(self, v, true);
#line 1964 "src/racecheck.tr"
        long long mi = 0LL;
#line 1965 "src/racecheck.tr"
        while ((mi < names->len)) {
#line 1966 "src/racecheck.tr"
            ({ TrStr _ord_t5971 = (List_TrStr_get(names, mi)); __auto_type _ord_t5972 = ((Expr*)(0LL)); TxCk__tr_fn_bind(self, _ord_t5971, _ord_t5972); _tr_str_release(_ord_t5971); });
#line 1967 "src/racecheck.tr"
            mi = (mi + 1LL);
        }
    } else if (_t5970.tag == Stmt_SAssign) {
        __auto_type t = _t5970.data.SAssign.target;
__auto_type v = _t5970.data.SAssign.val;
#line 1969 "src/racecheck.tr"
        TxCk_expr(self, v, true);
#line 1970 "src/racecheck.tr"
        TrStr plain = _tr_str_lit_len("", 0LL);
#line 1971 "src/racecheck.tr"
        if ((!_rc_nul(t))) {
#line 1972 "src/racecheck.tr"
            __auto_type _t5973 = (*t);
            if (_t5973.tag == Expr_EIdent) {
                __auto_type tn = _t5973.data.EIdent.name;
                TrStr _strtmp_t5974 = _tr_str_retain(tn);
                _tr_str_release(plain);
                plain = _strtmp_t5974;
            } else if (1) {
                __auto_type _ = _t5973;
                /* pass */
            }
        }
#line 1975 "src/racecheck.tr"
        if ((!_tr_str_eqv((plain), (_tr_str_lit_len("", 0LL))))) {
#line 1975 "src/racecheck.tr"
            TxCk__tr_fn_bind(self, plain, v);
        } else {
#line 1976 "src/racecheck.tr"
            TxCk_expr(self, t, false);
        }
        _tr_str_release(plain);
    } else if (_t5970.tag == Stmt_SReturn) {
        __auto_type v = _t5970.data.SReturn.val;
        TxCk_expr(self, v, true);
    } else if (_t5970.tag == Stmt_SBreak) {
        __auto_type v = _t5970.data.SBreak.val;
        TxCk_expr(self, v, true);
    } else if (_t5970.tag == Stmt_SRaise) {
        __auto_type v = _t5970.data.SRaise.val;
        TxCk_expr(self, v, true);
    } else if (_t5970.tag == Stmt_SUnsafe) {
        __auto_type b = _t5970.data.SUnsafe.body;
        TxCk_block(self, b);
    } else if (_t5970.tag == Stmt_SIf) {
        __auto_type c = _t5970.data.SIf.cond;
__auto_type tb = _t5970.data.SIf.then_b;
__auto_type elifs = _t5970.data.SIf.elifs;
__auto_type eb = _t5970.data.SIf.else_b;
#line 1982 "src/racecheck.tr"
        TxCk_expr(self, c, true);
#line 1983 "src/racecheck.tr"
        TxCk_block(self, tb);
#line 1984 "src/racecheck.tr"
        long long ei = 0LL;
#line 1985 "src/racecheck.tr"
        while ((ei < elifs->len)) {
#line 1986 "src/racecheck.tr"
            TxCk_expr(self, ((ElifClause*)List_ptr_get(elifs, ei))->cond, true);
#line 1987 "src/racecheck.tr"
            TxCk_pblock(self, ((ElifClause*)List_ptr_get(elifs, ei))->body);
#line 1988 "src/racecheck.tr"
            ei = (ei + 1LL);
        }
#line 1989 "src/racecheck.tr"
        TxCk_block(self, eb);
    } else if (_t5970.tag == Stmt_SWhile) {
        __auto_type c = _t5970.data.SWhile.cond;
__auto_type b = _t5970.data.SWhile.body;
#line 1991 "src/racecheck.tr"
        self->depth = (self->depth + 1LL);
#line 1992 "src/racecheck.tr"
        TxCk_expr(self, c, true);
#line 1993 "src/racecheck.tr"
        TxCk_block(self, b);
#line 1994 "src/racecheck.tr"
        self->depth = (self->depth - 1LL);
    } else if (_t5970.tag == Stmt_SFor) {
        __auto_type var = _t5970.data.SFor.var;
__auto_type it = _t5970.data.SFor.iter;
__auto_type b = _t5970.data.SFor.body;
#line 1996 "src/racecheck.tr"
        TxCk_expr(self, it, true);
#line 1997 "src/racecheck.tr"
        self->depth = (self->depth + 1LL);
#line 1998 "src/racecheck.tr"
        TxCk__tr_fn_bind(self, var, (Expr*)(0LL));
#line 1999 "src/racecheck.tr"
        TxCk_block(self, b);
#line 2000 "src/racecheck.tr"
        self->depth = (self->depth - 1LL);
    } else if (_t5970.tag == Stmt_SForUnpack) {
        __auto_type fvars = _t5970.data.SForUnpack.vars;
__auto_type it = _t5970.data.SForUnpack.iter;
__auto_type b = _t5970.data.SForUnpack.body;
#line 2002 "src/racecheck.tr"
        TxCk_expr(self, it, true);
#line 2003 "src/racecheck.tr"
        self->depth = (self->depth + 1LL);
#line 2004 "src/racecheck.tr"
        long long fi = 0LL;
#line 2005 "src/racecheck.tr"
        while ((fi < fvars->len)) {
#line 2006 "src/racecheck.tr"
            ({ TrStr _ord_t5975 = (List_TrStr_get(fvars, fi)); __auto_type _ord_t5976 = ((Expr*)(0LL)); TxCk__tr_fn_bind(self, _ord_t5975, _ord_t5976); _tr_str_release(_ord_t5975); });
#line 2007 "src/racecheck.tr"
            fi = (fi + 1LL);
        }
#line 2008 "src/racecheck.tr"
        TxCk_block(self, b);
#line 2009 "src/racecheck.tr"
        self->depth = (self->depth - 1LL);
    } else if (_t5970.tag == Stmt_SMatch) {
        __auto_type e = _t5970.data.SMatch.expr;
__auto_type arms = _t5970.data.SMatch.arms;
#line 2011 "src/racecheck.tr"
        TxCk_expr(self, e, true);
#line 2012 "src/racecheck.tr"
        long long ai = 0LL;
#line 2013 "src/racecheck.tr"
        while ((ai < arms->len)) {
#line 2014 "src/racecheck.tr"
            TxCk_expr(self, ((MatchArm*)List_ptr_get(arms, ai))->guard, true);
#line 2015 "src/racecheck.tr"
            TxCk_pblock(self, ((MatchArm*)List_ptr_get(arms, ai))->body);
#line 2016 "src/racecheck.tr"
            ai = (ai + 1LL);
        }
    } else if (_t5970.tag == Stmt_STry) {
        __auto_type tb = _t5970.data.STry.try_body;
__auto_type catches = _t5970.data.STry.catches;
__auto_type fb = _t5970.data.STry.finally_b;
#line 2018 "src/racecheck.tr"
        TxCk_block(self, tb);
#line 2019 "src/racecheck.tr"
        long long ci = 0LL;
#line 2020 "src/racecheck.tr"
        while ((ci < catches->len)) {
#line 2021 "src/racecheck.tr"
            TxCk_pblock(self, (*((CatchClause**)List_ptr_get(catches, ci)))->body);
#line 2022 "src/racecheck.tr"
            ci = (ci + 1LL);
        }
#line 2023 "src/racecheck.tr"
        TxCk_block(self, fb);
    } else if (_t5970.tag == Stmt_SAssert) {
        __auto_type c = _t5970.data.SAssert.cond;
__auto_type m = _t5970.data.SAssert.msg;
#line 2025 "src/racecheck.tr"
        TxCk_expr(self, c, true);
#line 2026 "src/racecheck.tr"
        TxCk_expr(self, m, true);
    } else if (_t5970.tag == Stmt_SWith) {
        __auto_type items = _t5970.data.SWith.items;
__auto_type b = _t5970.data.SWith.body;
#line 2028 "src/racecheck.tr"
        TxCk_exprs(self, items);
#line 2029 "src/racecheck.tr"
        TxCk_block(self, b);
    } else if (_t5970.tag == Stmt_SSpawn) {
        __auto_type e = _t5970.data.SSpawn.expr;
#line 2031 "src/racecheck.tr"
        if ((!_rc_nul(e))) {
#line 2032 "src/racecheck.tr"
            __auto_type _t5977 = (*e);
            if (_t5977.tag == Expr_ECall) {
                __auto_type c = _t5977.data.ECall.callee;
__auto_type args = _t5977.data.ECall.args;
#line 2034 "src/racecheck.tr"
                TxCk_expr(self, c, false);
#line 2035 "src/racecheck.tr"
                TxCk_spawn_args(self, args, 0LL);
            } else if (1) {
                __auto_type _ = _t5977;
                TxCk_expr(self, e, true);
            }
        }
    } else if (_t5970.tag == Stmt_STaskGroup) {
        __auto_type b = _t5970.data.STaskGroup.body;
        TxCk_block(self, b);
    } else if (_t5970.tag == Stmt_SGpuBlock) {
        __auto_type b = _t5970.data.SGpuBlock.body;
        TxCk_block(self, b);
    } else if (_t5970.tag == Stmt_SDefer) {
        __auto_type ds = _t5970.data.SDefer.stmt;
#line 2041 "src/racecheck.tr"
        long long sl = self->line;
#line 2042 "src/racecheck.tr"
        self->line = 2147483647LL;
#line 2043 "src/racecheck.tr"
        TxCk_stmt(self, ds);
#line 2044 "src/racecheck.tr"
        self->line = sl;
    } else if (1) {
        __auto_type _ = _t5970;
        /* pass */
    }
}

__attribute__((hot)) void TxCk_func(TxCk* self, FunctionDef* f) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 2048 "src/racecheck.tr"
    { void* _cfn_t5980 = (void*)((void*)List_ptr_new()); void* _cfo_t5980 = (void*)(self->vars); self->vars = (List_ptr*)_cfn_t5980; _tr_ar_coll(_cfo_t5980, ({ static const _TrDropDesc _tdd_t5978 = {_TR_DK_OBJ, 0, _trdrop_TxVar}; static const _TrDropDesc _tdd_t5979 = {_TR_DK_LIST_PTR, &_tdd_t5978, 0}; &_tdd_t5979; })); }
#line 2049 "src/racecheck.tr"
    { void* _cfn_t5982 = (void*)((void*)List_TrStr_new()); void* _cfo_t5982 = (void*)(self->sites); self->sites = (List_TrStr*)_cfn_t5982; _tr_ar_coll(_cfo_t5982, ({ static const _TrDropDesc _tdd_t5981 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5981; })); }
#line 2050 "src/racecheck.tr"
    { void* _cfn_t5984 = (void*)((void*)List_i64_new()); void* _cfo_t5984 = (void*)(self->slines); self->slines = (List_i64*)_cfn_t5984; _tr_ar_coll(_cfo_t5984, ({ static const _TrDropDesc _tdd_t5983 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t5983; })); }
#line 2051 "src/racecheck.tr"
    { void* _cfn_t5986 = (void*)((void*)List_i64_new()); void* _cfo_t5986 = (void*)(self->sdepth); self->sdepth = (List_i64*)_cfn_t5986; _tr_ar_coll(_cfo_t5986, ({ static const _TrDropDesc _tdd_t5985 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t5985; })); }
#line 2052 "src/racecheck.tr"
    self->depth = 0LL;
#line 2053 "src/racecheck.tr"
    self->line = f->line;
#line 2054 "src/racecheck.tr"
    TxCk_block(self, f->body);
#line 2055 "src/racecheck.tr"
    long long si = 0LL;
#line 2056 "src/racecheck.tr"
    while ((si < self->sites->len)) {
#line 2057 "src/racecheck.tr"
        TrStr n = List_TrStr_get(self->sites, si);
#line 2058 "src/racecheck.tr"
        TxVar* v = ({ __auto_type _ord_t5987 = (TxCk_vi(self, n)); __auto_type _wr = (((TxVar*)List_ptr_get(self->vars, _ord_t5987))); _wr; });
#line 2059 "src/racecheck.tr"
        if ((((v->fresh && ({ __auto_type _ord_t5988 = (v->last); __auto_type _wr = ((_ord_t5988 == List_i64_get(self->slines, si))); _wr; })) && (v->nlast == 1LL)) && ({ __auto_type _ord_t5989 = (List_i64_get(self->sdepth, si)); __auto_type _wr = ((_ord_t5989 == v->depth)); _wr; }))) {
#line 2060 "src/racecheck.tr"
            TrStr key = ({ __auto_type _ord_t5990 = (_tr_strx_concatv((self->file), (_tr_str_lit_len(":", 1LL)))); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5990); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(List_i64_get(self->slines, si))))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (n)); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
#line 2061 "src/racecheck.tr"
            _tr_dict_set(self->out, _tr_strz(key), true);
#line 2062 "src/racecheck.tr"
            if ((!v->conn)) {
#line 2062 "src/racecheck.tr"
                _tr_dict_set(self->disc, _tr_strz(key), true);
            }
        }
#line 2063 "src/racecheck.tr"
        si = (si + 1LL);
        _tr_str_release(n);
    }
}

__attribute__((hot)) bool _rc_spawned(RcCk* ck, TrStr name) {
#line 27 "src/racecheck.tr"
    long long i = 0LL;
#line 28 "src/racecheck.tr"
    while ((i < ck->fns->len)) {
#line 29 "src/racecheck.tr"
        RcFn* f = ((RcFn*)List_ptr_get(ck->fns, i));
#line 30 "src/racecheck.tr"
        long long j = 0LL;
#line 31 "src/racecheck.tr"
        while ((j < f->sites->len)) {
#line 32 "src/racecheck.tr"
            if (_tr_str_eqv((((RcSite*)List_ptr_get(f->sites, j))->target), (name))) {
#line 32 "src/racecheck.tr"
                return true;
            }
#line 33 "src/racecheck.tr"
            j = (j + 1LL);
        }
#line 34 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 35 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) RcFn* _rc_new_fn(TrStr name, TrStr file, long long line, bool is_lib) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 86 "src/racecheck.tr"
    RcFn* f = ((RcFn*)_tr_obj_alloc(sizeof(RcFn)));
#line 87 "src/racecheck.tr"
    TrStr _sfo_t5991 = f->name;
    f->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t5991);
#line 88 "src/racecheck.tr"
    TrStr _sfo_t5992 = f->file;
    f->file = _tr_str_retain(file);
    _tr_str_release(_sfo_t5992);
#line 89 "src/racecheck.tr"
    f->line = line;
#line 90 "src/racecheck.tr"
    f->is_lib = is_lib;
#line 91 "src/racecheck.tr"
    { void* _cfn_t5994 = (void*)((void*)List_TrStr_new()); void* _cfo_t5994 = (void*)(f->params); f->params = (List_TrStr*)_cfn_t5994; _tr_ar_coll(_cfo_t5994, ({ static const _TrDropDesc _tdd_t5993 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5993; })); }
#line 92 "src/racecheck.tr"
    { void* _cfn_t5996 = (void*)((void*)List_TrStr_new()); void* _cfo_t5996 = (void*)(f->ptypes); f->ptypes = (List_TrStr*)_cfn_t5996; _tr_ar_coll(_cfo_t5996, ({ static const _TrDropDesc _tdd_t5995 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5995; })); }
#line 93 "src/racecheck.tr"
    { void* _cfn_t5998 = (void*)((void*)List_TrStr_new()); void* _cfo_t5998 = (void*)(f->pinner); f->pinner = (List_TrStr*)_cfn_t5998; _tr_ar_coll(_cfo_t5998, ({ static const _TrDropDesc _tdd_t5997 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5997; })); }
#line 94 "src/racecheck.tr"
    { void* _cfn_t6000 = (void*)((void*)List_TrStr_new()); void* _cfo_t6000 = (void*)(f->locals); f->locals = (List_TrStr*)_cfn_t6000; _tr_ar_coll(_cfo_t6000, ({ static const _TrDropDesc _tdd_t5999 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5999; })); }
#line 95 "src/racecheck.tr"
    { void* _cfn_t6002 = (void*)((void*)List_TrStr_new()); void* _cfo_t6002 = (void*)(f->ltn); f->ltn = (List_TrStr*)_cfn_t6002; _tr_ar_coll(_cfo_t6002, ({ static const _TrDropDesc _tdd_t6001 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6001; })); }
#line 96 "src/racecheck.tr"
    { void* _cfn_t6004 = (void*)((void*)List_TrStr_new()); void* _cfo_t6004 = (void*)(f->ltt); f->ltt = (List_TrStr*)_cfn_t6004; _tr_ar_coll(_cfo_t6004, ({ static const _TrDropDesc _tdd_t6003 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6003; })); }
#line 97 "src/racecheck.tr"
    { void* _cfn_t6006 = (void*)((void*)List_TrStr_new()); void* _cfo_t6006 = (void*)(f->ltarg); f->ltarg = (List_TrStr*)_cfn_t6006; _tr_ar_coll(_cfo_t6006, ({ static const _TrDropDesc _tdd_t6005 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6005; })); }
#line 98 "src/racecheck.tr"
    { void* _cfn_t6008 = (void*)((void*)List_i64_new()); void* _cfo_t6008 = (void*)(f->ldepth); f->ldepth = (List_i64*)_cfn_t6008; _tr_ar_coll(_cfo_t6008, ({ static const _TrDropDesc _tdd_t6007 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6007; })); }
#line 99 "src/racecheck.tr"
    { void* _cfn_t6010 = (void*)((void*)List_bool_new()); void* _cfo_t6010 = (void*)(f->wafter); f->wafter = (List_bool*)_cfn_t6010; _tr_ar_coll(_cfo_t6010, ({ static const _TrDropDesc _tdd_t6009 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6009; })); }
#line 100 "src/racecheck.tr"
    { void* _cfn_t6012 = (void*)((void*)List_TrStr_new()); void* _cfo_t6012 = (void*)(f->idents); f->idents = (List_TrStr*)_cfn_t6012; _tr_ar_coll(_cfo_t6012, ({ static const _TrDropDesc _tdd_t6011 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6011; })); }
#line 101 "src/racecheck.tr"
    { void* _cfn_t6014 = (void*)((void*)List_TrStr_new()); void* _cfo_t6014 = (void*)(f->ca_fn); f->ca_fn = (List_TrStr*)_cfn_t6014; _tr_ar_coll(_cfo_t6014, ({ static const _TrDropDesc _tdd_t6013 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6013; })); }
#line 102 "src/racecheck.tr"
    { void* _cfn_t6016 = (void*)((void*)List_i64_new()); void* _cfo_t6016 = (void*)(f->ca_idx); f->ca_idx = (List_i64*)_cfn_t6016; _tr_ar_coll(_cfo_t6016, ({ static const _TrDropDesc _tdd_t6015 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6015; })); }
#line 103 "src/racecheck.tr"
    { void* _cfn_t6018 = (void*)((void*)List_TrStr_new()); void* _cfo_t6018 = (void*)(f->ca_name); f->ca_name = (List_TrStr*)_cfn_t6018; _tr_ar_coll(_cfo_t6018, ({ static const _TrDropDesc _tdd_t6017 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6017; })); }
#line 104 "src/racecheck.tr"
    { void* _cfn_t6020 = (void*)((void*)List_i64_new()); void* _cfo_t6020 = (void*)(f->ca_line); f->ca_line = (List_i64*)_cfn_t6020; _tr_ar_coll(_cfo_t6020, ({ static const _TrDropDesc _tdd_t6019 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6019; })); }
#line 105 "src/racecheck.tr"
    { void* _cfn_t6022 = (void*)((void*)List_TrStr_new()); void* _cfo_t6022 = (void*)(f->thr_made); f->thr_made = (List_TrStr*)_cfn_t6022; _tr_ar_coll(_cfo_t6022, ({ static const _TrDropDesc _tdd_t6021 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6021; })); }
#line 106 "src/racecheck.tr"
    { void* _cfn_t6024 = (void*)((void*)List_i64_new()); void* _cfo_t6024 = (void*)(f->thr_line); f->thr_line = (List_i64*)_cfn_t6024; _tr_ar_coll(_cfo_t6024, ({ static const _TrDropDesc _tdd_t6023 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6023; })); }
#line 107 "src/racecheck.tr"
    { void* _cfn_t6026 = (void*)((void*)List_TrStr_new()); void* _cfo_t6026 = (void*)(f->pairs_a); f->pairs_a = (List_TrStr*)_cfn_t6026; _tr_ar_coll(_cfo_t6026, ({ static const _TrDropDesc _tdd_t6025 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6025; })); }
#line 108 "src/racecheck.tr"
    { void* _cfn_t6028 = (void*)((void*)List_TrStr_new()); void* _cfo_t6028 = (void*)(f->pairs_b); f->pairs_b = (List_TrStr*)_cfn_t6028; _tr_ar_coll(_cfo_t6028, ({ static const _TrDropDesc _tdd_t6027 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6027; })); }
#line 109 "src/racecheck.tr"
    { void* _cfn_t6030 = (void*)((void*)List_TrStr_new()); void* _cfo_t6030 = (void*)(f->touched); f->touched = (List_TrStr*)_cfn_t6030; _tr_ar_coll(_cfo_t6030, ({ static const _TrDropDesc _tdd_t6029 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6029; })); }
#line 110 "src/racecheck.tr"
    { void* _cfn_t6032 = (void*)((void*)List_bool_new()); void* _cfo_t6032 = (void*)(f->touched_w); f->touched_w = (List_bool*)_cfn_t6032; _tr_ar_coll(_cfo_t6032, ({ static const _TrDropDesc _tdd_t6031 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6031; })); }
#line 111 "src/racecheck.tr"
    { void* _cfn_t6034 = (void*)((void*)List_bool_new()); void* _cfo_t6034 = (void*)(f->touched_after); f->touched_after = (List_bool*)_cfn_t6034; _tr_ar_coll(_cfo_t6034, ({ static const _TrDropDesc _tdd_t6033 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6033; })); }
#line 112 "src/racecheck.tr"
    { void* _cfn_t6036 = (void*)((void*)List_i64_new()); void* _cfo_t6036 = (void*)(f->touched_line); f->touched_line = (List_i64*)_cfn_t6036; _tr_ar_coll(_cfo_t6036, ({ static const _TrDropDesc _tdd_t6035 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6035; })); }
#line 113 "src/racecheck.tr"
    { void* _cfn_t6038 = (void*)((void*)List_TrStr_new()); void* _cfo_t6038 = (void*)(f->calls); f->calls = (List_TrStr*)_cfn_t6038; _tr_ar_coll(_cfo_t6038, ({ static const _TrDropDesc _tdd_t6037 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6037; })); }
#line 114 "src/racecheck.tr"
    { void* _cfn_t6040 = (void*)((void*)List_TrStr_new()); void* _cfo_t6040 = (void*)(f->vcalls); f->vcalls = (List_TrStr*)_cfn_t6040; _tr_ar_coll(_cfo_t6040, ({ static const _TrDropDesc _tdd_t6039 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6039; })); }
#line 115 "src/racecheck.tr"
    { void* _cfn_t6043 = (void*)((void*)List_ptr_new()); void* _cfo_t6043 = (void*)(f->sites); f->sites = (List_ptr*)_cfn_t6043; _tr_ar_coll(_cfo_t6043, ({ static const _TrDropDesc _tdd_t6041 = {_TR_DK_OBJ, 0, _trdrop_RcSite}; static const _TrDropDesc _tdd_t6042 = {_TR_DK_LIST_PTR, &_tdd_t6041, 0}; &_tdd_t6042; })); }
#line 116 "src/racecheck.tr"
    { void* _cfn_t6045 = (void*)((void*)List_TrStr_new()); void* _cfo_t6045 = (void*)(f->closures); f->closures = (List_TrStr*)_cfn_t6045; _tr_ar_coll(_cfo_t6045, ({ static const _TrDropDesc _tdd_t6044 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6044; })); }
#line 117 "src/racecheck.tr"
    { void* _cfn_t6047 = (void*)((void*)List_TrStr_new()); void* _cfo_t6047 = (void*)(f->shvars); f->shvars = (List_TrStr*)_cfn_t6047; _tr_ar_coll(_cfo_t6047, ({ static const _TrDropDesc _tdd_t6046 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6046; })); }
#line 118 "src/racecheck.tr"
    { void* _cfn_t6049 = (void*)((void*)List_TrStr_new()); void* _cfo_t6049 = (void*)(f->wroot); f->wroot = (List_TrStr*)_cfn_t6049; _tr_ar_coll(_cfo_t6049, ({ static const _TrDropDesc _tdd_t6048 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6048; })); }
#line 119 "src/racecheck.tr"
    { void* _cfn_t6051 = (void*)((void*)List_TrStr_new()); void* _cfo_t6051 = (void*)(f->wprop); f->wprop = (List_TrStr*)_cfn_t6051; _tr_ar_coll(_cfo_t6051, ({ static const _TrDropDesc _tdd_t6050 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6050; })); }
#line 120 "src/racecheck.tr"
    { void* _cfn_t6053 = (void*)((void*)List_TrStr_new()); void* _cfo_t6053 = (void*)(f->mcrecv); f->mcrecv = (List_TrStr*)_cfn_t6053; _tr_ar_coll(_cfo_t6053, ({ static const _TrDropDesc _tdd_t6052 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6052; })); }
#line 121 "src/racecheck.tr"
    { void* _cfn_t6055 = (void*)((void*)List_TrStr_new()); void* _cfo_t6055 = (void*)(f->mcname); f->mcname = (List_TrStr*)_cfn_t6055; _tr_ar_coll(_cfo_t6055, ({ static const _TrDropDesc _tdd_t6054 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6054; })); }
#line 122 "src/racecheck.tr"
    { void* _cfn_t6057 = (void*)((void*)List_TrStr_new()); void* _cfo_t6057 = (void*)(f->msgs); f->msgs = (List_TrStr*)_cfn_t6057; _tr_ar_coll(_cfo_t6057, ({ static const _TrDropDesc _tdd_t6056 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6056; })); }
#line 123 "src/racecheck.tr"
    f->awaits = 0LL;
#line 124 "src/racecheck.tr"
    return f;
}

__attribute__((hot)) bool _rc_sync_ty(TrStr n) {
#line 150 "src/racecheck.tr"
    return (((((((((((((((_tr_str_eqv((n), (_tr_str_lit_len("Atomic", 6LL))) || _tr_str_eqv((n), (_tr_str_lit_len("Mutex", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("RwLock", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Chan", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("ThreadLocal", 11LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Thread", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("ThreadPool", 10LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("AsyncPool", 9LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Shared", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Weak", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("WaitGroup", 9LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Semaphore", 9LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Once", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Barrier", 7LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Condvar", 7LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Channel", 7LL))));
}

__attribute__((hot)) bool _rc_mut_method(TrStr m) {
#line 153 "src/racecheck.tr"
    return (((((((((((((((((_tr_str_eqv((m), (_tr_str_lit_len("push", 4LL))) || _tr_str_eqv((m), (_tr_str_lit_len("pop", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("insert", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("remove", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("clear", 5LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("append", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("extend", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("set", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("add", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("put", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("sort", 4LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("reverse", 7LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("update", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("delete", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("push_back", 9LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("pop_back", 8LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("truncate", 8LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("swap", 4LL))));
}

__attribute__((hot)) bool _rc_idx_has(List_i64* v, long long x) {
#line 156 "src/racecheck.tr"
    long long i = 0LL;
#line 157 "src/racecheck.tr"
    while ((i < v->len)) {
#line 158 "src/racecheck.tr"
        if ((List_i64_get(v, i) == x)) {
#line 158 "src/racecheck.tr"
            return true;
        }
#line 159 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 160 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) bool _rc_has(List_TrStr* v, TrStr s) {
#line 163 "src/racecheck.tr"
    long long i = 0LL;
#line 164 "src/racecheck.tr"
    while ((i < v->len)) {
#line 165 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6058 = (List_TrStr_get(v, i)); TrStr _cmpb_t6059 = (s); _Bool _cmpr_t6060 = _tr_str_eqv(_cmpa_t6058, _cmpb_t6059); _tr_str_release(_cmpa_t6058); _cmpr_t6060; })) {
#line 165 "src/racecheck.tr"
            return true;
        }
#line 166 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 167 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) bool _rc_nul(Expr* p) {
#line 170 "src/racecheck.tr"
    return (((unsigned long long)(p)) == ((unsigned long long)(0LL)));
}

__attribute__((hot)) TrStr _rc_root(Expr* e) {
#line 174 "src/racecheck.tr"
    if (_rc_nul(e)) {
#line 174 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 175 "src/racecheck.tr"
    __auto_type _t6061 = (*e);
    if (_t6061.tag == Expr_EIdent) {
        __auto_type n = _t6061.data.EIdent.name;
        TrStr _trret795 = _tr_str_retain(n);
        return _trret795;
    } else if (_t6061.tag == Expr_EPropAccess) {
        __auto_type o = _t6061.data.EPropAccess.obj;
        return _rc_root(o);
    } else if (_t6061.tag == Expr_EIndex) {
        __auto_type o = _t6061.data.EIndex.obj;
        return _rc_root(o);
    } else if (1) {
        __auto_type _ = _t6061;
        return _tr_str_lit_len("", 0LL);
    }
#line 180 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr _rc_first_prop(Expr* e) {
#line 184 "src/racecheck.tr"
    if (_rc_nul(e)) {
#line 184 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 185 "src/racecheck.tr"
    __auto_type _t6062 = (*e);
    if (_t6062.tag == Expr_EPropAccess) {
        __auto_type o = _t6062.data.EPropAccess.obj;
__auto_type p = _t6062.data.EPropAccess.prop;
#line 187 "src/racecheck.tr"
        if ((!_rc_nul(o))) {
#line 188 "src/racecheck.tr"
            __auto_type _t6063 = (*o);
            if (_t6063.tag == Expr_EIdent) {
                __auto_type _ = _t6063.data.EIdent.name;
                TrStr _trret796 = _tr_str_retain(p);
                return _trret796;
            } else if (1) {
                __auto_type _ = _t6063;
                /* pass */
            }
        }
#line 191 "src/racecheck.tr"
        TrStr _trret797 = _rc_first_prop(o);
        return _trret797;
    } else if (_t6062.tag == Expr_EIndex) {
        __auto_type o = _t6062.data.EIndex.obj;
        return _rc_first_prop(o);
    } else if (1) {
        __auto_type _ = _t6062;
        return _tr_str_lit_len("", 0LL);
    }
#line 194 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr _rc_ctor_name(Expr* v) {
#line 198 "src/racecheck.tr"
    if (_rc_nul(v)) {
#line 198 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 199 "src/racecheck.tr"
    __auto_type _t6064 = (*v);
    if (_t6064.tag == Expr_EMethodCall) {
        __auto_type o = _t6064.data.EMethodCall.obj;
        return _rc_root(o);
    } else if (_t6064.tag == Expr_ECall) {
        __auto_type c = _t6064.data.ECall.callee;
        return _rc_root(c);
    } else if (1) {
        __auto_type _ = _t6064;
        return _tr_str_lit_len("", 0LL);
    }
#line 203 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr _rc_ctor_arg(Expr* v) {
#line 207 "src/racecheck.tr"
    if (_rc_nul(v)) {
#line 207 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 208 "src/racecheck.tr"
    __auto_type _t6065 = (*v);
    if (_t6065.tag == Expr_EMethodCall) {
        __auto_type o = _t6065.data.EMethodCall.obj;
__auto_type margs = _t6065.data.EMethodCall.args;
#line 210 "src/racecheck.tr"
        if ((!_rc_nul(o))) {
#line 211 "src/racecheck.tr"
            __auto_type _t6066 = (*o);
            if (_t6066.tag == Expr_EIndex) {
                __auto_type ix = _t6066.data.EIndex._tr_v_index;
#line 213 "src/racecheck.tr"
                if ((!_rc_nul(ix))) {
#line 214 "src/racecheck.tr"
                    __auto_type _t6067 = (*ix);
                    if (_t6067.tag == Expr_EIdent) {
                        __auto_type an = _t6067.data.EIdent.name;
                        TrStr _trret798 = _tr_str_retain(an);
                        return _trret798;
                    } else if (1) {
                        __auto_type _ = _t6067;
                        return _tr_str_lit_len("", 0LL);
                    }
                }
            } else if (_t6066.tag == Expr_EIdent) {
                __auto_type on = _t6066.data.EIdent.name;
#line 219 "src/racecheck.tr"
                if ((_tr_str_eqv((on), (_tr_str_lit_len("Mutex", 5LL))) || _tr_str_eqv((on), (_tr_str_lit_len("RwLock", 6LL))))) {
#line 220 "src/racecheck.tr"
                    if (((margs->len > 0LL) && (!_rc_nul(((Expr*)List_ptr_get(margs, 0LL)))))) {
#line 221 "src/racecheck.tr"
                        __auto_type _t6068 = (*((Expr*)List_ptr_get(margs, 0LL)));
                        if (_t6068.tag == Expr_ECall) {
                            __auto_type pc = _t6068.data.ECall.callee;
#line 223 "src/racecheck.tr"
                            if ((!_rc_nul(pc))) {
#line 224 "src/racecheck.tr"
                                __auto_type _t6069 = (*pc);
                                if (_t6069.tag == Expr_EIdent) {
                                    __auto_type pcn = _t6069.data.EIdent.name;
                                    TrStr _trret799 = _tr_str_retain(pcn);
                                    return _trret799;
                                } else if (1) {
                                    __auto_type _ = _t6069;
                                    return _tr_str_lit_len("", 0LL);
                                }
                            }
                        } else if (_t6068.tag == Expr_EList) {
                            __auto_type _ = _t6068.data.EList.items;
                            return _tr_str_lit_len("List", 4LL);
                        } else if (_t6068.tag == Expr_EDict) {
                            return _tr_str_lit_len("Dict", 4LL);
                        } else if (1) {
                            __auto_type _ = _t6068;
                            return _tr_str_lit_len("", 0LL);
                        }
                    }
                }
            } else if (1) {
                __auto_type _ = _t6066;
                return _tr_str_lit_len("", 0LL);
            }
        }
    } else if (1) {
        __auto_type _ = _t6065;
        return _tr_str_lit_len("", 0LL);
    }
#line 232 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) long long _rc_dot(TrStr n) {
#line 235 "src/racecheck.tr"
    long long i = 0LL;
#line 236 "src/racecheck.tr"
    while ((i < _tr_str_lenv((n)))) {
#line 237 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6070 = (_tr_str_slicev((n), i, (i + 1LL))); TrStr _cmpb_t6071 = (_tr_str_lit_len(".", 1LL)); _Bool _cmpr_t6072 = _tr_str_eqv(_cmpa_t6070, _cmpb_t6071); _tr_str_release(_cmpa_t6070); _cmpr_t6072; })) {
#line 237 "src/racecheck.tr"
            return i;
        }
#line 238 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 239 "src/racecheck.tr"
    return (0LL - 1LL);
}

__attribute__((hot)) bool _rc_is_thread_spawn(Expr* v) {
#line 242 "src/racecheck.tr"
    if (_rc_nul(v)) {
#line 242 "src/racecheck.tr"
        return false;
    }
#line 243 "src/racecheck.tr"
    __auto_type _t6073 = (*v);
    if (_t6073.tag == Expr_EMethodCall) {
        __auto_type o = _t6073.data.EMethodCall.obj;
__auto_type m = _t6073.data.EMethodCall.method;
#line 245 "src/racecheck.tr"
        if ((_tr_str_eqv((m), (_tr_str_lit_len("spawn", 5LL))) && ({ TrStr _cmpa_t6074 = (_rc_root(o)); TrStr _cmpb_t6075 = (_tr_str_lit_len("Thread", 6LL)); _Bool _cmpr_t6076 = _tr_str_eqv(_cmpa_t6074, _cmpb_t6075); _tr_str_release(_cmpa_t6074); _cmpr_t6076; }))) {
#line 245 "src/racecheck.tr"
            return true;
        }
    } else if (1) {
        __auto_type _ = _t6073;
        /* pass */
    }
#line 247 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) bool _rc_is_lambda(Expr* v) {
#line 250 "src/racecheck.tr"
    if (_rc_nul(v)) {
#line 250 "src/racecheck.tr"
        return false;
    }
#line 251 "src/racecheck.tr"
    __auto_type _t6077 = (*v);
    if (_t6077.tag == Expr_EClosure) {
        return true;
    } else if (1) {
        __auto_type _ = _t6077;
        return false;
    }
#line 254 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) bool _rc_path_lib(TrStr p) {
#line 1558 "src/racecheck.tr"
    return ((((_tr_str_starts_withv((p), (_tr_str_lit_len("std/", 4LL))) || _tr_str_starts_withv((p), (_tr_str_lit_len("std\\", 4LL)))) || _tr_str_containsv((p), (_tr_str_lit_len("/std/", 5LL)))) || _tr_str_containsv((p), (_tr_str_lit_len("\\std\\", 5LL)))) || _tr_str_containsv((p), (_tr_str_lit_len("/std\\", 5LL))));
}

__attribute__((hot)) bool _rc_ifaces_sendable(ClassDef* c) {
#line 1561 "src/racecheck.tr"
    long long i = 0LL;
#line 1562 "src/racecheck.tr"
    while ((i < c->iface_names->len)) {
#line 1563 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6078 = (List_TrStr_get(c->iface_names, i)); TrStr _cmpb_t6079 = (_tr_str_lit_len("Sendable", 8LL)); _Bool _cmpr_t6080 = _tr_str_eqv(_cmpa_t6078, _cmpb_t6079); _tr_str_release(_cmpa_t6078); _cmpr_t6080; })) {
#line 1563 "src/racecheck.tr"
            return true;
        }
#line 1564 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1565 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) List_TrStr* check_data_races(Program* prog, List_TrStr* decl_files, TrStr input_path, bool strict) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1568 "src/racecheck.tr"
    RcCk* ck = ((RcCk*)_tr_obj_alloc(sizeof(RcCk)));
#line 1569 "src/racecheck.tr"
    ck->strict = strict;
#line 1570 "src/racecheck.tr"
    { void* _cfn_t6082 = (void*)(_tr_dict_new(8LL)); void* _cfo_t6082 = (void*)(ck->held_for); ck->held_for = (TrMap*)_cfn_t6082; _tr_ar_coll(_cfo_t6082, ({ static const _TrDropDesc _tdd_t6081 = {_TR_DK_DICT, 0, 0}; &_tdd_t6081; })); }
#line 1571 "src/racecheck.tr"
    { void* _cfn_t6085 = (void*)((void*)List_ptr_new()); void* _cfo_t6085 = (void*)(ck->fns); ck->fns = (List_ptr*)_cfn_t6085; _tr_ar_coll(_cfo_t6085, ({ static const _TrDropDesc _tdd_t6083 = {_TR_DK_OBJ, 0, _trdrop_RcFn}; static const _TrDropDesc _tdd_t6084 = {_TR_DK_LIST_PTR, &_tdd_t6083, 0}; &_tdd_t6084; })); }
#line 1572 "src/racecheck.tr"
    { void* _cfn_t6088 = (void*)((void*)List_ptr_new()); void* _cfo_t6088 = (void*)(ck->classes); ck->classes = (List_ptr*)_cfn_t6088; _tr_ar_coll(_cfo_t6088, ({ static const _TrDropDesc _tdd_t6086 = {_TR_DK_OBJ, 0, _trdrop_ClassDef}; static const _TrDropDesc _tdd_t6087 = {_TR_DK_LIST_PTR, &_tdd_t6086, 0}; &_tdd_t6087; })); }
#line 1573 "src/racecheck.tr"
    { void* _cfn_t6090 = (void*)((void*)List_bool_new()); void* _cfo_t6090 = (void*)(ck->class_lib); ck->class_lib = (List_bool*)_cfn_t6090; _tr_ar_coll(_cfo_t6090, ({ static const _TrDropDesc _tdd_t6089 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6089; })); }
#line 1574 "src/racecheck.tr"
    { void* _cfn_t6092 = (void*)((void*)List_TrStr_new()); void* _cfo_t6092 = (void*)(ck->gnames); ck->gnames = (List_TrStr*)_cfn_t6092; _tr_ar_coll(_cfo_t6092, ({ static const _TrDropDesc _tdd_t6091 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6091; })); }
#line 1575 "src/racecheck.tr"
    { void* _cfn_t6094 = (void*)((void*)List_TrStr_new()); void* _cfo_t6094 = (void*)(ck->gfiles); ck->gfiles = (List_TrStr*)_cfn_t6094; _tr_ar_coll(_cfo_t6094, ({ static const _TrDropDesc _tdd_t6093 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6093; })); }
#line 1576 "src/racecheck.tr"
    { void* _cfn_t6096 = (void*)((void*)List_bool_new()); void* _cfo_t6096 = (void*)(ck->gsync); ck->gsync = (List_bool*)_cfn_t6096; _tr_ar_coll(_cfo_t6096, ({ static const _TrDropDesc _tdd_t6095 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6095; })); }
#line 1577 "src/racecheck.tr"
    { void* _cfn_t6098 = (void*)((void*)List_TrStr_new()); void* _cfo_t6098 = (void*)(ck->gtn); ck->gtn = (List_TrStr*)_cfn_t6098; _tr_ar_coll(_cfo_t6098, ({ static const _TrDropDesc _tdd_t6097 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6097; })); }
#line 1578 "src/racecheck.tr"
    { void* _cfn_t6100 = (void*)((void*)List_TrStr_new()); void* _cfo_t6100 = (void*)(ck->msgs); ck->msgs = (List_TrStr*)_cfn_t6100; _tr_ar_coll(_cfo_t6100, ({ static const _TrDropDesc _tdd_t6099 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6099; })); }
#line 1579 "src/racecheck.tr"
    { void* _cfn_t6102 = (void*)((void*)List_TrStr_new()); void* _cfo_t6102 = (void*)(ck->rnote); ck->rnote = (List_TrStr*)_cfn_t6102; _tr_ar_coll(_cfo_t6102, ({ static const _TrDropDesc _tdd_t6101 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6101; })); }
#line 1580 "src/racecheck.tr"
    { void* _cfn_t6104 = (void*)((void*)List_i64_new()); void* _cfo_t6104 = (void*)(ck->vtaken); ck->vtaken = (List_i64*)_cfn_t6104; _tr_ar_coll(_cfo_t6104, ({ static const _TrDropDesc _tdd_t6103 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6103; })); }
#line 1581 "src/racecheck.tr"
    ck->vtaken_ok = false;
#line 1582 "src/racecheck.tr"
    { void* _cfn_t6106 = (void*)(_tr_dict_new(1LL)); void* _cfo_t6106 = (void*)(ck->fnmap); ck->fnmap = (TrMap*)_cfn_t6106; _tr_ar_coll(_cfo_t6106, ({ static const _TrDropDesc _tdd_t6105 = {_TR_DK_DICT, 0, 0}; &_tdd_t6105; })); }
#line 1583 "src/racecheck.tr"
    { void* _cfn_t6108 = (void*)((void*)List_TrStr_new()); void* _cfo_t6108 = (void*)(ck->top_idents); ck->top_idents = (List_TrStr*)_cfn_t6108; _tr_ar_coll(_cfo_t6108, ({ static const _TrDropDesc _tdd_t6107 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6107; })); }
#line 1584 "src/racecheck.tr"
    { void* _cfn_t6110 = (void*)(_tr_dict_new(1LL)); void* _cfo_t6110 = (void*)(ck->tparam); ck->tparam = (TrMap*)_cfn_t6110; _tr_ar_coll(_cfo_t6110, ({ static const _TrDropDesc _tdd_t6109 = {_TR_DK_DICT, 0, 0}; &_tdd_t6109; })); }
#line 1585 "src/racecheck.tr"
    { void* _cfn_t6112 = (void*)(_tr_dict_new(1LL)); void* _cfo_t6112 = (void*)(ck->fa_seen); ck->fa_seen = (TrMap*)_cfn_t6112; _tr_ar_coll(_cfo_t6112, ({ static const _TrDropDesc _tdd_t6111 = {_TR_DK_DICT, 0, 0}; &_tdd_t6111; })); }
#line 1586 "src/racecheck.tr"
    RcFn* _cltmp_t6113 = _rc_new_fn(_tr_str_lit_len("", 0LL), input_path, 0LL, true);
    _tr_obj_release(ck->cur, _trdrop_RcFn);
    ck->cur = _cltmp_t6113;
#line 1587 "src/racecheck.tr"
    RcFn* _cltmp_t6114 = _rc_new_fn(_tr_str_lit_len("", 0LL), input_path, 0LL, true);
    _tr_obj_release(ck->cur, _trdrop_RcFn);
    ck->cur = _cltmp_t6114;
#line 1588 "src/racecheck.tr"
    long long i = 0LL;
#line 1589 "src/racecheck.tr"
    while ((i < prog->decls->len)) {
#line 1590 "src/racecheck.tr"
        TrStr dfc = _tr_str_retain(input_path);
#line 1591 "src/racecheck.tr"
        if ((decl_files->len == prog->decls->len)) {
#line 1591 "src/racecheck.tr"
            TrStr _strtmp_t6115 = List_TrStr_get(decl_files, i);
            _tr_str_release(dfc);
            dfc = _strtmp_t6115;
        }
#line 1592 "src/racecheck.tr"
        __auto_type _t6116 = (*((Decl*)List_ptr_get(prog->decls, i)));
        if (_t6116.tag == Decl_DClass) {
            __auto_type c = _t6116.data.DClass.cls;
#line 1594 "src/racecheck.tr"
            List_ptr_append(ck->classes, _tr_obj_retain(c));
#line 1595 "src/racecheck.tr"
            ({ __auto_type _ord_t6117 = (_rc_path_lib(dfc)); List_bool_append(ck->class_lib, _ord_t6117); });
#line 1596 "src/racecheck.tr"
            if ((!_rc_path_lib(dfc))) {
#line 1597 "src/racecheck.tr"
                long long fq = 0LL;
#line 1598 "src/racecheck.tr"
                while ((fq < c->fields->len)) {
#line 1599 "src/racecheck.tr"
                    ({ __auto_type _ord_t6118 = (((FieldDef*)List_ptr_get(c->fields, fq))->ty); __auto_type _ord_t6119 = (c->line); RcCk_ty_check(ck, _ord_t6118, dfc, _ord_t6119); });
#line 1600 "src/racecheck.tr"
                    fq = (fq + 1LL);
                }
            }
        } else if (_t6116.tag == Decl_DActor) {
            __auto_type c2 = _t6116.data.DActor.cls;
#line 1602 "src/racecheck.tr"
            List_ptr_append(ck->classes, _tr_obj_retain(c2));
#line 1603 "src/racecheck.tr"
            ({ __auto_type _ord_t6120 = (_rc_path_lib(dfc)); List_bool_append(ck->class_lib, _ord_t6120); });
        } else if (1) {
            __auto_type _ = _t6116;
            /* pass */
        }
#line 1605 "src/racecheck.tr"
        i = (i + 1LL);
        _tr_str_release(dfc);
    }
#line 1606 "src/racecheck.tr"
    i = 0LL;
#line 1607 "src/racecheck.tr"
    while ((i < prog->decls->len)) {
#line 1608 "src/racecheck.tr"
        TrStr df = _tr_str_retain(input_path);
#line 1609 "src/racecheck.tr"
        if ((decl_files->len == prog->decls->len)) {
#line 1609 "src/racecheck.tr"
            TrStr _strtmp_t6121 = List_TrStr_get(decl_files, i);
            _tr_str_release(df);
            df = _strtmp_t6121;
        }
#line 1610 "src/racecheck.tr"
        bool lib = _rc_path_lib(df);
#line 1611 "src/racecheck.tr"
        __auto_type _t6122 = (*((Decl*)List_ptr_get(prog->decls, i)));
        if (_t6122.tag == Decl_DTopLevelStmt) {
            __auto_type sp = _t6122.data.DTopLevelStmt.stmt;
#line 1613 "src/racecheck.tr"
            if ((!lib)) {
#line 1615 "src/racecheck.tr"
                RcFn* tsv = _tr_obj_retain(ck->cur);
#line 1616 "src/racecheck.tr"
                RcFn* tmpf = _rc_new_fn(_tr_str_lit_len("", 0LL), df, 0LL, true);
#line 1617 "src/racecheck.tr"
                RcFn* _cltmp_t6123 = _tr_obj_retain(tmpf);
                _tr_obj_release(ck->cur, _trdrop_RcFn);
                ck->cur = _cltmp_t6123;
#line 1618 "src/racecheck.tr"
                RcCk_stmt(ck, sp);
#line 1619 "src/racecheck.tr"
                RcFn* _cltmp_t6124 = _tr_obj_retain(tsv);
                _tr_obj_release(ck->cur, _trdrop_RcFn);
                ck->cur = _cltmp_t6124;
#line 1620 "src/racecheck.tr"
                long long tk = 0LL;
#line 1621 "src/racecheck.tr"
                while ((tk < tmpf->idents->len)) {
#line 1622 "src/racecheck.tr"
                    ({ TrStr _ord_t6125 = (List_TrStr_get(tmpf->idents, tk)); List_TrStr_append(ck->top_idents, _ord_t6125); _tr_str_release(_ord_t6125); });
#line 1623 "src/racecheck.tr"
                    tk = (tk + 1LL);
                }
            }
#line 1624 "src/racecheck.tr"
            __auto_type _t6126 = (*sp);
            if (_t6126.tag == Stmt_SLet) {
                __auto_type name = _t6126.data.SLet.name;
__auto_type is_mut = _t6126.data.SLet.is_mut;
__auto_type is_const = _t6126.data.SLet.is_const;
__auto_type ty = _t6126.data.SLet.ty;
__auto_type v = _t6126.data.SLet.val;
#line 1626 "src/racecheck.tr"
                if ((!lib)) {
#line 1626 "src/racecheck.tr"
                    RcCk_add_global(ck, name, is_mut, is_const, ty, v, df);
                }
            } else if (_t6126.tag == Stmt_SAssign) {
                __auto_type tg = _t6126.data.SAssign.target;
__auto_type v3 = _t6126.data.SAssign.val;
#line 1629 "src/racecheck.tr"
                if (((!lib) && (!_rc_nul(tg)))) {
#line 1630 "src/racecheck.tr"
                    __auto_type _t6127 = (*tg);
                    if (_t6127.tag == Expr_EIdent) {
                        __auto_type gn = _t6127.data.EIdent.name;
                        RcCk_add_global(ck, gn, false, false, (AstType**)(0LL), v3, df);
                    } else if (1) {
                        __auto_type _ = _t6127;
                        /* pass */
                    }
                }
            } else if (1) {
                __auto_type _ = _t6126;
                /* pass */
            }
        } else if (1) {
            __auto_type _ = _t6122;
            /* pass */
        }
#line 1635 "src/racecheck.tr"
        i = (i + 1LL);
        _tr_str_release(df);
    }
#line 1636 "src/racecheck.tr"
    i = 0LL;
#line 1637 "src/racecheck.tr"
    while ((i < prog->decls->len)) {
#line 1638 "src/racecheck.tr"
        TrStr df2 = _tr_str_retain(input_path);
#line 1639 "src/racecheck.tr"
        if ((decl_files->len == prog->decls->len)) {
#line 1639 "src/racecheck.tr"
            TrStr _strtmp_t6128 = List_TrStr_get(decl_files, i);
            _tr_str_release(df2);
            df2 = _strtmp_t6128;
        }
#line 1640 "src/racecheck.tr"
        bool lib2 = _rc_path_lib(df2);
#line 1641 "src/racecheck.tr"
        __auto_type _t6129 = (*((Decl*)List_ptr_get(prog->decls, i)));
        if (_t6129.tag == Decl_DFunction) {
            __auto_type f = _t6129.data.DFunction.func;
            RcCk_add_fn(ck, f, df2, lib2);
        } else if (_t6129.tag == Decl_DClass) {
            __auto_type c3 = _t6129.data.DClass.cls;
#line 1644 "src/racecheck.tr"
            long long mi = 0LL;
#line 1645 "src/racecheck.tr"
            while ((mi < c3->methods->len)) {
#line 1646 "src/racecheck.tr"
                ({ __auto_type _ord_t6130 = (((FunctionDef*)List_ptr_get(c3->methods, mi))); __auto_type _ord_t6131 = (c3->name); RcCk_add_method(ck, _ord_t6130, _ord_t6131, df2, lib2); });
#line 1647 "src/racecheck.tr"
                mi = (mi + 1LL);
            }
        } else if (_t6129.tag == Decl_DActor) {
            __auto_type c4 = _t6129.data.DActor.cls;
#line 1649 "src/racecheck.tr"
            long long mi2 = 0LL;
#line 1650 "src/racecheck.tr"
            while ((mi2 < c4->methods->len)) {
#line 1651 "src/racecheck.tr"
                ({ __auto_type _ord_t6132 = (((FunctionDef*)List_ptr_get(c4->methods, mi2))); __auto_type _ord_t6133 = (c4->name); RcCk_add_method(ck, _ord_t6132, _ord_t6133, df2, lib2); });
#line 1652 "src/racecheck.tr"
                mi2 = (mi2 + 1LL);
            }
        } else if (_t6129.tag == Decl_DExtend) {
            __auto_type tgt = _t6129.data.DExtend.target;
__auto_type methods = _t6129.data.DExtend.methods;
#line 1654 "src/racecheck.tr"
            long long mi3 = 0LL;
#line 1655 "src/racecheck.tr"
            while ((mi3 < methods->len)) {
#line 1656 "src/racecheck.tr"
                RcCk_add_method(ck, ((FunctionDef*)List_ptr_get(methods, mi3)), tgt, df2, lib2);
#line 1657 "src/racecheck.tr"
                mi3 = (mi3 + 1LL);
            }
        } else if (1) {
            __auto_type _ = _t6129;
            /* pass */
        }
#line 1659 "src/racecheck.tr"
        i = (i + 1LL);
        _tr_str_release(df2);
    }
#line 1660 "src/racecheck.tr"
    i = 0LL;
#line 1661 "src/racecheck.tr"
    while ((i < ck->fns->len)) {
#line 1662 "src/racecheck.tr"
        RcFn* f = ((RcFn*)List_ptr_get(ck->fns, i));
#line 1663 "src/racecheck.tr"
        if ((!f->is_lib)) {
#line 1664 "src/racecheck.tr"
            long long mj = 0LL;
#line 1665 "src/racecheck.tr"
            while ((mj < f->msgs->len)) {
#line 1666 "src/racecheck.tr"
                ({ TrStr _ord_t6134 = (List_TrStr_get(f->msgs, mj)); List_TrStr_append(ck->msgs, _ord_t6134); _tr_str_release(_ord_t6134); });
#line 1667 "src/racecheck.tr"
                mj = (mj + 1LL);
            }
#line 1668 "src/racecheck.tr"
            long long sj = 0LL;
#line 1669 "src/racecheck.tr"
            while ((sj < f->sites->len)) {
#line 1670 "src/racecheck.tr"
                RcCk_analyze_site(ck, f, ((RcSite*)List_ptr_get(f->sites, sj)));
#line 1671 "src/racecheck.tr"
                sj = (sj + 1LL);
            }
        }
#line 1672 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1673 "src/racecheck.tr"
    RcCk_thread_params(ck);
#line 1674 "src/racecheck.tr"
    RcCk_check_thread_fn_args(ck);
#line 1676 "src/racecheck.tr"
    long long pi = 0LL;
#line 1677 "src/racecheck.tr"
    while ((pi < ck->fns->len)) {
#line 1678 "src/racecheck.tr"
        RcFn* pf = ((RcFn*)List_ptr_get(ck->fns, pi));
#line 1679 "src/racecheck.tr"
        long long pk = 0LL;
#line 1680 "src/racecheck.tr"
        while ((pk < pf->pairs_a->len)) {
#line 1681 "src/racecheck.tr"
            long long qi = (pi + 1LL);
#line 1682 "src/racecheck.tr"
            while ((qi < ck->fns->len)) {
#line 1683 "src/racecheck.tr"
                RcFn* qf = ((RcFn*)List_ptr_get(ck->fns, qi));
#line 1684 "src/racecheck.tr"
                long long qk = 0LL;
#line 1685 "src/racecheck.tr"
                while ((qk < qf->pairs_a->len)) {
#line 1686 "src/racecheck.tr"
                    if ((((({ __auto_type _ord_t6135 = (List_TrStr_get(qf->pairs_a, qk)); __auto_type _wr = (({ TrStr _cmpa_t6136 = (_ord_t6135); TrStr _cmpb_t6137 = (List_TrStr_get(pf->pairs_b, pk)); _Bool _cmpr_t6138 = _tr_str_eqv(_cmpa_t6136, _cmpb_t6137); _tr_str_release(_cmpa_t6136); _tr_str_release(_cmpb_t6137); _cmpr_t6138; })); _wr; }) && ({ __auto_type _ord_t6139 = (List_TrStr_get(qf->pairs_b, qk)); __auto_type _wr = (({ TrStr _cmpa_t6140 = (_ord_t6139); TrStr _cmpb_t6141 = (List_TrStr_get(pf->pairs_a, pk)); _Bool _cmpr_t6142 = _tr_str_eqv(_cmpa_t6140, _cmpb_t6141); _tr_str_release(_cmpa_t6140); _tr_str_release(_cmpb_t6141); _cmpr_t6142; })); _wr; })) && (!_tr_str_starts_withv((List_TrStr_get(pf->pairs_a, pk)), (_tr_str_lit_len("@", 1LL))))) && (!_tr_str_starts_withv((List_TrStr_get(pf->pairs_b, pk)), (_tr_str_lit_len("@", 1LL)))))) {
#line 1690 "src/racecheck.tr"
                        TrStr inv_pre = _tr_str_lit_len("W|", 2LL);
#line 1691 "src/racecheck.tr"
                        if ((({ TrStr _apt_t6143 = _tr_str_retain(pf->name); __auto_type _wr = (_rc_spawned(ck, _apt_t6143)); _tr_str_release(_apt_t6143); _wr; }) && ({ TrStr _apt_t6144 = _tr_str_retain(qf->name); __auto_type _wr = (_rc_spawned(ck, _apt_t6144)); _tr_str_release(_apt_t6144); _wr; }))) {
#line 1691 "src/racecheck.tr"
                            TrStr _strtmp_t6145 = _tr_str_lit_len("", 0LL);
                            _tr_str_release(inv_pre);
                            inv_pre = _strtmp_t6145;
                        }
#line 1692 "src/racecheck.tr"
                        ({ __auto_type _ord_t6146 = (({ TrStr _tr_cl = (_tr_strx_concatv((inv_pre), (pf->file))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6147 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6146); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pf->line)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [T-9] lock-order inversion: '", 31LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6148 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6147); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (pf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' locks '", 9LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6149 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6148); TrStr _tr_cr = (List_TrStr_get(pf->pairs_a, pk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' then '", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6150 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6149); TrStr _tr_cr = (List_TrStr_get(pf->pairs_b, pk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', but '", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t6151 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6150); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (qf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' locks them in the opposite order: two threads running them can deadlock.\n      FIX: always acquire the mutexes in one global order.", 133LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(ck->msgs, _ord_t6151); _tr_str_release(_ord_t6151); });
                    }
#line 1693 "src/racecheck.tr"
                    qk = (qk + 1LL);
                }
#line 1694 "src/racecheck.tr"
                qi = (qi + 1LL);
            }
#line 1695 "src/racecheck.tr"
            pk = (pk + 1LL);
        }
#line 1696 "src/racecheck.tr"
        pi = (pi + 1LL);
    }
#line 1697 "src/racecheck.tr"
    _rc_param_lock_order(ck);
#line 1698 "src/racecheck.tr"
    return ck->msgs;
}

__attribute__((hot)) TrStr _rc_site_lock(RcCk* ck, RcFn* f, RcSite* s, TrStr key, long long off) {
#line 1703 "src/racecheck.tr"
    if ((!_tr_str_starts_withv((key), (_tr_str_lit_len("@", 1LL))))) {
#line 1703 "src/racecheck.tr"
        return _tr_str_retain(key);
    }
#line 1704 "src/racecheck.tr"
    long long idx = (_tr_str_to_int(_tr_strz(_tr_str_slicev((key), 1LL, _tr_str_lenv((key))))) - off);
#line 1705 "src/racecheck.tr"
    if ((((idx < 0LL) || (idx >= s->args->len)) || _rc_nul(((Expr*)List_ptr_get(s->args, idx))))) {
#line 1705 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 1706 "src/racecheck.tr"
    __auto_type _t6152 = (*((Expr*)List_ptr_get(s->args, idx)));
    if (_t6152.tag == Expr_EIdent) {
        __auto_type an = _t6152.data.EIdent.name;
#line 1708 "src/racecheck.tr"
        if ((_rc_has(f->locals, an) || _rc_has(f->params, an))) {
#line 1708 "src/racecheck.tr"
            TrStr _trret807 = ({ TrStr _tr_cl = (_tr_strx_concatv((f->name), (_tr_str_lit_len("::", 2LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (an)); _tr_str_release(_tr_cl); _tr_cres; });
            return _trret807;
        }
#line 1709 "src/racecheck.tr"
        TrStr _trret808 = _tr_str_retain(an);
        return _trret808;
    } else if (1) {
        __auto_type _ = _t6152;
        return _tr_str_lit_len("", 0LL);
    }
#line 1711 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr _rc_lock_show(TrStr n) {
#line 1714 "src/racecheck.tr"
    long long i = 0LL;
#line 1715 "src/racecheck.tr"
    while (((i + 1LL) < _tr_str_lenv((n)))) {
#line 1716 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6153 = (_tr_str_slicev((n), i, (i + 2LL))); TrStr _cmpb_t6154 = (_tr_str_lit_len("::", 2LL)); _Bool _cmpr_t6155 = _tr_str_eqv(_cmpa_t6153, _cmpb_t6154); _tr_str_release(_cmpa_t6153); _cmpr_t6155; })) {
#line 1716 "src/racecheck.tr"
            return _tr_str_slicev((n), (i + 2LL), _tr_str_lenv((n)));
        }
#line 1717 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1718 "src/racecheck.tr"
    return _tr_str_retain(n);
}

__attribute__((hot)) void _rc_param_lock_order(RcCk* ck) {
#line 1723 "src/racecheck.tr"
    List_TrStr* ea = (void*)List_TrStr_new();
#line 1724 "src/racecheck.tr"
    List_TrStr* eb = (void*)List_TrStr_new();
#line 1725 "src/racecheck.tr"
    List_bool* ep = (void*)List_bool_new();
#line 1726 "src/racecheck.tr"
    List_i64* esite = (void*)List_i64_new();
#line 1727 "src/racecheck.tr"
    List_bool* eloop = (void*)List_bool_new();
#line 1728 "src/racecheck.tr"
    List_TrStr* ewho = (void*)List_TrStr_new();
#line 1729 "src/racecheck.tr"
    List_TrStr* eloc = (void*)List_TrStr_new();
#line 1730 "src/racecheck.tr"
    long long sid = 0LL;
#line 1731 "src/racecheck.tr"
    long long fi = 0LL;
#line 1732 "src/racecheck.tr"
    while ((fi < ck->fns->len)) {
#line 1733 "src/racecheck.tr"
        RcFn* f = ((RcFn*)List_ptr_get(ck->fns, fi));
#line 1734 "src/racecheck.tr"
        if ((!f->is_lib)) {
#line 1735 "src/racecheck.tr"
            long long sj = 0LL;
#line 1736 "src/racecheck.tr"
            while ((sj < f->sites->len)) {
#line 1737 "src/racecheck.tr"
                RcSite* s = ((RcSite*)List_ptr_get(f->sites, sj));
#line 1738 "src/racecheck.tr"
                sid = (sid + 1LL);
#line 1739 "src/racecheck.tr"
                TrStr tname = _tr_str_retain(s->target);
#line 1740 "src/racecheck.tr"
                if ((!_tr_str_eqv((s->recv), (_tr_str_lit_len("", 0LL))))) {
#line 1741 "src/racecheck.tr"
                    TrStr cn = ({ TrStr _apt_t6156 = _tr_str_retain(s->recv); __auto_type _wr = (RcCk_lclass(ck, f, _apt_t6156)); _tr_str_release(_apt_t6156); _wr; });
#line 1742 "src/racecheck.tr"
                    TrStr _strtmp_t6157 = _tr_str_lit_len("", 0LL);
                    _tr_str_release(tname);
                    tname = _strtmp_t6157;
#line 1743 "src/racecheck.tr"
                    if ((!_tr_str_eqv((cn), (_tr_str_lit_len("", 0LL))))) {
#line 1743 "src/racecheck.tr"
                        TrStr _strtmp_t6158 = ({ TrStr _tr_cl = (_tr_strx_concatv((cn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->meth)); _tr_str_release(_tr_cl); _tr_cres; });
                        _tr_str_release(tname);
                        tname = _strtmp_t6158;
                    }
                }
#line 1744 "src/racecheck.tr"
                long long ti = (0LL - 1LL);
#line 1745 "src/racecheck.tr"
                if ((!_tr_str_eqv((tname), (_tr_str_lit_len("", 0LL))))) {
#line 1745 "src/racecheck.tr"
                    ti = RcCk_find_fn(ck, tname);
                }
#line 1746 "src/racecheck.tr"
                if ((ti >= 0LL)) {
#line 1747 "src/racecheck.tr"
                    RcFn* tf = ((RcFn*)List_ptr_get(ck->fns, ti));
#line 1748 "src/racecheck.tr"
                    long long off = 0LL;
#line 1749 "src/racecheck.tr"
                    if (((tf->params->len > 0LL) && ({ TrStr _cmpa_t6159 = (List_TrStr_get(tf->params, 0LL)); TrStr _cmpb_t6160 = (_tr_str_lit_len("self", 4LL)); _Bool _cmpr_t6161 = _tr_str_eqv(_cmpa_t6159, _cmpb_t6160); _tr_str_release(_cmpa_t6159); _cmpr_t6161; }))) {
#line 1749 "src/racecheck.tr"
                        off = 1LL;
                    }
#line 1750 "src/racecheck.tr"
                    long long pk = 0LL;
#line 1751 "src/racecheck.tr"
                    while ((pk < tf->pairs_a->len)) {
#line 1752 "src/racecheck.tr"
                        TrStr ka = List_TrStr_get(tf->pairs_a, pk);
#line 1753 "src/racecheck.tr"
                        TrStr kb = List_TrStr_get(tf->pairs_b, pk);
#line 1754 "src/racecheck.tr"
                        TrStr ca = _rc_site_lock(ck, f, s, ka, off);
#line 1755 "src/racecheck.tr"
                        TrStr cb = _rc_site_lock(ck, f, s, kb, off);
#line 1756 "src/racecheck.tr"
                        if ((((!_tr_str_eqv((ca), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((cb), (_tr_str_lit_len("", 0LL))))) && (!_tr_str_eqv((ca), (cb))))) {
#line 1757 "src/racecheck.tr"
                            List_TrStr_append(ea, ca);
#line 1758 "src/racecheck.tr"
                            List_TrStr_append(eb, cb);
#line 1759 "src/racecheck.tr"
                            List_bool_append(ep, (_tr_str_starts_withv((ka), (_tr_str_lit_len("@", 1LL))) || _tr_str_starts_withv((kb), (_tr_str_lit_len("@", 1LL)))));
#line 1760 "src/racecheck.tr"
                            List_i64_append(esite, sid);
#line 1761 "src/racecheck.tr"
                            List_bool_append(eloop, s->in_loop);
#line 1762 "src/racecheck.tr"
                            List_TrStr_append(ewho, tname);
#line 1763 "src/racecheck.tr"
                            ({ __auto_type _ord_t6162 = (_tr_strx_concatv((f->file), (_tr_str_lit_len(":", 1LL)))); TrStr _at_t6163 = (({ TrStr _tr_cl = (_ord_t6162); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s->line)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(eloc, _at_t6163); _tr_str_release(_at_t6163); });
                        }
#line 1764 "src/racecheck.tr"
                        pk = (pk + 1LL);
                        _tr_str_release(ka);
                        _tr_str_release(kb);
                        _tr_str_release(ca);
                        _tr_str_release(cb);
                    }
                }
#line 1765 "src/racecheck.tr"
                sj = (sj + 1LL);
                _tr_str_release(tname);
            }
        }
#line 1766 "src/racecheck.tr"
        fi = (fi + 1LL);
    }
#line 1767 "src/racecheck.tr"
    long long i = 0LL;
#line 1768 "src/racecheck.tr"
    while ((i < ea->len)) {
#line 1769 "src/racecheck.tr"
        long long j = (i + 1LL);
#line 1770 "src/racecheck.tr"
        while ((j < ea->len)) {
#line 1771 "src/racecheck.tr"
            if (((((List_bool_get(ep, i) || List_bool_get(ep, j)) && ({ __auto_type _ord_t6164 = (List_TrStr_get(ea, i)); __auto_type _wr = (({ TrStr _cmpa_t6165 = (_ord_t6164); TrStr _cmpb_t6166 = (List_TrStr_get(eb, j)); _Bool _cmpr_t6167 = _tr_str_eqv(_cmpa_t6165, _cmpb_t6166); _tr_str_release(_cmpa_t6165); _tr_str_release(_cmpb_t6166); _cmpr_t6167; })); _wr; })) && ({ __auto_type _ord_t6168 = (List_TrStr_get(eb, i)); __auto_type _wr = (({ TrStr _cmpa_t6169 = (_ord_t6168); TrStr _cmpb_t6170 = (List_TrStr_get(ea, j)); _Bool _cmpr_t6171 = _tr_str_eqv(_cmpa_t6169, _cmpb_t6170); _tr_str_release(_cmpa_t6169); _tr_str_release(_cmpb_t6170); _cmpr_t6171; })); _wr; })) && (({ __auto_type _ord_t6172 = (List_i64_get(esite, i)); __auto_type _wr = ((_ord_t6172 != List_i64_get(esite, j))); _wr; }) || List_bool_get(eloop, i)))) {
#line 1772 "src/racecheck.tr"
                ({ __auto_type _ord_t6173 = (({ TrStr _tr_cl = (List_TrStr_get(eloc, i)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [T-9] lock-order inversion: the thread spawned here runs '", 60LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6175 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6173); TrStr _tr_cr = (List_TrStr_get(ewho, i)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which locks '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t6174 = (List_TrStr_get(ea, i)); __auto_type _ord_t6177 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6175); TrStr _tr_cr = (_rc_lock_show(_at_t6174)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' then '", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t6176 = (List_TrStr_get(eb, i)); __auto_type _ord_t6178 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6177); TrStr _tr_cr = (_rc_lock_show(_at_t6176)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', while the thread spawned at ", 31LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6179 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6178); TrStr _tr_cr = (List_TrStr_get(eloc, j)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" (running '", 11LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6180 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6179); TrStr _tr_cr = (List_TrStr_get(ewho, j)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("') locks them in the opposite order: the two threads can deadlock.\n      FIX: always acquire the mutexes in one global order (pass them to every thread in the same order, or order them inside '", 193LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t6181 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6180); TrStr _tr_cr = (List_TrStr_get(ewho, i)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("').", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(ck->msgs, _ord_t6181); _tr_str_release(_at_t6174); _tr_str_release(_at_t6176); _tr_str_release(_ord_t6181); });
            }
#line 1773 "src/racecheck.tr"
            j = (j + 1LL);
        }
#line 1774 "src/racecheck.tr"
        i = (i + 1LL);
    }
    List_TrStr_free(ea);
    List_TrStr_free(eb);
    if (ep) { _tr_free(ep->data); _tr_free(ep); }
    if (esite) { _tr_free(esite->data); _tr_free(esite); }
    if (eloop) { _tr_free(eloop->data); _tr_free(eloop); }
    List_TrStr_free(ewho);
    List_TrStr_free(eloc);
}

__attribute__((hot)) TrMap* spawn_transfers(Program* prog, List_TrStr* decl_files, TrStr input_path, bool disc) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 2067 "src/racecheck.tr"
    TxCk* tx = ((TxCk*)_tr_obj_alloc(sizeof(TxCk)));
#line 2068 "src/racecheck.tr"
    { void* _cfn_t6183 = (void*)(_tr_dict_new(8LL)); void* _cfo_t6183 = (void*)(tx->out); tx->out = (TrMap*)_cfn_t6183; _tr_ar_coll(_cfo_t6183, ({ static const _TrDropDesc _tdd_t6182 = {_TR_DK_DICT, 0, 0}; &_tdd_t6182; })); }
#line 2069 "src/racecheck.tr"
    { void* _cfn_t6185 = (void*)(_tr_dict_new(8LL)); void* _cfo_t6185 = (void*)(tx->disc); tx->disc = (TrMap*)_cfn_t6185; _tr_ar_coll(_cfo_t6185, ({ static const _TrDropDesc _tdd_t6184 = {_TR_DK_DICT, 0, 0}; &_tdd_t6184; })); }
#line 2070 "src/racecheck.tr"
    { void* _cfn_t6188 = (void*)((void*)List_ptr_new()); void* _cfo_t6188 = (void*)(tx->vars); tx->vars = (List_ptr*)_cfn_t6188; _tr_ar_coll(_cfo_t6188, ({ static const _TrDropDesc _tdd_t6186 = {_TR_DK_OBJ, 0, _trdrop_TxVar}; static const _TrDropDesc _tdd_t6187 = {_TR_DK_LIST_PTR, &_tdd_t6186, 0}; &_tdd_t6187; })); }
#line 2071 "src/racecheck.tr"
    long long i = 0LL;
#line 2072 "src/racecheck.tr"
    while ((i < prog->decls->len)) {
#line 2073 "src/racecheck.tr"
        TrStr df = _tr_str_retain(input_path);
#line 2074 "src/racecheck.tr"
        if ((decl_files->len == prog->decls->len)) {
#line 2074 "src/racecheck.tr"
            TrStr _strtmp_t6189 = List_TrStr_get(decl_files, i);
            _tr_str_release(df);
            df = _strtmp_t6189;
        }
#line 2075 "src/racecheck.tr"
        if ((!_rc_path_lib(df))) {
#line 2076 "src/racecheck.tr"
            TrStr _sfo_t6190 = tx->file;
            tx->file = _tr_str_retain(df);
            _tr_str_release(_sfo_t6190);
#line 2077 "src/racecheck.tr"
            __auto_type _t6191 = (*((Decl*)List_ptr_get(prog->decls, i)));
            if (_t6191.tag == Decl_DFunction) {
                __auto_type f = _t6191.data.DFunction.func;
                TxCk_func(tx, f);
            } else if (_t6191.tag == Decl_DClass) {
                __auto_type c = _t6191.data.DClass.cls;
#line 2080 "src/racecheck.tr"
                long long mi = 0LL;
#line 2081 "src/racecheck.tr"
                while ((mi < c->methods->len)) {
#line 2082 "src/racecheck.tr"
                    TxCk_func(tx, ((FunctionDef*)List_ptr_get(c->methods, mi)));
#line 2083 "src/racecheck.tr"
                    mi = (mi + 1LL);
                }
            } else if (_t6191.tag == Decl_DExtend) {
                __auto_type methods = _t6191.data.DExtend.methods;
#line 2085 "src/racecheck.tr"
                long long mi2 = 0LL;
#line 2086 "src/racecheck.tr"
                while ((mi2 < methods->len)) {
#line 2087 "src/racecheck.tr"
                    TxCk_func(tx, ((FunctionDef*)List_ptr_get(methods, mi2)));
#line 2088 "src/racecheck.tr"
                    mi2 = (mi2 + 1LL);
                }
            } else if (1) {
                __auto_type _ = _t6191;
                /* pass */
            }
        }
#line 2090 "src/racecheck.tr"
        i = (i + 1LL);
        _tr_str_release(df);
    }
#line 2091 "src/racecheck.tr"
    if (disc) {
#line 2091 "src/racecheck.tr"
        return tx->disc;
    }
#line 2092 "src/racecheck.tr"
    return tx->out;
}

__attribute__((hot)) TrMap* post_ctor_field_writes(Program* prog, List_TrStr* decl_files, TrStr input_path) {
#line 2100 "src/racecheck.tr"
    TrMap* out = _tr_dict_new(8LL);
#line 2101 "src/racecheck.tr"
    long long i = 0LL;
#line 2102 "src/racecheck.tr"
    while ((i < prog->decls->len)) {
#line 2103 "src/racecheck.tr"
        TrStr df = _tr_str_retain(input_path);
#line 2104 "src/racecheck.tr"
        if ((decl_files->len == prog->decls->len)) {
#line 2104 "src/racecheck.tr"
            TrStr _strtmp_t6192 = List_TrStr_get(decl_files, i);
            _tr_str_release(df);
            df = _strtmp_t6192;
        }
#line 2105 "src/racecheck.tr"
        if ((!_rc_path_lib(df))) {
#line 2106 "src/racecheck.tr"
            __auto_type _t6193 = (*((Decl*)List_ptr_get(prog->decls, i)));
            if (_t6193.tag == Decl_DFunction) {
                __auto_type f = _t6193.data.DFunction.func;
                _pcw_fn(f, _tr_str_lit_len("", 0LL), out);
            } else if (_t6193.tag == Decl_DClass) {
                __auto_type c = _t6193.data.DClass.cls;
#line 2109 "src/racecheck.tr"
                long long mi = 0LL;
#line 2110 "src/racecheck.tr"
                while ((mi < c->methods->len)) {
#line 2111 "src/racecheck.tr"
                    ({ __auto_type _ord_t6195 = (((FunctionDef*)List_ptr_get(c->methods, mi))); TrStr _apt_t6194 = _tr_str_retain(c->name); _pcw_fn(_ord_t6195, _apt_t6194, out); _tr_str_release(_apt_t6194); });
#line 2112 "src/racecheck.tr"
                    mi = (mi + 1LL);
                }
            } else if (_t6193.tag == Decl_DExtend) {
                __auto_type tg = _t6193.data.DExtend.target;
__auto_type methods = _t6193.data.DExtend.methods;
#line 2114 "src/racecheck.tr"
                long long mi2 = 0LL;
#line 2115 "src/racecheck.tr"
                while ((mi2 < methods->len)) {
#line 2116 "src/racecheck.tr"
                    _pcw_fn(((FunctionDef*)List_ptr_get(methods, mi2)), tg, out);
#line 2117 "src/racecheck.tr"
                    mi2 = (mi2 + 1LL);
                }
            } else if (1) {
                __auto_type _ = _t6193;
                /* pass */
            }
        }
#line 2119 "src/racecheck.tr"
        i = (i + 1LL);
        _tr_str_release(df);
    }
#line 2120 "src/racecheck.tr"
    return out;
}

__attribute__((hot)) void _pcw_fn(FunctionDef* f, TrStr cls, TrMap* out) {
#line 2125 "src/racecheck.tr"
    List_TrStr* fresh = (void*)List_TrStr_new();
#line 2126 "src/racecheck.tr"
    List_TrStr* vn = (void*)List_TrStr_new();
#line 2127 "src/racecheck.tr"
    List_TrStr* vt = (void*)List_TrStr_new();
#line 2128 "src/racecheck.tr"
    if ((!_tr_str_eqv((cls), (_tr_str_lit_len("", 0LL))))) {
#line 2129 "src/racecheck.tr"
        List_TrStr_append(vn, _tr_str_lit_len("self", 4LL));
#line 2130 "src/racecheck.tr"
        List_TrStr_append(vt, cls);
    }
#line 2131 "src/racecheck.tr"
    long long pi = 0LL;
#line 2132 "src/racecheck.tr"
    while ((pi < f->params->len)) {
#line 2133 "src/racecheck.tr"
        Param* pr = ((Param*)List_ptr_get(f->params, pi));
#line 2134 "src/racecheck.tr"
        if ((((unsigned long long)(pr->ty)) != ((unsigned long long)(0LL)))) {
#line 2135 "src/racecheck.tr"
            TrStr ptn = _tr_str_retain((*pr->ty)->name);
#line 2136 "src/racecheck.tr"
            if (((_tr_str_eqv((ptn), (_tr_str_lit_len("Shared", 6LL))) || _tr_str_eqv((ptn), (_tr_str_lit_len("Weak", 4LL)))) && ((*pr->ty)->args->len > 0LL))) {
#line 2136 "src/racecheck.tr"
                TrStr _strtmp_t6196 = _tr_str_retain((*((AstType**)List_ptr_get((*pr->ty)->args, 0LL)))->name);
                _tr_str_release(ptn);
                ptn = _strtmp_t6196;
            }
#line 2137 "src/racecheck.tr"
            ({ TrStr _apt_t6197 = _tr_str_retain(pr->name); List_TrStr_append(vn, _apt_t6197); _tr_str_release(_apt_t6197); });
#line 2138 "src/racecheck.tr"
            List_TrStr_append(vt, ptn);
            _tr_str_release(ptn);
        }
#line 2139 "src/racecheck.tr"
        pi = (pi + 1LL);
    }
#line 2140 "src/racecheck.tr"
    bool ctor = ((_tr_str_eqv((f->name), (_tr_str_lit_len("__init__", 8LL))) || _tr_str_eqv((f->name), (_tr_str_lit_len("init", 4LL)))) || _tr_str_eqv((f->name), (_tr_str_lit_len("new", 3LL))));
#line 2141 "src/racecheck.tr"
    _pcw_block(f->body, fresh, vn, vt, ctor, out);
    List_TrStr_free(fresh);
    List_TrStr_free(vn);
}

__attribute__((hot)) TrStr _pcw_cls(List_TrStr* vn, List_TrStr* vt, TrStr n) {
#line 2144 "src/racecheck.tr"
    long long i = (vn->len - 1LL);
#line 2145 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 2146 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6198 = (List_TrStr_get(vn, i)); TrStr _cmpb_t6199 = (n); _Bool _cmpr_t6200 = _tr_str_eqv(_cmpa_t6198, _cmpb_t6199); _tr_str_release(_cmpa_t6198); _cmpr_t6200; })) {
#line 2146 "src/racecheck.tr"
            return List_TrStr_get(vt, i);
        }
#line 2147 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 2148 "src/racecheck.tr"
    return _tr_str_lit_len("?", 1LL);
}

__attribute__((hot)) void _pcw_bind(TrStr n, Expr* v, List_TrStr* fresh, List_TrStr* vn, List_TrStr* vt) {
#line 2151 "src/racecheck.tr"
    if (_rc_nul(v)) {
#line 2151 "src/racecheck.tr"
        return;
    }
#line 2152 "src/racecheck.tr"
    __auto_type _t6201 = (*v);
    if (_t6201.tag == Expr_ECall) {
        __auto_type c = _t6201.data.ECall.callee;
#line 2154 "src/racecheck.tr"
        List_TrStr_append(fresh, n);
#line 2155 "src/racecheck.tr"
        List_TrStr_append(vn, n);
#line 2156 "src/racecheck.tr"
        ({ TrStr _at_t6202 = (_rc_ctor_name(v)); List_TrStr_append(vt, _at_t6202); _tr_str_release(_at_t6202); });
    } else if (_t6201.tag == Expr_EMethodCall) {
#line 2158 "src/racecheck.tr"
        TrStr cn = _rc_ctor_name(v);
#line 2159 "src/racecheck.tr"
        if ((!_tr_str_eqv((cn), (_tr_str_lit_len("", 0LL))))) {
#line 2160 "src/racecheck.tr"
            List_TrStr_append(vn, n);
#line 2161 "src/racecheck.tr"
            List_TrStr_append(vt, cn);
        }
        _tr_str_release(cn);
    } else if (1) {
        __auto_type _ = _t6201;
        /* pass */
    }
}

__attribute__((hot)) void _pcw_block(Block* b, List_TrStr* fresh, List_TrStr* vn, List_TrStr* vt, bool ctor, TrMap* out) {
#line 2165 "src/racecheck.tr"
    long long i = 0LL;
#line 2166 "src/racecheck.tr"
    while ((i < b->stmts->len)) {
#line 2167 "src/racecheck.tr"
        _pcw_stmt(((Stmt*)List_ptr_get(b->stmts, i)), fresh, vn, vt, ctor, out);
#line 2168 "src/racecheck.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void _pcw_pblock(Block** pb, List_TrStr* fresh, List_TrStr* vn, List_TrStr* vt, bool ctor, TrMap* out) {
#line 2171 "src/racecheck.tr"
    if ((((unsigned long long)(pb)) == ((unsigned long long)(0LL)))) {
#line 2171 "src/racecheck.tr"
        return;
    }
#line 2172 "src/racecheck.tr"
    _pcw_block((*pb), fresh, vn, vt, ctor, out);
}

__attribute__((hot)) void _pcw_stmt(Stmt* sp, List_TrStr* fresh, List_TrStr* vn, List_TrStr* vt, bool ctor, TrMap* out) {
#line 2175 "src/racecheck.tr"
    if ((((unsigned long long)(sp)) == ((unsigned long long)(0LL)))) {
#line 2175 "src/racecheck.tr"
        return;
    }
#line 2176 "src/racecheck.tr"
    __auto_type _t6203 = (*sp);
    if (_t6203.tag == Stmt_SLet) {
        __auto_type name = _t6203.data.SLet.name;
__auto_type ty = _t6203.data.SLet.ty;
__auto_type v = _t6203.data.SLet.val;
#line 2178 "src/racecheck.tr"
        _pcw_bind(name, v, fresh, vn, vt);
#line 2179 "src/racecheck.tr"
        if ((((unsigned long long)(ty)) != ((unsigned long long)(0LL)))) {
#line 2180 "src/racecheck.tr"
            List_TrStr_append(vn, name);
#line 2181 "src/racecheck.tr"
            ({ TrStr _apt_t6204 = _tr_str_retain((*ty)->name); List_TrStr_append(vt, _apt_t6204); _tr_str_release(_apt_t6204); });
        }
    } else if (_t6203.tag == Stmt_SAssign) {
        __auto_type t = _t6203.data.SAssign.target;
__auto_type v = _t6203.data.SAssign.val;
#line 2183 "src/racecheck.tr"
        if ((!_rc_nul(t))) {
#line 2184 "src/racecheck.tr"
            __auto_type _t6205 = (*t);
            if (_t6205.tag == Expr_EPropAccess) {
                __auto_type o = _t6205.data.EPropAccess.obj;
__auto_type prop = _t6205.data.EPropAccess.prop;
#line 2186 "src/racecheck.tr"
                TrStr root = _tr_str_lit_len("", 0LL);
#line 2187 "src/racecheck.tr"
                if ((!_rc_nul(o))) {
#line 2188 "src/racecheck.tr"
                    __auto_type _t6206 = (*o);
                    if (_t6206.tag == Expr_EIdent) {
                        __auto_type rn = _t6206.data.EIdent.name;
                        TrStr _strtmp_t6207 = _tr_str_retain(rn);
                        _tr_str_release(root);
                        root = _strtmp_t6207;
                    } else if (1) {
                        __auto_type _ = _t6206;
                        /* pass */
                    }
                }
#line 2191 "src/racecheck.tr"
                if ((!((_tr_str_eqv((root), (_tr_str_lit_len("self", 4LL))) && ctor) || (((!_tr_str_eqv((root), (_tr_str_lit_len("self", 4LL)))) && (!_tr_str_eqv((root), (_tr_str_lit_len("", 0LL))))) && _rc_has(fresh, root))))) {
#line 2192 "src/racecheck.tr"
                    TrStr rc = _tr_str_lit_len("?", 1LL);
#line 2193 "src/racecheck.tr"
                    if ((!_tr_str_eqv((root), (_tr_str_lit_len("", 0LL))))) {
#line 2193 "src/racecheck.tr"
                        TrStr _strtmp_t6208 = _pcw_cls(vn, vt, root);
                        _tr_str_release(rc);
                        rc = _strtmp_t6208;
                    }
#line 2194 "src/racecheck.tr"
                    if (_tr_str_eqv((rc), (_tr_str_lit_len("", 0LL)))) {
#line 2194 "src/racecheck.tr"
                        TrStr _strtmp_t6209 = _tr_str_lit_len("?", 1LL);
                        _tr_str_release(rc);
                        rc = _strtmp_t6209;
                    }
#line 2195 "src/racecheck.tr"
                    ({ TrStr _dkt_t6210 = (({ TrStr _tr_cl = (_tr_strx_concatv((rc), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (prop)); _tr_str_release(_tr_cl); _tr_cres; })); _tr_dict_set(out, _tr_strz(_dkt_t6210), true); _tr_str_release(_dkt_t6210); });
                }
                _tr_str_release(root);
            } else if (_t6205.tag == Expr_EIdent) {
                __auto_type bn = _t6205.data.EIdent.name;
                _pcw_bind(bn, v, fresh, vn, vt);
            } else if (1) {
                __auto_type _ = _t6205;
                /* pass */
            }
        }
    } else if (_t6203.tag == Stmt_SUnsafe) {
        __auto_type b = _t6203.data.SUnsafe.body;
        _pcw_block(b, fresh, vn, vt, ctor, out);
    } else if (_t6203.tag == Stmt_SIf) {
        __auto_type tb = _t6203.data.SIf.then_b;
__auto_type elifs = _t6203.data.SIf.elifs;
__auto_type eb = _t6203.data.SIf.else_b;
#line 2200 "src/racecheck.tr"
        _pcw_block(tb, fresh, vn, vt, ctor, out);
#line 2201 "src/racecheck.tr"
        long long ei = 0LL;
#line 2202 "src/racecheck.tr"
        while ((ei < elifs->len)) {
#line 2203 "src/racecheck.tr"
            _pcw_pblock(((ElifClause*)List_ptr_get(elifs, ei))->body, fresh, vn, vt, ctor, out);
#line 2204 "src/racecheck.tr"
            ei = (ei + 1LL);
        }
#line 2205 "src/racecheck.tr"
        _pcw_block(eb, fresh, vn, vt, ctor, out);
    } else if (_t6203.tag == Stmt_SWhile) {
        __auto_type b = _t6203.data.SWhile.body;
        _pcw_block(b, fresh, vn, vt, ctor, out);
    } else if (_t6203.tag == Stmt_SFor) {
        __auto_type b = _t6203.data.SFor.body;
        _pcw_block(b, fresh, vn, vt, ctor, out);
    } else if (_t6203.tag == Stmt_SForUnpack) {
        __auto_type b = _t6203.data.SForUnpack.body;
        _pcw_block(b, fresh, vn, vt, ctor, out);
    } else if (_t6203.tag == Stmt_SMatch) {
        __auto_type arms = _t6203.data.SMatch.arms;
#line 2210 "src/racecheck.tr"
        long long ai = 0LL;
#line 2211 "src/racecheck.tr"
        while ((ai < arms->len)) {
#line 2212 "src/racecheck.tr"
            _pcw_pblock(((MatchArm*)List_ptr_get(arms, ai))->body, fresh, vn, vt, ctor, out);
#line 2213 "src/racecheck.tr"
            ai = (ai + 1LL);
        }
    } else if (_t6203.tag == Stmt_STry) {
        __auto_type tb = _t6203.data.STry.try_body;
__auto_type catches = _t6203.data.STry.catches;
__auto_type fb = _t6203.data.STry.finally_b;
#line 2215 "src/racecheck.tr"
        _pcw_block(tb, fresh, vn, vt, ctor, out);
#line 2216 "src/racecheck.tr"
        long long ci = 0LL;
#line 2217 "src/racecheck.tr"
        while ((ci < catches->len)) {
#line 2218 "src/racecheck.tr"
            _pcw_pblock((*((CatchClause**)List_ptr_get(catches, ci)))->body, fresh, vn, vt, ctor, out);
#line 2219 "src/racecheck.tr"
            ci = (ci + 1LL);
        }
#line 2220 "src/racecheck.tr"
        _pcw_block(fb, fresh, vn, vt, ctor, out);
    } else if (_t6203.tag == Stmt_SWith) {
        __auto_type b = _t6203.data.SWith.body;
        _pcw_block(b, fresh, vn, vt, ctor, out);
    } else if (_t6203.tag == Stmt_STaskGroup) {
        __auto_type b = _t6203.data.STaskGroup.body;
        _pcw_block(b, fresh, vn, vt, ctor, out);
    } else if (1) {
        __auto_type _ = _t6203;
        /* pass */
    }
}

