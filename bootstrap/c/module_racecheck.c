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

__attribute__((hot)) void RcCk_ty_check(RcCk* self, AstType** t, TrStr file, long long line) {
#line 256 "src/racecheck.tr"
    if ((((unsigned long long)(t)) == ((unsigned long long)(0LL)))) {
#line 256 "src/racecheck.tr"
        return;
    }
#line 257 "src/racecheck.tr"
    AstType* ty = (*t);
#line 258 "src/racecheck.tr"
    bool coll = ((((_tr_str_eqv((ty->name), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((ty->name), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((ty->name), (_tr_str_lit_len("Set", 3LL)))) || _tr_str_eqv((ty->name), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((ty->name), (_tr_str_lit_len("Map", 3LL))));
#line 259 "src/racecheck.tr"
    long long i = 0LL;
#line 260 "src/racecheck.tr"
    while ((i < ty->args->len)) {
#line 261 "src/racecheck.tr"
        AstType** a = ((AstType**)List_ptr_get(ty->args, i));
#line 262 "src/racecheck.tr"
        if (((((coll && (!_tr_str_eqv((ty->name), (_tr_str_lit_len("List", 4LL))))) && (!_tr_str_eqv((ty->name), (_tr_str_lit_len("Vec", 3LL))))) && (((unsigned long long)(a)) != ((unsigned long long)(0LL)))) && (_tr_str_eqv(((*a)->name), (_tr_str_lit_len("Shared", 6LL))) || _tr_str_eqv(((*a)->name), (_tr_str_lit_len("Weak", 4LL)))))) {
#line 263 "src/racecheck.tr"
            ({ __auto_type _ord_t5425 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((file), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(line)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [T-11] '", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5426 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5425); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (ty->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' cannot hold '", 15LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5427 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5426); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, ((*a)->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[..]' elements: reference-counted shared handles are supported as `List`/`Vec` elements only.\n      FIX: use a `List[", 117LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5428 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5427); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, ((*a)->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[..]]`, or wrap the handle in a small class (`class Handle: pub inner: Shared[T]`) and store that.", 98LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t5428); _tr_str_release(_ord_t5428); });
#line 264 "src/racecheck.tr"
            return;
        }
#line 265 "src/racecheck.tr"
        RcCk_ty_check(self, a, file, line);
#line 266 "src/racecheck.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) TrStr RcCk_where(RcCk* self, long long line) {
#line 269 "src/racecheck.tr"
    long long l = line;
#line 270 "src/racecheck.tr"
    if ((l <= 0LL)) {
#line 270 "src/racecheck.tr"
        l = self->cur->line;
    }
#line 271 "src/racecheck.tr"
    return ({ __auto_type _ord_t5429 = (_tr_strx_concatv((self->cur->file), (_tr_str_lit_len(":", 1LL)))); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5429); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(l)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
}

__attribute__((hot)) TrStr RcCk_ltype(RcCk* self, RcFn* f, TrStr name) {
#line 274 "src/racecheck.tr"
    long long i = (f->params->len - 1LL);
#line 275 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 276 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5430 = (List_TrStr_get(f->params, i)); TrStr _cmpb_t5431 = (name); _Bool _cmpr_t5432 = _tr_str_eqv(_cmpa_t5430, _cmpb_t5431); _tr_str_release(_cmpa_t5430); _cmpr_t5432; })) {
#line 276 "src/racecheck.tr"
            return List_TrStr_get(f->ptypes, i);
        }
#line 277 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 278 "src/racecheck.tr"
    i = (f->ltn->len - 1LL);
#line 279 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 280 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5433 = (List_TrStr_get(f->ltn, i)); TrStr _cmpb_t5434 = (name); _Bool _cmpr_t5435 = _tr_str_eqv(_cmpa_t5433, _cmpb_t5434); _tr_str_release(_cmpa_t5433); _cmpr_t5435; })) {
#line 280 "src/racecheck.tr"
            return List_TrStr_get(f->ltt, i);
        }
#line 281 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 282 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr RcCk_ltarg_of(RcCk* self, RcFn* f, TrStr name) {
#line 285 "src/racecheck.tr"
    long long i = (f->params->len - 1LL);
#line 286 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 287 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5436 = (List_TrStr_get(f->params, i)); TrStr _cmpb_t5437 = (name); _Bool _cmpr_t5438 = _tr_str_eqv(_cmpa_t5436, _cmpb_t5437); _tr_str_release(_cmpa_t5436); _cmpr_t5438; })) {
#line 287 "src/racecheck.tr"
            return List_TrStr_get(f->pinner, i);
        }
#line 288 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 289 "src/racecheck.tr"
    i = (f->ltn->len - 1LL);
#line 290 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 291 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5439 = (List_TrStr_get(f->ltn, i)); TrStr _cmpb_t5440 = (name); _Bool _cmpr_t5441 = _tr_str_eqv(_cmpa_t5439, _cmpb_t5440); _tr_str_release(_cmpa_t5439); _cmpr_t5441; })) {
#line 291 "src/racecheck.tr"
            return List_TrStr_get(f->ltarg, i);
        }
#line 292 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 293 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr RcCk_lclass(RcCk* self, RcFn* f, TrStr name) {
#line 297 "src/racecheck.tr"
    TrStr t = RcCk_ltype(self, f, name);
#line 298 "src/racecheck.tr"
    if (_tr_str_eqv((t), (_tr_str_lit_len("Shared", 6LL)))) {
#line 298 "src/racecheck.tr"
        TrStr _trret758 = RcCk_ltarg_of(self, f, name);
        _tr_str_release(t);
        return _trret758;
    }
#line 299 "src/racecheck.tr"
    TrStr _trret759 = _tr_str_retain(t);
    _tr_str_release(t);
    return _trret759;
}

__attribute__((hot)) long long RcCk_ldepth_of(RcCk* self, RcFn* f, TrStr name) {
#line 302 "src/racecheck.tr"
    if (_rc_has(f->params, name)) {
#line 302 "src/racecheck.tr"
        return 0LL;
    }
#line 303 "src/racecheck.tr"
    long long i = (f->ltn->len - 1LL);
#line 304 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 305 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5442 = (List_TrStr_get(f->ltn, i)); TrStr _cmpb_t5443 = (name); _Bool _cmpr_t5444 = _tr_str_eqv(_cmpa_t5442, _cmpb_t5443); _tr_str_release(_cmpa_t5442); _cmpr_t5444; })) {
#line 305 "src/racecheck.tr"
            return List_i64_get(f->ldepth, i);
        }
#line 306 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 307 "src/racecheck.tr"
    return (0LL - 1LL);
}

__attribute__((hot)) bool RcCk_mentions(RcCk* self, Stmt* sp, TrStr name) {
#line 311 "src/racecheck.tr"
    RcFn* tmp = ({ TrStr _apt_t5445 = _tr_str_retain(self->cur->file); __auto_type _wr = (_rc_new_fn(_tr_str_lit_len("", 0LL), _apt_t5445, self->cur->line, true)); _tr_str_release(_apt_t5445); _wr; });
#line 312 "src/racecheck.tr"
    RcFn* saved = _tr_obj_retain(self->cur);
#line 313 "src/racecheck.tr"
    long long sl = self->cur_line;
#line 314 "src/racecheck.tr"
    bool ss = self->seen_spawn;
#line 315 "src/racecheck.tr"
    RcFn* _cltmp_t5446 = _tr_obj_retain(tmp);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t5446;
#line 316 "src/racecheck.tr"
    RcCk_stmt(self, sp);
#line 317 "src/racecheck.tr"
    RcFn* _cltmp_t5447 = _tr_obj_retain(saved);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t5447;
#line 318 "src/racecheck.tr"
    self->cur_line = sl;
#line 319 "src/racecheck.tr"
    self->seen_spawn = ss;
#line 320 "src/racecheck.tr"
    bool _trret760 = _rc_has(tmp->idents, name);
    _tr_obj_release(tmp, _trdrop_RcFn);
    _tr_obj_release(saved, _trdrop_RcFn);
    return _trret760;
}

__attribute__((hot)) bool RcCk_stmt_awaits(RcCk* self, Stmt* sp) {
#line 324 "src/racecheck.tr"
    RcFn* tmp = ({ TrStr _apt_t5448 = _tr_str_retain(self->cur->file); __auto_type _wr = (_rc_new_fn(_tr_str_lit_len("", 0LL), _apt_t5448, self->cur->line, true)); _tr_str_release(_apt_t5448); _wr; });
#line 325 "src/racecheck.tr"
    RcFn* saved = _tr_obj_retain(self->cur);
#line 326 "src/racecheck.tr"
    long long sl = self->cur_line;
#line 327 "src/racecheck.tr"
    bool ss = self->seen_spawn;
#line 328 "src/racecheck.tr"
    RcFn* _cltmp_t5449 = _tr_obj_retain(tmp);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t5449;
#line 329 "src/racecheck.tr"
    RcCk_stmt(self, sp);
#line 330 "src/racecheck.tr"
    RcFn* _cltmp_t5450 = _tr_obj_retain(saved);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t5450;
#line 331 "src/racecheck.tr"
    self->cur_line = sl;
#line 332 "src/racecheck.tr"
    self->seen_spawn = ss;
#line 333 "src/racecheck.tr"
    bool _trret761 = (tmp->awaits > 0LL);
    _tr_obj_release(tmp, _trdrop_RcFn);
    _tr_obj_release(saved, _trdrop_RcFn);
    return _trret761;
}

__attribute__((hot)) void RcCk_note(RcCk* self, TrStr name, bool w) {
#line 336 "src/racecheck.tr"
    if ((_rc_has(self->cur->locals, name) || _rc_has(self->cur->params, name))) {
#line 336 "src/racecheck.tr"
        return;
    }
#line 337 "src/racecheck.tr"
    List_TrStr_append(self->cur->touched, name);
#line 338 "src/racecheck.tr"
    List_bool_append(self->cur->touched_w, w);
#line 339 "src/racecheck.tr"
    List_bool_append(self->cur->touched_after, self->seen_spawn);
#line 340 "src/racecheck.tr"
    List_i64_append(self->cur->touched_line, self->cur_line);
}

__attribute__((hot)) void RcCk_wpath(RcCk* self, Expr* target) {
#line 343 "src/racecheck.tr"
    TrStr r = _rc_root(target);
#line 344 "src/racecheck.tr"
    if (_tr_str_eqv((r), (_tr_str_lit_len("", 0LL)))) {
#line 344 "src/racecheck.tr"
        _tr_str_release(r);
        return;
    }
#line 345 "src/racecheck.tr"
    List_TrStr_append(self->cur->wroot, r);
#line 346 "src/racecheck.tr"
    ({ TrStr _ord_t5451 = (_rc_first_prop(target)); List_TrStr_append(self->cur->wprop, _ord_t5451); _tr_str_release(_ord_t5451); });
#line 347 "src/racecheck.tr"
    List_bool_append(self->cur->wafter, self->seen_spawn);
#line 348 "src/racecheck.tr"
    RcCk_note(self, r, true);
    _tr_str_release(r);
}

__attribute__((hot)) void RcCk_block(RcCk* self, Block* b) {
#line 351 "src/racecheck.tr"
    long long i = 0LL;
#line 352 "src/racecheck.tr"
    while ((i < b->stmts->len)) {
#line 353 "src/racecheck.tr"
        RcCk_stmt(self, ((Stmt*)List_ptr_get(b->stmts, i)));
#line 354 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 355 "src/racecheck.tr"
    RcCk_lock_scan(self, b);
}

__attribute__((hot)) void RcCk_pblock(RcCk* self, Block** pb) {
#line 358 "src/racecheck.tr"
    if ((((unsigned long long)(pb)) == ((unsigned long long)(0LL)))) {
#line 358 "src/racecheck.tr"
        return;
    }
#line 359 "src/racecheck.tr"
    RcCk_block(self, (*pb));
}

__attribute__((hot)) void RcCk_declare(RcCk* self, TrStr name) {
#line 362 "src/racecheck.tr"
    List_TrStr_append(self->cur->locals, name);
}

__attribute__((hot)) void RcCk_inherit_held(RcCk* self, Stmt* sp, List_TrStr* held) {
#line 368 "src/racecheck.tr"
    __auto_type _t5452 = (*sp);
    if (_t5452.tag == Stmt_SIf) {
        __auto_type tb = _t5452.data.SIf.then_b;
__auto_type elifs = _t5452.data.SIf.elifs;
__auto_type eb = _t5452.data.SIf.else_b;
#line 370 "src/racecheck.tr"
        RcCk_rescan_held(self, tb, held);
#line 371 "src/racecheck.tr"
        RcCk_rescan_held(self, eb, held);
#line 372 "src/racecheck.tr"
        long long ei = 0LL;
#line 373 "src/racecheck.tr"
        while ((ei < elifs->len)) {
#line 374 "src/racecheck.tr"
            if ((((unsigned long long)(((ElifClause*)List_ptr_get(elifs, ei))->body)) != ((unsigned long long)(0LL)))) {
#line 374 "src/racecheck.tr"
                RcCk_rescan_held(self, (*((ElifClause*)List_ptr_get(elifs, ei))->body), held);
            }
#line 375 "src/racecheck.tr"
            ei = (ei + 1LL);
        }
    } else if (_t5452.tag == Stmt_SWhile) {
        __auto_type wb = _t5452.data.SWhile.body;
        RcCk_rescan_held(self, wb, held);
    } else if (_t5452.tag == Stmt_SFor) {
        __auto_type fb = _t5452.data.SFor.body;
        RcCk_rescan_held(self, fb, held);
    } else if (_t5452.tag == Stmt_SForUnpack) {
        __auto_type fub = _t5452.data.SForUnpack.body;
        RcCk_rescan_held(self, fub, held);
    } else if (_t5452.tag == Stmt_SUnsafe) {
        __auto_type ub = _t5452.data.SUnsafe.body;
        RcCk_rescan_held(self, ub, held);
    } else if (_t5452.tag == Stmt_SWith) {
        __auto_type wb2 = _t5452.data.SWith.body;
        RcCk_rescan_held(self, wb2, held);
    } else if (_t5452.tag == Stmt_STry) {
        __auto_type tb2 = _t5452.data.STry.try_body;
        RcCk_rescan_held(self, tb2, held);
    } else if (1) {
        __auto_type _ = _t5452;
        /* pass */
    }
}

__attribute__((hot)) void RcCk_rescan_held(RcCk* self, Block* nb, List_TrStr* held) {
#line 385 "src/racecheck.tr"
    TrStr key = _tr_str_wrap(_tr_uint_to_str((unsigned long long)(((unsigned long long)(nb)))));
#line 386 "src/racecheck.tr"
    _tr_dict_set(self->held_for, _tr_strz(key), held);
#line 387 "src/racecheck.tr"
    long long n0 = self->cur->msgs->len;
#line 388 "src/racecheck.tr"
    RcCk_lock_scan(self, nb);
#line 389 "src/racecheck.tr"
    while ((self->cur->msgs->len > n0)) {
#line 389 "src/racecheck.tr"
        List_TrStr_pop(self->cur->msgs);
    }
#line 390 "src/racecheck.tr"
    _tr_dict_remove(self->held_for, _tr_strz(key));
    _tr_str_release(key);
}

__attribute__((hot)) TrStr RcCk_lock_key(RcCk* self, TrStr n) {
#line 395 "src/racecheck.tr"
    long long pi = (self->cur->params->len - 1LL);
#line 396 "src/racecheck.tr"
    while ((pi >= 0LL)) {
#line 397 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5453 = (List_TrStr_get(self->cur->params, pi)); TrStr _cmpb_t5454 = (n); _Bool _cmpr_t5455 = _tr_str_eqv(_cmpa_t5453, _cmpb_t5454); _tr_str_release(_cmpa_t5453); _cmpr_t5455; })) {
#line 397 "src/racecheck.tr"
            return ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("@", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        }
#line 398 "src/racecheck.tr"
        pi = (pi - 1LL);
    }
#line 399 "src/racecheck.tr"
    if (_rc_has(self->cur->locals, n)) {
#line 399 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 400 "src/racecheck.tr"
    return _tr_str_retain(n);
}

__attribute__((hot)) void RcCk_lock_scan(RcCk* self, Block* b) {
#line 403 "src/racecheck.tr"
    List_TrStr* names = (void*)List_TrStr_new();
#line 404 "src/racecheck.tr"
    List_i64* state = (void*)List_i64_new();
#line 405 "src/racecheck.tr"
    List_TrStr* kinds = (void*)List_TrStr_new();
#line 406 "src/racecheck.tr"
    TrStr bkey = _tr_str_wrap(_tr_uint_to_str((unsigned long long)(((unsigned long long)(b)))));
#line 407 "src/racecheck.tr"
    if (_tr_dict_contains(self->held_for, _tr_strz(bkey))) {
#line 408 "src/racecheck.tr"
        List_TrStr* hv = ((List_TrStr*)_tr_coll_retain(((List_TrStr*)(uintptr_t)_tr_dict_get(self->held_for, _tr_strz(bkey)))));
#line 409 "src/racecheck.tr"
        long long hk = 0LL;
#line 410 "src/racecheck.tr"
        while ((hk < hv->len)) {
#line 411 "src/racecheck.tr"
            ({ TrStr _at_t5456 = (List_TrStr_get(hv, hk)); List_TrStr_append(names, _at_t5456); _tr_str_release(_at_t5456); });
#line 412 "src/racecheck.tr"
            List_i64_append(state, 1LL);
#line 413 "src/racecheck.tr"
            List_TrStr_append(kinds, _tr_str_lit_len("Mutex", 5LL));
#line 414 "src/racecheck.tr"
            hk = (hk + 1LL);
        }
        List_TrStr_free(hv);
    }
#line 415 "src/racecheck.tr"
    List_TrStr* guards = (void*)List_TrStr_new();
#line 416 "src/racecheck.tr"
    List_TrStr* gmx = (void*)List_TrStr_new();
#line 417 "src/racecheck.tr"
    List_bool* grel = (void*)List_bool_new();
#line 418 "src/racecheck.tr"
    List_TrStr* aw_warned = (void*)List_TrStr_new();
#line 419 "src/racecheck.tr"
    long long line = self->cur->line;
#line 420 "src/racecheck.tr"
    long long i = 0LL;
#line 421 "src/racecheck.tr"
    while ((i < b->stmts->len)) {
#line 422 "src/racecheck.tr"
        Stmt* sp = ((Stmt*)List_ptr_get(b->stmts, i));
#line 423 "src/racecheck.tr"
        i = (i + 1LL);
#line 424 "src/racecheck.tr"
        Expr* call = (Expr*)(0LL);
#line 425 "src/racecheck.tr"
        bool simple = true;
#line 426 "src/racecheck.tr"
        bool is_line = false;
#line 427 "src/racecheck.tr"
        TrStr letname = _tr_str_lit_len("", 0LL);
#line 428 "src/racecheck.tr"
        __auto_type _t5457 = (*sp);
        if (_t5457.tag == Stmt_SLine) {
            __auto_type n = _t5457.data.SLine.n;
#line 430 "src/racecheck.tr"
            line = n;
#line 431 "src/racecheck.tr"
            is_line = true;
        } else if (_t5457.tag == Stmt_SExpr) {
            __auto_type e = _t5457.data.SExpr.expr;
            call = e;
        } else if (_t5457.tag == Stmt_SLet) {
            __auto_type lnm = _t5457.data.SLet.name;
__auto_type v = _t5457.data.SLet.val;
#line 434 "src/racecheck.tr"
            call = v;
#line 435 "src/racecheck.tr"
            TrStr _strtmp_t5458 = _tr_str_retain(lnm);
            _tr_str_release(letname);
            letname = _strtmp_t5458;
        } else if (_t5457.tag == Stmt_SAssign) {
            __auto_type tg2 = _t5457.data.SAssign.target;
__auto_type v2 = _t5457.data.SAssign.val;
#line 437 "src/racecheck.tr"
            call = v2;
#line 439 "src/racecheck.tr"
            if ((!_rc_nul(tg2))) {
#line 440 "src/racecheck.tr"
                __auto_type _t5459 = (*tg2);
                if (_t5459.tag == Expr_EIdent) {
                    __auto_type tgn = _t5459.data.EIdent.name;
#line 442 "src/racecheck.tr"
                    if ((!_rc_has(self->cur->params, tgn))) {
#line 442 "src/racecheck.tr"
                        TrStr _strtmp_t5460 = _tr_str_retain(tgn);
                        _tr_str_release(letname);
                        letname = _strtmp_t5460;
                    }
                } else if (1) {
                    __auto_type _ = _t5459;
                    /* pass */
                }
            }
        } else if (1) {
            __auto_type _ = _t5457;
            simple = false;
        }
#line 445 "src/racecheck.tr"
        if (is_line) {
#line 445 "src/racecheck.tr"
            _tr_str_release(letname);
            continue;
        }
#line 448 "src/racecheck.tr"
        long long aw_k = 0LL;
#line 449 "src/racecheck.tr"
        bool aw_any = false;
#line 450 "src/racecheck.tr"
        while ((aw_k < names->len)) {
#line 451 "src/racecheck.tr"
            if ((({ TrStr _cmpa_t5461 = (List_TrStr_get(kinds, aw_k)); TrStr _cmpb_t5462 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t5463 = _tr_str_eqv(_cmpa_t5461, _cmpb_t5462); _tr_str_release(_cmpa_t5461); _cmpr_t5463; }) && (List_i64_get(state, aw_k) == 1LL))) {
#line 451 "src/racecheck.tr"
                aw_any = true;
            }
#line 452 "src/racecheck.tr"
            aw_k = (aw_k + 1LL);
        }
#line 453 "src/racecheck.tr"
        if ((aw_any && RcCk_stmt_awaits(self, sp))) {
#line 454 "src/racecheck.tr"
            aw_k = 0LL;
#line 455 "src/racecheck.tr"
            while ((aw_k < names->len)) {
#line 456 "src/racecheck.tr"
                if (((({ TrStr _cmpa_t5464 = (List_TrStr_get(kinds, aw_k)); TrStr _cmpb_t5465 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t5466 = _tr_str_eqv(_cmpa_t5464, _cmpb_t5465); _tr_str_release(_cmpa_t5464); _cmpr_t5466; }) && (List_i64_get(state, aw_k) == 1LL)) && ({ TrStr _at_t5467 = (List_TrStr_get(names, aw_k)); __auto_type _wr = ((!_rc_has(aw_warned, _at_t5467))); _tr_str_release(_at_t5467); _wr; }))) {
#line 457 "src/racecheck.tr"
                    ({ TrStr _at_t5468 = (List_TrStr_get(names, aw_k)); List_TrStr_append(aw_warned, _at_t5468); _tr_str_release(_at_t5468); });
#line 458 "src/racecheck.tr"
                    TrStr aw_pre = _tr_str_lit_len("W|", 2LL);
#line 459 "src/racecheck.tr"
                    if (self->strict) {
#line 459 "src/racecheck.tr"
                        TrStr _strtmp_t5469 = _tr_str_lit_len("", 0LL);
                        _tr_str_release(aw_pre);
                        aw_pre = _strtmp_t5469;
                    }
#line 460 "src/racecheck.tr"
                    ({ __auto_type _ord_t5470 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv((aw_pre), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5471 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5470); TrStr _tr_cr = (List_TrStr_get(names, aw_k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is still locked (by `", 23LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5472 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5471); TrStr _tr_cr = (List_TrStr_get(names, aw_k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".get()`) across this `await`: the coroutine suspends holding the lock, so any other task that locks '", 101LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5473 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5472); TrStr _tr_cr = (List_TrStr_get(names, aw_k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' meanwhile blocks the whole thread (a deadlock on a single-threaded scheduler).\n      FIX: release it with `", 109LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5474 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5473); TrStr _tr_cr = (List_TrStr_get(names, aw_k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".set(..)` / `", 13LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5475 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5474); TrStr _tr_cr = (List_TrStr_get(names, aw_k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".unlock()` before the `await`, or copy the data out and lock again afterwards.", 78LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5475); _tr_str_release(_ord_t5475); });
                }
#line 461 "src/racecheck.tr"
                aw_k = (aw_k + 1LL);
            }
        }
#line 462 "src/racecheck.tr"
        long long gk = 0LL;
#line 463 "src/racecheck.tr"
        while ((gk < guards->len)) {
#line 464 "src/racecheck.tr"
            if (((List_bool_get(grel, gk) && ({ TrStr _cmpa_t5476 = (List_TrStr_get(guards, gk)); TrStr _cmpb_t5477 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t5478 = !_tr_str_eqv(_cmpa_t5476, _cmpb_t5477); _tr_str_release(_cmpa_t5476); _cmpr_t5478; })) && ({ TrStr _at_t5479 = (List_TrStr_get(guards, gk)); __auto_type _wr = (RcCk_mentions(self, sp, _at_t5479)); _tr_str_release(_at_t5479); _wr; }))) {
#line 465 "src/racecheck.tr"
                ({ __auto_type _ord_t5480 = (({ TrStr _tr_cl = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5481 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5480); TrStr _tr_cr = (List_TrStr_get(guards, gk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' was obtained from `", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5482 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5481); TrStr _tr_cr = (List_TrStr_get(gmx, gk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".get()` and is used after the lock was released: the guarded object is then reachable by other threads while this one still reads/writes it (a data race).\n      FIX: keep every use of '", 185LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5483 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5482); TrStr _tr_cr = (List_TrStr_get(guards, gk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' before `", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5484 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5483); TrStr _tr_cr = (List_TrStr_get(gmx, gk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".unlock()` / `", 14LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5485 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5484); TrStr _tr_cr = (List_TrStr_get(gmx, gk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".set(..)`, or copy the data out while the lock is held.", 55LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5485); _tr_str_release(_ord_t5485); });
#line 466 "src/racecheck.tr"
                List_TrStr_set(guards, gk, _tr_str_lit_len("", 0LL));
            }
#line 467 "src/racecheck.tr"
            gk = (gk + 1LL);
        }
#line 468 "src/racecheck.tr"
        if ((!simple)) {
#line 471 "src/racecheck.tr"
            __auto_type _t5486 = (*sp);
            if (_t5486.tag == Stmt_SWith) {
                __auto_type wl_items = _t5486.data.SWith.items;
__auto_type wl_body = _t5486.data.SWith.body;
#line 473 "src/racecheck.tr"
                if (((wl_items->len == 1LL) && (!_rc_nul(((Expr*)List_ptr_get(wl_items, 0LL)))))) {
#line 474 "src/racecheck.tr"
                    __auto_type _t5487 = (*((Expr*)List_ptr_get(wl_items, 0LL)));
                    if (_t5487.tag == Expr_EMethodCall) {
                        __auto_type wl_o = _t5487.data.EMethodCall.obj;
__auto_type wl_m = _t5487.data.EMethodCall.method;
#line 476 "src/racecheck.tr"
                        TrStr wl_r = _rc_root(wl_o);
#line 477 "src/racecheck.tr"
                        if ((_tr_str_eqv((wl_m), (_tr_str_lit_len("lock", 4LL))) && (!_tr_str_eqv((wl_r), (_tr_str_lit_len("", 0LL)))))) {
#line 478 "src/racecheck.tr"
                            if (RcCk_stmt_awaits(self, sp)) {
#line 479 "src/racecheck.tr"
                                TrStr wl_pre = _tr_str_lit_len("W|", 2LL);
#line 480 "src/racecheck.tr"
                                if (self->strict) {
#line 480 "src/racecheck.tr"
                                    TrStr _strtmp_t5488 = _tr_str_lit_len("", 0LL);
                                    _tr_str_release(wl_pre);
                                    wl_pre = _strtmp_t5488;
                                }
#line 481 "src/racecheck.tr"
                                ({ TrStr _ord_t5489 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv((wl_pre), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wl_r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is locked by `with ", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wl_r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".lock()` across an `await` in the block: the coroutine suspends holding the lock, so any other task that locks '", 112LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wl_r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' meanwhile blocks the whole thread (a deadlock on a single-threaded scheduler).\n      FIX: move the `await` out of the `with` block (copy what you need out of the guard first).", 177LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5489); _tr_str_release(_ord_t5489); });
                            }
#line 482 "src/racecheck.tr"
                            List_TrStr* wl_held = (void*)List_TrStr_new();
#line 483 "src/racecheck.tr"
                            long long wl_j = 0LL;
#line 484 "src/racecheck.tr"
                            while ((wl_j < names->len)) {
#line 485 "src/racecheck.tr"
                                if ((({ TrStr _cmpa_t5490 = (List_TrStr_get(kinds, wl_j)); TrStr _cmpb_t5491 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t5492 = _tr_str_eqv(_cmpa_t5490, _cmpb_t5491); _tr_str_release(_cmpa_t5490); _cmpr_t5492; }) && (List_i64_get(state, wl_j) == 1LL))) {
#line 485 "src/racecheck.tr"
                                    ({ TrStr _at_t5493 = (List_TrStr_get(names, wl_j)); List_TrStr_append(wl_held, _at_t5493); _tr_str_release(_at_t5493); });
                                }
#line 486 "src/racecheck.tr"
                                wl_j = (wl_j + 1LL);
                            }
#line 487 "src/racecheck.tr"
                            List_TrStr_append(wl_held, wl_r);
#line 488 "src/racecheck.tr"
                            RcCk_rescan_held(self, wl_body, wl_held);
                        }
                        _tr_str_release(wl_r);
                    } else if (1) {
                        __auto_type _ = _t5487;
                        /* pass */
                    }
                }
            } else if (1) {
                __auto_type _ = _t5486;
                /* pass */
            }
#line 493 "src/racecheck.tr"
            List_TrStr* heldv = (void*)List_TrStr_new();
#line 494 "src/racecheck.tr"
            long long hj = 0LL;
#line 495 "src/racecheck.tr"
            while ((hj < names->len)) {
#line 496 "src/racecheck.tr"
                if ((({ TrStr _cmpa_t5494 = (List_TrStr_get(kinds, hj)); TrStr _cmpb_t5495 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t5496 = _tr_str_eqv(_cmpa_t5494, _cmpb_t5495); _tr_str_release(_cmpa_t5494); _cmpr_t5496; }) && (List_i64_get(state, hj) == 1LL))) {
#line 496 "src/racecheck.tr"
                    ({ TrStr _at_t5497 = (List_TrStr_get(names, hj)); List_TrStr_append(heldv, _at_t5497); _tr_str_release(_at_t5497); });
                }
#line 497 "src/racecheck.tr"
                hj = (hj + 1LL);
            }
#line 498 "src/racecheck.tr"
            if ((heldv->len > 0LL)) {
#line 498 "src/racecheck.tr"
                RcCk_inherit_held(self, sp, heldv);
            }
#line 499 "src/racecheck.tr"
            names = (void*)List_TrStr_new();
#line 500 "src/racecheck.tr"
            state = (void*)List_i64_new();
#line 501 "src/racecheck.tr"
            kinds = (void*)List_TrStr_new();
#line 502 "src/racecheck.tr"
            _tr_str_release(letname);
            continue;
        }
#line 503 "src/racecheck.tr"
        if (_rc_nul(call)) {
#line 503 "src/racecheck.tr"
            _tr_str_release(letname);
            continue;
        }
#line 506 "src/racecheck.tr"
        if ((!_tr_str_eqv((letname), (_tr_str_lit_len("", 0LL))))) {
#line 507 "src/racecheck.tr"
            __auto_type _t5498 = (*call);
            if (_t5498.tag == Expr_EIdent) {
                __auto_type gsrc = _t5498.data.EIdent.name;
#line 509 "src/racecheck.tr"
                long long ga = 0LL;
#line 510 "src/racecheck.tr"
                long long gn0 = guards->len;
#line 511 "src/racecheck.tr"
                while ((ga < gn0)) {
#line 512 "src/racecheck.tr"
                    if (((({ TrStr _cmpa_t5499 = (List_TrStr_get(guards, ga)); TrStr _cmpb_t5500 = (gsrc); _Bool _cmpr_t5501 = _tr_str_eqv(_cmpa_t5499, _cmpb_t5500); _tr_str_release(_cmpa_t5499); _cmpr_t5501; }) && (!List_bool_get(grel, ga))) && (!_tr_str_eqv((gsrc), (letname))))) {
#line 513 "src/racecheck.tr"
                        List_TrStr_append(guards, letname);
#line 514 "src/racecheck.tr"
                        ({ TrStr _at_t5502 = (List_TrStr_get(gmx, ga)); List_TrStr_append(gmx, _at_t5502); _tr_str_release(_at_t5502); });
#line 515 "src/racecheck.tr"
                        List_bool_append(grel, false);
#line 516 "src/racecheck.tr"
                        break;
                    }
#line 517 "src/racecheck.tr"
                    ga = (ga + 1LL);
                }
            } else if (1) {
                __auto_type _ = _t5498;
                /* pass */
            }
        }
#line 519 "src/racecheck.tr"
        __auto_type _t5503 = (*call);
        if (_t5503.tag == Expr_EMethodCall) {
            __auto_type o = _t5503.data.EMethodCall.obj;
__auto_type m = _t5503.data.EMethodCall.method;
__auto_type margs = _t5503.data.EMethodCall.args;
#line 521 "src/racecheck.tr"
            TrStr r = _tr_str_lit_len("", 0LL);
#line 522 "src/racecheck.tr"
            if ((!_rc_nul(o))) {
#line 523 "src/racecheck.tr"
                __auto_type _t5504 = (*o);
                if (_t5504.tag == Expr_EIdent) {
                    __auto_type rn = _t5504.data.EIdent.name;
                    TrStr _strtmp_t5505 = _tr_str_retain(rn);
                    _tr_str_release(r);
                    r = _strtmp_t5505;
                } else if (1) {
                    __auto_type _ = _t5504;
                    /* pass */
                }
            }
#line 526 "src/racecheck.tr"
            if (_tr_str_eqv((r), (_tr_str_lit_len("", 0LL)))) {
#line 526 "src/racecheck.tr"
                _tr_str_release(r);
                _tr_str_release(letname);
                continue;
            }
#line 527 "src/racecheck.tr"
            TrStr k = RcCk_ltype(self, self->cur, r);
#line 528 "src/racecheck.tr"
            if (((_tr_str_eqv((k), (_tr_str_lit_len("", 0LL))) && (!_rc_has(self->cur->locals, r))) && (!_rc_has(self->cur->params, r)))) {
#line 529 "src/racecheck.tr"
                long long gq = 0LL;
#line 530 "src/racecheck.tr"
                while ((gq < self->gnames->len)) {
#line 531 "src/racecheck.tr"
                    if (({ TrStr _cmpa_t5506 = (List_TrStr_get(self->gnames, gq)); TrStr _cmpb_t5507 = (r); _Bool _cmpr_t5508 = _tr_str_eqv(_cmpa_t5506, _cmpb_t5507); _tr_str_release(_cmpa_t5506); _cmpr_t5508; })) {
#line 531 "src/racecheck.tr"
                        TrStr _strtmp_t5509 = List_TrStr_get(self->gtn, gq);
                        _tr_str_release(k);
                        k = _strtmp_t5509;
                    }
#line 532 "src/racecheck.tr"
                    gq = (gq + 1LL);
                }
            }
#line 533 "src/racecheck.tr"
            if ((!((_tr_str_eqv((k), (_tr_str_lit_len("Mutex", 5LL))) || _tr_str_eqv((k), (_tr_str_lit_len("RwLock", 6LL)))) || _tr_str_eqv((k), (_tr_str_lit_len("Thread", 6LL)))))) {
#line 533 "src/racecheck.tr"
                _tr_str_release(r);
                _tr_str_release(k);
                _tr_str_release(letname);
                continue;
            }
#line 534 "src/racecheck.tr"
            if ((((margs->len != 0LL) && (!_tr_str_eqv((m), (_tr_str_lit_len("set", 3LL))))) && (!_tr_str_eqv((m), (_tr_str_lit_len("write_set", 9LL)))))) {
#line 534 "src/racecheck.tr"
                _tr_str_release(r);
                _tr_str_release(k);
                _tr_str_release(letname);
                continue;
            }
#line 535 "src/racecheck.tr"
            long long idx = (0LL - 1LL);
#line 536 "src/racecheck.tr"
            long long j = 0LL;
#line 537 "src/racecheck.tr"
            while ((j < names->len)) {
#line 538 "src/racecheck.tr"
                if (({ TrStr _cmpa_t5510 = (List_TrStr_get(names, j)); TrStr _cmpb_t5511 = (r); _Bool _cmpr_t5512 = _tr_str_eqv(_cmpa_t5510, _cmpb_t5511); _tr_str_release(_cmpa_t5510); _cmpr_t5512; })) {
#line 538 "src/racecheck.tr"
                    idx = j;
                }
#line 539 "src/racecheck.tr"
                j = (j + 1LL);
            }
#line 540 "src/racecheck.tr"
            if ((idx < 0LL)) {
#line 541 "src/racecheck.tr"
                List_TrStr_append(names, r);
#line 542 "src/racecheck.tr"
                List_i64_append(state, 0LL);
#line 543 "src/racecheck.tr"
                List_TrStr_append(kinds, k);
#line 544 "src/racecheck.tr"
                idx = (names->len - 1LL);
            }
#line 545 "src/racecheck.tr"
            long long st = List_i64_get(state, idx);
#line 546 "src/racecheck.tr"
            if (_tr_str_eqv((k), (_tr_str_lit_len("Mutex", 5LL)))) {
#line 547 "src/racecheck.tr"
                if (_tr_str_eqv((m), (_tr_str_lit_len("get", 3LL)))) {
#line 548 "src/racecheck.tr"
                    long long gj2 = 0LL;
#line 549 "src/racecheck.tr"
                    while ((gj2 < names->len)) {
#line 550 "src/racecheck.tr"
                        if (((({ TrStr _cmpa_t5513 = (List_TrStr_get(kinds, gj2)); TrStr _cmpb_t5514 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t5515 = _tr_str_eqv(_cmpa_t5513, _cmpb_t5514); _tr_str_release(_cmpa_t5513); _cmpr_t5515; }) && (List_i64_get(state, gj2) == 1LL)) && ({ TrStr _cmpa_t5516 = (List_TrStr_get(names, gj2)); TrStr _cmpb_t5517 = (r); _Bool _cmpr_t5518 = !_tr_str_eqv(_cmpa_t5516, _cmpb_t5517); _tr_str_release(_cmpa_t5516); _cmpr_t5518; }))) {
#line 553 "src/racecheck.tr"
                            TrStr lk_a = ({ TrStr _at_t5519 = (List_TrStr_get(names, gj2)); __auto_type _wr = (RcCk_lock_key(self, _at_t5519)); _tr_str_release(_at_t5519); _wr; });
#line 554 "src/racecheck.tr"
                            TrStr lk_b = RcCk_lock_key(self, r);
#line 555 "src/racecheck.tr"
                            if (((!_tr_str_eqv((lk_a), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((lk_b), (_tr_str_lit_len("", 0LL)))))) {
#line 556 "src/racecheck.tr"
                                bool pdup = false;
#line 557 "src/racecheck.tr"
                                long long pdk = 0LL;
#line 558 "src/racecheck.tr"
                                while ((pdk < self->cur->pairs_a->len)) {
#line 559 "src/racecheck.tr"
                                    if ((({ TrStr _cmpa_t5520 = (List_TrStr_get(self->cur->pairs_a, pdk)); TrStr _cmpb_t5521 = (lk_a); _Bool _cmpr_t5522 = _tr_str_eqv(_cmpa_t5520, _cmpb_t5521); _tr_str_release(_cmpa_t5520); _cmpr_t5522; }) && ({ TrStr _cmpa_t5523 = (List_TrStr_get(self->cur->pairs_b, pdk)); TrStr _cmpb_t5524 = (lk_b); _Bool _cmpr_t5525 = _tr_str_eqv(_cmpa_t5523, _cmpb_t5524); _tr_str_release(_cmpa_t5523); _cmpr_t5525; }))) {
#line 559 "src/racecheck.tr"
                                        pdup = true;
                                    }
#line 560 "src/racecheck.tr"
                                    pdk = (pdk + 1LL);
                                }
#line 561 "src/racecheck.tr"
                                if ((!pdup)) {
#line 562 "src/racecheck.tr"
                                    List_TrStr_append(self->cur->pairs_a, lk_a);
#line 563 "src/racecheck.tr"
                                    List_TrStr_append(self->cur->pairs_b, lk_b);
                                }
                            }
                        }
#line 564 "src/racecheck.tr"
                        gj2 = (gj2 + 1LL);
                    }
#line 565 "src/racecheck.tr"
                    TrStr pa = RcCk_ltarg_of(self, self->cur, r);
#line 566 "src/racecheck.tr"
                    long long ci0 = RcCk_find_class(self, pa);
#line 567 "src/racecheck.tr"
                    if (((!_tr_str_eqv((letname), (_tr_str_lit_len("", 0LL)))) && (((((_tr_str_eqv((pa), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((pa), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((pa), (_tr_str_lit_len("Set", 3LL)))) || _tr_str_eqv((pa), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((pa), (_tr_str_lit_len("Map", 3LL)))) || ((ci0 >= 0LL) && (!List_bool_get(self->class_lib, ci0)))))) {
#line 568 "src/racecheck.tr"
                        List_TrStr_append(guards, letname);
#line 569 "src/racecheck.tr"
                        List_TrStr_append(gmx, r);
#line 570 "src/racecheck.tr"
                        List_bool_append(grel, false);
                    }
#line 571 "src/racecheck.tr"
                    if ((st == 1LL)) {
#line 571 "src/racecheck.tr"
                        ({ TrStr _ord_t5526 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".get()' acquires the lock again while this thread already holds it (no `set()`/`unlock()` since the previous `get()`): the second call blocks forever.\n      FIX: finish with `", 175LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".set(v)` or `", 13LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".unlock()` before locking again, or reuse the first value.", 58LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5526); _tr_str_release(_ord_t5526); });
                    }
#line 572 "src/racecheck.tr"
                    List_i64_set(state, idx, 1LL);
                } else if ((_tr_str_eqv((m), (_tr_str_lit_len("unlock", 6LL))) || _tr_str_eqv((m), (_tr_str_lit_len("set", 3LL))))) {
#line 574 "src/racecheck.tr"
                    List_i64_set(state, idx, 0LL);
#line 575 "src/racecheck.tr"
                    long long gr = 0LL;
#line 576 "src/racecheck.tr"
                    while ((gr < guards->len)) {
#line 577 "src/racecheck.tr"
                        if (({ TrStr _cmpa_t5527 = (List_TrStr_get(gmx, gr)); TrStr _cmpb_t5528 = (r); _Bool _cmpr_t5529 = _tr_str_eqv(_cmpa_t5527, _cmpb_t5528); _tr_str_release(_cmpa_t5527); _cmpr_t5529; })) {
#line 577 "src/racecheck.tr"
                            List_bool_set(grel, gr, true);
                        }
#line 578 "src/racecheck.tr"
                        gr = (gr + 1LL);
                    }
                }
            } else if (_tr_str_eqv((k), (_tr_str_lit_len("RwLock", 6LL)))) {
#line 580 "src/racecheck.tr"
                if (_tr_str_eqv((m), (_tr_str_lit_len("read", 4LL)))) {
#line 580 "src/racecheck.tr"
                    List_i64_set(state, idx, 1LL);
                } else if ((_tr_str_eqv((m), (_tr_str_lit_len("read_unlock", 11LL))) || _tr_str_eqv((m), (_tr_str_lit_len("write_set", 9LL))))) {
#line 581 "src/racecheck.tr"
                    List_i64_set(state, idx, 0LL);
                } else if (_tr_str_eqv((m), (_tr_str_lit_len("write", 5LL)))) {
#line 583 "src/racecheck.tr"
                    if ((st == 1LL)) {
#line 583 "src/racecheck.tr"
                        ({ TrStr _ord_t5530 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".write()' takes the write lock while this thread still holds the read lock from `", 81LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".read()`: the write waits for readers (itself included) to leave, which never happens (deadlock).\n      FIX: call `", 115LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".read_unlock()` before `", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".write()`.", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5530); _tr_str_release(_ord_t5530); });
                    }
#line 584 "src/racecheck.tr"
                    List_i64_set(state, idx, 2LL);
                }
            } else if (_tr_str_eqv((k), (_tr_str_lit_len("Thread", 6LL)))) {
#line 586 "src/racecheck.tr"
                if (_tr_str_eqv((m), (_tr_str_lit_len("join", 4LL)))) {
#line 587 "src/racecheck.tr"
                    if ((st == 1LL)) {
#line 587 "src/racecheck.tr"
                        ({ TrStr _ord_t5531 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] thread '", 14LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is joined twice: joining an already-joined thread handle is undefined behaviour.\n      FIX: join each thread exactly once.", 124LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5531); _tr_str_release(_ord_t5531); });
                    }
#line 588 "src/racecheck.tr"
                    List_i64_set(state, idx, 1LL);
                }
            }
            _tr_str_release(r);
            _tr_str_release(k);
        } else if (1) {
            __auto_type _ = _t5503;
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
#line 592 "src/racecheck.tr"
    if ((((unsigned long long)(sp)) == ((unsigned long long)(0LL)))) {
#line 592 "src/racecheck.tr"
        return;
    }
#line 593 "src/racecheck.tr"
    __auto_type _t5532 = (*sp);
    if (_t5532.tag == Stmt_SLine) {
        __auto_type n = _t5532.data.SLine.n;
        self->cur_line = n;
    } else if (_t5532.tag == Stmt_SExpr) {
        __auto_type e = _t5532.data.SExpr.expr;
        RcCk_expr(self, e);
    } else if (_t5532.tag == Stmt_SLet) {
        __auto_type name = _t5532.data.SLet.name;
__auto_type is_sh = _t5532.data.SLet.is_shared;
__auto_type ty = _t5532.data.SLet.ty;
__auto_type v = _t5532.data.SLet.val;
#line 597 "src/racecheck.tr"
        ({ TrStr _apt_t5533 = _tr_str_retain(self->cur->file); RcCk_ty_check(self, ty, _apt_t5533, self->cur_line); _tr_str_release(_apt_t5533); });
#line 598 "src/racecheck.tr"
        RcCk_expr(self, v);
#line 599 "src/racecheck.tr"
        RcCk_declare(self, name);
#line 600 "src/racecheck.tr"
        TrStr tn = _tr_str_lit_len("", 0LL);
#line 601 "src/racecheck.tr"
        if ((((unsigned long long)(ty)) != ((unsigned long long)(0LL)))) {
#line 601 "src/racecheck.tr"
            TrStr _strtmp_t5534 = _tr_str_retain((*ty)->name);
            _tr_str_release(tn);
            tn = _strtmp_t5534;
        }
#line 602 "src/racecheck.tr"
        if (_tr_str_eqv((tn), (_tr_str_lit_len("", 0LL)))) {
#line 602 "src/racecheck.tr"
            TrStr _strtmp_t5535 = _rc_ctor_name(v);
            _tr_str_release(tn);
            tn = _strtmp_t5535;
        }
#line 603 "src/racecheck.tr"
        TrStr targ = _rc_ctor_arg(v);
#line 604 "src/racecheck.tr"
        if (((((unsigned long long)(ty)) != ((unsigned long long)(0LL))) && ((*ty)->args->len > 0LL))) {
#line 604 "src/racecheck.tr"
            TrStr _strtmp_t5536 = _tr_str_retain((*((AstType**)List_ptr_get((*ty)->args, 0LL)))->name);
            _tr_str_release(targ);
            targ = _strtmp_t5536;
        }
#line 605 "src/racecheck.tr"
        if ((is_sh && (!_rc_nul(v)))) {
#line 606 "src/racecheck.tr"
            __auto_type _t5537 = (*v);
            if (_t5537.tag == Expr_EIdent) {
                __auto_type src = _t5537.data.EIdent.name;
#line 608 "src/racecheck.tr"
                TrStr _strtmp_t5538 = RcCk_ltype(self, self->cur, src);
                _tr_str_release(tn);
                tn = _strtmp_t5538;
#line 609 "src/racecheck.tr"
                TrStr _strtmp_t5539 = RcCk_ltarg_of(self, self->cur, src);
                _tr_str_release(targ);
                targ = _strtmp_t5539;
            } else if (1) {
                __auto_type _ = _t5537;
                /* pass */
            }
        }
#line 611 "src/racecheck.tr"
        List_TrStr_append(self->cur->ltn, name);
#line 612 "src/racecheck.tr"
        List_TrStr_append(self->cur->ltt, tn);
#line 613 "src/racecheck.tr"
        List_TrStr_append(self->cur->ltarg, targ);
#line 614 "src/racecheck.tr"
        List_i64_append(self->cur->ldepth, self->loop_depth);
#line 615 "src/racecheck.tr"
        if (_rc_is_thread_spawn(v)) {
#line 616 "src/racecheck.tr"
            List_TrStr_append(self->cur->thr_made, name);
#line 617 "src/racecheck.tr"
            List_i64_append(self->cur->thr_line, self->cur_line);
        }
#line 618 "src/racecheck.tr"
        if (is_sh) {
#line 618 "src/racecheck.tr"
            List_TrStr_append(self->cur->shvars, name);
        }
#line 619 "src/racecheck.tr"
        if (_rc_is_lambda(v)) {
#line 619 "src/racecheck.tr"
            List_TrStr_append(self->cur->closures, name);
        }
        _tr_str_release(tn);
        _tr_str_release(targ);
    } else if (_t5532.tag == Stmt_SMultiLet) {
        __auto_type names = _t5532.data.SMultiLet.names;
__auto_type v = _t5532.data.SMultiLet.val;
#line 621 "src/racecheck.tr"
        RcCk_expr(self, v);
#line 622 "src/racecheck.tr"
        long long mi = 0LL;
#line 623 "src/racecheck.tr"
        while ((mi < names->len)) {
#line 624 "src/racecheck.tr"
            ({ TrStr _at_t5540 = (List_TrStr_get(names, mi)); RcCk_declare(self, _at_t5540); _tr_str_release(_at_t5540); });
#line 625 "src/racecheck.tr"
            mi = (mi + 1LL);
        }
    } else if (_t5532.tag == Stmt_SAssign) {
        __auto_type t = _t5532.data.SAssign.target;
__auto_type v = _t5532.data.SAssign.val;
#line 627 "src/racecheck.tr"
        RcCk_expr(self, v);
#line 628 "src/racecheck.tr"
        RcCk_expr(self, t);
#line 629 "src/racecheck.tr"
        RcCk_wpath(self, t);
#line 631 "src/racecheck.tr"
        if ((!_rc_nul(t))) {
#line 632 "src/racecheck.tr"
            __auto_type _t5541 = (*t);
            if (_t5541.tag == Expr_EIdent) {
                __auto_type bn = _t5541.data.EIdent.name;
#line 634 "src/racecheck.tr"
                if ((({ TrStr _cmpa_t5542 = (RcCk_ltype(self, self->cur, bn)); TrStr _cmpb_t5543 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t5544 = _tr_str_eqv(_cmpa_t5542, _cmpb_t5543); _tr_str_release(_cmpa_t5542); _cmpr_t5544; }) && (!_rc_has(self->cur->params, bn)))) {
#line 635 "src/racecheck.tr"
                    List_TrStr_append(self->cur->ltn, bn);
#line 636 "src/racecheck.tr"
                    ({ TrStr _ord_t5545 = (_rc_ctor_name(v)); List_TrStr_append(self->cur->ltt, _ord_t5545); _tr_str_release(_ord_t5545); });
#line 637 "src/racecheck.tr"
                    ({ TrStr _ord_t5546 = (_rc_ctor_arg(v)); List_TrStr_append(self->cur->ltarg, _ord_t5546); _tr_str_release(_ord_t5546); });
#line 638 "src/racecheck.tr"
                    List_i64_append(self->cur->ldepth, self->loop_depth);
                }
            } else if (1) {
                __auto_type _ = _t5541;
                /* pass */
            }
        }
    } else if (_t5532.tag == Stmt_SReturn) {
        __auto_type v = _t5532.data.SReturn.val;
        RcCk_expr(self, v);
    } else if (_t5532.tag == Stmt_SBreak) {
        __auto_type v = _t5532.data.SBreak.val;
        RcCk_expr(self, v);
    } else if (_t5532.tag == Stmt_SRaise) {
        __auto_type v = _t5532.data.SRaise.val;
        RcCk_expr(self, v);
    } else if (_t5532.tag == Stmt_SUnsafe) {
        __auto_type b = _t5532.data.SUnsafe.body;
        RcCk_block(self, b);
    } else if (_t5532.tag == Stmt_SIf) {
        __auto_type c = _t5532.data.SIf.cond;
__auto_type tb = _t5532.data.SIf.then_b;
__auto_type elifs = _t5532.data.SIf.elifs;
__auto_type eb = _t5532.data.SIf.else_b;
#line 645 "src/racecheck.tr"
        RcCk_expr(self, c);
#line 646 "src/racecheck.tr"
        RcCk_block(self, tb);
#line 647 "src/racecheck.tr"
        long long ei = 0LL;
#line 648 "src/racecheck.tr"
        while ((ei < elifs->len)) {
#line 649 "src/racecheck.tr"
            RcCk_expr(self, ((ElifClause*)List_ptr_get(elifs, ei))->cond);
#line 650 "src/racecheck.tr"
            RcCk_pblock(self, ((ElifClause*)List_ptr_get(elifs, ei))->body);
#line 651 "src/racecheck.tr"
            ei = (ei + 1LL);
        }
#line 652 "src/racecheck.tr"
        RcCk_block(self, eb);
    } else if (_t5532.tag == Stmt_SWhile) {
        __auto_type c = _t5532.data.SWhile.cond;
__auto_type b = _t5532.data.SWhile.body;
#line 654 "src/racecheck.tr"
        RcCk_expr(self, c);
#line 655 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth + 1LL);
#line 656 "src/racecheck.tr"
        RcCk_block(self, b);
#line 657 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth - 1LL);
    } else if (_t5532.tag == Stmt_SFor) {
        __auto_type v = _t5532.data.SFor.var;
__auto_type it = _t5532.data.SFor.iter;
__auto_type b = _t5532.data.SFor.body;
#line 659 "src/racecheck.tr"
        RcCk_expr(self, it);
#line 660 "src/racecheck.tr"
        RcCk_declare(self, v);
#line 661 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth + 1LL);
#line 662 "src/racecheck.tr"
        RcCk_block(self, b);
#line 663 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth - 1LL);
    } else if (_t5532.tag == Stmt_SForUnpack) {
        __auto_type vs = _t5532.data.SForUnpack.vars;
__auto_type it = _t5532.data.SForUnpack.iter;
__auto_type b = _t5532.data.SForUnpack.body;
#line 665 "src/racecheck.tr"
        RcCk_expr(self, it);
#line 666 "src/racecheck.tr"
        long long fi = 0LL;
#line 667 "src/racecheck.tr"
        while ((fi < vs->len)) {
#line 668 "src/racecheck.tr"
            ({ TrStr _at_t5547 = (List_TrStr_get(vs, fi)); RcCk_declare(self, _at_t5547); _tr_str_release(_at_t5547); });
#line 669 "src/racecheck.tr"
            fi = (fi + 1LL);
        }
#line 670 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth + 1LL);
#line 671 "src/racecheck.tr"
        RcCk_block(self, b);
#line 672 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth - 1LL);
    } else if (_t5532.tag == Stmt_SMatch) {
        __auto_type e = _t5532.data.SMatch.expr;
__auto_type arms = _t5532.data.SMatch.arms;
#line 674 "src/racecheck.tr"
        RcCk_expr(self, e);
#line 675 "src/racecheck.tr"
        long long ai = 0LL;
#line 676 "src/racecheck.tr"
        while ((ai < arms->len)) {
#line 677 "src/racecheck.tr"
            RcCk_expr(self, ((MatchArm*)List_ptr_get(arms, ai))->guard);
#line 678 "src/racecheck.tr"
            RcCk_pblock(self, ((MatchArm*)List_ptr_get(arms, ai))->body);
#line 679 "src/racecheck.tr"
            ai = (ai + 1LL);
        }
    } else if (_t5532.tag == Stmt_STry) {
        __auto_type tb = _t5532.data.STry.try_body;
__auto_type catches = _t5532.data.STry.catches;
__auto_type fb = _t5532.data.STry.finally_b;
#line 681 "src/racecheck.tr"
        RcCk_block(self, tb);
#line 682 "src/racecheck.tr"
        long long ci = 0LL;
#line 683 "src/racecheck.tr"
        while ((ci < catches->len)) {
#line 684 "src/racecheck.tr"
            ({ TrStr _apt_t5548 = _tr_str_retain((*((CatchClause**)List_ptr_get(catches, ci)))->err_name); RcCk_declare(self, _apt_t5548); _tr_str_release(_apt_t5548); });
#line 685 "src/racecheck.tr"
            RcCk_pblock(self, (*((CatchClause**)List_ptr_get(catches, ci)))->body);
#line 686 "src/racecheck.tr"
            ci = (ci + 1LL);
        }
#line 687 "src/racecheck.tr"
        RcCk_block(self, fb);
    } else if (_t5532.tag == Stmt_SAssert) {
        __auto_type c = _t5532.data.SAssert.cond;
__auto_type m = _t5532.data.SAssert.msg;
#line 689 "src/racecheck.tr"
        RcCk_expr(self, c);
#line 690 "src/racecheck.tr"
        RcCk_expr(self, m);
    } else if (_t5532.tag == Stmt_SWith) {
        __auto_type items = _t5532.data.SWith.items;
__auto_type aliases = _t5532.data.SWith.aliases;
__auto_type b = _t5532.data.SWith.body;
#line 692 "src/racecheck.tr"
        long long wi = 0LL;
#line 693 "src/racecheck.tr"
        while ((wi < items->len)) {
#line 694 "src/racecheck.tr"
            RcCk_expr(self, ((Expr*)List_ptr_get(items, wi)));
#line 695 "src/racecheck.tr"
            wi = (wi + 1LL);
        }
#line 696 "src/racecheck.tr"
        wi = 0LL;
#line 697 "src/racecheck.tr"
        while ((wi < aliases->len)) {
#line 698 "src/racecheck.tr"
            ({ TrStr _at_t5549 = (List_TrStr_get(aliases, wi)); RcCk_declare(self, _at_t5549); _tr_str_release(_at_t5549); });
#line 699 "src/racecheck.tr"
            wi = (wi + 1LL);
        }
#line 700 "src/racecheck.tr"
        RcCk_block(self, b);
    } else if (_t5532.tag == Stmt_SSpawn) {
        __auto_type e = _t5532.data.SSpawn.expr;
#line 702 "src/racecheck.tr"
        RcCk_spawn_expr(self, e);
    } else if (_t5532.tag == Stmt_STaskGroup) {
        __auto_type b = _t5532.data.STaskGroup.body;
#line 704 "src/racecheck.tr"
        RcCk_block(self, b);
#line 705 "src/racecheck.tr"
        self->seen_spawn = false;
    } else if (_t5532.tag == Stmt_SGpuBlock) {
        __auto_type b = _t5532.data.SGpuBlock.body;
        RcCk_block(self, b);
    } else if (_t5532.tag == Stmt_SDefer) {
        __auto_type s = _t5532.data.SDefer.stmt;
        RcCk_stmt(self, s);
    } else if (_t5532.tag == Stmt_SLocalDecl) {
        __auto_type d = _t5532.data.SLocalDecl.decl;
#line 709 "src/racecheck.tr"
        __auto_type _t5550 = (*d);
        if (_t5550.tag == Decl_DFunction) {
            __auto_type f = _t5550.data.DFunction.func;
#line 711 "src/racecheck.tr"
            long long nidx = self->fns->len;
#line 712 "src/racecheck.tr"
            ({ TrStr _apt_t5551 = _tr_str_retain(self->cur->file); RcCk_add_fn(self, f, _apt_t5551, self->cur->is_lib); _tr_str_release(_apt_t5551); });
#line 713 "src/racecheck.tr"
            if (((nidx < self->fns->len) && (!self->cur->is_lib))) {
#line 714 "src/racecheck.tr"
                RcFn* nf = ((RcFn*)List_ptr_get(self->fns, nidx));
#line 715 "src/racecheck.tr"
                long long nk = 0LL;
#line 716 "src/racecheck.tr"
                while ((nk < nf->touched->len)) {
#line 717 "src/racecheck.tr"
                    TrStr nn = List_TrStr_get(nf->touched, nk);
#line 718 "src/racecheck.tr"
                    if ((_rc_has(self->cur->locals, nn) || _rc_has(self->cur->params, nn))) {
#line 719 "src/racecheck.tr"
                        ({ __auto_type _ord_t5552 = (({ TrStr _tr_cl = (RcCk_where(self, self->cur_line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[N-3] the nested function '", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5553 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5552); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (f->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' uses '", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' from the enclosing function '", 31LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5554 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5553); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (self->cur->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', but a nested `def` does not capture the enclosing function's locals (it is an ordinary function).\n      FIX: pass '", 118LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' as a parameter, or use a `lambda` (which does capture), or move the value to module level.", 92LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5554); _tr_str_release(_ord_t5554); });
#line 720 "src/racecheck.tr"
                        _tr_str_release(nn);
                        break;
                    }
#line 721 "src/racecheck.tr"
                    nk = (nk + 1LL);
                    _tr_str_release(nn);
                }
            }
        } else if (1) {
            __auto_type _ = _t5550;
            /* pass */
        }
    } else if (1) {
        __auto_type _ = _t5532;
        /* pass */
    }
}

__attribute__((hot)) void RcCk_spawn_expr(RcCk* self, Expr* e) {
#line 727 "src/racecheck.tr"
    if (_rc_nul(e)) {
#line 727 "src/racecheck.tr"
        return;
    }
#line 728 "src/racecheck.tr"
    __auto_type _t5555 = (*e);
    if (_t5555.tag == Expr_ECall) {
        __auto_type c = _t5555.data.ECall.callee;
__auto_type args = _t5555.data.ECall.args;
#line 730 "src/racecheck.tr"
        TrStr tn = _tr_str_lit_len("", 0LL);
#line 731 "src/racecheck.tr"
        if ((!_rc_nul(c))) {
#line 732 "src/racecheck.tr"
            __auto_type _t5556 = (*c);
            if (_t5556.tag == Expr_EIdent) {
                __auto_type n = _t5556.data.EIdent.name;
                TrStr _strtmp_t5557 = _tr_str_retain(n);
                _tr_str_release(tn);
                tn = _strtmp_t5557;
            } else if (1) {
                __auto_type _ = _t5556;
                /* pass */
            }
        }
#line 735 "src/racecheck.tr"
        RcCk_record_site(self, tn, args, 0LL);
#line 736 "src/racecheck.tr"
        RcCk_expr(self, e);
        _tr_str_release(tn);
    } else if (_t5555.tag == Expr_EMethodCall) {
        __auto_type o = _t5555.data.EMethodCall.obj;
__auto_type m = _t5555.data.EMethodCall.method;
__auto_type margs = _t5555.data.EMethodCall.args;
#line 738 "src/racecheck.tr"
        TrStr r = _tr_str_lit_len("", 0LL);
#line 739 "src/racecheck.tr"
        if ((!_rc_nul(o))) {
#line 740 "src/racecheck.tr"
            __auto_type _t5558 = (*o);
            if (_t5558.tag == Expr_EIdent) {
                __auto_type rn = _t5558.data.EIdent.name;
                TrStr _strtmp_t5559 = _tr_str_retain(rn);
                _tr_str_release(r);
                r = _strtmp_t5559;
            } else if (1) {
                __auto_type _ = _t5558;
                /* pass */
            }
        }
#line 743 "src/racecheck.tr"
        if ((!_tr_str_eqv((r), (_tr_str_lit_len("", 0LL))))) {
#line 744 "src/racecheck.tr"
            RcCk_record_site(self, _tr_str_lit_len("", 0LL), margs, 0LL);
#line 745 "src/racecheck.tr"
            ((RcSite*)List_ptr_get(self->cur->sites, (self->cur->sites->len - 1LL)))->recv = _tr_str_retain(r);
#line 746 "src/racecheck.tr"
            ((RcSite*)List_ptr_get(self->cur->sites, (self->cur->sites->len - 1LL)))->meth = _tr_str_retain(m);
        }
#line 747 "src/racecheck.tr"
        RcCk_expr(self, e);
        _tr_str_release(r);
    } else if (1) {
        __auto_type _ = _t5555;
        RcCk_expr(self, e);
    }
}

__attribute__((hot)) void RcCk_record_site(RcCk* self, TrStr target, List_ptr* args, long long skip) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 751 "src/racecheck.tr"
    RcSite* s = ((RcSite*)_tr_obj_alloc(sizeof(RcSite)));
#line 752 "src/racecheck.tr"
    TrStr _sfo_t5560 = s->target;
    s->target = _tr_str_retain(target);
    _tr_str_release(_sfo_t5560);
#line 753 "src/racecheck.tr"
    { void* _cfn_t5562 = (void*)((void*)List_ptr_new()); void* _cfo_t5562 = (void*)(s->args); s->args = (List_ptr*)_cfn_t5562; _tr_ar_coll(_cfo_t5562, ({ static const _TrDropDesc _tdd_t5561 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t5561; })); }
#line 754 "src/racecheck.tr"
    long long i = skip;
#line 755 "src/racecheck.tr"
    while ((i < args->len)) {
#line 756 "src/racecheck.tr"
        ({ __auto_type _ord_t5563 = (((Expr*)List_ptr_get(args, i))); List_ptr_append(s->args, _ord_t5563); });
#line 757 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 758 "src/racecheck.tr"
    s->line = self->cur_line;
#line 759 "src/racecheck.tr"
    s->in_loop = (self->loop_depth > 0LL);
#line 760 "src/racecheck.tr"
    s->depth = self->loop_depth;
#line 761 "src/racecheck.tr"
    TrStr _sfo_t5564 = s->recv;
    s->recv = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t5564);
#line 762 "src/racecheck.tr"
    TrStr _sfo_t5565 = s->meth;
    s->meth = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t5565);
#line 763 "src/racecheck.tr"
    List_ptr_append(self->cur->sites, _tr_obj_retain(s));
#line 764 "src/racecheck.tr"
    self->seen_spawn = true;
    _tr_obj_release(s, _trdrop_RcSite);
}

__attribute__((hot)) void RcCk_exprs(RcCk* self, List_ptr* v) {
#line 767 "src/racecheck.tr"
    long long i = 0LL;
#line 768 "src/racecheck.tr"
    while ((i < v->len)) {
#line 769 "src/racecheck.tr"
        RcCk_expr(self, ((Expr*)List_ptr_get(v, i)));
#line 770 "src/racecheck.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void RcCk_comps(RcCk* self, Expr* element, List_ptr* gens) {
#line 773 "src/racecheck.tr"
    long long i = 0LL;
#line 774 "src/racecheck.tr"
    while ((i < gens->len)) {
#line 775 "src/racecheck.tr"
        ({ TrStr _apt_t5566 = _tr_str_retain((*((Comprehension**)List_ptr_get(gens, i)))->target); RcCk_declare(self, _apt_t5566); _tr_str_release(_apt_t5566); });
#line 776 "src/racecheck.tr"
        RcCk_expr(self, (*((Comprehension**)List_ptr_get(gens, i)))->iter);
#line 777 "src/racecheck.tr"
        RcCk_exprs(self, (*((Comprehension**)List_ptr_get(gens, i)))->ifs);
#line 778 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 779 "src/racecheck.tr"
    RcCk_expr(self, element);
}

__attribute__((hot)) void RcCk_expr(RcCk* self, Expr* e) {
#line 782 "src/racecheck.tr"
    if (_rc_nul(e)) {
#line 782 "src/racecheck.tr"
        return;
    }
#line 783 "src/racecheck.tr"
    __auto_type _t5567 = (*e);
    if (_t5567.tag == Expr_EIdent) {
        __auto_type n = _t5567.data.EIdent.name;
#line 785 "src/racecheck.tr"
        List_TrStr_append(self->cur->idents, n);
#line 786 "src/racecheck.tr"
        RcCk_note(self, n, false);
    } else if (_t5567.tag == Expr_EBinOp) {
        __auto_type l = _t5567.data.EBinOp.left;
__auto_type r = _t5567.data.EBinOp.right;
#line 788 "src/racecheck.tr"
        RcCk_expr(self, l);
#line 789 "src/racecheck.tr"
        RcCk_expr(self, r);
    } else if (_t5567.tag == Expr_EUnaryOp) {
        __auto_type x = _t5567.data.EUnaryOp.expr;
        RcCk_expr(self, x);
    } else if (_t5567.tag == Expr_ECall) {
        __auto_type c = _t5567.data.ECall.callee;
__auto_type args = _t5567.data.ECall.args;
#line 792 "src/racecheck.tr"
        if ((!_rc_nul(c))) {
#line 793 "src/racecheck.tr"
            __auto_type _t5568 = (*c);
            if (_t5568.tag == Expr_EIdent) {
                __auto_type fnm = _t5568.data.EIdent.name;
#line 795 "src/racecheck.tr"
                List_TrStr_append(self->cur->calls, fnm);
#line 797 "src/racecheck.tr"
                if (((_rc_has(self->cur->locals, fnm) || _rc_has(self->cur->params, fnm)) || _rc_has(self->gnames, fnm))) {
#line 797 "src/racecheck.tr"
                    List_TrStr_append(self->cur->vcalls, fnm);
                }
#line 798 "src/racecheck.tr"
                long long cai = 0LL;
#line 799 "src/racecheck.tr"
                while ((cai < args->len)) {
#line 800 "src/racecheck.tr"
                    __auto_type _t5569 = (*((Expr*)List_ptr_get(args, cai)));
                    if (_t5569.tag == Expr_EIdent) {
                        __auto_type can = _t5569.data.EIdent.name;
#line 802 "src/racecheck.tr"
                        List_TrStr_append(self->cur->ca_fn, fnm);
#line 803 "src/racecheck.tr"
                        List_i64_append(self->cur->ca_idx, cai);
#line 804 "src/racecheck.tr"
                        List_TrStr_append(self->cur->ca_name, can);
                    } else if (1) {
                        __auto_type _ = _t5569;
                        /* pass */
                    }
#line 806 "src/racecheck.tr"
                    cai = (cai + 1LL);
                }
#line 807 "src/racecheck.tr"
                if (_tr_str_eqv((fnm), (_tr_str_lit_len("await_all", 9LL)))) {
#line 808 "src/racecheck.tr"
                    long long ai = 0LL;
#line 809 "src/racecheck.tr"
                    while ((ai < args->len)) {
#line 810 "src/racecheck.tr"
                        __auto_type _t5570 = (*((Expr*)List_ptr_get(args, ai)));
                        if (_t5570.tag == Expr_ECall) {
                            __auto_type c2 = _t5570.data.ECall.callee;
__auto_type a2 = _t5570.data.ECall.args;
#line 812 "src/racecheck.tr"
                            TrStr t2 = _tr_str_lit_len("", 0LL);
#line 813 "src/racecheck.tr"
                            if ((!_rc_nul(c2))) {
#line 814 "src/racecheck.tr"
                                __auto_type _t5571 = (*c2);
                                if (_t5571.tag == Expr_EIdent) {
                                    __auto_type n2 = _t5571.data.EIdent.name;
                                    TrStr _strtmp_t5572 = _tr_str_retain(n2);
                                    _tr_str_release(t2);
                                    t2 = _strtmp_t5572;
                                } else if (1) {
                                    __auto_type _ = _t5571;
                                    /* pass */
                                }
                            }
#line 817 "src/racecheck.tr"
                            RcCk_record_site(self, t2, a2, 0LL);
                            _tr_str_release(t2);
                        } else if (1) {
                            __auto_type _ = _t5570;
                            /* pass */
                        }
#line 819 "src/racecheck.tr"
                        ai = (ai + 1LL);
                    }
                }
            } else if (1) {
                __auto_type _ = _t5568;
#line 823 "src/racecheck.tr"
                TrStr gen_direct = _tr_str_lit_len("", 0LL);
#line 824 "src/racecheck.tr"
                __auto_type _t5573 = (*c);
                if (_t5573.tag == Expr_EIndex) {
                    __auto_type gc = _t5573.data.EIndex.obj;
#line 826 "src/racecheck.tr"
                    if ((!_rc_nul(gc))) {
#line 827 "src/racecheck.tr"
                        __auto_type _t5574 = (*gc);
                        if (_t5574.tag == Expr_EIdent) {
                            __auto_type gcn = _t5574.data.EIdent.name;
#line 829 "src/racecheck.tr"
                            if ((!((_rc_has(self->cur->locals, gcn) || _rc_has(self->cur->params, gcn)) || _rc_has(self->gnames, gcn)))) {
#line 829 "src/racecheck.tr"
                                TrStr _strtmp_t5575 = _tr_str_retain(gcn);
                                _tr_str_release(gen_direct);
                                gen_direct = _strtmp_t5575;
                            }
                        } else if (1) {
                            __auto_type _ = _t5574;
                            /* pass */
                        }
                    }
                } else if (1) {
                    __auto_type _ = _t5573;
                    /* pass */
                }
#line 832 "src/racecheck.tr"
                if ((!_tr_str_eqv((gen_direct), (_tr_str_lit_len("", 0LL))))) {
#line 832 "src/racecheck.tr"
                    List_TrStr_append(self->cur->calls, gen_direct);
                } else {
#line 834 "src/racecheck.tr"
                    List_TrStr_append(self->cur->vcalls, _tr_str_lit_len("", 0LL));
#line 835 "src/racecheck.tr"
                    RcCk_expr(self, c);
                }
                _tr_str_release(gen_direct);
            }
        }
#line 836 "src/racecheck.tr"
        RcCk_exprs(self, args);
    } else if (_t5567.tag == Expr_EMethodCall) {
        __auto_type o = _t5567.data.EMethodCall.obj;
__auto_type m = _t5567.data.EMethodCall.method;
__auto_type args = _t5567.data.EMethodCall.args;
#line 838 "src/racecheck.tr"
        RcCk_expr(self, o);
#line 839 "src/racecheck.tr"
        RcCk_exprs(self, args);
#line 840 "src/racecheck.tr"
        TrStr _tr_v_recv = _rc_root(o);
#line 841 "src/racecheck.tr"
        TrStr direct = _tr_str_lit_len("", 0LL);
#line 842 "src/racecheck.tr"
        if ((!_rc_nul(o))) {
#line 843 "src/racecheck.tr"
            __auto_type _t5576 = (*o);
            if (_t5576.tag == Expr_EIdent) {
                __auto_type dn = _t5576.data.EIdent.name;
                TrStr _strtmp_t5577 = _tr_str_retain(dn);
                _tr_str_release(direct);
                direct = _strtmp_t5577;
            } else if (1) {
                __auto_type _ = _t5576;
                /* pass */
            }
        }
#line 846 "src/racecheck.tr"
        if ((!_tr_str_eqv((direct), (_tr_str_lit_len("", 0LL))))) {
#line 847 "src/racecheck.tr"
            List_TrStr_append(self->cur->mcrecv, direct);
#line 848 "src/racecheck.tr"
            List_TrStr_append(self->cur->mcname, m);
        }
#line 849 "src/racecheck.tr"
        if ((((_tr_str_eqv((m), (_tr_str_lit_len("join", 4LL))) || _tr_str_eqv((m), (_tr_str_lit_len("wait", 4LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("free", 4LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("await", 5LL))))) {
#line 849 "src/racecheck.tr"
            self->seen_spawn = false;
        }
#line 850 "src/racecheck.tr"
        if ((_tr_str_eqv((m), (_tr_str_lit_len("spawn", 5LL))) && (args->len > 0LL))) {
#line 851 "src/racecheck.tr"
            TrStr t = _tr_str_lit_len("", 0LL);
#line 852 "src/racecheck.tr"
            __auto_type _t5578 = (*((Expr*)List_ptr_get(args, 0LL)));
            if (_t5578.tag == Expr_EIdent) {
                __auto_type tn2 = _t5578.data.EIdent.name;
                TrStr _strtmp_t5579 = _tr_str_retain(tn2);
                _tr_str_release(t);
                t = _strtmp_t5579;
            } else if (_t5578.tag == Expr_EClosure) {
                __auto_type cps = _t5578.data.EClosure.params;
__auto_type cbody = _t5578.data.EClosure.body;
#line 856 "src/racecheck.tr"
                RcFn* tmp = ({ TrStr _apt_t5580 = _tr_str_retain(self->cur->file); __auto_type _wr = (_rc_new_fn(_tr_str_lit_len("", 0LL), _apt_t5580, self->cur->line, true)); _tr_str_release(_apt_t5580); _wr; });
#line 857 "src/racecheck.tr"
                long long ci = 0LL;
#line 858 "src/racecheck.tr"
                while ((ci < cps->len)) {
#line 859 "src/racecheck.tr"
                    ({ __auto_type _ord_t5581 = (((Param*)List_ptr_get(cps, ci))->name); List_TrStr_append(tmp->params, _ord_t5581); });
#line 860 "src/racecheck.tr"
                    ci = (ci + 1LL);
                }
#line 861 "src/racecheck.tr"
                RcFn* saved = _tr_obj_retain(self->cur);
#line 862 "src/racecheck.tr"
                RcFn* _cltmp_t5582 = _tr_obj_retain(tmp);
                _tr_obj_release(self->cur, _trdrop_RcFn);
                self->cur = _cltmp_t5582;
#line 863 "src/racecheck.tr"
                RcCk_block(self, cbody);
#line 864 "src/racecheck.tr"
                RcFn* _cltmp_t5583 = _tr_obj_retain(saved);
                _tr_obj_release(self->cur, _trdrop_RcFn);
                self->cur = _cltmp_t5583;
#line 865 "src/racecheck.tr"
                long long ck = 0LL;
#line 866 "src/racecheck.tr"
                while ((ck < tmp->touched->len)) {
#line 867 "src/racecheck.tr"
                    if ((({ __auto_type _ord_t5585 = (self->cur->locals); TrStr _at_t5584 = (List_TrStr_get(tmp->touched, ck)); __auto_type _wr = (_rc_has(_ord_t5585, _at_t5584)); _tr_str_release(_at_t5584); _wr; }) || ({ __auto_type _ord_t5587 = (self->cur->params); TrStr _at_t5586 = (List_TrStr_get(tmp->touched, ck)); __auto_type _wr = (_rc_has(_ord_t5587, _at_t5586)); _tr_str_release(_at_t5586); _wr; }))) {
#line 868 "src/racecheck.tr"
                        ({ __auto_type _ord_t5588 = (({ TrStr _tr_cl = (RcCk_where(self, self->cur_line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-6] the closure passed to `spawn` captures '", 46LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5589 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5588); TrStr _tr_cr = (List_TrStr_get(tmp->touched, ck)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' from the spawning function by reference: the new thread would race on it and outlive it.\n      FIX: spawn a named `def` and pass '", 132LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5590 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5589); TrStr _tr_cr = (List_TrStr_get(tmp->touched, ck)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' as an argument (an owned value, a `Shared[T]`, or a `Mutex[T]`/`Atomic[T]` handle).", 85LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5590); _tr_str_release(_ord_t5590); });
#line 869 "src/racecheck.tr"
                        break;
                    }
#line 870 "src/racecheck.tr"
                    ck = (ck + 1LL);
                }
                _tr_obj_release(tmp, _trdrop_RcFn);
                _tr_obj_release(saved, _trdrop_RcFn);
            } else if (1) {
                __auto_type _ = _t5578;
                /* pass */
            }
#line 872 "src/racecheck.tr"
            if ((!_tr_str_eqv((t), (_tr_str_lit_len("", 0LL))))) {
#line 872 "src/racecheck.tr"
                RcCk_record_site(self, t, args, 1LL);
            }
        }
#line 873 "src/racecheck.tr"
        if (((!_tr_str_eqv((_tr_v_recv), (_tr_str_lit_len("", 0LL)))) && _rc_mut_method(m))) {
#line 874 "src/racecheck.tr"
            List_TrStr_append(self->cur->wroot, _tr_v_recv);
#line 875 "src/racecheck.tr"
            ({ TrStr _ord_t5591 = (_rc_first_prop(o)); List_TrStr_append(self->cur->wprop, _ord_t5591); _tr_str_release(_ord_t5591); });
#line 876 "src/racecheck.tr"
            List_bool_append(self->cur->wafter, self->seen_spawn);
#line 877 "src/racecheck.tr"
            RcCk_note(self, _tr_v_recv, true);
        }
        _tr_str_release(_tr_v_recv);
        _tr_str_release(direct);
    } else if (_t5567.tag == Expr_EPropAccess) {
        __auto_type o = _t5567.data.EPropAccess.obj;
        RcCk_expr(self, o);
    } else if (_t5567.tag == Expr_EIndex) {
        __auto_type o = _t5567.data.EIndex.obj;
__auto_type i = _t5567.data.EIndex._tr_v_index;
#line 880 "src/racecheck.tr"
        RcCk_expr(self, o);
#line 881 "src/racecheck.tr"
        RcCk_expr(self, i);
    } else if (_t5567.tag == Expr_ECast) {
        __auto_type x = _t5567.data.ECast.expr;
        RcCk_expr(self, x);
    } else if (_t5567.tag == Expr_EFString) {
        __auto_type parts = _t5567.data.EFString.parts;
#line 884 "src/racecheck.tr"
        long long pi = 0LL;
#line 885 "src/racecheck.tr"
        while ((pi < parts->len)) {
#line 886 "src/racecheck.tr"
            if (((FStringPart*)List_ptr_get(parts, pi))->is_expr) {
#line 886 "src/racecheck.tr"
                RcCk_expr(self, ((FStringPart*)List_ptr_get(parts, pi))->expr);
            }
#line 887 "src/racecheck.tr"
            pi = (pi + 1LL);
        }
    } else if (_t5567.tag == Expr_ETryExpr) {
        __auto_type x = _t5567.data.ETryExpr.expr;
        RcCk_expr(self, x);
    } else if (_t5567.tag == Expr_EClosure) {
        __auto_type params = _t5567.data.EClosure.params;
__auto_type body = _t5567.data.EClosure.body;
#line 890 "src/racecheck.tr"
        long long ci = 0LL;
#line 891 "src/racecheck.tr"
        while ((ci < params->len)) {
#line 892 "src/racecheck.tr"
            ({ TrStr _apt_t5592 = _tr_str_retain(((Param*)List_ptr_get(params, ci))->name); RcCk_declare(self, _apt_t5592); _tr_str_release(_apt_t5592); });
#line 893 "src/racecheck.tr"
            ci = (ci + 1LL);
        }
#line 894 "src/racecheck.tr"
        RcCk_block(self, body);
    } else if (_t5567.tag == Expr_ESuperMethodCall) {
        __auto_type args = _t5567.data.ESuperMethodCall.args;
        RcCk_exprs(self, args);
    } else if (_t5567.tag == Expr_EList) {
        __auto_type items = _t5567.data.EList.items;
        RcCk_exprs(self, items);
    } else if (_t5567.tag == Expr_ESet) {
        __auto_type items = _t5567.data.ESet.items;
        RcCk_exprs(self, items);
    } else if (_t5567.tag == Expr_ETuple) {
        __auto_type items = _t5567.data.ETuple.items;
        RcCk_exprs(self, items);
    } else if (_t5567.tag == Expr_EDict) {
        __auto_type ks = _t5567.data.EDict.keys;
__auto_type vs = _t5567.data.EDict.vals;
#line 900 "src/racecheck.tr"
        RcCk_exprs(self, ks);
#line 901 "src/racecheck.tr"
        RcCk_exprs(self, vs);
    } else if (_t5567.tag == Expr_EListComp) {
        __auto_type el = _t5567.data.EListComp.element;
__auto_type gens = _t5567.data.EListComp.generators;
        RcCk_comps(self, el, gens);
    } else if (_t5567.tag == Expr_EGeneratorExpr) {
        __auto_type el = _t5567.data.EGeneratorExpr.element;
__auto_type gens = _t5567.data.EGeneratorExpr.generators;
        RcCk_comps(self, el, gens);
    } else if (_t5567.tag == Expr_ESlice) {
        __auto_type a = _t5567.data.ESlice.start;
__auto_type b = _t5567.data.ESlice.stop;
__auto_type c = _t5567.data.ESlice.step;
#line 905 "src/racecheck.tr"
        RcCk_expr(self, a);
#line 906 "src/racecheck.tr"
        RcCk_expr(self, b);
#line 907 "src/racecheck.tr"
        RcCk_expr(self, c);
    } else if (_t5567.tag == Expr_EAwait) {
        __auto_type x = _t5567.data.EAwait.expr;
#line 909 "src/racecheck.tr"
        self->cur->awaits = (self->cur->awaits + 1LL);
#line 910 "src/racecheck.tr"
        RcCk_expr(self, x);
    } else if (_t5567.tag == Expr_EYield) {
        __auto_type x = _t5567.data.EYield.expr;
        RcCk_expr(self, x);
    } else if (_t5567.tag == Expr_ETry) {
        __auto_type tb = _t5567.data.ETry.try_body;
__auto_type catches = _t5567.data.ETry.catches;
__auto_type fb = _t5567.data.ETry.finally_b;
#line 913 "src/racecheck.tr"
        RcCk_block(self, tb);
#line 914 "src/racecheck.tr"
        long long ci2 = 0LL;
#line 915 "src/racecheck.tr"
        while ((ci2 < catches->len)) {
#line 916 "src/racecheck.tr"
            RcCk_pblock(self, (*((CatchClause**)List_ptr_get(catches, ci2)))->body);
#line 917 "src/racecheck.tr"
            ci2 = (ci2 + 1LL);
        }
#line 918 "src/racecheck.tr"
        RcCk_block(self, fb);
    } else if (_t5567.tag == Expr_ERange) {
        __auto_type a = _t5567.data.ERange.start;
__auto_type b = _t5567.data.ERange.end;
#line 920 "src/racecheck.tr"
        RcCk_expr(self, a);
#line 921 "src/racecheck.tr"
        RcCk_expr(self, b);
    } else if (_t5567.tag == Expr_EIfElse) {
        __auto_type c = _t5567.data.EIfElse.cond;
__auto_type a = _t5567.data.EIfElse.then_expr;
__auto_type b = _t5567.data.EIfElse.else_expr;
#line 923 "src/racecheck.tr"
        RcCk_expr(self, c);
#line 924 "src/racecheck.tr"
        RcCk_expr(self, a);
#line 925 "src/racecheck.tr"
        RcCk_expr(self, b);
    } else if (_t5567.tag == Expr_EDo) {
        __auto_type b = _t5567.data.EDo.body;
        RcCk_block(self, b);
    } else if (_t5567.tag == Expr_EMatch) {
        __auto_type s = _t5567.data.EMatch.subj;
__auto_type arms = _t5567.data.EMatch.arms;
#line 928 "src/racecheck.tr"
        RcCk_expr(self, s);
#line 929 "src/racecheck.tr"
        long long mi = 0LL;
#line 930 "src/racecheck.tr"
        while ((mi < arms->len)) {
#line 931 "src/racecheck.tr"
            RcCk_expr(self, ((MatchArm*)List_ptr_get(arms, mi))->guard);
#line 932 "src/racecheck.tr"
            RcCk_pblock(self, ((MatchArm*)List_ptr_get(arms, mi))->body);
#line 933 "src/racecheck.tr"
            mi = (mi + 1LL);
        }
    } else if (_t5567.tag == Expr_EMacroCall) {
        __auto_type args = _t5567.data.EMacroCall.args;
        RcCk_exprs(self, args);
    } else if (_t5567.tag == Expr_ELoop) {
        __auto_type b = _t5567.data.ELoop.body;
        RcCk_block(self, b);
    } else if (_t5567.tag == Expr_EWhileExpr) {
        __auto_type c = _t5567.data.EWhileExpr.cond;
__auto_type b = _t5567.data.EWhileExpr.body;
__auto_type eb = _t5567.data.EWhileExpr.else_body;
#line 937 "src/racecheck.tr"
        RcCk_expr(self, c);
#line 938 "src/racecheck.tr"
        RcCk_block(self, b);
#line 939 "src/racecheck.tr"
        RcCk_block(self, eb);
    } else if (1) {
        __auto_type _ = _t5567;
        /* pass */
    }
}

__attribute__((hot)) void RcCk_add_method(RcCk* self, FunctionDef* f, TrStr cls, TrStr file, bool lib) {
#line 943 "src/racecheck.tr"
    ({ TrStr _at_t5593 = (({ TrStr _tr_cl = (_tr_strx_concatv((cls), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (f->name)); _tr_str_release(_tr_cl); _tr_cres; })); RcCk_add_fn_named(self, f, _at_t5593, file, lib); _tr_str_release(_at_t5593); });
}

__attribute__((hot)) void RcCk_add_fn(RcCk* self, FunctionDef* f, TrStr file, bool lib) {
#line 946 "src/racecheck.tr"
    ({ TrStr _apt_t5594 = _tr_str_retain(f->name); RcCk_add_fn_named(self, f, _apt_t5594, file, lib); _tr_str_release(_apt_t5594); });
}

__attribute__((hot)) void RcCk_add_fn_named(RcCk* self, FunctionDef* f, TrStr nm, TrStr file, bool lib) {
#line 949 "src/racecheck.tr"
    RcFn* rf = _rc_new_fn(nm, file, f->line, (lib || f->is_lib));
#line 950 "src/racecheck.tr"
    long long pi = 0LL;
#line 951 "src/racecheck.tr"
    while ((pi < f->params->len)) {
#line 952 "src/racecheck.tr"
        ({ __auto_type _ord_t5595 = (((Param*)List_ptr_get(f->params, pi))->name); List_TrStr_append(rf->params, _ord_t5595); });
#line 953 "src/racecheck.tr"
        if ((!rf->is_lib)) {
#line 953 "src/racecheck.tr"
            ({ __auto_type _ord_t5596 = (((Param*)List_ptr_get(f->params, pi))->ty); __auto_type _ord_t5597 = (f->line); RcCk_ty_check(self, _ord_t5596, file, _ord_t5597); });
        }
#line 954 "src/racecheck.tr"
        AstType** pt = ((Param*)List_ptr_get(f->params, pi))->ty;
#line 955 "src/racecheck.tr"
        if ((((unsigned long long)(pt)) != ((unsigned long long)(0LL)))) {
#line 956 "src/racecheck.tr"
            ({ __auto_type _ord_t5598 = ((*pt)->name); List_TrStr_append(rf->ptypes, _ord_t5598); });
#line 957 "src/racecheck.tr"
            if (((*pt)->args->len > 0LL)) {
#line 957 "src/racecheck.tr"
                ({ __auto_type _ord_t5599 = ((*((AstType**)List_ptr_get((*pt)->args, 0LL)))->name); List_TrStr_append(rf->pinner, _ord_t5599); });
            } else {
#line 958 "src/racecheck.tr"
                List_TrStr_append(rf->pinner, _tr_str_lit_len("", 0LL));
            }
        } else {
#line 960 "src/racecheck.tr"
            List_TrStr_append(rf->ptypes, _tr_str_lit_len("", 0LL));
#line 961 "src/racecheck.tr"
            List_TrStr_append(rf->pinner, _tr_str_lit_len("", 0LL));
        }
#line 962 "src/racecheck.tr"
        pi = (pi + 1LL);
    }
#line 963 "src/racecheck.tr"
    List_ptr_append(self->fns, _tr_obj_retain(rf));
#line 964 "src/racecheck.tr"
    if (rf->is_lib) {
#line 964 "src/racecheck.tr"
        _tr_obj_release(rf, _trdrop_RcFn);
        return;
    }
#line 965 "src/racecheck.tr"
    RcFn* saved = _tr_obj_retain(self->cur);
#line 966 "src/racecheck.tr"
    long long saved_line = self->cur_line;
#line 967 "src/racecheck.tr"
    long long saved_ld = self->loop_depth;
#line 968 "src/racecheck.tr"
    bool saved_sp = self->seen_spawn;
#line 969 "src/racecheck.tr"
    RcFn* _cltmp_t5600 = _tr_obj_retain(rf);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t5600;
#line 970 "src/racecheck.tr"
    self->cur_line = f->line;
#line 971 "src/racecheck.tr"
    self->loop_depth = 0LL;
#line 972 "src/racecheck.tr"
    self->seen_spawn = false;
#line 973 "src/racecheck.tr"
    RcCk_block(self, f->body);
#line 974 "src/racecheck.tr"
    long long tw = 0LL;
#line 975 "src/racecheck.tr"
    while ((tw < rf->thr_made->len)) {
#line 976 "src/racecheck.tr"
        if (({ __auto_type _ord_t5602 = (rf->idents); TrStr _at_t5601 = (List_TrStr_get(rf->thr_made, tw)); __auto_type _wr = ((!_rc_has(_ord_t5602, _at_t5601))); _tr_str_release(_at_t5601); _wr; })) {
#line 977 "src/racecheck.tr"
            ({ __auto_type _ord_t5603 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("W|", 2LL)), (file))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(List_i64_get(rf->thr_line, tw))))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [T-9] the Thread handle '", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5604 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5603); TrStr _tr_cr = (List_TrStr_get(rf->thr_made, tw)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is never joined, detached or used: the thread runs unsupervised and the program may exit while it is still working.\n      FIX: call `", 135LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5605 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5604); TrStr _tr_cr = (List_TrStr_get(rf->thr_made, tw)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".join()` (wait for it) or `", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5606 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5605); TrStr _tr_cr = (List_TrStr_get(rf->thr_made, tw)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".detach()` (run independently).", 31LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(rf->msgs, _ord_t5606); _tr_str_release(_ord_t5606); });
        }
#line 978 "src/racecheck.tr"
        tw = (tw + 1LL);
    }
#line 979 "src/racecheck.tr"
    RcFn* _cltmp_t5607 = _tr_obj_retain(saved);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t5607;
#line 980 "src/racecheck.tr"
    self->cur_line = saved_line;
#line 981 "src/racecheck.tr"
    self->loop_depth = saved_ld;
#line 982 "src/racecheck.tr"
    self->seen_spawn = saved_sp;
    _tr_obj_release(rf, _trdrop_RcFn);
    _tr_obj_release(saved, _trdrop_RcFn);
}

__attribute__((hot)) void RcCk_add_global(RcCk* self, TrStr name, bool is_mut, bool is_const, AstType** ty, Expr* v, TrStr df) {
#line 985 "src/racecheck.tr"
    List_TrStr_append(self->gnames, name);
#line 986 "src/racecheck.tr"
    List_TrStr_append(self->gfiles, df);
#line 987 "src/racecheck.tr"
    TrStr tn = _tr_str_lit_len("", 0LL);
#line 988 "src/racecheck.tr"
    if ((((unsigned long long)(ty)) != ((unsigned long long)(0LL)))) {
#line 988 "src/racecheck.tr"
        TrStr _strtmp_t5608 = _tr_str_retain((*ty)->name);
        _tr_str_release(tn);
        tn = _strtmp_t5608;
    }
#line 989 "src/racecheck.tr"
    if (_tr_str_eqv((tn), (_tr_str_lit_len("", 0LL)))) {
#line 989 "src/racecheck.tr"
        TrStr _strtmp_t5609 = _rc_ctor_name(v);
        _tr_str_release(tn);
        tn = _strtmp_t5609;
    }
#line 990 "src/racecheck.tr"
    bool sync = _rc_sync_ty(tn);
#line 991 "src/racecheck.tr"
    if (((!sync) && (!_tr_str_eqv((tn), (_tr_str_lit_len("", 0LL)))))) {
#line 992 "src/racecheck.tr"
        long long ci0 = RcCk_find_class(self, tn);
#line 993 "src/racecheck.tr"
        if (((ci0 >= 0LL) && List_bool_get(self->class_lib, ci0))) {
#line 993 "src/racecheck.tr"
            sync = true;
        }
    }
#line 994 "src/racecheck.tr"
    if ((_tr_str_eqv((tn), (_tr_str_lit_len("", 0LL))) && (!_rc_nul(v)))) {
#line 995 "src/racecheck.tr"
        __auto_type _t5610 = (*v);
        if (_t5610.tag == Expr_ELitInt) {
            __auto_type _ = _t5610.data.ELitInt.val;
            /* pass */
        } else if (_t5610.tag == Expr_ELitFloat) {
            __auto_type _ = _t5610.data.ELitFloat.val;
            /* pass */
        } else if (_t5610.tag == Expr_ELitStr) {
            /* pass */
        } else if (_t5610.tag == Expr_ELitBool) {
            __auto_type _ = _t5610.data.ELitBool.val;
            /* pass */
        } else if (_t5610.tag == Expr_EList) {
            __auto_type _ = _t5610.data.EList.items;
            /* pass */
        } else if (_t5610.tag == Expr_EDict) {
            /* pass */
        } else if (1) {
            __auto_type _ = _t5610;
            sync = true;
        }
    }
#line 1003 "src/racecheck.tr"
    if ((!(is_mut && (!is_const)))) {
#line 1005 "src/racecheck.tr"
        bool content_mut = (((((_tr_str_eqv((tn), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Set", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Map", 3LL)))) || (RcCk_find_class(self, tn) >= 0LL));
#line 1006 "src/racecheck.tr"
        if ((_tr_str_eqv((tn), (_tr_str_lit_len("", 0LL))) && (!_rc_nul(v)))) {
#line 1007 "src/racecheck.tr"
            __auto_type _t5611 = (*v);
            if (_t5611.tag == Expr_EList) {
                __auto_type _ = _t5611.data.EList.items;
                content_mut = true;
            } else if (_t5611.tag == Expr_EDict) {
                content_mut = true;
            } else if (_t5611.tag == Expr_ESet) {
                __auto_type _ = _t5611.data.ESet.items;
                content_mut = true;
            } else if (1) {
                __auto_type _ = _t5611;
                /* pass */
            }
        }
#line 1012 "src/racecheck.tr"
        if ((!content_mut)) {
#line 1012 "src/racecheck.tr"
            sync = true;
        }
    }
#line 1013 "src/racecheck.tr"
    List_bool_append(self->gsync, sync);
#line 1014 "src/racecheck.tr"
    List_TrStr_append(self->gtn, tn);
    _tr_str_release(tn);
}

__attribute__((hot)) long long RcCk_find_fn(RcCk* self, TrStr name) {
#line 1017 "src/racecheck.tr"
    long long i = 0LL;
#line 1018 "src/racecheck.tr"
    while ((i < self->fns->len)) {
#line 1019 "src/racecheck.tr"
        if ((_tr_str_eqv((((RcFn*)List_ptr_get(self->fns, i))->name), (name)) && (!((RcFn*)List_ptr_get(self->fns, i))->is_lib))) {
#line 1019 "src/racecheck.tr"
            return i;
        }
#line 1020 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1021 "src/racecheck.tr"
    return (0LL - 1LL);
}

__attribute__((hot)) long long RcCk_find_class(RcCk* self, TrStr name) {
#line 1024 "src/racecheck.tr"
    long long i = 0LL;
#line 1025 "src/racecheck.tr"
    while ((i < self->classes->len)) {
#line 1026 "src/racecheck.tr"
        if (_tr_str_eqv((((ClassDef*)List_ptr_get(self->classes, i))->name), (name))) {
#line 1026 "src/racecheck.tr"
            return i;
        }
#line 1027 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1028 "src/racecheck.tr"
    return (0LL - 1LL);
}

__attribute__((hot)) bool RcCk_field_plain(RcCk* self, TrStr cn, TrStr prop) {
#line 1032 "src/racecheck.tr"
    long long ci = RcCk_find_class(self, cn);
#line 1033 "src/racecheck.tr"
    if ((ci < 0LL)) {
#line 1033 "src/racecheck.tr"
        return false;
    }
#line 1034 "src/racecheck.tr"
    ClassDef* cls = ((ClassDef*)List_ptr_get(self->classes, ci));
#line 1035 "src/racecheck.tr"
    long long i = 0LL;
#line 1036 "src/racecheck.tr"
    while ((i < cls->fields->len)) {
#line 1037 "src/racecheck.tr"
        if (_tr_str_eqv((((FieldDef*)List_ptr_get(cls->fields, i))->name), (prop))) {
#line 1038 "src/racecheck.tr"
            AstType** ft = ((FieldDef*)List_ptr_get(cls->fields, i))->ty;
#line 1039 "src/racecheck.tr"
            if ((((unsigned long long)(ft)) == ((unsigned long long)(0LL)))) {
#line 1039 "src/racecheck.tr"
                return false;
            }
#line 1040 "src/racecheck.tr"
            TrStr tn = _tr_str_retain((*ft)->name);
#line 1041 "src/racecheck.tr"
            if (_rc_sync_ty(tn)) {
#line 1041 "src/racecheck.tr"
                _tr_str_release(tn);
                return false;
            }
#line 1042 "src/racecheck.tr"
            long long ni = RcCk_find_class(self, tn);
#line 1043 "src/racecheck.tr"
            if (((ni >= 0LL) && List_bool_get(self->class_lib, ni))) {
#line 1043 "src/racecheck.tr"
                _tr_str_release(tn);
                return false;
            }
#line 1044 "src/racecheck.tr"
            _tr_str_release(tn);
            return true;
        }
#line 1045 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1046 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) long long RcCk_fn_index(RcCk* self, TrStr name) {
#line 1050 "src/racecheck.tr"
    if ((!self->vtaken_ok)) {
#line 1050 "src/racecheck.tr"
        RcCk_value_taken(self);
    }
#line 1051 "src/racecheck.tr"
    if (_tr_dict_contains(self->fnmap, _tr_strz(name))) {
#line 1051 "src/racecheck.tr"
        return ((long long)(uintptr_t)_tr_dict_get(self->fnmap, _tr_strz(name)));
    }
#line 1052 "src/racecheck.tr"
    return (0LL - 1LL);
}

__attribute__((hot)) List_i64* RcCk_value_taken(RcCk* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1057 "src/racecheck.tr"
    if (self->vtaken_ok) {
#line 1057 "src/racecheck.tr"
        return self->vtaken;
    }
#line 1058 "src/racecheck.tr"
    self->vtaken_ok = true;
#line 1059 "src/racecheck.tr"
    { void* _cfn_t5613 = (void*)(_tr_dict_new(64LL)); void* _cfo_t5613 = (void*)(self->fnmap); self->fnmap = (TrMap*)_cfn_t5613; _tr_ar_coll(_cfo_t5613, ({ static const _TrDropDesc _tdd_t5612 = {_TR_DK_DICT, 0, 0}; &_tdd_t5612; })); }
#line 1060 "src/racecheck.tr"
    long long fi = (self->fns->len - 1LL);
#line 1061 "src/racecheck.tr"
    while ((fi >= 0LL)) {
#line 1062 "src/racecheck.tr"
        if ((!((RcFn*)List_ptr_get(self->fns, fi))->is_lib)) {
#line 1062 "src/racecheck.tr"
            ({ __auto_type _ord_t5614 = (((RcFn*)List_ptr_get(self->fns, fi))->name); _tr_dict_set(self->fnmap, _tr_strz(_ord_t5614), fi); });
        }
#line 1063 "src/racecheck.tr"
        fi = (fi - 1LL);
    }
#line 1064 "src/racecheck.tr"
    { void* _cfn_t5616 = (void*)((void*)List_i64_new()); void* _cfo_t5616 = (void*)(self->vtaken); self->vtaken = (List_i64*)_cfn_t5616; _tr_ar_coll(_cfo_t5616, ({ static const _TrDropDesc _tdd_t5615 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t5615; })); }
#line 1065 "src/racecheck.tr"
    long long i = 0LL;
#line 1066 "src/racecheck.tr"
    while ((i < self->fns->len)) {
#line 1067 "src/racecheck.tr"
        RcFn* f = ((RcFn*)List_ptr_get(self->fns, i));
#line 1068 "src/racecheck.tr"
        if ((!f->is_lib)) {
#line 1069 "src/racecheck.tr"
            long long j = 0LL;
#line 1070 "src/racecheck.tr"
            while ((j < f->idents->len)) {
#line 1071 "src/racecheck.tr"
                TrStr nm = List_TrStr_get(f->idents, j);
#line 1072 "src/racecheck.tr"
                if (((_tr_dict_contains(self->fnmap, _tr_strz(nm)) && (!_rc_has(f->locals, nm))) && (!_rc_has(f->params, nm)))) {
#line 1073 "src/racecheck.tr"
                    long long ni = ((long long)(uintptr_t)_tr_dict_get(self->fnmap, _tr_strz(nm)));
#line 1074 "src/racecheck.tr"
                    if ((!_rc_idx_has(self->vtaken, ni))) {
#line 1074 "src/racecheck.tr"
                        List_i64_append(self->vtaken, ni);
                    }
                }
#line 1075 "src/racecheck.tr"
                j = (j + 1LL);
                _tr_str_release(nm);
            }
        }
#line 1076 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1077 "src/racecheck.tr"
    long long tj = 0LL;
#line 1078 "src/racecheck.tr"
    while ((tj < self->top_idents->len)) {
#line 1079 "src/racecheck.tr"
        TrStr tn = List_TrStr_get(self->top_idents, tj);
#line 1080 "src/racecheck.tr"
        if (_tr_dict_contains(self->fnmap, _tr_strz(tn))) {
#line 1081 "src/racecheck.tr"
            long long tni = ((long long)(uintptr_t)_tr_dict_get(self->fnmap, _tr_strz(tn)));
#line 1082 "src/racecheck.tr"
            if ((!_rc_idx_has(self->vtaken, tni))) {
#line 1082 "src/racecheck.tr"
                List_i64_append(self->vtaken, tni);
            }
        }
#line 1083 "src/racecheck.tr"
        tj = (tj + 1LL);
        _tr_str_release(tn);
    }
#line 1084 "src/racecheck.tr"
    return self->vtaken;
}

__attribute__((hot)) bool RcCk_has_field(RcCk* self, TrStr cn, TrStr m) {
#line 1088 "src/racecheck.tr"
    long long ci = RcCk_find_class(self, cn);
#line 1089 "src/racecheck.tr"
    if ((ci < 0LL)) {
#line 1089 "src/racecheck.tr"
        return false;
    }
#line 1090 "src/racecheck.tr"
    ClassDef* cls = ((ClassDef*)List_ptr_get(self->classes, ci));
#line 1091 "src/racecheck.tr"
    long long i = 0LL;
#line 1092 "src/racecheck.tr"
    while ((i < cls->fields->len)) {
#line 1093 "src/racecheck.tr"
        if (_tr_str_eqv((((FieldDef*)List_ptr_get(cls->fields, i))->name), (m))) {
#line 1093 "src/racecheck.tr"
            return true;
        }
#line 1094 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1095 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) void RcCk_reach_add(RcCk* self, List_i64* seen, long long ni, TrStr note) {
#line 1098 "src/racecheck.tr"
    if (((ni < 0LL) || _rc_idx_has(seen, ni))) {
#line 1098 "src/racecheck.tr"
        return;
    }
#line 1099 "src/racecheck.tr"
    List_i64_append(seen, ni);
#line 1100 "src/racecheck.tr"
    List_TrStr_append(self->rnote, note);
}

__attribute__((hot)) List_i64* RcCk_reach(RcCk* self, long long ti) {
#line 1106 "src/racecheck.tr"
    List_i64* seeds = (void*)List_i64_new();
#line 1107 "src/racecheck.tr"
    List_i64_append(seeds, ti);
#line 1108 "src/racecheck.tr"
    return RcCk_reach_from(self, seeds, _tr_str_lit_len("", 0LL));
}

__attribute__((hot)) List_i64* RcCk_reach_from(RcCk* self, List_i64* seeds, TrStr note0) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1111 "src/racecheck.tr"
    List_i64* seen = (void*)List_i64_new();
#line 1112 "src/racecheck.tr"
    { void* _cfn_t5618 = (void*)((void*)List_TrStr_new()); void* _cfo_t5618 = (void*)(self->rnote); self->rnote = (List_TrStr*)_cfn_t5618; _tr_ar_coll(_cfo_t5618, ({ static const _TrDropDesc _tdd_t5617 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5617; })); }
#line 1113 "src/racecheck.tr"
    long long si = 0LL;
#line 1114 "src/racecheck.tr"
    while ((si < seeds->len)) {
#line 1115 "src/racecheck.tr"
        RcCk_reach_add(self, seen, List_i64_get(seeds, si), note0);
#line 1116 "src/racecheck.tr"
        si = (si + 1LL);
    }
#line 1117 "src/racecheck.tr"
    long long k = 0LL;
#line 1118 "src/racecheck.tr"
    while ((k < seen->len)) {
#line 1119 "src/racecheck.tr"
        RcFn* f = ({ __auto_type _ord_t5619 = (List_i64_get(seen, k)); __auto_type _wr = (((RcFn*)List_ptr_get(self->fns, _ord_t5619))); _wr; });
#line 1120 "src/racecheck.tr"
        TrStr pnote = List_TrStr_get(self->rnote, k);
#line 1121 "src/racecheck.tr"
        long long ci = 0LL;
#line 1122 "src/racecheck.tr"
        while ((ci < f->calls->len)) {
#line 1123 "src/racecheck.tr"
            ({ TrStr _at_t5620 = (List_TrStr_get(f->calls, ci)); RcCk_reach_add(self, seen, RcCk_fn_index(self, _at_t5620), pnote); _tr_str_release(_at_t5620); });
#line 1124 "src/racecheck.tr"
            ci = (ci + 1LL);
        }
#line 1125 "src/racecheck.tr"
        TrStr vname = _tr_str_lit_len("", 0LL);
#line 1126 "src/racecheck.tr"
        bool has_v = (f->vcalls->len > 0LL);
#line 1127 "src/racecheck.tr"
        if (has_v) {
#line 1127 "src/racecheck.tr"
            TrStr _strtmp_t5621 = List_TrStr_get(f->vcalls, 0LL);
            _tr_str_release(vname);
            vname = _strtmp_t5621;
        }
#line 1128 "src/racecheck.tr"
        long long mci = 0LL;
#line 1129 "src/racecheck.tr"
        while ((mci < f->mcrecv->len)) {
#line 1130 "src/racecheck.tr"
            TrStr rcv = List_TrStr_get(f->mcrecv, mci);
#line 1131 "src/racecheck.tr"
            TrStr rcn = _tr_str_lit_len("", 0LL);
#line 1132 "src/racecheck.tr"
            if (_tr_str_eqv((rcv), (_tr_str_lit_len("self", 4LL)))) {
#line 1133 "src/racecheck.tr"
                long long dot = ({ TrStr _apt_t5622 = _tr_str_retain(f->name); __auto_type _wr = (_rc_dot(_apt_t5622)); _tr_str_release(_apt_t5622); _wr; });
#line 1134 "src/racecheck.tr"
                if ((dot > 0LL)) {
#line 1134 "src/racecheck.tr"
                    TrStr _strtmp_t5623 = _tr_str_slicev((f->name), 0LL, dot);
                    _tr_str_release(rcn);
                    rcn = _strtmp_t5623;
                }
            } else {
#line 1136 "src/racecheck.tr"
                TrStr _strtmp_t5624 = RcCk_lclass(self, f, rcv);
                _tr_str_release(rcn);
                rcn = _strtmp_t5624;
#line 1137 "src/racecheck.tr"
                if (_tr_str_eqv((rcn), (_tr_str_lit_len("", 0LL)))) {
#line 1138 "src/racecheck.tr"
                    long long gj = 0LL;
#line 1139 "src/racecheck.tr"
                    while ((gj < self->gnames->len)) {
#line 1140 "src/racecheck.tr"
                        if (({ TrStr _cmpa_t5625 = (List_TrStr_get(self->gnames, gj)); TrStr _cmpb_t5626 = (rcv); _Bool _cmpr_t5627 = _tr_str_eqv(_cmpa_t5625, _cmpb_t5626); _tr_str_release(_cmpa_t5625); _cmpr_t5627; })) {
#line 1140 "src/racecheck.tr"
                            TrStr _strtmp_t5628 = List_TrStr_get(self->gtn, gj);
                            _tr_str_release(rcn);
                            rcn = _strtmp_t5628;
                        }
#line 1141 "src/racecheck.tr"
                        gj = (gj + 1LL);
                    }
                }
            }
#line 1142 "src/racecheck.tr"
            if ((!_tr_str_eqv((rcn), (_tr_str_lit_len("", 0LL))))) {
#line 1143 "src/racecheck.tr"
                long long mni = ({ TrStr _at_t5629 = (({ TrStr _tr_cl = (_tr_strx_concatv((rcn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cr = (List_TrStr_get(f->mcname, mci)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = (RcCk_fn_index(self, _at_t5629)); _tr_str_release(_at_t5629); _wr; });
#line 1144 "src/racecheck.tr"
                if ((mni >= 0LL)) {
#line 1144 "src/racecheck.tr"
                    RcCk_reach_add(self, seen, mni, pnote);
                } else if (({ TrStr _at_t5630 = (List_TrStr_get(f->mcname, mci)); __auto_type _wr = (RcCk_has_field(self, rcn, _at_t5630)); _tr_str_release(_at_t5630); _wr; })) {
#line 1147 "src/racecheck.tr"
                    if ((!has_v)) {
#line 1147 "src/racecheck.tr"
                        TrStr _strtmp_t5631 = ({ TrStr _tr_cl = (_tr_strx_concatv((rcv), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cr = (List_TrStr_get(f->mcname, mci)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
                        _tr_str_release(vname);
                        vname = _strtmp_t5631;
                    }
#line 1148 "src/racecheck.tr"
                    has_v = true;
                }
            }
#line 1149 "src/racecheck.tr"
            mci = (mci + 1LL);
            _tr_str_release(rcv);
            _tr_str_release(rcn);
        }
#line 1151 "src/racecheck.tr"
        long long ii = 0LL;
#line 1152 "src/racecheck.tr"
        while ((ii < f->idents->len)) {
#line 1153 "src/racecheck.tr"
            TrStr nm = List_TrStr_get(f->idents, ii);
#line 1154 "src/racecheck.tr"
            long long ni = RcCk_fn_index(self, nm);
#line 1155 "src/racecheck.tr"
            if ((((ni >= 0LL) && (!_rc_has(f->locals, nm))) && (!_rc_has(f->params, nm)))) {
#line 1156 "src/racecheck.tr"
                TrStr n2 = _tr_str_retain(pnote);
#line 1157 "src/racecheck.tr"
                if (_tr_str_eqv((n2), (_tr_str_lit_len("", 0LL)))) {
#line 1157 "src/racecheck.tr"
                    TrStr _strtmp_t5632 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (f->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' uses the function '", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' as a value, so the thread may call it", 39LL))); _tr_str_release(_tr_cl); _tr_cres; });
                    _tr_str_release(n2);
                    n2 = _strtmp_t5632;
                }
#line 1158 "src/racecheck.tr"
                RcCk_reach_add(self, seen, ni, n2);
                _tr_str_release(n2);
            }
#line 1159 "src/racecheck.tr"
            ii = (ii + 1LL);
            _tr_str_release(nm);
        }
#line 1160 "src/racecheck.tr"
        if (has_v) {
#line 1163 "src/racecheck.tr"
            List_i64* vt = RcCk_value_taken(self);
#line 1164 "src/racecheck.tr"
            long long vi = 0LL;
#line 1165 "src/racecheck.tr"
            while ((vi < vt->len)) {
#line 1166 "src/racecheck.tr"
                TrStr n3 = _tr_str_retain(pnote);
#line 1167 "src/racecheck.tr"
                if (_tr_str_eqv((n3), (_tr_str_lit_len("", 0LL)))) {
#line 1168 "src/racecheck.tr"
                    TrStr shown = _tr_str_retain(vname);
#line 1169 "src/racecheck.tr"
                    if (_tr_str_eqv((shown), (_tr_str_lit_len("", 0LL)))) {
#line 1169 "src/racecheck.tr"
                        TrStr _strtmp_t5633 = _tr_str_lit_len("a computed callee", 17LL);
                        _tr_str_release(shown);
                        shown = _strtmp_t5633;
                    } else {
#line 1170 "src/racecheck.tr"
                        TrStr _strtmp_t5634 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (shown))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
                        _tr_str_release(shown);
                        shown = _strtmp_t5634;
                    }
#line 1171 "src/racecheck.tr"
                    TrStr _strtmp_t5637 = ({ __auto_type _ord_t5636 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (f->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' calls the function value ", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (shown)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(", which may be '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5635 = (List_i64_get(vt, vi)); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5636); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (((RcFn*)List_ptr_get(self->fns, _ord_t5635))->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
                    _tr_str_release(n3);
                    n3 = _strtmp_t5637;
                    _tr_str_release(shown);
                }
#line 1172 "src/racecheck.tr"
                RcCk_reach_add(self, seen, List_i64_get(vt, vi), n3);
#line 1173 "src/racecheck.tr"
                vi = (vi + 1LL);
                _tr_str_release(n3);
            }
        }
#line 1174 "src/racecheck.tr"
        k = (k + 1LL);
        _tr_str_release(pnote);
        _tr_str_release(vname);
    }
#line 1175 "src/racecheck.tr"
    return seen;
}

__attribute__((hot)) void RcCk_analyze_site(RcCk* self, RcFn* f, RcSite* s) {
#line 1179 "src/racecheck.tr"
    if (((!_tr_str_eqv((s->target), (_tr_str_lit_len("", 0LL)))) && ({ __auto_type _ord_t5639 = (f->closures); TrStr _apt_t5638 = _tr_str_retain(s->target); __auto_type _wr = (_rc_has(_ord_t5639, _apt_t5638)); _tr_str_release(_apt_t5638); _wr; }))) {
#line 1180 "src/racecheck.tr"
        ({ __auto_type _ord_t5640 = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-6] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5641 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5640); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->target)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is a closure value: it captures its surrounding locals by reference into this stack frame, so a spawned thread would race on them and outlive them.\n      FIX: spawn a named `def` and pass the data it needs as arguments (an owned value, a `Shared[T]`, or a `Mutex[T]`/`Atomic[T]` handle).", 289LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t5641); _tr_str_release(_ord_t5641); });
#line 1181 "src/racecheck.tr"
        return;
    }
#line 1182 "src/racecheck.tr"
    if ((!_tr_str_eqv((s->recv), (_tr_str_lit_len("", 0LL))))) {
#line 1183 "src/racecheck.tr"
        RcCk_analyze_method_site(self, f, s);
#line 1184 "src/racecheck.tr"
        return;
    }
#line 1185 "src/racecheck.tr"
    long long ti = ({ TrStr _apt_t5642 = _tr_str_retain(s->target); __auto_type _wr = (RcCk_find_fn(self, _apt_t5642)); _tr_str_release(_apt_t5642); _wr; });
#line 1186 "src/racecheck.tr"
    if ((ti < 0LL)) {
#line 1189 "src/racecheck.tr"
        if (((!_tr_str_eqv((s->target), (_tr_str_lit_len("", 0LL)))) && ((({ __auto_type _ord_t5644 = (f->locals); TrStr _apt_t5643 = _tr_str_retain(s->target); __auto_type _wr = (_rc_has(_ord_t5644, _apt_t5643)); _tr_str_release(_apt_t5643); _wr; }) || ({ __auto_type _ord_t5646 = (f->params); TrStr _apt_t5645 = _tr_str_retain(s->target); __auto_type _wr = (_rc_has(_ord_t5646, _apt_t5645)); _tr_str_release(_apt_t5645); _wr; })) || ({ __auto_type _ord_t5648 = (self->gnames); TrStr _apt_t5647 = _tr_str_retain(s->target); __auto_type _wr = (_rc_has(_ord_t5648, _apt_t5647)); _tr_str_release(_apt_t5647); _wr; })))) {
#line 1190 "src/racecheck.tr"
            List_i64* vt = RcCk_value_taken(self);
#line 1191 "src/racecheck.tr"
            long long vi = 0LL;
#line 1192 "src/racecheck.tr"
            while ((vi < vt->len)) {
#line 1193 "src/racecheck.tr"
                List_i64* one = (void*)List_i64_new();
#line 1194 "src/racecheck.tr"
                List_i64_append(one, List_i64_get(vt, vi));
#line 1195 "src/racecheck.tr"
                ({ __auto_type _ord_t5650 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("the spawned function value '", 28LL)), (s->target))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' may be '", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5649 = (List_i64_get(vt, vi)); TrStr _at_t5651 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5650); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (((RcFn*)List_ptr_get(self->fns, _ord_t5649))->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5652 = (RcCk_reach_from(self, one, _at_t5651)); __auto_type _ord_t5653 = (s->target); RcCk_check_globals_reach(self, f, s, _ord_t5652, _ord_t5653); _tr_str_release(_at_t5651); });
#line 1196 "src/racecheck.tr"
                vi = (vi + 1LL);
            }
        }
#line 1197 "src/racecheck.tr"
        return;
    }
#line 1198 "src/racecheck.tr"
    ({ TrStr _apt_t5654 = _tr_str_retain(s->target); RcCk_check_globals(self, f, s, ti, _apt_t5654); _tr_str_release(_apt_t5654); });
#line 1200 "src/racecheck.tr"
    RcFn* tf = ((RcFn*)List_ptr_get(self->fns, ti));
#line 1201 "src/racecheck.tr"
    long long ai = 0LL;
#line 1202 "src/racecheck.tr"
    while (((ai < s->args->len) && (ai < tf->params->len))) {
#line 1203 "src/racecheck.tr"
        TrStr an = _tr_str_lit_len("", 0LL);
#line 1204 "src/racecheck.tr"
        __auto_type _t5655 = (*((Expr*)List_ptr_get(s->args, ai)));
        if (_t5655.tag == Expr_EIdent) {
            __auto_type nn = _t5655.data.EIdent.name;
            TrStr _strtmp_t5656 = _tr_str_retain(nn);
            _tr_str_release(an);
            an = _strtmp_t5656;
        } else if (1) {
            __auto_type _ = _t5655;
            /* pass */
        }
#line 1207 "src/racecheck.tr"
        TrStr ptn = List_TrStr_get(tf->ptypes, ai);
#line 1208 "src/racecheck.tr"
        if ((!_tr_str_eqv((an), (_tr_str_lit_len("", 0LL))))) {
#line 1209 "src/racecheck.tr"
            long long cnt = 0LL;
#line 1210 "src/racecheck.tr"
            long long si = 0LL;
#line 1211 "src/racecheck.tr"
            while ((si < f->sites->len)) {
#line 1212 "src/racecheck.tr"
                long long oa = 0LL;
#line 1213 "src/racecheck.tr"
                while ((oa < ((RcSite*)List_ptr_get(f->sites, si))->args->len)) {
#line 1214 "src/racecheck.tr"
                    __auto_type _t5657 = (*((Expr*)List_ptr_get(((RcSite*)List_ptr_get(f->sites, si))->args, oa)));
                    if (_t5657.tag == Expr_EIdent) {
                        __auto_type on = _t5657.data.EIdent.name;
#line 1216 "src/racecheck.tr"
                        if (_tr_str_eqv((on), (an))) {
#line 1216 "src/racecheck.tr"
                            cnt = (cnt + 1LL);
                        }
                    } else if (1) {
                        __auto_type _ = _t5657;
                        /* pass */
                    }
#line 1218 "src/racecheck.tr"
                    oa = (oa + 1LL);
                }
#line 1219 "src/racecheck.tr"
                si = (si + 1LL);
            }
#line 1220 "src/racecheck.tr"
            bool is_sh = (_rc_has(f->shvars, an) || ({ TrStr _cmpa_t5658 = (RcCk_ltype(self, f, an)); TrStr _cmpb_t5659 = (_tr_str_lit_len("Shared", 6LL)); _Bool _cmpr_t5660 = _tr_str_eqv(_cmpa_t5658, _cmpb_t5659); _tr_str_release(_cmpa_t5658); _cmpr_t5660; }));
#line 1221 "src/racecheck.tr"
            if (((is_sh && (!_tr_str_eqv((ptn), (_tr_str_lit_len("Shared", 6LL))))) && (!_tr_str_eqv((ptn), (_tr_str_lit_len("", 0LL)))))) {
#line 1222 "src/racecheck.tr"
                ({ __auto_type _ord_t5661 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-10] '", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (an)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is a `Shared` handle but '", 28LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5662 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5661); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->target)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' declares parameter '", 22LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5663 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5662); TrStr _tr_cr = (List_TrStr_get(tf->params, ai)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (ptn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("': the thread would be handed the shared control block where it expects the object itself (a type confusion).\n      FIX: declare the worker's parameter as `", 156LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5664 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5663); TrStr _tr_cr = (List_TrStr_get(tf->params, ai)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": Shared[", 9LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (ptn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("]`.", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t5664); _tr_str_release(_ord_t5664); });
#line 1223 "src/racecheck.tr"
                ai = (ai + 1LL);
#line 1224 "src/racecheck.tr"
                _tr_str_release(an);
                _tr_str_release(ptn);
                continue;
            }
#line 1225 "src/racecheck.tr"
            long long dd = RcCk_ldepth_of(self, f, an);
#line 1226 "src/racecheck.tr"
            bool multi = ((((cnt >= 2LL) || is_sh) || _tr_str_eqv((ptn), (_tr_str_lit_len("Shared", 6LL)))) || ((dd >= 0LL) && (s->depth > dd)));
#line 1227 "src/racecheck.tr"
            if (multi) {
#line 1228 "src/racecheck.tr"
                RcCk_check_shared_writes(self, f, s, tf, ai, an);
#line 1229 "src/racecheck.tr"
                if ((is_sh || _tr_str_eqv((ptn), (_tr_str_lit_len("Shared", 6LL))))) {
#line 1229 "src/racecheck.tr"
                    RcCk_check_parent_writes(self, f, s, an);
                }
            }
        } else if (_tr_str_eqv((ptn), (_tr_str_lit_len("Shared", 6LL)))) {
#line 1232 "src/racecheck.tr"
            RcCk_check_shared_writes(self, f, s, tf, ai, _tr_str_lit_len("a shared handle", 15LL));
        }
#line 1233 "src/racecheck.tr"
        ai = (ai + 1LL);
        _tr_str_release(an);
        _tr_str_release(ptn);
    }
}

__attribute__((hot)) void RcCk_analyze_method_site(RcCk* self, RcFn* f, RcSite* s) {
#line 1237 "src/racecheck.tr"
    TrStr cn = ({ TrStr _apt_t5665 = _tr_str_retain(s->recv); __auto_type _wr = (RcCk_lclass(self, f, _apt_t5665)); _tr_str_release(_apt_t5665); _wr; });
#line 1238 "src/racecheck.tr"
    if (_tr_str_eqv((cn), (_tr_str_lit_len("", 0LL)))) {
#line 1238 "src/racecheck.tr"
        _tr_str_release(cn);
        return;
    }
#line 1239 "src/racecheck.tr"
    long long mi = ({ TrStr _at_t5666 = (({ TrStr _tr_cl = (_tr_strx_concatv((cn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->meth)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (RcCk_find_fn(self, _at_t5666)); _tr_str_release(_at_t5666); _wr; });
#line 1240 "src/racecheck.tr"
    if ((mi < 0LL)) {
#line 1240 "src/racecheck.tr"
        _tr_str_release(cn);
        return;
    }
#line 1241 "src/racecheck.tr"
    ({ TrStr _at_t5667 = (({ TrStr _tr_cl = (_tr_strx_concatv((cn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->meth)); _tr_str_release(_tr_cl); _tr_cres; })); RcCk_check_globals(self, f, s, mi, _at_t5667); _tr_str_release(_at_t5667); });
#line 1242 "src/racecheck.tr"
    long long cnt = 0LL;
#line 1243 "src/racecheck.tr"
    long long si = 0LL;
#line 1244 "src/racecheck.tr"
    while ((si < f->sites->len)) {
#line 1245 "src/racecheck.tr"
        if (({ __auto_type _ord_t5668 = (((RcSite*)List_ptr_get(f->sites, si))->recv); __auto_type _wr = (_tr_str_eqv((_ord_t5668), (s->recv))); _wr; })) {
#line 1245 "src/racecheck.tr"
            cnt = (cnt + 1LL);
        }
#line 1246 "src/racecheck.tr"
        si = (si + 1LL);
    }
#line 1247 "src/racecheck.tr"
    bool is_sh = (({ __auto_type _ord_t5670 = (f->shvars); TrStr _apt_t5669 = _tr_str_retain(s->recv); __auto_type _wr = (_rc_has(_ord_t5670, _apt_t5669)); _tr_str_release(_apt_t5669); _wr; }) || ({ TrStr _apt_t5671 = _tr_str_retain(s->recv); __auto_type _wr = (({ TrStr _cmpa_t5672 = (RcCk_ltype(self, f, _apt_t5671)); TrStr _cmpb_t5673 = (_tr_str_lit_len("Shared", 6LL)); _Bool _cmpr_t5674 = _tr_str_eqv(_cmpa_t5672, _cmpb_t5673); _tr_str_release(_cmpa_t5672); _cmpr_t5674; })); _tr_str_release(_apt_t5671); _wr; }));
#line 1248 "src/racecheck.tr"
    long long dd = ({ TrStr _apt_t5675 = _tr_str_retain(s->recv); __auto_type _wr = (RcCk_ldepth_of(self, f, _apt_t5675)); _tr_str_release(_apt_t5675); _wr; });
#line 1249 "src/racecheck.tr"
    if ((!(((cnt >= 2LL) || is_sh) || ((dd >= 0LL) && (s->depth > dd))))) {
#line 1249 "src/racecheck.tr"
        _tr_str_release(cn);
        return;
    }
#line 1250 "src/racecheck.tr"
    RcFn* mf = ((RcFn*)List_ptr_get(self->fns, mi));
#line 1251 "src/racecheck.tr"
    long long k = 0LL;
#line 1252 "src/racecheck.tr"
    while ((k < mf->wroot->len)) {
#line 1253 "src/racecheck.tr"
        if (((({ TrStr _cmpa_t5676 = (List_TrStr_get(mf->wroot, k)); TrStr _cmpb_t5677 = (_tr_str_lit_len("self", 4LL)); _Bool _cmpr_t5678 = _tr_str_eqv(_cmpa_t5676, _cmpb_t5677); _tr_str_release(_cmpa_t5676); _cmpr_t5678; }) && ({ TrStr _cmpa_t5679 = (List_TrStr_get(mf->wprop, k)); TrStr _cmpb_t5680 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t5681 = !_tr_str_eqv(_cmpa_t5679, _cmpb_t5680); _tr_str_release(_cmpa_t5679); _cmpr_t5681; })) && ({ TrStr _at_t5682 = (List_TrStr_get(mf->wprop, k)); __auto_type _wr = (RcCk_field_plain(self, cn, _at_t5682)); _tr_str_release(_at_t5682); _wr; }))) {
#line 1254 "src/racecheck.tr"
            ({ TrStr _ord_t5683 = (List_TrStr_get(mf->wprop, k)); __auto_type _ord_t5684 = (s->recv); RcCk_shared_msg(self, f, s, mf, cn, _ord_t5683, _ord_t5684); _tr_str_release(_ord_t5683); });
#line 1255 "src/racecheck.tr"
            _tr_str_release(cn);
            return;
        }
#line 1256 "src/racecheck.tr"
        k = (k + 1LL);
    }
#line 1257 "src/racecheck.tr"
    if (is_sh) {
#line 1257 "src/racecheck.tr"
        ({ TrStr _apt_t5685 = _tr_str_retain(s->recv); RcCk_check_parent_writes(self, f, s, _apt_t5685); _tr_str_release(_apt_t5685); });
    }
    _tr_str_release(cn);
}

__attribute__((hot)) void RcCk_check_parent_writes(RcCk* self, RcFn* f, RcSite* s, TrStr an) {
#line 1261 "src/racecheck.tr"
    TrStr cn = RcCk_lclass(self, f, an);
#line 1262 "src/racecheck.tr"
    if (_tr_str_eqv((cn), (_tr_str_lit_len("", 0LL)))) {
#line 1262 "src/racecheck.tr"
        _tr_str_release(cn);
        return;
    }
#line 1263 "src/racecheck.tr"
    long long k = 0LL;
#line 1264 "src/racecheck.tr"
    while ((k < f->wroot->len)) {
#line 1265 "src/racecheck.tr"
        if ((((({ TrStr _cmpa_t5686 = (List_TrStr_get(f->wroot, k)); TrStr _cmpb_t5687 = (an); _Bool _cmpr_t5688 = _tr_str_eqv(_cmpa_t5686, _cmpb_t5687); _tr_str_release(_cmpa_t5686); _cmpr_t5688; }) && List_bool_get(f->wafter, k)) && ({ TrStr _cmpa_t5689 = (List_TrStr_get(f->wprop, k)); TrStr _cmpb_t5690 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t5691 = !_tr_str_eqv(_cmpa_t5689, _cmpb_t5690); _tr_str_release(_cmpa_t5689); _cmpr_t5691; })) && ({ TrStr _at_t5692 = (List_TrStr_get(f->wprop, k)); __auto_type _wr = (RcCk_field_plain(self, cn, _at_t5692)); _tr_str_release(_at_t5692); _wr; }))) {
#line 1266 "src/racecheck.tr"
            ({ __auto_type _ord_t5693 = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-8] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5694 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5693); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (f->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' writes the plain field '", 26LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5695 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5694); TrStr _tr_cr = (List_TrStr_get(f->wprop, k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' of '", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (an)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' while a spawned thread holds the same shared object: the two threads race on that field.\n      FIX: make '", 108LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5696 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5695); TrStr _tr_cr = (List_TrStr_get(f->wprop, k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' an `Atomic[T]` or guard the object with a `Mutex[T]`, or finish the writes before spawning / after the threads are joined.", 124LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t5696); _tr_str_release(_ord_t5696); });
#line 1267 "src/racecheck.tr"
            _tr_str_release(cn);
            return;
        }
#line 1268 "src/racecheck.tr"
        k = (k + 1LL);
    }
    _tr_str_release(cn);
}

__attribute__((hot)) void RcCk_check_globals(RcCk* self, RcFn* f, RcSite* s, long long ti, TrStr label) {
#line 1271 "src/racecheck.tr"
    RcCk_check_globals_reach(self, f, s, RcCk_reach(self, ti), label);
}

__attribute__((hot)) void RcCk_check_globals_reach(RcCk* self, RcFn* f, RcSite* s, List_i64* reach, TrStr label) {
#line 1275 "src/racecheck.tr"
    long long gi = 0LL;
#line 1276 "src/racecheck.tr"
    while ((gi < self->gnames->len)) {
#line 1277 "src/racecheck.tr"
        if ((!List_bool_get(self->gsync, gi))) {
#line 1278 "src/racecheck.tr"
            TrStr g = List_TrStr_get(self->gnames, gi);
#line 1279 "src/racecheck.tr"
            bool wr = false;
#line 1280 "src/racecheck.tr"
            bool rd = false;
#line 1281 "src/racecheck.tr"
            bool called = false;
#line 1282 "src/racecheck.tr"
            bool mwrites = false;
#line 1283 "src/racecheck.tr"
            bool wdirect = false;
#line 1284 "src/racecheck.tr"
            TrStr wnote = _tr_str_lit_len("", 0LL);
#line 1285 "src/racecheck.tr"
            TrStr wfn = _tr_str_lit_len("", 0LL);
#line 1286 "src/racecheck.tr"
            long long ri = 0LL;
#line 1287 "src/racecheck.tr"
            while ((ri < reach->len)) {
#line 1288 "src/racecheck.tr"
                RcFn* rf = ({ __auto_type _ord_t5697 = (List_i64_get(reach, ri)); __auto_type _wr = (((RcFn*)List_ptr_get(self->fns, _ord_t5697))); _wr; });
#line 1289 "src/racecheck.tr"
                long long ti2 = 0LL;
#line 1290 "src/racecheck.tr"
                while ((ti2 < rf->touched->len)) {
#line 1291 "src/racecheck.tr"
                    if (({ TrStr _cmpa_t5698 = (List_TrStr_get(rf->touched, ti2)); TrStr _cmpb_t5699 = (g); _Bool _cmpr_t5700 = _tr_str_eqv(_cmpa_t5698, _cmpb_t5699); _tr_str_release(_cmpa_t5698); _cmpr_t5700; })) {
#line 1292 "src/racecheck.tr"
                        if (List_bool_get(rf->touched_w, ti2)) {
#line 1293 "src/racecheck.tr"
                            wr = true;
#line 1294 "src/racecheck.tr"
                            if (((ri < self->rnote->len) && ({ TrStr _cmpa_t5701 = (List_TrStr_get(self->rnote, ri)); TrStr _cmpb_t5702 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t5703 = !_tr_str_eqv(_cmpa_t5701, _cmpb_t5702); _tr_str_release(_cmpa_t5701); _cmpr_t5703; }))) {
#line 1295 "src/racecheck.tr"
                                if (_tr_str_eqv((wnote), (_tr_str_lit_len("", 0LL)))) {
#line 1296 "src/racecheck.tr"
                                    TrStr _strtmp_t5704 = List_TrStr_get(self->rnote, ri);
                                    _tr_str_release(wnote);
                                    wnote = _strtmp_t5704;
#line 1297 "src/racecheck.tr"
                                    TrStr _strtmp_t5705 = _tr_str_retain(rf->name);
                                    _tr_str_release(wfn);
                                    wfn = _strtmp_t5705;
                                }
                            } else {
#line 1298 "src/racecheck.tr"
                                wdirect = true;
                            }
                        } else {
#line 1299 "src/racecheck.tr"
                            rd = true;
                        }
                    }
#line 1300 "src/racecheck.tr"
                    ti2 = (ti2 + 1LL);
                }
#line 1301 "src/racecheck.tr"
                if (({ TrStr _at_t5706 = (List_TrStr_get(self->gtn, gi)); __auto_type _wr = ((RcCk_find_class(self, _at_t5706) >= 0LL)); _tr_str_release(_at_t5706); _wr; })) {
#line 1303 "src/racecheck.tr"
                    long long mq = 0LL;
#line 1304 "src/racecheck.tr"
                    while ((mq < rf->mcrecv->len)) {
#line 1305 "src/racecheck.tr"
                        if (((({ TrStr _cmpa_t5707 = (List_TrStr_get(rf->mcrecv, mq)); TrStr _cmpb_t5708 = (g); _Bool _cmpr_t5709 = _tr_str_eqv(_cmpa_t5707, _cmpb_t5708); _tr_str_release(_cmpa_t5707); _cmpr_t5709; }) && (!_rc_has(rf->locals, g))) && (!_rc_has(rf->params, g)))) {
#line 1305 "src/racecheck.tr"
                            called = true;
                        }
#line 1306 "src/racecheck.tr"
                        mq = (mq + 1LL);
                    }
#line 1307 "src/racecheck.tr"
                    TrStr pre = ({ TrStr _tr_cl = (List_TrStr_get(self->gtn, gi)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 1308 "src/racecheck.tr"
                    if ((({ __auto_type _ord_t5710 = (_tr_str_lenv((rf->name))); __auto_type _wr = ((_ord_t5710 > _tr_str_lenv((pre)))); _wr; }) && ({ __auto_type _ord_t5711 = (_tr_str_lenv((pre))); __auto_type _wr = (({ TrStr _cmpa_t5712 = (_tr_str_slicev((rf->name), 0LL, _ord_t5711)); TrStr _cmpb_t5713 = (pre); _Bool _cmpr_t5714 = _tr_str_eqv(_cmpa_t5712, _cmpb_t5713); _tr_str_release(_cmpa_t5712); _cmpr_t5714; })); _wr; }))) {
#line 1309 "src/racecheck.tr"
                        long long mk = 0LL;
#line 1310 "src/racecheck.tr"
                        while ((mk < rf->wroot->len)) {
#line 1311 "src/racecheck.tr"
                            if (((({ TrStr _cmpa_t5715 = (List_TrStr_get(rf->wroot, mk)); TrStr _cmpb_t5716 = (_tr_str_lit_len("self", 4LL)); _Bool _cmpr_t5717 = _tr_str_eqv(_cmpa_t5715, _cmpb_t5716); _tr_str_release(_cmpa_t5715); _cmpr_t5717; }) && ({ TrStr _cmpa_t5718 = (List_TrStr_get(rf->wprop, mk)); TrStr _cmpb_t5719 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t5720 = !_tr_str_eqv(_cmpa_t5718, _cmpb_t5719); _tr_str_release(_cmpa_t5718); _cmpr_t5720; })) && ({ TrStr _ord_t5721 = (List_TrStr_get(self->gtn, gi)); TrStr _ord_t5722 = (List_TrStr_get(rf->wprop, mk)); __auto_type _wr = (RcCk_field_plain(self, _ord_t5721, _ord_t5722)); _tr_str_release(_ord_t5721); _tr_str_release(_ord_t5722); _wr; }))) {
#line 1311 "src/racecheck.tr"
                                mwrites = true;
                            }
#line 1312 "src/racecheck.tr"
                            mk = (mk + 1LL);
                        }
                    }
                }
#line 1313 "src/racecheck.tr"
                ri = (ri + 1LL);
            }
#line 1314 "src/racecheck.tr"
            if ((called && mwrites)) {
#line 1314 "src/racecheck.tr"
                wr = true;
            }
#line 1315 "src/racecheck.tr"
            if ((rd && (!wr))) {
#line 1316 "src/racecheck.tr"
                long long fi = 0LL;
#line 1317 "src/racecheck.tr"
                while ((fi < self->fns->len)) {
#line 1318 "src/racecheck.tr"
                    RcFn* of = ((RcFn*)List_ptr_get(self->fns, fi));
#line 1319 "src/racecheck.tr"
                    if ((!of->is_lib)) {
#line 1320 "src/racecheck.tr"
                        long long oi = 0LL;
#line 1321 "src/racecheck.tr"
                        while ((oi < of->touched->len)) {
#line 1322 "src/racecheck.tr"
                            if (((({ TrStr _cmpa_t5723 = (List_TrStr_get(of->touched, oi)); TrStr _cmpb_t5724 = (g); _Bool _cmpr_t5725 = _tr_str_eqv(_cmpa_t5723, _cmpb_t5724); _tr_str_release(_cmpa_t5723); _cmpr_t5725; }) && List_bool_get(of->touched_w, oi)) && List_bool_get(of->touched_after, oi))) {
#line 1322 "src/racecheck.tr"
                                wr = true;
                            }
#line 1323 "src/racecheck.tr"
                            oi = (oi + 1LL);
                        }
                    }
#line 1324 "src/racecheck.tr"
                    fi = (fi + 1LL);
                }
            }
#line 1325 "src/racecheck.tr"
            if (((wr && (!wdirect)) && (!_tr_str_eqv((wnote), (_tr_str_lit_len("", 0LL)))))) {
#line 1326 "src/racecheck.tr"
                ({ TrStr _ord_t5726 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-8] the spawned function '", 28LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (label)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' may write the module-level mutable '", 38LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (g)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' through a function value: ", 28LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wnote)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(", and '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wfn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' writes '", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (g)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which is plain data shared by every thread (a data race).\n      FIX: make '", 78LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (g)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' an `Atomic[T]` or a `Mutex[T]`/`RwLock[T]`, or call '", 55LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wfn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' directly instead of through a function value so the race checker can follow it.", 81LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t5726); _tr_str_release(_ord_t5726); });
            } else if (wr) {
#line 1328 "src/racecheck.tr"
                ({ TrStr _ord_t5727 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-8] the spawned function '", 28LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (label)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' uses the module-level mutable '", 33LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (g)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which is plain data shared by every thread: concurrent access is a data race.\n      FIX: make '", 98LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (g)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' an `Atomic[T]` (counters/flags), a `Mutex[T]`/`RwLock[T]` (compound state), or pass the state to the thread explicitly.", 121LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t5727); _tr_str_release(_ord_t5727); });
            } else if (rd) {
#line 1330 "src/racecheck.tr"
                /* pass */
            }
        }
#line 1331 "src/racecheck.tr"
        gi = (gi + 1LL);
    }
}

__attribute__((hot)) TrStr RcCk_param_write_prop(RcCk* self, long long fi, TrStr pname, TrStr cn, long long depth) {
#line 1336 "src/racecheck.tr"
    RcFn* tf = ((RcFn*)List_ptr_get(self->fns, fi));
#line 1337 "src/racecheck.tr"
    long long wi = 0LL;
#line 1338 "src/racecheck.tr"
    while ((wi < tf->wroot->len)) {
#line 1339 "src/racecheck.tr"
        if (((({ TrStr _cmpa_t5728 = (List_TrStr_get(tf->wroot, wi)); TrStr _cmpb_t5729 = (pname); _Bool _cmpr_t5730 = _tr_str_eqv(_cmpa_t5728, _cmpb_t5729); _tr_str_release(_cmpa_t5728); _cmpr_t5730; }) && ({ TrStr _cmpa_t5731 = (List_TrStr_get(tf->wprop, wi)); TrStr _cmpb_t5732 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t5733 = !_tr_str_eqv(_cmpa_t5731, _cmpb_t5732); _tr_str_release(_cmpa_t5731); _cmpr_t5733; })) && ({ TrStr _at_t5734 = (List_TrStr_get(tf->wprop, wi)); __auto_type _wr = (RcCk_field_plain(self, cn, _at_t5734)); _tr_str_release(_at_t5734); _wr; }))) {
#line 1339 "src/racecheck.tr"
            TrStr _trret762 = List_TrStr_get(tf->wprop, wi);
            return _trret762;
        }
#line 1340 "src/racecheck.tr"
        wi = (wi + 1LL);
    }
#line 1341 "src/racecheck.tr"
    long long mi = 0LL;
#line 1342 "src/racecheck.tr"
    while ((mi < tf->mcrecv->len)) {
#line 1343 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5735 = (List_TrStr_get(tf->mcrecv, mi)); TrStr _cmpb_t5736 = (pname); _Bool _cmpr_t5737 = _tr_str_eqv(_cmpa_t5735, _cmpb_t5736); _tr_str_release(_cmpa_t5735); _cmpr_t5737; })) {
#line 1344 "src/racecheck.tr"
            long long mf = ({ TrStr _at_t5738 = (({ TrStr _tr_cl = (_tr_strx_concatv((cn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cr = (List_TrStr_get(tf->mcname, mi)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = (RcCk_find_fn(self, _at_t5738)); _tr_str_release(_at_t5738); _wr; });
#line 1345 "src/racecheck.tr"
            if ((mf >= 0LL)) {
#line 1346 "src/racecheck.tr"
                RcFn* mfn = ((RcFn*)List_ptr_get(self->fns, mf));
#line 1347 "src/racecheck.tr"
                long long k = 0LL;
#line 1348 "src/racecheck.tr"
                while ((k < mfn->wroot->len)) {
#line 1349 "src/racecheck.tr"
                    if (((({ TrStr _cmpa_t5739 = (List_TrStr_get(mfn->wroot, k)); TrStr _cmpb_t5740 = (_tr_str_lit_len("self", 4LL)); _Bool _cmpr_t5741 = _tr_str_eqv(_cmpa_t5739, _cmpb_t5740); _tr_str_release(_cmpa_t5739); _cmpr_t5741; }) && ({ TrStr _cmpa_t5742 = (List_TrStr_get(mfn->wprop, k)); TrStr _cmpb_t5743 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t5744 = !_tr_str_eqv(_cmpa_t5742, _cmpb_t5743); _tr_str_release(_cmpa_t5742); _cmpr_t5744; })) && ({ TrStr _at_t5745 = (List_TrStr_get(mfn->wprop, k)); __auto_type _wr = (RcCk_field_plain(self, cn, _at_t5745)); _tr_str_release(_at_t5745); _wr; }))) {
#line 1349 "src/racecheck.tr"
                        TrStr _trret763 = List_TrStr_get(mfn->wprop, k);
                        return _trret763;
                    }
#line 1350 "src/racecheck.tr"
                    k = (k + 1LL);
                }
            }
        }
#line 1351 "src/racecheck.tr"
        mi = (mi + 1LL);
    }
#line 1352 "src/racecheck.tr"
    if ((depth < 4LL)) {
#line 1353 "src/racecheck.tr"
        long long ci = 0LL;
#line 1354 "src/racecheck.tr"
        while ((ci < tf->ca_fn->len)) {
#line 1355 "src/racecheck.tr"
            if (({ TrStr _cmpa_t5746 = (List_TrStr_get(tf->ca_name, ci)); TrStr _cmpb_t5747 = (pname); _Bool _cmpr_t5748 = _tr_str_eqv(_cmpa_t5746, _cmpb_t5747); _tr_str_release(_cmpa_t5746); _cmpr_t5748; })) {
#line 1356 "src/racecheck.tr"
                long long ni = ({ TrStr _at_t5749 = (List_TrStr_get(tf->ca_fn, ci)); __auto_type _wr = (RcCk_find_fn(self, _at_t5749)); _tr_str_release(_at_t5749); _wr; });
#line 1357 "src/racecheck.tr"
                if (((ni >= 0LL) && ({ __auto_type _ord_t5750 = (List_i64_get(tf->ca_idx, ci)); __auto_type _wr = ((_ord_t5750 < ((RcFn*)List_ptr_get(self->fns, ni))->params->len)); _wr; }))) {
#line 1358 "src/racecheck.tr"
                    TrStr r = ({ __auto_type _ord_t5751 = (List_i64_get(tf->ca_idx, ci)); TrStr _at_t5752 = (List_TrStr_get(((RcFn*)List_ptr_get(self->fns, ni))->params, _ord_t5751)); __auto_type _wr = (RcCk_param_write_prop(self, ni, _at_t5752, cn, (depth + 1LL))); _tr_str_release(_at_t5752); _wr; });
#line 1359 "src/racecheck.tr"
                    if ((!_tr_str_eqv((r), (_tr_str_lit_len("", 0LL))))) {
#line 1359 "src/racecheck.tr"
                        TrStr _trret764 = _tr_str_retain(r);
                        _tr_str_release(r);
                        return _trret764;
                    }
                }
            }
#line 1360 "src/racecheck.tr"
            ci = (ci + 1LL);
        }
    }
#line 1361 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) void RcCk_check_shared_writes(RcCk* self, RcFn* f, RcSite* s, RcFn* tf, long long ai, TrStr an) {
#line 1364 "src/racecheck.tr"
    TrStr pn = List_TrStr_get(tf->params, ai);
#line 1365 "src/racecheck.tr"
    TrStr cn = List_TrStr_get(tf->ptypes, ai);
#line 1366 "src/racecheck.tr"
    if (_tr_str_eqv((cn), (_tr_str_lit_len("Shared", 6LL)))) {
#line 1366 "src/racecheck.tr"
        TrStr _strtmp_t5753 = List_TrStr_get(tf->pinner, ai);
        _tr_str_release(cn);
        cn = _strtmp_t5753;
    }
#line 1367 "src/racecheck.tr"
    if (_tr_str_eqv((cn), (_tr_str_lit_len("", 0LL)))) {
#line 1368 "src/racecheck.tr"
        _tr_str_release(pn);
        _tr_str_release(cn);
        return;
    }
#line 1369 "src/racecheck.tr"
    long long ti = ({ TrStr _apt_t5754 = _tr_str_retain(s->target); __auto_type _wr = (RcCk_find_fn(self, _apt_t5754)); _tr_str_release(_apt_t5754); _wr; });
#line 1370 "src/racecheck.tr"
    if ((ti < 0LL)) {
#line 1370 "src/racecheck.tr"
        _tr_str_release(pn);
        _tr_str_release(cn);
        return;
    }
#line 1371 "src/racecheck.tr"
    TrStr pr = RcCk_param_write_prop(self, ti, pn, cn, 0LL);
#line 1372 "src/racecheck.tr"
    if ((!_tr_str_eqv((pr), (_tr_str_lit_len("", 0LL))))) {
#line 1372 "src/racecheck.tr"
        RcCk_shared_msg(self, f, s, tf, cn, pr, an);
    }
    _tr_str_release(pn);
    _tr_str_release(cn);
    _tr_str_release(pr);
}

__attribute__((hot)) void RcCk_shared_msg(RcCk* self, RcFn* f, RcSite* s, RcFn* tf, TrStr cn, TrStr prop, TrStr an) {
#line 1375 "src/racecheck.tr"
    ({ __auto_type _ord_t5755 = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-8] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5756 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5755); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->target)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' mutates the plain field '", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (prop)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' of '", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (an)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which is shared by several threads: `Shared[T]` only makes the reference COUNT atomic, not the fields, so the concurrent writes race.\n      FIX: make '", 154LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (prop)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' an `Atomic[T]` (or guard the whole object with `Mutex[", 56LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("]`), or give each thread its own value.", 39LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t5756); _tr_str_release(_ord_t5756); });
}

__attribute__((hot)) TrStr RcCk_where2(RcCk* self, RcFn* f, long long line) {
#line 1378 "src/racecheck.tr"
    long long l = line;
#line 1379 "src/racecheck.tr"
    if ((l <= 0LL)) {
#line 1379 "src/racecheck.tr"
        l = f->line;
    }
#line 1380 "src/racecheck.tr"
    return ({ __auto_type _ord_t5757 = (_tr_strx_concatv((f->file), (_tr_str_lit_len(":", 1LL)))); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5757); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(l)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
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
#line 85 "src/racecheck.tr"
    RcFn* f = ((RcFn*)_tr_obj_alloc(sizeof(RcFn)));
#line 86 "src/racecheck.tr"
    TrStr _sfo_t5758 = f->name;
    f->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t5758);
#line 87 "src/racecheck.tr"
    TrStr _sfo_t5759 = f->file;
    f->file = _tr_str_retain(file);
    _tr_str_release(_sfo_t5759);
#line 88 "src/racecheck.tr"
    f->line = line;
#line 89 "src/racecheck.tr"
    f->is_lib = is_lib;
#line 90 "src/racecheck.tr"
    { void* _cfn_t5761 = (void*)((void*)List_TrStr_new()); void* _cfo_t5761 = (void*)(f->params); f->params = (List_TrStr*)_cfn_t5761; _tr_ar_coll(_cfo_t5761, ({ static const _TrDropDesc _tdd_t5760 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5760; })); }
#line 91 "src/racecheck.tr"
    { void* _cfn_t5763 = (void*)((void*)List_TrStr_new()); void* _cfo_t5763 = (void*)(f->ptypes); f->ptypes = (List_TrStr*)_cfn_t5763; _tr_ar_coll(_cfo_t5763, ({ static const _TrDropDesc _tdd_t5762 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5762; })); }
#line 92 "src/racecheck.tr"
    { void* _cfn_t5765 = (void*)((void*)List_TrStr_new()); void* _cfo_t5765 = (void*)(f->pinner); f->pinner = (List_TrStr*)_cfn_t5765; _tr_ar_coll(_cfo_t5765, ({ static const _TrDropDesc _tdd_t5764 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5764; })); }
#line 93 "src/racecheck.tr"
    { void* _cfn_t5767 = (void*)((void*)List_TrStr_new()); void* _cfo_t5767 = (void*)(f->locals); f->locals = (List_TrStr*)_cfn_t5767; _tr_ar_coll(_cfo_t5767, ({ static const _TrDropDesc _tdd_t5766 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5766; })); }
#line 94 "src/racecheck.tr"
    { void* _cfn_t5769 = (void*)((void*)List_TrStr_new()); void* _cfo_t5769 = (void*)(f->ltn); f->ltn = (List_TrStr*)_cfn_t5769; _tr_ar_coll(_cfo_t5769, ({ static const _TrDropDesc _tdd_t5768 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5768; })); }
#line 95 "src/racecheck.tr"
    { void* _cfn_t5771 = (void*)((void*)List_TrStr_new()); void* _cfo_t5771 = (void*)(f->ltt); f->ltt = (List_TrStr*)_cfn_t5771; _tr_ar_coll(_cfo_t5771, ({ static const _TrDropDesc _tdd_t5770 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5770; })); }
#line 96 "src/racecheck.tr"
    { void* _cfn_t5773 = (void*)((void*)List_TrStr_new()); void* _cfo_t5773 = (void*)(f->ltarg); f->ltarg = (List_TrStr*)_cfn_t5773; _tr_ar_coll(_cfo_t5773, ({ static const _TrDropDesc _tdd_t5772 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5772; })); }
#line 97 "src/racecheck.tr"
    { void* _cfn_t5775 = (void*)((void*)List_i64_new()); void* _cfo_t5775 = (void*)(f->ldepth); f->ldepth = (List_i64*)_cfn_t5775; _tr_ar_coll(_cfo_t5775, ({ static const _TrDropDesc _tdd_t5774 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t5774; })); }
#line 98 "src/racecheck.tr"
    { void* _cfn_t5777 = (void*)((void*)List_bool_new()); void* _cfo_t5777 = (void*)(f->wafter); f->wafter = (List_bool*)_cfn_t5777; _tr_ar_coll(_cfo_t5777, ({ static const _TrDropDesc _tdd_t5776 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t5776; })); }
#line 99 "src/racecheck.tr"
    { void* _cfn_t5779 = (void*)((void*)List_TrStr_new()); void* _cfo_t5779 = (void*)(f->idents); f->idents = (List_TrStr*)_cfn_t5779; _tr_ar_coll(_cfo_t5779, ({ static const _TrDropDesc _tdd_t5778 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5778; })); }
#line 100 "src/racecheck.tr"
    { void* _cfn_t5781 = (void*)((void*)List_TrStr_new()); void* _cfo_t5781 = (void*)(f->ca_fn); f->ca_fn = (List_TrStr*)_cfn_t5781; _tr_ar_coll(_cfo_t5781, ({ static const _TrDropDesc _tdd_t5780 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5780; })); }
#line 101 "src/racecheck.tr"
    { void* _cfn_t5783 = (void*)((void*)List_i64_new()); void* _cfo_t5783 = (void*)(f->ca_idx); f->ca_idx = (List_i64*)_cfn_t5783; _tr_ar_coll(_cfo_t5783, ({ static const _TrDropDesc _tdd_t5782 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t5782; })); }
#line 102 "src/racecheck.tr"
    { void* _cfn_t5785 = (void*)((void*)List_TrStr_new()); void* _cfo_t5785 = (void*)(f->ca_name); f->ca_name = (List_TrStr*)_cfn_t5785; _tr_ar_coll(_cfo_t5785, ({ static const _TrDropDesc _tdd_t5784 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5784; })); }
#line 103 "src/racecheck.tr"
    { void* _cfn_t5787 = (void*)((void*)List_TrStr_new()); void* _cfo_t5787 = (void*)(f->thr_made); f->thr_made = (List_TrStr*)_cfn_t5787; _tr_ar_coll(_cfo_t5787, ({ static const _TrDropDesc _tdd_t5786 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5786; })); }
#line 104 "src/racecheck.tr"
    { void* _cfn_t5789 = (void*)((void*)List_i64_new()); void* _cfo_t5789 = (void*)(f->thr_line); f->thr_line = (List_i64*)_cfn_t5789; _tr_ar_coll(_cfo_t5789, ({ static const _TrDropDesc _tdd_t5788 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t5788; })); }
#line 105 "src/racecheck.tr"
    { void* _cfn_t5791 = (void*)((void*)List_TrStr_new()); void* _cfo_t5791 = (void*)(f->pairs_a); f->pairs_a = (List_TrStr*)_cfn_t5791; _tr_ar_coll(_cfo_t5791, ({ static const _TrDropDesc _tdd_t5790 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5790; })); }
#line 106 "src/racecheck.tr"
    { void* _cfn_t5793 = (void*)((void*)List_TrStr_new()); void* _cfo_t5793 = (void*)(f->pairs_b); f->pairs_b = (List_TrStr*)_cfn_t5793; _tr_ar_coll(_cfo_t5793, ({ static const _TrDropDesc _tdd_t5792 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5792; })); }
#line 107 "src/racecheck.tr"
    { void* _cfn_t5795 = (void*)((void*)List_TrStr_new()); void* _cfo_t5795 = (void*)(f->touched); f->touched = (List_TrStr*)_cfn_t5795; _tr_ar_coll(_cfo_t5795, ({ static const _TrDropDesc _tdd_t5794 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5794; })); }
#line 108 "src/racecheck.tr"
    { void* _cfn_t5797 = (void*)((void*)List_bool_new()); void* _cfo_t5797 = (void*)(f->touched_w); f->touched_w = (List_bool*)_cfn_t5797; _tr_ar_coll(_cfo_t5797, ({ static const _TrDropDesc _tdd_t5796 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t5796; })); }
#line 109 "src/racecheck.tr"
    { void* _cfn_t5799 = (void*)((void*)List_bool_new()); void* _cfo_t5799 = (void*)(f->touched_after); f->touched_after = (List_bool*)_cfn_t5799; _tr_ar_coll(_cfo_t5799, ({ static const _TrDropDesc _tdd_t5798 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t5798; })); }
#line 110 "src/racecheck.tr"
    { void* _cfn_t5801 = (void*)((void*)List_i64_new()); void* _cfo_t5801 = (void*)(f->touched_line); f->touched_line = (List_i64*)_cfn_t5801; _tr_ar_coll(_cfo_t5801, ({ static const _TrDropDesc _tdd_t5800 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t5800; })); }
#line 111 "src/racecheck.tr"
    { void* _cfn_t5803 = (void*)((void*)List_TrStr_new()); void* _cfo_t5803 = (void*)(f->calls); f->calls = (List_TrStr*)_cfn_t5803; _tr_ar_coll(_cfo_t5803, ({ static const _TrDropDesc _tdd_t5802 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5802; })); }
#line 112 "src/racecheck.tr"
    { void* _cfn_t5805 = (void*)((void*)List_TrStr_new()); void* _cfo_t5805 = (void*)(f->vcalls); f->vcalls = (List_TrStr*)_cfn_t5805; _tr_ar_coll(_cfo_t5805, ({ static const _TrDropDesc _tdd_t5804 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5804; })); }
#line 113 "src/racecheck.tr"
    { void* _cfn_t5808 = (void*)((void*)List_ptr_new()); void* _cfo_t5808 = (void*)(f->sites); f->sites = (List_ptr*)_cfn_t5808; _tr_ar_coll(_cfo_t5808, ({ static const _TrDropDesc _tdd_t5806 = {_TR_DK_OBJ, 0, _trdrop_RcSite}; static const _TrDropDesc _tdd_t5807 = {_TR_DK_LIST_PTR, &_tdd_t5806, 0}; &_tdd_t5807; })); }
#line 114 "src/racecheck.tr"
    { void* _cfn_t5810 = (void*)((void*)List_TrStr_new()); void* _cfo_t5810 = (void*)(f->closures); f->closures = (List_TrStr*)_cfn_t5810; _tr_ar_coll(_cfo_t5810, ({ static const _TrDropDesc _tdd_t5809 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5809; })); }
#line 115 "src/racecheck.tr"
    { void* _cfn_t5812 = (void*)((void*)List_TrStr_new()); void* _cfo_t5812 = (void*)(f->shvars); f->shvars = (List_TrStr*)_cfn_t5812; _tr_ar_coll(_cfo_t5812, ({ static const _TrDropDesc _tdd_t5811 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5811; })); }
#line 116 "src/racecheck.tr"
    { void* _cfn_t5814 = (void*)((void*)List_TrStr_new()); void* _cfo_t5814 = (void*)(f->wroot); f->wroot = (List_TrStr*)_cfn_t5814; _tr_ar_coll(_cfo_t5814, ({ static const _TrDropDesc _tdd_t5813 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5813; })); }
#line 117 "src/racecheck.tr"
    { void* _cfn_t5816 = (void*)((void*)List_TrStr_new()); void* _cfo_t5816 = (void*)(f->wprop); f->wprop = (List_TrStr*)_cfn_t5816; _tr_ar_coll(_cfo_t5816, ({ static const _TrDropDesc _tdd_t5815 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5815; })); }
#line 118 "src/racecheck.tr"
    { void* _cfn_t5818 = (void*)((void*)List_TrStr_new()); void* _cfo_t5818 = (void*)(f->mcrecv); f->mcrecv = (List_TrStr*)_cfn_t5818; _tr_ar_coll(_cfo_t5818, ({ static const _TrDropDesc _tdd_t5817 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5817; })); }
#line 119 "src/racecheck.tr"
    { void* _cfn_t5820 = (void*)((void*)List_TrStr_new()); void* _cfo_t5820 = (void*)(f->mcname); f->mcname = (List_TrStr*)_cfn_t5820; _tr_ar_coll(_cfo_t5820, ({ static const _TrDropDesc _tdd_t5819 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5819; })); }
#line 120 "src/racecheck.tr"
    { void* _cfn_t5822 = (void*)((void*)List_TrStr_new()); void* _cfo_t5822 = (void*)(f->msgs); f->msgs = (List_TrStr*)_cfn_t5822; _tr_ar_coll(_cfo_t5822, ({ static const _TrDropDesc _tdd_t5821 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5821; })); }
#line 121 "src/racecheck.tr"
    f->awaits = 0LL;
#line 122 "src/racecheck.tr"
    return f;
}

__attribute__((hot)) bool _rc_sync_ty(TrStr n) {
#line 146 "src/racecheck.tr"
    return (((((((((((((((_tr_str_eqv((n), (_tr_str_lit_len("Atomic", 6LL))) || _tr_str_eqv((n), (_tr_str_lit_len("Mutex", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("RwLock", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Chan", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("ThreadLocal", 11LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Thread", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("ThreadPool", 10LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("AsyncPool", 9LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Shared", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Weak", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("WaitGroup", 9LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Semaphore", 9LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Once", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Barrier", 7LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Condvar", 7LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Channel", 7LL))));
}

__attribute__((hot)) bool _rc_mut_method(TrStr m) {
#line 149 "src/racecheck.tr"
    return (((((((((((((((((_tr_str_eqv((m), (_tr_str_lit_len("push", 4LL))) || _tr_str_eqv((m), (_tr_str_lit_len("pop", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("insert", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("remove", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("clear", 5LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("append", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("extend", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("set", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("add", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("put", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("sort", 4LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("reverse", 7LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("update", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("delete", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("push_back", 9LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("pop_back", 8LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("truncate", 8LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("swap", 4LL))));
}

__attribute__((hot)) bool _rc_idx_has(List_i64* v, long long x) {
#line 152 "src/racecheck.tr"
    long long i = 0LL;
#line 153 "src/racecheck.tr"
    while ((i < v->len)) {
#line 154 "src/racecheck.tr"
        if ((List_i64_get(v, i) == x)) {
#line 154 "src/racecheck.tr"
            return true;
        }
#line 155 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 156 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) bool _rc_has(List_TrStr* v, TrStr s) {
#line 159 "src/racecheck.tr"
    long long i = 0LL;
#line 160 "src/racecheck.tr"
    while ((i < v->len)) {
#line 161 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5823 = (List_TrStr_get(v, i)); TrStr _cmpb_t5824 = (s); _Bool _cmpr_t5825 = _tr_str_eqv(_cmpa_t5823, _cmpb_t5824); _tr_str_release(_cmpa_t5823); _cmpr_t5825; })) {
#line 161 "src/racecheck.tr"
            return true;
        }
#line 162 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 163 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) bool _rc_nul(Expr* p) {
#line 166 "src/racecheck.tr"
    return (((unsigned long long)(p)) == ((unsigned long long)(0LL)));
}

__attribute__((hot)) TrStr _rc_root(Expr* e) {
#line 170 "src/racecheck.tr"
    if (_rc_nul(e)) {
#line 170 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 171 "src/racecheck.tr"
    __auto_type _t5826 = (*e);
    if (_t5826.tag == Expr_EIdent) {
        __auto_type n = _t5826.data.EIdent.name;
        TrStr _trret765 = _tr_str_retain(n);
        return _trret765;
    } else if (_t5826.tag == Expr_EPropAccess) {
        __auto_type o = _t5826.data.EPropAccess.obj;
        return _rc_root(o);
    } else if (_t5826.tag == Expr_EIndex) {
        __auto_type o = _t5826.data.EIndex.obj;
        return _rc_root(o);
    } else if (1) {
        __auto_type _ = _t5826;
        return _tr_str_lit_len("", 0LL);
    }
#line 176 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr _rc_first_prop(Expr* e) {
#line 180 "src/racecheck.tr"
    if (_rc_nul(e)) {
#line 180 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 181 "src/racecheck.tr"
    __auto_type _t5827 = (*e);
    if (_t5827.tag == Expr_EPropAccess) {
        __auto_type o = _t5827.data.EPropAccess.obj;
__auto_type p = _t5827.data.EPropAccess.prop;
#line 183 "src/racecheck.tr"
        if ((!_rc_nul(o))) {
#line 184 "src/racecheck.tr"
            __auto_type _t5828 = (*o);
            if (_t5828.tag == Expr_EIdent) {
                __auto_type _ = _t5828.data.EIdent.name;
                TrStr _trret766 = _tr_str_retain(p);
                return _trret766;
            } else if (1) {
                __auto_type _ = _t5828;
                /* pass */
            }
        }
#line 187 "src/racecheck.tr"
        TrStr _trret767 = _rc_first_prop(o);
        return _trret767;
    } else if (_t5827.tag == Expr_EIndex) {
        __auto_type o = _t5827.data.EIndex.obj;
        return _rc_first_prop(o);
    } else if (1) {
        __auto_type _ = _t5827;
        return _tr_str_lit_len("", 0LL);
    }
#line 190 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr _rc_ctor_name(Expr* v) {
#line 194 "src/racecheck.tr"
    if (_rc_nul(v)) {
#line 194 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 195 "src/racecheck.tr"
    __auto_type _t5829 = (*v);
    if (_t5829.tag == Expr_EMethodCall) {
        __auto_type o = _t5829.data.EMethodCall.obj;
        return _rc_root(o);
    } else if (_t5829.tag == Expr_ECall) {
        __auto_type c = _t5829.data.ECall.callee;
        return _rc_root(c);
    } else if (1) {
        __auto_type _ = _t5829;
        return _tr_str_lit_len("", 0LL);
    }
#line 199 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr _rc_ctor_arg(Expr* v) {
#line 203 "src/racecheck.tr"
    if (_rc_nul(v)) {
#line 203 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 204 "src/racecheck.tr"
    __auto_type _t5830 = (*v);
    if (_t5830.tag == Expr_EMethodCall) {
        __auto_type o = _t5830.data.EMethodCall.obj;
__auto_type margs = _t5830.data.EMethodCall.args;
#line 206 "src/racecheck.tr"
        if ((!_rc_nul(o))) {
#line 207 "src/racecheck.tr"
            __auto_type _t5831 = (*o);
            if (_t5831.tag == Expr_EIndex) {
                __auto_type ix = _t5831.data.EIndex._tr_v_index;
#line 209 "src/racecheck.tr"
                if ((!_rc_nul(ix))) {
#line 210 "src/racecheck.tr"
                    __auto_type _t5832 = (*ix);
                    if (_t5832.tag == Expr_EIdent) {
                        __auto_type an = _t5832.data.EIdent.name;
                        TrStr _trret768 = _tr_str_retain(an);
                        return _trret768;
                    } else if (1) {
                        __auto_type _ = _t5832;
                        return _tr_str_lit_len("", 0LL);
                    }
                }
            } else if (_t5831.tag == Expr_EIdent) {
                __auto_type on = _t5831.data.EIdent.name;
#line 215 "src/racecheck.tr"
                if ((_tr_str_eqv((on), (_tr_str_lit_len("Mutex", 5LL))) || _tr_str_eqv((on), (_tr_str_lit_len("RwLock", 6LL))))) {
#line 216 "src/racecheck.tr"
                    if (((margs->len > 0LL) && (!_rc_nul(((Expr*)List_ptr_get(margs, 0LL)))))) {
#line 217 "src/racecheck.tr"
                        __auto_type _t5833 = (*((Expr*)List_ptr_get(margs, 0LL)));
                        if (_t5833.tag == Expr_ECall) {
                            __auto_type pc = _t5833.data.ECall.callee;
#line 219 "src/racecheck.tr"
                            if ((!_rc_nul(pc))) {
#line 220 "src/racecheck.tr"
                                __auto_type _t5834 = (*pc);
                                if (_t5834.tag == Expr_EIdent) {
                                    __auto_type pcn = _t5834.data.EIdent.name;
                                    TrStr _trret769 = _tr_str_retain(pcn);
                                    return _trret769;
                                } else if (1) {
                                    __auto_type _ = _t5834;
                                    return _tr_str_lit_len("", 0LL);
                                }
                            }
                        } else if (_t5833.tag == Expr_EList) {
                            __auto_type _ = _t5833.data.EList.items;
                            return _tr_str_lit_len("List", 4LL);
                        } else if (_t5833.tag == Expr_EDict) {
                            return _tr_str_lit_len("Dict", 4LL);
                        } else if (1) {
                            __auto_type _ = _t5833;
                            return _tr_str_lit_len("", 0LL);
                        }
                    }
                }
            } else if (1) {
                __auto_type _ = _t5831;
                return _tr_str_lit_len("", 0LL);
            }
        }
    } else if (1) {
        __auto_type _ = _t5830;
        return _tr_str_lit_len("", 0LL);
    }
#line 228 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) long long _rc_dot(TrStr n) {
#line 231 "src/racecheck.tr"
    long long i = 0LL;
#line 232 "src/racecheck.tr"
    while ((i < _tr_str_lenv((n)))) {
#line 233 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5835 = (_tr_str_slicev((n), i, (i + 1LL))); TrStr _cmpb_t5836 = (_tr_str_lit_len(".", 1LL)); _Bool _cmpr_t5837 = _tr_str_eqv(_cmpa_t5835, _cmpb_t5836); _tr_str_release(_cmpa_t5835); _cmpr_t5837; })) {
#line 233 "src/racecheck.tr"
            return i;
        }
#line 234 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 235 "src/racecheck.tr"
    return (0LL - 1LL);
}

__attribute__((hot)) bool _rc_is_thread_spawn(Expr* v) {
#line 238 "src/racecheck.tr"
    if (_rc_nul(v)) {
#line 238 "src/racecheck.tr"
        return false;
    }
#line 239 "src/racecheck.tr"
    __auto_type _t5838 = (*v);
    if (_t5838.tag == Expr_EMethodCall) {
        __auto_type o = _t5838.data.EMethodCall.obj;
__auto_type m = _t5838.data.EMethodCall.method;
#line 241 "src/racecheck.tr"
        if ((_tr_str_eqv((m), (_tr_str_lit_len("spawn", 5LL))) && ({ TrStr _cmpa_t5839 = (_rc_root(o)); TrStr _cmpb_t5840 = (_tr_str_lit_len("Thread", 6LL)); _Bool _cmpr_t5841 = _tr_str_eqv(_cmpa_t5839, _cmpb_t5840); _tr_str_release(_cmpa_t5839); _cmpr_t5841; }))) {
#line 241 "src/racecheck.tr"
            return true;
        }
    } else if (1) {
        __auto_type _ = _t5838;
        /* pass */
    }
#line 243 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) bool _rc_is_lambda(Expr* v) {
#line 246 "src/racecheck.tr"
    if (_rc_nul(v)) {
#line 246 "src/racecheck.tr"
        return false;
    }
#line 247 "src/racecheck.tr"
    __auto_type _t5842 = (*v);
    if (_t5842.tag == Expr_EClosure) {
        return true;
    } else if (1) {
        __auto_type _ = _t5842;
        return false;
    }
#line 250 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) bool _rc_path_lib(TrStr p) {
#line 1385 "src/racecheck.tr"
    return ((((_tr_str_starts_withv((p), (_tr_str_lit_len("std/", 4LL))) || _tr_str_starts_withv((p), (_tr_str_lit_len("std\\", 4LL)))) || _tr_str_containsv((p), (_tr_str_lit_len("/std/", 5LL)))) || _tr_str_containsv((p), (_tr_str_lit_len("\\std\\", 5LL)))) || _tr_str_containsv((p), (_tr_str_lit_len("/std\\", 5LL))));
}

__attribute__((hot)) bool _rc_ifaces_sendable(ClassDef* c) {
#line 1388 "src/racecheck.tr"
    long long i = 0LL;
#line 1389 "src/racecheck.tr"
    while ((i < c->iface_names->len)) {
#line 1390 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5843 = (List_TrStr_get(c->iface_names, i)); TrStr _cmpb_t5844 = (_tr_str_lit_len("Sendable", 8LL)); _Bool _cmpr_t5845 = _tr_str_eqv(_cmpa_t5843, _cmpb_t5844); _tr_str_release(_cmpa_t5843); _cmpr_t5845; })) {
#line 1390 "src/racecheck.tr"
            return true;
        }
#line 1391 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1392 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) List_TrStr* check_data_races(Program* prog, List_TrStr* decl_files, TrStr input_path, bool strict) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1395 "src/racecheck.tr"
    RcCk* ck = ((RcCk*)_tr_obj_alloc(sizeof(RcCk)));
#line 1396 "src/racecheck.tr"
    ck->strict = strict;
#line 1397 "src/racecheck.tr"
    { void* _cfn_t5847 = (void*)(_tr_dict_new(8LL)); void* _cfo_t5847 = (void*)(ck->held_for); ck->held_for = (TrMap*)_cfn_t5847; _tr_ar_coll(_cfo_t5847, ({ static const _TrDropDesc _tdd_t5846 = {_TR_DK_DICT, 0, 0}; &_tdd_t5846; })); }
#line 1398 "src/racecheck.tr"
    { void* _cfn_t5850 = (void*)((void*)List_ptr_new()); void* _cfo_t5850 = (void*)(ck->fns); ck->fns = (List_ptr*)_cfn_t5850; _tr_ar_coll(_cfo_t5850, ({ static const _TrDropDesc _tdd_t5848 = {_TR_DK_OBJ, 0, _trdrop_RcFn}; static const _TrDropDesc _tdd_t5849 = {_TR_DK_LIST_PTR, &_tdd_t5848, 0}; &_tdd_t5849; })); }
#line 1399 "src/racecheck.tr"
    { void* _cfn_t5853 = (void*)((void*)List_ptr_new()); void* _cfo_t5853 = (void*)(ck->classes); ck->classes = (List_ptr*)_cfn_t5853; _tr_ar_coll(_cfo_t5853, ({ static const _TrDropDesc _tdd_t5851 = {_TR_DK_OBJ, 0, _trdrop_ClassDef}; static const _TrDropDesc _tdd_t5852 = {_TR_DK_LIST_PTR, &_tdd_t5851, 0}; &_tdd_t5852; })); }
#line 1400 "src/racecheck.tr"
    { void* _cfn_t5855 = (void*)((void*)List_bool_new()); void* _cfo_t5855 = (void*)(ck->class_lib); ck->class_lib = (List_bool*)_cfn_t5855; _tr_ar_coll(_cfo_t5855, ({ static const _TrDropDesc _tdd_t5854 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t5854; })); }
#line 1401 "src/racecheck.tr"
    { void* _cfn_t5857 = (void*)((void*)List_TrStr_new()); void* _cfo_t5857 = (void*)(ck->gnames); ck->gnames = (List_TrStr*)_cfn_t5857; _tr_ar_coll(_cfo_t5857, ({ static const _TrDropDesc _tdd_t5856 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5856; })); }
#line 1402 "src/racecheck.tr"
    { void* _cfn_t5859 = (void*)((void*)List_TrStr_new()); void* _cfo_t5859 = (void*)(ck->gfiles); ck->gfiles = (List_TrStr*)_cfn_t5859; _tr_ar_coll(_cfo_t5859, ({ static const _TrDropDesc _tdd_t5858 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5858; })); }
#line 1403 "src/racecheck.tr"
    { void* _cfn_t5861 = (void*)((void*)List_bool_new()); void* _cfo_t5861 = (void*)(ck->gsync); ck->gsync = (List_bool*)_cfn_t5861; _tr_ar_coll(_cfo_t5861, ({ static const _TrDropDesc _tdd_t5860 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t5860; })); }
#line 1404 "src/racecheck.tr"
    { void* _cfn_t5863 = (void*)((void*)List_TrStr_new()); void* _cfo_t5863 = (void*)(ck->gtn); ck->gtn = (List_TrStr*)_cfn_t5863; _tr_ar_coll(_cfo_t5863, ({ static const _TrDropDesc _tdd_t5862 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5862; })); }
#line 1405 "src/racecheck.tr"
    { void* _cfn_t5865 = (void*)((void*)List_TrStr_new()); void* _cfo_t5865 = (void*)(ck->msgs); ck->msgs = (List_TrStr*)_cfn_t5865; _tr_ar_coll(_cfo_t5865, ({ static const _TrDropDesc _tdd_t5864 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5864; })); }
#line 1406 "src/racecheck.tr"
    { void* _cfn_t5867 = (void*)((void*)List_TrStr_new()); void* _cfo_t5867 = (void*)(ck->rnote); ck->rnote = (List_TrStr*)_cfn_t5867; _tr_ar_coll(_cfo_t5867, ({ static const _TrDropDesc _tdd_t5866 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5866; })); }
#line 1407 "src/racecheck.tr"
    { void* _cfn_t5869 = (void*)((void*)List_i64_new()); void* _cfo_t5869 = (void*)(ck->vtaken); ck->vtaken = (List_i64*)_cfn_t5869; _tr_ar_coll(_cfo_t5869, ({ static const _TrDropDesc _tdd_t5868 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t5868; })); }
#line 1408 "src/racecheck.tr"
    ck->vtaken_ok = false;
#line 1409 "src/racecheck.tr"
    { void* _cfn_t5871 = (void*)(_tr_dict_new(1LL)); void* _cfo_t5871 = (void*)(ck->fnmap); ck->fnmap = (TrMap*)_cfn_t5871; _tr_ar_coll(_cfo_t5871, ({ static const _TrDropDesc _tdd_t5870 = {_TR_DK_DICT, 0, 0}; &_tdd_t5870; })); }
#line 1410 "src/racecheck.tr"
    { void* _cfn_t5873 = (void*)((void*)List_TrStr_new()); void* _cfo_t5873 = (void*)(ck->top_idents); ck->top_idents = (List_TrStr*)_cfn_t5873; _tr_ar_coll(_cfo_t5873, ({ static const _TrDropDesc _tdd_t5872 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5872; })); }
#line 1411 "src/racecheck.tr"
    RcFn* _cltmp_t5874 = _rc_new_fn(_tr_str_lit_len("", 0LL), input_path, 0LL, true);
    _tr_obj_release(ck->cur, _trdrop_RcFn);
    ck->cur = _cltmp_t5874;
#line 1412 "src/racecheck.tr"
    RcFn* _cltmp_t5875 = _rc_new_fn(_tr_str_lit_len("", 0LL), input_path, 0LL, true);
    _tr_obj_release(ck->cur, _trdrop_RcFn);
    ck->cur = _cltmp_t5875;
#line 1413 "src/racecheck.tr"
    long long i = 0LL;
#line 1414 "src/racecheck.tr"
    while ((i < prog->decls->len)) {
#line 1415 "src/racecheck.tr"
        TrStr dfc = _tr_str_retain(input_path);
#line 1416 "src/racecheck.tr"
        if ((decl_files->len == prog->decls->len)) {
#line 1416 "src/racecheck.tr"
            TrStr _strtmp_t5876 = List_TrStr_get(decl_files, i);
            _tr_str_release(dfc);
            dfc = _strtmp_t5876;
        }
#line 1417 "src/racecheck.tr"
        __auto_type _t5877 = (*((Decl*)List_ptr_get(prog->decls, i)));
        if (_t5877.tag == Decl_DClass) {
            __auto_type c = _t5877.data.DClass.cls;
#line 1419 "src/racecheck.tr"
            List_ptr_append(ck->classes, _tr_obj_retain(c));
#line 1420 "src/racecheck.tr"
            ({ __auto_type _ord_t5878 = (_rc_path_lib(dfc)); List_bool_append(ck->class_lib, _ord_t5878); });
#line 1421 "src/racecheck.tr"
            if ((!_rc_path_lib(dfc))) {
#line 1422 "src/racecheck.tr"
                long long fq = 0LL;
#line 1423 "src/racecheck.tr"
                while ((fq < c->fields->len)) {
#line 1424 "src/racecheck.tr"
                    ({ __auto_type _ord_t5879 = (((FieldDef*)List_ptr_get(c->fields, fq))->ty); __auto_type _ord_t5880 = (c->line); RcCk_ty_check(ck, _ord_t5879, dfc, _ord_t5880); });
#line 1425 "src/racecheck.tr"
                    fq = (fq + 1LL);
                }
            }
        } else if (_t5877.tag == Decl_DActor) {
            __auto_type c2 = _t5877.data.DActor.cls;
#line 1427 "src/racecheck.tr"
            List_ptr_append(ck->classes, _tr_obj_retain(c2));
#line 1428 "src/racecheck.tr"
            ({ __auto_type _ord_t5881 = (_rc_path_lib(dfc)); List_bool_append(ck->class_lib, _ord_t5881); });
        } else if (1) {
            __auto_type _ = _t5877;
            /* pass */
        }
#line 1430 "src/racecheck.tr"
        i = (i + 1LL);
        _tr_str_release(dfc);
    }
#line 1431 "src/racecheck.tr"
    i = 0LL;
#line 1432 "src/racecheck.tr"
    while ((i < prog->decls->len)) {
#line 1433 "src/racecheck.tr"
        TrStr df = _tr_str_retain(input_path);
#line 1434 "src/racecheck.tr"
        if ((decl_files->len == prog->decls->len)) {
#line 1434 "src/racecheck.tr"
            TrStr _strtmp_t5882 = List_TrStr_get(decl_files, i);
            _tr_str_release(df);
            df = _strtmp_t5882;
        }
#line 1435 "src/racecheck.tr"
        bool lib = _rc_path_lib(df);
#line 1436 "src/racecheck.tr"
        __auto_type _t5883 = (*((Decl*)List_ptr_get(prog->decls, i)));
        if (_t5883.tag == Decl_DTopLevelStmt) {
            __auto_type sp = _t5883.data.DTopLevelStmt.stmt;
#line 1438 "src/racecheck.tr"
            if ((!lib)) {
#line 1440 "src/racecheck.tr"
                RcFn* tsv = _tr_obj_retain(ck->cur);
#line 1441 "src/racecheck.tr"
                RcFn* tmpf = _rc_new_fn(_tr_str_lit_len("", 0LL), df, 0LL, true);
#line 1442 "src/racecheck.tr"
                RcFn* _cltmp_t5884 = _tr_obj_retain(tmpf);
                _tr_obj_release(ck->cur, _trdrop_RcFn);
                ck->cur = _cltmp_t5884;
#line 1443 "src/racecheck.tr"
                RcCk_stmt(ck, sp);
#line 1444 "src/racecheck.tr"
                RcFn* _cltmp_t5885 = _tr_obj_retain(tsv);
                _tr_obj_release(ck->cur, _trdrop_RcFn);
                ck->cur = _cltmp_t5885;
#line 1445 "src/racecheck.tr"
                long long tk = 0LL;
#line 1446 "src/racecheck.tr"
                while ((tk < tmpf->idents->len)) {
#line 1447 "src/racecheck.tr"
                    ({ TrStr _ord_t5886 = (List_TrStr_get(tmpf->idents, tk)); List_TrStr_append(ck->top_idents, _ord_t5886); _tr_str_release(_ord_t5886); });
#line 1448 "src/racecheck.tr"
                    tk = (tk + 1LL);
                }
            }
#line 1449 "src/racecheck.tr"
            __auto_type _t5887 = (*sp);
            if (_t5887.tag == Stmt_SLet) {
                __auto_type name = _t5887.data.SLet.name;
__auto_type is_mut = _t5887.data.SLet.is_mut;
__auto_type is_const = _t5887.data.SLet.is_const;
__auto_type ty = _t5887.data.SLet.ty;
__auto_type v = _t5887.data.SLet.val;
#line 1451 "src/racecheck.tr"
                if ((!lib)) {
#line 1451 "src/racecheck.tr"
                    RcCk_add_global(ck, name, is_mut, is_const, ty, v, df);
                }
            } else if (_t5887.tag == Stmt_SAssign) {
                __auto_type tg = _t5887.data.SAssign.target;
__auto_type v3 = _t5887.data.SAssign.val;
#line 1454 "src/racecheck.tr"
                if (((!lib) && (!_rc_nul(tg)))) {
#line 1455 "src/racecheck.tr"
                    __auto_type _t5888 = (*tg);
                    if (_t5888.tag == Expr_EIdent) {
                        __auto_type gn = _t5888.data.EIdent.name;
                        RcCk_add_global(ck, gn, false, false, (AstType**)(0LL), v3, df);
                    } else if (1) {
                        __auto_type _ = _t5888;
                        /* pass */
                    }
                }
            } else if (1) {
                __auto_type _ = _t5887;
                /* pass */
            }
        } else if (1) {
            __auto_type _ = _t5883;
            /* pass */
        }
#line 1460 "src/racecheck.tr"
        i = (i + 1LL);
        _tr_str_release(df);
    }
#line 1461 "src/racecheck.tr"
    i = 0LL;
#line 1462 "src/racecheck.tr"
    while ((i < prog->decls->len)) {
#line 1463 "src/racecheck.tr"
        TrStr df2 = _tr_str_retain(input_path);
#line 1464 "src/racecheck.tr"
        if ((decl_files->len == prog->decls->len)) {
#line 1464 "src/racecheck.tr"
            TrStr _strtmp_t5889 = List_TrStr_get(decl_files, i);
            _tr_str_release(df2);
            df2 = _strtmp_t5889;
        }
#line 1465 "src/racecheck.tr"
        bool lib2 = _rc_path_lib(df2);
#line 1466 "src/racecheck.tr"
        __auto_type _t5890 = (*((Decl*)List_ptr_get(prog->decls, i)));
        if (_t5890.tag == Decl_DFunction) {
            __auto_type f = _t5890.data.DFunction.func;
            RcCk_add_fn(ck, f, df2, lib2);
        } else if (_t5890.tag == Decl_DClass) {
            __auto_type c3 = _t5890.data.DClass.cls;
#line 1469 "src/racecheck.tr"
            long long mi = 0LL;
#line 1470 "src/racecheck.tr"
            while ((mi < c3->methods->len)) {
#line 1471 "src/racecheck.tr"
                ({ __auto_type _ord_t5891 = (((FunctionDef*)List_ptr_get(c3->methods, mi))); __auto_type _ord_t5892 = (c3->name); RcCk_add_method(ck, _ord_t5891, _ord_t5892, df2, lib2); });
#line 1472 "src/racecheck.tr"
                mi = (mi + 1LL);
            }
        } else if (_t5890.tag == Decl_DActor) {
            __auto_type c4 = _t5890.data.DActor.cls;
#line 1474 "src/racecheck.tr"
            long long mi2 = 0LL;
#line 1475 "src/racecheck.tr"
            while ((mi2 < c4->methods->len)) {
#line 1476 "src/racecheck.tr"
                ({ __auto_type _ord_t5893 = (((FunctionDef*)List_ptr_get(c4->methods, mi2))); __auto_type _ord_t5894 = (c4->name); RcCk_add_method(ck, _ord_t5893, _ord_t5894, df2, lib2); });
#line 1477 "src/racecheck.tr"
                mi2 = (mi2 + 1LL);
            }
        } else if (_t5890.tag == Decl_DExtend) {
            __auto_type tgt = _t5890.data.DExtend.target;
__auto_type methods = _t5890.data.DExtend.methods;
#line 1479 "src/racecheck.tr"
            long long mi3 = 0LL;
#line 1480 "src/racecheck.tr"
            while ((mi3 < methods->len)) {
#line 1481 "src/racecheck.tr"
                RcCk_add_method(ck, ((FunctionDef*)List_ptr_get(methods, mi3)), tgt, df2, lib2);
#line 1482 "src/racecheck.tr"
                mi3 = (mi3 + 1LL);
            }
        } else if (1) {
            __auto_type _ = _t5890;
            /* pass */
        }
#line 1484 "src/racecheck.tr"
        i = (i + 1LL);
        _tr_str_release(df2);
    }
#line 1485 "src/racecheck.tr"
    i = 0LL;
#line 1486 "src/racecheck.tr"
    while ((i < ck->fns->len)) {
#line 1487 "src/racecheck.tr"
        RcFn* f = ((RcFn*)List_ptr_get(ck->fns, i));
#line 1488 "src/racecheck.tr"
        if ((!f->is_lib)) {
#line 1489 "src/racecheck.tr"
            long long mj = 0LL;
#line 1490 "src/racecheck.tr"
            while ((mj < f->msgs->len)) {
#line 1491 "src/racecheck.tr"
                ({ TrStr _ord_t5895 = (List_TrStr_get(f->msgs, mj)); List_TrStr_append(ck->msgs, _ord_t5895); _tr_str_release(_ord_t5895); });
#line 1492 "src/racecheck.tr"
                mj = (mj + 1LL);
            }
#line 1493 "src/racecheck.tr"
            long long sj = 0LL;
#line 1494 "src/racecheck.tr"
            while ((sj < f->sites->len)) {
#line 1495 "src/racecheck.tr"
                RcCk_analyze_site(ck, f, ((RcSite*)List_ptr_get(f->sites, sj)));
#line 1496 "src/racecheck.tr"
                sj = (sj + 1LL);
            }
        }
#line 1497 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1499 "src/racecheck.tr"
    long long pi = 0LL;
#line 1500 "src/racecheck.tr"
    while ((pi < ck->fns->len)) {
#line 1501 "src/racecheck.tr"
        RcFn* pf = ((RcFn*)List_ptr_get(ck->fns, pi));
#line 1502 "src/racecheck.tr"
        long long pk = 0LL;
#line 1503 "src/racecheck.tr"
        while ((pk < pf->pairs_a->len)) {
#line 1504 "src/racecheck.tr"
            long long qi = (pi + 1LL);
#line 1505 "src/racecheck.tr"
            while ((qi < ck->fns->len)) {
#line 1506 "src/racecheck.tr"
                RcFn* qf = ((RcFn*)List_ptr_get(ck->fns, qi));
#line 1507 "src/racecheck.tr"
                long long qk = 0LL;
#line 1508 "src/racecheck.tr"
                while ((qk < qf->pairs_a->len)) {
#line 1509 "src/racecheck.tr"
                    if ((((({ __auto_type _ord_t5896 = (List_TrStr_get(qf->pairs_a, qk)); __auto_type _wr = (({ TrStr _cmpa_t5897 = (_ord_t5896); TrStr _cmpb_t5898 = (List_TrStr_get(pf->pairs_b, pk)); _Bool _cmpr_t5899 = _tr_str_eqv(_cmpa_t5897, _cmpb_t5898); _tr_str_release(_cmpa_t5897); _tr_str_release(_cmpb_t5898); _cmpr_t5899; })); _wr; }) && ({ __auto_type _ord_t5900 = (List_TrStr_get(qf->pairs_b, qk)); __auto_type _wr = (({ TrStr _cmpa_t5901 = (_ord_t5900); TrStr _cmpb_t5902 = (List_TrStr_get(pf->pairs_a, pk)); _Bool _cmpr_t5903 = _tr_str_eqv(_cmpa_t5901, _cmpb_t5902); _tr_str_release(_cmpa_t5901); _tr_str_release(_cmpb_t5902); _cmpr_t5903; })); _wr; })) && (!_tr_str_starts_withv((List_TrStr_get(pf->pairs_a, pk)), (_tr_str_lit_len("@", 1LL))))) && (!_tr_str_starts_withv((List_TrStr_get(pf->pairs_b, pk)), (_tr_str_lit_len("@", 1LL)))))) {
#line 1513 "src/racecheck.tr"
                        TrStr inv_pre = _tr_str_lit_len("W|", 2LL);
#line 1514 "src/racecheck.tr"
                        if ((({ TrStr _apt_t5904 = _tr_str_retain(pf->name); __auto_type _wr = (_rc_spawned(ck, _apt_t5904)); _tr_str_release(_apt_t5904); _wr; }) && ({ TrStr _apt_t5905 = _tr_str_retain(qf->name); __auto_type _wr = (_rc_spawned(ck, _apt_t5905)); _tr_str_release(_apt_t5905); _wr; }))) {
#line 1514 "src/racecheck.tr"
                            TrStr _strtmp_t5906 = _tr_str_lit_len("", 0LL);
                            _tr_str_release(inv_pre);
                            inv_pre = _strtmp_t5906;
                        }
#line 1515 "src/racecheck.tr"
                        ({ __auto_type _ord_t5907 = (({ TrStr _tr_cl = (_tr_strx_concatv((inv_pre), (pf->file))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5908 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5907); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pf->line)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [T-9] lock-order inversion: '", 31LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5909 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5908); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (pf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' locks '", 9LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5910 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5909); TrStr _tr_cr = (List_TrStr_get(pf->pairs_a, pk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' then '", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5911 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5910); TrStr _tr_cr = (List_TrStr_get(pf->pairs_b, pk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', but '", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5912 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5911); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (qf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' locks them in the opposite order: two threads running them can deadlock.\n      FIX: always acquire the mutexes in one global order.", 133LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(ck->msgs, _ord_t5912); _tr_str_release(_ord_t5912); });
                    }
#line 1516 "src/racecheck.tr"
                    qk = (qk + 1LL);
                }
#line 1517 "src/racecheck.tr"
                qi = (qi + 1LL);
            }
#line 1518 "src/racecheck.tr"
            pk = (pk + 1LL);
        }
#line 1519 "src/racecheck.tr"
        pi = (pi + 1LL);
    }
#line 1520 "src/racecheck.tr"
    _rc_param_lock_order(ck);
#line 1521 "src/racecheck.tr"
    return ck->msgs;
}

__attribute__((hot)) TrStr _rc_site_lock(RcCk* ck, RcFn* f, RcSite* s, TrStr key, long long off) {
#line 1526 "src/racecheck.tr"
    if ((!_tr_str_starts_withv((key), (_tr_str_lit_len("@", 1LL))))) {
#line 1526 "src/racecheck.tr"
        return _tr_str_retain(key);
    }
#line 1527 "src/racecheck.tr"
    long long idx = (_tr_str_to_int(_tr_strz(_tr_str_slicev((key), 1LL, _tr_str_lenv((key))))) - off);
#line 1528 "src/racecheck.tr"
    if ((((idx < 0LL) || (idx >= s->args->len)) || _rc_nul(((Expr*)List_ptr_get(s->args, idx))))) {
#line 1528 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 1529 "src/racecheck.tr"
    __auto_type _t5913 = (*((Expr*)List_ptr_get(s->args, idx)));
    if (_t5913.tag == Expr_EIdent) {
        __auto_type an = _t5913.data.EIdent.name;
#line 1531 "src/racecheck.tr"
        if ((_rc_has(f->locals, an) || _rc_has(f->params, an))) {
#line 1531 "src/racecheck.tr"
            TrStr _trret777 = ({ TrStr _tr_cl = (_tr_strx_concatv((f->name), (_tr_str_lit_len("::", 2LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (an)); _tr_str_release(_tr_cl); _tr_cres; });
            return _trret777;
        }
#line 1532 "src/racecheck.tr"
        TrStr _trret778 = _tr_str_retain(an);
        return _trret778;
    } else if (1) {
        __auto_type _ = _t5913;
        return _tr_str_lit_len("", 0LL);
    }
#line 1534 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr _rc_lock_show(TrStr n) {
#line 1537 "src/racecheck.tr"
    long long i = 0LL;
#line 1538 "src/racecheck.tr"
    while (((i + 1LL) < _tr_str_lenv((n)))) {
#line 1539 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5914 = (_tr_str_slicev((n), i, (i + 2LL))); TrStr _cmpb_t5915 = (_tr_str_lit_len("::", 2LL)); _Bool _cmpr_t5916 = _tr_str_eqv(_cmpa_t5914, _cmpb_t5915); _tr_str_release(_cmpa_t5914); _cmpr_t5916; })) {
#line 1539 "src/racecheck.tr"
            return _tr_str_slicev((n), (i + 2LL), _tr_str_lenv((n)));
        }
#line 1540 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1541 "src/racecheck.tr"
    return _tr_str_retain(n);
}

__attribute__((hot)) void _rc_param_lock_order(RcCk* ck) {
#line 1546 "src/racecheck.tr"
    List_TrStr* ea = (void*)List_TrStr_new();
#line 1547 "src/racecheck.tr"
    List_TrStr* eb = (void*)List_TrStr_new();
#line 1548 "src/racecheck.tr"
    List_bool* ep = (void*)List_bool_new();
#line 1549 "src/racecheck.tr"
    List_i64* esite = (void*)List_i64_new();
#line 1550 "src/racecheck.tr"
    List_bool* eloop = (void*)List_bool_new();
#line 1551 "src/racecheck.tr"
    List_TrStr* ewho = (void*)List_TrStr_new();
#line 1552 "src/racecheck.tr"
    List_TrStr* eloc = (void*)List_TrStr_new();
#line 1553 "src/racecheck.tr"
    long long sid = 0LL;
#line 1554 "src/racecheck.tr"
    long long fi = 0LL;
#line 1555 "src/racecheck.tr"
    while ((fi < ck->fns->len)) {
#line 1556 "src/racecheck.tr"
        RcFn* f = ((RcFn*)List_ptr_get(ck->fns, fi));
#line 1557 "src/racecheck.tr"
        if ((!f->is_lib)) {
#line 1558 "src/racecheck.tr"
            long long sj = 0LL;
#line 1559 "src/racecheck.tr"
            while ((sj < f->sites->len)) {
#line 1560 "src/racecheck.tr"
                RcSite* s = ((RcSite*)List_ptr_get(f->sites, sj));
#line 1561 "src/racecheck.tr"
                sid = (sid + 1LL);
#line 1562 "src/racecheck.tr"
                TrStr tname = _tr_str_retain(s->target);
#line 1563 "src/racecheck.tr"
                if ((!_tr_str_eqv((s->recv), (_tr_str_lit_len("", 0LL))))) {
#line 1564 "src/racecheck.tr"
                    TrStr cn = ({ TrStr _apt_t5917 = _tr_str_retain(s->recv); __auto_type _wr = (RcCk_lclass(ck, f, _apt_t5917)); _tr_str_release(_apt_t5917); _wr; });
#line 1565 "src/racecheck.tr"
                    TrStr _strtmp_t5918 = _tr_str_lit_len("", 0LL);
                    _tr_str_release(tname);
                    tname = _strtmp_t5918;
#line 1566 "src/racecheck.tr"
                    if ((!_tr_str_eqv((cn), (_tr_str_lit_len("", 0LL))))) {
#line 1566 "src/racecheck.tr"
                        TrStr _strtmp_t5919 = ({ TrStr _tr_cl = (_tr_strx_concatv((cn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->meth)); _tr_str_release(_tr_cl); _tr_cres; });
                        _tr_str_release(tname);
                        tname = _strtmp_t5919;
                    }
                }
#line 1567 "src/racecheck.tr"
                long long ti = (0LL - 1LL);
#line 1568 "src/racecheck.tr"
                if ((!_tr_str_eqv((tname), (_tr_str_lit_len("", 0LL))))) {
#line 1568 "src/racecheck.tr"
                    ti = RcCk_find_fn(ck, tname);
                }
#line 1569 "src/racecheck.tr"
                if ((ti >= 0LL)) {
#line 1570 "src/racecheck.tr"
                    RcFn* tf = ((RcFn*)List_ptr_get(ck->fns, ti));
#line 1571 "src/racecheck.tr"
                    long long off = 0LL;
#line 1572 "src/racecheck.tr"
                    if (((tf->params->len > 0LL) && ({ TrStr _cmpa_t5920 = (List_TrStr_get(tf->params, 0LL)); TrStr _cmpb_t5921 = (_tr_str_lit_len("self", 4LL)); _Bool _cmpr_t5922 = _tr_str_eqv(_cmpa_t5920, _cmpb_t5921); _tr_str_release(_cmpa_t5920); _cmpr_t5922; }))) {
#line 1572 "src/racecheck.tr"
                        off = 1LL;
                    }
#line 1573 "src/racecheck.tr"
                    long long pk = 0LL;
#line 1574 "src/racecheck.tr"
                    while ((pk < tf->pairs_a->len)) {
#line 1575 "src/racecheck.tr"
                        TrStr ka = List_TrStr_get(tf->pairs_a, pk);
#line 1576 "src/racecheck.tr"
                        TrStr kb = List_TrStr_get(tf->pairs_b, pk);
#line 1577 "src/racecheck.tr"
                        TrStr ca = _rc_site_lock(ck, f, s, ka, off);
#line 1578 "src/racecheck.tr"
                        TrStr cb = _rc_site_lock(ck, f, s, kb, off);
#line 1579 "src/racecheck.tr"
                        if ((((!_tr_str_eqv((ca), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((cb), (_tr_str_lit_len("", 0LL))))) && (!_tr_str_eqv((ca), (cb))))) {
#line 1580 "src/racecheck.tr"
                            List_TrStr_append(ea, ca);
#line 1581 "src/racecheck.tr"
                            List_TrStr_append(eb, cb);
#line 1582 "src/racecheck.tr"
                            List_bool_append(ep, (_tr_str_starts_withv((ka), (_tr_str_lit_len("@", 1LL))) || _tr_str_starts_withv((kb), (_tr_str_lit_len("@", 1LL)))));
#line 1583 "src/racecheck.tr"
                            List_i64_append(esite, sid);
#line 1584 "src/racecheck.tr"
                            List_bool_append(eloop, s->in_loop);
#line 1585 "src/racecheck.tr"
                            List_TrStr_append(ewho, tname);
#line 1586 "src/racecheck.tr"
                            ({ __auto_type _ord_t5923 = (_tr_strx_concatv((f->file), (_tr_str_lit_len(":", 1LL)))); TrStr _at_t5924 = (({ TrStr _tr_cl = (_ord_t5923); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s->line)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(eloc, _at_t5924); _tr_str_release(_at_t5924); });
                        }
#line 1587 "src/racecheck.tr"
                        pk = (pk + 1LL);
                        _tr_str_release(ka);
                        _tr_str_release(kb);
                        _tr_str_release(ca);
                        _tr_str_release(cb);
                    }
                }
#line 1588 "src/racecheck.tr"
                sj = (sj + 1LL);
                _tr_str_release(tname);
            }
        }
#line 1589 "src/racecheck.tr"
        fi = (fi + 1LL);
    }
#line 1590 "src/racecheck.tr"
    long long i = 0LL;
#line 1591 "src/racecheck.tr"
    while ((i < ea->len)) {
#line 1592 "src/racecheck.tr"
        long long j = (i + 1LL);
#line 1593 "src/racecheck.tr"
        while ((j < ea->len)) {
#line 1594 "src/racecheck.tr"
            if (((((List_bool_get(ep, i) || List_bool_get(ep, j)) && ({ __auto_type _ord_t5925 = (List_TrStr_get(ea, i)); __auto_type _wr = (({ TrStr _cmpa_t5926 = (_ord_t5925); TrStr _cmpb_t5927 = (List_TrStr_get(eb, j)); _Bool _cmpr_t5928 = _tr_str_eqv(_cmpa_t5926, _cmpb_t5927); _tr_str_release(_cmpa_t5926); _tr_str_release(_cmpb_t5927); _cmpr_t5928; })); _wr; })) && ({ __auto_type _ord_t5929 = (List_TrStr_get(eb, i)); __auto_type _wr = (({ TrStr _cmpa_t5930 = (_ord_t5929); TrStr _cmpb_t5931 = (List_TrStr_get(ea, j)); _Bool _cmpr_t5932 = _tr_str_eqv(_cmpa_t5930, _cmpb_t5931); _tr_str_release(_cmpa_t5930); _tr_str_release(_cmpb_t5931); _cmpr_t5932; })); _wr; })) && (({ __auto_type _ord_t5933 = (List_i64_get(esite, i)); __auto_type _wr = ((_ord_t5933 != List_i64_get(esite, j))); _wr; }) || List_bool_get(eloop, i)))) {
#line 1595 "src/racecheck.tr"
                ({ __auto_type _ord_t5934 = (({ TrStr _tr_cl = (List_TrStr_get(eloc, i)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [T-9] lock-order inversion: the thread spawned here runs '", 60LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5936 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5934); TrStr _tr_cr = (List_TrStr_get(ewho, i)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which locks '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t5935 = (List_TrStr_get(ea, i)); __auto_type _ord_t5938 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5936); TrStr _tr_cr = (_rc_lock_show(_at_t5935)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' then '", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t5937 = (List_TrStr_get(eb, i)); __auto_type _ord_t5939 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5938); TrStr _tr_cr = (_rc_lock_show(_at_t5937)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', while the thread spawned at ", 31LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5940 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5939); TrStr _tr_cr = (List_TrStr_get(eloc, j)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" (running '", 11LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5941 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5940); TrStr _tr_cr = (List_TrStr_get(ewho, j)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("') locks them in the opposite order: the two threads can deadlock.\n      FIX: always acquire the mutexes in one global order (pass them to every thread in the same order, or order them inside '", 193LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5942 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5941); TrStr _tr_cr = (List_TrStr_get(ewho, i)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("').", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(ck->msgs, _ord_t5942); _tr_str_release(_at_t5935); _tr_str_release(_at_t5937); _tr_str_release(_ord_t5942); });
            }
#line 1596 "src/racecheck.tr"
            j = (j + 1LL);
        }
#line 1597 "src/racecheck.tr"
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

