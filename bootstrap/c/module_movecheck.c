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
    { void* _cfn_t2054 = (void*)((void*)List_TrStr_new()); void* _cfo_t2054 = (void*)(s->any); s->any = (List_TrStr*)_cfn_t2054; _tr_ar_coll(_cfo_t2054, ({ static const _TrDropDesc _tdd_t2053 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2053; })); }
#line 40 "src/movecheck.tr"
    { void* _cfn_t2056 = (void*)((void*)List_TrStr_new()); void* _cfo_t2056 = (void*)(s->all); s->all = (List_TrStr*)_cfn_t2056; _tr_ar_coll(_cfo_t2056, ({ static const _TrDropDesc _tdd_t2055 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2055; })); }
#line 41 "src/movecheck.tr"
    { void* _cfn_t2058 = (void*)((void*)List_TrStr_new()); void* _cfo_t2058 = (void*)(s->lp); s->lp = (List_TrStr*)_cfn_t2058; _tr_ar_coll(_cfo_t2058, ({ static const _TrDropDesc _tdd_t2057 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2057; })); }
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
        ({ TrStr _ord_t2059 = (List_TrStr_get(self->any, i)); List_TrStr_append(s->any, _ord_t2059); _tr_str_release(_ord_t2059); });
#line 50 "src/movecheck.tr"
        i = (i + 1LL);
    }
#line 51 "src/movecheck.tr"
    i = 0LL;
#line 52 "src/movecheck.tr"
    while ((i < self->all->len)) {
#line 53 "src/movecheck.tr"
        ({ TrStr _ord_t2060 = (List_TrStr_get(self->all, i)); List_TrStr_append(s->all, _ord_t2060); _tr_str_release(_ord_t2060); });
#line 54 "src/movecheck.tr"
        i = (i + 1LL);
    }
#line 55 "src/movecheck.tr"
    i = 0LL;
#line 56 "src/movecheck.tr"
    while ((i < self->lp->len)) {
#line 57 "src/movecheck.tr"
        ({ TrStr _ord_t2061 = (List_TrStr_get(self->lp, i)); List_TrStr_append(s->lp, _ord_t2061); _tr_str_release(_ord_t2061); });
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
    { void* _cfn_t2063 = (void*)((void*)List_TrStr_new()); void* _cfo_t2063 = (void*)(c->errs); c->errs = (List_TrStr*)_cfn_t2063; _tr_ar_coll(_cfo_t2063, ({ static const _TrDropDesc _tdd_t2062 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2062; })); }
#line 140 "src/movecheck.tr"
    c->line = 0LL;
#line 141 "src/movecheck.tr"
    TrStr _sfo_t2064 = c->fn_name;
    c->fn_name = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t2064);
#line 142 "src/movecheck.tr"
    { void* _cfn_t2066 = (void*)(_tr_dict_new(8LL)); void* _cfo_t2066 = (void*)(c->mv); c->mv = (TrMap*)_cfn_t2066; _tr_ar_coll(_cfo_t2066, ({ static const _TrDropDesc _tdd_t2065 = {_TR_DK_DICT, 0, 0}; &_tdd_t2065; })); }
#line 143 "src/movecheck.tr"
    { void* _cfn_t2068 = (void*)(_tr_dict_new(8LL)); void* _cfo_t2068 = (void*)(c->old); c->old = (TrMap*)_cfn_t2068; _tr_ar_coll(_cfo_t2068, ({ static const _TrDropDesc _tdd_t2067 = {_TR_DK_DICT, 0, 0}; &_tdd_t2067; })); }
#line 144 "src/movecheck.tr"
    { void* _cfn_t2071 = (void*)(_tr_dict_new(8LL)); void* _cfo_t2071 = (void*)(c->sigs); c->sigs = (TrMap*)_cfn_t2071; _tr_ar_coll(_cfo_t2071, ({ static const _TrDropDesc _tdd_t2069 = {_TR_DK_OBJ, 0, _trdrop_MvSig}; static const _TrDropDesc _tdd_t2070 = {_TR_DK_DICT, &_tdd_t2069, 0}; &_tdd_t2070; })); }
#line 145 "src/movecheck.tr"
    { void* _cfn_t2073 = (void*)(_tr_dict_new(2LL)); void* _cfo_t2073 = (void*)(c->amb); c->amb = (TrMap*)_cfn_t2073; _tr_ar_coll(_cfo_t2073, ({ static const _TrDropDesc _tdd_t2072 = {_TR_DK_DICT, 0, 0}; &_tdd_t2072; })); }
#line 146 "src/movecheck.tr"
    { void* _cfn_t2075 = (void*)((void*)List_TrStr_new()); void* _cfo_t2075 = (void*)(c->declared); c->declared = (List_TrStr*)_cfn_t2075; _tr_ar_coll(_cfo_t2075, ({ static const _TrDropDesc _tdd_t2074 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2074; })); }
#line 147 "src/movecheck.tr"
    { void* _cfn_t2077 = (void*)(_tr_dict_new(4LL)); void* _cfo_t2077 = (void*)(c->mline); c->mline = (TrMap*)_cfn_t2077; _tr_ar_coll(_cfo_t2077, ({ static const _TrDropDesc _tdd_t2076 = {_TR_DK_DICT, 0, 0}; &_tdd_t2076; })); }
#line 148 "src/movecheck.tr"
    { void* _cfn_t2080 = (void*)(_tr_dict_new(2LL)); void* _cfo_t2080 = (void*)(c->clcaps); c->clcaps = (TrMap*)_cfn_t2080; _tr_ar_coll(_cfo_t2080, ({ static const _TrDropDesc _tdd_t2078 = {_TR_DK_LIST_STR, 0, 0}; static const _TrDropDesc _tdd_t2079 = {_TR_DK_DICT, &_tdd_t2078, 0}; &_tdd_t2079; })); }
#line 149 "src/movecheck.tr"
    { void* _cfn_t2082 = (void*)((void*)List_TrStr_new()); void* _cfo_t2082 = (void*)(c->defers); c->defers = (List_TrStr*)_cfn_t2082; _tr_ar_coll(_cfo_t2082, ({ static const _TrDropDesc _tdd_t2081 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2081; })); }
#line 150 "src/movecheck.tr"
    { void* _cfn_t2085 = (void*)((void*)List_ptr_new()); void* _cfo_t2085 = (void*)(c->brk); c->brk = (List_ptr*)_cfn_t2085; _tr_ar_coll(_cfo_t2085, ({ static const _TrDropDesc _tdd_t2083 = {_TR_DK_OBJ, 0, _trdrop_MvState}; static const _TrDropDesc _tdd_t2084 = {_TR_DK_LIST_PTR, &_tdd_t2083, 0}; &_tdd_t2084; })); }
#line 151 "src/movecheck.tr"
    { void* _cfn_t2087 = (void*)((void*)List_i64_new()); void* _cfo_t2087 = (void*)(c->brk_base); c->brk_base = (List_i64*)_cfn_t2087; _tr_ar_coll(_cfo_t2087, ({ static const _TrDropDesc _tdd_t2086 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2086; })); }
#line 152 "src/movecheck.tr"
    { void* _cfn_t2090 = (void*)((void*)List_ptr_new()); void* _cfo_t2090 = (void*)(c->cnt); c->cnt = (List_ptr*)_cfn_t2090; _tr_ar_coll(_cfo_t2090, ({ static const _TrDropDesc _tdd_t2088 = {_TR_DK_OBJ, 0, _trdrop_MvState}; static const _TrDropDesc _tdd_t2089 = {_TR_DK_LIST_PTR, &_tdd_t2088, 0}; &_tdd_t2089; })); }
#line 153 "src/movecheck.tr"
    { void* _cfn_t2092 = (void*)((void*)List_i64_new()); void* _cfo_t2092 = (void*)(c->cnt_base); c->cnt_base = (List_i64*)_cfn_t2092; _tr_ar_coll(_cfo_t2092, ({ static const _TrDropDesc _tdd_t2091 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2091; })); }
#line 154 "src/movecheck.tr"
    c->unsafe_depth = 0LL;
#line 155 "src/movecheck.tr"
    c->in_defer = false;
#line 156 "src/movecheck.tr"
    { void* _cfn_t2094 = (void*)((void*)List_TrStr_new()); void* _cfo_t2094 = (void*)(c->sh_name); c->sh_name = (List_TrStr*)_cfn_t2094; _tr_ar_coll(_cfo_t2094, ({ static const _TrDropDesc _tdd_t2093 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2093; })); }
#line 157 "src/movecheck.tr"
    { void* _cfn_t2096 = (void*)((void*)List_i64_new()); void* _cfo_t2096 = (void*)(c->sh_bits); c->sh_bits = (List_i64*)_cfn_t2096; _tr_ar_coll(_cfo_t2096, ({ static const _TrDropDesc _tdd_t2095 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2095; })); }
#line 158 "src/movecheck.tr"
    { void* _cfn_t2098 = (void*)((void*)List_i64_new()); void* _cfo_t2098 = (void*)(c->sh_base); c->sh_base = (List_i64*)_cfn_t2098; _tr_ar_coll(_cfo_t2098, ({ static const _TrDropDesc _tdd_t2097 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2097; })); }
#line 159 "src/movecheck.tr"
    { void* _cfn_t2100 = (void*)((void*)List_TrStr_new()); void* _cfo_t2100 = (void*)(c->try_acc); c->try_acc = (List_TrStr*)_cfn_t2100; _tr_ar_coll(_cfo_t2100, ({ static const _TrDropDesc _tdd_t2099 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2099; })); }
#line 160 "src/movecheck.tr"
    c->try_depth = 0LL;
#line 161 "src/movecheck.tr"
    TrStr _sfo_t2101 = c->site;
    c->site = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t2101);
