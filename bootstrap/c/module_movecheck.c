#include "tauraro_types.h"

bool mv_has(List_TrStr* v, TrStr s);
void mv_add(List_TrStr* v, TrStr s);
List_TrStr* mv_without(List_TrStr* v, TrStr s);
List_TrStr* mv_inter(List_TrStr* a, List_TrStr* b);
void mv_assign_from(MvState* into, MvState* o);
void mv_merge(MvState* into, MvState* o);
bool mv_null(HirExpr* e);
bool mv_scalar(TrStr n);
bool mv_is_move(MvCtx* cx, AstType* t);
bool mv_tracked(MvCtx* cx, TrStr nm);
void mv_use(MvCtx* cx, TrStr nm, MvState* st);
void mv_reinit_name_quiet(MvState* st, TrStr nm);
void mv_mark(MvCtx* cx, TrStr nm, MvState* st);
void mv_reinit(MvCtx* cx, TrStr nm, MvState* st);
void mv_declare(MvCtx* cx, TrStr nm, MvState* st);
void mv_idents(HirExpr* e, List_TrStr* out);
TrStr mv_strip(TrStr n);
List_i64* mv_all_mask(long long n, long long v);
List_i64* mv_sig_mask(MvCtx* cx, TrStr key, long long n, bool skip_self);
bool mv_coll_type(TrStr t);
bool mv_store_method(TrStr m);
bool mv_ctor_type(TrStr t);
TrStr mv_callee_name(HirExpr* c);
TrStr mv_static_base(MvCtx* cx, HirExpr* o);
List_i64* mv_mask_static(MvCtx* cx, TrStr tn, TrStr v, long long n);
List_i64* mv_mask_method(MvCtx* cx, TrStr rt, TrStr m, long long n);
void mv_block(MvCtx* cx, HirBlock* b, MvState* st);
void mv_exprs(MvCtx* cx, List_ptr* v, MvState* st);
void mv_branchy_block(MvCtx* cx, HirBlock* b, MvState* st);
void mv_consume_caps(MvCtx* cx, List_TrStr* caps, MvState* st);
List_TrStr* mv_closure_caps(MvCtx* cx, List_ptr* caps);
void mv_consume(MvCtx* cx, HirExpr* e, MvState* st, long long mode);
void mv_args(MvCtx* cx, List_ptr* args, List_i64* mask, MvState* st, TrStr cname);
void mv_items(MvCtx* cx, List_ptr* items, MvState* st);
void mv_expr(MvCtx* cx, HirExpr* e, MvState* st);
void mv_pat_names(Pattern p, List_TrStr* out);
void mv_pat(MvCtx* cx, Pattern p, MvState* st);
void mv_exit_loop_ctx(MvCtx* cx, MvState* brk_out, MvState* cnt_out);
void mv_loop(MvCtx* cx, MvState* st, HirExpr* cond, List_TrStr* lvs, HirBlock* body, bool always);
void mv_bind_rhs(MvCtx* cx, HirExpr* val, MvState* st);
void mv_note_closure(MvCtx* cx, TrStr nm, HirExpr* val);
void mv_stmt(MvCtx* cx, HirStmt* sp, MvState* st);
List_TrStr* mv_run_fn(MvCtx* cx, HirFunction* hf);
void mv_add_sig(MvCtx* cx, HirFunction* f, TrStr key, List_TrStr* cgens);

__attribute__((malloc,returns_nonnull,hot)) MvState* MvState_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 38 "src/movecheck.tr"
    MvState* s = ((MvState*)_tr_obj_alloc(sizeof(MvState)));
#line 39 "src/movecheck.tr"
    { void* _cfn_t2339 = (void*)((void*)List_TrStr_new()); void* _cfo_t2339 = (void*)(s->any); s->any = (List_TrStr*)_cfn_t2339; _tr_ar_coll(_cfo_t2339, ({ static const _TrDropDesc _tdd_t2338 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2338; })); }
#line 40 "src/movecheck.tr"
    { void* _cfn_t2341 = (void*)((void*)List_TrStr_new()); void* _cfo_t2341 = (void*)(s->all); s->all = (List_TrStr*)_cfn_t2341; _tr_ar_coll(_cfo_t2341, ({ static const _TrDropDesc _tdd_t2340 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2340; })); }
#line 41 "src/movecheck.tr"
    { void* _cfn_t2343 = (void*)((void*)List_TrStr_new()); void* _cfo_t2343 = (void*)(s->lp); s->lp = (List_TrStr*)_cfn_t2343; _tr_ar_coll(_cfo_t2343, ({ static const _TrDropDesc _tdd_t2342 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2342; })); }
#line 42 "src/movecheck.tr"
    s->dead = false;
#line 43 "src/movecheck.tr"
    return s;
}

__attribute__((hot)) MvState* MvState_copy(MvState* self) {
#line 46 "src/movecheck.tr"
    MvState* s = MvState_init();
#line 47 "src/movecheck.tr"
    long long i = 0LL;
#line 48 "src/movecheck.tr"
    while ((i < self->any->len)) {
#line 49 "src/movecheck.tr"
        ({ TrStr _ord_t2344 = (List_TrStr_get(self->any, i)); List_TrStr_append(s->any, _ord_t2344); _tr_str_release(_ord_t2344); });
#line 50 "src/movecheck.tr"
        i = (i + 1LL);
    }
#line 51 "src/movecheck.tr"
    i = 0LL;
#line 52 "src/movecheck.tr"
    while ((i < self->all->len)) {
#line 53 "src/movecheck.tr"
        ({ TrStr _ord_t2345 = (List_TrStr_get(self->all, i)); List_TrStr_append(s->all, _ord_t2345); _tr_str_release(_ord_t2345); });
#line 54 "src/movecheck.tr"
        i = (i + 1LL);
    }
#line 55 "src/movecheck.tr"
    i = 0LL;
#line 56 "src/movecheck.tr"
    while ((i < self->lp->len)) {
#line 57 "src/movecheck.tr"
        ({ TrStr _ord_t2346 = (List_TrStr_get(self->lp, i)); List_TrStr_append(s->lp, _ord_t2346); _tr_str_release(_ord_t2346); });
#line 58 "src/movecheck.tr"
        i = (i + 1LL);
    }
#line 59 "src/movecheck.tr"
    s->dead = self->dead;
#line 60 "src/movecheck.tr"
    return s;
}

__attribute__((malloc,returns_nonnull,hot)) MvCtx* MvCtx_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 138 "src/movecheck.tr"
    MvCtx* c = ((MvCtx*)_tr_obj_alloc(sizeof(MvCtx)));
#line 139 "src/movecheck.tr"
    { void* _cfn_t2348 = (void*)((void*)List_TrStr_new()); void* _cfo_t2348 = (void*)(c->errs); c->errs = (List_TrStr*)_cfn_t2348; _tr_ar_coll(_cfo_t2348, ({ static const _TrDropDesc _tdd_t2347 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2347; })); }
#line 140 "src/movecheck.tr"
    c->line = 0LL;
#line 141 "src/movecheck.tr"
    TrStr _sfo_t2349 = c->fn_name;
    c->fn_name = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t2349);
#line 142 "src/movecheck.tr"
    { void* _cfn_t2351 = (void*)(_tr_dict_new(8LL)); void* _cfo_t2351 = (void*)(c->mv); c->mv = (TrMap*)_cfn_t2351; _tr_ar_coll(_cfo_t2351, ({ static const _TrDropDesc _tdd_t2350 = {_TR_DK_DICT, 0, 0}; &_tdd_t2350; })); }
#line 143 "src/movecheck.tr"
    { void* _cfn_t2353 = (void*)(_tr_dict_new(8LL)); void* _cfo_t2353 = (void*)(c->old); c->old = (TrMap*)_cfn_t2353; _tr_ar_coll(_cfo_t2353, ({ static const _TrDropDesc _tdd_t2352 = {_TR_DK_DICT, 0, 0}; &_tdd_t2352; })); }
#line 144 "src/movecheck.tr"
    { void* _cfn_t2356 = (void*)(_tr_dict_new(8LL)); void* _cfo_t2356 = (void*)(c->sigs); c->sigs = (TrMap*)_cfn_t2356; _tr_ar_coll(_cfo_t2356, ({ static const _TrDropDesc _tdd_t2354 = {_TR_DK_OBJ, 0, _trdrop_MvSig}; static const _TrDropDesc _tdd_t2355 = {_TR_DK_DICT, &_tdd_t2354, 0}; &_tdd_t2355; })); }
#line 145 "src/movecheck.tr"
    { void* _cfn_t2358 = (void*)(_tr_dict_new(2LL)); void* _cfo_t2358 = (void*)(c->amb); c->amb = (TrMap*)_cfn_t2358; _tr_ar_coll(_cfo_t2358, ({ static const _TrDropDesc _tdd_t2357 = {_TR_DK_DICT, 0, 0}; &_tdd_t2357; })); }
#line 146 "src/movecheck.tr"
    { void* _cfn_t2360 = (void*)((void*)List_TrStr_new()); void* _cfo_t2360 = (void*)(c->declared); c->declared = (List_TrStr*)_cfn_t2360; _tr_ar_coll(_cfo_t2360, ({ static const _TrDropDesc _tdd_t2359 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2359; })); }
#line 147 "src/movecheck.tr"
    { void* _cfn_t2362 = (void*)(_tr_dict_new(4LL)); void* _cfo_t2362 = (void*)(c->mline); c->mline = (TrMap*)_cfn_t2362; _tr_ar_coll(_cfo_t2362, ({ static const _TrDropDesc _tdd_t2361 = {_TR_DK_DICT, 0, 0}; &_tdd_t2361; })); }
#line 148 "src/movecheck.tr"
    { void* _cfn_t2365 = (void*)(_tr_dict_new(2LL)); void* _cfo_t2365 = (void*)(c->clcaps); c->clcaps = (TrMap*)_cfn_t2365; _tr_ar_coll(_cfo_t2365, ({ static const _TrDropDesc _tdd_t2363 = {_TR_DK_LIST_STR, 0, 0}; static const _TrDropDesc _tdd_t2364 = {_TR_DK_DICT, &_tdd_t2363, 0}; &_tdd_t2364; })); }
#line 149 "src/movecheck.tr"
    { void* _cfn_t2367 = (void*)((void*)List_TrStr_new()); void* _cfo_t2367 = (void*)(c->defers); c->defers = (List_TrStr*)_cfn_t2367; _tr_ar_coll(_cfo_t2367, ({ static const _TrDropDesc _tdd_t2366 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2366; })); }
#line 150 "src/movecheck.tr"
    { void* _cfn_t2370 = (void*)((void*)List_ptr_new()); void* _cfo_t2370 = (void*)(c->brk); c->brk = (List_ptr*)_cfn_t2370; _tr_ar_coll(_cfo_t2370, ({ static const _TrDropDesc _tdd_t2368 = {_TR_DK_OBJ, 0, _trdrop_MvState}; static const _TrDropDesc _tdd_t2369 = {_TR_DK_LIST_PTR, &_tdd_t2368, 0}; &_tdd_t2369; })); }
#line 151 "src/movecheck.tr"
    { void* _cfn_t2372 = (void*)((void*)List_i64_new()); void* _cfo_t2372 = (void*)(c->brk_base); c->brk_base = (List_i64*)_cfn_t2372; _tr_ar_coll(_cfo_t2372, ({ static const _TrDropDesc _tdd_t2371 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2371; })); }
#line 152 "src/movecheck.tr"
    { void* _cfn_t2375 = (void*)((void*)List_ptr_new()); void* _cfo_t2375 = (void*)(c->cnt); c->cnt = (List_ptr*)_cfn_t2375; _tr_ar_coll(_cfo_t2375, ({ static const _TrDropDesc _tdd_t2373 = {_TR_DK_OBJ, 0, _trdrop_MvState}; static const _TrDropDesc _tdd_t2374 = {_TR_DK_LIST_PTR, &_tdd_t2373, 0}; &_tdd_t2374; })); }
#line 153 "src/movecheck.tr"
    { void* _cfn_t2377 = (void*)((void*)List_i64_new()); void* _cfo_t2377 = (void*)(c->cnt_base); c->cnt_base = (List_i64*)_cfn_t2377; _tr_ar_coll(_cfo_t2377, ({ static const _TrDropDesc _tdd_t2376 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2376; })); }
#line 154 "src/movecheck.tr"
    c->unsafe_depth = 0LL;
#line 155 "src/movecheck.tr"
    c->in_defer = false;
#line 156 "src/movecheck.tr"
    { void* _cfn_t2379 = (void*)((void*)List_TrStr_new()); void* _cfo_t2379 = (void*)(c->sh_name); c->sh_name = (List_TrStr*)_cfn_t2379; _tr_ar_coll(_cfo_t2379, ({ static const _TrDropDesc _tdd_t2378 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2378; })); }
#line 157 "src/movecheck.tr"
    { void* _cfn_t2381 = (void*)((void*)List_i64_new()); void* _cfo_t2381 = (void*)(c->sh_bits); c->sh_bits = (List_i64*)_cfn_t2381; _tr_ar_coll(_cfo_t2381, ({ static const _TrDropDesc _tdd_t2380 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2380; })); }
#line 158 "src/movecheck.tr"
    { void* _cfn_t2383 = (void*)((void*)List_i64_new()); void* _cfo_t2383 = (void*)(c->sh_base); c->sh_base = (List_i64*)_cfn_t2383; _tr_ar_coll(_cfo_t2383, ({ static const _TrDropDesc _tdd_t2382 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2382; })); }
#line 159 "src/movecheck.tr"
    { void* _cfn_t2385 = (void*)((void*)List_TrStr_new()); void* _cfo_t2385 = (void*)(c->try_acc); c->try_acc = (List_TrStr*)_cfn_t2385; _tr_ar_coll(_cfo_t2385, ({ static const _TrDropDesc _tdd_t2384 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2384; })); }
#line 160 "src/movecheck.tr"
    c->try_depth = 0LL;
#line 161 "src/movecheck.tr"
    TrStr _sfo_t2386 = c->site;
    c->site = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t2386);
#line 162 "src/movecheck.tr"
    TrStr _sfo_t2387 = c->callee;
    c->callee = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t2387);
#line 163 "src/movecheck.tr"
    { void* _cfn_t2390 = (void*)(_tr_dict_new(4LL)); void* _cfo_t2390 = (void*)(c->msite); c->msite = (TrMap*)_cfn_t2390; _tr_ar_coll(_cfo_t2390, ({ static const _TrDropDesc _tdd_t2388 = {_TR_DK_STRBOX, 0, 0}; static const _TrDropDesc _tdd_t2389 = {_TR_DK_DICT, &_tdd_t2388, 0}; &_tdd_t2389; })); }
#line 164 "src/movecheck.tr"
    return c;
}

__attribute__((hot)) void MvCtx_err(MvCtx* self, TrStr msg) {
#line 167 "src/movecheck.tr"
    TrStr e = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_str_wrap(_tr_int_to_str((long long)(self->line)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("|", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (msg)); _tr_str_release(_tr_cl); _tr_cres; });
#line 168 "src/movecheck.tr"
    if ((!mv_has(self->errs, e))) {
#line 168 "src/movecheck.tr"
        List_TrStr_append(self->errs, e);
    }
    _tr_str_release(e);
}

__attribute__((hot)) bool mv_has(List_TrStr* v, TrStr s) {
#line 63 "src/movecheck.tr"
    long long i = 0LL;
#line 64 "src/movecheck.tr"
    while ((i < v->len)) {
#line 65 "src/movecheck.tr"
        if (({ TrStr _cmpa_t2391 = (List_TrStr_get(v, i)); TrStr _cmpb_t2392 = (s); _Bool _cmpr_t2393 = _tr_str_eqv(_cmpa_t2391, _cmpb_t2392); _tr_str_release(_cmpa_t2391); _cmpr_t2393; })) {
#line 65 "src/movecheck.tr"
            return true;
        }
#line 66 "src/movecheck.tr"
        i = (i + 1LL);
    }
#line 67 "src/movecheck.tr"
    return false;
}

__attribute__((hot)) void mv_add(List_TrStr* v, TrStr s) {
#line 70 "src/movecheck.tr"
    if ((!mv_has(v, s))) {
#line 70 "src/movecheck.tr"
        List_TrStr_append(v, s);
    }
}

