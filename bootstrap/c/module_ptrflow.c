#include "tauraro_types.h"

bool pf_has(List_TrStr* v, TrStr s);
void pf_add(List_TrStr* v, TrStr s);
bool pf_under(TrStr p, TrStr n);
List_TrStr* pf_vcopy(List_TrStr* v);
List_TrStr* pf_inter(List_TrStr* a, List_TrStr* b);
void pf_assign_from(PfState* into, PfState* o);
bool pf_has_pair(PfState* st, TrStr a, TrStr b);
void pf_merge(PfState* into, PfState* o);
bool pf_null(HirExpr* e);
TrStr pf_path(HirExpr* e);
TrStr pf_root(HirExpr* e);
bool pf_is_dealloc(HirExpr* callee);
TrStr pf_callee_name(HirExpr* callee);
TrStr pf_stack_src(HirExpr* e, PfState* st, PfCtx* cx);
long long pf_lit(HirExpr* e);
bool pf_is_lit(HirExpr* e);
bool pf_named_call(HirExpr* callee, TrStr want);
bool pf_is_alloc(HirExpr* val);
long long pf_alloc_n(HirExpr* val);
bool pf_is_null_lit(HirExpr* val);
long long pf_size_of(PfState* st, TrStr path);
void pf_kill(PfState* st, TrStr path);
void pf_kill_consts(PfState* st);
long long pf_val(PfState* st, HirExpr* e);
List_TrStr* pf_drop_under(List_TrStr* v, TrStr path);
void pf_kill_fields(PfState* st, TrStr path);
void pf_link(PfState* st, TrStr a, TrStr b);
void pf_free(PfState* st, TrStr path);
TrStr pf_is_freed(PfState* st, TrStr path);
bool pf_zeroish(HirExpr* e);
TrStr pf_nulltest(HirExpr* cond);
void pf_refine(PfState* st, TrStr test, bool taken);
void pf_block(PfCtx* cx, HirBlock* b, PfState* st);
void pf_use_msg(PfCtx* cx, TrStr name);
void pf_exprs(PfCtx* cx, List_ptr* v, PfState* st);
void pf_branchy_block(PfCtx* cx, HirBlock* b, PfState* st);
void pf_ptr_checks(PfCtx* cx, PfState* st, HirExpr* o, TrStr m, List_ptr* args);
void pf_expr(PfCtx* cx, HirExpr* e, PfState* st);
void pf_leak_warn(PfCtx* cx, TrStr name, TrStr why);
void pf_leak_check(PfCtx* cx, PfState* st, TrStr why);
void pf_bind(PfCtx* cx, PfState* st, TrStr path, HirExpr* val, bool simple);
long long pf_interior_size(PfState* st, HirExpr* val);
void pf_declare(PfCtx* cx, PfState* st, TrStr name, HirExpr* val);
void pf_assign(PfCtx* cx, PfState* st, HirExpr* tgt, HirExpr* val);
void pf_exit_loop_ctx(PfCtx* cx, PfState* brk_out, PfState* cnt_out);
void pf_loop(PfCtx* cx, PfState* st, HirExpr* cond, TrStr lv, HirBlock* body, bool always);
void pf_stmt(PfCtx* cx, HirStmt* sp, PfState* st);
List_i64* pf_run_fn(HirFunction* hf, TrMap* summaries, TrMap* externs, bool report, List_TrStr* errs);

__attribute__((malloc,returns_nonnull,hot)) PfState* PfState_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 35 "src/ptrflow.tr"
    PfState* s = ((PfState*)_tr_obj_alloc(sizeof(PfState)));
#line 36 "src/ptrflow.tr"
    { void* _cfn_t2194 = (void*)((void*)List_TrStr_new()); void* _cfo_t2194 = (void*)(s->freed); s->freed = (List_TrStr*)_cfn_t2194; _tr_ar_coll(_cfo_t2194, ({ static const _TrDropDesc _tdd_t2193 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2193; })); }
#line 37 "src/ptrflow.tr"
    { void* _cfn_t2196 = (void*)((void*)List_TrStr_new()); void* _cfo_t2196 = (void*)(s->pa); s->pa = (List_TrStr*)_cfn_t2196; _tr_ar_coll(_cfo_t2196, ({ static const _TrDropDesc _tdd_t2195 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2195; })); }
#line 38 "src/ptrflow.tr"
    { void* _cfn_t2198 = (void*)((void*)List_TrStr_new()); void* _cfo_t2198 = (void*)(s->pb); s->pb = (List_TrStr*)_cfn_t2198; _tr_ar_coll(_cfo_t2198, ({ static const _TrDropDesc _tdd_t2197 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2197; })); }
#line 39 "src/ptrflow.tr"
    { void* _cfn_t2200 = (void*)((void*)List_TrStr_new()); void* _cfo_t2200 = (void*)(s->stk); s->stk = (List_TrStr*)_cfn_t2200; _tr_ar_coll(_cfo_t2200, ({ static const _TrDropDesc _tdd_t2199 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2199; })); }
#line 40 "src/ptrflow.tr"
    { void* _cfn_t2202 = (void*)((void*)List_TrStr_new()); void* _cfo_t2202 = (void*)(s->inval); s->inval = (List_TrStr*)_cfn_t2202; _tr_ar_coll(_cfo_t2202, ({ static const _TrDropDesc _tdd_t2201 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2201; })); }
#line 41 "src/ptrflow.tr"
    { void* _cfn_t2204 = (void*)((void*)List_TrStr_new()); void* _cfo_t2204 = (void*)(s->own); s->own = (List_TrStr*)_cfn_t2204; _tr_ar_coll(_cfo_t2204, ({ static const _TrDropDesc _tdd_t2203 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2203; })); }
#line 42 "src/ptrflow.tr"
    { void* _cfn_t2206 = (void*)((void*)List_TrStr_new()); void* _cfo_t2206 = (void*)(s->nul); s->nul = (List_TrStr*)_cfn_t2206; _tr_ar_coll(_cfo_t2206, ({ static const _TrDropDesc _tdd_t2205 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2205; })); }
#line 43 "src/ptrflow.tr"
    { void* _cfn_t2208 = (void*)((void*)List_TrStr_new()); void* _cfo_t2208 = (void*)(s->sz); s->sz = (List_TrStr*)_cfn_t2208; _tr_ar_coll(_cfo_t2208, ({ static const _TrDropDesc _tdd_t2207 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2207; })); }
#line 44 "src/ptrflow.tr"
    s->dead = false;
#line 45 "src/ptrflow.tr"
    return s;
}

__attribute__((hot)) PfState* PfState_copy(PfState* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 48 "src/ptrflow.tr"
    PfState* s = PfState_init();
#line 49 "src/ptrflow.tr"
    long long i = 0LL;
#line 50 "src/ptrflow.tr"
    while ((i < self->freed->len)) {
#line 51 "src/ptrflow.tr"
        ({ TrStr _ord_t2209 = (List_TrStr_get(self->freed, i)); List_TrStr_append(s->freed, _ord_t2209); _tr_str_release(_ord_t2209); });
#line 52 "src/ptrflow.tr"
        i = (i + 1LL);
    }
#line 53 "src/ptrflow.tr"
    i = 0LL;
#line 54 "src/ptrflow.tr"
    while ((i < self->pa->len)) {
#line 55 "src/ptrflow.tr"
        ({ TrStr _ord_t2210 = (List_TrStr_get(self->pa, i)); List_TrStr_append(s->pa, _ord_t2210); _tr_str_release(_ord_t2210); });
#line 56 "src/ptrflow.tr"
        ({ TrStr _ord_t2211 = (List_TrStr_get(self->pb, i)); List_TrStr_append(s->pb, _ord_t2211); _tr_str_release(_ord_t2211); });
#line 57 "src/ptrflow.tr"
        i = (i + 1LL);
    }
#line 58 "src/ptrflow.tr"
    i = 0LL;
#line 59 "src/ptrflow.tr"
    while ((i < self->stk->len)) {
#line 60 "src/ptrflow.tr"
        ({ TrStr _ord_t2212 = (List_TrStr_get(self->stk, i)); List_TrStr_append(s->stk, _ord_t2212); _tr_str_release(_ord_t2212); });
#line 61 "src/ptrflow.tr"
        i = (i + 1LL);
    }
#line 62 "src/ptrflow.tr"
    { void* _cfn_t2214 = (void*)(pf_vcopy(self->inval)); void* _cfo_t2214 = (void*)(s->inval); s->inval = (List_TrStr*)_cfn_t2214; _tr_ar_coll(_cfo_t2214, ({ static const _TrDropDesc _tdd_t2213 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2213; })); }
#line 63 "src/ptrflow.tr"
    { void* _cfn_t2216 = (void*)(pf_vcopy(self->own)); void* _cfo_t2216 = (void*)(s->own); s->own = (List_TrStr*)_cfn_t2216; _tr_ar_coll(_cfo_t2216, ({ static const _TrDropDesc _tdd_t2215 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2215; })); }
#line 64 "src/ptrflow.tr"
    { void* _cfn_t2218 = (void*)(pf_vcopy(self->nul)); void* _cfo_t2218 = (void*)(s->nul); s->nul = (List_TrStr*)_cfn_t2218; _tr_ar_coll(_cfo_t2218, ({ static const _TrDropDesc _tdd_t2217 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2217; })); }
#line 65 "src/ptrflow.tr"
    { void* _cfn_t2220 = (void*)(pf_vcopy(self->sz)); void* _cfo_t2220 = (void*)(s->sz); s->sz = (List_TrStr*)_cfn_t2220; _tr_ar_coll(_cfo_t2220, ({ static const _TrDropDesc _tdd_t2219 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2219; })); }
#line 66 "src/ptrflow.tr"
    s->dead = self->dead;
#line 67 "src/ptrflow.tr"
    return s;
}

__attribute__((malloc,returns_nonnull,hot)) PfCtx* PfCtx_init(TrMap* summaries) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 174 "src/ptrflow.tr"
    PfCtx* c = ((PfCtx*)_tr_obj_alloc(sizeof(PfCtx)));
#line 175 "src/ptrflow.tr"
    { void* _cfn_t2222 = (void*)((void*)List_TrStr_new()); void* _cfo_t2222 = (void*)(c->errs); c->errs = (List_TrStr*)_cfn_t2222; _tr_ar_coll(_cfo_t2222, ({ static const _TrDropDesc _tdd_t2221 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2221; })); }
#line 176 "src/ptrflow.tr"
    c->line = 0LL;
#line 177 "src/ptrflow.tr"
    TrStr _sfo_t2223 = c->fn_name;
    c->fn_name = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t2223);
#line 178 "src/ptrflow.tr"
    c->ret_from = false;
#line 179 "src/ptrflow.tr"
    c->is_main = false;
#line 180 "src/ptrflow.tr"
    { void* _cfn_t2225 = (void*)((void*)List_TrStr_new()); void* _cfo_t2225 = (void*)(c->params); c->params = (List_TrStr*)_cfn_t2225; _tr_ar_coll(_cfo_t2225, ({ static const _TrDropDesc _tdd_t2224 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2224; })); }
#line 181 "src/ptrflow.tr"
    { void* _cfn_t2227 = (void*)((void*)List_TrStr_new()); void* _cfo_t2227 = (void*)(c->locals); c->locals = (List_TrStr*)_cfn_t2227; _tr_ar_coll(_cfo_t2227, ({ static const _TrDropDesc _tdd_t2226 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2226; })); }
#line 182 "src/ptrflow.tr"
    { void* _cfn_t2230 = (void*)(((TrMap*)_tr_coll_retain(summaries))); void* _cfo_t2230 = (void*)(c->summaries); c->summaries = (TrMap*)_cfn_t2230; _tr_ar_coll(_cfo_t2230, ({ static const _TrDropDesc _tdd_t2228 = {_TR_DK_LIST_FLAT, 0, 0}; static const _TrDropDesc _tdd_t2229 = {_TR_DK_DICT, &_tdd_t2228, 0}; &_tdd_t2229; })); }
#line 183 "src/ptrflow.tr"
    PfState* _cltmp_t2231 = PfState_init();
    _tr_obj_release(c->ret_acc, _trdrop_PfState);
    c->ret_acc = _cltmp_t2231;
#line 184 "src/ptrflow.tr"
    c->ret_acc->dead = true;
#line 185 "src/ptrflow.tr"
    c->ret_seen = false;
#line 186 "src/ptrflow.tr"
    { void* _cfn_t2234 = (void*)((void*)List_ptr_new()); void* _cfo_t2234 = (void*)(c->brk); c->brk = (List_ptr*)_cfn_t2234; _tr_ar_coll(_cfo_t2234, ({ static const _TrDropDesc _tdd_t2232 = {_TR_DK_OBJ, 0, _trdrop_PfState}; static const _TrDropDesc _tdd_t2233 = {_TR_DK_LIST_PTR, &_tdd_t2232, 0}; &_tdd_t2233; })); }
#line 187 "src/ptrflow.tr"
    { void* _cfn_t2236 = (void*)((void*)List_i64_new()); void* _cfo_t2236 = (void*)(c->brk_base); c->brk_base = (List_i64*)_cfn_t2236; _tr_ar_coll(_cfo_t2236, ({ static const _TrDropDesc _tdd_t2235 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2235; })); }
#line 188 "src/ptrflow.tr"
    { void* _cfn_t2239 = (void*)((void*)List_ptr_new()); void* _cfo_t2239 = (void*)(c->cnt); c->cnt = (List_ptr*)_cfn_t2239; _tr_ar_coll(_cfo_t2239, ({ static const _TrDropDesc _tdd_t2237 = {_TR_DK_OBJ, 0, _trdrop_PfState}; static const _TrDropDesc _tdd_t2238 = {_TR_DK_LIST_PTR, &_tdd_t2237, 0}; &_tdd_t2238; })); }
#line 189 "src/ptrflow.tr"
    { void* _cfn_t2241 = (void*)((void*)List_i64_new()); void* _cfo_t2241 = (void*)(c->cnt_base); c->cnt_base = (List_i64*)_cfn_t2241; _tr_ar_coll(_cfo_t2241, ({ static const _TrDropDesc _tdd_t2240 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2240; })); }
#line 190 "src/ptrflow.tr"
    c->report = true;
#line 191 "src/ptrflow.tr"
    { void* _cfn_t2243 = (void*)(_tr_dict_new(4LL)); void* _cfo_t2243 = (void*)(c->alloc_line); c->alloc_line = (TrMap*)_cfn_t2243; _tr_ar_coll(_cfo_t2243, ({ static const _TrDropDesc _tdd_t2242 = {_TR_DK_DICT, 0, 0}; &_tdd_t2242; })); }
#line 192 "src/ptrflow.tr"
    c->noesc = false;
#line 193 "src/ptrflow.tr"
    c->in_defer = false;
#line 194 "src/ptrflow.tr"
    c->unsafe_depth = 0LL;
#line 195 "src/ptrflow.tr"
    { void* _cfn_t2246 = (void*)(_tr_dict_new(4LL)); void* _cfo_t2246 = (void*)(c->origin); c->origin = (TrMap*)_cfn_t2246; _tr_ar_coll(_cfo_t2246, ({ static const _TrDropDesc _tdd_t2244 = {_TR_DK_STRBOX, 0, 0}; static const _TrDropDesc _tdd_t2245 = {_TR_DK_DICT, &_tdd_t2244, 0}; &_tdd_t2245; })); }
#line 196 "src/ptrflow.tr"
    { void* _cfn_t2248 = (void*)(_tr_dict_new(2LL)); void* _cfo_t2248 = (void*)(c->externs); c->externs = (TrMap*)_cfn_t2248; _tr_ar_coll(_cfo_t2248, ({ static const _TrDropDesc _tdd_t2247 = {_TR_DK_DICT, 0, 0}; &_tdd_t2247; })); }
#line 197 "src/ptrflow.tr"
    return c;
}

__attribute__((hot)) void PfCtx_err(PfCtx* self, TrStr msg) {
#line 200 "src/ptrflow.tr"
    if ((!self->report)) {
#line 200 "src/ptrflow.tr"
        return;
    }
#line 201 "src/ptrflow.tr"
    TrStr e = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_str_wrap(_tr_int_to_str((long long)(self->line)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("|", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (msg)); _tr_str_release(_tr_cl); _tr_cres; });
#line 202 "src/ptrflow.tr"
    if ((!pf_has(self->errs, e))) {
#line 202 "src/ptrflow.tr"
        List_TrStr_append(self->errs, e);
    }
    _tr_str_release(e);
}

__attribute__((hot)) bool pf_has(List_TrStr* v, TrStr s) {
#line 70 "src/ptrflow.tr"
    long long i = 0LL;
#line 71 "src/ptrflow.tr"
    while ((i < v->len)) {
#line 72 "src/ptrflow.tr"
        if (({ TrStr _cmpa_t2249 = (List_TrStr_get(v, i)); TrStr _cmpb_t2250 = (s); _Bool _cmpr_t2251 = _tr_str_eqv(_cmpa_t2249, _cmpb_t2250); _tr_str_release(_cmpa_t2249); _cmpr_t2251; })) {
#line 72 "src/ptrflow.tr"
            return true;
        }
#line 73 "src/ptrflow.tr"
        i = (i + 1LL);
    }
#line 74 "src/ptrflow.tr"
    return false;
}

__attribute__((hot)) void pf_add(List_TrStr* v, TrStr s) {
#line 77 "src/ptrflow.tr"
    if ((!pf_has(v, s))) {
#line 77 "src/ptrflow.tr"
        List_TrStr_append(v, s);
    }
}

__attribute__((hot)) bool pf_under(TrStr p, TrStr n) {
#line 81 "src/ptrflow.tr"
    if (_tr_str_eqv((p), (n))) {
#line 81 "src/ptrflow.tr"
        return true;
    }
#line 82 "src/ptrflow.tr"
    return _tr_str_starts_withv((p), (_tr_strx_concatv((n), (_tr_str_lit_len(".", 1LL)))));
}