#line 162 "src/movecheck.tr"
    TrStr _sfo_t2102 = c->callee;
    c->callee = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t2102);
#line 163 "src/movecheck.tr"
    { void* _cfn_t2105 = (void*)(_tr_dict_new(4LL)); void* _cfo_t2105 = (void*)(c->msite); c->msite = (TrMap*)_cfn_t2105; _tr_ar_coll(_cfo_t2105, ({ static const _TrDropDesc _tdd_t2103 = {_TR_DK_STRBOX, 0, 0}; static const _TrDropDesc _tdd_t2104 = {_TR_DK_DICT, &_tdd_t2103, 0}; &_tdd_t2104; })); }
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
        if (({ TrStr _cmpa_t2106 = (List_TrStr_get(v, i)); TrStr _cmpb_t2107 = (s); _Bool _cmpr_t2108 = _tr_str_eqv(_cmpa_t2106, _cmpb_t2107); _tr_str_release(_cmpa_t2106); _cmpr_t2108; })) {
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
        if (({ TrStr _cmpa_t2109 = (List_TrStr_get(v, i)); TrStr _cmpb_t2110 = (s); _Bool _cmpr_t2111 = !_tr_str_eqv(_cmpa_t2109, _cmpb_t2110); _tr_str_release(_cmpa_t2109); _cmpr_t2111; })) {
#line 76 "src/movecheck.tr"
            ({ TrStr _at_t2112 = (List_TrStr_get(v, i)); List_TrStr_append(out, _at_t2112); _tr_str_release(_at_t2112); });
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
        if (({ TrStr _at_t2113 = (List_TrStr_get(a, i)); __auto_type _wr = (mv_has(b, _at_t2113)); _tr_str_release(_at_t2113); _wr; })) {
#line 84 "src/movecheck.tr"
            ({ TrStr _at_t2114 = (List_TrStr_get(a, i)); List_TrStr_append(out, _at_t2114); _tr_str_release(_at_t2114); });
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
    { void* _cfn_t2116 = (void*)(((List_TrStr*)_tr_coll_retain(MvState_copy(o)->any))); void* _cfo_t2116 = (void*)(into->any); into->any = (List_TrStr*)_cfn_t2116; _tr_ar_coll(_cfo_t2116, ({ static const _TrDropDesc _tdd_t2115 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2115; })); }
#line 90 "src/movecheck.tr"
    { void* _cfn_t2118 = (void*)(((List_TrStr*)_tr_coll_retain(MvState_copy(o)->all))); void* _cfo_t2118 = (void*)(into->all); into->all = (List_TrStr*)_cfn_t2118; _tr_ar_coll(_cfo_t2118, ({ static const _TrDropDesc _tdd_t2117 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2117; })); }
#line 91 "src/movecheck.tr"
    { void* _cfn_t2120 = (void*)(((List_TrStr*)_tr_coll_retain(MvState_copy(o)->lp))); void* _cfo_t2120 = (void*)(into->lp); into->lp = (List_TrStr*)_cfn_t2120; _tr_ar_coll(_cfo_t2120, ({ static const _TrDropDesc _tdd_t2119 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2119; })); }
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
        ({ __auto_type _ord_t2122 = (into->any); TrStr _at_t2121 = (List_TrStr_get(o->any, i)); mv_add(_ord_t2122, _at_t2121); _tr_str_release(_at_t2121); });
#line 102 "src/movecheck.tr"
        i = (i + 1LL);
    }
#line 103 "src/movecheck.tr"
    i = 0LL;
#line 104 "src/movecheck.tr"
    while ((i < o->lp->len)) {
#line 105 "src/movecheck.tr"
        ({ __auto_type _ord_t2124 = (into->lp); TrStr _at_t2123 = (List_TrStr_get(o->lp, i)); mv_add(_ord_t2124, _at_t2123); _tr_str_release(_at_t2123); });
#line 106 "src/movecheck.tr"
        i = (i + 1LL);
    }
#line 107 "src/movecheck.tr"
    { void* _cfn_t2126 = (void*)(mv_inter(into->all, o->all)); void* _cfo_t2126 = (void*)(into->all); into->all = (List_TrStr*)_cfn_t2126; _tr_ar_coll(_cfo_t2126, ({ static const _TrDropDesc _tdd_t2125 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2125; })); }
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
            bool _trret207 = mv_is_move(cx, (*((AstType**)List_ptr_get(t->args, 0LL))));
            _tr_str_release(n);
            return _trret207;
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
        bool _trret208 = ((bool)(uintptr_t)_tr_dict_get(cx->mv, _tr_strz(n)));
        _tr_str_release(n);
        return _trret208;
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
                    TrStr _strtmp_t2127 = ({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(((long long)(uintptr_t)_tr_dict_get(cx->mline, _tr_strz(cn))))))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len(" (moved at line ", 16LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
                    _tr_str_release(cat);
                    cat = _strtmp_t2127;
                }
#line 212 "src/movecheck.tr"
                if (mv_has(st->all, cn)) {
#line 213 "src/movecheck.tr"
                    ({ TrStr _at_t2128 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[M-1] closure '", 15LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' captured '", 12LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which was moved", 18LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cat)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" before this use of the closure (--strict: passing a value by value consumes it).\n      FIX: move a `clone()` of '", 114LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' instead, or stop using '", 26LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' after the move.", 17LL))); _tr_str_release(_tr_cl); _tr_cres; })); MvCtx_err(cx, _at_t2128); _tr_str_release(_at_t2128); });
                } else {
#line 215 "src/movecheck.tr"
                    ({ TrStr _at_t2129 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[M-5] closure '", 15LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' captured '", 12LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which may have been moved", 28LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cat)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" on some code paths before this use of the closure.\n      FIX: do not move '", 76LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' on any branch before using '", 30LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' (move a `clone()`).", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); MvCtx_err(cx, _at_t2129); _tr_str_release(_at_t2129); });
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
        TrStr _strtmp_t2130 = ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(((long long)(uintptr_t)_tr_dict_get(cx->mline, _tr_strz(nm))))))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len(" (moved at line ", 16LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        _tr_str_release(at);
        at = _strtmp_t2130;
#line 222 "src/movecheck.tr"
        if (_tr_dict_contains(cx->msite, _tr_strz(nm))) {
#line 222 "src/movecheck.tr"
            ({ TrStr _ap_t2131 = (_tr_str_lit_len(", into ", 7LL)); TrStr _ap_t2132 = (_tr_str_retain(_tr_str_unbox(_tr_dict_get(cx->msite, _tr_strz(nm))))); _tr_str_append(&at, _ap_t2131); _tr_str_append(&at, _ap_t2132); _tr_str_release(_ap_t2132); });
        }
#line 223 "src/movecheck.tr"
        ({ TrStr _ap_t2133 = (_tr_str_lit_len(")", 1LL)); _tr_str_append(&at, _ap_t2133); });
    }
#line 224 "src/movecheck.tr"
    if (mv_has(st->all, nm)) {
#line 225 "src/movecheck.tr"
        ({ TrStr _at_t2134 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[M-1] '", 7LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' was moved", 11LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (at)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" and cannot be used again (--strict: passing a value by value consumes it).\n      FIX: pass a copy to the call that consumes it (`", 130LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".clone()`), pass a `ref` borrow, or stop using '", 48LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' after the move; assign it a new value to re-initialise it.", 60LL))); _tr_str_release(_tr_cl); _tr_cres; })); MvCtx_err(cx, _at_t2134); _tr_str_release(_at_t2134); });
    } else if (mv_has(st->lp, nm)) {
#line 227 "src/movecheck.tr"
        ({ TrStr _at_t2135 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[M-1] '", 7LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is moved inside a loop", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (at)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" and used again by the next iteration: it was already moved in the previous one.\n      FIX: move a `clone()` of it, give '", 122LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' a new value before the end of the loop body, or `break` right after the move.", 79LL))); _tr_str_release(_tr_cl); _tr_cres; })); MvCtx_err(cx, _at_t2135); _tr_str_release(_at_t2135); });
    } else {
#line 229 "src/movecheck.tr"
        ({ TrStr _at_t2136 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[M-5] '", 7LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' may have been moved", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (at)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" on some code paths, making this use unsafe (--strict).\n      FIX: do not move '", 80LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' on any branch before this point (move a `clone()`), or restructure so the use is inside the branch where it is still valid.", 125LL))); _tr_str_release(_tr_cl); _tr_cres; })); MvCtx_err(cx, _at_t2136); _tr_str_release(_at_t2136); });
    }
    _tr_str_release(at);
}

__attribute__((hot)) void mv_reinit_name_quiet(MvState* st, TrStr nm) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 233 "src/movecheck.tr"
    { void* _cfn_t2138 = (void*)(mv_without(st->any, nm)); void* _cfo_t2138 = (void*)(st->any); st->any = (List_TrStr*)_cfn_t2138; _tr_ar_coll(_cfo_t2138, ({ static const _TrDropDesc _tdd_t2137 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2137; })); }
#line 234 "src/movecheck.tr"
    { void* _cfn_t2140 = (void*)(mv_without(st->all, nm)); void* _cfo_t2140 = (void*)(st->all); st->all = (List_TrStr*)_cfn_t2140; _tr_ar_coll(_cfo_t2140, ({ static const _TrDropDesc _tdd_t2139 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2139; })); }
#line 235 "src/movecheck.tr"
    { void* _cfn_t2142 = (void*)(mv_without(st->lp, nm)); void* _cfo_t2142 = (void*)(st->lp); st->lp = (List_TrStr*)_cfn_t2142; _tr_ar_coll(_cfo_t2142, ({ static const _TrDropDesc _tdd_t2141 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2141; })); }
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
        ({ TrStr _at_t2143 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[M-1] '", 7LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is read by a `defer` statement of this function and is moved here; the deferred statement would run after its new owner released it.\n      FIX: move a `clone()` instead, or do not move '", 188LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' after deferring a use of it.", 30LL))); _tr_str_release(_tr_cl); _tr_cres; })); MvCtx_err(cx, _at_t2143); _tr_str_release(_at_t2143); });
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
    { void* _cfn_t2145 = (void*)(mv_without(st->any, nm)); void* _cfo_t2145 = (void*)(st->any); st->any = (List_TrStr*)_cfn_t2145; _tr_ar_coll(_cfo_t2145, ({ static const _TrDropDesc _tdd_t2144 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2144; })); }