__attribute__((hot)) List_TrStr* mv_without(List_TrStr* v, TrStr s) {
#line 73 "src/movecheck.tr"
    List_TrStr* out = (void*)List_TrStr_new();
#line 74 "src/movecheck.tr"
    long long i = 0LL;
#line 75 "src/movecheck.tr"
    while ((i < v->len)) {
#line 76 "src/movecheck.tr"
        if (({ TrStr _cmpa_t2394 = (List_TrStr_get(v, i)); TrStr _cmpb_t2395 = (s); _Bool _cmpr_t2396 = !_tr_str_eqv(_cmpa_t2394, _cmpb_t2395); _tr_str_release(_cmpa_t2394); _cmpr_t2396; })) {
#line 76 "src/movecheck.tr"
            ({ TrStr _at_t2397 = (List_TrStr_get(v, i)); List_TrStr_append(out, _at_t2397); _tr_str_release(_at_t2397); });
        }
#line 77 "src/movecheck.tr"
        i = (i + 1LL);
    }
#line 78 "src/movecheck.tr"
    return out;
}

__attribute__((hot)) List_TrStr* mv_inter(List_TrStr* a, List_TrStr* b) {
#line 81 "src/movecheck.tr"
    List_TrStr* out = (void*)List_TrStr_new();
#line 82 "src/movecheck.tr"
    long long i = 0LL;
#line 83 "src/movecheck.tr"
    while ((i < a->len)) {
#line 84 "src/movecheck.tr"
        if (({ TrStr _at_t2398 = (List_TrStr_get(a, i)); __auto_type _wr = (mv_has(b, _at_t2398)); _tr_str_release(_at_t2398); _wr; })) {
#line 84 "src/movecheck.tr"
            ({ TrStr _at_t2399 = (List_TrStr_get(a, i)); List_TrStr_append(out, _at_t2399); _tr_str_release(_at_t2399); });
        }
#line 85 "src/movecheck.tr"
        i = (i + 1LL);
    }
#line 86 "src/movecheck.tr"
    return out;
}

__attribute__((hot)) void mv_assign_from(MvState* into, MvState* o) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 89 "src/movecheck.tr"
    { void* _cfn_t2401 = (void*)(((List_TrStr*)_tr_coll_retain(MvState_copy(o)->any))); void* _cfo_t2401 = (void*)(into->any); into->any = (List_TrStr*)_cfn_t2401; _tr_ar_coll(_cfo_t2401, ({ static const _TrDropDesc _tdd_t2400 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2400; })); }
#line 90 "src/movecheck.tr"
    { void* _cfn_t2403 = (void*)(((List_TrStr*)_tr_coll_retain(MvState_copy(o)->all))); void* _cfo_t2403 = (void*)(into->all); into->all = (List_TrStr*)_cfn_t2403; _tr_ar_coll(_cfo_t2403, ({ static const _TrDropDesc _tdd_t2402 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2402; })); }
#line 91 "src/movecheck.tr"
    { void* _cfn_t2405 = (void*)(((List_TrStr*)_tr_coll_retain(MvState_copy(o)->lp))); void* _cfo_t2405 = (void*)(into->lp); into->lp = (List_TrStr*)_cfn_t2405; _tr_ar_coll(_cfo_t2405, ({ static const _TrDropDesc _tdd_t2404 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2404; })); }
#line 92 "src/movecheck.tr"
    into->dead = o->dead;
}

__attribute__((hot)) void mv_merge(MvState* into, MvState* o) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 95 "src/movecheck.tr"
    if (o->dead) {
#line 95 "src/movecheck.tr"
        return;
    }
#line 96 "src/movecheck.tr"
    if (into->dead) {
#line 97 "src/movecheck.tr"
        mv_assign_from(into, o);
#line 98 "src/movecheck.tr"
        return;
    }
#line 99 "src/movecheck.tr"
    long long i = 0LL;
#line 100 "src/movecheck.tr"
    while ((i < o->any->len)) {
#line 101 "src/movecheck.tr"
        ({ __auto_type _ord_t2407 = (into->any); TrStr _at_t2406 = (List_TrStr_get(o->any, i)); mv_add(_ord_t2407, _at_t2406); _tr_str_release(_at_t2406); });
#line 102 "src/movecheck.tr"
        i = (i + 1LL);
    }
#line 103 "src/movecheck.tr"
    i = 0LL;
#line 104 "src/movecheck.tr"
    while ((i < o->lp->len)) {
#line 105 "src/movecheck.tr"
        ({ __auto_type _ord_t2409 = (into->lp); TrStr _at_t2408 = (List_TrStr_get(o->lp, i)); mv_add(_ord_t2409, _at_t2408); _tr_str_release(_at_t2408); });
#line 106 "src/movecheck.tr"
        i = (i + 1LL);
    }
#line 107 "src/movecheck.tr"
    { void* _cfn_t2411 = (void*)(mv_inter(into->all, o->all)); void* _cfo_t2411 = (void*)(into->all); into->all = (List_TrStr*)_cfn_t2411; _tr_ar_coll(_cfo_t2411, ({ static const _TrDropDesc _tdd_t2410 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2410; })); }
}

__attribute__((hot)) bool mv_null(HirExpr* e) {
#line 171 "src/movecheck.tr"
    return (((unsigned long long)(e)) == ((unsigned long long)(0LL)));
}