__attribute__((hot)) List_TrStr* pf_vcopy(List_TrStr* v) {
#line 85 "src/ptrflow.tr"
    List_TrStr* o = (void*)List_TrStr_new();
#line 86 "src/ptrflow.tr"
    long long i = 0LL;
#line 87 "src/ptrflow.tr"
    while ((i < v->len)) {
#line 88 "src/ptrflow.tr"
        ({ TrStr _at_t2252 = (List_TrStr_get(v, i)); List_TrStr_append(o, _at_t2252); _tr_str_release(_at_t2252); });
#line 89 "src/ptrflow.tr"
        i = (i + 1LL);
    }
#line 90 "src/ptrflow.tr"
    return o;
}

__attribute__((hot)) List_TrStr* pf_inter(List_TrStr* a, List_TrStr* b) {
#line 93 "src/ptrflow.tr"
    List_TrStr* o = (void*)List_TrStr_new();
#line 94 "src/ptrflow.tr"
    long long i = 0LL;
#line 95 "src/ptrflow.tr"
    while ((i < a->len)) {
#line 96 "src/ptrflow.tr"
        if (({ TrStr _at_t2253 = (List_TrStr_get(a, i)); __auto_type _wr = (pf_has(b, _at_t2253)); _tr_str_release(_at_t2253); _wr; })) {
#line 96 "src/ptrflow.tr"
            ({ TrStr _at_t2254 = (List_TrStr_get(a, i)); List_TrStr_append(o, _at_t2254); _tr_str_release(_at_t2254); });
        }
#line 97 "src/ptrflow.tr"
        i = (i + 1LL);
    }
#line 98 "src/ptrflow.tr"
    return o;
}

__attribute__((hot)) void pf_assign_from(PfState* into, PfState* o) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 101 "src/ptrflow.tr"
    { void* _cfn_t2256 = (void*)(pf_vcopy(o->freed)); void* _cfo_t2256 = (void*)(into->freed); into->freed = (List_TrStr*)_cfn_t2256; _tr_ar_coll(_cfo_t2256, ({ static const _TrDropDesc _tdd_t2255 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2255; })); }
#line 102 "src/ptrflow.tr"
    { void* _cfn_t2258 = (void*)(pf_vcopy(o->pa)); void* _cfo_t2258 = (void*)(into->pa); into->pa = (List_TrStr*)_cfn_t2258; _tr_ar_coll(_cfo_t2258, ({ static const _TrDropDesc _tdd_t2257 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2257; })); }
#line 103 "src/ptrflow.tr"
    { void* _cfn_t2260 = (void*)(pf_vcopy(o->pb)); void* _cfo_t2260 = (void*)(into->pb); into->pb = (List_TrStr*)_cfn_t2260; _tr_ar_coll(_cfo_t2260, ({ static const _TrDropDesc _tdd_t2259 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2259; })); }
#line 104 "src/ptrflow.tr"
    { void* _cfn_t2262 = (void*)(pf_vcopy(o->stk)); void* _cfo_t2262 = (void*)(into->stk); into->stk = (List_TrStr*)_cfn_t2262; _tr_ar_coll(_cfo_t2262, ({ static const _TrDropDesc _tdd_t2261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2261; })); }
#line 105 "src/ptrflow.tr"
    { void* _cfn_t2264 = (void*)(pf_vcopy(o->inval)); void* _cfo_t2264 = (void*)(into->inval); into->inval = (List_TrStr*)_cfn_t2264; _tr_ar_coll(_cfo_t2264, ({ static const _TrDropDesc _tdd_t2263 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2263; })); }
#line 106 "src/ptrflow.tr"
    { void* _cfn_t2266 = (void*)(pf_vcopy(o->own)); void* _cfo_t2266 = (void*)(into->own); into->own = (List_TrStr*)_cfn_t2266; _tr_ar_coll(_cfo_t2266, ({ static const _TrDropDesc _tdd_t2265 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2265; })); }
#line 107 "src/ptrflow.tr"
    { void* _cfn_t2268 = (void*)(pf_vcopy(o->nul)); void* _cfo_t2268 = (void*)(into->nul); into->nul = (List_TrStr*)_cfn_t2268; _tr_ar_coll(_cfo_t2268, ({ static const _TrDropDesc _tdd_t2267 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2267; })); }
#line 108 "src/ptrflow.tr"
    { void* _cfn_t2270 = (void*)(pf_vcopy(o->sz)); void* _cfo_t2270 = (void*)(into->sz); into->sz = (List_TrStr*)_cfn_t2270; _tr_ar_coll(_cfo_t2270, ({ static const _TrDropDesc _tdd_t2269 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2269; })); }
#line 109 "src/ptrflow.tr"
    into->dead = o->dead;
}

__attribute__((hot)) bool pf_has_pair(PfState* st, TrStr a, TrStr b) {
#line 112 "src/ptrflow.tr"
    long long i = 0LL;
#line 113 "src/ptrflow.tr"
    while ((i < st->pa->len)) {
#line 114 "src/ptrflow.tr"
        if ((({ TrStr _cmpa_t2271 = (List_TrStr_get(st->pa, i)); TrStr _cmpb_t2272 = (a); _Bool _cmpr_t2273 = _tr_str_eqv(_cmpa_t2271, _cmpb_t2272); _tr_str_release(_cmpa_t2271); _cmpr_t2273; }) && ({ TrStr _cmpa_t2274 = (List_TrStr_get(st->pb, i)); TrStr _cmpb_t2275 = (b); _Bool _cmpr_t2276 = _tr_str_eqv(_cmpa_t2274, _cmpb_t2275); _tr_str_release(_cmpa_t2274); _cmpr_t2276; }))) {
#line 114 "src/ptrflow.tr"
            return true;
        }
#line 115 "src/ptrflow.tr"
        i = (i + 1LL);
    }
#line 116 "src/ptrflow.tr"
    return false;
}

__attribute__((hot)) void pf_merge(PfState* into, PfState* o) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 120 "src/ptrflow.tr"
    if (o->dead) {
#line 120 "src/ptrflow.tr"
        return;
    }
#line 121 "src/ptrflow.tr"
    if (into->dead) {
#line 122 "src/ptrflow.tr"
        pf_assign_from(into, o);
#line 123 "src/ptrflow.tr"
        return;
    }
#line 124 "src/ptrflow.tr"
    long long i = 0LL;
#line 125 "src/ptrflow.tr"
    while ((i < o->freed->len)) {
#line 126 "src/ptrflow.tr"
        ({ __auto_type _ord_t2278 = (into->freed); TrStr _at_t2277 = (List_TrStr_get(o->freed, i)); pf_add(_ord_t2278, _at_t2277); _tr_str_release(_at_t2277); });
#line 127 "src/ptrflow.tr"
        i = (i + 1LL);
    }
#line 128 "src/ptrflow.tr"
    i = 0LL;
#line 129 "src/ptrflow.tr"
    while ((i < o->pa->len)) {
#line 130 "src/ptrflow.tr"
        if (({ TrStr _at_t2279 = (List_TrStr_get(o->pa, i)); TrStr _at_t2280 = (List_TrStr_get(o->pb, i)); __auto_type _wr = ((!pf_has_pair(into, _at_t2279, _at_t2280))); _tr_str_release(_at_t2279); _tr_str_release(_at_t2280); _wr; })) {
#line 131 "src/ptrflow.tr"
            ({ TrStr _ord_t2281 = (List_TrStr_get(o->pa, i)); List_TrStr_append(into->pa, _ord_t2281); _tr_str_release(_ord_t2281); });
#line 132 "src/ptrflow.tr"
            ({ TrStr _ord_t2282 = (List_TrStr_get(o->pb, i)); List_TrStr_append(into->pb, _ord_t2282); _tr_str_release(_ord_t2282); });
        }
#line 133 "src/ptrflow.tr"
        i = (i + 1LL);
    }
#line 134 "src/ptrflow.tr"
    i = 0LL;
#line 135 "src/ptrflow.tr"
    while ((i < o->stk->len)) {
#line 136 "src/ptrflow.tr"
        ({ __auto_type _ord_t2284 = (into->stk); TrStr _at_t2283 = (List_TrStr_get(o->stk, i)); pf_add(_ord_t2284, _at_t2283); _tr_str_release(_at_t2283); });
#line 137 "src/ptrflow.tr"
        i = (i + 1LL);
    }
#line 138 "src/ptrflow.tr"
    i = 0LL;
#line 139 "src/ptrflow.tr"
    while ((i < o->own->len)) {
#line 140 "src/ptrflow.tr"
        ({ __auto_type _ord_t2286 = (into->own); TrStr _at_t2285 = (List_TrStr_get(o->own, i)); pf_add(_ord_t2286, _at_t2285); _tr_str_release(_at_t2285); });
#line 141 "src/ptrflow.tr"
        i = (i + 1LL);
    }
#line 142 "src/ptrflow.tr"
    i = 0LL;
#line 143 "src/ptrflow.tr"
    while ((i < o->inval->len)) {
#line 144 "src/ptrflow.tr"
        ({ __auto_type _ord_t2288 = (into->inval); TrStr _at_t2287 = (List_TrStr_get(o->inval, i)); pf_add(_ord_t2288, _at_t2287); _tr_str_release(_at_t2287); });
#line 145 "src/ptrflow.tr"
        i = (i + 1LL);
    }
#line 146 "src/ptrflow.tr"
    { void* _cfn_t2290 = (void*)(pf_inter(into->nul, o->nul)); void* _cfo_t2290 = (void*)(into->nul); into->nul = (List_TrStr*)_cfn_t2290; _tr_ar_coll(_cfo_t2290, ({ static const _TrDropDesc _tdd_t2289 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2289; })); }
#line 147 "src/ptrflow.tr"
    { void* _cfn_t2292 = (void*)(pf_inter(into->sz, o->sz)); void* _cfo_t2292 = (void*)(into->sz); into->sz = (List_TrStr*)_cfn_t2292; _tr_ar_coll(_cfo_t2292, ({ static const _TrDropDesc _tdd_t2291 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2291; })); }
}

__attribute__((hot)) bool pf_null(HirExpr* e) {
#line 207 "src/ptrflow.tr"
    return (((unsigned long long)(e)) == ((unsigned long long)(0LL)));
}