#line 249 "src/movecheck.tr"
    { void* _cfn_t2147 = (void*)(mv_without(st->all, nm)); void* _cfo_t2147 = (void*)(st->all); st->all = (List_TrStr*)_cfn_t2147; _tr_ar_coll(_cfo_t2147, ({ static const _TrDropDesc _tdd_t2146 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2146; })); }
#line 250 "src/movecheck.tr"
    { void* _cfn_t2149 = (void*)(mv_without(st->lp, nm)); void* _cfo_t2149 = (void*)(st->lp); st->lp = (List_TrStr*)_cfn_t2149; _tr_ar_coll(_cfo_t2149, ({ static const _TrDropDesc _tdd_t2148 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2148; })); }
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
    __auto_type _t2150 = (*e);
    if (_t2150.tag == HirExpr_EIdent) {
        __auto_type nm = _t2150.data.EIdent.name;
        mv_add(out, nm);
    } else if (_t2150.tag == HirExpr_EBinOp) {
        __auto_type l = _t2150.data.EBinOp.left;
__auto_type r = _t2150.data.EBinOp.right;
#line 264 "src/movecheck.tr"
        mv_idents(l, out);
#line 265 "src/movecheck.tr"
        mv_idents(r, out);
    } else if (_t2150.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t2150.data.EUnaryOp.expr;
        mv_idents(x, out);
    } else if (_t2150.tag == HirExpr_ECall) {
        __auto_type c = _t2150.data.ECall.callee;
__auto_type args = _t2150.data.ECall.args;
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
    } else if (_t2150.tag == HirExpr_EMethodCall) {
        __auto_type o = _t2150.data.EMethodCall.obj;
__auto_type args = _t2150.data.EMethodCall.args;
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
    } else if (_t2150.tag == HirExpr_EPropAccess) {
        __auto_type o = _t2150.data.EPropAccess.obj;
        mv_idents(o, out);
    } else if (_t2150.tag == HirExpr_EIndex) {
        __auto_type o = _t2150.data.EIndex.obj;
__auto_type i2 = _t2150.data.EIndex._tr_v_index;
#line 281 "src/movecheck.tr"
        mv_idents(o, out);
#line 282 "src/movecheck.tr"
        mv_idents(i2, out);
    } else if (_t2150.tag == HirExpr_ECast) {
        __auto_type x = _t2150.data.ECast.expr;
        mv_idents(x, out);
    } else if (_t2150.tag == HirExpr_EFString) {
        __auto_type parts = _t2150.data.EFString.parts;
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
        __auto_type _ = _t2150;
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
                bool generic = ({ __auto_type _ord_t2152 = (sg->gens); TrStr _apt_t2151 = _tr_str_retain(pt->name); __auto_type _wr = (mv_has(_ord_t2152, _apt_t2151)); _tr_str_release(_apt_t2151); _wr; });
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
    __auto_type _t2153 = (*c);
    if (_t2153.tag == HirExpr_EIdent) {
        __auto_type n = _t2153.data.EIdent.name;
        TrStr _trret209 = _tr_str_retain(n);
        return _trret209;
    } else if (_t2153.tag == HirExpr_EPropAccess) {
        __auto_type o = _t2153.data.EPropAccess.obj;
__auto_type p = _t2153.data.EPropAccess.prop;
#line 344 "src/movecheck.tr"
        if (mv_null(o)) {
#line 344 "src/movecheck.tr"
            TrStr _trret210 = _tr_str_retain(p);
            return _trret210;
        }
#line 345 "src/movecheck.tr"
        __auto_type _t2154 = (*o);
        if (_t2154.tag == HirExpr_EIdent) {
            __auto_type on = _t2154.data.EIdent.name;
            TrStr _trret211 = ({ TrStr _tr_cl = (_tr_strx_concatv((on), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (p)); _tr_str_release(_tr_cl); _tr_cres; });
            return _trret211;
        } else if (_t2154.tag == HirExpr_EIndex) {
            __auto_type b = _t2154.data.EIndex.obj;
#line 348 "src/movecheck.tr"
            __auto_type _t2155 = (*b);
            if (_t2155.tag == HirExpr_EIdent) {
                __auto_type bn = _t2155.data.EIdent.name;
                TrStr _trret212 = ({ TrStr _tr_cl = (_tr_strx_concatv((bn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (p)); _tr_str_release(_tr_cl); _tr_cres; });
                return _trret212;
            } else if (1) {
                __auto_type _ = _t2155;
                TrStr _trret213 = _tr_str_retain(p);
                return _trret213;
            }
        } else if (1) {
            __auto_type _ = _t2154;
            TrStr _trret214 = _tr_str_retain(p);
            return _trret214;
        }
    } else if (1) {
        __auto_type _ = _t2153;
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
    __auto_type _t2156 = (*o);
    if (_t2156.tag == HirExpr_EIdent) {
        __auto_type nm = _t2156.data.EIdent.name;
#line 359 "src/movecheck.tr"
        if (mv_has(cx->declared, nm)) {
#line 359 "src/movecheck.tr"
            return _tr_str_lit_len("", 0LL);
        }
#line 360 "src/movecheck.tr"
        TrStr _trret215 = _tr_str_retain(nm);
        return _trret215;
    } else if (_t2156.tag == HirExpr_EIndex) {
        __auto_type b = _t2156.data.EIndex.obj;
#line 362 "src/movecheck.tr"
        return mv_static_base(cx, b);
    } else if (_t2156.tag == HirExpr_EMethodCall) {
        __auto_type b2 = _t2156.data.EMethodCall.obj;
__auto_type mm = _t2156.data.EMethodCall.method;
#line 364 "src/movecheck.tr"
        if (_tr_str_eqv((mm), (_tr_str_lit_len("get_index", 9LL)))) {
#line 364 "src/movecheck.tr"
            TrStr _trret216 = mv_static_base(cx, b2);
            return _trret216;
        }
#line 365 "src/movecheck.tr"
        return _tr_str_lit_len("", 0LL);
    } else if (1) {
        __auto_type _ = _t2156;
        return _tr_str_lit_len("", 0LL);
    }
#line 367 "src/movecheck.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) List_i64* mv_mask_static(MvCtx* cx, TrStr tn, TrStr v, long long n) {
#line 370 "src/movecheck.tr"
    if (({ TrStr _dkt_t2157 = (({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (v)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_dict_contains(cx->sigs, _tr_strz(_dkt_t2157))); _tr_str_release(_dkt_t2157); _wr; })) {
#line 370 "src/movecheck.tr"
        return ({ TrStr _at_t2158 = (({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (v)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (mv_sig_mask(cx, _at_t2158, n, false)); _tr_str_release(_at_t2158); _wr; });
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
    if (({ TrStr _dkt_t2159 = (({ TrStr _tr_cl = (_tr_strx_concatv((rt), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (m)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_dict_contains(cx->sigs, _tr_strz(_dkt_t2159))); _tr_str_release(_dkt_t2159); _wr; })) {
#line 379 "src/movecheck.tr"
        return ({ TrStr _at_t2160 = (({ TrStr _tr_cl = (_tr_strx_concatv((rt), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (m)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (mv_sig_mask(cx, _at_t2160, n, true)); _tr_str_release(_at_t2160); _wr; });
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
        { void* _cfn_t2162 = (void*)(mv_without(st->any, nm)); void* _cfo_t2162 = (void*)(st->any); st->any = (List_TrStr*)_cfn_t2162; _tr_ar_coll(_cfo_t2162, ({ static const _TrDropDesc _tdd_t2161 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2161; })); }
#line 406 "src/movecheck.tr"
        { void* _cfn_t2164 = (void*)(mv_without(st->all, nm)); void* _cfo_t2164 = (void*)(st->all); st->all = (List_TrStr*)_cfn_t2164; _tr_ar_coll(_cfo_t2164, ({ static const _TrDropDesc _tdd_t2163 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2163; })); }
#line 407 "src/movecheck.tr"
        { void* _cfn_t2166 = (void*)(mv_without(st->lp, nm)); void* _cfo_t2166 = (void*)(st->lp); st->lp = (List_TrStr*)_cfn_t2166; _tr_ar_coll(_cfo_t2166, ({ static const _TrDropDesc _tdd_t2165 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2165; })); }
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
        ({ TrStr _at_t2167 = (List_TrStr_get(caps, i)); mv_use(cx, _at_t2167, st); _tr_str_release(_at_t2167); });
#line 428 "src/movecheck.tr"
        ({ TrStr _at_t2168 = (List_TrStr_get(caps, i)); mv_mark(cx, _at_t2168, st); _tr_str_release(_at_t2168); });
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
    __auto_type _t2169 = (*e);
    if (_t2169.tag == HirExpr_EIdent) {
        __auto_type nm = _t2169.data.EIdent.name;
__auto_type ty = _t2169.data.EIdent.ty;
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
    } else if (_t2169.tag == HirExpr_EClosure) {
        __auto_type caps = _t2169.data.EClosure.captures;
#line 451 "src/movecheck.tr"
        mv_expr(cx, e, st);
#line 452 "src/movecheck.tr"
        if ((mode == 2LL)) {
#line 452 "src/movecheck.tr"
            ({ List_TrStr* _act_t2171 = (mv_closure_caps(cx, caps)); mv_consume_caps(cx, _act_t2171, st); _tr_drop_val((void*)_act_t2171, ({ static const _TrDropDesc _tdd_t2172 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2172; })); });
        }
    } else if (_t2169.tag == HirExpr_ETuple) {
        __auto_type items = _t2169.data.ETuple.items;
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
        __auto_type _ = _t2169;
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
            TrStr _sfo_t2173 = cx->site;
            cx->site = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)((i + 1LL))))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("argument ", 9LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" of '", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cname)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(_sfo_t2173);
#line 468 "src/movecheck.tr"
            mv_consume(cx, ((HirExpr*)List_ptr_get(args, i)), st, k);
        }
#line 469 "src/movecheck.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void mv_items(MvCtx* cx, List_ptr* items, MvState* st) {
#line 472 "src/movecheck.tr"
    TrStr _sfo_t2174 = cx->site;
    cx->site = _tr_str_lit_len("a list/tuple/dict/set literal", 29LL);
    _tr_str_release(_sfo_t2174);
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
    __auto_type _t2175 = (*e);
    if (_t2175.tag == HirExpr_EIdent) {
        __auto_type nm = _t2175.data.EIdent.name;
        mv_use(cx, nm, st);
    } else if (_t2175.tag == HirExpr_EPropAccess) {
        __auto_type o = _t2175.data.EPropAccess.obj;
        mv_expr(cx, o, st);
    } else if (_t2175.tag == HirExpr_EBinOp) {
        __auto_type bop = _t2175.data.EBinOp.op;
__auto_type l = _t2175.data.EBinOp.left;
__auto_type r = _t2175.data.EBinOp.right;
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
    } else if (_t2175.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t2175.data.EUnaryOp.expr;
        mv_expr(cx, x, st);
    } else if (_t2175.tag == HirExpr_ECall) {
        __auto_type callee = _t2175.data.ECall.callee;
__auto_type args = _t2175.data.ECall.args;
#line 495 "src/movecheck.tr"
        List_i64* mask = ((List_i64*)_tr_ar_coll((void*)(mv_all_mask(args->len, 0LL)), ({ static const _TrDropDesc _tdd_t2176 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2176; })));
#line 496 "src/movecheck.tr"
        TrStr cname = mv_callee_name(callee);
#line 497 "src/movecheck.tr"
        if ((!mv_null(callee))) {
#line 498 "src/movecheck.tr"
            __auto_type _t2177 = (*callee);
            if (_t2177.tag == HirExpr_EIdent) {
                __auto_type fnm = _t2177.data.EIdent.name;
#line 500 "src/movecheck.tr"
                if ((((_tr_str_eqv((fnm), (_tr_str_lit_len("Some", 4LL))) || _tr_str_eqv((fnm), (_tr_str_lit_len("Ok", 2LL)))) || _tr_str_eqv((fnm), (_tr_str_lit_len("Err", 3LL)))) || _tr_str_eqv((fnm), (_tr_str_lit_len("spawn", 5LL))))) {
#line 501 "src/movecheck.tr"
                    mask = ((List_i64*)_tr_ar_coll((void*)(mv_all_mask(args->len, 2LL)), ({ static const _TrDropDesc _tdd_t2178 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2178; })));
                } else if (mv_has(cx->declared, fnm)) {
#line 503 "src/movecheck.tr"
                    mv_use(cx, fnm, st);
                } else if (_tr_dict_contains(cx->sigs, _tr_strz(fnm))) {
#line 505 "src/movecheck.tr"
                    mask = ((List_i64*)_tr_ar_coll((void*)(mv_sig_mask(cx, fnm, args->len, false)), ({ static const _TrDropDesc _tdd_t2179 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2179; })));
                } else if ((_tr_dict_contains(cx->mv, _tr_strz(fnm)) && _tr_dict_contains(cx->old, _tr_strz(fnm)))) {
#line 507 "src/movecheck.tr"
                    if (({ TrStr _dkt_t2180 = (_tr_strx_concatv((fnm), (_tr_str_lit_len(".init", 5LL)))); __auto_type _wr = (_tr_dict_contains(cx->sigs, _tr_strz(_dkt_t2180))); _tr_str_release(_dkt_t2180); _wr; })) {
#line 507 "src/movecheck.tr"
                        mask = ({ TrStr _at_t2182 = (_tr_strx_concatv((fnm), (_tr_str_lit_len(".init", 5LL)))); __auto_type _wr = (((List_i64*)_tr_ar_coll((void*)(mv_sig_mask(cx, _at_t2182, args->len, false)), ({ static const _TrDropDesc _tdd_t2181 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2181; })))); _tr_str_release(_at_t2182); _wr; });
                    } else {
#line 508 "src/movecheck.tr"
                        mask = ((List_i64*)_tr_ar_coll((void*)(mv_all_mask(args->len, 2LL)), ({ static const _TrDropDesc _tdd_t2183 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2183; })));
                    }
                }
            } else if (_t2177.tag == HirExpr_EPropAccess) {
                __auto_type co = _t2177.data.EPropAccess.obj;
__auto_type cv = _t2177.data.EPropAccess.prop;
#line 510 "src/movecheck.tr"
                TrStr sb = mv_static_base(cx, co);
#line 511 "src/movecheck.tr"
                if ((!_tr_str_eqv((sb), (_tr_str_lit_len("", 0LL))))) {
#line 511 "src/movecheck.tr"
                    mask = ((List_i64*)_tr_ar_coll((void*)(mv_mask_static(cx, sb, cv, args->len)), ({ static const _TrDropDesc _tdd_t2184 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2184; })));
                } else {
#line 513 "src/movecheck.tr"
                    mv_expr(cx, callee, st);
#line 514 "src/movecheck.tr"
                    mask = ({ TrStr _apt_t2186 = _tr_str_retain(hir_expr_type(co)->name); __auto_type _wr = (((List_i64*)_tr_ar_coll((void*)(mv_mask_method(cx, _apt_t2186, cv, args->len)), ({ static const _TrDropDesc _tdd_t2185 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2185; })))); _tr_str_release(_apt_t2186); _wr; });
                }
                _tr_str_release(sb);
            } else if (1) {
                __auto_type _ = _t2177;
                mv_expr(cx, callee, st);
            }
        }
#line 516 "src/movecheck.tr"
        mv_args(cx, args, mask, st, cname);
        _tr_str_release(cname);
    } else if (_t2175.tag == HirExpr_EMethodCall) {
        __auto_type o = _t2175.data.EMethodCall.obj;
__auto_type m = _t2175.data.EMethodCall.method;
__auto_type args = _t2175.data.EMethodCall.args;
#line 518 "src/movecheck.tr"
        TrStr cname2 = _tr_str_retain(m);
#line 519 "src/movecheck.tr"
        TrStr sb2 = mv_static_base(cx, o);
#line 520 "src/movecheck.tr"
        List_i64* mask2 = ((List_i64*)_tr_ar_coll((void*)(mv_all_mask(args->len, 0LL)), ({ static const _TrDropDesc _tdd_t2187 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2187; })));
#line 521 "src/movecheck.tr"
        if (((!_tr_str_eqv((sb2), (_tr_str_lit_len("", 0LL)))) && (((((_tr_dict_contains(cx->mv, _tr_strz(sb2)) || mv_ctor_type(sb2)) || _tr_str_eqv((sb2), (_tr_str_lit_len("Thread", 6LL)))) || _tr_str_eqv((sb2), (_tr_str_lit_len("ThreadPool", 10LL)))) || _tr_str_eqv((sb2), (_tr_str_lit_len("Option", 6LL)))) || _tr_str_eqv((sb2), (_tr_str_lit_len("Result", 6LL)))))) {
#line 522 "src/movecheck.tr"
            mask2 = ((List_i64*)_tr_ar_coll((void*)(mv_mask_static(cx, sb2, m, args->len)), ({ static const _TrDropDesc _tdd_t2188 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2188; })));
        } else {
#line 524 "src/movecheck.tr"
            mv_expr(cx, o, st);
#line 525 "src/movecheck.tr"
            TrStr rt = _tr_str_retain(hir_expr_type(o)->name);
#line 526 "src/movecheck.tr"
            mask2 = ((List_i64*)_tr_ar_coll((void*)(mv_mask_method(cx, rt, m, args->len)), ({ static const _TrDropDesc _tdd_t2189 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2189; })));
            _tr_str_release(rt);
        }
#line 527 "src/movecheck.tr"
        mv_args(cx, args, mask2, st, cname2);
        _tr_str_release(cname2);
        _tr_str_release(sb2);
    } else if (_t2175.tag == HirExpr_EIndex) {
        __auto_type o = _t2175.data.EIndex.obj;
__auto_type i = _t2175.data.EIndex._tr_v_index;
#line 529 "src/movecheck.tr"
        mv_expr(cx, o, st);
#line 530 "src/movecheck.tr"
        mv_expr(cx, i, st);
    } else if (_t2175.tag == HirExpr_ECast) {
        __auto_type x = _t2175.data.ECast.expr;
        mv_expr(cx, x, st);
    } else if (_t2175.tag == HirExpr_EFString) {
        __auto_type parts = _t2175.data.EFString.parts;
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
    } else if (_t2175.tag == HirExpr_ETryExpr) {
        __auto_type x = _t2175.data.ETryExpr.expr;
        mv_expr(cx, x, st);
    } else if (_t2175.tag == HirExpr_EClosure) {
        __auto_type caps = _t2175.data.EClosure.captures;
#line 542 "src/movecheck.tr"
        long long ci = 0LL;
#line 543 "src/movecheck.tr"
        while ((ci < caps->len)) {
#line 544 "src/movecheck.tr"
            ({ TrStr _apt_t2190 = _tr_str_retain(((HirParam*)List_ptr_get(caps, ci))->name); mv_use(cx, _apt_t2190, st); _tr_str_release(_apt_t2190); });
#line 545 "src/movecheck.tr"
            ci = (ci + 1LL);
        }
    } else if (_t2175.tag == HirExpr_ESuperMethodCall) {
        __auto_type args = _t2175.data.ESuperMethodCall.args;
        mv_exprs(cx, args, st);
    } else if (_t2175.tag == HirExpr_EList) {
        __auto_type items = _t2175.data.EList.items;
        mv_items(cx, items, st);
    } else if (_t2175.tag == HirExpr_ESet) {
        __auto_type items = _t2175.data.ESet.items;
        mv_items(cx, items, st);
    } else if (_t2175.tag == HirExpr_ETuple) {
        __auto_type items = _t2175.data.ETuple.items;
        mv_items(cx, items, st);
    } else if (_t2175.tag == HirExpr_EDict) {
        __auto_type keys = _t2175.data.EDict.keys;
__auto_type vals = _t2175.data.EDict.vals;
#line 551 "src/movecheck.tr"
        mv_items(cx, keys, st);
#line 552 "src/movecheck.tr"
        mv_items(cx, vals, st);
    } else if (_t2175.tag == HirExpr_EListComp) {
        __auto_type el = _t2175.data.EListComp.element;
__auto_type gens = _t2175.data.EListComp.generators;
#line 554 "src/movecheck.tr"
        long long gi = 0LL;
#line 555 "src/movecheck.tr"
        while ((gi < gens->len)) {
#line 556 "src/movecheck.tr"
            mv_expr(cx, (*((HirComprehension**)List_ptr_get(gens, gi)))->iter, st);
#line 557 "src/movecheck.tr"
            gi = (gi + 1LL);
        }
    } else if (_t2175.tag == HirExpr_EGeneratorExpr) {
        __auto_type el2 = _t2175.data.EGeneratorExpr.element;
__auto_type gens2 = _t2175.data.EGeneratorExpr.generators;
#line 559 "src/movecheck.tr"
        long long gj = 0LL;
#line 560 "src/movecheck.tr"
        while ((gj < gens2->len)) {
#line 561 "src/movecheck.tr"
            mv_expr(cx, (*((HirComprehension**)List_ptr_get(gens2, gj)))->iter, st);
#line 562 "src/movecheck.tr"
            gj = (gj + 1LL);
        }
    } else if (_t2175.tag == HirExpr_ESlice) {
        __auto_type a = _t2175.data.ESlice.start;
__auto_type b = _t2175.data.ESlice.stop;
__auto_type c = _t2175.data.ESlice.step;
#line 564 "src/movecheck.tr"
        mv_expr(cx, a, st);
#line 565 "src/movecheck.tr"
        mv_expr(cx, b, st);
#line 566 "src/movecheck.tr"
        mv_expr(cx, c, st);
    } else if (_t2175.tag == HirExpr_EAwait) {
        __auto_type x = _t2175.data.EAwait.expr;
        mv_expr(cx, x, st);
    } else if (_t2175.tag == HirExpr_EAwaitTimeout) {
        __auto_type x = _t2175.data.EAwaitTimeout.expr;
__auto_type t = _t2175.data.EAwaitTimeout.timeout_ms;
#line 569 "src/movecheck.tr"
        mv_expr(cx, x, st);
#line 570 "src/movecheck.tr"
        mv_expr(cx, t, st);
    } else if (_t2175.tag == HirExpr_EYield) {
        __auto_type x = _t2175.data.EYield.expr;
        mv_expr(cx, x, st);
    } else if (_t2175.tag == HirExpr_ERange) {
        __auto_type a2 = _t2175.data.ERange.start;
__auto_type b2 = _t2175.data.ERange.end;
#line 573 "src/movecheck.tr"
        mv_expr(cx, a2, st);
#line 574 "src/movecheck.tr"
        mv_expr(cx, b2, st);
    } else if (_t2175.tag == HirExpr_EIfElse) {
        __auto_type c2 = _t2175.data.EIfElse.cond;
__auto_type t2 = _t2175.data.EIfElse.then_e;
__auto_type f2 = _t2175.data.EIfElse.else_e;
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
    } else if (_t2175.tag == HirExpr_EDo) {
        __auto_type body = _t2175.data.EDo.body;
        mv_branchy_block(cx, body, st);
    } else if (_t2175.tag == HirExpr_ELoop) {
        __auto_type body2 = _t2175.data.ELoop.body;
        mv_branchy_block(cx, body2, st);
    } else if (_t2175.tag == HirExpr_EWhileExpr) {
        __auto_type c3 = _t2175.data.EWhileExpr.cond;
__auto_type body3 = _t2175.data.EWhileExpr.body;
__auto_type eb = _t2175.data.EWhileExpr.else_body;
#line 588 "src/movecheck.tr"
        mv_expr(cx, c3, st);
#line 589 "src/movecheck.tr"
        mv_branchy_block(cx, body3, st);
#line 590 "src/movecheck.tr"
        mv_branchy_block(cx, eb, st);
    } else if (_t2175.tag == HirExpr_EMatchExpr) {
        __auto_type subj = _t2175.data.EMatchExpr.subj;
__auto_type arms = _t2175.data.EMatchExpr.arms;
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
    } else if (_t2175.tag == HirExpr_ETry) {
        __auto_type tb = _t2175.data.ETry.try_body;
__auto_type catches = _t2175.data.ETry.catches;
__auto_type fb = _t2175.data.ETry.finally_b;
#line 607 "src/movecheck.tr"
        mv_branchy_block(cx, tb, st);
#line 608 "src/movecheck.tr"
        long long ti = 0LL;
#line 609 "src/movecheck.tr"
        while ((ti < catches->len)) {
#line 610 "src/movecheck.tr"
            ({ TrStr _apt_t2191 = _tr_str_retain((*((HirCatchClause**)List_ptr_get(catches, ti)))->err_name); mv_declare(cx, _apt_t2191, st); _tr_str_release(_apt_t2191); });
#line 611 "src/movecheck.tr"
            mv_branchy_block(cx, (*((HirCatchClause**)List_ptr_get(catches, ti)))->body, st);
#line 612 "src/movecheck.tr"
            ti = (ti + 1LL);
        }
#line 613 "src/movecheck.tr"
        mv_branchy_block(cx, fb, st);
    } else if (1) {
        __auto_type _ = _t2175;
        /* pass */
    }
}

__attribute__((hot)) void mv_pat_names(Pattern p, List_TrStr* out) {
#line 617 "src/movecheck.tr"
    __auto_type _t2192 = p;
    if (_t2192.tag == Pattern_PBind) {
        __auto_type n = _t2192.data.PBind.name;
        List_TrStr_append(out, n);
    } else if (_t2192.tag == Pattern_PVariantBind) {
        __auto_type f = _t2192.data.PVariantBind.field;
        List_TrStr_append(out, f);
    } else if (_t2192.tag == Pattern_PVariantBindMany) {
        __auto_type fs = _t2192.data.PVariantBindMany.fields;
#line 621 "src/movecheck.tr"
        long long i = 0LL;
#line 622 "src/movecheck.tr"
        while ((i < fs->len)) {
#line 623 "src/movecheck.tr"
            ({ TrStr _at_t2193 = (List_TrStr_get(fs, i)); List_TrStr_append(out, _at_t2193); _tr_str_release(_at_t2193); });
#line 624 "src/movecheck.tr"
            i = (i + 1LL);
        }
    } else if (_t2192.tag == Pattern_PTuple) {
        __auto_type a = _t2192.data.PTuple.first;
__auto_type b = _t2192.data.PTuple.second;
#line 626 "src/movecheck.tr"
        List_TrStr_append(out, a);
#line 627 "src/movecheck.tr"
        List_TrStr_append(out, b);
    } else if (_t2192.tag == Pattern_POr) {
        __auto_type ps = _t2192.data.POr.patterns;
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
        __auto_type _ = _t2192;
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
        ({ TrStr _at_t2194 = (List_TrStr_get(names, i)); mv_declare(cx, _at_t2194, st); _tr_str_release(_at_t2194); });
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
            ({ TrStr _at_t2195 = (List_TrStr_get(lvs, li)); mv_declare(cx, _at_t2195, s); _tr_str_release(_at_t2195); });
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
            MvState* _cltmp_t2196 = MvState_copy(entry);
            _tr_obj_release(head, _trdrop_MvState);
            head = _cltmp_t2196;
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
    TrStr _sfo_t2197 = cx->site;
    cx->site = _tr_str_lit_len("a binding transfer (`b = a`)", 28LL);
    _tr_str_release(_sfo_t2197);
#line 701 "src/movecheck.tr"
    __auto_type _t2198 = (*val);
    if (_t2198.tag == HirExpr_EIdent) {
        __auto_type nm = _t2198.data.EIdent.name;
__auto_type ty = _t2198.data.EIdent.ty;
#line 703 "src/movecheck.tr"
        mv_use(cx, nm, st);
#line 704 "src/movecheck.tr"
        if (((mv_tracked(cx, nm) && mv_is_move(cx, ty)) && (!_tr_dict_contains(cx->old, _tr_strz(ty->name))))) {
#line 704 "src/movecheck.tr"
            mv_mark(cx, nm, st);
        }
    } else if (1) {
        __auto_type _ = _t2198;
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
    __auto_type _t2199 = (*val);
    if (_t2199.tag == HirExpr_EClosure) {
        __auto_type caps = _t2199.data.EClosure.captures;
#line 711 "src/movecheck.tr"
        ({ __auto_type _ordc_t2201 = (mv_closure_caps(cx, caps)); _tr_dict_set(cx->clcaps, _tr_strz(nm), _ordc_t2201); });
    } else if (1) {
        __auto_type _ = _t2199;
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
    __auto_type _t2202 = (*sp);
    if (_t2202.tag == HirStmt_SLineMarker) {
        __auto_type n = _t2202.data.SLineMarker.n;
        cx->line = n;
    } else if (_t2202.tag == HirStmt_SExpr) {
        __auto_type e = _t2202.data.SExpr.expr;
        mv_expr(cx, e, st);
    } else if (_t2202.tag == HirStmt_SLet) {
        __auto_type nm = _t2202.data.SLet.name;
__auto_type ty = _t2202.data.SLet.ty;
__auto_type val = _t2202.data.SLet.val;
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
    } else if (_t2202.tag == HirStmt_SMultiLet) {
        __auto_type names = _t2202.data.SMultiLet.names;
__auto_type val = _t2202.data.SMultiLet.val;
#line 732 "src/movecheck.tr"
        mv_expr(cx, val, st);
#line 733 "src/movecheck.tr"
        long long ni = 0LL;
#line 734 "src/movecheck.tr"
        while ((ni < names->len)) {
#line 735 "src/movecheck.tr"
            ({ TrStr _at_t2203 = (List_TrStr_get(names, ni)); mv_declare(cx, _at_t2203, st); _tr_str_release(_at_t2203); });
#line 736 "src/movecheck.tr"
            ni = (ni + 1LL);
        }
    } else if (_t2202.tag == HirStmt_SAssign) {
        __auto_type tgt = _t2202.data.SAssign.target;
__auto_type val = _t2202.data.SAssign.val;
#line 738 "src/movecheck.tr"
        if (mv_null(tgt)) {
#line 739 "src/movecheck.tr"
            mv_expr(cx, val, st);
        } else {
#line 741 "src/movecheck.tr"
            __auto_type _t2204 = (*tgt);
            if (_t2204.tag == HirExpr_EIdent) {
                __auto_type tn = _t2204.data.EIdent.name;
#line 743 "src/movecheck.tr"
                mv_bind_rhs(cx, val, st);
#line 744 "src/movecheck.tr"
                if (mv_tracked(cx, tn)) {
#line 745 "src/movecheck.tr"
                    mv_reinit(cx, tn, st);
#line 746 "src/movecheck.tr"
                    mv_note_closure(cx, tn, val);
                }
            } else if (_t2204.tag == HirExpr_ETuple) {
                __auto_type titems = _t2204.data.ETuple.items;
#line 749 "src/movecheck.tr"
                mv_expr(cx, val, st);
#line 750 "src/movecheck.tr"
                long long tti = 0LL;
#line 751 "src/movecheck.tr"
                while ((tti < titems->len)) {
#line 752 "src/movecheck.tr"
                    if ((!mv_null(((HirExpr*)List_ptr_get(titems, tti))))) {
#line 753 "src/movecheck.tr"
                        __auto_type _t2205 = (*((HirExpr*)List_ptr_get(titems, tti)));
                        if (_t2205.tag == HirExpr_EIdent) {
                            __auto_type tin = _t2205.data.EIdent.name;
                            mv_reinit(cx, tin, st);
                        } else if (1) {
                            __auto_type _ = _t2205;
                            mv_expr(cx, ((HirExpr*)List_ptr_get(titems, tti)), st);
                        }
                    }
#line 756 "src/movecheck.tr"
                    tti = (tti + 1LL);
                }
            } else if (1) {
                __auto_type _ = _t2204;
#line 759 "src/movecheck.tr"
                mv_expr(cx, tgt, st);
#line 760 "src/movecheck.tr"
                TrStr _sfo_t2206 = cx->site;
                cx->site = _tr_str_lit_len("a field/element store", 21LL);
                _tr_str_release(_sfo_t2206);
#line 761 "src/movecheck.tr"
                mv_consume(cx, val, st, 2LL);
            }
        }
    } else if (_t2202.tag == HirStmt_SReturn) {
        __auto_type v = _t2202.data.SReturn.val;
#line 763 "src/movecheck.tr"
        if (mv_null(v)) {
#line 763 "src/movecheck.tr"
            /* pass */
        } else {
#line 765 "src/movecheck.tr"
            __auto_type _t2207 = (*v);
            if (_t2207.tag == HirExpr_EClosure) {
                __auto_type caps = _t2207.data.EClosure.captures;
#line 767 "src/movecheck.tr"
                mv_expr(cx, v, st);
#line 768 "src/movecheck.tr"
                ({ List_TrStr* _act_t2209 = (mv_closure_caps(cx, caps)); mv_consume_caps(cx, _act_t2209, st); _tr_drop_val((void*)_act_t2209, ({ static const _TrDropDesc _tdd_t2210 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2210; })); });
            } else if (1) {
                __auto_type _ = _t2207;
#line 770 "src/movecheck.tr"
                TrStr _sfo_t2211 = cx->site;
                cx->site = _tr_str_lit_len("a return", 8LL);
                _tr_str_release(_sfo_t2211);
#line 771 "src/movecheck.tr"
                mv_consume(cx, v, st, 2LL);
            }
        }
#line 772 "src/movecheck.tr"
        st->dead = true;
    } else if (_t2202.tag == HirStmt_SRaise) {
        __auto_type v = _t2202.data.SRaise.val;
#line 774 "src/movecheck.tr"
        mv_expr(cx, v, st);
#line 775 "src/movecheck.tr"
        st->dead = true;
    } else if (_t2202.tag == HirStmt_SDefer) {
        __auto_type ds = _t2202.data.SDefer.stmt;
#line 777 "src/movecheck.tr"
        List_TrStr* ids = (void*)List_TrStr_new();
#line 778 "src/movecheck.tr"
        __auto_type _t2212 = (*ds);
        if (_t2212.tag == HirStmt_SExpr) {
            __auto_type de = _t2212.data.SExpr.expr;
            mv_idents(de, ids);
        } else if (_t2212.tag == HirStmt_SAssign) {
            __auto_type dt = _t2212.data.SAssign.target;
__auto_type dv = _t2212.data.SAssign.val;
#line 781 "src/movecheck.tr"
            mv_idents(dt, ids);
#line 782 "src/movecheck.tr"
            mv_idents(dv, ids);
        } else if (1) {
            __auto_type _ = _t2212;
            /* pass */
        }
#line 784 "src/movecheck.tr"
        long long di = 0LL;
#line 785 "src/movecheck.tr"
        while ((di < ids->len)) {
#line 786 "src/movecheck.tr"
            if (({ TrStr _at_t2213 = (List_TrStr_get(ids, di)); __auto_type _wr = (mv_tracked(cx, _at_t2213)); _tr_str_release(_at_t2213); _wr; })) {
#line 786 "src/movecheck.tr"
                ({ __auto_type _ord_t2215 = (cx->defers); TrStr _at_t2214 = (List_TrStr_get(ids, di)); mv_add(_ord_t2215, _at_t2214); _tr_str_release(_at_t2214); });
            }
#line 787 "src/movecheck.tr"
            di = (di + 1LL);
        }
        List_TrStr_free(ids);
    } else if (_t2202.tag == HirStmt_SBreak) {
        __auto_type v = _t2202.data.SBreak.val;
#line 789 "src/movecheck.tr"
        mv_expr(cx, v, st);
#line 790 "src/movecheck.tr"
        if ((cx->brk_base->len > 0LL)) {
#line 790 "src/movecheck.tr"
            ({ MvState* _ord_t2216 = (MvState_copy(st)); List_ptr_append(cx->brk, _tr_obj_retain(_ord_t2216)); _tr_obj_release(_ord_t2216, _trdrop_MvState); });
        }
#line 791 "src/movecheck.tr"
        st->dead = true;
    } else if (_t2202.tag == HirStmt_SContinue) {
#line 793 "src/movecheck.tr"
        if ((cx->cnt_base->len > 0LL)) {
#line 793 "src/movecheck.tr"
            ({ MvState* _ord_t2217 = (MvState_copy(st)); List_ptr_append(cx->cnt, _tr_obj_retain(_ord_t2217)); _tr_obj_release(_ord_t2217, _trdrop_MvState); });
        }
#line 794 "src/movecheck.tr"
        st->dead = true;
    } else if (_t2202.tag == HirStmt_SUnsafe) {
        __auto_type body = _t2202.data.SUnsafe.body;
#line 796 "src/movecheck.tr"
        cx->unsafe_depth = (cx->unsafe_depth + 1LL);
#line 797 "src/movecheck.tr"
        mv_block(cx, body, st);
#line 798 "src/movecheck.tr"
        cx->unsafe_depth = (cx->unsafe_depth - 1LL);
    } else if (_t2202.tag == HirStmt_SIf) {
        __auto_type cond = _t2202.data.SIf.cond;
__auto_type tb = _t2202.data.SIf.then_b;
__auto_type eb = _t2202.data.SIf.else_b;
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
    } else if (_t2202.tag == HirStmt_SWhile) {
        __auto_type cond = _t2202.data.SWhile.cond;
__auto_type body = _t2202.data.SWhile.body;
#line 808 "src/movecheck.tr"
        bool always = false;
#line 809 "src/movecheck.tr"
        if ((!mv_null(cond))) {
#line 810 "src/movecheck.tr"
            __auto_type _t2218 = (*cond);
            if (_t2218.tag == HirExpr_ELitBool) {
                __auto_type bv = _t2218.data.ELitBool.val;
                always = bv;
            } else if (1) {
                __auto_type _ = _t2218;
                /* pass */
            }
        }
#line 813 "src/movecheck.tr"
        ({ List_TrStr* _act_t2220 = ((void*)List_TrStr_new()); mv_loop(cx, st, cond, _act_t2220, body, always); _tr_drop_val((void*)_act_t2220, ({ static const _TrDropDesc _tdd_t2221 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2221; })); });
    } else if (_t2202.tag == HirStmt_SFor) {
        __auto_type var = _t2202.data.SFor.var;
__auto_type it = _t2202.data.SFor.iter;
__auto_type body = _t2202.data.SFor.body;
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
    } else if (_t2202.tag == HirStmt_SForUnpack) {
        __auto_type vars = _t2202.data.SForUnpack.vars;
__auto_type it = _t2202.data.SForUnpack.iter;
__auto_type body = _t2202.data.SForUnpack.body;
#line 821 "src/movecheck.tr"
        mv_expr(cx, it, st);
#line 822 "src/movecheck.tr"
        long long vi = 0LL;
#line 823 "src/movecheck.tr"
        while ((vi < vars->len)) {
#line 824 "src/movecheck.tr"
            ({ __auto_type _ord_t2223 = (cx->declared); TrStr _at_t2222 = (List_TrStr_get(vars, vi)); mv_add(_ord_t2223, _at_t2222); _tr_str_release(_at_t2222); });
#line 825 "src/movecheck.tr"
            vi = (vi + 1LL);
        }
#line 826 "src/movecheck.tr"
        mv_loop(cx, st, (HirExpr*)(0LL), vars, body, false);
    } else if (_t2202.tag == HirStmt_SMatch) {
        __auto_type subj = _t2202.data.SMatch.expr;
__auto_type arms = _t2202.data.SMatch.arms;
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
    } else if (_t2202.tag == HirStmt_STry) {
        __auto_type tb = _t2202.data.STry.try_body;
__auto_type catches = _t2202.data.STry.catches;
__auto_type fb = _t2202.data.STry.finally_b;
#line 842 "src/movecheck.tr"
        MvState* entry = MvState_copy(st);
#line 843 "src/movecheck.tr"
        MvState* s1 = MvState_copy(st);
#line 844 "src/movecheck.tr"
        List_TrStr* outer_acc = ((List_TrStr*)_tr_coll_retain(cx->try_acc));
#line 845 "src/movecheck.tr"
        { void* _cfn_t2225 = (void*)((void*)List_TrStr_new()); void* _cfo_t2225 = (void*)(cx->try_acc); cx->try_acc = (List_TrStr*)_cfn_t2225; _tr_ar_coll(_cfo_t2225, ({ static const _TrDropDesc _tdd_t2224 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2224; })); }
#line 846 "src/movecheck.tr"
        cx->try_depth = (cx->try_depth + 1LL);
#line 847 "src/movecheck.tr"
        mv_block(cx, tb, s1);
#line 848 "src/movecheck.tr"
        cx->try_depth = (cx->try_depth - 1LL);
#line 849 "src/movecheck.tr"
        List_TrStr* moved_in_try = ((List_TrStr*)_tr_coll_retain(cx->try_acc));
#line 850 "src/movecheck.tr"
        { void* _cfn_t2227 = (void*)(((List_TrStr*)_tr_coll_retain(outer_acc))); void* _cfo_t2227 = (void*)(cx->try_acc); cx->try_acc = (List_TrStr*)_cfn_t2227; _tr_ar_coll(_cfo_t2227, ({ static const _TrDropDesc _tdd_t2226 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2226; })); }
#line 851 "src/movecheck.tr"
        long long tai = 0LL;
#line 852 "src/movecheck.tr"
        while ((tai < moved_in_try->len)) {
#line 853 "src/movecheck.tr"
            if ((cx->try_depth > 0LL)) {
#line 853 "src/movecheck.tr"
                ({ __auto_type _ord_t2229 = (cx->try_acc); TrStr _at_t2228 = (List_TrStr_get(moved_in_try, tai)); mv_add(_ord_t2229, _at_t2228); _tr_str_release(_at_t2228); });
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
            ({ __auto_type _ord_t2231 = (hs->any); TrStr _at_t2230 = (List_TrStr_get(moved_in_try, tai)); mv_add(_ord_t2231, _at_t2230); _tr_str_release(_at_t2230); });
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
            ({ TrStr _apt_t2232 = _tr_str_retain((*((HirCatchClause**)List_ptr_get(catches, ci)))->err_name); mv_declare(cx, _apt_t2232, cs); _tr_str_release(_apt_t2232); });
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
    } else if (_t2202.tag == HirStmt_SAssert) {
        __auto_type c = _t2202.data.SAssert.cond;
__auto_type m = _t2202.data.SAssert.msg;
#line 874 "src/movecheck.tr"
        mv_expr(cx, c, st);
#line 875 "src/movecheck.tr"
        mv_expr(cx, m, st);
    } else if (_t2202.tag == HirStmt_SWith) {
        __auto_type items = _t2202.data.SWith.items;
__auto_type aliases = _t2202.data.SWith.aliases;
__auto_type body = _t2202.data.SWith.body;
#line 877 "src/movecheck.tr"
        mv_exprs(cx, items, st);
#line 878 "src/movecheck.tr"
        long long wi = 0LL;
#line 879 "src/movecheck.tr"
        while ((wi < aliases->len)) {
#line 880 "src/movecheck.tr"
            ({ TrStr _at_t2233 = (List_TrStr_get(aliases, wi)); mv_declare(cx, _at_t2233, st); _tr_str_release(_at_t2233); });
#line 881 "src/movecheck.tr"
            wi = (wi + 1LL);
        }
#line 882 "src/movecheck.tr"
        mv_block(cx, body, st);
    } else if (_t2202.tag == HirStmt_SSpawn) {
        __auto_type e = _t2202.data.SSpawn.expr;
#line 884 "src/movecheck.tr"
        if (mv_null(e)) {
#line 884 "src/movecheck.tr"
            /* pass */
        } else {
#line 886 "src/movecheck.tr"
            __auto_type _t2234 = (*e);
            if (_t2234.tag == HirExpr_ECall) {
                __auto_type sc = _t2234.data.ECall.callee;
__auto_type sargs = _t2234.data.ECall.args;
#line 888 "src/movecheck.tr"
                mv_expr(cx, sc, st);
#line 889 "src/movecheck.tr"
                ({ List_i64* _act_t2236 = (mv_all_mask(sargs->len, 2LL)); mv_args(cx, sargs, _act_t2236, st, _tr_str_lit_len("spawn", 5LL)); _tr_drop_val((void*)_act_t2236, ({ static const _TrDropDesc _tdd_t2237 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2237; })); });
            } else if (_t2234.tag == HirExpr_EClosure) {
                __auto_type caps = _t2234.data.EClosure.captures;
#line 891 "src/movecheck.tr"
                mv_expr(cx, e, st);
#line 892 "src/movecheck.tr"
                ({ List_TrStr* _act_t2239 = (mv_closure_caps(cx, caps)); mv_consume_caps(cx, _act_t2239, st); _tr_drop_val((void*)_act_t2239, ({ static const _TrDropDesc _tdd_t2240 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2240; })); });
            } else if (1) {
                __auto_type _ = _t2234;
                mv_expr(cx, e, st);
            }
        }
    } else if (_t2202.tag == HirStmt_STaskGroup) {
        __auto_type body = _t2202.data.STaskGroup.body;
        mv_block(cx, body, st);
    } else if (_t2202.tag == HirStmt_SGpuBlock) {
        __auto_type body = _t2202.data.SGpuBlock.body;
        mv_block(cx, body, st);
    } else if (1) {
        __auto_type _ = _t2202;
        /* pass */
    }
}

__attribute__((hot)) List_TrStr* mv_run_fn(MvCtx* cx, HirFunction* hf) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 899 "src/movecheck.tr"
    { void* _cfn_t2242 = (void*)((void*)List_TrStr_new()); void* _cfo_t2242 = (void*)(cx->errs); cx->errs = (List_TrStr*)_cfn_t2242; _tr_ar_coll(_cfo_t2242, ({ static const _TrDropDesc _tdd_t2241 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2241; })); }
#line 900 "src/movecheck.tr"
    TrStr _sfo_t2243 = cx->fn_name;
    cx->fn_name = _tr_str_retain(hf->name);
    _tr_str_release(_sfo_t2243);
#line 901 "src/movecheck.tr"
    { void* _cfn_t2245 = (void*)((void*)List_TrStr_new()); void* _cfo_t2245 = (void*)(cx->declared); cx->declared = (List_TrStr*)_cfn_t2245; _tr_ar_coll(_cfo_t2245, ({ static const _TrDropDesc _tdd_t2244 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2244; })); }
#line 902 "src/movecheck.tr"
    { void* _cfn_t2247 = (void*)(_tr_dict_new(4LL)); void* _cfo_t2247 = (void*)(cx->mline); cx->mline = (TrMap*)_cfn_t2247; _tr_ar_coll(_cfo_t2247, ({ static const _TrDropDesc _tdd_t2246 = {_TR_DK_DICT, 0, 0}; &_tdd_t2246; })); }
#line 903 "src/movecheck.tr"
    { void* _cfn_t2250 = (void*)(_tr_dict_new(2LL)); void* _cfo_t2250 = (void*)(cx->clcaps); cx->clcaps = (TrMap*)_cfn_t2250; _tr_ar_coll(_cfo_t2250, ({ static const _TrDropDesc _tdd_t2248 = {_TR_DK_LIST_STR, 0, 0}; static const _TrDropDesc _tdd_t2249 = {_TR_DK_DICT, &_tdd_t2248, 0}; &_tdd_t2249; })); }
#line 904 "src/movecheck.tr"
    { void* _cfn_t2252 = (void*)((void*)List_TrStr_new()); void* _cfo_t2252 = (void*)(cx->defers); cx->defers = (List_TrStr*)_cfn_t2252; _tr_ar_coll(_cfo_t2252, ({ static const _TrDropDesc _tdd_t2251 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2251; })); }
#line 905 "src/movecheck.tr"
    { void* _cfn_t2255 = (void*)((void*)List_ptr_new()); void* _cfo_t2255 = (void*)(cx->brk); cx->brk = (List_ptr*)_cfn_t2255; _tr_ar_coll(_cfo_t2255, ({ static const _TrDropDesc _tdd_t2253 = {_TR_DK_OBJ, 0, _trdrop_MvState}; static const _TrDropDesc _tdd_t2254 = {_TR_DK_LIST_PTR, &_tdd_t2253, 0}; &_tdd_t2254; })); }
#line 906 "src/movecheck.tr"
    { void* _cfn_t2257 = (void*)((void*)List_i64_new()); void* _cfo_t2257 = (void*)(cx->brk_base); cx->brk_base = (List_i64*)_cfn_t2257; _tr_ar_coll(_cfo_t2257, ({ static const _TrDropDesc _tdd_t2256 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2256; })); }
#line 907 "src/movecheck.tr"
    { void* _cfn_t2260 = (void*)((void*)List_ptr_new()); void* _cfo_t2260 = (void*)(cx->cnt); cx->cnt = (List_ptr*)_cfn_t2260; _tr_ar_coll(_cfo_t2260, ({ static const _TrDropDesc _tdd_t2258 = {_TR_DK_OBJ, 0, _trdrop_MvState}; static const _TrDropDesc _tdd_t2259 = {_TR_DK_LIST_PTR, &_tdd_t2258, 0}; &_tdd_t2259; })); }
#line 908 "src/movecheck.tr"
    { void* _cfn_t2262 = (void*)((void*)List_i64_new()); void* _cfo_t2262 = (void*)(cx->cnt_base); cx->cnt_base = (List_i64*)_cfn_t2262; _tr_ar_coll(_cfo_t2262, ({ static const _TrDropDesc _tdd_t2261 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2261; })); }
#line 909 "src/movecheck.tr"
    cx->unsafe_depth = 0LL;
#line 910 "src/movecheck.tr"
    cx->in_defer = false;
#line 911 "src/movecheck.tr"
    cx->line = 0LL;
#line 912 "src/movecheck.tr"
    { void* _cfn_t2264 = (void*)((void*)List_TrStr_new()); void* _cfo_t2264 = (void*)(cx->sh_name); cx->sh_name = (List_TrStr*)_cfn_t2264; _tr_ar_coll(_cfo_t2264, ({ static const _TrDropDesc _tdd_t2263 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2263; })); }
#line 913 "src/movecheck.tr"
    { void* _cfn_t2266 = (void*)((void*)List_i64_new()); void* _cfo_t2266 = (void*)(cx->sh_bits); cx->sh_bits = (List_i64*)_cfn_t2266; _tr_ar_coll(_cfo_t2266, ({ static const _TrDropDesc _tdd_t2265 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2265; })); }
#line 914 "src/movecheck.tr"
    { void* _cfn_t2268 = (void*)((void*)List_i64_new()); void* _cfo_t2268 = (void*)(cx->sh_base); cx->sh_base = (List_i64*)_cfn_t2268; _tr_ar_coll(_cfo_t2268, ({ static const _TrDropDesc _tdd_t2267 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2267; })); }
#line 915 "src/movecheck.tr"
    { void* _cfn_t2270 = (void*)((void*)List_TrStr_new()); void* _cfo_t2270 = (void*)(cx->try_acc); cx->try_acc = (List_TrStr*)_cfn_t2270; _tr_ar_coll(_cfo_t2270, ({ static const _TrDropDesc _tdd_t2269 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2269; })); }
#line 916 "src/movecheck.tr"
    cx->try_depth = 0LL;
#line 917 "src/movecheck.tr"
    long long pi = 0LL;
#line 918 "src/movecheck.tr"
    while ((pi < hf->params->len)) {
#line 919 "src/movecheck.tr"
        ({ __auto_type _ord_t2272 = (cx->declared); TrStr _apt_t2271 = _tr_str_retain(((HirParam*)List_ptr_get(hf->params, pi))->name); mv_add(_ord_t2272, _apt_t2271); _tr_str_release(_apt_t2271); });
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
            if ((({ __auto_type _ord_t2273 = (((HirParam*)List_ptr_get(ex->params, pj))->ty->name); __auto_type _wr = ((!_tr_str_eqv((_ord_t2273), (((HirParam*)List_ptr_get(f->params, pj))->ty->name)))); _wr; }) || ({ __auto_type _ord_t2274 = (((HirParam*)List_ptr_get(ex->params, pj))->ty->is_borrow); __auto_type _wr = ((_ord_t2274 != ((HirParam*)List_ptr_get(f->params, pj))->ty->is_borrow)); _wr; }))) {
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
    HirFunction* _cltmp_t2275 = _tr_obj_retain(f);
    _tr_obj_release(sg->f, _trdrop_HirFunction);
    sg->f = _cltmp_t2275;
#line 938 "src/movecheck.tr"
    sg->lib = f->is_lib;
#line 939 "src/movecheck.tr"
    List_TrStr* gs = (void*)List_TrStr_new();
#line 940 "src/movecheck.tr"
    long long i = 0LL;
#line 941 "src/movecheck.tr"
    while ((i < f->generics->len)) {
#line 942 "src/movecheck.tr"
        ({ TrStr _at_t2276 = (List_TrStr_get(f->generics, i)); List_TrStr_append(gs, _at_t2276); _tr_str_release(_at_t2276); });
#line 943 "src/movecheck.tr"
        i = (i + 1LL);
    }
#line 944 "src/movecheck.tr"
    i = 0LL;
#line 945 "src/movecheck.tr"
    while ((i < cgens->len)) {
#line 946 "src/movecheck.tr"
        ({ TrStr _at_t2277 = (List_TrStr_get(cgens, i)); List_TrStr_append(gs, _at_t2277); _tr_str_release(_at_t2277); });
#line 947 "src/movecheck.tr"
        i = (i + 1LL);
    }
#line 948 "src/movecheck.tr"
    { void* _cfn_t2279 = (void*)(((List_TrStr*)_tr_coll_retain(gs))); void* _cfo_t2279 = (void*)(sg->gens); sg->gens = (List_TrStr*)_cfn_t2279; _tr_ar_coll(_cfo_t2279, ({ static const _TrDropDesc _tdd_t2278 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2278; })); }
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
    { void* _cfn_t2281 = (void*)(((TrMap*)_tr_coll_retain(mvt))); void* _cfo_t2281 = (void*)(cx->mv); cx->mv = (TrMap*)_cfn_t2281; _tr_ar_coll(_cfo_t2281, ({ static const _TrDropDesc _tdd_t2280 = {_TR_DK_DICT, 0, 0}; &_tdd_t2280; })); }
#line 957 "src/movecheck.tr"
    { void* _cfn_t2283 = (void*)(((TrMap*)_tr_coll_retain(oldt))); void* _cfo_t2283 = (void*)(cx->old); cx->old = (TrMap*)_cfn_t2283; _tr_ar_coll(_cfo_t2283, ({ static const _TrDropDesc _tdd_t2282 = {_TR_DK_DICT, 0, 0}; &_tdd_t2282; })); }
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
            ({ TrStr _apt_t2284 = _tr_str_retain(f->name); mv_add_sig(cx, f, _apt_t2284, nogens); _tr_str_release(_apt_t2284); });
        } else {
#line 963 "src/movecheck.tr"
            ({ TrStr _at_t2285 = (({ TrStr _tr_cl = (_tr_strx_concatv((f->class_name), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (f->name)); _tr_str_release(_tr_cl); _tr_cres; })); mv_add_sig(cx, f, _at_t2285, nogens); _tr_str_release(_at_t2285); });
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
            ({ __auto_type _ord_t2288 = (((HirFunction*)List_ptr_get(c->methods, j))); __auto_type _ord_t2286 = (_tr_strx_concatv((c->name), (_tr_str_lit_len(".", 1LL)))); TrStr _at_t2287 = (({ TrStr _tr_cl = (_ord_t2286); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (((HirFunction*)List_ptr_get(c->methods, j))->name)); _tr_str_release(_tr_cl); _tr_cres; })); mv_add_sig(cx, _ord_t2288, _at_t2287, c->generics); _tr_str_release(_at_t2287); });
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
            ({ __auto_type _ord_t2291 = (((HirFunction*)List_ptr_get(en->methods, j2))); __auto_type _ord_t2289 = (_tr_strx_concatv((en->name), (_tr_str_lit_len(".", 1LL)))); TrStr _at_t2290 = (({ TrStr _tr_cl = (_ord_t2289); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (((HirFunction*)List_ptr_get(en->methods, j2))->name)); _tr_str_release(_tr_cl); _tr_cres; })); mv_add_sig(cx, _ord_t2291, _at_t2290, en->generics); _tr_str_release(_at_t2290); });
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
                ({ __auto_type _ord_t2292 = (({ TrStr _tr_cl = (_tr_str_wrap(_tr_int_to_str((long long)(fi)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("@", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t2293 = (({ TrStr _tr_cl = (_ord_t2292); TrStr _tr_cr = (List_TrStr_get(errs, ei)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(out, _at_t2293); _tr_str_release(_at_t2293); });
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

