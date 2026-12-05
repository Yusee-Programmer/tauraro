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
#line 289 "src/racecheck.tr"
    if ((((unsigned long long)(t)) == ((unsigned long long)(0LL)))) {
#line 289 "src/racecheck.tr"
        return;
    }
#line 290 "src/racecheck.tr"
    AstType* ty = (*t);
#line 291 "src/racecheck.tr"
    bool coll = ((((_tr_str_eqv((ty->name), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((ty->name), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((ty->name), (_tr_str_lit_len("Set", 3LL)))) || _tr_str_eqv((ty->name), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((ty->name), (_tr_str_lit_len("Map", 3LL))));
#line 292 "src/racecheck.tr"
    long long i = 0LL;
#line 293 "src/racecheck.tr"
    while ((i < ty->args->len)) {
#line 294 "src/racecheck.tr"
        AstType** a = ((AstType**)List_ptr_get(ty->args, i));
#line 295 "src/racecheck.tr"
        if (((((coll && (!_tr_str_eqv((ty->name), (_tr_str_lit_len("List", 4LL))))) && (!_tr_str_eqv((ty->name), (_tr_str_lit_len("Vec", 3LL))))) && (((unsigned long long)(a)) != ((unsigned long long)(0LL)))) && (_tr_str_eqv(((*a)->name), (_tr_str_lit_len("Shared", 6LL))) || _tr_str_eqv(((*a)->name), (_tr_str_lit_len("Weak", 4LL)))))) {
#line 296 "src/racecheck.tr"
            ({ __auto_type _ord_t5677 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((file), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(line)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [T-11] '", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5678 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5677); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (ty->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' cannot hold '", 15LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5679 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5678); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, ((*a)->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[..]' elements: reference-counted shared handles are supported as `List`/`Vec` elements only.\n      FIX: use a `List[", 117LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5680 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5679); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, ((*a)->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[..]]`, or wrap the handle in a small class (`class Handle: pub inner: Shared[T]`) and store that.", 98LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t5680); _tr_str_release(_ord_t5680); });
#line 297 "src/racecheck.tr"
            return;
        }
#line 298 "src/racecheck.tr"
        RcCk_ty_check(self, a, file, line);
#line 299 "src/racecheck.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) TrStr RcCk_where(RcCk* self, long long line) {
#line 302 "src/racecheck.tr"
    long long l = line;
#line 303 "src/racecheck.tr"
    if ((l <= 0LL)) {
#line 303 "src/racecheck.tr"
        l = self->cur->line;
    }
#line 304 "src/racecheck.tr"
    return ({ __auto_type _ord_t5681 = (_tr_strx_concatv((self->cur->file), (_tr_str_lit_len(":", 1LL)))); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5681); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(l)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
}

__attribute__((hot)) TrStr RcCk_ltype(RcCk* self, RcFn* f, TrStr name) {
#line 307 "src/racecheck.tr"
    long long i = (f->params->len - 1LL);
#line 308 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 309 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5682 = (List_TrStr_get(f->params, i)); TrStr _cmpb_t5683 = (name); _Bool _cmpr_t5684 = _tr_str_eqv(_cmpa_t5682, _cmpb_t5683); _tr_str_release(_cmpa_t5682); _cmpr_t5684; })) {
#line 309 "src/racecheck.tr"
            return List_TrStr_get(f->ptypes, i);
        }
#line 310 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 311 "src/racecheck.tr"
    i = (f->ltn->len - 1LL);
#line 312 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 313 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5685 = (List_TrStr_get(f->ltn, i)); TrStr _cmpb_t5686 = (name); _Bool _cmpr_t5687 = _tr_str_eqv(_cmpa_t5685, _cmpb_t5686); _tr_str_release(_cmpa_t5685); _cmpr_t5687; })) {
#line 313 "src/racecheck.tr"
            return List_TrStr_get(f->ltt, i);
        }
#line 314 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 315 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr RcCk_ltarg_of(RcCk* self, RcFn* f, TrStr name) {
#line 318 "src/racecheck.tr"
    long long i = (f->params->len - 1LL);
#line 319 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 320 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5688 = (List_TrStr_get(f->params, i)); TrStr _cmpb_t5689 = (name); _Bool _cmpr_t5690 = _tr_str_eqv(_cmpa_t5688, _cmpb_t5689); _tr_str_release(_cmpa_t5688); _cmpr_t5690; })) {
#line 320 "src/racecheck.tr"
            return List_TrStr_get(f->pinner, i);
        }
#line 321 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 322 "src/racecheck.tr"
    i = (f->ltn->len - 1LL);
#line 323 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 324 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5691 = (List_TrStr_get(f->ltn, i)); TrStr _cmpb_t5692 = (name); _Bool _cmpr_t5693 = _tr_str_eqv(_cmpa_t5691, _cmpb_t5692); _tr_str_release(_cmpa_t5691); _cmpr_t5693; })) {
#line 324 "src/racecheck.tr"
            return List_TrStr_get(f->ltarg, i);
        }
#line 325 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 326 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr RcCk_lclass(RcCk* self, RcFn* f, TrStr name) {
#line 330 "src/racecheck.tr"
    TrStr t = RcCk_ltype(self, f, name);
#line 331 "src/racecheck.tr"
    if (_tr_str_eqv((t), (_tr_str_lit_len("Shared", 6LL)))) {
#line 331 "src/racecheck.tr"
        TrStr _trret805 = RcCk_ltarg_of(self, f, name);
        _tr_str_release(t);
        return _trret805;
    }
#line 332 "src/racecheck.tr"
    TrStr _trret806 = _tr_str_retain(t);
    _tr_str_release(t);
    return _trret806;
}

__attribute__((hot)) long long RcCk_ldepth_of(RcCk* self, RcFn* f, TrStr name) {
#line 335 "src/racecheck.tr"
    if (_rc_has(f->params, name)) {
#line 335 "src/racecheck.tr"
        return 0LL;
    }
#line 336 "src/racecheck.tr"
    long long i = (f->ltn->len - 1LL);
#line 337 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 338 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5694 = (List_TrStr_get(f->ltn, i)); TrStr _cmpb_t5695 = (name); _Bool _cmpr_t5696 = _tr_str_eqv(_cmpa_t5694, _cmpb_t5695); _tr_str_release(_cmpa_t5694); _cmpr_t5696; })) {
#line 338 "src/racecheck.tr"
            return List_i64_get(f->ldepth, i);
        }
#line 339 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 340 "src/racecheck.tr"
    return (0LL - 1LL);
}

__attribute__((hot)) bool RcCk_mentions(RcCk* self, Stmt* sp, TrStr name) {
#line 344 "src/racecheck.tr"
    RcFn* tmp = ({ TrStr _apt_t5697 = _tr_str_retain(self->cur->file); __auto_type _wr = (_rc_new_fn(_tr_str_lit_len("", 0LL), _apt_t5697, self->cur->line, true)); _tr_str_release(_apt_t5697); _wr; });
#line 345 "src/racecheck.tr"
    RcFn* saved = _tr_obj_retain(self->cur);
#line 346 "src/racecheck.tr"
    long long sl = self->cur_line;
#line 347 "src/racecheck.tr"
    bool ss = self->seen_spawn;
#line 348 "src/racecheck.tr"
    RcFn* _cltmp_t5698 = _tr_obj_retain(tmp);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t5698;
#line 349 "src/racecheck.tr"
    RcCk_stmt(self, sp);
#line 350 "src/racecheck.tr"
    RcFn* _cltmp_t5699 = _tr_obj_retain(saved);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t5699;
#line 351 "src/racecheck.tr"
    self->cur_line = sl;
#line 352 "src/racecheck.tr"
    self->seen_spawn = ss;
#line 353 "src/racecheck.tr"
    bool _trret807 = _rc_has(tmp->idents, name);
    _tr_obj_release(tmp, _trdrop_RcFn);
    _tr_obj_release(saved, _trdrop_RcFn);
    return _trret807;
}

__attribute__((hot)) bool RcCk_stmt_awaits(RcCk* self, Stmt* sp) {
#line 357 "src/racecheck.tr"
    RcFn* tmp = ({ TrStr _apt_t5700 = _tr_str_retain(self->cur->file); __auto_type _wr = (_rc_new_fn(_tr_str_lit_len("", 0LL), _apt_t5700, self->cur->line, true)); _tr_str_release(_apt_t5700); _wr; });
#line 358 "src/racecheck.tr"
    RcFn* saved = _tr_obj_retain(self->cur);
#line 359 "src/racecheck.tr"
    long long sl = self->cur_line;
#line 360 "src/racecheck.tr"
    bool ss = self->seen_spawn;
#line 361 "src/racecheck.tr"
    RcFn* _cltmp_t5701 = _tr_obj_retain(tmp);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t5701;
#line 362 "src/racecheck.tr"
    RcCk_stmt(self, sp);
#line 363 "src/racecheck.tr"
    RcFn* _cltmp_t5702 = _tr_obj_retain(saved);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t5702;
#line 364 "src/racecheck.tr"
    self->cur_line = sl;
#line 365 "src/racecheck.tr"
    self->seen_spawn = ss;
#line 366 "src/racecheck.tr"
    bool _trret808 = (tmp->awaits > 0LL);
    _tr_obj_release(tmp, _trdrop_RcFn);
    _tr_obj_release(saved, _trdrop_RcFn);
    return _trret808;
}

__attribute__((hot)) void RcCk_note(RcCk* self, TrStr name, bool w) {
#line 369 "src/racecheck.tr"
    if ((_rc_has(self->cur->locals, name) || _rc_has(self->cur->params, name))) {
#line 369 "src/racecheck.tr"
        return;
    }
#line 370 "src/racecheck.tr"
    List_TrStr_append(self->cur->touched, name);
#line 371 "src/racecheck.tr"
    List_bool_append(self->cur->touched_w, w);
#line 372 "src/racecheck.tr"
    List_bool_append(self->cur->touched_after, self->seen_spawn);
#line 373 "src/racecheck.tr"
    List_i64_append(self->cur->touched_line, self->cur_line);
}

__attribute__((hot)) void RcCk_wpath(RcCk* self, Expr* target) {
#line 376 "src/racecheck.tr"
    TrStr r = _rc_root(target);
#line 377 "src/racecheck.tr"
    if (_tr_str_eqv((r), (_tr_str_lit_len("", 0LL)))) {
#line 377 "src/racecheck.tr"
        _tr_str_release(r);
        return;
    }
#line 378 "src/racecheck.tr"
    List_TrStr_append(self->cur->wroot, r);
#line 379 "src/racecheck.tr"
    ({ TrStr _ord_t5703 = (_rc_first_prop(target)); List_TrStr_append(self->cur->wprop, _ord_t5703); _tr_str_release(_ord_t5703); });
#line 380 "src/racecheck.tr"
    List_bool_append(self->cur->wafter, self->seen_spawn);
#line 381 "src/racecheck.tr"
    RcCk_note(self, r, true);
    _tr_str_release(r);
}

__attribute__((hot)) void RcCk_block(RcCk* self, Block* b) {
#line 384 "src/racecheck.tr"
    long long i = 0LL;
#line 385 "src/racecheck.tr"
    while ((i < b->stmts->len)) {
#line 386 "src/racecheck.tr"
        RcCk_stmt(self, ((Stmt*)List_ptr_get(b->stmts, i)));
#line 387 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 388 "src/racecheck.tr"
    RcCk_lock_scan(self, b);
}

__attribute__((hot)) void RcCk_pblock(RcCk* self, Block** pb) {
#line 391 "src/racecheck.tr"
    if ((((unsigned long long)(pb)) == ((unsigned long long)(0LL)))) {
#line 391 "src/racecheck.tr"
        return;
    }
#line 392 "src/racecheck.tr"
    RcCk_block(self, (*pb));
}

__attribute__((hot)) void RcCk_declare(RcCk* self, TrStr name) {
#line 395 "src/racecheck.tr"
    List_TrStr_append(self->cur->locals, name);
}

__attribute__((hot)) void RcCk_inherit_held(RcCk* self, Stmt* sp, List_TrStr* held) {
#line 401 "src/racecheck.tr"
    __auto_type _t5704 = (*sp);
    if (_t5704.tag == Stmt_SIf) {
        __auto_type tb = _t5704.data.SIf.then_b;
__auto_type elifs = _t5704.data.SIf.elifs;
__auto_type eb = _t5704.data.SIf.else_b;
#line 403 "src/racecheck.tr"
        RcCk_rescan_held(self, tb, held);
#line 404 "src/racecheck.tr"
        RcCk_rescan_held(self, eb, held);
#line 405 "src/racecheck.tr"
        long long ei = 0LL;
#line 406 "src/racecheck.tr"
        while ((ei < elifs->len)) {
#line 407 "src/racecheck.tr"
            if ((((unsigned long long)(((ElifClause*)List_ptr_get(elifs, ei))->body)) != ((unsigned long long)(0LL)))) {
#line 407 "src/racecheck.tr"
                RcCk_rescan_held(self, (*((ElifClause*)List_ptr_get(elifs, ei))->body), held);
            }
#line 408 "src/racecheck.tr"
            ei = (ei + 1LL);
        }
    } else if (_t5704.tag == Stmt_SWhile) {
        __auto_type wb = _t5704.data.SWhile.body;
        RcCk_rescan_held(self, wb, held);
    } else if (_t5704.tag == Stmt_SFor) {
        __auto_type fb = _t5704.data.SFor.body;
        RcCk_rescan_held(self, fb, held);
    } else if (_t5704.tag == Stmt_SForUnpack) {
        __auto_type fub = _t5704.data.SForUnpack.body;
        RcCk_rescan_held(self, fub, held);
    } else if (_t5704.tag == Stmt_SUnsafe) {
        __auto_type ub = _t5704.data.SUnsafe.body;
        RcCk_rescan_held(self, ub, held);
    } else if (_t5704.tag == Stmt_SWith) {
        __auto_type wb2 = _t5704.data.SWith.body;
        RcCk_rescan_held(self, wb2, held);
    } else if (_t5704.tag == Stmt_STry) {
        __auto_type tb2 = _t5704.data.STry.try_body;
        RcCk_rescan_held(self, tb2, held);
    } else if (1) {
        __auto_type _ = _t5704;
        /* pass */
    }
}

__attribute__((hot)) void RcCk_rescan_held(RcCk* self, Block* nb, List_TrStr* held) {
#line 418 "src/racecheck.tr"
    TrStr key = _tr_str_wrap(_tr_uint_to_str((unsigned long long)(((unsigned long long)(nb)))));
#line 419 "src/racecheck.tr"
    _tr_dict_set(self->held_for, _tr_strz(key), _tr_coll_retain((void*)(held)));
#line 420 "src/racecheck.tr"
    long long n0 = self->cur->msgs->len;
#line 421 "src/racecheck.tr"
    RcCk_lock_scan(self, nb);
#line 422 "src/racecheck.tr"
    while ((self->cur->msgs->len > n0)) {
#line 422 "src/racecheck.tr"
        List_TrStr_pop(self->cur->msgs);
    }
#line 423 "src/racecheck.tr"
    _tr_dict_remove(self->held_for, _tr_strz(key));
    _tr_str_release(key);
}

__attribute__((hot)) TrStr RcCk_lock_key(RcCk* self, TrStr n) {
#line 428 "src/racecheck.tr"
    long long pi = (self->cur->params->len - 1LL);
#line 429 "src/racecheck.tr"
    while ((pi >= 0LL)) {
#line 430 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5705 = (List_TrStr_get(self->cur->params, pi)); TrStr _cmpb_t5706 = (n); _Bool _cmpr_t5707 = _tr_str_eqv(_cmpa_t5705, _cmpb_t5706); _tr_str_release(_cmpa_t5705); _cmpr_t5707; })) {
#line 430 "src/racecheck.tr"
            return ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("@", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        }
#line 431 "src/racecheck.tr"
        pi = (pi - 1LL);
    }
#line 432 "src/racecheck.tr"
    if (_rc_has(self->cur->locals, n)) {
#line 432 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 433 "src/racecheck.tr"
    return _tr_str_retain(n);
}

__attribute__((hot)) void RcCk_add_pair(RcCk* self, TrStr lk_a, TrStr lk_b) {
#line 436 "src/racecheck.tr"
    if (((_tr_str_eqv((lk_a), (_tr_str_lit_len("", 0LL))) || _tr_str_eqv((lk_b), (_tr_str_lit_len("", 0LL)))) || _tr_str_eqv((lk_a), (lk_b)))) {
#line 436 "src/racecheck.tr"
        return;
    }
#line 437 "src/racecheck.tr"
    long long pdk = 0LL;
#line 438 "src/racecheck.tr"
    while ((pdk < self->cur->pairs_a->len)) {
#line 439 "src/racecheck.tr"
        if ((({ TrStr _cmpa_t5708 = (List_TrStr_get(self->cur->pairs_a, pdk)); TrStr _cmpb_t5709 = (lk_a); _Bool _cmpr_t5710 = _tr_str_eqv(_cmpa_t5708, _cmpb_t5709); _tr_str_release(_cmpa_t5708); _cmpr_t5710; }) && ({ TrStr _cmpa_t5711 = (List_TrStr_get(self->cur->pairs_b, pdk)); TrStr _cmpb_t5712 = (lk_b); _Bool _cmpr_t5713 = _tr_str_eqv(_cmpa_t5711, _cmpb_t5712); _tr_str_release(_cmpa_t5711); _cmpr_t5713; }))) {
#line 439 "src/racecheck.tr"
            return;
        }
#line 440 "src/racecheck.tr"
        pdk = (pdk + 1LL);
    }
#line 441 "src/racecheck.tr"
    List_TrStr_append(self->cur->pairs_a, lk_a);
#line 442 "src/racecheck.tr"
    List_TrStr_append(self->cur->pairs_b, lk_b);
}

__attribute__((hot)) void RcCk_add_acq(RcCk* self, TrStr k) {
#line 445 "src/racecheck.tr"
    if (((!_tr_str_eqv((k), (_tr_str_lit_len("", 0LL)))) && (!_rc_has(self->cur->acq, k)))) {
#line 445 "src/racecheck.tr"
        List_TrStr_append(self->cur->acq, k);
    }
}

__attribute__((hot)) TrStr RcCk_key_in(RcCk* self, RcFn* f, TrStr x) {
#line 449 "src/racecheck.tr"
    if (_tr_str_eqv((x), (_tr_str_lit_len("", 0LL)))) {
#line 449 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 450 "src/racecheck.tr"
    long long pi = (f->params->len - 1LL);
#line 451 "src/racecheck.tr"
    while ((pi >= 0LL)) {
#line 452 "src/racecheck.tr"
        if (({ TrStr _cmpa_t5714 = (List_TrStr_get(f->params, pi)); TrStr _cmpb_t5715 = (x); _Bool _cmpr_t5716 = _tr_str_eqv(_cmpa_t5714, _cmpb_t5715); _tr_str_release(_cmpa_t5714); _cmpr_t5716; })) {
#line 452 "src/racecheck.tr"
            return ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("@", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        }
#line 453 "src/racecheck.tr"
        pi = (pi - 1LL);
    }
#line 454 "src/racecheck.tr"
    if (_rc_has(f->locals, x)) {
#line 454 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 455 "src/racecheck.tr"
    return _tr_str_retain(x);
}

__attribute__((hot)) void RcCk_lock_summaries(RcCk* self) {
#line 461 "src/racecheck.tr"
    bool changed = true;
#line 462 "src/racecheck.tr"
    long long rounds = 0LL;
#line 463 "src/racecheck.tr"
    while ((changed && (rounds < 16LL))) {
#line 464 "src/racecheck.tr"
        changed = false;
#line 465 "src/racecheck.tr"
        rounds = (rounds + 1LL);
#line 466 "src/racecheck.tr"
        long long fi = 0LL;
#line 467 "src/racecheck.tr"
        while ((fi < self->fns->len)) {
#line 468 "src/racecheck.tr"
            RcFn* f = ((RcFn*)List_ptr_get(self->fns, fi));
#line 469 "src/racecheck.tr"
            if ((!f->is_lib)) {
#line 470 "src/racecheck.tr"
                long long ci = 0LL;
#line 471 "src/racecheck.tr"
                while ((ci < f->calls->len)) {
#line 472 "src/racecheck.tr"
                    long long gi = ({ TrStr _at_t5717 = (List_TrStr_get(f->calls, ci)); __auto_type _wr = (RcCk_find_fn(self, _at_t5717)); _tr_str_release(_at_t5717); _wr; });
#line 473 "src/racecheck.tr"
                    if (((gi >= 0LL) && (gi != fi))) {
#line 474 "src/racecheck.tr"
                        RcFn* g = ((RcFn*)List_ptr_get(self->fns, gi));
#line 475 "src/racecheck.tr"
                        long long ak = 0LL;
#line 476 "src/racecheck.tr"
                        while ((ak < g->acq->len)) {
#line 477 "src/racecheck.tr"
                            TrStr k = List_TrStr_get(g->acq, ak);
#line 478 "src/racecheck.tr"
                            TrStr mk = _tr_str_retain(k);
#line 479 "src/racecheck.tr"
                            if (_tr_str_starts_withv((k), (_tr_str_lit_len("@", 1LL)))) {
#line 480 "src/racecheck.tr"
                                TrStr _strtmp_t5718 = _tr_str_lit_len("", 0LL);
                                _tr_str_release(mk);
                                mk = _strtmp_t5718;
#line 481 "src/racecheck.tr"
                                long long j = _tr_str_to_int(_tr_strz(_tr_str_slicev((k), 1LL, _tr_str_lenv((k)))));
#line 482 "src/racecheck.tr"
                                long long cj = 0LL;
#line 483 "src/racecheck.tr"
                                while ((cj < f->ca_fn->len)) {
#line 484 "src/racecheck.tr"
                                    if ((({ __auto_type _ord_t5719 = (List_TrStr_get(f->ca_fn, cj)); __auto_type _wr = (({ TrStr _cmpa_t5720 = (_ord_t5719); TrStr _cmpb_t5721 = (g->name); _Bool _cmpr_t5722 = _tr_str_eqv(_cmpa_t5720, _cmpb_t5721); _tr_str_release(_cmpa_t5720); _cmpr_t5722; })); _wr; }) && (List_i64_get(f->ca_idx, cj) == j))) {
#line 484 "src/racecheck.tr"
                                        TrStr _strtmp_t5724 = ({ TrStr _at_t5723 = (List_TrStr_get(f->ca_name, cj)); __auto_type _wr = (RcCk_key_in(self, f, _at_t5723)); _tr_str_release(_at_t5723); _wr; });
                                        _tr_str_release(mk);
                                        mk = _strtmp_t5724;
                                    }
#line 485 "src/racecheck.tr"
                                    cj = (cj + 1LL);
                                }
                            }
#line 486 "src/racecheck.tr"
                            if (((!_tr_str_eqv((mk), (_tr_str_lit_len("", 0LL)))) && (!_rc_has(f->acq, mk)))) {
#line 487 "src/racecheck.tr"
                                List_TrStr_append(f->acq, mk);
#line 488 "src/racecheck.tr"
                                changed = true;
                            }
#line 489 "src/racecheck.tr"
                            ak = (ak + 1LL);
                            _tr_str_release(k);
                            _tr_str_release(mk);
                        }
                    }
#line 490 "src/racecheck.tr"
                    ci = (ci + 1LL);
                }
            }
#line 491 "src/racecheck.tr"
            fi = (fi + 1LL);
        }
    }
#line 492 "src/racecheck.tr"
    long long fi2 = 0LL;
#line 493 "src/racecheck.tr"
    while ((fi2 < self->fns->len)) {
#line 494 "src/racecheck.tr"
        RcFn* f2 = ((RcFn*)List_ptr_get(self->fns, fi2));
#line 495 "src/racecheck.tr"
        if ((!f2->is_lib)) {
#line 496 "src/racecheck.tr"
            RcFn* saved = _tr_obj_retain(self->cur);
#line 497 "src/racecheck.tr"
            RcFn* _cltmp_t5725 = _tr_obj_retain(f2);
            _tr_obj_release(self->cur, _trdrop_RcFn);
            self->cur = _cltmp_t5725;
#line 498 "src/racecheck.tr"
            long long pi = 0LL;
#line 499 "src/racecheck.tr"
            while ((pi < f2->pend_fn->len)) {
#line 500 "src/racecheck.tr"
                long long gi2 = ({ TrStr _at_t5726 = (List_TrStr_get(f2->pend_fn, pi)); __auto_type _wr = (RcCk_find_fn(self, _at_t5726)); _tr_str_release(_at_t5726); _wr; });
#line 501 "src/racecheck.tr"
                if ((gi2 >= 0LL)) {
#line 502 "src/racecheck.tr"
                    RcFn* g2 = ((RcFn*)List_ptr_get(self->fns, gi2));
#line 503 "src/racecheck.tr"
                    List_TrStr* pargs = _tr_str_splitv((List_TrStr_get(f2->pend_args, pi)), (_tr_str_lit_len(",", 1LL)));
#line 504 "src/racecheck.tr"
                    long long ak2 = 0LL;
#line 505 "src/racecheck.tr"
                    while ((ak2 < g2->acq->len)) {
#line 506 "src/racecheck.tr"
                        TrStr k2 = List_TrStr_get(g2->acq, ak2);
#line 507 "src/racecheck.tr"
                        TrStr mk2 = _tr_str_retain(k2);
#line 508 "src/racecheck.tr"
                        if (_tr_str_starts_withv((k2), (_tr_str_lit_len("@", 1LL)))) {
#line 509 "src/racecheck.tr"
                            TrStr _strtmp_t5727 = _tr_str_lit_len("", 0LL);
                            _tr_str_release(mk2);
                            mk2 = _strtmp_t5727;
#line 510 "src/racecheck.tr"
                            long long j2 = _tr_str_to_int(_tr_strz(_tr_str_slicev((k2), 1LL, _tr_str_lenv((k2)))));
#line 511 "src/racecheck.tr"
                            if (((j2 >= 0LL) && (j2 < pargs->len))) {
#line 511 "src/racecheck.tr"
                                TrStr _strtmp_t5729 = ({ TrStr _at_t5728 = (List_TrStr_get(pargs, j2)); __auto_type _wr = (RcCk_key_in(self, f2, _at_t5728)); _tr_str_release(_at_t5728); _wr; });
                                _tr_str_release(mk2);
                                mk2 = _strtmp_t5729;
                            }
                        }
#line 512 "src/racecheck.tr"
                        ({ TrStr _at_t5730 = (List_TrStr_get(f2->pend_held, pi)); RcCk_add_pair(self, _at_t5730, mk2); _tr_str_release(_at_t5730); });
#line 513 "src/racecheck.tr"
                        ak2 = (ak2 + 1LL);
                        _tr_str_release(k2);
                        _tr_str_release(mk2);
                    }
                    List_TrStr_free(pargs);
                }
#line 514 "src/racecheck.tr"
                pi = (pi + 1LL);
            }
#line 515 "src/racecheck.tr"
            RcFn* _cltmp_t5731 = _tr_obj_retain(saved);
            _tr_obj_release(self->cur, _trdrop_RcFn);
            self->cur = _cltmp_t5731;
            _tr_obj_release(saved, _trdrop_RcFn);
        }
#line 516 "src/racecheck.tr"
        fi2 = (fi2 + 1LL);
    }
}

__attribute__((hot)) void RcCk_lock_scan(RcCk* self, Block* b) {
#line 519 "src/racecheck.tr"
    List_TrStr* names = (void*)List_TrStr_new();
#line 520 "src/racecheck.tr"
    List_i64* state = (void*)List_i64_new();
#line 521 "src/racecheck.tr"
    List_TrStr* kinds = (void*)List_TrStr_new();
#line 522 "src/racecheck.tr"
    TrStr bkey = _tr_str_wrap(_tr_uint_to_str((unsigned long long)(((unsigned long long)(b)))));
#line 523 "src/racecheck.tr"
    if (_tr_dict_contains(self->held_for, _tr_strz(bkey))) {
#line 524 "src/racecheck.tr"
        List_TrStr* hv = ((List_TrStr*)_tr_coll_retain(((List_TrStr*)(uintptr_t)_tr_dict_get(self->held_for, _tr_strz(bkey)))));
#line 525 "src/racecheck.tr"
        long long hk = 0LL;
#line 526 "src/racecheck.tr"
        while ((hk < hv->len)) {
#line 527 "src/racecheck.tr"
            ({ TrStr _at_t5732 = (List_TrStr_get(hv, hk)); List_TrStr_append(names, _at_t5732); _tr_str_release(_at_t5732); });
#line 528 "src/racecheck.tr"
            List_i64_append(state, 1LL);
#line 529 "src/racecheck.tr"
            List_TrStr_append(kinds, _tr_str_lit_len("Mutex", 5LL));
#line 530 "src/racecheck.tr"
            hk = (hk + 1LL);
        }
        List_TrStr_free(hv);
    }
#line 531 "src/racecheck.tr"
    List_TrStr* guards = (void*)List_TrStr_new();
#line 532 "src/racecheck.tr"
    List_TrStr* gmx = (void*)List_TrStr_new();
#line 533 "src/racecheck.tr"
    List_bool* grel = (void*)List_bool_new();
#line 534 "src/racecheck.tr"
    List_TrStr* aw_warned = (void*)List_TrStr_new();
#line 535 "src/racecheck.tr"
    long long line = self->cur->line;
#line 536 "src/racecheck.tr"
    long long i = 0LL;
#line 537 "src/racecheck.tr"
    while ((i < b->stmts->len)) {
#line 538 "src/racecheck.tr"
        Stmt* sp = ((Stmt*)List_ptr_get(b->stmts, i));
#line 539 "src/racecheck.tr"
        i = (i + 1LL);
#line 540 "src/racecheck.tr"
        Expr* call = (Expr*)(0LL);
#line 541 "src/racecheck.tr"
        bool simple = true;
#line 542 "src/racecheck.tr"
        bool is_line = false;
#line 543 "src/racecheck.tr"
        TrStr letname = _tr_str_lit_len("", 0LL);
#line 544 "src/racecheck.tr"
        __auto_type _t5733 = (*sp);
        if (_t5733.tag == Stmt_SLine) {
            __auto_type n = _t5733.data.SLine.n;
#line 546 "src/racecheck.tr"
            line = n;
#line 547 "src/racecheck.tr"
            is_line = true;
        } else if (_t5733.tag == Stmt_SExpr) {
            __auto_type e = _t5733.data.SExpr.expr;
            call = e;
        } else if (_t5733.tag == Stmt_SLet) {
            __auto_type lnm = _t5733.data.SLet.name;
__auto_type v = _t5733.data.SLet.val;
#line 550 "src/racecheck.tr"
            call = v;
#line 551 "src/racecheck.tr"
            TrStr _strtmp_t5734 = _tr_str_retain(lnm);
            _tr_str_release(letname);
            letname = _strtmp_t5734;
        } else if (_t5733.tag == Stmt_SAssign) {
            __auto_type tg2 = _t5733.data.SAssign.target;
__auto_type v2 = _t5733.data.SAssign.val;
#line 553 "src/racecheck.tr"
            call = v2;
#line 555 "src/racecheck.tr"
            if ((!_rc_nul(tg2))) {
#line 556 "src/racecheck.tr"
                __auto_type _t5735 = (*tg2);
                if (_t5735.tag == Expr_EIdent) {
                    __auto_type tgn = _t5735.data.EIdent.name;
#line 558 "src/racecheck.tr"
                    if ((!_rc_has(self->cur->params, tgn))) {
#line 558 "src/racecheck.tr"
                        TrStr _strtmp_t5736 = _tr_str_retain(tgn);
                        _tr_str_release(letname);
                        letname = _strtmp_t5736;
                    }
                } else if (1) {
                    __auto_type _ = _t5735;
                    /* pass */
                }
            }
        } else if (1) {
            __auto_type _ = _t5733;
            simple = false;
        }
#line 561 "src/racecheck.tr"
        if (is_line) {
#line 561 "src/racecheck.tr"
            _tr_str_release(letname);
            continue;
        }
#line 564 "src/racecheck.tr"
        long long aw_k = 0LL;
#line 565 "src/racecheck.tr"
        bool aw_any = false;
#line 566 "src/racecheck.tr"
        while ((aw_k < names->len)) {
#line 567 "src/racecheck.tr"
            if ((({ TrStr _cmpa_t5737 = (List_TrStr_get(kinds, aw_k)); TrStr _cmpb_t5738 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t5739 = _tr_str_eqv(_cmpa_t5737, _cmpb_t5738); _tr_str_release(_cmpa_t5737); _cmpr_t5739; }) && (List_i64_get(state, aw_k) == 1LL))) {
#line 567 "src/racecheck.tr"
                aw_any = true;
            }
#line 568 "src/racecheck.tr"
            aw_k = (aw_k + 1LL);
        }
#line 569 "src/racecheck.tr"
        if ((aw_any && RcCk_stmt_awaits(self, sp))) {
#line 570 "src/racecheck.tr"
            aw_k = 0LL;
#line 571 "src/racecheck.tr"
            while ((aw_k < names->len)) {
#line 572 "src/racecheck.tr"
                if (((({ TrStr _cmpa_t5740 = (List_TrStr_get(kinds, aw_k)); TrStr _cmpb_t5741 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t5742 = _tr_str_eqv(_cmpa_t5740, _cmpb_t5741); _tr_str_release(_cmpa_t5740); _cmpr_t5742; }) && (List_i64_get(state, aw_k) == 1LL)) && ({ TrStr _at_t5743 = (List_TrStr_get(names, aw_k)); __auto_type _wr = ((!_rc_has(aw_warned, _at_t5743))); _tr_str_release(_at_t5743); _wr; }))) {
#line 573 "src/racecheck.tr"
                    ({ TrStr _at_t5744 = (List_TrStr_get(names, aw_k)); List_TrStr_append(aw_warned, _at_t5744); _tr_str_release(_at_t5744); });
#line 574 "src/racecheck.tr"
                    TrStr aw_pre = _tr_str_lit_len("W|", 2LL);
#line 575 "src/racecheck.tr"
                    if (self->strict) {
#line 575 "src/racecheck.tr"
                        TrStr _strtmp_t5745 = _tr_str_lit_len("", 0LL);
                        _tr_str_release(aw_pre);
                        aw_pre = _strtmp_t5745;
                    }
#line 576 "src/racecheck.tr"
                    ({ __auto_type _ord_t5746 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv((aw_pre), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5747 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5746); TrStr _tr_cr = (List_TrStr_get(names, aw_k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is still locked (by `", 23LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5748 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5747); TrStr _tr_cr = (List_TrStr_get(names, aw_k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".get()`) across this `await`: the coroutine suspends holding the lock, so any other task that locks '", 101LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5749 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5748); TrStr _tr_cr = (List_TrStr_get(names, aw_k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' meanwhile blocks the whole thread (a deadlock on a single-threaded scheduler).\n      FIX: release it with `", 109LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5750 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5749); TrStr _tr_cr = (List_TrStr_get(names, aw_k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".set(..)` / `", 13LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5751 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5750); TrStr _tr_cr = (List_TrStr_get(names, aw_k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".unlock()` before the `await`, or copy the data out and lock again afterwards.", 78LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5751); _tr_str_release(_ord_t5751); });
                    _tr_str_release(aw_pre);
                }
#line 577 "src/racecheck.tr"
                aw_k = (aw_k + 1LL);
            }
        }
#line 578 "src/racecheck.tr"
        long long gk = 0LL;
#line 579 "src/racecheck.tr"
        while ((gk < guards->len)) {
#line 580 "src/racecheck.tr"
            if (((List_bool_get(grel, gk) && ({ TrStr _cmpa_t5752 = (List_TrStr_get(guards, gk)); TrStr _cmpb_t5753 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t5754 = !_tr_str_eqv(_cmpa_t5752, _cmpb_t5753); _tr_str_release(_cmpa_t5752); _cmpr_t5754; })) && ({ TrStr _at_t5755 = (List_TrStr_get(guards, gk)); __auto_type _wr = (RcCk_mentions(self, sp, _at_t5755)); _tr_str_release(_at_t5755); _wr; }))) {
#line 581 "src/racecheck.tr"
                ({ __auto_type _ord_t5756 = (({ TrStr _tr_cl = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5757 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5756); TrStr _tr_cr = (List_TrStr_get(guards, gk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' was obtained from `", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5758 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5757); TrStr _tr_cr = (List_TrStr_get(gmx, gk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".get()` and is used after the lock was released: the guarded object is then reachable by other threads while this one still reads/writes it (a data race).\n      FIX: keep every use of '", 185LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5759 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5758); TrStr _tr_cr = (List_TrStr_get(guards, gk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' before `", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5760 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5759); TrStr _tr_cr = (List_TrStr_get(gmx, gk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".unlock()` / `", 14LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5761 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5760); TrStr _tr_cr = (List_TrStr_get(gmx, gk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".set(..)`, or copy the data out while the lock is held.", 55LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5761); _tr_str_release(_ord_t5761); });
#line 582 "src/racecheck.tr"
                List_TrStr_set(guards, gk, _tr_str_lit_len("", 0LL));
            }
#line 583 "src/racecheck.tr"
            gk = (gk + 1LL);
        }
#line 584 "src/racecheck.tr"
        if ((!simple)) {
#line 587 "src/racecheck.tr"
            __auto_type _t5762 = (*sp);
            if (_t5762.tag == Stmt_SWith) {
                __auto_type wl_items = _t5762.data.SWith.items;
__auto_type wl_body = _t5762.data.SWith.body;
#line 589 "src/racecheck.tr"
                if (((wl_items->len == 1LL) && (!_rc_nul(((Expr*)List_ptr_get(wl_items, 0LL)))))) {
#line 590 "src/racecheck.tr"
                    __auto_type _t5763 = (*((Expr*)List_ptr_get(wl_items, 0LL)));
                    if (_t5763.tag == Expr_EMethodCall) {
                        __auto_type wl_o = _t5763.data.EMethodCall.obj;
__auto_type wl_m = _t5763.data.EMethodCall.method;
#line 592 "src/racecheck.tr"
                        TrStr wl_r = _rc_root(wl_o);
#line 593 "src/racecheck.tr"
                        if ((_tr_str_eqv((wl_m), (_tr_str_lit_len("lock", 4LL))) && (!_tr_str_eqv((wl_r), (_tr_str_lit_len("", 0LL)))))) {
#line 594 "src/racecheck.tr"
                            if (RcCk_stmt_awaits(self, sp)) {
#line 595 "src/racecheck.tr"
                                TrStr wl_pre = _tr_str_lit_len("W|", 2LL);
#line 596 "src/racecheck.tr"
                                if (self->strict) {
#line 596 "src/racecheck.tr"
                                    TrStr _strtmp_t5764 = _tr_str_lit_len("", 0LL);
                                    _tr_str_release(wl_pre);
                                    wl_pre = _strtmp_t5764;
                                }
#line 597 "src/racecheck.tr"
                                ({ TrStr _ord_t5765 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv((wl_pre), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wl_r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is locked by `with ", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wl_r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".lock()` across an `await` in the block: the coroutine suspends holding the lock, so any other task that locks '", 112LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wl_r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' meanwhile blocks the whole thread (a deadlock on a single-threaded scheduler).\n      FIX: move the `await` out of the `with` block (copy what you need out of the guard first).", 177LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5765); _tr_str_release(_ord_t5765); });
                                _tr_str_release(wl_pre);
                            }
#line 598 "src/racecheck.tr"
                            List_TrStr* wl_held = (void*)List_TrStr_new();
#line 599 "src/racecheck.tr"
                            long long wl_j = 0LL;
#line 600 "src/racecheck.tr"
                            while ((wl_j < names->len)) {
#line 601 "src/racecheck.tr"
                                if ((({ TrStr _cmpa_t5766 = (List_TrStr_get(kinds, wl_j)); TrStr _cmpb_t5767 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t5768 = _tr_str_eqv(_cmpa_t5766, _cmpb_t5767); _tr_str_release(_cmpa_t5766); _cmpr_t5768; }) && (List_i64_get(state, wl_j) == 1LL))) {
#line 602 "src/racecheck.tr"
                                    ({ TrStr _at_t5769 = (List_TrStr_get(names, wl_j)); List_TrStr_append(wl_held, _at_t5769); _tr_str_release(_at_t5769); });
#line 603 "src/racecheck.tr"
                                    if (({ TrStr _cmpa_t5770 = (List_TrStr_get(names, wl_j)); TrStr _cmpb_t5771 = (wl_r); _Bool _cmpr_t5772 = !_tr_str_eqv(_cmpa_t5770, _cmpb_t5771); _tr_str_release(_cmpa_t5770); _cmpr_t5772; })) {
#line 603 "src/racecheck.tr"
                                        ({ TrStr _at_t5773 = (List_TrStr_get(names, wl_j)); TrStr _ord_t5774 = (RcCk_lock_key(self, _at_t5773)); TrStr _ord_t5775 = (RcCk_lock_key(self, wl_r)); RcCk_add_pair(self, _ord_t5774, _ord_t5775); _tr_str_release(_at_t5773); _tr_str_release(_ord_t5774); _tr_str_release(_ord_t5775); });
                                    }
                                }
#line 604 "src/racecheck.tr"
                                wl_j = (wl_j + 1LL);
                            }
#line 605 "src/racecheck.tr"
                            ({ TrStr _at_t5776 = (RcCk_lock_key(self, wl_r)); RcCk_add_acq(self, _at_t5776); _tr_str_release(_at_t5776); });
#line 606 "src/racecheck.tr"
                            List_TrStr_append(wl_held, wl_r);
#line 607 "src/racecheck.tr"
                            RcCk_rescan_held(self, wl_body, wl_held);
                        }
                        _tr_str_release(wl_r);
                    } else if (1) {
                        __auto_type _ = _t5763;
                        /* pass */
                    }
                }
            } else if (1) {
                __auto_type _ = _t5762;
                /* pass */
            }
#line 612 "src/racecheck.tr"
            List_TrStr* heldv = (void*)List_TrStr_new();
#line 613 "src/racecheck.tr"
            long long hj = 0LL;
#line 614 "src/racecheck.tr"
            while ((hj < names->len)) {
#line 615 "src/racecheck.tr"
                if ((({ TrStr _cmpa_t5777 = (List_TrStr_get(kinds, hj)); TrStr _cmpb_t5778 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t5779 = _tr_str_eqv(_cmpa_t5777, _cmpb_t5778); _tr_str_release(_cmpa_t5777); _cmpr_t5779; }) && (List_i64_get(state, hj) == 1LL))) {
#line 615 "src/racecheck.tr"
                    ({ TrStr _at_t5780 = (List_TrStr_get(names, hj)); List_TrStr_append(heldv, _at_t5780); _tr_str_release(_at_t5780); });
                }
#line 616 "src/racecheck.tr"
                hj = (hj + 1LL);
            }
#line 617 "src/racecheck.tr"
            if ((heldv->len > 0LL)) {
#line 617 "src/racecheck.tr"
                RcCk_inherit_held(self, sp, heldv);
            }
#line 618 "src/racecheck.tr"
            names = (void*)List_TrStr_new();
#line 619 "src/racecheck.tr"
            state = (void*)List_i64_new();
#line 620 "src/racecheck.tr"
            kinds = (void*)List_TrStr_new();
#line 621 "src/racecheck.tr"
            _tr_str_release(letname);
            continue;
        }
#line 622 "src/racecheck.tr"
        if (_rc_nul(call)) {
#line 622 "src/racecheck.tr"
            _tr_str_release(letname);
            continue;
        }
#line 625 "src/racecheck.tr"
        if ((!_tr_str_eqv((letname), (_tr_str_lit_len("", 0LL))))) {
#line 626 "src/racecheck.tr"
            __auto_type _t5781 = (*call);
            if (_t5781.tag == Expr_EIdent) {
                __auto_type gsrc = _t5781.data.EIdent.name;
#line 628 "src/racecheck.tr"
                long long ga = 0LL;
#line 629 "src/racecheck.tr"
                long long gn0 = guards->len;
#line 630 "src/racecheck.tr"
                while ((ga < gn0)) {
#line 631 "src/racecheck.tr"
                    if (((({ TrStr _cmpa_t5782 = (List_TrStr_get(guards, ga)); TrStr _cmpb_t5783 = (gsrc); _Bool _cmpr_t5784 = _tr_str_eqv(_cmpa_t5782, _cmpb_t5783); _tr_str_release(_cmpa_t5782); _cmpr_t5784; }) && (!List_bool_get(grel, ga))) && (!_tr_str_eqv((gsrc), (letname))))) {
#line 632 "src/racecheck.tr"
                        List_TrStr_append(guards, letname);
#line 633 "src/racecheck.tr"
                        ({ TrStr _at_t5785 = (List_TrStr_get(gmx, ga)); List_TrStr_append(gmx, _at_t5785); _tr_str_release(_at_t5785); });
#line 634 "src/racecheck.tr"
                        List_bool_append(grel, false);
#line 635 "src/racecheck.tr"
                        break;
                    }
#line 636 "src/racecheck.tr"
                    ga = (ga + 1LL);
                }
            } else if (1) {
                __auto_type _ = _t5781;
                /* pass */
            }
        }
#line 638 "src/racecheck.tr"
        __auto_type _t5786 = (*call);
        if (_t5786.tag == Expr_ECall) {
            __auto_type pc = _t5786.data.ECall.callee;
__auto_type pargs = _t5786.data.ECall.args;
#line 641 "src/racecheck.tr"
            TrStr pcn = _tr_str_lit_len("", 0LL);
#line 642 "src/racecheck.tr"
            if ((!_rc_nul(pc))) {
#line 643 "src/racecheck.tr"
                __auto_type _t5787 = (*pc);
                if (_t5787.tag == Expr_EIdent) {
                    __auto_type pcn0 = _t5787.data.EIdent.name;
                    TrStr _strtmp_t5788 = _tr_str_retain(pcn0);
                    _tr_str_release(pcn);
                    pcn = _strtmp_t5788;
                } else if (1) {
                    __auto_type _ = _t5787;
                    /* pass */
                }
            }
#line 646 "src/racecheck.tr"
            if ((!_tr_str_eqv((pcn), (_tr_str_lit_len("", 0LL))))) {
#line 647 "src/racecheck.tr"
                TrStr pa_s = _tr_str_lit_len("", 0LL);
#line 648 "src/racecheck.tr"
                long long pai = 0LL;
#line 649 "src/racecheck.tr"
                while ((pai < pargs->len)) {
#line 650 "src/racecheck.tr"
                    if ((pai > 0LL)) {
#line 650 "src/racecheck.tr"
                        ({ TrStr _ap_t5789 = (_tr_str_lit_len(",", 1LL)); _tr_str_append(&pa_s, _ap_t5789); });
                    }
#line 651 "src/racecheck.tr"
                    ({ TrStr _ap_t5790 = (_rc_ident_of(((Expr*)List_ptr_get(pargs, pai)))); _tr_str_append(&pa_s, _ap_t5790); _tr_str_release(_ap_t5790); });
#line 652 "src/racecheck.tr"
                    pai = (pai + 1LL);
                }
#line 653 "src/racecheck.tr"
                long long phj = 0LL;
#line 654 "src/racecheck.tr"
                while ((phj < names->len)) {
#line 655 "src/racecheck.tr"
                    if ((({ TrStr _cmpa_t5791 = (List_TrStr_get(kinds, phj)); TrStr _cmpb_t5792 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t5793 = _tr_str_eqv(_cmpa_t5791, _cmpb_t5792); _tr_str_release(_cmpa_t5791); _cmpr_t5793; }) && (List_i64_get(state, phj) == 1LL))) {
#line 656 "src/racecheck.tr"
                        TrStr phk = ({ TrStr _at_t5794 = (List_TrStr_get(names, phj)); __auto_type _wr = (RcCk_lock_key(self, _at_t5794)); _tr_str_release(_at_t5794); _wr; });
#line 657 "src/racecheck.tr"
                        if ((!_tr_str_eqv((phk), (_tr_str_lit_len("", 0LL))))) {
#line 658 "src/racecheck.tr"
                            List_TrStr_append(self->cur->pend_held, phk);
#line 659 "src/racecheck.tr"
                            List_TrStr_append(self->cur->pend_fn, pcn);
#line 660 "src/racecheck.tr"
                            List_TrStr_append(self->cur->pend_args, pa_s);
                        }
                        _tr_str_release(phk);
                    }
#line 661 "src/racecheck.tr"
                    phj = (phj + 1LL);
                }
                _tr_str_release(pa_s);
            }
#line 662 "src/racecheck.tr"
            _tr_str_release(pcn);
            _tr_str_release(letname);
            continue;
        } else if (_t5786.tag == Expr_EMethodCall) {
            __auto_type o = _t5786.data.EMethodCall.obj;
__auto_type m = _t5786.data.EMethodCall.method;
__auto_type margs = _t5786.data.EMethodCall.args;
#line 664 "src/racecheck.tr"
            TrStr r = _tr_str_lit_len("", 0LL);
#line 665 "src/racecheck.tr"
            if ((!_rc_nul(o))) {
#line 666 "src/racecheck.tr"
                __auto_type _t5795 = (*o);
                if (_t5795.tag == Expr_EIdent) {
                    __auto_type rn = _t5795.data.EIdent.name;
                    TrStr _strtmp_t5796 = _tr_str_retain(rn);
                    _tr_str_release(r);
                    r = _strtmp_t5796;
                } else if (1) {
                    __auto_type _ = _t5795;
                    /* pass */
                }
            }
#line 669 "src/racecheck.tr"
            if (_tr_str_eqv((r), (_tr_str_lit_len("", 0LL)))) {
#line 669 "src/racecheck.tr"
                _tr_str_release(r);
                _tr_str_release(letname);
                continue;
            }
#line 670 "src/racecheck.tr"
            TrStr k = RcCk_ltype(self, self->cur, r);
#line 672 "src/racecheck.tr"
            if (((_tr_str_eqv((k), (_tr_str_lit_len("Shared", 6LL))) || _tr_str_eqv((k), (_tr_str_lit_len("Weak", 4LL)))) && (({ TrStr _cmpa_t5797 = (RcCk_ltarg_of(self, self->cur, r)); TrStr _cmpb_t5798 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t5799 = _tr_str_eqv(_cmpa_t5797, _cmpb_t5798); _tr_str_release(_cmpa_t5797); _cmpr_t5799; }) || ({ TrStr _cmpa_t5800 = (RcCk_ltarg_of(self, self->cur, r)); TrStr _cmpb_t5801 = (_tr_str_lit_len("RwLock", 6LL)); _Bool _cmpr_t5802 = _tr_str_eqv(_cmpa_t5800, _cmpb_t5801); _tr_str_release(_cmpa_t5800); _cmpr_t5802; })))) {
#line 672 "src/racecheck.tr"
                TrStr _strtmp_t5803 = RcCk_ltarg_of(self, self->cur, r);
                _tr_str_release(k);
                k = _strtmp_t5803;
            }
#line 673 "src/racecheck.tr"
            if (((_tr_str_eqv((k), (_tr_str_lit_len("", 0LL))) && (!_rc_has(self->cur->locals, r))) && (!_rc_has(self->cur->params, r)))) {
#line 674 "src/racecheck.tr"
                long long gq = 0LL;
#line 675 "src/racecheck.tr"
                while ((gq < self->gnames->len)) {
#line 676 "src/racecheck.tr"
                    if (({ TrStr _cmpa_t5804 = (List_TrStr_get(self->gnames, gq)); TrStr _cmpb_t5805 = (r); _Bool _cmpr_t5806 = _tr_str_eqv(_cmpa_t5804, _cmpb_t5805); _tr_str_release(_cmpa_t5804); _cmpr_t5806; })) {
#line 676 "src/racecheck.tr"
                        TrStr _strtmp_t5807 = List_TrStr_get(self->gtn, gq);
                        _tr_str_release(k);
                        k = _strtmp_t5807;
                    }
#line 677 "src/racecheck.tr"
                    gq = (gq + 1LL);
                }
            }
#line 678 "src/racecheck.tr"
            if ((!((_tr_str_eqv((k), (_tr_str_lit_len("Mutex", 5LL))) || _tr_str_eqv((k), (_tr_str_lit_len("RwLock", 6LL)))) || _tr_str_eqv((k), (_tr_str_lit_len("Thread", 6LL)))))) {
#line 678 "src/racecheck.tr"
                _tr_str_release(r);
                _tr_str_release(k);
                _tr_str_release(letname);
                continue;
            }
#line 679 "src/racecheck.tr"
            if ((((margs->len != 0LL) && (!_tr_str_eqv((m), (_tr_str_lit_len("set", 3LL))))) && (!_tr_str_eqv((m), (_tr_str_lit_len("write_set", 9LL)))))) {
#line 679 "src/racecheck.tr"
                _tr_str_release(r);
                _tr_str_release(k);
                _tr_str_release(letname);
                continue;
            }
#line 680 "src/racecheck.tr"
            long long idx = (0LL - 1LL);
#line 681 "src/racecheck.tr"
            long long j = 0LL;
#line 682 "src/racecheck.tr"
            while ((j < names->len)) {
#line 683 "src/racecheck.tr"
                if (({ TrStr _cmpa_t5808 = (List_TrStr_get(names, j)); TrStr _cmpb_t5809 = (r); _Bool _cmpr_t5810 = _tr_str_eqv(_cmpa_t5808, _cmpb_t5809); _tr_str_release(_cmpa_t5808); _cmpr_t5810; })) {
#line 683 "src/racecheck.tr"
                    idx = j;
                }
#line 684 "src/racecheck.tr"
                j = (j + 1LL);
            }
#line 685 "src/racecheck.tr"
            if ((idx < 0LL)) {
#line 686 "src/racecheck.tr"
                List_TrStr_append(names, r);
#line 687 "src/racecheck.tr"
                List_i64_append(state, 0LL);
#line 688 "src/racecheck.tr"
                List_TrStr_append(kinds, k);
#line 689 "src/racecheck.tr"
                idx = (names->len - 1LL);
            }
#line 690 "src/racecheck.tr"
            long long st = List_i64_get(state, idx);
#line 691 "src/racecheck.tr"
            if ((_tr_str_eqv((k), (_tr_str_lit_len("Mutex", 5LL))) && _tr_str_eqv((m), (_tr_str_lit_len("get", 3LL))))) {
#line 691 "src/racecheck.tr"
                ({ TrStr _at_t5811 = (RcCk_lock_key(self, r)); RcCk_add_acq(self, _at_t5811); _tr_str_release(_at_t5811); });
            }
#line 692 "src/racecheck.tr"
            if (_tr_str_eqv((k), (_tr_str_lit_len("Mutex", 5LL)))) {
#line 693 "src/racecheck.tr"
                if (_tr_str_eqv((m), (_tr_str_lit_len("get", 3LL)))) {
#line 694 "src/racecheck.tr"
                    long long gj2 = 0LL;
#line 695 "src/racecheck.tr"
                    while ((gj2 < names->len)) {
#line 696 "src/racecheck.tr"
                        if (((({ TrStr _cmpa_t5812 = (List_TrStr_get(kinds, gj2)); TrStr _cmpb_t5813 = (_tr_str_lit_len("Mutex", 5LL)); _Bool _cmpr_t5814 = _tr_str_eqv(_cmpa_t5812, _cmpb_t5813); _tr_str_release(_cmpa_t5812); _cmpr_t5814; }) && (List_i64_get(state, gj2) == 1LL)) && ({ TrStr _cmpa_t5815 = (List_TrStr_get(names, gj2)); TrStr _cmpb_t5816 = (r); _Bool _cmpr_t5817 = !_tr_str_eqv(_cmpa_t5815, _cmpb_t5816); _tr_str_release(_cmpa_t5815); _cmpr_t5817; }))) {
#line 699 "src/racecheck.tr"
                            ({ TrStr _at_t5818 = (List_TrStr_get(names, gj2)); TrStr _ord_t5819 = (RcCk_lock_key(self, _at_t5818)); TrStr _ord_t5820 = (RcCk_lock_key(self, r)); RcCk_add_pair(self, _ord_t5819, _ord_t5820); _tr_str_release(_at_t5818); _tr_str_release(_ord_t5819); _tr_str_release(_ord_t5820); });
                        }
#line 700 "src/racecheck.tr"
                        gj2 = (gj2 + 1LL);
                    }
#line 701 "src/racecheck.tr"
                    TrStr pa = RcCk_ltarg_of(self, self->cur, r);
#line 702 "src/racecheck.tr"
                    long long ci0 = RcCk_find_class(self, pa);
#line 703 "src/racecheck.tr"
                    if (((!_tr_str_eqv((letname), (_tr_str_lit_len("", 0LL)))) && (((((_tr_str_eqv((pa), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((pa), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((pa), (_tr_str_lit_len("Set", 3LL)))) || _tr_str_eqv((pa), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((pa), (_tr_str_lit_len("Map", 3LL)))) || ((ci0 >= 0LL) && (!List_bool_get(self->class_lib, ci0)))))) {
#line 704 "src/racecheck.tr"
                        List_TrStr_append(guards, letname);
#line 705 "src/racecheck.tr"
                        List_TrStr_append(gmx, r);
#line 706 "src/racecheck.tr"
                        List_bool_append(grel, false);
                    }
#line 707 "src/racecheck.tr"
                    if ((st == 1LL)) {
#line 707 "src/racecheck.tr"
                        ({ TrStr _ord_t5821 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".get()' acquires the lock again while this thread already holds it (no `set()`/`unlock()` since the previous `get()`): the second call blocks forever.\n      FIX: finish with `", 175LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".set(v)` or `", 13LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".unlock()` before locking again, or reuse the first value.", 58LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5821); _tr_str_release(_ord_t5821); });
                    }
#line 708 "src/racecheck.tr"
                    List_i64_set(state, idx, 1LL);
                    _tr_str_release(pa);
                } else if ((_tr_str_eqv((m), (_tr_str_lit_len("unlock", 6LL))) || _tr_str_eqv((m), (_tr_str_lit_len("set", 3LL))))) {
#line 710 "src/racecheck.tr"
                    List_i64_set(state, idx, 0LL);
#line 711 "src/racecheck.tr"
                    long long gr = 0LL;
#line 712 "src/racecheck.tr"
                    while ((gr < guards->len)) {
#line 713 "src/racecheck.tr"
                        if (({ TrStr _cmpa_t5822 = (List_TrStr_get(gmx, gr)); TrStr _cmpb_t5823 = (r); _Bool _cmpr_t5824 = _tr_str_eqv(_cmpa_t5822, _cmpb_t5823); _tr_str_release(_cmpa_t5822); _cmpr_t5824; })) {
#line 713 "src/racecheck.tr"
                            List_bool_set(grel, gr, true);
                        }
#line 714 "src/racecheck.tr"
                        gr = (gr + 1LL);
                    }
                }
            } else if (_tr_str_eqv((k), (_tr_str_lit_len("RwLock", 6LL)))) {
#line 716 "src/racecheck.tr"
                if (_tr_str_eqv((m), (_tr_str_lit_len("read", 4LL)))) {
#line 716 "src/racecheck.tr"
                    List_i64_set(state, idx, 1LL);
                } else if ((_tr_str_eqv((m), (_tr_str_lit_len("read_unlock", 11LL))) || _tr_str_eqv((m), (_tr_str_lit_len("write_set", 9LL))))) {
#line 717 "src/racecheck.tr"
                    List_i64_set(state, idx, 0LL);
                } else if (_tr_str_eqv((m), (_tr_str_lit_len("write", 5LL)))) {
#line 719 "src/racecheck.tr"
                    if ((st == 1LL)) {
#line 719 "src/racecheck.tr"
                        ({ TrStr _ord_t5825 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".write()' takes the write lock while this thread still holds the read lock from `", 81LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".read()`: the write waits for readers (itself included) to leave, which never happens (deadlock).\n      FIX: call `", 115LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".read_unlock()` before `", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".write()`.", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5825); _tr_str_release(_ord_t5825); });
                    }
#line 720 "src/racecheck.tr"
                    List_i64_set(state, idx, 2LL);
                }
            } else if (_tr_str_eqv((k), (_tr_str_lit_len("Thread", 6LL)))) {
#line 722 "src/racecheck.tr"
                if (_tr_str_eqv((m), (_tr_str_lit_len("join", 4LL)))) {
#line 723 "src/racecheck.tr"
                    if ((st == 1LL)) {
#line 723 "src/racecheck.tr"
                        ({ TrStr _ord_t5826 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where(self, line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-9] thread '", 14LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (r)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is joined twice: joining an already-joined thread handle is undefined behaviour.\n      FIX: join each thread exactly once.", 124LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5826); _tr_str_release(_ord_t5826); });
                    }
#line 724 "src/racecheck.tr"
                    List_i64_set(state, idx, 1LL);
                }
            }
            _tr_str_release(r);
            _tr_str_release(k);
        } else if (1) {
            __auto_type _ = _t5786;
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
#line 728 "src/racecheck.tr"
    if ((((unsigned long long)(sp)) == ((unsigned long long)(0LL)))) {
#line 728 "src/racecheck.tr"
        return;
    }
#line 729 "src/racecheck.tr"
    __auto_type _t5827 = (*sp);
    if (_t5827.tag == Stmt_SLine) {
        __auto_type n = _t5827.data.SLine.n;
        self->cur_line = n;
    } else if (_t5827.tag == Stmt_SExpr) {
        __auto_type e = _t5827.data.SExpr.expr;
        RcCk_expr(self, e);
    } else if (_t5827.tag == Stmt_SLet) {
        __auto_type name = _t5827.data.SLet.name;
__auto_type is_sh = _t5827.data.SLet.is_shared;
__auto_type ty = _t5827.data.SLet.ty;
__auto_type v = _t5827.data.SLet.val;
#line 733 "src/racecheck.tr"
        ({ TrStr _apt_t5828 = _tr_str_retain(self->cur->file); RcCk_ty_check(self, ty, _apt_t5828, self->cur_line); _tr_str_release(_apt_t5828); });
#line 734 "src/racecheck.tr"
        RcCk_expr(self, v);
#line 735 "src/racecheck.tr"
        RcCk_declare(self, name);
#line 736 "src/racecheck.tr"
        List_TrStr_append(self->cur->fvb_name, name);
#line 737 "src/racecheck.tr"
        ({ TrStr _ord_t5829 = (_rc_ident_of(v)); List_TrStr_append(self->cur->fvb_val, _ord_t5829); _tr_str_release(_ord_t5829); });
#line 738 "src/racecheck.tr"
        TrStr tn = _tr_str_lit_len("", 0LL);
#line 739 "src/racecheck.tr"
        if ((((unsigned long long)(ty)) != ((unsigned long long)(0LL)))) {
#line 739 "src/racecheck.tr"
            TrStr _strtmp_t5830 = _tr_str_retain((*ty)->name);
            _tr_str_release(tn);
            tn = _strtmp_t5830;
        }
#line 740 "src/racecheck.tr"
        if (_tr_str_eqv((tn), (_tr_str_lit_len("", 0LL)))) {
#line 740 "src/racecheck.tr"
            TrStr _strtmp_t5831 = _rc_ctor_name(v);
            _tr_str_release(tn);
            tn = _strtmp_t5831;
        }
#line 741 "src/racecheck.tr"
        TrStr targ = _rc_ctor_arg(v);
#line 742 "src/racecheck.tr"
        if (((((unsigned long long)(ty)) != ((unsigned long long)(0LL))) && ((*ty)->args->len > 0LL))) {
#line 742 "src/racecheck.tr"
            TrStr _strtmp_t5832 = _tr_str_retain((*((AstType**)List_ptr_get((*ty)->args, 0LL)))->name);
            _tr_str_release(targ);
            targ = _strtmp_t5832;
        }
#line 743 "src/racecheck.tr"
        if ((is_sh && (!_rc_nul(v)))) {
#line 744 "src/racecheck.tr"
            __auto_type _t5833 = (*v);
            if (_t5833.tag == Expr_EIdent) {
                __auto_type src = _t5833.data.EIdent.name;
#line 746 "src/racecheck.tr"
                TrStr _strtmp_t5834 = RcCk_ltype(self, self->cur, src);
                _tr_str_release(tn);
                tn = _strtmp_t5834;
#line 747 "src/racecheck.tr"
                TrStr _strtmp_t5835 = RcCk_ltarg_of(self, self->cur, src);
                _tr_str_release(targ);
                targ = _strtmp_t5835;
            } else if (1) {
                __auto_type _ = _t5833;
                /* pass */
            }
        }
#line 749 "src/racecheck.tr"
        List_TrStr_append(self->cur->ltn, name);
#line 750 "src/racecheck.tr"
        List_TrStr_append(self->cur->ltt, tn);
#line 751 "src/racecheck.tr"
        List_TrStr_append(self->cur->ltarg, targ);
#line 752 "src/racecheck.tr"
        List_i64_append(self->cur->ldepth, self->loop_depth);
#line 753 "src/racecheck.tr"
        if (_rc_is_thread_spawn(v)) {
#line 754 "src/racecheck.tr"
            List_TrStr_append(self->cur->thr_made, name);
#line 755 "src/racecheck.tr"
            List_i64_append(self->cur->thr_line, self->cur_line);
        }
#line 756 "src/racecheck.tr"
        if (is_sh) {
#line 756 "src/racecheck.tr"
            List_TrStr_append(self->cur->shvars, name);
        }
#line 757 "src/racecheck.tr"
        if (_rc_is_lambda(v)) {
#line 757 "src/racecheck.tr"
            List_TrStr_append(self->cur->closures, name);
        }
        _tr_str_release(tn);
        _tr_str_release(targ);
    } else if (_t5827.tag == Stmt_SMultiLet) {
        __auto_type names = _t5827.data.SMultiLet.names;
__auto_type v = _t5827.data.SMultiLet.val;
#line 759 "src/racecheck.tr"
        RcCk_expr(self, v);
#line 760 "src/racecheck.tr"
        long long mi = 0LL;
#line 761 "src/racecheck.tr"
        while ((mi < names->len)) {
#line 762 "src/racecheck.tr"
            ({ TrStr _at_t5836 = (List_TrStr_get(names, mi)); RcCk_declare(self, _at_t5836); _tr_str_release(_at_t5836); });
#line 763 "src/racecheck.tr"
            mi = (mi + 1LL);
        }
    } else if (_t5827.tag == Stmt_SAssign) {
        __auto_type t = _t5827.data.SAssign.target;
__auto_type v = _t5827.data.SAssign.val;
#line 765 "src/racecheck.tr"
        RcCk_expr(self, v);
#line 766 "src/racecheck.tr"
        RcCk_expr(self, t);
#line 767 "src/racecheck.tr"
        RcCk_wpath(self, t);
#line 768 "src/racecheck.tr"
        if ((!_rc_nul(t))) {
#line 769 "src/racecheck.tr"
            __auto_type _t5837 = (*t);
            if (_t5837.tag == Expr_EIdent) {
                __auto_type fbn = _t5837.data.EIdent.name;
#line 771 "src/racecheck.tr"
                List_TrStr_append(self->cur->fvb_name, fbn);
#line 772 "src/racecheck.tr"
                ({ TrStr _ord_t5838 = (_rc_ident_of(v)); List_TrStr_append(self->cur->fvb_val, _ord_t5838); _tr_str_release(_ord_t5838); });
#line 773 "src/racecheck.tr"
                if (((_rc_has(self->gnames, fbn) && (!_rc_has(self->cur->locals, fbn))) && (!_rc_has(self->cur->params, fbn)))) {
#line 773 "src/racecheck.tr"
                    ({ TrStr _at_t5839 = (_tr_strx_concatv((_tr_str_lit_len("g:", 2LL)), (fbn))); RcCk_fv_note(self, _at_t5839, v); _tr_str_release(_at_t5839); });
                }
            } else if (_t5837.tag == Expr_EPropAccess) {
                __auto_type fprop = _t5837.data.EPropAccess.prop;
                ({ TrStr _at_t5840 = (_tr_strx_concatv((_tr_str_lit_len("f:", 2LL)), (fprop))); RcCk_fv_note(self, _at_t5840, v); _tr_str_release(_at_t5840); });
            } else if (_t5837.tag == Expr_EIndex) {
                RcCk_fv_note_ident(self, _tr_str_lit_len("c:", 2LL), v);
            } else if (1) {
                __auto_type _ = _t5837;
                /* pass */
            }
        }
#line 778 "src/racecheck.tr"
        if ((!_rc_nul(t))) {
#line 779 "src/racecheck.tr"
            __auto_type _t5841 = (*t);
            if (_t5841.tag == Expr_EIdent) {
                __auto_type bn = _t5841.data.EIdent.name;
#line 781 "src/racecheck.tr"
                if ((({ TrStr _cmpa_t5842 = (RcCk_ltype(self, self->cur, bn)); TrStr _cmpb_t5843 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t5844 = _tr_str_eqv(_cmpa_t5842, _cmpb_t5843); _tr_str_release(_cmpa_t5842); _cmpr_t5844; }) && (!_rc_has(self->cur->params, bn)))) {
#line 782 "src/racecheck.tr"
                    List_TrStr_append(self->cur->ltn, bn);
#line 783 "src/racecheck.tr"
                    ({ TrStr _ord_t5845 = (_rc_ctor_name(v)); List_TrStr_append(self->cur->ltt, _ord_t5845); _tr_str_release(_ord_t5845); });
#line 784 "src/racecheck.tr"
                    ({ TrStr _ord_t5846 = (_rc_ctor_arg(v)); List_TrStr_append(self->cur->ltarg, _ord_t5846); _tr_str_release(_ord_t5846); });
#line 785 "src/racecheck.tr"
                    List_i64_append(self->cur->ldepth, self->loop_depth);
                }
            } else if (1) {
                __auto_type _ = _t5841;
                /* pass */
            }
        }
    } else if (_t5827.tag == Stmt_SReturn) {
        __auto_type v = _t5827.data.SReturn.val;
        RcCk_expr(self, v);
    } else if (_t5827.tag == Stmt_SBreak) {
        __auto_type v = _t5827.data.SBreak.val;
        RcCk_expr(self, v);
    } else if (_t5827.tag == Stmt_SRaise) {
        __auto_type v = _t5827.data.SRaise.val;
        RcCk_expr(self, v);
    } else if (_t5827.tag == Stmt_SUnsafe) {
        __auto_type b = _t5827.data.SUnsafe.body;
        RcCk_block(self, b);
    } else if (_t5827.tag == Stmt_SIf) {
        __auto_type c = _t5827.data.SIf.cond;
__auto_type tb = _t5827.data.SIf.then_b;
__auto_type elifs = _t5827.data.SIf.elifs;
__auto_type eb = _t5827.data.SIf.else_b;
#line 792 "src/racecheck.tr"
        RcCk_expr(self, c);
#line 793 "src/racecheck.tr"
        RcCk_block(self, tb);
#line 794 "src/racecheck.tr"
        long long ei = 0LL;
#line 795 "src/racecheck.tr"
        while ((ei < elifs->len)) {
#line 796 "src/racecheck.tr"
            RcCk_expr(self, ((ElifClause*)List_ptr_get(elifs, ei))->cond);
#line 797 "src/racecheck.tr"
            RcCk_pblock(self, ((ElifClause*)List_ptr_get(elifs, ei))->body);
#line 798 "src/racecheck.tr"
            ei = (ei + 1LL);
        }
#line 799 "src/racecheck.tr"
        RcCk_block(self, eb);
    } else if (_t5827.tag == Stmt_SWhile) {
        __auto_type c = _t5827.data.SWhile.cond;
__auto_type b = _t5827.data.SWhile.body;
#line 801 "src/racecheck.tr"
        RcCk_expr(self, c);
#line 802 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth + 1LL);
#line 803 "src/racecheck.tr"
        RcCk_block(self, b);
#line 804 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth - 1LL);
    } else if (_t5827.tag == Stmt_SFor) {
        __auto_type v = _t5827.data.SFor.var;
__auto_type it = _t5827.data.SFor.iter;
__auto_type b = _t5827.data.SFor.body;
#line 806 "src/racecheck.tr"
        RcCk_expr(self, it);
#line 807 "src/racecheck.tr"
        RcCk_declare(self, v);
#line 808 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth + 1LL);
#line 809 "src/racecheck.tr"
        RcCk_block(self, b);
#line 810 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth - 1LL);
    } else if (_t5827.tag == Stmt_SForUnpack) {
        __auto_type vs = _t5827.data.SForUnpack.vars;
__auto_type it = _t5827.data.SForUnpack.iter;
__auto_type b = _t5827.data.SForUnpack.body;
#line 812 "src/racecheck.tr"
        RcCk_expr(self, it);
#line 813 "src/racecheck.tr"
        long long fi = 0LL;
#line 814 "src/racecheck.tr"
        while ((fi < vs->len)) {
#line 815 "src/racecheck.tr"
            ({ TrStr _at_t5847 = (List_TrStr_get(vs, fi)); RcCk_declare(self, _at_t5847); _tr_str_release(_at_t5847); });
#line 816 "src/racecheck.tr"
            fi = (fi + 1LL);
        }
#line 817 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth + 1LL);
#line 818 "src/racecheck.tr"
        RcCk_block(self, b);
#line 819 "src/racecheck.tr"
        self->loop_depth = (self->loop_depth - 1LL);
    } else if (_t5827.tag == Stmt_SMatch) {
        __auto_type e = _t5827.data.SMatch.expr;
__auto_type arms = _t5827.data.SMatch.arms;
#line 821 "src/racecheck.tr"
        RcCk_expr(self, e);
#line 822 "src/racecheck.tr"
        long long ai = 0LL;
#line 823 "src/racecheck.tr"
        while ((ai < arms->len)) {
#line 824 "src/racecheck.tr"
            RcCk_expr(self, ((MatchArm*)List_ptr_get(arms, ai))->guard);
#line 825 "src/racecheck.tr"
            RcCk_pblock(self, ((MatchArm*)List_ptr_get(arms, ai))->body);
#line 826 "src/racecheck.tr"
            ai = (ai + 1LL);
        }
    } else if (_t5827.tag == Stmt_STry) {
        __auto_type tb = _t5827.data.STry.try_body;
__auto_type catches = _t5827.data.STry.catches;
__auto_type fb = _t5827.data.STry.finally_b;
#line 828 "src/racecheck.tr"
        RcCk_block(self, tb);
#line 829 "src/racecheck.tr"
        long long ci = 0LL;
#line 830 "src/racecheck.tr"
        while ((ci < catches->len)) {
#line 831 "src/racecheck.tr"
            ({ TrStr _apt_t5848 = _tr_str_retain((*((CatchClause**)List_ptr_get(catches, ci)))->err_name); RcCk_declare(self, _apt_t5848); _tr_str_release(_apt_t5848); });
#line 832 "src/racecheck.tr"
            RcCk_pblock(self, (*((CatchClause**)List_ptr_get(catches, ci)))->body);
#line 833 "src/racecheck.tr"
            ci = (ci + 1LL);
        }
#line 834 "src/racecheck.tr"
        RcCk_block(self, fb);
    } else if (_t5827.tag == Stmt_SAssert) {
        __auto_type c = _t5827.data.SAssert.cond;
__auto_type m = _t5827.data.SAssert.msg;
#line 836 "src/racecheck.tr"
        RcCk_expr(self, c);
#line 837 "src/racecheck.tr"
        RcCk_expr(self, m);
    } else if (_t5827.tag == Stmt_SWith) {
        __auto_type items = _t5827.data.SWith.items;
__auto_type aliases = _t5827.data.SWith.aliases;
__auto_type b = _t5827.data.SWith.body;
#line 839 "src/racecheck.tr"
        long long wi = 0LL;
#line 840 "src/racecheck.tr"
        while ((wi < items->len)) {
#line 841 "src/racecheck.tr"
            RcCk_expr(self, ((Expr*)List_ptr_get(items, wi)));
#line 842 "src/racecheck.tr"
            wi = (wi + 1LL);
        }
#line 843 "src/racecheck.tr"
        wi = 0LL;
#line 844 "src/racecheck.tr"
        while ((wi < aliases->len)) {
#line 845 "src/racecheck.tr"
            ({ TrStr _at_t5849 = (List_TrStr_get(aliases, wi)); RcCk_declare(self, _at_t5849); _tr_str_release(_at_t5849); });
#line 846 "src/racecheck.tr"
            wi = (wi + 1LL);
        }
#line 847 "src/racecheck.tr"
        RcCk_block(self, b);
    } else if (_t5827.tag == Stmt_SSpawn) {
        __auto_type e = _t5827.data.SSpawn.expr;
#line 849 "src/racecheck.tr"
        RcCk_spawn_expr(self, e);
    } else if (_t5827.tag == Stmt_STaskGroup) {
        __auto_type b = _t5827.data.STaskGroup.body;
#line 851 "src/racecheck.tr"
        RcCk_block(self, b);
#line 852 "src/racecheck.tr"
        self->seen_spawn = false;
    } else if (_t5827.tag == Stmt_SGpuBlock) {
        __auto_type b = _t5827.data.SGpuBlock.body;
        RcCk_block(self, b);
    } else if (_t5827.tag == Stmt_SDefer) {
        __auto_type s = _t5827.data.SDefer.stmt;
        RcCk_stmt(self, s);
    } else if (_t5827.tag == Stmt_SLocalDecl) {
        __auto_type d = _t5827.data.SLocalDecl.decl;
#line 856 "src/racecheck.tr"
        __auto_type _t5850 = (*d);
        if (_t5850.tag == Decl_DFunction) {
            __auto_type f = _t5850.data.DFunction.func;
#line 858 "src/racecheck.tr"
            long long nidx = self->fns->len;
#line 859 "src/racecheck.tr"
            ({ TrStr _apt_t5851 = _tr_str_retain(self->cur->file); RcCk_add_fn(self, f, _apt_t5851, self->cur->is_lib); _tr_str_release(_apt_t5851); });
#line 860 "src/racecheck.tr"
            if (((nidx < self->fns->len) && (!self->cur->is_lib))) {
#line 861 "src/racecheck.tr"
                RcFn* nf = ((RcFn*)List_ptr_get(self->fns, nidx));
#line 862 "src/racecheck.tr"
                long long nk = 0LL;
#line 863 "src/racecheck.tr"
                while ((nk < nf->touched->len)) {
#line 864 "src/racecheck.tr"
                    TrStr nn = List_TrStr_get(nf->touched, nk);
#line 865 "src/racecheck.tr"
                    if ((_rc_has(self->cur->locals, nn) || _rc_has(self->cur->params, nn))) {
#line 866 "src/racecheck.tr"
                        ({ __auto_type _ord_t5852 = (({ TrStr _tr_cl = (RcCk_where(self, self->cur_line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[N-3] the nested function '", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5853 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5852); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (f->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' uses '", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' from the enclosing function '", 31LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5854 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5853); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (self->cur->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', but a nested `def` does not capture the enclosing function's locals (it is an ordinary function).\n      FIX: pass '", 118LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' as a parameter, or use a `lambda` (which does capture), or move the value to module level.", 92LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5854); _tr_str_release(_ord_t5854); });
#line 867 "src/racecheck.tr"
                        _tr_str_release(nn);
                        break;
                    }
#line 868 "src/racecheck.tr"
                    nk = (nk + 1LL);
                    _tr_str_release(nn);
                }
            }
        } else if (1) {
            __auto_type _ = _t5850;
            /* pass */
        }
    } else if (1) {
        __auto_type _ = _t5827;
        /* pass */
    }
}

__attribute__((hot)) void RcCk_spawn_expr(RcCk* self, Expr* e) {
#line 874 "src/racecheck.tr"
    if (_rc_nul(e)) {
#line 874 "src/racecheck.tr"
        return;
    }
#line 875 "src/racecheck.tr"
    __auto_type _t5855 = (*e);
    if (_t5855.tag == Expr_ECall) {
        __auto_type c = _t5855.data.ECall.callee;
__auto_type args = _t5855.data.ECall.args;
#line 877 "src/racecheck.tr"
        TrStr tn = _tr_str_lit_len("", 0LL);
#line 878 "src/racecheck.tr"
        if ((!_rc_nul(c))) {
#line 879 "src/racecheck.tr"
            __auto_type _t5856 = (*c);
            if (_t5856.tag == Expr_EIdent) {
                __auto_type n = _t5856.data.EIdent.name;
                TrStr _strtmp_t5857 = _tr_str_retain(n);
                _tr_str_release(tn);
                tn = _strtmp_t5857;
            } else if (1) {
                __auto_type _ = _t5856;
                /* pass */
            }
        }
#line 882 "src/racecheck.tr"
        RcCk_record_site(self, tn, args, 0LL);
#line 883 "src/racecheck.tr"
        RcCk_expr(self, e);
        _tr_str_release(tn);
    } else if (_t5855.tag == Expr_EMethodCall) {
        __auto_type o = _t5855.data.EMethodCall.obj;
__auto_type m = _t5855.data.EMethodCall.method;
__auto_type margs = _t5855.data.EMethodCall.args;
#line 885 "src/racecheck.tr"
        TrStr r = _tr_str_lit_len("", 0LL);
#line 886 "src/racecheck.tr"
        if ((!_rc_nul(o))) {
#line 887 "src/racecheck.tr"
            __auto_type _t5858 = (*o);
            if (_t5858.tag == Expr_EIdent) {
                __auto_type rn = _t5858.data.EIdent.name;
                TrStr _strtmp_t5859 = _tr_str_retain(rn);
                _tr_str_release(r);
                r = _strtmp_t5859;
            } else if (1) {
                __auto_type _ = _t5858;
                /* pass */
            }
        }
#line 890 "src/racecheck.tr"
        if ((!_tr_str_eqv((r), (_tr_str_lit_len("", 0LL))))) {
#line 891 "src/racecheck.tr"
            RcCk_record_site(self, _tr_str_lit_len("", 0LL), margs, 0LL);
#line 892 "src/racecheck.tr"
            ((RcSite*)List_ptr_get(self->cur->sites, (self->cur->sites->len - 1LL)))->recv = _tr_str_retain(r);
#line 893 "src/racecheck.tr"
            ((RcSite*)List_ptr_get(self->cur->sites, (self->cur->sites->len - 1LL)))->meth = _tr_str_retain(m);
        }
#line 894 "src/racecheck.tr"
        RcCk_expr(self, e);
        _tr_str_release(r);
    } else if (1) {
        __auto_type _ = _t5855;
        RcCk_expr(self, e);
    }
}

__attribute__((hot)) void RcCk_record_site(RcCk* self, TrStr target, List_ptr* args, long long skip) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 898 "src/racecheck.tr"
    RcSite* s = ((RcSite*)_tr_obj_alloc(sizeof(RcSite)));
#line 899 "src/racecheck.tr"
    TrStr _sfo_t5860 = s->target;
    s->target = _tr_str_retain(target);
    _tr_str_release(_sfo_t5860);
#line 900 "src/racecheck.tr"
    { void* _cfn_t5862 = (void*)((void*)List_ptr_new()); void* _cfo_t5862 = (void*)(s->args); s->args = (List_ptr*)_cfn_t5862; _tr_ar_coll(_cfo_t5862, ({ static const _TrDropDesc _tdd_t5861 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t5861; })); }
#line 901 "src/racecheck.tr"
    long long i = skip;
#line 902 "src/racecheck.tr"
    while ((i < args->len)) {
#line 903 "src/racecheck.tr"
        ({ __auto_type _ord_t5863 = (((Expr*)List_ptr_get(args, i))); List_ptr_append(s->args, _ord_t5863); });
#line 904 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 905 "src/racecheck.tr"
    s->line = self->cur_line;
#line 906 "src/racecheck.tr"
    s->in_loop = (self->loop_depth > 0LL);
#line 907 "src/racecheck.tr"
    s->depth = self->loop_depth;
#line 908 "src/racecheck.tr"
    TrStr _sfo_t5864 = s->recv;
    s->recv = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t5864);
#line 909 "src/racecheck.tr"
    TrStr _sfo_t5865 = s->meth;
    s->meth = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t5865);
#line 910 "src/racecheck.tr"
    List_ptr_append(self->cur->sites, _tr_obj_retain(s));
#line 911 "src/racecheck.tr"
    self->seen_spawn = true;
    _tr_obj_release(s, _trdrop_RcSite);
}

__attribute__((hot)) void RcCk_exprs(RcCk* self, List_ptr* v) {
#line 914 "src/racecheck.tr"
    long long i = 0LL;
#line 915 "src/racecheck.tr"
    while ((i < v->len)) {
#line 916 "src/racecheck.tr"
        RcCk_expr(self, ((Expr*)List_ptr_get(v, i)));
#line 917 "src/racecheck.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void RcCk_comps(RcCk* self, Expr* element, List_ptr* gens) {
#line 920 "src/racecheck.tr"
    long long i = 0LL;
#line 921 "src/racecheck.tr"
    while ((i < gens->len)) {
#line 922 "src/racecheck.tr"
        ({ TrStr _apt_t5866 = _tr_str_retain((*((Comprehension**)List_ptr_get(gens, i)))->target); RcCk_declare(self, _apt_t5866); _tr_str_release(_apt_t5866); });
#line 923 "src/racecheck.tr"
        RcCk_expr(self, (*((Comprehension**)List_ptr_get(gens, i)))->iter);
#line 924 "src/racecheck.tr"
        RcCk_exprs(self, (*((Comprehension**)List_ptr_get(gens, i)))->ifs);
#line 925 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 926 "src/racecheck.tr"
    RcCk_expr(self, element);
}

__attribute__((hot)) void RcCk_expr(RcCk* self, Expr* e) {
#line 929 "src/racecheck.tr"
    if (_rc_nul(e)) {
#line 929 "src/racecheck.tr"
        return;
    }
#line 930 "src/racecheck.tr"
    __auto_type _t5867 = (*e);
    if (_t5867.tag == Expr_EIdent) {
        __auto_type n = _t5867.data.EIdent.name;
#line 932 "src/racecheck.tr"
        List_TrStr_append(self->cur->idents, n);
#line 933 "src/racecheck.tr"
        RcCk_note(self, n, false);
    } else if (_t5867.tag == Expr_EBinOp) {
        __auto_type l = _t5867.data.EBinOp.left;
__auto_type r = _t5867.data.EBinOp.right;
#line 935 "src/racecheck.tr"
        RcCk_expr(self, l);
#line 936 "src/racecheck.tr"
        RcCk_expr(self, r);
    } else if (_t5867.tag == Expr_EUnaryOp) {
        __auto_type x = _t5867.data.EUnaryOp.expr;
        RcCk_expr(self, x);
    } else if (_t5867.tag == Expr_ECall) {
        __auto_type c = _t5867.data.ECall.callee;
__auto_type args = _t5867.data.ECall.args;
#line 939 "src/racecheck.tr"
        if ((!_rc_nul(c))) {
#line 940 "src/racecheck.tr"
            __auto_type _t5868 = (*c);
            if (_t5868.tag == Expr_EIdent) {
                __auto_type fnm = _t5868.data.EIdent.name;
#line 942 "src/racecheck.tr"
                List_TrStr_append(self->cur->calls, fnm);
#line 944 "src/racecheck.tr"
                if (((_rc_has(self->cur->locals, fnm) || _rc_has(self->cur->params, fnm)) || _rc_has(self->gnames, fnm))) {
#line 944 "src/racecheck.tr"
                    List_TrStr_append(self->cur->vcalls, fnm);
                }
#line 945 "src/racecheck.tr"
                long long cai = 0LL;
#line 946 "src/racecheck.tr"
                while ((cai < args->len)) {
#line 947 "src/racecheck.tr"
                    __auto_type _t5869 = (*((Expr*)List_ptr_get(args, cai)));
                    if (_t5869.tag == Expr_EIdent) {
                        __auto_type can = _t5869.data.EIdent.name;
#line 949 "src/racecheck.tr"
                        List_TrStr_append(self->cur->ca_fn, fnm);
#line 950 "src/racecheck.tr"
                        List_i64_append(self->cur->ca_idx, cai);
#line 951 "src/racecheck.tr"
                        List_TrStr_append(self->cur->ca_name, can);
#line 952 "src/racecheck.tr"
                        List_i64_append(self->cur->ca_line, self->cur_line);
                    } else if (_t5869.tag == Expr_EClosure) {
#line 955 "src/racecheck.tr"
                        List_TrStr_append(self->cur->ca_fn, fnm);
#line 956 "src/racecheck.tr"
                        List_i64_append(self->cur->ca_idx, cai);
#line 957 "src/racecheck.tr"
                        List_TrStr_append(self->cur->ca_name, _tr_str_lit_len("<lambda>", 8LL));
#line 958 "src/racecheck.tr"
                        List_i64_append(self->cur->ca_line, self->cur_line);
                    } else if (1) {
                        __auto_type _ = _t5869;
                        /* pass */
                    }
#line 960 "src/racecheck.tr"
                    cai = (cai + 1LL);
                }
#line 961 "src/racecheck.tr"
                if (_tr_str_eqv((fnm), (_tr_str_lit_len("await_all", 9LL)))) {
#line 962 "src/racecheck.tr"
                    long long ai = 0LL;
#line 963 "src/racecheck.tr"
                    while ((ai < args->len)) {
#line 964 "src/racecheck.tr"
                        __auto_type _t5870 = (*((Expr*)List_ptr_get(args, ai)));
                        if (_t5870.tag == Expr_ECall) {
                            __auto_type c2 = _t5870.data.ECall.callee;
__auto_type a2 = _t5870.data.ECall.args;
#line 966 "src/racecheck.tr"
                            TrStr t2 = _tr_str_lit_len("", 0LL);
#line 967 "src/racecheck.tr"
                            if ((!_rc_nul(c2))) {
#line 968 "src/racecheck.tr"
                                __auto_type _t5871 = (*c2);
                                if (_t5871.tag == Expr_EIdent) {
                                    __auto_type n2 = _t5871.data.EIdent.name;
                                    TrStr _strtmp_t5872 = _tr_str_retain(n2);
                                    _tr_str_release(t2);
                                    t2 = _strtmp_t5872;
                                } else if (1) {
                                    __auto_type _ = _t5871;
                                    /* pass */
                                }
                            }
#line 971 "src/racecheck.tr"
                            RcCk_record_site(self, t2, a2, 0LL);
                            _tr_str_release(t2);
                        } else if (1) {
                            __auto_type _ = _t5870;
                            /* pass */
                        }
#line 973 "src/racecheck.tr"
                        ai = (ai + 1LL);
                    }
                }
            } else if (1) {
                __auto_type _ = _t5868;
#line 977 "src/racecheck.tr"
                TrStr gen_direct = _tr_str_lit_len("", 0LL);
#line 978 "src/racecheck.tr"
                __auto_type _t5873 = (*c);
                if (_t5873.tag == Expr_EIndex) {
                    __auto_type gc = _t5873.data.EIndex.obj;
#line 980 "src/racecheck.tr"
                    if ((!_rc_nul(gc))) {
#line 981 "src/racecheck.tr"
                        __auto_type _t5874 = (*gc);
                        if (_t5874.tag == Expr_EIdent) {
                            __auto_type gcn = _t5874.data.EIdent.name;
#line 983 "src/racecheck.tr"
                            if ((!((_rc_has(self->cur->locals, gcn) || _rc_has(self->cur->params, gcn)) || _rc_has(self->gnames, gcn)))) {
#line 983 "src/racecheck.tr"
                                TrStr _strtmp_t5875 = _tr_str_retain(gcn);
                                _tr_str_release(gen_direct);
                                gen_direct = _strtmp_t5875;
                            }
                        } else if (1) {
                            __auto_type _ = _t5874;
                            /* pass */
                        }
                    }
                } else if (1) {
                    __auto_type _ = _t5873;
                    /* pass */
                }
#line 986 "src/racecheck.tr"
                if ((!_tr_str_eqv((gen_direct), (_tr_str_lit_len("", 0LL))))) {
#line 986 "src/racecheck.tr"
                    List_TrStr_append(self->cur->calls, gen_direct);
                } else {
#line 989 "src/racecheck.tr"
                    TrStr ck_kind = _tr_str_lit_len("", 0LL);
#line 990 "src/racecheck.tr"
                    __auto_type _t5876 = (*c);
                    if (_t5876.tag == Expr_EIndex) {
                        TrStr _strtmp_t5877 = _tr_str_lit_len("[]", 2LL);
                        _tr_str_release(ck_kind);
                        ck_kind = _strtmp_t5877;
                    } else if (1) {
                        __auto_type _ = _t5876;
                        /* pass */
                    }
#line 993 "src/racecheck.tr"
                    List_TrStr_append(self->cur->vcalls, ck_kind);
#line 994 "src/racecheck.tr"
                    RcCk_expr(self, c);
                    _tr_str_release(ck_kind);
                }
                _tr_str_release(gen_direct);
            }
        }
#line 995 "src/racecheck.tr"
        RcCk_exprs(self, args);
    } else if (_t5867.tag == Expr_EMethodCall) {
        __auto_type o = _t5867.data.EMethodCall.obj;
__auto_type m = _t5867.data.EMethodCall.method;
__auto_type args = _t5867.data.EMethodCall.args;
#line 997 "src/racecheck.tr"
        RcCk_expr(self, o);
#line 998 "src/racecheck.tr"
        RcCk_exprs(self, args);
#line 999 "src/racecheck.tr"
        if ((!_rc_nul(o))) {
#line 1000 "src/racecheck.tr"
            __auto_type _t5878 = (*o);
            if (_t5878.tag == Expr_EIdent) {
                __auto_type mrn = _t5878.data.EIdent.name;
#line 1002 "src/racecheck.tr"
                long long mci2 = 0LL;
#line 1003 "src/racecheck.tr"
                while ((mci2 < args->len)) {
#line 1004 "src/racecheck.tr"
                    TrStr man = _tr_str_lit_len("", 0LL);
#line 1005 "src/racecheck.tr"
                    __auto_type _t5879 = (*((Expr*)List_ptr_get(args, mci2)));
                    if (_t5879.tag == Expr_EIdent) {
                        __auto_type an2 = _t5879.data.EIdent.name;
                        TrStr _strtmp_t5880 = _tr_str_retain(an2);
                        _tr_str_release(man);
                        man = _strtmp_t5880;
                    } else if (_t5879.tag == Expr_EClosure) {
                        TrStr _strtmp_t5881 = _tr_str_lit_len("<lambda>", 8LL);
                        _tr_str_release(man);
                        man = _strtmp_t5881;
                    } else if (1) {
                        __auto_type _ = _t5879;
                        /* pass */
                    }
#line 1009 "src/racecheck.tr"
                    if ((!_tr_str_eqv((man), (_tr_str_lit_len("", 0LL))))) {
#line 1010 "src/racecheck.tr"
                        List_TrStr_append(self->cur->mca_recv, mrn);
#line 1011 "src/racecheck.tr"
                        List_TrStr_append(self->cur->mca_m, m);
#line 1012 "src/racecheck.tr"
                        List_i64_append(self->cur->mca_idx, mci2);
#line 1013 "src/racecheck.tr"
                        List_TrStr_append(self->cur->mca_name, man);
                    }
#line 1014 "src/racecheck.tr"
                    mci2 = (mci2 + 1LL);
                    _tr_str_release(man);
                }
            } else if (1) {
                __auto_type _ = _t5878;
                /* pass */
            }
        }
#line 1016 "src/racecheck.tr"
        if (((((_tr_str_eqv((m), (_tr_str_lit_len("append", 6LL))) || _tr_str_eqv((m), (_tr_str_lit_len("push", 4LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("insert", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("set", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("put", 3LL))))) {
#line 1017 "src/racecheck.tr"
            long long mai = 0LL;
#line 1018 "src/racecheck.tr"
            while ((mai < args->len)) {
#line 1019 "src/racecheck.tr"
                RcCk_fv_note_ident(self, _tr_str_lit_len("c:", 2LL), ((Expr*)List_ptr_get(args, mai)));
#line 1020 "src/racecheck.tr"
                mai = (mai + 1LL);
            }
        }
#line 1021 "src/racecheck.tr"
        TrStr _tr_v_recv = _rc_root(o);
#line 1022 "src/racecheck.tr"
        TrStr direct = _tr_str_lit_len("", 0LL);
#line 1023 "src/racecheck.tr"
        if ((!_rc_nul(o))) {
#line 1024 "src/racecheck.tr"
            __auto_type _t5882 = (*o);
            if (_t5882.tag == Expr_EIdent) {
                __auto_type dn = _t5882.data.EIdent.name;
                TrStr _strtmp_t5883 = _tr_str_retain(dn);
                _tr_str_release(direct);
                direct = _strtmp_t5883;
            } else if (1) {
                __auto_type _ = _t5882;
                /* pass */
            }
        }
#line 1027 "src/racecheck.tr"
        if ((!_tr_str_eqv((direct), (_tr_str_lit_len("", 0LL))))) {
#line 1028 "src/racecheck.tr"
            List_TrStr_append(self->cur->mcrecv, direct);
#line 1029 "src/racecheck.tr"
            List_TrStr_append(self->cur->mcname, m);
        }
#line 1030 "src/racecheck.tr"
        if ((((_tr_str_eqv((m), (_tr_str_lit_len("join", 4LL))) || _tr_str_eqv((m), (_tr_str_lit_len("wait", 4LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("free", 4LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("await", 5LL))))) {
#line 1030 "src/racecheck.tr"
            self->seen_spawn = false;
        }
#line 1031 "src/racecheck.tr"
        if ((_tr_str_eqv((m), (_tr_str_lit_len("spawn", 5LL))) && (args->len > 0LL))) {
#line 1032 "src/racecheck.tr"
            TrStr t = _tr_str_lit_len("", 0LL);
#line 1033 "src/racecheck.tr"
            __auto_type _t5884 = (*((Expr*)List_ptr_get(args, 0LL)));
            if (_t5884.tag == Expr_EIdent) {
                __auto_type tn2 = _t5884.data.EIdent.name;
                TrStr _strtmp_t5885 = _tr_str_retain(tn2);
                _tr_str_release(t);
                t = _strtmp_t5885;
            } else if (_t5884.tag == Expr_EClosure) {
                __auto_type cps = _t5884.data.EClosure.params;
__auto_type cbody = _t5884.data.EClosure.body;
#line 1037 "src/racecheck.tr"
                RcFn* tmp = ({ TrStr _apt_t5886 = _tr_str_retain(self->cur->file); __auto_type _wr = (_rc_new_fn(_tr_str_lit_len("", 0LL), _apt_t5886, self->cur->line, true)); _tr_str_release(_apt_t5886); _wr; });
#line 1038 "src/racecheck.tr"
                long long ci = 0LL;
#line 1039 "src/racecheck.tr"
                while ((ci < cps->len)) {
#line 1040 "src/racecheck.tr"
                    ({ __auto_type _ord_t5887 = (((Param*)List_ptr_get(cps, ci))->name); List_TrStr_append(tmp->params, _ord_t5887); });
#line 1041 "src/racecheck.tr"
                    ci = (ci + 1LL);
                }
#line 1042 "src/racecheck.tr"
                RcFn* saved = _tr_obj_retain(self->cur);
#line 1043 "src/racecheck.tr"
                RcFn* _cltmp_t5888 = _tr_obj_retain(tmp);
                _tr_obj_release(self->cur, _trdrop_RcFn);
                self->cur = _cltmp_t5888;
#line 1044 "src/racecheck.tr"
                RcCk_block(self, cbody);
#line 1045 "src/racecheck.tr"
                RcFn* _cltmp_t5889 = _tr_obj_retain(saved);
                _tr_obj_release(self->cur, _trdrop_RcFn);
                self->cur = _cltmp_t5889;
#line 1046 "src/racecheck.tr"
                long long ck = 0LL;
#line 1047 "src/racecheck.tr"
                while ((ck < tmp->touched->len)) {
#line 1048 "src/racecheck.tr"
                    if ((({ __auto_type _ord_t5891 = (self->cur->locals); TrStr _at_t5890 = (List_TrStr_get(tmp->touched, ck)); __auto_type _wr = (_rc_has(_ord_t5891, _at_t5890)); _tr_str_release(_at_t5890); _wr; }) || ({ __auto_type _ord_t5893 = (self->cur->params); TrStr _at_t5892 = (List_TrStr_get(tmp->touched, ck)); __auto_type _wr = (_rc_has(_ord_t5893, _at_t5892)); _tr_str_release(_at_t5892); _wr; }))) {
#line 1049 "src/racecheck.tr"
                        ({ __auto_type _ord_t5894 = (({ TrStr _tr_cl = (RcCk_where(self, self->cur_line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-6] the closure passed to `spawn` captures '", 46LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5895 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5894); TrStr _tr_cr = (List_TrStr_get(tmp->touched, ck)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' from the spawning function by reference: the new thread would race on it and outlive it.\n      FIX: spawn a named `def` and pass '", 132LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5896 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5895); TrStr _tr_cr = (List_TrStr_get(tmp->touched, ck)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' as an argument (an owned value, a `Shared[T]`, or a `Mutex[T]`/`Atomic[T]` handle).", 85LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->cur->msgs, _ord_t5896); _tr_str_release(_ord_t5896); });
#line 1050 "src/racecheck.tr"
                        break;
                    }
#line 1051 "src/racecheck.tr"
                    ck = (ck + 1LL);
                }
                _tr_obj_release(tmp, _trdrop_RcFn);
                _tr_obj_release(saved, _trdrop_RcFn);
            } else if (1) {
                __auto_type _ = _t5884;
                /* pass */
            }
#line 1053 "src/racecheck.tr"
            if ((!_tr_str_eqv((t), (_tr_str_lit_len("", 0LL))))) {
#line 1053 "src/racecheck.tr"
                RcCk_record_site(self, t, args, 1LL);
            }
            _tr_str_release(t);
        }
#line 1054 "src/racecheck.tr"
        if (((!_tr_str_eqv((_tr_v_recv), (_tr_str_lit_len("", 0LL)))) && _rc_mut_method(m))) {
#line 1055 "src/racecheck.tr"
            List_TrStr_append(self->cur->wroot, _tr_v_recv);
#line 1056 "src/racecheck.tr"
            ({ TrStr _ord_t5897 = (_rc_first_prop(o)); List_TrStr_append(self->cur->wprop, _ord_t5897); _tr_str_release(_ord_t5897); });
#line 1057 "src/racecheck.tr"
            List_bool_append(self->cur->wafter, self->seen_spawn);
#line 1058 "src/racecheck.tr"
            RcCk_note(self, _tr_v_recv, true);
        }
        _tr_str_release(_tr_v_recv);
        _tr_str_release(direct);
    } else if (_t5867.tag == Expr_EPropAccess) {
        __auto_type o = _t5867.data.EPropAccess.obj;
        RcCk_expr(self, o);
    } else if (_t5867.tag == Expr_EIndex) {
        __auto_type o = _t5867.data.EIndex.obj;
__auto_type i = _t5867.data.EIndex._tr_v_index;
#line 1061 "src/racecheck.tr"
        RcCk_expr(self, o);
#line 1062 "src/racecheck.tr"
        RcCk_expr(self, i);
    } else if (_t5867.tag == Expr_ECast) {
        __auto_type x = _t5867.data.ECast.expr;
        RcCk_expr(self, x);
    } else if (_t5867.tag == Expr_EFString) {
        __auto_type parts = _t5867.data.EFString.parts;
#line 1065 "src/racecheck.tr"
        long long pi = 0LL;
#line 1066 "src/racecheck.tr"
        while ((pi < parts->len)) {
#line 1067 "src/racecheck.tr"
            if (((FStringPart*)List_ptr_get(parts, pi))->is_expr) {
#line 1067 "src/racecheck.tr"
                RcCk_expr(self, ((FStringPart*)List_ptr_get(parts, pi))->expr);
            }
#line 1068 "src/racecheck.tr"
            pi = (pi + 1LL);
        }
    } else if (_t5867.tag == Expr_ETryExpr) {
        __auto_type x = _t5867.data.ETryExpr.expr;
        RcCk_expr(self, x);
    } else if (_t5867.tag == Expr_EClosure) {
        __auto_type params = _t5867.data.EClosure.params;
__auto_type body = _t5867.data.EClosure.body;
#line 1071 "src/racecheck.tr"
        long long ci = 0LL;
#line 1072 "src/racecheck.tr"
        while ((ci < params->len)) {
#line 1073 "src/racecheck.tr"
            ({ TrStr _apt_t5898 = _tr_str_retain(((Param*)List_ptr_get(params, ci))->name); RcCk_declare(self, _apt_t5898); _tr_str_release(_apt_t5898); });
#line 1074 "src/racecheck.tr"
            ci = (ci + 1LL);
        }
#line 1075 "src/racecheck.tr"
        RcCk_block(self, body);
    } else if (_t5867.tag == Expr_ESuperMethodCall) {
        __auto_type args = _t5867.data.ESuperMethodCall.args;
        RcCk_exprs(self, args);
    } else if (_t5867.tag == Expr_EList) {
        __auto_type items = _t5867.data.EList.items;
#line 1078 "src/racecheck.tr"
        RcCk_exprs(self, items);
#line 1079 "src/racecheck.tr"
        long long lii = 0LL;
#line 1080 "src/racecheck.tr"
        while ((lii < items->len)) {
#line 1081 "src/racecheck.tr"
            RcCk_fv_note_ident(self, _tr_str_lit_len("c:", 2LL), ((Expr*)List_ptr_get(items, lii)));
#line 1082 "src/racecheck.tr"
            lii = (lii + 1LL);
        }
    } else if (_t5867.tag == Expr_ESet) {
        __auto_type items = _t5867.data.ESet.items;
        RcCk_exprs(self, items);
    } else if (_t5867.tag == Expr_ETuple) {
        __auto_type items = _t5867.data.ETuple.items;
        RcCk_exprs(self, items);
    } else if (_t5867.tag == Expr_EDict) {
        __auto_type ks = _t5867.data.EDict.keys;
__auto_type vs = _t5867.data.EDict.vals;
#line 1086 "src/racecheck.tr"
        RcCk_exprs(self, ks);
#line 1087 "src/racecheck.tr"
        RcCk_exprs(self, vs);
    } else if (_t5867.tag == Expr_EListComp) {
        __auto_type el = _t5867.data.EListComp.element;
__auto_type gens = _t5867.data.EListComp.generators;
        RcCk_comps(self, el, gens);
    } else if (_t5867.tag == Expr_EGeneratorExpr) {
        __auto_type el = _t5867.data.EGeneratorExpr.element;
__auto_type gens = _t5867.data.EGeneratorExpr.generators;
        RcCk_comps(self, el, gens);
    } else if (_t5867.tag == Expr_ESlice) {
        __auto_type a = _t5867.data.ESlice.start;
__auto_type b = _t5867.data.ESlice.stop;
__auto_type c = _t5867.data.ESlice.step;
#line 1091 "src/racecheck.tr"
        RcCk_expr(self, a);
#line 1092 "src/racecheck.tr"
        RcCk_expr(self, b);
#line 1093 "src/racecheck.tr"
        RcCk_expr(self, c);
    } else if (_t5867.tag == Expr_EAwait) {
        __auto_type x = _t5867.data.EAwait.expr;
#line 1095 "src/racecheck.tr"
        self->cur->awaits = (self->cur->awaits + 1LL);
#line 1096 "src/racecheck.tr"
        RcCk_expr(self, x);
    } else if (_t5867.tag == Expr_EYield) {
        __auto_type x = _t5867.data.EYield.expr;
        RcCk_expr(self, x);
    } else if (_t5867.tag == Expr_ETry) {
        __auto_type tb = _t5867.data.ETry.try_body;
__auto_type catches = _t5867.data.ETry.catches;
__auto_type fb = _t5867.data.ETry.finally_b;
#line 1099 "src/racecheck.tr"
        RcCk_block(self, tb);
#line 1100 "src/racecheck.tr"
        long long ci2 = 0LL;
#line 1101 "src/racecheck.tr"
        while ((ci2 < catches->len)) {
#line 1102 "src/racecheck.tr"
            RcCk_pblock(self, (*((CatchClause**)List_ptr_get(catches, ci2)))->body);
#line 1103 "src/racecheck.tr"
            ci2 = (ci2 + 1LL);
        }
#line 1104 "src/racecheck.tr"
        RcCk_block(self, fb);
    } else if (_t5867.tag == Expr_ERange) {
        __auto_type a = _t5867.data.ERange.start;
__auto_type b = _t5867.data.ERange.end;
#line 1106 "src/racecheck.tr"
        RcCk_expr(self, a);
#line 1107 "src/racecheck.tr"
        RcCk_expr(self, b);
    } else if (_t5867.tag == Expr_EIfElse) {
        __auto_type c = _t5867.data.EIfElse.cond;
__auto_type a = _t5867.data.EIfElse.then_expr;
__auto_type b = _t5867.data.EIfElse.else_expr;
#line 1109 "src/racecheck.tr"
        RcCk_expr(self, c);
#line 1110 "src/racecheck.tr"
        RcCk_expr(self, a);
#line 1111 "src/racecheck.tr"
        RcCk_expr(self, b);
    } else if (_t5867.tag == Expr_EDo) {
        __auto_type b = _t5867.data.EDo.body;
        RcCk_block(self, b);
    } else if (_t5867.tag == Expr_EMatch) {
        __auto_type s = _t5867.data.EMatch.subj;
__auto_type arms = _t5867.data.EMatch.arms;
#line 1114 "src/racecheck.tr"
        RcCk_expr(self, s);
#line 1115 "src/racecheck.tr"
        long long mi = 0LL;
#line 1116 "src/racecheck.tr"
        while ((mi < arms->len)) {
#line 1117 "src/racecheck.tr"
            RcCk_expr(self, ((MatchArm*)List_ptr_get(arms, mi))->guard);
#line 1118 "src/racecheck.tr"
            RcCk_pblock(self, ((MatchArm*)List_ptr_get(arms, mi))->body);
#line 1119 "src/racecheck.tr"
            mi = (mi + 1LL);
        }
    } else if (_t5867.tag == Expr_EMacroCall) {
        __auto_type args = _t5867.data.EMacroCall.args;
        RcCk_exprs(self, args);
    } else if (_t5867.tag == Expr_ELoop) {
        __auto_type b = _t5867.data.ELoop.body;
        RcCk_block(self, b);
    } else if (_t5867.tag == Expr_EWhileExpr) {
        __auto_type c = _t5867.data.EWhileExpr.cond;
__auto_type b = _t5867.data.EWhileExpr.body;
__auto_type eb = _t5867.data.EWhileExpr.else_body;
#line 1123 "src/racecheck.tr"
        RcCk_expr(self, c);
#line 1124 "src/racecheck.tr"
        RcCk_block(self, b);
#line 1125 "src/racecheck.tr"
        RcCk_block(self, eb);
    } else if (1) {
        __auto_type _ = _t5867;
        /* pass */
    }
}

__attribute__((hot)) void RcCk_add_method(RcCk* self, FunctionDef* f, TrStr cls, TrStr file, bool lib) {
#line 1129 "src/racecheck.tr"
    ({ TrStr _at_t5899 = (({ TrStr _tr_cl = (_tr_strx_concatv((cls), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (f->name)); _tr_str_release(_tr_cl); _tr_cres; })); RcCk_add_fn_named(self, f, _at_t5899, file, lib); _tr_str_release(_at_t5899); });
}

__attribute__((hot)) void RcCk_add_fn(RcCk* self, FunctionDef* f, TrStr file, bool lib) {
#line 1132 "src/racecheck.tr"
    ({ TrStr _apt_t5900 = _tr_str_retain(f->name); RcCk_add_fn_named(self, f, _apt_t5900, file, lib); _tr_str_release(_apt_t5900); });
}

__attribute__((hot)) void RcCk_add_fn_named(RcCk* self, FunctionDef* f, TrStr nm, TrStr file, bool lib) {
#line 1135 "src/racecheck.tr"
    RcFn* rf = _rc_new_fn(nm, file, f->line, (lib || f->is_lib));
#line 1136 "src/racecheck.tr"
    long long pi = 0LL;
#line 1137 "src/racecheck.tr"
    while ((pi < f->params->len)) {
#line 1138 "src/racecheck.tr"
        ({ __auto_type _ord_t5901 = (((Param*)List_ptr_get(f->params, pi))->name); List_TrStr_append(rf->params, _ord_t5901); });
#line 1139 "src/racecheck.tr"
        if ((!rf->is_lib)) {
#line 1139 "src/racecheck.tr"
            ({ __auto_type _ord_t5902 = (((Param*)List_ptr_get(f->params, pi))->ty); __auto_type _ord_t5903 = (f->line); RcCk_ty_check(self, _ord_t5902, file, _ord_t5903); });
        }
#line 1140 "src/racecheck.tr"
        AstType** pt = ((Param*)List_ptr_get(f->params, pi))->ty;
#line 1141 "src/racecheck.tr"
        if ((((unsigned long long)(pt)) != ((unsigned long long)(0LL)))) {
#line 1142 "src/racecheck.tr"
            ({ __auto_type _ord_t5904 = ((*pt)->name); List_TrStr_append(rf->ptypes, _ord_t5904); });
#line 1143 "src/racecheck.tr"
            if (((*pt)->args->len > 0LL)) {
#line 1143 "src/racecheck.tr"
                ({ __auto_type _ord_t5905 = ((*((AstType**)List_ptr_get((*pt)->args, 0LL)))->name); List_TrStr_append(rf->pinner, _ord_t5905); });
            } else {
#line 1144 "src/racecheck.tr"
                List_TrStr_append(rf->pinner, _tr_str_lit_len("", 0LL));
            }
        } else {
#line 1146 "src/racecheck.tr"
            List_TrStr_append(rf->ptypes, _tr_str_lit_len("", 0LL));
#line 1147 "src/racecheck.tr"
            List_TrStr_append(rf->pinner, _tr_str_lit_len("", 0LL));
        }
#line 1148 "src/racecheck.tr"
        pi = (pi + 1LL);
    }
#line 1149 "src/racecheck.tr"
    List_ptr_append(self->fns, _tr_obj_retain(rf));
#line 1150 "src/racecheck.tr"
    if (rf->is_lib) {
#line 1150 "src/racecheck.tr"
        _tr_obj_release(rf, _trdrop_RcFn);
        return;
    }
#line 1151 "src/racecheck.tr"
    RcFn* saved = _tr_obj_retain(self->cur);
#line 1152 "src/racecheck.tr"
    long long saved_line = self->cur_line;
#line 1153 "src/racecheck.tr"
    long long saved_ld = self->loop_depth;
#line 1154 "src/racecheck.tr"
    bool saved_sp = self->seen_spawn;
#line 1155 "src/racecheck.tr"
    RcFn* _cltmp_t5906 = _tr_obj_retain(rf);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t5906;
#line 1156 "src/racecheck.tr"
    self->cur_line = f->line;
#line 1157 "src/racecheck.tr"
    self->loop_depth = 0LL;
#line 1158 "src/racecheck.tr"
    self->seen_spawn = false;
#line 1159 "src/racecheck.tr"
    RcCk_block(self, f->body);
#line 1160 "src/racecheck.tr"
    long long tw = 0LL;
#line 1161 "src/racecheck.tr"
    while ((tw < rf->thr_made->len)) {
#line 1162 "src/racecheck.tr"
        if (({ __auto_type _ord_t5908 = (rf->idents); TrStr _at_t5907 = (List_TrStr_get(rf->thr_made, tw)); __auto_type _wr = ((!_rc_has(_ord_t5908, _at_t5907))); _tr_str_release(_at_t5907); _wr; })) {
#line 1163 "src/racecheck.tr"
            ({ __auto_type _ord_t5909 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("W|", 2LL)), (file))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(List_i64_get(rf->thr_line, tw))))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [T-9] the Thread handle '", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5910 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5909); TrStr _tr_cr = (List_TrStr_get(rf->thr_made, tw)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is never joined, detached or used: the thread runs unsupervised and the program may exit while it is still working.\n      FIX: call `", 135LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5911 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5910); TrStr _tr_cr = (List_TrStr_get(rf->thr_made, tw)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".join()` (wait for it) or `", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5912 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5911); TrStr _tr_cr = (List_TrStr_get(rf->thr_made, tw)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".detach()` (run independently).", 31LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(rf->msgs, _ord_t5912); _tr_str_release(_ord_t5912); });
        }
#line 1164 "src/racecheck.tr"
        tw = (tw + 1LL);
    }
#line 1165 "src/racecheck.tr"
    RcFn* _cltmp_t5913 = _tr_obj_retain(saved);
    _tr_obj_release(self->cur, _trdrop_RcFn);
    self->cur = _cltmp_t5913;
#line 1166 "src/racecheck.tr"
    self->cur_line = saved_line;
#line 1167 "src/racecheck.tr"
    self->loop_depth = saved_ld;
#line 1168 "src/racecheck.tr"
    self->seen_spawn = saved_sp;
    _tr_obj_release(rf, _trdrop_RcFn);
    _tr_obj_release(saved, _trdrop_RcFn);
}

__attribute__((hot)) void RcCk_add_global(RcCk* self, TrStr name, bool is_mut, bool is_const, AstType** ty, Expr* v, TrStr df) {
#line 1171 "src/racecheck.tr"
    if ((!_rc_nul(v))) {
#line 1171 "src/racecheck.tr"
        ({ TrStr _at_t5914 = (_tr_strx_concatv((_tr_str_lit_len("g:", 2LL)), (name))); RcCk_fv_note(self, _at_t5914, v); _tr_str_release(_at_t5914); });
    }
#line 1172 "src/racecheck.tr"
    List_TrStr_append(self->gnames, name);
#line 1173 "src/racecheck.tr"
    List_TrStr_append(self->gfiles, df);
#line 1174 "src/racecheck.tr"
    TrStr tn = _tr_str_lit_len("", 0LL);
#line 1175 "src/racecheck.tr"
    if ((((unsigned long long)(ty)) != ((unsigned long long)(0LL)))) {
#line 1175 "src/racecheck.tr"
        TrStr _strtmp_t5915 = _tr_str_retain((*ty)->name);
        _tr_str_release(tn);
        tn = _strtmp_t5915;
    }
#line 1176 "src/racecheck.tr"
    if (_tr_str_eqv((tn), (_tr_str_lit_len("", 0LL)))) {
#line 1176 "src/racecheck.tr"
        TrStr _strtmp_t5916 = _rc_ctor_name(v);
        _tr_str_release(tn);
        tn = _strtmp_t5916;
    }
#line 1177 "src/racecheck.tr"
    bool sync = _rc_sync_ty(tn);
#line 1178 "src/racecheck.tr"
    if (((!sync) && (!_tr_str_eqv((tn), (_tr_str_lit_len("", 0LL)))))) {
#line 1179 "src/racecheck.tr"
        long long ci0 = RcCk_find_class(self, tn);
#line 1180 "src/racecheck.tr"
        if (((ci0 >= 0LL) && List_bool_get(self->class_lib, ci0))) {
#line 1180 "src/racecheck.tr"
            sync = true;
        }
    }
#line 1181 "src/racecheck.tr"
    if ((_tr_str_eqv((tn), (_tr_str_lit_len("", 0LL))) && (!_rc_nul(v)))) {
#line 1182 "src/racecheck.tr"
        __auto_type _t5917 = (*v);
        if (_t5917.tag == Expr_ELitInt) {
            __auto_type _ = _t5917.data.ELitInt.val;
            /* pass */
        } else if (_t5917.tag == Expr_ELitFloat) {
            __auto_type _ = _t5917.data.ELitFloat.val;
            /* pass */
        } else if (_t5917.tag == Expr_ELitStr) {
            /* pass */
        } else if (_t5917.tag == Expr_ELitBool) {
            __auto_type _ = _t5917.data.ELitBool.val;
            /* pass */
        } else if (_t5917.tag == Expr_EList) {
            __auto_type _ = _t5917.data.EList.items;
            /* pass */
        } else if (_t5917.tag == Expr_EDict) {
            /* pass */
        } else if (1) {
            __auto_type _ = _t5917;
            sync = true;
        }
    }
#line 1190 "src/racecheck.tr"
    if ((!(is_mut && (!is_const)))) {
#line 1192 "src/racecheck.tr"
        bool content_mut = (((((_tr_str_eqv((tn), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Set", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Map", 3LL)))) || (RcCk_find_class(self, tn) >= 0LL));
#line 1193 "src/racecheck.tr"
        if ((_tr_str_eqv((tn), (_tr_str_lit_len("", 0LL))) && (!_rc_nul(v)))) {
#line 1194 "src/racecheck.tr"
            __auto_type _t5918 = (*v);
            if (_t5918.tag == Expr_EList) {
                __auto_type _ = _t5918.data.EList.items;
                content_mut = true;
            } else if (_t5918.tag == Expr_EDict) {
                content_mut = true;
            } else if (_t5918.tag == Expr_ESet) {
                __auto_type _ = _t5918.data.ESet.items;
                content_mut = true;
            } else if (1) {
                __auto_type _ = _t5918;
                /* pass */
            }
        }
#line 1199 "src/racecheck.tr"
        if ((!content_mut)) {
#line 1199 "src/racecheck.tr"
            sync = true;
        }
    }
#line 1200 "src/racecheck.tr"
    List_bool_append(self->gsync, sync);
#line 1201 "src/racecheck.tr"
    List_TrStr_append(self->gtn, tn);
    _tr_str_release(tn);
}

__attribute__((hot)) long long RcCk_find_fn(RcCk* self, TrStr name) {
#line 1204 "src/racecheck.tr"
    long long i = 0LL;
#line 1205 "src/racecheck.tr"
    while ((i < self->fns->len)) {
#line 1206 "src/racecheck.tr"
        if ((_tr_str_eqv((((RcFn*)List_ptr_get(self->fns, i))->name), (name)) && (!((RcFn*)List_ptr_get(self->fns, i))->is_lib))) {
#line 1206 "src/racecheck.tr"
            return i;
        }
#line 1207 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1208 "src/racecheck.tr"
    return (0LL - 1LL);
}

__attribute__((hot)) long long RcCk_find_class(RcCk* self, TrStr name) {
#line 1211 "src/racecheck.tr"
    long long i = 0LL;
#line 1212 "src/racecheck.tr"
    while ((i < self->classes->len)) {
#line 1213 "src/racecheck.tr"
        if (_tr_str_eqv((((ClassDef*)List_ptr_get(self->classes, i))->name), (name))) {
#line 1213 "src/racecheck.tr"
            return i;
        }
#line 1214 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1215 "src/racecheck.tr"
    return (0LL - 1LL);
}

__attribute__((hot)) bool RcCk_field_plain(RcCk* self, TrStr cn, TrStr prop) {
#line 1219 "src/racecheck.tr"
    long long ci = RcCk_find_class(self, cn);
#line 1220 "src/racecheck.tr"
    if ((ci < 0LL)) {
#line 1220 "src/racecheck.tr"
        return false;
    }
#line 1221 "src/racecheck.tr"
    ClassDef* cls = ((ClassDef*)List_ptr_get(self->classes, ci));
#line 1222 "src/racecheck.tr"
    long long i = 0LL;
#line 1223 "src/racecheck.tr"
    while ((i < cls->fields->len)) {
#line 1224 "src/racecheck.tr"
        if (_tr_str_eqv((((FieldDef*)List_ptr_get(cls->fields, i))->name), (prop))) {
#line 1225 "src/racecheck.tr"
            AstType** ft = ((FieldDef*)List_ptr_get(cls->fields, i))->ty;
#line 1226 "src/racecheck.tr"
            if ((((unsigned long long)(ft)) == ((unsigned long long)(0LL)))) {
#line 1226 "src/racecheck.tr"
                return false;
            }
#line 1227 "src/racecheck.tr"
            TrStr tn = _tr_str_retain((*ft)->name);
#line 1228 "src/racecheck.tr"
            if (_rc_sync_ty(tn)) {
#line 1228 "src/racecheck.tr"
                _tr_str_release(tn);
                return false;
            }
#line 1229 "src/racecheck.tr"
            long long ni = RcCk_find_class(self, tn);
#line 1230 "src/racecheck.tr"
            if (((ni >= 0LL) && List_bool_get(self->class_lib, ni))) {
#line 1230 "src/racecheck.tr"
                _tr_str_release(tn);
                return false;
            }
#line 1231 "src/racecheck.tr"
            _tr_str_release(tn);
            return true;
        }
#line 1232 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1233 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) long long RcCk_fn_index(RcCk* self, TrStr name) {
#line 1237 "src/racecheck.tr"
    if ((!self->vtaken_ok)) {
#line 1237 "src/racecheck.tr"
        RcCk_value_taken(self);
    }
#line 1238 "src/racecheck.tr"
    if (_tr_dict_contains(self->fnmap, _tr_strz(name))) {
#line 1238 "src/racecheck.tr"
        return ((long long)(uintptr_t)_tr_dict_get(self->fnmap, _tr_strz(name)));
    }
#line 1239 "src/racecheck.tr"
    return (0LL - 1LL);
}

__attribute__((hot)) List_i64* RcCk_value_taken(RcCk* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1244 "src/racecheck.tr"
    if (self->vtaken_ok) {
#line 1244 "src/racecheck.tr"
        return ((List_i64*)_tr_coll_retain(self->vtaken));
    }
#line 1245 "src/racecheck.tr"
    self->vtaken_ok = true;
#line 1246 "src/racecheck.tr"
    { void* _cfn_t5920 = (void*)(_tr_dict_new(64LL)); void* _cfo_t5920 = (void*)(self->fnmap); self->fnmap = (TrMap*)_cfn_t5920; _tr_ar_coll(_cfo_t5920, ({ static const _TrDropDesc _tdd_t5919 = {_TR_DK_DICT, 0, 0}; &_tdd_t5919; })); }
#line 1247 "src/racecheck.tr"
    long long fi = (self->fns->len - 1LL);
#line 1248 "src/racecheck.tr"
    while ((fi >= 0LL)) {
#line 1249 "src/racecheck.tr"
        if ((!((RcFn*)List_ptr_get(self->fns, fi))->is_lib)) {
#line 1249 "src/racecheck.tr"
            ({ __auto_type _ord_t5921 = (((RcFn*)List_ptr_get(self->fns, fi))->name); _tr_dict_set(self->fnmap, _tr_strz(_ord_t5921), fi); });
        }
#line 1250 "src/racecheck.tr"
        fi = (fi - 1LL);
    }
#line 1251 "src/racecheck.tr"
    { void* _cfn_t5923 = (void*)((void*)List_i64_new()); void* _cfo_t5923 = (void*)(self->vtaken); self->vtaken = (List_i64*)_cfn_t5923; _tr_ar_coll(_cfo_t5923, ({ static const _TrDropDesc _tdd_t5922 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t5922; })); }
#line 1252 "src/racecheck.tr"
    long long i = 0LL;
#line 1253 "src/racecheck.tr"
    while ((i < self->fns->len)) {
#line 1254 "src/racecheck.tr"
        RcFn* f = ((RcFn*)List_ptr_get(self->fns, i));
#line 1255 "src/racecheck.tr"
        if ((!f->is_lib)) {
#line 1256 "src/racecheck.tr"
            long long j = 0LL;
#line 1257 "src/racecheck.tr"
            while ((j < f->idents->len)) {
#line 1258 "src/racecheck.tr"
                TrStr nm = List_TrStr_get(f->idents, j);
#line 1259 "src/racecheck.tr"
                if (((_tr_dict_contains(self->fnmap, _tr_strz(nm)) && (!_rc_has(f->locals, nm))) && (!_rc_has(f->params, nm)))) {
#line 1260 "src/racecheck.tr"
                    long long ni = ((long long)(uintptr_t)_tr_dict_get(self->fnmap, _tr_strz(nm)));
#line 1261 "src/racecheck.tr"
                    if ((!_rc_idx_has(self->vtaken, ni))) {
#line 1261 "src/racecheck.tr"
                        List_i64_append(self->vtaken, ni);
                    }
                }
#line 1262 "src/racecheck.tr"
                j = (j + 1LL);
                _tr_str_release(nm);
            }
        }
#line 1263 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1264 "src/racecheck.tr"
    long long tj = 0LL;
#line 1265 "src/racecheck.tr"
    while ((tj < self->top_idents->len)) {
#line 1266 "src/racecheck.tr"
        TrStr tn = List_TrStr_get(self->top_idents, tj);
#line 1267 "src/racecheck.tr"
        if (_tr_dict_contains(self->fnmap, _tr_strz(tn))) {
#line 1268 "src/racecheck.tr"
            long long tni = ((long long)(uintptr_t)_tr_dict_get(self->fnmap, _tr_strz(tn)));
#line 1269 "src/racecheck.tr"
            if ((!_rc_idx_has(self->vtaken, tni))) {
#line 1269 "src/racecheck.tr"
                List_i64_append(self->vtaken, tni);
            }
        }
#line 1270 "src/racecheck.tr"
        tj = (tj + 1LL);
        _tr_str_release(tn);
    }
#line 1271 "src/racecheck.tr"
    return ((List_i64*)_tr_coll_retain(self->vtaken));
}

__attribute__((hot)) bool RcCk_has_field(RcCk* self, TrStr cn, TrStr m) {
#line 1275 "src/racecheck.tr"
    long long ci = RcCk_find_class(self, cn);
#line 1276 "src/racecheck.tr"
    if ((ci < 0LL)) {
#line 1276 "src/racecheck.tr"
        return false;
    }
#line 1277 "src/racecheck.tr"
    ClassDef* cls = ((ClassDef*)List_ptr_get(self->classes, ci));
#line 1278 "src/racecheck.tr"
    long long i = 0LL;
#line 1279 "src/racecheck.tr"
    while ((i < cls->fields->len)) {
#line 1280 "src/racecheck.tr"
        if (_tr_str_eqv((((FieldDef*)List_ptr_get(cls->fields, i))->name), (m))) {
#line 1280 "src/racecheck.tr"
            return true;
        }
#line 1281 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1282 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) void RcCk_reach_add(RcCk* self, List_i64* seen, long long ni, TrStr note) {
#line 1285 "src/racecheck.tr"
    if (((ni < 0LL) || _rc_idx_has(seen, ni))) {
#line 1285 "src/racecheck.tr"
        return;
    }
#line 1286 "src/racecheck.tr"
    List_i64_append(seen, ni);
#line 1287 "src/racecheck.tr"
    List_TrStr_append(self->rnote, note);
}

__attribute__((hot)) List_i64* RcCk_reach(RcCk* self, long long ti) {
#line 1293 "src/racecheck.tr"
    List_i64* seeds = (void*)List_i64_new();
#line 1294 "src/racecheck.tr"
    List_i64_append(seeds, ti);
#line 1295 "src/racecheck.tr"
    return RcCk_reach_from(self, seeds, _tr_str_lit_len("", 0LL));
}

__attribute__((hot)) List_i64* RcCk_reach_from(RcCk* self, List_i64* seeds, TrStr note0) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1298 "src/racecheck.tr"
    List_i64* seen = (void*)List_i64_new();
#line 1299 "src/racecheck.tr"
    { void* _cfn_t5925 = (void*)((void*)List_TrStr_new()); void* _cfo_t5925 = (void*)(self->rnote); self->rnote = (List_TrStr*)_cfn_t5925; _tr_ar_coll(_cfo_t5925, ({ static const _TrDropDesc _tdd_t5924 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t5924; })); }
#line 1300 "src/racecheck.tr"
    long long si = 0LL;
#line 1301 "src/racecheck.tr"
    while ((si < seeds->len)) {
#line 1302 "src/racecheck.tr"
        RcCk_reach_add(self, seen, List_i64_get(seeds, si), note0);
#line 1303 "src/racecheck.tr"
        si = (si + 1LL);
    }
#line 1304 "src/racecheck.tr"
    long long k = 0LL;
#line 1305 "src/racecheck.tr"
    while ((k < seen->len)) {
#line 1306 "src/racecheck.tr"
        RcFn* f = ({ __auto_type _ord_t5926 = (List_i64_get(seen, k)); __auto_type _wr = (((RcFn*)List_ptr_get(self->fns, _ord_t5926))); _wr; });
#line 1307 "src/racecheck.tr"
        TrStr pnote = List_TrStr_get(self->rnote, k);
#line 1308 "src/racecheck.tr"
        long long ci = 0LL;
#line 1309 "src/racecheck.tr"
        while ((ci < f->calls->len)) {
#line 1310 "src/racecheck.tr"
            ({ TrStr _at_t5927 = (List_TrStr_get(f->calls, ci)); RcCk_reach_add(self, seen, RcCk_fn_index(self, _at_t5927), pnote); _tr_str_release(_at_t5927); });
#line 1311 "src/racecheck.tr"
            ci = (ci + 1LL);
        }
#line 1316 "src/racecheck.tr"
        TrStr vname = _tr_str_lit_len("", 0LL);
#line 1317 "src/racecheck.tr"
        bool has_v = false;
#line 1318 "src/racecheck.tr"
        long long vci = 0LL;
#line 1319 "src/racecheck.tr"
        while ((vci < f->vcalls->len)) {
#line 1320 "src/racecheck.tr"
            TrStr vc = List_TrStr_get(f->vcalls, vci);
#line 1321 "src/racecheck.tr"
            if ((!_rc_has(f->params, vc))) {
#line 1322 "src/racecheck.tr"
                List_i64* vtg = (void*)List_i64_new();
#line 1323 "src/racecheck.tr"
                self->fv_unknown = false;
#line 1324 "src/racecheck.tr"
                TrStr vshown = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (vc))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 1325 "src/racecheck.tr"
                if (_tr_str_eqv((vc), (_tr_str_lit_len("[]", 2LL)))) {
#line 1326 "src/racecheck.tr"
                    vtg = RcCk_fv_targets(self, _tr_str_lit_len("c:", 2LL));
#line 1327 "src/racecheck.tr"
                    TrStr _strtmp_t5928 = _tr_str_lit_len("an element of a collection of functions", 39LL);
                    _tr_str_release(vshown);
                    vshown = _strtmp_t5928;
                } else if (_tr_str_eqv((vc), (_tr_str_lit_len("", 0LL)))) {
#line 1328 "src/racecheck.tr"
                    self->fv_unknown = true;
                } else if (_rc_has(f->locals, vc)) {
#line 1330 "src/racecheck.tr"
                    vtg = RcCk_fn_value_targets_exact(self, f, vc);
#line 1331 "src/racecheck.tr"
                    if ((vtg->len == 0LL)) {
#line 1331 "src/racecheck.tr"
                        self->fv_unknown = true;
                    }
                } else if (_rc_has(self->gnames, vc)) {
#line 1332 "src/racecheck.tr"
                    vtg = ({ TrStr _at_t5929 = (_tr_strx_concatv((_tr_str_lit_len("g:", 2LL)), (vc))); __auto_type _wr = (RcCk_fv_targets(self, _at_t5929)); _tr_str_release(_at_t5929); _wr; });
                } else {
#line 1333 "src/racecheck.tr"
                    self->fv_unknown = true;
                }
#line 1334 "src/racecheck.tr"
                if (self->fv_unknown) {
#line 1335 "src/racecheck.tr"
                    if ((!has_v)) {
#line 1336 "src/racecheck.tr"
                        TrStr _strtmp_t5930 = _tr_str_retain(vc);
                        _tr_str_release(vname);
                        vname = _strtmp_t5930;
#line 1337 "src/racecheck.tr"
                        if (_tr_str_eqv((vc), (_tr_str_lit_len("[]", 2LL)))) {
#line 1337 "src/racecheck.tr"
                            TrStr _strtmp_t5931 = _tr_str_lit_len("", 0LL);
                            _tr_str_release(vname);
                            vname = _strtmp_t5931;
                        }
                    }
#line 1338 "src/racecheck.tr"
                    has_v = true;
                } else {
#line 1340 "src/racecheck.tr"
                    long long vti = 0LL;
#line 1341 "src/racecheck.tr"
                    while ((vti < vtg->len)) {
#line 1342 "src/racecheck.tr"
                        TrStr n4 = _tr_str_retain(pnote);
#line 1343 "src/racecheck.tr"
                        if (_tr_str_eqv((n4), (_tr_str_lit_len("", 0LL)))) {
#line 1343 "src/racecheck.tr"
                            TrStr _strtmp_t5934 = ({ __auto_type _ord_t5933 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (f->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' calls ", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (vshown)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(", which may hold '", 18LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5932 = (List_i64_get(vtg, vti)); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5933); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (((RcFn*)List_ptr_get(self->fns, _ord_t5932))->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
                            _tr_str_release(n4);
                            n4 = _strtmp_t5934;
                        }
#line 1344 "src/racecheck.tr"
                        RcCk_reach_add(self, seen, List_i64_get(vtg, vti), n4);
#line 1345 "src/racecheck.tr"
                        vti = (vti + 1LL);
                        _tr_str_release(n4);
                    }
                }
                List_i64_free(vtg);
                _tr_str_release(vshown);
            }
#line 1346 "src/racecheck.tr"
            vci = (vci + 1LL);
            _tr_str_release(vc);
        }
#line 1347 "src/racecheck.tr"
        long long mci = 0LL;
#line 1348 "src/racecheck.tr"
        while ((mci < f->mcrecv->len)) {
#line 1349 "src/racecheck.tr"
            TrStr rcv = List_TrStr_get(f->mcrecv, mci);
#line 1350 "src/racecheck.tr"
            TrStr rcn = _tr_str_lit_len("", 0LL);
#line 1351 "src/racecheck.tr"
            if (_tr_str_eqv((rcv), (_tr_str_lit_len("self", 4LL)))) {
#line 1352 "src/racecheck.tr"
                long long dot = ({ TrStr _apt_t5935 = _tr_str_retain(f->name); __auto_type _wr = (_rc_dot(_apt_t5935)); _tr_str_release(_apt_t5935); _wr; });
#line 1353 "src/racecheck.tr"
                if ((dot > 0LL)) {
#line 1353 "src/racecheck.tr"
                    TrStr _strtmp_t5936 = _tr_str_slicev((f->name), 0LL, dot);
                    _tr_str_release(rcn);
                    rcn = _strtmp_t5936;
                }
            } else {
#line 1355 "src/racecheck.tr"
                TrStr _strtmp_t5937 = RcCk_lclass(self, f, rcv);
                _tr_str_release(rcn);
                rcn = _strtmp_t5937;
#line 1356 "src/racecheck.tr"
                if (_tr_str_eqv((rcn), (_tr_str_lit_len("", 0LL)))) {
#line 1357 "src/racecheck.tr"
                    long long gj = 0LL;
#line 1358 "src/racecheck.tr"
                    while ((gj < self->gnames->len)) {
#line 1359 "src/racecheck.tr"
                        if (({ TrStr _cmpa_t5938 = (List_TrStr_get(self->gnames, gj)); TrStr _cmpb_t5939 = (rcv); _Bool _cmpr_t5940 = _tr_str_eqv(_cmpa_t5938, _cmpb_t5939); _tr_str_release(_cmpa_t5938); _cmpr_t5940; })) {
#line 1359 "src/racecheck.tr"
                            TrStr _strtmp_t5941 = List_TrStr_get(self->gtn, gj);
                            _tr_str_release(rcn);
                            rcn = _strtmp_t5941;
                        }
#line 1360 "src/racecheck.tr"
                        gj = (gj + 1LL);
                    }
                }
            }
#line 1361 "src/racecheck.tr"
            if ((!_tr_str_eqv((rcn), (_tr_str_lit_len("", 0LL))))) {
#line 1362 "src/racecheck.tr"
                long long mni = ({ TrStr _at_t5942 = (({ TrStr _tr_cl = (_tr_strx_concatv((rcn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cr = (List_TrStr_get(f->mcname, mci)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = (RcCk_fn_index(self, _at_t5942)); _tr_str_release(_at_t5942); _wr; });
#line 1363 "src/racecheck.tr"
                if ((mni >= 0LL)) {
#line 1363 "src/racecheck.tr"
                    RcCk_reach_add(self, seen, mni, pnote);
                } else if (({ TrStr _at_t5943 = (List_TrStr_get(f->mcname, mci)); __auto_type _wr = (RcCk_has_field(self, rcn, _at_t5943)); _tr_str_release(_at_t5943); _wr; })) {
#line 1366 "src/racecheck.tr"
                    self->fv_unknown = false;
#line 1367 "src/racecheck.tr"
                    List_i64* ftg = ({ TrStr _at_t5944 = (({ TrStr _tr_cr = (List_TrStr_get(f->mcname, mci)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("f:", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = (RcCk_fv_targets(self, _at_t5944)); _tr_str_release(_at_t5944); _wr; });
#line 1368 "src/racecheck.tr"
                    if ((self->fv_unknown || (ftg->len == 0LL))) {
#line 1369 "src/racecheck.tr"
                        if ((!has_v)) {
#line 1369 "src/racecheck.tr"
                            TrStr _strtmp_t5945 = ({ TrStr _tr_cl = (_tr_strx_concatv((rcv), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cr = (List_TrStr_get(f->mcname, mci)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
                            _tr_str_release(vname);
                            vname = _strtmp_t5945;
                        }
#line 1370 "src/racecheck.tr"
                        has_v = true;
                    } else {
#line 1372 "src/racecheck.tr"
                        long long fti = 0LL;
#line 1373 "src/racecheck.tr"
                        while ((fti < ftg->len)) {
#line 1374 "src/racecheck.tr"
                            TrStr n5 = _tr_str_retain(pnote);
#line 1375 "src/racecheck.tr"
                            if (_tr_str_eqv((n5), (_tr_str_lit_len("", 0LL)))) {
#line 1375 "src/racecheck.tr"
                                TrStr _strtmp_t5949 = ({ __auto_type _ord_t5946 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (f->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' calls the field '", 19LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (rcv)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5948 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5946); TrStr _tr_cr = (List_TrStr_get(f->mcname, mci)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which may hold '", 19LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5947 = (List_i64_get(ftg, fti)); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5948); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (((RcFn*)List_ptr_get(self->fns, _ord_t5947))->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
                                _tr_str_release(n5);
                                n5 = _strtmp_t5949;
                            }
#line 1376 "src/racecheck.tr"
                            RcCk_reach_add(self, seen, List_i64_get(ftg, fti), n5);
#line 1377 "src/racecheck.tr"
                            fti = (fti + 1LL);
                            _tr_str_release(n5);
                        }
                    }
                }
            }
#line 1378 "src/racecheck.tr"
            mci = (mci + 1LL);
            _tr_str_release(rcv);
            _tr_str_release(rcn);
        }
#line 1380 "src/racecheck.tr"
        long long ii = 0LL;
#line 1381 "src/racecheck.tr"
        while ((ii < f->idents->len)) {
#line 1382 "src/racecheck.tr"
            TrStr nm = List_TrStr_get(f->idents, ii);
#line 1383 "src/racecheck.tr"
            long long ni = RcCk_fn_index(self, nm);
#line 1384 "src/racecheck.tr"
            if ((((ni >= 0LL) && (!_rc_has(f->locals, nm))) && (!_rc_has(f->params, nm)))) {
#line 1385 "src/racecheck.tr"
                TrStr n2 = _tr_str_retain(pnote);
#line 1386 "src/racecheck.tr"
                if (_tr_str_eqv((n2), (_tr_str_lit_len("", 0LL)))) {
#line 1386 "src/racecheck.tr"
                    TrStr _strtmp_t5950 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (f->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' uses the function '", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' as a value, so the thread may call it", 39LL))); _tr_str_release(_tr_cl); _tr_cres; });
                    _tr_str_release(n2);
                    n2 = _strtmp_t5950;
                }
#line 1387 "src/racecheck.tr"
                RcCk_reach_add(self, seen, ni, n2);
                _tr_str_release(n2);
            }
#line 1388 "src/racecheck.tr"
            ii = (ii + 1LL);
            _tr_str_release(nm);
        }
#line 1389 "src/racecheck.tr"
        if (has_v) {
#line 1392 "src/racecheck.tr"
            List_i64* vt = RcCk_value_taken(self);
#line 1393 "src/racecheck.tr"
            long long vi = 0LL;
#line 1394 "src/racecheck.tr"
            while ((vi < vt->len)) {
#line 1395 "src/racecheck.tr"
                TrStr n3 = _tr_str_retain(pnote);
#line 1396 "src/racecheck.tr"
                if (_tr_str_eqv((n3), (_tr_str_lit_len("", 0LL)))) {
#line 1397 "src/racecheck.tr"
                    TrStr shown = _tr_str_retain(vname);
#line 1398 "src/racecheck.tr"
                    if (_tr_str_eqv((shown), (_tr_str_lit_len("", 0LL)))) {
#line 1398 "src/racecheck.tr"
                        TrStr _strtmp_t5951 = _tr_str_lit_len("a computed callee", 17LL);
                        _tr_str_release(shown);
                        shown = _strtmp_t5951;
                    } else {
#line 1399 "src/racecheck.tr"
                        TrStr _strtmp_t5952 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (shown))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
                        _tr_str_release(shown);
                        shown = _strtmp_t5952;
                    }
#line 1400 "src/racecheck.tr"
                    TrStr _strtmp_t5955 = ({ __auto_type _ord_t5954 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (f->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' calls the function value ", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (shown)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(", which may be '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5953 = (List_i64_get(vt, vi)); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5954); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (((RcFn*)List_ptr_get(self->fns, _ord_t5953))->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
                    _tr_str_release(n3);
                    n3 = _strtmp_t5955;
                    _tr_str_release(shown);
                }
#line 1401 "src/racecheck.tr"
                RcCk_reach_add(self, seen, List_i64_get(vt, vi), n3);
#line 1402 "src/racecheck.tr"
                vi = (vi + 1LL);
                _tr_str_release(n3);
            }
        }
#line 1403 "src/racecheck.tr"
        k = (k + 1LL);
        _tr_str_release(pnote);
        _tr_str_release(vname);
    }
#line 1404 "src/racecheck.tr"
    return seen;
}

__attribute__((hot)) void RcCk_analyze_site(RcCk* self, RcFn* f, RcSite* s) {
#line 1408 "src/racecheck.tr"
    if (((!_tr_str_eqv((s->target), (_tr_str_lit_len("", 0LL)))) && ({ __auto_type _ord_t5957 = (f->closures); TrStr _apt_t5956 = _tr_str_retain(s->target); __auto_type _wr = (_rc_has(_ord_t5957, _apt_t5956)); _tr_str_release(_apt_t5956); _wr; }))) {
#line 1409 "src/racecheck.tr"
        ({ __auto_type _ord_t5958 = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-6] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5959 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5958); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->target)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is a closure value: it captures its surrounding locals by reference into this stack frame, so a spawned thread would race on them and outlive them.\n      FIX: spawn a named `def` and pass the data it needs as arguments (an owned value, a `Shared[T]`, or a `Mutex[T]`/`Atomic[T]` handle).", 289LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t5959); _tr_str_release(_ord_t5959); });
#line 1410 "src/racecheck.tr"
        return;
    }
#line 1411 "src/racecheck.tr"
    if ((!_tr_str_eqv((s->recv), (_tr_str_lit_len("", 0LL))))) {
#line 1412 "src/racecheck.tr"
        RcCk_analyze_method_site(self, f, s);
#line 1413 "src/racecheck.tr"
        return;
    }
#line 1414 "src/racecheck.tr"
    long long ti = ({ TrStr _apt_t5960 = _tr_str_retain(s->target); __auto_type _wr = (RcCk_find_fn(self, _apt_t5960)); _tr_str_release(_apt_t5960); _wr; });
#line 1415 "src/racecheck.tr"
    if ((ti < 0LL)) {
#line 1419 "src/racecheck.tr"
        if ((((!_tr_str_eqv((s->target), (_tr_str_lit_len("", 0LL)))) && (({ __auto_type _ord_t5962 = (f->locals); TrStr _apt_t5961 = _tr_str_retain(s->target); __auto_type _wr = (_rc_has(_ord_t5962, _apt_t5961)); _tr_str_release(_apt_t5961); _wr; }) || ({ __auto_type _ord_t5964 = (self->gnames); TrStr _apt_t5963 = _tr_str_retain(s->target); __auto_type _wr = (_rc_has(_ord_t5964, _apt_t5963)); _tr_str_release(_apt_t5963); _wr; }))) && ({ __auto_type _ord_t5966 = (f->params); TrStr _apt_t5965 = _tr_str_retain(s->target); __auto_type _wr = ((!_rc_has(_ord_t5966, _apt_t5965))); _tr_str_release(_apt_t5965); _wr; }))) {
#line 1420 "src/racecheck.tr"
            self->fv_unknown = false;
#line 1421 "src/racecheck.tr"
            List_i64* vt = (void*)List_i64_new();
#line 1422 "src/racecheck.tr"
            if (({ __auto_type _ord_t5968 = (f->locals); TrStr _apt_t5967 = _tr_str_retain(s->target); __auto_type _wr = (_rc_has(_ord_t5968, _apt_t5967)); _tr_str_release(_apt_t5967); _wr; })) {
#line 1423 "src/racecheck.tr"
                vt = ({ TrStr _apt_t5969 = _tr_str_retain(s->target); __auto_type _wr = (RcCk_fn_value_targets_exact(self, f, _apt_t5969)); _tr_str_release(_apt_t5969); _wr; });
#line 1424 "src/racecheck.tr"
                if ((vt->len == 0LL)) {
#line 1424 "src/racecheck.tr"
                    self->fv_unknown = true;
                }
            } else {
#line 1425 "src/racecheck.tr"
                vt = ({ TrStr _at_t5970 = (_tr_strx_concatv((_tr_str_lit_len("g:", 2LL)), (s->target))); __auto_type _wr = (RcCk_fv_targets(self, _at_t5970)); _tr_str_release(_at_t5970); _wr; });
            }
#line 1426 "src/racecheck.tr"
            if (self->fv_unknown) {
#line 1426 "src/racecheck.tr"
                vt = RcCk_value_taken(self);
            }
#line 1427 "src/racecheck.tr"
            long long vi = 0LL;
#line 1428 "src/racecheck.tr"
            while ((vi < vt->len)) {
#line 1429 "src/racecheck.tr"
                List_i64* one = (void*)List_i64_new();
#line 1430 "src/racecheck.tr"
                List_i64_append(one, List_i64_get(vt, vi));
#line 1431 "src/racecheck.tr"
                ({ __auto_type _ord_t5972 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("the spawned function value '", 28LL)), (s->target))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' may be '", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5971 = (List_i64_get(vt, vi)); TrStr _at_t5973 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5972); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (((RcFn*)List_ptr_get(self->fns, _ord_t5971))->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5974 = (RcCk_reach_from(self, one, _at_t5973)); __auto_type _ord_t5975 = (s->target); RcCk_check_globals_reach(self, f, s, _ord_t5974, _ord_t5975); _tr_str_release(_at_t5973); });
#line 1432 "src/racecheck.tr"
                vi = (vi + 1LL);
            }
            List_i64_free(vt);
        }
#line 1433 "src/racecheck.tr"
        return;
    }
#line 1434 "src/racecheck.tr"
    ({ TrStr _apt_t5976 = _tr_str_retain(s->target); RcCk_check_globals(self, f, s, ti, _apt_t5976); _tr_str_release(_apt_t5976); });
#line 1436 "src/racecheck.tr"
    RcFn* tf = ((RcFn*)List_ptr_get(self->fns, ti));
#line 1437 "src/racecheck.tr"
    long long ai = 0LL;
#line 1438 "src/racecheck.tr"
    while (((ai < s->args->len) && (ai < tf->params->len))) {
#line 1439 "src/racecheck.tr"
        TrStr an = _tr_str_lit_len("", 0LL);
#line 1440 "src/racecheck.tr"
        __auto_type _t5977 = (*((Expr*)List_ptr_get(s->args, ai)));
        if (_t5977.tag == Expr_EIdent) {
            __auto_type nn = _t5977.data.EIdent.name;
            TrStr _strtmp_t5978 = _tr_str_retain(nn);
            _tr_str_release(an);
            an = _strtmp_t5978;
        } else if (1) {
            __auto_type _ = _t5977;
            /* pass */
        }
#line 1443 "src/racecheck.tr"
        TrStr ptn = List_TrStr_get(tf->ptypes, ai);
#line 1444 "src/racecheck.tr"
        if ((!_tr_str_eqv((an), (_tr_str_lit_len("", 0LL))))) {
#line 1445 "src/racecheck.tr"
            long long cnt = 0LL;
#line 1446 "src/racecheck.tr"
            long long si = 0LL;
#line 1447 "src/racecheck.tr"
            while ((si < f->sites->len)) {
#line 1448 "src/racecheck.tr"
                long long oa = 0LL;
#line 1449 "src/racecheck.tr"
                while ((oa < ((RcSite*)List_ptr_get(f->sites, si))->args->len)) {
#line 1450 "src/racecheck.tr"
                    __auto_type _t5979 = (*((Expr*)List_ptr_get(((RcSite*)List_ptr_get(f->sites, si))->args, oa)));
                    if (_t5979.tag == Expr_EIdent) {
                        __auto_type on = _t5979.data.EIdent.name;
#line 1452 "src/racecheck.tr"
                        if (_tr_str_eqv((on), (an))) {
#line 1452 "src/racecheck.tr"
                            cnt = (cnt + 1LL);
                        }
                    } else if (1) {
                        __auto_type _ = _t5979;
                        /* pass */
                    }
#line 1454 "src/racecheck.tr"
                    oa = (oa + 1LL);
                }
#line 1455 "src/racecheck.tr"
                si = (si + 1LL);
            }
#line 1456 "src/racecheck.tr"
            bool is_sh = (_rc_has(f->shvars, an) || ({ TrStr _cmpa_t5980 = (RcCk_ltype(self, f, an)); TrStr _cmpb_t5981 = (_tr_str_lit_len("Shared", 6LL)); _Bool _cmpr_t5982 = _tr_str_eqv(_cmpa_t5980, _cmpb_t5981); _tr_str_release(_cmpa_t5980); _cmpr_t5982; }));
#line 1457 "src/racecheck.tr"
            if (((is_sh && (!_tr_str_eqv((ptn), (_tr_str_lit_len("Shared", 6LL))))) && (!_tr_str_eqv((ptn), (_tr_str_lit_len("", 0LL)))))) {
#line 1458 "src/racecheck.tr"
                ({ __auto_type _ord_t5983 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-10] '", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (an)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is a `Shared` handle but '", 28LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5984 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5983); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->target)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' declares parameter '", 22LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t5985 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5984); TrStr _tr_cr = (List_TrStr_get(tf->params, ai)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (ptn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("': the thread would be handed the shared control block where it expects the object itself (a type confusion).\n      FIX: declare the worker's parameter as `", 156LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t5986 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t5985); TrStr _tr_cr = (List_TrStr_get(tf->params, ai)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": Shared[", 9LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (ptn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("]`.", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t5986); _tr_str_release(_ord_t5986); });
#line 1459 "src/racecheck.tr"
                ai = (ai + 1LL);
#line 1460 "src/racecheck.tr"
                _tr_str_release(an);
                _tr_str_release(ptn);
                continue;
            }
#line 1461 "src/racecheck.tr"
            long long dd = RcCk_ldepth_of(self, f, an);
#line 1462 "src/racecheck.tr"
            bool multi = ((((cnt >= 2LL) || is_sh) || _tr_str_eqv((ptn), (_tr_str_lit_len("Shared", 6LL)))) || ((dd >= 0LL) && (s->depth > dd)));
#line 1463 "src/racecheck.tr"
            if (multi) {
#line 1464 "src/racecheck.tr"
                RcCk_check_shared_writes(self, f, s, tf, ai, an);
#line 1465 "src/racecheck.tr"
                if ((is_sh || _tr_str_eqv((ptn), (_tr_str_lit_len("Shared", 6LL))))) {
#line 1465 "src/racecheck.tr"
                    RcCk_check_parent_writes(self, f, s, an);
                }
            }
        } else if (_tr_str_eqv((ptn), (_tr_str_lit_len("Shared", 6LL)))) {
#line 1468 "src/racecheck.tr"
            RcCk_check_shared_writes(self, f, s, tf, ai, _tr_str_lit_len("a shared handle", 15LL));
        }
#line 1469 "src/racecheck.tr"
        ai = (ai + 1LL);
        _tr_str_release(an);
        _tr_str_release(ptn);
    }
}

__attribute__((hot)) void RcCk_analyze_method_site(RcCk* self, RcFn* f, RcSite* s) {
#line 1473 "src/racecheck.tr"
    TrStr cn = ({ TrStr _apt_t5987 = _tr_str_retain(s->recv); __auto_type _wr = (RcCk_lclass(self, f, _apt_t5987)); _tr_str_release(_apt_t5987); _wr; });
#line 1474 "src/racecheck.tr"
    if (_tr_str_eqv((cn), (_tr_str_lit_len("", 0LL)))) {
#line 1474 "src/racecheck.tr"
        _tr_str_release(cn);
        return;
    }
#line 1475 "src/racecheck.tr"
    long long mi = ({ TrStr _at_t5988 = (({ TrStr _tr_cl = (_tr_strx_concatv((cn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->meth)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (RcCk_find_fn(self, _at_t5988)); _tr_str_release(_at_t5988); _wr; });
#line 1476 "src/racecheck.tr"
    if ((mi < 0LL)) {
#line 1476 "src/racecheck.tr"
        _tr_str_release(cn);
        return;
    }
#line 1477 "src/racecheck.tr"
    ({ TrStr _at_t5989 = (({ TrStr _tr_cl = (_tr_strx_concatv((cn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->meth)); _tr_str_release(_tr_cl); _tr_cres; })); RcCk_check_globals(self, f, s, mi, _at_t5989); _tr_str_release(_at_t5989); });
#line 1478 "src/racecheck.tr"
    long long cnt = 0LL;
#line 1479 "src/racecheck.tr"
    long long si = 0LL;
#line 1480 "src/racecheck.tr"
    while ((si < f->sites->len)) {
#line 1481 "src/racecheck.tr"
        if (({ __auto_type _ord_t5990 = (((RcSite*)List_ptr_get(f->sites, si))->recv); __auto_type _wr = (_tr_str_eqv((_ord_t5990), (s->recv))); _wr; })) {
#line 1481 "src/racecheck.tr"
            cnt = (cnt + 1LL);
        }
#line 1482 "src/racecheck.tr"
        si = (si + 1LL);
    }
#line 1483 "src/racecheck.tr"
    bool is_sh = (({ __auto_type _ord_t5992 = (f->shvars); TrStr _apt_t5991 = _tr_str_retain(s->recv); __auto_type _wr = (_rc_has(_ord_t5992, _apt_t5991)); _tr_str_release(_apt_t5991); _wr; }) || ({ TrStr _apt_t5993 = _tr_str_retain(s->recv); __auto_type _wr = (({ TrStr _cmpa_t5994 = (RcCk_ltype(self, f, _apt_t5993)); TrStr _cmpb_t5995 = (_tr_str_lit_len("Shared", 6LL)); _Bool _cmpr_t5996 = _tr_str_eqv(_cmpa_t5994, _cmpb_t5995); _tr_str_release(_cmpa_t5994); _cmpr_t5996; })); _tr_str_release(_apt_t5993); _wr; }));
#line 1484 "src/racecheck.tr"
    long long dd = ({ TrStr _apt_t5997 = _tr_str_retain(s->recv); __auto_type _wr = (RcCk_ldepth_of(self, f, _apt_t5997)); _tr_str_release(_apt_t5997); _wr; });
#line 1485 "src/racecheck.tr"
    if ((!(((cnt >= 2LL) || is_sh) || ((dd >= 0LL) && (s->depth > dd))))) {
#line 1485 "src/racecheck.tr"
        _tr_str_release(cn);
        return;
    }
#line 1486 "src/racecheck.tr"
    RcFn* mf = ((RcFn*)List_ptr_get(self->fns, mi));
#line 1487 "src/racecheck.tr"
    long long k = 0LL;
#line 1488 "src/racecheck.tr"
    while ((k < mf->wroot->len)) {
#line 1489 "src/racecheck.tr"
        if (((({ TrStr _cmpa_t5998 = (List_TrStr_get(mf->wroot, k)); TrStr _cmpb_t5999 = (_tr_str_lit_len("self", 4LL)); _Bool _cmpr_t6000 = _tr_str_eqv(_cmpa_t5998, _cmpb_t5999); _tr_str_release(_cmpa_t5998); _cmpr_t6000; }) && ({ TrStr _cmpa_t6001 = (List_TrStr_get(mf->wprop, k)); TrStr _cmpb_t6002 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t6003 = !_tr_str_eqv(_cmpa_t6001, _cmpb_t6002); _tr_str_release(_cmpa_t6001); _cmpr_t6003; })) && ({ TrStr _at_t6004 = (List_TrStr_get(mf->wprop, k)); __auto_type _wr = (RcCk_field_plain(self, cn, _at_t6004)); _tr_str_release(_at_t6004); _wr; }))) {
#line 1490 "src/racecheck.tr"
            ({ TrStr _ord_t6005 = (List_TrStr_get(mf->wprop, k)); __auto_type _ord_t6006 = (s->recv); RcCk_shared_msg(self, f, s, mf, cn, _ord_t6005, _ord_t6006); _tr_str_release(_ord_t6005); });
#line 1491 "src/racecheck.tr"
            _tr_str_release(cn);
            return;
        }
#line 1492 "src/racecheck.tr"
        k = (k + 1LL);
    }
#line 1493 "src/racecheck.tr"
    if (is_sh) {
#line 1493 "src/racecheck.tr"
        ({ TrStr _apt_t6007 = _tr_str_retain(s->recv); RcCk_check_parent_writes(self, f, s, _apt_t6007); _tr_str_release(_apt_t6007); });
    }
    _tr_str_release(cn);
}

__attribute__((hot)) void RcCk_check_parent_writes(RcCk* self, RcFn* f, RcSite* s, TrStr an) {
#line 1497 "src/racecheck.tr"
    TrStr cn = RcCk_lclass(self, f, an);
#line 1498 "src/racecheck.tr"
    if (_tr_str_eqv((cn), (_tr_str_lit_len("", 0LL)))) {
#line 1498 "src/racecheck.tr"
        _tr_str_release(cn);
        return;
    }
#line 1499 "src/racecheck.tr"
    long long k = 0LL;
#line 1500 "src/racecheck.tr"
    while ((k < f->wroot->len)) {
#line 1501 "src/racecheck.tr"
        if ((((({ TrStr _cmpa_t6008 = (List_TrStr_get(f->wroot, k)); TrStr _cmpb_t6009 = (an); _Bool _cmpr_t6010 = _tr_str_eqv(_cmpa_t6008, _cmpb_t6009); _tr_str_release(_cmpa_t6008); _cmpr_t6010; }) && List_bool_get(f->wafter, k)) && ({ TrStr _cmpa_t6011 = (List_TrStr_get(f->wprop, k)); TrStr _cmpb_t6012 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t6013 = !_tr_str_eqv(_cmpa_t6011, _cmpb_t6012); _tr_str_release(_cmpa_t6011); _cmpr_t6013; })) && ({ TrStr _at_t6014 = (List_TrStr_get(f->wprop, k)); __auto_type _wr = (RcCk_field_plain(self, cn, _at_t6014)); _tr_str_release(_at_t6014); _wr; }))) {
#line 1502 "src/racecheck.tr"
            ({ __auto_type _ord_t6015 = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-8] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6016 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6015); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (f->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' writes the plain field '", 26LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6017 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6016); TrStr _tr_cr = (List_TrStr_get(f->wprop, k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' of '", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (an)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' while a spawned thread holds the same shared object: the two threads race on that field.\n      FIX: make '", 108LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t6018 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6017); TrStr _tr_cr = (List_TrStr_get(f->wprop, k)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' an `Atomic[T]` or guard the object with a `Mutex[T]`, or finish the writes before spawning / after the threads are joined.", 124LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t6018); _tr_str_release(_ord_t6018); });
#line 1503 "src/racecheck.tr"
            _tr_str_release(cn);
            return;
        }
#line 1504 "src/racecheck.tr"
        k = (k + 1LL);
    }
    _tr_str_release(cn);
}

__attribute__((hot)) void RcCk_check_globals(RcCk* self, RcFn* f, RcSite* s, long long ti, TrStr label) {
#line 1507 "src/racecheck.tr"
    RcCk_check_globals_reach(self, f, s, RcCk_reach(self, ti), label);
}

__attribute__((hot)) void RcCk_check_globals_reach(RcCk* self, RcFn* f, RcSite* s, List_i64* reach, TrStr label) {
#line 1511 "src/racecheck.tr"
    long long gi = 0LL;
#line 1512 "src/racecheck.tr"
    while ((gi < self->gnames->len)) {
#line 1513 "src/racecheck.tr"
        if ((!List_bool_get(self->gsync, gi))) {
#line 1514 "src/racecheck.tr"
            TrStr g = List_TrStr_get(self->gnames, gi);
#line 1515 "src/racecheck.tr"
            bool wr = false;
#line 1516 "src/racecheck.tr"
            bool rd = false;
#line 1517 "src/racecheck.tr"
            bool called = false;
#line 1518 "src/racecheck.tr"
            bool mwrites = false;
#line 1519 "src/racecheck.tr"
            bool wdirect = false;
#line 1520 "src/racecheck.tr"
            TrStr wnote = _tr_str_lit_len("", 0LL);
#line 1521 "src/racecheck.tr"
            TrStr wfn = _tr_str_lit_len("", 0LL);
#line 1522 "src/racecheck.tr"
            long long ri = 0LL;
#line 1523 "src/racecheck.tr"
            while ((ri < reach->len)) {
#line 1524 "src/racecheck.tr"
                RcFn* rf = ({ __auto_type _ord_t6019 = (List_i64_get(reach, ri)); __auto_type _wr = (((RcFn*)List_ptr_get(self->fns, _ord_t6019))); _wr; });
#line 1525 "src/racecheck.tr"
                long long ti2 = 0LL;
#line 1526 "src/racecheck.tr"
                while ((ti2 < rf->touched->len)) {
#line 1527 "src/racecheck.tr"
                    if (({ TrStr _cmpa_t6020 = (List_TrStr_get(rf->touched, ti2)); TrStr _cmpb_t6021 = (g); _Bool _cmpr_t6022 = _tr_str_eqv(_cmpa_t6020, _cmpb_t6021); _tr_str_release(_cmpa_t6020); _cmpr_t6022; })) {
#line 1528 "src/racecheck.tr"
                        if (List_bool_get(rf->touched_w, ti2)) {
#line 1529 "src/racecheck.tr"
                            wr = true;
#line 1530 "src/racecheck.tr"
                            if (((ri < self->rnote->len) && ({ TrStr _cmpa_t6023 = (List_TrStr_get(self->rnote, ri)); TrStr _cmpb_t6024 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t6025 = !_tr_str_eqv(_cmpa_t6023, _cmpb_t6024); _tr_str_release(_cmpa_t6023); _cmpr_t6025; }))) {
#line 1531 "src/racecheck.tr"
                                if (_tr_str_eqv((wnote), (_tr_str_lit_len("", 0LL)))) {
#line 1532 "src/racecheck.tr"
                                    TrStr _strtmp_t6026 = List_TrStr_get(self->rnote, ri);
                                    _tr_str_release(wnote);
                                    wnote = _strtmp_t6026;
#line 1533 "src/racecheck.tr"
                                    TrStr _strtmp_t6027 = _tr_str_retain(rf->name);
                                    _tr_str_release(wfn);
                                    wfn = _strtmp_t6027;
                                }
                            } else {
#line 1534 "src/racecheck.tr"
                                wdirect = true;
                            }
                        } else {
#line 1535 "src/racecheck.tr"
                            rd = true;
                        }
                    }
#line 1536 "src/racecheck.tr"
                    ti2 = (ti2 + 1LL);
                }
#line 1537 "src/racecheck.tr"
                if (({ TrStr _at_t6028 = (List_TrStr_get(self->gtn, gi)); __auto_type _wr = ((RcCk_find_class(self, _at_t6028) >= 0LL)); _tr_str_release(_at_t6028); _wr; })) {
#line 1539 "src/racecheck.tr"
                    long long mq = 0LL;
#line 1540 "src/racecheck.tr"
                    while ((mq < rf->mcrecv->len)) {
#line 1541 "src/racecheck.tr"
                        if (((({ TrStr _cmpa_t6029 = (List_TrStr_get(rf->mcrecv, mq)); TrStr _cmpb_t6030 = (g); _Bool _cmpr_t6031 = _tr_str_eqv(_cmpa_t6029, _cmpb_t6030); _tr_str_release(_cmpa_t6029); _cmpr_t6031; }) && (!_rc_has(rf->locals, g))) && (!_rc_has(rf->params, g)))) {
#line 1541 "src/racecheck.tr"
                            called = true;
                        }
#line 1542 "src/racecheck.tr"
                        mq = (mq + 1LL);
                    }
#line 1543 "src/racecheck.tr"
                    TrStr pre = ({ TrStr _tr_cl = (List_TrStr_get(self->gtn, gi)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 1544 "src/racecheck.tr"
                    if ((({ __auto_type _ord_t6032 = (_tr_str_lenv((rf->name))); __auto_type _wr = ((_ord_t6032 > _tr_str_lenv((pre)))); _wr; }) && ({ __auto_type _ord_t6033 = (_tr_str_lenv((pre))); __auto_type _wr = (({ TrStr _cmpa_t6034 = (_tr_str_slicev((rf->name), 0LL, _ord_t6033)); TrStr _cmpb_t6035 = (pre); _Bool _cmpr_t6036 = _tr_str_eqv(_cmpa_t6034, _cmpb_t6035); _tr_str_release(_cmpa_t6034); _cmpr_t6036; })); _wr; }))) {
#line 1545 "src/racecheck.tr"
                        long long mk = 0LL;
#line 1546 "src/racecheck.tr"
                        while ((mk < rf->wroot->len)) {
#line 1547 "src/racecheck.tr"
                            if (((({ TrStr _cmpa_t6037 = (List_TrStr_get(rf->wroot, mk)); TrStr _cmpb_t6038 = (_tr_str_lit_len("self", 4LL)); _Bool _cmpr_t6039 = _tr_str_eqv(_cmpa_t6037, _cmpb_t6038); _tr_str_release(_cmpa_t6037); _cmpr_t6039; }) && ({ TrStr _cmpa_t6040 = (List_TrStr_get(rf->wprop, mk)); TrStr _cmpb_t6041 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t6042 = !_tr_str_eqv(_cmpa_t6040, _cmpb_t6041); _tr_str_release(_cmpa_t6040); _cmpr_t6042; })) && ({ TrStr _ord_t6043 = (List_TrStr_get(self->gtn, gi)); TrStr _ord_t6044 = (List_TrStr_get(rf->wprop, mk)); __auto_type _wr = (RcCk_field_plain(self, _ord_t6043, _ord_t6044)); _tr_str_release(_ord_t6043); _tr_str_release(_ord_t6044); _wr; }))) {
#line 1547 "src/racecheck.tr"
                                mwrites = true;
                            }
#line 1548 "src/racecheck.tr"
                            mk = (mk + 1LL);
                        }
                    }
                    _tr_str_release(pre);
                }
#line 1549 "src/racecheck.tr"
                ri = (ri + 1LL);
            }
#line 1550 "src/racecheck.tr"
            if ((called && mwrites)) {
#line 1550 "src/racecheck.tr"
                wr = true;
            }
#line 1551 "src/racecheck.tr"
            if ((rd && (!wr))) {
#line 1552 "src/racecheck.tr"
                long long fi = 0LL;
#line 1553 "src/racecheck.tr"
                while ((fi < self->fns->len)) {
#line 1554 "src/racecheck.tr"
                    RcFn* of = ((RcFn*)List_ptr_get(self->fns, fi));
#line 1555 "src/racecheck.tr"
                    if ((!of->is_lib)) {
#line 1556 "src/racecheck.tr"
                        long long oi = 0LL;
#line 1557 "src/racecheck.tr"
                        while ((oi < of->touched->len)) {
#line 1558 "src/racecheck.tr"
                            if (((({ TrStr _cmpa_t6045 = (List_TrStr_get(of->touched, oi)); TrStr _cmpb_t6046 = (g); _Bool _cmpr_t6047 = _tr_str_eqv(_cmpa_t6045, _cmpb_t6046); _tr_str_release(_cmpa_t6045); _cmpr_t6047; }) && List_bool_get(of->touched_w, oi)) && List_bool_get(of->touched_after, oi))) {
#line 1558 "src/racecheck.tr"
                                wr = true;
                            }
#line 1559 "src/racecheck.tr"
                            oi = (oi + 1LL);
                        }
                    }
#line 1560 "src/racecheck.tr"
                    fi = (fi + 1LL);
                }
            }
#line 1561 "src/racecheck.tr"
            if (((wr && (!wdirect)) && (!_tr_str_eqv((wnote), (_tr_str_lit_len("", 0LL)))))) {
#line 1562 "src/racecheck.tr"
                ({ TrStr _ord_t6048 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-8] the spawned function '", 28LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (label)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' may write the module-level mutable '", 38LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (g)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' through a function value: ", 28LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wnote)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(", and '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wfn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' writes '", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (g)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which is plain data shared by every thread (a data race).\n      FIX: make '", 78LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (g)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' an `Atomic[T]` or a `Mutex[T]`/`RwLock[T]`, or call '", 55LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wfn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' directly instead of through a function value so the race checker can follow it.", 81LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t6048); _tr_str_release(_ord_t6048); });
            } else if (wr) {
#line 1564 "src/racecheck.tr"
                ({ TrStr _ord_t6049 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-8] the spawned function '", 28LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (label)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' uses the module-level mutable '", 33LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (g)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which is plain data shared by every thread: concurrent access is a data race.\n      FIX: make '", 98LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (g)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' an `Atomic[T]` (counters/flags), a `Mutex[T]`/`RwLock[T]` (compound state), or pass the state to the thread explicitly.", 121LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t6049); _tr_str_release(_ord_t6049); });
            } else if (rd) {
#line 1566 "src/racecheck.tr"
                /* pass */
            }
            _tr_str_release(g);
            _tr_str_release(wnote);
            _tr_str_release(wfn);
        }
#line 1567 "src/racecheck.tr"
        gi = (gi + 1LL);
    }
}

__attribute__((hot)) TrStr RcCk_param_write_prop(RcCk* self, long long fi, TrStr pname, TrStr cn, long long depth) {
#line 1572 "src/racecheck.tr"
    RcFn* tf = ((RcFn*)List_ptr_get(self->fns, fi));
#line 1573 "src/racecheck.tr"
    long long wi = 0LL;
#line 1574 "src/racecheck.tr"
    while ((wi < tf->wroot->len)) {
#line 1575 "src/racecheck.tr"
        if (((({ TrStr _cmpa_t6050 = (List_TrStr_get(tf->wroot, wi)); TrStr _cmpb_t6051 = (pname); _Bool _cmpr_t6052 = _tr_str_eqv(_cmpa_t6050, _cmpb_t6051); _tr_str_release(_cmpa_t6050); _cmpr_t6052; }) && ({ TrStr _cmpa_t6053 = (List_TrStr_get(tf->wprop, wi)); TrStr _cmpb_t6054 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t6055 = !_tr_str_eqv(_cmpa_t6053, _cmpb_t6054); _tr_str_release(_cmpa_t6053); _cmpr_t6055; })) && ({ TrStr _at_t6056 = (List_TrStr_get(tf->wprop, wi)); __auto_type _wr = (RcCk_field_plain(self, cn, _at_t6056)); _tr_str_release(_at_t6056); _wr; }))) {
#line 1575 "src/racecheck.tr"
            TrStr _trret809 = List_TrStr_get(tf->wprop, wi);
            return _trret809;
        }
#line 1576 "src/racecheck.tr"
        wi = (wi + 1LL);
    }
#line 1577 "src/racecheck.tr"
    long long mi = 0LL;
#line 1578 "src/racecheck.tr"
    while ((mi < tf->mcrecv->len)) {
#line 1579 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6057 = (List_TrStr_get(tf->mcrecv, mi)); TrStr _cmpb_t6058 = (pname); _Bool _cmpr_t6059 = _tr_str_eqv(_cmpa_t6057, _cmpb_t6058); _tr_str_release(_cmpa_t6057); _cmpr_t6059; })) {
#line 1580 "src/racecheck.tr"
            long long mf = ({ TrStr _at_t6060 = (({ TrStr _tr_cl = (_tr_strx_concatv((cn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cr = (List_TrStr_get(tf->mcname, mi)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = (RcCk_find_fn(self, _at_t6060)); _tr_str_release(_at_t6060); _wr; });
#line 1581 "src/racecheck.tr"
            if ((mf >= 0LL)) {
#line 1582 "src/racecheck.tr"
                RcFn* mfn = ((RcFn*)List_ptr_get(self->fns, mf));
#line 1583 "src/racecheck.tr"
                long long k = 0LL;
#line 1584 "src/racecheck.tr"
                while ((k < mfn->wroot->len)) {
#line 1585 "src/racecheck.tr"
                    if (((({ TrStr _cmpa_t6061 = (List_TrStr_get(mfn->wroot, k)); TrStr _cmpb_t6062 = (_tr_str_lit_len("self", 4LL)); _Bool _cmpr_t6063 = _tr_str_eqv(_cmpa_t6061, _cmpb_t6062); _tr_str_release(_cmpa_t6061); _cmpr_t6063; }) && ({ TrStr _cmpa_t6064 = (List_TrStr_get(mfn->wprop, k)); TrStr _cmpb_t6065 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t6066 = !_tr_str_eqv(_cmpa_t6064, _cmpb_t6065); _tr_str_release(_cmpa_t6064); _cmpr_t6066; })) && ({ TrStr _at_t6067 = (List_TrStr_get(mfn->wprop, k)); __auto_type _wr = (RcCk_field_plain(self, cn, _at_t6067)); _tr_str_release(_at_t6067); _wr; }))) {
#line 1585 "src/racecheck.tr"
                        TrStr _trret810 = List_TrStr_get(mfn->wprop, k);
                        return _trret810;
                    }
#line 1586 "src/racecheck.tr"
                    k = (k + 1LL);
                }
            }
        }
#line 1587 "src/racecheck.tr"
        mi = (mi + 1LL);
    }
#line 1588 "src/racecheck.tr"
    if ((depth < 4LL)) {
#line 1589 "src/racecheck.tr"
        long long ci = 0LL;
#line 1590 "src/racecheck.tr"
        while ((ci < tf->ca_fn->len)) {
#line 1591 "src/racecheck.tr"
            if (({ TrStr _cmpa_t6068 = (List_TrStr_get(tf->ca_name, ci)); TrStr _cmpb_t6069 = (pname); _Bool _cmpr_t6070 = _tr_str_eqv(_cmpa_t6068, _cmpb_t6069); _tr_str_release(_cmpa_t6068); _cmpr_t6070; })) {
#line 1592 "src/racecheck.tr"
                long long ni = ({ TrStr _at_t6071 = (List_TrStr_get(tf->ca_fn, ci)); __auto_type _wr = (RcCk_find_fn(self, _at_t6071)); _tr_str_release(_at_t6071); _wr; });
#line 1593 "src/racecheck.tr"
                if (((ni >= 0LL) && ({ __auto_type _ord_t6072 = (List_i64_get(tf->ca_idx, ci)); __auto_type _wr = ((_ord_t6072 < ((RcFn*)List_ptr_get(self->fns, ni))->params->len)); _wr; }))) {
#line 1594 "src/racecheck.tr"
                    TrStr r = ({ __auto_type _ord_t6073 = (List_i64_get(tf->ca_idx, ci)); TrStr _at_t6074 = (List_TrStr_get(((RcFn*)List_ptr_get(self->fns, ni))->params, _ord_t6073)); __auto_type _wr = (RcCk_param_write_prop(self, ni, _at_t6074, cn, (depth + 1LL))); _tr_str_release(_at_t6074); _wr; });
#line 1595 "src/racecheck.tr"
                    if ((!_tr_str_eqv((r), (_tr_str_lit_len("", 0LL))))) {
#line 1595 "src/racecheck.tr"
                        TrStr _trret811 = _tr_str_retain(r);
                        _tr_str_release(r);
                        return _trret811;
                    }
                    _tr_str_release(r);
                }
            }
#line 1596 "src/racecheck.tr"
            ci = (ci + 1LL);
        }
    }
#line 1597 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) void RcCk_check_shared_writes(RcCk* self, RcFn* f, RcSite* s, RcFn* tf, long long ai, TrStr an) {
#line 1600 "src/racecheck.tr"
    TrStr pn = List_TrStr_get(tf->params, ai);
#line 1601 "src/racecheck.tr"
    TrStr cn = List_TrStr_get(tf->ptypes, ai);
#line 1602 "src/racecheck.tr"
    if (_tr_str_eqv((cn), (_tr_str_lit_len("Shared", 6LL)))) {
#line 1602 "src/racecheck.tr"
        TrStr _strtmp_t6075 = List_TrStr_get(tf->pinner, ai);
        _tr_str_release(cn);
        cn = _strtmp_t6075;
    }
#line 1603 "src/racecheck.tr"
    if (_tr_str_eqv((cn), (_tr_str_lit_len("", 0LL)))) {
#line 1604 "src/racecheck.tr"
        _tr_str_release(pn);
        _tr_str_release(cn);
        return;
    }
#line 1605 "src/racecheck.tr"
    long long ti = ({ TrStr _apt_t6076 = _tr_str_retain(s->target); __auto_type _wr = (RcCk_find_fn(self, _apt_t6076)); _tr_str_release(_apt_t6076); _wr; });
#line 1606 "src/racecheck.tr"
    if ((ti < 0LL)) {
#line 1606 "src/racecheck.tr"
        _tr_str_release(pn);
        _tr_str_release(cn);
        return;
    }
#line 1607 "src/racecheck.tr"
    TrStr pr = RcCk_param_write_prop(self, ti, pn, cn, 0LL);
#line 1608 "src/racecheck.tr"
    if ((!_tr_str_eqv((pr), (_tr_str_lit_len("", 0LL))))) {
#line 1608 "src/racecheck.tr"
        RcCk_shared_msg(self, f, s, tf, cn, pr, an);
    }
    _tr_str_release(pn);
    _tr_str_release(cn);
    _tr_str_release(pr);
}

__attribute__((hot)) void RcCk_shared_msg(RcCk* self, RcFn* f, RcSite* s, RcFn* tf, TrStr cn, TrStr prop, TrStr an) {
#line 1611 "src/racecheck.tr"
    ({ __auto_type _ord_t6077 = (({ TrStr _tr_cl = (RcCk_where2(self, f, s->line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-8] '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t6078 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6077); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->target)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' mutates the plain field '", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (prop)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' of '", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (an)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which is shared by several threads: `Shared[T]` only makes the reference COUNT atomic, not the fields, so the concurrent writes race.\n      FIX: make '", 154LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (prop)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' an `Atomic[T]` (or guard the whole object with `Mutex[", 56LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("]`), or give each thread its own value.", 39LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t6078); _tr_str_release(_ord_t6078); });
}

__attribute__((hot)) void RcCk_fv_note(RcCk* self, TrStr key, Expr* v) {
#line 1618 "src/racecheck.tr"
    TrStr val = _tr_str_lit_len("?", 1LL);
#line 1619 "src/racecheck.tr"
    if ((!_rc_nul(v))) {
#line 1620 "src/racecheck.tr"
        __auto_type _t6079 = (*v);
        if (_t6079.tag == Expr_EIdent) {
            __auto_type n = _t6079.data.EIdent.name;
#line 1622 "src/racecheck.tr"
            TrStr _strtmp_t6080 = _tr_str_retain(n);
            _tr_str_release(val);
            val = _strtmp_t6080;
#line 1623 "src/racecheck.tr"
            long long pi = 0LL;
#line 1624 "src/racecheck.tr"
            while ((pi < self->cur->params->len)) {
#line 1625 "src/racecheck.tr"
                if (({ TrStr _cmpa_t6081 = (List_TrStr_get(self->cur->params, pi)); TrStr _cmpb_t6082 = (n); _Bool _cmpr_t6083 = _tr_str_eqv(_cmpa_t6081, _cmpb_t6082); _tr_str_release(_cmpa_t6081); _cmpr_t6083; })) {
#line 1625 "src/racecheck.tr"
                    TrStr _strtmp_t6085 = ({ __auto_type _ord_t6084 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("@P:", 3LL)), (self->cur->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("#", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t6084); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pi)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
                    _tr_str_release(val);
                    val = _strtmp_t6085;
                }
#line 1626 "src/racecheck.tr"
                pi = (pi + 1LL);
            }
#line 1627 "src/racecheck.tr"
            if ((_tr_str_eqv((val), (n)) && _rc_has(self->cur->locals, n))) {
#line 1627 "src/racecheck.tr"
                TrStr _strtmp_t6086 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("@L:", 3LL)), (self->cur->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (n)); _tr_str_release(_tr_cl); _tr_cres; });
                _tr_str_release(val);
                val = _strtmp_t6086;
            }
        } else if (_t6079.tag == Expr_ELitNone) {
            TrStr _strtmp_t6087 = _tr_str_lit_len("", 0LL);
            _tr_str_release(val);
            val = _strtmp_t6087;
        } else if (1) {
            __auto_type _ = _t6079;
            /* pass */
        }
    }
#line 1630 "src/racecheck.tr"
    if (_tr_str_eqv((val), (_tr_str_lit_len("", 0LL)))) {
#line 1630 "src/racecheck.tr"
        _tr_str_release(val);
        return;
    }
#line 1631 "src/racecheck.tr"
    List_TrStr_append(self->fvs_key, key);
#line 1632 "src/racecheck.tr"
    List_TrStr_append(self->fvs_val, val);
    _tr_str_release(val);
}

__attribute__((hot)) void RcCk_fv_note_ident(RcCk* self, TrStr key, Expr* v) {
#line 1636 "src/racecheck.tr"
    if (_rc_nul(v)) {
#line 1636 "src/racecheck.tr"
        return;
    }
#line 1637 "src/racecheck.tr"
    __auto_type _t6088 = (*v);
    if (_t6088.tag == Expr_EIdent) {
        __auto_type _ = _t6088.data.EIdent.name;
        RcCk_fv_note(self, key, v);
    } else if (_t6088.tag == Expr_EClosure) {
#line 1640 "src/racecheck.tr"
        List_TrStr_append(self->fvs_key, key);
#line 1641 "src/racecheck.tr"
        List_TrStr_append(self->fvs_val, _tr_str_lit_len("?", 1LL));
    } else if (1) {
        __auto_type _ = _t6088;
        /* pass */
    }
}

__attribute__((hot)) void RcCk_fv_resolve(RcCk* self, TrStr val, List_i64* out, long long depth) {
#line 1645 "src/racecheck.tr"
    if (((depth > 6LL) || _tr_str_eqv((val), (_tr_str_lit_len("?", 1LL))))) {
#line 1646 "src/racecheck.tr"
        self->fv_unknown = true;
#line 1647 "src/racecheck.tr"
        return;
    }
#line 1648 "src/racecheck.tr"
    if (_tr_str_starts_withv((val), (_tr_str_lit_len("@L:", 3LL)))) {
#line 1650 "src/racecheck.tr"
        TrStr rest0 = _tr_str_slicev((val), 3LL, _tr_str_lenv((val)));
#line 1651 "src/racecheck.tr"
        long long cpos = (0LL - 1LL);
#line 1652 "src/racecheck.tr"
        long long ci0 = 0LL;
#line 1653 "src/racecheck.tr"
        while ((ci0 < _tr_str_lenv((rest0)))) {
#line 1654 "src/racecheck.tr"
            if (({ TrStr _cmpa_t6089 = (_tr_str_slicev((rest0), ci0, (ci0 + 1LL))); TrStr _cmpb_t6090 = (_tr_str_lit_len(":", 1LL)); _Bool _cmpr_t6091 = _tr_str_eqv(_cmpa_t6089, _cmpb_t6090); _tr_str_release(_cmpa_t6089); _cmpr_t6091; })) {
#line 1654 "src/racecheck.tr"
                cpos = ci0;
            }
#line 1655 "src/racecheck.tr"
            ci0 = (ci0 + 1LL);
        }
#line 1656 "src/racecheck.tr"
        long long lfi = (0LL - 1LL);
#line 1657 "src/racecheck.tr"
        if ((cpos > 0LL)) {
#line 1657 "src/racecheck.tr"
            lfi = ({ TrStr _at_t6092 = (_tr_str_slicev((rest0), 0LL, cpos)); __auto_type _wr = (RcCk_find_fn(self, _at_t6092)); _tr_str_release(_at_t6092); _wr; });
        }
#line 1658 "src/racecheck.tr"
        if ((lfi < 0LL)) {
#line 1659 "src/racecheck.tr"
            self->fv_unknown = true;
#line 1660 "src/racecheck.tr"
            _tr_str_release(rest0);
            return;
        }
#line 1661 "src/racecheck.tr"
        List_i64* lt0 = ({ __auto_type _ord_t6093 = (((RcFn*)List_ptr_get(self->fns, lfi))); TrStr _ord_t6094 = (_tr_str_slicev((rest0), (cpos + 1LL), _tr_str_lenv((rest0)))); __auto_type _wr = (RcCk_fn_value_targets_exact(self, _ord_t6093, _ord_t6094)); _tr_str_release(_ord_t6094); _wr; });
#line 1662 "src/racecheck.tr"
        if ((lt0->len == 0LL)) {
#line 1662 "src/racecheck.tr"
            self->fv_unknown = true;
        }
#line 1663 "src/racecheck.tr"
        long long l0 = 0LL;
#line 1664 "src/racecheck.tr"
        while ((l0 < lt0->len)) {
#line 1665 "src/racecheck.tr"
            if ((!_rc_idx_has(out, List_i64_get(lt0, l0)))) {
#line 1665 "src/racecheck.tr"
                List_i64_append(out, List_i64_get(lt0, l0));
            }
#line 1666 "src/racecheck.tr"
            l0 = (l0 + 1LL);
        }
#line 1667 "src/racecheck.tr"
        _tr_str_release(rest0);
        return;
    }
#line 1668 "src/racecheck.tr"
    if (_tr_str_starts_withv((val), (_tr_str_lit_len("@P:", 3LL)))) {
#line 1670 "src/racecheck.tr"
        TrStr rest = _tr_str_slicev((val), 3LL, _tr_str_lenv((val)));
#line 1671 "src/racecheck.tr"
        long long hpos = (0LL - 1LL);
#line 1672 "src/racecheck.tr"
        long long hi = 0LL;
#line 1673 "src/racecheck.tr"
        while ((hi < _tr_str_lenv((rest)))) {
#line 1674 "src/racecheck.tr"
            if (({ TrStr _cmpa_t6095 = (_tr_str_slicev((rest), hi, (hi + 1LL))); TrStr _cmpb_t6096 = (_tr_str_lit_len("#", 1LL)); _Bool _cmpr_t6097 = _tr_str_eqv(_cmpa_t6095, _cmpb_t6096); _tr_str_release(_cmpa_t6095); _cmpr_t6097; })) {
#line 1674 "src/racecheck.tr"
                hpos = hi;
            }
#line 1675 "src/racecheck.tr"
            hi = (hi + 1LL);
        }
#line 1676 "src/racecheck.tr"
        if ((hpos < 0LL)) {
#line 1677 "src/racecheck.tr"
            self->fv_unknown = true;
#line 1678 "src/racecheck.tr"
            _tr_str_release(rest);
            return;
        }
#line 1679 "src/racecheck.tr"
        TrStr fname = _tr_str_slicev((rest), 0LL, hpos);
#line 1680 "src/racecheck.tr"
        long long pidx = _tr_str_to_int(_tr_strz(_tr_str_slicev((rest), (hpos + 1LL), _tr_str_lenv((rest)))));
#line 1681 "src/racecheck.tr"
        bool found = false;
#line 1682 "src/racecheck.tr"
        long long mdot = _rc_dot(fname);
#line 1683 "src/racecheck.tr"
        if ((mdot > 0LL)) {
#line 1685 "src/racecheck.tr"
            TrStr mcls = _tr_str_slicev((fname), 0LL, mdot);
#line 1686 "src/racecheck.tr"
            TrStr mmeth = _tr_str_slicev((fname), (mdot + 1LL), _tr_str_lenv((fname)));
#line 1687 "src/racecheck.tr"
            long long moff = 0LL;
#line 1688 "src/racecheck.tr"
            long long mfi = RcCk_find_fn(self, fname);
#line 1689 "src/racecheck.tr"
            if ((((mfi >= 0LL) && (((RcFn*)List_ptr_get(self->fns, mfi))->params->len > 0LL)) && ({ TrStr _cmpa_t6098 = (List_TrStr_get(((RcFn*)List_ptr_get(self->fns, mfi))->params, 0LL)); TrStr _cmpb_t6099 = (_tr_str_lit_len("self", 4LL)); _Bool _cmpr_t6100 = _tr_str_eqv(_cmpa_t6098, _cmpb_t6099); _tr_str_release(_cmpa_t6098); _cmpr_t6100; }))) {
#line 1689 "src/racecheck.tr"
                moff = 1LL;
            }
#line 1690 "src/racecheck.tr"
            long long mg = 0LL;
#line 1691 "src/racecheck.tr"
            while ((mg < self->fns->len)) {
#line 1692 "src/racecheck.tr"
                RcFn* g2 = ((RcFn*)List_ptr_get(self->fns, mg));
#line 1693 "src/racecheck.tr"
                long long mk = 0LL;
#line 1694 "src/racecheck.tr"
                while ((mk < g2->mca_m->len)) {
#line 1695 "src/racecheck.tr"
                    if ((({ TrStr _cmpa_t6101 = (List_TrStr_get(g2->mca_m, mk)); TrStr _cmpb_t6102 = (mmeth); _Bool _cmpr_t6103 = _tr_str_eqv(_cmpa_t6101, _cmpb_t6102); _tr_str_release(_cmpa_t6101); _cmpr_t6103; }) && ((List_i64_get(g2->mca_idx, mk) + moff) == pidx))) {
#line 1696 "src/racecheck.tr"
                        TrStr mr = List_TrStr_get(g2->mca_recv, mk);
#line 1697 "src/racecheck.tr"
                        TrStr mrc = _tr_str_retain(mr);
#line 1698 "src/racecheck.tr"
                        if (_tr_str_eqv((mr), (_tr_str_lit_len("self", 4LL)))) {
#line 1699 "src/racecheck.tr"
                            long long sd = ({ TrStr _apt_t6104 = _tr_str_retain(g2->name); __auto_type _wr = (_rc_dot(_apt_t6104)); _tr_str_release(_apt_t6104); _wr; });
#line 1700 "src/racecheck.tr"
                            if ((sd > 0LL)) {
#line 1700 "src/racecheck.tr"
                                TrStr _strtmp_t6105 = _tr_str_slicev((g2->name), 0LL, sd);
                                _tr_str_release(mrc);
                                mrc = _strtmp_t6105;
                            }
                        } else if ((RcCk_find_class(self, mr) < 0LL)) {
#line 1701 "src/racecheck.tr"
                            TrStr _strtmp_t6106 = RcCk_lclass(self, g2, mr);
                            _tr_str_release(mrc);
                            mrc = _strtmp_t6106;
                        }
#line 1702 "src/racecheck.tr"
                        if (_tr_str_eqv((mrc), (mcls))) {
#line 1703 "src/racecheck.tr"
                            found = true;
#line 1704 "src/racecheck.tr"
                            ({ TrStr _at_t6107 = (List_TrStr_get(g2->mca_name, mk)); RcCk_fv_resolve_arg(self, g2, _at_t6107, out, depth); _tr_str_release(_at_t6107); });
                        }
                        _tr_str_release(mr);
                        _tr_str_release(mrc);
                    }
#line 1705 "src/racecheck.tr"
                    mk = (mk + 1LL);
                }
#line 1706 "src/racecheck.tr"
                mg = (mg + 1LL);
            }
#line 1707 "src/racecheck.tr"
            if ((!found)) {
#line 1707 "src/racecheck.tr"
                self->fv_unknown = true;
            }
#line 1708 "src/racecheck.tr"
            _tr_str_release(rest);
            _tr_str_release(fname);
            _tr_str_release(mcls);
            _tr_str_release(mmeth);
            return;
        }
#line 1709 "src/racecheck.tr"
        long long gi = 0LL;
#line 1710 "src/racecheck.tr"
        while ((gi < self->fns->len)) {
#line 1711 "src/racecheck.tr"
            RcFn* g = ((RcFn*)List_ptr_get(self->fns, gi));
#line 1712 "src/racecheck.tr"
            long long ci = 0LL;
#line 1713 "src/racecheck.tr"
            while ((ci < g->ca_fn->len)) {
#line 1714 "src/racecheck.tr"
                if ((({ TrStr _cmpa_t6108 = (List_TrStr_get(g->ca_fn, ci)); TrStr _cmpb_t6109 = (fname); _Bool _cmpr_t6110 = _tr_str_eqv(_cmpa_t6108, _cmpb_t6109); _tr_str_release(_cmpa_t6108); _cmpr_t6110; }) && (List_i64_get(g->ca_idx, ci) == pidx))) {
#line 1715 "src/racecheck.tr"
                    found = true;
#line 1716 "src/racecheck.tr"
                    ({ TrStr _at_t6111 = (List_TrStr_get(g->ca_name, ci)); RcCk_fv_resolve_arg(self, g, _at_t6111, out, depth); _tr_str_release(_at_t6111); });
                }
#line 1717 "src/racecheck.tr"
                ci = (ci + 1LL);
            }
#line 1718 "src/racecheck.tr"
            gi = (gi + 1LL);
        }
#line 1719 "src/racecheck.tr"
        if ((!found)) {
#line 1719 "src/racecheck.tr"
            self->fv_unknown = true;
        }
#line 1720 "src/racecheck.tr"
        _tr_str_release(rest);
        _tr_str_release(fname);
        return;
    }
#line 1721 "src/racecheck.tr"
    long long fi = RcCk_fn_index(self, val);
#line 1722 "src/racecheck.tr"
    if ((fi >= 0LL)) {
#line 1723 "src/racecheck.tr"
        if ((!_rc_idx_has(out, fi))) {
#line 1723 "src/racecheck.tr"
            List_i64_append(out, fi);
        }
#line 1724 "src/racecheck.tr"
        return;
    }
#line 1725 "src/racecheck.tr"
    if (_rc_has(self->gnames, val)) {
#line 1727 "src/racecheck.tr"
        TrStr gk = _tr_strx_concatv((_tr_str_lit_len("g:", 2LL)), (val));
#line 1728 "src/racecheck.tr"
        long long i2 = 0LL;
#line 1729 "src/racecheck.tr"
        while ((i2 < self->fvs_key->len)) {
#line 1730 "src/racecheck.tr"
            if (({ TrStr _cmpa_t6112 = (List_TrStr_get(self->fvs_key, i2)); TrStr _cmpb_t6113 = (gk); _Bool _cmpr_t6114 = _tr_str_eqv(_cmpa_t6112, _cmpb_t6113); _tr_str_release(_cmpa_t6112); _cmpr_t6114; })) {
#line 1730 "src/racecheck.tr"
                ({ TrStr _at_t6115 = (List_TrStr_get(self->fvs_val, i2)); RcCk_fv_resolve(self, _at_t6115, out, (depth + 1LL)); _tr_str_release(_at_t6115); });
            }
#line 1731 "src/racecheck.tr"
            i2 = (i2 + 1LL);
        }
        _tr_str_release(gk);
    }
}

__attribute__((hot)) void RcCk_fv_resolve_arg(RcCk* self, RcFn* g, TrStr an, List_i64* out, long long depth) {
#line 1736 "src/racecheck.tr"
    if (_tr_str_eqv((an), (_tr_str_lit_len("<lambda>", 8LL)))) {
#line 1737 "src/racecheck.tr"
        self->fv_unknown = true;
    } else if (_rc_has(g->params, an)) {
#line 1739 "src/racecheck.tr"
        long long gpi = 0LL;
#line 1740 "src/racecheck.tr"
        while ((gpi < g->params->len)) {
#line 1741 "src/racecheck.tr"
            if (({ TrStr _cmpa_t6116 = (List_TrStr_get(g->params, gpi)); TrStr _cmpb_t6117 = (an); _Bool _cmpr_t6118 = _tr_str_eqv(_cmpa_t6116, _cmpb_t6117); _tr_str_release(_cmpa_t6116); _cmpr_t6118; })) {
#line 1741 "src/racecheck.tr"
                ({ __auto_type _ord_t6119 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("@P:", 3LL)), (g->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("#", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t6120 = (({ TrStr _tr_cl = (_ord_t6119); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(gpi)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); RcCk_fv_resolve(self, _at_t6120, out, (depth + 1LL)); _tr_str_release(_at_t6120); });
            }
#line 1742 "src/racecheck.tr"
            gpi = (gpi + 1LL);
        }
    } else if (_rc_has(g->locals, an)) {
#line 1744 "src/racecheck.tr"
        List_i64* lt = RcCk_fn_value_targets_exact(self, g, an);
#line 1745 "src/racecheck.tr"
        if ((lt->len == 0LL)) {
#line 1745 "src/racecheck.tr"
            self->fv_unknown = true;
        }
#line 1746 "src/racecheck.tr"
        long long li = 0LL;
#line 1747 "src/racecheck.tr"
        while ((li < lt->len)) {
#line 1748 "src/racecheck.tr"
            if ((!_rc_idx_has(out, List_i64_get(lt, li)))) {
#line 1748 "src/racecheck.tr"
                List_i64_append(out, List_i64_get(lt, li));
            }
#line 1749 "src/racecheck.tr"
            li = (li + 1LL);
        }
    } else {
#line 1751 "src/racecheck.tr"
        long long ni = RcCk_fn_index(self, an);
#line 1752 "src/racecheck.tr"
        if (((ni >= 0LL) && (!_rc_idx_has(out, ni)))) {
#line 1752 "src/racecheck.tr"
            List_i64_append(out, ni);
        }
    }
}

__attribute__((hot)) List_i64* RcCk_fv_targets(RcCk* self, TrStr key) {
#line 1755 "src/racecheck.tr"
    List_i64* out = (void*)List_i64_new();
#line 1756 "src/racecheck.tr"
    long long i = 0LL;
#line 1757 "src/racecheck.tr"
    while ((i < self->fvs_key->len)) {
#line 1758 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6121 = (List_TrStr_get(self->fvs_key, i)); TrStr _cmpb_t6122 = (key); _Bool _cmpr_t6123 = _tr_str_eqv(_cmpa_t6121, _cmpb_t6122); _tr_str_release(_cmpa_t6121); _cmpr_t6123; })) {
#line 1758 "src/racecheck.tr"
            ({ TrStr _at_t6124 = (List_TrStr_get(self->fvs_val, i)); RcCk_fv_resolve(self, _at_t6124, out, 0LL); _tr_str_release(_at_t6124); });
        }
#line 1759 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1760 "src/racecheck.tr"
    return out;
}

__attribute__((hot)) List_i64* RcCk_fn_value_targets_exact(RcCk* self, RcFn* f, TrStr n) {
#line 1764 "src/racecheck.tr"
    List_i64* out = (void*)List_i64_new();
#line 1765 "src/racecheck.tr"
    long long bi = 0LL;
#line 1766 "src/racecheck.tr"
    while ((bi < f->fvb_name->len)) {
#line 1767 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6125 = (List_TrStr_get(f->fvb_name, bi)); TrStr _cmpb_t6126 = (n); _Bool _cmpr_t6127 = _tr_str_eqv(_cmpa_t6125, _cmpb_t6126); _tr_str_release(_cmpa_t6125); _cmpr_t6127; })) {
#line 1768 "src/racecheck.tr"
            long long bvi = ({ TrStr _at_t6128 = (List_TrStr_get(f->fvb_val, bi)); __auto_type _wr = (RcCk_fn_index(self, _at_t6128)); _tr_str_release(_at_t6128); _wr; });
#line 1769 "src/racecheck.tr"
            if ((bvi < 0LL)) {
#line 1769 "src/racecheck.tr"
                if (out) { _tr_free(out->data); _tr_free(out); }
                return (void*)List_i64_new();
            }
#line 1770 "src/racecheck.tr"
            if ((!_rc_idx_has(out, bvi))) {
#line 1770 "src/racecheck.tr"
                List_i64_append(out, bvi);
            }
        }
#line 1771 "src/racecheck.tr"
        bi = (bi + 1LL);
    }
#line 1772 "src/racecheck.tr"
    return out;
}

__attribute__((hot)) TrStr RcCk_tp_key(RcCk* self, long long fi, long long idx) {
#line 1782 "src/racecheck.tr"
    return ({ __auto_type _ord_t6129 = (({ TrStr _tr_cl = (_tr_str_wrap(_tr_int_to_str((long long)(fi)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("#", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t6129); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(idx)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
}

__attribute__((hot)) bool RcCk_tp_mark(RcCk* self, long long fi, TrStr pname) {
#line 1785 "src/racecheck.tr"
    RcFn* f = ((RcFn*)List_ptr_get(self->fns, fi));
#line 1786 "src/racecheck.tr"
    long long pi = 0LL;
#line 1787 "src/racecheck.tr"
    while ((pi < f->params->len)) {
#line 1788 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6130 = (List_TrStr_get(f->params, pi)); TrStr _cmpb_t6131 = (pname); _Bool _cmpr_t6132 = _tr_str_eqv(_cmpa_t6130, _cmpb_t6131); _tr_str_release(_cmpa_t6130); _cmpr_t6132; })) {
#line 1789 "src/racecheck.tr"
            TrStr k = RcCk_tp_key(self, fi, pi);
#line 1790 "src/racecheck.tr"
            if (_tr_dict_contains(self->tparam, _tr_strz(k))) {
#line 1790 "src/racecheck.tr"
                _tr_str_release(k);
                return false;
            }
#line 1791 "src/racecheck.tr"
            _tr_dict_set(self->tparam, _tr_strz(k), true);
#line 1792 "src/racecheck.tr"
            _tr_str_release(k);
            return true;
        }
#line 1793 "src/racecheck.tr"
        pi = (pi + 1LL);
    }
#line 1794 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) void RcCk_thread_params(RcCk* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1797 "src/racecheck.tr"
    { void* _cfn_t6134 = (void*)(_tr_dict_new(8LL)); void* _cfo_t6134 = (void*)(self->tparam); self->tparam = (TrMap*)_cfn_t6134; _tr_ar_coll(_cfo_t6134, ({ static const _TrDropDesc _tdd_t6133 = {_TR_DK_DICT, 0, 0}; &_tdd_t6133; })); }
#line 1799 "src/racecheck.tr"
    List_i64* thr = (void*)List_i64_new();
#line 1800 "src/racecheck.tr"
    long long i = 0LL;
#line 1801 "src/racecheck.tr"
    while ((i < self->fns->len)) {
#line 1802 "src/racecheck.tr"
        RcFn* f = ((RcFn*)List_ptr_get(self->fns, i));
#line 1803 "src/racecheck.tr"
        if ((!f->is_lib)) {
#line 1804 "src/racecheck.tr"
            long long sj = 0LL;
#line 1805 "src/racecheck.tr"
            while ((sj < f->sites->len)) {
#line 1806 "src/racecheck.tr"
                RcSite* s = ((RcSite*)List_ptr_get(f->sites, sj));
#line 1807 "src/racecheck.tr"
                long long ti = (0LL - 1LL);
#line 1808 "src/racecheck.tr"
                if (_tr_str_eqv((s->recv), (_tr_str_lit_len("", 0LL)))) {
#line 1808 "src/racecheck.tr"
                    ti = ({ TrStr _apt_t6135 = _tr_str_retain(s->target); __auto_type _wr = (RcCk_find_fn(self, _apt_t6135)); _tr_str_release(_apt_t6135); _wr; });
                } else {
#line 1810 "src/racecheck.tr"
                    TrStr cn = ({ TrStr _apt_t6136 = _tr_str_retain(s->recv); __auto_type _wr = (RcCk_lclass(self, f, _apt_t6136)); _tr_str_release(_apt_t6136); _wr; });
#line 1811 "src/racecheck.tr"
                    if ((!_tr_str_eqv((cn), (_tr_str_lit_len("", 0LL))))) {
#line 1811 "src/racecheck.tr"
                        ti = ({ TrStr _at_t6137 = (({ TrStr _tr_cl = (_tr_strx_concatv((cn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->meth)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (RcCk_find_fn(self, _at_t6137)); _tr_str_release(_at_t6137); _wr; });
                    }
                    _tr_str_release(cn);
                }
#line 1812 "src/racecheck.tr"
                if ((ti >= 0LL)) {
#line 1813 "src/racecheck.tr"
                    List_i64* rs = RcCk_reach(self, ti);
#line 1814 "src/racecheck.tr"
                    long long ri = 0LL;
#line 1815 "src/racecheck.tr"
                    while ((ri < rs->len)) {
#line 1816 "src/racecheck.tr"
                        if ((!_rc_idx_has(thr, List_i64_get(rs, ri)))) {
#line 1816 "src/racecheck.tr"
                            List_i64_append(thr, List_i64_get(rs, ri));
                        }
#line 1817 "src/racecheck.tr"
                        ri = (ri + 1LL);
                    }
                } else if ((_tr_str_eqv((s->recv), (_tr_str_lit_len("", 0LL))) && ({ __auto_type _ord_t6139 = (f->params); TrStr _apt_t6138 = _tr_str_retain(s->target); __auto_type _wr = (_rc_has(_ord_t6139, _apt_t6138)); _tr_str_release(_apt_t6138); _wr; }))) {
#line 1818 "src/racecheck.tr"
                    ({ TrStr _apt_t6140 = _tr_str_retain(s->target); RcCk_tp_mark(self, i, _apt_t6140); _tr_str_release(_apt_t6140); });
                }
#line 1819 "src/racecheck.tr"
                sj = (sj + 1LL);
            }
        }
#line 1820 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1821 "src/racecheck.tr"
    long long ti2 = 0LL;
#line 1822 "src/racecheck.tr"
    while ((ti2 < thr->len)) {
#line 1823 "src/racecheck.tr"
        RcFn* tf = ({ __auto_type _ord_t6141 = (List_i64_get(thr, ti2)); __auto_type _wr = (((RcFn*)List_ptr_get(self->fns, _ord_t6141))); _wr; });
#line 1824 "src/racecheck.tr"
        long long vi = 0LL;
#line 1825 "src/racecheck.tr"
        while ((vi < tf->vcalls->len)) {
#line 1826 "src/racecheck.tr"
            if (({ __auto_type _ord_t6143 = (tf->params); TrStr _at_t6142 = (List_TrStr_get(tf->vcalls, vi)); __auto_type _wr = (_rc_has(_ord_t6143, _at_t6142)); _tr_str_release(_at_t6142); _wr; })) {
#line 1826 "src/racecheck.tr"
                ({ __auto_type _ord_t6144 = (List_i64_get(thr, ti2)); TrStr _ord_t6145 = (List_TrStr_get(tf->vcalls, vi)); RcCk_tp_mark(self, _ord_t6144, _ord_t6145); _tr_str_release(_ord_t6145); });
            }
#line 1827 "src/racecheck.tr"
            vi = (vi + 1LL);
        }
#line 1828 "src/racecheck.tr"
        ti2 = (ti2 + 1LL);
    }
#line 1830 "src/racecheck.tr"
    bool changed = true;
#line 1831 "src/racecheck.tr"
    long long rounds = 0LL;
#line 1832 "src/racecheck.tr"
    while ((changed && (rounds < 32LL))) {
#line 1833 "src/racecheck.tr"
        changed = false;
#line 1834 "src/racecheck.tr"
        rounds = (rounds + 1LL);
#line 1835 "src/racecheck.tr"
        long long fi = 0LL;
#line 1836 "src/racecheck.tr"
        while ((fi < self->fns->len)) {
#line 1837 "src/racecheck.tr"
            RcFn* f2 = ((RcFn*)List_ptr_get(self->fns, fi));
#line 1838 "src/racecheck.tr"
            if ((!f2->is_lib)) {
#line 1839 "src/racecheck.tr"
                long long ci = 0LL;
#line 1840 "src/racecheck.tr"
                while ((ci < f2->ca_fn->len)) {
#line 1841 "src/racecheck.tr"
                    TrStr cn2 = List_TrStr_get(f2->ca_name, ci);
#line 1842 "src/racecheck.tr"
                    if (_rc_has(f2->params, cn2)) {
#line 1843 "src/racecheck.tr"
                        long long gi = ({ TrStr _at_t6146 = (List_TrStr_get(f2->ca_fn, ci)); __auto_type _wr = (RcCk_find_fn(self, _at_t6146)); _tr_str_release(_at_t6146); _wr; });
#line 1844 "src/racecheck.tr"
                        if (((gi >= 0LL) && ({ TrStr _ord_t6147 = (RcCk_tp_key(self, gi, List_i64_get(f2->ca_idx, ci))); __auto_type _wr = (_tr_dict_contains(self->tparam, _tr_strz(_ord_t6147))); _tr_str_release(_ord_t6147); _wr; }))) {
#line 1845 "src/racecheck.tr"
                            if (RcCk_tp_mark(self, fi, cn2)) {
#line 1845 "src/racecheck.tr"
                                changed = true;
                            }
                        }
                    }
#line 1846 "src/racecheck.tr"
                    ci = (ci + 1LL);
                    _tr_str_release(cn2);
                }
#line 1847 "src/racecheck.tr"
                long long sk = 0LL;
#line 1848 "src/racecheck.tr"
                while ((sk < f2->sites->len)) {
#line 1849 "src/racecheck.tr"
                    RcSite* st = ((RcSite*)List_ptr_get(f2->sites, sk));
#line 1850 "src/racecheck.tr"
                    long long sgi = (0LL - 1LL);
#line 1851 "src/racecheck.tr"
                    if (_tr_str_eqv((st->recv), (_tr_str_lit_len("", 0LL)))) {
#line 1851 "src/racecheck.tr"
                        sgi = ({ TrStr _apt_t6148 = _tr_str_retain(st->target); __auto_type _wr = (RcCk_find_fn(self, _apt_t6148)); _tr_str_release(_apt_t6148); _wr; });
                    }
#line 1852 "src/racecheck.tr"
                    if ((sgi >= 0LL)) {
#line 1853 "src/racecheck.tr"
                        long long ak = 0LL;
#line 1854 "src/racecheck.tr"
                        while ((ak < st->args->len)) {
#line 1855 "src/racecheck.tr"
                            __auto_type _t6149 = (*((Expr*)List_ptr_get(st->args, ak)));
                            if (_t6149.tag == Expr_EIdent) {
                                __auto_type an = _t6149.data.EIdent.name;
#line 1857 "src/racecheck.tr"
                                if ((_rc_has(f2->params, an) && ({ TrStr _ord_t6150 = (RcCk_tp_key(self, sgi, ak)); __auto_type _wr = (_tr_dict_contains(self->tparam, _tr_strz(_ord_t6150))); _tr_str_release(_ord_t6150); _wr; }))) {
#line 1858 "src/racecheck.tr"
                                    if (RcCk_tp_mark(self, fi, an)) {
#line 1858 "src/racecheck.tr"
                                        changed = true;
                                    }
                                }
                            } else if (1) {
                                __auto_type _ = _t6149;
                                /* pass */
                            }
#line 1860 "src/racecheck.tr"
                            ak = (ak + 1LL);
                        }
                    }
#line 1861 "src/racecheck.tr"
                    sk = (sk + 1LL);
                }
            }
#line 1862 "src/racecheck.tr"
            fi = (fi + 1LL);
        }
    }
    List_i64_free(thr);
}

__attribute__((hot)) List_i64* RcCk_fn_value_targets(RcCk* self, RcFn* f, TrStr n) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1867 "src/racecheck.tr"
    List_i64* out = ((List_i64*)_tr_ar_coll((void*)((void*)List_i64_new()), ({ static const _TrDropDesc _tdd_t6151 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6151; })));
#line 1868 "src/racecheck.tr"
    if (_rc_has(f->params, n)) {
#line 1868 "src/racecheck.tr"
        return ((List_i64*)_tr_coll_retain(out));
    }
#line 1869 "src/racecheck.tr"
    if (_rc_has(f->locals, n)) {
#line 1871 "src/racecheck.tr"
        bool exact = true;
#line 1872 "src/racecheck.tr"
        bool seen_b = false;
#line 1873 "src/racecheck.tr"
        long long bi = 0LL;
#line 1874 "src/racecheck.tr"
        while ((bi < f->fvb_name->len)) {
#line 1875 "src/racecheck.tr"
            if (({ TrStr _cmpa_t6152 = (List_TrStr_get(f->fvb_name, bi)); TrStr _cmpb_t6153 = (n); _Bool _cmpr_t6154 = _tr_str_eqv(_cmpa_t6152, _cmpb_t6153); _tr_str_release(_cmpa_t6152); _cmpr_t6154; })) {
#line 1876 "src/racecheck.tr"
                seen_b = true;
#line 1877 "src/racecheck.tr"
                TrStr bv = List_TrStr_get(f->fvb_val, bi);
#line 1878 "src/racecheck.tr"
                long long bvi = RcCk_fn_index(self, bv);
#line 1879 "src/racecheck.tr"
                if ((((_tr_str_eqv((bv), (_tr_str_lit_len("", 0LL))) || (bvi < 0LL)) || _rc_has(f->locals, bv)) || _rc_has(f->params, bv))) {
#line 1879 "src/racecheck.tr"
                    exact = false;
                } else if ((!_rc_idx_has(out, bvi))) {
#line 1880 "src/racecheck.tr"
                    List_i64_append(out, bvi);
                }
                _tr_str_release(bv);
            }
#line 1881 "src/racecheck.tr"
            bi = (bi + 1LL);
        }
#line 1882 "src/racecheck.tr"
        if ((seen_b && exact)) {
#line 1882 "src/racecheck.tr"
            return ((List_i64*)_tr_coll_retain(out));
        }
#line 1883 "src/racecheck.tr"
        out = ((List_i64*)_tr_ar_coll((void*)((void*)List_i64_new()), ({ static const _TrDropDesc _tdd_t6155 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6155; })));
#line 1884 "src/racecheck.tr"
        long long ii = 0LL;
#line 1885 "src/racecheck.tr"
        while ((ii < f->idents->len)) {
#line 1886 "src/racecheck.tr"
            TrStr nm = List_TrStr_get(f->idents, ii);
#line 1887 "src/racecheck.tr"
            long long ni = RcCk_fn_index(self, nm);
#line 1888 "src/racecheck.tr"
            if (((((ni >= 0LL) && (!_rc_has(f->locals, nm))) && (!_rc_has(f->params, nm))) && (!_rc_idx_has(out, ni)))) {
#line 1888 "src/racecheck.tr"
                List_i64_append(out, ni);
            }
#line 1889 "src/racecheck.tr"
            ii = (ii + 1LL);
            _tr_str_release(nm);
        }
#line 1890 "src/racecheck.tr"
        return ((List_i64*)_tr_coll_retain(out));
    }
#line 1891 "src/racecheck.tr"
    long long di = RcCk_fn_index(self, n);
#line 1892 "src/racecheck.tr"
    if ((di >= 0LL)) {
#line 1892 "src/racecheck.tr"
        List_i64_append(out, di);
    }
#line 1893 "src/racecheck.tr"
    return ((List_i64*)_tr_coll_retain(out));
}

__attribute__((hot)) void RcCk_check_fn_arg(RcCk* self, RcFn* f, TrStr n, TrStr callee, long long line) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1896 "src/racecheck.tr"
    TrStr seen_k = ({ __auto_type _ord_t6156 = (_tr_strx_concatv((f->file), (_tr_str_lit_len(":", 1LL)))); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6156); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(line)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (callee)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (n)); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
#line 1897 "src/racecheck.tr"
    if (_tr_dict_contains(self->fa_seen, _tr_strz(seen_k))) {
#line 1897 "src/racecheck.tr"
        _tr_str_release(seen_k);
        return;
    }
#line 1898 "src/racecheck.tr"
    _tr_dict_set(self->fa_seen, _tr_strz(seen_k), true);
#line 1899 "src/racecheck.tr"
    if ((_tr_str_eqv((n), (_tr_str_lit_len("<lambda>", 8LL))) || _rc_has(f->closures, n))) {
#line 1900 "src/racecheck.tr"
        TrStr shown = _tr_str_lit_len("a closure", 9LL);
#line 1901 "src/racecheck.tr"
        if ((!_tr_str_eqv((n), (_tr_str_lit_len("<lambda>", 8LL))))) {
#line 1901 "src/racecheck.tr"
            TrStr _strtmp_t6157 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("the closure '", 13LL)), (n))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(shown);
            shown = _strtmp_t6157;
        }
#line 1902 "src/racecheck.tr"
        ({ TrStr _ord_t6158 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (RcCk_where2(self, f, line)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[T-6] ", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (shown)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" is handed to '", 15LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (callee)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which runs it on another thread: a closure captures its surrounding locals by reference into this stack frame, so the thread would race on them and could outlive them.\n      FIX: pass a named `def` and give it the data it needs as arguments (an owned value, a `Shared[T]`, or a `Mutex[T]`/`Atomic[T]` handle).", 312LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->msgs, _ord_t6158); _tr_str_release(_ord_t6158); });
#line 1903 "src/racecheck.tr"
        _tr_str_release(seen_k);
        _tr_str_release(shown);
        return;
    }
#line 1904 "src/racecheck.tr"
    List_i64* ts = RcCk_fn_value_targets(self, f, n);
#line 1905 "src/racecheck.tr"
    long long k = 0LL;
#line 1906 "src/racecheck.tr"
    while ((k < ts->len)) {
#line 1907 "src/racecheck.tr"
        List_i64* one = (void*)List_i64_new();
#line 1908 "src/racecheck.tr"
        List_i64_append(one, List_i64_get(ts, k));
#line 1909 "src/racecheck.tr"
        RcSite* s = ((RcSite*)_tr_obj_alloc(sizeof(RcSite)));
#line 1910 "src/racecheck.tr"
        TrStr _sfo_t6159 = s->target;
        s->target = _tr_str_retain(callee);
        _tr_str_release(_sfo_t6159);
#line 1911 "src/racecheck.tr"
        { void* _cfn_t6161 = (void*)((void*)List_ptr_new()); void* _cfo_t6161 = (void*)(s->args); s->args = (List_ptr*)_cfn_t6161; _tr_ar_coll(_cfo_t6161, ({ static const _TrDropDesc _tdd_t6160 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t6160; })); }
#line 1912 "src/racecheck.tr"
        s->line = line;
#line 1913 "src/racecheck.tr"
        s->in_loop = false;
#line 1914 "src/racecheck.tr"
        s->depth = 0LL;
#line 1915 "src/racecheck.tr"
        TrStr _sfo_t6162 = s->recv;
        s->recv = _tr_str_lit_len("", 0LL);
        _tr_str_release(_sfo_t6162);
#line 1916 "src/racecheck.tr"
        TrStr _sfo_t6163 = s->meth;
        s->meth = _tr_str_lit_len("", 0LL);
        _tr_str_release(_sfo_t6163);
#line 1917 "src/racecheck.tr"
        long long before = self->msgs->len;
#line 1918 "src/racecheck.tr"
        ({ __auto_type _ord_t6164 = (RcCk_reach_from(self, one, _tr_str_lit_len("", 0LL))); __auto_type _ord_t6165 = (List_i64_get(ts, k)); __auto_type _ord_t6166 = (((RcFn*)List_ptr_get(self->fns, _ord_t6165))->name); RcCk_check_globals_reach(self, f, s, _ord_t6164, _ord_t6166); });
#line 1919 "src/racecheck.tr"
        if ((self->msgs->len > before)) {
#line 1919 "src/racecheck.tr"
            _tr_str_release(seen_k);
            _tr_obj_release(s, _trdrop_RcSite);
            return;
        }
#line 1920 "src/racecheck.tr"
        k = (k + 1LL);
        _tr_obj_release(s, _trdrop_RcSite);
    }
    _tr_str_release(seen_k);
}

__attribute__((hot)) void RcCk_check_thread_fn_args(RcCk* self) {
#line 1923 "src/racecheck.tr"
    long long fi = 0LL;
#line 1924 "src/racecheck.tr"
    while ((fi < self->fns->len)) {
#line 1925 "src/racecheck.tr"
        RcFn* f = ((RcFn*)List_ptr_get(self->fns, fi));
#line 1926 "src/racecheck.tr"
        if ((!f->is_lib)) {
#line 1927 "src/racecheck.tr"
            long long ci = 0LL;
#line 1928 "src/racecheck.tr"
            while ((ci < f->ca_fn->len)) {
#line 1929 "src/racecheck.tr"
                long long gi = ({ TrStr _at_t6167 = (List_TrStr_get(f->ca_fn, ci)); __auto_type _wr = (RcCk_find_fn(self, _at_t6167)); _tr_str_release(_at_t6167); _wr; });
#line 1930 "src/racecheck.tr"
                if (((gi >= 0LL) && ({ TrStr _ord_t6168 = (RcCk_tp_key(self, gi, List_i64_get(f->ca_idx, ci))); __auto_type _wr = (_tr_dict_contains(self->tparam, _tr_strz(_ord_t6168))); _tr_str_release(_ord_t6168); _wr; }))) {
#line 1931 "src/racecheck.tr"
                    long long ln = 0LL;
#line 1932 "src/racecheck.tr"
                    if ((ci < f->ca_line->len)) {
#line 1932 "src/racecheck.tr"
                        ln = List_i64_get(f->ca_line, ci);
                    }
#line 1933 "src/racecheck.tr"
                    ({ TrStr _ord_t6169 = (List_TrStr_get(f->ca_name, ci)); TrStr _ord_t6170 = (List_TrStr_get(f->ca_fn, ci)); RcCk_check_fn_arg(self, f, _ord_t6169, _ord_t6170, ln); _tr_str_release(_ord_t6169); _tr_str_release(_ord_t6170); });
                }
#line 1934 "src/racecheck.tr"
                ci = (ci + 1LL);
            }
#line 1935 "src/racecheck.tr"
            long long sk = 0LL;
#line 1936 "src/racecheck.tr"
            while ((sk < f->sites->len)) {
#line 1937 "src/racecheck.tr"
                RcSite* st = ((RcSite*)List_ptr_get(f->sites, sk));
#line 1938 "src/racecheck.tr"
                if (_tr_str_eqv((st->recv), (_tr_str_lit_len("", 0LL)))) {
#line 1939 "src/racecheck.tr"
                    long long sgi = ({ TrStr _apt_t6171 = _tr_str_retain(st->target); __auto_type _wr = (RcCk_find_fn(self, _apt_t6171)); _tr_str_release(_apt_t6171); _wr; });
#line 1940 "src/racecheck.tr"
                    if ((sgi >= 0LL)) {
#line 1941 "src/racecheck.tr"
                        long long ak = 0LL;
#line 1942 "src/racecheck.tr"
                        while ((ak < st->args->len)) {
#line 1943 "src/racecheck.tr"
                            __auto_type _t6172 = (*((Expr*)List_ptr_get(st->args, ak)));
                            if (_t6172.tag == Expr_EIdent) {
                                __auto_type an = _t6172.data.EIdent.name;
#line 1945 "src/racecheck.tr"
                                if (({ TrStr _ord_t6173 = (RcCk_tp_key(self, sgi, ak)); __auto_type _wr = (_tr_dict_contains(self->tparam, _tr_strz(_ord_t6173))); _tr_str_release(_ord_t6173); _wr; })) {
#line 1945 "src/racecheck.tr"
                                    ({ TrStr _apt_t6174 = _tr_str_retain(st->target); RcCk_check_fn_arg(self, f, an, _apt_t6174, st->line); _tr_str_release(_apt_t6174); });
                                }
                            } else if (1) {
                                __auto_type _ = _t6172;
                                /* pass */
                            }
#line 1947 "src/racecheck.tr"
                            ak = (ak + 1LL);
                        }
                    }
                }
#line 1948 "src/racecheck.tr"
                sk = (sk + 1LL);
            }
        }
#line 1949 "src/racecheck.tr"
        fi = (fi + 1LL);
    }
}

__attribute__((hot)) TrStr RcCk_where2(RcCk* self, RcFn* f, long long line) {
#line 1952 "src/racecheck.tr"
    long long l = line;
#line 1953 "src/racecheck.tr"
    if ((l <= 0LL)) {
#line 1953 "src/racecheck.tr"
        l = f->line;
    }
#line 1954 "src/racecheck.tr"
    return ({ __auto_type _ord_t6175 = (_tr_strx_concatv((f->file), (_tr_str_lit_len(":", 1LL)))); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6175); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(l)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
}

__attribute__((hot)) long long TxCk_vi(TxCk* self, TrStr n) {
#line 2217 "src/racecheck.tr"
    long long i = (self->vars->len - 1LL);
#line 2218 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 2219 "src/racecheck.tr"
        if (_tr_str_eqv((((TxVar*)List_ptr_get(self->vars, i))->name), (n))) {
#line 2219 "src/racecheck.tr"
            return i;
        }
#line 2220 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 2221 "src/racecheck.tr"
    return (0LL - 1LL);
}

__attribute__((hot)) void TxCk_mention(TxCk* self, TrStr n, bool bare) {
#line 2224 "src/racecheck.tr"
    long long i = TxCk_vi(self, n);
#line 2225 "src/racecheck.tr"
    if ((i < 0LL)) {
#line 2225 "src/racecheck.tr"
        return;
    }
#line 2226 "src/racecheck.tr"
    TxVar* v = ((TxVar*)List_ptr_get(self->vars, i));
#line 2227 "src/racecheck.tr"
    if ((v->last == self->line)) {
#line 2227 "src/racecheck.tr"
        v->nlast = (v->nlast + 1LL);
    } else {
#line 2229 "src/racecheck.tr"
        v->last = self->line;
#line 2230 "src/racecheck.tr"
        v->nlast = 1LL;
    }
#line 2231 "src/racecheck.tr"
    if (bare) {
#line 2231 "src/racecheck.tr"
        v->conn = true;
    }
}

__attribute__((hot)) void TxCk_exprs(TxCk* self, List_ptr* v) {
#line 2234 "src/racecheck.tr"
    long long i = 0LL;
#line 2235 "src/racecheck.tr"
    while ((i < v->len)) {
#line 2236 "src/racecheck.tr"
        TxCk_expr(self, ((Expr*)List_ptr_get(v, i)), true);
#line 2237 "src/racecheck.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void TxCk_expr(TxCk* self, Expr* e, bool bare) {
#line 2241 "src/racecheck.tr"
    if (_rc_nul(e)) {
#line 2241 "src/racecheck.tr"
        return;
    }
#line 2242 "src/racecheck.tr"
    __auto_type _t6176 = (*e);
    if (_t6176.tag == Expr_EIdent) {
        __auto_type n = _t6176.data.EIdent.name;
        TxCk_mention(self, n, bare);
    } else if (_t6176.tag == Expr_EBinOp) {
        __auto_type l = _t6176.data.EBinOp.left;
__auto_type r = _t6176.data.EBinOp.right;
#line 2245 "src/racecheck.tr"
        TxCk_expr(self, l, true);
#line 2246 "src/racecheck.tr"
        TxCk_expr(self, r, true);
    } else if (_t6176.tag == Expr_EUnaryOp) {
        __auto_type x = _t6176.data.EUnaryOp.expr;
        TxCk_expr(self, x, true);
    } else if (_t6176.tag == Expr_ECall) {
        __auto_type c = _t6176.data.ECall.callee;
__auto_type args = _t6176.data.ECall.args;
#line 2249 "src/racecheck.tr"
        TxCk_expr(self, c, false);
#line 2250 "src/racecheck.tr"
        TxCk_exprs(self, args);
    } else if (_t6176.tag == Expr_EMethodCall) {
        __auto_type o = _t6176.data.EMethodCall.obj;
__auto_type m = _t6176.data.EMethodCall.method;
__auto_type args = _t6176.data.EMethodCall.args;
#line 2252 "src/racecheck.tr"
        bool recv_bare = true;
#line 2253 "src/racecheck.tr"
        if ((!_rc_nul(o))) {
#line 2254 "src/racecheck.tr"
            __auto_type _t6177 = (*o);
            if (_t6177.tag == Expr_EIdent) {
                __auto_type rn = _t6177.data.EIdent.name;
#line 2256 "src/racecheck.tr"
                long long ri = TxCk_vi(self, rn);
#line 2257 "src/racecheck.tr"
                if (((ri >= 0LL) && ((TxVar*)List_ptr_get(self->vars, ri))->coll)) {
#line 2257 "src/racecheck.tr"
                    recv_bare = false;
                }
            } else if (1) {
                __auto_type _ = _t6177;
                /* pass */
            }
        }
#line 2259 "src/racecheck.tr"
        if ((_tr_str_eqv((m), (_tr_str_lit_len("spawn", 5LL))) && (args->len > 1LL))) {
#line 2260 "src/racecheck.tr"
            TxCk_expr(self, o, false);
#line 2261 "src/racecheck.tr"
            TxCk_spawn_args(self, args, 1LL);
        } else {
#line 2263 "src/racecheck.tr"
            TxCk_expr(self, o, recv_bare);
#line 2264 "src/racecheck.tr"
            TxCk_exprs(self, args);
        }
    } else if (_t6176.tag == Expr_EPropAccess) {
        __auto_type o = _t6176.data.EPropAccess.obj;
        TxCk_expr(self, o, false);
    } else if (_t6176.tag == Expr_EIndex) {
        __auto_type o = _t6176.data.EIndex.obj;
__auto_type ix = _t6176.data.EIndex._tr_v_index;
#line 2267 "src/racecheck.tr"
        TxCk_expr(self, o, false);
#line 2268 "src/racecheck.tr"
        TxCk_expr(self, ix, true);
    } else if (_t6176.tag == Expr_ECast) {
        __auto_type x = _t6176.data.ECast.expr;
        TxCk_expr(self, x, true);
    } else if (_t6176.tag == Expr_EFString) {
        __auto_type parts = _t6176.data.EFString.parts;
#line 2271 "src/racecheck.tr"
        long long pi = 0LL;
#line 2272 "src/racecheck.tr"
        while ((pi < parts->len)) {
#line 2273 "src/racecheck.tr"
            if (((FStringPart*)List_ptr_get(parts, pi))->is_expr) {
#line 2273 "src/racecheck.tr"
                TxCk_expr(self, ((FStringPart*)List_ptr_get(parts, pi))->expr, true);
            }
#line 2274 "src/racecheck.tr"
            pi = (pi + 1LL);
        }
    } else if (_t6176.tag == Expr_ETryExpr) {
        __auto_type x = _t6176.data.ETryExpr.expr;
        TxCk_expr(self, x, true);
    } else if (_t6176.tag == Expr_EList) {
        __auto_type items = _t6176.data.EList.items;
        TxCk_exprs(self, items);
    } else if (_t6176.tag == Expr_ESet) {
        __auto_type items = _t6176.data.ESet.items;
        TxCk_exprs(self, items);
    } else if (_t6176.tag == Expr_ETuple) {
        __auto_type items = _t6176.data.ETuple.items;
        TxCk_exprs(self, items);
    } else if (_t6176.tag == Expr_EDict) {
        __auto_type ks = _t6176.data.EDict.keys;
__auto_type vs = _t6176.data.EDict.vals;
#line 2280 "src/racecheck.tr"
        TxCk_exprs(self, ks);
#line 2281 "src/racecheck.tr"
        TxCk_exprs(self, vs);
    } else if (_t6176.tag == Expr_EAwait) {
        __auto_type x = _t6176.data.EAwait.expr;
        TxCk_expr(self, x, true);
    } else if (_t6176.tag == Expr_EIfElse) {
        __auto_type c = _t6176.data.EIfElse.cond;
__auto_type a = _t6176.data.EIfElse.then_expr;
__auto_type b = _t6176.data.EIfElse.else_expr;
#line 2284 "src/racecheck.tr"
        TxCk_expr(self, c, true);
#line 2285 "src/racecheck.tr"
        TxCk_expr(self, a, true);
#line 2286 "src/racecheck.tr"
        TxCk_expr(self, b, true);
    } else if (_t6176.tag == Expr_ELitInt) {
        __auto_type _ = _t6176.data.ELitInt.val;
        /* pass */
    } else if (_t6176.tag == Expr_ELitFloat) {
        __auto_type _ = _t6176.data.ELitFloat.val;
        /* pass */
    } else if (_t6176.tag == Expr_ELitStr) {
        /* pass */
    } else if (_t6176.tag == Expr_ELitBool) {
        __auto_type _ = _t6176.data.ELitBool.val;
        /* pass */
    } else if (_t6176.tag == Expr_ELitNone) {
        /* pass */
    } else if (1) {
        __auto_type _ = _t6176;
#line 2295 "src/racecheck.tr"
        long long ai = 0LL;
#line 2296 "src/racecheck.tr"
        while ((ai < self->vars->len)) {
#line 2297 "src/racecheck.tr"
            ({ TrStr _apt_t6178 = _tr_str_retain(((TxVar*)List_ptr_get(self->vars, ai))->name); TxCk_mention(self, _apt_t6178, true); _tr_str_release(_apt_t6178); });
#line 2298 "src/racecheck.tr"
            ai = (ai + 1LL);
        }
    }
}

__attribute__((hot)) void TxCk_spawn_args(TxCk* self, List_ptr* args, long long first) {
#line 2301 "src/racecheck.tr"
    long long i = first;
#line 2302 "src/racecheck.tr"
    while ((i < args->len)) {
#line 2303 "src/racecheck.tr"
        TrStr an = _tr_str_lit_len("", 0LL);
#line 2304 "src/racecheck.tr"
        __auto_type _t6179 = (*((Expr*)List_ptr_get(args, i)));
        if (_t6179.tag == Expr_EIdent) {
            __auto_type n = _t6179.data.EIdent.name;
            TrStr _strtmp_t6180 = _tr_str_retain(n);
            _tr_str_release(an);
            an = _strtmp_t6180;
        } else if (1) {
            __auto_type _ = _t6179;
            /* pass */
        }
#line 2307 "src/racecheck.tr"
        if (((!_tr_str_eqv((an), (_tr_str_lit_len("", 0LL)))) && (TxCk_vi(self, an) >= 0LL))) {
#line 2308 "src/racecheck.tr"
            List_TrStr_append(self->sites, an);
#line 2309 "src/racecheck.tr"
            List_i64_append(self->slines, self->line);
#line 2310 "src/racecheck.tr"
            List_i64_append(self->sdepth, self->depth);
#line 2311 "src/racecheck.tr"
            TxCk_mention(self, an, false);
        } else {
#line 2312 "src/racecheck.tr"
            TxCk_expr(self, ((Expr*)List_ptr_get(args, i)), true);
        }
#line 2313 "src/racecheck.tr"
        i = (i + 1LL);
        _tr_str_release(an);
    }
}

__attribute__((hot)) void TxCk__tr_fn_bind(TxCk* self, TrStr n, Expr* v) {
#line 2316 "src/racecheck.tr"
    long long i = TxCk_vi(self, n);
#line 2317 "src/racecheck.tr"
    if ((i >= 0LL)) {
#line 2319 "src/racecheck.tr"
        ((TxVar*)List_ptr_get(self->vars, i))->conn = true;
#line 2320 "src/racecheck.tr"
        ((TxVar*)List_ptr_get(self->vars, i))->fresh = false;
#line 2321 "src/racecheck.tr"
        TxCk_mention(self, n, true);
#line 2322 "src/racecheck.tr"
        return;
    }
#line 2323 "src/racecheck.tr"
    TxVar* t = ((TxVar*)_tr_obj_alloc(sizeof(TxVar)));
#line 2324 "src/racecheck.tr"
    TrStr _sfo_t6181 = t->name;
    t->name = _tr_str_retain(n);
    _tr_str_release(_sfo_t6181);
#line 2325 "src/racecheck.tr"
    t->depth = self->depth;
#line 2326 "src/racecheck.tr"
    t->fresh = false;
#line 2327 "src/racecheck.tr"
    t->coll = false;
#line 2328 "src/racecheck.tr"
    t->conn = false;
#line 2329 "src/racecheck.tr"
    t->last = self->line;
#line 2330 "src/racecheck.tr"
    t->nlast = 0LL;
#line 2331 "src/racecheck.tr"
    if ((!_rc_nul(v))) {
#line 2332 "src/racecheck.tr"
        __auto_type _t6182 = (*v);
        if (_t6182.tag == Expr_ECall) {
            t->fresh = true;
        } else if (_t6182.tag == Expr_EMethodCall) {
            t->fresh = true;
        } else if (_t6182.tag == Expr_ELitStr) {
            t->fresh = true;
        } else if (_t6182.tag == Expr_EFString) {
            __auto_type _ = _t6182.data.EFString.parts;
            t->fresh = true;
        } else if (_t6182.tag == Expr_EBinOp) {
            t->fresh = true;
        } else if (_t6182.tag == Expr_EList) {
            __auto_type _ = _t6182.data.EList.items;
#line 2339 "src/racecheck.tr"
            t->fresh = true;
#line 2340 "src/racecheck.tr"
            t->coll = true;
        } else if (_t6182.tag == Expr_EDict) {
#line 2342 "src/racecheck.tr"
            t->fresh = true;
#line 2343 "src/racecheck.tr"
            t->coll = true;
        } else if (_t6182.tag == Expr_ESet) {
            __auto_type _ = _t6182.data.ESet.items;
#line 2345 "src/racecheck.tr"
            t->fresh = true;
#line 2346 "src/racecheck.tr"
            t->coll = true;
        } else if (_t6182.tag == Expr_EListComp) {
#line 2348 "src/racecheck.tr"
            t->fresh = true;
#line 2349 "src/racecheck.tr"
            t->coll = true;
        } else if (1) {
            __auto_type _ = _t6182;
            /* pass */
        }
    }
#line 2351 "src/racecheck.tr"
    List_ptr_append(self->vars, _tr_obj_retain(t));
    _tr_obj_release(t, _trdrop_TxVar);
}

__attribute__((hot)) void TxCk_block(TxCk* self, Block* b) {
#line 2354 "src/racecheck.tr"
    long long i = 0LL;
#line 2355 "src/racecheck.tr"
    while ((i < b->stmts->len)) {
#line 2356 "src/racecheck.tr"
        TxCk_stmt(self, ((Stmt*)List_ptr_get(b->stmts, i)));
#line 2357 "src/racecheck.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void TxCk_pblock(TxCk* self, Block** pb) {
#line 2360 "src/racecheck.tr"
    if ((((unsigned long long)(pb)) == ((unsigned long long)(0LL)))) {
#line 2360 "src/racecheck.tr"
        return;
    }
#line 2361 "src/racecheck.tr"
    TxCk_block(self, (*pb));
}

__attribute__((hot)) void TxCk_stmt(TxCk* self, Stmt* sp) {
#line 2364 "src/racecheck.tr"
    if ((((unsigned long long)(sp)) == ((unsigned long long)(0LL)))) {
#line 2364 "src/racecheck.tr"
        return;
    }
#line 2365 "src/racecheck.tr"
    __auto_type _t6183 = (*sp);
    if (_t6183.tag == Stmt_SLine) {
        __auto_type n = _t6183.data.SLine.n;
        self->line = n;
    } else if (_t6183.tag == Stmt_SExpr) {
        __auto_type e = _t6183.data.SExpr.expr;
        TxCk_expr(self, e, true);
    } else if (_t6183.tag == Stmt_SLet) {
        __auto_type name = _t6183.data.SLet.name;
__auto_type is_sh = _t6183.data.SLet.is_shared;
__auto_type v = _t6183.data.SLet.val;
#line 2369 "src/racecheck.tr"
        TxCk_expr(self, v, true);
#line 2370 "src/racecheck.tr"
        if (is_sh) {
#line 2370 "src/racecheck.tr"
            TxCk__tr_fn_bind(self, name, (Expr*)(0LL));
        } else {
#line 2371 "src/racecheck.tr"
            TxCk__tr_fn_bind(self, name, v);
        }
    } else if (_t6183.tag == Stmt_SMultiLet) {
        __auto_type names = _t6183.data.SMultiLet.names;
__auto_type v = _t6183.data.SMultiLet.val;
#line 2373 "src/racecheck.tr"
        TxCk_expr(self, v, true);
#line 2374 "src/racecheck.tr"
        long long mi = 0LL;
#line 2375 "src/racecheck.tr"
        while ((mi < names->len)) {
#line 2376 "src/racecheck.tr"
            ({ TrStr _ord_t6184 = (List_TrStr_get(names, mi)); __auto_type _ord_t6185 = ((Expr*)(0LL)); TxCk__tr_fn_bind(self, _ord_t6184, _ord_t6185); _tr_str_release(_ord_t6184); });
#line 2377 "src/racecheck.tr"
            mi = (mi + 1LL);
        }
    } else if (_t6183.tag == Stmt_SAssign) {
        __auto_type t = _t6183.data.SAssign.target;
__auto_type v = _t6183.data.SAssign.val;
#line 2379 "src/racecheck.tr"
        TxCk_expr(self, v, true);
#line 2380 "src/racecheck.tr"
        TrStr plain = _tr_str_lit_len("", 0LL);
#line 2381 "src/racecheck.tr"
        if ((!_rc_nul(t))) {
#line 2382 "src/racecheck.tr"
            __auto_type _t6186 = (*t);
            if (_t6186.tag == Expr_EIdent) {
                __auto_type tn = _t6186.data.EIdent.name;
                TrStr _strtmp_t6187 = _tr_str_retain(tn);
                _tr_str_release(plain);
                plain = _strtmp_t6187;
            } else if (1) {
                __auto_type _ = _t6186;
                /* pass */
            }
        }
#line 2385 "src/racecheck.tr"
        if ((!_tr_str_eqv((plain), (_tr_str_lit_len("", 0LL))))) {
#line 2385 "src/racecheck.tr"
            TxCk__tr_fn_bind(self, plain, v);
        } else {
#line 2386 "src/racecheck.tr"
            TxCk_expr(self, t, false);
        }
        _tr_str_release(plain);
    } else if (_t6183.tag == Stmt_SReturn) {
        __auto_type v = _t6183.data.SReturn.val;
        TxCk_expr(self, v, true);
    } else if (_t6183.tag == Stmt_SBreak) {
        __auto_type v = _t6183.data.SBreak.val;
        TxCk_expr(self, v, true);
    } else if (_t6183.tag == Stmt_SRaise) {
        __auto_type v = _t6183.data.SRaise.val;
        TxCk_expr(self, v, true);
    } else if (_t6183.tag == Stmt_SUnsafe) {
        __auto_type b = _t6183.data.SUnsafe.body;
        TxCk_block(self, b);
    } else if (_t6183.tag == Stmt_SIf) {
        __auto_type c = _t6183.data.SIf.cond;
__auto_type tb = _t6183.data.SIf.then_b;
__auto_type elifs = _t6183.data.SIf.elifs;
__auto_type eb = _t6183.data.SIf.else_b;
#line 2392 "src/racecheck.tr"
        TxCk_expr(self, c, true);
#line 2393 "src/racecheck.tr"
        TxCk_block(self, tb);
#line 2394 "src/racecheck.tr"
        long long ei = 0LL;
#line 2395 "src/racecheck.tr"
        while ((ei < elifs->len)) {
#line 2396 "src/racecheck.tr"
            TxCk_expr(self, ((ElifClause*)List_ptr_get(elifs, ei))->cond, true);
#line 2397 "src/racecheck.tr"
            TxCk_pblock(self, ((ElifClause*)List_ptr_get(elifs, ei))->body);
#line 2398 "src/racecheck.tr"
            ei = (ei + 1LL);
        }
#line 2399 "src/racecheck.tr"
        TxCk_block(self, eb);
    } else if (_t6183.tag == Stmt_SWhile) {
        __auto_type c = _t6183.data.SWhile.cond;
__auto_type b = _t6183.data.SWhile.body;
#line 2401 "src/racecheck.tr"
        self->depth = (self->depth + 1LL);
#line 2402 "src/racecheck.tr"
        TxCk_expr(self, c, true);
#line 2403 "src/racecheck.tr"
        TxCk_block(self, b);
#line 2404 "src/racecheck.tr"
        self->depth = (self->depth - 1LL);
    } else if (_t6183.tag == Stmt_SFor) {
        __auto_type var = _t6183.data.SFor.var;
__auto_type it = _t6183.data.SFor.iter;
__auto_type b = _t6183.data.SFor.body;
#line 2406 "src/racecheck.tr"
        TxCk_expr(self, it, true);
#line 2407 "src/racecheck.tr"
        self->depth = (self->depth + 1LL);
#line 2408 "src/racecheck.tr"
        TxCk__tr_fn_bind(self, var, (Expr*)(0LL));
#line 2409 "src/racecheck.tr"
        TxCk_block(self, b);
#line 2410 "src/racecheck.tr"
        self->depth = (self->depth - 1LL);
    } else if (_t6183.tag == Stmt_SForUnpack) {
        __auto_type fvars = _t6183.data.SForUnpack.vars;
__auto_type it = _t6183.data.SForUnpack.iter;
__auto_type b = _t6183.data.SForUnpack.body;
#line 2412 "src/racecheck.tr"
        TxCk_expr(self, it, true);
#line 2413 "src/racecheck.tr"
        self->depth = (self->depth + 1LL);
#line 2414 "src/racecheck.tr"
        long long fi = 0LL;
#line 2415 "src/racecheck.tr"
        while ((fi < fvars->len)) {
#line 2416 "src/racecheck.tr"
            ({ TrStr _ord_t6188 = (List_TrStr_get(fvars, fi)); __auto_type _ord_t6189 = ((Expr*)(0LL)); TxCk__tr_fn_bind(self, _ord_t6188, _ord_t6189); _tr_str_release(_ord_t6188); });
#line 2417 "src/racecheck.tr"
            fi = (fi + 1LL);
        }
#line 2418 "src/racecheck.tr"
        TxCk_block(self, b);
#line 2419 "src/racecheck.tr"
        self->depth = (self->depth - 1LL);
    } else if (_t6183.tag == Stmt_SMatch) {
        __auto_type e = _t6183.data.SMatch.expr;
__auto_type arms = _t6183.data.SMatch.arms;
#line 2421 "src/racecheck.tr"
        TxCk_expr(self, e, true);
#line 2422 "src/racecheck.tr"
        long long ai = 0LL;
#line 2423 "src/racecheck.tr"
        while ((ai < arms->len)) {
#line 2424 "src/racecheck.tr"
            TxCk_expr(self, ((MatchArm*)List_ptr_get(arms, ai))->guard, true);
#line 2425 "src/racecheck.tr"
            TxCk_pblock(self, ((MatchArm*)List_ptr_get(arms, ai))->body);
#line 2426 "src/racecheck.tr"
            ai = (ai + 1LL);
        }
    } else if (_t6183.tag == Stmt_STry) {
        __auto_type tb = _t6183.data.STry.try_body;
__auto_type catches = _t6183.data.STry.catches;
__auto_type fb = _t6183.data.STry.finally_b;
#line 2428 "src/racecheck.tr"
        TxCk_block(self, tb);
#line 2429 "src/racecheck.tr"
        long long ci = 0LL;
#line 2430 "src/racecheck.tr"
        while ((ci < catches->len)) {
#line 2431 "src/racecheck.tr"
            TxCk_pblock(self, (*((CatchClause**)List_ptr_get(catches, ci)))->body);
#line 2432 "src/racecheck.tr"
            ci = (ci + 1LL);
        }
#line 2433 "src/racecheck.tr"
        TxCk_block(self, fb);
    } else if (_t6183.tag == Stmt_SAssert) {
        __auto_type c = _t6183.data.SAssert.cond;
__auto_type m = _t6183.data.SAssert.msg;
#line 2435 "src/racecheck.tr"
        TxCk_expr(self, c, true);
#line 2436 "src/racecheck.tr"
        TxCk_expr(self, m, true);
    } else if (_t6183.tag == Stmt_SWith) {
        __auto_type items = _t6183.data.SWith.items;
__auto_type b = _t6183.data.SWith.body;
#line 2438 "src/racecheck.tr"
        TxCk_exprs(self, items);
#line 2439 "src/racecheck.tr"
        TxCk_block(self, b);
    } else if (_t6183.tag == Stmt_SSpawn) {
        __auto_type e = _t6183.data.SSpawn.expr;
#line 2441 "src/racecheck.tr"
        if ((!_rc_nul(e))) {
#line 2442 "src/racecheck.tr"
            __auto_type _t6190 = (*e);
            if (_t6190.tag == Expr_ECall) {
                __auto_type c = _t6190.data.ECall.callee;
__auto_type args = _t6190.data.ECall.args;
#line 2444 "src/racecheck.tr"
                TxCk_expr(self, c, false);
#line 2445 "src/racecheck.tr"
                TxCk_spawn_args(self, args, 0LL);
            } else if (1) {
                __auto_type _ = _t6190;
                TxCk_expr(self, e, true);
            }
        }
    } else if (_t6183.tag == Stmt_STaskGroup) {
        __auto_type b = _t6183.data.STaskGroup.body;
        TxCk_block(self, b);
    } else if (_t6183.tag == Stmt_SGpuBlock) {
        __auto_type b = _t6183.data.SGpuBlock.body;
        TxCk_block(self, b);
    } else if (_t6183.tag == Stmt_SDefer) {
        __auto_type ds = _t6183.data.SDefer.stmt;
#line 2451 "src/racecheck.tr"
        long long sl = self->line;
#line 2452 "src/racecheck.tr"
        self->line = 2147483647LL;
#line 2453 "src/racecheck.tr"
        TxCk_stmt(self, ds);
#line 2454 "src/racecheck.tr"
        self->line = sl;
    } else if (1) {
        __auto_type _ = _t6183;
        /* pass */
    }
}

__attribute__((hot)) void TxCk_func(TxCk* self, FunctionDef* f) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 2458 "src/racecheck.tr"
    { void* _cfn_t6193 = (void*)((void*)List_ptr_new()); void* _cfo_t6193 = (void*)(self->vars); self->vars = (List_ptr*)_cfn_t6193; _tr_ar_coll(_cfo_t6193, ({ static const _TrDropDesc _tdd_t6191 = {_TR_DK_OBJ, 0, _trdrop_TxVar}; static const _TrDropDesc _tdd_t6192 = {_TR_DK_LIST_PTR, &_tdd_t6191, 0}; &_tdd_t6192; })); }
#line 2459 "src/racecheck.tr"
    { void* _cfn_t6195 = (void*)((void*)List_TrStr_new()); void* _cfo_t6195 = (void*)(self->sites); self->sites = (List_TrStr*)_cfn_t6195; _tr_ar_coll(_cfo_t6195, ({ static const _TrDropDesc _tdd_t6194 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6194; })); }
#line 2460 "src/racecheck.tr"
    { void* _cfn_t6197 = (void*)((void*)List_i64_new()); void* _cfo_t6197 = (void*)(self->slines); self->slines = (List_i64*)_cfn_t6197; _tr_ar_coll(_cfo_t6197, ({ static const _TrDropDesc _tdd_t6196 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6196; })); }
#line 2461 "src/racecheck.tr"
    { void* _cfn_t6199 = (void*)((void*)List_i64_new()); void* _cfo_t6199 = (void*)(self->sdepth); self->sdepth = (List_i64*)_cfn_t6199; _tr_ar_coll(_cfo_t6199, ({ static const _TrDropDesc _tdd_t6198 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6198; })); }
#line 2462 "src/racecheck.tr"
    self->depth = 0LL;
#line 2463 "src/racecheck.tr"
    self->line = f->line;
#line 2464 "src/racecheck.tr"
    TxCk_block(self, f->body);
#line 2465 "src/racecheck.tr"
    long long si = 0LL;
#line 2466 "src/racecheck.tr"
    while ((si < self->sites->len)) {
#line 2467 "src/racecheck.tr"
        TrStr n = List_TrStr_get(self->sites, si);
#line 2468 "src/racecheck.tr"
        TxVar* v = ({ __auto_type _ord_t6200 = (TxCk_vi(self, n)); __auto_type _wr = (((TxVar*)List_ptr_get(self->vars, _ord_t6200))); _wr; });
#line 2469 "src/racecheck.tr"
        if ((((v->fresh && ({ __auto_type _ord_t6201 = (v->last); __auto_type _wr = ((_ord_t6201 == List_i64_get(self->slines, si))); _wr; })) && (v->nlast == 1LL)) && ({ __auto_type _ord_t6202 = (List_i64_get(self->sdepth, si)); __auto_type _wr = ((_ord_t6202 == v->depth)); _wr; }))) {
#line 2470 "src/racecheck.tr"
            TrStr key = ({ __auto_type _ord_t6203 = (_tr_strx_concatv((self->file), (_tr_str_lit_len(":", 1LL)))); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6203); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(List_i64_get(self->slines, si))))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (n)); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
#line 2471 "src/racecheck.tr"
            _tr_dict_set(self->out, _tr_strz(key), true);
#line 2472 "src/racecheck.tr"
            if ((!v->conn)) {
#line 2472 "src/racecheck.tr"
                _tr_dict_set(self->disc, _tr_strz(key), true);
            }
            _tr_str_release(key);
        }
#line 2473 "src/racecheck.tr"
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
    __auto_type _t6204 = (*v);
    if (_t6204.tag == Expr_EIdent) {
        __auto_type n = _t6204.data.EIdent.name;
        TrStr _trret804 = _tr_str_retain(n);
        return _trret804;
    } else if (1) {
        __auto_type _ = _t6204;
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
            if (_tr_str_eqv((((RcSite*)List_ptr_get(f->sites, j))->target), (name))) {
#line 38 "src/racecheck.tr"
                return true;
            }
#line 39 "src/racecheck.tr"
            j = (j + 1LL);
        }
#line 40 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 41 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) RcFn* _rc_new_fn(TrStr name, TrStr file, long long line, bool is_lib) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 102 "src/racecheck.tr"
    RcFn* f = ((RcFn*)_tr_obj_alloc(sizeof(RcFn)));
#line 103 "src/racecheck.tr"
    TrStr _sfo_t6205 = f->name;
    f->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t6205);
#line 104 "src/racecheck.tr"
    TrStr _sfo_t6206 = f->file;
    f->file = _tr_str_retain(file);
    _tr_str_release(_sfo_t6206);
#line 105 "src/racecheck.tr"
    f->line = line;
#line 106 "src/racecheck.tr"
    f->is_lib = is_lib;
#line 107 "src/racecheck.tr"
    { void* _cfn_t6208 = (void*)((void*)List_TrStr_new()); void* _cfo_t6208 = (void*)(f->params); f->params = (List_TrStr*)_cfn_t6208; _tr_ar_coll(_cfo_t6208, ({ static const _TrDropDesc _tdd_t6207 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6207; })); }
#line 108 "src/racecheck.tr"
    { void* _cfn_t6210 = (void*)((void*)List_TrStr_new()); void* _cfo_t6210 = (void*)(f->ptypes); f->ptypes = (List_TrStr*)_cfn_t6210; _tr_ar_coll(_cfo_t6210, ({ static const _TrDropDesc _tdd_t6209 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6209; })); }
#line 109 "src/racecheck.tr"
    { void* _cfn_t6212 = (void*)((void*)List_TrStr_new()); void* _cfo_t6212 = (void*)(f->pinner); f->pinner = (List_TrStr*)_cfn_t6212; _tr_ar_coll(_cfo_t6212, ({ static const _TrDropDesc _tdd_t6211 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6211; })); }
#line 110 "src/racecheck.tr"
    { void* _cfn_t6214 = (void*)((void*)List_TrStr_new()); void* _cfo_t6214 = (void*)(f->locals); f->locals = (List_TrStr*)_cfn_t6214; _tr_ar_coll(_cfo_t6214, ({ static const _TrDropDesc _tdd_t6213 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6213; })); }
#line 111 "src/racecheck.tr"
    { void* _cfn_t6216 = (void*)((void*)List_TrStr_new()); void* _cfo_t6216 = (void*)(f->ltn); f->ltn = (List_TrStr*)_cfn_t6216; _tr_ar_coll(_cfo_t6216, ({ static const _TrDropDesc _tdd_t6215 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6215; })); }
#line 112 "src/racecheck.tr"
    { void* _cfn_t6218 = (void*)((void*)List_TrStr_new()); void* _cfo_t6218 = (void*)(f->ltt); f->ltt = (List_TrStr*)_cfn_t6218; _tr_ar_coll(_cfo_t6218, ({ static const _TrDropDesc _tdd_t6217 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6217; })); }
#line 113 "src/racecheck.tr"
    { void* _cfn_t6220 = (void*)((void*)List_TrStr_new()); void* _cfo_t6220 = (void*)(f->ltarg); f->ltarg = (List_TrStr*)_cfn_t6220; _tr_ar_coll(_cfo_t6220, ({ static const _TrDropDesc _tdd_t6219 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6219; })); }
#line 114 "src/racecheck.tr"
    { void* _cfn_t6222 = (void*)((void*)List_i64_new()); void* _cfo_t6222 = (void*)(f->ldepth); f->ldepth = (List_i64*)_cfn_t6222; _tr_ar_coll(_cfo_t6222, ({ static const _TrDropDesc _tdd_t6221 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6221; })); }
#line 115 "src/racecheck.tr"
    { void* _cfn_t6224 = (void*)((void*)List_bool_new()); void* _cfo_t6224 = (void*)(f->wafter); f->wafter = (List_bool*)_cfn_t6224; _tr_ar_coll(_cfo_t6224, ({ static const _TrDropDesc _tdd_t6223 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6223; })); }
#line 116 "src/racecheck.tr"
    { void* _cfn_t6226 = (void*)((void*)List_TrStr_new()); void* _cfo_t6226 = (void*)(f->idents); f->idents = (List_TrStr*)_cfn_t6226; _tr_ar_coll(_cfo_t6226, ({ static const _TrDropDesc _tdd_t6225 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6225; })); }
#line 117 "src/racecheck.tr"
    { void* _cfn_t6228 = (void*)((void*)List_TrStr_new()); void* _cfo_t6228 = (void*)(f->ca_fn); f->ca_fn = (List_TrStr*)_cfn_t6228; _tr_ar_coll(_cfo_t6228, ({ static const _TrDropDesc _tdd_t6227 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6227; })); }
#line 118 "src/racecheck.tr"
    { void* _cfn_t6230 = (void*)((void*)List_i64_new()); void* _cfo_t6230 = (void*)(f->ca_idx); f->ca_idx = (List_i64*)_cfn_t6230; _tr_ar_coll(_cfo_t6230, ({ static const _TrDropDesc _tdd_t6229 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6229; })); }
#line 119 "src/racecheck.tr"
    { void* _cfn_t6232 = (void*)((void*)List_TrStr_new()); void* _cfo_t6232 = (void*)(f->ca_name); f->ca_name = (List_TrStr*)_cfn_t6232; _tr_ar_coll(_cfo_t6232, ({ static const _TrDropDesc _tdd_t6231 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6231; })); }
#line 120 "src/racecheck.tr"
    { void* _cfn_t6234 = (void*)((void*)List_i64_new()); void* _cfo_t6234 = (void*)(f->ca_line); f->ca_line = (List_i64*)_cfn_t6234; _tr_ar_coll(_cfo_t6234, ({ static const _TrDropDesc _tdd_t6233 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6233; })); }
#line 121 "src/racecheck.tr"
    { void* _cfn_t6236 = (void*)((void*)List_TrStr_new()); void* _cfo_t6236 = (void*)(f->fvb_name); f->fvb_name = (List_TrStr*)_cfn_t6236; _tr_ar_coll(_cfo_t6236, ({ static const _TrDropDesc _tdd_t6235 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6235; })); }
#line 122 "src/racecheck.tr"
    { void* _cfn_t6238 = (void*)((void*)List_TrStr_new()); void* _cfo_t6238 = (void*)(f->mca_recv); f->mca_recv = (List_TrStr*)_cfn_t6238; _tr_ar_coll(_cfo_t6238, ({ static const _TrDropDesc _tdd_t6237 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6237; })); }
#line 123 "src/racecheck.tr"
    { void* _cfn_t6240 = (void*)((void*)List_TrStr_new()); void* _cfo_t6240 = (void*)(f->acq); f->acq = (List_TrStr*)_cfn_t6240; _tr_ar_coll(_cfo_t6240, ({ static const _TrDropDesc _tdd_t6239 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6239; })); }
#line 124 "src/racecheck.tr"
    { void* _cfn_t6242 = (void*)((void*)List_TrStr_new()); void* _cfo_t6242 = (void*)(f->pend_held); f->pend_held = (List_TrStr*)_cfn_t6242; _tr_ar_coll(_cfo_t6242, ({ static const _TrDropDesc _tdd_t6241 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6241; })); }
#line 125 "src/racecheck.tr"
    { void* _cfn_t6244 = (void*)((void*)List_TrStr_new()); void* _cfo_t6244 = (void*)(f->pend_fn); f->pend_fn = (List_TrStr*)_cfn_t6244; _tr_ar_coll(_cfo_t6244, ({ static const _TrDropDesc _tdd_t6243 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6243; })); }
#line 126 "src/racecheck.tr"
    { void* _cfn_t6246 = (void*)((void*)List_TrStr_new()); void* _cfo_t6246 = (void*)(f->pend_args); f->pend_args = (List_TrStr*)_cfn_t6246; _tr_ar_coll(_cfo_t6246, ({ static const _TrDropDesc _tdd_t6245 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6245; })); }
#line 127 "src/racecheck.tr"
    { void* _cfn_t6248 = (void*)((void*)List_TrStr_new()); void* _cfo_t6248 = (void*)(f->mca_m); f->mca_m = (List_TrStr*)_cfn_t6248; _tr_ar_coll(_cfo_t6248, ({ static const _TrDropDesc _tdd_t6247 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6247; })); }
#line 128 "src/racecheck.tr"
    { void* _cfn_t6250 = (void*)((void*)List_i64_new()); void* _cfo_t6250 = (void*)(f->mca_idx); f->mca_idx = (List_i64*)_cfn_t6250; _tr_ar_coll(_cfo_t6250, ({ static const _TrDropDesc _tdd_t6249 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6249; })); }
#line 129 "src/racecheck.tr"
    { void* _cfn_t6252 = (void*)((void*)List_TrStr_new()); void* _cfo_t6252 = (void*)(f->mca_name); f->mca_name = (List_TrStr*)_cfn_t6252; _tr_ar_coll(_cfo_t6252, ({ static const _TrDropDesc _tdd_t6251 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6251; })); }
#line 130 "src/racecheck.tr"
    { void* _cfn_t6254 = (void*)((void*)List_TrStr_new()); void* _cfo_t6254 = (void*)(f->fvb_val); f->fvb_val = (List_TrStr*)_cfn_t6254; _tr_ar_coll(_cfo_t6254, ({ static const _TrDropDesc _tdd_t6253 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6253; })); }
#line 131 "src/racecheck.tr"
    { void* _cfn_t6256 = (void*)((void*)List_TrStr_new()); void* _cfo_t6256 = (void*)(f->thr_made); f->thr_made = (List_TrStr*)_cfn_t6256; _tr_ar_coll(_cfo_t6256, ({ static const _TrDropDesc _tdd_t6255 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6255; })); }
#line 132 "src/racecheck.tr"
    { void* _cfn_t6258 = (void*)((void*)List_i64_new()); void* _cfo_t6258 = (void*)(f->thr_line); f->thr_line = (List_i64*)_cfn_t6258; _tr_ar_coll(_cfo_t6258, ({ static const _TrDropDesc _tdd_t6257 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6257; })); }
#line 133 "src/racecheck.tr"
    { void* _cfn_t6260 = (void*)((void*)List_TrStr_new()); void* _cfo_t6260 = (void*)(f->pairs_a); f->pairs_a = (List_TrStr*)_cfn_t6260; _tr_ar_coll(_cfo_t6260, ({ static const _TrDropDesc _tdd_t6259 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6259; })); }
#line 134 "src/racecheck.tr"
    { void* _cfn_t6262 = (void*)((void*)List_TrStr_new()); void* _cfo_t6262 = (void*)(f->pairs_b); f->pairs_b = (List_TrStr*)_cfn_t6262; _tr_ar_coll(_cfo_t6262, ({ static const _TrDropDesc _tdd_t6261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6261; })); }
#line 135 "src/racecheck.tr"
    { void* _cfn_t6264 = (void*)((void*)List_TrStr_new()); void* _cfo_t6264 = (void*)(f->touched); f->touched = (List_TrStr*)_cfn_t6264; _tr_ar_coll(_cfo_t6264, ({ static const _TrDropDesc _tdd_t6263 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6263; })); }
#line 136 "src/racecheck.tr"
    { void* _cfn_t6266 = (void*)((void*)List_bool_new()); void* _cfo_t6266 = (void*)(f->touched_w); f->touched_w = (List_bool*)_cfn_t6266; _tr_ar_coll(_cfo_t6266, ({ static const _TrDropDesc _tdd_t6265 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6265; })); }
#line 137 "src/racecheck.tr"
    { void* _cfn_t6268 = (void*)((void*)List_bool_new()); void* _cfo_t6268 = (void*)(f->touched_after); f->touched_after = (List_bool*)_cfn_t6268; _tr_ar_coll(_cfo_t6268, ({ static const _TrDropDesc _tdd_t6267 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6267; })); }
#line 138 "src/racecheck.tr"
    { void* _cfn_t6270 = (void*)((void*)List_i64_new()); void* _cfo_t6270 = (void*)(f->touched_line); f->touched_line = (List_i64*)_cfn_t6270; _tr_ar_coll(_cfo_t6270, ({ static const _TrDropDesc _tdd_t6269 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6269; })); }
#line 139 "src/racecheck.tr"
    { void* _cfn_t6272 = (void*)((void*)List_TrStr_new()); void* _cfo_t6272 = (void*)(f->calls); f->calls = (List_TrStr*)_cfn_t6272; _tr_ar_coll(_cfo_t6272, ({ static const _TrDropDesc _tdd_t6271 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6271; })); }
#line 140 "src/racecheck.tr"
    { void* _cfn_t6274 = (void*)((void*)List_TrStr_new()); void* _cfo_t6274 = (void*)(f->vcalls); f->vcalls = (List_TrStr*)_cfn_t6274; _tr_ar_coll(_cfo_t6274, ({ static const _TrDropDesc _tdd_t6273 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6273; })); }
#line 141 "src/racecheck.tr"
    { void* _cfn_t6277 = (void*)((void*)List_ptr_new()); void* _cfo_t6277 = (void*)(f->sites); f->sites = (List_ptr*)_cfn_t6277; _tr_ar_coll(_cfo_t6277, ({ static const _TrDropDesc _tdd_t6275 = {_TR_DK_OBJ, 0, _trdrop_RcSite}; static const _TrDropDesc _tdd_t6276 = {_TR_DK_LIST_PTR, &_tdd_t6275, 0}; &_tdd_t6276; })); }
#line 142 "src/racecheck.tr"
    { void* _cfn_t6279 = (void*)((void*)List_TrStr_new()); void* _cfo_t6279 = (void*)(f->closures); f->closures = (List_TrStr*)_cfn_t6279; _tr_ar_coll(_cfo_t6279, ({ static const _TrDropDesc _tdd_t6278 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6278; })); }
#line 143 "src/racecheck.tr"
    { void* _cfn_t6281 = (void*)((void*)List_TrStr_new()); void* _cfo_t6281 = (void*)(f->shvars); f->shvars = (List_TrStr*)_cfn_t6281; _tr_ar_coll(_cfo_t6281, ({ static const _TrDropDesc _tdd_t6280 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6280; })); }
#line 144 "src/racecheck.tr"
    { void* _cfn_t6283 = (void*)((void*)List_TrStr_new()); void* _cfo_t6283 = (void*)(f->wroot); f->wroot = (List_TrStr*)_cfn_t6283; _tr_ar_coll(_cfo_t6283, ({ static const _TrDropDesc _tdd_t6282 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6282; })); }
#line 145 "src/racecheck.tr"
    { void* _cfn_t6285 = (void*)((void*)List_TrStr_new()); void* _cfo_t6285 = (void*)(f->wprop); f->wprop = (List_TrStr*)_cfn_t6285; _tr_ar_coll(_cfo_t6285, ({ static const _TrDropDesc _tdd_t6284 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6284; })); }
#line 146 "src/racecheck.tr"
    { void* _cfn_t6287 = (void*)((void*)List_TrStr_new()); void* _cfo_t6287 = (void*)(f->mcrecv); f->mcrecv = (List_TrStr*)_cfn_t6287; _tr_ar_coll(_cfo_t6287, ({ static const _TrDropDesc _tdd_t6286 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6286; })); }
#line 147 "src/racecheck.tr"
    { void* _cfn_t6289 = (void*)((void*)List_TrStr_new()); void* _cfo_t6289 = (void*)(f->mcname); f->mcname = (List_TrStr*)_cfn_t6289; _tr_ar_coll(_cfo_t6289, ({ static const _TrDropDesc _tdd_t6288 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6288; })); }
#line 148 "src/racecheck.tr"
    { void* _cfn_t6291 = (void*)((void*)List_TrStr_new()); void* _cfo_t6291 = (void*)(f->msgs); f->msgs = (List_TrStr*)_cfn_t6291; _tr_ar_coll(_cfo_t6291, ({ static const _TrDropDesc _tdd_t6290 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6290; })); }
#line 149 "src/racecheck.tr"
    f->awaits = 0LL;
#line 150 "src/racecheck.tr"
    return f;
}

__attribute__((hot)) bool _rc_sync_ty(TrStr n) {
#line 179 "src/racecheck.tr"
    return (((((((((((((((_tr_str_eqv((n), (_tr_str_lit_len("Atomic", 6LL))) || _tr_str_eqv((n), (_tr_str_lit_len("Mutex", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("RwLock", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Chan", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("ThreadLocal", 11LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Thread", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("ThreadPool", 10LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("AsyncPool", 9LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Shared", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Weak", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("WaitGroup", 9LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Semaphore", 9LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Once", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Barrier", 7LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Condvar", 7LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Channel", 7LL))));
}

__attribute__((hot)) bool _rc_mut_method(TrStr m) {
#line 182 "src/racecheck.tr"
    return (((((((((((((((((_tr_str_eqv((m), (_tr_str_lit_len("push", 4LL))) || _tr_str_eqv((m), (_tr_str_lit_len("pop", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("insert", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("remove", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("clear", 5LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("append", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("extend", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("set", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("add", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("put", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("sort", 4LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("reverse", 7LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("update", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("delete", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("push_back", 9LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("pop_back", 8LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("truncate", 8LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("swap", 4LL))));
}

__attribute__((hot)) bool _rc_idx_has(List_i64* v, long long x) {
#line 185 "src/racecheck.tr"
    long long i = 0LL;
#line 186 "src/racecheck.tr"
    while ((i < v->len)) {
#line 187 "src/racecheck.tr"
        if ((List_i64_get(v, i) == x)) {
#line 187 "src/racecheck.tr"
            return true;
        }
#line 188 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 189 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) bool _rc_has(List_TrStr* v, TrStr s) {
#line 192 "src/racecheck.tr"
    long long i = 0LL;
#line 193 "src/racecheck.tr"
    while ((i < v->len)) {
#line 194 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6292 = (List_TrStr_get(v, i)); TrStr _cmpb_t6293 = (s); _Bool _cmpr_t6294 = _tr_str_eqv(_cmpa_t6292, _cmpb_t6293); _tr_str_release(_cmpa_t6292); _cmpr_t6294; })) {
#line 194 "src/racecheck.tr"
            return true;
        }
#line 195 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 196 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) bool _rc_nul(Expr* p) {
#line 199 "src/racecheck.tr"
    return (((unsigned long long)(p)) == ((unsigned long long)(0LL)));
}

__attribute__((hot)) TrStr _rc_root(Expr* e) {
#line 203 "src/racecheck.tr"
    if (_rc_nul(e)) {
#line 203 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 204 "src/racecheck.tr"
    __auto_type _t6295 = (*e);
    if (_t6295.tag == Expr_EIdent) {
        __auto_type n = _t6295.data.EIdent.name;
        TrStr _trret812 = _tr_str_retain(n);
        return _trret812;
    } else if (_t6295.tag == Expr_EPropAccess) {
        __auto_type o = _t6295.data.EPropAccess.obj;
        return _rc_root(o);
    } else if (_t6295.tag == Expr_EIndex) {
        __auto_type o = _t6295.data.EIndex.obj;
        return _rc_root(o);
    } else if (1) {
        __auto_type _ = _t6295;
        return _tr_str_lit_len("", 0LL);
    }
#line 209 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr _rc_first_prop(Expr* e) {
#line 213 "src/racecheck.tr"
    if (_rc_nul(e)) {
#line 213 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 214 "src/racecheck.tr"
    __auto_type _t6296 = (*e);
    if (_t6296.tag == Expr_EPropAccess) {
        __auto_type o = _t6296.data.EPropAccess.obj;
__auto_type p = _t6296.data.EPropAccess.prop;
#line 216 "src/racecheck.tr"
        if ((!_rc_nul(o))) {
#line 217 "src/racecheck.tr"
            __auto_type _t6297 = (*o);
            if (_t6297.tag == Expr_EIdent) {
                __auto_type _ = _t6297.data.EIdent.name;
                TrStr _trret813 = _tr_str_retain(p);
                return _trret813;
            } else if (1) {
                __auto_type _ = _t6297;
                /* pass */
            }
        }
#line 220 "src/racecheck.tr"
        TrStr _trret814 = _rc_first_prop(o);
        return _trret814;
    } else if (_t6296.tag == Expr_EIndex) {
        __auto_type o = _t6296.data.EIndex.obj;
        return _rc_first_prop(o);
    } else if (1) {
        __auto_type _ = _t6296;
        return _tr_str_lit_len("", 0LL);
    }
#line 223 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr _rc_ctor_name(Expr* v) {
#line 227 "src/racecheck.tr"
    if (_rc_nul(v)) {
#line 227 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 228 "src/racecheck.tr"
    __auto_type _t6298 = (*v);
    if (_t6298.tag == Expr_EMethodCall) {
        __auto_type o = _t6298.data.EMethodCall.obj;
        return _rc_root(o);
    } else if (_t6298.tag == Expr_ECall) {
        __auto_type c = _t6298.data.ECall.callee;
        return _rc_root(c);
    } else if (1) {
        __auto_type _ = _t6298;
        return _tr_str_lit_len("", 0LL);
    }
#line 232 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr _rc_ctor_arg(Expr* v) {
#line 236 "src/racecheck.tr"
    if (_rc_nul(v)) {
#line 236 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 237 "src/racecheck.tr"
    __auto_type _t6299 = (*v);
    if (_t6299.tag == Expr_EMethodCall) {
        __auto_type o = _t6299.data.EMethodCall.obj;
__auto_type margs = _t6299.data.EMethodCall.args;
#line 239 "src/racecheck.tr"
        if ((!_rc_nul(o))) {
#line 240 "src/racecheck.tr"
            __auto_type _t6300 = (*o);
            if (_t6300.tag == Expr_EIndex) {
                __auto_type ix = _t6300.data.EIndex._tr_v_index;
#line 242 "src/racecheck.tr"
                if ((!_rc_nul(ix))) {
#line 243 "src/racecheck.tr"
                    __auto_type _t6301 = (*ix);
                    if (_t6301.tag == Expr_EIdent) {
                        __auto_type an = _t6301.data.EIdent.name;
                        TrStr _trret815 = _tr_str_retain(an);
                        return _trret815;
                    } else if (1) {
                        __auto_type _ = _t6301;
                        return _tr_str_lit_len("", 0LL);
                    }
                }
            } else if (_t6300.tag == Expr_EIdent) {
                __auto_type on = _t6300.data.EIdent.name;
#line 248 "src/racecheck.tr"
                if ((_tr_str_eqv((on), (_tr_str_lit_len("Mutex", 5LL))) || _tr_str_eqv((on), (_tr_str_lit_len("RwLock", 6LL))))) {
#line 249 "src/racecheck.tr"
                    if (((margs->len > 0LL) && (!_rc_nul(((Expr*)List_ptr_get(margs, 0LL)))))) {
#line 250 "src/racecheck.tr"
                        __auto_type _t6302 = (*((Expr*)List_ptr_get(margs, 0LL)));
                        if (_t6302.tag == Expr_ECall) {
                            __auto_type pc = _t6302.data.ECall.callee;
#line 252 "src/racecheck.tr"
                            if ((!_rc_nul(pc))) {
#line 253 "src/racecheck.tr"
                                __auto_type _t6303 = (*pc);
                                if (_t6303.tag == Expr_EIdent) {
                                    __auto_type pcn = _t6303.data.EIdent.name;
                                    TrStr _trret816 = _tr_str_retain(pcn);
                                    return _trret816;
                                } else if (1) {
                                    __auto_type _ = _t6303;
                                    return _tr_str_lit_len("", 0LL);
                                }
                            }
                        } else if (_t6302.tag == Expr_EList) {
                            __auto_type _ = _t6302.data.EList.items;
                            return _tr_str_lit_len("List", 4LL);
                        } else if (_t6302.tag == Expr_EDict) {
                            return _tr_str_lit_len("Dict", 4LL);
                        } else if (1) {
                            __auto_type _ = _t6302;
                            return _tr_str_lit_len("", 0LL);
                        }
                    }
                }
            } else if (1) {
                __auto_type _ = _t6300;
                return _tr_str_lit_len("", 0LL);
            }
        }
    } else if (1) {
        __auto_type _ = _t6299;
        return _tr_str_lit_len("", 0LL);
    }
#line 261 "src/racecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) long long _rc_dot(TrStr n) {
#line 264 "src/racecheck.tr"
    long long i = 0LL;
#line 265 "src/racecheck.tr"
    while ((i < _tr_str_lenv((n)))) {
#line 266 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6304 = (_tr_str_slicev((n), i, (i + 1LL))); TrStr _cmpb_t6305 = (_tr_str_lit_len(".", 1LL)); _Bool _cmpr_t6306 = _tr_str_eqv(_cmpa_t6304, _cmpb_t6305); _tr_str_release(_cmpa_t6304); _cmpr_t6306; })) {
#line 266 "src/racecheck.tr"
            return i;
        }
#line 267 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 268 "src/racecheck.tr"
    return (0LL - 1LL);
}

__attribute__((hot)) bool _rc_is_thread_spawn(Expr* v) {
#line 271 "src/racecheck.tr"
    if (_rc_nul(v)) {
#line 271 "src/racecheck.tr"
        return false;
    }
#line 272 "src/racecheck.tr"
    __auto_type _t6307 = (*v);
    if (_t6307.tag == Expr_EMethodCall) {
        __auto_type o = _t6307.data.EMethodCall.obj;
__auto_type m = _t6307.data.EMethodCall.method;
#line 274 "src/racecheck.tr"
        if ((_tr_str_eqv((m), (_tr_str_lit_len("spawn", 5LL))) && ({ TrStr _cmpa_t6308 = (_rc_root(o)); TrStr _cmpb_t6309 = (_tr_str_lit_len("Thread", 6LL)); _Bool _cmpr_t6310 = _tr_str_eqv(_cmpa_t6308, _cmpb_t6309); _tr_str_release(_cmpa_t6308); _cmpr_t6310; }))) {
#line 274 "src/racecheck.tr"
            return true;
        }
    } else if (1) {
        __auto_type _ = _t6307;
        /* pass */
    }
#line 276 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) bool _rc_is_lambda(Expr* v) {
#line 279 "src/racecheck.tr"
    if (_rc_nul(v)) {
#line 279 "src/racecheck.tr"
        return false;
    }
#line 280 "src/racecheck.tr"
    __auto_type _t6311 = (*v);
    if (_t6311.tag == Expr_EClosure) {
        return true;
    } else if (1) {
        __auto_type _ = _t6311;
        return false;
    }
#line 283 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) bool _rc_path_lib(TrStr p) {
#line 1959 "src/racecheck.tr"
    return ((((_tr_str_starts_withv((p), (_tr_str_lit_len("std/", 4LL))) || _tr_str_starts_withv((p), (_tr_str_lit_len("std\\", 4LL)))) || _tr_str_containsv((p), (_tr_str_lit_len("/std/", 5LL)))) || _tr_str_containsv((p), (_tr_str_lit_len("\\std\\", 5LL)))) || _tr_str_containsv((p), (_tr_str_lit_len("/std\\", 5LL))));
}

__attribute__((hot)) bool _rc_ifaces_sendable(ClassDef* c) {
#line 1962 "src/racecheck.tr"
    long long i = 0LL;
#line 1963 "src/racecheck.tr"
    while ((i < c->iface_names->len)) {
#line 1964 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6312 = (List_TrStr_get(c->iface_names, i)); TrStr _cmpb_t6313 = (_tr_str_lit_len("Sendable", 8LL)); _Bool _cmpr_t6314 = _tr_str_eqv(_cmpa_t6312, _cmpb_t6313); _tr_str_release(_cmpa_t6312); _cmpr_t6314; })) {
#line 1964 "src/racecheck.tr"
            return true;
        }
#line 1965 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 1966 "src/racecheck.tr"
    return false;
}

__attribute__((hot)) List_TrStr* check_data_races(Program* prog, List_TrStr* decl_files, TrStr input_path, bool strict) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1969 "src/racecheck.tr"
    RcCk* ck = ((RcCk*)_tr_obj_alloc(sizeof(RcCk)));
#line 1970 "src/racecheck.tr"
    ck->strict = strict;
#line 1971 "src/racecheck.tr"
    { void* _cfn_t6317 = (void*)(_tr_dict_new(8LL)); void* _cfo_t6317 = (void*)(ck->held_for); ck->held_for = (TrMap*)_cfn_t6317; _tr_ar_coll(_cfo_t6317, ({ static const _TrDropDesc _tdd_t6315 = {_TR_DK_LIST_STR, 0, 0}; static const _TrDropDesc _tdd_t6316 = {_TR_DK_DICT, &_tdd_t6315, 0}; &_tdd_t6316; })); }
#line 1972 "src/racecheck.tr"
    { void* _cfn_t6320 = (void*)((void*)List_ptr_new()); void* _cfo_t6320 = (void*)(ck->fns); ck->fns = (List_ptr*)_cfn_t6320; _tr_ar_coll(_cfo_t6320, ({ static const _TrDropDesc _tdd_t6318 = {_TR_DK_OBJ, 0, _trdrop_RcFn}; static const _TrDropDesc _tdd_t6319 = {_TR_DK_LIST_PTR, &_tdd_t6318, 0}; &_tdd_t6319; })); }
#line 1973 "src/racecheck.tr"
    { void* _cfn_t6323 = (void*)((void*)List_ptr_new()); void* _cfo_t6323 = (void*)(ck->classes); ck->classes = (List_ptr*)_cfn_t6323; _tr_ar_coll(_cfo_t6323, ({ static const _TrDropDesc _tdd_t6321 = {_TR_DK_OBJ, 0, _trdrop_ClassDef}; static const _TrDropDesc _tdd_t6322 = {_TR_DK_LIST_PTR, &_tdd_t6321, 0}; &_tdd_t6322; })); }
#line 1974 "src/racecheck.tr"
    { void* _cfn_t6325 = (void*)((void*)List_bool_new()); void* _cfo_t6325 = (void*)(ck->class_lib); ck->class_lib = (List_bool*)_cfn_t6325; _tr_ar_coll(_cfo_t6325, ({ static const _TrDropDesc _tdd_t6324 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6324; })); }
#line 1975 "src/racecheck.tr"
    { void* _cfn_t6327 = (void*)((void*)List_TrStr_new()); void* _cfo_t6327 = (void*)(ck->gnames); ck->gnames = (List_TrStr*)_cfn_t6327; _tr_ar_coll(_cfo_t6327, ({ static const _TrDropDesc _tdd_t6326 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6326; })); }
#line 1976 "src/racecheck.tr"
    { void* _cfn_t6329 = (void*)((void*)List_TrStr_new()); void* _cfo_t6329 = (void*)(ck->gfiles); ck->gfiles = (List_TrStr*)_cfn_t6329; _tr_ar_coll(_cfo_t6329, ({ static const _TrDropDesc _tdd_t6328 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6328; })); }
#line 1977 "src/racecheck.tr"
    { void* _cfn_t6331 = (void*)((void*)List_bool_new()); void* _cfo_t6331 = (void*)(ck->gsync); ck->gsync = (List_bool*)_cfn_t6331; _tr_ar_coll(_cfo_t6331, ({ static const _TrDropDesc _tdd_t6330 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6330; })); }
#line 1978 "src/racecheck.tr"
    { void* _cfn_t6333 = (void*)((void*)List_TrStr_new()); void* _cfo_t6333 = (void*)(ck->gtn); ck->gtn = (List_TrStr*)_cfn_t6333; _tr_ar_coll(_cfo_t6333, ({ static const _TrDropDesc _tdd_t6332 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6332; })); }
#line 1979 "src/racecheck.tr"
    { void* _cfn_t6335 = (void*)((void*)List_TrStr_new()); void* _cfo_t6335 = (void*)(ck->msgs); ck->msgs = (List_TrStr*)_cfn_t6335; _tr_ar_coll(_cfo_t6335, ({ static const _TrDropDesc _tdd_t6334 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6334; })); }
#line 1980 "src/racecheck.tr"
    { void* _cfn_t6337 = (void*)((void*)List_TrStr_new()); void* _cfo_t6337 = (void*)(ck->rnote); ck->rnote = (List_TrStr*)_cfn_t6337; _tr_ar_coll(_cfo_t6337, ({ static const _TrDropDesc _tdd_t6336 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6336; })); }
#line 1981 "src/racecheck.tr"
    { void* _cfn_t6339 = (void*)((void*)List_i64_new()); void* _cfo_t6339 = (void*)(ck->vtaken); ck->vtaken = (List_i64*)_cfn_t6339; _tr_ar_coll(_cfo_t6339, ({ static const _TrDropDesc _tdd_t6338 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6338; })); }
#line 1982 "src/racecheck.tr"
    ck->vtaken_ok = false;
#line 1983 "src/racecheck.tr"
    { void* _cfn_t6341 = (void*)(_tr_dict_new(1LL)); void* _cfo_t6341 = (void*)(ck->fnmap); ck->fnmap = (TrMap*)_cfn_t6341; _tr_ar_coll(_cfo_t6341, ({ static const _TrDropDesc _tdd_t6340 = {_TR_DK_DICT, 0, 0}; &_tdd_t6340; })); }
#line 1984 "src/racecheck.tr"
    { void* _cfn_t6343 = (void*)((void*)List_TrStr_new()); void* _cfo_t6343 = (void*)(ck->top_idents); ck->top_idents = (List_TrStr*)_cfn_t6343; _tr_ar_coll(_cfo_t6343, ({ static const _TrDropDesc _tdd_t6342 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6342; })); }
#line 1985 "src/racecheck.tr"
    { void* _cfn_t6345 = (void*)(_tr_dict_new(1LL)); void* _cfo_t6345 = (void*)(ck->tparam); ck->tparam = (TrMap*)_cfn_t6345; _tr_ar_coll(_cfo_t6345, ({ static const _TrDropDesc _tdd_t6344 = {_TR_DK_DICT, 0, 0}; &_tdd_t6344; })); }
#line 1986 "src/racecheck.tr"
    { void* _cfn_t6347 = (void*)(_tr_dict_new(1LL)); void* _cfo_t6347 = (void*)(ck->fa_seen); ck->fa_seen = (TrMap*)_cfn_t6347; _tr_ar_coll(_cfo_t6347, ({ static const _TrDropDesc _tdd_t6346 = {_TR_DK_DICT, 0, 0}; &_tdd_t6346; })); }
#line 1987 "src/racecheck.tr"
    { void* _cfn_t6349 = (void*)((void*)List_TrStr_new()); void* _cfo_t6349 = (void*)(ck->fvs_key); ck->fvs_key = (List_TrStr*)_cfn_t6349; _tr_ar_coll(_cfo_t6349, ({ static const _TrDropDesc _tdd_t6348 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6348; })); }
#line 1988 "src/racecheck.tr"
    { void* _cfn_t6351 = (void*)((void*)List_TrStr_new()); void* _cfo_t6351 = (void*)(ck->fvs_val); ck->fvs_val = (List_TrStr*)_cfn_t6351; _tr_ar_coll(_cfo_t6351, ({ static const _TrDropDesc _tdd_t6350 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6350; })); }
#line 1989 "src/racecheck.tr"
    ck->fv_unknown = false;
#line 1990 "src/racecheck.tr"
    RcFn* _cltmp_t6352 = _rc_new_fn(_tr_str_lit_len("", 0LL), input_path, 0LL, true);
    _tr_obj_release(ck->cur, _trdrop_RcFn);
    ck->cur = _cltmp_t6352;
#line 1991 "src/racecheck.tr"
    RcFn* _cltmp_t6353 = _rc_new_fn(_tr_str_lit_len("", 0LL), input_path, 0LL, true);
    _tr_obj_release(ck->cur, _trdrop_RcFn);
    ck->cur = _cltmp_t6353;
#line 1992 "src/racecheck.tr"
    long long i = 0LL;
#line 1993 "src/racecheck.tr"
    while ((i < prog->decls->len)) {
#line 1994 "src/racecheck.tr"
        TrStr dfc = _tr_str_retain(input_path);
#line 1995 "src/racecheck.tr"
        if ((decl_files->len == prog->decls->len)) {
#line 1995 "src/racecheck.tr"
            TrStr _strtmp_t6354 = List_TrStr_get(decl_files, i);
            _tr_str_release(dfc);
            dfc = _strtmp_t6354;
        }
#line 1996 "src/racecheck.tr"
        __auto_type _t6355 = (*((Decl*)List_ptr_get(prog->decls, i)));
        if (_t6355.tag == Decl_DClass) {
            __auto_type c = _t6355.data.DClass.cls;
#line 1998 "src/racecheck.tr"
            List_ptr_append(ck->classes, _tr_obj_retain(c));
#line 1999 "src/racecheck.tr"
            ({ __auto_type _ord_t6356 = (_rc_path_lib(dfc)); List_bool_append(ck->class_lib, _ord_t6356); });
#line 2000 "src/racecheck.tr"
            if ((!_rc_path_lib(dfc))) {
#line 2001 "src/racecheck.tr"
                long long fq = 0LL;
#line 2002 "src/racecheck.tr"
                while ((fq < c->fields->len)) {
#line 2003 "src/racecheck.tr"
                    ({ __auto_type _ord_t6357 = (((FieldDef*)List_ptr_get(c->fields, fq))->ty); __auto_type _ord_t6358 = (c->line); RcCk_ty_check(ck, _ord_t6357, dfc, _ord_t6358); });
#line 2004 "src/racecheck.tr"
                    fq = (fq + 1LL);
                }
            }
        } else if (_t6355.tag == Decl_DActor) {
            __auto_type c2 = _t6355.data.DActor.cls;
#line 2006 "src/racecheck.tr"
            List_ptr_append(ck->classes, _tr_obj_retain(c2));
#line 2007 "src/racecheck.tr"
            ({ __auto_type _ord_t6359 = (_rc_path_lib(dfc)); List_bool_append(ck->class_lib, _ord_t6359); });
        } else if (1) {
            __auto_type _ = _t6355;
            /* pass */
        }
#line 2009 "src/racecheck.tr"
        i = (i + 1LL);
        _tr_str_release(dfc);
    }
#line 2010 "src/racecheck.tr"
    i = 0LL;
#line 2011 "src/racecheck.tr"
    while ((i < prog->decls->len)) {
#line 2012 "src/racecheck.tr"
        TrStr df = _tr_str_retain(input_path);
#line 2013 "src/racecheck.tr"
        if ((decl_files->len == prog->decls->len)) {
#line 2013 "src/racecheck.tr"
            TrStr _strtmp_t6360 = List_TrStr_get(decl_files, i);
            _tr_str_release(df);
            df = _strtmp_t6360;
        }
#line 2014 "src/racecheck.tr"
        bool lib = _rc_path_lib(df);
#line 2015 "src/racecheck.tr"
        __auto_type _t6361 = (*((Decl*)List_ptr_get(prog->decls, i)));
        if (_t6361.tag == Decl_DTopLevelStmt) {
            __auto_type sp = _t6361.data.DTopLevelStmt.stmt;
#line 2017 "src/racecheck.tr"
            if ((!lib)) {
#line 2019 "src/racecheck.tr"
                RcFn* tsv = _tr_obj_retain(ck->cur);
#line 2020 "src/racecheck.tr"
                RcFn* tmpf = _rc_new_fn(_tr_str_lit_len("", 0LL), df, 0LL, true);
#line 2021 "src/racecheck.tr"
                RcFn* _cltmp_t6362 = _tr_obj_retain(tmpf);
                _tr_obj_release(ck->cur, _trdrop_RcFn);
                ck->cur = _cltmp_t6362;
#line 2022 "src/racecheck.tr"
                RcCk_stmt(ck, sp);
#line 2023 "src/racecheck.tr"
                RcFn* _cltmp_t6363 = _tr_obj_retain(tsv);
                _tr_obj_release(ck->cur, _trdrop_RcFn);
                ck->cur = _cltmp_t6363;
#line 2024 "src/racecheck.tr"
                long long tk = 0LL;
#line 2025 "src/racecheck.tr"
                while ((tk < tmpf->idents->len)) {
#line 2026 "src/racecheck.tr"
                    ({ TrStr _ord_t6364 = (List_TrStr_get(tmpf->idents, tk)); List_TrStr_append(ck->top_idents, _ord_t6364); _tr_str_release(_ord_t6364); });
#line 2027 "src/racecheck.tr"
                    tk = (tk + 1LL);
                }
                _tr_obj_release(tsv, _trdrop_RcFn);
                _tr_obj_release(tmpf, _trdrop_RcFn);
            }
#line 2028 "src/racecheck.tr"
            __auto_type _t6365 = (*sp);
            if (_t6365.tag == Stmt_SLet) {
                __auto_type name = _t6365.data.SLet.name;
__auto_type is_mut = _t6365.data.SLet.is_mut;
__auto_type is_const = _t6365.data.SLet.is_const;
__auto_type ty = _t6365.data.SLet.ty;
__auto_type v = _t6365.data.SLet.val;
#line 2030 "src/racecheck.tr"
                if ((!lib)) {
#line 2030 "src/racecheck.tr"
                    RcCk_add_global(ck, name, is_mut, is_const, ty, v, df);
                }
            } else if (_t6365.tag == Stmt_SAssign) {
                __auto_type tg = _t6365.data.SAssign.target;
__auto_type v3 = _t6365.data.SAssign.val;
#line 2033 "src/racecheck.tr"
                if (((!lib) && (!_rc_nul(tg)))) {
#line 2034 "src/racecheck.tr"
                    __auto_type _t6366 = (*tg);
                    if (_t6366.tag == Expr_EIdent) {
                        __auto_type gn = _t6366.data.EIdent.name;
                        RcCk_add_global(ck, gn, false, false, (AstType**)(0LL), v3, df);
                    } else if (1) {
                        __auto_type _ = _t6366;
                        /* pass */
                    }
                }
            } else if (1) {
                __auto_type _ = _t6365;
                /* pass */
            }
        } else if (1) {
            __auto_type _ = _t6361;
            /* pass */
        }
#line 2039 "src/racecheck.tr"
        i = (i + 1LL);
        _tr_str_release(df);
    }
#line 2040 "src/racecheck.tr"
    i = 0LL;
#line 2041 "src/racecheck.tr"
    while ((i < prog->decls->len)) {
#line 2042 "src/racecheck.tr"
        TrStr df2 = _tr_str_retain(input_path);
#line 2043 "src/racecheck.tr"
        if ((decl_files->len == prog->decls->len)) {
#line 2043 "src/racecheck.tr"
            TrStr _strtmp_t6367 = List_TrStr_get(decl_files, i);
            _tr_str_release(df2);
            df2 = _strtmp_t6367;
        }
#line 2044 "src/racecheck.tr"
        bool lib2 = _rc_path_lib(df2);
#line 2045 "src/racecheck.tr"
        __auto_type _t6368 = (*((Decl*)List_ptr_get(prog->decls, i)));
        if (_t6368.tag == Decl_DFunction) {
            __auto_type f = _t6368.data.DFunction.func;
            RcCk_add_fn(ck, f, df2, lib2);
        } else if (_t6368.tag == Decl_DClass) {
            __auto_type c3 = _t6368.data.DClass.cls;
#line 2048 "src/racecheck.tr"
            long long mi = 0LL;
#line 2049 "src/racecheck.tr"
            while ((mi < c3->methods->len)) {
#line 2050 "src/racecheck.tr"
                ({ __auto_type _ord_t6369 = (((FunctionDef*)List_ptr_get(c3->methods, mi))); __auto_type _ord_t6370 = (c3->name); RcCk_add_method(ck, _ord_t6369, _ord_t6370, df2, lib2); });
#line 2051 "src/racecheck.tr"
                mi = (mi + 1LL);
            }
        } else if (_t6368.tag == Decl_DActor) {
            __auto_type c4 = _t6368.data.DActor.cls;
#line 2053 "src/racecheck.tr"
            long long mi2 = 0LL;
#line 2054 "src/racecheck.tr"
            while ((mi2 < c4->methods->len)) {
#line 2055 "src/racecheck.tr"
                ({ __auto_type _ord_t6371 = (((FunctionDef*)List_ptr_get(c4->methods, mi2))); __auto_type _ord_t6372 = (c4->name); RcCk_add_method(ck, _ord_t6371, _ord_t6372, df2, lib2); });
#line 2056 "src/racecheck.tr"
                mi2 = (mi2 + 1LL);
            }
        } else if (_t6368.tag == Decl_DExtend) {
            __auto_type tgt = _t6368.data.DExtend.target;
__auto_type methods = _t6368.data.DExtend.methods;
#line 2058 "src/racecheck.tr"
            long long mi3 = 0LL;
#line 2059 "src/racecheck.tr"
            while ((mi3 < methods->len)) {
#line 2060 "src/racecheck.tr"
                RcCk_add_method(ck, ((FunctionDef*)List_ptr_get(methods, mi3)), tgt, df2, lib2);
#line 2061 "src/racecheck.tr"
                mi3 = (mi3 + 1LL);
            }
        } else if (1) {
            __auto_type _ = _t6368;
            /* pass */
        }
#line 2063 "src/racecheck.tr"
        i = (i + 1LL);
        _tr_str_release(df2);
    }
#line 2064 "src/racecheck.tr"
    i = 0LL;
#line 2065 "src/racecheck.tr"
    while ((i < ck->fns->len)) {
#line 2066 "src/racecheck.tr"
        RcFn* f = ((RcFn*)List_ptr_get(ck->fns, i));
#line 2067 "src/racecheck.tr"
        if ((!f->is_lib)) {
#line 2068 "src/racecheck.tr"
            long long mj = 0LL;
#line 2069 "src/racecheck.tr"
            while ((mj < f->msgs->len)) {
#line 2070 "src/racecheck.tr"
                ({ TrStr _ord_t6373 = (List_TrStr_get(f->msgs, mj)); List_TrStr_append(ck->msgs, _ord_t6373); _tr_str_release(_ord_t6373); });
#line 2071 "src/racecheck.tr"
                mj = (mj + 1LL);
            }
#line 2072 "src/racecheck.tr"
            long long sj = 0LL;
#line 2073 "src/racecheck.tr"
            while ((sj < f->sites->len)) {
#line 2074 "src/racecheck.tr"
                RcCk_analyze_site(ck, f, ((RcSite*)List_ptr_get(f->sites, sj)));
#line 2075 "src/racecheck.tr"
                sj = (sj + 1LL);
            }
        }
#line 2076 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 2077 "src/racecheck.tr"
    RcCk_thread_params(ck);
#line 2078 "src/racecheck.tr"
    RcCk_check_thread_fn_args(ck);
#line 2079 "src/racecheck.tr"
    RcCk_lock_summaries(ck);
#line 2081 "src/racecheck.tr"
    long long pi = 0LL;
#line 2082 "src/racecheck.tr"
    while ((pi < ck->fns->len)) {
#line 2083 "src/racecheck.tr"
        RcFn* pf = ((RcFn*)List_ptr_get(ck->fns, pi));
#line 2084 "src/racecheck.tr"
        long long pk = 0LL;
#line 2085 "src/racecheck.tr"
        while ((pk < pf->pairs_a->len)) {
#line 2086 "src/racecheck.tr"
            long long qi = (pi + 1LL);
#line 2087 "src/racecheck.tr"
            while ((qi < ck->fns->len)) {
#line 2088 "src/racecheck.tr"
                RcFn* qf = ((RcFn*)List_ptr_get(ck->fns, qi));
#line 2089 "src/racecheck.tr"
                long long qk = 0LL;
#line 2090 "src/racecheck.tr"
                while ((qk < qf->pairs_a->len)) {
#line 2091 "src/racecheck.tr"
                    if ((((({ __auto_type _ord_t6374 = (List_TrStr_get(qf->pairs_a, qk)); __auto_type _wr = (({ TrStr _cmpa_t6375 = (_ord_t6374); TrStr _cmpb_t6376 = (List_TrStr_get(pf->pairs_b, pk)); _Bool _cmpr_t6377 = _tr_str_eqv(_cmpa_t6375, _cmpb_t6376); _tr_str_release(_cmpa_t6375); _tr_str_release(_cmpb_t6376); _cmpr_t6377; })); _wr; }) && ({ __auto_type _ord_t6378 = (List_TrStr_get(qf->pairs_b, qk)); __auto_type _wr = (({ TrStr _cmpa_t6379 = (_ord_t6378); TrStr _cmpb_t6380 = (List_TrStr_get(pf->pairs_a, pk)); _Bool _cmpr_t6381 = _tr_str_eqv(_cmpa_t6379, _cmpb_t6380); _tr_str_release(_cmpa_t6379); _tr_str_release(_cmpb_t6380); _cmpr_t6381; })); _wr; })) && (!_tr_str_starts_withv((List_TrStr_get(pf->pairs_a, pk)), (_tr_str_lit_len("@", 1LL))))) && (!_tr_str_starts_withv((List_TrStr_get(pf->pairs_b, pk)), (_tr_str_lit_len("@", 1LL)))))) {
#line 2095 "src/racecheck.tr"
                        TrStr inv_pre = _tr_str_lit_len("W|", 2LL);
#line 2096 "src/racecheck.tr"
                        if ((({ TrStr _apt_t6382 = _tr_str_retain(pf->name); __auto_type _wr = (_rc_spawned(ck, _apt_t6382)); _tr_str_release(_apt_t6382); _wr; }) && ({ TrStr _apt_t6383 = _tr_str_retain(qf->name); __auto_type _wr = (_rc_spawned(ck, _apt_t6383)); _tr_str_release(_apt_t6383); _wr; }))) {
#line 2096 "src/racecheck.tr"
                            TrStr _strtmp_t6384 = _tr_str_lit_len("", 0LL);
                            _tr_str_release(inv_pre);
                            inv_pre = _strtmp_t6384;
                        }
#line 2097 "src/racecheck.tr"
                        ({ __auto_type _ord_t6385 = (({ TrStr _tr_cl = (_tr_strx_concatv((inv_pre), (pf->file))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6386 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6385); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pf->line)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [T-9] lock-order inversion: '", 31LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6387 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6386); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (pf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' locks '", 9LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6388 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6387); TrStr _tr_cr = (List_TrStr_get(pf->pairs_a, pk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' then '", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6389 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6388); TrStr _tr_cr = (List_TrStr_get(pf->pairs_b, pk)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', but '", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t6390 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6389); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (qf->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' locks them in the opposite order: two threads running them can deadlock.\n      FIX: always acquire the mutexes in one global order.", 133LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(ck->msgs, _ord_t6390); _tr_str_release(_ord_t6390); });
                        _tr_str_release(inv_pre);
                    }
#line 2098 "src/racecheck.tr"
                    qk = (qk + 1LL);
                }
#line 2099 "src/racecheck.tr"
                qi = (qi + 1LL);
            }
#line 2100 "src/racecheck.tr"
            pk = (pk + 1LL);
        }
#line 2101 "src/racecheck.tr"
        pi = (pi + 1LL);
    }
#line 2102 "src/racecheck.tr"
    _rc_param_lock_order(ck);
#line 2103 "src/racecheck.tr"
    return ((List_TrStr*)_tr_coll_retain(ck->msgs));
}

__attribute__((hot)) TrStr _rc_site_lock(RcCk* ck, RcFn* f, RcSite* s, TrStr key, long long off) {
#line 2108 "src/racecheck.tr"
    if ((!_tr_str_starts_withv((key), (_tr_str_lit_len("@", 1LL))))) {
#line 2108 "src/racecheck.tr"
        return _tr_str_retain(key);
    }
#line 2109 "src/racecheck.tr"
    long long idx = (_tr_str_to_int(_tr_strz(_tr_str_slicev((key), 1LL, _tr_str_lenv((key))))) - off);
#line 2110 "src/racecheck.tr"
    if ((((idx < 0LL) || (idx >= s->args->len)) || _rc_nul(((Expr*)List_ptr_get(s->args, idx))))) {
#line 2110 "src/racecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 2111 "src/racecheck.tr"
    TrStr an = _rc_ident_of(((Expr*)List_ptr_get(s->args, idx)));
#line 2112 "src/racecheck.tr"
    if (_tr_str_eqv((an), (_tr_str_lit_len("", 0LL)))) {
#line 2114 "src/racecheck.tr"
        __auto_type _t6391 = (*((Expr*)List_ptr_get(s->args, idx)));
        if (_t6391.tag == Expr_EMethodCall) {
            __auto_type co = _t6391.data.EMethodCall.obj;
__auto_type cm = _t6391.data.EMethodCall.method;
__auto_type cargs = _t6391.data.EMethodCall.args;
#line 2116 "src/racecheck.tr"
            if ((_tr_str_eqv((cm), (_tr_str_lit_len("clone", 5LL))) && (cargs->len == 0LL))) {
#line 2116 "src/racecheck.tr"
                TrStr _strtmp_t6392 = _rc_ident_of(co);
                _tr_str_release(an);
                an = _strtmp_t6392;
            }
        } else if (1) {
            __auto_type _ = _t6391;
            /* pass */
        }
    }
#line 2118 "src/racecheck.tr"
    if (_tr_str_eqv((an), (_tr_str_lit_len("", 0LL)))) {
#line 2118 "src/racecheck.tr"
        _tr_str_release(an);
        return _tr_str_lit_len("", 0LL);
    }
#line 2119 "src/racecheck.tr"
    if ((_rc_has(f->locals, an) || _rc_has(f->params, an))) {
#line 2119 "src/racecheck.tr"
        TrStr _trret824 = ({ TrStr _tr_cl = (_tr_strx_concatv((f->name), (_tr_str_lit_len("::", 2LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (an)); _tr_str_release(_tr_cl); _tr_cres; });
        _tr_str_release(an);
        return _trret824;
    }
#line 2120 "src/racecheck.tr"
    TrStr _trret825 = _tr_str_retain(an);
    _tr_str_release(an);
    return _trret825;
#line 2121 "src/racecheck.tr"
    _tr_str_release(an);
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr _rc_lock_show(TrStr n) {
#line 2124 "src/racecheck.tr"
    long long i = 0LL;
#line 2125 "src/racecheck.tr"
    while (((i + 1LL) < _tr_str_lenv((n)))) {
#line 2126 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6393 = (_tr_str_slicev((n), i, (i + 2LL))); TrStr _cmpb_t6394 = (_tr_str_lit_len("::", 2LL)); _Bool _cmpr_t6395 = _tr_str_eqv(_cmpa_t6393, _cmpb_t6394); _tr_str_release(_cmpa_t6393); _cmpr_t6395; })) {
#line 2126 "src/racecheck.tr"
            return _tr_str_slicev((n), (i + 2LL), _tr_str_lenv((n)));
        }
#line 2127 "src/racecheck.tr"
        i = (i + 1LL);
    }
#line 2128 "src/racecheck.tr"
    return _tr_str_retain(n);
}

__attribute__((hot)) void _rc_param_lock_order(RcCk* ck) {
#line 2133 "src/racecheck.tr"
    List_TrStr* ea = (void*)List_TrStr_new();
#line 2134 "src/racecheck.tr"
    List_TrStr* eb = (void*)List_TrStr_new();
#line 2135 "src/racecheck.tr"
    List_bool* ep = (void*)List_bool_new();
#line 2136 "src/racecheck.tr"
    List_i64* esite = (void*)List_i64_new();
#line 2137 "src/racecheck.tr"
    List_bool* eloop = (void*)List_bool_new();
#line 2138 "src/racecheck.tr"
    List_TrStr* ewho = (void*)List_TrStr_new();
#line 2139 "src/racecheck.tr"
    List_TrStr* eloc = (void*)List_TrStr_new();
#line 2140 "src/racecheck.tr"
    long long sid = 0LL;
#line 2141 "src/racecheck.tr"
    long long fi = 0LL;
#line 2142 "src/racecheck.tr"
    while ((fi < ck->fns->len)) {
#line 2143 "src/racecheck.tr"
        RcFn* f = ((RcFn*)List_ptr_get(ck->fns, fi));
#line 2144 "src/racecheck.tr"
        if ((!f->is_lib)) {
#line 2145 "src/racecheck.tr"
            long long sj = 0LL;
#line 2146 "src/racecheck.tr"
            while ((sj < f->sites->len)) {
#line 2147 "src/racecheck.tr"
                RcSite* s = ((RcSite*)List_ptr_get(f->sites, sj));
#line 2148 "src/racecheck.tr"
                sid = (sid + 1LL);
#line 2149 "src/racecheck.tr"
                TrStr tname = _tr_str_retain(s->target);
#line 2150 "src/racecheck.tr"
                if ((!_tr_str_eqv((s->recv), (_tr_str_lit_len("", 0LL))))) {
#line 2151 "src/racecheck.tr"
                    TrStr cn = ({ TrStr _apt_t6396 = _tr_str_retain(s->recv); __auto_type _wr = (RcCk_lclass(ck, f, _apt_t6396)); _tr_str_release(_apt_t6396); _wr; });
#line 2152 "src/racecheck.tr"
                    TrStr _strtmp_t6397 = _tr_str_lit_len("", 0LL);
                    _tr_str_release(tname);
                    tname = _strtmp_t6397;
#line 2153 "src/racecheck.tr"
                    if ((!_tr_str_eqv((cn), (_tr_str_lit_len("", 0LL))))) {
#line 2153 "src/racecheck.tr"
                        TrStr _strtmp_t6398 = ({ TrStr _tr_cl = (_tr_strx_concatv((cn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (s->meth)); _tr_str_release(_tr_cl); _tr_cres; });
                        _tr_str_release(tname);
                        tname = _strtmp_t6398;
                    }
                    _tr_str_release(cn);
                }
#line 2154 "src/racecheck.tr"
                long long ti = (0LL - 1LL);
#line 2155 "src/racecheck.tr"
                if ((!_tr_str_eqv((tname), (_tr_str_lit_len("", 0LL))))) {
#line 2155 "src/racecheck.tr"
                    ti = RcCk_find_fn(ck, tname);
                }
#line 2156 "src/racecheck.tr"
                if ((ti >= 0LL)) {
#line 2157 "src/racecheck.tr"
                    RcFn* tf = ((RcFn*)List_ptr_get(ck->fns, ti));
#line 2158 "src/racecheck.tr"
                    long long off = 0LL;
#line 2159 "src/racecheck.tr"
                    if (((tf->params->len > 0LL) && ({ TrStr _cmpa_t6399 = (List_TrStr_get(tf->params, 0LL)); TrStr _cmpb_t6400 = (_tr_str_lit_len("self", 4LL)); _Bool _cmpr_t6401 = _tr_str_eqv(_cmpa_t6399, _cmpb_t6400); _tr_str_release(_cmpa_t6399); _cmpr_t6401; }))) {
#line 2159 "src/racecheck.tr"
                        off = 1LL;
                    }
#line 2160 "src/racecheck.tr"
                    long long pk = 0LL;
#line 2161 "src/racecheck.tr"
                    while ((pk < tf->pairs_a->len)) {
#line 2162 "src/racecheck.tr"
                        TrStr ka = List_TrStr_get(tf->pairs_a, pk);
#line 2163 "src/racecheck.tr"
                        TrStr kb = List_TrStr_get(tf->pairs_b, pk);
#line 2164 "src/racecheck.tr"
                        TrStr ca = _rc_site_lock(ck, f, s, ka, off);
#line 2165 "src/racecheck.tr"
                        TrStr cb = _rc_site_lock(ck, f, s, kb, off);
#line 2166 "src/racecheck.tr"
                        if ((((!_tr_str_eqv((ca), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((cb), (_tr_str_lit_len("", 0LL))))) && (!_tr_str_eqv((ca), (cb))))) {
#line 2167 "src/racecheck.tr"
                            List_TrStr_append(ea, ca);
#line 2168 "src/racecheck.tr"
                            List_TrStr_append(eb, cb);
#line 2169 "src/racecheck.tr"
                            List_bool_append(ep, (_tr_str_starts_withv((ka), (_tr_str_lit_len("@", 1LL))) || _tr_str_starts_withv((kb), (_tr_str_lit_len("@", 1LL)))));
#line 2170 "src/racecheck.tr"
                            List_i64_append(esite, sid);
#line 2171 "src/racecheck.tr"
                            List_bool_append(eloop, s->in_loop);
#line 2172 "src/racecheck.tr"
                            List_TrStr_append(ewho, tname);
#line 2173 "src/racecheck.tr"
                            ({ __auto_type _ord_t6402 = (_tr_strx_concatv((f->file), (_tr_str_lit_len(":", 1LL)))); TrStr _at_t6403 = (({ TrStr _tr_cl = (_ord_t6402); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(s->line)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(eloc, _at_t6403); _tr_str_release(_at_t6403); });
                        }
#line 2174 "src/racecheck.tr"
                        pk = (pk + 1LL);
                        _tr_str_release(ka);
                        _tr_str_release(kb);
                        _tr_str_release(ca);
                        _tr_str_release(cb);
                    }
                }
#line 2175 "src/racecheck.tr"
                sj = (sj + 1LL);
                _tr_str_release(tname);
            }
        }
#line 2176 "src/racecheck.tr"
        fi = (fi + 1LL);
    }
#line 2177 "src/racecheck.tr"
    long long i = 0LL;
#line 2178 "src/racecheck.tr"
    while ((i < ea->len)) {
#line 2179 "src/racecheck.tr"
        long long j = (i + 1LL);
#line 2180 "src/racecheck.tr"
        while ((j < ea->len)) {
#line 2181 "src/racecheck.tr"
            if (((((List_bool_get(ep, i) || List_bool_get(ep, j)) && ({ __auto_type _ord_t6404 = (List_TrStr_get(ea, i)); __auto_type _wr = (({ TrStr _cmpa_t6405 = (_ord_t6404); TrStr _cmpb_t6406 = (List_TrStr_get(eb, j)); _Bool _cmpr_t6407 = _tr_str_eqv(_cmpa_t6405, _cmpb_t6406); _tr_str_release(_cmpa_t6405); _tr_str_release(_cmpb_t6406); _cmpr_t6407; })); _wr; })) && ({ __auto_type _ord_t6408 = (List_TrStr_get(eb, i)); __auto_type _wr = (({ TrStr _cmpa_t6409 = (_ord_t6408); TrStr _cmpb_t6410 = (List_TrStr_get(ea, j)); _Bool _cmpr_t6411 = _tr_str_eqv(_cmpa_t6409, _cmpb_t6410); _tr_str_release(_cmpa_t6409); _tr_str_release(_cmpb_t6410); _cmpr_t6411; })); _wr; })) && (({ __auto_type _ord_t6412 = (List_i64_get(esite, i)); __auto_type _wr = ((_ord_t6412 != List_i64_get(esite, j))); _wr; }) || List_bool_get(eloop, i)))) {
#line 2182 "src/racecheck.tr"
                ({ __auto_type _ord_t6413 = (({ TrStr _tr_cl = (List_TrStr_get(eloc, i)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [T-9] lock-order inversion: the thread spawned here runs '", 60LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6415 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6413); TrStr _tr_cr = (List_TrStr_get(ewho, i)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which locks '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t6414 = (List_TrStr_get(ea, i)); __auto_type _ord_t6417 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6415); TrStr _tr_cr = (_rc_lock_show(_at_t6414)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' then '", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t6416 = (List_TrStr_get(eb, i)); __auto_type _ord_t6418 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6417); TrStr _tr_cr = (_rc_lock_show(_at_t6416)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', while the thread spawned at ", 31LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6419 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6418); TrStr _tr_cr = (List_TrStr_get(eloc, j)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" (running '", 11LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6420 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6419); TrStr _tr_cr = (List_TrStr_get(ewho, j)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("') locks them in the opposite order: the two threads can deadlock.\n      FIX: always acquire the mutexes in one global order (pass them to every thread in the same order, or order them inside '", 193LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t6421 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6420); TrStr _tr_cr = (List_TrStr_get(ewho, i)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("').", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(ck->msgs, _ord_t6421); _tr_str_release(_at_t6414); _tr_str_release(_at_t6416); _tr_str_release(_ord_t6421); });
            }
#line 2183 "src/racecheck.tr"
            j = (j + 1LL);
        }
#line 2184 "src/racecheck.tr"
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
#line 2477 "src/racecheck.tr"
    TxCk* tx = ((TxCk*)_tr_obj_alloc(sizeof(TxCk)));
#line 2478 "src/racecheck.tr"
    { void* _cfn_t6423 = (void*)(_tr_dict_new(8LL)); void* _cfo_t6423 = (void*)(tx->out); tx->out = (TrMap*)_cfn_t6423; _tr_ar_coll(_cfo_t6423, ({ static const _TrDropDesc _tdd_t6422 = {_TR_DK_DICT, 0, 0}; &_tdd_t6422; })); }
#line 2479 "src/racecheck.tr"
    { void* _cfn_t6425 = (void*)(_tr_dict_new(8LL)); void* _cfo_t6425 = (void*)(tx->disc); tx->disc = (TrMap*)_cfn_t6425; _tr_ar_coll(_cfo_t6425, ({ static const _TrDropDesc _tdd_t6424 = {_TR_DK_DICT, 0, 0}; &_tdd_t6424; })); }
#line 2480 "src/racecheck.tr"
    { void* _cfn_t6428 = (void*)((void*)List_ptr_new()); void* _cfo_t6428 = (void*)(tx->vars); tx->vars = (List_ptr*)_cfn_t6428; _tr_ar_coll(_cfo_t6428, ({ static const _TrDropDesc _tdd_t6426 = {_TR_DK_OBJ, 0, _trdrop_TxVar}; static const _TrDropDesc _tdd_t6427 = {_TR_DK_LIST_PTR, &_tdd_t6426, 0}; &_tdd_t6427; })); }
#line 2481 "src/racecheck.tr"
    long long i = 0LL;
#line 2482 "src/racecheck.tr"
    while ((i < prog->decls->len)) {
#line 2483 "src/racecheck.tr"
        TrStr df = _tr_str_retain(input_path);
#line 2484 "src/racecheck.tr"
        if ((decl_files->len == prog->decls->len)) {
#line 2484 "src/racecheck.tr"
            TrStr _strtmp_t6429 = List_TrStr_get(decl_files, i);
            _tr_str_release(df);
            df = _strtmp_t6429;
        }
#line 2485 "src/racecheck.tr"
        if ((!_rc_path_lib(df))) {
#line 2486 "src/racecheck.tr"
            TrStr _sfo_t6430 = tx->file;
            tx->file = _tr_str_retain(df);
            _tr_str_release(_sfo_t6430);
#line 2487 "src/racecheck.tr"
            __auto_type _t6431 = (*((Decl*)List_ptr_get(prog->decls, i)));
            if (_t6431.tag == Decl_DFunction) {
                __auto_type f = _t6431.data.DFunction.func;
                TxCk_func(tx, f);
            } else if (_t6431.tag == Decl_DClass) {
                __auto_type c = _t6431.data.DClass.cls;
#line 2490 "src/racecheck.tr"
                long long mi = 0LL;
#line 2491 "src/racecheck.tr"
                while ((mi < c->methods->len)) {
#line 2492 "src/racecheck.tr"
                    TxCk_func(tx, ((FunctionDef*)List_ptr_get(c->methods, mi)));
#line 2493 "src/racecheck.tr"
                    mi = (mi + 1LL);
                }
            } else if (_t6431.tag == Decl_DExtend) {
                __auto_type methods = _t6431.data.DExtend.methods;
#line 2495 "src/racecheck.tr"
                long long mi2 = 0LL;
#line 2496 "src/racecheck.tr"
                while ((mi2 < methods->len)) {
#line 2497 "src/racecheck.tr"
                    TxCk_func(tx, ((FunctionDef*)List_ptr_get(methods, mi2)));
#line 2498 "src/racecheck.tr"
                    mi2 = (mi2 + 1LL);
                }
            } else if (1) {
                __auto_type _ = _t6431;
                /* pass */
            }
        }
#line 2500 "src/racecheck.tr"
        i = (i + 1LL);
        _tr_str_release(df);
    }
#line 2501 "src/racecheck.tr"
    if (disc) {
#line 2501 "src/racecheck.tr"
        return ((TrMap*)_tr_coll_retain(tx->disc));
    }
#line 2502 "src/racecheck.tr"
    return ((TrMap*)_tr_coll_retain(tx->out));
}

__attribute__((hot)) TrMap* post_ctor_field_writes(Program* prog, List_TrStr* decl_files, TrStr input_path) {
#line 2510 "src/racecheck.tr"
    TrMap* out = _tr_dict_new(8LL);
#line 2512 "src/racecheck.tr"
    TrMap* rt = _tr_dict_new(64LL);
#line 2513 "src/racecheck.tr"
    long long ri = 0LL;
#line 2514 "src/racecheck.tr"
    while ((ri < prog->decls->len)) {
#line 2515 "src/racecheck.tr"
        __auto_type _t6432 = (*((Decl*)List_ptr_get(prog->decls, ri)));
        if (_t6432.tag == Decl_DFunction) {
            __auto_type rf = _t6432.data.DFunction.func;
            ({ TrStr _apt_t6433 = _tr_str_retain(rf->name); _pcw_rt(rt, _apt_t6433, rf); _tr_str_release(_apt_t6433); });
        } else if (_t6432.tag == Decl_DClass) {
            __auto_type rc = _t6432.data.DClass.cls;
#line 2518 "src/racecheck.tr"
            long long rmi = 0LL;
#line 2519 "src/racecheck.tr"
            while ((rmi < rc->methods->len)) {
#line 2520 "src/racecheck.tr"
                ({ __auto_type _ord_t6434 = (_tr_strx_concatv((rc->name), (_tr_str_lit_len(".", 1LL)))); TrStr _at_t6435 = (({ TrStr _tr_cl = (_ord_t6434); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (((FunctionDef*)List_ptr_get(rc->methods, rmi))->name)); _tr_str_release(_tr_cl); _tr_cres; })); _pcw_rt(rt, _at_t6435, ((FunctionDef*)List_ptr_get(rc->methods, rmi))); _tr_str_release(_at_t6435); });
#line 2521 "src/racecheck.tr"
                rmi = (rmi + 1LL);
            }
        } else if (_t6432.tag == Decl_DExtend) {
            __auto_type rtg = _t6432.data.DExtend.target;
__auto_type rms = _t6432.data.DExtend.methods;
#line 2523 "src/racecheck.tr"
            long long rmi2 = 0LL;
#line 2524 "src/racecheck.tr"
            while ((rmi2 < rms->len)) {
#line 2525 "src/racecheck.tr"
                ({ TrStr _at_t6436 = (({ TrStr _tr_cl = (_tr_strx_concatv((rtg), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (((FunctionDef*)List_ptr_get(rms, rmi2))->name)); _tr_str_release(_tr_cl); _tr_cres; })); _pcw_rt(rt, _at_t6436, ((FunctionDef*)List_ptr_get(rms, rmi2))); _tr_str_release(_at_t6436); });
#line 2526 "src/racecheck.tr"
                rmi2 = (rmi2 + 1LL);
            }
        } else if (1) {
            __auto_type _ = _t6432;
            /* pass */
        }
#line 2528 "src/racecheck.tr"
        ri = (ri + 1LL);
    }
#line 2529 "src/racecheck.tr"
    long long i = 0LL;
#line 2530 "src/racecheck.tr"
    while ((i < prog->decls->len)) {
#line 2531 "src/racecheck.tr"
        TrStr df = _tr_str_retain(input_path);
#line 2532 "src/racecheck.tr"
        if ((decl_files->len == prog->decls->len)) {
#line 2532 "src/racecheck.tr"
            TrStr _strtmp_t6437 = List_TrStr_get(decl_files, i);
            _tr_str_release(df);
            df = _strtmp_t6437;
        }
#line 2533 "src/racecheck.tr"
        if ((!_rc_path_lib(df))) {
#line 2534 "src/racecheck.tr"
            __auto_type _t6438 = (*((Decl*)List_ptr_get(prog->decls, i)));
            if (_t6438.tag == Decl_DFunction) {
                __auto_type f = _t6438.data.DFunction.func;
                _pcw_fn(f, _tr_str_lit_len("", 0LL), out, rt);
            } else if (_t6438.tag == Decl_DClass) {
                __auto_type c = _t6438.data.DClass.cls;
#line 2537 "src/racecheck.tr"
                long long mi = 0LL;
#line 2538 "src/racecheck.tr"
                while ((mi < c->methods->len)) {
#line 2539 "src/racecheck.tr"
                    ({ __auto_type _ord_t6440 = (((FunctionDef*)List_ptr_get(c->methods, mi))); TrStr _apt_t6439 = _tr_str_retain(c->name); _pcw_fn(_ord_t6440, _apt_t6439, out, rt); _tr_str_release(_apt_t6439); });
#line 2540 "src/racecheck.tr"
                    mi = (mi + 1LL);
                }
            } else if (_t6438.tag == Decl_DExtend) {
                __auto_type tg = _t6438.data.DExtend.target;
__auto_type methods = _t6438.data.DExtend.methods;
#line 2542 "src/racecheck.tr"
                long long mi2 = 0LL;
#line 2543 "src/racecheck.tr"
                while ((mi2 < methods->len)) {
#line 2544 "src/racecheck.tr"
                    _pcw_fn(((FunctionDef*)List_ptr_get(methods, mi2)), tg, out, rt);
#line 2545 "src/racecheck.tr"
                    mi2 = (mi2 + 1LL);
                }
            } else if (1) {
                __auto_type _ = _t6438;
                /* pass */
            }
        }
#line 2547 "src/racecheck.tr"
        i = (i + 1LL);
        _tr_str_release(df);
    }
#line 2548 "src/racecheck.tr"
    Dict_free_strval(rt);
    return out;
}

__attribute__((hot)) void _pcw_rt(TrMap* rt, TrStr key, FunctionDef* f) {
#line 2551 "src/racecheck.tr"
    if ((((unsigned long long)(f->ret_ty)) == ((unsigned long long)(0LL)))) {
#line 2551 "src/racecheck.tr"
        return;
    }
#line 2552 "src/racecheck.tr"
    TrStr tn = _tr_str_retain((*f->ret_ty)->name);
#line 2553 "src/racecheck.tr"
    if ((((_tr_str_eqv((tn), (_tr_str_lit_len("Shared", 6LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("Weak", 4LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Option", 6LL)))) && ((*f->ret_ty)->args->len > 0LL))) {
#line 2553 "src/racecheck.tr"
        TrStr _strtmp_t6441 = _tr_str_retain((*((AstType**)List_ptr_get((*f->ret_ty)->args, 0LL)))->name);
        _tr_str_release(tn);
        tn = _strtmp_t6441;
    }
#line 2554 "src/racecheck.tr"
    if (((!_tr_str_eqv((tn), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((tn), (_tr_str_lit_len("void", 4LL)))))) {
#line 2554 "src/racecheck.tr"
        _tr_dict_set_str(rt, _tr_strz(key), _tr_str_box(_tr_str_retain(tn)));
    }
    _tr_str_release(tn);
}

__attribute__((hot)) void _pcw_fn(FunctionDef* f, TrStr cls, TrMap* out, TrMap* rt) {
#line 2559 "src/racecheck.tr"
    List_TrStr* fresh = (void*)List_TrStr_new();
#line 2560 "src/racecheck.tr"
    List_TrStr* vn = (void*)List_TrStr_new();
#line 2561 "src/racecheck.tr"
    List_TrStr* vt = (void*)List_TrStr_new();
#line 2562 "src/racecheck.tr"
    if ((!_tr_str_eqv((cls), (_tr_str_lit_len("", 0LL))))) {
#line 2563 "src/racecheck.tr"
        List_TrStr_append(vn, _tr_str_lit_len("self", 4LL));
#line 2564 "src/racecheck.tr"
        List_TrStr_append(vt, cls);
    }
#line 2565 "src/racecheck.tr"
    long long pi = 0LL;
#line 2566 "src/racecheck.tr"
    while ((pi < f->params->len)) {
#line 2567 "src/racecheck.tr"
        Param* pr = ((Param*)List_ptr_get(f->params, pi));
#line 2568 "src/racecheck.tr"
        if ((((unsigned long long)(pr->ty)) != ((unsigned long long)(0LL)))) {
#line 2569 "src/racecheck.tr"
            TrStr ptn = _tr_str_retain((*pr->ty)->name);
#line 2570 "src/racecheck.tr"
            if (((_tr_str_eqv((ptn), (_tr_str_lit_len("Shared", 6LL))) || _tr_str_eqv((ptn), (_tr_str_lit_len("Weak", 4LL)))) && ((*pr->ty)->args->len > 0LL))) {
#line 2570 "src/racecheck.tr"
                TrStr _strtmp_t6442 = _tr_str_retain((*((AstType**)List_ptr_get((*pr->ty)->args, 0LL)))->name);
                _tr_str_release(ptn);
                ptn = _strtmp_t6442;
            }
#line 2571 "src/racecheck.tr"
            ({ TrStr _apt_t6443 = _tr_str_retain(pr->name); List_TrStr_append(vn, _apt_t6443); _tr_str_release(_apt_t6443); });
#line 2572 "src/racecheck.tr"
            List_TrStr_append(vt, ptn);
            _tr_str_release(ptn);
        }
#line 2573 "src/racecheck.tr"
        pi = (pi + 1LL);
    }
#line 2574 "src/racecheck.tr"
    bool ctor = ((_tr_str_eqv((f->name), (_tr_str_lit_len("__init__", 8LL))) || _tr_str_eqv((f->name), (_tr_str_lit_len("init", 4LL)))) || _tr_str_eqv((f->name), (_tr_str_lit_len("new", 3LL))));
#line 2575 "src/racecheck.tr"
    _pcw_block(f->body, fresh, vn, vt, ctor, out, rt);
    List_TrStr_free(fresh);
    List_TrStr_free(vn);
}

__attribute__((hot)) TrStr _pcw_cls(List_TrStr* vn, List_TrStr* vt, TrStr n) {
#line 2578 "src/racecheck.tr"
    long long i = (vn->len - 1LL);
#line 2579 "src/racecheck.tr"
    while ((i >= 0LL)) {
#line 2580 "src/racecheck.tr"
        if (({ TrStr _cmpa_t6444 = (List_TrStr_get(vn, i)); TrStr _cmpb_t6445 = (n); _Bool _cmpr_t6446 = _tr_str_eqv(_cmpa_t6444, _cmpb_t6445); _tr_str_release(_cmpa_t6444); _cmpr_t6446; })) {
#line 2580 "src/racecheck.tr"
            return List_TrStr_get(vt, i);
        }
#line 2581 "src/racecheck.tr"
        i = (i - 1LL);
    }
#line 2582 "src/racecheck.tr"
    return _tr_str_lit_len("?", 1LL);
}

__attribute__((hot)) void _pcw_bind(TrStr n, Expr* v, List_TrStr* fresh, List_TrStr* vn, List_TrStr* vt, TrMap* rt) {
#line 2585 "src/racecheck.tr"
    if (_rc_nul(v)) {
#line 2585 "src/racecheck.tr"
        return;
    }
#line 2586 "src/racecheck.tr"
    __auto_type _t6447 = (*v);
    if (_t6447.tag == Expr_ECall) {
        __auto_type c = _t6447.data.ECall.callee;
#line 2588 "src/racecheck.tr"
        List_TrStr_append(fresh, n);
#line 2589 "src/racecheck.tr"
        TrStr cn = _rc_root(c);
#line 2590 "src/racecheck.tr"
        List_TrStr_append(vn, n);
#line 2592 "src/racecheck.tr"
        if (_tr_dict_contains(rt, _tr_strz(cn))) {
#line 2592 "src/racecheck.tr"
            ({ TrStr _at_t6448 = (_tr_str_retain(_tr_str_unbox(_tr_dict_get(rt, _tr_strz(cn))))); List_TrStr_append(vt, _at_t6448); _tr_str_release(_at_t6448); });
        } else {
#line 2593 "src/racecheck.tr"
            List_TrStr_append(vt, cn);
        }
        _tr_str_release(cn);
    } else if (_t6447.tag == Expr_EMethodCall) {
        __auto_type o = _t6447.data.EMethodCall.obj;
__auto_type m = _t6447.data.EMethodCall.method;
#line 2596 "src/racecheck.tr"
        TrStr rr = _rc_root(o);
#line 2597 "src/racecheck.tr"
        TrStr cls = _tr_str_lit_len("", 0LL);
#line 2598 "src/racecheck.tr"
        if (({ TrStr _dkt_t6449 = (({ TrStr _tr_cl = (_tr_strx_concatv((rr), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (m)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_dict_contains(rt, _tr_strz(_dkt_t6449))); _tr_str_release(_dkt_t6449); _wr; })) {
#line 2598 "src/racecheck.tr"
            TrStr _strtmp_t6451 = ({ TrStr _dkt_t6450 = (({ TrStr _tr_cl = (_tr_strx_concatv((rr), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (m)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_str_retain(_tr_str_unbox(_tr_dict_get(rt, _tr_strz(_dkt_t6450))))); _tr_str_release(_dkt_t6450); _wr; });
            _tr_str_release(cls);
            cls = _strtmp_t6451;
        } else {
#line 2600 "src/racecheck.tr"
            TrStr oc = _pcw_cls(vn, vt, rr);
#line 2601 "src/racecheck.tr"
            if (((!_tr_str_eqv((oc), (_tr_str_lit_len("?", 1LL)))) && ({ TrStr _dkt_t6452 = (({ TrStr _tr_cl = (_tr_strx_concatv((oc), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (m)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_dict_contains(rt, _tr_strz(_dkt_t6452))); _tr_str_release(_dkt_t6452); _wr; }))) {
#line 2601 "src/racecheck.tr"
                TrStr _strtmp_t6454 = ({ TrStr _dkt_t6453 = (({ TrStr _tr_cl = (_tr_strx_concatv((oc), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (m)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_str_retain(_tr_str_unbox(_tr_dict_get(rt, _tr_strz(_dkt_t6453))))); _tr_str_release(_dkt_t6453); _wr; });
                _tr_str_release(cls);
                cls = _strtmp_t6454;
            }
            _tr_str_release(oc);
        }
#line 2602 "src/racecheck.tr"
        if ((!_tr_str_eqv((cls), (_tr_str_lit_len("", 0LL))))) {
#line 2603 "src/racecheck.tr"
            List_TrStr_append(vn, n);
#line 2604 "src/racecheck.tr"
            List_TrStr_append(vt, cls);
        }
        _tr_str_release(rr);
        _tr_str_release(cls);
    } else if (1) {
        __auto_type _ = _t6447;
        /* pass */
    }
}

__attribute__((hot)) void _pcw_block(Block* b, List_TrStr* fresh, List_TrStr* vn, List_TrStr* vt, bool ctor, TrMap* out, TrMap* rt) {
#line 2608 "src/racecheck.tr"
    long long i = 0LL;
#line 2609 "src/racecheck.tr"
    while ((i < b->stmts->len)) {
#line 2610 "src/racecheck.tr"
        _pcw_stmt(((Stmt*)List_ptr_get(b->stmts, i)), fresh, vn, vt, ctor, out, rt);
#line 2611 "src/racecheck.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void _pcw_pblock(Block** pb, List_TrStr* fresh, List_TrStr* vn, List_TrStr* vt, bool ctor, TrMap* out, TrMap* rt) {
#line 2614 "src/racecheck.tr"
    if ((((unsigned long long)(pb)) == ((unsigned long long)(0LL)))) {
#line 2614 "src/racecheck.tr"
        return;
    }
#line 2615 "src/racecheck.tr"
    _pcw_block((*pb), fresh, vn, vt, ctor, out, rt);
}

__attribute__((hot)) void _pcw_stmt(Stmt* sp, List_TrStr* fresh, List_TrStr* vn, List_TrStr* vt, bool ctor, TrMap* out, TrMap* rt) {
#line 2618 "src/racecheck.tr"
    if ((((unsigned long long)(sp)) == ((unsigned long long)(0LL)))) {
#line 2618 "src/racecheck.tr"
        return;
    }
#line 2619 "src/racecheck.tr"
    __auto_type _t6455 = (*sp);
    if (_t6455.tag == Stmt_SLet) {
        __auto_type name = _t6455.data.SLet.name;
__auto_type ty = _t6455.data.SLet.ty;
__auto_type v = _t6455.data.SLet.val;
#line 2621 "src/racecheck.tr"
        _pcw_bind(name, v, fresh, vn, vt, rt);
#line 2622 "src/racecheck.tr"
        if ((((unsigned long long)(ty)) != ((unsigned long long)(0LL)))) {
#line 2623 "src/racecheck.tr"
            List_TrStr_append(vn, name);
#line 2624 "src/racecheck.tr"
            ({ TrStr _apt_t6456 = _tr_str_retain((*ty)->name); List_TrStr_append(vt, _apt_t6456); _tr_str_release(_apt_t6456); });
        }
    } else if (_t6455.tag == Stmt_SAssign) {
        __auto_type t = _t6455.data.SAssign.target;
__auto_type v = _t6455.data.SAssign.val;
#line 2626 "src/racecheck.tr"
        if ((!_rc_nul(t))) {
#line 2627 "src/racecheck.tr"
            __auto_type _t6457 = (*t);
            if (_t6457.tag == Expr_EPropAccess) {
                __auto_type o = _t6457.data.EPropAccess.obj;
__auto_type prop = _t6457.data.EPropAccess.prop;
#line 2629 "src/racecheck.tr"
                TrStr root = _tr_str_lit_len("", 0LL);
#line 2630 "src/racecheck.tr"
                if ((!_rc_nul(o))) {
#line 2631 "src/racecheck.tr"
                    __auto_type _t6458 = (*o);
                    if (_t6458.tag == Expr_EIdent) {
                        __auto_type rn = _t6458.data.EIdent.name;
                        TrStr _strtmp_t6459 = _tr_str_retain(rn);
                        _tr_str_release(root);
                        root = _strtmp_t6459;
                    } else if (1) {
                        __auto_type _ = _t6458;
                        /* pass */
                    }
                }
#line 2634 "src/racecheck.tr"
                if ((!((_tr_str_eqv((root), (_tr_str_lit_len("self", 4LL))) && ctor) || (((!_tr_str_eqv((root), (_tr_str_lit_len("self", 4LL)))) && (!_tr_str_eqv((root), (_tr_str_lit_len("", 0LL))))) && _rc_has(fresh, root))))) {
#line 2635 "src/racecheck.tr"
                    TrStr rc = _tr_str_lit_len("?", 1LL);
#line 2636 "src/racecheck.tr"
                    if ((!_tr_str_eqv((root), (_tr_str_lit_len("", 0LL))))) {
#line 2636 "src/racecheck.tr"
                        TrStr _strtmp_t6460 = _pcw_cls(vn, vt, root);
                        _tr_str_release(rc);
                        rc = _strtmp_t6460;
                    }
#line 2637 "src/racecheck.tr"
                    if (_tr_str_eqv((rc), (_tr_str_lit_len("", 0LL)))) {
#line 2637 "src/racecheck.tr"
                        TrStr _strtmp_t6461 = _tr_str_lit_len("?", 1LL);
                        _tr_str_release(rc);
                        rc = _strtmp_t6461;
                    }
#line 2638 "src/racecheck.tr"
                    ({ TrStr _dkt_t6462 = (({ TrStr _tr_cl = (_tr_strx_concatv((rc), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (prop)); _tr_str_release(_tr_cl); _tr_cres; })); _tr_dict_set(out, _tr_strz(_dkt_t6462), true); _tr_str_release(_dkt_t6462); });
                    _tr_str_release(rc);
                }
                _tr_str_release(root);
            } else if (_t6457.tag == Expr_EIdent) {
                __auto_type bn = _t6457.data.EIdent.name;
                _pcw_bind(bn, v, fresh, vn, vt, rt);
            } else if (1) {
                __auto_type _ = _t6457;
                /* pass */
            }
        }
    } else if (_t6455.tag == Stmt_SUnsafe) {
        __auto_type b = _t6455.data.SUnsafe.body;
        _pcw_block(b, fresh, vn, vt, ctor, out, rt);
    } else if (_t6455.tag == Stmt_SIf) {
        __auto_type tb = _t6455.data.SIf.then_b;
__auto_type elifs = _t6455.data.SIf.elifs;
__auto_type eb = _t6455.data.SIf.else_b;
#line 2643 "src/racecheck.tr"
        _pcw_block(tb, fresh, vn, vt, ctor, out, rt);
#line 2644 "src/racecheck.tr"
        long long ei = 0LL;
#line 2645 "src/racecheck.tr"
        while ((ei < elifs->len)) {
#line 2646 "src/racecheck.tr"
            _pcw_pblock(((ElifClause*)List_ptr_get(elifs, ei))->body, fresh, vn, vt, ctor, out, rt);
#line 2647 "src/racecheck.tr"
            ei = (ei + 1LL);
        }
#line 2648 "src/racecheck.tr"
        _pcw_block(eb, fresh, vn, vt, ctor, out, rt);
    } else if (_t6455.tag == Stmt_SWhile) {
        __auto_type b = _t6455.data.SWhile.body;
        _pcw_block(b, fresh, vn, vt, ctor, out, rt);
    } else if (_t6455.tag == Stmt_SFor) {
        __auto_type b = _t6455.data.SFor.body;
        _pcw_block(b, fresh, vn, vt, ctor, out, rt);
    } else if (_t6455.tag == Stmt_SForUnpack) {
        __auto_type b = _t6455.data.SForUnpack.body;
        _pcw_block(b, fresh, vn, vt, ctor, out, rt);
    } else if (_t6455.tag == Stmt_SMatch) {
        __auto_type arms = _t6455.data.SMatch.arms;
#line 2653 "src/racecheck.tr"
        long long ai = 0LL;
#line 2654 "src/racecheck.tr"
        while ((ai < arms->len)) {
#line 2655 "src/racecheck.tr"
            _pcw_pblock(((MatchArm*)List_ptr_get(arms, ai))->body, fresh, vn, vt, ctor, out, rt);
#line 2656 "src/racecheck.tr"
            ai = (ai + 1LL);
        }
    } else if (_t6455.tag == Stmt_STry) {
        __auto_type tb = _t6455.data.STry.try_body;
__auto_type catches = _t6455.data.STry.catches;
__auto_type fb = _t6455.data.STry.finally_b;
#line 2658 "src/racecheck.tr"
        _pcw_block(tb, fresh, vn, vt, ctor, out, rt);
#line 2659 "src/racecheck.tr"
        long long ci = 0LL;
#line 2660 "src/racecheck.tr"
        while ((ci < catches->len)) {
#line 2661 "src/racecheck.tr"
            _pcw_pblock((*((CatchClause**)List_ptr_get(catches, ci)))->body, fresh, vn, vt, ctor, out, rt);
#line 2662 "src/racecheck.tr"
            ci = (ci + 1LL);
        }
#line 2663 "src/racecheck.tr"
        _pcw_block(fb, fresh, vn, vt, ctor, out, rt);
    } else if (_t6455.tag == Stmt_SWith) {
        __auto_type b = _t6455.data.SWith.body;
        _pcw_block(b, fresh, vn, vt, ctor, out, rt);
    } else if (_t6455.tag == Stmt_STaskGroup) {
        __auto_type b = _t6455.data.STaskGroup.body;
        _pcw_block(b, fresh, vn, vt, ctor, out, rt);
    } else if (1) {
        __auto_type _ = _t6455;
        /* pass */
    }
}