__attribute__((hot)) TrStr pf_path(HirExpr* e) {
#line 211 "src/ptrflow.tr"
    if (pf_null(e)) {
#line 211 "src/ptrflow.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 212 "src/ptrflow.tr"
    __auto_type _t2293 = _TR_PTR_DEREF(e);
    if (_t2293.tag == HirExpr_EIdent) {
        __auto_type nm = _t2293.data.EIdent.name;
        TrStr _trret205 = _tr_str_retain(nm);
        return _trret205;
    } else if (_t2293.tag == HirExpr_EPropAccess) {
        __auto_type o = _t2293.data.EPropAccess.obj;
__auto_type p = _t2293.data.EPropAccess.prop;
#line 215 "src/ptrflow.tr"
        TrStr po = pf_path(o);
#line 216 "src/ptrflow.tr"
        if ((!_tr_str_eqv((po), (_tr_str_lit_len("", 0LL))))) {
#line 216 "src/ptrflow.tr"
            TrStr _trret206 = ({ TrStr _tr_cl = (_tr_strx_concatv((po), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (p)); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(po);
            return _trret206;
        }
#line 217 "src/ptrflow.tr"
        _tr_str_release(po);
        return _tr_str_lit_len("", 0LL);
    } else if (1) {
        __auto_type _ = _t2293;
        return _tr_str_lit_len("", 0LL);
    }
}

__attribute__((hot)) TrStr pf_root(HirExpr* e) {
#line 222 "src/ptrflow.tr"
    if (pf_null(e)) {
#line 222 "src/ptrflow.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 223 "src/ptrflow.tr"
    __auto_type _t2294 = _TR_PTR_DEREF(e);
    if (_t2294.tag == HirExpr_EIdent) {
        __auto_type nm = _t2294.data.EIdent.name;
        TrStr _trret207 = _tr_str_retain(nm);
        return _trret207;
    } else if (_t2294.tag == HirExpr_EPropAccess) {
        __auto_type o = _t2294.data.EPropAccess.obj;
__auto_type p = _t2294.data.EPropAccess.prop;
        TrStr _trret208 = pf_path(e);
        return _trret208;
    } else if (_t2294.tag == HirExpr_ECast) {
        __auto_type x = _t2294.data.ECast.expr;
        return pf_root(x);
    } else if (_t2294.tag == HirExpr_EMethodCall) {
        __auto_type o = _t2294.data.EMethodCall.obj;
__auto_type m = _t2294.data.EMethodCall.method;
#line 228 "src/ptrflow.tr"
        if ((((_tr_str_eqv((m), (_tr_str_lit_len("offset", 6LL))) || _tr_str_eqv((m), (_tr_str_lit_len("add", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("sub", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("cast", 4LL))))) {
#line 228 "src/ptrflow.tr"
            TrStr _trret209 = pf_root(o);
            return _trret209;
        }
#line 229 "src/ptrflow.tr"
        return _tr_str_lit_len("", 0LL);
    } else if (1) {
        __auto_type _ = _t2294;
        return _tr_str_lit_len("", 0LL);
    }
}

__attribute__((hot)) bool pf_is_dealloc(HirExpr* callee) {
#line 233 "src/ptrflow.tr"
    if (pf_null(callee)) {
#line 233 "src/ptrflow.tr"
        return false;
    }
#line 234 "src/ptrflow.tr"
    __auto_type _t2295 = _TR_PTR_DEREF(callee);
    if (_t2295.tag == HirExpr_EIdent) {
        __auto_type nm = _t2295.data.EIdent.name;
        bool _trret210 = _tr_str_eqv((nm), (_tr_str_lit_len("dealloc", 7LL)));
        return _trret210;
    } else if (_t2295.tag == HirExpr_EIndex) {
        __auto_type o = _t2295.data.EIndex.obj;
#line 237 "src/ptrflow.tr"
        __auto_type _t2296 = _TR_PTR_DEREF(o);
        if (_t2296.tag == HirExpr_EIdent) {
            __auto_type nm = _t2296.data.EIdent.name;
            bool _trret211 = _tr_str_eqv((nm), (_tr_str_lit_len("dealloc", 7LL)));
            return _trret211;
        } else if (1) {
            __auto_type _ = _t2296;
            return false;
        }
    } else if (1) {
        __auto_type _ = _t2295;
        return false;
    }
}

__attribute__((hot)) TrStr pf_callee_name(HirExpr* callee) {
#line 243 "src/ptrflow.tr"
    if (pf_null(callee)) {
#line 243 "src/ptrflow.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 244 "src/ptrflow.tr"
    __auto_type _t2297 = _TR_PTR_DEREF(callee);
    if (_t2297.tag == HirExpr_EIdent) {
        __auto_type nm = _t2297.data.EIdent.name;
        TrStr _trret212 = _tr_str_retain(nm);
        return _trret212;
    } else if (1) {
        __auto_type _ = _t2297;
        return _tr_str_lit_len("", 0LL);
    }
}

__attribute__((hot)) TrStr pf_stack_src(HirExpr* e, PfState* st, PfCtx* cx) {
#line 250 "src/ptrflow.tr"
    if (pf_null(e)) {
#line 250 "src/ptrflow.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 251 "src/ptrflow.tr"
    __auto_type _t2298 = _TR_PTR_DEREF(e);
    if (_t2298.tag == HirExpr_EUnaryOp) {
        __auto_type op = _t2298.data.EUnaryOp.op;
__auto_type x = _t2298.data.EUnaryOp.expr;
#line 253 "src/ptrflow.tr"
        if ((_tr_str_eqv((op), (_tr_str_lit_len("&", 1LL))) && (!pf_null(x)))) {
#line 254 "src/ptrflow.tr"
            __auto_type _t2299 = _TR_PTR_DEREF(x);
            if (_t2299.tag == HirExpr_EIdent) {
                __auto_type nm = _t2299.data.EIdent.name;
#line 256 "src/ptrflow.tr"
                if (((!_tr_str_eqv((nm), (_tr_str_lit_len("self", 4LL)))) && (pf_has(cx->locals, nm) || pf_has(cx->params, nm)))) {
#line 256 "src/ptrflow.tr"
                    TrStr _trret213 = _tr_str_retain(nm);
                    return _trret213;
                }
            } else if (1) {
                __auto_type _ = _t2299;
                /* pass */
            }
        }
#line 258 "src/ptrflow.tr"
        return _tr_str_lit_len("", 0LL);
    } else if (_t2298.tag == HirExpr_EIdent) {
        __auto_type nm = _t2298.data.EIdent.name;
#line 260 "src/ptrflow.tr"
        if (pf_has(st->stk, nm)) {
#line 261 "src/ptrflow.tr"
            if (_tr_dict_contains(cx->origin, _tr_strz(nm))) {
#line 261 "src/ptrflow.tr"
                TrStr _trret214 = _tr_str_retain(_tr_str_unbox(_tr_dict_get(cx->origin, _tr_strz(nm))));
                return _trret214;
            }
#line 262 "src/ptrflow.tr"
            TrStr _trret215 = _tr_str_retain(nm);
            return _trret215;
        }
#line 263 "src/ptrflow.tr"
        return _tr_str_lit_len("", 0LL);
    } else if (_t2298.tag == HirExpr_ECast) {
        __auto_type x = _t2298.data.ECast.expr;
        return pf_stack_src(x, st, cx);
    } else if (_t2298.tag == HirExpr_EMethodCall) {
        __auto_type o = _t2298.data.EMethodCall.obj;
__auto_type m = _t2298.data.EMethodCall.method;
#line 266 "src/ptrflow.tr"
        if ((((_tr_str_eqv((m), (_tr_str_lit_len("offset", 6LL))) || _tr_str_eqv((m), (_tr_str_lit_len("add", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("sub", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("cast", 4LL))))) {
#line 266 "src/ptrflow.tr"
            TrStr _trret216 = pf_stack_src(o, st, cx);
            return _trret216;
        }
#line 267 "src/ptrflow.tr"
        return _tr_str_lit_len("", 0LL);
    } else if (1) {
        __auto_type _ = _t2298;
        return _tr_str_lit_len("", 0LL);
    }
}

__attribute__((hot)) long long pf_lit(HirExpr* e) {
#line 272 "src/ptrflow.tr"
    if (pf_null(e)) {
#line 272 "src/ptrflow.tr"
        return (-4611686018427387904LL);
    }
#line 273 "src/ptrflow.tr"
    __auto_type _t2300 = _TR_PTR_DEREF(e);
    if (_t2300.tag == HirExpr_ELitInt) {
        __auto_type v = _t2300.data.ELitInt.val;
        return v;
    } else if (_t2300.tag == HirExpr_EUnaryOp) {
        __auto_type op = _t2300.data.EUnaryOp.op;
__auto_type x = _t2300.data.EUnaryOp.expr;
#line 276 "src/ptrflow.tr"
        if ((_tr_str_eqv((op), (_tr_str_lit_len("-", 1LL))) && (!pf_null(x)))) {
#line 277 "src/ptrflow.tr"
            __auto_type _t2301 = _TR_PTR_DEREF(x);
            if (_t2301.tag == HirExpr_ELitInt) {
                __auto_type v2 = _t2301.data.ELitInt.val;
                long long _trret217 = (0LL - v2);
                return _trret217;
            } else if (1) {
                __auto_type _ = _t2301;
                return (-4611686018427387904LL);
            }
        }
#line 280 "src/ptrflow.tr"
        return (-4611686018427387904LL);
    } else if (1) {
        __auto_type _ = _t2300;
        return (-4611686018427387904LL);
    }
}

__attribute__((hot)) bool pf_is_lit(HirExpr* e) {
#line 284 "src/ptrflow.tr"
    return (pf_lit(e) != (-4611686018427387904LL));
}

__attribute__((hot)) bool pf_named_call(HirExpr* callee, TrStr want) {
#line 287 "src/ptrflow.tr"
    if (pf_null(callee)) {
#line 287 "src/ptrflow.tr"
        return false;
    }
#line 288 "src/ptrflow.tr"
    __auto_type _t2302 = _TR_PTR_DEREF(callee);
    if (_t2302.tag == HirExpr_EIdent) {
        __auto_type nm = _t2302.data.EIdent.name;
        bool _trret218 = _tr_str_eqv((nm), (want));
        return _trret218;
    } else if (_t2302.tag == HirExpr_EIndex) {
        __auto_type o = _t2302.data.EIndex.obj;
#line 291 "src/ptrflow.tr"
        __auto_type _t2303 = _TR_PTR_DEREF(o);
        if (_t2303.tag == HirExpr_EIdent) {
            __auto_type nm = _t2303.data.EIdent.name;
            bool _trret219 = _tr_str_eqv((nm), (want));
            return _trret219;
        } else if (1) {
            __auto_type _ = _t2303;
            return false;
        }
    } else if (1) {
        __auto_type _ = _t2302;
        return false;
    }
}

__attribute__((hot)) bool pf_is_alloc(HirExpr* val) {
#line 297 "src/ptrflow.tr"
    if (pf_null(val)) {
#line 297 "src/ptrflow.tr"
        return false;
    }
#line 298 "src/ptrflow.tr"
    __auto_type _t2304 = _TR_PTR_DEREF(val);
    if (_t2304.tag == HirExpr_ECall) {
        __auto_type callee = _t2304.data.ECall.callee;
        return pf_named_call(callee, _tr_str_lit_len("alloc", 5LL));
    } else if (1) {
        __auto_type _ = _t2304;
        return false;
    }
}

__attribute__((hot)) long long pf_alloc_n(HirExpr* val) {
#line 303 "src/ptrflow.tr"
    __auto_type _t2305 = _TR_PTR_DEREF(val);
    if (_t2305.tag == HirExpr_ECall) {
        __auto_type args = _t2305.data.ECall.args;
#line 305 "src/ptrflow.tr"
        if ((args->len == 1LL)) {
#line 305 "src/ptrflow.tr"
            return pf_lit(((HirExpr*)List_ptr_get(args, 0LL)));
        }
#line 306 "src/ptrflow.tr"
        return (-4611686018427387904LL);
    } else if (1) {
        __auto_type _ = _t2305;
        return (-4611686018427387904LL);
    }
}

__attribute__((hot)) bool pf_is_null_lit(HirExpr* val) {
#line 311 "src/ptrflow.tr"
    if (pf_null(val)) {
#line 311 "src/ptrflow.tr"
        return false;
    }
#line 312 "src/ptrflow.tr"
    __auto_type _t2306 = _TR_PTR_DEREF(val);
    if (_t2306.tag == HirExpr_ELitNone) {
        __auto_type _ = _t2306.data.ELitNone.ty;
        return true;
    } else if (_t2306.tag == HirExpr_ELitInt) {
        __auto_type v = _t2306.data.ELitInt.val;
__auto_type ty = _t2306.data.ELitInt.ty;
        bool _trret220 = ((v == 0LL) && _tr_str_eqv((ty->name), (_tr_str_lit_len("Pointer", 7LL))));
        return _trret220;
    } else if (_t2306.tag == HirExpr_ECast) {
        __auto_type x = _t2306.data.ECast.expr;
__auto_type ty = _t2306.data.ECast.target_ty;
#line 316 "src/ptrflow.tr"
        if ((pf_null(x) || (!_tr_str_eqv((ty->name), (_tr_str_lit_len("Pointer", 7LL)))))) {
#line 316 "src/ptrflow.tr"
            return false;
        }
#line 317 "src/ptrflow.tr"
        __auto_type _t2307 = _TR_PTR_DEREF(x);
        if (_t2307.tag == HirExpr_ELitInt) {
            __auto_type v = _t2307.data.ELitInt.val;
            bool _trret221 = (v == 0LL);
            return _trret221;
        } else if (1) {
            __auto_type _ = _t2307;
            return false;
        }
    } else if (1) {
        __auto_type _ = _t2306;
        return false;
    }
}

__attribute__((hot)) long long pf_size_of(PfState* st, TrStr path) {
#line 323 "src/ptrflow.tr"
    long long i = 0LL;
#line 324 "src/ptrflow.tr"
    while ((i < st->sz->len)) {
#line 325 "src/ptrflow.tr"
        TrStr e = List_TrStr_get(st->sz, i);
#line 326 "src/ptrflow.tr"
        long long eq = _tr_str_index_ofv((e), (_tr_str_lit_len("=", 1LL)));
#line 327 "src/ptrflow.tr"
        if (({ TrStr _cmpa_t2308 = (_tr_str_slicev((e), 0LL, eq)); TrStr _cmpb_t2309 = (path); _Bool _cmpr_t2310 = _tr_str_eqv(_cmpa_t2308, _cmpb_t2309); _tr_str_release(_cmpa_t2308); _cmpr_t2310; })) {
#line 327 "src/ptrflow.tr"
            long long _trret222 = _tr_str_to_int(_tr_strz(_tr_str_slicev((e), (eq + 1LL), _tr_str_lenv((e)))));
            _tr_str_release(e);
            return _trret222;
        }
#line 328 "src/ptrflow.tr"
        i = (i + 1LL);
        _tr_str_release(e);
    }
#line 329 "src/ptrflow.tr"
    return (-1LL);
}

__attribute__((hot)) void pf_kill(PfState* st, TrStr path) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 334 "src/ptrflow.tr"
    List_TrStr* nf = (void*)List_TrStr_new();
#line 335 "src/ptrflow.tr"
    long long i = 0LL;
#line 336 "src/ptrflow.tr"
    while ((i < st->freed->len)) {
#line 337 "src/ptrflow.tr"
        if (({ TrStr _at_t2311 = (List_TrStr_get(st->freed, i)); __auto_type _wr = ((!pf_under(_at_t2311, path))); _tr_str_release(_at_t2311); _wr; })) {
#line 337 "src/ptrflow.tr"
            ({ TrStr _at_t2312 = (List_TrStr_get(st->freed, i)); List_TrStr_append(nf, _at_t2312); _tr_str_release(_at_t2312); });
        }
#line 338 "src/ptrflow.tr"
        i = (i + 1LL);
    }
#line 339 "src/ptrflow.tr"
    { void* _cfn_t2314 = (void*)(((List_TrStr*)_tr_coll_retain(nf))); void* _cfo_t2314 = (void*)(st->freed); st->freed = (List_TrStr*)_cfn_t2314; _tr_ar_coll(_cfo_t2314, ({ static const _TrDropDesc _tdd_t2313 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2313; })); }
#line 340 "src/ptrflow.tr"
    List_TrStr* na = (void*)List_TrStr_new();
#line 341 "src/ptrflow.tr"
    List_TrStr* nb = (void*)List_TrStr_new();
#line 342 "src/ptrflow.tr"
    i = 0LL;
#line 343 "src/ptrflow.tr"
    while ((i < st->pa->len)) {
#line 344 "src/ptrflow.tr"
        if ((({ TrStr _at_t2315 = (List_TrStr_get(st->pa, i)); __auto_type _wr = ((!pf_under(_at_t2315, path))); _tr_str_release(_at_t2315); _wr; }) && ({ TrStr _at_t2316 = (List_TrStr_get(st->pb, i)); __auto_type _wr = ((!pf_under(_at_t2316, path))); _tr_str_release(_at_t2316); _wr; }))) {
#line 345 "src/ptrflow.tr"
            ({ TrStr _at_t2317 = (List_TrStr_get(st->pa, i)); List_TrStr_append(na, _at_t2317); _tr_str_release(_at_t2317); });
#line 346 "src/ptrflow.tr"
            ({ TrStr _at_t2318 = (List_TrStr_get(st->pb, i)); List_TrStr_append(nb, _at_t2318); _tr_str_release(_at_t2318); });
        }
#line 347 "src/ptrflow.tr"
        i = (i + 1LL);
    }
#line 348 "src/ptrflow.tr"
    { void* _cfn_t2320 = (void*)(((List_TrStr*)_tr_coll_retain(na))); void* _cfo_t2320 = (void*)(st->pa); st->pa = (List_TrStr*)_cfn_t2320; _tr_ar_coll(_cfo_t2320, ({ static const _TrDropDesc _tdd_t2319 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2319; })); }
#line 349 "src/ptrflow.tr"
    { void* _cfn_t2322 = (void*)(((List_TrStr*)_tr_coll_retain(nb))); void* _cfo_t2322 = (void*)(st->pb); st->pb = (List_TrStr*)_cfn_t2322; _tr_ar_coll(_cfo_t2322, ({ static const _TrDropDesc _tdd_t2321 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2321; })); }
#line 350 "src/ptrflow.tr"
    List_TrStr* ns = (void*)List_TrStr_new();
#line 351 "src/ptrflow.tr"
    i = 0LL;
#line 352 "src/ptrflow.tr"
    while ((i < st->stk->len)) {
#line 353 "src/ptrflow.tr"
        if (({ TrStr _at_t2323 = (List_TrStr_get(st->stk, i)); __auto_type _wr = ((!pf_under(_at_t2323, path))); _tr_str_release(_at_t2323); _wr; })) {
#line 353 "src/ptrflow.tr"
            ({ TrStr _at_t2324 = (List_TrStr_get(st->stk, i)); List_TrStr_append(ns, _at_t2324); _tr_str_release(_at_t2324); });
        }
#line 354 "src/ptrflow.tr"
        i = (i + 1LL);
    }
#line 355 "src/ptrflow.tr"
    { void* _cfn_t2326 = (void*)(((List_TrStr*)_tr_coll_retain(ns))); void* _cfo_t2326 = (void*)(st->stk); st->stk = (List_TrStr*)_cfn_t2326; _tr_ar_coll(_cfo_t2326, ({ static const _TrDropDesc _tdd_t2325 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2325; })); }
#line 356 "src/ptrflow.tr"
    { void* _cfn_t2328 = (void*)(pf_drop_under(st->own, path)); void* _cfo_t2328 = (void*)(st->own); st->own = (List_TrStr*)_cfn_t2328; _tr_ar_coll(_cfo_t2328, ({ static const _TrDropDesc _tdd_t2327 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2327; })); }
#line 357 "src/ptrflow.tr"
    { void* _cfn_t2330 = (void*)(pf_drop_under(st->inval, path)); void* _cfo_t2330 = (void*)(st->inval); st->inval = (List_TrStr*)_cfn_t2330; _tr_ar_coll(_cfo_t2330, ({ static const _TrDropDesc _tdd_t2329 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2329; })); }
#line 358 "src/ptrflow.tr"
    { void* _cfn_t2332 = (void*)(pf_drop_under(st->nul, path)); void* _cfo_t2332 = (void*)(st->nul); st->nul = (List_TrStr*)_cfn_t2332; _tr_ar_coll(_cfo_t2332, ({ static const _TrDropDesc _tdd_t2331 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2331; })); }
#line 359 "src/ptrflow.tr"
    List_TrStr* nz = (void*)List_TrStr_new();
#line 360 "src/ptrflow.tr"
    i = 0LL;
#line 361 "src/ptrflow.tr"
    while ((i < st->sz->len)) {
#line 362 "src/ptrflow.tr"
        TrStr e = List_TrStr_get(st->sz, i);
#line 363 "src/ptrflow.tr"
        long long eq = _tr_str_index_ofv((e), (_tr_str_lit_len("=", 1LL)));
#line 364 "src/ptrflow.tr"
        TrStr ek = _tr_str_slicev((e), 0LL, eq);
#line 365 "src/ptrflow.tr"
        if (((!pf_under(ek, path)) && ({ TrStr _cmpa_t2333 = (ek); TrStr _cmpb_t2334 = (_tr_strx_concatv((_tr_str_lit_len("#", 1LL)), (path))); _Bool _cmpr_t2335 = !_tr_str_eqv(_cmpa_t2333, _cmpb_t2334); _tr_str_release(_cmpb_t2334); _cmpr_t2335; }))) {
#line 365 "src/ptrflow.tr"
            List_TrStr_append(nz, e);
        }
#line 366 "src/ptrflow.tr"
        i = (i + 1LL);
        _tr_str_release(e);
        _tr_str_release(ek);
    }
#line 367 "src/ptrflow.tr"
    { void* _cfn_t2337 = (void*)(((List_TrStr*)_tr_coll_retain(nz))); void* _cfo_t2337 = (void*)(st->sz); st->sz = (List_TrStr*)_cfn_t2337; _tr_ar_coll(_cfo_t2337, ({ static const _TrDropDesc _tdd_t2336 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2336; })); }
    List_TrStr_free(nf);
    List_TrStr_free(na);
    List_TrStr_free(nb);
    List_TrStr_free(ns);
    List_TrStr_free(nz);
}

__attribute__((hot)) void pf_kill_consts(PfState* st) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 372 "src/ptrflow.tr"
    List_TrStr* nz = (void*)List_TrStr_new();
#line 373 "src/ptrflow.tr"
    long long i = 0LL;
#line 374 "src/ptrflow.tr"
    while ((i < st->sz->len)) {
#line 375 "src/ptrflow.tr"
        if ((!_tr_str_starts_withv((List_TrStr_get(st->sz, i)), (_tr_str_lit_len("#", 1LL))))) {
#line 375 "src/ptrflow.tr"
            ({ TrStr _at_t2338 = (List_TrStr_get(st->sz, i)); List_TrStr_append(nz, _at_t2338); _tr_str_release(_at_t2338); });
        }
#line 376 "src/ptrflow.tr"
        i = (i + 1LL);
    }
#line 377 "src/ptrflow.tr"
    { void* _cfn_t2340 = (void*)(((List_TrStr*)_tr_coll_retain(nz))); void* _cfo_t2340 = (void*)(st->sz); st->sz = (List_TrStr*)_cfn_t2340; _tr_ar_coll(_cfo_t2340, ({ static const _TrDropDesc _tdd_t2339 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2339; })); }
    List_TrStr_free(nz);
}

__attribute__((hot)) long long pf_val(PfState* st, HirExpr* e) {
#line 381 "src/ptrflow.tr"
    long long v = pf_lit(e);
#line 382 "src/ptrflow.tr"
    if ((v != (-4611686018427387904LL))) {
#line 382 "src/ptrflow.tr"
        return v;
    }
#line 383 "src/ptrflow.tr"
    if (pf_null(e)) {
#line 383 "src/ptrflow.tr"
        return v;
    }
#line 384 "src/ptrflow.tr"
    __auto_type _t2341 = _TR_PTR_DEREF(e);
    if (_t2341.tag == HirExpr_EIdent) {
        __auto_type nm = _t2341.data.EIdent.name;
#line 386 "src/ptrflow.tr"
        long long i = 0LL;
#line 387 "src/ptrflow.tr"
        while ((i < st->sz->len)) {
#line 388 "src/ptrflow.tr"
            TrStr en = List_TrStr_get(st->sz, i);
#line 389 "src/ptrflow.tr"
            long long eq = _tr_str_index_ofv((en), (_tr_str_lit_len("=", 1LL)));
#line 390 "src/ptrflow.tr"
            if (({ TrStr _cmpa_t2342 = (_tr_str_slicev((en), 0LL, eq)); TrStr _cmpb_t2343 = (_tr_strx_concatv((_tr_str_lit_len("#", 1LL)), (nm))); _Bool _cmpr_t2344 = _tr_str_eqv(_cmpa_t2342, _cmpb_t2343); _tr_str_release(_cmpa_t2342); _tr_str_release(_cmpb_t2343); _cmpr_t2344; })) {
#line 390 "src/ptrflow.tr"
                long long _trret223 = _tr_str_to_int(_tr_strz(_tr_str_slicev((en), (eq + 1LL), _tr_str_lenv((en)))));
                _tr_str_release(en);
                return _trret223;
            }
#line 391 "src/ptrflow.tr"
            i = (i + 1LL);
            _tr_str_release(en);
        }
    } else if (1) {
        __auto_type _ = _t2341;
        /* pass */
    }
#line 393 "src/ptrflow.tr"
    return v;
}

__attribute__((hot)) List_TrStr* pf_drop_under(List_TrStr* v, TrStr path) {
#line 396 "src/ptrflow.tr"
    List_TrStr* o = (void*)List_TrStr_new();
#line 397 "src/ptrflow.tr"
    long long i = 0LL;
#line 398 "src/ptrflow.tr"
    while ((i < v->len)) {
#line 399 "src/ptrflow.tr"
        if (({ TrStr _at_t2345 = (List_TrStr_get(v, i)); __auto_type _wr = ((!pf_under(_at_t2345, path))); _tr_str_release(_at_t2345); _wr; })) {
#line 399 "src/ptrflow.tr"
            ({ TrStr _at_t2346 = (List_TrStr_get(v, i)); List_TrStr_append(o, _at_t2346); _tr_str_release(_at_t2346); });
        }
#line 400 "src/ptrflow.tr"
        i = (i + 1LL);
    }
#line 401 "src/ptrflow.tr"
    return o;
}

__attribute__((hot)) void pf_kill_fields(PfState* st, TrStr path) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 405 "src/ptrflow.tr"
    List_TrStr* nf = (void*)List_TrStr_new();
#line 406 "src/ptrflow.tr"
    long long i = 0LL;
#line 407 "src/ptrflow.tr"
    while ((i < st->freed->len)) {
#line 408 "src/ptrflow.tr"
        TrStr f = List_TrStr_get(st->freed, i);
#line 409 "src/ptrflow.tr"
        if ((!((!_tr_str_eqv((f), (path))) && pf_under(f, path)))) {
#line 409 "src/ptrflow.tr"
            List_TrStr_append(nf, f);
        }
#line 410 "src/ptrflow.tr"
        i = (i + 1LL);
        _tr_str_release(f);
    }
#line 411 "src/ptrflow.tr"
    { void* _cfn_t2348 = (void*)(((List_TrStr*)_tr_coll_retain(nf))); void* _cfo_t2348 = (void*)(st->freed); st->freed = (List_TrStr*)_cfn_t2348; _tr_ar_coll(_cfo_t2348, ({ static const _TrDropDesc _tdd_t2347 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2347; })); }
    List_TrStr_free(nf);
}

__attribute__((hot)) void pf_link(PfState* st, TrStr a, TrStr b) {
#line 414 "src/ptrflow.tr"
    if (_tr_str_eqv((a), (b))) {
#line 414 "src/ptrflow.tr"
        return;
    }
#line 415 "src/ptrflow.tr"
    if ((!pf_has_pair(st, a, b))) {
#line 416 "src/ptrflow.tr"
        List_TrStr_append(st->pa, a);
#line 417 "src/ptrflow.tr"
        List_TrStr_append(st->pb, b);
    }
#line 418 "src/ptrflow.tr"
    if ((!pf_has_pair(st, b, a))) {
#line 419 "src/ptrflow.tr"
        List_TrStr_append(st->pa, b);
#line 420 "src/ptrflow.tr"
        List_TrStr_append(st->pb, a);
    }
}

__attribute__((hot)) void pf_free(PfState* st, TrStr path) {
#line 424 "src/ptrflow.tr"
    pf_add(st->freed, path);
#line 425 "src/ptrflow.tr"
    bool changed = true;
#line 426 "src/ptrflow.tr"
    long long guard = 0LL;
#line 427 "src/ptrflow.tr"
    while ((changed && (guard < 8LL))) {
#line 428 "src/ptrflow.tr"
        changed = false;
#line 429 "src/ptrflow.tr"
        guard = (guard + 1LL);
#line 430 "src/ptrflow.tr"
        long long i = 0LL;
#line 431 "src/ptrflow.tr"
        while ((i < st->pa->len)) {
#line 432 "src/ptrflow.tr"
            if ((({ __auto_type _ord_t2350 = (st->freed); TrStr _at_t2349 = (List_TrStr_get(st->pa, i)); __auto_type _wr = (pf_has(_ord_t2350, _at_t2349)); _tr_str_release(_at_t2349); _wr; }) && ({ __auto_type _ord_t2352 = (st->freed); TrStr _at_t2351 = (List_TrStr_get(st->pb, i)); __auto_type _wr = ((!pf_has(_ord_t2352, _at_t2351))); _tr_str_release(_at_t2351); _wr; }))) {
#line 433 "src/ptrflow.tr"
                ({ TrStr _ord_t2353 = (List_TrStr_get(st->pb, i)); List_TrStr_append(st->freed, _ord_t2353); _tr_str_release(_ord_t2353); });
#line 434 "src/ptrflow.tr"
                changed = true;
            }
#line 435 "src/ptrflow.tr"
            i = (i + 1LL);
        }
    }
}

__attribute__((hot)) TrStr pf_is_freed(PfState* st, TrStr path) {
#line 439 "src/ptrflow.tr"
    long long i = 0LL;
#line 440 "src/ptrflow.tr"
    while ((i < st->freed->len)) {
#line 441 "src/ptrflow.tr"
        TrStr f = List_TrStr_get(st->freed, i);
#line 442 "src/ptrflow.tr"
        if (_tr_str_eqv((f), (path))) {
#line 442 "src/ptrflow.tr"
            TrStr _trret224 = _tr_str_retain(f);
            _tr_str_release(f);
            return _trret224;
        }
#line 443 "src/ptrflow.tr"
        i = (i + 1LL);
        _tr_str_release(f);
    }
#line 444 "src/ptrflow.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) bool pf_zeroish(HirExpr* e) {
#line 449 "src/ptrflow.tr"
    if (pf_null(e)) {
#line 449 "src/ptrflow.tr"
        return false;
    }
#line 450 "src/ptrflow.tr"
    if (pf_is_null_lit(e)) {
#line 450 "src/ptrflow.tr"
        return true;
    }
#line 451 "src/ptrflow.tr"
    __auto_type _t2354 = _TR_PTR_DEREF(e);
    if (_t2354.tag == HirExpr_ELitInt) {
        __auto_type v = _t2354.data.ELitInt.val;
        return (v == 0LL);
    } else if (_t2354.tag == HirExpr_ECast) {
        __auto_type x = _t2354.data.ECast.expr;
        return pf_zeroish(x);
    } else if (1) {
        __auto_type _ = _t2354;
        return false;
    }
}

__attribute__((hot)) TrStr pf_nulltest(HirExpr* cond) {
#line 458 "src/ptrflow.tr"
    if (pf_null(cond)) {
#line 458 "src/ptrflow.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 459 "src/ptrflow.tr"
    __auto_type _t2355 = _TR_PTR_DEREF(cond);
    if (_t2355.tag == HirExpr_EBinOp) {
        __auto_type op = _t2355.data.EBinOp.op;
__auto_type l = _t2355.data.EBinOp.left;
__auto_type r = _t2355.data.EBinOp.right;
#line 461 "src/ptrflow.tr"
        if (((!_tr_str_eqv((op), (_tr_str_lit_len("==", 2LL)))) && (!_tr_str_eqv((op), (_tr_str_lit_len("!=", 2LL)))))) {
#line 461 "src/ptrflow.tr"
            return _tr_str_lit_len("", 0LL);
        }
#line 462 "src/ptrflow.tr"
        TrStr pth = _tr_str_lit_len("", 0LL);
#line 463 "src/ptrflow.tr"
        if (pf_zeroish(r)) {
#line 463 "src/ptrflow.tr"
            TrStr _strtmp_t2356 = pf_root(l);
            _tr_str_release(pth);
            pth = _strtmp_t2356;
        } else if (pf_zeroish(l)) {
#line 464 "src/ptrflow.tr"
            TrStr _strtmp_t2357 = pf_root(r);
            _tr_str_release(pth);
            pth = _strtmp_t2357;
        }
#line 465 "src/ptrflow.tr"
        if (_tr_str_eqv((pth), (_tr_str_lit_len("", 0LL)))) {
#line 465 "src/ptrflow.tr"
            _tr_str_release(pth);
            return _tr_str_lit_len("", 0LL);
        }
#line 466 "src/ptrflow.tr"
        TrStr _trret225 = ({ TrStr _tr_cl = (_tr_strx_concatv((op), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (pth)); _tr_str_release(_tr_cl); _tr_cres; });
        _tr_str_release(pth);
        return _trret225;
    } else if (1) {
        __auto_type _ = _t2355;
        return _tr_str_lit_len("", 0LL);
    }
}

__attribute__((hot)) void pf_refine(PfState* st, TrStr test, bool taken) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 471 "src/ptrflow.tr"
    if (_tr_str_eqv((test), (_tr_str_lit_len("", 0LL)))) {
#line 471 "src/ptrflow.tr"
        return;
    }
#line 472 "src/ptrflow.tr"
    TrStr op = _tr_str_slicev((test), 0LL, 2LL);
#line 473 "src/ptrflow.tr"
    TrStr pth = _tr_str_slicev((test), 3LL, _tr_str_lenv((test)));
#line 474 "src/ptrflow.tr"
    bool is_null_here = (_tr_str_eqv((op), (_tr_str_lit_len("==", 2LL))) == taken);
#line 475 "src/ptrflow.tr"
    if ((!is_null_here)) {
#line 475 "src/ptrflow.tr"
        { void* _cfn_t2359 = (void*)(pf_drop_under(st->nul, pth)); void* _cfo_t2359 = (void*)(st->nul); st->nul = (List_TrStr*)_cfn_t2359; _tr_ar_coll(_cfo_t2359, ({ static const _TrDropDesc _tdd_t2358 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2358; })); }
    }
    _tr_str_release(op);
    _tr_str_release(pth);
}

__attribute__((hot)) void pf_block(PfCtx* cx, HirBlock* b, PfState* st) {
#line 478 "src/ptrflow.tr"
    long long i = 0LL;
#line 479 "src/ptrflow.tr"
    while ((i < b->stmts->len)) {
#line 480 "src/ptrflow.tr"
        pf_stmt(cx, ((HirStmt*)List_ptr_get(b->stmts, i)), st);
#line 481 "src/ptrflow.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void pf_use_msg(PfCtx* cx, TrStr name) {
#line 484 "src/ptrflow.tr"
    ({ TrStr _at_t2360 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[M-6] '", 7LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' was freed by 'dealloc()' and can no longer be used.\n      FIX: Remove all uses of '", 85LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' after 'dealloc()', or restructure so the pointer is freed only when no longer needed (or re-assign it a fresh value first). A pointer that is deallocated on only some paths, or in a previous loop iteration, counts as freed.", 225LL))); _tr_str_release(_tr_cl); _tr_cres; })); PfCtx_err(cx, _at_t2360); _tr_str_release(_at_t2360); });
}

__attribute__((hot)) void pf_exprs(PfCtx* cx, List_ptr* v, PfState* st) {
#line 487 "src/ptrflow.tr"
    long long i = 0LL;
#line 488 "src/ptrflow.tr"
    while ((i < v->len)) {
#line 489 "src/ptrflow.tr"
        pf_expr(cx, ((HirExpr*)List_ptr_get(v, i)), st);
#line 490 "src/ptrflow.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void pf_branchy_block(PfCtx* cx, HirBlock* b, PfState* st) {
#line 494 "src/ptrflow.tr"
    PfState* c = PfState_copy(st);
#line 495 "src/ptrflow.tr"
    pf_block(cx, b, c);
#line 496 "src/ptrflow.tr"
    pf_merge(st, c);
    _tr_obj_release(c, _trdrop_PfState);
}

__attribute__((hot)) void pf_ptr_checks(PfCtx* cx, PfState* st, HirExpr* o, TrStr m, List_ptr* args) {
#line 499 "src/ptrflow.tr"
    TrStr np = pf_path(o);
#line 500 "src/ptrflow.tr"
    if (((!_tr_str_eqv((np), (_tr_str_lit_len("", 0LL)))) && (_tr_str_eqv((m), (_tr_str_lit_len("read", 4LL))) || _tr_str_eqv((m), (_tr_str_lit_len("write", 5LL)))))) {
#line 501 "src/ptrflow.tr"
        if (pf_has(st->nul, np)) {
#line 502 "src/ptrflow.tr"
            ({ TrStr _at_t2361 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[P-3] '.", 8LL)), (m))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("()' on '", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (np)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which is a null pointer here (null dereference).\n      FIX: allocate it (alloc[T](n)) or check it for null before dereferencing.", 131LL))); _tr_str_release(_tr_cl); _tr_cres; })); PfCtx_err(cx, _at_t2361); _tr_str_release(_at_t2361); });
        } else if ((pf_size_of(st, np) == 0LL)) {
#line 504 "src/ptrflow.tr"
            ({ TrStr _at_t2362 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[P-3] '.", 8LL)), (m))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("()' on '", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (np)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which was allocated with 0 elements (out of bounds).\n      FIX: allocate at least one element, or do not dereference an empty block.", 135LL))); _tr_str_release(_tr_cl); _tr_cres; })); PfCtx_err(cx, _at_t2362); _tr_str_release(_at_t2362); });
        }
    }
#line 505 "src/ptrflow.tr"
    if (((_tr_str_eqv((m), (_tr_str_lit_len("offset", 6LL))) && (!_tr_str_eqv((np), (_tr_str_lit_len("", 0LL))))) && (args->len == 1LL))) {
#line 506 "src/ptrflow.tr"
        long long sz = pf_size_of(st, np);
#line 507 "src/ptrflow.tr"
        long long k = pf_val(st, ((HirExpr*)List_ptr_get(args, 0LL)));
#line 508 "src/ptrflow.tr"
        if ((((sz >= 0LL) && (k != (-4611686018427387904LL))) && ((k < 0LL) || (k > sz)))) {
#line 509 "src/ptrflow.tr"
            ({ __auto_type _ord_t2363 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[P-3] '", 7LL)), (np))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".offset(", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(k)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(")' moves outside the ", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t2364 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t2363); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(sz)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("-element block '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (np)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' was allocated with (undefined behaviour even before it is dereferenced).\n      FIX: keep the offset in 0 .. n (one-past-the-end) of the alloc[T](n) block.", 156LL))); _tr_str_release(_tr_cl); _tr_cres; })); PfCtx_err(cx, _at_t2364); _tr_str_release(_at_t2364); });
        }
    }
#line 510 "src/ptrflow.tr"
    if (((_tr_str_eqv((m), (_tr_str_lit_len("read", 4LL))) || _tr_str_eqv((m), (_tr_str_lit_len("write", 5LL)))) && (!pf_null(o)))) {
#line 511 "src/ptrflow.tr"
        __auto_type _t2365 = _TR_PTR_DEREF(o);
        if (_t2365.tag == HirExpr_EMethodCall) {
            __auto_type bo = _t2365.data.EMethodCall.obj;
__auto_type bm = _t2365.data.EMethodCall.method;
__auto_type bargs = _t2365.data.EMethodCall.args;
#line 513 "src/ptrflow.tr"
            if ((_tr_str_eqv((bm), (_tr_str_lit_len("offset", 6LL))) && (bargs->len == 1LL))) {
#line 514 "src/ptrflow.tr"
                TrStr bp = pf_path(bo);
#line 515 "src/ptrflow.tr"
                long long bsz = (-1LL);
#line 516 "src/ptrflow.tr"
                if ((!_tr_str_eqv((bp), (_tr_str_lit_len("", 0LL))))) {
#line 516 "src/ptrflow.tr"
                    bsz = pf_size_of(st, bp);
                }
#line 517 "src/ptrflow.tr"
                long long bk = pf_val(st, ((HirExpr*)List_ptr_get(bargs, 0LL)));
#line 518 "src/ptrflow.tr"
                if ((((bsz >= 0LL) && (bk != (-4611686018427387904LL))) && ((bk < 0LL) || (bk >= bsz)))) {
#line 519 "src/ptrflow.tr"
                    ({ __auto_type _ord_t2366 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[P-3] '", 7LL)), (bp))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".offset(", 8LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bk)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(").", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (m)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("()' is outside the ", 19LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t2367 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t2366); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bsz)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("-element block '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (bp)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' was allocated with (out-of-bounds access).\n      FIX: keep the offset in 0 .. n-1 of the alloc[T](n) block, or use a List[T] (bounds-checked).", 144LL))); _tr_str_release(_tr_cl); _tr_cres; })); PfCtx_err(cx, _at_t2367); _tr_str_release(_at_t2367); });
                }
                _tr_str_release(bp);
            }
        } else if (1) {
            __auto_type _ = _t2365;
            /* pass */
        }
    }
    _tr_str_release(np);
}

__attribute__((hot)) void pf_expr(PfCtx* cx, HirExpr* e, PfState* st) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 523 "src/ptrflow.tr"
    if (pf_null(e)) {
#line 523 "src/ptrflow.tr"
        return;
    }
#line 524 "src/ptrflow.tr"
    __auto_type _t2368 = _TR_PTR_DEREF(e);
    if (_t2368.tag == HirExpr_EIdent) {
        __auto_type nm = _t2368.data.EIdent.name;
#line 526 "src/ptrflow.tr"
        if (pf_has(st->freed, nm)) {
#line 527 "src/ptrflow.tr"
            pf_use_msg(cx, nm);
#line 528 "src/ptrflow.tr"
            pf_kill(st, nm);
        }
#line 529 "src/ptrflow.tr"
        if (((!cx->noesc) && pf_has(st->own, nm))) {
#line 529 "src/ptrflow.tr"
            { void* _cfn_t2370 = (void*)(pf_drop_under(st->own, nm)); void* _cfo_t2370 = (void*)(st->own); st->own = (List_TrStr*)_cfn_t2370; _tr_ar_coll(_cfo_t2370, ({ static const _TrDropDesc _tdd_t2369 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2369; })); }
        }
#line 532 "src/ptrflow.tr"
        if ((pf_has(st->inval, nm) && (_tr_str_eqv((hir_expr_type(e)->name), (_tr_str_lit_len("Pointer", 7LL))) || _tr_str_eqv((hir_expr_type(e)->name), (_tr_str_lit_len("RawPtr", 6LL)))))) {
#line 533 "src/ptrflow.tr"
            ({ TrStr _at_t2371 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[M-6] '", 7LL)), (nm))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' points into the buffer of a List that was grown, shrunk or cleared after the pointer was taken; the buffer may have moved or been freed, so the pointer dangles.\n      FIX: take the pointer (`l as Pointer[T]`) again after the last mutation of the list, or index the list instead of holding a raw pointer.", 305LL))); _tr_str_release(_tr_cl); _tr_cres; })); PfCtx_err(cx, _at_t2371); _tr_str_release(_at_t2371); });
#line 534 "src/ptrflow.tr"
            { void* _cfn_t2373 = (void*)(pf_drop_under(st->inval, nm)); void* _cfo_t2373 = (void*)(st->inval); st->inval = (List_TrStr*)_cfn_t2373; _tr_ar_coll(_cfo_t2373, ({ static const _TrDropDesc _tdd_t2372 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2372; })); }
        }
    } else if (_t2368.tag == HirExpr_EPropAccess) {
        __auto_type o = _t2368.data.EPropAccess.obj;
__auto_type p = _t2368.data.EPropAccess.prop;
#line 536 "src/ptrflow.tr"
        if (((!pf_null(o)) && _tr_str_eqv((hir_expr_type(o)->name), (_tr_str_lit_len("Pointer", 7LL))))) {
#line 537 "src/ptrflow.tr"
            TrStr wh = _tr_str_lit_len("inside an 'unsafe:' block ", 26LL);
#line 538 "src/ptrflow.tr"
            if ((cx->unsafe_depth == 0LL)) {
#line 538 "src/ptrflow.tr"
                TrStr _strtmp_t2374 = _tr_str_lit_len("", 0LL);
                _tr_str_release(wh);
                wh = _strtmp_t2374;
            }
#line 539 "src/ptrflow.tr"
            ({ TrStr _at_t2375 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[P-2] '.", 8LL)), (p))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is a field access through a raw Pointer, which has no fields.\n      FIX: read the pointee ", 92LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (wh)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("first, e.g. `unsafe:` then `p.read().", 37LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (p)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("` (and `p.write(v)` to store a whole value), or keep the data in a class / List[T].", 83LL))); _tr_str_release(_tr_cl); _tr_cres; })); PfCtx_err(cx, _at_t2375); _tr_str_release(_at_t2375); });
            _tr_str_release(wh);
        }
#line 540 "src/ptrflow.tr"
        TrStr pp = pf_path(e);
#line 541 "src/ptrflow.tr"
        if (((!_tr_str_eqv((pp), (_tr_str_lit_len("", 0LL)))) && pf_has(st->freed, pp))) {
#line 542 "src/ptrflow.tr"
            pf_use_msg(cx, pp);
#line 543 "src/ptrflow.tr"
            pf_kill(st, pp);
        }
#line 544 "src/ptrflow.tr"
        pf_expr(cx, o, st);
        _tr_str_release(pp);
    } else if (_t2368.tag == HirExpr_EBinOp) {
        __auto_type bop = _t2368.data.EBinOp.op;
__auto_type l = _t2368.data.EBinOp.left;
__auto_type r = _t2368.data.EBinOp.right;
#line 546 "src/ptrflow.tr"
        if (((((cx->unsafe_depth == 0LL) && (_tr_str_eqv((bop), (_tr_str_lit_len("+", 1LL))) || _tr_str_eqv((bop), (_tr_str_lit_len("-", 1LL))))) && (!pf_null(l))) && _tr_str_eqv((hir_expr_type(l)->name), (_tr_str_lit_len("Pointer", 7LL))))) {
#line 547 "src/ptrflow.tr"
            ({ TrStr _at_t2376 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[P-2] pointer arithmetic with '", 31LL)), (bop))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' can create an out-of-bounds pointer and must be inside an 'unsafe:' block.\n      FIX: wrap it in 'unsafe:', or use a safe slice / List[T] instead of pointer math.", 164LL))); _tr_str_release(_tr_cl); _tr_cres; })); PfCtx_err(cx, _at_t2376); _tr_str_release(_at_t2376); });
        }
#line 548 "src/ptrflow.tr"
        pf_expr(cx, l, st);
#line 549 "src/ptrflow.tr"
        pf_expr(cx, r, st);
    } else if (_t2368.tag == HirExpr_EUnaryOp) {
        __auto_type uop = _t2368.data.EUnaryOp.op;
__auto_type x = _t2368.data.EUnaryOp.expr;
#line 551 "src/ptrflow.tr"
        if (((((cx->unsafe_depth == 0LL) && (_tr_str_eqv((uop), (_tr_str_lit_len("*", 1LL))) || _tr_str_eqv((uop), (_tr_str_lit_len("deref", 5LL))))) && (!pf_null(x))) && _tr_str_eqv((hir_expr_type(x)->name), (_tr_str_lit_len("Pointer", 7LL))))) {
#line 552 "src/ptrflow.tr"
            PfCtx_err(cx, _tr_str_lit_len("[P-2] '*' dereferences a raw pointer (may read freed or invalid memory) and must be inside an 'unsafe:' block.\n      FIX: wrap it in 'unsafe:', or hold the value in a safe Box[T] / List[T] / class reference instead of a raw pointer.", 232LL));
        }
#line 553 "src/ptrflow.tr"
        pf_expr(cx, x, st);
    } else if (_t2368.tag == HirExpr_ECall) {
        __auto_type callee = _t2368.data.ECall.callee;
__auto_type args = _t2368.data.ECall.args;
#line 555 "src/ptrflow.tr"
        if (pf_is_dealloc(callee)) {
#line 556 "src/ptrflow.tr"
            if ((args->len > 0LL)) {
#line 557 "src/ptrflow.tr"
                TrStr dp = pf_root(((HirExpr*)List_ptr_get(args, 0LL)));
#line 558 "src/ptrflow.tr"
                if (((!_tr_str_eqv((dp), (_tr_str_lit_len("", 0LL)))) && pf_has(st->freed, dp))) {
#line 559 "src/ptrflow.tr"
                    ({ TrStr _at_t2377 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[M-6] '", 7LL)), (dp))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is deallocated twice (double free): it was already freed by 'dealloc()' on this or another path (an alias, a call, or the previous loop iteration).\n      FIX: dealloc each allocation exactly once; clear or re-assign the pointer after dealloc, and break out of the loop right after freeing.", 291LL))); _tr_str_release(_tr_cl); _tr_cres; })); PfCtx_err(cx, _at_t2377); _tr_str_release(_at_t2377); });
#line 560 "src/ptrflow.tr"
                    pf_kill(st, dp);
                }
#line 561 "src/ptrflow.tr"
                TrStr dss = pf_stack_src(((HirExpr*)List_ptr_get(args, 0LL)), st, cx);
#line 562 "src/ptrflow.tr"
                if ((!_tr_str_eqv((dss), (_tr_str_lit_len("", 0LL))))) {
#line 563 "src/ptrflow.tr"
                    ({ TrStr _at_t2378 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[P-3] dealloc() of a pointer to the stack local '", 49LL)), (dss))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("': only memory returned by alloc[T] may be deallocated.\n      FIX: remove the dealloc, or allocate the block with alloc[T] instead of taking the address of a local.", 164LL))); _tr_str_release(_tr_cl); _tr_cres; })); PfCtx_err(cx, _at_t2378); _tr_str_release(_at_t2378); });
                } else if (((!_tr_str_eqv((dp), (_tr_str_lit_len("", 0LL)))) && pf_has(st->nul, dp))) {
#line 565 "src/ptrflow.tr"
                    ({ TrStr _at_t2379 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[P-3] dealloc() of '", 20LL)), (dp))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which is null here — there is nothing to free.\n      FIX: remove the dealloc (or guard it with a null check on a pointer that may be non-null).", 148LL))); _tr_str_release(_tr_cl); _tr_cres; })); PfCtx_err(cx, _at_t2379); _tr_str_release(_at_t2379); });
                }
#line 566 "src/ptrflow.tr"
                pf_expr(cx, ((HirExpr*)List_ptr_get(args, 0LL)), st);
#line 567 "src/ptrflow.tr"
                if (((!_tr_str_eqv((dp), (_tr_str_lit_len("", 0LL)))) && (!cx->in_defer))) {
#line 567 "src/ptrflow.tr"
                    pf_free(st, dp);
                }
#line 568 "src/ptrflow.tr"
                if ((!_tr_str_eqv((dp), (_tr_str_lit_len("", 0LL))))) {
#line 568 "src/ptrflow.tr"
                    { void* _cfn_t2381 = (void*)(pf_drop_under(st->own, dp)); void* _cfo_t2381 = (void*)(st->own); st->own = (List_TrStr*)_cfn_t2381; _tr_ar_coll(_cfo_t2381, ({ static const _TrDropDesc _tdd_t2380 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2380; })); }
                }
                _tr_str_release(dp);
                _tr_str_release(dss);
            }
#line 569 "src/ptrflow.tr"
            return;
        }
#line 570 "src/ptrflow.tr"
        TrStr cn = pf_callee_name(callee);
#line 571 "src/ptrflow.tr"
        if ((((!_tr_str_eqv((cn), (_tr_str_lit_len("", 0LL)))) && (cx->unsafe_depth == 0LL)) && _tr_dict_contains(cx->externs, _tr_strz(cn)))) {
#line 572 "src/ptrflow.tr"
            ({ TrStr _at_t2382 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[P-5] extern function '", 23LL)), (cn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' takes a raw Pointer; C cannot check it, so the call must be inside an 'unsafe:' block.\n      FIX: wrap the call in 'unsafe:' (ideally inside a small safe wrapper function that validates its arguments).", 203LL))); _tr_str_release(_tr_cl); _tr_cres; })); PfCtx_err(cx, _at_t2382); _tr_str_release(_at_t2382); });
        }
#line 573 "src/ptrflow.tr"
        if ((_tr_str_eqv((cn), (_tr_str_lit_len("", 0LL))) || pf_has(st->freed, cn))) {
#line 574 "src/ptrflow.tr"
            pf_expr(cx, callee, st);
        }
#line 575 "src/ptrflow.tr"
        pf_exprs(cx, args, st);
#line 576 "src/ptrflow.tr"
        long long ki = 0LL;
#line 577 "src/ptrflow.tr"
        while ((ki < args->len)) {
#line 578 "src/ptrflow.tr"
            TrStr kp = pf_path(((HirExpr*)List_ptr_get(args, ki)));
#line 579 "src/ptrflow.tr"
            if ((!_tr_str_eqv((kp), (_tr_str_lit_len("", 0LL))))) {
#line 579 "src/ptrflow.tr"
                pf_kill_fields(st, kp);
            }
#line 580 "src/ptrflow.tr"
            ki = (ki + 1LL);
            _tr_str_release(kp);
        }
#line 581 "src/ptrflow.tr"
        if (((!_tr_str_eqv((cn), (_tr_str_lit_len("", 0LL)))) && _tr_dict_contains(cx->summaries, _tr_strz(cn)))) {
#line 582 "src/ptrflow.tr"
            List_i64* fr = ((List_i64*)_tr_coll_retain(((List_i64*)(uintptr_t)_tr_dict_get(cx->summaries, _tr_strz(cn)))));
#line 583 "src/ptrflow.tr"
            long long k = 0LL;
#line 584 "src/ptrflow.tr"
            while ((k < fr->len)) {
#line 585 "src/ptrflow.tr"
                if (({ __auto_type _ord_t2383 = (List_i64_get(fr, k)); __auto_type _wr = ((_ord_t2383 < args->len)); _wr; })) {
#line 586 "src/ptrflow.tr"
                    TrStr ap = pf_root(((HirExpr*)List_ptr_get(args, List_i64_get(fr, k))));
#line 587 "src/ptrflow.tr"
                    if ((!_tr_str_eqv((ap), (_tr_str_lit_len("", 0LL))))) {
#line 587 "src/ptrflow.tr"
                        pf_free(st, ap);
                    }
                    _tr_str_release(ap);
                }
#line 588 "src/ptrflow.tr"
                k = (k + 1LL);
            }
            List_i64_free(fr);
        }
        _tr_str_release(cn);
    } else if (_t2368.tag == HirExpr_EMethodCall) {
        __auto_type o = _t2368.data.EMethodCall.obj;
__auto_type m = _t2368.data.EMethodCall.method;
__auto_type args = _t2368.data.EMethodCall.args;
#line 590 "src/ptrflow.tr"
        if (((_tr_str_eqv((m), (_tr_str_lit_len("read", 4LL))) || _tr_str_eqv((m), (_tr_str_lit_len("write", 5LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("offset", 6LL))))) {
#line 591 "src/ptrflow.tr"
            pf_ptr_checks(cx, st, o, m, args);
        }
#line 592 "src/ptrflow.tr"
        if ((_tr_str_eqv((m), (_tr_str_lit_len("read", 4LL))) || _tr_str_eqv((m), (_tr_str_lit_len("write", 5LL))))) {
#line 593 "src/ptrflow.tr"
            cx->noesc = true;
#line 594 "src/ptrflow.tr"
            pf_expr(cx, o, st);
#line 595 "src/ptrflow.tr"
            cx->noesc = false;
        } else {
#line 597 "src/ptrflow.tr"
            pf_expr(cx, o, st);
        }
#line 598 "src/ptrflow.tr"
        pf_exprs(cx, args, st);
#line 599 "src/ptrflow.tr"
        TrStr mkp = pf_path(o);
#line 600 "src/ptrflow.tr"
        if ((!_tr_str_eqv((mkp), (_tr_str_lit_len("", 0LL))))) {
#line 600 "src/ptrflow.tr"
            pf_kill_fields(st, mkp);
        }
#line 601 "src/ptrflow.tr"
        if (((!_tr_str_eqv((mkp), (_tr_str_lit_len("", 0LL)))) && (((((((((((_tr_str_eqv((m), (_tr_str_lit_len("push", 4LL))) || _tr_str_eqv((m), (_tr_str_lit_len("append", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("insert", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("extend", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("clear", 5LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("pop", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("remove", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("resize", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("reserve", 7LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("truncate", 8LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("push_back", 9LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("pop_back", 8LL)))))) {
#line 602 "src/ptrflow.tr"
            TrStr ot = _tr_str_retain(hir_expr_type(o)->name);
#line 603 "src/ptrflow.tr"
            if ((_tr_str_eqv((ot), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((ot), (_tr_str_lit_len("Vec", 3LL))))) {
#line 604 "src/ptrflow.tr"
                long long li = 0LL;
#line 605 "src/ptrflow.tr"
                while ((li < st->pa->len)) {
#line 606 "src/ptrflow.tr"
                    if ((({ TrStr _cmpa_t2384 = (List_TrStr_get(st->pa, li)); TrStr _cmpb_t2385 = (mkp); _Bool _cmpr_t2386 = _tr_str_eqv(_cmpa_t2384, _cmpb_t2385); _tr_str_release(_cmpa_t2384); _cmpr_t2386; }) && ({ TrStr _cmpa_t2387 = (List_TrStr_get(st->pb, li)); TrStr _cmpb_t2388 = (mkp); _Bool _cmpr_t2389 = !_tr_str_eqv(_cmpa_t2387, _cmpb_t2388); _tr_str_release(_cmpa_t2387); _cmpr_t2389; }))) {
#line 606 "src/ptrflow.tr"
                        ({ __auto_type _ord_t2391 = (st->inval); TrStr _at_t2390 = (List_TrStr_get(st->pb, li)); pf_add(_ord_t2391, _at_t2390); _tr_str_release(_at_t2390); });
                    }
#line 607 "src/ptrflow.tr"
                    li = (li + 1LL);
                }
            }
            _tr_str_release(ot);
        }
#line 608 "src/ptrflow.tr"
        if ((!cx->is_main)) {
#line 610 "src/ptrflow.tr"
            if ((((((((_tr_str_eqv((m), (_tr_str_lit_len("push", 4LL))) || _tr_str_eqv((m), (_tr_str_lit_len("append", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("insert", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("add", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("set", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("write", 5LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("send", 4LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("put", 3LL))))) {
#line 611 "src/ptrflow.tr"
                long long ai = 0LL;
#line 612 "src/ptrflow.tr"
                while ((ai < args->len)) {
#line 613 "src/ptrflow.tr"
                    TrStr ss = pf_stack_src(((HirExpr*)List_ptr_get(args, ai)), st, cx);
#line 614 "src/ptrflow.tr"
                    if ((!_tr_str_eqv((ss), (_tr_str_lit_len("", 0LL))))) {
#line 615 "src/ptrflow.tr"
                        TrStr rp = pf_path(o);
#line 616 "src/ptrflow.tr"
                        TrStr r0 = _tr_str_retain(rp);
#line 617 "src/ptrflow.tr"
                        long long dot = _tr_str_index_ofv((r0), (_tr_str_lit_len(".", 1LL)));
#line 618 "src/ptrflow.tr"
                        if ((dot >= 0LL)) {
#line 618 "src/ptrflow.tr"
                            TrStr _strtmp_t2392 = _tr_str_slicev((r0), 0LL, dot);
                            _tr_str_release(r0);
                            r0 = _strtmp_t2392;
                        }
#line 619 "src/ptrflow.tr"
                        if (((_tr_str_eqv((r0), (_tr_str_lit_len("", 0LL))) || (!pf_has(cx->locals, r0))) || _tr_str_eqv((r0), (_tr_str_lit_len("self", 4LL))))) {
#line 620 "src/ptrflow.tr"
                            if (((!_tr_str_eqv((r0), (_tr_str_lit_len("", 0LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("write", 5LL))))) {
#line 621 "src/ptrflow.tr"
                                ({ TrStr _at_t2393 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[L-1] the address of local '", 28LL)), (ss))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is stored (via '.", 19LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (m)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("()') into memory that outlives this call of '", 45LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cx->fn_name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' — it dangles once the function returns.\n      FIX: store an owned value, or heap-allocate the data with alloc[T] (and dealloc it when its owner is done) instead of pointing at a stack local.", 194LL))); _tr_str_release(_tr_cl); _tr_cres; })); PfCtx_err(cx, _at_t2393); _tr_str_release(_at_t2393); });
                            }
                        }
                        _tr_str_release(rp);
                        _tr_str_release(r0);
                    }
#line 622 "src/ptrflow.tr"
                    ai = (ai + 1LL);
                    _tr_str_release(ss);
                }
            }
        }
        _tr_str_release(mkp);
    } else if (_t2368.tag == HirExpr_EIndex) {
        __auto_type o = _t2368.data.EIndex.obj;
__auto_type i = _t2368.data.EIndex._tr_v_index;
#line 624 "src/ptrflow.tr"
        if ((((cx->unsafe_depth == 0LL) && (!pf_null(o))) && _tr_str_eqv((hir_expr_type(o)->name), (_tr_str_lit_len("Pointer", 7LL))))) {
#line 625 "src/ptrflow.tr"
            PfCtx_err(cx, _tr_str_lit_len("[P-2] indexing a raw Pointer reads or writes unchecked memory and must be inside an 'unsafe:' block.\n      FIX: wrap it in 'unsafe:', or use a List[T] (bounds-checked).", 168LL));
        }
#line 626 "src/ptrflow.tr"
        TrStr ip = pf_path(o);
#line 627 "src/ptrflow.tr"
        if ((!_tr_str_eqv((ip), (_tr_str_lit_len("", 0LL))))) {
#line 628 "src/ptrflow.tr"
            if (pf_has(st->nul, ip)) {
#line 629 "src/ptrflow.tr"
                ({ TrStr _at_t2394 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[P-3] indexing '", 16LL)), (ip))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which is a null pointer here.\n      FIX: allocate it (alloc[T](n)) or check it for null before use.", 102LL))); _tr_str_release(_tr_cl); _tr_cres; })); PfCtx_err(cx, _at_t2394); _tr_str_release(_at_t2394); });
            } else {
#line 631 "src/ptrflow.tr"
                long long isz = pf_size_of(st, ip);
#line 632 "src/ptrflow.tr"
                long long ik = pf_val(st, i);
#line 633 "src/ptrflow.tr"
                if ((((isz >= 0LL) && (ik != (-4611686018427387904LL))) && ((ik < 0LL) || (ik >= isz)))) {
#line 634 "src/ptrflow.tr"
                    ({ __auto_type _ord_t2395 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ik)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("[P-3] index ", 12LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" is outside the ", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t2396 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t2395); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(isz)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("-element block '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (ip)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' was allocated with.\n      FIX: keep indexes in 0 .. n-1 of the alloc[T](n) block, or use a List[T] (bounds-checked).", 118LL))); _tr_str_release(_tr_cl); _tr_cres; })); PfCtx_err(cx, _at_t2396); _tr_str_release(_at_t2396); });
                }
            }
        }
#line 635 "src/ptrflow.tr"
        cx->noesc = true;
#line 636 "src/ptrflow.tr"
        pf_expr(cx, o, st);
#line 637 "src/ptrflow.tr"
        cx->noesc = false;
#line 638 "src/ptrflow.tr"
        pf_expr(cx, i, st);
        _tr_str_release(ip);
    } else if (_t2368.tag == HirExpr_ECast) {
        __auto_type x = _t2368.data.ECast.expr;
        pf_expr(cx, x, st);
    } else if (_t2368.tag == HirExpr_EFString) {
        __auto_type parts = _t2368.data.EFString.parts;
#line 641 "src/ptrflow.tr"
        long long pi = 0LL;
#line 642 "src/ptrflow.tr"
        while ((pi < parts->len)) {
#line 643 "src/ptrflow.tr"
            HirFStringPart* part = ((HirFStringPart*)List_ptr_get(parts, pi));
#line 644 "src/ptrflow.tr"
            if (part->is_expr) {
#line 645 "src/ptrflow.tr"
                pf_expr(cx, part->expr, st);
#line 646 "src/ptrflow.tr"
                pf_exprs(cx, part->spec_args, st);
            }
#line 647 "src/ptrflow.tr"
            pi = (pi + 1LL);
        }
    } else if (_t2368.tag == HirExpr_ETryExpr) {
        __auto_type x = _t2368.data.ETryExpr.expr;
        pf_expr(cx, x, st);
    } else if (_t2368.tag == HirExpr_EClosure) {
        __auto_type body = _t2368.data.EClosure.body;
__auto_type caps = _t2368.data.EClosure.captures;
#line 650 "src/ptrflow.tr"
        long long cpi = 0LL;
#line 651 "src/ptrflow.tr"
        while ((cpi < caps->len)) {
#line 652 "src/ptrflow.tr"
            { void* _cfn_t2400 = (void*)(({ __auto_type _ord_t2398 = (st->own); TrStr _apt_t2397 = _tr_str_retain(((HirParam*)List_ptr_get(caps, cpi))->name); __auto_type _wr = (pf_drop_under(_ord_t2398, _apt_t2397)); _tr_str_release(_apt_t2397); _wr; })); void* _cfo_t2400 = (void*)(st->own); st->own = (List_TrStr*)_cfn_t2400; _tr_ar_coll(_cfo_t2400, ({ static const _TrDropDesc _tdd_t2399 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2399; })); }
#line 653 "src/ptrflow.tr"
            cpi = (cpi + 1LL);
        }
#line 654 "src/ptrflow.tr"
        PfState* c = PfState_copy(st);
#line 655 "src/ptrflow.tr"
        pf_block(cx, body, c);
        _tr_obj_release(c, _trdrop_PfState);
    } else if (_t2368.tag == HirExpr_ESuperMethodCall) {
        __auto_type args = _t2368.data.ESuperMethodCall.args;
        pf_exprs(cx, args, st);
    } else if (_t2368.tag == HirExpr_EList) {
        __auto_type items = _t2368.data.EList.items;
        pf_exprs(cx, items, st);
    } else if (_t2368.tag == HirExpr_ESet) {
        __auto_type items = _t2368.data.ESet.items;
        pf_exprs(cx, items, st);
    } else if (_t2368.tag == HirExpr_ETuple) {
        __auto_type items = _t2368.data.ETuple.items;
        pf_exprs(cx, items, st);
    } else if (_t2368.tag == HirExpr_EDict) {
        __auto_type keys = _t2368.data.EDict.keys;
__auto_type vals = _t2368.data.EDict.vals;
#line 661 "src/ptrflow.tr"
        pf_exprs(cx, keys, st);
#line 662 "src/ptrflow.tr"
        pf_exprs(cx, vals, st);
    } else if (_t2368.tag == HirExpr_EListComp) {
        __auto_type el = _t2368.data.EListComp.element;
__auto_type gens = _t2368.data.EListComp.generators;
#line 664 "src/ptrflow.tr"
        long long gi = 0LL;
#line 665 "src/ptrflow.tr"
        while ((gi < gens->len)) {
#line 666 "src/ptrflow.tr"
            pf_expr(cx, _TR_PTR_DEREF(((HirComprehension**)List_ptr_get(gens, gi)))->iter, st);
#line 667 "src/ptrflow.tr"
            gi = (gi + 1LL);
        }
    } else if (_t2368.tag == HirExpr_ESlice) {
        __auto_type a = _t2368.data.ESlice.start;
__auto_type b = _t2368.data.ESlice.stop;
__auto_type c = _t2368.data.ESlice.step;
#line 669 "src/ptrflow.tr"
        pf_expr(cx, a, st);
#line 670 "src/ptrflow.tr"
        pf_expr(cx, b, st);
#line 671 "src/ptrflow.tr"
        pf_expr(cx, c, st);
    } else if (_t2368.tag == HirExpr_EAwait) {
        __auto_type x = _t2368.data.EAwait.expr;
        pf_expr(cx, x, st);
    } else if (_t2368.tag == HirExpr_EAwaitTimeout) {
        __auto_type x = _t2368.data.EAwaitTimeout.expr;
__auto_type t = _t2368.data.EAwaitTimeout.timeout_ms;
#line 674 "src/ptrflow.tr"
        pf_expr(cx, x, st);
#line 675 "src/ptrflow.tr"
        pf_expr(cx, t, st);
    } else if (_t2368.tag == HirExpr_EYield) {
        __auto_type x = _t2368.data.EYield.expr;
        pf_expr(cx, x, st);
    } else if (_t2368.tag == HirExpr_ERange) {
        __auto_type a = _t2368.data.ERange.start;
__auto_type b = _t2368.data.ERange.end;
#line 678 "src/ptrflow.tr"
        pf_expr(cx, a, st);
#line 679 "src/ptrflow.tr"
        pf_expr(cx, b, st);
    } else if (_t2368.tag == HirExpr_EIfElse) {
        __auto_type c = _t2368.data.EIfElse.cond;
__auto_type t = _t2368.data.EIfElse.then_e;
__auto_type f = _t2368.data.EIfElse.else_e;
#line 681 "src/ptrflow.tr"
        pf_expr(cx, c, st);
#line 682 "src/ptrflow.tr"
        PfState* s1 = PfState_copy(st);
#line 683 "src/ptrflow.tr"
        PfState* s2 = PfState_copy(st);
#line 684 "src/ptrflow.tr"
        pf_kill_consts(s1);
#line 685 "src/ptrflow.tr"
        pf_kill_consts(s2);
#line 686 "src/ptrflow.tr"
        pf_expr(cx, t, s1);
#line 687 "src/ptrflow.tr"
        pf_expr(cx, f, s2);
#line 688 "src/ptrflow.tr"
        s1->dead = false;
#line 689 "src/ptrflow.tr"
        s2->dead = false;
#line 690 "src/ptrflow.tr"
        pf_assign_from(st, s1);
#line 691 "src/ptrflow.tr"
        pf_merge(st, s2);
        _tr_obj_release(s1, _trdrop_PfState);
        _tr_obj_release(s2, _trdrop_PfState);
    } else if (_t2368.tag == HirExpr_EDo) {
        __auto_type body = _t2368.data.EDo.body;
        pf_branchy_block(cx, body, st);
    } else if (_t2368.tag == HirExpr_ELoop) {
        __auto_type body = _t2368.data.ELoop.body;
        pf_branchy_block(cx, body, st);
    } else if (_t2368.tag == HirExpr_EWhileExpr) {
        __auto_type c = _t2368.data.EWhileExpr.cond;
__auto_type body = _t2368.data.EWhileExpr.body;
__auto_type eb = _t2368.data.EWhileExpr.else_body;
#line 695 "src/ptrflow.tr"
        pf_expr(cx, c, st);
#line 696 "src/ptrflow.tr"
        pf_branchy_block(cx, body, st);
#line 697 "src/ptrflow.tr"
        pf_branchy_block(cx, eb, st);
    } else if (_t2368.tag == HirExpr_EMatchExpr) {
        __auto_type subj = _t2368.data.EMatchExpr.subj;
__auto_type arms = _t2368.data.EMatchExpr.arms;
#line 699 "src/ptrflow.tr"
        pf_expr(cx, subj, st);
#line 700 "src/ptrflow.tr"
        long long ai = 0LL;
#line 701 "src/ptrflow.tr"
        while ((ai < arms->len)) {
#line 702 "src/ptrflow.tr"
            HirMatchArm* a = ((HirMatchArm*)List_ptr_get(arms, ai));
#line 703 "src/ptrflow.tr"
            PfState* c = PfState_copy(st);
#line 704 "src/ptrflow.tr"
            pf_kill_consts(c);
#line 705 "src/ptrflow.tr"
            pf_expr(cx, a->guard, c);
#line 706 "src/ptrflow.tr"
            pf_block(cx, a->body, c);
#line 707 "src/ptrflow.tr"
            pf_merge(st, c);
#line 708 "src/ptrflow.tr"
            ai = (ai + 1LL);
            _tr_obj_release(c, _trdrop_PfState);
        }
    } else if (_t2368.tag == HirExpr_ETry) {
        __auto_type tb = _t2368.data.ETry.try_body;
__auto_type catches = _t2368.data.ETry.catches;
__auto_type fb = _t2368.data.ETry.finally_b;
#line 710 "src/ptrflow.tr"
        pf_branchy_block(cx, tb, st);
#line 711 "src/ptrflow.tr"
        long long ci = 0LL;
#line 712 "src/ptrflow.tr"
        while ((ci < catches->len)) {
#line 713 "src/ptrflow.tr"
            pf_branchy_block(cx, _TR_PTR_DEREF(((HirCatchClause**)List_ptr_get(catches, ci)))->body, st);
#line 714 "src/ptrflow.tr"
            ci = (ci + 1LL);
        }
#line 715 "src/ptrflow.tr"
        pf_branchy_block(cx, fb, st);
    } else if (1) {
        __auto_type _ = _t2368;
        /* pass */
    }
}

__attribute__((hot)) void pf_leak_warn(PfCtx* cx, TrStr name, TrStr why) {
#line 721 "src/ptrflow.tr"
    if (_tr_str_starts_withv((cx->fn_name), (_tr_str_lit_len("<", 1LL)))) {
#line 721 "src/ptrflow.tr"
        return;
    }
#line 722 "src/ptrflow.tr"
    long long ln = 0LL;
#line 723 "src/ptrflow.tr"
    if (_tr_dict_contains(cx->alloc_line, _tr_strz(name))) {
#line 723 "src/ptrflow.tr"
        ln = ((long long)(uintptr_t)_tr_dict_get(cx->alloc_line, _tr_strz(name)));
    }
#line 724 "src/ptrflow.tr"
    TrStr at = _tr_str_lit_len("", 0LL);
#line 725 "src/ptrflow.tr"
    if ((ln > 0LL)) {
#line 725 "src/ptrflow.tr"
        TrStr _strtmp_t2401 = ({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ln)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len(" (allocated at line ", 20LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        _tr_str_release(at);
        at = _strtmp_t2401;
    }
#line 726 "src/ptrflow.tr"
    ({ TrStr _at_t2402 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[P-4] the alloc[] block held by '", 33LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (at)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" is ", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (why)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": it leaks.\n      FIX: dealloc(", 31LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(") on every path, return/store the pointer so a caller owns it, or wrap the pair in a class with init/drop.", 106LL))); _tr_str_release(_tr_cl); _tr_cres; })); PfCtx_err(cx, _at_t2402); _tr_str_release(_at_t2402); });
    _tr_str_release(at);
}

__attribute__((hot)) void pf_leak_check(PfCtx* cx, PfState* st, TrStr why) {
#line 729 "src/ptrflow.tr"
    if (st->dead) {
#line 729 "src/ptrflow.tr"
        return;
    }
#line 730 "src/ptrflow.tr"
    long long i = 0LL;
#line 731 "src/ptrflow.tr"
    while ((i < st->own->len)) {
#line 732 "src/ptrflow.tr"
        ({ TrStr _at_t2403 = (List_TrStr_get(st->own, i)); pf_leak_warn(cx, _at_t2403, why); _tr_str_release(_at_t2403); });
#line 733 "src/ptrflow.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void pf_bind(PfCtx* cx, PfState* st, TrStr path, HirExpr* val, bool simple) {
#line 737 "src/ptrflow.tr"
    if (pf_is_alloc(val)) {
#line 738 "src/ptrflow.tr"
        if (simple) {
#line 739 "src/ptrflow.tr"
            pf_add(st->own, path);
#line 740 "src/ptrflow.tr"
            _tr_dict_set(cx->alloc_line, _tr_strz(path), cx->line);
        }
#line 741 "src/ptrflow.tr"
        long long n = pf_alloc_n(val);
#line 742 "src/ptrflow.tr"
        if ((n != (-4611686018427387904LL))) {
#line 743 "src/ptrflow.tr"
            if ((n < 0LL)) {
#line 744 "src/ptrflow.tr"
                ({ TrStr _at_t2404 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(n)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("[P-3] alloc with a negative element count (", 43LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(").\n      FIX: pass a non-negative element count.", 48LL))); _tr_str_release(_tr_cl); _tr_cres; })); PfCtx_err(cx, _at_t2404); _tr_str_release(_at_t2404); });
            } else {
#line 746 "src/ptrflow.tr"
                ({ TrStr _ord_t2405 = (({ TrStr _tr_cl = (_tr_strx_concatv((path), (_tr_str_lit_len("=", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(n)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(st->sz, _ord_t2405); _tr_str_release(_ord_t2405); });
            }
        }
    } else if (pf_is_null_lit(val)) {
#line 748 "src/ptrflow.tr"
        pf_add(st->nul, path);
    } else if ((pf_is_lit(val) && (_tr_str_index_ofv((path), (_tr_str_lit_len(".", 1LL))) < 0LL))) {
#line 750 "src/ptrflow.tr"
        ({ TrStr _ord_t2406 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("#", 1LL)), (path))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("=", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pf_lit(val))))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(st->sz, _ord_t2406); _tr_str_release(_ord_t2406); });
    } else if ((pf_interior_size(st, val) >= 0LL)) {
#line 752 "src/ptrflow.tr"
        ({ TrStr _ord_t2407 = (({ TrStr _tr_cl = (_tr_strx_concatv((path), (_tr_str_lit_len("=", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pf_interior_size(st, val))))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(st->sz, _ord_t2407); _tr_str_release(_ord_t2407); });
    } else {
#line 754 "src/ptrflow.tr"
        TrStr r = pf_root(val);
#line 755 "src/ptrflow.tr"
        if ((((!_tr_str_eqv((r), (_tr_str_lit_len("", 0LL)))) && pf_has(st->nul, r)) && (!_tr_str_eqv((r), (path))))) {
#line 755 "src/ptrflow.tr"
            pf_add(st->nul, path);
        }
        _tr_str_release(r);
    }
}

__attribute__((hot)) long long pf_interior_size(PfState* st, HirExpr* val) {
#line 760 "src/ptrflow.tr"
    if (pf_null(val)) {
#line 760 "src/ptrflow.tr"
        return (-1LL);
    }
#line 761 "src/ptrflow.tr"
    __auto_type _t2408 = _TR_PTR_DEREF(val);
    if (_t2408.tag == HirExpr_EMethodCall) {
        __auto_type bo = _t2408.data.EMethodCall.obj;
__auto_type bm = _t2408.data.EMethodCall.method;
__auto_type bargs = _t2408.data.EMethodCall.args;
#line 763 "src/ptrflow.tr"
        if (((_tr_str_eqv((bm), (_tr_str_lit_len("offset", 6LL))) && (bargs->len == 1LL)) && pf_is_lit(((HirExpr*)List_ptr_get(bargs, 0LL))))) {
#line 764 "src/ptrflow.tr"
            TrStr bp = pf_path(bo);
#line 765 "src/ptrflow.tr"
            if ((!_tr_str_eqv((bp), (_tr_str_lit_len("", 0LL))))) {
#line 766 "src/ptrflow.tr"
                long long bsz = pf_size_of(st, bp);
#line 767 "src/ptrflow.tr"
                long long k = pf_lit(((HirExpr*)List_ptr_get(bargs, 0LL)));
#line 768 "src/ptrflow.tr"
                if ((((bsz >= 0LL) && (k >= 0LL)) && (k <= bsz))) {
#line 768 "src/ptrflow.tr"
                    long long _trret226 = (bsz - k);
                    _tr_str_release(bp);
                    return _trret226;
                }
            }
            _tr_str_release(bp);
        }
    } else if (1) {
        __auto_type _ = _t2408;
        /* pass */
    }
#line 770 "src/ptrflow.tr"
    return (-1LL);
}

__attribute__((hot)) void pf_declare(PfCtx* cx, PfState* st, TrStr name, HirExpr* val) {
#line 773 "src/ptrflow.tr"
    if (pf_has(st->own, name)) {
#line 773 "src/ptrflow.tr"
        pf_leak_warn(cx, name, _tr_str_lit_len("overwritten by a new declaration before it is dealloc'd", 55LL));
    }
#line 774 "src/ptrflow.tr"
    pf_kill(st, name);
#line 775 "src/ptrflow.tr"
    if ((!pf_has(cx->locals, name))) {
#line 775 "src/ptrflow.tr"
        List_TrStr_append(cx->locals, name);
    }
#line 776 "src/ptrflow.tr"
    TrStr r = pf_root(val);
#line 777 "src/ptrflow.tr"
    if (((!_tr_str_eqv((r), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((r), (name))))) {
#line 777 "src/ptrflow.tr"
        pf_link(st, name, r);
    }
#line 778 "src/ptrflow.tr"
    if ((!pf_null(val))) {
#line 779 "src/ptrflow.tr"
        __auto_type _t2409 = _TR_PTR_DEREF(val);
        if (_t2409.tag == HirExpr_EClosure) {
            __auto_type ccaps = _t2409.data.EClosure.captures;
#line 781 "src/ptrflow.tr"
            long long cci = 0LL;
#line 782 "src/ptrflow.tr"
            while ((cci < ccaps->len)) {
#line 783 "src/ptrflow.tr"
                ({ TrStr _apt_t2410 = _tr_str_retain(((HirParam*)List_ptr_get(ccaps, cci))->name); pf_link(st, name, _apt_t2410); _tr_str_release(_apt_t2410); });
#line 784 "src/ptrflow.tr"
                cci = (cci + 1LL);
            }
        } else if (1) {
            __auto_type _ = _t2409;
            /* pass */
        }
    }
#line 786 "src/ptrflow.tr"
    TrStr ss = pf_stack_src(val, st, cx);
#line 787 "src/ptrflow.tr"
    if ((!_tr_str_eqv((ss), (_tr_str_lit_len("", 0LL))))) {
#line 788 "src/ptrflow.tr"
        pf_add(st->stk, name);
#line 789 "src/ptrflow.tr"
        _tr_dict_set_str(cx->origin, _tr_strz(name), _tr_str_box(_tr_str_retain(ss)));
    }
#line 790 "src/ptrflow.tr"
    pf_bind(cx, st, name, val, true);
    _tr_str_release(r);
    _tr_str_release(ss);
}

__attribute__((hot)) void pf_assign(PfCtx* cx, PfState* st, HirExpr* tgt, HirExpr* val) {
#line 793 "src/ptrflow.tr"
    pf_expr(cx, val, st);
#line 794 "src/ptrflow.tr"
    TrStr tp = pf_path(tgt);
#line 795 "src/ptrflow.tr"
    if (_tr_str_eqv((tp), (_tr_str_lit_len("", 0LL)))) {
#line 796 "src/ptrflow.tr"
        pf_expr(cx, tgt, st);
#line 797 "src/ptrflow.tr"
        _tr_str_release(tp);
        return;
    }
#line 798 "src/ptrflow.tr"
    __auto_type _t2411 = _TR_PTR_DEREF(tgt);
    if (_t2411.tag == HirExpr_EPropAccess) {
        __auto_type o = _t2411.data.EPropAccess.obj;
        pf_expr(cx, o, st);
    } else if (1) {
        __auto_type _ = _t2411;
        /* pass */
    }
#line 801 "src/ptrflow.tr"
    TrStr ss = pf_stack_src(val, st, cx);
#line 802 "src/ptrflow.tr"
    TrStr root0 = _tr_str_retain(tp);
#line 803 "src/ptrflow.tr"
    long long dot = _tr_str_index_ofv((root0), (_tr_str_lit_len(".", 1LL)));
#line 804 "src/ptrflow.tr"
    if ((dot >= 0LL)) {
#line 804 "src/ptrflow.tr"
        TrStr _strtmp_t2412 = _tr_str_slicev((root0), 0LL, dot);
        _tr_str_release(root0);
        root0 = _strtmp_t2412;
    }
#line 805 "src/ptrflow.tr"
    bool outlives = false;
#line 806 "src/ptrflow.tr"
    if ((dot >= 0LL)) {
#line 808 "src/ptrflow.tr"
        if (((!pf_has(cx->locals, root0)) || _tr_str_eqv((root0), (_tr_str_lit_len("self", 4LL))))) {
#line 808 "src/ptrflow.tr"
            outlives = true;
        }
    } else if (((!pf_has(cx->locals, root0)) && (!pf_has(cx->params, root0)))) {
#line 810 "src/ptrflow.tr"
        outlives = true;
    }
#line 811 "src/ptrflow.tr"
    if ((((!_tr_str_eqv((ss), (_tr_str_lit_len("", 0LL)))) && outlives) && (!cx->is_main))) {
#line 812 "src/ptrflow.tr"
        ({ TrStr _at_t2413 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[L-1] the address of local '", 28LL)), (ss))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is stored into '", 18LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (tp)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', which outlives this call of '", 32LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cx->fn_name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' — it dangles once the function returns.\n      FIX: store an owned value, or heap-allocate the data with alloc[T] (and dealloc it when its owner is done) instead of pointing at a stack local.", 194LL))); _tr_str_release(_tr_cl); _tr_cres; })); PfCtx_err(cx, _at_t2413); _tr_str_release(_at_t2413); });
    }
#line 813 "src/ptrflow.tr"
    if (((dot < 0LL) && pf_has(st->own, tp))) {
#line 813 "src/ptrflow.tr"
        pf_leak_warn(cx, tp, _tr_str_lit_len("overwritten before it is dealloc'd", 34LL));
    }
#line 814 "src/ptrflow.tr"
    pf_kill(st, tp);
#line 815 "src/ptrflow.tr"
    TrStr r = pf_root(val);
#line 816 "src/ptrflow.tr"
    if ((((!_tr_str_eqv((r), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((r), (tp)))) && (!pf_under(r, tp)))) {
#line 816 "src/ptrflow.tr"
        pf_link(st, tp, r);
    }
#line 817 "src/ptrflow.tr"
    if (((!_tr_str_eqv((ss), (_tr_str_lit_len("", 0LL)))) && (dot < 0LL))) {
#line 818 "src/ptrflow.tr"
        pf_add(st->stk, tp);
#line 819 "src/ptrflow.tr"
        _tr_dict_set_str(cx->origin, _tr_strz(tp), _tr_str_box(_tr_str_retain(ss)));
    }
#line 820 "src/ptrflow.tr"
    pf_bind(cx, st, tp, val, ((dot < 0LL) && pf_has(cx->locals, tp)));
    _tr_str_release(tp);
    _tr_str_release(ss);
    _tr_str_release(root0);
    _tr_str_release(r);
}

__attribute__((hot)) void pf_exit_loop_ctx(PfCtx* cx, PfState* brk_out, PfState* cnt_out) {
#line 823 "src/ptrflow.tr"
    long long bb = List_i64_get(cx->brk_base, (cx->brk_base->len - 1LL));
#line 824 "src/ptrflow.tr"
    List_i64_pop(cx->brk_base);
#line 825 "src/ptrflow.tr"
    while ((cx->brk->len > bb)) {
#line 826 "src/ptrflow.tr"
        pf_merge(brk_out, ((PfState*)List_ptr_get(cx->brk, (cx->brk->len - 1LL))));
#line 827 "src/ptrflow.tr"
        ((PfState*)List_ptr_pop(cx->brk));
    }
#line 828 "src/ptrflow.tr"
    long long cb = List_i64_get(cx->cnt_base, (cx->cnt_base->len - 1LL));
#line 829 "src/ptrflow.tr"
    List_i64_pop(cx->cnt_base);
#line 830 "src/ptrflow.tr"
    while ((cx->cnt->len > cb)) {
#line 831 "src/ptrflow.tr"
        pf_merge(cnt_out, ((PfState*)List_ptr_get(cx->cnt, (cx->cnt->len - 1LL))));
#line 832 "src/ptrflow.tr"
        ((PfState*)List_ptr_pop(cx->cnt));
    }
}

__attribute__((hot)) void pf_loop(PfCtx* cx, PfState* st, HirExpr* cond, TrStr lv, HirBlock* body, bool always) {
#line 836 "src/ptrflow.tr"
    pf_kill_consts(st);
#line 837 "src/ptrflow.tr"
    PfState* entry = PfState_copy(st);
#line 838 "src/ptrflow.tr"
    PfState* head = PfState_copy(entry);
#line 839 "src/ptrflow.tr"
    long long pass_i = 0LL;
#line 840 "src/ptrflow.tr"
    PfState* exit_st = PfState_init();
#line 841 "src/ptrflow.tr"
    exit_st->dead = true;
#line 842 "src/ptrflow.tr"
    while ((pass_i < 2LL)) {
#line 843 "src/ptrflow.tr"
        PfState* s = PfState_copy(head);
#line 844 "src/ptrflow.tr"
        pf_expr(cx, cond, s);
#line 845 "src/ptrflow.tr"
        PfState* after_cond = PfState_copy(s);
#line 846 "src/ptrflow.tr"
        TrStr ltest = pf_nulltest(cond);
#line 847 "src/ptrflow.tr"
        pf_refine(s, ltest, true);
#line 848 "src/ptrflow.tr"
        pf_refine(after_cond, ltest, false);
#line 849 "src/ptrflow.tr"
        if ((!_tr_str_eqv((lv), (_tr_str_lit_len("", 0LL))))) {
#line 849 "src/ptrflow.tr"
            pf_kill(s, lv);
        }
#line 850 "src/ptrflow.tr"
        List_i64_append(cx->brk_base, cx->brk->len);
#line 851 "src/ptrflow.tr"
        List_i64_append(cx->cnt_base, cx->cnt->len);
#line 852 "src/ptrflow.tr"
        pf_block(cx, body, s);
#line 853 "src/ptrflow.tr"
        PfState* bo = PfState_init();
#line 854 "src/ptrflow.tr"
        bo->dead = true;
#line 855 "src/ptrflow.tr"
        PfState* co = PfState_init();
#line 856 "src/ptrflow.tr"
        co->dead = true;
#line 857 "src/ptrflow.tr"
        pf_exit_loop_ctx(cx, bo, co);
#line 858 "src/ptrflow.tr"
        PfState* back = PfState_copy(s);
#line 859 "src/ptrflow.tr"
        pf_merge(back, co);
#line 860 "src/ptrflow.tr"
        if ((pass_i == 0LL)) {
#line 861 "src/ptrflow.tr"
            PfState* _cltmp_t2414 = PfState_copy(entry);
            _tr_obj_release(head, _trdrop_PfState);
            head = _cltmp_t2414;
#line 862 "src/ptrflow.tr"
            pf_merge(head, back);
        } else {
#line 864 "src/ptrflow.tr"
            if ((!always)) {
#line 864 "src/ptrflow.tr"
                pf_merge(exit_st, after_cond);
            }
#line 865 "src/ptrflow.tr"
            pf_merge(exit_st, bo);
        }
#line 866 "src/ptrflow.tr"
        pass_i = (pass_i + 1LL);
        _tr_obj_release(s, _trdrop_PfState);
        _tr_obj_release(after_cond, _trdrop_PfState);
        _tr_str_release(ltest);
        _tr_obj_release(bo, _trdrop_PfState);
        _tr_obj_release(co, _trdrop_PfState);
        _tr_obj_release(back, _trdrop_PfState);
    }
#line 867 "src/ptrflow.tr"
    pf_assign_from(st, exit_st);
    _tr_obj_release(entry, _trdrop_PfState);
    _tr_obj_release(head, _trdrop_PfState);
    _tr_obj_release(exit_st, _trdrop_PfState);
}

__attribute__((hot)) void pf_stmt(PfCtx* cx, HirStmt* sp, PfState* st) {
#line 870 "src/ptrflow.tr"
    if (st->dead) {
#line 870 "src/ptrflow.tr"
        return;
    }
#line 871 "src/ptrflow.tr"
    __auto_type _t2415 = _TR_PTR_DEREF(sp);
    if (_t2415.tag == HirStmt_SLineMarker) {
        __auto_type n = _t2415.data.SLineMarker.n;
        cx->line = n;
    } else if (_t2415.tag == HirStmt_SExpr) {
        __auto_type e = _t2415.data.SExpr.expr;
        pf_expr(cx, e, st);
    } else if (_t2415.tag == HirStmt_SLet) {
        __auto_type nm = _t2415.data.SLet.name;
__auto_type val = _t2415.data.SLet.val;
#line 875 "src/ptrflow.tr"
        pf_expr(cx, val, st);
#line 876 "src/ptrflow.tr"
        pf_declare(cx, st, nm, val);
    } else if (_t2415.tag == HirStmt_SMultiLet) {
        __auto_type names = _t2415.data.SMultiLet.names;
__auto_type val = _t2415.data.SMultiLet.val;
#line 878 "src/ptrflow.tr"
        pf_expr(cx, val, st);
#line 879 "src/ptrflow.tr"
        long long ni = 0LL;
#line 880 "src/ptrflow.tr"
        while ((ni < names->len)) {
#line 881 "src/ptrflow.tr"
            ({ TrStr _at_t2416 = (List_TrStr_get(names, ni)); pf_kill(st, _at_t2416); _tr_str_release(_at_t2416); });
#line 882 "src/ptrflow.tr"
            if (({ __auto_type _ord_t2418 = (cx->locals); TrStr _at_t2417 = (List_TrStr_get(names, ni)); __auto_type _wr = ((!pf_has(_ord_t2418, _at_t2417))); _tr_str_release(_at_t2417); _wr; })) {
#line 882 "src/ptrflow.tr"
                ({ TrStr _ord_t2419 = (List_TrStr_get(names, ni)); List_TrStr_append(cx->locals, _ord_t2419); _tr_str_release(_ord_t2419); });
            }
#line 883 "src/ptrflow.tr"
            ni = (ni + 1LL);
        }
    } else if (_t2415.tag == HirStmt_SAssign) {
        __auto_type tgt = _t2415.data.SAssign.target;
__auto_type val = _t2415.data.SAssign.val;
        pf_assign(cx, st, tgt, val);
    } else if (_t2415.tag == HirStmt_SReturn) {
        __auto_type v = _t2415.data.SReturn.val;
#line 886 "src/ptrflow.tr"
        pf_expr(cx, v, st);
#line 887 "src/ptrflow.tr"
        if (((!cx->ret_from) && (!cx->is_main))) {
#line 888 "src/ptrflow.tr"
            TrStr ss = pf_stack_src(v, st, cx);
#line 889 "src/ptrflow.tr"
            if ((!_tr_str_eqv((ss), (_tr_str_lit_len("", 0LL))))) {
#line 890 "src/ptrflow.tr"
                ({ TrStr _at_t2420 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[L-1] returning the address of local '", 38LL)), (ss))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("': the local dies when '", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (cx->fn_name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' returns, so the pointer dangles.\n      FIX: return an owned value, heap-allocate with alloc[T] (the caller must dealloc it), or annotate the return type with 'from <param>' when the pointer borrows from a parameter.", 217LL))); _tr_str_release(_tr_cl); _tr_cres; })); PfCtx_err(cx, _at_t2420); _tr_str_release(_at_t2420); });
            }
            _tr_str_release(ss);
        }
#line 891 "src/ptrflow.tr"
        pf_leak_check(cx, st, _tr_str_lit_len("not dealloc'd on this path before the return", 44LL));
#line 892 "src/ptrflow.tr"
        pf_merge(cx->ret_acc, st);
#line 893 "src/ptrflow.tr"
        cx->ret_seen = true;
#line 894 "src/ptrflow.tr"
        st->dead = true;
    } else if (_t2415.tag == HirStmt_SRaise) {
        __auto_type v = _t2415.data.SRaise.val;
#line 896 "src/ptrflow.tr"
        pf_expr(cx, v, st);
#line 897 "src/ptrflow.tr"
        pf_leak_check(cx, st, _tr_str_lit_len("not dealloc'd on this path before the raise", 43LL));
#line 898 "src/ptrflow.tr"
        st->dead = true;
    } else if (_t2415.tag == HirStmt_SDefer) {
        __auto_type ds = _t2415.data.SDefer.stmt;
#line 900 "src/ptrflow.tr"
        cx->in_defer = true;
#line 901 "src/ptrflow.tr"
        pf_stmt(cx, ds, st);
#line 902 "src/ptrflow.tr"
        cx->in_defer = false;
    } else if (_t2415.tag == HirStmt_SBreak) {
        __auto_type v = _t2415.data.SBreak.val;
#line 904 "src/ptrflow.tr"
        pf_expr(cx, v, st);
#line 905 "src/ptrflow.tr"
        if ((cx->brk_base->len > 0LL)) {
#line 905 "src/ptrflow.tr"
            ({ PfState* _ord_t2421 = (PfState_copy(st)); List_ptr_append(cx->brk, _tr_obj_retain(_ord_t2421)); _tr_obj_release(_ord_t2421, _trdrop_PfState); });
        }
#line 906 "src/ptrflow.tr"
        st->dead = true;
    } else if (_t2415.tag == HirStmt_SContinue) {
#line 908 "src/ptrflow.tr"
        if ((cx->cnt_base->len > 0LL)) {
#line 908 "src/ptrflow.tr"
            ({ PfState* _ord_t2422 = (PfState_copy(st)); List_ptr_append(cx->cnt, _tr_obj_retain(_ord_t2422)); _tr_obj_release(_ord_t2422, _trdrop_PfState); });
        }
#line 909 "src/ptrflow.tr"
        st->dead = true;
    } else if (_t2415.tag == HirStmt_SUnsafe) {
        __auto_type body = _t2415.data.SUnsafe.body;
#line 911 "src/ptrflow.tr"
        cx->unsafe_depth = (cx->unsafe_depth + 1LL);
#line 912 "src/ptrflow.tr"
        pf_block(cx, body, st);
#line 913 "src/ptrflow.tr"
        cx->unsafe_depth = (cx->unsafe_depth - 1LL);
    } else if (_t2415.tag == HirStmt_SIf) {
        __auto_type cond = _t2415.data.SIf.cond;
__auto_type tb = _t2415.data.SIf.then_b;
__auto_type eb = _t2415.data.SIf.else_b;
#line 915 "src/ptrflow.tr"
        pf_expr(cx, cond, st);
#line 916 "src/ptrflow.tr"
        PfState* s1 = PfState_copy(st);
#line 917 "src/ptrflow.tr"
        PfState* s2 = PfState_copy(st);
#line 918 "src/ptrflow.tr"
        TrStr ntest = pf_nulltest(cond);
#line 919 "src/ptrflow.tr"
        pf_refine(s1, ntest, true);
#line 920 "src/ptrflow.tr"
        pf_refine(s2, ntest, false);
#line 921 "src/ptrflow.tr"
        pf_kill_consts(s1);
#line 922 "src/ptrflow.tr"
        pf_kill_consts(s2);
#line 923 "src/ptrflow.tr"
        pf_block(cx, tb, s1);
#line 924 "src/ptrflow.tr"
        pf_block(cx, eb, s2);
#line 925 "src/ptrflow.tr"
        pf_assign_from(st, s1);
#line 926 "src/ptrflow.tr"
        pf_merge(st, s2);
        _tr_obj_release(s1, _trdrop_PfState);
        _tr_obj_release(s2, _trdrop_PfState);
        _tr_str_release(ntest);
    } else if (_t2415.tag == HirStmt_SWhile) {
        __auto_type cond = _t2415.data.SWhile.cond;
__auto_type body = _t2415.data.SWhile.body;
#line 928 "src/ptrflow.tr"
        bool always = false;
#line 929 "src/ptrflow.tr"
        if ((!pf_null(cond))) {
#line 930 "src/ptrflow.tr"
            __auto_type _t2423 = _TR_PTR_DEREF(cond);
            if (_t2423.tag == HirExpr_ELitBool) {
                __auto_type bv = _t2423.data.ELitBool.val;
                always = bv;
            } else if (1) {
                __auto_type _ = _t2423;
                /* pass */
            }
        }
#line 933 "src/ptrflow.tr"
        pf_loop(cx, st, cond, _tr_str_lit_len("", 0LL), body, always);
    } else if (_t2415.tag == HirStmt_SFor) {
        __auto_type var = _t2415.data.SFor.var;
__auto_type it = _t2415.data.SFor.iter;
__auto_type body = _t2415.data.SFor.body;
#line 935 "src/ptrflow.tr"
        pf_expr(cx, it, st);
#line 936 "src/ptrflow.tr"
        if ((!pf_has(cx->locals, var))) {
#line 936 "src/ptrflow.tr"
            List_TrStr_append(cx->locals, var);
        }
#line 937 "src/ptrflow.tr"
        pf_loop(cx, st, (HirExpr*)(0LL), var, body, false);
    } else if (_t2415.tag == HirStmt_SForUnpack) {
        __auto_type vars = _t2415.data.SForUnpack.vars;
__auto_type it = _t2415.data.SForUnpack.iter;
__auto_type body = _t2415.data.SForUnpack.body;
#line 939 "src/ptrflow.tr"
        pf_expr(cx, it, st);
#line 940 "src/ptrflow.tr"
        long long vi = 0LL;
#line 941 "src/ptrflow.tr"
        while ((vi < vars->len)) {
#line 942 "src/ptrflow.tr"
            if (({ __auto_type _ord_t2425 = (cx->locals); TrStr _at_t2424 = (List_TrStr_get(vars, vi)); __auto_type _wr = ((!pf_has(_ord_t2425, _at_t2424))); _tr_str_release(_at_t2424); _wr; })) {
#line 942 "src/ptrflow.tr"
                ({ TrStr _ord_t2426 = (List_TrStr_get(vars, vi)); List_TrStr_append(cx->locals, _ord_t2426); _tr_str_release(_ord_t2426); });
            }
#line 943 "src/ptrflow.tr"
            vi = (vi + 1LL);
        }
#line 944 "src/ptrflow.tr"
        pf_loop(cx, st, (HirExpr*)(0LL), _tr_str_lit_len("", 0LL), body, false);
    } else if (_t2415.tag == HirStmt_SMatch) {
        __auto_type subj = _t2415.data.SMatch.expr;
__auto_type arms = _t2415.data.SMatch.arms;
#line 946 "src/ptrflow.tr"
        pf_expr(cx, subj, st);
#line 947 "src/ptrflow.tr"
        PfState* acc = PfState_init();
#line 948 "src/ptrflow.tr"
        acc->dead = true;
#line 949 "src/ptrflow.tr"
        long long ai = 0LL;
#line 950 "src/ptrflow.tr"
        while ((ai < arms->len)) {
#line 951 "src/ptrflow.tr"
            HirMatchArm* a = ((HirMatchArm*)List_ptr_get(arms, ai));
#line 952 "src/ptrflow.tr"
            PfState* c = PfState_copy(st);
#line 953 "src/ptrflow.tr"
            pf_kill_consts(c);
#line 954 "src/ptrflow.tr"
            pf_expr(cx, a->guard, c);
#line 955 "src/ptrflow.tr"
            pf_block(cx, a->body, c);
#line 956 "src/ptrflow.tr"
            pf_merge(acc, c);
#line 957 "src/ptrflow.tr"
            ai = (ai + 1LL);
            _tr_obj_release(c, _trdrop_PfState);
        }
#line 958 "src/ptrflow.tr"
        if ((arms->len > 0LL)) {
#line 959 "src/ptrflow.tr"
            pf_assign_from(st, acc);
        }
        _tr_obj_release(acc, _trdrop_PfState);
    } else if (_t2415.tag == HirStmt_STry) {
        __auto_type tb = _t2415.data.STry.try_body;
__auto_type catches = _t2415.data.STry.catches;
__auto_type fb = _t2415.data.STry.finally_b;
#line 961 "src/ptrflow.tr"
        PfState* entry = PfState_copy(st);
#line 962 "src/ptrflow.tr"
        PfState* s1 = PfState_copy(st);
#line 963 "src/ptrflow.tr"
        pf_block(cx, tb, s1);
#line 964 "src/ptrflow.tr"
        PfState* acc = PfState_copy(s1);
#line 965 "src/ptrflow.tr"
        PfState* hs = PfState_copy(entry);
#line 966 "src/ptrflow.tr"
        pf_merge(hs, s1);
#line 967 "src/ptrflow.tr"
        hs->dead = false;
#line 968 "src/ptrflow.tr"
        long long ci = 0LL;
#line 969 "src/ptrflow.tr"
        while ((ci < catches->len)) {
#line 970 "src/ptrflow.tr"
            PfState* cs = PfState_copy(hs);
#line 971 "src/ptrflow.tr"
            pf_block(cx, _TR_PTR_DEREF(((HirCatchClause**)List_ptr_get(catches, ci)))->body, cs);
#line 972 "src/ptrflow.tr"
            pf_merge(acc, cs);
#line 973 "src/ptrflow.tr"
            ci = (ci + 1LL);
            _tr_obj_release(cs, _trdrop_PfState);
        }
#line 974 "src/ptrflow.tr"
        pf_block(cx, fb, acc);
#line 975 "src/ptrflow.tr"
        pf_assign_from(st, acc);
        _tr_obj_release(entry, _trdrop_PfState);
        _tr_obj_release(s1, _trdrop_PfState);
        _tr_obj_release(acc, _trdrop_PfState);
        _tr_obj_release(hs, _trdrop_PfState);
    } else if (_t2415.tag == HirStmt_SAssert) {
        __auto_type c = _t2415.data.SAssert.cond;
__auto_type m = _t2415.data.SAssert.msg;
#line 977 "src/ptrflow.tr"
        pf_expr(cx, c, st);
#line 978 "src/ptrflow.tr"
        pf_expr(cx, m, st);
    } else if (_t2415.tag == HirStmt_SWith) {
        __auto_type items = _t2415.data.SWith.items;
__auto_type body = _t2415.data.SWith.body;
#line 980 "src/ptrflow.tr"
        pf_exprs(cx, items, st);
#line 981 "src/ptrflow.tr"
        pf_block(cx, body, st);
    } else if (_t2415.tag == HirStmt_SSpawn) {
        __auto_type e = _t2415.data.SSpawn.expr;
        pf_expr(cx, e, st);
    } else if (_t2415.tag == HirStmt_STaskGroup) {
        __auto_type body = _t2415.data.STaskGroup.body;
        pf_branchy_block(cx, body, st);
    } else if (_t2415.tag == HirStmt_SGpuBlock) {
        __auto_type body = _t2415.data.SGpuBlock.body;
        pf_branchy_block(cx, body, st);
    } else if (1) {
        __auto_type _ = _t2415;
        /* pass */
    }
}

__attribute__((hot)) List_i64* pf_run_fn(HirFunction* hf, TrMap* summaries, TrMap* externs, bool report, List_TrStr* errs) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 990 "src/ptrflow.tr"
    PfCtx* cx = PfCtx_init(summaries);
#line 991 "src/ptrflow.tr"
    { void* _cfn_t2428 = (void*)(((TrMap*)_tr_coll_retain(externs))); void* _cfo_t2428 = (void*)(cx->externs); cx->externs = (TrMap*)_cfn_t2428; _tr_ar_coll(_cfo_t2428, ({ static const _TrDropDesc _tdd_t2427 = {_TR_DK_DICT, 0, 0}; &_tdd_t2427; })); }
#line 992 "src/ptrflow.tr"
    cx->report = report;
#line 993 "src/ptrflow.tr"
    TrStr _sfo_t2429 = cx->fn_name;
    cx->fn_name = _tr_str_retain(hf->name);
    _tr_str_release(_sfo_t2429);
#line 994 "src/ptrflow.tr"
    cx->is_main = (_tr_str_eqv((hf->name), (_tr_str_lit_len("main", 4LL))) && _tr_str_eqv((hf->class_name), (_tr_str_lit_len("", 0LL))));
#line 995 "src/ptrflow.tr"
    cx->ret_from = (!_tr_str_eqv((hf->ret_ty->from_param), (_tr_str_lit_len("", 0LL))));
#line 996 "src/ptrflow.tr"
    if (hf->is_unsafe) {
#line 996 "src/ptrflow.tr"
        cx->unsafe_depth = 1LL;
    }
#line 997 "src/ptrflow.tr"
    long long pi = 0LL;
#line 998 "src/ptrflow.tr"
    while ((pi < hf->params->len)) {
#line 999 "src/ptrflow.tr"
        ({ __auto_type _ord_t2430 = (((HirParam*)List_ptr_get(hf->params, pi))->name); List_TrStr_append(cx->params, _ord_t2430); });
#line 1000 "src/ptrflow.tr"
        pi = (pi + 1LL);
    }
#line 1001 "src/ptrflow.tr"
    PfState* st = PfState_init();
#line 1002 "src/ptrflow.tr"
    pf_block(cx, hf->body, st);
#line 1003 "src/ptrflow.tr"
    pf_leak_check(cx, st, _tr_str_lit_len("not dealloc'd on the path that falls off the end of the function", 64LL));
#line 1004 "src/ptrflow.tr"
    pf_merge(cx->ret_acc, st);
#line 1005 "src/ptrflow.tr"
    List_i64* out = (void*)List_i64_new();
#line 1006 "src/ptrflow.tr"
    pi = 0LL;
#line 1007 "src/ptrflow.tr"
    while ((pi < hf->params->len)) {
#line 1008 "src/ptrflow.tr"
        if ((({ __auto_type _ord_t2432 = (cx->ret_acc->freed); TrStr _apt_t2431 = _tr_str_retain(((HirParam*)List_ptr_get(hf->params, pi))->name); __auto_type _wr = (pf_has(_ord_t2432, _apt_t2431)); _tr_str_release(_apt_t2431); _wr; }) && _tr_str_eqv((((HirParam*)List_ptr_get(hf->params, pi))->ty->name), (_tr_str_lit_len("Pointer", 7LL))))) {
#line 1008 "src/ptrflow.tr"
            List_i64_append(out, pi);
        }
#line 1009 "src/ptrflow.tr"
        pi = (pi + 1LL);
    }
#line 1010 "src/ptrflow.tr"
    long long ei = 0LL;
#line 1011 "src/ptrflow.tr"
    while ((ei < cx->errs->len)) {
#line 1012 "src/ptrflow.tr"
        ({ TrStr _at_t2433 = (List_TrStr_get(cx->errs, ei)); List_TrStr_append(errs, _at_t2433); _tr_str_release(_at_t2433); });
#line 1013 "src/ptrflow.tr"
        ei = (ei + 1LL);
    }
#line 1014 "src/ptrflow.tr"
    _tr_obj_release(cx, _trdrop_PfCtx);
    _tr_obj_release(st, _trdrop_PfState);
    return out;
}

__attribute__((hot)) List_TrStr* ptrflow_check(List_ptr* fns, TrMap* externs) {
#line 1019 "src/ptrflow.tr"
    List_TrStr* out = (void*)List_TrStr_new();
#line 1020 "src/ptrflow.tr"
    TrMap* summaries = _tr_dict_new(8LL);
#line 1021 "src/ptrflow.tr"
    long long rnd = 0LL;
#line 1022 "src/ptrflow.tr"
    while ((rnd < 2LL)) {
#line 1023 "src/ptrflow.tr"
        long long fi = 0LL;
#line 1024 "src/ptrflow.tr"
        while ((fi < fns->len)) {
#line 1025 "src/ptrflow.tr"
            HirFunction* hf = ((HirFunction*)List_ptr_get(fns, fi));
#line 1026 "src/ptrflow.tr"
            if (_tr_str_eqv((hf->class_name), (_tr_str_lit_len("", 0LL)))) {
#line 1027 "src/ptrflow.tr"
                List_TrStr* sink = (void*)List_TrStr_new();
#line 1028 "src/ptrflow.tr"
                List_i64* fr = pf_run_fn(hf, summaries, externs, false, sink);
#line 1029 "src/ptrflow.tr"
                if ((fr->len > 0LL)) {
#line 1029 "src/ptrflow.tr"
                    _tr_dict_set(summaries, _tr_strz(hf->name), _tr_coll_retain((void*)(fr)));
                }
                List_TrStr_free(sink);
                List_i64_free(fr);
            }
#line 1030 "src/ptrflow.tr"
            fi = (fi + 1LL);
        }
#line 1031 "src/ptrflow.tr"
        rnd = (rnd + 1LL);
    }
#line 1032 "src/ptrflow.tr"
    long long fi2 = 0LL;
#line 1033 "src/ptrflow.tr"
    while ((fi2 < fns->len)) {
#line 1034 "src/ptrflow.tr"
        List_TrStr* errs = (void*)List_TrStr_new();
#line 1035 "src/ptrflow.tr"
        pf_run_fn(((HirFunction*)List_ptr_get(fns, fi2)), summaries, externs, true, errs);
#line 1036 "src/ptrflow.tr"
        long long ei = 0LL;
#line 1037 "src/ptrflow.tr"
        while ((ei < errs->len)) {
#line 1038 "src/ptrflow.tr"
            ({ __auto_type _ord_t2434 = (({ TrStr _tr_cl = (_tr_str_wrap(_tr_int_to_str((long long)(fi2)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("@", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t2435 = (({ TrStr _tr_cl = (_ord_t2434); TrStr _tr_cr = (List_TrStr_get(errs, ei)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(out, _at_t2435); _tr_str_release(_at_t2435); });
#line 1039 "src/ptrflow.tr"
            ei = (ei + 1LL);
        }
#line 1040 "src/ptrflow.tr"
        fi2 = (fi2 + 1LL);
        List_TrStr_free(errs);
    }
#line 1041 "src/ptrflow.tr"
    return out;
}