__attribute__((hot)) bool mv_scalar(TrStr n) {
#line 176 "src/movecheck.tr"
    return (((((((((((((((((((((((((((((_tr_str_eqv((n), (_tr_str_lit_len("int", 3LL))) || _tr_str_eqv((n), (_tr_str_lit_len("float", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("bool", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("char", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("void", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("None", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("", 0LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("i8", 2LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("i16", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("i32", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("i64", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("u8", 2LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("u16", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("u32", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("u64", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("usize", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("isize", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("f32", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("f64", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Pointer", 7LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("RawPtr", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("StrView", 7LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("def", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("lambda", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Any", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("any", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("object", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Atomic", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("ref", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("mut_ref", 7LL))));
}

__attribute__((hot)) bool mv_is_move(MvCtx* cx, AstType* t) {
#line 179 "src/movecheck.tr"
    if (t->is_borrow) {
#line 179 "src/movecheck.tr"
        return false;
    }
#line 180 "src/movecheck.tr"
    TrStr n = _tr_str_retain(t->name);
#line 181 "src/movecheck.tr"
    if (mv_scalar(n)) {
#line 181 "src/movecheck.tr"
        _tr_str_release(n);
        return false;
    }
#line 182 "src/movecheck.tr"
    if ((t->array_size > 0LL)) {
#line 183 "src/movecheck.tr"
        if ((t->args->len > 0LL)) {
#line 183 "src/movecheck.tr"
            bool _trret218 = mv_is_move(cx, (*((AstType**)List_ptr_get(t->args, 0LL))));
            _tr_str_release(n);
            return _trret218;
        }
#line 184 "src/movecheck.tr"
        _tr_str_release(n);
        return false;
    }
#line 185 "src/movecheck.tr"
    if ((((_tr_str_eqv((n), (_tr_str_lit_len("Tuple", 5LL))) || _tr_str_eqv((n), (_tr_str_lit_len("tuple", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Option", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Result", 6LL))))) {
#line 186 "src/movecheck.tr"
        long long i = 0LL;
#line 187 "src/movecheck.tr"
        while ((i < t->args->len)) {
#line 188 "src/movecheck.tr"
            if (mv_is_move(cx, (*((AstType**)List_ptr_get(t->args, i))))) {
#line 188 "src/movecheck.tr"
                _tr_str_release(n);
                return true;
            }
#line 189 "src/movecheck.tr"
            i = (i + 1LL);
        }
#line 190 "src/movecheck.tr"
        _tr_str_release(n);
        return false;
    }
#line 191 "src/movecheck.tr"
    if (((((((((_tr_str_eqv((n), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((n), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Map", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Set", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Shared", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Weak", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Deque", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("StringBuilder", 13LL))))) {
#line 191 "src/movecheck.tr"
        _tr_str_release(n);
        return true;
    }
#line 192 "src/movecheck.tr"
    if (_tr_dict_contains(cx->mv, _tr_strz(n))) {
#line 192 "src/movecheck.tr"
        bool _trret219 = ((bool)(uintptr_t)_tr_dict_get(cx->mv, _tr_strz(n)));
        _tr_str_release(n);
        return _trret219;
    }
#line 193 "src/movecheck.tr"
    _tr_str_release(n);
    return false;
}

__attribute__((hot)) bool mv_tracked(MvCtx* cx, TrStr nm) {
#line 196 "src/movecheck.tr"
    return ((!_tr_str_eqv((nm), (_tr_str_lit_len("self", 4LL)))) && mv_has(cx->declared, nm));
}

__attribute__((hot)) void mv_use(MvCtx* cx, TrStr nm, MvState* st) {
#line 201 "src/movecheck.tr"
    if (st->dead) {
#line 201 "src/movecheck.tr"
        return;
    }
#line 204 "src/movecheck.tr"
    if (_tr_dict_contains(cx->clcaps, _tr_strz(nm))) {
#line 205 "src/movecheck.tr"
        List_TrStr* cc = ((List_TrStr*)_tr_coll_retain(((List_TrStr*)(uintptr_t)_tr_dict_get(cx->clcaps, _tr_strz(nm)))));
#line 206 "src/movecheck.tr"
        long long ci = 0LL;
#line 207 "src/movecheck.tr"
        while ((ci < cc->len)) {
#line 208 "src/movecheck.tr"
            TrStr cn = List_TrStr_get(cc, ci);
#line 209 "src/movecheck.tr"
            if (mv_has(st->any, cn)) {
#line 210 "src/movecheck.tr"
                TrStr cat = _tr_str_lit_len("", 0LL);
#line 211 "src/movecheck.tr"
                if (_tr_dict_contains(cx->mline, _tr_strz(cn))) {
#line 211 "src/movecheck.tr"
                    TrStr _strtmp_t2412 = ({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(((long long)(uintptr_t)_tr_dict_get(cx->mline, _tr_strz(cn))))))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len(" (moved at line ", 16LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
                    _tr_str_release(cat);
                    cat = _strtmp_t2412;
                }
#line 212 "src/movecheck.tr"
                if (mv_has(st->all, cn)) {
#line 213 "src/movecheck.tr"
                    ({ TrStr _at_t2413 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[M-1] closure '", 15LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' captured '", 12LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which was moved", 18LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cat)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" before this use of the closure (--strict: passing a value by value consumes it).\n      FIX: move a `clone()` of '", 114LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' instead, or stop using '", 26LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' after the move.", 17LL))); _tr_str_release(_tr_cl); _tr_cres; })); MvCtx_err(cx, _at_t2413); _tr_str_release(_at_t2413); });
                } else {
#line 215 "src/movecheck.tr"
                    ({ TrStr _at_t2414 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[M-5] closure '", 15LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' captured '", 12LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which may have been moved", 28LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cat)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" on some code paths before this use of the closure.\n      FIX: do not move '", 76LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' on any branch before using '", 30LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' (move a `clone()`).", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); MvCtx_err(cx, _at_t2414); _tr_str_release(_at_t2414); });
                }
#line 216 "src/movecheck.tr"
                mv_reinit_name_quiet(st, cn);
                _tr_str_release(cat);
            }
#line 217 "src/movecheck.tr"
            ci = (ci + 1LL);
            _tr_str_release(cn);
        }
        List_TrStr_free(cc);
    }
#line 218 "src/movecheck.tr"
    if ((!mv_has(st->any, nm))) {
#line 218 "src/movecheck.tr"
        return;
    }
#line 219 "src/movecheck.tr"
    TrStr at = _tr_str_lit_len("", 0LL);
#line 220 "src/movecheck.tr"
    if (_tr_dict_contains(cx->mline, _tr_strz(nm))) {
#line 221 "src/movecheck.tr"
        TrStr _strtmp_t2415 = ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(((long long)(uintptr_t)_tr_dict_get(cx->mline, _tr_strz(nm))))))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len(" (moved at line ", 16LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        _tr_str_release(at);
        at = _strtmp_t2415;
#line 222 "src/movecheck.tr"
        if (_tr_dict_contains(cx->msite, _tr_strz(nm))) {
#line 222 "src/movecheck.tr"
            ({ TrStr _ap_t2416 = (_tr_str_lit_len(", into ", 7LL)); TrStr _ap_t2417 = (_tr_str_retain(_tr_str_unbox(_tr_dict_get(cx->msite, _tr_strz(nm))))); _tr_str_append(&at, _ap_t2416); _tr_str_append(&at, _ap_t2417); _tr_str_release(_ap_t2417); });
        }
#line 223 "src/movecheck.tr"
        ({ TrStr _ap_t2418 = (_tr_str_lit_len(")", 1LL)); _tr_str_append(&at, _ap_t2418); });
    }
#line 224 "src/movecheck.tr"
    if (mv_has(st->all, nm)) {
#line 225 "src/movecheck.tr"
        ({ TrStr _at_t2419 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[M-1] '", 7LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' was moved", 11LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (at)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" and cannot be used again (--strict: passing a value by value consumes it).\n      FIX: pass a copy to the call that consumes it (`", 130LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".clone()`), pass a `ref` borrow, or stop using '", 48LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' after the move; assign it a new value to re-initialise it.", 60LL))); _tr_str_release(_tr_cl); _tr_cres; })); MvCtx_err(cx, _at_t2419); _tr_str_release(_at_t2419); });
    } else if (mv_has(st->lp, nm)) {
#line 227 "src/movecheck.tr"
        ({ TrStr _at_t2420 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[M-1] '", 7LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is moved inside a loop", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (at)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" and used again by the next iteration: it was already moved in the previous one.\n      FIX: move a `clone()` of it, give '", 122LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' a new value before the end of the loop body, or `break` right after the move.", 79LL))); _tr_str_release(_tr_cl); _tr_cres; })); MvCtx_err(cx, _at_t2420); _tr_str_release(_at_t2420); });
    } else {
#line 229 "src/movecheck.tr"
        ({ TrStr _at_t2421 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[M-5] '", 7LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' may have been moved", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (at)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" on some code paths, making this use unsafe (--strict).\n      FIX: do not move '", 80LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' on any branch before this point (move a `clone()`), or restructure so the use is inside the branch where it is still valid.", 125LL))); _tr_str_release(_tr_cl); _tr_cres; })); MvCtx_err(cx, _at_t2421); _tr_str_release(_at_t2421); });
    }
    _tr_str_release(at);
}

__attribute__((hot)) void mv_reinit_name_quiet(MvState* st, TrStr nm) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 233 "src/movecheck.tr"
    { void* _cfn_t2423 = (void*)(mv_without(st->any, nm)); void* _cfo_t2423 = (void*)(st->any); st->any = (List_TrStr*)_cfn_t2423; _tr_ar_coll(_cfo_t2423, ({ static const _TrDropDesc _tdd_t2422 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2422; })); }
#line 234 "src/movecheck.tr"
    { void* _cfn_t2425 = (void*)(mv_without(st->all, nm)); void* _cfo_t2425 = (void*)(st->all); st->all = (List_TrStr*)_cfn_t2425; _tr_ar_coll(_cfo_t2425, ({ static const _TrDropDesc _tdd_t2424 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2424; })); }
#line 235 "src/movecheck.tr"
    { void* _cfn_t2427 = (void*)(mv_without(st->lp, nm)); void* _cfo_t2427 = (void*)(st->lp); st->lp = (List_TrStr*)_cfn_t2427; _tr_ar_coll(_cfo_t2427, ({ static const _TrDropDesc _tdd_t2426 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2426; })); }
}

__attribute__((hot)) void mv_mark(MvCtx* cx, TrStr nm, MvState* st) {
#line 238 "src/movecheck.tr"
    if (((st->dead || (cx->unsafe_depth > 0LL)) || cx->in_defer)) {
#line 238 "src/movecheck.tr"
        return;
    }
#line 239 "src/movecheck.tr"
    if (mv_has(cx->defers, nm)) {
#line 240 "src/movecheck.tr"
        ({ TrStr _at_t2428 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[M-1] '", 7LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is read by a `defer` statement of this function and is moved here; the deferred statement would run after its new owner released it.\n      FIX: move a `clone()` instead, or do not move '", 188LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' after deferring a use of it.", 30LL))); _tr_str_release(_tr_cl); _tr_cres; })); MvCtx_err(cx, _at_t2428); _tr_str_release(_at_t2428); });
    }
#line 241 "src/movecheck.tr"
    mv_add(st->any, nm);
#line 242 "src/movecheck.tr"
    mv_add(st->all, nm);
#line 243 "src/movecheck.tr"
    _tr_dict_set(cx->mline, _tr_strz(nm), cx->line);
#line 244 "src/movecheck.tr"
    _tr_dict_set_str(cx->msite, _tr_strz(nm), _tr_str_box(_tr_str_retain(cx->site)));
#line 245 "src/movecheck.tr"
    if ((cx->try_depth > 0LL)) {
#line 245 "src/movecheck.tr"
        mv_add(cx->try_acc, nm);
    }
}

__attribute__((hot)) void mv_reinit(MvCtx* cx, TrStr nm, MvState* st) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 248 "src/movecheck.tr"
    { void* _cfn_t2430 = (void*)(mv_without(st->any, nm)); void* _cfo_t2430 = (void*)(st->any); st->any = (List_TrStr*)_cfn_t2430; _tr_ar_coll(_cfo_t2430, ({ static const _TrDropDesc _tdd_t2429 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2429; })); }
#line 249 "src/movecheck.tr"
    { void* _cfn_t2432 = (void*)(mv_without(st->all, nm)); void* _cfo_t2432 = (void*)(st->all); st->all = (List_TrStr*)_cfn_t2432; _tr_ar_coll(_cfo_t2432, ({ static const _TrDropDesc _tdd_t2431 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2431; })); }
#line 250 "src/movecheck.tr"
    { void* _cfn_t2434 = (void*)(mv_without(st->lp, nm)); void* _cfo_t2434 = (void*)(st->lp); st->lp = (List_TrStr*)_cfn_t2434; _tr_ar_coll(_cfo_t2434, ({ static const _TrDropDesc _tdd_t2433 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2433; })); }
#line 251 "src/movecheck.tr"
    if (_tr_dict_contains(cx->clcaps, _tr_strz(nm))) {
#line 251 "src/movecheck.tr"
        _tr_dict_remove(cx->clcaps, _tr_strz(nm));
    }
}

__attribute__((hot)) void mv_declare(MvCtx* cx, TrStr nm, MvState* st) {
#line 254 "src/movecheck.tr"
    mv_add(cx->declared, nm);
#line 255 "src/movecheck.tr"
    mv_reinit(cx, nm, st);
}

__attribute__((hot)) void mv_idents(HirExpr* e, List_TrStr* out) {
#line 260 "src/movecheck.tr"
    if (mv_null(e)) {
#line 260 "src/movecheck.tr"
        return;
    }
#line 261 "src/movecheck.tr"
    __auto_type _t2435 = (*e);
    if (_t2435.tag == HirExpr_EIdent) {
        __auto_type nm = _t2435.data.EIdent.name;
        mv_add(out, nm);
    } else if (_t2435.tag == HirExpr_EBinOp) {
        __auto_type l = _t2435.data.EBinOp.left;
__auto_type r = _t2435.data.EBinOp.right;
#line 264 "src/movecheck.tr"
        mv_idents(l, out);
#line 265 "src/movecheck.tr"
        mv_idents(r, out);
    } else if (_t2435.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t2435.data.EUnaryOp.expr;
        mv_idents(x, out);
    } else if (_t2435.tag == HirExpr_ECall) {
        __auto_type c = _t2435.data.ECall.callee;
__auto_type args = _t2435.data.ECall.args;
#line 268 "src/movecheck.tr"
        mv_idents(c, out);
#line 269 "src/movecheck.tr"
        long long i = 0LL;
#line 270 "src/movecheck.tr"
        while ((i < args->len)) {
#line 271 "src/movecheck.tr"
            mv_idents(((HirExpr*)List_ptr_get(args, i)), out);
#line 272 "src/movecheck.tr"
            i = (i + 1LL);
        }
    } else if (_t2435.tag == HirExpr_EMethodCall) {
        __auto_type o = _t2435.data.EMethodCall.obj;
__auto_type args = _t2435.data.EMethodCall.args;
#line 274 "src/movecheck.tr"
        mv_idents(o, out);
#line 275 "src/movecheck.tr"
        long long j = 0LL;
#line 276 "src/movecheck.tr"
        while ((j < args->len)) {
#line 277 "src/movecheck.tr"
            mv_idents(((HirExpr*)List_ptr_get(args, j)), out);
#line 278 "src/movecheck.tr"
            j = (j + 1LL);
        }
    } else if (_t2435.tag == HirExpr_EPropAccess) {
        __auto_type o = _t2435.data.EPropAccess.obj;
        mv_idents(o, out);
    } else if (_t2435.tag == HirExpr_EIndex) {
        __auto_type o = _t2435.data.EIndex.obj;
__auto_type i2 = _t2435.data.EIndex._tr_v_index;
#line 281 "src/movecheck.tr"
        mv_idents(o, out);
#line 282 "src/movecheck.tr"
        mv_idents(i2, out);
    } else if (_t2435.tag == HirExpr_ECast) {
        __auto_type x = _t2435.data.ECast.expr;
        mv_idents(x, out);
    } else if (_t2435.tag == HirExpr_EFString) {
        __auto_type parts = _t2435.data.EFString.parts;
#line 285 "src/movecheck.tr"
        long long k = 0LL;
#line 286 "src/movecheck.tr"
        while ((k < parts->len)) {
#line 287 "src/movecheck.tr"
            if (((HirFStringPart*)List_ptr_get(parts, k))->is_expr) {
#line 287 "src/movecheck.tr"
                mv_idents(((HirFStringPart*)List_ptr_get(parts, k))->expr, out);
            }
#line 288 "src/movecheck.tr"
            k = (k + 1LL);
        }
    } else if (1) {
        __auto_type _ = _t2435;
        /* pass */
    }
}

__attribute__((hot)) TrStr mv_strip(TrStr n) {
#line 294 "src/movecheck.tr"
    return _tr_str_retain(n);
}

__attribute__((hot)) List_i64* mv_all_mask(long long n, long long v) {
#line 298 "src/movecheck.tr"
    List_i64* m = (void*)List_i64_new();
#line 299 "src/movecheck.tr"
    long long i = 0LL;
#line 300 "src/movecheck.tr"
    while ((i < n)) {
#line 301 "src/movecheck.tr"
        List_i64_append(m, v);
#line 302 "src/movecheck.tr"
        i = (i + 1LL);
    }
#line 303 "src/movecheck.tr"
    return m;
}

__attribute__((hot)) List_i64* mv_sig_mask(MvCtx* cx, TrStr key, long long n, bool skip_self) {
#line 306 "src/movecheck.tr"
    if ((_tr_dict_contains(cx->amb, _tr_strz(key)) || (!_tr_dict_contains(cx->sigs, _tr_strz(key))))) {
#line 306 "src/movecheck.tr"
        return mv_all_mask(n, 0LL);
    }
#line 307 "src/movecheck.tr"
    MvSig* sg = ((MvSig*)(uintptr_t)_tr_dict_get(cx->sigs, _tr_strz(key)));
#line 308 "src/movecheck.tr"
    HirFunction* f = _tr_obj_retain(sg->f);
#line 309 "src/movecheck.tr"
    if (f->is_extern) {
#line 309 "src/movecheck.tr"
        _tr_obj_release(f, _trdrop_HirFunction);
        return mv_all_mask(n, 0LL);
    }
#line 310 "src/movecheck.tr"
    long long off = 0LL;
#line 311 "src/movecheck.tr"
    if (((skip_self && (f->params->len > 0LL)) && _tr_str_eqv((((HirParam*)List_ptr_get(f->params, 0LL))->name), (_tr_str_lit_len("self", 4LL))))) {
#line 312 "src/movecheck.tr"
        off = 1LL;
    }
#line 313 "src/movecheck.tr"
    long long i = 0LL;
#line 314 "src/movecheck.tr"
    List_i64* out = (void*)List_i64_new();
#line 315 "src/movecheck.tr"
    while ((i < n)) {
#line 316 "src/movecheck.tr"
        long long pi = (i + off);
#line 317 "src/movecheck.tr"
        long long v = 0LL;
#line 318 "src/movecheck.tr"
        if ((pi < f->params->len)) {
#line 319 "src/movecheck.tr"
            AstType* pt = ((HirParam*)List_ptr_get(f->params, pi))->ty;
#line 320 "src/movecheck.tr"
            if (((!_tr_str_eqv((((HirParam*)List_ptr_get(f->params, pi))->name), (_tr_str_lit_len("self", 4LL)))) && (!pt->is_borrow))) {
#line 321 "src/movecheck.tr"
                bool generic = ({ __auto_type _ord_t2437 = (sg->gens); TrStr _apt_t2436 = _tr_str_retain(pt->name); __auto_type _wr = (mv_has(_ord_t2437, _apt_t2436)); _tr_str_release(_apt_t2436); _wr; });
#line 322 "src/movecheck.tr"
                if (generic) {
#line 323 "src/movecheck.tr"
                    v = 2LL;
                } else if ((!sg->lib)) {
#line 325 "src/movecheck.tr"
                    v = 1LL;
                }
            }
        }
#line 326 "src/movecheck.tr"
        List_i64_append(out, v);
#line 327 "src/movecheck.tr"
        i = (i + 1LL);
    }
#line 328 "src/movecheck.tr"
    _tr_obj_release(f, _trdrop_HirFunction);
    return out;
}

__attribute__((hot)) bool mv_coll_type(TrStr t) {
#line 331 "src/movecheck.tr"
    return (((((((((_tr_str_eqv((t), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((t), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((t), (_tr_str_lit_len("Deque", 5LL)))) || _tr_str_eqv((t), (_tr_str_lit_len("Set", 3LL)))) || _tr_str_eqv((t), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((t), (_tr_str_lit_len("Map", 3LL)))) || _tr_str_eqv((t), (_tr_str_lit_len("Heap", 4LL)))) || _tr_str_eqv((t), (_tr_str_lit_len("Queue", 5LL)))) || _tr_str_eqv((t), (_tr_str_lit_len("Stack", 5LL)))) || _tr_str_eqv((t), (_tr_str_lit_len("PriorityQueue", 13LL))));
}

__attribute__((hot)) bool mv_store_method(TrStr m) {
#line 334 "src/movecheck.tr"
    return (((((((((_tr_str_eqv((m), (_tr_str_lit_len("append", 6LL))) || _tr_str_eqv((m), (_tr_str_lit_len("push", 4LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("push_back", 9LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("push_front", 10LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("add", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("insert", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("put", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("set", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("enqueue", 7LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("appendleft", 10LL))));
}

__attribute__((hot)) bool mv_ctor_type(TrStr t) {
#line 337 "src/movecheck.tr"
    return (_tr_str_eqv((t), (_tr_str_lit_len("Shared", 6LL))) || _tr_str_eqv((t), (_tr_str_lit_len("Box", 3LL))));
}

__attribute__((hot)) TrStr mv_callee_name(HirExpr* c) {
#line 340 "src/movecheck.tr"
    if (mv_null(c)) {
#line 340 "src/movecheck.tr"
        return _tr_str_lit_len("?", 1LL);
    }
#line 341 "src/movecheck.tr"
    __auto_type _t2438 = (*c);
    if (_t2438.tag == HirExpr_EIdent) {
        __auto_type n = _t2438.data.EIdent.name;
        TrStr _trret220 = _tr_str_retain(n);
        return _trret220;
    } else if (_t2438.tag == HirExpr_EPropAccess) {
        __auto_type o = _t2438.data.EPropAccess.obj;
__auto_type p = _t2438.data.EPropAccess.prop;
#line 344 "src/movecheck.tr"
        if (mv_null(o)) {
#line 344 "src/movecheck.tr"
            TrStr _trret221 = _tr_str_retain(p);
            return _trret221;
        }
#line 345 "src/movecheck.tr"
        __auto_type _t2439 = (*o);
        if (_t2439.tag == HirExpr_EIdent) {
            __auto_type on = _t2439.data.EIdent.name;
            TrStr _trret222 = ({ TrStr _tr_cl = (_tr_strx_concatv((on), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (p)); _tr_str_release(_tr_cl); _tr_cres; });
            return _trret222;
        } else if (_t2439.tag == HirExpr_EIndex) {
            __auto_type b = _t2439.data.EIndex.obj;
#line 348 "src/movecheck.tr"
            __auto_type _t2440 = (*b);
            if (_t2440.tag == HirExpr_EIdent) {
                __auto_type bn = _t2440.data.EIdent.name;
                TrStr _trret223 = ({ TrStr _tr_cl = (_tr_strx_concatv((bn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (p)); _tr_str_release(_tr_cl); _tr_cres; });
                return _trret223;
            } else if (1) {
                __auto_type _ = _t2440;
                TrStr _trret224 = _tr_str_retain(p);
                return _trret224;
            }
        } else if (1) {
            __auto_type _ = _t2439;
            TrStr _trret225 = _tr_str_retain(p);
            return _trret225;
        }
    } else if (1) {
        __auto_type _ = _t2438;
        return _tr_str_lit_len("?", 1LL);
    }
#line 353 "src/movecheck.tr"
    return _tr_str_lit_len("?", 1LL);
}

__attribute__((hot)) TrStr mv_static_base(MvCtx* cx, HirExpr* o) {
#line 356 "src/movecheck.tr"
    if (mv_null(o)) {
#line 356 "src/movecheck.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 357 "src/movecheck.tr"
    __auto_type _t2441 = (*o);
    if (_t2441.tag == HirExpr_EIdent) {
        __auto_type nm = _t2441.data.EIdent.name;
#line 359 "src/movecheck.tr"
        if (mv_has(cx->declared, nm)) {
#line 359 "src/movecheck.tr"
            return _tr_str_lit_len("", 0LL);
        }
#line 360 "src/movecheck.tr"
        TrStr _trret226 = _tr_str_retain(nm);
        return _trret226;
    } else if (_t2441.tag == HirExpr_EIndex) {
        __auto_type b = _t2441.data.EIndex.obj;
#line 362 "src/movecheck.tr"
        return mv_static_base(cx, b);
    } else if (_t2441.tag == HirExpr_EMethodCall) {
        __auto_type b2 = _t2441.data.EMethodCall.obj;
__auto_type mm = _t2441.data.EMethodCall.method;
#line 364 "src/movecheck.tr"
        if (_tr_str_eqv((mm), (_tr_str_lit_len("get_index", 9LL)))) {
#line 364 "src/movecheck.tr"
            TrStr _trret227 = mv_static_base(cx, b2);
            return _trret227;
        }
#line 365 "src/movecheck.tr"
        return _tr_str_lit_len("", 0LL);
    } else if (1) {
        __auto_type _ = _t2441;
        return _tr_str_lit_len("", 0LL);
    }
#line 367 "src/movecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) List_i64* mv_mask_static(MvCtx* cx, TrStr tn, TrStr v, long long n) {
#line 370 "src/movecheck.tr"
    if (({ TrStr _dkt_t2442 = (({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (v)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_dict_contains(cx->sigs, _tr_strz(_dkt_t2442))); _tr_str_release(_dkt_t2442); _wr; })) {
#line 370 "src/movecheck.tr"
        return ({ TrStr _at_t2443 = (({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (v)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (mv_sig_mask(cx, _at_t2443, n, false)); _tr_str_release(_at_t2443); _wr; });
    }
#line 371 "src/movecheck.tr"
    if ((_tr_dict_contains(cx->old, _tr_strz(tn)) && ((bool)(uintptr_t)_tr_dict_get(cx->old, _tr_strz(tn))))) {
#line 372 "src/movecheck.tr"
        return mv_all_mask(n, 2LL);
    }
#line 373 "src/movecheck.tr"
    if (((_tr_str_eqv((tn), (_tr_str_lit_len("Thread", 6LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("ThreadPool", 10LL)))) && (((_tr_str_eqv((v), (_tr_str_lit_len("spawn", 5LL))) || _tr_str_eqv((v), (_tr_str_lit_len("new", 3LL)))) || _tr_str_eqv((v), (_tr_str_lit_len("submit", 6LL)))) || _tr_str_eqv((v), (_tr_str_lit_len("execute", 7LL)))))) {
#line 373 "src/movecheck.tr"
        return mv_all_mask(n, 2LL);
    }
#line 374 "src/movecheck.tr"
    if ((mv_ctor_type(tn) && (_tr_str_eqv((v), (_tr_str_lit_len("init", 4LL))) || _tr_str_eqv((v), (_tr_str_lit_len("new", 3LL)))))) {
#line 374 "src/movecheck.tr"
        return mv_all_mask(n, 2LL);
    }
#line 375 "src/movecheck.tr"
    if ((_tr_str_eqv((tn), (_tr_str_lit_len("Option", 6LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("Result", 6LL))))) {
#line 375 "src/movecheck.tr"
        return mv_all_mask(n, 2LL);
    }
#line 376 "src/movecheck.tr"
    return mv_all_mask(n, 0LL);
}

__attribute__((hot)) List_i64* mv_mask_method(MvCtx* cx, TrStr rt, TrStr m, long long n) {
#line 379 "src/movecheck.tr"
    if (({ TrStr _dkt_t2444 = (({ TrStr _tr_cl = (_tr_strx_concatv((rt), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (m)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_dict_contains(cx->sigs, _tr_strz(_dkt_t2444))); _tr_str_release(_dkt_t2444); _wr; })) {
#line 379 "src/movecheck.tr"
        return ({ TrStr _at_t2445 = (({ TrStr _tr_cl = (_tr_strx_concatv((rt), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (m)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (mv_sig_mask(cx, _at_t2445, n, true)); _tr_str_release(_at_t2445); _wr; });
    }
#line 380 "src/movecheck.tr"
    if ((mv_coll_type(rt) && mv_store_method(m))) {
#line 380 "src/movecheck.tr"
        return mv_all_mask(n, 2LL);
    }
#line 381 "src/movecheck.tr"
    if (((_tr_str_eqv((rt), (_tr_str_lit_len("Chan", 4LL))) || _tr_str_eqv((rt), (_tr_str_lit_len("Channel", 7LL)))) && ((_tr_str_eqv((m), (_tr_str_lit_len("send", 4LL))) || _tr_str_eqv((m), (_tr_str_lit_len("try_send", 8LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("send_timeout", 12LL)))))) {
#line 382 "src/movecheck.tr"
        List_i64* mm = mv_all_mask(n, 0LL);
#line 383 "src/movecheck.tr"
        if ((n > 0LL)) {
#line 383 "src/movecheck.tr"
            List_i64_set(mm, 0LL, 2LL);
        }
#line 384 "src/movecheck.tr"
        return mm;
    }
#line 385 "src/movecheck.tr"
    if (((_tr_str_eqv((rt), (_tr_str_lit_len("ThreadPool", 10LL))) || _tr_str_eqv((rt), (_tr_str_lit_len("Thread", 6LL)))) && ((_tr_str_eqv((m), (_tr_str_lit_len("submit", 6LL))) || _tr_str_eqv((m), (_tr_str_lit_len("spawn", 5LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("execute", 7LL)))))) {
#line 385 "src/movecheck.tr"
        return mv_all_mask(n, 2LL);
    }
#line 386 "src/movecheck.tr"
    return mv_all_mask(n, 0LL);
}

__attribute__((hot)) void mv_block(MvCtx* cx, HirBlock* b, MvState* st) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 391 "src/movecheck.tr"
    List_i64_append(cx->sh_base, cx->sh_name->len);
#line 392 "src/movecheck.tr"
    long long i = 0LL;
#line 393 "src/movecheck.tr"
    while ((i < b->stmts->len)) {
#line 394 "src/movecheck.tr"
        mv_stmt(cx, ((HirStmt*)List_ptr_get(b->stmts, i)), st);
#line 395 "src/movecheck.tr"
        i = (i + 1LL);
    }
#line 397 "src/movecheck.tr"
    long long base = List_i64_get(cx->sh_base, (cx->sh_base->len - 1LL));
#line 398 "src/movecheck.tr"
    List_i64_pop(cx->sh_base);
#line 399 "src/movecheck.tr"
    while ((cx->sh_name->len > base)) {
#line 400 "src/movecheck.tr"
        long long k = (cx->sh_name->len - 1LL);
#line 401 "src/movecheck.tr"
        TrStr nm = List_TrStr_get(cx->sh_name, k);
#line 402 "src/movecheck.tr"
        long long bits = List_i64_get(cx->sh_bits, k);
#line 403 "src/movecheck.tr"
        List_TrStr_pop(cx->sh_name);
#line 404 "src/movecheck.tr"
        List_i64_pop(cx->sh_bits);
#line 405 "src/movecheck.tr"
        { void* _cfn_t2447 = (void*)(mv_without(st->any, nm)); void* _cfo_t2447 = (void*)(st->any); st->any = (List_TrStr*)_cfn_t2447; _tr_ar_coll(_cfo_t2447, ({ static const _TrDropDesc _tdd_t2446 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2446; })); }
#line 406 "src/movecheck.tr"
        { void* _cfn_t2449 = (void*)(mv_without(st->all, nm)); void* _cfo_t2449 = (void*)(st->all); st->all = (List_TrStr*)_cfn_t2449; _tr_ar_coll(_cfo_t2449, ({ static const _TrDropDesc _tdd_t2448 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2448; })); }
#line 407 "src/movecheck.tr"
        { void* _cfn_t2451 = (void*)(mv_without(st->lp, nm)); void* _cfo_t2451 = (void*)(st->lp); st->lp = (List_TrStr*)_cfn_t2451; _tr_ar_coll(_cfo_t2451, ({ static const _TrDropDesc _tdd_t2450 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2450; })); }
#line 408 "src/movecheck.tr"
        if ((_tr_imod((long long)(bits), (long long)(2LL)) == 1LL)) {
#line 408 "src/movecheck.tr"
            List_TrStr_append(st->any, nm);
        }
#line 409 "src/movecheck.tr"
        if ((_tr_imod((long long)(_tr_idiv((long long)(bits), (long long)(2LL))), (long long)(2LL)) == 1LL)) {
#line 409 "src/movecheck.tr"
            List_TrStr_append(st->all, nm);
        }
#line 410 "src/movecheck.tr"
        if ((_tr_imod((long long)(_tr_idiv((long long)(bits), (long long)(4LL))), (long long)(2LL)) == 1LL)) {
#line 410 "src/movecheck.tr"
            List_TrStr_append(st->lp, nm);
        }
        _tr_str_release(nm);
    }
}

__attribute__((hot)) void mv_exprs(MvCtx* cx, List_ptr* v, MvState* st) {
#line 413 "src/movecheck.tr"
    long long i = 0LL;
#line 414 "src/movecheck.tr"
    while ((i < v->len)) {
#line 415 "src/movecheck.tr"
        mv_expr(cx, ((HirExpr*)List_ptr_get(v, i)), st);
#line 416 "src/movecheck.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void mv_branchy_block(MvCtx* cx, HirBlock* b, MvState* st) {
#line 419 "src/movecheck.tr"
    MvState* c = MvState_copy(st);
#line 420 "src/movecheck.tr"
    mv_block(cx, b, c);
#line 421 "src/movecheck.tr"
    mv_merge(st, c);
    _tr_obj_release(c, _trdrop_MvState);
}

__attribute__((hot)) void mv_consume_caps(MvCtx* cx, List_TrStr* caps, MvState* st) {
#line 425 "src/movecheck.tr"
    long long i = 0LL;
#line 426 "src/movecheck.tr"
    while ((i < caps->len)) {
#line 427 "src/movecheck.tr"
        ({ TrStr _at_t2452 = (List_TrStr_get(caps, i)); mv_use(cx, _at_t2452, st); _tr_str_release(_at_t2452); });
#line 428 "src/movecheck.tr"
        ({ TrStr _at_t2453 = (List_TrStr_get(caps, i)); mv_mark(cx, _at_t2453, st); _tr_str_release(_at_t2453); });
#line 429 "src/movecheck.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) List_TrStr* mv_closure_caps(MvCtx* cx, List_ptr* caps) {
#line 432 "src/movecheck.tr"
    List_TrStr* out = (void*)List_TrStr_new();
#line 433 "src/movecheck.tr"
    long long i = 0LL;
#line 434 "src/movecheck.tr"
    while ((i < caps->len)) {
#line 435 "src/movecheck.tr"
        TrStr nm = _tr_str_retain(((HirParam*)List_ptr_get(caps, i))->name);
#line 436 "src/movecheck.tr"
        if ((mv_tracked(cx, nm) && mv_is_move(cx, ((HirParam*)List_ptr_get(caps, i))->ty))) {
#line 436 "src/movecheck.tr"
            List_TrStr_append(out, nm);
        }
#line 437 "src/movecheck.tr"
        i = (i + 1LL);
        _tr_str_release(nm);
    }
#line 438 "src/movecheck.tr"
    return out;
}

__attribute__((hot)) void mv_consume(MvCtx* cx, HirExpr* e, MvState* st, long long mode) {
#line 443 "src/movecheck.tr"
    if (mv_null(e)) {
#line 443 "src/movecheck.tr"
        return;
    }
#line 444 "src/movecheck.tr"
    __auto_type _t2454 = (*e);
    if (_t2454.tag == HirExpr_EIdent) {
        __auto_type nm = _t2454.data.EIdent.name;
__auto_type ty = _t2454.data.EIdent.ty;
#line 446 "src/movecheck.tr"
        mv_use(cx, nm, st);
#line 447 "src/movecheck.tr"
        if (mv_tracked(cx, nm)) {
#line 448 "src/movecheck.tr"
            if (mv_is_move(cx, ty)) {
#line 448 "src/movecheck.tr"
                mv_mark(cx, nm, st);
            } else if (((mode == 2LL) && _tr_dict_contains(cx->clcaps, _tr_strz(nm)))) {
#line 449 "src/movecheck.tr"
                mv_consume_caps(cx, ((List_TrStr*)(uintptr_t)_tr_dict_get(cx->clcaps, _tr_strz(nm))), st);
            }
        }
    } else if (_t2454.tag == HirExpr_EClosure) {
        __auto_type caps = _t2454.data.EClosure.captures;
#line 451 "src/movecheck.tr"
        mv_expr(cx, e, st);
#line 452 "src/movecheck.tr"
        if ((mode == 2LL)) {
#line 452 "src/movecheck.tr"
            ({ List_TrStr* _act_t2456 = (mv_closure_caps(cx, caps)); mv_consume_caps(cx, _act_t2456, st); _tr_drop_val((void*)_act_t2456, ({ static const _TrDropDesc _tdd_t2457 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2457; })); });
        }
    } else if (_t2454.tag == HirExpr_ETuple) {
        __auto_type items = _t2454.data.ETuple.items;
#line 454 "src/movecheck.tr"
        long long i = 0LL;
#line 455 "src/movecheck.tr"
        while ((i < items->len)) {
#line 456 "src/movecheck.tr"
            mv_consume(cx, ((HirExpr*)List_ptr_get(items, i)), st, 2LL);
#line 457 "src/movecheck.tr"
            i = (i + 1LL);
        }
    } else if (1) {
        __auto_type _ = _t2454;
        mv_expr(cx, e, st);
    }
}

__attribute__((hot)) void mv_args(MvCtx* cx, List_ptr* args, List_i64* mask, MvState* st, TrStr cname) {
#line 461 "src/movecheck.tr"
    long long i = 0LL;
#line 462 "src/movecheck.tr"
    while ((i < args->len)) {
#line 463 "src/movecheck.tr"
        long long k = 0LL;
#line 464 "src/movecheck.tr"
        if ((i < mask->len)) {
#line 464 "src/movecheck.tr"
            k = List_i64_get(mask, i);
        }
#line 465 "src/movecheck.tr"
        if ((k == 0LL)) {
#line 465 "src/movecheck.tr"
            mv_expr(cx, ((HirExpr*)List_ptr_get(args, i)), st);
        } else {
#line 467 "src/movecheck.tr"
            TrStr _sfo_t2458 = cx->site;
            cx->site = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)((i + 1LL))))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("argument ", 9LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" of '", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cname)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(_sfo_t2458);
#line 468 "src/movecheck.tr"
            mv_consume(cx, ((HirExpr*)List_ptr_get(args, i)), st, k);
        }
#line 469 "src/movecheck.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void mv_items(MvCtx* cx, List_ptr* items, MvState* st) {
#line 472 "src/movecheck.tr"
    TrStr _sfo_t2459 = cx->site;
    cx->site = _tr_str_lit_len("a list/tuple/dict/set literal", 29LL);
    _tr_str_release(_sfo_t2459);
#line 473 "src/movecheck.tr"
    long long i = 0LL;
#line 474 "src/movecheck.tr"
    while ((i < items->len)) {
#line 475 "src/movecheck.tr"
        mv_consume(cx, ((HirExpr*)List_ptr_get(items, i)), st, 2LL);
#line 476 "src/movecheck.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void mv_expr(MvCtx* cx, HirExpr* e, MvState* st) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 479 "src/movecheck.tr"
    if (mv_null(e)) {
#line 479 "src/movecheck.tr"
        return;
    }
#line 480 "src/movecheck.tr"
    if (st->dead) {
#line 480 "src/movecheck.tr"
        return;
    }
#line 481 "src/movecheck.tr"
    __auto_type _t2460 = (*e);
    if (_t2460.tag == HirExpr_EIdent) {
        __auto_type nm = _t2460.data.EIdent.name;
        mv_use(cx, nm, st);
    } else if (_t2460.tag == HirExpr_EPropAccess) {
        __auto_type o = _t2460.data.EPropAccess.obj;
        mv_expr(cx, o, st);
    } else if (_t2460.tag == HirExpr_EBinOp) {
        __auto_type bop = _t2460.data.EBinOp.op;
__auto_type l = _t2460.data.EBinOp.left;
__auto_type r = _t2460.data.EBinOp.right;
#line 485 "src/movecheck.tr"
        mv_expr(cx, l, st);
#line 486 "src/movecheck.tr"
        if ((((_tr_str_eqv((bop), (_tr_str_lit_len("and", 3LL))) || _tr_str_eqv((bop), (_tr_str_lit_len("or", 2LL)))) || _tr_str_eqv((bop), (_tr_str_lit_len("&&", 2LL)))) || _tr_str_eqv((bop), (_tr_str_lit_len("||", 2LL))))) {
#line 488 "src/movecheck.tr"
            MvState* rs = MvState_copy(st);
#line 489 "src/movecheck.tr"
            mv_expr(cx, r, rs);
#line 490 "src/movecheck.tr"
            mv_merge(st, rs);
            _tr_obj_release(rs, _trdrop_MvState);
        } else {
#line 492 "src/movecheck.tr"
            mv_expr(cx, r, st);
        }
    } else if (_t2460.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t2460.data.EUnaryOp.expr;
        mv_expr(cx, x, st);
    } else if (_t2460.tag == HirExpr_ECall) {
        __auto_type callee = _t2460.data.ECall.callee;
__auto_type args = _t2460.data.ECall.args;
#line 495 "src/movecheck.tr"
        List_i64* mask = ((List_i64*)_tr_ar_coll((void*)(mv_all_mask(args->len, 0LL)), ({ static const _TrDropDesc _tdd_t2461 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2461; })));
#line 496 "src/movecheck.tr"
        TrStr cname = mv_callee_name(callee);
#line 497 "src/movecheck.tr"
        if ((!mv_null(callee))) {
#line 498 "src/movecheck.tr"
            __auto_type _t2462 = (*callee);
            if (_t2462.tag == HirExpr_EIdent) {
                __auto_type fnm = _t2462.data.EIdent.name;
#line 500 "src/movecheck.tr"
                if ((((_tr_str_eqv((fnm), (_tr_str_lit_len("Some", 4LL))) || _tr_str_eqv((fnm), (_tr_str_lit_len("Ok", 2LL)))) || _tr_str_eqv((fnm), (_tr_str_lit_len("Err", 3LL)))) || _tr_str_eqv((fnm), (_tr_str_lit_len("spawn", 5LL))))) {
#line 501 "src/movecheck.tr"
                    mask = ((List_i64*)_tr_ar_coll((void*)(mv_all_mask(args->len, 2LL)), ({ static const _TrDropDesc _tdd_t2463 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2463; })));
                } else if (mv_has(cx->declared, fnm)) {
#line 503 "src/movecheck.tr"
                    mv_use(cx, fnm, st);
                } else if (_tr_dict_contains(cx->sigs, _tr_strz(fnm))) {
#line 505 "src/movecheck.tr"
                    mask = ((List_i64*)_tr_ar_coll((void*)(mv_sig_mask(cx, fnm, args->len, false)), ({ static const _TrDropDesc _tdd_t2464 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2464; })));
                } else if ((_tr_dict_contains(cx->mv, _tr_strz(fnm)) && _tr_dict_contains(cx->old, _tr_strz(fnm)))) {
#line 507 "src/movecheck.tr"
                    if (({ TrStr _dkt_t2465 = (_tr_strx_concatv((fnm), (_tr_str_lit_len(".init", 5LL)))); __auto_type _wr = (_tr_dict_contains(cx->sigs, _tr_strz(_dkt_t2465))); _tr_str_release(_dkt_t2465); _wr; })) {
#line 507 "src/movecheck.tr"
                        mask = ({ TrStr _at_t2467 = (_tr_strx_concatv((fnm), (_tr_str_lit_len(".init", 5LL)))); __auto_type _wr = (((List_i64*)_tr_ar_coll((void*)(mv_sig_mask(cx, _at_t2467, args->len, false)), ({ static const _TrDropDesc _tdd_t2466 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2466; })))); _tr_str_release(_at_t2467); _wr; });
                    } else {
#line 508 "src/movecheck.tr"
                        mask = ((List_i64*)_tr_ar_coll((void*)(mv_all_mask(args->len, 2LL)), ({ static const _TrDropDesc _tdd_t2468 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2468; })));
                    }
                }
            } else if (_t2462.tag == HirExpr_EPropAccess) {
                __auto_type co = _t2462.data.EPropAccess.obj;
__auto_type cv = _t2462.data.EPropAccess.prop;
#line 510 "src/movecheck.tr"
                TrStr sb = mv_static_base(cx, co);
#line 511 "src/movecheck.tr"
                if ((!_tr_str_eqv((sb), (_tr_str_lit_len("", 0LL))))) {
#line 511 "src/movecheck.tr"
                    mask = ((List_i64*)_tr_ar_coll((void*)(mv_mask_static(cx, sb, cv, args->len)), ({ static const _TrDropDesc _tdd_t2469 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2469; })));
                } else {
#line 513 "src/movecheck.tr"
                    mv_expr(cx, callee, st);
#line 514 "src/movecheck.tr"
                    mask = ({ TrStr _apt_t2471 = _tr_str_retain(hir_expr_type(co)->name); __auto_type _wr = (((List_i64*)_tr_ar_coll((void*)(mv_mask_method(cx, _apt_t2471, cv, args->len)), ({ static const _TrDropDesc _tdd_t2470 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2470; })))); _tr_str_release(_apt_t2471); _wr; });
                }
                _tr_str_release(sb);
            } else if (1) {
                __auto_type _ = _t2462;
                mv_expr(cx, callee, st);
            }
        }
#line 516 "src/movecheck.tr"
        mv_args(cx, args, mask, st, cname);
        _tr_str_release(cname);
    } else if (_t2460.tag == HirExpr_EMethodCall) {
        __auto_type o = _t2460.data.EMethodCall.obj;
__auto_type m = _t2460.data.EMethodCall.method;
__auto_type args = _t2460.data.EMethodCall.args;
#line 518 "src/movecheck.tr"
        TrStr cname2 = _tr_str_retain(m);
#line 519 "src/movecheck.tr"
        TrStr sb2 = mv_static_base(cx, o);
#line 520 "src/movecheck.tr"
        List_i64* mask2 = ((List_i64*)_tr_ar_coll((void*)(mv_all_mask(args->len, 0LL)), ({ static const _TrDropDesc _tdd_t2472 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2472; })));
#line 521 "src/movecheck.tr"
        if (((!_tr_str_eqv((sb2), (_tr_str_lit_len("", 0LL)))) && (((((_tr_dict_contains(cx->mv, _tr_strz(sb2)) || mv_ctor_type(sb2)) || _tr_str_eqv((sb2), (_tr_str_lit_len("Thread", 6LL)))) || _tr_str_eqv((sb2), (_tr_str_lit_len("ThreadPool", 10LL)))) || _tr_str_eqv((sb2), (_tr_str_lit_len("Option", 6LL)))) || _tr_str_eqv((sb2), (_tr_str_lit_len("Result", 6LL)))))) {
#line 522 "src/movecheck.tr"
            mask2 = ((List_i64*)_tr_ar_coll((void*)(mv_mask_static(cx, sb2, m, args->len)), ({ static const _TrDropDesc _tdd_t2473 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2473; })));
        } else {
#line 524 "src/movecheck.tr"
            mv_expr(cx, o, st);
#line 525 "src/movecheck.tr"
            TrStr rt = _tr_str_retain(hir_expr_type(o)->name);
#line 526 "src/movecheck.tr"
            mask2 = ((List_i64*)_tr_ar_coll((void*)(mv_mask_method(cx, rt, m, args->len)), ({ static const _TrDropDesc _tdd_t2474 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2474; })));
            _tr_str_release(rt);
        }
#line 527 "src/movecheck.tr"
        mv_args(cx, args, mask2, st, cname2);
        _tr_str_release(cname2);
        _tr_str_release(sb2);
    } else if (_t2460.tag == HirExpr_EIndex) {
        __auto_type o = _t2460.data.EIndex.obj;
__auto_type i = _t2460.data.EIndex._tr_v_index;
#line 529 "src/movecheck.tr"
        mv_expr(cx, o, st);
#line 530 "src/movecheck.tr"
        mv_expr(cx, i, st);
    } else if (_t2460.tag == HirExpr_ECast) {
        __auto_type x = _t2460.data.ECast.expr;
        mv_expr(cx, x, st);
    } else if (_t2460.tag == HirExpr_EFString) {
        __auto_type parts = _t2460.data.EFString.parts;
#line 533 "src/movecheck.tr"
        long long pi = 0LL;
#line 534 "src/movecheck.tr"
        while ((pi < parts->len)) {
#line 535 "src/movecheck.tr"
            HirFStringPart* part = ((HirFStringPart*)List_ptr_get(parts, pi));
#line 536 "src/movecheck.tr"
            if (part->is_expr) {
#line 537 "src/movecheck.tr"
                mv_expr(cx, part->expr, st);
#line 538 "src/movecheck.tr"
                mv_exprs(cx, part->spec_args, st);
            }
#line 539 "src/movecheck.tr"
            pi = (pi + 1LL);
        }
    } else if (_t2460.tag == HirExpr_ETryExpr) {
        __auto_type x = _t2460.data.ETryExpr.expr;
        mv_expr(cx, x, st);
    } else if (_t2460.tag == HirExpr_EClosure) {
        __auto_type caps = _t2460.data.EClosure.captures;
#line 542 "src/movecheck.tr"
        long long ci = 0LL;
#line 543 "src/movecheck.tr"
        while ((ci < caps->len)) {
#line 544 "src/movecheck.tr"
            ({ TrStr _apt_t2475 = _tr_str_retain(((HirParam*)List_ptr_get(caps, ci))->name); mv_use(cx, _apt_t2475, st); _tr_str_release(_apt_t2475); });
#line 545 "src/movecheck.tr"
            ci = (ci + 1LL);
        }
    } else if (_t2460.tag == HirExpr_ESuperMethodCall) {
        __auto_type args = _t2460.data.ESuperMethodCall.args;
        mv_exprs(cx, args, st);
    } else if (_t2460.tag == HirExpr_EList) {
        __auto_type items = _t2460.data.EList.items;
        mv_items(cx, items, st);
    } else if (_t2460.tag == HirExpr_ESet) {
        __auto_type items = _t2460.data.ESet.items;
        mv_items(cx, items, st);
    } else if (_t2460.tag == HirExpr_ETuple) {
        __auto_type items = _t2460.data.ETuple.items;
        mv_items(cx, items, st);
    } else if (_t2460.tag == HirExpr_EDict) {
        __auto_type keys = _t2460.data.EDict.keys;
__auto_type vals = _t2460.data.EDict.vals;
#line 551 "src/movecheck.tr"
        mv_items(cx, keys, st);
#line 552 "src/movecheck.tr"
        mv_items(cx, vals, st);
    } else if (_t2460.tag == HirExpr_EListComp) {
        __auto_type el = _t2460.data.EListComp.element;
__auto_type gens = _t2460.data.EListComp.generators;
#line 554 "src/movecheck.tr"
        long long gi = 0LL;
#line 555 "src/movecheck.tr"
        while ((gi < gens->len)) {
#line 556 "src/movecheck.tr"
            mv_expr(cx, (*((HirComprehension**)List_ptr_get(gens, gi)))->iter, st);
#line 557 "src/movecheck.tr"
            gi = (gi + 1LL);
        }
    } else if (_t2460.tag == HirExpr_EGeneratorExpr) {
        __auto_type el2 = _t2460.data.EGeneratorExpr.element;
__auto_type gens2 = _t2460.data.EGeneratorExpr.generators;
#line 559 "src/movecheck.tr"
        long long gj = 0LL;
#line 560 "src/movecheck.tr"
        while ((gj < gens2->len)) {
#line 561 "src/movecheck.tr"
            mv_expr(cx, (*((HirComprehension**)List_ptr_get(gens2, gj)))->iter, st);
#line 562 "src/movecheck.tr"
            gj = (gj + 1LL);
        }
    } else if (_t2460.tag == HirExpr_ESlice) {
        __auto_type a = _t2460.data.ESlice.start;
__auto_type b = _t2460.data.ESlice.stop;
__auto_type c = _t2460.data.ESlice.step;
#line 564 "src/movecheck.tr"
        mv_expr(cx, a, st);
#line 565 "src/movecheck.tr"
        mv_expr(cx, b, st);
#line 566 "src/movecheck.tr"
        mv_expr(cx, c, st);
    } else if (_t2460.tag == HirExpr_EAwait) {
        __auto_type x = _t2460.data.EAwait.expr;
        mv_expr(cx, x, st);
    } else if (_t2460.tag == HirExpr_EAwaitTimeout) {
        __auto_type x = _t2460.data.EAwaitTimeout.expr;
__auto_type t = _t2460.data.EAwaitTimeout.timeout_ms;
#line 569 "src/movecheck.tr"
        mv_expr(cx, x, st);
#line 570 "src/movecheck.tr"
        mv_expr(cx, t, st);
    } else if (_t2460.tag == HirExpr_EYield) {
        __auto_type x = _t2460.data.EYield.expr;
        mv_expr(cx, x, st);
    } else if (_t2460.tag == HirExpr_ERange) {
        __auto_type a2 = _t2460.data.ERange.start;
__auto_type b2 = _t2460.data.ERange.end;
#line 573 "src/movecheck.tr"
        mv_expr(cx, a2, st);
#line 574 "src/movecheck.tr"
        mv_expr(cx, b2, st);
    } else if (_t2460.tag == HirExpr_EIfElse) {
        __auto_type c2 = _t2460.data.EIfElse.cond;
__auto_type t2 = _t2460.data.EIfElse.then_e;
__auto_type f2 = _t2460.data.EIfElse.else_e;
#line 576 "src/movecheck.tr"
        mv_expr(cx, c2, st);
#line 577 "src/movecheck.tr"
        MvState* s1 = MvState_copy(st);
#line 578 "src/movecheck.tr"
        MvState* s2 = MvState_copy(st);
#line 579 "src/movecheck.tr"
        mv_expr(cx, t2, s1);
#line 580 "src/movecheck.tr"
        mv_expr(cx, f2, s2);
#line 581 "src/movecheck.tr"
        s1->dead = false;
#line 582 "src/movecheck.tr"
        s2->dead = false;
#line 583 "src/movecheck.tr"
        mv_assign_from(st, s1);
#line 584 "src/movecheck.tr"
        mv_merge(st, s2);
        _tr_obj_release(s1, _trdrop_MvState);
        _tr_obj_release(s2, _trdrop_MvState);
    } else if (_t2460.tag == HirExpr_EDo) {
        __auto_type body = _t2460.data.EDo.body;
        mv_branchy_block(cx, body, st);
    } else if (_t2460.tag == HirExpr_ELoop) {
        __auto_type body2 = _t2460.data.ELoop.body;
        mv_branchy_block(cx, body2, st);
    } else if (_t2460.tag == HirExpr_EWhileExpr) {
        __auto_type c3 = _t2460.data.EWhileExpr.cond;
__auto_type body3 = _t2460.data.EWhileExpr.body;
__auto_type eb = _t2460.data.EWhileExpr.else_body;
#line 588 "src/movecheck.tr"
        mv_expr(cx, c3, st);
#line 589 "src/movecheck.tr"
        mv_branchy_block(cx, body3, st);
#line 590 "src/movecheck.tr"
        mv_branchy_block(cx, eb, st);
    } else if (_t2460.tag == HirExpr_EMatchExpr) {
        __auto_type subj = _t2460.data.EMatchExpr.subj;
__auto_type arms = _t2460.data.EMatchExpr.arms;
#line 592 "src/movecheck.tr"
        mv_expr(cx, subj, st);
#line 593 "src/movecheck.tr"
        bool first = true;
#line 594 "src/movecheck.tr"
        MvState* acc = MvState_init();
#line 595 "src/movecheck.tr"
        acc->dead = true;
#line 596 "src/movecheck.tr"
        long long ai = 0LL;
#line 597 "src/movecheck.tr"
        while ((ai < arms->len)) {
#line 598 "src/movecheck.tr"
            HirMatchArm* a = ((HirMatchArm*)List_ptr_get(arms, ai));
#line 599 "src/movecheck.tr"
            MvState* c4 = MvState_copy(st);
#line 600 "src/movecheck.tr"
            mv_pat(cx, a->pat, c4);
#line 601 "src/movecheck.tr"
            mv_expr(cx, a->guard, c4);
#line 602 "src/movecheck.tr"
            mv_block(cx, a->body, c4);
#line 603 "src/movecheck.tr"
            mv_merge(acc, c4);
#line 604 "src/movecheck.tr"
            ai = (ai + 1LL);
            _tr_obj_release(c4, _trdrop_MvState);
        }
#line 605 "src/movecheck.tr"
        if ((arms->len > 0LL)) {
#line 605 "src/movecheck.tr"
            mv_assign_from(st, acc);
        }
        _tr_obj_release(acc, _trdrop_MvState);
    } else if (_t2460.tag == HirExpr_ETry) {
        __auto_type tb = _t2460.data.ETry.try_body;
__auto_type catches = _t2460.data.ETry.catches;
__auto_type fb = _t2460.data.ETry.finally_b;
#line 607 "src/movecheck.tr"
        mv_branchy_block(cx, tb, st);
#line 608 "src/movecheck.tr"
        long long ti = 0LL;
#line 609 "src/movecheck.tr"
        while ((ti < catches->len)) {
#line 610 "src/movecheck.tr"
            ({ TrStr _apt_t2476 = _tr_str_retain((*((HirCatchClause**)List_ptr_get(catches, ti)))->err_name); mv_declare(cx, _apt_t2476, st); _tr_str_release(_apt_t2476); });
#line 611 "src/movecheck.tr"
            mv_branchy_block(cx, (*((HirCatchClause**)List_ptr_get(catches, ti)))->body, st);
#line 612 "src/movecheck.tr"
            ti = (ti + 1LL);
        }
#line 613 "src/movecheck.tr"
        mv_branchy_block(cx, fb, st);
    } else if (1) {
        __auto_type _ = _t2460;
        /* pass */
    }
}

__attribute__((hot)) void mv_pat_names(Pattern p, List_TrStr* out) {
#line 617 "src/movecheck.tr"
    __auto_type _t2477 = p;
    if (_t2477.tag == Pattern_PBind) {
        __auto_type n = _t2477.data.PBind.name;
        List_TrStr_append(out, n);
    } else if (_t2477.tag == Pattern_PVariantBind) {
        __auto_type f = _t2477.data.PVariantBind.field;
        List_TrStr_append(out, f);
    } else if (_t2477.tag == Pattern_PVariantBindMany) {
        __auto_type fs = _t2477.data.PVariantBindMany.fields;
#line 621 "src/movecheck.tr"
        long long i = 0LL;
#line 622 "src/movecheck.tr"
        while ((i < fs->len)) {
#line 623 "src/movecheck.tr"
            ({ TrStr _at_t2478 = (List_TrStr_get(fs, i)); List_TrStr_append(out, _at_t2478); _tr_str_release(_at_t2478); });
#line 624 "src/movecheck.tr"
            i = (i + 1LL);
        }
    } else if (_t2477.tag == Pattern_PTuple) {
        __auto_type a = _t2477.data.PTuple.first;
__auto_type b = _t2477.data.PTuple.second;
#line 626 "src/movecheck.tr"
        List_TrStr_append(out, a);
#line 627 "src/movecheck.tr"
        List_TrStr_append(out, b);
    } else if (_t2477.tag == Pattern_POr) {
        __auto_type ps = _t2477.data.POr.patterns;
#line 629 "src/movecheck.tr"
        long long j = 0LL;
#line 630 "src/movecheck.tr"
        while ((j < ps->len)) {
#line 631 "src/movecheck.tr"
            mv_pat_names(List_Pattern_get(ps, j), out);
#line 632 "src/movecheck.tr"
            j = (j + 1LL);
        }
    } else if (1) {
        __auto_type _ = _t2477;
        /* pass */
    }
}

__attribute__((hot)) void mv_pat(MvCtx* cx, Pattern p, MvState* st) {
#line 636 "src/movecheck.tr"
    List_TrStr* names = (void*)List_TrStr_new();
#line 637 "src/movecheck.tr"
    mv_pat_names(p, names);
#line 638 "src/movecheck.tr"
    long long i = 0LL;
#line 639 "src/movecheck.tr"
    while ((i < names->len)) {
#line 640 "src/movecheck.tr"
        ({ TrStr _at_t2479 = (List_TrStr_get(names, i)); mv_declare(cx, _at_t2479, st); _tr_str_release(_at_t2479); });
#line 641 "src/movecheck.tr"
        i = (i + 1LL);
    }
    List_TrStr_free(names);
}

__attribute__((hot)) void mv_exit_loop_ctx(MvCtx* cx, MvState* brk_out, MvState* cnt_out) {
#line 646 "src/movecheck.tr"
    long long bb = List_i64_get(cx->brk_base, (cx->brk_base->len - 1LL));
#line 647 "src/movecheck.tr"
    List_i64_pop(cx->brk_base);
#line 648 "src/movecheck.tr"
    while ((cx->brk->len > bb)) {
#line 649 "src/movecheck.tr"
        mv_merge(brk_out, ((MvState*)List_ptr_get(cx->brk, (cx->brk->len - 1LL))));
#line 650 "src/movecheck.tr"
        ((MvState*)List_ptr_pop(cx->brk));
    }
#line 651 "src/movecheck.tr"
    long long cb = List_i64_get(cx->cnt_base, (cx->cnt_base->len - 1LL));
#line 652 "src/movecheck.tr"
    List_i64_pop(cx->cnt_base);
#line 653 "src/movecheck.tr"
    while ((cx->cnt->len > cb)) {
#line 654 "src/movecheck.tr"
        mv_merge(cnt_out, ((MvState*)List_ptr_get(cx->cnt, (cx->cnt->len - 1LL))));
#line 655 "src/movecheck.tr"
        ((MvState*)List_ptr_pop(cx->cnt));
    }
}

__attribute__((hot)) void mv_loop(MvCtx* cx, MvState* st, HirExpr* cond, List_TrStr* lvs, HirBlock* body, bool always) {
#line 658 "src/movecheck.tr"
    MvState* entry = MvState_copy(st);
#line 659 "src/movecheck.tr"
    MvState* head = MvState_copy(entry);
#line 660 "src/movecheck.tr"
    long long pass_i = 0LL;
#line 661 "src/movecheck.tr"
    MvState* exit_st = MvState_init();
#line 662 "src/movecheck.tr"
    exit_st->dead = true;
#line 663 "src/movecheck.tr"
    while ((pass_i < 2LL)) {
#line 664 "src/movecheck.tr"
        MvState* s = MvState_copy(head);
#line 665 "src/movecheck.tr"
        mv_expr(cx, cond, s);
#line 666 "src/movecheck.tr"
        MvState* after_cond = MvState_copy(s);
#line 667 "src/movecheck.tr"
        long long li = 0LL;
#line 668 "src/movecheck.tr"
        while ((li < lvs->len)) {
#line 669 "src/movecheck.tr"
            ({ TrStr _at_t2480 = (List_TrStr_get(lvs, li)); mv_declare(cx, _at_t2480, s); _tr_str_release(_at_t2480); });
#line 670 "src/movecheck.tr"
            li = (li + 1LL);
        }
#line 671 "src/movecheck.tr"
        List_i64_append(cx->brk_base, cx->brk->len);
#line 672 "src/movecheck.tr"
        List_i64_append(cx->cnt_base, cx->cnt->len);
#line 673 "src/movecheck.tr"
        mv_block(cx, body, s);
#line 674 "src/movecheck.tr"
        MvState* bo = MvState_init();
#line 675 "src/movecheck.tr"
        bo->dead = true;
#line 676 "src/movecheck.tr"
        MvState* co = MvState_init();
#line 677 "src/movecheck.tr"
        co->dead = true;
#line 678 "src/movecheck.tr"
        mv_exit_loop_ctx(cx, bo, co);
#line 679 "src/movecheck.tr"
        MvState* back = MvState_copy(s);
#line 680 "src/movecheck.tr"
        mv_merge(back, co);
#line 681 "src/movecheck.tr"
        if ((pass_i == 0LL)) {
#line 682 "src/movecheck.tr"
            MvState* _cltmp_t2481 = MvState_copy(entry);
            _tr_obj_release(head, _trdrop_MvState);
            head = _cltmp_t2481;
#line 683 "src/movecheck.tr"
            if ((!back->dead)) {
#line 684 "src/movecheck.tr"
                long long bi = 0LL;
#line 685 "src/movecheck.tr"
                while ((bi < back->any->len)) {
#line 686 "src/movecheck.tr"
                    TrStr bn = List_TrStr_get(back->any, bi);
#line 687 "src/movecheck.tr"
                    if ((!mv_has(entry->any, bn))) {
#line 687 "src/movecheck.tr"
                        mv_add(head->lp, bn);
                    }
#line 688 "src/movecheck.tr"
                    bi = (bi + 1LL);
                    _tr_str_release(bn);
                }
            }
#line 689 "src/movecheck.tr"
            mv_merge(head, back);
        } else {
#line 691 "src/movecheck.tr"
            if ((!always)) {
#line 691 "src/movecheck.tr"
                mv_merge(exit_st, after_cond);
            }
#line 692 "src/movecheck.tr"
            mv_merge(exit_st, bo);
        }
#line 693 "src/movecheck.tr"
        pass_i = (pass_i + 1LL);
        _tr_obj_release(s, _trdrop_MvState);
        _tr_obj_release(after_cond, _trdrop_MvState);
        _tr_obj_release(bo, _trdrop_MvState);
        _tr_obj_release(co, _trdrop_MvState);
        _tr_obj_release(back, _trdrop_MvState);
    }
#line 694 "src/movecheck.tr"
    mv_assign_from(st, exit_st);
    _tr_obj_release(entry, _trdrop_MvState);
    _tr_obj_release(head, _trdrop_MvState);
    _tr_obj_release(exit_st, _trdrop_MvState);
}

__attribute__((hot)) void mv_bind_rhs(MvCtx* cx, HirExpr* val, MvState* st) {
#line 699 "src/movecheck.tr"
    if (mv_null(val)) {
#line 699 "src/movecheck.tr"
        return;
    }
#line 700 "src/movecheck.tr"
    TrStr _sfo_t2482 = cx->site;
    cx->site = _tr_str_lit_len("a binding transfer (`b = a`)", 28LL);
    _tr_str_release(_sfo_t2482);
#line 701 "src/movecheck.tr"
    __auto_type _t2483 = (*val);
    if (_t2483.tag == HirExpr_EIdent) {
        __auto_type nm = _t2483.data.EIdent.name;
__auto_type ty = _t2483.data.EIdent.ty;
#line 703 "src/movecheck.tr"
        mv_use(cx, nm, st);
#line 704 "src/movecheck.tr"
        if (((mv_tracked(cx, nm) && mv_is_move(cx, ty)) && (!_tr_dict_contains(cx->old, _tr_strz(ty->name))))) {
#line 704 "src/movecheck.tr"
            mv_mark(cx, nm, st);
        }
    } else if (1) {
        __auto_type _ = _t2483;
        mv_expr(cx, val, st);
    }
}

__attribute__((hot)) void mv_note_closure(MvCtx* cx, TrStr nm, HirExpr* val) {
#line 708 "src/movecheck.tr"
    if (mv_null(val)) {
#line 708 "src/movecheck.tr"
        return;
    }
#line 709 "src/movecheck.tr"
    __auto_type _t2484 = (*val);
    if (_t2484.tag == HirExpr_EClosure) {
        __auto_type caps = _t2484.data.EClosure.captures;
#line 711 "src/movecheck.tr"
        ({ __auto_type _ordc_t2486 = (mv_closure_caps(cx, caps)); _tr_dict_set(cx->clcaps, _tr_strz(nm), _ordc_t2486); });
    } else if (1) {
        __auto_type _ = _t2484;
        /* pass */
    }
}

__attribute__((hot)) void mv_stmt(MvCtx* cx, HirStmt* sp, MvState* st) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 715 "src/movecheck.tr"
    if (st->dead) {
#line 715 "src/movecheck.tr"
        return;
    }
#line 716 "src/movecheck.tr"
    __auto_type _t2487 = (*sp);
    if (_t2487.tag == HirStmt_SLineMarker) {
        __auto_type n = _t2487.data.SLineMarker.n;
        cx->line = n;
    } else if (_t2487.tag == HirStmt_SExpr) {
        __auto_type e = _t2487.data.SExpr.expr;
        mv_expr(cx, e, st);
    } else if (_t2487.tag == HirStmt_SLet) {
        __auto_type nm = _t2487.data.SLet.name;
__auto_type ty = _t2487.data.SLet.ty;
__auto_type val = _t2487.data.SLet.val;
#line 720 "src/movecheck.tr"
        if (ty->is_borrow) {
#line 720 "src/movecheck.tr"
            mv_expr(cx, val, st);
        } else {
#line 721 "src/movecheck.tr"
            mv_bind_rhs(cx, val, st);
        }
#line 722 "src/movecheck.tr"
        if ((mv_has(cx->declared, nm) && (cx->sh_base->len > 1LL))) {
#line 723 "src/movecheck.tr"
            long long bits = 0LL;
#line 724 "src/movecheck.tr"
            if (mv_has(st->any, nm)) {
#line 724 "src/movecheck.tr"
                bits = (bits + 1LL);
            }
#line 725 "src/movecheck.tr"
            if (mv_has(st->all, nm)) {
#line 725 "src/movecheck.tr"
                bits = (bits + 2LL);
            }
#line 726 "src/movecheck.tr"
            if (mv_has(st->lp, nm)) {
#line 726 "src/movecheck.tr"
                bits = (bits + 4LL);
            }
#line 727 "src/movecheck.tr"
            List_TrStr_append(cx->sh_name, nm);
#line 728 "src/movecheck.tr"
            List_i64_append(cx->sh_bits, bits);
        }
#line 729 "src/movecheck.tr"
        mv_declare(cx, nm, st);
#line 730 "src/movecheck.tr"
        mv_note_closure(cx, nm, val);
    } else if (_t2487.tag == HirStmt_SMultiLet) {
        __auto_type names = _t2487.data.SMultiLet.names;
__auto_type val = _t2487.data.SMultiLet.val;
#line 732 "src/movecheck.tr"
        mv_expr(cx, val, st);
#line 733 "src/movecheck.tr"
        long long ni = 0LL;
#line 734 "src/movecheck.tr"
        while ((ni < names->len)) {
#line 735 "src/movecheck.tr"
            ({ TrStr _at_t2488 = (List_TrStr_get(names, ni)); mv_declare(cx, _at_t2488, st); _tr_str_release(_at_t2488); });
#line 736 "src/movecheck.tr"
            ni = (ni + 1LL);
        }
    } else if (_t2487.tag == HirStmt_SAssign) {
        __auto_type tgt = _t2487.data.SAssign.target;
__auto_type val = _t2487.data.SAssign.val;
#line 738 "src/movecheck.tr"
        if (mv_null(tgt)) {
#line 739 "src/movecheck.tr"
            mv_expr(cx, val, st);
        } else {
#line 741 "src/movecheck.tr"
            __auto_type _t2489 = (*tgt);
            if (_t2489.tag == HirExpr_EIdent) {
                __auto_type tn = _t2489.data.EIdent.name;
#line 743 "src/movecheck.tr"
                mv_bind_rhs(cx, val, st);
#line 744 "src/movecheck.tr"
                if (mv_tracked(cx, tn)) {
#line 745 "src/movecheck.tr"
                    mv_reinit(cx, tn, st);
#line 746 "src/movecheck.tr"
                    mv_note_closure(cx, tn, val);
                }
            } else if (_t2489.tag == HirExpr_ETuple) {
                __auto_type titems = _t2489.data.ETuple.items;
#line 749 "src/movecheck.tr"
                mv_expr(cx, val, st);
#line 750 "src/movecheck.tr"
                long long tti = 0LL;
#line 751 "src/movecheck.tr"
                while ((tti < titems->len)) {
#line 752 "src/movecheck.tr"
                    if ((!mv_null(((HirExpr*)List_ptr_get(titems, tti))))) {
#line 753 "src/movecheck.tr"
                        __auto_type _t2490 = (*((HirExpr*)List_ptr_get(titems, tti)));
                        if (_t2490.tag == HirExpr_EIdent) {
                            __auto_type tin = _t2490.data.EIdent.name;
                            mv_reinit(cx, tin, st);
                        } else if (1) {
                            __auto_type _ = _t2490;
                            mv_expr(cx, ((HirExpr*)List_ptr_get(titems, tti)), st);
                        }
                    }
#line 756 "src/movecheck.tr"
                    tti = (tti + 1LL);
                }
            } else if (1) {
                __auto_type _ = _t2489;
#line 759 "src/movecheck.tr"
                mv_expr(cx, tgt, st);
#line 760 "src/movecheck.tr"
                TrStr _sfo_t2491 = cx->site;
                cx->site = _tr_str_lit_len("a field/element store", 21LL);
                _tr_str_release(_sfo_t2491);
#line 761 "src/movecheck.tr"
                mv_consume(cx, val, st, 2LL);
            }
        }
    } else if (_t2487.tag == HirStmt_SReturn) {
        __auto_type v = _t2487.data.SReturn.val;
#line 763 "src/movecheck.tr"
        if (mv_null(v)) {
#line 763 "src/movecheck.tr"
            /* pass */
        } else {
#line 765 "src/movecheck.tr"
            __auto_type _t2492 = (*v);
            if (_t2492.tag == HirExpr_EClosure) {
                __auto_type caps = _t2492.data.EClosure.captures;
#line 767 "src/movecheck.tr"
                mv_expr(cx, v, st);
#line 768 "src/movecheck.tr"
                ({ List_TrStr* _act_t2494 = (mv_closure_caps(cx, caps)); mv_consume_caps(cx, _act_t2494, st); _tr_drop_val((void*)_act_t2494, ({ static const _TrDropDesc _tdd_t2495 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2495; })); });
            } else if (1) {
                __auto_type _ = _t2492;
#line 770 "src/movecheck.tr"
                TrStr _sfo_t2496 = cx->site;
                cx->site = _tr_str_lit_len("a return", 8LL);
                _tr_str_release(_sfo_t2496);
#line 771 "src/movecheck.tr"
                mv_consume(cx, v, st, 2LL);
            }
        }
#line 772 "src/movecheck.tr"
        st->dead = true;
    } else if (_t2487.tag == HirStmt_SRaise) {
        __auto_type v = _t2487.data.SRaise.val;
#line 774 "src/movecheck.tr"
        mv_expr(cx, v, st);
#line 775 "src/movecheck.tr"
        st->dead = true;
    } else if (_t2487.tag == HirStmt_SDefer) {
        __auto_type ds = _t2487.data.SDefer.stmt;
#line 777 "src/movecheck.tr"
        List_TrStr* ids = (void*)List_TrStr_new();
#line 778 "src/movecheck.tr"
        __auto_type _t2497 = (*ds);
        if (_t2497.tag == HirStmt_SExpr) {
            __auto_type de = _t2497.data.SExpr.expr;
            mv_idents(de, ids);
        } else if (_t2497.tag == HirStmt_SAssign) {
            __auto_type dt = _t2497.data.SAssign.target;
__auto_type dv = _t2497.data.SAssign.val;
#line 781 "src/movecheck.tr"
            mv_idents(dt, ids);
#line 782 "src/movecheck.tr"
            mv_idents(dv, ids);
        } else if (1) {
            __auto_type _ = _t2497;
            /* pass */
        }
#line 784 "src/movecheck.tr"
        long long di = 0LL;
#line 785 "src/movecheck.tr"
        while ((di < ids->len)) {
#line 786 "src/movecheck.tr"
            if (({ TrStr _at_t2498 = (List_TrStr_get(ids, di)); __auto_type _wr = (mv_tracked(cx, _at_t2498)); _tr_str_release(_at_t2498); _wr; })) {
#line 786 "src/movecheck.tr"
                ({ __auto_type _ord_t2500 = (cx->defers); TrStr _at_t2499 = (List_TrStr_get(ids, di)); mv_add(_ord_t2500, _at_t2499); _tr_str_release(_at_t2499); });
            }
#line 787 "src/movecheck.tr"
            di = (di + 1LL);
        }
        List_TrStr_free(ids);
    } else if (_t2487.tag == HirStmt_SBreak) {
        __auto_type v = _t2487.data.SBreak.val;
#line 789 "src/movecheck.tr"
        mv_expr(cx, v, st);
#line 790 "src/movecheck.tr"
        if ((cx->brk_base->len > 0LL)) {
#line 790 "src/movecheck.tr"
            ({ MvState* _ord_t2501 = (MvState_copy(st)); List_ptr_append(cx->brk, _tr_obj_retain(_ord_t2501)); _tr_obj_release(_ord_t2501, _trdrop_MvState); });
        }
#line 791 "src/movecheck.tr"
        st->dead = true;
    } else if (_t2487.tag == HirStmt_SContinue) {
#line 793 "src/movecheck.tr"
        if ((cx->cnt_base->len > 0LL)) {
#line 793 "src/movecheck.tr"
            ({ MvState* _ord_t2502 = (MvState_copy(st)); List_ptr_append(cx->cnt, _tr_obj_retain(_ord_t2502)); _tr_obj_release(_ord_t2502, _trdrop_MvState); });
        }
#line 794 "src/movecheck.tr"
        st->dead = true;
    } else if (_t2487.tag == HirStmt_SUnsafe) {
        __auto_type body = _t2487.data.SUnsafe.body;
#line 796 "src/movecheck.tr"
        cx->unsafe_depth = (cx->unsafe_depth + 1LL);
#line 797 "src/movecheck.tr"
        mv_block(cx, body, st);
#line 798 "src/movecheck.tr"
        cx->unsafe_depth = (cx->unsafe_depth - 1LL);
    } else if (_t2487.tag == HirStmt_SIf) {
        __auto_type cond = _t2487.data.SIf.cond;
__auto_type tb = _t2487.data.SIf.then_b;
__auto_type eb = _t2487.data.SIf.else_b;
#line 800 "src/movecheck.tr"
        mv_expr(cx, cond, st);
#line 801 "src/movecheck.tr"
        MvState* s1 = MvState_copy(st);
#line 802 "src/movecheck.tr"
        MvState* s2 = MvState_copy(st);
#line 803 "src/movecheck.tr"
        mv_block(cx, tb, s1);
#line 804 "src/movecheck.tr"
        mv_block(cx, eb, s2);
#line 805 "src/movecheck.tr"
        mv_assign_from(st, s1);
#line 806 "src/movecheck.tr"
        mv_merge(st, s2);
        _tr_obj_release(s1, _trdrop_MvState);
        _tr_obj_release(s2, _trdrop_MvState);
    } else if (_t2487.tag == HirStmt_SWhile) {
        __auto_type cond = _t2487.data.SWhile.cond;
__auto_type body = _t2487.data.SWhile.body;
#line 808 "src/movecheck.tr"
        bool always = false;
#line 809 "src/movecheck.tr"
        if ((!mv_null(cond))) {
#line 810 "src/movecheck.tr"
            __auto_type _t2503 = (*cond);
            if (_t2503.tag == HirExpr_ELitBool) {
                __auto_type bv = _t2503.data.ELitBool.val;
                always = bv;
            } else if (1) {
                __auto_type _ = _t2503;
                /* pass */
            }
        }
#line 813 "src/movecheck.tr"
        ({ List_TrStr* _act_t2505 = ((void*)List_TrStr_new()); mv_loop(cx, st, cond, _act_t2505, body, always); _tr_drop_val((void*)_act_t2505, ({ static const _TrDropDesc _tdd_t2506 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2506; })); });
    } else if (_t2487.tag == HirStmt_SFor) {
        __auto_type var = _t2487.data.SFor.var;
__auto_type it = _t2487.data.SFor.iter;
__auto_type body = _t2487.data.SFor.body;
#line 815 "src/movecheck.tr"
        mv_expr(cx, it, st);
#line 816 "src/movecheck.tr"
        List_TrStr* lv = (void*)List_TrStr_new();
#line 817 "src/movecheck.tr"
        List_TrStr_append(lv, var);
#line 818 "src/movecheck.tr"
        mv_add(cx->declared, var);
#line 819 "src/movecheck.tr"
        mv_loop(cx, st, (HirExpr*)(0LL), lv, body, false);
        List_TrStr_free(lv);
    } else if (_t2487.tag == HirStmt_SForUnpack) {
        __auto_type vars = _t2487.data.SForUnpack.vars;
__auto_type it = _t2487.data.SForUnpack.iter;
__auto_type body = _t2487.data.SForUnpack.body;
#line 821 "src/movecheck.tr"
        mv_expr(cx, it, st);
#line 822 "src/movecheck.tr"
        long long vi = 0LL;
#line 823 "src/movecheck.tr"
        while ((vi < vars->len)) {
#line 824 "src/movecheck.tr"
            ({ __auto_type _ord_t2508 = (cx->declared); TrStr _at_t2507 = (List_TrStr_get(vars, vi)); mv_add(_ord_t2508, _at_t2507); _tr_str_release(_at_t2507); });
#line 825 "src/movecheck.tr"
            vi = (vi + 1LL);
        }
#line 826 "src/movecheck.tr"
        mv_loop(cx, st, (HirExpr*)(0LL), vars, body, false);
    } else if (_t2487.tag == HirStmt_SMatch) {
        __auto_type subj = _t2487.data.SMatch.expr;
__auto_type arms = _t2487.data.SMatch.arms;
#line 828 "src/movecheck.tr"
        mv_expr(cx, subj, st);
#line 829 "src/movecheck.tr"
        MvState* acc = MvState_init();
#line 830 "src/movecheck.tr"
        acc->dead = true;
#line 831 "src/movecheck.tr"
        long long ai = 0LL;
#line 832 "src/movecheck.tr"
        while ((ai < arms->len)) {
#line 833 "src/movecheck.tr"
            HirMatchArm* a = ((HirMatchArm*)List_ptr_get(arms, ai));
#line 834 "src/movecheck.tr"
            MvState* c = MvState_copy(st);
#line 835 "src/movecheck.tr"
            mv_pat(cx, a->pat, c);
#line 836 "src/movecheck.tr"
            mv_expr(cx, a->guard, c);
#line 837 "src/movecheck.tr"
            mv_block(cx, a->body, c);
#line 838 "src/movecheck.tr"
            mv_merge(acc, c);
#line 839 "src/movecheck.tr"
            ai = (ai + 1LL);
            _tr_obj_release(c, _trdrop_MvState);
        }
#line 840 "src/movecheck.tr"
        if ((arms->len > 0LL)) {
#line 840 "src/movecheck.tr"
            mv_assign_from(st, acc);
        }
        _tr_obj_release(acc, _trdrop_MvState);
    } else if (_t2487.tag == HirStmt_STry) {
        __auto_type tb = _t2487.data.STry.try_body;
__auto_type catches = _t2487.data.STry.catches;
__auto_type fb = _t2487.data.STry.finally_b;
#line 842 "src/movecheck.tr"
        MvState* entry = MvState_copy(st);
#line 843 "src/movecheck.tr"
        MvState* s1 = MvState_copy(st);
#line 844 "src/movecheck.tr"
        List_TrStr* outer_acc = ((List_TrStr*)_tr_coll_retain(cx->try_acc));
#line 845 "src/movecheck.tr"
        { void* _cfn_t2510 = (void*)((void*)List_TrStr_new()); void* _cfo_t2510 = (void*)(cx->try_acc); cx->try_acc = (List_TrStr*)_cfn_t2510; _tr_ar_coll(_cfo_t2510, ({ static const _TrDropDesc _tdd_t2509 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2509; })); }
#line 846 "src/movecheck.tr"
        cx->try_depth = (cx->try_depth + 1LL);
#line 847 "src/movecheck.tr"
        mv_block(cx, tb, s1);
#line 848 "src/movecheck.tr"
        cx->try_depth = (cx->try_depth - 1LL);
#line 849 "src/movecheck.tr"
        List_TrStr* moved_in_try = ((List_TrStr*)_tr_coll_retain(cx->try_acc));
#line 850 "src/movecheck.tr"
        { void* _cfn_t2512 = (void*)(((List_TrStr*)_tr_coll_retain(outer_acc))); void* _cfo_t2512 = (void*)(cx->try_acc); cx->try_acc = (List_TrStr*)_cfn_t2512; _tr_ar_coll(_cfo_t2512, ({ static const _TrDropDesc _tdd_t2511 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2511; })); }
#line 851 "src/movecheck.tr"
        long long tai = 0LL;
#line 852 "src/movecheck.tr"
        while ((tai < moved_in_try->len)) {
#line 853 "src/movecheck.tr"
            if ((cx->try_depth > 0LL)) {
#line 853 "src/movecheck.tr"
                ({ __auto_type _ord_t2514 = (cx->try_acc); TrStr _at_t2513 = (List_TrStr_get(moved_in_try, tai)); mv_add(_ord_t2514, _at_t2513); _tr_str_release(_at_t2513); });
            }
#line 854 "src/movecheck.tr"
            tai = (tai + 1LL);
        }
#line 855 "src/movecheck.tr"
        MvState* acc = MvState_copy(s1);
#line 856 "src/movecheck.tr"
        MvState* hs = MvState_copy(entry);
#line 857 "src/movecheck.tr"
        mv_merge(hs, s1);
#line 858 "src/movecheck.tr"
        hs->dead = false;
#line 860 "src/movecheck.tr"
        tai = 0LL;
#line 861 "src/movecheck.tr"
        while ((tai < moved_in_try->len)) {
#line 862 "src/movecheck.tr"
            ({ __auto_type _ord_t2516 = (hs->any); TrStr _at_t2515 = (List_TrStr_get(moved_in_try, tai)); mv_add(_ord_t2516, _at_t2515); _tr_str_release(_at_t2515); });
#line 863 "src/movecheck.tr"
            tai = (tai + 1LL);
        }
#line 864 "src/movecheck.tr"
        long long ci = 0LL;
#line 865 "src/movecheck.tr"
        while ((ci < catches->len)) {
#line 866 "src/movecheck.tr"
            MvState* cs = MvState_copy(hs);
#line 867 "src/movecheck.tr"
            ({ TrStr _apt_t2517 = _tr_str_retain((*((HirCatchClause**)List_ptr_get(catches, ci)))->err_name); mv_declare(cx, _apt_t2517, cs); _tr_str_release(_apt_t2517); });
#line 868 "src/movecheck.tr"
            mv_block(cx, (*((HirCatchClause**)List_ptr_get(catches, ci)))->body, cs);
#line 869 "src/movecheck.tr"
            mv_merge(acc, cs);
#line 870 "src/movecheck.tr"
            ci = (ci + 1LL);
            _tr_obj_release(cs, _trdrop_MvState);
        }
#line 871 "src/movecheck.tr"
        mv_block(cx, fb, acc);
#line 872 "src/movecheck.tr"
        mv_assign_from(st, acc);
        _tr_obj_release(entry, _trdrop_MvState);
        _tr_obj_release(s1, _trdrop_MvState);
        List_TrStr_free(moved_in_try);
        _tr_obj_release(acc, _trdrop_MvState);
        _tr_obj_release(hs, _trdrop_MvState);
        List_TrStr_free(outer_acc);
    } else if (_t2487.tag == HirStmt_SAssert) {
        __auto_type c = _t2487.data.SAssert.cond;
__auto_type m = _t2487.data.SAssert.msg;
#line 874 "src/movecheck.tr"
        mv_expr(cx, c, st);
#line 875 "src/movecheck.tr"
        mv_expr(cx, m, st);
    } else if (_t2487.tag == HirStmt_SWith) {
        __auto_type items = _t2487.data.SWith.items;
__auto_type aliases = _t2487.data.SWith.aliases;
__auto_type body = _t2487.data.SWith.body;
#line 877 "src/movecheck.tr"
        mv_exprs(cx, items, st);
#line 878 "src/movecheck.tr"
        long long wi = 0LL;
#line 879 "src/movecheck.tr"
        while ((wi < aliases->len)) {
#line 880 "src/movecheck.tr"
            ({ TrStr _at_t2518 = (List_TrStr_get(aliases, wi)); mv_declare(cx, _at_t2518, st); _tr_str_release(_at_t2518); });
#line 881 "src/movecheck.tr"
            wi = (wi + 1LL);
        }
#line 882 "src/movecheck.tr"
        mv_block(cx, body, st);
    } else if (_t2487.tag == HirStmt_SSpawn) {
        __auto_type e = _t2487.data.SSpawn.expr;
#line 884 "src/movecheck.tr"
        if (mv_null(e)) {
#line 884 "src/movecheck.tr"
            /* pass */
        } else {
#line 886 "src/movecheck.tr"
            __auto_type _t2519 = (*e);
            if (_t2519.tag == HirExpr_ECall) {
                __auto_type sc = _t2519.data.ECall.callee;
__auto_type sargs = _t2519.data.ECall.args;
#line 888 "src/movecheck.tr"
                mv_expr(cx, sc, st);
#line 889 "src/movecheck.tr"
                ({ List_i64* _act_t2521 = (mv_all_mask(sargs->len, 2LL)); mv_args(cx, sargs, _act_t2521, st, _tr_str_lit_len("spawn", 5LL)); _tr_drop_val((void*)_act_t2521, ({ static const _TrDropDesc _tdd_t2522 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2522; })); });
            } else if (_t2519.tag == HirExpr_EClosure) {
                __auto_type caps = _t2519.data.EClosure.captures;
#line 891 "src/movecheck.tr"
                mv_expr(cx, e, st);
#line 892 "src/movecheck.tr"
                ({ List_TrStr* _act_t2524 = (mv_closure_caps(cx, caps)); mv_consume_caps(cx, _act_t2524, st); _tr_drop_val((void*)_act_t2524, ({ static const _TrDropDesc _tdd_t2525 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2525; })); });
            } else if (1) {
                __auto_type _ = _t2519;
                mv_expr(cx, e, st);
            }
        }
    } else if (_t2487.tag == HirStmt_STaskGroup) {
        __auto_type body = _t2487.data.STaskGroup.body;
        mv_block(cx, body, st);
    } else if (_t2487.tag == HirStmt_SGpuBlock) {
        __auto_type body = _t2487.data.SGpuBlock.body;
        mv_block(cx, body, st);
    } else if (1) {
        __auto_type _ = _t2487;
        /* pass */
    }
}

__attribute__((hot)) List_TrStr* mv_run_fn(MvCtx* cx, HirFunction* hf) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 899 "src/movecheck.tr"
    { void* _cfn_t2527 = (void*)((void*)List_TrStr_new()); void* _cfo_t2527 = (void*)(cx->errs); cx->errs = (List_TrStr*)_cfn_t2527; _tr_ar_coll(_cfo_t2527, ({ static const _TrDropDesc _tdd_t2526 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2526; })); }
#line 900 "src/movecheck.tr"
    TrStr _sfo_t2528 = cx->fn_name;
    cx->fn_name = _tr_str_retain(hf->name);
    _tr_str_release(_sfo_t2528);
#line 901 "src/movecheck.tr"
    { void* _cfn_t2530 = (void*)((void*)List_TrStr_new()); void* _cfo_t2530 = (void*)(cx->declared); cx->declared = (List_TrStr*)_cfn_t2530; _tr_ar_coll(_cfo_t2530, ({ static const _TrDropDesc _tdd_t2529 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2529; })); }
#line 902 "src/movecheck.tr"
    { void* _cfn_t2532 = (void*)(_tr_dict_new(4LL)); void* _cfo_t2532 = (void*)(cx->mline); cx->mline = (TrMap*)_cfn_t2532; _tr_ar_coll(_cfo_t2532, ({ static const _TrDropDesc _tdd_t2531 = {_TR_DK_DICT, 0, 0}; &_tdd_t2531; })); }
#line 903 "src/movecheck.tr"
    { void* _cfn_t2535 = (void*)(_tr_dict_new(2LL)); void* _cfo_t2535 = (void*)(cx->clcaps); cx->clcaps = (TrMap*)_cfn_t2535; _tr_ar_coll(_cfo_t2535, ({ static const _TrDropDesc _tdd_t2533 = {_TR_DK_LIST_STR, 0, 0}; static const _TrDropDesc _tdd_t2534 = {_TR_DK_DICT, &_tdd_t2533, 0}; &_tdd_t2534; })); }
#line 904 "src/movecheck.tr"
    { void* _cfn_t2537 = (void*)((void*)List_TrStr_new()); void* _cfo_t2537 = (void*)(cx->defers); cx->defers = (List_TrStr*)_cfn_t2537; _tr_ar_coll(_cfo_t2537, ({ static const _TrDropDesc _tdd_t2536 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2536; })); }
#line 905 "src/movecheck.tr"
    { void* _cfn_t2540 = (void*)((void*)List_ptr_new()); void* _cfo_t2540 = (void*)(cx->brk); cx->brk = (List_ptr*)_cfn_t2540; _tr_ar_coll(_cfo_t2540, ({ static const _TrDropDesc _tdd_t2538 = {_TR_DK_OBJ, 0, _trdrop_MvState}; static const _TrDropDesc _tdd_t2539 = {_TR_DK_LIST_PTR, &_tdd_t2538, 0}; &_tdd_t2539; })); }
#line 906 "src/movecheck.tr"
    { void* _cfn_t2542 = (void*)((void*)List_i64_new()); void* _cfo_t2542 = (void*)(cx->brk_base); cx->brk_base = (List_i64*)_cfn_t2542; _tr_ar_coll(_cfo_t2542, ({ static const _TrDropDesc _tdd_t2541 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2541; })); }
#line 907 "src/movecheck.tr"
    { void* _cfn_t2545 = (void*)((void*)List_ptr_new()); void* _cfo_t2545 = (void*)(cx->cnt); cx->cnt = (List_ptr*)_cfn_t2545; _tr_ar_coll(_cfo_t2545, ({ static const _TrDropDesc _tdd_t2543 = {_TR_DK_OBJ, 0, _trdrop_MvState}; static const _TrDropDesc _tdd_t2544 = {_TR_DK_LIST_PTR, &_tdd_t2543, 0}; &_tdd_t2544; })); }
#line 908 "src/movecheck.tr"
    { void* _cfn_t2547 = (void*)((void*)List_i64_new()); void* _cfo_t2547 = (void*)(cx->cnt_base); cx->cnt_base = (List_i64*)_cfn_t2547; _tr_ar_coll(_cfo_t2547, ({ static const _TrDropDesc _tdd_t2546 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2546; })); }
#line 909 "src/movecheck.tr"
    cx->unsafe_depth = 0LL;
#line 910 "src/movecheck.tr"
    cx->in_defer = false;
#line 911 "src/movecheck.tr"
    cx->line = 0LL;
#line 912 "src/movecheck.tr"
    { void* _cfn_t2549 = (void*)((void*)List_TrStr_new()); void* _cfo_t2549 = (void*)(cx->sh_name); cx->sh_name = (List_TrStr*)_cfn_t2549; _tr_ar_coll(_cfo_t2549, ({ static const _TrDropDesc _tdd_t2548 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2548; })); }
#line 913 "src/movecheck.tr"
    { void* _cfn_t2551 = (void*)((void*)List_i64_new()); void* _cfo_t2551 = (void*)(cx->sh_bits); cx->sh_bits = (List_i64*)_cfn_t2551; _tr_ar_coll(_cfo_t2551, ({ static const _TrDropDesc _tdd_t2550 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2550; })); }
#line 914 "src/movecheck.tr"
    { void* _cfn_t2553 = (void*)((void*)List_i64_new()); void* _cfo_t2553 = (void*)(cx->sh_base); cx->sh_base = (List_i64*)_cfn_t2553; _tr_ar_coll(_cfo_t2553, ({ static const _TrDropDesc _tdd_t2552 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2552; })); }
#line 915 "src/movecheck.tr"
    { void* _cfn_t2555 = (void*)((void*)List_TrStr_new()); void* _cfo_t2555 = (void*)(cx->try_acc); cx->try_acc = (List_TrStr*)_cfn_t2555; _tr_ar_coll(_cfo_t2555, ({ static const _TrDropDesc _tdd_t2554 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2554; })); }
#line 916 "src/movecheck.tr"
    cx->try_depth = 0LL;
#line 917 "src/movecheck.tr"
    long long pi = 0LL;
#line 918 "src/movecheck.tr"
    while ((pi < hf->params->len)) {
#line 919 "src/movecheck.tr"
        ({ __auto_type _ord_t2557 = (cx->declared); TrStr _apt_t2556 = _tr_str_retain(((HirParam*)List_ptr_get(hf->params, pi))->name); mv_add(_ord_t2557, _apt_t2556); _tr_str_release(_apt_t2556); });
#line 920 "src/movecheck.tr"
        pi = (pi + 1LL);
    }
#line 921 "src/movecheck.tr"
    MvState* st = MvState_init();
#line 922 "src/movecheck.tr"
    mv_block(cx, hf->body, st);
#line 923 "src/movecheck.tr"
    _tr_obj_release(st, _trdrop_MvState);
    return ((List_TrStr*)_tr_coll_retain(cx->errs));
}

__attribute__((hot)) void mv_add_sig(MvCtx* cx, HirFunction* f, TrStr key, List_TrStr* cgens) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 926 "src/movecheck.tr"
    if (_tr_dict_contains(cx->sigs, _tr_strz(key))) {
#line 928 "src/movecheck.tr"
        HirFunction* ex = _tr_obj_retain(((MvSig*)(uintptr_t)_tr_dict_get(cx->sigs, _tr_strz(key)))->f);
#line 929 "src/movecheck.tr"
        bool same = (ex->params->len == f->params->len);
#line 930 "src/movecheck.tr"
        long long pj = 0LL;
#line 931 "src/movecheck.tr"
        while ((same && (pj < f->params->len))) {
#line 932 "src/movecheck.tr"
            if ((({ __auto_type _ord_t2558 = (((HirParam*)List_ptr_get(ex->params, pj))->ty->name); __auto_type _wr = ((!_tr_str_eqv((_ord_t2558), (((HirParam*)List_ptr_get(f->params, pj))->ty->name)))); _wr; }) || ({ __auto_type _ord_t2559 = (((HirParam*)List_ptr_get(ex->params, pj))->ty->is_borrow); __auto_type _wr = ((_ord_t2559 != ((HirParam*)List_ptr_get(f->params, pj))->ty->is_borrow)); _wr; }))) {
#line 932 "src/movecheck.tr"
                same = false;
            }
#line 933 "src/movecheck.tr"
            pj = (pj + 1LL);
        }
#line 934 "src/movecheck.tr"
        if ((!same)) {
#line 934 "src/movecheck.tr"
            _tr_dict_set(cx->amb, _tr_strz(key), true);
        }
#line 935 "src/movecheck.tr"
        _tr_obj_release(ex, _trdrop_HirFunction);
        return;
    }
#line 936 "src/movecheck.tr"
    MvSig* sg = ((MvSig*)_tr_obj_alloc(sizeof(MvSig)));
#line 937 "src/movecheck.tr"
    HirFunction* _cltmp_t2560 = _tr_obj_retain(f);
    _tr_obj_release(sg->f, _trdrop_HirFunction);
    sg->f = _cltmp_t2560;
#line 938 "src/movecheck.tr"
    sg->lib = f->is_lib;
#line 939 "src/movecheck.tr"
    List_TrStr* gs = (void*)List_TrStr_new();
#line 940 "src/movecheck.tr"
    long long i = 0LL;
#line 941 "src/movecheck.tr"
    while ((i < f->generics->len)) {
#line 942 "src/movecheck.tr"
        ({ TrStr _at_t2561 = (List_TrStr_get(f->generics, i)); List_TrStr_append(gs, _at_t2561); _tr_str_release(_at_t2561); });
#line 943 "src/movecheck.tr"
        i = (i + 1LL);
    }
#line 944 "src/movecheck.tr"
    i = 0LL;
#line 945 "src/movecheck.tr"
    while ((i < cgens->len)) {
#line 946 "src/movecheck.tr"
        ({ TrStr _at_t2562 = (List_TrStr_get(cgens, i)); List_TrStr_append(gs, _at_t2562); _tr_str_release(_at_t2562); });
#line 947 "src/movecheck.tr"
        i = (i + 1LL);
    }
#line 948 "src/movecheck.tr"
    { void* _cfn_t2564 = (void*)(((List_TrStr*)_tr_coll_retain(gs))); void* _cfo_t2564 = (void*)(sg->gens); sg->gens = (List_TrStr*)_cfn_t2564; _tr_ar_coll(_cfo_t2564, ({ static const _TrDropDesc _tdd_t2563 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2563; })); }
#line 949 "src/movecheck.tr"
    _tr_dict_set_obj(cx->sigs, _tr_strz(key), _tr_obj_retain(sg), _trdrop_MvSig);
    _tr_obj_release(sg, _trdrop_MvSig);
    List_TrStr_free(gs);
}

__attribute__((hot)) List_TrStr* movecheck_check(List_ptr* fns, HirProgram* hp, TrMap* mvt, TrMap* oldt) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 955 "src/movecheck.tr"
    MvCtx* cx = MvCtx_init();
#line 956 "src/movecheck.tr"
    { void* _cfn_t2566 = (void*)(((TrMap*)_tr_coll_retain(mvt))); void* _cfo_t2566 = (void*)(cx->mv); cx->mv = (TrMap*)_cfn_t2566; _tr_ar_coll(_cfo_t2566, ({ static const _TrDropDesc _tdd_t2565 = {_TR_DK_DICT, 0, 0}; &_tdd_t2565; })); }
#line 957 "src/movecheck.tr"
    { void* _cfn_t2568 = (void*)(((TrMap*)_tr_coll_retain(oldt))); void* _cfo_t2568 = (void*)(cx->old); cx->old = (TrMap*)_cfn_t2568; _tr_ar_coll(_cfo_t2568, ({ static const _TrDropDesc _tdd_t2567 = {_TR_DK_DICT, 0, 0}; &_tdd_t2567; })); }
#line 958 "src/movecheck.tr"
    List_TrStr* nogens = (void*)List_TrStr_new();
#line 959 "src/movecheck.tr"
    long long i = 0LL;
#line 960 "src/movecheck.tr"
    while ((i < hp->functions->len)) {
#line 961 "src/movecheck.tr"
        HirFunction* f = ((HirFunction*)List_ptr_get(hp->functions, i));
#line 962 "src/movecheck.tr"
        if (_tr_str_eqv((f->class_name), (_tr_str_lit_len("", 0LL)))) {
#line 962 "src/movecheck.tr"
            ({ TrStr _apt_t2569 = _tr_str_retain(f->name); mv_add_sig(cx, f, _apt_t2569, nogens); _tr_str_release(_apt_t2569); });
        } else {
#line 963 "src/movecheck.tr"
            ({ TrStr _at_t2570 = (({ TrStr _tr_cl = (_tr_strx_concatv((f->class_name), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (f->name)); _tr_str_release(_tr_cl); _tr_cres; })); mv_add_sig(cx, f, _at_t2570, nogens); _tr_str_release(_at_t2570); });
        }
#line 964 "src/movecheck.tr"
        i = (i + 1LL);
    }
#line 965 "src/movecheck.tr"
    i = 0LL;
#line 966 "src/movecheck.tr"
    while ((i < hp->classes->len)) {
#line 967 "src/movecheck.tr"
        HirClass* c = ((HirClass*)List_ptr_get(hp->classes, i));
#line 968 "src/movecheck.tr"
        long long j = 0LL;
#line 969 "src/movecheck.tr"
        while ((j < c->methods->len)) {
#line 970 "src/movecheck.tr"
            ({ __auto_type _ord_t2573 = (((HirFunction*)List_ptr_get(c->methods, j))); __auto_type _ord_t2571 = (_tr_strx_concatv((c->name), (_tr_str_lit_len(".", 1LL)))); TrStr _at_t2572 = (({ TrStr _tr_cl = (_ord_t2571); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (((HirFunction*)List_ptr_get(c->methods, j))->name)); _tr_str_release(_tr_cl); _tr_cres; })); mv_add_sig(cx, _ord_t2573, _at_t2572, c->generics); _tr_str_release(_at_t2572); });
#line 971 "src/movecheck.tr"
            j = (j + 1LL);
        }
#line 972 "src/movecheck.tr"
        i = (i + 1LL);
    }
#line 973 "src/movecheck.tr"
    i = 0LL;
#line 974 "src/movecheck.tr"
    while ((i < hp->enums->len)) {
#line 975 "src/movecheck.tr"
        HirEnum* en = ((HirEnum*)List_ptr_get(hp->enums, i));
#line 976 "src/movecheck.tr"
        long long j2 = 0LL;
#line 977 "src/movecheck.tr"
        while ((j2 < en->methods->len)) {
#line 978 "src/movecheck.tr"
            ({ __auto_type _ord_t2576 = (((HirFunction*)List_ptr_get(en->methods, j2))); __auto_type _ord_t2574 = (_tr_strx_concatv((en->name), (_tr_str_lit_len(".", 1LL)))); TrStr _at_t2575 = (({ TrStr _tr_cl = (_ord_t2574); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (((HirFunction*)List_ptr_get(en->methods, j2))->name)); _tr_str_release(_tr_cl); _tr_cres; })); mv_add_sig(cx, _ord_t2576, _at_t2575, en->generics); _tr_str_release(_at_t2575); });
#line 979 "src/movecheck.tr"
            j2 = (j2 + 1LL);
        }
#line 980 "src/movecheck.tr"
        i = (i + 1LL);
    }
#line 981 "src/movecheck.tr"
    List_TrStr* out = (void*)List_TrStr_new();
#line 982 "src/movecheck.tr"
    long long fi = 0LL;
#line 983 "src/movecheck.tr"
    while ((fi < fns->len)) {
#line 984 "src/movecheck.tr"
        HirFunction* hf = ((HirFunction*)List_ptr_get(fns, fi));
#line 985 "src/movecheck.tr"
        if ((!hf->is_lib)) {
#line 986 "src/movecheck.tr"
            List_TrStr* errs = mv_run_fn(cx, hf);
#line 987 "src/movecheck.tr"
            long long ei = 0LL;
#line 988 "src/movecheck.tr"
            while ((ei < errs->len)) {
#line 989 "src/movecheck.tr"
                ({ __auto_type _ord_t2577 = (({ TrStr _tr_cl = (_tr_str_wrap(_tr_int_to_str((long long)(fi)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("@", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t2578 = (({ TrStr _tr_cl = (_ord_t2577); TrStr _tr_cr = (List_TrStr_get(errs, ei)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(out, _at_t2578); _tr_str_release(_at_t2578); });
#line 990 "src/movecheck.tr"
                ei = (ei + 1LL);
            }
            List_TrStr_free(errs);
        }
#line 991 "src/movecheck.tr"
        fi = (fi + 1LL);
    }
#line 992 "src/movecheck.tr"
    _tr_obj_release(cx, _trdrop_MvCtx);
    List_TrStr_free(nogens);
    return out;
}

