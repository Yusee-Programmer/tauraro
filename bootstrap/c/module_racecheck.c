#include "tauraro_types.h"

TrStr _rc_ident_of(Expr* v);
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
void _pcw_rt(TrMap* rt, TrStr key, FunctionDef* f);
void _pcw_fn(FunctionDef* f, TrStr cls, TrMap* out, TrMap* rt);
TrStr _pcw_cls(List_TrStr* vn, List_TrStr* vt, TrStr n);
void _pcw_bind(TrStr n, Expr* v, List_TrStr* fresh, List_TrStr* vn, List_TrStr* vt, TrMap* rt);
void _pcw_block(Block* b, List_TrStr* fresh, List_TrStr* vn, List_TrStr* vt, bool ctor, TrMap* out, TrMap* rt);
void _pcw_pblock(Block** pb, List_TrStr* fresh, List_TrStr* vn, List_TrStr* vt, bool ctor, TrMap* out, TrMap* rt);
void _pcw_stmt(Stmt* sp, List_TrStr* fresh, List_TrStr* vn, List_TrStr* vt, bool ctor, TrMap* out, TrMap* rt);

__attribute__((hot)) void RcCk_ty_check(RcCk* self, AstType** t, TrStr file, long long line) {
#line 294 "src/racecheck.tr"
    if ((((unsigned long long)(t)) == ((unsigned long long)(0LL)))) {
#line 294 "src/racecheck.tr"
        return;
    }
#line 295 "src/racecheck.tr"
    AstType* ty = _TR_PTR_DEREF(t);
#line 296 "src/racecheck.tr"
    bool coll = ((((_tr_str_eqv((ty->name), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((ty->name), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((ty->name), (_tr_str_lit_len("Set", 3LL)))) || _tr_str_eqv((ty->name), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((ty->name), (_tr_str_lit_len("Map", 3LL))));
#line 297 "src/racecheck.tr"
    long long i = 0LL;
#line 298 "src/racecheck.tr"
    while ((i < ty->args->len)) {
#line 299 "src/racecheck.tr"
        AstType** a = ((AstType**)List_ptr_get(ty->args, i));
#line 300 "src/racecheck.tr"
        if (((((coll && (!_tr_str_eqv((ty->name), (_tr_str_lit_len("List", 4LL))))) && (!_tr_str_eqv((ty->name), (_tr_str_lit_len("Vec", 3LL))))) && (((unsigned long long)(a)) != ((unsigned long long)(0LL)))) && (_tr_str_eqv((_TR_PTR_DEREF(a)->name), (_tr_str_lit_len("Shared", 6LL))) || _tr_str_eqv((_TR_PTR_DEREF(a)->name), (_tr_str_lit_len("Weak", 4LL)))))) {
#line 301 "src/racecheck.tr"
            ({ __auto_type _ord_t6214 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((file), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(line)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [T-11] '", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6215 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6214); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (ty->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' cannot hold '", 15LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6216 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6215); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_TR_PTR_DEREF(a)->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[..]' elements: reference-counted shared handles are supported as `List`/`Vec` elements only.\n      FIX: use a `List[", 117LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t6217 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6216); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_TR_PTR_DEREF(a)->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[..]]`, or wrap the handle in a small class (`class Handle: pub inner: Shared[T]`) and store that.", 98LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t6217); _tr_str_release(_ord_t6217); });
#line 302 "src/racecheck.tr"
            return;
        }
#line 303 "src/racecheck.tr"
        RcCk_ty_check(self, a, file, line);
#line 304 "src/racecheck.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) TrStr RcCk_where(RcCk* self, long long line) {
#line 307 "src/racecheck.tr"
    long long l = line;
#line 308 "src/racecheck.tr"
    if ((l <= 0LL)) {
#line 308 "src/racecheck.tr"
        l = self->cur->line;
    }
#line 309 "src/racecheck.tr"
    return ({ __auto_type _ord_t6218 = (_tr_strx_concatv((self->cur->file), (_tr_str_lit_len(":", 1LL)))); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6218); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(l)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
}

__attribute__((hot)) TrStr RcCk_ltype(RcCk* self, RcFn* f, TrStr name) {
#line 312 "src/racecheck.tr"
    long long i = (f->params->len - 1LL);
#line 313 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 314 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6219 = (List_TrStr_get(f->params, i)); TrStr _cmpb_t6220 = (name); _Bool _cmpr_t6221 = _tr_str_eqv(_cmpa_t6219, _cmpb_t6220); _tr_str_release(_cmpa_t6219); _cmpr_t6221; })) {
#line 314 "src/racecheck.tr"
            return List_TrStr_get(f->ptypes, i);
        }
#line 315 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 316 "src/racecheck.tr"
    i = (f->ltn->len - 1LL);
#line 317 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 318 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6222 = (List_TrStr_get(f->ltn, i)); TrStr _cmpb_t6223 = (name); _Bool _cmpr_t6224 = _tr_str_eqv(_cmpa_t6222, _cmpb_t6223); _tr_str_release(_cmpa_t6222); _cmpr_t6224; })) {
#line 318 "src/racecheck.tr"
            return List_TrStr_get(f->ltt, i);
        }
#line 319 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 320 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr RcCk_ltarg_of(RcCk* self, RcFn* f, TrStr name) {
#line 323 "src/racecheck.tr"
    long long i = (f->params->len - 1LL);
#line 324 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 325 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6225 = (List_TrStr_get(f->params, i)); TrStr _cmpb_t6226 = (name); _Bool _cmpr_t6227 = _tr_str_eqv(_cmpa_t6225, _cmpb_t6226); _tr_str_release(_cmpa_t6225); _cmpr_t6227; })) {
#line 325 "src/racecheck.tr"
            return List_TrStr_get(f->pinner, i);
        }
#line 326 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 327 "src/racecheck.tr"
    i = (f->ltn->len - 1LL);
#line 328 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 329 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6228 = (List_TrStr_get(f->ltn, i)); TrStr _cmpb_t6229 = (name); _Bool _cmpr_t6230 = _tr_str_eqv(_cmpa_t6228, _cmpb_t6229); _tr_str_release(_cmpa_t6228); _cmpr_t6230; })) {
#line 329 "src/racecheck.tr"
            return List_TrStr_get(f->ltarg, i);
        }
#line 330 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 331 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr RcCk_lclass(RcCk* self, RcFn* f, TrStr name) {
#line 335 "src/racecheck.tr"
    TrStr t = RcCk_ltype(self, f, name);
#line 336 "src/racecheck.tr"
    if (_tr_str_eqv((t), (_tr_str_lit_len("Shared", 6LL)))) {
#line 336 "src/racecheck.tr"
        TrStr _trret858 = RcCk_ltarg_of(self, f, name);
        _tr_str_release(t);
        return _trret858;
    }
#line 337 "src/racecheck.tr"
    TrStr _trret859 = _tr_str_retain(t);
    _tr_str_release(t);
    return _trret859;
}

__attribute__((hot)) long long RcCk_ldepth_of(RcCk* self, RcFn* f, TrStr name) {
#line 340 "src/racecheck.tr"
    if (_rc_has(f->params, name)) {
#line 340 "src/racecheck.tr"
        return 0LL;
    }
#line 341 "src/racecheck.tr"
    long long i = (f->ltn->len - 1LL);
#line 342 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 343 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6231 = (List_TrStr_get(f->ltn, i)); TrStr _cmpb_t6232 = (name); _Bool _cmpr_t6233 = _tr_str_eqv(_cmpa_t6231, _cmpb_t6232); _tr_str_release(_cmpa_t6231); _cmpr_t6233; })) {
#line 343 "src/racecheck.tr"
            return List_i64_get(f->ldepth, i);
        }
#line 344 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 345 "src/racecheck.tr"
    return (0LL - 1LL);
}

__attribute__((hot)) bool RcCk_mentions(RcCk* self, Stmt* sp, TrStr name) {
#line 349 "src/racecheck.tr"
    RcFn* tmp = ({ TrStr _apt_t6234 = _tr_str_retain(self->cur->file); __auto_type _wr = (_rc_new_fn(_tr_str_lit_len("", 0LL), _apt_t6234, self->cur->line, true)); _tr_str_release(_apt_t6234); _wr; });
#line 350 "src/racecheck.tr"
    RcFn* saved = _tr_obj_retain(self->cur);
#line 351 "src/racecheck.tr"
    long long sl = self->cur_line;
#line 352 "src/racecheck.tr"
    bool ss = self->seen_spawn;
#line 353 "src/racecheck.tr"
    RcFn* _cltmp_t6235 = _tr_obj_retain(tmp);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t6235;
#line 354 "src/racecheck.tr"
    RcCk_stmt(self, sp);
#line 355 "src/racecheck.tr"
    RcFn* _cltmp_t6236 = _tr_obj_retain(saved);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t6236;
#line 356 "src/racecheck.tr"
    self->cur_line = sl;
#line 357 "src/racecheck.tr"
    self->seen_spawn = ss;
#line 358 "src/racecheck.tr"
    bool _trret860 = _rc_has(tmp->idents, name);
    _tr_obj_release(tmp, _trdrop_RcFn);
    _tr_obj_release(saved, _trdrop_RcFn);
    return _trret860;
}

__attribute__((hot)) bool RcCk_stmt_awaits(RcCk* self, Stmt* sp) {
#line 362 "src/racecheck.tr"
    RcFn* tmp = ({ TrStr _apt_t6237 = _tr_str_retain(self->cur->file); __auto_type _wr = (_rc_new_fn(_tr_str_lit_len("", 0LL), _apt_t6237, self->cur->line, true)); _tr_str_release(_apt_t6237); _wr; });
#line 363 "src/racecheck.tr"
    RcFn* saved = _tr_obj_retain(self->cur);
#line 364 "src/racecheck.tr"
    long long sl = self->cur_line;
#line 365 "src/racecheck.tr"
    bool ss = self->seen_spawn;
#line 366 "src/racecheck.tr"
    RcFn* _cltmp_t6238 = _tr_obj_retain(tmp);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t6238;
#line 367 "src/racecheck.tr"
    RcCk_stmt(self, sp);
#line 368 "src/racecheck.tr"
    RcFn* _cltmp_t6239 = _tr_obj_retain(saved);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t6239;
#line 369 "src/racecheck.tr"
    self->cur_line = sl;
#line 370 "src/racecheck.tr"
    self->seen_spawn = ss;
#line 371 "src/racecheck.tr"
    bool _trret861 = (tmp->awaits > 0LL);
    _tr_obj_release(tmp, _trdrop_RcFn);
    _tr_obj_release(saved, _trdrop_RcFn);
    return _trret861;
}

__attribute__((hot)) void RcCk_note(RcCk* self, TrStr name, bool w) {
#line 374 "src/racecheck.tr"
    if ((_rc_has(self->cur->locals, name) || _rc_has(self->cur->params, name))) {
#line 374 "src/racecheck.tr"
        return;
    }
#line 375 "src/racecheck.tr"
    List_TrStr_append(self->cur->touched, name);
#line 376 "src/racecheck.tr"
    List_bool_append(self->cur->touched_w, w);
#line 377 "src/racecheck.tr"
    List_bool_append(self->cur->touched_after, self->seen_spawn);
#line 378 "src/racecheck.tr"
    List_i64_append(self->cur->touched_line, self->cur_line);
}

__attribute__((hot)) void RcCk_wpath(RcCk* self, Expr* target) {
#line 381 "src/racecheck.tr"
    TrStr r = _rc_root(target);
#line 382 "src/racecheck.tr"
    if (_tr_str_eqv((r), (_tr_str_lit_len("", 0LL)))) {
#line 382 "src/racecheck.tr"
        _tr_str_release(r);
        return;
    }
#line 383 "src/racecheck.tr"
    List_TrStr_append(self->cur->wroot, r);
#line 384 "src/racecheck.tr"
    ({ TrStr _ord_t6240 = (_rc_first_prop(target)); List_TrStr_append(self->cur->wprop, _ord_t6240); _tr_str_release(_ord_t6240); });
#line 385 "src/racecheck.tr"
    List_bool_append(self->cur->wafter, self->seen_spawn);
#line 386 "src/racecheck.tr"
    RcCk_note(self, r, true);
    _tr_str_release(r);
}

__attribute__((hot)) void RcCk_block(RcCk* self, Block* b) {
#line 389 "src/racecheck.tr"
    long long i = 0LL;
#line 390 "src/racecheck.tr"
    while ((i < b->stmts->len)) {
#line 391 "src/racecheck.tr"
        RcCk_stmt(self, ((Stmt*)List_ptr_get(b->stmts, i)));
#line 392 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 393 "src/racecheck.tr"
    RcCk_lock_scan(self, b);
}

__attribute__((hot)) void RcCk_pblock(RcCk* self, Block** pb) {
#line 396 "src/racecheck.tr"
    if ((((unsigned long long)(pb)) == ((unsigned long long)(0LL)))) {
#line 396 "src/racecheck.tr"
        return;
    }
#line 397 "src/racecheck.tr"
    RcCk_block(self, _TR_PTR_DEREF(pb));
}

__attribute__((hot)) void RcCk_declare(RcCk* self, TrStr name) {
#line 400 "src/racecheck.tr"
    List_TrStr_append(self->cur->locals, name);
}

__attribute__((hot)) void RcCk_inherit_held(RcCk* self, Stmt* sp, List_TrStr* held) {
#line 406 "src/racecheck.tr"
    __auto_type _t6241 = _TR_PTR_DEREF(sp);
    if (_t6241.tag == Stmt_SIf) {
        __auto_type tb = _t6241.data.SIf.then_b;
__auto_type elifs = _t6241.data.SIf.elifs;
__auto_type eb = _t6241.data.SIf.else_b;
#line 408 "src/racecheck.tr"
        RcCk_rescan_held(self, tb, held);
#line 409 "src/racecheck.tr"
        RcCk_rescan_held(self, eb, held);
#line 410 "src/racecheck.tr"
        long long ei = 0LL;
#line 411 "src/racecheck.tr"
        while ((ei < elifs->len)) {
#line 412 "src/racecheck.tr"
            if ((((unsigned long long)(((ElifClause*)List_ptr_get(elifs, ei))->body)) != ((unsigned long long)(0LL)))) {
#line 412 "src/racecheck.tr"
                RcCk_rescan_held(self, _TR_PTR_DEREF(((ElifClause*)List_ptr_get(elifs, ei))->body), held);
            }
#line 413 "src/racecheck.tr"
            ei = (ei + 1LL);
        }
    } else if (_t6241.tag == Stmt_SWhile) {
        __auto_type wb = _t6241.data.SWhile.body;
        RcCk_rescan_held(self, wb, held);
    } else if (_t6241.tag == Stmt_SFor) {
        __auto_type fb = _t6241.data.SFor.body;
        RcCk_rescan_held(self, fb, held);
    } else if (_t6241.tag == Stmt_SForUnpack) {
        __auto_type fub = _t6241.data.SForUnpack.body;
        RcCk_rescan_held(self, fub, held);
    } else if (_t6241.tag == Stmt_SUnsafe) {
        __auto_type ub = _t6241.data.SUnsafe.body;
        RcCk_rescan_held(self, ub, held);
    } else if (_t6241.tag == Stmt_SWith) {
        __auto_type wb2 = _t6241.data.SWith.body;
        RcCk_rescan_held(self, wb2, held);
    } else if (_t6241.tag == Stmt_STry) {
        __auto_type tb2 = _t6241.data.STry.try_body;
        RcCk_rescan_held(self, tb2, held);
    } else if (1) {
        __auto_type _ = _t6241;
        /* pass */
    }
}

__attribute__((hot)) void RcCk_rescan_held(RcCk* self, Block* nb, List_TrStr* held) {
#line 423 "src/racecheck.tr"
    TrStr key = _tr_str_wrap(_tr_uint_to_str((unsigned long long)(((unsigned long long)(nb)))));
#line 424 "src/racecheck.tr"
    _tr_dict_set(self->held_for, _tr_strz(key), _tr_coll_retain((void*)(held)));
#line 425 "src/racecheck.tr"
    long long n0 = self->cur->msgs->len;
#line 426 "src/racecheck.tr"
    RcCk_lock_scan(self, nb);
#line 427 "src/racecheck.tr"
    while ((self->cur->msgs->len > n0)) {
#line 427 "src/racecheck.tr"
        List_TrStr_pop(self->cur->msgs);
    }
#line 428 "src/racecheck.tr"
    _tr_dict_remove(self->held_for, _tr_strz(key));
    _tr_str_release(key);
}

__attribute__((hot)) TrStr RcCk_lock_key(RcCk* self, TrStr n) {
#line 433 "src/racecheck.tr"
    long long pi = (self->cur->params->len - 1LL);
#line 434 "src/racecheck.tr"
    while ((pi >= 0LL)) {
#line 435 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6242 = (List_TrStr_get(self->cur->params, pi)); TrStr _cmpb_t6243 = (n); _Bool _cmpr_t6244 = _tr_str_eqv(_cmpa_t6242, _cmpb_t6243); _tr_str_release(_cmpa_t6242); _cmpr_t6244; })) {
#line 435 "src/racecheck.tr"
            return ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("@", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        }
#line 436 "src/racecheck.tr"
        pi = (pi - 1LL);
    }
#line 437 "src/racecheck.tr"
    if (_rc_has(self->cur->locals, n)) {
#line 437 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 438 "src/racecheck.tr"
    return _tr_str_retain(n);
}

__attribute__((hot)) void RcCk_add_pair(RcCk* self, TrStr lk_a, TrStr lk_b) {
#line 441 "src/racecheck.tr"
    if (((_tr_str_eqv((lk_a), (_tr_str_lit_len("", 0LL))) || _tr_str_eqv((lk_b), (_tr_str_lit_len("", 0LL)))) || _tr_str_eqv((lk_a), (lk_b)))) {
#line 441 "src/racecheck.tr"
        return;
    }
#line 442 "src/racecheck.tr"
    long long pdk = 0LL;
#line 443 "src/racecheck.tr"
    while ((pdk < self->cur->pairs_a->len)) {
#line 444 "src/racecheck.tr"
        if ((({ TrStr _cmpa_t6245 = (List_TrStr_get(self->cur->pairs_a, pdk)); TrStr _cmpb_t6246 = (lk_a); _Bool _cmpr_t6247 = _tr_str_eqv(_cmpa_t6245, _cmpb_t6246); _tr_str_release(_cmpa_t6245); _cmpr_t6247; }) && ({ TrStr _cmpa_t6248 = (List_TrStr_get(self->cur->pairs_b, pdk)); TrStr _cmpb_t6249 = (lk_b); _Bool _cmpr_t6250 = _tr_str_eqv(_cmpa_t6248, _cmpb_t6249); _tr_str_release(_cmpa_t6248); _cmpr_t6250; }))) {
#line 444 "src/racecheck.tr"
            return;
        }
#line 445 "src/racecheck.tr"
        pdk = (pdk + 1LL);
    }
#line 446 "src/racecheck.tr"
    List_TrStr_append(self->cur->pairs_a, lk_a);
#line 447 "src/racecheck.tr"
    List_TrStr_append(self->cur->pairs_b, lk_b);
}

__attribute__((hot)) TrStr RcCk_lock_ref(RcCk* self, Expr* o) {
#line 454 "src/racecheck.tr"
    TrStr _sfo_t6251 = self->lk_kind;
    self->lk_kind = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t6251);
#line 455 "src/racecheck.tr"
    if (_rc_nul(o)) {
#line 455 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 456 "src/racecheck.tr"
    __auto_type _t6252 = _TR_PTR_DEREF(o);
    if (_t6252.tag == Expr_EPropAccess) {
        __auto_type b = _t6252.data.EPropAccess.obj;
__auto_type fld = _t6252.data.EPropAccess.prop;
#line 458 "src/racecheck.tr"
        TrStr bn = _rc_ident_of(b);
#line 459 "src/racecheck.tr"
        if (_tr_str_eqv((bn), (_tr_str_lit_len("", 0LL)))) {
#line 459 "src/racecheck.tr"
            _tr_str_release(bn);
            return _tr_str_lit_len("", 0LL);
        }
#line 460 "src/racecheck.tr"
        TrStr cls = _tr_str_lit_len("", 0LL);
#line 461 "src/racecheck.tr"
        if (_tr_str_eqv((bn), (_tr_str_lit_len("self", 4LL)))) {
#line 462 "src/racecheck.tr"
            long long d = ({ TrStr _apt_t6253 = _tr_str_retain(self->cur->name); __auto_type _wr = (_rc_dot(_apt_t6253)); _tr_str_release(_apt_t6253); _wr; });
#line 463 "src/racecheck.tr"
            if ((d > 0LL)) {
#line 463 "src/racecheck.tr"
                TrStr _strtmp_t6254 = _tr_str_slicev((self->cur->name), 0LL, d);
                _tr_str_release(cls);
                cls = _strtmp_t6254;
            }
        } else {
#line 465 "src/racecheck.tr"
            TrStr _strtmp_t6255 = RcCk_lclass(self, self->cur, bn);
            _tr_str_release(cls);
            cls = _strtmp_t6255;
#line 466 "src/racecheck.tr"
            if (((_tr_str_eqv((cls), (_tr_str_lit_len("", 0LL))) && (!_rc_has(self->cur->locals, bn))) && (!_rc_has(self->cur->params, bn)))) {
#line 467 "src/racecheck.tr"
                long long gq = 0LL;
#line 468 "src/racecheck.tr"
                while ((gq < self->gnames->len)) {
#line 469 "src/racecheck.tr"
                    if (({ TrStr _cmpa_t6256 = (List_TrStr_get(self->gnames, gq)); TrStr _cmpb_t6257 = (bn); _Bool _cmpr_t6258 = _tr_str_eqv(_cmpa_t6256, _cmpb_t6257); _tr_str_release(_cmpa_t6256); _cmpr_t6258; })) {
#line 469 "src/racecheck.tr"
                        TrStr _strtmp_t6259 = List_TrStr_get(self->gtn, gq);
                        _tr_str_release(cls);
                        cls = _strtmp_t6259;
                    }
#line 470 "src/racecheck.tr"
                    gq = (gq + 1LL);
                }
            }
        }
#line 471 "src/racecheck.tr"
        long long ci = RcCk_find_class(self, cls);
#line 472 "src/racecheck.tr"
        if ((ci < 0LL)) {
#line 472 "src/racecheck.tr"
            _tr_str_release(bn);
            _tr_str_release(cls);
            return _tr_str_lit_len("", 0LL);
        }
#line 473 "src/racecheck.tr"
        ClassDef* c = ((ClassDef*)List_ptr_get(self->classes, ci));
#line 474 "src/racecheck.tr"
        long long fi = 0LL;
#line 475 "src/racecheck.tr"
        while ((fi < c->fields->len)) {
#line 476 "src/racecheck.tr"
            FieldDef* fd = ((FieldDef*)List_ptr_get(c->fields, fi));
#line 477 "src/racecheck.tr"
            if ((_tr_str_eqv((fd->name), (fld)) && (((unsigned long long)(fd->ty)) != ((unsigned long long)(0LL))))) {
#line 478 "src/racecheck.tr"
                TrStr tn = _tr_str_retain(_TR_PTR_DEREF(fd->ty)->name);
#line 479 "src/racecheck.tr"
                if (((_tr_str_eqv((tn), (_tr_str_lit_len("Shared", 6LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("Weak", 4LL)))) && (_TR_PTR_DEREF(fd->ty)->args->len > 0LL))) {
#line 479 "src/racecheck.tr"
                    TrStr _strtmp_t6260 = _tr_str_retain(_TR_PTR_DEREF(((AstType**)List_ptr_get(_TR_PTR_DEREF(fd->ty)->args, 0LL)))->name);
                    _tr_str_release(tn);
                    tn = _strtmp_t6260;
                }
#line 480 "src/racecheck.tr"
                if ((_tr_str_eqv((tn), (_tr_str_lit_len("Mutex", 5LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("RwLock", 6LL))))) {
#line 481 "src/racecheck.tr"
                    TrStr _sfo_t6261 = self->lk_kind;
                    self->lk_kind = _tr_str_retain(tn);
                    _tr_str_release(_sfo_t6261);
#line 482 "src/racecheck.tr"
                    TrStr _trret862 = ({ TrStr _tr_cl = (_tr_strx_concatv((cls), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (fld)); _tr_str_release(_tr_cl); _tr_cres; });
                    _tr_str_release(bn);
                    _tr_str_release(cls);
                    _tr_str_release(tn);
                    return _trret862;
                }
                _tr_str_release(tn);
            }
#line 483 "src/racecheck.tr"
            fi = (fi + 1LL);
        }
        _tr_str_release(bn);
        _tr_str_release(cls);
    } else if (_t6252.tag == Expr_EIndex) {
        __auto_type b2 = _t6252.data.EIndex.obj;
__auto_type ix = _t6252.data.EIndex._tr_v_index;
#line 485 "src/racecheck.tr"
        TrStr bn2 = _rc_ident_of(b2);
#line 486 "src/racecheck.tr"
        if (((_tr_str_eqv((bn2), (_tr_str_lit_len("", 0LL))) || _rc_has(self->cur->locals, bn2)) || _rc_has(self->cur->params, bn2))) {
#line 486 "src/racecheck.tr"
            _tr_str_release(bn2);
            return _tr_str_lit_len("", 0LL);
        }
#line 487 "src/racecheck.tr"
        long long gi = (0LL - 1LL);
#line 488 "src/racecheck.tr"
        long long gq2 = 0LL;
#line 489 "src/racecheck.tr"
        while ((gq2 < self->gnames->len)) {
#line 490 "src/racecheck.tr"
            if (({ TrStr _cmpa_t6262 = (List_TrStr_get(self->gnames, gq2)); TrStr _cmpb_t6263 = (bn2); _Bool _cmpr_t6264 = _tr_str_eqv(_cmpa_t6262, _cmpb_t6263); _tr_str_release(_cmpa_t6262); _cmpr_t6264; })) {
#line 490 "src/racecheck.tr"
                gi = gq2;
            }
#line 491 "src/racecheck.tr"
            gq2 = (gq2 + 1LL);
        }
#line 492 "src/racecheck.tr"
        if ((gi < 0LL)) {
#line 492 "src/racecheck.tr"
            _tr_str_release(bn2);
            return _tr_str_lit_len("", 0LL);
        }
#line 493 "src/racecheck.tr"
        TrStr ixs = _tr_str_lit_len("", 0LL);
#line 494 "src/racecheck.tr"
        if ((!_rc_nul(ix))) {
#line 495 "src/racecheck.tr"
            __auto_type _t6265 = _TR_PTR_DEREF(ix);
            if (_t6265.tag == Expr_ELitInt) {
                __auto_type v = _t6265.data.ELitInt.val;
                TrStr _strtmp_t6266 = _tr_str_wrap(_tr_int_to_str((long long)(v)));
                _tr_str_release(ixs);
                ixs = _strtmp_t6266;
            } else if (_t6265.tag == Expr_EIdent) {
                __auto_type ixn = _t6265.data.EIdent.name;
                TrStr _strtmp_t6267 = _tr_str_retain(ixn);
                _tr_str_release(ixs);
                ixs = _strtmp_t6267;
            } else if (1) {
                __auto_type _ = _t6265;
                /* pass */
            }
        }
#line 499 "src/racecheck.tr"
        if (_tr_str_eqv((ixs), (_tr_str_lit_len("", 0LL)))) {
#line 499 "src/racecheck.tr"
            _tr_str_release(bn2);
            _tr_str_release(ixs);
            return _tr_str_lit_len("", 0LL);
        }
#line 500 "src/racecheck.tr"
        TrStr et = List_TrStr_get(self->gtarg, gi);
#line 501 "src/racecheck.tr"
        if (((!_tr_str_eqv((et), (_tr_str_lit_len("Mutex", 5LL)))) && (!_tr_str_eqv((et), (_tr_str_lit_len("RwLock", 6LL)))))) {
#line 501 "src/racecheck.tr"
            _tr_str_release(bn2);
            _tr_str_release(ixs);
            _tr_str_release(et);
            return _tr_str_lit_len("", 0LL);
        }
#line 502 "src/racecheck.tr"
        TrStr _sfo_t6268 = self->lk_kind;
        self->lk_kind = _tr_str_retain(et);
        _tr_str_release(_sfo_t6268);
#line 503 "src/racecheck.tr"
        TrStr _trret863 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((bn2), (_tr_str_lit_len("[", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (ixs)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("]", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        _tr_str_release(bn2);
        _tr_str_release(ixs);
        _tr_str_release(et);
        return _trret863;
    } else if (1) {
        __auto_type _ = _t6252;
        /* pass */
    }
#line 505 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) bool RcCk_elem_is_lock(RcCk* self, Expr* o) {
#line 510 "src/racecheck.tr"
    if (_rc_nul(o)) {
#line 510 "src/racecheck.tr"
        return false;
    }
#line 511 "src/racecheck.tr"
    __auto_type _t6269 = _TR_PTR_DEREF(o);
    if (_t6269.tag == Expr_EIndex) {
        __auto_type b = _t6269.data.EIndex.obj;
#line 513 "src/racecheck.tr"
        TrStr bn = _rc_ident_of(b);
#line 514 "src/racecheck.tr"
        long long gq = 0LL;
#line 515 "src/racecheck.tr"
        while ((gq < self->gnames->len)) {
#line 516 "src/racecheck.tr"
            if ((({ TrStr _cmpa_t6270 = (List_TrStr_get(self->gnames, gq)); TrStr _cmpb_t6271 = (bn); _Bool _cmpr_t6272 = _tr_str_eqv(_cmpa_t6270, _cmpb_t6271); _tr_str_release(_cmpa_t6270); _cmpr_t6272; }) && (gq < self->gtarg->len))) {
#line 516 "src/racecheck.tr"
                bool _trret864 = ({ TrStr _at_t6273 = (List_TrStr_get(self->gtarg, gq)); __auto_type _wr = (_rc_sync_ty(_at_t6273)); _tr_str_release(_at_t6273); _wr; });
                _tr_str_release(bn);
                return _trret864;
            }
#line 517 "src/racecheck.tr"
            gq = (gq + 1LL);
        }
        _tr_str_release(bn);
    } else if (1) {
        __auto_type _ = _t6269;
        /* pass */
    }
#line 519 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) void RcCk_add_acq(RcCk* self, TrStr k) {
#line 522 "src/racecheck.tr"
    if (((!_tr_str_eqv((k), (_tr_str_lit_len("", 0LL)))) && (!_rc_has(self->cur->acq, k)))) {
#line 522 "src/racecheck.tr"
        List_TrStr_append(self->cur->acq, k);
    }
}

__attribute__((hot)) TrStr RcCk_key_in(RcCk* self, RcFn* f, TrStr x) {
#line 526 "src/racecheck.tr"
    if (_tr_str_eqv((x), (_tr_str_lit_len("", 0LL)))) {
#line 526 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 527 "src/racecheck.tr"
    long long pi = (f->params->len - 1LL);
#line 528 "src/racecheck.tr"
    while ((pi >= 0LL)) {
#line 529 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6274 = (List_TrStr_get(f->params, pi)); TrStr _cmpb_t6275 = (x); _Bool _cmpr_t6276 = _tr_str_eqv(_cmpa_t6274, _cmpb_t6275); _tr_str_release(_cmpa_t6274); _cmpr_t6276; })) {
#line 529 "src/racecheck.tr"
            return ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("@", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        }
#line 530 "src/racecheck.tr"
        pi = (pi - 1LL);
    }
#line 531 "src/racecheck.tr"
    if (_rc_has(f->locals, x)) {
#line 531 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 532 "src/racecheck.tr"
    return _tr_str_retain(x);
}

__attribute__((hot)) void RcCk_lock_summaries(RcCk* self) {
#line 538 "src/racecheck.tr"
    bool changed = true;
#line 539 "src/racecheck.tr"
    long long rounds = 0LL;
#line 540 "src/racecheck.tr"
    while ((changed && (rounds < 16LL))) {
#line 541 "src/racecheck.tr"
        changed = false;
#line 542 "src/racecheck.tr"
        rounds = (rounds + 1LL);
#line 543 "src/racecheck.tr"
        long long fi = 0LL;
#line 544 "src/racecheck.tr"
        while ((fi < self->fns->len)) {
#line 545 "src/racecheck.tr"
            RcFn* f = ((RcFn*)List_ptr_get(self->fns, fi));
#line 546 "src/racecheck.tr"
            if ((!f->is_lib)) {
#line 547 "src/racecheck.tr"
                long long ci = 0LL;
#line 548 "src/racecheck.tr"
                while ((ci < f->calls->len)) {
#line 549 "src/racecheck.tr"
                    long long gi = ({ TrStr _at_t6277 = (List_TrStr_get(f->calls, ci)); __auto_type _wr = (RcCk_find_fn(self, _at_t6277)); _tr_str_release(_at_t6277); _wr; });
#line 550 "src/racecheck.tr"
                    if (((gi >= 0LL) && (gi != fi))) {
#line 551 "src/racecheck.tr"
                        RcFn* g = ((RcFn*)List_ptr_get(self->fns, gi));
#line 552 "src/racecheck.tr"
                        long long ak = 0LL;
#line 553 "src/racecheck.tr"
                        while ((ak < g->acq->len)) {
#line 554 "src/racecheck.tr"
                            TrStr k = List_TrStr_get(g->acq, ak);
#line 555 "src/racecheck.tr"
                            TrStr mk = _tr_str_retain(k);
#line 556 "src/racecheck.tr"
                            if (_tr_str_starts_withv((k), (_tr_str_lit_len("@", 1LL)))) {
#line 557 "src/racecheck.tr"
                                TrStr _strtmp_t6278 = _tr_str_lit_len("", 0LL);
                                _tr_str_release(mk);
                                mk = _strtmp_t6278;
#line 558 "src/racecheck.tr"
                                long long j = _tr_str_to_int(_tr_strz(_tr_str_slicev((k), 1LL, _tr_str_lenv((k)))));
#line 559 "src/racecheck.tr"
                                long long cj = 0LL;
#line 560 "src/racecheck.tr"
                                while ((cj < f->ca_fn->len)) {
#line 561 "src/racecheck.tr"
                                    if ((({ __auto_type _ord_t6279 = (List_TrStr_get(f->ca_fn, cj)); __auto_type _wr = (({ TrStr _cmpa_t6280 = (_ord_t6279); TrStr _cmpb_t6281 = (g->name); _Bool _cmpr_t6282 = _tr_str_eqv(_cmpa_t6280, _cmpb_t6281); _tr_str_release(_cmpa_t6280); _cmpr_t6282; })); _wr; }) && (List_i64_get(f->ca_idx, cj) == j))) {
#line 561 "src/racecheck.tr"
                                        TrStr _strtmp_t6284 = ({ TrStr _at_t6283 = (List_TrStr_get(f->ca_name, cj)); __auto_type _wr = (RcCk_key_in(self, f, _at_t6283)); _tr_str_release(_at_t6283); _wr; });
                                        _tr_str_release(mk);
                                        mk = _strtmp_t6284;
                                    }
#line 562 "src/racecheck.tr"
                                    cj = (cj + 1LL);
                                }
                            }
#line 563 "src/racecheck.tr"
                            if (((!_tr_str_eqv((mk), (_tr_str_lit_len("", 0LL)))) && (!_rc_has(f->acq, mk)))) {
#line 564 "src/racecheck.tr"
                                List_TrStr_append(f->acq, mk);
#line 565 "src/racecheck.tr"
                                changed = true;
                            }
#line 566 "src/racecheck.tr"
                            ak = (ak + 1LL);
                            _tr_str_release(k);
                            _tr_str_release(mk);
                        }
                    }
#line 567 "src/racecheck.tr"
                    ci = (ci + 1LL);
                }
            }
#line 568 "src/racecheck.tr"
            fi = (fi + 1LL);
        }
    }
#line 569 "src/racecheck.tr"
    long long fi2 = 0LL;
#line 570 "src/racecheck.tr"
    while ((fi2 < self->fns->len)) {
#line 571 "src/racecheck.tr"
        RcFn* f2 = ((RcFn*)List_ptr_get(self->fns, fi2));
#line 572 "src/racecheck.tr"
        if ((!f2->is_lib)) {
#line 573 "src/racecheck.tr"
            RcFn* saved = _tr_obj_retain(self->cur);
#line 574 "src/racecheck.tr"
            RcFn* _cltmp_t6285 = _tr_obj_retain(f2);
            _tr_obj_release(self->cur, _trdrop_RcFn);
            self->cur = _cltmp_t6285;
#line 575 "src/racecheck.tr"
            long long pi = 0LL;
#line 576 "src/racecheck.tr"
            while ((pi < f2->pend_fn->len)) {
#line 577 "src/racecheck.tr"
                long long gi2 = ({ TrStr _at_t6286 = (List_TrStr_get(f2->pend_fn, pi)); __auto_type _wr = (RcCk_find_fn(self, _at_t6286)); _tr_str_release(_at_t6286); _wr; });
#line 578 "src/racecheck.tr"
                if ((gi2 >= 0LL)) {
#line 579 "src/racecheck.tr"
                    RcFn* g2 = ((RcFn*)List_ptr_get(self->fns, gi2));
#line 580 "src/racecheck.tr"
                    List_TrStr* pargs = _tr_str_splitv((List_TrStr_get(f2->pend_args, pi)), (_tr_str_lit_len(",", 1LL)));
#line 581 "src/racecheck.tr"
                    long long ak2 = 0LL;
#line 582 "src/racecheck.tr"
                    while ((ak2 < g2->acq->len)) {
#line 583 "src/racecheck.tr"
                        TrStr k2 = List_TrStr_get(g2->acq, ak2);
#line 584 "src/racecheck.tr"
                        TrStr mk2 = _tr_str_retain(k2);
#line 585 "src/racecheck.tr"
                        if (_tr_str_starts_withv((k2), (_tr_str_lit_len("@", 1LL)))) {
#line 586 "src/racecheck.tr"
                            TrStr _strtmp_t6287 = _tr_str_lit_len("", 0LL);
                            _tr_str_release(mk2);
                            mk2 = _strtmp_t6287;
#line 587 "src/racecheck.tr"
                            long long j2 = _tr_str_to_int(_tr_strz(_tr_str_slicev((k2), 1LL, _tr_str_lenv((k2)))));
#line 588 "src/racecheck.tr"
                            if (((j2 >= 0LL) && (j2 < pargs->len))) {
#line 588 "src/racecheck.tr"
                                TrStr _strtmp_t6289 = ({ TrStr _at_t6288 = (List_TrStr_get(pargs, j2)); __auto_type _wr = (RcCk_key_in(self, f2, _at_t6288)); _tr_str_release(_at_t6288); _wr; });
                                _tr_str_release(mk2);
                                mk2 = _strtmp_t6289;
                            }
                        }
#line 589 "src/racecheck.tr"
                        ({ TrStr _at_t6290 = (List_TrStr_get(f2->pend_held, pi)); RcCk_add_pair(self, _at_t6290, mk2); _tr_str_release(_at_t6290); });
#line 590 "src/racecheck.tr"
                        ak2 = (ak2 + 1LL);
                        _tr_str_release(k2);
                        _tr_str_release(mk2);
                    }
                    List_TrStr_free(pargs);
                }
#line 591 "src/racecheck.tr"
                pi = (pi + 1LL);
            }
#line 592 "src/racecheck.tr"
            RcFn* _cltmp_t6291 = _tr_obj_retain(saved);
            _tr_obj_release(self->cur, _trdrop_RcFn);
            self->cur = _cltmp_t6291;
            _tr_obj_release(saved, _trdrop_RcFn);
        }
#line 593 "src/racecheck.tr"
        fi2 = (fi2 + 1LL);
    }
}

__attribute__((hot)) void RcCk_lock_scan(RcCk* self, Block* b) {
#line 596 "src/racecheck.tr"
    List_TrStr* names = (void*)List_TrStr_new();
#line 597 "src/racecheck.tr"
    List_i64* state = (void*)List_i64_new();
#line 598 "src/racecheck.tr"
    List_TrStr* kinds = (void*)List_TrStr_new();
#line 599 "src/racecheck.tr"
    TrStr bkey = _tr_str_wrap(_tr_uint_to_str((unsigned long long)(((unsigned long long)(b)))));
#line 600 "src/racecheck.tr"
    if (_tr_dict_contains(self->held_for, _tr_strz(bkey))) {
#line 601 "src/racecheck.tr"
        List_TrStr* hv = ((List_TrStr*)_tr_coll_retain(((List_TrStr*)(uintptr_t)_tr_dict_get(self->held_for, _tr_strz(bkey)))));
#line 602 "src/racecheck.tr"
        long long hk = 0LL;
#line 603 "src/racecheck.tr"
        while ((hk < hv->len)) {
#line 604 "src/racecheck.tr"
            ({ TrStr _at_t6292 = (List_TrStr_get(hv, hk)); List_TrStr_append(names, _at_t6292); _tr_str_release(_at_t6292); });
#line 605 "src/racecheck.tr"
            List_i64_append(state, 1LL);
#line 606 "src/racecheck.tr"
            List_TrStr_append(kinds, _tr_str_lit_len("Mutex", 5LL));
#line 607 "src/racecheck.tr"
            hk = (hk + 1LL);
        }
        List_TrStr_free(hv);
    }
#line 608 "src/racecheck.tr"
    List_TrStr* guards = (void*)List_TrStr_new();
#line 609 "src/racecheck.tr"
    List_TrStr* gmx = (void*)List_TrStr_new();
#line 610 "src/racecheck.tr"
    List_bool* grel = (void*)List_bool_new();
#line 611 "src/racecheck.tr"
    List_TrStr* aw_warned = (void*)List_TrStr_new();
#line 612 "src/racecheck.tr"
    long long line = self->cur->line;
#line 613 "src/racecheck.tr"
    long long i = 0LL;
#line 614 "src/racecheck.tr"
    while ((i < b->stmts->len)) {
#line 615 "src/racecheck.tr"
        Stmt* sp = ((Stmt*)List_ptr_get(b->stmts, i));
#line 616 "src/racecheck.tr"
        i = (i + 1LL);
#line 617 "src/racecheck.tr"
        Expr* call = (Expr*)(0LL);
#line 618 "src/racecheck.tr"
        bool simple = true;
#line 619 "src/racecheck.tr"
        bool is_line = false;
#line 620 "src/racecheck.tr"
        TrStr letname = _tr_str_lit_len("", 0LL);
#line 621 "src/racecheck.tr"
        __auto_type _t6293 = _TR_PTR_DEREF(sp);
        if (_t6293.tag == Stmt_SLine) {
            __auto_type n = _t6293.data.SLine.n;
#line 623 "src/racecheck.tr"
            line = n;
#line 624 "src/racecheck.tr"
            is_line = true;
        } else if (_t6293.tag == Stmt_SExpr) {
            __auto_type e = _t6293.data.SExpr.expr;
            call = e;
        } else if (_t6293.tag == Stmt_SLet) {
            __auto_type lnm = _t6293.data.SLet.name;
__auto_type v = _t6293.data.SLet.val;
#line 627 "src/racecheck.tr"
            call = v;
#line 628 "src/racecheck.tr"
            TrStr _strtmp_t6294 = _tr_str_retain(lnm);
            _tr_str_release(letname);
            letname = _strtmp_t6294;
        } else if (_t6293.tag == Stmt_SAssign) {
            __auto_type tg2 = _t6293.data.SAssign.target;
__auto_type v2 = _t6293.data.SAssign.val;
#line 630 "src/racecheck.tr"
            call = v2;
#line 632 "src/racecheck.tr"
            if ((!_rc_nul(tg2))) {
#line 633 "src/racecheck.tr"
                __auto_type _t6295 = _TR_PTR_DEREF(tg2);
                if (_t6295.tag == Expr_EIdent) {
                    __auto_type tgn = _t6295.data.EIdent.name;
#line 635 "src/racecheck.tr"
                    if ((!_rc_has(self->cur->params, tgn))) {
#line 635 "src/racecheck.tr"
                        TrStr _strtmp_t6296 = _tr_str_retain(tgn);
                        _tr_str_release(letname);
                        letname = _strtmp_t6296;
                    }
                } else if (1) {
                    __auto_type _ = _t6295;
                    /* pass */
                }
            }
        } else if (1) {
            __auto_type _ = _t6293;
            simple = false;
        }
#line 638 "src/racecheck.tr"
        if (is_line) {
#line 638 "src/racecheck.tr"
            _tr_str_release(letname);
            continue;
        }
#line 641 "src/racecheck.tr"
        long long aw_k = 0LL;
#line 642 "src/racecheck.tr"
        bool aw_any = false;
#line 643 "src/racecheck.tr"
        while ((aw_k < names->len)) {
#line 644 "src/racecheck.tr"
            if ((({ TrStr _cmpa_t6297 = (List_TrStr_get(kinds, aw_k)); TrStr _cmpb_t6298 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t6299 = _tr_str_eqv(_cmpa_t6297, _cmpb_t6298); _tr_str_release(_cmpa_t6297); _cmpr_t6299; }) && (List_i64_get(state, aw_k) == 1LL))) {
#line 644 "src/racecheck.tr"
                aw_any = true;
            }
#line 645 "src/racecheck.tr"
            aw_k = (aw_k + 1LL);
        }
#line 646 "src/racecheck.tr"
        if ((aw_any && RcCk_stmt_awaits(self, sp))) {
#line 647 "src/racecheck.tr"
            aw_k = 0LL;
#line 648 "src/racecheck.tr"
            while ((aw_k < names->len)) {
#line 649 "src/racecheck.tr"
                if (((({ TrStr _cmpa_t6300 = (List_TrStr_get(kinds, aw_k)); TrStr _cmpb_t6301 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t6302 = _tr_str_eqv(_cmpa_t6300, _cmpb_t6301); _tr_str_release(_cmpa_t6300); _cmpr_t6302; }) && (List_i64_get(state, aw_k) == 1LL)) && ({ TrStr _at_t6303 = (List_TrStr_get(names, aw_k)); __auto_type _wr = ((!_rc_has(aw_warned, _at_t6303))); _tr_str_release(_at_t6303); _wr; }))) {
#line 650 "src/racecheck.tr"
                    ({ TrStr _at_t6304 = (List_TrStr_get(names, aw_k)); List_TrStr_append(aw_warned, _at_t6304); _tr_str_release(_at_t6304); });
#line 651 "src/racecheck.tr"
                    TrStr aw_pre = _tr_str_lit_len("W|", 2LL);
#line 652 "src/racecheck.tr"
                    if (self->strict) {
#line 652 "src/racecheck.tr"
                        TrStr _strtmp_t6305 = _tr_str_lit_len("", 0LL);
                        _tr_str_release(aw_pre);
                        aw_pre = _strtmp_t6305;
                    }
#line 653 "src/racecheck.tr"
                    ({ __auto_type _ord_t6306 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv((aw_pre), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6307 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6306); TrStr _tr_cr = (List_TrStr_get(names, aw_k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is still locked (by `", 23LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6308 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6307); TrStr _tr_cr = (List_TrStr_get(names, aw_k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".get()`) across this `await`: the coroutine suspends holding the lock, so any other task that locks '", 101LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6309 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6308); TrStr _tr_cr = (List_TrStr_get(names, aw_k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' meanwhile blocks the whole thread (a deadlock on a single-threaded scheduler).\n      FIX: release it with `", 109LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6310 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6309); TrStr _tr_cr = (List_TrStr_get(names, aw_k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".set(..)` / `", 13LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t6311 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6310); TrStr _tr_cr = (List_TrStr_get(names, aw_k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".unlock()` before the `await`, or copy the data out and lock again afterwards.", 78LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t6311); _tr_str_release(_ord_t6311); });
                    _tr_str_release(aw_pre);
                }
#line 654 "src/racecheck.tr"
                aw_k = (aw_k + 1LL);
            }
        }
#line 655 "src/racecheck.tr"
        long long gk = 0LL;
#line 656 "src/racecheck.tr"
        while ((gk < guards->len)) {
#line 657 "src/racecheck.tr"
            if (((List_bool_get(grel, gk) && ({ TrStr _cmpa_t6312 = (List_TrStr_get(guards, gk)); TrStr _cmpb_t6313 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t6314 = !_tr_str_eqv(_cmpa_t6312, _cmpb_t6313); _tr_str_release(_cmpa_t6312); _cmpr_t6314; })) && ({ TrStr _at_t6315 = (List_TrStr_get(guards, gk)); __auto_type _wr = (RcCk_mentions(self, sp, _at_t6315)); _tr_str_release(_at_t6315); _wr; }))) {
#line 658 "src/racecheck.tr"
                ({ __auto_type _ord_t6316 = (({ TrStr _tr_cl = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6317 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6316); TrStr _tr_cr = (List_TrStr_get(guards, gk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' was obtained from `", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6318 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6317); TrStr _tr_cr = (List_TrStr_get(gmx, gk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".get()` and is used after the lock was released: the guarded object is then reachable by other threads while this one still reads/writes it (a data race).\n      FIX: keep every use of '", 185LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6319 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6318); TrStr _tr_cr = (List_TrStr_get(guards, gk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' before `", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6320 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6319); TrStr _tr_cr = (List_TrStr_get(gmx, gk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".unlock()` / `", 14LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t6321 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6320); TrStr _tr_cr = (List_TrStr_get(gmx, gk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".set(..)`, or copy the data out while the lock is held.", 55LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t6321); _tr_str_release(_ord_t6321); });
#line 659 "src/racecheck.tr"
                List_TrStr_set(guards, gk, _tr_str_lit_len("", 0LL));
            }
#line 660 "src/racecheck.tr"
            gk = (gk + 1LL);
        }
#line 661 "src/racecheck.tr"
        if ((!simple)) {
#line 664 "src/racecheck.tr"
            __auto_type _t6322 = _TR_PTR_DEREF(sp);
            if (_t6322.tag == Stmt_SWith) {
                __auto_type wl_items = _t6322.data.SWith.items;
__auto_type wl_body = _t6322.data.SWith.body;
#line 666 "src/racecheck.tr"
                if (((wl_items->len == 1LL) && (!_rc_nul(((Expr*)List_ptr_get(wl_items, 0LL)))))) {
#line 667 "src/racecheck.tr"
                    __auto_type _t6323 = _TR_PTR_DEREF(((Expr*)List_ptr_get(wl_items, 0LL)));
                    if (_t6323.tag == Expr_EMethodCall) {
                        __auto_type wl_o = _t6323.data.EMethodCall.obj;
__auto_type wl_m = _t6323.data.EMethodCall.method;
#line 669 "src/racecheck.tr"
                        TrStr wl_r = _rc_root(wl_o);
#line 670 "src/racecheck.tr"
                        if ((!_rc_nul(wl_o))) {
#line 671 "src/racecheck.tr"
                            __auto_type _t6324 = _TR_PTR_DEREF(wl_o);
                            if (_t6324.tag == Expr_EIdent) {
                                __auto_type _ = _t6324.data.EIdent.name;
                                /* pass */
                            } else if (1) {
                                __auto_type _ = _t6324;
#line 674 "src/racecheck.tr"
                                TrStr wl_fr = RcCk_lock_ref(self, wl_o);
#line 675 "src/racecheck.tr"
                                if ((!_tr_str_eqv((wl_fr), (_tr_str_lit_len("", 0LL))))) {
#line 675 "src/racecheck.tr"
                                    TrStr _strtmp_t6325 = _tr_str_retain(wl_fr);
                                    _tr_str_release(wl_r);
                                    wl_r = _strtmp_t6325;
                                }
                                _tr_str_release(wl_fr);
                            }
                        }
#line 676 "src/racecheck.tr"
                        if ((_tr_str_eqv((wl_m), (_tr_str_lit_len("lock", 4LL))) && (!_tr_str_eqv((wl_r), (_tr_str_lit_len("", 0LL)))))) {
#line 677 "src/racecheck.tr"
                            if (RcCk_stmt_awaits(self, sp)) {
#line 678 "src/racecheck.tr"
                                TrStr wl_pre = _tr_str_lit_len("W|", 2LL);
#line 679 "src/racecheck.tr"
                                if (self->strict) {
#line 679 "src/racecheck.tr"
                                    TrStr _strtmp_t6326 = _tr_str_lit_len("", 0LL);
                                    _tr_str_release(wl_pre);
                                    wl_pre = _strtmp_t6326;
                                }
#line 680 "src/racecheck.tr"
                                ({ TrStr _ord_t6327 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv((wl_pre), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wl_r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is locked by `with ", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wl_r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".lock()` across an `await` in the block: the coroutine suspends holding the lock, so any other task that locks '", 112LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wl_r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' meanwhile blocks the whole thread (a deadlock on a single-threaded scheduler).\n      FIX: move the `await` out of the `with` block (copy what you need out of the guard first).", 177LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t6327); _tr_str_release(_ord_t6327); });
                                _tr_str_release(wl_pre);
                            }
#line 681 "src/racecheck.tr"
                            List_TrStr* wl_held = (void*)List_TrStr_new();
#line 682 "src/racecheck.tr"
                            long long wl_j = 0LL;
#line 683 "src/racecheck.tr"
                            while ((wl_j < names->len)) {
#line 684 "src/racecheck.tr"
                                if ((({ TrStr _cmpa_t6328 = (List_TrStr_get(kinds, wl_j)); TrStr _cmpb_t6329 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t6330 = _tr_str_eqv(_cmpa_t6328, _cmpb_t6329); _tr_str_release(_cmpa_t6328); _cmpr_t6330; }) && (List_i64_get(state, wl_j) == 1LL))) {
#line 685 "src/racecheck.tr"
                                    ({ TrStr _at_t6331 = (List_TrStr_get(names, wl_j)); List_TrStr_append(wl_held, _at_t6331); _tr_str_release(_at_t6331); });
#line 686 "src/racecheck.tr"
                                    if (({ TrStr _cmpa_t6332 = (List_TrStr_get(names, wl_j)); TrStr _cmpb_t6333 = (wl_r); _Bool _cmpr_t6334 = !_tr_str_eqv(_cmpa_t6332, _cmpb_t6333); _tr_str_release(_cmpa_t6332); _cmpr_t6334; })) {
#line 686 "src/racecheck.tr"
                                        ({ TrStr _at_t6335 = (List_TrStr_get(names, wl_j)); TrStr _ord_t6336 = (RcCk_lock_key(self, _at_t6335)); TrStr _ord_t6337 = (RcCk_lock_key(self, wl_r)); RcCk_add_pair(self, _ord_t6336, _ord_t6337); _tr_str_release(_at_t6335); _tr_str_release(_ord_t6336); _tr_str_release(_ord_t6337); });
                                    }
                                }
#line 687 "src/racecheck.tr"
                                wl_j = (wl_j + 1LL);
                            }
#line 688 "src/racecheck.tr"
                            ({ TrStr _at_t6338 = (RcCk_lock_key(self, wl_r)); RcCk_add_acq(self, _at_t6338); _tr_str_release(_at_t6338); });
#line 689 "src/racecheck.tr"
                            List_TrStr_append(wl_held, wl_r);
#line 690 "src/racecheck.tr"
                            RcCk_rescan_held(self, wl_body, wl_held);
                        }
                        _tr_str_release(wl_r);
                    } else if (1) {
                        __auto_type _ = _t6323;
                        /* pass */
                    }
                }
            } else if (1) {
                __auto_type _ = _t6322;
                /* pass */
            }
#line 695 "src/racecheck.tr"
            List_TrStr* heldv = (void*)List_TrStr_new();
#line 696 "src/racecheck.tr"
            long long hj = 0LL;
#line 697 "src/racecheck.tr"
            while ((hj < names->len)) {
#line 698 "src/racecheck.tr"
                if ((({ TrStr _cmpa_t6339 = (List_TrStr_get(kinds, hj)); TrStr _cmpb_t6340 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t6341 = _tr_str_eqv(_cmpa_t6339, _cmpb_t6340); _tr_str_release(_cmpa_t6339); _cmpr_t6341; }) && (List_i64_get(state, hj) == 1LL))) {
#line 698 "src/racecheck.tr"
                    ({ TrStr _at_t6342 = (List_TrStr_get(names, hj)); List_TrStr_append(heldv, _at_t6342); _tr_str_release(_at_t6342); });
                }
#line 699 "src/racecheck.tr"
                hj = (hj + 1LL);
            }
#line 700 "src/racecheck.tr"
            if ((heldv->len > 0LL)) {
#line 700 "src/racecheck.tr"
                RcCk_inherit_held(self, sp, heldv);
            }
#line 701 "src/racecheck.tr"
            names = (void*)List_TrStr_new();
#line 702 "src/racecheck.tr"
            state = (void*)List_i64_new();
#line 703 "src/racecheck.tr"
            kinds = (void*)List_TrStr_new();
#line 704 "src/racecheck.tr"
            _tr_str_release(letname);
            continue;
        }
#line 705 "src/racecheck.tr"
        if (_rc_nul(call)) {
#line 705 "src/racecheck.tr"
            _tr_str_release(letname);
            continue;
        }
#line 708 "src/racecheck.tr"
        if ((!_tr_str_eqv((letname), (_tr_str_lit_len("", 0LL))))) {
#line 709 "src/racecheck.tr"
            __auto_type _t6343 = _TR_PTR_DEREF(call);
            if (_t6343.tag == Expr_EIdent) {
                __auto_type gsrc = _t6343.data.EIdent.name;
#line 711 "src/racecheck.tr"
                long long ga = 0LL;
#line 712 "src/racecheck.tr"
                long long gn0 = guards->len;
#line 713 "src/racecheck.tr"
                while ((ga < gn0)) {
#line 714 "src/racecheck.tr"
                    if (((({ TrStr _cmpa_t6344 = (List_TrStr_get(guards, ga)); TrStr _cmpb_t6345 = (gsrc); _Bool _cmpr_t6346 = _tr_str_eqv(_cmpa_t6344, _cmpb_t6345); _tr_str_release(_cmpa_t6344); _cmpr_t6346; }) && (!List_bool_get(grel, ga))) && (!_tr_str_eqv((gsrc), (letname))))) {
#line 715 "src/racecheck.tr"
                        List_TrStr_append(guards, letname);
#line 716 "src/racecheck.tr"
                        ({ TrStr _at_t6347 = (List_TrStr_get(gmx, ga)); List_TrStr_append(gmx, _at_t6347); _tr_str_release(_at_t6347); });
#line 717 "src/racecheck.tr"
                        List_bool_append(grel, false);
#line 718 "src/racecheck.tr"
                        break;
                    }
#line 719 "src/racecheck.tr"
                    ga = (ga + 1LL);
                }
            } else if (1) {
                __auto_type _ = _t6343;
                /* pass */
            }
        }
#line 721 "src/racecheck.tr"
        __auto_type _t6348 = _TR_PTR_DEREF(call);
        if (_t6348.tag == Expr_ECall) {
            __auto_type pc = _t6348.data.ECall.callee;
__auto_type pargs = _t6348.data.ECall.args;
#line 724 "src/racecheck.tr"
            TrStr pcn = _tr_str_lit_len("", 0LL);
#line 725 "src/racecheck.tr"
            if ((!_rc_nul(pc))) {
#line 726 "src/racecheck.tr"
                __auto_type _t6349 = _TR_PTR_DEREF(pc);
                if (_t6349.tag == Expr_EIdent) {
                    __auto_type pcn0 = _t6349.data.EIdent.name;
                    TrStr _strtmp_t6350 = _tr_str_retain(pcn0);
                    _tr_str_release(pcn);
                    pcn = _strtmp_t6350;
                } else if (1) {
                    __auto_type _ = _t6349;
                    /* pass */
                }
            }
#line 729 "src/racecheck.tr"
            if ((!_tr_str_eqv((pcn), (_tr_str_lit_len("", 0LL))))) {
#line 730 "src/racecheck.tr"
                TrStr pa_s = _tr_str_lit_len("", 0LL);
#line 731 "src/racecheck.tr"
                long long pai = 0LL;
#line 732 "src/racecheck.tr"
                while ((pai < pargs->len)) {
#line 733 "src/racecheck.tr"
                    if ((pai > 0LL)) {
#line 733 "src/racecheck.tr"
                        ({ TrStr _ap_t6351 = (_tr_str_lit_len(",", 1LL)); _tr_str_append(&pa_s, _ap_t6351); });
                    }
#line 734 "src/racecheck.tr"
                    ({ TrStr _ap_t6352 = (_rc_ident_of(((Expr*)List_ptr_get(pargs, pai)))); _tr_str_append(&pa_s, _ap_t6352); _tr_str_release(_ap_t6352); });
#line 735 "src/racecheck.tr"
                    pai = (pai + 1LL);
                }
#line 736 "src/racecheck.tr"
                long long phj = 0LL;
#line 737 "src/racecheck.tr"
                while ((phj < names->len)) {
#line 738 "src/racecheck.tr"
                    if ((({ TrStr _cmpa_t6353 = (List_TrStr_get(kinds, phj)); TrStr _cmpb_t6354 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t6355 = _tr_str_eqv(_cmpa_t6353, _cmpb_t6354); _tr_str_release(_cmpa_t6353); _cmpr_t6355; }) && (List_i64_get(state, phj) == 1LL))) {
#line 739 "src/racecheck.tr"
                        TrStr phk = ({ TrStr _at_t6356 = (List_TrStr_get(names, phj)); __auto_type _wr = (RcCk_lock_key(self, _at_t6356)); _tr_str_release(_at_t6356); _wr; });
#line 740 "src/racecheck.tr"
                        if ((!_tr_str_eqv((phk), (_tr_str_lit_len("", 0LL))))) {
#line 741 "src/racecheck.tr"
                            List_TrStr_append(self->cur->pend_held, phk);
#line 742 "src/racecheck.tr"
                            List_TrStr_append(self->cur->pend_fn, pcn);
#line 743 "src/racecheck.tr"
                            List_TrStr_append(self->cur->pend_args, pa_s);
                        }
                        _tr_str_release(phk);
                    }
#line 744 "src/racecheck.tr"
                    phj = (phj + 1LL);
                }
                _tr_str_release(pa_s);
            }
#line 745 "src/racecheck.tr"
            _tr_str_release(pcn);
            _tr_str_release(letname);
            continue;
        } else if (_t6348.tag == Expr_EMethodCall) {
            __auto_type o = _t6348.data.EMethodCall.obj;
__auto_type m = _t6348.data.EMethodCall.method;
__auto_type margs = _t6348.data.EMethodCall.args;
#line 747 "src/racecheck.tr"
            TrStr r = _tr_str_lit_len("", 0LL);
#line 748 "src/racecheck.tr"
            TrStr fk = _tr_str_lit_len("", 0LL);
#line 749 "src/racecheck.tr"
            if ((!_rc_nul(o))) {
#line 750 "src/racecheck.tr"
                __auto_type _t6357 = _TR_PTR_DEREF(o);
                if (_t6357.tag == Expr_EIdent) {
                    __auto_type rn = _t6357.data.EIdent.name;
                    TrStr _strtmp_t6358 = _tr_str_retain(rn);
                    _tr_str_release(r);
                    r = _strtmp_t6358;
                } else if (1) {
                    __auto_type _ = _t6357;
#line 754 "src/racecheck.tr"
                    TrStr _strtmp_t6359 = RcCk_lock_ref(self, o);
                    _tr_str_release(r);
                    r = _strtmp_t6359;
#line 755 "src/racecheck.tr"
                    TrStr _strtmp_t6360 = _tr_str_retain(self->lk_kind);
                    _tr_str_release(fk);
                    fk = _strtmp_t6360;
                }
            }
#line 756 "src/racecheck.tr"
            if (_tr_str_eqv((r), (_tr_str_lit_len("", 0LL)))) {
#line 756 "src/racecheck.tr"
                _tr_str_release(r);
                _tr_str_release(fk);
                _tr_str_release(letname);
                continue;
            }
#line 757 "src/racecheck.tr"
            TrStr k = RcCk_ltype(self, self->cur, r);
#line 758 "src/racecheck.tr"
            if ((!_tr_str_eqv((fk), (_tr_str_lit_len("", 0LL))))) {
#line 758 "src/racecheck.tr"
                TrStr _strtmp_t6361 = _tr_str_retain(fk);
                _tr_str_release(k);
                k = _strtmp_t6361;
            }
#line 760 "src/racecheck.tr"
            if (((_tr_str_eqv((k), (_tr_str_lit_len("Shared", 6LL))) || _tr_str_eqv((k), (_tr_str_lit_len("Weak", 4LL)))) && (({ TrStr _cmpa_t6362 = (RcCk_ltarg_of(self, self->cur, r)); TrStr _cmpb_t6363 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t6364 = _tr_str_eqv(_cmpa_t6362, _cmpb_t6363); _tr_str_release(_cmpa_t6362); _cmpr_t6364; }) || ({ TrStr _cmpa_t6365 = (RcCk_ltarg_of(self, self->cur, r)); TrStr _cmpb_t6366 = (_tr_str_lit_len("RwLock", 6LL)); _Bool _cmpr_t6367 = _tr_str_eqv(_cmpa_t6365, _cmpb_t6366); _tr_str_release(_cmpa_t6365); _cmpr_t6367; })))) {
#line 760 "src/racecheck.tr"
                TrStr _strtmp_t6368 = RcCk_ltarg_of(self, self->cur, r);
                _tr_str_release(k);
                k = _strtmp_t6368;
            }
#line 761 "src/racecheck.tr"
            if (((_tr_str_eqv((k), (_tr_str_lit_len("", 0LL))) && (!_rc_has(self->cur->locals, r))) && (!_rc_has(self->cur->params, r)))) {
#line 762 "src/racecheck.tr"
                long long gq = 0LL;
#line 763 "src/racecheck.tr"
                while ((gq < self->gnames->len)) {
#line 764 "src/racecheck.tr"
                    if (({ TrStr _cmpa_t6369 = (List_TrStr_get(self->gnames, gq)); TrStr _cmpb_t6370 = (r); _Bool _cmpr_t6371 = _tr_str_eqv(_cmpa_t6369, _cmpb_t6370); _tr_str_release(_cmpa_t6369); _cmpr_t6371; })) {
#line 764 "src/racecheck.tr"
                        TrStr _strtmp_t6372 = List_TrStr_get(self->gtn, gq);
                        _tr_str_release(k);
                        k = _strtmp_t6372;
                    }
#line 765 "src/racecheck.tr"
                    gq = (gq + 1LL);
                }
            }
#line 766 "src/racecheck.tr"
            if ((!((_tr_str_eqv((k), (_tr_str_lit_len("Mutex", 5LL))) || _tr_str_eqv((k), (_tr_str_lit_len("RwLock", 6LL)))) || _tr_str_eqv((k), (_tr_str_lit_len("Thread", 6LL)))))) {
#line 766 "src/racecheck.tr"
                _tr_str_release(r);
                _tr_str_release(fk);
                _tr_str_release(k);
                _tr_str_release(letname);
                continue;
            }
#line 767 "src/racecheck.tr"
            if ((((margs->len != 0LL) && (!_tr_str_eqv((m), (_tr_str_lit_len("set", 3LL))))) && (!_tr_str_eqv((m), (_tr_str_lit_len("write_set", 9LL)))))) {
#line 767 "src/racecheck.tr"
                _tr_str_release(r);
                _tr_str_release(fk);
                _tr_str_release(k);
                _tr_str_release(letname);
                continue;
            }
#line 768 "src/racecheck.tr"
            long long idx = (0LL - 1LL);
#line 769 "src/racecheck.tr"
            long long j = 0LL;
#line 770 "src/racecheck.tr"
            while ((j < names->len)) {
#line 771 "src/racecheck.tr"
                if (({ TrStr _cmpa_t6373 = (List_TrStr_get(names, j)); TrStr _cmpb_t6374 = (r); _Bool _cmpr_t6375 = _tr_str_eqv(_cmpa_t6373, _cmpb_t6374); _tr_str_release(_cmpa_t6373); _cmpr_t6375; })) {
#line 771 "src/racecheck.tr"
                    idx = j;
                }
#line 772 "src/racecheck.tr"
                j = (j + 1LL);
            }
#line 773 "src/racecheck.tr"
            if ((idx < 0LL)) {
#line 774 "src/racecheck.tr"
                List_TrStr_append(names, r);
#line 775 "src/racecheck.tr"
                List_i64_append(state, 0LL);
#line 776 "src/racecheck.tr"
                List_TrStr_append(kinds, k);
#line 777 "src/racecheck.tr"
                idx = (names->len - 1LL);
            }
#line 778 "src/racecheck.tr"
            long long st = List_i64_get(state, idx);
#line 779 "src/racecheck.tr"
            if ((_tr_str_eqv((k), (_tr_str_lit_len("Mutex", 5LL))) && _tr_str_eqv((m), (_tr_str_lit_len("get", 3LL))))) {
#line 779 "src/racecheck.tr"
                ({ TrStr _at_t6376 = (RcCk_lock_key(self, r)); RcCk_add_acq(self, _at_t6376); _tr_str_release(_at_t6376); });
            }
#line 780 "src/racecheck.tr"
            if (_tr_str_eqv((k), (_tr_str_lit_len("Mutex", 5LL)))) {
#line 781 "src/racecheck.tr"
                if (_tr_str_eqv((m), (_tr_str_lit_len("get", 3LL)))) {
#line 782 "src/racecheck.tr"
                    long long gj2 = 0LL;
#line 783 "src/racecheck.tr"
                    while ((gj2 < names->len)) {
#line 784 "src/racecheck.tr"
                        if (((({ TrStr _cmpa_t6377 = (List_TrStr_get(kinds, gj2)); TrStr _cmpb_t6378 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t6379 = _tr_str_eqv(_cmpa_t6377, _cmpb_t6378); _tr_str_release(_cmpa_t6377); _cmpr_t6379; }) && (List_i64_get(state, gj2) == 1LL)) && ({ TrStr _cmpa_t6380 = (List_TrStr_get(names, gj2)); TrStr _cmpb_t6381 = (r); _Bool _cmpr_t6382 = !_tr_str_eqv(_cmpa_t6380, _cmpb_t6381); _tr_str_release(_cmpa_t6380); _cmpr_t6382; }))) {
#line 787 "src/racecheck.tr"
                            ({ TrStr _at_t6383 = (List_TrStr_get(names, gj2)); TrStr _ord_t6384 = (RcCk_lock_key(self, _at_t6383)); TrStr _ord_t6385 = (RcCk_lock_key(self, r)); RcCk_add_pair(self, _ord_t6384, _ord_t6385); _tr_str_release(_at_t6383); _tr_str_release(_ord_t6384); _tr_str_release(_ord_t6385); });
                        }
#line 788 "src/racecheck.tr"
                        gj2 = (gj2 + 1LL);
                    }
#line 789 "src/racecheck.tr"
                    TrStr pa = RcCk_ltarg_of(self, self->cur, r);
#line 790 "src/racecheck.tr"
                    long long ci0 = RcCk_find_class(self, pa);
#line 791 "src/racecheck.tr"
                    if (((!_tr_str_eqv((letname), (_tr_str_lit_len("", 0LL)))) && (((((_tr_str_eqv((pa), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((pa), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((pa), (_tr_str_lit_len("Set", 3LL)))) || _tr_str_eqv((pa), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((pa), (_tr_str_lit_len("Map", 3LL)))) || ((ci0 >= 0LL) && (!List_bool_get(self->class_lib, ci0)))))) {
#line 792 "src/racecheck.tr"
                        List_TrStr_append(guards, letname);
#line 793 "src/racecheck.tr"
                        List_TrStr_append(gmx, r);
#line 794 "src/racecheck.tr"
                        List_bool_append(grel, false);
                    }
#line 795 "src/racecheck.tr"
                    if ((st == 1LL)) {
#line 795 "src/racecheck.tr"
                        ({ TrStr _ord_t6386 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".get()' acquires the lock again while this thread already holds it (no `set()`/`unlock()` since the previous `get()`): the second call blocks forever.\n      FIX: finish with `", 175LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".set(v)` or `", 13LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".unlock()` before locking again, or reuse the first value.", 58LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t6386); _tr_str_release(_ord_t6386); });
                    }
#line 796 "src/racecheck.tr"
                    List_i64_set(state, idx, 1LL);
                    _tr_str_release(pa);
                } else if ((_tr_str_eqv((m), (_tr_str_lit_len("unlock", 6LL))) || _tr_str_eqv((m), (_tr_str_lit_len("set", 3LL))))) {
#line 798 "src/racecheck.tr"
                    List_i64_set(state, idx, 0LL);
#line 799 "src/racecheck.tr"
                    long long gr = 0LL;
#line 800 "src/racecheck.tr"
                    while ((gr < guards->len)) {
#line 801 "src/racecheck.tr"
                        if (({ TrStr _cmpa_t6387 = (List_TrStr_get(gmx, gr)); TrStr _cmpb_t6388 = (r); _Bool _cmpr_t6389 = _tr_str_eqv(_cmpa_t6387, _cmpb_t6388); _tr_str_release(_cmpa_t6387); _cmpr_t6389; })) {
#line 801 "src/racecheck.tr"
                            List_bool_set(grel, gr, true);
                        }
#line 802 "src/racecheck.tr"
                        gr = (gr + 1LL);
                    }
                }
            } else if (_tr_str_eqv((k), (_tr_str_lit_len("RwLock", 6LL)))) {
#line 804 "src/racecheck.tr"
                if (_tr_str_eqv((m), (_tr_str_lit_len("read", 4LL)))) {
#line 804 "src/racecheck.tr"
                    List_i64_set(state, idx, 1LL);
                } else if ((_tr_str_eqv((m), (_tr_str_lit_len("read_unlock", 11LL))) || _tr_str_eqv((m), (_tr_str_lit_len("write_set", 9LL))))) {
#line 805 "src/racecheck.tr"
                    List_i64_set(state, idx, 0LL);
                } else if (_tr_str_eqv((m), (_tr_str_lit_len("write", 5LL)))) {
#line 807 "src/racecheck.tr"
                    if ((st == 1LL)) {
#line 807 "src/racecheck.tr"
                        ({ TrStr _ord_t6390 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".write()' takes the write lock while this thread still holds the read lock from `", 81LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".read()`: the write waits for readers (itself included) to leave, which never happens (deadlock).\n      FIX: call `", 115LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".read_unlock()` before `", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".write()`.", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t6390); _tr_str_release(_ord_t6390); });
                    }
#line 808 "src/racecheck.tr"
                    List_i64_set(state, idx, 2LL);
                }
            } else if (_tr_str_eqv((k), (_tr_str_lit_len("Thread", 6LL)))) {
#line 810 "src/racecheck.tr"
                if (_tr_str_eqv((m), (_tr_str_lit_len("join", 4LL)))) {
#line 811 "src/racecheck.tr"
                    if ((st == 1LL)) {
#line 811 "src/racecheck.tr"
                        ({ TrStr _ord_t6391 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] thread '", 14LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is joined twice: joining an already-joined thread handle is undefined behaviour.\n      FIX: join each thread exactly once.", 124LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t6391); _tr_str_release(_ord_t6391); });
                    }
#line 812 "src/racecheck.tr"
                    List_i64_set(state, idx, 1LL);
                }
            }
            _tr_str_release(r);
            _tr_str_release(fk);
            _tr_str_release(k);
        } else if (1) {
            __auto_type _ = _t6348;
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
#line 816 "src/racecheck.tr"
    if ((((unsigned long long)(sp)) == ((unsigned long long)(0LL)))) {
#line 816 "src/racecheck.tr"
        return;
    }
#line 817 "src/racecheck.tr"
    __auto_type _t6392 = _TR_PTR_DEREF(sp);
    if (_t6392.tag == Stmt_SLine) {
        __auto_type n = _t6392.data.SLine.n;
        self->cur_line = n;
    } else if (_t6392.tag == Stmt_SExpr) {
        __auto_type e = _t6392.data.SExpr.expr;
        RcCk_expr(self, e);
    } else if (_t6392.tag == Stmt_SLet) {
        __auto_type name = _t6392.data.SLet.name;
__auto_type is_sh = _t6392.data.SLet.is_shared;
__auto_type ty = _t6392.data.SLet.ty;
__auto_type v = _t6392.data.SLet.val;
#line 821 "src/racecheck.tr"
        ({ TrStr _apt_t6393 = _tr_str_retain(self->cur->file); RcCk_ty_check(self, ty, _apt_t6393, self->cur_line); _tr_str_release(_apt_t6393); });
#line 822 "src/racecheck.tr"
        RcCk_expr(self, v);
#line 823 "src/racecheck.tr"
        RcCk_declare(self, name);
#line 824 "src/racecheck.tr"
        List_TrStr_append(self->cur->fvb_name, name);
#line 825 "src/racecheck.tr"
        ({ TrStr _ord_t6394 = (_rc_ident_of(v)); List_TrStr_append(self->cur->fvb_val, _ord_t6394); _tr_str_release(_ord_t6394); });
#line 826 "src/racecheck.tr"
        TrStr tn = _tr_str_lit_len("", 0LL);
#line 827 "src/racecheck.tr"
        if ((((unsigned long long)(ty)) != ((unsigned long long)(0LL)))) {
#line 827 "src/racecheck.tr"
            TrStr _strtmp_t6395 = _tr_str_retain(_TR_PTR_DEREF(ty)->name);
            _tr_str_release(tn);
            tn = _strtmp_t6395;
        }
#line 828 "src/racecheck.tr"
        if (_tr_str_eqv((tn), (_tr_str_lit_len("", 0LL)))) {
#line 828 "src/racecheck.tr"
            TrStr _strtmp_t6396 = _rc_ctor_name(v);
            _tr_str_release(tn);
            tn = _strtmp_t6396;
        }
#line 829 "src/racecheck.tr"
        TrStr targ = _rc_ctor_arg(v);
#line 830 "src/racecheck.tr"
        if (((((unsigned long long)(ty)) != ((unsigned long long)(0LL))) && (_TR_PTR_DEREF(ty)->args->len > 0LL))) {
#line 830 "src/racecheck.tr"
            TrStr _strtmp_t6397 = _tr_str_retain(_TR_PTR_DEREF(((AstType**)List_ptr_get(_TR_PTR_DEREF(ty)->args, 0LL)))->name);
            _tr_str_release(targ);
            targ = _strtmp_t6397;
        }
#line 831 "src/racecheck.tr"
        if ((is_sh && (!_rc_nul(v)))) {
#line 832 "src/racecheck.tr"
            __auto_type _t6398 = _TR_PTR_DEREF(v);
            if (_t6398.tag == Expr_EIdent) {
                __auto_type src = _t6398.data.EIdent.name;
#line 834 "src/racecheck.tr"
                TrStr _strtmp_t6399 = RcCk_ltype(self, self->cur, src);
                _tr_str_release(tn);
                tn = _strtmp_t6399;
#line 835 "src/racecheck.tr"
                TrStr _strtmp_t6400 = RcCk_ltarg_of(self, self->cur, src);
                _tr_str_release(targ);
                targ = _strtmp_t6400;
            } else if (1) {
                __auto_type _ = _t6398;
                /* pass */
            }
        }
#line 837 "src/racecheck.tr"
        List_TrStr_append(self->cur->ltn, name);
#line 838 "src/racecheck.tr"
        List_TrStr_append(self->cur->ltt, tn);
#line 839 "src/racecheck.tr"
        List_TrStr_append(self->cur->ltarg, targ);
#line 840 "src/racecheck.tr"
        List_i64_append(self->cur->ldepth, self->loop_depth);
#line 841 "src/racecheck.tr"
        if (_rc_is_thread_spawn(v)) {
#line 842 "src/racecheck.tr"
            List_TrStr_append(self->cur->thr_made, name);
#line 843 "src/racecheck.tr"
            List_i64_append(self->cur->thr_line, self->cur_line);
        }
#line 844 "src/racecheck.tr"
        if (is_sh) {
#line 844 "src/racecheck.tr"
            List_TrStr_append(self->cur->shvars, name);
        }
#line 845 "src/racecheck.tr"
        if (_rc_is_lambda(v)) {
#line 845 "src/racecheck.tr"
            List_TrStr_append(self->cur->closures, name);
        }
        _tr_str_release(tn);
        _tr_str_release(targ);
    } else if (_t6392.tag == Stmt_SMultiLet) {
        __auto_type names = _t6392.data.SMultiLet.names;
__auto_type v = _t6392.data.SMultiLet.val;
#line 847 "src/racecheck.tr"
        RcCk_expr(self, v);
#line 848 "src/racecheck.tr"
        long long mi = 0LL;
#line 849 "src/racecheck.tr"
        while ((mi < names->len)) {
#line 850 "src/racecheck.tr"
            ({ TrStr _at_t6401 = (List_TrStr_get(names, mi)); RcCk_declare(self, _at_t6401); _tr_str_release(_at_t6401); });
#line 851 "src/racecheck.tr"
            mi = (mi + 1LL);
        }
    } else if (_t6392.tag == Stmt_SAssign) {
        __auto_type t = _t6392.data.SAssign.target;
__auto_type v = _t6392.data.SAssign.val;
#line 853 "src/racecheck.tr"
        RcCk_expr(self, v);
#line 854 "src/racecheck.tr"
        RcCk_expr(self, t);
#line 855 "src/racecheck.tr"
        RcCk_wpath(self, t);
#line 856 "src/racecheck.tr"
        if ((!_rc_nul(t))) {
#line 857 "src/racecheck.tr"
            __auto_type _t6402 = _TR_PTR_DEREF(t);
            if (_t6402.tag == Expr_EIdent) {
                __auto_type fbn = _t6402.data.EIdent.name;
#line 859 "src/racecheck.tr"
                List_TrStr_append(self->cur->fvb_name, fbn);
#line 860 "src/racecheck.tr"
                ({ TrStr _ord_t6403 = (_rc_ident_of(v)); List_TrStr_append(self->cur->fvb_val, _ord_t6403); _tr_str_release(_ord_t6403); });
#line 861 "src/racecheck.tr"
                if (((_rc_has(self->gnames, fbn) && (!_rc_has(self->cur->locals, fbn))) && (!_rc_has(self->cur->params, fbn)))) {
#line 861 "src/racecheck.tr"
                    ({ TrStr _at_t6404 = (_tr_strx_concatv((_tr_str_lit_len("g:", 2LL)), (fbn))); RcCk_fv_note(self, _at_t6404, v); _tr_str_release(_at_t6404); });
                }
            } else if (_t6402.tag == Expr_EPropAccess) {
                __auto_type fprop = _t6402.data.EPropAccess.prop;
                ({ TrStr _at_t6405 = (_tr_strx_concatv((_tr_str_lit_len("f:", 2LL)), (fprop))); RcCk_fv_note(self, _at_t6405, v); _tr_str_release(_at_t6405); });
            } else if (_t6402.tag == Expr_EIndex) {
                RcCk_fv_note_ident(self, _tr_str_lit_len("c:", 2LL), v);
            } else if (1) {
                __auto_type _ = _t6402;
                /* pass */
            }
        }
#line 866 "src/racecheck.tr"
        if ((!_rc_nul(t))) {
#line 867 "src/racecheck.tr"
            __auto_type _t6406 = _TR_PTR_DEREF(t);
            if (_t6406.tag == Expr_EIdent) {
                __auto_type bn = _t6406.data.EIdent.name;
#line 869 "src/racecheck.tr"
                if ((({ TrStr _cmpa_t6407 = (RcCk_ltype(self, self->cur, bn)); TrStr _cmpb_t6408 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t6409 = _tr_str_eqv(_cmpa_t6407, _cmpb_t6408); _tr_str_release(_cmpa_t6407); _cmpr_t6409; }) && (!_rc_has(self->cur->params, bn)))) {
#line 870 "src/racecheck.tr"
                    List_TrStr_append(self->cur->ltn, bn);
#line 871 "src/racecheck.tr"
                    ({ TrStr _ord_t6410 = (_rc_ctor_name(v)); List_TrStr_append(self->cur->ltt, _ord_t6410); _tr_str_release(_ord_t6410); });
#line 872 "src/racecheck.tr"
                    ({ TrStr _ord_t6411 = (_rc_ctor_arg(v)); List_TrStr_append(self->cur->ltarg, _ord_t6411); _tr_str_release(_ord_t6411); });
#line 873 "src/racecheck.tr"
                    List_i64_append(self->cur->ldepth, self->loop_depth);
                }
            } else if (1) {
                __auto_type _ = _t6406;
                /* pass */
            }
        }
    } else if (_t6392.tag == Stmt_SReturn) {
        __auto_type v = _t6392.data.SReturn.val;
        RcCk_expr(self, v);
    } else if (_t6392.tag == Stmt_SBreak) {
        __auto_type v = _t6392.data.SBreak.val;
        RcCk_expr(self, v);
    } else if (_t6392.tag == Stmt_SRaise) {
        __auto_type v = _t6392.data.SRaise.val;
        RcCk_expr(self, v);
    } else if (_t6392.tag == Stmt_SUnsafe) {
        __auto_type b = _t6392.data.SUnsafe.body;
        RcCk_block(self, b);
    } else if (_t6392.tag == Stmt_SIf) {
        __auto_type c = _t6392.data.SIf.cond;
__auto_type tb = _t6392.data.SIf.then_b;
__auto_type elifs = _t6392.data.SIf.elifs;
__auto_type eb = _t6392.data.SIf.else_b;
#line 880 "src/racecheck.tr"
        RcCk_expr(self, c);
#line 881 "src/racecheck.tr"
        RcCk_block(self, tb);
#line 882 "src/racecheck.tr"
        long long ei = 0LL;
#line 883 "src/racecheck.tr"
        while ((ei < elifs->len)) {
#line 884 "src/racecheck.tr"
            RcCk_expr(self, ((ElifClause*)List_ptr_get(elifs, ei))->cond);
#line 885 "src/racecheck.tr"
            RcCk_pblock(self, ((ElifClause*)List_ptr_get(elifs, ei))->body);
#line 886 "src/racecheck.tr"
            ei = (ei + 1LL);
        }
#line 887 "src/racecheck.tr"
        RcCk_block(self, eb);
    } else if (_t6392.tag == Stmt_SWhile) {
        __auto_type c = _t6392.data.SWhile.cond;
__auto_type b = _t6392.data.SWhile.body;
#line 889 "src/racecheck.tr"
        RcCk_expr(self, c);
#line 890 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth + 1LL);
#line 891 "src/racecheck.tr"
        RcCk_block(self, b);
#line 892 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth - 1LL);
    } else if (_t6392.tag == Stmt_SFor) {
        __auto_type v = _t6392.data.SFor.var;
__auto_type it = _t6392.data.SFor.iter;
__auto_type b = _t6392.data.SFor.body;
#line 894 "src/racecheck.tr"
        RcCk_expr(self, it);
#line 895 "src/racecheck.tr"
        RcCk_declare(self, v);
#line 896 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth + 1LL);
#line 897 "src/racecheck.tr"
        RcCk_block(self, b);
#line 898 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth - 1LL);
    } else if (_t6392.tag == Stmt_SForUnpack) {
        __auto_type vs = _t6392.data.SForUnpack.vars;
__auto_type it = _t6392.data.SForUnpack.iter;
__auto_type b = _t6392.data.SForUnpack.body;
#line 900 "src/racecheck.tr"
        RcCk_expr(self, it);
#line 901 "src/racecheck.tr"
        long long fi = 0LL;
#line 902 "src/racecheck.tr"
        while ((fi < vs->len)) {
#line 903 "src/racecheck.tr"
            ({ TrStr _at_t6412 = (List_TrStr_get(vs, fi)); RcCk_declare(self, _at_t6412); _tr_str_release(_at_t6412); });
#line 904 "src/racecheck.tr"
            fi = (fi + 1LL);
        }
#line 905 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth + 1LL);
#line 906 "src/racecheck.tr"
        RcCk_block(self, b);
#line 907 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth - 1LL);
    } else if (_t6392.tag == Stmt_SMatch) {
        __auto_type e = _t6392.data.SMatch.expr;
__auto_type arms = _t6392.data.SMatch.arms;
#line 909 "src/racecheck.tr"
        RcCk_expr(self, e);
#line 910 "src/racecheck.tr"
        long long ai = 0LL;
#line 911 "src/racecheck.tr"
        while ((ai < arms->len)) {
#line 912 "src/racecheck.tr"
            RcCk_expr(self, ((MatchArm*)List_ptr_get(arms, ai))->guard);
#line 913 "src/racecheck.tr"
            RcCk_pblock(self, ((MatchArm*)List_ptr_get(arms, ai))->body);
#line 914 "src/racecheck.tr"
            ai = (ai + 1LL);
        }
    } else if (_t6392.tag == Stmt_STry) {
        __auto_type tb = _t6392.data.STry.try_body;
__auto_type catches = _t6392.data.STry.catches;
__auto_type fb = _t6392.data.STry.finally_b;
#line 916 "src/racecheck.tr"
        RcCk_block(self, tb);
#line 917 "src/racecheck.tr"
        long long ci = 0LL;
#line 918 "src/racecheck.tr"
        while ((ci < catches->len)) {
#line 919 "src/racecheck.tr"
            ({ TrStr _apt_t6413 = _tr_str_retain(_TR_PTR_DEREF(((CatchClause**)List_ptr_get(catches, ci)))->err_name); RcCk_declare(self, _apt_t6413); _tr_str_release(_apt_t6413); });
#line 920 "src/racecheck.tr"
            RcCk_pblock(self, _TR_PTR_DEREF(((CatchClause**)List_ptr_get(catches, ci)))->body);
#line 921 "src/racecheck.tr"
            ci = (ci + 1LL);
        }
#line 922 "src/racecheck.tr"
        RcCk_block(self, fb);
    } else if (_t6392.tag == Stmt_SAssert) {
        __auto_type c = _t6392.data.SAssert.cond;
__auto_type m = _t6392.data.SAssert.msg;
#line 924 "src/racecheck.tr"
        RcCk_expr(self, c);
#line 925 "src/racecheck.tr"
        RcCk_expr(self, m);
    } else if (_t6392.tag == Stmt_SWith) {
        __auto_type items = _t6392.data.SWith.items;
__auto_type aliases = _t6392.data.SWith.aliases;
__auto_type b = _t6392.data.SWith.body;
#line 927 "src/racecheck.tr"
        long long wi = 0LL;
#line 928 "src/racecheck.tr"
        while ((wi < items->len)) {
#line 929 "src/racecheck.tr"
            RcCk_expr(self, ((Expr*)List_ptr_get(items, wi)));
#line 930 "src/racecheck.tr"
            wi = (wi + 1LL);
        }
#line 931 "src/racecheck.tr"
        wi = 0LL;
#line 932 "src/racecheck.tr"
        while ((wi < aliases->len)) {
#line 933 "src/racecheck.tr"
            ({ TrStr _at_t6414 = (List_TrStr_get(aliases, wi)); RcCk_declare(self, _at_t6414); _tr_str_release(_at_t6414); });
#line 934 "src/racecheck.tr"
            wi = (wi + 1LL);
        }
#line 935 "src/racecheck.tr"
        RcCk_block(self, b);
    } else if (_t6392.tag == Stmt_SSpawn) {
        __auto_type e = _t6392.data.SSpawn.expr;
#line 937 "src/racecheck.tr"
        RcCk_spawn_expr(self, e);
    } else if (_t6392.tag == Stmt_STaskGroup) {
        __auto_type b = _t6392.data.STaskGroup.body;
#line 939 "src/racecheck.tr"
        RcCk_block(self, b);
#line 940 "src/racecheck.tr"
        self->seen_spawn = false;
    } else if (_t6392.tag == Stmt_SGpuBlock) {
        __auto_type b = _t6392.data.SGpuBlock.body;
        RcCk_block(self, b);
    } else if (_t6392.tag == Stmt_SDefer) {
        __auto_type s = _t6392.data.SDefer.stmt;
        RcCk_stmt(self, s);
    } else if (_t6392.tag == Stmt_SLocalDecl) {
        __auto_type d = _t6392.data.SLocalDecl.decl;
#line 944 "src/racecheck.tr"
        __auto_type _t6415 = _TR_PTR_DEREF(d);
        if (_t6415.tag == Decl_DFunction) {
            __auto_type f = _t6415.data.DFunction.func;
#line 946 "src/racecheck.tr"
            long long nidx = self->fns->len;
#line 947 "src/racecheck.tr"
            ({ TrStr _apt_t6416 = _tr_str_retain(self->cur->file); RcCk_add_fn(self, f, _apt_t6416, self->cur->is_lib); _tr_str_release(_apt_t6416); });
#line 948 "src/racecheck.tr"
            if (((nidx < self->fns->len) && (!self->cur->is_lib))) {
#line 949 "src/racecheck.tr"
                RcFn* nf = ((RcFn*)List_ptr_get(self->fns, nidx));
#line 950 "src/racecheck.tr"
                long long nk = 0LL;
#line 951 "src/racecheck.tr"
                while ((nk < nf->touched->len)) {
#line 952 "src/racecheck.tr"
                    TrStr nn = List_TrStr_get(nf->touched, nk);
#line 953 "src/racecheck.tr"
                    if ((_rc_has(self->cur->locals, nn) || _rc_has(self->cur->params, nn))) {
#line 954 "src/racecheck.tr"
                        ({ __auto_type _ord_t6417 = (({ TrStr _tr_cl = (RcCk_where(self, self->cur_line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[N-3] the nested function '", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6418 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6417); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (f->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' uses '", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' from the enclosing function '", 31LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t6419 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6418); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (self->cur->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', but a nested `def` does not capture the enclosing function's locals (it is an ordinary function).\n      FIX: pass '", 118LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' as a parameter, or use a `lambda` (which does capture), or move the value to module level.", 92LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t6419); _tr_str_release(_ord_t6419); });
#line 955 "src/racecheck.tr"
                        _tr_str_release(nn);
                        break;
                    }
#line 956 "src/racecheck.tr"
                    nk = (nk + 1LL);
                    _tr_str_release(nn);
                }
            }
        } else if (1) {
            __auto_type _ = _t6415;
            /* pass */
        }
    } else if (1) {
        __auto_type _ = _t6392;
        /* pass */
    }
}

__attribute__((hot)) void RcCk_spawn_expr(RcCk* self, Expr* e) {
#line 962 "src/racecheck.tr"
    if (_rc_nul(e)) {
#line 962 "src/racecheck.tr"
        return;
    }
#line 963 "src/racecheck.tr"
    __auto_type _t6420 = _TR_PTR_DEREF(e);
    if (_t6420.tag == Expr_ECall) {
        __auto_type c = _t6420.data.ECall.callee;
__auto_type args = _t6420.data.ECall.args;
#line 965 "src/racecheck.tr"
        TrStr tn = _tr_str_lit_len("", 0LL);
#line 966 "src/racecheck.tr"
        if ((!_rc_nul(c))) {
#line 967 "src/racecheck.tr"
            __auto_type _t6421 = _TR_PTR_DEREF(c);
            if (_t6421.tag == Expr_EIdent) {
                __auto_type n = _t6421.data.EIdent.name;
                TrStr _strtmp_t6422 = _tr_str_retain(n);
                _tr_str_release(tn);
                tn = _strtmp_t6422;
            } else if (1) {
                __auto_type _ = _t6421;
                /* pass */
            }
        }
#line 970 "src/racecheck.tr"
        RcCk_record_site(self, tn, args, 0LL);
#line 971 "src/racecheck.tr"
        RcCk_expr(self, e);
        _tr_str_release(tn);
    } else if (_t6420.tag == Expr_EMethodCall) {
        __auto_type o = _t6420.data.EMethodCall.obj;
__auto_type m = _t6420.data.EMethodCall.method;
__auto_type margs = _t6420.data.EMethodCall.args;
#line 973 "src/racecheck.tr"
        TrStr r = _tr_str_lit_len("", 0LL);
#line 974 "src/racecheck.tr"
        if ((!_rc_nul(o))) {
#line 975 "src/racecheck.tr"
            __auto_type _t6423 = _TR_PTR_DEREF(o);
            if (_t6423.tag == Expr_EIdent) {
                __auto_type rn = _t6423.data.EIdent.name;
                TrStr _strtmp_t6424 = _tr_str_retain(rn);
                _tr_str_release(r);
                r = _strtmp_t6424;
            } else if (1) {
                __auto_type _ = _t6423;
                /* pass */
            }
        }
#line 978 "src/racecheck.tr"
        if ((!_tr_str_eqv((r), (_tr_str_lit_len("", 0LL))))) {
#line 979 "src/racecheck.tr"
            RcCk_record_site(self, _tr_str_lit_len("", 0LL), margs, 0LL);
#line 980 "src/racecheck.tr"
            ((RcSite*)List_ptr_get(self->cur->sites, (self->cur->sites->len - 1LL)))->recv = _tr_str_retain(r);
#line 981 "src/racecheck.tr"
            ((RcSite*)List_ptr_get(self->cur->sites, (self->cur->sites->len - 1LL)))->meth = _tr_str_retain(m);
        }
#line 982 "src/racecheck.tr"
        RcCk_expr(self, e);
        _tr_str_release(r);
    } else if (1) {
        __auto_type _ = _t6420;
        RcCk_expr(self, e);
    }
}

__attribute__((hot)) void RcCk_record_site(RcCk* self, TrStr target, List_ptr* args, long long skip) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 986 "src/racecheck.tr"
    RcSite* s = ((RcSite*)_tr_obj_alloc(sizeof(RcSite)));
#line 987 "src/racecheck.tr"
    TrStr _sfo_t6425 = s->target;
    s->target = _tr_str_retain(target);
    _tr_str_release(_sfo_t6425);
#line 988 "src/racecheck.tr"
    { void* _cfn_t6427 = (void*)((void*)List_ptr_new()); void* _cfo_t6427 = (void*)(s->args); s->args = (List_ptr*)_cfn_t6427; _tr_ar_coll(_cfo_t6427, ({ static const _TrDropDesc _tdd_t6426 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t6426; })); }
#line 989 "src/racecheck.tr"
    long long i = skip;
#line 990 "src/racecheck.tr"
    while ((i < args->len)) {
#line 991 "src/racecheck.tr"
        ({ __auto_type _ord_t6428 = (((Expr*)List_ptr_get(args, i))); List_ptr_append(s->args, _ord_t6428); });
#line 992 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 993 "src/racecheck.tr"
    s->line = self->cur_line;
#line 994 "src/racecheck.tr"
    s->in_loop = (self->loop_depth > 0LL);
#line 995 "src/racecheck.tr"
    s->depth = self->loop_depth;
#line 996 "src/racecheck.tr"
    TrStr _sfo_t6429 = s->recv;
    s->recv = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t6429);
#line 997 "src/racecheck.tr"
    TrStr _sfo_t6430 = s->meth;
    s->meth = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t6430);
#line 998 "src/racecheck.tr"
    List_ptr_append(self->cur->sites, _tr_obj_retain(s));
#line 999 "src/racecheck.tr"
    self->seen_spawn = true;
    _tr_obj_release(s, _trdrop_RcSite);
}

__attribute__((hot)) void RcCk_exprs(RcCk* self, List_ptr* v) {
#line 1002 "src/racecheck.tr"
    long long i = 0LL;
#line 1003 "src/racecheck.tr"
    while ((i < v->len)) {
#line 1004 "src/racecheck.tr"
        RcCk_expr(self, ((Expr*)List_ptr_get(v, i)));
#line 1005 "src/racecheck.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void RcCk_comps(RcCk* self, Expr* element, List_ptr* gens) {
#line 1008 "src/racecheck.tr"
    long long i = 0LL;
#line 1009 "src/racecheck.tr"
    while ((i < gens->len)) {
#line 1010 "src/racecheck.tr"
        ({ TrStr _apt_t6431 = _tr_str_retain(_TR_PTR_DEREF(((Comprehension**)List_ptr_get(gens, i)))->target); RcCk_declare(self, _apt_t6431); _tr_str_release(_apt_t6431); });
#line 1011 "src/racecheck.tr"
        RcCk_expr(self, _TR_PTR_DEREF(((Comprehension**)List_ptr_get(gens, i)))->iter);
#line 1012 "src/racecheck.tr"
        RcCk_exprs(self, _TR_PTR_DEREF(((Comprehension**)List_ptr_get(gens, i)))->ifs);
#line 1013 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1014 "src/racecheck.tr"
    RcCk_expr(self, element);
}

__attribute__((hot)) void RcCk_expr(RcCk* self, Expr* e) {
#line 1017 "src/racecheck.tr"
    if (_rc_nul(e)) {
#line 1017 "src/racecheck.tr"
        return;
    }
#line 1018 "src/racecheck.tr"
    __auto_type _t6432 = _TR_PTR_DEREF(e);
    if (_t6432.tag == Expr_EIdent) {
        __auto_type n = _t6432.data.EIdent.name;
#line 1020 "src/racecheck.tr"
        List_TrStr_append(self->cur->idents, n);
#line 1021 "src/racecheck.tr"
        RcCk_note(self, n, false);
    } else if (_t6432.tag == Expr_EBinOp) {
        __auto_type l = _t6432.data.EBinOp.left;
__auto_type r = _t6432.data.EBinOp.right;
#line 1023 "src/racecheck.tr"
        RcCk_expr(self, l);
#line 1024 "src/racecheck.tr"
        RcCk_expr(self, r);
    } else if (_t6432.tag == Expr_EUnaryOp) {
        __auto_type x = _t6432.data.EUnaryOp.expr;
        RcCk_expr(self, x);
    } else if (_t6432.tag == Expr_ECall) {
        __auto_type c = _t6432.data.ECall.callee;
__auto_type args = _t6432.data.ECall.args;
#line 1027 "src/racecheck.tr"
        if ((!_rc_nul(c))) {
#line 1028 "src/racecheck.tr"
            __auto_type _t6433 = _TR_PTR_DEREF(c);
            if (_t6433.tag == Expr_EIdent) {
                __auto_type fnm = _t6433.data.EIdent.name;
#line 1030 "src/racecheck.tr"
                List_TrStr_append(self->cur->calls, fnm);
#line 1032 "src/racecheck.tr"
                if (((_rc_has(self->cur->locals, fnm) || _rc_has(self->cur->params, fnm)) || _rc_has(self->gnames, fnm))) {
#line 1032 "src/racecheck.tr"
                    List_TrStr_append(self->cur->vcalls, fnm);
                }
#line 1033 "src/racecheck.tr"
                long long cai = 0LL;
#line 1034 "src/racecheck.tr"
                while ((cai < args->len)) {
#line 1035 "src/racecheck.tr"
                    __auto_type _t6434 = _TR_PTR_DEREF(((Expr*)List_ptr_get(args, cai)));
                    if (_t6434.tag == Expr_EIdent) {
                        __auto_type can = _t6434.data.EIdent.name;
#line 1037 "src/racecheck.tr"
                        List_TrStr_append(self->cur->ca_fn, fnm);
#line 1038 "src/racecheck.tr"
                        List_i64_append(self->cur->ca_idx, cai);
#line 1039 "src/racecheck.tr"
                        List_TrStr_append(self->cur->ca_name, can);
#line 1040 "src/racecheck.tr"
                        List_i64_append(self->cur->ca_line, self->cur_line);
                    } else if (_t6434.tag == Expr_EClosure) {
#line 1043 "src/racecheck.tr"
                        List_TrStr_append(self->cur->ca_fn, fnm);
#line 1044 "src/racecheck.tr"
                        List_i64_append(self->cur->ca_idx, cai);
#line 1045 "src/racecheck.tr"
                        List_TrStr_append(self->cur->ca_name, _tr_str_lit_len("<lambda>", 8LL));
#line 1046 "src/racecheck.tr"
                        List_i64_append(self->cur->ca_line, self->cur_line);
                    } else if (1) {
                        __auto_type _ = _t6434;
                        /* pass */
                    }
#line 1048 "src/racecheck.tr"
                    cai = (cai + 1LL);
                }
#line 1049 "src/racecheck.tr"
                if (_tr_str_eqv((fnm), (_tr_str_lit_len("await_all", 9LL)))) {
#line 1050 "src/racecheck.tr"
                    long long ai = 0LL;
#line 1051 "src/racecheck.tr"
                    while ((ai < args->len)) {
#line 1052 "src/racecheck.tr"
                        __auto_type _t6435 = _TR_PTR_DEREF(((Expr*)List_ptr_get(args, ai)));
                        if (_t6435.tag == Expr_ECall) {
                            __auto_type c2 = _t6435.data.ECall.callee;
__auto_type a2 = _t6435.data.ECall.args;
#line 1054 "src/racecheck.tr"
                            TrStr t2 = _tr_str_lit_len("", 0LL);
#line 1055 "src/racecheck.tr"
                            if ((!_rc_nul(c2))) {
#line 1056 "src/racecheck.tr"
                                __auto_type _t6436 = _TR_PTR_DEREF(c2);
                                if (_t6436.tag == Expr_EIdent) {
                                    __auto_type n2 = _t6436.data.EIdent.name;
                                    TrStr _strtmp_t6437 = _tr_str_retain(n2);
                                    _tr_str_release(t2);
                                    t2 = _strtmp_t6437;
                                } else if (1) {
                                    __auto_type _ = _t6436;
                                    /* pass */
                                }
                            }
#line 1059 "src/racecheck.tr"
                            RcCk_record_site(self, t2, a2, 0LL);
                            _tr_str_release(t2);
                        } else if (1) {
                            __auto_type _ = _t6435;
                            /* pass */
                        }
#line 1061 "src/racecheck.tr"
                        ai = (ai + 1LL);
                    }
                }
            } else if (1) {
                __auto_type _ = _t6433;
#line 1065 "src/racecheck.tr"
                TrStr gen_direct = _tr_str_lit_len("", 0LL);
#line 1066 "src/racecheck.tr"
                __auto_type _t6438 = _TR_PTR_DEREF(c);
                if (_t6438.tag == Expr_EIndex) {
                    __auto_type gc = _t6438.data.EIndex.obj;
#line 1068 "src/racecheck.tr"
                    if ((!_rc_nul(gc))) {
#line 1069 "src/racecheck.tr"
                        __auto_type _t6439 = _TR_PTR_DEREF(gc);
                        if (_t6439.tag == Expr_EIdent) {
                            __auto_type gcn = _t6439.data.EIdent.name;
#line 1071 "src/racecheck.tr"
                            if ((!((_rc_has(self->cur->locals, gcn) || _rc_has(self->cur->params, gcn)) || _rc_has(self->gnames, gcn)))) {
#line 1071 "src/racecheck.tr"
                                TrStr _strtmp_t6440 = _tr_str_retain(gcn);
                                _tr_str_release(gen_direct);
                                gen_direct = _strtmp_t6440;
                            }
                        } else if (1) {
                            __auto_type _ = _t6439;
                            /* pass */
                        }
                    }
                } else if (1) {
                    __auto_type _ = _t6438;
                    /* pass */
                }
#line 1074 "src/racecheck.tr"
                if ((!_tr_str_eqv((gen_direct), (_tr_str_lit_len("", 0LL))))) {
#line 1074 "src/racecheck.tr"
                    List_TrStr_append(self->cur->calls, gen_direct);
                } else {
#line 1077 "src/racecheck.tr"
                    TrStr ck_kind = _tr_str_lit_len("", 0LL);
#line 1078 "src/racecheck.tr"
                    __auto_type _t6441 = _TR_PTR_DEREF(c);
                    if (_t6441.tag == Expr_EIndex) {
                        TrStr _strtmp_t6442 = _tr_str_lit_len("[]", 2LL);
                        _tr_str_release(ck_kind);
                        ck_kind = _strtmp_t6442;
                    } else if (1) {
                        __auto_type _ = _t6441;
                        /* pass */
                    }
#line 1081 "src/racecheck.tr"
                    List_TrStr_append(self->cur->vcalls, ck_kind);
#line 1082 "src/racecheck.tr"
                    RcCk_expr(self, c);
                    _tr_str_release(ck_kind);
                }
                _tr_str_release(gen_direct);
            }
        }
#line 1083 "src/racecheck.tr"
        RcCk_exprs(self, args);
    } else if (_t6432.tag == Expr_EMethodCall) {
        __auto_type o = _t6432.data.EMethodCall.obj;
__auto_type m = _t6432.data.EMethodCall.method;
__auto_type args = _t6432.data.EMethodCall.args;
#line 1085 "src/racecheck.tr"
        RcCk_expr(self, o);
#line 1086 "src/racecheck.tr"
        RcCk_exprs(self, args);
#line 1087 "src/racecheck.tr"
        if ((!_rc_nul(o))) {
#line 1088 "src/racecheck.tr"
            __auto_type _t6443 = _TR_PTR_DEREF(o);
            if (_t6443.tag == Expr_EIdent) {
                __auto_type mrn = _t6443.data.EIdent.name;
#line 1090 "src/racecheck.tr"
                long long mci2 = 0LL;
#line 1091 "src/racecheck.tr"
                while ((mci2 < args->len)) {
#line 1092 "src/racecheck.tr"
                    TrStr man = _tr_str_lit_len("", 0LL);
#line 1093 "src/racecheck.tr"
                    __auto_type _t6444 = _TR_PTR_DEREF(((Expr*)List_ptr_get(args, mci2)));
                    if (_t6444.tag == Expr_EIdent) {
                        __auto_type an2 = _t6444.data.EIdent.name;
                        TrStr _strtmp_t6445 = _tr_str_retain(an2);
                        _tr_str_release(man);
                        man = _strtmp_t6445;
                    } else if (_t6444.tag == Expr_EClosure) {
                        TrStr _strtmp_t6446 = _tr_str_lit_len("<lambda>", 8LL);
                        _tr_str_release(man);
                        man = _strtmp_t6446;
                    } else if (1) {
                        __auto_type _ = _t6444;
                        /* pass */
                    }
#line 1097 "src/racecheck.tr"
                    if ((!_tr_str_eqv((man), (_tr_str_lit_len("", 0LL))))) {
#line 1098 "src/racecheck.tr"
                        List_TrStr_append(self->cur->mca_recv, mrn);
#line 1099 "src/racecheck.tr"
                        List_TrStr_append(self->cur->mca_m, m);
#line 1100 "src/racecheck.tr"
                        List_i64_append(self->cur->mca_idx, mci2);
#line 1101 "src/racecheck.tr"
                        List_TrStr_append(self->cur->mca_name, man);
                    }
#line 1102 "src/racecheck.tr"
                    mci2 = (mci2 + 1LL);
                    _tr_str_release(man);
                }
            } else if (1) {
                __auto_type _ = _t6443;
                /* pass */
            }
        }
#line 1104 "src/racecheck.tr"
        if (((((_tr_str_eqv((m), (_tr_str_lit_len("append", 6LL))) || _tr_str_eqv((m), (_tr_str_lit_len("push", 4LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("insert", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("set", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("put", 3LL))))) {
#line 1105 "src/racecheck.tr"
            long long mai = 0LL;
#line 1106 "src/racecheck.tr"
            while ((mai < args->len)) {
#line 1107 "src/racecheck.tr"
                RcCk_fv_note_ident(self, _tr_str_lit_len("c:", 2LL), ((Expr*)List_ptr_get(args, mai)));
#line 1108 "src/racecheck.tr"
                mai = (mai + 1LL);
            }
        }
#line 1109 "src/racecheck.tr"
        TrStr _tr_v_recv = _rc_root(o);
#line 1110 "src/racecheck.tr"
        TrStr direct = _tr_str_lit_len("", 0LL);
#line 1111 "src/racecheck.tr"
        if ((!_rc_nul(o))) {
#line 1112 "src/racecheck.tr"
            __auto_type _t6447 = _TR_PTR_DEREF(o);
            if (_t6447.tag == Expr_EIdent) {
                __auto_type dn = _t6447.data.EIdent.name;
                TrStr _strtmp_t6448 = _tr_str_retain(dn);
                _tr_str_release(direct);
                direct = _strtmp_t6448;
            } else if (1) {
                __auto_type _ = _t6447;
                /* pass */
            }
        }
#line 1115 "src/racecheck.tr"
        if ((!_tr_str_eqv((direct), (_tr_str_lit_len("", 0LL))))) {
#line 1116 "src/racecheck.tr"
            List_TrStr_append(self->cur->mcrecv, direct);
#line 1117 "src/racecheck.tr"
            List_TrStr_append(self->cur->mcname, m);
        }
#line 1118 "src/racecheck.tr"
        if ((((_tr_str_eqv((m), (_tr_str_lit_len("join", 4LL))) || _tr_str_eqv((m), (_tr_str_lit_len("wait", 4LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("free", 4LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("await", 5LL))))) {
#line 1118 "src/racecheck.tr"
            self->seen_spawn = false;
        }
#line 1119 "src/racecheck.tr"
        if ((_tr_str_eqv((m), (_tr_str_lit_len("spawn", 5LL))) && (args->len > 0LL))) {
#line 1120 "src/racecheck.tr"
            TrStr t = _tr_str_lit_len("", 0LL);
#line 1121 "src/racecheck.tr"
            __auto_type _t6449 = _TR_PTR_DEREF(((Expr*)List_ptr_get(args, 0LL)));
            if (_t6449.tag == Expr_EIdent) {
                __auto_type tn2 = _t6449.data.EIdent.name;
                TrStr _strtmp_t6450 = _tr_str_retain(tn2);
                _tr_str_release(t);
                t = _strtmp_t6450;
            } else if (_t6449.tag == Expr_EClosure) {
                __auto_type cps = _t6449.data.EClosure.params;
__auto_type cbody = _t6449.data.EClosure.body;
#line 1125 "src/racecheck.tr"
                RcFn* tmp = ({ TrStr _apt_t6451 = _tr_str_retain(self->cur->file); __auto_type _wr = (_rc_new_fn(_tr_str_lit_len("", 0LL), _apt_t6451, self->cur->line, true)); _tr_str_release(_apt_t6451); _wr; });
#line 1126 "src/racecheck.tr"
                long long ci = 0LL;
#line 1127 "src/racecheck.tr"
                while ((ci < cps->len)) {
#line 1128 "src/racecheck.tr"
                    ({ __auto_type _ord_t6452 = (((Param*)List_ptr_get(cps, ci))->name); List_TrStr_append(tmp->params, _ord_t6452); });
#line 1129 "src/racecheck.tr"
                    ci = (ci + 1LL);
                }
#line 1130 "src/racecheck.tr"
                RcFn* saved = _tr_obj_retain(self->cur);
#line 1131 "src/racecheck.tr"
                RcFn* _cltmp_t6453 = _tr_obj_retain(tmp);
                _tr_obj_release(self->cur, _trdrop_RcFn);
                self->cur = _cltmp_t6453;
#line 1132 "src/racecheck.tr"
                RcCk_block(self, cbody);
#line 1133 "src/racecheck.tr"
                RcFn* _cltmp_t6454 = _tr_obj_retain(saved);
                _tr_obj_release(self->cur, _trdrop_RcFn);
                self->cur = _cltmp_t6454;
#line 1134 "src/racecheck.tr"
                long long ck = 0LL;
#line 1135 "src/racecheck.tr"
                while ((ck < tmp->touched->len)) {
#line 1136 "src/racecheck.tr"
                    if ((({ __auto_type _ord_t6456 = (self->cur->locals); TrStr _at_t6455 = (List_TrStr_get(tmp->touched, ck)); __auto_type _wr = (_rc_has(_ord_t6456, _at_t6455)); _tr_str_release(_at_t6455); _wr; }) || ({ __auto_type _ord_t6458 = (self->cur->params); TrStr _at_t6457 = (List_TrStr_get(tmp->touched, ck)); __auto_type _wr = (_rc_has(_ord_t6458, _at_t6457)); _tr_str_release(_at_t6457); _wr; }))) {
#line 1137 "src/racecheck.tr"
                        ({ __auto_type _ord_t6459 = (({ TrStr _tr_cl = (RcCk_where(self, self->cur_line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-6] the closure passed to `spawn` captures '", 46LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6460 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6459); TrStr _tr_cr = (List_TrStr_get(tmp->touched, ck)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' from the spawning function by reference: the new thread would race on it and outlive it.\n      FIX: spawn a named `def` and pass '", 132LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t6461 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6460); TrStr _tr_cr = (List_TrStr_get(tmp->touched, ck)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' as an argument (an owned value, a `Shared[T]`, or a `Mutex[T]`/`Atomic[T]` handle).", 85LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t6461); _tr_str_release(_ord_t6461); });
#line 1138 "src/racecheck.tr"
                        break;
                    }
#line 1139 "src/racecheck.tr"
                    ck = (ck + 1LL);
                }
                _tr_obj_release(tmp, _trdrop_RcFn);
                _tr_obj_release(saved, _trdrop_RcFn);
            } else if (1) {
                __auto_type _ = _t6449;
                /* pass */
            }
#line 1141 "src/racecheck.tr"
            if ((!_tr_str_eqv((t), (_tr_str_lit_len("", 0LL))))) {
#line 1141 "src/racecheck.tr"
                RcCk_record_site(self, t, args, 1LL);
            }
            _tr_str_release(t);
        }
#line 1142 "src/racecheck.tr"
        if ((((!_tr_str_eqv((_tr_v_recv), (_tr_str_lit_len("", 0LL)))) && _rc_mut_method(m)) && (!RcCk_elem_is_lock(self, o)))) {
#line 1143 "src/racecheck.tr"
            List_TrStr_append(self->cur->wroot, _tr_v_recv);
#line 1144 "src/racecheck.tr"
            ({ TrStr _ord_t6462 = (_rc_first_prop(o)); List_TrStr_append(self->cur->wprop, _ord_t6462); _tr_str_release(_ord_t6462); });
#line 1145 "src/racecheck.tr"
            List_bool_append(self->cur->wafter, self->seen_spawn);
#line 1146 "src/racecheck.tr"
            RcCk_note(self, _tr_v_recv, true);
        }
        _tr_str_release(_tr_v_recv);
        _tr_str_release(direct);
    } else if (_t6432.tag == Expr_EPropAccess) {
        __auto_type o = _t6432.data.EPropAccess.obj;
        RcCk_expr(self, o);
    } else if (_t6432.tag == Expr_EIndex) {
        __auto_type o = _t6432.data.EIndex.obj;
__auto_type i = _t6432.data.EIndex._tr_v_index;
#line 1149 "src/racecheck.tr"
        RcCk_expr(self, o);
#line 1150 "src/racecheck.tr"
        RcCk_expr(self, i);
    } else if (_t6432.tag == Expr_ECast) {
        __auto_type x = _t6432.data.ECast.expr;
        RcCk_expr(self, x);
    } else if (_t6432.tag == Expr_EFString) {
        __auto_type parts = _t6432.data.EFString.parts;
#line 1153 "src/racecheck.tr"
        long long pi = 0LL;
#line 1154 "src/racecheck.tr"
        while ((pi < parts->len)) {
#line 1155 "src/racecheck.tr"
            if (((FStringPart*)List_ptr_get(parts, pi))->is_expr) {
#line 1155 "src/racecheck.tr"
                RcCk_expr(self, ((FStringPart*)List_ptr_get(parts, pi))->expr);
            }
#line 1156 "src/racecheck.tr"
            pi = (pi + 1LL);
        }
    } else if (_t6432.tag == Expr_ETryExpr) {
        __auto_type x = _t6432.data.ETryExpr.expr;
        RcCk_expr(self, x);
    } else if (_t6432.tag == Expr_EClosure) {
        __auto_type params = _t6432.data.EClosure.params;
__auto_type body = _t6432.data.EClosure.body;
#line 1159 "src/racecheck.tr"
        long long ci = 0LL;
#line 1160 "src/racecheck.tr"
        while ((ci < params->len)) {
#line 1161 "src/racecheck.tr"
            ({ TrStr _apt_t6463 = _tr_str_retain(((Param*)List_ptr_get(params, ci))->name); RcCk_declare(self, _apt_t6463); _tr_str_release(_apt_t6463); });
#line 1162 "src/racecheck.tr"
            ci = (ci + 1LL);
        }
#line 1163 "src/racecheck.tr"
        RcCk_block(self, body);
    } else if (_t6432.tag == Expr_ESuperMethodCall) {
        __auto_type args = _t6432.data.ESuperMethodCall.args;
        RcCk_exprs(self, args);
    } else if (_t6432.tag == Expr_EList) {
        __auto_type items = _t6432.data.EList.items;
#line 1166 "src/racecheck.tr"
        RcCk_exprs(self, items);
#line 1167 "src/racecheck.tr"
        long long lii = 0LL;
#line 1168 "src/racecheck.tr"
        while ((lii < items->len)) {
#line 1169 "src/racecheck.tr"
            RcCk_fv_note_ident(self, _tr_str_lit_len("c:", 2LL), ((Expr*)List_ptr_get(items, lii)));
#line 1170 "src/racecheck.tr"
            lii = (lii + 1LL);
        }
    } else if (_t6432.tag == Expr_ESet) {
        __auto_type items = _t6432.data.ESet.items;
        RcCk_exprs(self, items);
    } else if (_t6432.tag == Expr_ETuple) {
        __auto_type items = _t6432.data.ETuple.items;
        RcCk_exprs(self, items);
    } else if (_t6432.tag == Expr_EDict) {
        __auto_type ks = _t6432.data.EDict.keys;
__auto_type vs = _t6432.data.EDict.vals;
#line 1174 "src/racecheck.tr"
        RcCk_exprs(self, ks);
#line 1175 "src/racecheck.tr"
        RcCk_exprs(self, vs);
    } else if (_t6432.tag == Expr_EListComp) {
        __auto_type el = _t6432.data.EListComp.element;
__auto_type gens = _t6432.data.EListComp.generators;
        RcCk_comps(self, el, gens);
    } else if (_t6432.tag == Expr_EGeneratorExpr) {
        __auto_type el = _t6432.data.EGeneratorExpr.element;
__auto_type gens = _t6432.data.EGeneratorExpr.generators;
        RcCk_comps(self, el, gens);
    } else if (_t6432.tag == Expr_ESlice) {
        __auto_type a = _t6432.data.ESlice.start;
__auto_type b = _t6432.data.ESlice.stop;
__auto_type c = _t6432.data.ESlice.step;
#line 1179 "src/racecheck.tr"
        RcCk_expr(self, a);
#line 1180 "src/racecheck.tr"
        RcCk_expr(self, b);
#line 1181 "src/racecheck.tr"
        RcCk_expr(self, c);
    } else if (_t6432.tag == Expr_EAwait) {
        __auto_type x = _t6432.data.EAwait.expr;
#line 1183 "src/racecheck.tr"
        self->cur->awaits = (self->cur->awaits + 1LL);
#line 1184 "src/racecheck.tr"
        RcCk_expr(self, x);
    } else if (_t6432.tag == Expr_EYield) {
        __auto_type x = _t6432.data.EYield.expr;
        RcCk_expr(self, x);
    } else if (_t6432.tag == Expr_ETry) {
        __auto_type tb = _t6432.data.ETry.try_body;
__auto_type catches = _t6432.data.ETry.catches;
__auto_type fb = _t6432.data.ETry.finally_b;
#line 1187 "src/racecheck.tr"
        RcCk_block(self, tb);
#line 1188 "src/racecheck.tr"
        long long ci2 = 0LL;
#line 1189 "src/racecheck.tr"
        while ((ci2 < catches->len)) {
#line 1190 "src/racecheck.tr"
            RcCk_pblock(self, _TR_PTR_DEREF(((CatchClause**)List_ptr_get(catches, ci2)))->body);
#line 1191 "src/racecheck.tr"
            ci2 = (ci2 + 1LL);
        }
#line 1192 "src/racecheck.tr"
        RcCk_block(self, fb);
    } else if (_t6432.tag == Expr_ERange) {
        __auto_type a = _t6432.data.ERange.start;
__auto_type b = _t6432.data.ERange.end;
#line 1194 "src/racecheck.tr"
        RcCk_expr(self, a);
#line 1195 "src/racecheck.tr"
        RcCk_expr(self, b);
    } else if (_t6432.tag == Expr_EIfElse) {
        __auto_type c = _t6432.data.EIfElse.cond;
__auto_type a = _t6432.data.EIfElse.then_expr;
__auto_type b = _t6432.data.EIfElse.else_expr;
#line 1197 "src/racecheck.tr"
        RcCk_expr(self, c);
#line 1198 "src/racecheck.tr"
        RcCk_expr(self, a);
#line 1199 "src/racecheck.tr"
        RcCk_expr(self, b);
    } else if (_t6432.tag == Expr_EDo) {
        __auto_type b = _t6432.data.EDo.body;
        RcCk_block(self, b);
    } else if (_t6432.tag == Expr_EMatch) {
        __auto_type s = _t6432.data.EMatch.subj;
__auto_type arms = _t6432.data.EMatch.arms;
#line 1202 "src/racecheck.tr"
        RcCk_expr(self, s);
#line 1203 "src/racecheck.tr"
        long long mi = 0LL;
#line 1204 "src/racecheck.tr"
        while ((mi < arms->len)) {
#line 1205 "src/racecheck.tr"
            RcCk_expr(self, ((MatchArm*)List_ptr_get(arms, mi))->guard);
#line 1206 "src/racecheck.tr"
            RcCk_pblock(self, ((MatchArm*)List_ptr_get(arms, mi))->body);
#line 1207 "src/racecheck.tr"
            mi = (mi + 1LL);
        }
    } else if (_t6432.tag == Expr_EMacroCall) {
        __auto_type args = _t6432.data.EMacroCall.args;
        RcCk_exprs(self, args);
    } else if (_t6432.tag == Expr_ELoop) {
        __auto_type b = _t6432.data.ELoop.body;
        RcCk_block(self, b);
    } else if (_t6432.tag == Expr_EWhileExpr) {
        __auto_type c = _t6432.data.EWhileExpr.cond;
__auto_type b = _t6432.data.EWhileExpr.body;
__auto_type eb = _t6432.data.EWhileExpr.else_body;
#line 1211 "src/racecheck.tr"
        RcCk_expr(self, c);
#line 1212 "src/racecheck.tr"
        RcCk_block(self, b);
#line 1213 "src/racecheck.tr"
        RcCk_block(self, eb);
    } else if (1) {
        __auto_type _ = _t6432;
        /* pass */
    }
}

__attribute__((hot)) void RcCk_add_method(RcCk* self, FunctionDef* f, TrStr cls, TrStr file, bool lib) {
#line 1217 "src/racecheck.tr"
    ({ TrStr _at_t6464 = (({ TrStr _tr_cl = (_tr_strx_concatv((cls), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (f->name)); _tr_str_release(_tr_cl); _tr_cres; })); RcCk_add_fn_named(self, f, _at_t6464, file, lib); _tr_str_release(_at_t6464); });
}

__attribute__((hot)) void RcCk_add_fn(RcCk* self, FunctionDef* f, TrStr file, bool lib) {
#line 1220 "src/racecheck.tr"
    ({ TrStr _apt_t6465 = _tr_str_retain(f->name); RcCk_add_fn_named(self, f, _apt_t6465, file, lib); _tr_str_release(_apt_t6465); });
}

__attribute__((hot)) void RcCk_add_fn_named(RcCk* self, FunctionDef* f, TrStr nm, TrStr file, bool lib) {
#line 1223 "src/racecheck.tr"
    RcFn* rf = _rc_new_fn(nm, file, f->line, (lib || f->is_lib));
#line 1224 "src/racecheck.tr"
    long long pi = 0LL;
#line 1225 "src/racecheck.tr"
    while ((pi < f->params->len)) {
#line 1226 "src/racecheck.tr"
        ({ __auto_type _ord_t6466 = (((Param*)List_ptr_get(f->params, pi))->name); List_TrStr_append(rf->params, _ord_t6466); });
#line 1227 "src/racecheck.tr"
        if ((!rf->is_lib)) {
#line 1227 "src/racecheck.tr"
            ({ __auto_type _ord_t6467 = (((Param*)List_ptr_get(f->params, pi))->ty); __auto_type _ord_t6468 = (f->line); RcCk_ty_check(self, _ord_t6467, file, _ord_t6468); });
        }
#line 1228 "src/racecheck.tr"
        AstType** pt = ((Param*)List_ptr_get(f->params, pi))->ty;
#line 1229 "src/racecheck.tr"
        if ((((unsigned long long)(pt)) != ((unsigned long long)(0LL)))) {
#line 1230 "src/racecheck.tr"
            ({ __auto_type _ord_t6469 = (_TR_PTR_DEREF(pt)->name); List_TrStr_append(rf->ptypes, _ord_t6469); });
#line 1231 "src/racecheck.tr"
            if ((_TR_PTR_DEREF(pt)->args->len > 0LL)) {
#line 1231 "src/racecheck.tr"
                ({ __auto_type _ord_t6470 = (_TR_PTR_DEREF(((AstType**)List_ptr_get(_TR_PTR_DEREF(pt)->args, 0LL)))->name); List_TrStr_append(rf->pinner, _ord_t6470); });
            } else {
#line 1232 "src/racecheck.tr"
                List_TrStr_append(rf->pinner, _tr_str_lit_len("", 0LL));
            }
        } else {
#line 1234 "src/racecheck.tr"
            List_TrStr_append(rf->ptypes, _tr_str_lit_len("", 0LL));
#line 1235 "src/racecheck.tr"
            List_TrStr_append(rf->pinner, _tr_str_lit_len("", 0LL));
        }
#line 1236 "src/racecheck.tr"
        pi = (pi + 1LL);
    }
#line 1237 "src/racecheck.tr"
    List_ptr_append(self->fns, _tr_obj_retain(rf));
#line 1238 "src/racecheck.tr"
    if (rf->is_lib) {
#line 1238 "src/racecheck.tr"
        _tr_obj_release(rf, _trdrop_RcFn);
        return;
    }
#line 1239 "src/racecheck.tr"
    RcFn* saved = _tr_obj_retain(self->cur);
#line 1240 "src/racecheck.tr"
    long long saved_line = self->cur_line;
#line 1241 "src/racecheck.tr"
    long long saved_ld = self->loop_depth;
#line 1242 "src/racecheck.tr"
    bool saved_sp = self->seen_spawn;
#line 1243 "src/racecheck.tr"
    RcFn* _cltmp_t6471 = _tr_obj_retain(rf);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t6471;
#line 1244 "src/racecheck.tr"
    self->cur_line = f->line;
#line 1245 "src/racecheck.tr"
    self->loop_depth = 0LL;
#line 1246 "src/racecheck.tr"
    self->seen_spawn = false;
#line 1247 "src/racecheck.tr"
    RcCk_block(self, f->body);
#line 1248 "src/racecheck.tr"
    long long tw = 0LL;
#line 1249 "src/racecheck.tr"
    while ((tw < rf->thr_made->len)) {
#line 1250 "src/racecheck.tr"
        if (({ __auto_type _ord_t6473 = (rf->idents); TrStr _at_t6472 = (List_TrStr_get(rf->thr_made, tw)); __auto_type _wr = ((!_rc_has(_ord_t6473, _at_t6472))); _tr_str_release(_at_t6472); _wr; })) {
#line 1251 "src/racecheck.tr"
            ({ __auto_type _ord_t6474 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("W|", 2LL)), (file))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(List_i64_get(rf->thr_line, tw))))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [T-9] the Thread handle '", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6475 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6474); TrStr _tr_cr = (List_TrStr_get(rf->thr_made, tw)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is never joined, detached or used: the thread runs unsupervised and the program may exit while it is still working.\n      FIX: call `", 135LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6476 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6475); TrStr _tr_cr = (List_TrStr_get(rf->thr_made, tw)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".join()` (wait for it) or `", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t6477 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6476); TrStr _tr_cr = (List_TrStr_get(rf->thr_made, tw)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".detach()` (run independently).", 31LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(rf->msgs, _ord_t6477); _tr_str_release(_ord_t6477); });
        }
#line 1252 "src/racecheck.tr"
        tw = (tw + 1LL);
    }
#line 1253 "src/racecheck.tr"
    RcFn* _cltmp_t6478 = _tr_obj_retain(saved);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t6478;
#line 1254 "src/racecheck.tr"
    self->cur_line = saved_line;
#line 1255 "src/racecheck.tr"
    self->loop_depth = saved_ld;
#line 1256 "src/racecheck.tr"
    self->seen_spawn = saved_sp;
    _tr_obj_release(rf, _trdrop_RcFn);
    _tr_obj_release(saved, _trdrop_RcFn);
}

__attribute__((hot)) void RcCk_add_global(RcCk* self, TrStr name, bool is_mut, bool is_const, AstType** ty, Expr* v, TrStr df) {
#line 1259 "src/racecheck.tr"
    if ((!_rc_nul(v))) {
#line 1259 "src/racecheck.tr"
        ({ TrStr _at_t6479 = (_tr_strx_concatv((_tr_str_lit_len("g:", 2LL)), (name))); RcCk_fv_note(self, _at_t6479, v); _tr_str_release(_at_t6479); });
    }
#line 1260 "src/racecheck.tr"
    List_TrStr_append(self->gnames, name);
#line 1261 "src/racecheck.tr"
    List_TrStr_append(self->gfiles, df);
#line 1262 "src/racecheck.tr"
    TrStr tn = _tr_str_lit_len("", 0LL);
#line 1263 "src/racecheck.tr"
    if ((((unsigned long long)(ty)) != ((unsigned long long)(0LL)))) {
#line 1263 "src/racecheck.tr"
        TrStr _strtmp_t6480 = _tr_str_retain(_TR_PTR_DEREF(ty)->name);
        _tr_str_release(tn);
        tn = _strtmp_t6480;
    }
#line 1264 "src/racecheck.tr"
    if (_tr_str_eqv((tn), (_tr_str_lit_len("", 0LL)))) {
#line 1264 "src/racecheck.tr"
        TrStr _strtmp_t6481 = _rc_ctor_name(v);
        _tr_str_release(tn);
        tn = _strtmp_t6481;
    }
#line 1265 "src/racecheck.tr"
    bool sync = _rc_sync_ty(tn);
#line 1266 "src/racecheck.tr"
    if (((!sync) && (!_tr_str_eqv((tn), (_tr_str_lit_len("", 0LL)))))) {
#line 1267 "src/racecheck.tr"
        long long ci0 = RcCk_find_class(self, tn);
#line 1268 "src/racecheck.tr"
        if (((ci0 >= 0LL) && List_bool_get(self->class_lib, ci0))) {
#line 1268 "src/racecheck.tr"
            sync = true;
        }
    }
#line 1269 "src/racecheck.tr"
    if ((_tr_str_eqv((tn), (_tr_str_lit_len("", 0LL))) && (!_rc_nul(v)))) {
#line 1270 "src/racecheck.tr"
        __auto_type _t6482 = _TR_PTR_DEREF(v);
        if (_t6482.tag == Expr_ELitInt) {
            __auto_type _ = _t6482.data.ELitInt.val;
            /* pass */
        } else if (_t6482.tag == Expr_ELitFloat) {
            __auto_type _ = _t6482.data.ELitFloat.val;
            /* pass */
        } else if (_t6482.tag == Expr_ELitStr) {
            /* pass */
        } else if (_t6482.tag == Expr_ELitBool) {
            __auto_type _ = _t6482.data.ELitBool.val;
            /* pass */
        } else if (_t6482.tag == Expr_EList) {
            __auto_type _ = _t6482.data.EList.items;
            /* pass */
        } else if (_t6482.tag == Expr_EDict) {
            /* pass */
        } else if (1) {
            __auto_type _ = _t6482;
            sync = true;
        }
    }
#line 1278 "src/racecheck.tr"
    if ((!(is_mut && (!is_const)))) {
#line 1280 "src/racecheck.tr"
        bool content_mut = (((((_tr_str_eqv((tn), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Set", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Map", 3LL)))) || (RcCk_find_class(self, tn) >= 0LL));
#line 1281 "src/racecheck.tr"
        if ((_tr_str_eqv((tn), (_tr_str_lit_len("", 0LL))) && (!_rc_nul(v)))) {
#line 1282 "src/racecheck.tr"
            __auto_type _t6483 = _TR_PTR_DEREF(v);
            if (_t6483.tag == Expr_EList) {
                __auto_type _ = _t6483.data.EList.items;
                content_mut = true;
            } else if (_t6483.tag == Expr_EDict) {
                content_mut = true;
            } else if (_t6483.tag == Expr_ESet) {
                __auto_type _ = _t6483.data.ESet.items;
                content_mut = true;
            } else if (1) {
                __auto_type _ = _t6483;
                /* pass */
            }
        }
#line 1287 "src/racecheck.tr"
        if ((!content_mut)) {
#line 1287 "src/racecheck.tr"
            sync = true;
        }
    }
#line 1288 "src/racecheck.tr"
    List_bool_append(self->gsync, sync);
#line 1289 "src/racecheck.tr"
    List_TrStr_append(self->gtn, tn);
#line 1290 "src/racecheck.tr"
    TrStr targ = _tr_str_lit_len("", 0LL);
#line 1291 "src/racecheck.tr"
    if (((((unsigned long long)(ty)) != ((unsigned long long)(0LL))) && (_TR_PTR_DEREF(ty)->args->len > 0LL))) {
#line 1291 "src/racecheck.tr"
        TrStr _strtmp_t6484 = _tr_str_retain(_TR_PTR_DEREF(((AstType**)List_ptr_get(_TR_PTR_DEREF(ty)->args, 0LL)))->name);
        _tr_str_release(targ);
        targ = _strtmp_t6484;
    }
#line 1292 "src/racecheck.tr"
    List_TrStr_append(self->gtarg, targ);
    _tr_str_release(tn);
    _tr_str_release(targ);
}

__attribute__((hot)) long long RcCk_find_fn(RcCk* self, TrStr name) {
#line 1295 "src/racecheck.tr"
    long long i = 0LL;
#line 1296 "src/racecheck.tr"
    while ((i < self->fns->len)) {
#line 1297 "src/racecheck.tr"
        if ((_tr_str_eqv((((RcFn*)List_ptr_get(self->fns, i))->name), (name)) && (!((RcFn*)List_ptr_get(self->fns, i))->is_lib))) {
#line 1297 "src/racecheck.tr"
            return i;
        }
#line 1298 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1299 "src/racecheck.tr"
    return (0LL - 1LL);
}

__attribute__((hot)) long long RcCk_find_class(RcCk* self, TrStr name) {
#line 1302 "src/racecheck.tr"
    long long i = 0LL;
#line 1303 "src/racecheck.tr"
    while ((i < self->classes->len)) {
#line 1304 "src/racecheck.tr"
        if (_tr_str_eqv((((ClassDef*)List_ptr_get(self->classes, i))->name), (name))) {
#line 1304 "src/racecheck.tr"
            return i;
        }
#line 1305 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1306 "src/racecheck.tr"
    return (0LL - 1LL);
}

__attribute__((hot)) bool RcCk_field_plain(RcCk* self, TrStr cn, TrStr prop) {
#line 1310 "src/racecheck.tr"
    long long ci = RcCk_find_class(self, cn);
#line 1311 "src/racecheck.tr"
    if ((ci < 0LL)) {
#line 1311 "src/racecheck.tr"
        return false;
    }
#line 1312 "src/racecheck.tr"
    ClassDef* cls = ((ClassDef*)List_ptr_get(self->classes, ci));
#line 1313 "src/racecheck.tr"
    long long i = 0LL;
#line 1314 "src/racecheck.tr"
    while ((i < cls->fields->len)) {
#line 1315 "src/racecheck.tr"
        if (_tr_str_eqv((((FieldDef*)List_ptr_get(cls->fields, i))->name), (prop))) {
#line 1316 "src/racecheck.tr"
            AstType** ft = ((FieldDef*)List_ptr_get(cls->fields, i))->ty;
#line 1317 "src/racecheck.tr"
            if ((((unsigned long long)(ft)) == ((unsigned long long)(0LL)))) {
#line 1317 "src/racecheck.tr"
                return false;
            }
#line 1318 "src/racecheck.tr"
            TrStr tn = _tr_str_retain(_TR_PTR_DEREF(ft)->name);
#line 1319 "src/racecheck.tr"
            if (_rc_sync_ty(tn)) {
#line 1319 "src/racecheck.tr"
                _tr_str_release(tn);
                return false;
            }
#line 1320 "src/racecheck.tr"
            long long ni = RcCk_find_class(self, tn);
#line 1321 "src/racecheck.tr"
            if (((ni >= 0LL) && List_bool_get(self->class_lib, ni))) {
#line 1321 "src/racecheck.tr"
                _tr_str_release(tn);
                return false;
            }
#line 1322 "src/racecheck.tr"
            _tr_str_release(tn);
            return true;
        }
#line 1323 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1324 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) long long RcCk_fn_index(RcCk* self, TrStr name) {
#line 1328 "src/racecheck.tr"
    if ((!self->vtaken_ok)) {
#line 1328 "src/racecheck.tr"
        RcCk_value_taken(self);
    }
#line 1329 "src/racecheck.tr"
    if (_tr_dict_contains(self->fnmap, _tr_strz(name))) {
#line 1329 "src/racecheck.tr"
        return ((long long)(uintptr_t)_tr_dict_get(self->fnmap, _tr_strz(name)));
    }
#line 1330 "src/racecheck.tr"
    return (0LL - 1LL);
}

__attribute__((hot)) List_i64* RcCk_value_taken(RcCk* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1335 "src/racecheck.tr"
    if (self->vtaken_ok) {
#line 1335 "src/racecheck.tr"
        return ((List_i64*)_tr_coll_retain(self->vtaken));
    }
#line 1336 "src/racecheck.tr"
    self->vtaken_ok = true;
#line 1337 "src/racecheck.tr"
    { void* _cfn_t6486 = (void*)(_tr_dict_new(64LL)); void* _cfo_t6486 = (void*)(self->fnmap); self->fnmap = (TrMap*)_cfn_t6486; _tr_ar_coll(_cfo_t6486, ({ static const _TrDropDesc _tdd_t6485 = {_TR_DK_DICT, 0, 0}; &_tdd_t6485; })); }
#line 1338 "src/racecheck.tr"
    long long fi = (self->fns->len - 1LL);
#line 1339 "src/racecheck.tr"
    while ((fi >= 0LL)) {
#line 1340 "src/racecheck.tr"
        if ((!((RcFn*)List_ptr_get(self->fns, fi))->is_lib)) {
#line 1340 "src/racecheck.tr"
            ({ __auto_type _ord_t6487 = (((RcFn*)List_ptr_get(self->fns, fi))->name); _tr_dict_set(self->fnmap, _tr_strz(_ord_t6487), fi); });
        }
#line 1341 "src/racecheck.tr"
        fi = (fi - 1LL);
    }
#line 1342 "src/racecheck.tr"
    { void* _cfn_t6489 = (void*)((void*)List_i64_new()); void* _cfo_t6489 = (void*)(self->vtaken); self->vtaken = (List_i64*)_cfn_t6489; _tr_ar_coll(_cfo_t6489, ({ static const _TrDropDesc _tdd_t6488 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6488; })); }
#line 1343 "src/racecheck.tr"
    long long i = 0LL;
#line 1344 "src/racecheck.tr"
    while ((i < self->fns->len)) {
#line 1345 "src/racecheck.tr"
        RcFn* f = ((RcFn*)List_ptr_get(self->fns, i));
#line 1346 "src/racecheck.tr"
        if ((!f->is_lib)) {
#line 1347 "src/racecheck.tr"
            long long j = 0LL;
#line 1348 "src/racecheck.tr"
            while ((j < f->idents->len)) {
#line 1349 "src/racecheck.tr"
                TrStr nm = List_TrStr_get(f->idents, j);
#line 1350 "src/racecheck.tr"
                if (((_tr_dict_contains(self->fnmap, _tr_strz(nm)) && (!_rc_has(f->locals, nm))) && (!_rc_has(f->params, nm)))) {
#line 1351 "src/racecheck.tr"
                    long long ni = ((long long)(uintptr_t)_tr_dict_get(self->fnmap, _tr_strz(nm)));
#line 1352 "src/racecheck.tr"
                    if ((!_rc_idx_has(self->vtaken, ni))) {
#line 1352 "src/racecheck.tr"
                        List_i64_append(self->vtaken, ni);
                    }
                }
#line 1353 "src/racecheck.tr"
                j = (j + 1LL);
                _tr_str_release(nm);
            }
        }
#line 1354 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1355 "src/racecheck.tr"
    long long tj = 0LL;
#line 1356 "src/racecheck.tr"
    while ((tj < self->top_idents->len)) {
#line 1357 "src/racecheck.tr"
        TrStr tn = List_TrStr_get(self->top_idents, tj);
#line 1358 "src/racecheck.tr"
        if (_tr_dict_contains(self->fnmap, _tr_strz(tn))) {
#line 1359 "src/racecheck.tr"
            long long tni = ((long long)(uintptr_t)_tr_dict_get(self->fnmap, _tr_strz(tn)));
#line 1360 "src/racecheck.tr"
            if ((!_rc_idx_has(self->vtaken, tni))) {
#line 1360 "src/racecheck.tr"
                List_i64_append(self->vtaken, tni);
            }
        }
#line 1361 "src/racecheck.tr"
        tj = (tj + 1LL);
        _tr_str_release(tn);
    }
#line 1362 "src/racecheck.tr"
    return ((List_i64*)_tr_coll_retain(self->vtaken));
}

__attribute__((hot)) bool RcCk_has_field(RcCk* self, TrStr cn, TrStr m) {
#line 1366 "src/racecheck.tr"
    long long ci = RcCk_find_class(self, cn);
#line 1367 "src/racecheck.tr"
    if ((ci < 0LL)) {
#line 1367 "src/racecheck.tr"
        return false;
    }
#line 1368 "src/racecheck.tr"
    ClassDef* cls = ((ClassDef*)List_ptr_get(self->classes, ci));
#line 1369 "src/racecheck.tr"
    long long i = 0LL;
#line 1370 "src/racecheck.tr"
    while ((i < cls->fields->len)) {
#line 1371 "src/racecheck.tr"
        if (_tr_str_eqv((((FieldDef*)List_ptr_get(cls->fields, i))->name), (m))) {
#line 1371 "src/racecheck.tr"
            return true;
        }
#line 1372 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1373 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) void RcCk_reach_add(RcCk* self, List_i64* seen, long long ni, TrStr note) {
#line 1376 "src/racecheck.tr"
    if (((ni < 0LL) || _rc_idx_has(seen, ni))) {
#line 1376 "src/racecheck.tr"
        return;
    }
#line 1377 "src/racecheck.tr"
    List_i64_append(seen, ni);
#line 1378 "src/racecheck.tr"
    List_TrStr_append(self->rnote, note);
}

__attribute__((hot)) List_i64* RcCk_reach(RcCk* self, long long ti) {
#line 1384 "src/racecheck.tr"
    List_i64* seeds = (void*)List_i64_new();
#line 1385 "src/racecheck.tr"
    List_i64_append(seeds, ti);
#line 1386 "src/racecheck.tr"
    return RcCk_reach_from(self, seeds, _tr_str_lit_len("", 0LL));
}

__attribute__((hot)) List_i64* RcCk_reach_from(RcCk* self, List_i64* seeds, TrStr note0) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1389 "src/racecheck.tr"
    List_i64* seen = (void*)List_i64_new();
#line 1390 "src/racecheck.tr"
    { void* _cfn_t6491 = (void*)((void*)List_TrStr_new()); void* _cfo_t6491 = (void*)(self->rnote); self->rnote = (List_TrStr*)_cfn_t6491; _tr_ar_coll(_cfo_t6491, ({ static const _TrDropDesc _tdd_t6490 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6490; })); }
#line 1391 "src/racecheck.tr"
    long long si = 0LL;
#line 1392 "src/racecheck.tr"
    while ((si < seeds->len)) {
#line 1393 "src/racecheck.tr"
        RcCk_reach_add(self, seen, List_i64_get(seeds, si), note0);
#line 1394 "src/racecheck.tr"
        si = (si + 1LL);
    }
#line 1395 "src/racecheck.tr"
    long long k = 0LL;
#line 1396 "src/racecheck.tr"
    while ((k < seen->len)) {
#line 1397 "src/racecheck.tr"
        RcFn* f = ({ __auto_type _ord_t6492 = (List_i64_get(seen, k)); __auto_type _wr = (((RcFn*)List_ptr_get(self->fns, _ord_t6492))); _wr; });
#line 1398 "src/racecheck.tr"
        TrStr pnote = List_TrStr_get(self->rnote, k);
#line 1399 "src/racecheck.tr"
        long long ci = 0LL;
#line 1400 "src/racecheck.tr"
        while ((ci < f->calls->len)) {
#line 1401 "src/racecheck.tr"
            ({ TrStr _at_t6493 = (List_TrStr_get(f->calls, ci)); RcCk_reach_add(self, seen, RcCk_fn_index(self, _at_t6493), pnote); _tr_str_release(_at_t6493); });
#line 1402 "src/racecheck.tr"
            ci = (ci + 1LL);
        }
#line 1407 "src/racecheck.tr"
        TrStr vname = _tr_str_lit_len("", 0LL);
#line 1408 "src/racecheck.tr"
        bool has_v = false;
#line 1409 "src/racecheck.tr"
        long long vci = 0LL;
#line 1410 "src/racecheck.tr"
        while ((vci < f->vcalls->len)) {
#line 1411 "src/racecheck.tr"
            TrStr vc = List_TrStr_get(f->vcalls, vci);
#line 1412 "src/racecheck.tr"
            if ((!_rc_has(f->params, vc))) {
#line 1413 "src/racecheck.tr"
                List_i64* vtg = (void*)List_i64_new();
#line 1414 "src/racecheck.tr"
                self->fv_unknown = false;
#line 1415 "src/racecheck.tr"
                TrStr vshown = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (vc))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 1416 "src/racecheck.tr"
                if (_tr_str_eqv((vc), (_tr_str_lit_len("[]", 2LL)))) {
#line 1417 "src/racecheck.tr"
                    vtg = RcCk_fv_targets(self, _tr_str_lit_len("c:", 2LL));
#line 1418 "src/racecheck.tr"
                    TrStr _strtmp_t6494 = _tr_str_lit_len("an element of a collection of functions", 39LL);
                    _tr_str_release(vshown);
                    vshown = _strtmp_t6494;
                } else if (_tr_str_eqv((vc), (_tr_str_lit_len("", 0LL)))) {
#line 1419 "src/racecheck.tr"
                    self->fv_unknown = true;
                } else if (_rc_has(f->locals, vc)) {
#line 1421 "src/racecheck.tr"
                    vtg = RcCk_fn_value_targets_exact(self, f, vc);
#line 1422 "src/racecheck.tr"
                    if ((vtg->len == 0LL)) {
#line 1422 "src/racecheck.tr"
                        self->fv_unknown = true;
                    }
                } else if (_rc_has(self->gnames, vc)) {
#line 1423 "src/racecheck.tr"
                    vtg = ({ TrStr _at_t6495 = (_tr_strx_concatv((_tr_str_lit_len("g:", 2LL)), (vc))); __auto_type _wr = (RcCk_fv_targets(self, _at_t6495)); _tr_str_release(_at_t6495); _wr; });
                } else {
#line 1424 "src/racecheck.tr"
                    self->fv_unknown = true;
                }
#line 1425 "src/racecheck.tr"
                if (self->fv_unknown) {
#line 1426 "src/racecheck.tr"
                    if ((!has_v)) {
#line 1427 "src/racecheck.tr"
                        TrStr _strtmp_t6496 = _tr_str_retain(vc);
                        _tr_str_release(vname);
                        vname = _strtmp_t6496;
#line 1428 "src/racecheck.tr"
                        if (_tr_str_eqv((vc), (_tr_str_lit_len("[]", 2LL)))) {
#line 1428 "src/racecheck.tr"
                            TrStr _strtmp_t6497 = _tr_str_lit_len("", 0LL);
                            _tr_str_release(vname);
                            vname = _strtmp_t6497;
                        }
                    }
#line 1429 "src/racecheck.tr"
                    has_v = true;
                } else {
#line 1431 "src/racecheck.tr"
                    long long vti = 0LL;
#line 1432 "src/racecheck.tr"
                    while ((vti < vtg->len)) {
#line 1433 "src/racecheck.tr"
                        TrStr n4 = _tr_str_retain(pnote);
#line 1434 "src/racecheck.tr"
                        if (_tr_str_eqv((n4), (_tr_str_lit_len("", 0LL)))) {
#line 1434 "src/racecheck.tr"
                            TrStr _strtmp_t6500 = ({ __auto_type _ord_t6499 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (f->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' calls ", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (vshown)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(", which may hold '", 18LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6498 = (List_i64_get(vtg, vti)); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6499); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (((RcFn*)List_ptr_get(self->fns, _ord_t6498))->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
                            _tr_str_release(n4);
                            n4 = _strtmp_t6500;
                        }
#line 1435 "src/racecheck.tr"
                        RcCk_reach_add(self, seen, List_i64_get(vtg, vti), n4);
#line 1436 "src/racecheck.tr"
                        vti = (vti + 1LL);
                        _tr_str_release(n4);
                    }
                }
                List_i64_free(vtg);
                _tr_str_release(vshown);
            }
#line 1437 "src/racecheck.tr"
            vci = (vci + 1LL);
            _tr_str_release(vc);
        }
#line 1438 "src/racecheck.tr"
        long long mci = 0LL;
#line 1439 "src/racecheck.tr"
        while ((mci < f->mcrecv->len)) {
#line 1440 "src/racecheck.tr"
            TrStr rcv = List_TrStr_get(f->mcrecv, mci);
#line 1441 "src/racecheck.tr"
            TrStr rcn = _tr_str_lit_len("", 0LL);
#line 1442 "src/racecheck.tr"
            if (_tr_str_eqv((rcv), (_tr_str_lit_len("self", 4LL)))) {
#line 1443 "src/racecheck.tr"
                long long dot = ({ TrStr _apt_t6501 = _tr_str_retain(f->name); __auto_type _wr = (_rc_dot(_apt_t6501)); _tr_str_release(_apt_t6501); _wr; });
#line 1444 "src/racecheck.tr"
                if ((dot > 0LL)) {
#line 1444 "src/racecheck.tr"
                    TrStr _strtmp_t6502 = _tr_str_slicev((f->name), 0LL, dot);
                    _tr_str_release(rcn);
                    rcn = _strtmp_t6502;
                }
            } else {
#line 1446 "src/racecheck.tr"
                TrStr _strtmp_t6503 = RcCk_lclass(self, f, rcv);
                _tr_str_release(rcn);
                rcn = _strtmp_t6503;
#line 1447 "src/racecheck.tr"
                if (_tr_str_eqv((rcn), (_tr_str_lit_len("", 0LL)))) {
#line 1448 "src/racecheck.tr"
                    long long gj = 0LL;
#line 1449 "src/racecheck.tr"
                    while ((gj < self->gnames->len)) {
#line 1450 "src/racecheck.tr"
                        if (({ TrStr _cmpa_t6504 = (List_TrStr_get(self->gnames, gj)); TrStr _cmpb_t6505 = (rcv); _Bool _cmpr_t6506 = _tr_str_eqv(_cmpa_t6504, _cmpb_t6505); _tr_str_release(_cmpa_t6504); _cmpr_t6506; })) {
#line 1450 "src/racecheck.tr"
                            TrStr _strtmp_t6507 = List_TrStr_get(self->gtn, gj);
                            _tr_str_release(rcn);
                            rcn = _strtmp_t6507;
                        }
#line 1451 "src/racecheck.tr"
                        gj = (gj + 1LL);
                    }
                }
            }
#line 1452 "src/racecheck.tr"
            if ((!_tr_str_eqv((rcn), (_tr_str_lit_len("", 0LL))))) {
#line 1453 "src/racecheck.tr"
                long long mni = ({ TrStr _at_t6508 = (({ TrStr _tr_cl = (_tr_strx_concatv((rcn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cr = (List_TrStr_get(f->mcname, mci)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = (RcCk_fn_index(self, _at_t6508)); _tr_str_release(_at_t6508); _wr; });
#line 1454 "src/racecheck.tr"
                if ((mni >= 0LL)) {
#line 1454 "src/racecheck.tr"
                    RcCk_reach_add(self, seen, mni, pnote);
                } else if (({ TrStr _at_t6509 = (List_TrStr_get(f->mcname, mci)); __auto_type _wr = (RcCk_has_field(self, rcn, _at_t6509)); _tr_str_release(_at_t6509); _wr; })) {
#line 1457 "src/racecheck.tr"
                    self->fv_unknown = false;
#line 1458 "src/racecheck.tr"
                    List_i64* ftg = ({ TrStr _at_t6510 = (({ TrStr _tr_cr = (List_TrStr_get(f->mcname, mci)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("f:", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = (RcCk_fv_targets(self, _at_t6510)); _tr_str_release(_at_t6510); _wr; });
#line 1459 "src/racecheck.tr"
                    if ((self->fv_unknown || (ftg->len == 0LL))) {
#line 1460 "src/racecheck.tr"
                        if ((!has_v)) {
#line 1460 "src/racecheck.tr"
                            TrStr _strtmp_t6511 = ({ TrStr _tr_cl = (_tr_strx_concatv((rcv), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cr = (List_TrStr_get(f->mcname, mci)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
                            _tr_str_release(vname);
                            vname = _strtmp_t6511;
                        }
#line 1461 "src/racecheck.tr"
                        has_v = true;
                    } else {
#line 1463 "src/racecheck.tr"
                        long long fti = 0LL;
#line 1464 "src/racecheck.tr"
                        while ((fti < ftg->len)) {
#line 1465 "src/racecheck.tr"
                            TrStr n5 = _tr_str_retain(pnote);
#line 1466 "src/racecheck.tr"
                            if (_tr_str_eqv((n5), (_tr_str_lit_len("", 0LL)))) {
#line 1466 "src/racecheck.tr"
                                TrStr _strtmp_t6515 = ({ __auto_type _ord_t6512 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (f->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' calls the field '", 19LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (rcv)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6514 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6512); TrStr _tr_cr = (List_TrStr_get(f->mcname, mci)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which may hold '", 19LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6513 = (List_i64_get(ftg, fti)); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6514); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (((RcFn*)List_ptr_get(self->fns, _ord_t6513))->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
                                _tr_str_release(n5);
                                n5 = _strtmp_t6515;
                            }
#line 1467 "src/racecheck.tr"
                            RcCk_reach_add(self, seen, List_i64_get(ftg, fti), n5);
#line 1468 "src/racecheck.tr"
                            fti = (fti + 1LL);
                            _tr_str_release(n5);
                        }
                    }
                }
            }
#line 1469 "src/racecheck.tr"
            mci = (mci + 1LL);
            _tr_str_release(rcv);
            _tr_str_release(rcn);
        }
#line 1471 "src/racecheck.tr"
        long long ii = 0LL;
#line 1472 "src/racecheck.tr"
        while ((ii < f->idents->len)) {
#line 1473 "src/racecheck.tr"
            TrStr nm = List_TrStr_get(f->idents, ii);
#line 1474 "src/racecheck.tr"
            long long ni = RcCk_fn_index(self, nm);
#line 1475 "src/racecheck.tr"
            if ((((ni >= 0LL) && (!_rc_has(f->locals, nm))) && (!_rc_has(f->params, nm)))) {
#line 1476 "src/racecheck.tr"
                TrStr n2 = _tr_str_retain(pnote);
#line 1477 "src/racecheck.tr"
                if (_tr_str_eqv((n2), (_tr_str_lit_len("", 0LL)))) {
#line 1477 "src/racecheck.tr"
                    TrStr _strtmp_t6516 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (f->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' uses the function '", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' as a value, so the thread may call it", 39LL))); _tr_str_release(_tr_cl); _tr_cres; });
                    _tr_str_release(n2);
                    n2 = _strtmp_t6516;
                }
#line 1478 "src/racecheck.tr"
                RcCk_reach_add(self, seen, ni, n2);
                _tr_str_release(n2);
            }
#line 1479 "src/racecheck.tr"
            ii = (ii + 1LL);
            _tr_str_release(nm);
        }
#line 1480 "src/racecheck.tr"
        if (has_v) {
#line 1483 "src/racecheck.tr"
            List_i64* vt = RcCk_value_taken(self);
#line 1484 "src/racecheck.tr"
            long long vi = 0LL;
#line 1485 "src/racecheck.tr"
            while ((vi < vt->len)) {
#line 1486 "src/racecheck.tr"
                TrStr n3 = _tr_str_retain(pnote);
#line 1487 "src/racecheck.tr"
                if (_tr_str_eqv((n3), (_tr_str_lit_len("", 0LL)))) {
#line 1488 "src/racecheck.tr"
                    TrStr shown = _tr_str_retain(vname);
#line 1489 "src/racecheck.tr"
                    if (_tr_str_eqv((shown), (_tr_str_lit_len("", 0LL)))) {
#line 1489 "src/racecheck.tr"
                        TrStr _strtmp_t6517 = _tr_str_lit_len("a computed callee", 17LL);
                        _tr_str_release(shown);
                        shown = _strtmp_t6517;
                    } else {
#line 1490 "src/racecheck.tr"
                        TrStr _strtmp_t6518 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (shown))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
                        _tr_str_release(shown);
                        shown = _strtmp_t6518;
                    }
#line 1491 "src/racecheck.tr"
                    TrStr _strtmp_t6521 = ({ __auto_type _ord_t6520 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (f->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' calls the function value ", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (shown)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(", which may be '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6519 = (List_i64_get(vt, vi)); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6520); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (((RcFn*)List_ptr_get(self->fns, _ord_t6519))->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
                    _tr_str_release(n3);
                    n3 = _strtmp_t6521;
                    _tr_str_release(shown);
                }
#line 1492 "src/racecheck.tr"
                RcCk_reach_add(self, seen, List_i64_get(vt, vi), n3);
#line 1493 "src/racecheck.tr"
                vi = (vi + 1LL);
                _tr_str_release(n3);
            }
        }
#line 1494 "src/racecheck.tr"
        k = (k + 1LL);
        _tr_str_release(pnote);
        _tr_str_release(vname);
    }
#line 1495 "src/racecheck.tr"
    return seen;
}

__attribute__((hot)) void RcCk_analyze_site(RcCk* self, RcFn* f, RcSite* s) {
#line 1499 "src/racecheck.tr"
    if (((!_tr_str_eqv((s->target), (_tr_str_lit_len("", 0LL)))) && ({ __auto_type _ord_t6523 = (f->closures); TrStr _apt_t6522 = _tr_str_retain(s->target); __auto_type _wr = (_rc_has(_ord_t6523, _apt_t6522)); _tr_str_release(_apt_t6522); _wr; }))) {
#line 1500 "src/racecheck.tr"
        ({ __auto_type _ord_t6524 = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-6] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t6525 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6524); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->target)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is a closure value: it captures its surrounding locals by reference into this stack frame, so a spawned thread would race on them and outlive them.\n      FIX: spawn a named `def` and pass the data it needs as arguments (an owned value, a `Shared[T]`, or a `Mutex[T]`/`Atomic[T]` handle).", 289LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t6525); _tr_str_release(_ord_t6525); });
#line 1501 "src/racecheck.tr"
        return;
    }
#line 1502 "src/racecheck.tr"
    if ((!_tr_str_eqv((s->recv), (_tr_str_lit_len("", 0LL))))) {
#line 1503 "src/racecheck.tr"
        RcCk_analyze_method_site(self, f, s);
#line 1504 "src/racecheck.tr"
        return;
    }
#line 1505 "src/racecheck.tr"
    long long ti = ({ TrStr _apt_t6526 = _tr_str_retain(s->target); __auto_type _wr = (RcCk_find_fn(self, _apt_t6526)); _tr_str_release(_apt_t6526); _wr; });
#line 1506 "src/racecheck.tr"
    if ((ti < 0LL)) {
#line 1510 "src/racecheck.tr"
        if ((((!_tr_str_eqv((s->target), (_tr_str_lit_len("", 0LL)))) && (({ __auto_type _ord_t6528 = (f->locals); TrStr _apt_t6527 = _tr_str_retain(s->target); __auto_type _wr = (_rc_has(_ord_t6528, _apt_t6527)); _tr_str_release(_apt_t6527); _wr; }) || ({ __auto_type _ord_t6530 = (self->gnames); TrStr _apt_t6529 = _tr_str_retain(s->target); __auto_type _wr = (_rc_has(_ord_t6530, _apt_t6529)); _tr_str_release(_apt_t6529); _wr; }))) && ({ __auto_type _ord_t6532 = (f->params); TrStr _apt_t6531 = _tr_str_retain(s->target); __auto_type _wr = ((!_rc_has(_ord_t6532, _apt_t6531))); _tr_str_release(_apt_t6531); _wr; }))) {
#line 1511 "src/racecheck.tr"
            self->fv_unknown = false;
#line 1512 "src/racecheck.tr"
            List_i64* vt = (void*)List_i64_new();
#line 1513 "src/racecheck.tr"
            if (({ __auto_type _ord_t6534 = (f->locals); TrStr _apt_t6533 = _tr_str_retain(s->target); __auto_type _wr = (_rc_has(_ord_t6534, _apt_t6533)); _tr_str_release(_apt_t6533); _wr; })) {
#line 1514 "src/racecheck.tr"
                vt = ({ TrStr _apt_t6535 = _tr_str_retain(s->target); __auto_type _wr = (RcCk_fn_value_targets_exact(self, f, _apt_t6535)); _tr_str_release(_apt_t6535); _wr; });
#line 1515 "src/racecheck.tr"
                if ((vt->len == 0LL)) {
#line 1515 "src/racecheck.tr"
                    self->fv_unknown = true;
                }
            } else {
#line 1516 "src/racecheck.tr"
                vt = ({ TrStr _at_t6536 = (_tr_strx_concatv((_tr_str_lit_len("g:", 2LL)), (s->target))); __auto_type _wr = (RcCk_fv_targets(self, _at_t6536)); _tr_str_release(_at_t6536); _wr; });
            }
#line 1517 "src/racecheck.tr"
            if (self->fv_unknown) {
#line 1517 "src/racecheck.tr"
                vt = RcCk_value_taken(self);
            }
#line 1518 "src/racecheck.tr"
            long long vi = 0LL;
#line 1519 "src/racecheck.tr"
            while ((vi < vt->len)) {
#line 1520 "src/racecheck.tr"
                List_i64* one = (void*)List_i64_new();
#line 1521 "src/racecheck.tr"
                List_i64_append(one, List_i64_get(vt, vi));
#line 1522 "src/racecheck.tr"
                ({ __auto_type _ord_t6538 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("the spawned function value '", 28LL)), (s->target))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' may be '", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6537 = (List_i64_get(vt, vi)); TrStr _at_t6539 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6538); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (((RcFn*)List_ptr_get(self->fns, _ord_t6537))->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6540 = (RcCk_reach_from(self, one, _at_t6539)); __auto_type _ord_t6541 = (s->target); RcCk_check_globals_reach(self, f, s, _ord_t6540, _ord_t6541); _tr_str_release(_at_t6539); });
#line 1523 "src/racecheck.tr"
                vi = (vi + 1LL);
            }
            List_i64_free(vt);
        }
#line 1524 "src/racecheck.tr"
        return;
    }
#line 1525 "src/racecheck.tr"
    ({ TrStr _apt_t6542 = _tr_str_retain(s->target); RcCk_check_globals(self, f, s, ti, _apt_t6542); _tr_str_release(_apt_t6542); });
#line 1527 "src/racecheck.tr"
    RcFn* tf = ((RcFn*)List_ptr_get(self->fns, ti));
#line 1528 "src/racecheck.tr"
    long long ai = 0LL;
#line 1529 "src/racecheck.tr"
    while (((ai < s->args->len) && (ai < tf->params->len))) {
#line 1530 "src/racecheck.tr"
        TrStr an = _tr_str_lit_len("", 0LL);
#line 1531 "src/racecheck.tr"
        __auto_type _t6543 = _TR_PTR_DEREF(((Expr*)List_ptr_get(s->args, ai)));
        if (_t6543.tag == Expr_EIdent) {
            __auto_type nn = _t6543.data.EIdent.name;
            TrStr _strtmp_t6544 = _tr_str_retain(nn);
            _tr_str_release(an);
            an = _strtmp_t6544;
        } else if (1) {
            __auto_type _ = _t6543;
            /* pass */
        }
#line 1534 "src/racecheck.tr"
        TrStr ptn = List_TrStr_get(tf->ptypes, ai);
#line 1535 "src/racecheck.tr"
        if ((!_tr_str_eqv((an), (_tr_str_lit_len("", 0LL))))) {
#line 1536 "src/racecheck.tr"
            long long cnt = 0LL;
#line 1537 "src/racecheck.tr"
            long long si = 0LL;
#line 1538 "src/racecheck.tr"
            while ((si < f->sites->len)) {
#line 1539 "src/racecheck.tr"
                long long oa = 0LL;
#line 1540 "src/racecheck.tr"
                while ((oa < ((RcSite*)List_ptr_get(f->sites, si))->args->len)) {
#line 1541 "src/racecheck.tr"
                    __auto_type _t6545 = _TR_PTR_DEREF(((Expr*)List_ptr_get(((RcSite*)List_ptr_get(f->sites, si))->args, oa)));
                    if (_t6545.tag == Expr_EIdent) {
                        __auto_type on = _t6545.data.EIdent.name;
#line 1543 "src/racecheck.tr"
                        if (_tr_str_eqv((on), (an))) {
#line 1543 "src/racecheck.tr"
                            cnt = (cnt + 1LL);
                        }
                    } else if (1) {
                        __auto_type _ = _t6545;
                        /* pass */
                    }
#line 1545 "src/racecheck.tr"
                    oa = (oa + 1LL);
                }
#line 1546 "src/racecheck.tr"
                si = (si + 1LL);
            }
#line 1547 "src/racecheck.tr"
            bool is_sh = (_rc_has(f->shvars, an) || ({ TrStr _cmpa_t6546 = (RcCk_ltype(self, f, an)); TrStr _cmpb_t6547 = (_tr_str_lit_len("Shared", 6LL)); _Bool _cmpr_t6548 = _tr_str_eqv(_cmpa_t6546, _cmpb_t6547); _tr_str_release(_cmpa_t6546); _cmpr_t6548; }));
#line 1548 "src/racecheck.tr"
            if (((is_sh && (!_tr_str_eqv((ptn), (_tr_str_lit_len("Shared", 6LL))))) && (!_tr_str_eqv((ptn), (_tr_str_lit_len("", 0LL)))))) {
#line 1549 "src/racecheck.tr"
                ({ __auto_type _ord_t6549 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-10] '", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (an)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is a `Shared` handle but '", 28LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6550 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6549); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->target)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' declares parameter '", 22LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6551 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6550); TrStr _tr_cr = (List_TrStr_get(tf->params, ai)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (ptn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("': the thread would be handed the shared control block where it expects the object itself (a type confusion).\n      FIX: declare the worker's parameter as `", 156LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t6552 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6551); TrStr _tr_cr = (List_TrStr_get(tf->params, ai)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": Shared[", 9LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (ptn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("]`.", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t6552); _tr_str_release(_ord_t6552); });
#line 1550 "src/racecheck.tr"
                ai = (ai + 1LL);
#line 1551 "src/racecheck.tr"
                _tr_str_release(an);
                _tr_str_release(ptn);
                continue;
            }
#line 1552 "src/racecheck.tr"
            long long dd = RcCk_ldepth_of(self, f, an);
#line 1553 "src/racecheck.tr"
            bool multi = ((((cnt >= 2LL) || is_sh) || _tr_str_eqv((ptn), (_tr_str_lit_len("Shared", 6LL)))) || ((dd >= 0LL) && (s->depth > dd)));
#line 1554 "src/racecheck.tr"
            if (multi) {
#line 1555 "src/racecheck.tr"
                RcCk_check_shared_writes(self, f, s, tf, ai, an);
#line 1556 "src/racecheck.tr"
                if ((is_sh || _tr_str_eqv((ptn), (_tr_str_lit_len("Shared", 6LL))))) {
#line 1556 "src/racecheck.tr"
                    RcCk_check_parent_writes(self, f, s, an);
                }
            }
        } else if (_tr_str_eqv((ptn), (_tr_str_lit_len("Shared", 6LL)))) {
#line 1559 "src/racecheck.tr"
            RcCk_check_shared_writes(self, f, s, tf, ai, _tr_str_lit_len("a shared handle", 15LL));
        }
#line 1560 "src/racecheck.tr"
        ai = (ai + 1LL);
        _tr_str_release(an);
        _tr_str_release(ptn);
    }
}

__attribute__((hot)) void RcCk_analyze_method_site(RcCk* self, RcFn* f, RcSite* s) {
#line 1564 "src/racecheck.tr"
    TrStr cn = ({ TrStr _apt_t6553 = _tr_str_retain(s->recv); __auto_type _wr = (RcCk_lclass(self, f, _apt_t6553)); _tr_str_release(_apt_t6553); _wr; });
#line 1565 "src/racecheck.tr"
    if (_tr_str_eqv((cn), (_tr_str_lit_len("", 0LL)))) {
#line 1565 "src/racecheck.tr"
        _tr_str_release(cn);
        return;
    }
#line 1566 "src/racecheck.tr"
    long long mi = ({ TrStr _at_t6554 = (({ TrStr _tr_cl = (_tr_strx_concatv((cn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->meth)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (RcCk_find_fn(self, _at_t6554)); _tr_str_release(_at_t6554); _wr; });
#line 1567 "src/racecheck.tr"
    if ((mi < 0LL)) {
#line 1567 "src/racecheck.tr"
        _tr_str_release(cn);
        return;
    }
#line 1568 "src/racecheck.tr"
    ({ TrStr _at_t6555 = (({ TrStr _tr_cl = (_tr_strx_concatv((cn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->meth)); _tr_str_release(_tr_cl); _tr_cres; })); RcCk_check_globals(self, f, s, mi, _at_t6555); _tr_str_release(_at_t6555); });
#line 1569 "src/racecheck.tr"
    long long cnt = 0LL;
#line 1570 "src/racecheck.tr"
    long long si = 0LL;
#line 1571 "src/racecheck.tr"
    while ((si < f->sites->len)) {
#line 1572 "src/racecheck.tr"
        if (({ __auto_type _ord_t6556 = (((RcSite*)List_ptr_get(f->sites, si))->recv); __auto_type _wr = (_tr_str_eqv((_ord_t6556), (s->recv))); _wr; })) {
#line 1572 "src/racecheck.tr"
            cnt = (cnt + 1LL);
        }
#line 1573 "src/racecheck.tr"
        si = (si + 1LL);
    }
#line 1574 "src/racecheck.tr"
    bool is_sh = (({ __auto_type _ord_t6558 = (f->shvars); TrStr _apt_t6557 = _tr_str_retain(s->recv); __auto_type _wr = (_rc_has(_ord_t6558, _apt_t6557)); _tr_str_release(_apt_t6557); _wr; }) || ({ TrStr _apt_t6559 = _tr_str_retain(s->recv); __auto_type _wr = (({ TrStr _cmpa_t6560 = (RcCk_ltype(self, f, _apt_t6559)); TrStr _cmpb_t6561 = (_tr_str_lit_len("Shared", 6LL)); _Bool _cmpr_t6562 = _tr_str_eqv(_cmpa_t6560, _cmpb_t6561); _tr_str_release(_cmpa_t6560); _cmpr_t6562; })); _tr_str_release(_apt_t6559); _wr; }));
#line 1575 "src/racecheck.tr"
    long long dd = ({ TrStr _apt_t6563 = _tr_str_retain(s->recv); __auto_type _wr = (RcCk_ldepth_of(self, f, _apt_t6563)); _tr_str_release(_apt_t6563); _wr; });
#line 1576 "src/racecheck.tr"
    if ((!(((cnt >= 2LL) || is_sh) || ((dd >= 0LL) && (s->depth > dd))))) {
#line 1576 "src/racecheck.tr"
        _tr_str_release(cn);
        return;
    }
#line 1577 "src/racecheck.tr"
    RcFn* mf = ((RcFn*)List_ptr_get(self->fns, mi));
#line 1578 "src/racecheck.tr"
    long long k = 0LL;
#line 1579 "src/racecheck.tr"
    while ((k < mf->wroot->len)) {
#line 1580 "src/racecheck.tr"
        if (((({ TrStr _cmpa_t6564 = (List_TrStr_get(mf->wroot, k)); TrStr _cmpb_t6565 = (_tr_str_lit_len("self", 4LL)); _Bool _cmpr_t6566 = _tr_str_eqv(_cmpa_t6564, _cmpb_t6565); _tr_str_release(_cmpa_t6564); _cmpr_t6566; }) && ({ TrStr _cmpa_t6567 = (List_TrStr_get(mf->wprop, k)); TrStr _cmpb_t6568 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t6569 = !_tr_str_eqv(_cmpa_t6567, _cmpb_t6568); _tr_str_release(_cmpa_t6567); _cmpr_t6569; })) && ({ TrStr _at_t6570 = (List_TrStr_get(mf->wprop, k)); __auto_type _wr = (RcCk_field_plain(self, cn, _at_t6570)); _tr_str_release(_at_t6570); _wr; }))) {
#line 1581 "src/racecheck.tr"
            ({ TrStr _ord_t6571 = (List_TrStr_get(mf->wprop, k)); __auto_type _ord_t6572 = (s->recv); RcCk_shared_msg(self, f, s, mf, cn, _ord_t6571, _ord_t6572); _tr_str_release(_ord_t6571); });
#line 1582 "src/racecheck.tr"
            _tr_str_release(cn);
            return;
        }
#line 1583 "src/racecheck.tr"
        k = (k + 1LL);
    }
#line 1584 "src/racecheck.tr"
    if (is_sh) {
#line 1584 "src/racecheck.tr"
        ({ TrStr _apt_t6573 = _tr_str_retain(s->recv); RcCk_check_parent_writes(self, f, s, _apt_t6573); _tr_str_release(_apt_t6573); });
    }
    _tr_str_release(cn);
}

__attribute__((hot)) void RcCk_check_parent_writes(RcCk* self, RcFn* f, RcSite* s, TrStr an) {
#line 1588 "src/racecheck.tr"
    TrStr cn = RcCk_lclass(self, f, an);
#line 1589 "src/racecheck.tr"
    if (_tr_str_eqv((cn), (_tr_str_lit_len("", 0LL)))) {
#line 1589 "src/racecheck.tr"
        _tr_str_release(cn);
        return;
    }
#line 1590 "src/racecheck.tr"
    long long k = 0LL;
#line 1591 "src/racecheck.tr"
    while ((k < f->wroot->len)) {
#line 1592 "src/racecheck.tr"
        if ((((({ TrStr _cmpa_t6574 = (List_TrStr_get(f->wroot, k)); TrStr _cmpb_t6575 = (an); _Bool _cmpr_t6576 = _tr_str_eqv(_cmpa_t6574, _cmpb_t6575); _tr_str_release(_cmpa_t6574); _cmpr_t6576; }) && List_bool_get(f->wafter, k)) && ({ TrStr _cmpa_t6577 = (List_TrStr_get(f->wprop, k)); TrStr _cmpb_t6578 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t6579 = !_tr_str_eqv(_cmpa_t6577, _cmpb_t6578); _tr_str_release(_cmpa_t6577); _cmpr_t6579; })) && ({ TrStr _at_t6580 = (List_TrStr_get(f->wprop, k)); __auto_type _wr = (RcCk_field_plain(self, cn, _at_t6580)); _tr_str_release(_at_t6580); _wr; }))) {
#line 1593 "src/racecheck.tr"
            ({ __auto_type _ord_t6581 = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-8] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6582 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6581); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (f->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' writes the plain field '", 26LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6583 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6582); TrStr _tr_cr = (List_TrStr_get(f->wprop, k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' of '", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (an)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' while a spawned thread holds the same shared object: the two threads race on that field.\n      FIX: make '", 108LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t6584 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6583); TrStr _tr_cr = (List_TrStr_get(f->wprop, k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' an `Atomic[T]` or guard the object with a `Mutex[T]`, or finish the writes before spawning / after the threads are joined.", 124LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t6584); _tr_str_release(_ord_t6584); });
#line 1594 "src/racecheck.tr"
            _tr_str_release(cn);
            return;
        }
#line 1595 "src/racecheck.tr"
        k = (k + 1LL);
    }
    _tr_str_release(cn);
}

__attribute__((hot)) void RcCk_check_globals(RcCk* self, RcFn* f, RcSite* s, long long ti, TrStr label) {
#line 1598 "src/racecheck.tr"
    RcCk_check_globals_reach(self, f, s, RcCk_reach(self, ti), label);
}

__attribute__((hot)) void RcCk_check_globals_reach(RcCk* self, RcFn* f, RcSite* s, List_i64* reach, TrStr label) {
#line 1602 "src/racecheck.tr"
    long long gi = 0LL;
#line 1603 "src/racecheck.tr"
    while ((gi < self->gnames->len)) {
#line 1604 "src/racecheck.tr"
        if ((!List_bool_get(self->gsync, gi))) {
#line 1605 "src/racecheck.tr"
            TrStr g = List_TrStr_get(self->gnames, gi);
#line 1606 "src/racecheck.tr"
            bool wr = false;
#line 1607 "src/racecheck.tr"
            bool rd = false;
#line 1608 "src/racecheck.tr"
            bool called = false;
#line 1609 "src/racecheck.tr"
            bool mwrites = false;
#line 1610 "src/racecheck.tr"
            bool wdirect = false;
#line 1611 "src/racecheck.tr"
            TrStr wnote = _tr_str_lit_len("", 0LL);
#line 1612 "src/racecheck.tr"
            TrStr wfn = _tr_str_lit_len("", 0LL);
#line 1613 "src/racecheck.tr"
            long long ri = 0LL;
#line 1614 "src/racecheck.tr"
            while ((ri < reach->len)) {
#line 1615 "src/racecheck.tr"
                RcFn* rf = ({ __auto_type _ord_t6585 = (List_i64_get(reach, ri)); __auto_type _wr = (((RcFn*)List_ptr_get(self->fns, _ord_t6585))); _wr; });
#line 1616 "src/racecheck.tr"
                long long ti2 = 0LL;
#line 1617 "src/racecheck.tr"
                while ((ti2 < rf->touched->len)) {
#line 1618 "src/racecheck.tr"
                    if (({ TrStr _cmpa_t6586 = (List_TrStr_get(rf->touched, ti2)); TrStr _cmpb_t6587 = (g); _Bool _cmpr_t6588 = _tr_str_eqv(_cmpa_t6586, _cmpb_t6587); _tr_str_release(_cmpa_t6586); _cmpr_t6588; })) {
#line 1619 "src/racecheck.tr"
                        if (List_bool_get(rf->touched_w, ti2)) {
#line 1620 "src/racecheck.tr"
                            wr = true;
#line 1621 "src/racecheck.tr"
                            if (((ri < self->rnote->len) && ({ TrStr _cmpa_t6589 = (List_TrStr_get(self->rnote, ri)); TrStr _cmpb_t6590 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t6591 = !_tr_str_eqv(_cmpa_t6589, _cmpb_t6590); _tr_str_release(_cmpa_t6589); _cmpr_t6591; }))) {
#line 1622 "src/racecheck.tr"
                                if (_tr_str_eqv((wnote), (_tr_str_lit_len("", 0LL)))) {
#line 1623 "src/racecheck.tr"
                                    TrStr _strtmp_t6592 = List_TrStr_get(self->rnote, ri);
                                    _tr_str_release(wnote);
                                    wnote = _strtmp_t6592;
#line 1624 "src/racecheck.tr"
                                    TrStr _strtmp_t6593 = _tr_str_retain(rf->name);
                                    _tr_str_release(wfn);
                                    wfn = _strtmp_t6593;
                                }
                            } else {
#line 1625 "src/racecheck.tr"
                                wdirect = true;
                            }
                        } else {
#line 1626 "src/racecheck.tr"
                            rd = true;
                        }
                    }
#line 1627 "src/racecheck.tr"
                    ti2 = (ti2 + 1LL);
                }
#line 1628 "src/racecheck.tr"
                if (({ TrStr _at_t6594 = (List_TrStr_get(self->gtn, gi)); __auto_type _wr = ((RcCk_find_class(self, _at_t6594) >= 0LL)); _tr_str_release(_at_t6594); _wr; })) {
#line 1630 "src/racecheck.tr"
                    long long mq = 0LL;
#line 1631 "src/racecheck.tr"
                    while ((mq < rf->mcrecv->len)) {
#line 1632 "src/racecheck.tr"
                        if (((({ TrStr _cmpa_t6595 = (List_TrStr_get(rf->mcrecv, mq)); TrStr _cmpb_t6596 = (g); _Bool _cmpr_t6597 = _tr_str_eqv(_cmpa_t6595, _cmpb_t6596); _tr_str_release(_cmpa_t6595); _cmpr_t6597; }) && (!_rc_has(rf->locals, g))) && (!_rc_has(rf->params, g)))) {
#line 1632 "src/racecheck.tr"
                            called = true;
                        }
#line 1633 "src/racecheck.tr"
                        mq = (mq + 1LL);
                    }
#line 1634 "src/racecheck.tr"
                    TrStr pre = ({ TrStr _tr_cl = (List_TrStr_get(self->gtn, gi)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 1635 "src/racecheck.tr"
                    if ((({ __auto_type _ord_t6598 = (_tr_str_lenv((rf->name))); __auto_type _wr = ((_ord_t6598 > _tr_str_lenv((pre)))); _wr; }) && ({ __auto_type _ord_t6599 = (_tr_str_lenv((pre))); __auto_type _wr = (({ TrStr _cmpa_t6600 = (_tr_str_slicev((rf->name), 0LL, _ord_t6599)); TrStr _cmpb_t6601 = (pre); _Bool _cmpr_t6602 = _tr_str_eqv(_cmpa_t6600, _cmpb_t6601); _tr_str_release(_cmpa_t6600); _cmpr_t6602; })); _wr; }))) {
#line 1636 "src/racecheck.tr"
                        long long mk = 0LL;
#line 1637 "src/racecheck.tr"
                        while ((mk < rf->wroot->len)) {
#line 1638 "src/racecheck.tr"
                            if (((({ TrStr _cmpa_t6603 = (List_TrStr_get(rf->wroot, mk)); TrStr _cmpb_t6604 = (_tr_str_lit_len("self", 4LL)); _Bool _cmpr_t6605 = _tr_str_eqv(_cmpa_t6603, _cmpb_t6604); _tr_str_release(_cmpa_t6603); _cmpr_t6605; }) && ({ TrStr _cmpa_t6606 = (List_TrStr_get(rf->wprop, mk)); TrStr _cmpb_t6607 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t6608 = !_tr_str_eqv(_cmpa_t6606, _cmpb_t6607); _tr_str_release(_cmpa_t6606); _cmpr_t6608; })) && ({ TrStr _ord_t6609 = (List_TrStr_get(self->gtn, gi)); TrStr _ord_t6610 = (List_TrStr_get(rf->wprop, mk)); __auto_type _wr = (RcCk_field_plain(self, _ord_t6609, _ord_t6610)); _tr_str_release(_ord_t6609); _tr_str_release(_ord_t6610); _wr; }))) {
#line 1638 "src/racecheck.tr"
                                mwrites = true;
                            }
#line 1639 "src/racecheck.tr"
                            mk = (mk + 1LL);
                        }
                    }
                    _tr_str_release(pre);
                }
#line 1640 "src/racecheck.tr"
                ri = (ri + 1LL);
            }
#line 1641 "src/racecheck.tr"
            if ((called && mwrites)) {
#line 1641 "src/racecheck.tr"
                wr = true;
            }
#line 1642 "src/racecheck.tr"
            if ((rd && (!wr))) {
#line 1643 "src/racecheck.tr"
                long long fi = 0LL;
#line 1644 "src/racecheck.tr"
                while ((fi < self->fns->len)) {
#line 1645 "src/racecheck.tr"
                    RcFn* of = ((RcFn*)List_ptr_get(self->fns, fi));
#line 1646 "src/racecheck.tr"
                    if ((!of->is_lib)) {
#line 1647 "src/racecheck.tr"
                        long long oi = 0LL;
#line 1648 "src/racecheck.tr"
                        while ((oi < of->touched->len)) {
#line 1649 "src/racecheck.tr"
                            if (((({ TrStr _cmpa_t6611 = (List_TrStr_get(of->touched, oi)); TrStr _cmpb_t6612 = (g); _Bool _cmpr_t6613 = _tr_str_eqv(_cmpa_t6611, _cmpb_t6612); _tr_str_release(_cmpa_t6611); _cmpr_t6613; }) && List_bool_get(of->touched_w, oi)) && List_bool_get(of->touched_after, oi))) {
#line 1649 "src/racecheck.tr"
                                wr = true;
                            }
#line 1650 "src/racecheck.tr"
                            oi = (oi + 1LL);
                        }
                    }
#line 1651 "src/racecheck.tr"
                    fi = (fi + 1LL);
                }
            }
#line 1652 "src/racecheck.tr"
            if (((wr && (!wdirect)) && (!_tr_str_eqv((wnote), (_tr_str_lit_len("", 0LL)))))) {
#line 1653 "src/racecheck.tr"
                ({ TrStr _ord_t6614 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-8] the spawned function '", 28LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (label)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' may write the module-level mutable '", 38LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (g)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' through a function value: ", 28LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wnote)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(", and '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wfn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' writes '", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (g)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which is plain data shared by every thread (a data race).\n      FIX: make '", 78LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (g)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' an `Atomic[T]` or a `Mutex[T]`/`RwLock[T]`, or call '", 55LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wfn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' directly instead of through a function value so the race checker can follow it.", 81LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t6614); _tr_str_release(_ord_t6614); });
            } else if (wr) {
#line 1655 "src/racecheck.tr"
                ({ TrStr _ord_t6615 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-8] the spawned function '", 28LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (label)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' uses the module-level mutable '", 33LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (g)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which is plain data shared by every thread: concurrent access is a data race.\n      FIX: make '", 98LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (g)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' an `Atomic[T]` (counters/flags), a `Mutex[T]`/`RwLock[T]` (compound state), or pass the state to the thread explicitly.", 121LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t6615); _tr_str_release(_ord_t6615); });
            } else if (rd) {
#line 1657 "src/racecheck.tr"
                /* pass */
            }
            _tr_str_release(g);
            _tr_str_release(wnote);
            _tr_str_release(wfn);
        }
#line 1658 "src/racecheck.tr"
        gi = (gi + 1LL);
    }
}

__attribute__((hot)) TrStr RcCk_param_write_prop(RcCk* self, long long fi, TrStr pname, TrStr cn, long long depth) {
#line 1663 "src/racecheck.tr"
    RcFn* tf = ((RcFn*)List_ptr_get(self->fns, fi));
#line 1664 "src/racecheck.tr"
    long long wi = 0LL;
#line 1665 "src/racecheck.tr"
    while ((wi < tf->wroot->len)) {
#line 1666 "src/racecheck.tr"
        if (((({ TrStr _cmpa_t6616 = (List_TrStr_get(tf->wroot, wi)); TrStr _cmpb_t6617 = (pname); _Bool _cmpr_t6618 = _tr_str_eqv(_cmpa_t6616, _cmpb_t6617); _tr_str_release(_cmpa_t6616); _cmpr_t6618; }) && ({ TrStr _cmpa_t6619 = (List_TrStr_get(tf->wprop, wi)); TrStr _cmpb_t6620 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t6621 = !_tr_str_eqv(_cmpa_t6619, _cmpb_t6620); _tr_str_release(_cmpa_t6619); _cmpr_t6621; })) && ({ TrStr _at_t6622 = (List_TrStr_get(tf->wprop, wi)); __auto_type _wr = (RcCk_field_plain(self, cn, _at_t6622)); _tr_str_release(_at_t6622); _wr; }))) {
#line 1666 "src/racecheck.tr"
            TrStr _trret865 = List_TrStr_get(tf->wprop, wi);
            return _trret865;
        }
#line 1667 "src/racecheck.tr"
        wi = (wi + 1LL);
    }
#line 1668 "src/racecheck.tr"
    long long mi = 0LL;
#line 1669 "src/racecheck.tr"
    while ((mi < tf->mcrecv->len)) {
#line 1670 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6623 = (List_TrStr_get(tf->mcrecv, mi)); TrStr _cmpb_t6624 = (pname); _Bool _cmpr_t6625 = _tr_str_eqv(_cmpa_t6623, _cmpb_t6624); _tr_str_release(_cmpa_t6623); _cmpr_t6625; })) {
#line 1671 "src/racecheck.tr"
            long long mf = ({ TrStr _at_t6626 = (({ TrStr _tr_cl = (_tr_strx_concatv((cn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cr = (List_TrStr_get(tf->mcname, mi)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = (RcCk_find_fn(self, _at_t6626)); _tr_str_release(_at_t6626); _wr; });
#line 1672 "src/racecheck.tr"
            if ((mf >= 0LL)) {
#line 1673 "src/racecheck.tr"
                RcFn* mfn = ((RcFn*)List_ptr_get(self->fns, mf));
#line 1674 "src/racecheck.tr"
                long long k = 0LL;
#line 1675 "src/racecheck.tr"
                while ((k < mfn->wroot->len)) {
#line 1676 "src/racecheck.tr"
                    if (((({ TrStr _cmpa_t6627 = (List_TrStr_get(mfn->wroot, k)); TrStr _cmpb_t6628 = (_tr_str_lit_len("self", 4LL)); _Bool _cmpr_t6629 = _tr_str_eqv(_cmpa_t6627, _cmpb_t6628); _tr_str_release(_cmpa_t6627); _cmpr_t6629; }) && ({ TrStr _cmpa_t6630 = (List_TrStr_get(mfn->wprop, k)); TrStr _cmpb_t6631 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t6632 = !_tr_str_eqv(_cmpa_t6630, _cmpb_t6631); _tr_str_release(_cmpa_t6630); _cmpr_t6632; })) && ({ TrStr _at_t6633 = (List_TrStr_get(mfn->wprop, k)); __auto_type _wr = (RcCk_field_plain(self, cn, _at_t6633)); _tr_str_release(_at_t6633); _wr; }))) {
#line 1676 "src/racecheck.tr"
                        TrStr _trret866 = List_TrStr_get(mfn->wprop, k);
                        return _trret866;
                    }
#line 1677 "src/racecheck.tr"
                    k = (k + 1LL);
                }
            }
        }
#line 1678 "src/racecheck.tr"
        mi = (mi + 1LL);
    }
#line 1679 "src/racecheck.tr"
    if ((depth < 4LL)) {
#line 1680 "src/racecheck.tr"
        long long ci = 0LL;
#line 1681 "src/racecheck.tr"
        while ((ci < tf->ca_fn->len)) {
#line 1682 "src/racecheck.tr"
            if (({ TrStr _cmpa_t6634 = (List_TrStr_get(tf->ca_name, ci)); TrStr _cmpb_t6635 = (pname); _Bool _cmpr_t6636 = _tr_str_eqv(_cmpa_t6634, _cmpb_t6635); _tr_str_release(_cmpa_t6634); _cmpr_t6636; })) {
#line 1683 "src/racecheck.tr"
                long long ni = ({ TrStr _at_t6637 = (List_TrStr_get(tf->ca_fn, ci)); __auto_type _wr = (RcCk_find_fn(self, _at_t6637)); _tr_str_release(_at_t6637); _wr; });
#line 1684 "src/racecheck.tr"
                if (((ni >= 0LL) && ({ __auto_type _ord_t6638 = (List_i64_get(tf->ca_idx, ci)); __auto_type _wr = ((_ord_t6638 < ((RcFn*)List_ptr_get(self->fns, ni))->params->len)); _wr; }))) {
#line 1685 "src/racecheck.tr"
                    TrStr r = ({ __auto_type _ord_t6639 = (List_i64_get(tf->ca_idx, ci)); TrStr _at_t6640 = (List_TrStr_get(((RcFn*)List_ptr_get(self->fns, ni))->params, _ord_t6639)); __auto_type _wr = (RcCk_param_write_prop(self, ni, _at_t6640, cn, (depth + 1LL))); _tr_str_release(_at_t6640); _wr; });
#line 1686 "src/racecheck.tr"
                    if ((!_tr_str_eqv((r), (_tr_str_lit_len("", 0LL))))) {
#line 1686 "src/racecheck.tr"
                        TrStr _trret867 = _tr_str_retain(r);
                        _tr_str_release(r);
                        return _trret867;
                    }
                    _tr_str_release(r);
                }
            }
#line 1687 "src/racecheck.tr"
            ci = (ci + 1LL);
        }
    }
#line 1688 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) void RcCk_check_shared_writes(RcCk* self, RcFn* f, RcSite* s, RcFn* tf, long long ai, TrStr an) {
#line 1691 "src/racecheck.tr"
    TrStr pn = List_TrStr_get(tf->params, ai);
#line 1692 "src/racecheck.tr"
    TrStr cn = List_TrStr_get(tf->ptypes, ai);
#line 1693 "src/racecheck.tr"
    if (_tr_str_eqv((cn), (_tr_str_lit_len("Shared", 6LL)))) {
#line 1693 "src/racecheck.tr"
        TrStr _strtmp_t6641 = List_TrStr_get(tf->pinner, ai);
        _tr_str_release(cn);
        cn = _strtmp_t6641;
    }
#line 1694 "src/racecheck.tr"
    if (_tr_str_eqv((cn), (_tr_str_lit_len("", 0LL)))) {
#line 1695 "src/racecheck.tr"
        _tr_str_release(pn);
        _tr_str_release(cn);
        return;
    }
#line 1696 "src/racecheck.tr"
    long long ti = ({ TrStr _apt_t6642 = _tr_str_retain(s->target); __auto_type _wr = (RcCk_find_fn(self, _apt_t6642)); _tr_str_release(_apt_t6642); _wr; });
#line 1697 "src/racecheck.tr"
    if ((ti < 0LL)) {
#line 1697 "src/racecheck.tr"
        _tr_str_release(pn);
        _tr_str_release(cn);
        return;
    }
#line 1698 "src/racecheck.tr"
    TrStr pr = RcCk_param_write_prop(self, ti, pn, cn, 0LL);
#line 1699 "src/racecheck.tr"
    if ((!_tr_str_eqv((pr), (_tr_str_lit_len("", 0LL))))) {
#line 1699 "src/racecheck.tr"
        RcCk_shared_msg(self, f, s, tf, cn, pr, an);
    }
    _tr_str_release(pn);
    _tr_str_release(cn);
    _tr_str_release(pr);
}

__attribute__((hot)) void RcCk_shared_msg(RcCk* self, RcFn* f, RcSite* s, RcFn* tf, TrStr cn, TrStr prop, TrStr an) {
#line 1702 "src/racecheck.tr"
    ({ __auto_type _ord_t6643 = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-8] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t6644 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6643); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->target)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' mutates the plain field '", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (prop)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' of '", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (an)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which is shared by several threads: `Shared[T]` only makes the reference COUNT atomic, not the fields, so the concurrent writes race.\n      FIX: make '", 154LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (prop)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' an `Atomic[T]` (or guard the whole object with `Mutex[", 56LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("]`), or give each thread its own value.", 39LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t6644); _tr_str_release(_ord_t6644); });
}

__attribute__((hot)) void RcCk_fv_note(RcCk* self, TrStr key, Expr* v) {
#line 1709 "src/racecheck.tr"
    TrStr val = _tr_str_lit_len("?", 1LL);
#line 1710 "src/racecheck.tr"
    if ((!_rc_nul(v))) {
#line 1711 "src/racecheck.tr"
        __auto_type _t6645 = _TR_PTR_DEREF(v);
        if (_t6645.tag == Expr_EIdent) {
            __auto_type n = _t6645.data.EIdent.name;
#line 1713 "src/racecheck.tr"
            TrStr _strtmp_t6646 = _tr_str_retain(n);
            _tr_str_release(val);
            val = _strtmp_t6646;
#line 1714 "src/racecheck.tr"
            long long pi = 0LL;
#line 1715 "src/racecheck.tr"
            while ((pi < self->cur->params->len)) {
#line 1716 "src/racecheck.tr"
                if (({ TrStr _cmpa_t6647 = (List_TrStr_get(self->cur->params, pi)); TrStr _cmpb_t6648 = (n); _Bool _cmpr_t6649 = _tr_str_eqv(_cmpa_t6647, _cmpb_t6648); _tr_str_release(_cmpa_t6647); _cmpr_t6649; })) {
#line 1716 "src/racecheck.tr"
                    TrStr _strtmp_t6651 = ({ __auto_type _ord_t6650 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("@P:", 3LL)), (self->cur->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("#", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t6650); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pi)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                    _tr_str_release(val);
                    val = _strtmp_t6651;
                }
#line 1717 "src/racecheck.tr"
                pi = (pi + 1LL);
            }
#line 1718 "src/racecheck.tr"
            if ((_tr_str_eqv((val), (n)) && _rc_has(self->cur->locals, n))) {
#line 1718 "src/racecheck.tr"
                TrStr _strtmp_t6652 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("@L:", 3LL)), (self->cur->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (n)); _tr_str_release(_tr_cl); _tr_cres; });
                _tr_str_release(val);
                val = _strtmp_t6652;
            }
        } else if (_t6645.tag == Expr_ELitNone) {
            TrStr _strtmp_t6653 = _tr_str_lit_len("", 0LL);
            _tr_str_release(val);
            val = _strtmp_t6653;
        } else if (1) {
            __auto_type _ = _t6645;
            /* pass */
        }
    }
#line 1721 "src/racecheck.tr"
    if (_tr_str_eqv((val), (_tr_str_lit_len("", 0LL)))) {
#line 1721 "src/racecheck.tr"
        _tr_str_release(val);
        return;
    }
#line 1722 "src/racecheck.tr"
    List_TrStr_append(self->fvs_key, key);
#line 1723 "src/racecheck.tr"
    List_TrStr_append(self->fvs_val, val);
    _tr_str_release(val);
}

__attribute__((hot)) void RcCk_fv_note_ident(RcCk* self, TrStr key, Expr* v) {
#line 1727 "src/racecheck.tr"
    if (_rc_nul(v)) {
#line 1727 "src/racecheck.tr"
        return;
    }
#line 1728 "src/racecheck.tr"
    __auto_type _t6654 = _TR_PTR_DEREF(v);
    if (_t6654.tag == Expr_EIdent) {
        __auto_type _ = _t6654.data.EIdent.name;
        RcCk_fv_note(self, key, v);
    } else if (_t6654.tag == Expr_EClosure) {
#line 1731 "src/racecheck.tr"
        List_TrStr_append(self->fvs_key, key);
#line 1732 "src/racecheck.tr"
        List_TrStr_append(self->fvs_val, _tr_str_lit_len("?", 1LL));
    } else if (1) {
        __auto_type _ = _t6654;
        /* pass */
    }
}

__attribute__((hot)) void RcCk_fv_resolve(RcCk* self, TrStr val, List_i64* out, long long depth) {
#line 1736 "src/racecheck.tr"
    if (((depth > 6LL) || _tr_str_eqv((val), (_tr_str_lit_len("?", 1LL))))) {
#line 1737 "src/racecheck.tr"
        self->fv_unknown = true;
#line 1738 "src/racecheck.tr"
        return;
    }
#line 1739 "src/racecheck.tr"
    if (_tr_str_starts_withv((val), (_tr_str_lit_len("@L:", 3LL)))) {
#line 1741 "src/racecheck.tr"
        TrStr rest0 = _tr_str_slicev((val), 3LL, _tr_str_lenv((val)));
#line 1742 "src/racecheck.tr"
        long long cpos = (0LL - 1LL);
#line 1743 "src/racecheck.tr"
        long long ci0 = 0LL;
#line 1744 "src/racecheck.tr"
        while ((ci0 < _tr_str_lenv((rest0)))) {
#line 1745 "src/racecheck.tr"
            if (({ TrStr _cmpa_t6655 = (_tr_str_slicev((rest0), ci0, (ci0 + 1LL))); TrStr _cmpb_t6656 = (_tr_str_lit_len(":", 1LL)); _Bool _cmpr_t6657 = _tr_str_eqv(_cmpa_t6655, _cmpb_t6656); _tr_str_release(_cmpa_t6655); _cmpr_t6657; })) {
#line 1745 "src/racecheck.tr"
                cpos = ci0;
            }
#line 1746 "src/racecheck.tr"
            ci0 = (ci0 + 1LL);
        }
#line 1747 "src/racecheck.tr"
        long long lfi = (0LL - 1LL);
#line 1748 "src/racecheck.tr"
        if ((cpos > 0LL)) {
#line 1748 "src/racecheck.tr"
            lfi = ({ TrStr _at_t6658 = (_tr_str_slicev((rest0), 0LL, cpos)); __auto_type _wr = (RcCk_find_fn(self, _at_t6658)); _tr_str_release(_at_t6658); _wr; });
        }
#line 1749 "src/racecheck.tr"
        if ((lfi < 0LL)) {
#line 1750 "src/racecheck.tr"
            self->fv_unknown = true;
#line 1751 "src/racecheck.tr"
            _tr_str_release(rest0);
            return;
        }
#line 1752 "src/racecheck.tr"
        List_i64* lt0 = ({ __auto_type _ord_t6659 = (((RcFn*)List_ptr_get(self->fns, lfi))); TrStr _ord_t6660 = (_tr_str_slicev((rest0), (cpos + 1LL), _tr_str_lenv((rest0)))); __auto_type _wr = (RcCk_fn_value_targets_exact(self, _ord_t6659, _ord_t6660)); _tr_str_release(_ord_t6660); _wr; });
#line 1753 "src/racecheck.tr"
        if ((lt0->len == 0LL)) {
#line 1753 "src/racecheck.tr"
            self->fv_unknown = true;
        }
#line 1754 "src/racecheck.tr"
        long long l0 = 0LL;
#line 1755 "src/racecheck.tr"
        while ((l0 < lt0->len)) {
#line 1756 "src/racecheck.tr"
            if ((!_rc_idx_has(out, List_i64_get(lt0, l0)))) {
#line 1756 "src/racecheck.tr"
                List_i64_append(out, List_i64_get(lt0, l0));
            }
#line 1757 "src/racecheck.tr"
            l0 = (l0 + 1LL);
        }
#line 1758 "src/racecheck.tr"
        _tr_str_release(rest0);
        return;
    }
#line 1759 "src/racecheck.tr"
    if (_tr_str_starts_withv((val), (_tr_str_lit_len("@P:", 3LL)))) {
#line 1761 "src/racecheck.tr"
        TrStr rest = _tr_str_slicev((val), 3LL, _tr_str_lenv((val)));
#line 1762 "src/racecheck.tr"
        long long hpos = (0LL - 1LL);
#line 1763 "src/racecheck.tr"
        long long hi = 0LL;
#line 1764 "src/racecheck.tr"
        while ((hi < _tr_str_lenv((rest)))) {
#line 1765 "src/racecheck.tr"
            if (({ TrStr _cmpa_t6661 = (_tr_str_slicev((rest), hi, (hi + 1LL))); TrStr _cmpb_t6662 = (_tr_str_lit_len("#", 1LL)); _Bool _cmpr_t6663 = _tr_str_eqv(_cmpa_t6661, _cmpb_t6662); _tr_str_release(_cmpa_t6661); _cmpr_t6663; })) {
#line 1765 "src/racecheck.tr"
                hpos = hi;
            }
#line 1766 "src/racecheck.tr"
            hi = (hi + 1LL);
        }
#line 1767 "src/racecheck.tr"
        if ((hpos < 0LL)) {
#line 1768 "src/racecheck.tr"
            self->fv_unknown = true;
#line 1769 "src/racecheck.tr"
            _tr_str_release(rest);
            return;
        }
#line 1770 "src/racecheck.tr"
        TrStr fname = _tr_str_slicev((rest), 0LL, hpos);
#line 1771 "src/racecheck.tr"
        long long pidx = _tr_str_to_int(_tr_strz(_tr_str_slicev((rest), (hpos + 1LL), _tr_str_lenv((rest)))));
#line 1772 "src/racecheck.tr"
        bool found = false;
#line 1773 "src/racecheck.tr"
        long long mdot = _rc_dot(fname);
#line 1774 "src/racecheck.tr"
        if ((mdot > 0LL)) {
#line 1776 "src/racecheck.tr"
            TrStr mcls = _tr_str_slicev((fname), 0LL, mdot);
#line 1777 "src/racecheck.tr"
            TrStr mmeth = _tr_str_slicev((fname), (mdot + 1LL), _tr_str_lenv((fname)));
#line 1778 "src/racecheck.tr"
            long long moff = 0LL;
#line 1779 "src/racecheck.tr"
            long long mfi = RcCk_find_fn(self, fname);
#line 1780 "src/racecheck.tr"
            if ((((mfi >= 0LL) && (((RcFn*)List_ptr_get(self->fns, mfi))->params->len > 0LL)) && ({ TrStr _cmpa_t6664 = (List_TrStr_get(((RcFn*)List_ptr_get(self->fns, mfi))->params, 0LL)); TrStr _cmpb_t6665 = (_tr_str_lit_len("self", 4LL)); _Bool _cmpr_t6666 = _tr_str_eqv(_cmpa_t6664, _cmpb_t6665); _tr_str_release(_cmpa_t6664); _cmpr_t6666; }))) {
#line 1780 "src/racecheck.tr"
                moff = 1LL;
            }
#line 1781 "src/racecheck.tr"
            long long mg = 0LL;
#line 1782 "src/racecheck.tr"
            while ((mg < self->fns->len)) {
#line 1783 "src/racecheck.tr"
                RcFn* g2 = ((RcFn*)List_ptr_get(self->fns, mg));
#line 1784 "src/racecheck.tr"
                long long mk = 0LL;
#line 1785 "src/racecheck.tr"
                while ((mk < g2->mca_m->len)) {
#line 1786 "src/racecheck.tr"
                    if ((({ TrStr _cmpa_t6667 = (List_TrStr_get(g2->mca_m, mk)); TrStr _cmpb_t6668 = (mmeth); _Bool _cmpr_t6669 = _tr_str_eqv(_cmpa_t6667, _cmpb_t6668); _tr_str_release(_cmpa_t6667); _cmpr_t6669; }) && ((List_i64_get(g2->mca_idx, mk) + moff) == pidx))) {
#line 1787 "src/racecheck.tr"
                        TrStr mr = List_TrStr_get(g2->mca_recv, mk);
#line 1788 "src/racecheck.tr"
                        TrStr mrc = _tr_str_retain(mr);
#line 1789 "src/racecheck.tr"
                        if (_tr_str_eqv((mr), (_tr_str_lit_len("self", 4LL)))) {
#line 1790 "src/racecheck.tr"
                            long long sd = ({ TrStr _apt_t6670 = _tr_str_retain(g2->name); __auto_type _wr = (_rc_dot(_apt_t6670)); _tr_str_release(_apt_t6670); _wr; });
#line 1791 "src/racecheck.tr"
                            if ((sd > 0LL)) {
#line 1791 "src/racecheck.tr"
                                TrStr _strtmp_t6671 = _tr_str_slicev((g2->name), 0LL, sd);
                                _tr_str_release(mrc);
                                mrc = _strtmp_t6671;
                            }
                        } else if ((RcCk_find_class(self, mr) < 0LL)) {
#line 1792 "src/racecheck.tr"
                            TrStr _strtmp_t6672 = RcCk_lclass(self, g2, mr);
                            _tr_str_release(mrc);
                            mrc = _strtmp_t6672;
                        }
#line 1793 "src/racecheck.tr"
                        if (_tr_str_eqv((mrc), (mcls))) {
#line 1794 "src/racecheck.tr"
                            found = true;
#line 1795 "src/racecheck.tr"
                            ({ TrStr _at_t6673 = (List_TrStr_get(g2->mca_name, mk)); RcCk_fv_resolve_arg(self, g2, _at_t6673, out, depth); _tr_str_release(_at_t6673); });
                        }
                        _tr_str_release(mr);
                        _tr_str_release(mrc);
                    }
#line 1796 "src/racecheck.tr"
                    mk = (mk + 1LL);
                }
#line 1797 "src/racecheck.tr"
                mg = (mg + 1LL);
            }
#line 1798 "src/racecheck.tr"
            if ((!found)) {
#line 1798 "src/racecheck.tr"
                self->fv_unknown = true;
            }
#line 1799 "src/racecheck.tr"
            _tr_str_release(rest);
            _tr_str_release(fname);
            _tr_str_release(mcls);
            _tr_str_release(mmeth);
            return;
        }
#line 1800 "src/racecheck.tr"
        long long gi = 0LL;
#line 1801 "src/racecheck.tr"
        while ((gi < self->fns->len)) {
#line 1802 "src/racecheck.tr"
            RcFn* g = ((RcFn*)List_ptr_get(self->fns, gi));
#line 1803 "src/racecheck.tr"
            long long ci = 0LL;
#line 1804 "src/racecheck.tr"
            while ((ci < g->ca_fn->len)) {
#line 1805 "src/racecheck.tr"
                if ((({ TrStr _cmpa_t6674 = (List_TrStr_get(g->ca_fn, ci)); TrStr _cmpb_t6675 = (fname); _Bool _cmpr_t6676 = _tr_str_eqv(_cmpa_t6674, _cmpb_t6675); _tr_str_release(_cmpa_t6674); _cmpr_t6676; }) && (List_i64_get(g->ca_idx, ci) == pidx))) {
#line 1806 "src/racecheck.tr"
                    found = true;
#line 1807 "src/racecheck.tr"
                    ({ TrStr _at_t6677 = (List_TrStr_get(g->ca_name, ci)); RcCk_fv_resolve_arg(self, g, _at_t6677, out, depth); _tr_str_release(_at_t6677); });
                }
#line 1808 "src/racecheck.tr"
                ci = (ci + 1LL);
            }
#line 1809 "src/racecheck.tr"
            gi = (gi + 1LL);
        }
#line 1810 "src/racecheck.tr"
        if ((!found)) {
#line 1810 "src/racecheck.tr"
            self->fv_unknown = true;
        }
#line 1811 "src/racecheck.tr"
        _tr_str_release(rest);
        _tr_str_release(fname);
        return;
    }
#line 1812 "src/racecheck.tr"
    long long fi = RcCk_fn_index(self, val);
#line 1813 "src/racecheck.tr"
    if ((fi >= 0LL)) {
#line 1814 "src/racecheck.tr"
        if ((!_rc_idx_has(out, fi))) {
#line 1814 "src/racecheck.tr"
            List_i64_append(out, fi);
        }
#line 1815 "src/racecheck.tr"
        return;
    }
#line 1816 "src/racecheck.tr"
    if (_rc_has(self->gnames, val)) {
#line 1818 "src/racecheck.tr"
        TrStr gk = _tr_strx_concatv((_tr_str_lit_len("g:", 2LL)), (val));
#line 1819 "src/racecheck.tr"
        long long i2 = 0LL;
#line 1820 "src/racecheck.tr"
        while ((i2 < self->fvs_key->len)) {
#line 1821 "src/racecheck.tr"
            if (({ TrStr _cmpa_t6678 = (List_TrStr_get(self->fvs_key, i2)); TrStr _cmpb_t6679 = (gk); _Bool _cmpr_t6680 = _tr_str_eqv(_cmpa_t6678, _cmpb_t6679); _tr_str_release(_cmpa_t6678); _cmpr_t6680; })) {
#line 1821 "src/racecheck.tr"
                ({ TrStr _at_t6681 = (List_TrStr_get(self->fvs_val, i2)); RcCk_fv_resolve(self, _at_t6681, out, (depth + 1LL)); _tr_str_release(_at_t6681); });
            }
#line 1822 "src/racecheck.tr"
            i2 = (i2 + 1LL);
        }
        _tr_str_release(gk);
    }
}

__attribute__((hot)) void RcCk_fv_resolve_arg(RcCk* self, RcFn* g, TrStr an, List_i64* out, long long depth) {
#line 1827 "src/racecheck.tr"
    if (_tr_str_eqv((an), (_tr_str_lit_len("<lambda>", 8LL)))) {
#line 1828 "src/racecheck.tr"
        self->fv_unknown = true;
    } else if (_rc_has(g->params, an)) {
#line 1830 "src/racecheck.tr"
        long long gpi = 0LL;
#line 1831 "src/racecheck.tr"
        while ((gpi < g->params->len)) {
#line 1832 "src/racecheck.tr"
            if (({ TrStr _cmpa_t6682 = (List_TrStr_get(g->params, gpi)); TrStr _cmpb_t6683 = (an); _Bool _cmpr_t6684 = _tr_str_eqv(_cmpa_t6682, _cmpb_t6683); _tr_str_release(_cmpa_t6682); _cmpr_t6684; })) {
#line 1832 "src/racecheck.tr"
                ({ __auto_type _ord_t6685 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("@P:", 3LL)), (g->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("#", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t6686 = (({ TrStr _tr_cl = (_ord_t6685); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(gpi)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); RcCk_fv_resolve(self, _at_t6686, out, (depth + 1LL)); _tr_str_release(_at_t6686); });
            }
#line 1833 "src/racecheck.tr"
            gpi = (gpi + 1LL);
        }
    } else if (_rc_has(g->locals, an)) {
#line 1835 "src/racecheck.tr"
        List_i64* lt = RcCk_fn_value_targets_exact(self, g, an);
#line 1836 "src/racecheck.tr"
        if ((lt->len == 0LL)) {
#line 1836 "src/racecheck.tr"
            self->fv_unknown = true;
        }
#line 1837 "src/racecheck.tr"
        long long li = 0LL;
#line 1838 "src/racecheck.tr"
        while ((li < lt->len)) {
#line 1839 "src/racecheck.tr"
            if ((!_rc_idx_has(out, List_i64_get(lt, li)))) {
#line 1839 "src/racecheck.tr"
                List_i64_append(out, List_i64_get(lt, li));
            }
#line 1840 "src/racecheck.tr"
            li = (li + 1LL);
        }
    } else {
#line 1842 "src/racecheck.tr"
        long long ni = RcCk_fn_index(self, an);
#line 1843 "src/racecheck.tr"
        if (((ni >= 0LL) && (!_rc_idx_has(out, ni)))) {
#line 1843 "src/racecheck.tr"
            List_i64_append(out, ni);
        }
    }
}

__attribute__((hot)) List_i64* RcCk_fv_targets(RcCk* self, TrStr key) {
#line 1846 "src/racecheck.tr"
    List_i64* out = (void*)List_i64_new();
#line 1847 "src/racecheck.tr"
    long long i = 0LL;
#line 1848 "src/racecheck.tr"
    while ((i < self->fvs_key->len)) {
#line 1849 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6687 = (List_TrStr_get(self->fvs_key, i)); TrStr _cmpb_t6688 = (key); _Bool _cmpr_t6689 = _tr_str_eqv(_cmpa_t6687, _cmpb_t6688); _tr_str_release(_cmpa_t6687); _cmpr_t6689; })) {
#line 1849 "src/racecheck.tr"
            ({ TrStr _at_t6690 = (List_TrStr_get(self->fvs_val, i)); RcCk_fv_resolve(self, _at_t6690, out, 0LL); _tr_str_release(_at_t6690); });
        }
#line 1850 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1851 "src/racecheck.tr"
    return out;
}

__attribute__((hot)) List_i64* RcCk_fn_value_targets_exact(RcCk* self, RcFn* f, TrStr n) {
#line 1855 "src/racecheck.tr"
    List_i64* out = (void*)List_i64_new();
#line 1856 "src/racecheck.tr"
    long long bi = 0LL;
#line 1857 "src/racecheck.tr"
    while ((bi < f->fvb_name->len)) {
#line 1858 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6691 = (List_TrStr_get(f->fvb_name, bi)); TrStr _cmpb_t6692 = (n); _Bool _cmpr_t6693 = _tr_str_eqv(_cmpa_t6691, _cmpb_t6692); _tr_str_release(_cmpa_t6691); _cmpr_t6693; })) {
#line 1859 "src/racecheck.tr"
            long long bvi = ({ TrStr _at_t6694 = (List_TrStr_get(f->fvb_val, bi)); __auto_type _wr = (RcCk_fn_index(self, _at_t6694)); _tr_str_release(_at_t6694); _wr; });
#line 1860 "src/racecheck.tr"
            if ((bvi < 0LL)) {
#line 1860 "src/racecheck.tr"
                if (out) { _tr_free(out->data); _tr_free(out); }
                return (void*)List_i64_new();
            }
#line 1861 "src/racecheck.tr"
            if ((!_rc_idx_has(out, bvi))) {
#line 1861 "src/racecheck.tr"
                List_i64_append(out, bvi);
            }
        }
#line 1862 "src/racecheck.tr"
        bi = (bi + 1LL);
    }
#line 1863 "src/racecheck.tr"
    return out;
}

__attribute__((hot)) TrStr RcCk_tp_key(RcCk* self, long long fi, long long idx) {
#line 1873 "src/racecheck.tr"
    return ({ __auto_type _ord_t6695 = (({ TrStr _tr_cl = (_tr_str_wrap(_tr_int_to_str((long long)(fi)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("#", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t6695); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(idx)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
}

__attribute__((hot)) bool RcCk_tp_mark(RcCk* self, long long fi, TrStr pname) {
#line 1876 "src/racecheck.tr"
    RcFn* f = ((RcFn*)List_ptr_get(self->fns, fi));
#line 1877 "src/racecheck.tr"
    long long pi = 0LL;
#line 1878 "src/racecheck.tr"
    while ((pi < f->params->len)) {
#line 1879 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6696 = (List_TrStr_get(f->params, pi)); TrStr _cmpb_t6697 = (pname); _Bool _cmpr_t6698 = _tr_str_eqv(_cmpa_t6696, _cmpb_t6697); _tr_str_release(_cmpa_t6696); _cmpr_t6698; })) {
#line 1880 "src/racecheck.tr"
            TrStr k = RcCk_tp_key(self, fi, pi);
#line 1881 "src/racecheck.tr"
            if (_tr_dict_contains(self->tparam, _tr_strz(k))) {
#line 1881 "src/racecheck.tr"
                _tr_str_release(k);
                return false;
            }
#line 1882 "src/racecheck.tr"
            _tr_dict_set(self->tparam, _tr_strz(k), true);
#line 1883 "src/racecheck.tr"
            _tr_str_release(k);
            return true;
        }
#line 1884 "src/racecheck.tr"
        pi = (pi + 1LL);
    }
#line 1885 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) void RcCk_thread_params(RcCk* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1888 "src/racecheck.tr"
    { void* _cfn_t6700 = (void*)(_tr_dict_new(8LL)); void* _cfo_t6700 = (void*)(self->tparam); self->tparam = (TrMap*)_cfn_t6700; _tr_ar_coll(_cfo_t6700, ({ static const _TrDropDesc _tdd_t6699 = {_TR_DK_DICT, 0, 0}; &_tdd_t6699; })); }
#line 1890 "src/racecheck.tr"
    List_i64* thr = (void*)List_i64_new();
#line 1891 "src/racecheck.tr"
    long long i = 0LL;
#line 1892 "src/racecheck.tr"
    while ((i < self->fns->len)) {
#line 1893 "src/racecheck.tr"
        RcFn* f = ((RcFn*)List_ptr_get(self->fns, i));
#line 1894 "src/racecheck.tr"
        if ((!f->is_lib)) {
#line 1895 "src/racecheck.tr"
            long long sj = 0LL;
#line 1896 "src/racecheck.tr"
            while ((sj < f->sites->len)) {
#line 1897 "src/racecheck.tr"
                RcSite* s = ((RcSite*)List_ptr_get(f->sites, sj));
#line 1898 "src/racecheck.tr"
                long long ti = (0LL - 1LL);
#line 1899 "src/racecheck.tr"
                if (_tr_str_eqv((s->recv), (_tr_str_lit_len("", 0LL)))) {
#line 1899 "src/racecheck.tr"
                    ti = ({ TrStr _apt_t6701 = _tr_str_retain(s->target); __auto_type _wr = (RcCk_find_fn(self, _apt_t6701)); _tr_str_release(_apt_t6701); _wr; });
                } else {
#line 1901 "src/racecheck.tr"
                    TrStr cn = ({ TrStr _apt_t6702 = _tr_str_retain(s->recv); __auto_type _wr = (RcCk_lclass(self, f, _apt_t6702)); _tr_str_release(_apt_t6702); _wr; });
#line 1902 "src/racecheck.tr"
                    if ((!_tr_str_eqv((cn), (_tr_str_lit_len("", 0LL))))) {
#line 1902 "src/racecheck.tr"
                        ti = ({ TrStr _at_t6703 = (({ TrStr _tr_cl = (_tr_strx_concatv((cn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->meth)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (RcCk_find_fn(self, _at_t6703)); _tr_str_release(_at_t6703); _wr; });
                    }
                    _tr_str_release(cn);
                }
#line 1903 "src/racecheck.tr"
                if ((ti >= 0LL)) {
#line 1904 "src/racecheck.tr"
                    List_i64* rs = RcCk_reach(self, ti);
#line 1905 "src/racecheck.tr"
                    long long ri = 0LL;
#line 1906 "src/racecheck.tr"
                    while ((ri < rs->len)) {
#line 1907 "src/racecheck.tr"
                        if ((!_rc_idx_has(thr, List_i64_get(rs, ri)))) {
#line 1907 "src/racecheck.tr"
                            List_i64_append(thr, List_i64_get(rs, ri));
                        }
#line 1908 "src/racecheck.tr"
                        ri = (ri + 1LL);
                    }
                } else if ((_tr_str_eqv((s->recv), (_tr_str_lit_len("", 0LL))) && ({ __auto_type _ord_t6705 = (f->params); TrStr _apt_t6704 = _tr_str_retain(s->target); __auto_type _wr = (_rc_has(_ord_t6705, _apt_t6704)); _tr_str_release(_apt_t6704); _wr; }))) {
#line 1909 "src/racecheck.tr"
                    ({ TrStr _apt_t6706 = _tr_str_retain(s->target); RcCk_tp_mark(self, i, _apt_t6706); _tr_str_release(_apt_t6706); });
                }
#line 1910 "src/racecheck.tr"
                sj = (sj + 1LL);
            }
        }
#line 1911 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1912 "src/racecheck.tr"
    long long ti2 = 0LL;
#line 1913 "src/racecheck.tr"
    while ((ti2 < thr->len)) {
#line 1914 "src/racecheck.tr"
        RcFn* tf = ({ __auto_type _ord_t6707 = (List_i64_get(thr, ti2)); __auto_type _wr = (((RcFn*)List_ptr_get(self->fns, _ord_t6707))); _wr; });
#line 1915 "src/racecheck.tr"
        long long vi = 0LL;
#line 1916 "src/racecheck.tr"
        while ((vi < tf->vcalls->len)) {
#line 1917 "src/racecheck.tr"
            if (({ __auto_type _ord_t6709 = (tf->params); TrStr _at_t6708 = (List_TrStr_get(tf->vcalls, vi)); __auto_type _wr = (_rc_has(_ord_t6709, _at_t6708)); _tr_str_release(_at_t6708); _wr; })) {
#line 1917 "src/racecheck.tr"
                ({ __auto_type _ord_t6710 = (List_i64_get(thr, ti2)); TrStr _ord_t6711 = (List_TrStr_get(tf->vcalls, vi)); RcCk_tp_mark(self, _ord_t6710, _ord_t6711); _tr_str_release(_ord_t6711); });
            }
#line 1918 "src/racecheck.tr"
            vi = (vi + 1LL);
        }
#line 1919 "src/racecheck.tr"
        ti2 = (ti2 + 1LL);
    }
#line 1921 "src/racecheck.tr"
    bool changed = true;
#line 1922 "src/racecheck.tr"
    long long rounds = 0LL;
#line 1923 "src/racecheck.tr"
    while ((changed && (rounds < 32LL))) {
#line 1924 "src/racecheck.tr"
        changed = false;
#line 1925 "src/racecheck.tr"
        rounds = (rounds + 1LL);
#line 1926 "src/racecheck.tr"
        long long fi = 0LL;
#line 1927 "src/racecheck.tr"
        while ((fi < self->fns->len)) {
#line 1928 "src/racecheck.tr"
            RcFn* f2 = ((RcFn*)List_ptr_get(self->fns, fi));
#line 1929 "src/racecheck.tr"
            if ((!f2->is_lib)) {
#line 1930 "src/racecheck.tr"
                long long ci = 0LL;
#line 1931 "src/racecheck.tr"
                while ((ci < f2->ca_fn->len)) {
#line 1932 "src/racecheck.tr"
                    TrStr cn2 = List_TrStr_get(f2->ca_name, ci);
#line 1933 "src/racecheck.tr"
                    if (_rc_has(f2->params, cn2)) {
#line 1934 "src/racecheck.tr"
                        long long gi = ({ TrStr _at_t6712 = (List_TrStr_get(f2->ca_fn, ci)); __auto_type _wr = (RcCk_find_fn(self, _at_t6712)); _tr_str_release(_at_t6712); _wr; });
#line 1935 "src/racecheck.tr"
                        if (((gi >= 0LL) && ({ TrStr _ord_t6713 = (RcCk_tp_key(self, gi, List_i64_get(f2->ca_idx, ci))); __auto_type _wr = (_tr_dict_contains(self->tparam, _tr_strz(_ord_t6713))); _tr_str_release(_ord_t6713); _wr; }))) {
#line 1936 "src/racecheck.tr"
                            if (RcCk_tp_mark(self, fi, cn2)) {
#line 1936 "src/racecheck.tr"
                                changed = true;
                            }
                        }
                    }
#line 1937 "src/racecheck.tr"
                    ci = (ci + 1LL);
                    _tr_str_release(cn2);
                }
#line 1938 "src/racecheck.tr"
                long long sk = 0LL;
#line 1939 "src/racecheck.tr"
                while ((sk < f2->sites->len)) {
#line 1940 "src/racecheck.tr"
                    RcSite* st = ((RcSite*)List_ptr_get(f2->sites, sk));
#line 1941 "src/racecheck.tr"
                    long long sgi = (0LL - 1LL);
#line 1942 "src/racecheck.tr"
                    if (_tr_str_eqv((st->recv), (_tr_str_lit_len("", 0LL)))) {
#line 1942 "src/racecheck.tr"
                        sgi = ({ TrStr _apt_t6714 = _tr_str_retain(st->target); __auto_type _wr = (RcCk_find_fn(self, _apt_t6714)); _tr_str_release(_apt_t6714); _wr; });
                    }
#line 1943 "src/racecheck.tr"
                    if ((sgi >= 0LL)) {
#line 1944 "src/racecheck.tr"
                        long long ak = 0LL;
#line 1945 "src/racecheck.tr"
                        while ((ak < st->args->len)) {
#line 1946 "src/racecheck.tr"
                            __auto_type _t6715 = _TR_PTR_DEREF(((Expr*)List_ptr_get(st->args, ak)));
                            if (_t6715.tag == Expr_EIdent) {
                                __auto_type an = _t6715.data.EIdent.name;
#line 1948 "src/racecheck.tr"
                                if ((_rc_has(f2->params, an) && ({ TrStr _ord_t6716 = (RcCk_tp_key(self, sgi, ak)); __auto_type _wr = (_tr_dict_contains(self->tparam, _tr_strz(_ord_t6716))); _tr_str_release(_ord_t6716); _wr; }))) {
#line 1949 "src/racecheck.tr"
                                    if (RcCk_tp_mark(self, fi, an)) {
#line 1949 "src/racecheck.tr"
                                        changed = true;
                                    }
                                }
                            } else if (1) {
                                __auto_type _ = _t6715;
                                /* pass */
                            }
#line 1951 "src/racecheck.tr"
                            ak = (ak + 1LL);
                        }
                    }
#line 1952 "src/racecheck.tr"
                    sk = (sk + 1LL);
                }
            }
#line 1953 "src/racecheck.tr"
            fi = (fi + 1LL);
        }
    }
    List_i64_free(thr);
}

__attribute__((hot)) List_i64* RcCk_fn_value_targets(RcCk* self, RcFn* f, TrStr n) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1958 "src/racecheck.tr"
    List_i64* out = ((List_i64*)_tr_ar_coll((void*)((void*)List_i64_new()), ({ static const _TrDropDesc _tdd_t6717 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6717; })));
#line 1959 "src/racecheck.tr"
    if (_rc_has(f->params, n)) {
#line 1959 "src/racecheck.tr"
        return ((List_i64*)_tr_coll_retain(out));
    }
#line 1960 "src/racecheck.tr"
    if (_rc_has(f->locals, n)) {
#line 1962 "src/racecheck.tr"
        bool exact = true;
#line 1963 "src/racecheck.tr"
        bool seen_b = false;
#line 1964 "src/racecheck.tr"
        long long bi = 0LL;
#line 1965 "src/racecheck.tr"
        while ((bi < f->fvb_name->len)) {
#line 1966 "src/racecheck.tr"
            if (({ TrStr _cmpa_t6718 = (List_TrStr_get(f->fvb_name, bi)); TrStr _cmpb_t6719 = (n); _Bool _cmpr_t6720 = _tr_str_eqv(_cmpa_t6718, _cmpb_t6719); _tr_str_release(_cmpa_t6718); _cmpr_t6720; })) {
#line 1967 "src/racecheck.tr"
                seen_b = true;
#line 1968 "src/racecheck.tr"
                TrStr bv = List_TrStr_get(f->fvb_val, bi);
#line 1969 "src/racecheck.tr"
                long long bvi = RcCk_fn_index(self, bv);
#line 1970 "src/racecheck.tr"
                if ((((_tr_str_eqv((bv), (_tr_str_lit_len("", 0LL))) || (bvi < 0LL)) || _rc_has(f->locals, bv)) || _rc_has(f->params, bv))) {
#line 1970 "src/racecheck.tr"
                    exact = false;
                } else if ((!_rc_idx_has(out, bvi))) {
#line 1971 "src/racecheck.tr"
                    List_i64_append(out, bvi);
                }
                _tr_str_release(bv);
            }
#line 1972 "src/racecheck.tr"
            bi = (bi + 1LL);
        }
#line 1973 "src/racecheck.tr"
        if ((seen_b && exact)) {
#line 1973 "src/racecheck.tr"
            return ((List_i64*)_tr_coll_retain(out));
        }
#line 1974 "src/racecheck.tr"
        out = ((List_i64*)_tr_ar_coll((void*)((void*)List_i64_new()), ({ static const _TrDropDesc _tdd_t6721 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6721; })));
#line 1975 "src/racecheck.tr"
        long long ii = 0LL;
#line 1976 "src/racecheck.tr"
        while ((ii < f->idents->len)) {
#line 1977 "src/racecheck.tr"
            TrStr nm = List_TrStr_get(f->idents, ii);
#line 1978 "src/racecheck.tr"
            long long ni = RcCk_fn_index(self, nm);
#line 1979 "src/racecheck.tr"
            if (((((ni >= 0LL) && (!_rc_has(f->locals, nm))) && (!_rc_has(f->params, nm))) && (!_rc_idx_has(out, ni)))) {
#line 1979 "src/racecheck.tr"
                List_i64_append(out, ni);
            }
#line 1980 "src/racecheck.tr"
            ii = (ii + 1LL);
            _tr_str_release(nm);
        }
#line 1981 "src/racecheck.tr"
        return ((List_i64*)_tr_coll_retain(out));
    }
#line 1982 "src/racecheck.tr"
    long long di = RcCk_fn_index(self, n);
#line 1983 "src/racecheck.tr"
    if ((di >= 0LL)) {
#line 1983 "src/racecheck.tr"
        List_i64_append(out, di);
    }
#line 1984 "src/racecheck.tr"
    return ((List_i64*)_tr_coll_retain(out));
}

__attribute__((hot)) void RcCk_check_fn_arg(RcCk* self, RcFn* f, TrStr n, TrStr callee, long long line) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1987 "src/racecheck.tr"
    TrStr seen_k = ({ __auto_type _ord_t6722 = (_tr_strx_concatv((f->file), (_tr_str_lit_len(":", 1LL)))); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6722); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(line)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (callee)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (n)); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
#line 1988 "src/racecheck.tr"
    if (_tr_dict_contains(self->fa_seen, _tr_strz(seen_k))) {
#line 1988 "src/racecheck.tr"
        _tr_str_release(seen_k);
        return;
    }
#line 1989 "src/racecheck.tr"
    _tr_dict_set(self->fa_seen, _tr_strz(seen_k), true);
#line 1990 "src/racecheck.tr"
    if ((_tr_str_eqv((n), (_tr_str_lit_len("<lambda>", 8LL))) || _rc_has(f->closures, n))) {
#line 1991 "src/racecheck.tr"
        TrStr shown = _tr_str_lit_len("a closure", 9LL);
#line 1992 "src/racecheck.tr"
        if ((!_tr_str_eqv((n), (_tr_str_lit_len("<lambda>", 8LL))))) {
#line 1992 "src/racecheck.tr"
            TrStr _strtmp_t6723 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("the closure '", 13LL)), (n))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(shown);
            shown = _strtmp_t6723;
        }
#line 1993 "src/racecheck.tr"
        ({ TrStr _ord_t6724 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where2(self, f, line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-6] ", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (shown)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" is handed to '", 15LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (callee)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which runs it on another thread: a closure captures its surrounding locals by reference into this stack frame, so the thread would race on them and could outlive them.\n      FIX: pass a named `def` and give it the data it needs as arguments (an owned value, a `Shared[T]`, or a `Mutex[T]`/`Atomic[T]` handle).", 312LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t6724); _tr_str_release(_ord_t6724); });
#line 1994 "src/racecheck.tr"
        _tr_str_release(seen_k);
        _tr_str_release(shown);
        return;
    }
#line 1995 "src/racecheck.tr"
    List_i64* ts = RcCk_fn_value_targets(self, f, n);
#line 1996 "src/racecheck.tr"
    long long k = 0LL;
#line 1997 "src/racecheck.tr"
    while ((k < ts->len)) {
#line 1998 "src/racecheck.tr"
        List_i64* one = (void*)List_i64_new();
#line 1999 "src/racecheck.tr"
        List_i64_append(one, List_i64_get(ts, k));
#line 2000 "src/racecheck.tr"
        RcSite* s = ((RcSite*)_tr_obj_alloc(sizeof(RcSite)));
#line 2001 "src/racecheck.tr"
        TrStr _sfo_t6725 = s->target;
        s->target = _tr_str_retain(callee);
        _tr_str_release(_sfo_t6725);
#line 2002 "src/racecheck.tr"
        { void* _cfn_t6727 = (void*)((void*)List_ptr_new()); void* _cfo_t6727 = (void*)(s->args); s->args = (List_ptr*)_cfn_t6727; _tr_ar_coll(_cfo_t6727, ({ static const _TrDropDesc _tdd_t6726 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t6726; })); }
#line 2003 "src/racecheck.tr"
        s->line = line;
#line 2004 "src/racecheck.tr"
        s->in_loop = false;
#line 2005 "src/racecheck.tr"
        s->depth = 0LL;
#line 2006 "src/racecheck.tr"
        TrStr _sfo_t6728 = s->recv;
        s->recv = _tr_str_lit_len("", 0LL);
        _tr_str_release(_sfo_t6728);
#line 2007 "src/racecheck.tr"
        TrStr _sfo_t6729 = s->meth;
        s->meth = _tr_str_lit_len("", 0LL);
        _tr_str_release(_sfo_t6729);
#line 2008 "src/racecheck.tr"
        long long before = self->msgs->len;
#line 2009 "src/racecheck.tr"
        ({ __auto_type _ord_t6730 = (RcCk_reach_from(self, one, _tr_str_lit_len("", 0LL))); __auto_type _ord_t6731 = (List_i64_get(ts, k)); __auto_type _ord_t6732 = (((RcFn*)List_ptr_get(self->fns, _ord_t6731))->name); RcCk_check_globals_reach(self, f, s, _ord_t6730, _ord_t6732); });
#line 2010 "src/racecheck.tr"
        if ((self->msgs->len > before)) {
#line 2010 "src/racecheck.tr"
            _tr_str_release(seen_k);
            _tr_obj_release(s, _trdrop_RcSite);
            return;
        }
#line 2011 "src/racecheck.tr"
        k = (k + 1LL);
        _tr_obj_release(s, _trdrop_RcSite);
    }
    _tr_str_release(seen_k);
}

__attribute__((hot)) void RcCk_check_thread_fn_args(RcCk* self) {
#line 2014 "src/racecheck.tr"
    long long fi = 0LL;
#line 2015 "src/racecheck.tr"
    while ((fi < self->fns->len)) {
#line 2016 "src/racecheck.tr"
        RcFn* f = ((RcFn*)List_ptr_get(self->fns, fi));
#line 2017 "src/racecheck.tr"
        if ((!f->is_lib)) {
#line 2018 "src/racecheck.tr"
            long long ci = 0LL;
#line 2019 "src/racecheck.tr"
            while ((ci < f->ca_fn->len)) {
#line 2020 "src/racecheck.tr"
                long long gi = ({ TrStr _at_t6733 = (List_TrStr_get(f->ca_fn, ci)); __auto_type _wr = (RcCk_find_fn(self, _at_t6733)); _tr_str_release(_at_t6733); _wr; });
#line 2021 "src/racecheck.tr"
                if (((gi >= 0LL) && ({ TrStr _ord_t6734 = (RcCk_tp_key(self, gi, List_i64_get(f->ca_idx, ci))); __auto_type _wr = (_tr_dict_contains(self->tparam, _tr_strz(_ord_t6734))); _tr_str_release(_ord_t6734); _wr; }))) {
#line 2022 "src/racecheck.tr"
                    long long ln = 0LL;
#line 2023 "src/racecheck.tr"
                    if ((ci < f->ca_line->len)) {
#line 2023 "src/racecheck.tr"
                        ln = List_i64_get(f->ca_line, ci);
                    }
#line 2024 "src/racecheck.tr"
                    ({ TrStr _ord_t6735 = (List_TrStr_get(f->ca_name, ci)); TrStr _ord_t6736 = (List_TrStr_get(f->ca_fn, ci)); RcCk_check_fn_arg(self, f, _ord_t6735, _ord_t6736, ln); _tr_str_release(_ord_t6735); _tr_str_release(_ord_t6736); });
                }
#line 2025 "src/racecheck.tr"
                ci = (ci + 1LL);
            }
#line 2026 "src/racecheck.tr"
            long long sk = 0LL;
#line 2027 "src/racecheck.tr"
            while ((sk < f->sites->len)) {
#line 2028 "src/racecheck.tr"
                RcSite* st = ((RcSite*)List_ptr_get(f->sites, sk));
#line 2029 "src/racecheck.tr"
                if (_tr_str_eqv((st->recv), (_tr_str_lit_len("", 0LL)))) {
#line 2030 "src/racecheck.tr"
                    long long sgi = ({ TrStr _apt_t6737 = _tr_str_retain(st->target); __auto_type _wr = (RcCk_find_fn(self, _apt_t6737)); _tr_str_release(_apt_t6737); _wr; });
#line 2031 "src/racecheck.tr"
                    if ((sgi >= 0LL)) {
#line 2032 "src/racecheck.tr"
                        long long ak = 0LL;
#line 2033 "src/racecheck.tr"
                        while ((ak < st->args->len)) {
#line 2034 "src/racecheck.tr"
                            __auto_type _t6738 = _TR_PTR_DEREF(((Expr*)List_ptr_get(st->args, ak)));
                            if (_t6738.tag == Expr_EIdent) {
                                __auto_type an = _t6738.data.EIdent.name;
#line 2036 "src/racecheck.tr"
                                if (({ TrStr _ord_t6739 = (RcCk_tp_key(self, sgi, ak)); __auto_type _wr = (_tr_dict_contains(self->tparam, _tr_strz(_ord_t6739))); _tr_str_release(_ord_t6739); _wr; })) {
#line 2036 "src/racecheck.tr"
                                    ({ TrStr _apt_t6740 = _tr_str_retain(st->target); RcCk_check_fn_arg(self, f, an, _apt_t6740, st->line); _tr_str_release(_apt_t6740); });
                                }
                            } else if (1) {
                                __auto_type _ = _t6738;
                                /* pass */
                            }
#line 2038 "src/racecheck.tr"
                            ak = (ak + 1LL);
                        }
                    }
                }
#line 2039 "src/racecheck.tr"
                sk = (sk + 1LL);
            }
        }
#line 2040 "src/racecheck.tr"
        fi = (fi + 1LL);
    }
}

__attribute__((hot)) TrStr RcCk_where2(RcCk* self, RcFn* f, long long line) {
#line 2043 "src/racecheck.tr"
    long long l = line;
#line 2044 "src/racecheck.tr"
    if ((l <= 0LL)) {
#line 2044 "src/racecheck.tr"
        l = f->line;
    }
#line 2045 "src/racecheck.tr"
    return ({ __auto_type _ord_t6741 = (_tr_strx_concatv((f->file), (_tr_str_lit_len(":", 1LL)))); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6741); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(l)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
}

__attribute__((hot)) long long TxCk_vi(TxCk* self, TrStr n) {
#line 2310 "src/racecheck.tr"
    long long i = (self->vars->len - 1LL);
#line 2311 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 2312 "src/racecheck.tr"
        if (_tr_str_eqv((((TxVar*)List_ptr_get(self->vars, i))->name), (n))) {
#line 2312 "src/racecheck.tr"
            return i;
        }
#line 2313 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 2314 "src/racecheck.tr"
    return (0LL - 1LL);
}

__attribute__((hot)) void TxCk_mention(TxCk* self, TrStr n, bool bare) {
#line 2317 "src/racecheck.tr"
    long long i = TxCk_vi(self, n);
#line 2318 "src/racecheck.tr"
    if ((i < 0LL)) {
#line 2318 "src/racecheck.tr"
        return;
    }
#line 2319 "src/racecheck.tr"
    TxVar* v = ((TxVar*)List_ptr_get(self->vars, i));
#line 2320 "src/racecheck.tr"
    if ((v->last == self->line)) {
#line 2320 "src/racecheck.tr"
        v->nlast = (v->nlast + 1LL);
    } else {
#line 2322 "src/racecheck.tr"
        v->last = self->line;
#line 2323 "src/racecheck.tr"
        v->nlast = 1LL;
    }
#line 2324 "src/racecheck.tr"
    if (bare) {
#line 2324 "src/racecheck.tr"
        v->conn = true;
    }
}

__attribute__((hot)) void TxCk_exprs(TxCk* self, List_ptr* v) {
#line 2327 "src/racecheck.tr"
    long long i = 0LL;
#line 2328 "src/racecheck.tr"
    while ((i < v->len)) {
#line 2329 "src/racecheck.tr"
        TxCk_expr(self, ((Expr*)List_ptr_get(v, i)), true);
#line 2330 "src/racecheck.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void TxCk_expr(TxCk* self, Expr* e, bool bare) {
#line 2334 "src/racecheck.tr"
    if (_rc_nul(e)) {
#line 2334 "src/racecheck.tr"
        return;
    }
#line 2335 "src/racecheck.tr"
    __auto_type _t6742 = _TR_PTR_DEREF(e);
    if (_t6742.tag == Expr_EIdent) {
        __auto_type n = _t6742.data.EIdent.name;
        TxCk_mention(self, n, bare);
    } else if (_t6742.tag == Expr_EBinOp) {
        __auto_type l = _t6742.data.EBinOp.left;
__auto_type r = _t6742.data.EBinOp.right;
#line 2338 "src/racecheck.tr"
        TxCk_expr(self, l, true);
#line 2339 "src/racecheck.tr"
        TxCk_expr(self, r, true);
    } else if (_t6742.tag == Expr_EUnaryOp) {
        __auto_type x = _t6742.data.EUnaryOp.expr;
        TxCk_expr(self, x, true);
    } else if (_t6742.tag == Expr_ECall) {
        __auto_type c = _t6742.data.ECall.callee;
__auto_type args = _t6742.data.ECall.args;
#line 2342 "src/racecheck.tr"
        TxCk_expr(self, c, false);
#line 2343 "src/racecheck.tr"
        TxCk_exprs(self, args);
    } else if (_t6742.tag == Expr_EMethodCall) {
        __auto_type o = _t6742.data.EMethodCall.obj;
__auto_type m = _t6742.data.EMethodCall.method;
__auto_type args = _t6742.data.EMethodCall.args;
#line 2345 "src/racecheck.tr"
        bool recv_bare = true;
#line 2346 "src/racecheck.tr"
        if ((!_rc_nul(o))) {
#line 2347 "src/racecheck.tr"
            __auto_type _t6743 = _TR_PTR_DEREF(o);
            if (_t6743.tag == Expr_EIdent) {
                __auto_type rn = _t6743.data.EIdent.name;
#line 2349 "src/racecheck.tr"
                long long ri = TxCk_vi(self, rn);
#line 2350 "src/racecheck.tr"
                if (((ri >= 0LL) && ((TxVar*)List_ptr_get(self->vars, ri))->coll)) {
#line 2350 "src/racecheck.tr"
                    recv_bare = false;
                }
            } else if (1) {
                __auto_type _ = _t6743;
                /* pass */
            }
        }
#line 2352 "src/racecheck.tr"
        if ((_tr_str_eqv((m), (_tr_str_lit_len("spawn", 5LL))) && (args->len > 1LL))) {
#line 2353 "src/racecheck.tr"
            TxCk_expr(self, o, false);
#line 2354 "src/racecheck.tr"
            TxCk_spawn_args(self, args, 1LL);
        } else {
#line 2356 "src/racecheck.tr"
            TxCk_expr(self, o, recv_bare);
#line 2357 "src/racecheck.tr"
            TxCk_exprs(self, args);
        }
    } else if (_t6742.tag == Expr_EPropAccess) {
        __auto_type o = _t6742.data.EPropAccess.obj;
        TxCk_expr(self, o, false);
    } else if (_t6742.tag == Expr_EIndex) {
        __auto_type o = _t6742.data.EIndex.obj;
__auto_type ix = _t6742.data.EIndex._tr_v_index;
#line 2360 "src/racecheck.tr"
        TxCk_expr(self, o, false);
#line 2361 "src/racecheck.tr"
        TxCk_expr(self, ix, true);
    } else if (_t6742.tag == Expr_ECast) {
        __auto_type x = _t6742.data.ECast.expr;
        TxCk_expr(self, x, true);
    } else if (_t6742.tag == Expr_EFString) {
        __auto_type parts = _t6742.data.EFString.parts;
#line 2364 "src/racecheck.tr"
        long long pi = 0LL;
#line 2365 "src/racecheck.tr"
        while ((pi < parts->len)) {
#line 2366 "src/racecheck.tr"
            if (((FStringPart*)List_ptr_get(parts, pi))->is_expr) {
#line 2366 "src/racecheck.tr"
                TxCk_expr(self, ((FStringPart*)List_ptr_get(parts, pi))->expr, true);
            }
#line 2367 "src/racecheck.tr"
            pi = (pi + 1LL);
        }
    } else if (_t6742.tag == Expr_ETryExpr) {
        __auto_type x = _t6742.data.ETryExpr.expr;
        TxCk_expr(self, x, true);
    } else if (_t6742.tag == Expr_EList) {
        __auto_type items = _t6742.data.EList.items;
        TxCk_exprs(self, items);
    } else if (_t6742.tag == Expr_ESet) {
        __auto_type items = _t6742.data.ESet.items;
        TxCk_exprs(self, items);
    } else if (_t6742.tag == Expr_ETuple) {
        __auto_type items = _t6742.data.ETuple.items;
        TxCk_exprs(self, items);
    } else if (_t6742.tag == Expr_EDict) {
        __auto_type ks = _t6742.data.EDict.keys;
__auto_type vs = _t6742.data.EDict.vals;
#line 2373 "src/racecheck.tr"
        TxCk_exprs(self, ks);
#line 2374 "src/racecheck.tr"
        TxCk_exprs(self, vs);
    } else if (_t6742.tag == Expr_EAwait) {
        __auto_type x = _t6742.data.EAwait.expr;
        TxCk_expr(self, x, true);
    } else if (_t6742.tag == Expr_EIfElse) {
        __auto_type c = _t6742.data.EIfElse.cond;
__auto_type a = _t6742.data.EIfElse.then_expr;
__auto_type b = _t6742.data.EIfElse.else_expr;
#line 2377 "src/racecheck.tr"
        TxCk_expr(self, c, true);
#line 2378 "src/racecheck.tr"
        TxCk_expr(self, a, true);
#line 2379 "src/racecheck.tr"
        TxCk_expr(self, b, true);
    } else if (_t6742.tag == Expr_ELitInt) {
        __auto_type _ = _t6742.data.ELitInt.val;
        /* pass */
    } else if (_t6742.tag == Expr_ELitFloat) {
        __auto_type _ = _t6742.data.ELitFloat.val;
        /* pass */
    } else if (_t6742.tag == Expr_ELitStr) {
        /* pass */
    } else if (_t6742.tag == Expr_ELitBool) {
        __auto_type _ = _t6742.data.ELitBool.val;
        /* pass */
    } else if (_t6742.tag == Expr_ELitNone) {
        /* pass */
    } else if (1) {
        __auto_type _ = _t6742;
#line 2388 "src/racecheck.tr"
        long long ai = 0LL;
#line 2389 "src/racecheck.tr"
        while ((ai < self->vars->len)) {
#line 2390 "src/racecheck.tr"
            ({ TrStr _apt_t6744 = _tr_str_retain(((TxVar*)List_ptr_get(self->vars, ai))->name); TxCk_mention(self, _apt_t6744, true); _tr_str_release(_apt_t6744); });
#line 2391 "src/racecheck.tr"
            ai = (ai + 1LL);
        }
    }
}

__attribute__((hot)) void TxCk_spawn_args(TxCk* self, List_ptr* args, long long first) {
#line 2394 "src/racecheck.tr"
    long long i = first;
#line 2395 "src/racecheck.tr"
    while ((i < args->len)) {
#line 2396 "src/racecheck.tr"
        TrStr an = _tr_str_lit_len("", 0LL);
#line 2397 "src/racecheck.tr"
        __auto_type _t6745 = _TR_PTR_DEREF(((Expr*)List_ptr_get(args, i)));
        if (_t6745.tag == Expr_EIdent) {
            __auto_type n = _t6745.data.EIdent.name;
            TrStr _strtmp_t6746 = _tr_str_retain(n);
            _tr_str_release(an);
            an = _strtmp_t6746;
        } else if (1) {
            __auto_type _ = _t6745;
            /* pass */
        }
#line 2400 "src/racecheck.tr"
        if (((!_tr_str_eqv((an), (_tr_str_lit_len("", 0LL)))) && (TxCk_vi(self, an) >= 0LL))) {
#line 2401 "src/racecheck.tr"
            List_TrStr_append(self->sites, an);
#line 2402 "src/racecheck.tr"
            List_i64_append(self->slines, self->line);
#line 2403 "src/racecheck.tr"
            List_i64_append(self->sdepth, self->depth);
#line 2404 "src/racecheck.tr"
            TxCk_mention(self, an, false);
        } else {
#line 2405 "src/racecheck.tr"
            TxCk_expr(self, ((Expr*)List_ptr_get(args, i)), true);
        }
#line 2406 "src/racecheck.tr"
        i = (i + 1LL);
        _tr_str_release(an);
    }
}

__attribute__((hot)) void TxCk__tr_fn_bind(TxCk* self, TrStr n, Expr* v) {
#line 2409 "src/racecheck.tr"
    long long i = TxCk_vi(self, n);
#line 2410 "src/racecheck.tr"
    if ((i >= 0LL)) {
#line 2412 "src/racecheck.tr"
        ((TxVar*)List_ptr_get(self->vars, i))->conn = true;
#line 2413 "src/racecheck.tr"
        ((TxVar*)List_ptr_get(self->vars, i))->fresh = false;
#line 2414 "src/racecheck.tr"
        TxCk_mention(self, n, true);
#line 2415 "src/racecheck.tr"
        return;
    }
#line 2416 "src/racecheck.tr"
    TxVar* t = ((TxVar*)_tr_obj_alloc(sizeof(TxVar)));
#line 2417 "src/racecheck.tr"
    TrStr _sfo_t6747 = t->name;
    t->name = _tr_str_retain(n);
    _tr_str_release(_sfo_t6747);
#line 2418 "src/racecheck.tr"
    t->depth = self->depth;
#line 2419 "src/racecheck.tr"
    t->fresh = false;
#line 2420 "src/racecheck.tr"
    t->coll = false;
#line 2421 "src/racecheck.tr"
    t->conn = false;
#line 2422 "src/racecheck.tr"
    t->last = self->line;
#line 2423 "src/racecheck.tr"
    t->nlast = 0LL;
#line 2424 "src/racecheck.tr"
    if ((!_rc_nul(v))) {
#line 2425 "src/racecheck.tr"
        __auto_type _t6748 = _TR_PTR_DEREF(v);
        if (_t6748.tag == Expr_ECall) {
            t->fresh = true;
        } else if (_t6748.tag == Expr_EMethodCall) {
            t->fresh = true;
        } else if (_t6748.tag == Expr_ELitStr) {
            t->fresh = true;
        } else if (_t6748.tag == Expr_EFString) {
            __auto_type _ = _t6748.data.EFString.parts;
            t->fresh = true;
        } else if (_t6748.tag == Expr_EBinOp) {
            t->fresh = true;
        } else if (_t6748.tag == Expr_EList) {
            __auto_type _ = _t6748.data.EList.items;
#line 2432 "src/racecheck.tr"
            t->fresh = true;
#line 2433 "src/racecheck.tr"
            t->coll = true;
        } else if (_t6748.tag == Expr_EDict) {
#line 2435 "src/racecheck.tr"
            t->fresh = true;
#line 2436 "src/racecheck.tr"
            t->coll = true;
        } else if (_t6748.tag == Expr_ESet) {
            __auto_type _ = _t6748.data.ESet.items;
#line 2438 "src/racecheck.tr"
            t->fresh = true;
#line 2439 "src/racecheck.tr"
            t->coll = true;
        } else if (_t6748.tag == Expr_EListComp) {
#line 2441 "src/racecheck.tr"
            t->fresh = true;
#line 2442 "src/racecheck.tr"
            t->coll = true;
        } else if (1) {
            __auto_type _ = _t6748;
            /* pass */
        }
    }
#line 2444 "src/racecheck.tr"
    List_ptr_append(self->vars, _tr_obj_retain(t));
    _tr_obj_release(t, _trdrop_TxVar);
}

__attribute__((hot)) void TxCk_block(TxCk* self, Block* b) {
#line 2447 "src/racecheck.tr"
    long long i = 0LL;
#line 2448 "src/racecheck.tr"
    while ((i < b->stmts->len)) {
#line 2449 "src/racecheck.tr"
        TxCk_stmt(self, ((Stmt*)List_ptr_get(b->stmts, i)));
#line 2450 "src/racecheck.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void TxCk_pblock(TxCk* self, Block** pb) {
#line 2453 "src/racecheck.tr"
    if ((((unsigned long long)(pb)) == ((unsigned long long)(0LL)))) {
#line 2453 "src/racecheck.tr"
        return;
    }
#line 2454 "src/racecheck.tr"
    TxCk_block(self, _TR_PTR_DEREF(pb));
}

__attribute__((hot)) void TxCk_stmt(TxCk* self, Stmt* sp) {
#line 2457 "src/racecheck.tr"
    if ((((unsigned long long)(sp)) == ((unsigned long long)(0LL)))) {
#line 2457 "src/racecheck.tr"
        return;
    }
#line 2458 "src/racecheck.tr"
    __auto_type _t6749 = _TR_PTR_DEREF(sp);
    if (_t6749.tag == Stmt_SLine) {
        __auto_type n = _t6749.data.SLine.n;
        self->line = n;
    } else if (_t6749.tag == Stmt_SExpr) {
        __auto_type e = _t6749.data.SExpr.expr;
        TxCk_expr(self, e, true);
    } else if (_t6749.tag == Stmt_SLet) {
        __auto_type name = _t6749.data.SLet.name;
__auto_type is_sh = _t6749.data.SLet.is_shared;
__auto_type v = _t6749.data.SLet.val;
#line 2462 "src/racecheck.tr"
        TxCk_expr(self, v, true);
#line 2463 "src/racecheck.tr"
        if (is_sh) {
#line 2463 "src/racecheck.tr"
            TxCk__tr_fn_bind(self, name, (Expr*)(0LL));
        } else {
#line 2464 "src/racecheck.tr"
            TxCk__tr_fn_bind(self, name, v);
        }
    } else if (_t6749.tag == Stmt_SMultiLet) {
        __auto_type names = _t6749.data.SMultiLet.names;
__auto_type v = _t6749.data.SMultiLet.val;
#line 2466 "src/racecheck.tr"
        TxCk_expr(self, v, true);
#line 2467 "src/racecheck.tr"
        long long mi = 0LL;
#line 2468 "src/racecheck.tr"
        while ((mi < names->len)) {
#line 2469 "src/racecheck.tr"
            ({ TrStr _ord_t6750 = (List_TrStr_get(names, mi)); __auto_type _ord_t6751 = ((Expr*)(0LL)); TxCk__tr_fn_bind(self, _ord_t6750, _ord_t6751); _tr_str_release(_ord_t6750); });
#line 2470 "src/racecheck.tr"
            mi = (mi + 1LL);
        }
    } else if (_t6749.tag == Stmt_SAssign) {
        __auto_type t = _t6749.data.SAssign.target;
__auto_type v = _t6749.data.SAssign.val;
#line 2472 "src/racecheck.tr"
        TxCk_expr(self, v, true);
#line 2473 "src/racecheck.tr"
        TrStr plain = _tr_str_lit_len("", 0LL);
#line 2474 "src/racecheck.tr"
        if ((!_rc_nul(t))) {
#line 2475 "src/racecheck.tr"
            __auto_type _t6752 = _TR_PTR_DEREF(t);
            if (_t6752.tag == Expr_EIdent) {
                __auto_type tn = _t6752.data.EIdent.name;
                TrStr _strtmp_t6753 = _tr_str_retain(tn);
                _tr_str_release(plain);
                plain = _strtmp_t6753;
            } else if (1) {
                __auto_type _ = _t6752;
                /* pass */
            }
        }
#line 2478 "src/racecheck.tr"
        if ((!_tr_str_eqv((plain), (_tr_str_lit_len("", 0LL))))) {
#line 2478 "src/racecheck.tr"
            TxCk__tr_fn_bind(self, plain, v);
        } else {
#line 2479 "src/racecheck.tr"
            TxCk_expr(self, t, false);
        }
        _tr_str_release(plain);
    } else if (_t6749.tag == Stmt_SReturn) {
        __auto_type v = _t6749.data.SReturn.val;
        TxCk_expr(self, v, true);
    } else if (_t6749.tag == Stmt_SBreak) {
        __auto_type v = _t6749.data.SBreak.val;
        TxCk_expr(self, v, true);
    } else if (_t6749.tag == Stmt_SRaise) {
        __auto_type v = _t6749.data.SRaise.val;
        TxCk_expr(self, v, true);
    } else if (_t6749.tag == Stmt_SUnsafe) {
        __auto_type b = _t6749.data.SUnsafe.body;
        TxCk_block(self, b);
    } else if (_t6749.tag == Stmt_SIf) {
        __auto_type c = _t6749.data.SIf.cond;
__auto_type tb = _t6749.data.SIf.then_b;
__auto_type elifs = _t6749.data.SIf.elifs;
__auto_type eb = _t6749.data.SIf.else_b;
#line 2485 "src/racecheck.tr"
        TxCk_expr(self, c, true);
#line 2486 "src/racecheck.tr"
        TxCk_block(self, tb);
#line 2487 "src/racecheck.tr"
        long long ei = 0LL;
#line 2488 "src/racecheck.tr"
        while ((ei < elifs->len)) {
#line 2489 "src/racecheck.tr"
            TxCk_expr(self, ((ElifClause*)List_ptr_get(elifs, ei))->cond, true);
#line 2490 "src/racecheck.tr"
            TxCk_pblock(self, ((ElifClause*)List_ptr_get(elifs, ei))->body);
#line 2491 "src/racecheck.tr"
            ei = (ei + 1LL);
        }
#line 2492 "src/racecheck.tr"
        TxCk_block(self, eb);
    } else if (_t6749.tag == Stmt_SWhile) {
        __auto_type c = _t6749.data.SWhile.cond;
__auto_type b = _t6749.data.SWhile.body;
#line 2494 "src/racecheck.tr"
        self->depth = (self->depth + 1LL);
#line 2495 "src/racecheck.tr"
        TxCk_expr(self, c, true);
#line 2496 "src/racecheck.tr"
        TxCk_block(self, b);
#line 2497 "src/racecheck.tr"
        self->depth = (self->depth - 1LL);
    } else if (_t6749.tag == Stmt_SFor) {
        __auto_type var = _t6749.data.SFor.var;
__auto_type it = _t6749.data.SFor.iter;
__auto_type b = _t6749.data.SFor.body;
#line 2499 "src/racecheck.tr"
        TxCk_expr(self, it, true);
#line 2500 "src/racecheck.tr"
        self->depth = (self->depth + 1LL);
#line 2501 "src/racecheck.tr"
        TxCk__tr_fn_bind(self, var, (Expr*)(0LL));
#line 2502 "src/racecheck.tr"
        TxCk_block(self, b);
#line 2503 "src/racecheck.tr"
        self->depth = (self->depth - 1LL);
    } else if (_t6749.tag == Stmt_SForUnpack) {
        __auto_type fvars = _t6749.data.SForUnpack.vars;
__auto_type it = _t6749.data.SForUnpack.iter;
__auto_type b = _t6749.data.SForUnpack.body;
#line 2505 "src/racecheck.tr"
        TxCk_expr(self, it, true);
#line 2506 "src/racecheck.tr"
        self->depth = (self->depth + 1LL);
#line 2507 "src/racecheck.tr"
        long long fi = 0LL;
#line 2508 "src/racecheck.tr"
        while ((fi < fvars->len)) {
#line 2509 "src/racecheck.tr"
            ({ TrStr _ord_t6754 = (List_TrStr_get(fvars, fi)); __auto_type _ord_t6755 = ((Expr*)(0LL)); TxCk__tr_fn_bind(self, _ord_t6754, _ord_t6755); _tr_str_release(_ord_t6754); });
#line 2510 "src/racecheck.tr"
            fi = (fi + 1LL);
        }
#line 2511 "src/racecheck.tr"
        TxCk_block(self, b);
#line 2512 "src/racecheck.tr"
        self->depth = (self->depth - 1LL);
    } else if (_t6749.tag == Stmt_SMatch) {
        __auto_type e = _t6749.data.SMatch.expr;
__auto_type arms = _t6749.data.SMatch.arms;
#line 2514 "src/racecheck.tr"
        TxCk_expr(self, e, true);
#line 2515 "src/racecheck.tr"
        long long ai = 0LL;
#line 2516 "src/racecheck.tr"
        while ((ai < arms->len)) {
#line 2517 "src/racecheck.tr"
            TxCk_expr(self, ((MatchArm*)List_ptr_get(arms, ai))->guard, true);
#line 2518 "src/racecheck.tr"
            TxCk_pblock(self, ((MatchArm*)List_ptr_get(arms, ai))->body);
#line 2519 "src/racecheck.tr"
            ai = (ai + 1LL);
        }
    } else if (_t6749.tag == Stmt_STry) {
        __auto_type tb = _t6749.data.STry.try_body;
__auto_type catches = _t6749.data.STry.catches;
__auto_type fb = _t6749.data.STry.finally_b;
#line 2521 "src/racecheck.tr"
        TxCk_block(self, tb);
#line 2522 "src/racecheck.tr"
        long long ci = 0LL;
#line 2523 "src/racecheck.tr"
        while ((ci < catches->len)) {
#line 2524 "src/racecheck.tr"
            TxCk_pblock(self, _TR_PTR_DEREF(((CatchClause**)List_ptr_get(catches, ci)))->body);
#line 2525 "src/racecheck.tr"
            ci = (ci + 1LL);
        }
#line 2526 "src/racecheck.tr"
        TxCk_block(self, fb);
    } else if (_t6749.tag == Stmt_SAssert) {
        __auto_type c = _t6749.data.SAssert.cond;
__auto_type m = _t6749.data.SAssert.msg;
#line 2528 "src/racecheck.tr"
        TxCk_expr(self, c, true);
#line 2529 "src/racecheck.tr"
        TxCk_expr(self, m, true);
    } else if (_t6749.tag == Stmt_SWith) {
        __auto_type items = _t6749.data.SWith.items;
__auto_type b = _t6749.data.SWith.body;
#line 2531 "src/racecheck.tr"
        TxCk_exprs(self, items);
#line 2532 "src/racecheck.tr"
        TxCk_block(self, b);
    } else if (_t6749.tag == Stmt_SSpawn) {
        __auto_type e = _t6749.data.SSpawn.expr;
#line 2534 "src/racecheck.tr"
        if ((!_rc_nul(e))) {
#line 2535 "src/racecheck.tr"
            __auto_type _t6756 = _TR_PTR_DEREF(e);
            if (_t6756.tag == Expr_ECall) {
                __auto_type c = _t6756.data.ECall.callee;
__auto_type args = _t6756.data.ECall.args;
#line 2537 "src/racecheck.tr"
                TxCk_expr(self, c, false);
#line 2538 "src/racecheck.tr"
                TxCk_spawn_args(self, args, 0LL);
            } else if (1) {
                __auto_type _ = _t6756;
                TxCk_expr(self, e, true);
            }
        }
    } else if (_t6749.tag == Stmt_STaskGroup) {
        __auto_type b = _t6749.data.STaskGroup.body;
        TxCk_block(self, b);
    } else if (_t6749.tag == Stmt_SGpuBlock) {
        __auto_type b = _t6749.data.SGpuBlock.body;
        TxCk_block(self, b);
    } else if (_t6749.tag == Stmt_SDefer) {
        __auto_type ds = _t6749.data.SDefer.stmt;
#line 2544 "src/racecheck.tr"
        long long sl = self->line;
#line 2545 "src/racecheck.tr"
        self->line = 2147483647LL;
#line 2546 "src/racecheck.tr"
        TxCk_stmt(self, ds);
#line 2547 "src/racecheck.tr"
        self->line = sl;
    } else if (1) {
        __auto_type _ = _t6749;
        /* pass */
    }
}

__attribute__((hot)) void TxCk_func(TxCk* self, FunctionDef* f) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 2551 "src/racecheck.tr"
    { void* _cfn_t6759 = (void*)((void*)List_ptr_new()); void* _cfo_t6759 = (void*)(self->vars); self->vars = (List_ptr*)_cfn_t6759; _tr_ar_coll(_cfo_t6759, ({ static const _TrDropDesc _tdd_t6757 = {_TR_DK_OBJ, 0, _trdrop_TxVar}; static const _TrDropDesc _tdd_t6758 = {_TR_DK_LIST_PTR, &_tdd_t6757, 0}; &_tdd_t6758; })); }
#line 2552 "src/racecheck.tr"
    { void* _cfn_t6761 = (void*)((void*)List_TrStr_new()); void* _cfo_t6761 = (void*)(self->sites); self->sites = (List_TrStr*)_cfn_t6761; _tr_ar_coll(_cfo_t6761, ({ static const _TrDropDesc _tdd_t6760 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6760; })); }
#line 2553 "src/racecheck.tr"
    { void* _cfn_t6763 = (void*)((void*)List_i64_new()); void* _cfo_t6763 = (void*)(self->slines); self->slines = (List_i64*)_cfn_t6763; _tr_ar_coll(_cfo_t6763, ({ static const _TrDropDesc _tdd_t6762 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6762; })); }
#line 2554 "src/racecheck.tr"
    { void* _cfn_t6765 = (void*)((void*)List_i64_new()); void* _cfo_t6765 = (void*)(self->sdepth); self->sdepth = (List_i64*)_cfn_t6765; _tr_ar_coll(_cfo_t6765, ({ static const _TrDropDesc _tdd_t6764 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6764; })); }
#line 2555 "src/racecheck.tr"
    self->depth = 0LL;
#line 2556 "src/racecheck.tr"
    self->line = f->line;
#line 2557 "src/racecheck.tr"
    TxCk_block(self, f->body);
#line 2558 "src/racecheck.tr"
    long long si = 0LL;
#line 2559 "src/racecheck.tr"
    while ((si < self->sites->len)) {
#line 2560 "src/racecheck.tr"
        TrStr n = List_TrStr_get(self->sites, si);
#line 2561 "src/racecheck.tr"
        TxVar* v = ({ __auto_type _ord_t6766 = (TxCk_vi(self, n)); __auto_type _wr = (((TxVar*)List_ptr_get(self->vars, _ord_t6766))); _wr; });
#line 2562 "src/racecheck.tr"
        if ((((v->fresh && ({ __auto_type _ord_t6767 = (v->last); __auto_type _wr = ((_ord_t6767 == List_i64_get(self->slines, si))); _wr; })) && (v->nlast == 1LL)) && ({ __auto_type _ord_t6768 = (List_i64_get(self->sdepth, si)); __auto_type _wr = ((_ord_t6768 == v->depth)); _wr; }))) {
#line 2563 "src/racecheck.tr"
            TrStr key = ({ __auto_type _ord_t6769 = (_tr_strx_concatv((self->file), (_tr_str_lit_len(":", 1LL)))); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6769); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(List_i64_get(self->slines, si))))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (n)); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
#line 2564 "src/racecheck.tr"
            _tr_dict_set(self->out, _tr_strz(key), true);
#line 2565 "src/racecheck.tr"
            if ((!v->conn)) {
#line 2565 "src/racecheck.tr"
                _tr_dict_set(self->disc, _tr_strz(key), true);
            }
            _tr_str_release(key);
        }
#line 2566 "src/racecheck.tr"
        si = (si + 1LL);
        _tr_str_release(n);
    }
}

__attribute__((hot)) TrStr _rc_ident_of(Expr* v) {
#line 27 "src/racecheck.tr"
    if (_rc_nul(v)) {
#line 27 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 28 "src/racecheck.tr"
    __auto_type _t6770 = _TR_PTR_DEREF(v);
    if (_t6770.tag == Expr_EIdent) {
        __auto_type n = _t6770.data.EIdent.name;
        TrStr _trret857 = _tr_str_retain(n);
        return _trret857;
    } else if (1) {
        __auto_type _ = _t6770;
        return _tr_str_lit_len("", 0LL);
    }
}

__attribute__((hot)) bool _rc_spawned(RcCk* ck, TrStr name) {
#line 33 "src/racecheck.tr"
    long long i = 0LL;
#line 34 "src/racecheck.tr"
    while ((i < ck->fns->len)) {
#line 35 "src/racecheck.tr"
        RcFn* f = ((RcFn*)List_ptr_get(ck->fns, i));
#line 36 "src/racecheck.tr"
        long long j = 0LL;
#line 37 "src/racecheck.tr"
        while ((j < f->sites->len)) {
#line 38 "src/racecheck.tr"
            RcSite* st = ((RcSite*)List_ptr_get(f->sites, j));
#line 39 "src/racecheck.tr"
            if (_tr_str_eqv((st->target), (name))) {
#line 39 "src/racecheck.tr"
                return true;
            }
#line 41 "src/racecheck.tr"
            if (((!_tr_str_eqv((st->recv), (_tr_str_lit_len("", 0LL)))) && ({ TrStr _apt_t6771 = _tr_str_retain(st->recv); __auto_type _ord_t6772 = (({ TrStr _tr_cl = (RcCk_lclass(ck, f, _apt_t6771)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _cmpa_t6773 = (({ TrStr _tr_cl = (_ord_t6772); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (st->meth)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _cmpb_t6774 = (name); _Bool _cmpr_t6775 = _tr_str_eqv(_cmpa_t6773, _cmpb_t6774); _tr_str_release(_cmpa_t6773); _cmpr_t6775; })); _tr_str_release(_apt_t6771); _wr; }))) {
#line 41 "src/racecheck.tr"
                return true;
            }
#line 42 "src/racecheck.tr"
            j = (j + 1LL);
        }
#line 43 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 44 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) RcFn* _rc_new_fn(TrStr name, TrStr file, long long line, bool is_lib) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 105 "src/racecheck.tr"
    RcFn* f = ((RcFn*)_tr_obj_alloc(sizeof(RcFn)));
#line 106 "src/racecheck.tr"
    TrStr _sfo_t6776 = f->name;
    f->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t6776);
#line 107 "src/racecheck.tr"
    TrStr _sfo_t6777 = f->file;
    f->file = _tr_str_retain(file);
    _tr_str_release(_sfo_t6777);
#line 108 "src/racecheck.tr"
    f->line = line;
#line 109 "src/racecheck.tr"
    f->is_lib = is_lib;
#line 110 "src/racecheck.tr"
    { void* _cfn_t6779 = (void*)((void*)List_TrStr_new()); void* _cfo_t6779 = (void*)(f->params); f->params = (List_TrStr*)_cfn_t6779; _tr_ar_coll(_cfo_t6779, ({ static const _TrDropDesc _tdd_t6778 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6778; })); }
#line 111 "src/racecheck.tr"
    { void* _cfn_t6781 = (void*)((void*)List_TrStr_new()); void* _cfo_t6781 = (void*)(f->ptypes); f->ptypes = (List_TrStr*)_cfn_t6781; _tr_ar_coll(_cfo_t6781, ({ static const _TrDropDesc _tdd_t6780 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6780; })); }
#line 112 "src/racecheck.tr"
    { void* _cfn_t6783 = (void*)((void*)List_TrStr_new()); void* _cfo_t6783 = (void*)(f->pinner); f->pinner = (List_TrStr*)_cfn_t6783; _tr_ar_coll(_cfo_t6783, ({ static const _TrDropDesc _tdd_t6782 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6782; })); }
#line 113 "src/racecheck.tr"
    { void* _cfn_t6785 = (void*)((void*)List_TrStr_new()); void* _cfo_t6785 = (void*)(f->locals); f->locals = (List_TrStr*)_cfn_t6785; _tr_ar_coll(_cfo_t6785, ({ static const _TrDropDesc _tdd_t6784 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6784; })); }
#line 114 "src/racecheck.tr"
    { void* _cfn_t6787 = (void*)((void*)List_TrStr_new()); void* _cfo_t6787 = (void*)(f->ltn); f->ltn = (List_TrStr*)_cfn_t6787; _tr_ar_coll(_cfo_t6787, ({ static const _TrDropDesc _tdd_t6786 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6786; })); }
#line 115 "src/racecheck.tr"
    { void* _cfn_t6789 = (void*)((void*)List_TrStr_new()); void* _cfo_t6789 = (void*)(f->ltt); f->ltt = (List_TrStr*)_cfn_t6789; _tr_ar_coll(_cfo_t6789, ({ static const _TrDropDesc _tdd_t6788 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6788; })); }
#line 116 "src/racecheck.tr"
    { void* _cfn_t6791 = (void*)((void*)List_TrStr_new()); void* _cfo_t6791 = (void*)(f->ltarg); f->ltarg = (List_TrStr*)_cfn_t6791; _tr_ar_coll(_cfo_t6791, ({ static const _TrDropDesc _tdd_t6790 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6790; })); }
#line 117 "src/racecheck.tr"
    { void* _cfn_t6793 = (void*)((void*)List_i64_new()); void* _cfo_t6793 = (void*)(f->ldepth); f->ldepth = (List_i64*)_cfn_t6793; _tr_ar_coll(_cfo_t6793, ({ static const _TrDropDesc _tdd_t6792 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6792; })); }
#line 118 "src/racecheck.tr"
    { void* _cfn_t6795 = (void*)((void*)List_bool_new()); void* _cfo_t6795 = (void*)(f->wafter); f->wafter = (List_bool*)_cfn_t6795; _tr_ar_coll(_cfo_t6795, ({ static const _TrDropDesc _tdd_t6794 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6794; })); }
#line 119 "src/racecheck.tr"
    { void* _cfn_t6797 = (void*)((void*)List_TrStr_new()); void* _cfo_t6797 = (void*)(f->idents); f->idents = (List_TrStr*)_cfn_t6797; _tr_ar_coll(_cfo_t6797, ({ static const _TrDropDesc _tdd_t6796 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6796; })); }
#line 120 "src/racecheck.tr"
    { void* _cfn_t6799 = (void*)((void*)List_TrStr_new()); void* _cfo_t6799 = (void*)(f->ca_fn); f->ca_fn = (List_TrStr*)_cfn_t6799; _tr_ar_coll(_cfo_t6799, ({ static const _TrDropDesc _tdd_t6798 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6798; })); }
#line 121 "src/racecheck.tr"
    { void* _cfn_t6801 = (void*)((void*)List_i64_new()); void* _cfo_t6801 = (void*)(f->ca_idx); f->ca_idx = (List_i64*)_cfn_t6801; _tr_ar_coll(_cfo_t6801, ({ static const _TrDropDesc _tdd_t6800 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6800; })); }
#line 122 "src/racecheck.tr"
    { void* _cfn_t6803 = (void*)((void*)List_TrStr_new()); void* _cfo_t6803 = (void*)(f->ca_name); f->ca_name = (List_TrStr*)_cfn_t6803; _tr_ar_coll(_cfo_t6803, ({ static const _TrDropDesc _tdd_t6802 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6802; })); }
#line 123 "src/racecheck.tr"
    { void* _cfn_t6805 = (void*)((void*)List_i64_new()); void* _cfo_t6805 = (void*)(f->ca_line); f->ca_line = (List_i64*)_cfn_t6805; _tr_ar_coll(_cfo_t6805, ({ static const _TrDropDesc _tdd_t6804 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6804; })); }
#line 124 "src/racecheck.tr"
    { void* _cfn_t6807 = (void*)((void*)List_TrStr_new()); void* _cfo_t6807 = (void*)(f->fvb_name); f->fvb_name = (List_TrStr*)_cfn_t6807; _tr_ar_coll(_cfo_t6807, ({ static const _TrDropDesc _tdd_t6806 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6806; })); }
#line 125 "src/racecheck.tr"
    { void* _cfn_t6809 = (void*)((void*)List_TrStr_new()); void* _cfo_t6809 = (void*)(f->mca_recv); f->mca_recv = (List_TrStr*)_cfn_t6809; _tr_ar_coll(_cfo_t6809, ({ static const _TrDropDesc _tdd_t6808 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6808; })); }
#line 126 "src/racecheck.tr"
    { void* _cfn_t6811 = (void*)((void*)List_TrStr_new()); void* _cfo_t6811 = (void*)(f->acq); f->acq = (List_TrStr*)_cfn_t6811; _tr_ar_coll(_cfo_t6811, ({ static const _TrDropDesc _tdd_t6810 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6810; })); }
#line 127 "src/racecheck.tr"
    { void* _cfn_t6813 = (void*)((void*)List_TrStr_new()); void* _cfo_t6813 = (void*)(f->pend_held); f->pend_held = (List_TrStr*)_cfn_t6813; _tr_ar_coll(_cfo_t6813, ({ static const _TrDropDesc _tdd_t6812 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6812; })); }
#line 128 "src/racecheck.tr"
    { void* _cfn_t6815 = (void*)((void*)List_TrStr_new()); void* _cfo_t6815 = (void*)(f->pend_fn); f->pend_fn = (List_TrStr*)_cfn_t6815; _tr_ar_coll(_cfo_t6815, ({ static const _TrDropDesc _tdd_t6814 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6814; })); }
#line 129 "src/racecheck.tr"
    { void* _cfn_t6817 = (void*)((void*)List_TrStr_new()); void* _cfo_t6817 = (void*)(f->pend_args); f->pend_args = (List_TrStr*)_cfn_t6817; _tr_ar_coll(_cfo_t6817, ({ static const _TrDropDesc _tdd_t6816 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6816; })); }
#line 130 "src/racecheck.tr"
    { void* _cfn_t6819 = (void*)((void*)List_TrStr_new()); void* _cfo_t6819 = (void*)(f->mca_m); f->mca_m = (List_TrStr*)_cfn_t6819; _tr_ar_coll(_cfo_t6819, ({ static const _TrDropDesc _tdd_t6818 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6818; })); }
#line 131 "src/racecheck.tr"
    { void* _cfn_t6821 = (void*)((void*)List_i64_new()); void* _cfo_t6821 = (void*)(f->mca_idx); f->mca_idx = (List_i64*)_cfn_t6821; _tr_ar_coll(_cfo_t6821, ({ static const _TrDropDesc _tdd_t6820 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6820; })); }
#line 132 "src/racecheck.tr"
    { void* _cfn_t6823 = (void*)((void*)List_TrStr_new()); void* _cfo_t6823 = (void*)(f->mca_name); f->mca_name = (List_TrStr*)_cfn_t6823; _tr_ar_coll(_cfo_t6823, ({ static const _TrDropDesc _tdd_t6822 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6822; })); }
#line 133 "src/racecheck.tr"
    { void* _cfn_t6825 = (void*)((void*)List_TrStr_new()); void* _cfo_t6825 = (void*)(f->fvb_val); f->fvb_val = (List_TrStr*)_cfn_t6825; _tr_ar_coll(_cfo_t6825, ({ static const _TrDropDesc _tdd_t6824 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6824; })); }
#line 134 "src/racecheck.tr"
    { void* _cfn_t6827 = (void*)((void*)List_TrStr_new()); void* _cfo_t6827 = (void*)(f->thr_made); f->thr_made = (List_TrStr*)_cfn_t6827; _tr_ar_coll(_cfo_t6827, ({ static const _TrDropDesc _tdd_t6826 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6826; })); }
#line 135 "src/racecheck.tr"
    { void* _cfn_t6829 = (void*)((void*)List_i64_new()); void* _cfo_t6829 = (void*)(f->thr_line); f->thr_line = (List_i64*)_cfn_t6829; _tr_ar_coll(_cfo_t6829, ({ static const _TrDropDesc _tdd_t6828 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6828; })); }
#line 136 "src/racecheck.tr"
    { void* _cfn_t6831 = (void*)((void*)List_TrStr_new()); void* _cfo_t6831 = (void*)(f->pairs_a); f->pairs_a = (List_TrStr*)_cfn_t6831; _tr_ar_coll(_cfo_t6831, ({ static const _TrDropDesc _tdd_t6830 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6830; })); }
#line 137 "src/racecheck.tr"
    { void* _cfn_t6833 = (void*)((void*)List_TrStr_new()); void* _cfo_t6833 = (void*)(f->pairs_b); f->pairs_b = (List_TrStr*)_cfn_t6833; _tr_ar_coll(_cfo_t6833, ({ static const _TrDropDesc _tdd_t6832 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6832; })); }
#line 138 "src/racecheck.tr"
    { void* _cfn_t6835 = (void*)((void*)List_TrStr_new()); void* _cfo_t6835 = (void*)(f->touched); f->touched = (List_TrStr*)_cfn_t6835; _tr_ar_coll(_cfo_t6835, ({ static const _TrDropDesc _tdd_t6834 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6834; })); }
#line 139 "src/racecheck.tr"
    { void* _cfn_t6837 = (void*)((void*)List_bool_new()); void* _cfo_t6837 = (void*)(f->touched_w); f->touched_w = (List_bool*)_cfn_t6837; _tr_ar_coll(_cfo_t6837, ({ static const _TrDropDesc _tdd_t6836 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6836; })); }
#line 140 "src/racecheck.tr"
    { void* _cfn_t6839 = (void*)((void*)List_bool_new()); void* _cfo_t6839 = (void*)(f->touched_after); f->touched_after = (List_bool*)_cfn_t6839; _tr_ar_coll(_cfo_t6839, ({ static const _TrDropDesc _tdd_t6838 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6838; })); }
#line 141 "src/racecheck.tr"
    { void* _cfn_t6841 = (void*)((void*)List_i64_new()); void* _cfo_t6841 = (void*)(f->touched_line); f->touched_line = (List_i64*)_cfn_t6841; _tr_ar_coll(_cfo_t6841, ({ static const _TrDropDesc _tdd_t6840 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6840; })); }
#line 142 "src/racecheck.tr"
    { void* _cfn_t6843 = (void*)((void*)List_TrStr_new()); void* _cfo_t6843 = (void*)(f->calls); f->calls = (List_TrStr*)_cfn_t6843; _tr_ar_coll(_cfo_t6843, ({ static const _TrDropDesc _tdd_t6842 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6842; })); }
#line 143 "src/racecheck.tr"
    { void* _cfn_t6845 = (void*)((void*)List_TrStr_new()); void* _cfo_t6845 = (void*)(f->vcalls); f->vcalls = (List_TrStr*)_cfn_t6845; _tr_ar_coll(_cfo_t6845, ({ static const _TrDropDesc _tdd_t6844 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6844; })); }
#line 144 "src/racecheck.tr"
    { void* _cfn_t6848 = (void*)((void*)List_ptr_new()); void* _cfo_t6848 = (void*)(f->sites); f->sites = (List_ptr*)_cfn_t6848; _tr_ar_coll(_cfo_t6848, ({ static const _TrDropDesc _tdd_t6846 = {_TR_DK_OBJ, 0, _trdrop_RcSite}; static const _TrDropDesc _tdd_t6847 = {_TR_DK_LIST_PTR, &_tdd_t6846, 0}; &_tdd_t6847; })); }
#line 145 "src/racecheck.tr"
    { void* _cfn_t6850 = (void*)((void*)List_TrStr_new()); void* _cfo_t6850 = (void*)(f->closures); f->closures = (List_TrStr*)_cfn_t6850; _tr_ar_coll(_cfo_t6850, ({ static const _TrDropDesc _tdd_t6849 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6849; })); }
#line 146 "src/racecheck.tr"
    { void* _cfn_t6852 = (void*)((void*)List_TrStr_new()); void* _cfo_t6852 = (void*)(f->shvars); f->shvars = (List_TrStr*)_cfn_t6852; _tr_ar_coll(_cfo_t6852, ({ static const _TrDropDesc _tdd_t6851 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6851; })); }
#line 147 "src/racecheck.tr"
    { void* _cfn_t6854 = (void*)((void*)List_TrStr_new()); void* _cfo_t6854 = (void*)(f->wroot); f->wroot = (List_TrStr*)_cfn_t6854; _tr_ar_coll(_cfo_t6854, ({ static const _TrDropDesc _tdd_t6853 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6853; })); }
#line 148 "src/racecheck.tr"
    { void* _cfn_t6856 = (void*)((void*)List_TrStr_new()); void* _cfo_t6856 = (void*)(f->wprop); f->wprop = (List_TrStr*)_cfn_t6856; _tr_ar_coll(_cfo_t6856, ({ static const _TrDropDesc _tdd_t6855 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6855; })); }
#line 149 "src/racecheck.tr"
    { void* _cfn_t6858 = (void*)((void*)List_TrStr_new()); void* _cfo_t6858 = (void*)(f->mcrecv); f->mcrecv = (List_TrStr*)_cfn_t6858; _tr_ar_coll(_cfo_t6858, ({ static const _TrDropDesc _tdd_t6857 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6857; })); }
#line 150 "src/racecheck.tr"
    { void* _cfn_t6860 = (void*)((void*)List_TrStr_new()); void* _cfo_t6860 = (void*)(f->mcname); f->mcname = (List_TrStr*)_cfn_t6860; _tr_ar_coll(_cfo_t6860, ({ static const _TrDropDesc _tdd_t6859 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6859; })); }
#line 151 "src/racecheck.tr"
    { void* _cfn_t6862 = (void*)((void*)List_TrStr_new()); void* _cfo_t6862 = (void*)(f->msgs); f->msgs = (List_TrStr*)_cfn_t6862; _tr_ar_coll(_cfo_t6862, ({ static const _TrDropDesc _tdd_t6861 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6861; })); }
#line 152 "src/racecheck.tr"
    f->awaits = 0LL;
#line 153 "src/racecheck.tr"
    return f;
}

__attribute__((hot)) bool _rc_sync_ty(TrStr n) {
#line 184 "src/racecheck.tr"
    return (((((((((((((((_tr_str_eqv((n), (_tr_str_lit_len("Atomic", 6LL))) || _tr_str_eqv((n), (_tr_str_lit_len("Mutex", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("RwLock", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Chan", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("ThreadLocal", 11LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Thread", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("ThreadPool", 10LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("AsyncPool", 9LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Shared", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Weak", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("WaitGroup", 9LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Semaphore", 9LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Once", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Barrier", 7LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Condvar", 7LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Channel", 7LL))));
}

__attribute__((hot)) bool _rc_mut_method(TrStr m) {
#line 187 "src/racecheck.tr"
    return (((((((((((((((((_tr_str_eqv((m), (_tr_str_lit_len("push", 4LL))) || _tr_str_eqv((m), (_tr_str_lit_len("pop", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("insert", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("remove", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("clear", 5LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("append", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("extend", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("set", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("add", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("put", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("sort", 4LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("reverse", 7LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("update", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("delete", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("push_back", 9LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("pop_back", 8LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("truncate", 8LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("swap", 4LL))));
}

__attribute__((hot)) bool _rc_idx_has(List_i64* v, long long x) {
#line 190 "src/racecheck.tr"
    long long i = 0LL;
#line 191 "src/racecheck.tr"
    while ((i < v->len)) {
#line 192 "src/racecheck.tr"
        if ((List_i64_get(v, i) == x)) {
#line 192 "src/racecheck.tr"
            return true;
        }
#line 193 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 194 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) bool _rc_has(List_TrStr* v, TrStr s) {
#line 197 "src/racecheck.tr"
    long long i = 0LL;
#line 198 "src/racecheck.tr"
    while ((i < v->len)) {
#line 199 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6863 = (List_TrStr_get(v, i)); TrStr _cmpb_t6864 = (s); _Bool _cmpr_t6865 = _tr_str_eqv(_cmpa_t6863, _cmpb_t6864); _tr_str_release(_cmpa_t6863); _cmpr_t6865; })) {
#line 199 "src/racecheck.tr"
            return true;
        }
#line 200 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 201 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) bool _rc_nul(Expr* p) {
#line 204 "src/racecheck.tr"
    return (((unsigned long long)(p)) == ((unsigned long long)(0LL)));
}

__attribute__((hot)) TrStr _rc_root(Expr* e) {
#line 208 "src/racecheck.tr"
    if (_rc_nul(e)) {
#line 208 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 209 "src/racecheck.tr"
    __auto_type _t6866 = _TR_PTR_DEREF(e);
    if (_t6866.tag == Expr_EIdent) {
        __auto_type n = _t6866.data.EIdent.name;
        TrStr _trret868 = _tr_str_retain(n);
        return _trret868;
    } else if (_t6866.tag == Expr_EPropAccess) {
        __auto_type o = _t6866.data.EPropAccess.obj;
        return _rc_root(o);
    } else if (_t6866.tag == Expr_EIndex) {
        __auto_type o = _t6866.data.EIndex.obj;
        return _rc_root(o);
    } else if (1) {
        __auto_type _ = _t6866;
        return _tr_str_lit_len("", 0LL);
    }
#line 214 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr _rc_first_prop(Expr* e) {
#line 218 "src/racecheck.tr"
    if (_rc_nul(e)) {
#line 218 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 219 "src/racecheck.tr"
    __auto_type _t6867 = _TR_PTR_DEREF(e);
    if (_t6867.tag == Expr_EPropAccess) {
        __auto_type o = _t6867.data.EPropAccess.obj;
__auto_type p = _t6867.data.EPropAccess.prop;
#line 221 "src/racecheck.tr"
        if ((!_rc_nul(o))) {
#line 222 "src/racecheck.tr"
            __auto_type _t6868 = _TR_PTR_DEREF(o);
            if (_t6868.tag == Expr_EIdent) {
                __auto_type _ = _t6868.data.EIdent.name;
                TrStr _trret869 = _tr_str_retain(p);
                return _trret869;
            } else if (1) {
                __auto_type _ = _t6868;
                /* pass */
            }
        }
#line 225 "src/racecheck.tr"
        TrStr _trret870 = _rc_first_prop(o);
        return _trret870;
    } else if (_t6867.tag == Expr_EIndex) {
        __auto_type o = _t6867.data.EIndex.obj;
        return _rc_first_prop(o);
    } else if (1) {
        __auto_type _ = _t6867;
        return _tr_str_lit_len("", 0LL);
    }
#line 228 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr _rc_ctor_name(Expr* v) {
#line 232 "src/racecheck.tr"
    if (_rc_nul(v)) {
#line 232 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 233 "src/racecheck.tr"
    __auto_type _t6869 = _TR_PTR_DEREF(v);
    if (_t6869.tag == Expr_EMethodCall) {
        __auto_type o = _t6869.data.EMethodCall.obj;
        return _rc_root(o);
    } else if (_t6869.tag == Expr_ECall) {
        __auto_type c = _t6869.data.ECall.callee;
        return _rc_root(c);
    } else if (1) {
        __auto_type _ = _t6869;
        return _tr_str_lit_len("", 0LL);
    }
#line 237 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr _rc_ctor_arg(Expr* v) {
#line 241 "src/racecheck.tr"
    if (_rc_nul(v)) {
#line 241 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 242 "src/racecheck.tr"
    __auto_type _t6870 = _TR_PTR_DEREF(v);
    if (_t6870.tag == Expr_EMethodCall) {
        __auto_type o = _t6870.data.EMethodCall.obj;
__auto_type margs = _t6870.data.EMethodCall.args;
#line 244 "src/racecheck.tr"
        if ((!_rc_nul(o))) {
#line 245 "src/racecheck.tr"
            __auto_type _t6871 = _TR_PTR_DEREF(o);
            if (_t6871.tag == Expr_EIndex) {
                __auto_type ix = _t6871.data.EIndex._tr_v_index;
#line 247 "src/racecheck.tr"
                if ((!_rc_nul(ix))) {
#line 248 "src/racecheck.tr"
                    __auto_type _t6872 = _TR_PTR_DEREF(ix);
                    if (_t6872.tag == Expr_EIdent) {
                        __auto_type an = _t6872.data.EIdent.name;
                        TrStr _trret871 = _tr_str_retain(an);
                        return _trret871;
                    } else if (1) {
                        __auto_type _ = _t6872;
                        return _tr_str_lit_len("", 0LL);
                    }
                }
            } else if (_t6871.tag == Expr_EIdent) {
                __auto_type on = _t6871.data.EIdent.name;
#line 253 "src/racecheck.tr"
                if ((_tr_str_eqv((on), (_tr_str_lit_len("Mutex", 5LL))) || _tr_str_eqv((on), (_tr_str_lit_len("RwLock", 6LL))))) {
#line 254 "src/racecheck.tr"
                    if (((margs->len > 0LL) && (!_rc_nul(((Expr*)List_ptr_get(margs, 0LL)))))) {
#line 255 "src/racecheck.tr"
                        __auto_type _t6873 = _TR_PTR_DEREF(((Expr*)List_ptr_get(margs, 0LL)));
                        if (_t6873.tag == Expr_ECall) {
                            __auto_type pc = _t6873.data.ECall.callee;
#line 257 "src/racecheck.tr"
                            if ((!_rc_nul(pc))) {
#line 258 "src/racecheck.tr"
                                __auto_type _t6874 = _TR_PTR_DEREF(pc);
                                if (_t6874.tag == Expr_EIdent) {
                                    __auto_type pcn = _t6874.data.EIdent.name;
                                    TrStr _trret872 = _tr_str_retain(pcn);
                                    return _trret872;
                                } else if (1) {
                                    __auto_type _ = _t6874;
                                    return _tr_str_lit_len("", 0LL);
                                }
                            }
                        } else if (_t6873.tag == Expr_EList) {
                            __auto_type _ = _t6873.data.EList.items;
                            return _tr_str_lit_len("List", 4LL);
                        } else if (_t6873.tag == Expr_EDict) {
                            return _tr_str_lit_len("Dict", 4LL);
                        } else if (1) {
                            __auto_type _ = _t6873;
                            return _tr_str_lit_len("", 0LL);
                        }
                    }
                }
            } else if (1) {
                __auto_type _ = _t6871;
                return _tr_str_lit_len("", 0LL);
            }
        }
    } else if (1) {
        __auto_type _ = _t6870;
        return _tr_str_lit_len("", 0LL);
    }
#line 266 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) long long _rc_dot(TrStr n) {
#line 269 "src/racecheck.tr"
    long long i = 0LL;
#line 270 "src/racecheck.tr"
    while ((i < _tr_str_lenv((n)))) {
#line 271 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6875 = (_tr_str_slicev((n), i, (i + 1LL))); TrStr _cmpb_t6876 = (_tr_str_lit_len(".", 1LL)); _Bool _cmpr_t6877 = _tr_str_eqv(_cmpa_t6875, _cmpb_t6876); _tr_str_release(_cmpa_t6875); _cmpr_t6877; })) {
#line 271 "src/racecheck.tr"
            return i;
        }
#line 272 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 273 "src/racecheck.tr"
    return (0LL - 1LL);
}

__attribute__((hot)) bool _rc_is_thread_spawn(Expr* v) {
#line 276 "src/racecheck.tr"
    if (_rc_nul(v)) {
#line 276 "src/racecheck.tr"
        return false;
    }
#line 277 "src/racecheck.tr"
    __auto_type _t6878 = _TR_PTR_DEREF(v);
    if (_t6878.tag == Expr_EMethodCall) {
        __auto_type o = _t6878.data.EMethodCall.obj;
__auto_type m = _t6878.data.EMethodCall.method;
#line 279 "src/racecheck.tr"
        if ((_tr_str_eqv((m), (_tr_str_lit_len("spawn", 5LL))) && ({ TrStr _cmpa_t6879 = (_rc_root(o)); TrStr _cmpb_t6880 = (_tr_str_lit_len("Thread", 6LL)); _Bool _cmpr_t6881 = _tr_str_eqv(_cmpa_t6879, _cmpb_t6880); _tr_str_release(_cmpa_t6879); _cmpr_t6881; }))) {
#line 279 "src/racecheck.tr"
            return true;
        }
    } else if (1) {
        __auto_type _ = _t6878;
        /* pass */
    }
#line 281 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) bool _rc_is_lambda(Expr* v) {
#line 284 "src/racecheck.tr"
    if (_rc_nul(v)) {
#line 284 "src/racecheck.tr"
        return false;
    }
#line 285 "src/racecheck.tr"
    __auto_type _t6882 = _TR_PTR_DEREF(v);
    if (_t6882.tag == Expr_EClosure) {
        return true;
    } else if (1) {
        __auto_type _ = _t6882;
        return false;
    }
#line 288 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) bool _rc_path_lib(TrStr p) {
#line 2050 "src/racecheck.tr"
    return ((((_tr_str_starts_withv((p), (_tr_str_lit_len("std/", 4LL))) || _tr_str_starts_withv((p), (_tr_str_lit_len("std\\", 4LL)))) || _tr_str_containsv((p), (_tr_str_lit_len("/std/", 5LL)))) || _tr_str_containsv((p), (_tr_str_lit_len("\\std\\", 5LL)))) || _tr_str_containsv((p), (_tr_str_lit_len("/std\\", 5LL))));
}

__attribute__((hot)) bool _rc_ifaces_sendable(ClassDef* c) {
#line 2053 "src/racecheck.tr"
    long long i = 0LL;
#line 2054 "src/racecheck.tr"
    while ((i < c->iface_names->len)) {
#line 2055 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6883 = (List_TrStr_get(c->iface_names, i)); TrStr _cmpb_t6884 = (_tr_str_lit_len("Sendable", 8LL)); _Bool _cmpr_t6885 = _tr_str_eqv(_cmpa_t6883, _cmpb_t6884); _tr_str_release(_cmpa_t6883); _cmpr_t6885; })) {
#line 2055 "src/racecheck.tr"
            return true;
        }
#line 2056 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 2057 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) List_TrStr* check_data_races(Program* prog, List_TrStr* decl_files, TrStr input_path, bool strict) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 2060 "src/racecheck.tr"
    RcCk* ck = ((RcCk*)_tr_obj_alloc(sizeof(RcCk)));
#line 2061 "src/racecheck.tr"
    ck->strict = strict;
#line 2062 "src/racecheck.tr"
    { void* _cfn_t6888 = (void*)(_tr_dict_new(8LL)); void* _cfo_t6888 = (void*)(ck->held_for); ck->held_for = (TrMap*)_cfn_t6888; _tr_ar_coll(_cfo_t6888, ({ static const _TrDropDesc _tdd_t6886 = {_TR_DK_LIST_STR, 0, 0}; static const _TrDropDesc _tdd_t6887 = {_TR_DK_DICT, &_tdd_t6886, 0}; &_tdd_t6887; })); }
#line 2063 "src/racecheck.tr"
    { void* _cfn_t6891 = (void*)((void*)List_ptr_new()); void* _cfo_t6891 = (void*)(ck->fns); ck->fns = (List_ptr*)_cfn_t6891; _tr_ar_coll(_cfo_t6891, ({ static const _TrDropDesc _tdd_t6889 = {_TR_DK_OBJ, 0, _trdrop_RcFn}; static const _TrDropDesc _tdd_t6890 = {_TR_DK_LIST_PTR, &_tdd_t6889, 0}; &_tdd_t6890; })); }
#line 2064 "src/racecheck.tr"
    { void* _cfn_t6894 = (void*)((void*)List_ptr_new()); void* _cfo_t6894 = (void*)(ck->classes); ck->classes = (List_ptr*)_cfn_t6894; _tr_ar_coll(_cfo_t6894, ({ static const _TrDropDesc _tdd_t6892 = {_TR_DK_OBJ, 0, _trdrop_ClassDef}; static const _TrDropDesc _tdd_t6893 = {_TR_DK_LIST_PTR, &_tdd_t6892, 0}; &_tdd_t6893; })); }
#line 2065 "src/racecheck.tr"
    { void* _cfn_t6896 = (void*)((void*)List_bool_new()); void* _cfo_t6896 = (void*)(ck->class_lib); ck->class_lib = (List_bool*)_cfn_t6896; _tr_ar_coll(_cfo_t6896, ({ static const _TrDropDesc _tdd_t6895 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6895; })); }
#line 2066 "src/racecheck.tr"
    { void* _cfn_t6898 = (void*)((void*)List_TrStr_new()); void* _cfo_t6898 = (void*)(ck->gnames); ck->gnames = (List_TrStr*)_cfn_t6898; _tr_ar_coll(_cfo_t6898, ({ static const _TrDropDesc _tdd_t6897 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6897; })); }
#line 2067 "src/racecheck.tr"
    { void* _cfn_t6900 = (void*)((void*)List_TrStr_new()); void* _cfo_t6900 = (void*)(ck->gfiles); ck->gfiles = (List_TrStr*)_cfn_t6900; _tr_ar_coll(_cfo_t6900, ({ static const _TrDropDesc _tdd_t6899 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6899; })); }
#line 2068 "src/racecheck.tr"
    { void* _cfn_t6902 = (void*)((void*)List_bool_new()); void* _cfo_t6902 = (void*)(ck->gsync); ck->gsync = (List_bool*)_cfn_t6902; _tr_ar_coll(_cfo_t6902, ({ static const _TrDropDesc _tdd_t6901 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6901; })); }
#line 2069 "src/racecheck.tr"
    { void* _cfn_t6904 = (void*)((void*)List_TrStr_new()); void* _cfo_t6904 = (void*)(ck->gtn); ck->gtn = (List_TrStr*)_cfn_t6904; _tr_ar_coll(_cfo_t6904, ({ static const _TrDropDesc _tdd_t6903 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6903; })); }
#line 2070 "src/racecheck.tr"
    { void* _cfn_t6906 = (void*)((void*)List_TrStr_new()); void* _cfo_t6906 = (void*)(ck->gtarg); ck->gtarg = (List_TrStr*)_cfn_t6906; _tr_ar_coll(_cfo_t6906, ({ static const _TrDropDesc _tdd_t6905 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6905; })); }
#line 2071 "src/racecheck.tr"
    { void* _cfn_t6908 = (void*)((void*)List_TrStr_new()); void* _cfo_t6908 = (void*)(ck->msgs); ck->msgs = (List_TrStr*)_cfn_t6908; _tr_ar_coll(_cfo_t6908, ({ static const _TrDropDesc _tdd_t6907 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6907; })); }
#line 2072 "src/racecheck.tr"
    { void* _cfn_t6910 = (void*)((void*)List_TrStr_new()); void* _cfo_t6910 = (void*)(ck->rnote); ck->rnote = (List_TrStr*)_cfn_t6910; _tr_ar_coll(_cfo_t6910, ({ static const _TrDropDesc _tdd_t6909 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6909; })); }
#line 2073 "src/racecheck.tr"
    { void* _cfn_t6912 = (void*)((void*)List_i64_new()); void* _cfo_t6912 = (void*)(ck->vtaken); ck->vtaken = (List_i64*)_cfn_t6912; _tr_ar_coll(_cfo_t6912, ({ static const _TrDropDesc _tdd_t6911 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6911; })); }
#line 2074 "src/racecheck.tr"
    ck->vtaken_ok = false;
#line 2075 "src/racecheck.tr"
    { void* _cfn_t6914 = (void*)(_tr_dict_new(1LL)); void* _cfo_t6914 = (void*)(ck->fnmap); ck->fnmap = (TrMap*)_cfn_t6914; _tr_ar_coll(_cfo_t6914, ({ static const _TrDropDesc _tdd_t6913 = {_TR_DK_DICT, 0, 0}; &_tdd_t6913; })); }
#line 2076 "src/racecheck.tr"
    { void* _cfn_t6916 = (void*)((void*)List_TrStr_new()); void* _cfo_t6916 = (void*)(ck->top_idents); ck->top_idents = (List_TrStr*)_cfn_t6916; _tr_ar_coll(_cfo_t6916, ({ static const _TrDropDesc _tdd_t6915 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6915; })); }
#line 2077 "src/racecheck.tr"
    { void* _cfn_t6918 = (void*)(_tr_dict_new(1LL)); void* _cfo_t6918 = (void*)(ck->tparam); ck->tparam = (TrMap*)_cfn_t6918; _tr_ar_coll(_cfo_t6918, ({ static const _TrDropDesc _tdd_t6917 = {_TR_DK_DICT, 0, 0}; &_tdd_t6917; })); }
#line 2078 "src/racecheck.tr"
    { void* _cfn_t6920 = (void*)(_tr_dict_new(1LL)); void* _cfo_t6920 = (void*)(ck->fa_seen); ck->fa_seen = (TrMap*)_cfn_t6920; _tr_ar_coll(_cfo_t6920, ({ static const _TrDropDesc _tdd_t6919 = {_TR_DK_DICT, 0, 0}; &_tdd_t6919; })); }
#line 2079 "src/racecheck.tr"
    { void* _cfn_t6922 = (void*)((void*)List_TrStr_new()); void* _cfo_t6922 = (void*)(ck->fvs_key); ck->fvs_key = (List_TrStr*)_cfn_t6922; _tr_ar_coll(_cfo_t6922, ({ static const _TrDropDesc _tdd_t6921 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6921; })); }
#line 2080 "src/racecheck.tr"
    { void* _cfn_t6924 = (void*)((void*)List_TrStr_new()); void* _cfo_t6924 = (void*)(ck->fvs_val); ck->fvs_val = (List_TrStr*)_cfn_t6924; _tr_ar_coll(_cfo_t6924, ({ static const _TrDropDesc _tdd_t6923 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6923; })); }
#line 2081 "src/racecheck.tr"
    ck->fv_unknown = false;
#line 2082 "src/racecheck.tr"
    TrStr _sfo_t6925 = ck->lk_kind;
    ck->lk_kind = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t6925);
#line 2083 "src/racecheck.tr"
    RcFn* _cltmp_t6926 = _rc_new_fn(_tr_str_lit_len("", 0LL), input_path, 0LL, true);
    _tr_obj_release(ck->cur, _trdrop_RcFn);
    ck->cur = _cltmp_t6926;
#line 2084 "src/racecheck.tr"
    RcFn* _cltmp_t6927 = _rc_new_fn(_tr_str_lit_len("", 0LL), input_path, 0LL, true);
    _tr_obj_release(ck->cur, _trdrop_RcFn);
    ck->cur = _cltmp_t6927;
#line 2085 "src/racecheck.tr"
    long long i = 0LL;
#line 2086 "src/racecheck.tr"
    while ((i < prog->decls->len)) {
#line 2087 "src/racecheck.tr"
        TrStr dfc = _tr_str_retain(input_path);
#line 2088 "src/racecheck.tr"
        if ((decl_files->len == prog->decls->len)) {
#line 2088 "src/racecheck.tr"
            TrStr _strtmp_t6928 = List_TrStr_get(decl_files, i);
            _tr_str_release(dfc);
            dfc = _strtmp_t6928;
        }
#line 2089 "src/racecheck.tr"
        __auto_type _t6929 = _TR_PTR_DEREF(((Decl*)List_ptr_get(prog->decls, i)));
        if (_t6929.tag == Decl_DClass) {
            __auto_type c = _t6929.data.DClass.cls;
#line 2091 "src/racecheck.tr"
            List_ptr_append(ck->classes, _tr_obj_retain(c));
#line 2092 "src/racecheck.tr"
            ({ __auto_type _ord_t6930 = (_rc_path_lib(dfc)); List_bool_append(ck->class_lib, _ord_t6930); });
#line 2093 "src/racecheck.tr"
            if ((!_rc_path_lib(dfc))) {
#line 2094 "src/racecheck.tr"
                long long fq = 0LL;
#line 2095 "src/racecheck.tr"
                while ((fq < c->fields->len)) {
#line 2096 "src/racecheck.tr"
                    ({ __auto_type _ord_t6931 = (((FieldDef*)List_ptr_get(c->fields, fq))->ty); __auto_type _ord_t6932 = (c->line); RcCk_ty_check(ck, _ord_t6931, dfc, _ord_t6932); });
#line 2097 "src/racecheck.tr"
                    fq = (fq + 1LL);
                }
            }
        } else if (_t6929.tag == Decl_DActor) {
            __auto_type c2 = _t6929.data.DActor.cls;
#line 2099 "src/racecheck.tr"
            List_ptr_append(ck->classes, _tr_obj_retain(c2));
#line 2100 "src/racecheck.tr"
            ({ __auto_type _ord_t6933 = (_rc_path_lib(dfc)); List_bool_append(ck->class_lib, _ord_t6933); });
        } else if (1) {
            __auto_type _ = _t6929;
            /* pass */
        }
#line 2102 "src/racecheck.tr"
        i = (i + 1LL);
        _tr_str_release(dfc);
    }
#line 2103 "src/racecheck.tr"
    i = 0LL;
#line 2104 "src/racecheck.tr"
    while ((i < prog->decls->len)) {
#line 2105 "src/racecheck.tr"
        TrStr df = _tr_str_retain(input_path);
#line 2106 "src/racecheck.tr"
        if ((decl_files->len == prog->decls->len)) {
#line 2106 "src/racecheck.tr"
            TrStr _strtmp_t6934 = List_TrStr_get(decl_files, i);
            _tr_str_release(df);
            df = _strtmp_t6934;
        }
#line 2107 "src/racecheck.tr"
        bool lib = _rc_path_lib(df);
#line 2108 "src/racecheck.tr"
        __auto_type _t6935 = _TR_PTR_DEREF(((Decl*)List_ptr_get(prog->decls, i)));
        if (_t6935.tag == Decl_DTopLevelStmt) {
            __auto_type sp = _t6935.data.DTopLevelStmt.stmt;
#line 2110 "src/racecheck.tr"
            if ((!lib)) {
#line 2112 "src/racecheck.tr"
                RcFn* tsv = _tr_obj_retain(ck->cur);
#line 2113 "src/racecheck.tr"
                RcFn* tmpf = _rc_new_fn(_tr_str_lit_len("", 0LL), df, 0LL, true);
#line 2114 "src/racecheck.tr"
                RcFn* _cltmp_t6936 = _tr_obj_retain(tmpf);
                _tr_obj_release(ck->cur, _trdrop_RcFn);
                ck->cur = _cltmp_t6936;
#line 2115 "src/racecheck.tr"
                RcCk_stmt(ck, sp);
#line 2116 "src/racecheck.tr"
                RcFn* _cltmp_t6937 = _tr_obj_retain(tsv);
                _tr_obj_release(ck->cur, _trdrop_RcFn);
                ck->cur = _cltmp_t6937;
#line 2117 "src/racecheck.tr"
                long long tk = 0LL;
#line 2118 "src/racecheck.tr"
                while ((tk < tmpf->idents->len)) {
#line 2119 "src/racecheck.tr"
                    ({ TrStr _ord_t6938 = (List_TrStr_get(tmpf->idents, tk)); List_TrStr_append(ck->top_idents, _ord_t6938); _tr_str_release(_ord_t6938); });
#line 2120 "src/racecheck.tr"
                    tk = (tk + 1LL);
                }
                _tr_obj_release(tsv, _trdrop_RcFn);
                _tr_obj_release(tmpf, _trdrop_RcFn);
            }
#line 2121 "src/racecheck.tr"
            __auto_type _t6939 = _TR_PTR_DEREF(sp);
            if (_t6939.tag == Stmt_SLet) {
                __auto_type name = _t6939.data.SLet.name;
__auto_type is_mut = _t6939.data.SLet.is_mut;
__auto_type is_const = _t6939.data.SLet.is_const;
__auto_type ty = _t6939.data.SLet.ty;
__auto_type v = _t6939.data.SLet.val;
#line 2123 "src/racecheck.tr"
                if ((!lib)) {
#line 2123 "src/racecheck.tr"
                    RcCk_add_global(ck, name, is_mut, is_const, ty, v, df);
                }
            } else if (_t6939.tag == Stmt_SAssign) {
                __auto_type tg = _t6939.data.SAssign.target;
__auto_type v3 = _t6939.data.SAssign.val;
#line 2126 "src/racecheck.tr"
                if (((!lib) && (!_rc_nul(tg)))) {
#line 2127 "src/racecheck.tr"
                    __auto_type _t6940 = _TR_PTR_DEREF(tg);
                    if (_t6940.tag == Expr_EIdent) {
                        __auto_type gn = _t6940.data.EIdent.name;
                        RcCk_add_global(ck, gn, false, false, (AstType**)(0LL), v3, df);
                    } else if (1) {
                        __auto_type _ = _t6940;
                        /* pass */
                    }
                }
            } else if (1) {
                __auto_type _ = _t6939;
                /* pass */
            }
        } else if (1) {
            __auto_type _ = _t6935;
            /* pass */
        }
#line 2132 "src/racecheck.tr"
        i = (i + 1LL);
        _tr_str_release(df);
    }
#line 2133 "src/racecheck.tr"
    i = 0LL;
#line 2134 "src/racecheck.tr"
    while ((i < prog->decls->len)) {
#line 2135 "src/racecheck.tr"
        TrStr df2 = _tr_str_retain(input_path);
#line 2136 "src/racecheck.tr"
        if ((decl_files->len == prog->decls->len)) {
#line 2136 "src/racecheck.tr"
            TrStr _strtmp_t6941 = List_TrStr_get(decl_files, i);
            _tr_str_release(df2);
            df2 = _strtmp_t6941;
        }
#line 2137 "src/racecheck.tr"
        bool lib2 = _rc_path_lib(df2);
#line 2138 "src/racecheck.tr"
        __auto_type _t6942 = _TR_PTR_DEREF(((Decl*)List_ptr_get(prog->decls, i)));
        if (_t6942.tag == Decl_DFunction) {
            __auto_type f = _t6942.data.DFunction.func;
            RcCk_add_fn(ck, f, df2, lib2);
        } else if (_t6942.tag == Decl_DClass) {
            __auto_type c3 = _t6942.data.DClass.cls;
#line 2141 "src/racecheck.tr"
            long long mi = 0LL;
#line 2142 "src/racecheck.tr"
            while ((mi < c3->methods->len)) {
#line 2143 "src/racecheck.tr"
                ({ __auto_type _ord_t6943 = (((FunctionDef*)List_ptr_get(c3->methods, mi))); __auto_type _ord_t6944 = (c3->name); RcCk_add_method(ck, _ord_t6943, _ord_t6944, df2, lib2); });
#line 2144 "src/racecheck.tr"
                mi = (mi + 1LL);
            }
        } else if (_t6942.tag == Decl_DActor) {
            __auto_type c4 = _t6942.data.DActor.cls;
#line 2146 "src/racecheck.tr"
            long long mi2 = 0LL;
#line 2147 "src/racecheck.tr"
            while ((mi2 < c4->methods->len)) {
#line 2148 "src/racecheck.tr"
                ({ __auto_type _ord_t6945 = (((FunctionDef*)List_ptr_get(c4->methods, mi2))); __auto_type _ord_t6946 = (c4->name); RcCk_add_method(ck, _ord_t6945, _ord_t6946, df2, lib2); });
#line 2149 "src/racecheck.tr"
                mi2 = (mi2 + 1LL);
            }
        } else if (_t6942.tag == Decl_DExtend) {
            __auto_type tgt = _t6942.data.DExtend.target;
__auto_type methods = _t6942.data.DExtend.methods;
#line 2151 "src/racecheck.tr"
            long long mi3 = 0LL;
#line 2152 "src/racecheck.tr"
            while ((mi3 < methods->len)) {
#line 2153 "src/racecheck.tr"
                RcCk_add_method(ck, ((FunctionDef*)List_ptr_get(methods, mi3)), tgt, df2, lib2);
#line 2154 "src/racecheck.tr"
                mi3 = (mi3 + 1LL);
            }
        } else if (1) {
            __auto_type _ = _t6942;
            /* pass */
        }
#line 2156 "src/racecheck.tr"
        i = (i + 1LL);
        _tr_str_release(df2);
    }
#line 2157 "src/racecheck.tr"
    i = 0LL;
#line 2158 "src/racecheck.tr"
    while ((i < ck->fns->len)) {
#line 2159 "src/racecheck.tr"
        RcFn* f = ((RcFn*)List_ptr_get(ck->fns, i));
#line 2160 "src/racecheck.tr"
        if ((!f->is_lib)) {
#line 2161 "src/racecheck.tr"
            long long mj = 0LL;
#line 2162 "src/racecheck.tr"
            while ((mj < f->msgs->len)) {
#line 2163 "src/racecheck.tr"
                ({ TrStr _ord_t6947 = (List_TrStr_get(f->msgs, mj)); List_TrStr_append(ck->msgs, _ord_t6947); _tr_str_release(_ord_t6947); });
#line 2164 "src/racecheck.tr"
                mj = (mj + 1LL);
            }
#line 2165 "src/racecheck.tr"
            long long sj = 0LL;
#line 2166 "src/racecheck.tr"
            while ((sj < f->sites->len)) {
#line 2167 "src/racecheck.tr"
                RcCk_analyze_site(ck, f, ((RcSite*)List_ptr_get(f->sites, sj)));
#line 2168 "src/racecheck.tr"
                sj = (sj + 1LL);
            }
        }
#line 2169 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 2170 "src/racecheck.tr"
    RcCk_thread_params(ck);
#line 2171 "src/racecheck.tr"
    RcCk_check_thread_fn_args(ck);
#line 2172 "src/racecheck.tr"
    RcCk_lock_summaries(ck);
#line 2174 "src/racecheck.tr"
    long long pi = 0LL;
#line 2175 "src/racecheck.tr"
    while ((pi < ck->fns->len)) {
#line 2176 "src/racecheck.tr"
        RcFn* pf = ((RcFn*)List_ptr_get(ck->fns, pi));
#line 2177 "src/racecheck.tr"
        long long pk = 0LL;
#line 2178 "src/racecheck.tr"
        while ((pk < pf->pairs_a->len)) {
#line 2179 "src/racecheck.tr"
            long long qi = (pi + 1LL);
#line 2180 "src/racecheck.tr"
            while ((qi < ck->fns->len)) {
#line 2181 "src/racecheck.tr"
                RcFn* qf = ((RcFn*)List_ptr_get(ck->fns, qi));
#line 2182 "src/racecheck.tr"
                long long qk = 0LL;
#line 2183 "src/racecheck.tr"
                while ((qk < qf->pairs_a->len)) {
#line 2184 "src/racecheck.tr"
                    if ((((({ __auto_type _ord_t6948 = (List_TrStr_get(qf->pairs_a, qk)); __auto_type _wr = (({ TrStr _cmpa_t6949 = (_ord_t6948); TrStr _cmpb_t6950 = (List_TrStr_get(pf->pairs_b, pk)); _Bool _cmpr_t6951 = _tr_str_eqv(_cmpa_t6949, _cmpb_t6950); _tr_str_release(_cmpa_t6949); _tr_str_release(_cmpb_t6950); _cmpr_t6951; })); _wr; }) && ({ __auto_type _ord_t6952 = (List_TrStr_get(qf->pairs_b, qk)); __auto_type _wr = (({ TrStr _cmpa_t6953 = (_ord_t6952); TrStr _cmpb_t6954 = (List_TrStr_get(pf->pairs_a, pk)); _Bool _cmpr_t6955 = _tr_str_eqv(_cmpa_t6953, _cmpb_t6954); _tr_str_release(_cmpa_t6953); _tr_str_release(_cmpb_t6954); _cmpr_t6955; })); _wr; })) && (!_tr_str_starts_withv((List_TrStr_get(pf->pairs_a, pk)), (_tr_str_lit_len("@", 1LL))))) && (!_tr_str_starts_withv((List_TrStr_get(pf->pairs_b, pk)), (_tr_str_lit_len("@", 1LL)))))) {
#line 2188 "src/racecheck.tr"
                        TrStr inv_pre = _tr_str_lit_len("W|", 2LL);
#line 2189 "src/racecheck.tr"
                        if ((({ TrStr _apt_t6956 = _tr_str_retain(pf->name); __auto_type _wr = (_rc_spawned(ck, _apt_t6956)); _tr_str_release(_apt_t6956); _wr; }) && ({ TrStr _apt_t6957 = _tr_str_retain(qf->name); __auto_type _wr = (_rc_spawned(ck, _apt_t6957)); _tr_str_release(_apt_t6957); _wr; }))) {
#line 2189 "src/racecheck.tr"
                            TrStr _strtmp_t6958 = _tr_str_lit_len("", 0LL);
                            _tr_str_release(inv_pre);
                            inv_pre = _strtmp_t6958;
                        }
#line 2190 "src/racecheck.tr"
                        ({ __auto_type _ord_t6959 = (({ TrStr _tr_cl = (_tr_strx_concatv((inv_pre), (pf->file))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6960 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6959); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pf->line)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [T-9] lock-order inversion: '", 31LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6961 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6960); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (pf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' locks '", 9LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6962 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6961); TrStr _tr_cr = (List_TrStr_get(pf->pairs_a, pk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' then '", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6963 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6962); TrStr _tr_cr = (List_TrStr_get(pf->pairs_b, pk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', but '", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t6964 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6963); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (qf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' locks them in the opposite order: two threads running them can deadlock.\n      FIX: always acquire the mutexes in one global order.", 133LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(ck->msgs, _ord_t6964); _tr_str_release(_ord_t6964); });
                        _tr_str_release(inv_pre);
                    }
#line 2191 "src/racecheck.tr"
                    qk = (qk + 1LL);
                }
#line 2192 "src/racecheck.tr"
                qi = (qi + 1LL);
            }
#line 2193 "src/racecheck.tr"
            pk = (pk + 1LL);
        }
#line 2194 "src/racecheck.tr"
        pi = (pi + 1LL);
    }
#line 2195 "src/racecheck.tr"
    _rc_param_lock_order(ck);
#line 2196 "src/racecheck.tr"
    return ((List_TrStr*)_tr_coll_retain(ck->msgs));
}

__attribute__((hot)) TrStr _rc_site_lock(RcCk* ck, RcFn* f, RcSite* s, TrStr key, long long off) {
#line 2201 "src/racecheck.tr"
    if ((!_tr_str_starts_withv((key), (_tr_str_lit_len("@", 1LL))))) {
#line 2201 "src/racecheck.tr"
        return _tr_str_retain(key);
    }
#line 2202 "src/racecheck.tr"
    long long idx = (_tr_str_to_int(_tr_strz(_tr_str_slicev((key), 1LL, _tr_str_lenv((key))))) - off);
#line 2203 "src/racecheck.tr"
    if ((((idx < 0LL) || (idx >= s->args->len)) || _rc_nul(((Expr*)List_ptr_get(s->args, idx))))) {
#line 2203 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 2204 "src/racecheck.tr"
    TrStr an = _rc_ident_of(((Expr*)List_ptr_get(s->args, idx)));
#line 2205 "src/racecheck.tr"
    if (_tr_str_eqv((an), (_tr_str_lit_len("", 0LL)))) {
#line 2207 "src/racecheck.tr"
        __auto_type _t6965 = _TR_PTR_DEREF(((Expr*)List_ptr_get(s->args, idx)));
        if (_t6965.tag == Expr_EMethodCall) {
            __auto_type co = _t6965.data.EMethodCall.obj;
__auto_type cm = _t6965.data.EMethodCall.method;
__auto_type cargs = _t6965.data.EMethodCall.args;
#line 2209 "src/racecheck.tr"
            if ((_tr_str_eqv((cm), (_tr_str_lit_len("clone", 5LL))) && (cargs->len == 0LL))) {
#line 2209 "src/racecheck.tr"
                TrStr _strtmp_t6966 = _rc_ident_of(co);
                _tr_str_release(an);
                an = _strtmp_t6966;
            }
        } else if (1) {
            __auto_type _ = _t6965;
            /* pass */
        }
    }
#line 2211 "src/racecheck.tr"
    if (_tr_str_eqv((an), (_tr_str_lit_len("", 0LL)))) {
#line 2211 "src/racecheck.tr"
        _tr_str_release(an);
        return _tr_str_lit_len("", 0LL);
    }
#line 2212 "src/racecheck.tr"
    if ((_rc_has(f->locals, an) || _rc_has(f->params, an))) {
#line 2212 "src/racecheck.tr"
        TrStr _trret883 = ({ TrStr _tr_cl = (_tr_strx_concatv((f->name), (_tr_str_lit_len("::", 2LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (an)); _tr_str_release(_tr_cl); _tr_cres; });
        _tr_str_release(an);
        return _trret883;
    }
#line 2213 "src/racecheck.tr"
    TrStr _trret884 = _tr_str_retain(an);
    _tr_str_release(an);
    return _trret884;
#line 2214 "src/racecheck.tr"
    _tr_str_release(an);
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr _rc_lock_show(TrStr n) {
#line 2217 "src/racecheck.tr"
    long long i = 0LL;
#line 2218 "src/racecheck.tr"
    while (((i + 1LL) < _tr_str_lenv((n)))) {
#line 2219 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6967 = (_tr_str_slicev((n), i, (i + 2LL))); TrStr _cmpb_t6968 = (_tr_str_lit_len("::", 2LL)); _Bool _cmpr_t6969 = _tr_str_eqv(_cmpa_t6967, _cmpb_t6968); _tr_str_release(_cmpa_t6967); _cmpr_t6969; })) {
#line 2219 "src/racecheck.tr"
            return _tr_str_slicev((n), (i + 2LL), _tr_str_lenv((n)));
        }
#line 2220 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 2221 "src/racecheck.tr"
    return _tr_str_retain(n);
}

__attribute__((hot)) void _rc_param_lock_order(RcCk* ck) {
#line 2226 "src/racecheck.tr"
    List_TrStr* ea = (void*)List_TrStr_new();
#line 2227 "src/racecheck.tr"
    List_TrStr* eb = (void*)List_TrStr_new();
#line 2228 "src/racecheck.tr"
    List_bool* ep = (void*)List_bool_new();
#line 2229 "src/racecheck.tr"
    List_i64* esite = (void*)List_i64_new();
#line 2230 "src/racecheck.tr"
    List_bool* eloop = (void*)List_bool_new();
#line 2231 "src/racecheck.tr"
    List_TrStr* ewho = (void*)List_TrStr_new();
#line 2232 "src/racecheck.tr"
    List_TrStr* eloc = (void*)List_TrStr_new();
#line 2233 "src/racecheck.tr"
    long long sid = 0LL;
#line 2234 "src/racecheck.tr"
    long long fi = 0LL;
#line 2235 "src/racecheck.tr"
    while ((fi < ck->fns->len)) {
#line 2236 "src/racecheck.tr"
        RcFn* f = ((RcFn*)List_ptr_get(ck->fns, fi));
#line 2237 "src/racecheck.tr"
        if ((!f->is_lib)) {
#line 2238 "src/racecheck.tr"
            long long sj = 0LL;
#line 2239 "src/racecheck.tr"
            while ((sj < f->sites->len)) {
#line 2240 "src/racecheck.tr"
                RcSite* s = ((RcSite*)List_ptr_get(f->sites, sj));
#line 2241 "src/racecheck.tr"
                sid = (sid + 1LL);
#line 2242 "src/racecheck.tr"
                TrStr tname = _tr_str_retain(s->target);
#line 2243 "src/racecheck.tr"
                if ((!_tr_str_eqv((s->recv), (_tr_str_lit_len("", 0LL))))) {
#line 2244 "src/racecheck.tr"
                    TrStr cn = ({ TrStr _apt_t6970 = _tr_str_retain(s->recv); __auto_type _wr = (RcCk_lclass(ck, f, _apt_t6970)); _tr_str_release(_apt_t6970); _wr; });
#line 2245 "src/racecheck.tr"
                    TrStr _strtmp_t6971 = _tr_str_lit_len("", 0LL);
                    _tr_str_release(tname);
                    tname = _strtmp_t6971;
#line 2246 "src/racecheck.tr"
                    if ((!_tr_str_eqv((cn), (_tr_str_lit_len("", 0LL))))) {
#line 2246 "src/racecheck.tr"
                        TrStr _strtmp_t6972 = ({ TrStr _tr_cl = (_tr_strx_concatv((cn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->meth)); _tr_str_release(_tr_cl); _tr_cres; });
                        _tr_str_release(tname);
                        tname = _strtmp_t6972;
                    }
                    _tr_str_release(cn);
                }
#line 2247 "src/racecheck.tr"
                long long ti = (0LL - 1LL);
#line 2248 "src/racecheck.tr"
                if ((!_tr_str_eqv((tname), (_tr_str_lit_len("", 0LL))))) {
#line 2248 "src/racecheck.tr"
                    ti = RcCk_find_fn(ck, tname);
                }
#line 2249 "src/racecheck.tr"
                if ((ti >= 0LL)) {
#line 2250 "src/racecheck.tr"
                    RcFn* tf = ((RcFn*)List_ptr_get(ck->fns, ti));
#line 2251 "src/racecheck.tr"
                    long long off = 0LL;
#line 2252 "src/racecheck.tr"
                    if (((tf->params->len > 0LL) && ({ TrStr _cmpa_t6973 = (List_TrStr_get(tf->params, 0LL)); TrStr _cmpb_t6974 = (_tr_str_lit_len("self", 4LL)); _Bool _cmpr_t6975 = _tr_str_eqv(_cmpa_t6973, _cmpb_t6974); _tr_str_release(_cmpa_t6973); _cmpr_t6975; }))) {
#line 2252 "src/racecheck.tr"
                        off = 1LL;
                    }
#line 2253 "src/racecheck.tr"
                    long long pk = 0LL;
#line 2254 "src/racecheck.tr"
                    while ((pk < tf->pairs_a->len)) {
#line 2255 "src/racecheck.tr"
                        TrStr ka = List_TrStr_get(tf->pairs_a, pk);
#line 2256 "src/racecheck.tr"
                        TrStr kb = List_TrStr_get(tf->pairs_b, pk);
#line 2257 "src/racecheck.tr"
                        TrStr ca = _rc_site_lock(ck, f, s, ka, off);
#line 2258 "src/racecheck.tr"
                        TrStr cb = _rc_site_lock(ck, f, s, kb, off);
#line 2259 "src/racecheck.tr"
                        if ((((!_tr_str_eqv((ca), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((cb), (_tr_str_lit_len("", 0LL))))) && (!_tr_str_eqv((ca), (cb))))) {
#line 2260 "src/racecheck.tr"
                            List_TrStr_append(ea, ca);
#line 2261 "src/racecheck.tr"
                            List_TrStr_append(eb, cb);
#line 2262 "src/racecheck.tr"
                            List_bool_append(ep, (_tr_str_starts_withv((ka), (_tr_str_lit_len("@", 1LL))) || _tr_str_starts_withv((kb), (_tr_str_lit_len("@", 1LL)))));
#line 2263 "src/racecheck.tr"
                            List_i64_append(esite, sid);
#line 2264 "src/racecheck.tr"
                            List_bool_append(eloop, s->in_loop);
#line 2265 "src/racecheck.tr"
                            List_TrStr_append(ewho, tname);
#line 2266 "src/racecheck.tr"
                            ({ __auto_type _ord_t6976 = (_tr_strx_concatv((f->file), (_tr_str_lit_len(":", 1LL)))); TrStr _at_t6977 = (({ TrStr _tr_cl = (_ord_t6976); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s->line)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(eloc, _at_t6977); _tr_str_release(_at_t6977); });
                        }
#line 2267 "src/racecheck.tr"
                        pk = (pk + 1LL);
                        _tr_str_release(ka);
                        _tr_str_release(kb);
                        _tr_str_release(ca);
                        _tr_str_release(cb);
                    }
                }
#line 2268 "src/racecheck.tr"
                sj = (sj + 1LL);
                _tr_str_release(tname);
            }
        }
#line 2269 "src/racecheck.tr"
        fi = (fi + 1LL);
    }
#line 2270 "src/racecheck.tr"
    long long i = 0LL;
#line 2271 "src/racecheck.tr"
    while ((i < ea->len)) {
#line 2272 "src/racecheck.tr"
        long long j = (i + 1LL);
#line 2273 "src/racecheck.tr"
        while ((j < ea->len)) {
#line 2274 "src/racecheck.tr"
            if (((((List_bool_get(ep, i) || List_bool_get(ep, j)) && ({ __auto_type _ord_t6978 = (List_TrStr_get(ea, i)); __auto_type _wr = (({ TrStr _cmpa_t6979 = (_ord_t6978); TrStr _cmpb_t6980 = (List_TrStr_get(eb, j)); _Bool _cmpr_t6981 = _tr_str_eqv(_cmpa_t6979, _cmpb_t6980); _tr_str_release(_cmpa_t6979); _tr_str_release(_cmpb_t6980); _cmpr_t6981; })); _wr; })) && ({ __auto_type _ord_t6982 = (List_TrStr_get(eb, i)); __auto_type _wr = (({ TrStr _cmpa_t6983 = (_ord_t6982); TrStr _cmpb_t6984 = (List_TrStr_get(ea, j)); _Bool _cmpr_t6985 = _tr_str_eqv(_cmpa_t6983, _cmpb_t6984); _tr_str_release(_cmpa_t6983); _tr_str_release(_cmpb_t6984); _cmpr_t6985; })); _wr; })) && (({ __auto_type _ord_t6986 = (List_i64_get(esite, i)); __auto_type _wr = ((_ord_t6986 != List_i64_get(esite, j))); _wr; }) || List_bool_get(eloop, i)))) {
#line 2275 "src/racecheck.tr"
                ({ __auto_type _ord_t6987 = (({ TrStr _tr_cl = (List_TrStr_get(eloc, i)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [T-9] lock-order inversion: the thread spawned here runs '", 60LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6989 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6987); TrStr _tr_cr = (List_TrStr_get(ewho, i)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which locks '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t6988 = (List_TrStr_get(ea, i)); __auto_type _ord_t6991 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6989); TrStr _tr_cr = (_rc_lock_show(_at_t6988)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' then '", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t6990 = (List_TrStr_get(eb, i)); __auto_type _ord_t6992 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6991); TrStr _tr_cr = (_rc_lock_show(_at_t6990)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', while the thread spawned at ", 31LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6993 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6992); TrStr _tr_cr = (List_TrStr_get(eloc, j)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" (running '", 11LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6994 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6993); TrStr _tr_cr = (List_TrStr_get(ewho, j)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("') locks them in the opposite order: the two threads can deadlock.\n      FIX: always acquire the mutexes in one global order (pass them to every thread in the same order, or order them inside '", 193LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t6995 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6994); TrStr _tr_cr = (List_TrStr_get(ewho, i)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("').", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(ck->msgs, _ord_t6995); _tr_str_release(_at_t6988); _tr_str_release(_at_t6990); _tr_str_release(_ord_t6995); });
            }
#line 2276 "src/racecheck.tr"
            j = (j + 1LL);
        }
#line 2277 "src/racecheck.tr"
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
#line 2570 "src/racecheck.tr"
    TxCk* tx = ((TxCk*)_tr_obj_alloc(sizeof(TxCk)));
#line 2571 "src/racecheck.tr"
    { void* _cfn_t6997 = (void*)(_tr_dict_new(8LL)); void* _cfo_t6997 = (void*)(tx->out); tx->out = (TrMap*)_cfn_t6997; _tr_ar_coll(_cfo_t6997, ({ static const _TrDropDesc _tdd_t6996 = {_TR_DK_DICT, 0, 0}; &_tdd_t6996; })); }
#line 2572 "src/racecheck.tr"
    { void* _cfn_t6999 = (void*)(_tr_dict_new(8LL)); void* _cfo_t6999 = (void*)(tx->disc); tx->disc = (TrMap*)_cfn_t6999; _tr_ar_coll(_cfo_t6999, ({ static const _TrDropDesc _tdd_t6998 = {_TR_DK_DICT, 0, 0}; &_tdd_t6998; })); }
#line 2573 "src/racecheck.tr"
    { void* _cfn_t7002 = (void*)((void*)List_ptr_new()); void* _cfo_t7002 = (void*)(tx->vars); tx->vars = (List_ptr*)_cfn_t7002; _tr_ar_coll(_cfo_t7002, ({ static const _TrDropDesc _tdd_t7000 = {_TR_DK_OBJ, 0, _trdrop_TxVar}; static const _TrDropDesc _tdd_t7001 = {_TR_DK_LIST_PTR, &_tdd_t7000, 0}; &_tdd_t7001; })); }
#line 2574 "src/racecheck.tr"
    long long i = 0LL;
#line 2575 "src/racecheck.tr"
    while ((i < prog->decls->len)) {
#line 2576 "src/racecheck.tr"
        TrStr df = _tr_str_retain(input_path);
#line 2577 "src/racecheck.tr"
        if ((decl_files->len == prog->decls->len)) {
#line 2577 "src/racecheck.tr"
            TrStr _strtmp_t7003 = List_TrStr_get(decl_files, i);
            _tr_str_release(df);
            df = _strtmp_t7003;
        }
#line 2578 "src/racecheck.tr"
        if ((!_rc_path_lib(df))) {
#line 2579 "src/racecheck.tr"
            TrStr _sfo_t7004 = tx->file;
            tx->file = _tr_str_retain(df);
            _tr_str_release(_sfo_t7004);
#line 2580 "src/racecheck.tr"
            __auto_type _t7005 = _TR_PTR_DEREF(((Decl*)List_ptr_get(prog->decls, i)));
            if (_t7005.tag == Decl_DFunction) {
                __auto_type f = _t7005.data.DFunction.func;
                TxCk_func(tx, f);
            } else if (_t7005.tag == Decl_DClass) {
                __auto_type c = _t7005.data.DClass.cls;
#line 2583 "src/racecheck.tr"
                long long mi = 0LL;
#line 2584 "src/racecheck.tr"
                while ((mi < c->methods->len)) {
#line 2585 "src/racecheck.tr"
                    TxCk_func(tx, ((FunctionDef*)List_ptr_get(c->methods, mi)));
#line 2586 "src/racecheck.tr"
                    mi = (mi + 1LL);
                }
            } else if (_t7005.tag == Decl_DExtend) {
                __auto_type methods = _t7005.data.DExtend.methods;
#line 2588 "src/racecheck.tr"
                long long mi2 = 0LL;
#line 2589 "src/racecheck.tr"
                while ((mi2 < methods->len)) {
#line 2590 "src/racecheck.tr"
                    TxCk_func(tx, ((FunctionDef*)List_ptr_get(methods, mi2)));
#line 2591 "src/racecheck.tr"
                    mi2 = (mi2 + 1LL);
                }
            } else if (1) {
                __auto_type _ = _t7005;
                /* pass */
            }
        }
#line 2593 "src/racecheck.tr"
        i = (i + 1LL);
        _tr_str_release(df);
    }
#line 2594 "src/racecheck.tr"
    if (disc) {
#line 2594 "src/racecheck.tr"
        return ((TrMap*)_tr_coll_retain(tx->disc));
    }
#line 2595 "src/racecheck.tr"
    return ((TrMap*)_tr_coll_retain(tx->out));
}

__attribute__((hot)) TrMap* post_ctor_field_writes(Program* prog, List_TrStr* decl_files, TrStr input_path) {
#line 2603 "src/racecheck.tr"
    TrMap* out = _tr_dict_new(8LL);
#line 2605 "src/racecheck.tr"
    TrMap* rt = _tr_dict_new(64LL);
#line 2606 "src/racecheck.tr"
    long long ri = 0LL;
#line 2607 "src/racecheck.tr"
    while ((ri < prog->decls->len)) {
#line 2608 "src/racecheck.tr"
        __auto_type _t7006 = _TR_PTR_DEREF(((Decl*)List_ptr_get(prog->decls, ri)));
        if (_t7006.tag == Decl_DFunction) {
            __auto_type rf = _t7006.data.DFunction.func;
            ({ TrStr _apt_t7007 = _tr_str_retain(rf->name); _pcw_rt(rt, _apt_t7007, rf); _tr_str_release(_apt_t7007); });
        } else if (_t7006.tag == Decl_DClass) {
            __auto_type rc = _t7006.data.DClass.cls;
#line 2611 "src/racecheck.tr"
            long long rmi = 0LL;
#line 2612 "src/racecheck.tr"
            while ((rmi < rc->methods->len)) {
#line 2613 "src/racecheck.tr"
                ({ __auto_type _ord_t7008 = (_tr_strx_concatv((rc->name), (_tr_str_lit_len(".", 1LL)))); TrStr _at_t7009 = (({ TrStr _tr_cl = (_ord_t7008); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (((FunctionDef*)List_ptr_get(rc->methods, rmi))->name)); _tr_str_release(_tr_cl); _tr_cres; })); _pcw_rt(rt, _at_t7009, ((FunctionDef*)List_ptr_get(rc->methods, rmi))); _tr_str_release(_at_t7009); });
#line 2614 "src/racecheck.tr"
                rmi = (rmi + 1LL);
            }
        } else if (_t7006.tag == Decl_DExtend) {
            __auto_type rtg = _t7006.data.DExtend.target;
__auto_type rms = _t7006.data.DExtend.methods;
#line 2616 "src/racecheck.tr"
            long long rmi2 = 0LL;
#line 2617 "src/racecheck.tr"
            while ((rmi2 < rms->len)) {
#line 2618 "src/racecheck.tr"
                ({ TrStr _at_t7010 = (({ TrStr _tr_cl = (_tr_strx_concatv((rtg), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (((FunctionDef*)List_ptr_get(rms, rmi2))->name)); _tr_str_release(_tr_cl); _tr_cres; })); _pcw_rt(rt, _at_t7010, ((FunctionDef*)List_ptr_get(rms, rmi2))); _tr_str_release(_at_t7010); });
#line 2619 "src/racecheck.tr"
                rmi2 = (rmi2 + 1LL);
            }
        } else if (1) {
            __auto_type _ = _t7006;
            /* pass */
        }
#line 2621 "src/racecheck.tr"
        ri = (ri + 1LL);
    }
#line 2622 "src/racecheck.tr"
    long long i = 0LL;
#line 2623 "src/racecheck.tr"
    while ((i < prog->decls->len)) {
#line 2624 "src/racecheck.tr"
        TrStr df = _tr_str_retain(input_path);
#line 2625 "src/racecheck.tr"
        if ((decl_files->len == prog->decls->len)) {
#line 2625 "src/racecheck.tr"
            TrStr _strtmp_t7011 = List_TrStr_get(decl_files, i);
            _tr_str_release(df);
            df = _strtmp_t7011;
        }
#line 2626 "src/racecheck.tr"
        if ((!_rc_path_lib(df))) {
#line 2627 "src/racecheck.tr"
            __auto_type _t7012 = _TR_PTR_DEREF(((Decl*)List_ptr_get(prog->decls, i)));
            if (_t7012.tag == Decl_DFunction) {
                __auto_type f = _t7012.data.DFunction.func;
                _pcw_fn(f, _tr_str_lit_len("", 0LL), out, rt);
            } else if (_t7012.tag == Decl_DClass) {
                __auto_type c = _t7012.data.DClass.cls;
#line 2630 "src/racecheck.tr"
                long long mi = 0LL;
#line 2631 "src/racecheck.tr"
                while ((mi < c->methods->len)) {
#line 2632 "src/racecheck.tr"
                    ({ __auto_type _ord_t7014 = (((FunctionDef*)List_ptr_get(c->methods, mi))); TrStr _apt_t7013 = _tr_str_retain(c->name); _pcw_fn(_ord_t7014, _apt_t7013, out, rt); _tr_str_release(_apt_t7013); });
#line 2633 "src/racecheck.tr"
                    mi = (mi + 1LL);
                }
            } else if (_t7012.tag == Decl_DExtend) {
                __auto_type tg = _t7012.data.DExtend.target;
__auto_type methods = _t7012.data.DExtend.methods;
#line 2635 "src/racecheck.tr"
                long long mi2 = 0LL;
#line 2636 "src/racecheck.tr"
                while ((mi2 < methods->len)) {
#line 2637 "src/racecheck.tr"
                    _pcw_fn(((FunctionDef*)List_ptr_get(methods, mi2)), tg, out, rt);
#line 2638 "src/racecheck.tr"
                    mi2 = (mi2 + 1LL);
                }
            } else if (1) {
                __auto_type _ = _t7012;
                /* pass */
            }
        }
#line 2640 "src/racecheck.tr"
        i = (i + 1LL);
        _tr_str_release(df);
    }
#line 2641 "src/racecheck.tr"
    Dict_free_strval(rt);
    return out;
}

__attribute__((hot)) void _pcw_rt(TrMap* rt, TrStr key, FunctionDef* f) {
#line 2644 "src/racecheck.tr"
    if ((((unsigned long long)(f->ret_ty)) == ((unsigned long long)(0LL)))) {
#line 2644 "src/racecheck.tr"
        return;
    }
#line 2645 "src/racecheck.tr"
    TrStr tn = _tr_str_retain(_TR_PTR_DEREF(f->ret_ty)->name);
#line 2646 "src/racecheck.tr"
    if ((((_tr_str_eqv((tn), (_tr_str_lit_len("Shared", 6LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("Weak", 4LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Option", 6LL)))) && (_TR_PTR_DEREF(f->ret_ty)->args->len > 0LL))) {
#line 2646 "src/racecheck.tr"
        TrStr _strtmp_t7015 = _tr_str_retain(_TR_PTR_DEREF(((AstType**)List_ptr_get(_TR_PTR_DEREF(f->ret_ty)->args, 0LL)))->name);
        _tr_str_release(tn);
        tn = _strtmp_t7015;
    }
#line 2647 "src/racecheck.tr"
    if (((!_tr_str_eqv((tn), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((tn), (_tr_str_lit_len("void", 4LL)))))) {
#line 2647 "src/racecheck.tr"
        _tr_dict_set_str(rt, _tr_strz(key), _tr_str_box(_tr_str_retain(tn)));
    }
    _tr_str_release(tn);
}

__attribute__((hot)) void _pcw_fn(FunctionDef* f, TrStr cls, TrMap* out, TrMap* rt) {
#line 2652 "src/racecheck.tr"
    List_TrStr* fresh = (void*)List_TrStr_new();
#line 2653 "src/racecheck.tr"
    List_TrStr* vn = (void*)List_TrStr_new();
#line 2654 "src/racecheck.tr"
    List_TrStr* vt = (void*)List_TrStr_new();
#line 2655 "src/racecheck.tr"
    if ((!_tr_str_eqv((cls), (_tr_str_lit_len("", 0LL))))) {
#line 2656 "src/racecheck.tr"
        List_TrStr_append(vn, _tr_str_lit_len("self", 4LL));
#line 2657 "src/racecheck.tr"
        List_TrStr_append(vt, cls);
    }
#line 2658 "src/racecheck.tr"
    long long pi = 0LL;
#line 2659 "src/racecheck.tr"
    while ((pi < f->params->len)) {
#line 2660 "src/racecheck.tr"
        Param* pr = ((Param*)List_ptr_get(f->params, pi));
#line 2661 "src/racecheck.tr"
        if ((((unsigned long long)(pr->ty)) != ((unsigned long long)(0LL)))) {
#line 2662 "src/racecheck.tr"
            TrStr ptn = _tr_str_retain(_TR_PTR_DEREF(pr->ty)->name);
#line 2663 "src/racecheck.tr"
            if (((_tr_str_eqv((ptn), (_tr_str_lit_len("Shared", 6LL))) || _tr_str_eqv((ptn), (_tr_str_lit_len("Weak", 4LL)))) && (_TR_PTR_DEREF(pr->ty)->args->len > 0LL))) {
#line 2663 "src/racecheck.tr"
                TrStr _strtmp_t7016 = _tr_str_retain(_TR_PTR_DEREF(((AstType**)List_ptr_get(_TR_PTR_DEREF(pr->ty)->args, 0LL)))->name);
                _tr_str_release(ptn);
                ptn = _strtmp_t7016;
            }
#line 2664 "src/racecheck.tr"
            ({ TrStr _apt_t7017 = _tr_str_retain(pr->name); List_TrStr_append(vn, _apt_t7017); _tr_str_release(_apt_t7017); });
#line 2665 "src/racecheck.tr"
            List_TrStr_append(vt, ptn);
            _tr_str_release(ptn);
        }
#line 2666 "src/racecheck.tr"
        pi = (pi + 1LL);
    }
#line 2667 "src/racecheck.tr"
    bool ctor = ((_tr_str_eqv((f->name), (_tr_str_lit_len("__init__", 8LL))) || _tr_str_eqv((f->name), (_tr_str_lit_len("init", 4LL)))) || _tr_str_eqv((f->name), (_tr_str_lit_len("new", 3LL))));
#line 2668 "src/racecheck.tr"
    _pcw_block(f->body, fresh, vn, vt, ctor, out, rt);
    List_TrStr_free(fresh);
    List_TrStr_free(vn);
}

__attribute__((hot)) TrStr _pcw_cls(List_TrStr* vn, List_TrStr* vt, TrStr n) {
#line 2671 "src/racecheck.tr"
    long long i = (vn->len - 1LL);
#line 2672 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 2673 "src/racecheck.tr"
        if (({ TrStr _cmpa_t7018 = (List_TrStr_get(vn, i)); TrStr _cmpb_t7019 = (n); _Bool _cmpr_t7020 = _tr_str_eqv(_cmpa_t7018, _cmpb_t7019); _tr_str_release(_cmpa_t7018); _cmpr_t7020; })) {
#line 2673 "src/racecheck.tr"
            return List_TrStr_get(vt, i);
        }
#line 2674 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 2675 "src/racecheck.tr"
    return _tr_str_lit_len("?", 1LL);
}

__attribute__((hot)) void _pcw_bind(TrStr n, Expr* v, List_TrStr* fresh, List_TrStr* vn, List_TrStr* vt, TrMap* rt) {
#line 2678 "src/racecheck.tr"
    if (_rc_nul(v)) {
#line 2678 "src/racecheck.tr"
        return;
    }
#line 2679 "src/racecheck.tr"
    __auto_type _t7021 = _TR_PTR_DEREF(v);
    if (_t7021.tag == Expr_ECall) {
        __auto_type c = _t7021.data.ECall.callee;
#line 2681 "src/racecheck.tr"
        List_TrStr_append(fresh, n);
#line 2682 "src/racecheck.tr"
        TrStr cn = _rc_root(c);
#line 2683 "src/racecheck.tr"
        List_TrStr_append(vn, n);
#line 2685 "src/racecheck.tr"
        if (_tr_dict_contains(rt, _tr_strz(cn))) {
#line 2685 "src/racecheck.tr"
            ({ TrStr _at_t7022 = (_tr_str_retain(_tr_str_unbox(_tr_dict_get(rt, _tr_strz(cn))))); List_TrStr_append(vt, _at_t7022); _tr_str_release(_at_t7022); });
        } else {
#line 2686 "src/racecheck.tr"
            List_TrStr_append(vt, cn);
        }
        _tr_str_release(cn);
    } else if (_t7021.tag == Expr_EMethodCall) {
        __auto_type o = _t7021.data.EMethodCall.obj;
__auto_type m = _t7021.data.EMethodCall.method;
#line 2689 "src/racecheck.tr"
        TrStr rr = _rc_root(o);
#line 2690 "src/racecheck.tr"
        TrStr cls = _tr_str_lit_len("", 0LL);
#line 2691 "src/racecheck.tr"
        if (({ TrStr _dkt_t7023 = (({ TrStr _tr_cl = (_tr_strx_concatv((rr), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (m)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_dict_contains(rt, _tr_strz(_dkt_t7023))); _tr_str_release(_dkt_t7023); _wr; })) {
#line 2691 "src/racecheck.tr"
            TrStr _strtmp_t7025 = ({ TrStr _dkt_t7024 = (({ TrStr _tr_cl = (_tr_strx_concatv((rr), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (m)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_str_retain(_tr_str_unbox(_tr_dict_get(rt, _tr_strz(_dkt_t7024))))); _tr_str_release(_dkt_t7024); _wr; });
            _tr_str_release(cls);
            cls = _strtmp_t7025;
        } else {
#line 2693 "src/racecheck.tr"
            TrStr oc = _pcw_cls(vn, vt, rr);
#line 2694 "src/racecheck.tr"
            if (((!_tr_str_eqv((oc), (_tr_str_lit_len("?", 1LL)))) && ({ TrStr _dkt_t7026 = (({ TrStr _tr_cl = (_tr_strx_concatv((oc), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (m)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_dict_contains(rt, _tr_strz(_dkt_t7026))); _tr_str_release(_dkt_t7026); _wr; }))) {
#line 2694 "src/racecheck.tr"
                TrStr _strtmp_t7028 = ({ TrStr _dkt_t7027 = (({ TrStr _tr_cl = (_tr_strx_concatv((oc), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (m)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_str_retain(_tr_str_unbox(_tr_dict_get(rt, _tr_strz(_dkt_t7027))))); _tr_str_release(_dkt_t7027); _wr; });
                _tr_str_release(cls);
                cls = _strtmp_t7028;
            }
            _tr_str_release(oc);
        }
#line 2695 "src/racecheck.tr"
        if ((!_tr_str_eqv((cls), (_tr_str_lit_len("", 0LL))))) {
#line 2696 "src/racecheck.tr"
            List_TrStr_append(vn, n);
#line 2697 "src/racecheck.tr"
            List_TrStr_append(vt, cls);
        }
        _tr_str_release(rr);
        _tr_str_release(cls);
    } else if (1) {
        __auto_type _ = _t7021;
        /* pass */
    }
}

__attribute__((hot)) void _pcw_block(Block* b, List_TrStr* fresh, List_TrStr* vn, List_TrStr* vt, bool ctor, TrMap* out, TrMap* rt) {
#line 2701 "src/racecheck.tr"
    long long i = 0LL;
#line 2702 "src/racecheck.tr"
    while ((i < b->stmts->len)) {
#line 2703 "src/racecheck.tr"
        _pcw_stmt(((Stmt*)List_ptr_get(b->stmts, i)), fresh, vn, vt, ctor, out, rt);
#line 2704 "src/racecheck.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void _pcw_pblock(Block** pb, List_TrStr* fresh, List_TrStr* vn, List_TrStr* vt, bool ctor, TrMap* out, TrMap* rt) {
#line 2707 "src/racecheck.tr"
    if ((((unsigned long long)(pb)) == ((unsigned long long)(0LL)))) {
#line 2707 "src/racecheck.tr"
        return;
    }
#line 2708 "src/racecheck.tr"
    _pcw_block(_TR_PTR_DEREF(pb), fresh, vn, vt, ctor, out, rt);
}

__attribute__((hot)) void _pcw_stmt(Stmt* sp, List_TrStr* fresh, List_TrStr* vn, List_TrStr* vt, bool ctor, TrMap* out, TrMap* rt) {
#line 2711 "src/racecheck.tr"
    if ((((unsigned long long)(sp)) == ((unsigned long long)(0LL)))) {
#line 2711 "src/racecheck.tr"
        return;
    }
#line 2712 "src/racecheck.tr"
    __auto_type _t7029 = _TR_PTR_DEREF(sp);
    if (_t7029.tag == Stmt_SLet) {
        __auto_type name = _t7029.data.SLet.name;
__auto_type ty = _t7029.data.SLet.ty;
__auto_type v = _t7029.data.SLet.val;
#line 2714 "src/racecheck.tr"
        _pcw_bind(name, v, fresh, vn, vt, rt);
#line 2715 "src/racecheck.tr"
        if ((((unsigned long long)(ty)) != ((unsigned long long)(0LL)))) {
#line 2716 "src/racecheck.tr"
            List_TrStr_append(vn, name);
#line 2717 "src/racecheck.tr"
            ({ TrStr _apt_t7030 = _tr_str_retain(_TR_PTR_DEREF(ty)->name); List_TrStr_append(vt, _apt_t7030); _tr_str_release(_apt_t7030); });
        }
    } else if (_t7029.tag == Stmt_SAssign) {
        __auto_type t = _t7029.data.SAssign.target;
__auto_type v = _t7029.data.SAssign.val;
#line 2719 "src/racecheck.tr"
        if ((!_rc_nul(t))) {
#line 2720 "src/racecheck.tr"
            __auto_type _t7031 = _TR_PTR_DEREF(t);
            if (_t7031.tag == Expr_EPropAccess) {
                __auto_type o = _t7031.data.EPropAccess.obj;
__auto_type prop = _t7031.data.EPropAccess.prop;
#line 2722 "src/racecheck.tr"
                TrStr root = _tr_str_lit_len("", 0LL);
#line 2723 "src/racecheck.tr"
                if ((!_rc_nul(o))) {
#line 2724 "src/racecheck.tr"
                    __auto_type _t7032 = _TR_PTR_DEREF(o);
                    if (_t7032.tag == Expr_EIdent) {
                        __auto_type rn = _t7032.data.EIdent.name;
                        TrStr _strtmp_t7033 = _tr_str_retain(rn);
                        _tr_str_release(root);
                        root = _strtmp_t7033;
                    } else if (1) {
                        __auto_type _ = _t7032;
                        /* pass */
                    }
                }
#line 2727 "src/racecheck.tr"
                if ((!((_tr_str_eqv((root), (_tr_str_lit_len("self", 4LL))) && ctor) || (((!_tr_str_eqv((root), (_tr_str_lit_len("self", 4LL)))) && (!_tr_str_eqv((root), (_tr_str_lit_len("", 0LL))))) && _rc_has(fresh, root))))) {
#line 2728 "src/racecheck.tr"
                    TrStr rc = _tr_str_lit_len("?", 1LL);
#line 2729 "src/racecheck.tr"
                    if ((!_tr_str_eqv((root), (_tr_str_lit_len("", 0LL))))) {
#line 2729 "src/racecheck.tr"
                        TrStr _strtmp_t7034 = _pcw_cls(vn, vt, root);
                        _tr_str_release(rc);
                        rc = _strtmp_t7034;
                    }
#line 2730 "src/racecheck.tr"
                    if (_tr_str_eqv((rc), (_tr_str_lit_len("", 0LL)))) {
#line 2730 "src/racecheck.tr"
                        TrStr _strtmp_t7035 = _tr_str_lit_len("?", 1LL);
                        _tr_str_release(rc);
                        rc = _strtmp_t7035;
                    }
#line 2731 "src/racecheck.tr"
                    ({ TrStr _dkt_t7036 = (({ TrStr _tr_cl = (_tr_strx_concatv((rc), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (prop)); _tr_str_release(_tr_cl); _tr_cres; })); _tr_dict_set(out, _tr_strz(_dkt_t7036), true); _tr_str_release(_dkt_t7036); });
                    _tr_str_release(rc);
                }
                _tr_str_release(root);
            } else if (_t7031.tag == Expr_EIdent) {
                __auto_type bn = _t7031.data.EIdent.name;
                _pcw_bind(bn, v, fresh, vn, vt, rt);
            } else if (1) {
                __auto_type _ = _t7031;
                /* pass */
            }
        }
    } else if (_t7029.tag == Stmt_SUnsafe) {
        __auto_type b = _t7029.data.SUnsafe.body;
        _pcw_block(b, fresh, vn, vt, ctor, out, rt);
    } else if (_t7029.tag == Stmt_SIf) {
        __auto_type tb = _t7029.data.SIf.then_b;
__auto_type elifs = _t7029.data.SIf.elifs;
__auto_type eb = _t7029.data.SIf.else_b;
#line 2736 "src/racecheck.tr"
        _pcw_block(tb, fresh, vn, vt, ctor, out, rt);
#line 2737 "src/racecheck.tr"
        long long ei = 0LL;
#line 2738 "src/racecheck.tr"
        while ((ei < elifs->len)) {
#line 2739 "src/racecheck.tr"
            _pcw_pblock(((ElifClause*)List_ptr_get(elifs, ei))->body, fresh, vn, vt, ctor, out, rt);
#line 2740 "src/racecheck.tr"
            ei = (ei + 1LL);
        }
#line 2741 "src/racecheck.tr"
        _pcw_block(eb, fresh, vn, vt, ctor, out, rt);
    } else if (_t7029.tag == Stmt_SWhile) {
        __auto_type b = _t7029.data.SWhile.body;
        _pcw_block(b, fresh, vn, vt, ctor, out, rt);
    } else if (_t7029.tag == Stmt_SFor) {
        __auto_type b = _t7029.data.SFor.body;
        _pcw_block(b, fresh, vn, vt, ctor, out, rt);
    } else if (_t7029.tag == Stmt_SForUnpack) {
        __auto_type b = _t7029.data.SForUnpack.body;
        _pcw_block(b, fresh, vn, vt, ctor, out, rt);
    } else if (_t7029.tag == Stmt_SMatch) {
        __auto_type arms = _t7029.data.SMatch.arms;
#line 2746 "src/racecheck.tr"
        long long ai = 0LL;
#line 2747 "src/racecheck.tr"
        while ((ai < arms->len)) {
#line 2748 "src/racecheck.tr"
            _pcw_pblock(((MatchArm*)List_ptr_get(arms, ai))->body, fresh, vn, vt, ctor, out, rt);
#line 2749 "src/racecheck.tr"
            ai = (ai + 1LL);
        }
    } else if (_t7029.tag == Stmt_STry) {
        __auto_type tb = _t7029.data.STry.try_body;
__auto_type catches = _t7029.data.STry.catches;
__auto_type fb = _t7029.data.STry.finally_b;
#line 2751 "src/racecheck.tr"
        _pcw_block(tb, fresh, vn, vt, ctor, out, rt);
#line 2752 "src/racecheck.tr"
        long long ci = 0LL;
#line 2753 "src/racecheck.tr"
        while ((ci < catches->len)) {
#line 2754 "src/racecheck.tr"
            _pcw_pblock(_TR_PTR_DEREF(((CatchClause**)List_ptr_get(catches, ci)))->body, fresh, vn, vt, ctor, out, rt);
#line 2755 "src/racecheck.tr"
            ci = (ci + 1LL);
        }
#line 2756 "src/racecheck.tr"
        _pcw_block(fb, fresh, vn, vt, ctor, out, rt);
    } else if (_t7029.tag == Stmt_SWith) {
        __auto_type b = _t7029.data.SWith.body;
        _pcw_block(b, fresh, vn, vt, ctor, out, rt);
    } else if (_t7029.tag == Stmt_STaskGroup) {
        __auto_type b = _t7029.data.STaskGroup.body;
        _pcw_block(b, fresh, vn, vt, ctor, out, rt);
    } else if (1) {
        __auto_type _ = _t7029;
        /* pass */
    }
}

