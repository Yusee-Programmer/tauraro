#include "tauraro_types.h"

bool _ir_bytes_eq(TrStr a, TrStr b, long long n);

__attribute__((malloc,returns_nonnull,hot)) LBlock* LBlock_init(long long id) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 83 "src/taumir/ir.tr"
    LBlock* b = ((LBlock*)_tr_obj_alloc(sizeof(LBlock)));
#line 84 "src/taumir/ir.tr"
    b->id = id;
#line 85 "src/taumir/ir.tr"
    { void* _cfn_t11604 = (void*)((void*)List_ptr_new()); void* _cfo_t11604 = (void*)(b->insts); b->insts = (List_ptr*)_cfn_t11604; _tr_ar_coll(_cfo_t11604, ({ static const _TrDropDesc _tdd_t11603 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t11603; })); }
#line 86 "src/taumir/ir.tr"
    b->term = LTerm_make_TUnset();
#line 87 "src/taumir/ir.tr"
    return b;
}

__attribute__((malloc,returns_nonnull,hot)) LFunc* LFunc_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 123 "src/taumir/ir.tr"
    LFunc* f = ((LFunc*)_tr_obj_alloc(sizeof(LFunc)));
#line 124 "src/taumir/ir.tr"
    TrStr _sfo_t11605 = f->name;
    f->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t11605);
#line 125 "src/taumir/ir.tr"
    f->is_main = false;
#line 126 "src/taumir/ir.tr"
    { void* _cfn_t11608 = (void*)((void*)List_ptr_new()); void* _cfo_t11608 = (void*)(f->blocks); f->blocks = (List_ptr*)_cfn_t11608; _tr_ar_coll(_cfo_t11608, ({ static const _TrDropDesc _tdd_t11606 = {_TR_DK_OBJ, 0, _trdrop_LBlock}; static const _TrDropDesc _tdd_t11607 = {_TR_DK_LIST_PTR, &_tdd_t11606, 0}; &_tdd_t11607; })); }
#line 127 "src/taumir/ir.tr"
    f->cur = (-1LL);
#line 128 "src/taumir/ir.tr"
    f->n_vregs = 0LL;
#line 129 "src/taumir/ir.tr"
    { void* _cfn_t11610 = (void*)((void*)List_i64_new()); void* _cfo_t11610 = (void*)(f->vreg_types); f->vreg_types = (List_i64*)_cfn_t11610; _tr_ar_coll(_cfo_t11610, ({ static const _TrDropDesc _tdd_t11609 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t11609; })); }
#line 130 "src/taumir/ir.tr"
    { void* _cfn_t11612 = (void*)((void*)List_TrStr_new()); void* _cfo_t11612 = (void*)(f->vars); f->vars = (List_TrStr*)_cfn_t11612; _tr_ar_coll(_cfo_t11612, ({ static const _TrDropDesc _tdd_t11611 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t11611; })); }
#line 131 "src/taumir/ir.tr"
    { void* _cfn_t11614 = (void*)((void*)List_i64_new()); void* _cfo_t11614 = (void*)(f->var_types); f->var_types = (List_i64*)_cfn_t11614; _tr_ar_coll(_cfo_t11614, ({ static const _TrDropDesc _tdd_t11613 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t11613; })); }
#line 132 "src/taumir/ir.tr"
    { void* _cfn_t11616 = (void*)((void*)List_TrStr_new()); void* _cfo_t11616 = (void*)(f->var_cls); f->var_cls = (List_TrStr*)_cfn_t11616; _tr_ar_coll(_cfo_t11616, ({ static const _TrDropDesc _tdd_t11615 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t11615; })); }
#line 133 "src/taumir/ir.tr"
    { void* _cfn_t11618 = (void*)((void*)List_i64_new()); void* _cfo_t11618 = (void*)(f->var_arr); f->var_arr = (List_i64*)_cfn_t11618; _tr_ar_coll(_cfo_t11618, ({ static const _TrDropDesc _tdd_t11617 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t11617; })); }
#line 134 "src/taumir/ir.tr"
    { void* _cfn_t11620 = (void*)((void*)List_TrStr_new()); void* _cfo_t11620 = (void*)(f->params); f->params = (List_TrStr*)_cfn_t11620; _tr_ar_coll(_cfo_t11620, ({ static const _TrDropDesc _tdd_t11619 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t11619; })); }
#line 135 "src/taumir/ir.tr"
    f->tmp_ctr = 0LL;
#line 136 "src/taumir/ir.tr"
    { void* _cfn_t11622 = (void*)((void*)List_i64_new()); void* _cfo_t11622 = (void*)(f->loop_cont); f->loop_cont = (List_i64*)_cfn_t11622; _tr_ar_coll(_cfo_t11622, ({ static const _TrDropDesc _tdd_t11621 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t11621; })); }
#line 137 "src/taumir/ir.tr"
    { void* _cfn_t11624 = (void*)((void*)List_i64_new()); void* _cfo_t11624 = (void*)(f->loop_brk); f->loop_brk = (List_i64*)_cfn_t11624; _tr_ar_coll(_cfo_t11624, ({ static const _TrDropDesc _tdd_t11623 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t11623; })); }
#line 138 "src/taumir/ir.tr"
    { void* _cfn_t11626 = (void*)((void*)List_i64_new()); void* _cfo_t11626 = (void*)(f->fresh_strs); f->fresh_strs = (List_i64*)_cfn_t11626; _tr_ar_coll(_cfo_t11626, ({ static const _TrDropDesc _tdd_t11625 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t11625; })); }
#line 139 "src/taumir/ir.tr"
    { void* _cfn_t11628 = (void*)((void*)List_i64_new()); void* _cfo_t11628 = (void*)(f->fresh_objs); f->fresh_objs = (List_i64*)_cfn_t11628; _tr_ar_coll(_cfo_t11628, ({ static const _TrDropDesc _tdd_t11627 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t11627; })); }
#line 140 "src/taumir/ir.tr"
    { void* _cfn_t11630 = (void*)((void*)List_TrStr_new()); void* _cfo_t11630 = (void*)(f->captures); f->captures = (List_TrStr*)_cfn_t11630; _tr_ar_coll(_cfo_t11630, ({ static const _TrDropDesc _tdd_t11629 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t11629; })); }
#line 141 "src/taumir/ir.tr"
    { void* _cfn_t11632 = (void*)((void*)List_i64_new()); void* _cfo_t11632 = (void*)(f->cap_tags); f->cap_tags = (List_i64*)_cfn_t11632; _tr_ar_coll(_cfo_t11632, ({ static const _TrDropDesc _tdd_t11631 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t11631; })); }
#line 142 "src/taumir/ir.tr"
    { void* _cfn_t11634 = (void*)((void*)List_i64_new()); void* _cfo_t11634 = (void*)(f->var_xret); f->var_xret = (List_i64*)_cfn_t11634; _tr_ar_coll(_cfo_t11634, ({ static const _TrDropDesc _tdd_t11633 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t11633; })); }
#line 143 "src/taumir/ir.tr"
    { void* _cfn_t11636 = (void*)((void*)List_i64_new()); void* _cfo_t11636 = (void*)(f->vreg_xret); f->vreg_xret = (List_i64*)_cfn_t11636; _tr_ar_coll(_cfo_t11636, ({ static const _TrDropDesc _tdd_t11635 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t11635; })); }
#line 144 "src/taumir/ir.tr"
    { void* _cfn_t11638 = (void*)((void*)List_i64_new()); void* _cfo_t11638 = (void*)(f->try_blks); f->try_blks = (List_i64*)_cfn_t11638; _tr_ar_coll(_cfo_t11638, ({ static const _TrDropDesc _tdd_t11637 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t11637; })); }
#line 145 "src/taumir/ir.tr"
    { void* _cfn_t11640 = (void*)((void*)List_TrStr_new()); void* _cfo_t11640 = (void*)(f->try_msgs); f->try_msgs = (List_TrStr*)_cfn_t11640; _tr_ar_coll(_cfo_t11640, ({ static const _TrDropDesc _tdd_t11639 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t11639; })); }
#line 146 "src/taumir/ir.tr"
    { void* _cfn_t11642 = (void*)((void*)List_ptr_new()); void* _cfo_t11642 = (void*)(f->defers); f->defers = (List_ptr*)_cfn_t11642; _tr_ar_coll(_cfo_t11642, ({ static const _TrDropDesc _tdd_t11641 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t11641; })); }
#line 147 "src/taumir/ir.tr"
    { void* _cfn_t11644 = (void*)((void*)List_TrStr_new()); void* _cfo_t11644 = (void*)(f->mutex_unlocks); f->mutex_unlocks = (List_TrStr*)_cfn_t11644; _tr_ar_coll(_cfo_t11644, ({ static const _TrDropDesc _tdd_t11643 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t11643; })); }
#line 148 "src/taumir/ir.tr"
    f->blk_depth = 0LL;
#line 149 "src/taumir/ir.tr"
    f->in_defer = false;
#line 150 "src/taumir/ir.tr"
    f->is_throws = false;
#line 151 "src/taumir/ir.tr"
    f->throws_ok_tag = 0LL;
#line 152 "src/taumir/ir.tr"
    f->throws_err_tag = 0LL;
#line 153 "src/taumir/ir.tr"
    f->in_taskgroup = 0LL;
#line 154 "src/taumir/ir.tr"
    return f;
}

__attribute__((hot)) long long LFunc_fresh_id(LFunc* self) {
#line 159 "src/taumir/ir.tr"
    long long id = self->tmp_ctr;
#line 160 "src/taumir/ir.tr"
    self->tmp_ctr = (self->tmp_ctr + 1LL);
#line 161 "src/taumir/ir.tr"
    return id;
}

__attribute__((hot)) long long LFunc_new_block(LFunc* self) {
#line 165 "src/taumir/ir.tr"
    long long id = self->blocks->len;
#line 166 "src/taumir/ir.tr"
    ({ LBlock* _ord_t11645 = (LBlock_init(id)); List_ptr_append(self->blocks, _tr_obj_retain(_ord_t11645)); _tr_obj_release(_ord_t11645, _trdrop_LBlock); });
#line 167 "src/taumir/ir.tr"
    return id;
}

__attribute__((hot)) void LFunc_set_cur(LFunc* self, long long id) {
#line 170 "src/taumir/ir.tr"
    self->cur = id;
}

__attribute__((hot)) void LFunc_emit(LFunc* self, LInst i) {
#line 173 "src/taumir/ir.tr"
    ({ __auto_type _ord_t11646 = (box_linst(i)); List_ptr_append(((LBlock*)List_ptr_get(self->blocks, self->cur))->insts, _ord_t11646); });
}

__attribute__((hot)) void LFunc_set_term(LFunc* self, LTerm t) {
#line 179 "src/taumir/ir.tr"
    LBlock* b = ((LBlock*)List_ptr_get(self->blocks, self->cur));
#line 180 "src/taumir/ir.tr"
    __auto_type _t11647 = b->term;
    if (_t11647.tag == LTerm_TUnset) {
        b->term = t;
    } else if (1) {
        __auto_type _ = _t11647;
        /* pass */
    }
}

__attribute__((hot)) bool LFunc_cur_terminated(LFunc* self) {
#line 185 "src/taumir/ir.tr"
    __auto_type _t11648 = ((LBlock*)List_ptr_get(self->blocks, self->cur))->term;
    if (_t11648.tag == LTerm_TUnset) {
        return false;
    } else if (1) {
        __auto_type _ = _t11648;
        return true;
    }
}

__attribute__((hot)) long long LFunc_new_vreg(LFunc* self) {
#line 190 "src/taumir/ir.tr"
    long long id = self->n_vregs;
#line 191 "src/taumir/ir.tr"
    self->n_vregs = (self->n_vregs + 1LL);
#line 192 "src/taumir/ir.tr"
    List_i64_append(self->vreg_types, 0LL);
#line 193 "src/taumir/ir.tr"
    List_i64_append(self->vreg_xret, (-1LL));
#line 194 "src/taumir/ir.tr"
    return id;
}

__attribute__((hot)) void LFunc_set_vreg_type(LFunc* self, long long id, long long t) {
#line 197 "src/taumir/ir.tr"
    if (((id >= 0LL) && (id < self->vreg_types->len))) {
#line 197 "src/taumir/ir.tr"
        List_i64_set(self->vreg_types, id, t);
    }
}

__attribute__((hot)) long long LFunc_vreg_type(LFunc* self, long long id) {
#line 200 "src/taumir/ir.tr"
    if (((id >= 0LL) && (id < self->vreg_types->len))) {
#line 200 "src/taumir/ir.tr"
        return List_i64_get(self->vreg_types, id);
    }
#line 201 "src/taumir/ir.tr"
    return 0LL;
}

__attribute__((hot)) void LFunc_add_var(LFunc* self, TrStr name) {
#line 204 "src/taumir/ir.tr"
    long long i = 0LL;
#line 205 "src/taumir/ir.tr"
    while ((i < self->vars->len)) {
#line 206 "src/taumir/ir.tr"
        if (({ TrStr _cmpa_t11649 = (List_TrStr_get(self->vars, i)); TrStr _cmpb_t11650 = (name); _Bool _cmpr_t11651 = _tr_str_eqv(_cmpa_t11649, _cmpb_t11650); _tr_str_release(_cmpa_t11649); _cmpr_t11651; })) {
#line 206 "src/taumir/ir.tr"
            return;
        }
#line 207 "src/taumir/ir.tr"
        i = (i + 1LL);
    }
#line 208 "src/taumir/ir.tr"
    List_TrStr_append(self->vars, name);
#line 209 "src/taumir/ir.tr"
    List_i64_append(self->var_types, 0LL);
#line 210 "src/taumir/ir.tr"
    List_TrStr_append(self->var_cls, _tr_str_lit_len("", 0LL));
#line 211 "src/taumir/ir.tr"
    List_i64_append(self->var_arr, 0LL);
#line 212 "src/taumir/ir.tr"
    List_i64_append(self->var_xret, (-1LL));
}

__attribute__((hot)) long long LFunc_var_index(LFunc* self, TrStr name) {
#line 215 "src/taumir/ir.tr"
    long long i = 0LL;
#line 216 "src/taumir/ir.tr"
    while ((i < self->vars->len)) {
#line 217 "src/taumir/ir.tr"
        if (({ TrStr _cmpa_t11652 = (List_TrStr_get(self->vars, i)); TrStr _cmpb_t11653 = (name); _Bool _cmpr_t11654 = _tr_str_eqv(_cmpa_t11652, _cmpb_t11653); _tr_str_release(_cmpa_t11652); _cmpr_t11654; })) {
#line 217 "src/taumir/ir.tr"
            return i;
        }
#line 218 "src/taumir/ir.tr"
        i = (i + 1LL);
    }
#line 219 "src/taumir/ir.tr"
    return (-1LL);
}

__attribute__((hot)) void LFunc_set_var_type(LFunc* self, TrStr name, long long t) {
#line 222 "src/taumir/ir.tr"
    long long idx = LFunc_var_index(self, name);
#line 223 "src/taumir/ir.tr"
    if ((idx >= 0LL)) {
#line 223 "src/taumir/ir.tr"
        List_i64_set(self->var_types, idx, t);
    }
}

__attribute__((hot)) long long LFunc_var_type(LFunc* self, TrStr name) {
#line 226 "src/taumir/ir.tr"
    long long idx = LFunc_var_index(self, name);
#line 227 "src/taumir/ir.tr"
    if ((idx >= 0LL)) {
#line 227 "src/taumir/ir.tr"
        return List_i64_get(self->var_types, idx);
    }
#line 228 "src/taumir/ir.tr"
    return 0LL;
}

__attribute__((hot)) void LFunc_set_var_cls(LFunc* self, TrStr name, TrStr cls) {
#line 231 "src/taumir/ir.tr"
    long long idx = LFunc_var_index(self, name);
#line 232 "src/taumir/ir.tr"
    if ((idx >= 0LL)) {
#line 232 "src/taumir/ir.tr"
        List_TrStr_set(self->var_cls, idx, cls);
    }
}

__attribute__((hot)) TrStr LFunc_var_cls_of(LFunc* self, TrStr name) {
#line 235 "src/taumir/ir.tr"
    long long idx = LFunc_var_index(self, name);
#line 236 "src/taumir/ir.tr"
    if ((idx >= 0LL)) {
#line 236 "src/taumir/ir.tr"
        return List_TrStr_get(self->var_cls, idx);
    }
#line 237 "src/taumir/ir.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) void LFunc_set_var_arr(LFunc* self, TrStr name, long long n) {
#line 243 "src/taumir/ir.tr"
    long long idx = LFunc_var_index(self, name);
#line 244 "src/taumir/ir.tr"
    if ((idx >= 0LL)) {
#line 244 "src/taumir/ir.tr"
        List_i64_set(self->var_arr, idx, n);
    }
}

__attribute__((hot)) long long LFunc_var_arr_of(LFunc* self, TrStr name) {
#line 247 "src/taumir/ir.tr"
    long long idx = LFunc_var_index(self, name);
#line 248 "src/taumir/ir.tr"
    if ((idx >= 0LL)) {
#line 248 "src/taumir/ir.tr"
        return List_i64_get(self->var_arr, idx);
    }
#line 249 "src/taumir/ir.tr"
    return 0LL;
}

__attribute__((hot)) void LFunc_set_vreg_xret(LFunc* self, long long id, long long t) {
#line 254 "src/taumir/ir.tr"
    if (((id >= 0LL) && (id < self->vreg_xret->len))) {
#line 254 "src/taumir/ir.tr"
        List_i64_set(self->vreg_xret, id, t);
    }
}

__attribute__((hot)) long long LFunc_vreg_xret_of(LFunc* self, long long id) {
#line 257 "src/taumir/ir.tr"
    if (((id >= 0LL) && (id < self->vreg_xret->len))) {
#line 257 "src/taumir/ir.tr"
        return List_i64_get(self->vreg_xret, id);
    }
#line 258 "src/taumir/ir.tr"
    return (-1LL);
}

__attribute__((hot)) void LFunc_set_var_xret(LFunc* self, TrStr name, long long t) {
#line 261 "src/taumir/ir.tr"
    long long idx = LFunc_var_index(self, name);
#line 262 "src/taumir/ir.tr"
    if ((idx >= 0LL)) {
#line 262 "src/taumir/ir.tr"
        List_i64_set(self->var_xret, idx, t);
    }
}

__attribute__((hot)) long long LFunc_var_xret_of(LFunc* self, TrStr name) {
#line 265 "src/taumir/ir.tr"
    long long idx = LFunc_var_index(self, name);
#line 266 "src/taumir/ir.tr"
    if ((idx >= 0LL)) {
#line 266 "src/taumir/ir.tr"
        return List_i64_get(self->var_xret, idx);
    }
#line 267 "src/taumir/ir.tr"
    return (-1LL);
}

__attribute__((hot)) long long LFunc_capture_index(LFunc* self, TrStr name) {
#line 270 "src/taumir/ir.tr"
    long long i = 0LL;
#line 271 "src/taumir/ir.tr"
    while ((i < self->captures->len)) {
#line 272 "src/taumir/ir.tr"
        if (({ TrStr _cmpa_t11655 = (List_TrStr_get(self->captures, i)); TrStr _cmpb_t11656 = (name); _Bool _cmpr_t11657 = _tr_str_eqv(_cmpa_t11655, _cmpb_t11656); _tr_str_release(_cmpa_t11655); _cmpr_t11657; })) {
#line 272 "src/taumir/ir.tr"
            return i;
        }
#line 273 "src/taumir/ir.tr"
        i = (i + 1LL);
    }
#line 274 "src/taumir/ir.tr"
    return (-1LL);
}

__attribute__((malloc,returns_nonnull,hot)) ClassLayout* ClassLayout_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 289 "src/taumir/ir.tr"
    ClassLayout* c = ((ClassLayout*)_tr_obj_alloc(sizeof(ClassLayout)));
#line 290 "src/taumir/ir.tr"
    TrStr _sfo_t11658 = c->name;
    c->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t11658);
#line 291 "src/taumir/ir.tr"
    TrStr _sfo_t11659 = c->base;
    c->base = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t11659);
#line 292 "src/taumir/ir.tr"
    { void* _cfn_t11661 = (void*)((void*)List_TrStr_new()); void* _cfo_t11661 = (void*)(c->fields); c->fields = (List_TrStr*)_cfn_t11661; _tr_ar_coll(_cfo_t11661, ({ static const _TrDropDesc _tdd_t11660 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t11660; })); }
#line 293 "src/taumir/ir.tr"
    { void* _cfn_t11663 = (void*)((void*)List_i64_new()); void* _cfo_t11663 = (void*)(c->ftags); c->ftags = (List_i64*)_cfn_t11663; _tr_ar_coll(_cfo_t11663, ({ static const _TrDropDesc _tdd_t11662 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t11662; })); }
#line 294 "src/taumir/ir.tr"
    { void* _cfn_t11665 = (void*)((void*)List_TrStr_new()); void* _cfo_t11665 = (void*)(c->fcls); c->fcls = (List_TrStr*)_cfn_t11665; _tr_ar_coll(_cfo_t11665, ({ static const _TrDropDesc _tdd_t11664 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t11664; })); }
#line 295 "src/taumir/ir.tr"
    c->is_value = false;
#line 296 "src/taumir/ir.tr"
    return c;
}

__attribute__((hot)) long long ClassLayout_field_index(ClassLayout* self, TrStr fname) {
#line 299 "src/taumir/ir.tr"
    long long i = 0LL;
#line 300 "src/taumir/ir.tr"
    while ((i < self->fields->len)) {
#line 301 "src/taumir/ir.tr"
        if (({ TrStr _cmpa_t11666 = (List_TrStr_get(self->fields, i)); TrStr _cmpb_t11667 = (fname); _Bool _cmpr_t11668 = _tr_str_eqv(_cmpa_t11666, _cmpb_t11667); _tr_str_release(_cmpa_t11666); _cmpr_t11668; })) {
#line 301 "src/taumir/ir.tr"
            return i;
        }
#line 302 "src/taumir/ir.tr"
        i = (i + 1LL);
    }
#line 303 "src/taumir/ir.tr"
    return (-1LL);
}

__attribute__((malloc,returns_nonnull,hot)) VariantLayout* VariantLayout_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 315 "src/taumir/ir.tr"
    VariantLayout* v = ((VariantLayout*)_tr_obj_alloc(sizeof(VariantLayout)));
#line 316 "src/taumir/ir.tr"
    TrStr _sfo_t11669 = v->name;
    v->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t11669);
#line 317 "src/taumir/ir.tr"
    { void* _cfn_t11671 = (void*)((void*)List_TrStr_new()); void* _cfo_t11671 = (void*)(v->fields); v->fields = (List_TrStr*)_cfn_t11671; _tr_ar_coll(_cfo_t11671, ({ static const _TrDropDesc _tdd_t11670 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t11670; })); }
#line 318 "src/taumir/ir.tr"
    { void* _cfn_t11673 = (void*)((void*)List_i64_new()); void* _cfo_t11673 = (void*)(v->ftags); v->ftags = (List_i64*)_cfn_t11673; _tr_ar_coll(_cfo_t11673, ({ static const _TrDropDesc _tdd_t11672 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t11672; })); }
#line 319 "src/taumir/ir.tr"
    { void* _cfn_t11675 = (void*)((void*)List_TrStr_new()); void* _cfo_t11675 = (void*)(v->fcls); v->fcls = (List_TrStr*)_cfn_t11675; _tr_ar_coll(_cfo_t11675, ({ static const _TrDropDesc _tdd_t11674 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t11674; })); }
#line 320 "src/taumir/ir.tr"
    return v;
}

__attribute__((malloc,returns_nonnull,hot)) EnumLayout* EnumLayout_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 329 "src/taumir/ir.tr"
    EnumLayout* e = ((EnumLayout*)_tr_obj_alloc(sizeof(EnumLayout)));
#line 330 "src/taumir/ir.tr"
    TrStr _sfo_t11676 = e->name;
    e->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t11676);
#line 331 "src/taumir/ir.tr"
    { void* _cfn_t11679 = (void*)((void*)List_ptr_new()); void* _cfo_t11679 = (void*)(e->variants); e->variants = (List_ptr*)_cfn_t11679; _tr_ar_coll(_cfo_t11679, ({ static const _TrDropDesc _tdd_t11677 = {_TR_DK_OBJ, 0, _trdrop_VariantLayout}; static const _TrDropDesc _tdd_t11678 = {_TR_DK_LIST_PTR, &_tdd_t11677, 0}; &_tdd_t11678; })); }
#line 332 "src/taumir/ir.tr"
    return e;
}

__attribute__((hot)) long long EnumLayout_variant_index(EnumLayout* self, TrStr vname) {
#line 335 "src/taumir/ir.tr"
    long long i = 0LL;
#line 336 "src/taumir/ir.tr"
    while ((i < self->variants->len)) {
#line 337 "src/taumir/ir.tr"
        if (_tr_str_eqv((((VariantLayout*)List_ptr_get(self->variants, i))->name), (vname))) {
#line 337 "src/taumir/ir.tr"
            return i;
        }
#line 338 "src/taumir/ir.tr"
        i = (i + 1LL);
    }
#line 339 "src/taumir/ir.tr"
    return (-1LL);
}

__attribute__((malloc,returns_nonnull,hot)) LModule* LModule_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 379 "src/taumir/ir.tr"
    LModule* m = ((LModule*)_tr_obj_alloc(sizeof(LModule)));
#line 380 "src/taumir/ir.tr"
    { void* _cfn_t11682 = (void*)((void*)List_ptr_new()); void* _cfo_t11682 = (void*)(m->funcs); m->funcs = (List_ptr*)_cfn_t11682; _tr_ar_coll(_cfo_t11682, ({ static const _TrDropDesc _tdd_t11680 = {_TR_DK_OBJ, 0, _trdrop_LFunc}; static const _TrDropDesc _tdd_t11681 = {_TR_DK_LIST_PTR, &_tdd_t11680, 0}; &_tdd_t11681; })); }
#line 381 "src/taumir/ir.tr"
    { void* _cfn_t11685 = (void*)((void*)List_ptr_new()); void* _cfo_t11685 = (void*)(m->classes); m->classes = (List_ptr*)_cfn_t11685; _tr_ar_coll(_cfo_t11685, ({ static const _TrDropDesc _tdd_t11683 = {_TR_DK_OBJ, 0, _trdrop_ClassLayout}; static const _TrDropDesc _tdd_t11684 = {_TR_DK_LIST_PTR, &_tdd_t11683, 0}; &_tdd_t11684; })); }
#line 382 "src/taumir/ir.tr"
    { void* _cfn_t11688 = (void*)((void*)List_ptr_new()); void* _cfo_t11688 = (void*)(m->enums); m->enums = (List_ptr*)_cfn_t11688; _tr_ar_coll(_cfo_t11688, ({ static const _TrDropDesc _tdd_t11686 = {_TR_DK_OBJ, 0, _trdrop_EnumLayout}; static const _TrDropDesc _tdd_t11687 = {_TR_DK_LIST_PTR, &_tdd_t11686, 0}; &_tdd_t11687; })); }
#line 383 "src/taumir/ir.tr"
    { void* _cfn_t11690 = (void*)((void*)List_TrStr_new()); void* _cfo_t11690 = (void*)(m->ifaces); m->ifaces = (List_TrStr*)_cfn_t11690; _tr_ar_coll(_cfo_t11690, ({ static const _TrDropDesc _tdd_t11689 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t11689; })); }
#line 384 "src/taumir/ir.tr"
    { void* _cfn_t11692 = (void*)((void*)List_TrStr_new()); void* _cfo_t11692 = (void*)(m->externs); m->externs = (List_TrStr*)_cfn_t11692; _tr_ar_coll(_cfo_t11692, ({ static const _TrDropDesc _tdd_t11691 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t11691; })); }
#line 385 "src/taumir/ir.tr"
    { void* _cfn_t11694 = (void*)((void*)List_TrStr_new()); void* _cfo_t11694 = (void*)(m->fn_names); m->fn_names = (List_TrStr*)_cfn_t11694; _tr_ar_coll(_cfo_t11694, ({ static const _TrDropDesc _tdd_t11693 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t11693; })); }
#line 386 "src/taumir/ir.tr"
    { void* _cfn_t11696 = (void*)((void*)List_i64_new()); void* _cfo_t11696 = (void*)(m->fn_ret); m->fn_ret = (List_i64*)_cfn_t11696; _tr_ar_coll(_cfo_t11696, ({ static const _TrDropDesc _tdd_t11695 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t11695; })); }
#line 387 "src/taumir/ir.tr"
    { void* _cfn_t11698 = (void*)((void*)List_TrStr_new()); void* _cfo_t11698 = (void*)(m->strings); m->strings = (List_TrStr*)_cfn_t11698; _tr_ar_coll(_cfo_t11698, ({ static const _TrDropDesc _tdd_t11697 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t11697; })); }
#line 388 "src/taumir/ir.tr"
    { void* _cfn_t11700 = (void*)((void*)List_i64_new()); void* _cfo_t11700 = (void*)(m->string_lens); m->string_lens = (List_i64*)_cfn_t11700; _tr_ar_coll(_cfo_t11700, ({ static const _TrDropDesc _tdd_t11699 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t11699; })); }
#line 389 "src/taumir/ir.tr"
    { void* _cfn_t11702 = (void*)((void*)List_TrStr_new()); void* _cfo_t11702 = (void*)(m->globals); m->globals = (List_TrStr*)_cfn_t11702; _tr_ar_coll(_cfo_t11702, ({ static const _TrDropDesc _tdd_t11701 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t11701; })); }
#line 390 "src/taumir/ir.tr"
    { void* _cfn_t11704 = (void*)((void*)List_i64_new()); void* _cfo_t11704 = (void*)(m->global_types); m->global_types = (List_i64*)_cfn_t11704; _tr_ar_coll(_cfo_t11704, ({ static const _TrDropDesc _tdd_t11703 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t11703; })); }
#line 391 "src/taumir/ir.tr"
    { void* _cfn_t11706 = (void*)((void*)List_i64_new()); void* _cfo_t11706 = (void*)(m->global_arr); m->global_arr = (List_i64*)_cfn_t11706; _tr_ar_coll(_cfo_t11706, ({ static const _TrDropDesc _tdd_t11705 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t11705; })); }
#line 392 "src/taumir/ir.tr"
    { void* _cfn_t11708 = (void*)((void*)List_ptr_new()); void* _cfo_t11708 = (void*)(m->global_inits); m->global_inits = (List_ptr*)_cfn_t11708; _tr_ar_coll(_cfo_t11708, ({ static const _TrDropDesc _tdd_t11707 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t11707; })); }
#line 393 "src/taumir/ir.tr"
    m->ok = true;
#line 394 "src/taumir/ir.tr"
    TrStr _sfo_t11709 = m->fail_note;
    m->fail_note = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t11709);
#line 395 "src/taumir/ir.tr"
    { void* _cfn_t11711 = (void*)((void*)List_TrStr_new()); void* _cfo_t11711 = (void*)(m->unavail_names); m->unavail_names = (List_TrStr*)_cfn_t11711; _tr_ar_coll(_cfo_t11711, ({ static const _TrDropDesc _tdd_t11710 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t11710; })); }
#line 396 "src/taumir/ir.tr"
    { void* _cfn_t11713 = (void*)((void*)List_TrStr_new()); void* _cfo_t11713 = (void*)(m->unavail_notes); m->unavail_notes = (List_TrStr*)_cfn_t11713; _tr_ar_coll(_cfo_t11713, ({ static const _TrDropDesc _tdd_t11712 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t11712; })); }
#line 397 "src/taumir/ir.tr"
    { void* _cfn_t11715 = (void*)((void*)List_TrStr_new()); void* _cfo_t11715 = (void*)(m->subst_names); m->subst_names = (List_TrStr*)_cfn_t11715; _tr_ar_coll(_cfo_t11715, ({ static const _TrDropDesc _tdd_t11714 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t11714; })); }
#line 398 "src/taumir/ir.tr"
    { void* _cfn_t11717 = (void*)((void*)List_ptr_new()); void* _cfo_t11717 = (void*)(m->subst_tys); m->subst_tys = (List_ptr*)_cfn_t11717; _tr_ar_coll(_cfo_t11717, ({ static const _TrDropDesc _tdd_t11716 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t11716; })); }
#line 399 "src/taumir/ir.tr"
    { void* _cfn_t11719 = (void*)((void*)List_TrStr_new()); void* _cfo_t11719 = (void*)(m->extfn_names); m->extfn_names = (List_TrStr*)_cfn_t11719; _tr_ar_coll(_cfo_t11719, ({ static const _TrDropDesc _tdd_t11718 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t11718; })); }
#line 400 "src/taumir/ir.tr"
    { void* _cfn_t11721 = (void*)((void*)List_i64_new()); void* _cfo_t11721 = (void*)(m->extfn_ret); m->extfn_ret = (List_i64*)_cfn_t11721; _tr_ar_coll(_cfo_t11721, ({ static const _TrDropDesc _tdd_t11720 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t11720; })); }
#line 401 "src/taumir/ir.tr"
    { void* _cfn_t11723 = (void*)((void*)List_TrStr_new()); void* _cfo_t11723 = (void*)(m->fn_owned_names); m->fn_owned_names = (List_TrStr*)_cfn_t11723; _tr_ar_coll(_cfo_t11723, ({ static const _TrDropDesc _tdd_t11722 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t11722; })); }
#line 402 "src/taumir/ir.tr"
    { void* _cfn_t11725 = (void*)((void*)List_TrStr_new()); void* _cfo_t11725 = (void*)(m->overloaded_sigs); m->overloaded_sigs = (List_TrStr*)_cfn_t11725; _tr_ar_coll(_cfo_t11725, ({ static const _TrDropDesc _tdd_t11724 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t11724; })); }
#line 403 "src/taumir/ir.tr"
    m->target_llvm = false;
#line 404 "src/taumir/ir.tr"
    m->no_heap = false;
#line 405 "src/taumir/ir.tr"
    return m;
}

__attribute__((hot)) void LModule_mark_overloaded(LModule* self, TrStr cls, TrStr method) {
#line 411 "src/taumir/ir.tr"
    TrStr key = ({ TrStr _tr_cl = (_tr_strx_concatv((cls), (_tr_str_lit_len("_", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (method)); _tr_str_release(_tr_cl); _tr_cres; });
#line 412 "src/taumir/ir.tr"
    if (LModule_is_overloaded(self, cls, method)) {
#line 412 "src/taumir/ir.tr"
        _tr_str_release(key);
        return;
    }
#line 413 "src/taumir/ir.tr"
    List_TrStr_append(self->overloaded_sigs, key);
    _tr_str_release(key);
}

__attribute__((hot)) bool LModule_is_overloaded(LModule* self, TrStr cls, TrStr method) {
#line 416 "src/taumir/ir.tr"
    TrStr key = ({ TrStr _tr_cl = (_tr_strx_concatv((cls), (_tr_str_lit_len("_", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (method)); _tr_str_release(_tr_cl); _tr_cres; });
#line 417 "src/taumir/ir.tr"
    long long i = 0LL;
#line 418 "src/taumir/ir.tr"
    while ((i < self->overloaded_sigs->len)) {
#line 419 "src/taumir/ir.tr"
        if (({ TrStr _cmpa_t11726 = (List_TrStr_get(self->overloaded_sigs, i)); TrStr _cmpb_t11727 = (key); _Bool _cmpr_t11728 = _tr_str_eqv(_cmpa_t11726, _cmpb_t11727); _tr_str_release(_cmpa_t11726); _cmpr_t11728; })) {
#line 419 "src/taumir/ir.tr"
            _tr_str_release(key);
            return true;
        }
#line 420 "src/taumir/ir.tr"
        i = (i + 1LL);
    }
#line 421 "src/taumir/ir.tr"
    _tr_str_release(key);
    return false;
}

__attribute__((hot)) TrStr LModule_resolve_method_ov(LModule* self, TrStr cls, TrStr method, long long argc) {
#line 426 "src/taumir/ir.tr"
    TrStr cur = _tr_str_retain(cls);
#line 427 "src/taumir/ir.tr"
    long long depth = 0LL;
#line 428 "src/taumir/ir.tr"
    while ((depth < 32LL)) {
#line 429 "src/taumir/ir.tr"
        long long ci = LModule_class_index(self, cur);
#line 430 "src/taumir/ir.tr"
        if ((ci < 0LL)) {
#line 430 "src/taumir/ir.tr"
            _tr_str_release(cur);
            return _tr_str_lit_len("", 0LL);
        }
#line 431 "src/taumir/ir.tr"
        if (LModule_is_overloaded(self, cur, method)) {
#line 432 "src/taumir/ir.tr"
            TrStr mm = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((cur), (_tr_str_lit_len("_", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (method)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("_", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(argc)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("arg", 3LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 433 "src/taumir/ir.tr"
            if (LModule_is_user_fn(self, mm)) {
#line 433 "src/taumir/ir.tr"
                TrStr _trret1963 = _tr_str_retain(mm);
                _tr_str_release(cur);
                _tr_str_release(mm);
                return _trret1963;
            }
        }
#line 434 "src/taumir/ir.tr"
        TrStr mangled = ({ TrStr _tr_cl = (_tr_strx_concatv((cur), (_tr_str_lit_len("_", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (method)); _tr_str_release(_tr_cl); _tr_cres; });
#line 435 "src/taumir/ir.tr"
        if (LModule_is_user_fn(self, mangled)) {
#line 435 "src/taumir/ir.tr"
            TrStr _trret1964 = _tr_str_retain(mangled);
            _tr_str_release(cur);
            _tr_str_release(mangled);
            return _trret1964;
        }
#line 436 "src/taumir/ir.tr"
        TrStr _strtmp_t11729 = _tr_str_retain(((ClassLayout*)List_ptr_get(self->classes, ci))->base);
        _tr_str_release(cur);
        cur = _strtmp_t11729;
#line 437 "src/taumir/ir.tr"
        if (((((unsigned long long)(((char*)(_tr_strz(cur))))) == ((unsigned long long)(0LL))) || _tr_str_eqv((cur), (_tr_str_lit_len("", 0LL))))) {
#line 437 "src/taumir/ir.tr"
            _tr_str_release(cur);
            _tr_str_release(mangled);
            return _tr_str_lit_len("", 0LL);
        }
#line 438 "src/taumir/ir.tr"
        depth = (depth + 1LL);
        _tr_str_release(mangled);
    }
#line 439 "src/taumir/ir.tr"
    _tr_str_release(cur);
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) long long LModule_add_global(LModule* self, TrStr name, long long tag) {
#line 443 "src/taumir/ir.tr"
    long long i = 0LL;
#line 444 "src/taumir/ir.tr"
    while ((i < self->globals->len)) {
#line 445 "src/taumir/ir.tr"
        if (({ TrStr _cmpa_t11730 = (List_TrStr_get(self->globals, i)); TrStr _cmpb_t11731 = (name); _Bool _cmpr_t11732 = _tr_str_eqv(_cmpa_t11730, _cmpb_t11731); _tr_str_release(_cmpa_t11730); _cmpr_t11732; })) {
#line 445 "src/taumir/ir.tr"
            return i;
        }
#line 446 "src/taumir/ir.tr"
        i = (i + 1LL);
    }
#line 447 "src/taumir/ir.tr"
    List_TrStr_append(self->globals, name);
#line 448 "src/taumir/ir.tr"
    List_i64_append(self->global_types, tag);
#line 449 "src/taumir/ir.tr"
    List_i64_append(self->global_arr, 0LL);
#line 450 "src/taumir/ir.tr"
    return (self->globals->len - 1LL);
}

__attribute__((hot)) void LModule_set_global_arr(LModule* self, long long idx, long long n) {
#line 455 "src/taumir/ir.tr"
    if (((idx >= 0LL) && (idx < self->global_arr->len))) {
#line 455 "src/taumir/ir.tr"
        List_i64_set(self->global_arr, idx, n);
    }
}

__attribute__((hot)) long long LModule_global_arr_of(LModule* self, TrStr name) {
#line 458 "src/taumir/ir.tr"
    long long idx = LModule_global_index(self, name);
#line 459 "src/taumir/ir.tr"
    if ((idx >= 0LL)) {
#line 459 "src/taumir/ir.tr"
        return List_i64_get(self->global_arr, idx);
    }
#line 460 "src/taumir/ir.tr"
    return 0LL;
}

__attribute__((hot)) long long LModule_global_index(LModule* self, TrStr name) {
#line 463 "src/taumir/ir.tr"
    long long i = 0LL;
#line 464 "src/taumir/ir.tr"
    while ((i < self->globals->len)) {
#line 465 "src/taumir/ir.tr"
        if (({ TrStr _cmpa_t11733 = (List_TrStr_get(self->globals, i)); TrStr _cmpb_t11734 = (name); _Bool _cmpr_t11735 = _tr_str_eqv(_cmpa_t11733, _cmpb_t11734); _tr_str_release(_cmpa_t11733); _cmpr_t11735; })) {
#line 465 "src/taumir/ir.tr"
            return i;
        }
#line 466 "src/taumir/ir.tr"
        i = (i + 1LL);
    }
#line 467 "src/taumir/ir.tr"
    return (-1LL);
}

__attribute__((hot)) bool LModule_is_global(LModule* self, TrStr name) {
#line 470 "src/taumir/ir.tr"
    return (LModule_global_index(self, name) >= 0LL);
}

__attribute__((hot)) long long LModule_global_type(LModule* self, TrStr name) {
#line 473 "src/taumir/ir.tr"
    long long idx = LModule_global_index(self, name);
#line 474 "src/taumir/ir.tr"
    if ((idx >= 0LL)) {
#line 474 "src/taumir/ir.tr"
        return List_i64_get(self->global_types, idx);
    }
#line 475 "src/taumir/ir.tr"
    return 0LL;
}

__attribute__((hot)) long long LModule_fn_ret_tag(LModule* self, TrStr name) {
#line 479 "src/taumir/ir.tr"
    long long i = 0LL;
#line 480 "src/taumir/ir.tr"
    while ((i < self->fn_names->len)) {
#line 481 "src/taumir/ir.tr"
        if (({ TrStr _cmpa_t11736 = (List_TrStr_get(self->fn_names, i)); TrStr _cmpb_t11737 = (name); _Bool _cmpr_t11738 = _tr_str_eqv(_cmpa_t11736, _cmpb_t11737); _tr_str_release(_cmpa_t11736); _cmpr_t11738; })) {
#line 481 "src/taumir/ir.tr"
            return List_i64_get(self->fn_ret, i);
        }
#line 482 "src/taumir/ir.tr"
        i = (i + 1LL);
    }
#line 483 "src/taumir/ir.tr"
    return 0LL;
}

__attribute__((hot)) long long LModule_add_string(LModule* self, TrStr s, long long blen) {
#line 493 "src/taumir/ir.tr"
    long long i = 0LL;
#line 494 "src/taumir/ir.tr"
    while ((i < self->strings->len)) {
#line 495 "src/taumir/ir.tr"
        if (((List_i64_get(self->string_lens, i) == blen) && ({ TrStr _at_t11739 = (List_TrStr_get(self->strings, i)); __auto_type _wr = (_ir_bytes_eq(_at_t11739, s, blen)); _tr_str_release(_at_t11739); _wr; }))) {
#line 496 "src/taumir/ir.tr"
            return i;
        }
#line 497 "src/taumir/ir.tr"
        i = (i + 1LL);
    }
#line 498 "src/taumir/ir.tr"
    List_TrStr_append(self->strings, s);
#line 499 "src/taumir/ir.tr"
    List_i64_append(self->string_lens, blen);
#line 500 "src/taumir/ir.tr"
    return (self->strings->len - 1LL);
}

__attribute__((hot)) void LModule_add_extern(LModule* self, TrStr name) {
#line 503 "src/taumir/ir.tr"
    long long i = 0LL;
#line 504 "src/taumir/ir.tr"
    while ((i < self->externs->len)) {
#line 505 "src/taumir/ir.tr"
        if (({ TrStr _cmpa_t11740 = (List_TrStr_get(self->externs, i)); TrStr _cmpb_t11741 = (name); _Bool _cmpr_t11742 = _tr_str_eqv(_cmpa_t11740, _cmpb_t11741); _tr_str_release(_cmpa_t11740); _cmpr_t11742; })) {
#line 505 "src/taumir/ir.tr"
            return;
        }
#line 506 "src/taumir/ir.tr"
        i = (i + 1LL);
    }
#line 507 "src/taumir/ir.tr"
    List_TrStr_append(self->externs, name);
}

__attribute__((hot)) bool LModule_is_user_fn(LModule* self, TrStr name) {
#line 510 "src/taumir/ir.tr"
    long long i = 0LL;
#line 511 "src/taumir/ir.tr"
    while ((i < self->fn_names->len)) {
#line 512 "src/taumir/ir.tr"
        if (({ TrStr _cmpa_t11743 = (List_TrStr_get(self->fn_names, i)); TrStr _cmpb_t11744 = (name); _Bool _cmpr_t11745 = _tr_str_eqv(_cmpa_t11743, _cmpb_t11744); _tr_str_release(_cmpa_t11743); _cmpr_t11745; })) {
#line 512 "src/taumir/ir.tr"
            return true;
        }
#line 513 "src/taumir/ir.tr"
        i = (i + 1LL);
    }
#line 514 "src/taumir/ir.tr"
    return false;
}

__attribute__((hot)) bool LModule_is_extern_fn(LModule* self, TrStr name) {
#line 517 "src/taumir/ir.tr"
    long long i = 0LL;
#line 518 "src/taumir/ir.tr"
    while ((i < self->extfn_names->len)) {
#line 519 "src/taumir/ir.tr"
        if (({ TrStr _cmpa_t11746 = (List_TrStr_get(self->extfn_names, i)); TrStr _cmpb_t11747 = (name); _Bool _cmpr_t11748 = _tr_str_eqv(_cmpa_t11746, _cmpb_t11747); _tr_str_release(_cmpa_t11746); _cmpr_t11748; })) {
#line 519 "src/taumir/ir.tr"
            return true;
        }
#line 520 "src/taumir/ir.tr"
        i = (i + 1LL);
    }
#line 521 "src/taumir/ir.tr"
    return false;
}

__attribute__((hot)) long long LModule_extern_ret_tag(LModule* self, TrStr name) {
#line 524 "src/taumir/ir.tr"
    long long i = 0LL;
#line 525 "src/taumir/ir.tr"
    while ((i < self->extfn_names->len)) {
#line 526 "src/taumir/ir.tr"
        if (({ TrStr _cmpa_t11749 = (List_TrStr_get(self->extfn_names, i)); TrStr _cmpb_t11750 = (name); _Bool _cmpr_t11751 = _tr_str_eqv(_cmpa_t11749, _cmpb_t11750); _tr_str_release(_cmpa_t11749); _cmpr_t11751; })) {
#line 526 "src/taumir/ir.tr"
            return List_i64_get(self->extfn_ret, i);
        }
#line 527 "src/taumir/ir.tr"
        i = (i + 1LL);
    }
#line 528 "src/taumir/ir.tr"
    return 0LL;
}

__attribute__((hot)) void LModule_mark_fn_owned(LModule* self, TrStr name) {
#line 532 "src/taumir/ir.tr"
    long long i = 0LL;
#line 533 "src/taumir/ir.tr"
    while ((i < self->fn_owned_names->len)) {
#line 534 "src/taumir/ir.tr"
        if (({ TrStr _cmpa_t11752 = (List_TrStr_get(self->fn_owned_names, i)); TrStr _cmpb_t11753 = (name); _Bool _cmpr_t11754 = _tr_str_eqv(_cmpa_t11752, _cmpb_t11753); _tr_str_release(_cmpa_t11752); _cmpr_t11754; })) {
#line 534 "src/taumir/ir.tr"
            return;
        }
#line 535 "src/taumir/ir.tr"
        i = (i + 1LL);
    }
#line 536 "src/taumir/ir.tr"
    List_TrStr_append(self->fn_owned_names, name);
}

__attribute__((hot)) bool LModule_fn_ret_owned(LModule* self, TrStr name) {
#line 541 "src/taumir/ir.tr"
    long long i = 0LL;
#line 542 "src/taumir/ir.tr"
    while ((i < self->fn_owned_names->len)) {
#line 543 "src/taumir/ir.tr"
        if (({ TrStr _cmpa_t11755 = (List_TrStr_get(self->fn_owned_names, i)); TrStr _cmpb_t11756 = (name); _Bool _cmpr_t11757 = _tr_str_eqv(_cmpa_t11755, _cmpb_t11756); _tr_str_release(_cmpa_t11755); _cmpr_t11757; })) {
#line 543 "src/taumir/ir.tr"
            return true;
        }
#line 544 "src/taumir/ir.tr"
        i = (i + 1LL);
    }
#line 545 "src/taumir/ir.tr"
    return false;
}

__attribute__((hot)) long long LModule_unavail_index(LModule* self, TrStr name) {
#line 549 "src/taumir/ir.tr"
    if ((((unsigned long long)(((char*)(_tr_strz(name))))) == ((unsigned long long)(0LL)))) {
#line 549 "src/taumir/ir.tr"
        return (-1LL);
    }
#line 550 "src/taumir/ir.tr"
    long long i = 0LL;
#line 551 "src/taumir/ir.tr"
    while ((i < self->unavail_names->len)) {
#line 552 "src/taumir/ir.tr"
        if (({ TrStr _cmpa_t11758 = (List_TrStr_get(self->unavail_names, i)); TrStr _cmpb_t11759 = (name); _Bool _cmpr_t11760 = _tr_str_eqv(_cmpa_t11758, _cmpb_t11759); _tr_str_release(_cmpa_t11758); _cmpr_t11760; })) {
#line 552 "src/taumir/ir.tr"
            return i;
        }
#line 553 "src/taumir/ir.tr"
        i = (i + 1LL);
    }
#line 554 "src/taumir/ir.tr"
    return (-1LL);
}

__attribute__((hot)) void LModule_add_class(LModule* self, ClassLayout* cl) {
#line 558 "src/taumir/ir.tr"
    List_ptr_append(self->classes, _tr_obj_retain(cl));
}

__attribute__((hot)) long long LModule_class_index(LModule* self, TrStr name) {
#line 561 "src/taumir/ir.tr"
    if ((((unsigned long long)(((char*)(_tr_strz(name))))) == ((unsigned long long)(0LL)))) {
#line 561 "src/taumir/ir.tr"
        return (-1LL);
    }
#line 562 "src/taumir/ir.tr"
    long long i = 0LL;
#line 563 "src/taumir/ir.tr"
    while ((i < self->classes->len)) {
#line 564 "src/taumir/ir.tr"
        if (_tr_str_eqv((((ClassLayout*)List_ptr_get(self->classes, i))->name), (name))) {
#line 564 "src/taumir/ir.tr"
            return i;
        }
#line 565 "src/taumir/ir.tr"
        i = (i + 1LL);
    }
#line 566 "src/taumir/ir.tr"
    return (-1LL);
}

__attribute__((hot)) bool LModule_is_class(LModule* self, TrStr name) {
#line 569 "src/taumir/ir.tr"
    return (LModule_class_index(self, name) >= 0LL);
}

__attribute__((hot)) bool LModule_is_value_class(LModule* self, TrStr name) {
#line 573 "src/taumir/ir.tr"
    long long ci = LModule_class_index(self, name);
#line 574 "src/taumir/ir.tr"
    if ((ci < 0LL)) {
#line 574 "src/taumir/ir.tr"
        return false;
    }
#line 575 "src/taumir/ir.tr"
    return ((ClassLayout*)List_ptr_get(self->classes, ci))->is_value;
}

__attribute__((hot)) long long LModule_class_size(LModule* self, TrStr name) {
#line 579 "src/taumir/ir.tr"
    long long ci = LModule_class_index(self, name);
#line 580 "src/taumir/ir.tr"
    if ((ci < 0LL)) {
#line 580 "src/taumir/ir.tr"
        return 8LL;
    }
#line 581 "src/taumir/ir.tr"
    long long n = ((ClassLayout*)List_ptr_get(self->classes, ci))->fields->len;
#line 582 "src/taumir/ir.tr"
    if ((n < 1LL)) {
#line 582 "src/taumir/ir.tr"
        n = 1LL;
    }
#line 583 "src/taumir/ir.tr"
    return (n * 8LL);
}

__attribute__((hot)) long long LModule_field_offset(LModule* self, TrStr cls, TrStr fld) {
#line 587 "src/taumir/ir.tr"
    long long ci = LModule_class_index(self, cls);
#line 588 "src/taumir/ir.tr"
    if ((ci < 0LL)) {
#line 588 "src/taumir/ir.tr"
        return (-1LL);
    }
#line 589 "src/taumir/ir.tr"
    long long fi = ClassLayout_field_index(((ClassLayout*)List_ptr_get(self->classes, ci)), fld);
#line 590 "src/taumir/ir.tr"
    if ((fi < 0LL)) {
#line 590 "src/taumir/ir.tr"
        return (-1LL);
    }
#line 591 "src/taumir/ir.tr"
    return (fi * 8LL);
}

__attribute__((hot)) long long LModule_field_tag(LModule* self, TrStr cls, TrStr fld) {
#line 595 "src/taumir/ir.tr"
    long long ci = LModule_class_index(self, cls);
#line 596 "src/taumir/ir.tr"
    if ((ci < 0LL)) {
#line 596 "src/taumir/ir.tr"
        return (-1LL);
    }
#line 597 "src/taumir/ir.tr"
    long long fi = ClassLayout_field_index(((ClassLayout*)List_ptr_get(self->classes, ci)), fld);
#line 598 "src/taumir/ir.tr"
    if ((fi < 0LL)) {
#line 598 "src/taumir/ir.tr"
        return (-1LL);
    }
#line 599 "src/taumir/ir.tr"
    return List_i64_get(((ClassLayout*)List_ptr_get(self->classes, ci))->ftags, fi);
}

__attribute__((hot)) TrStr LModule_resolve_method(LModule* self, TrStr cls, TrStr method) {
#line 605 "src/taumir/ir.tr"
    TrStr cur = _tr_str_retain(cls);
#line 606 "src/taumir/ir.tr"
    long long depth = 0LL;
#line 607 "src/taumir/ir.tr"
    while ((depth < 32LL)) {
#line 608 "src/taumir/ir.tr"
        long long ci = LModule_class_index(self, cur);
#line 609 "src/taumir/ir.tr"
        if ((ci < 0LL)) {
#line 609 "src/taumir/ir.tr"
            _tr_str_release(cur);
            return _tr_str_lit_len("", 0LL);
        }
#line 610 "src/taumir/ir.tr"
        TrStr mangled = ({ TrStr _tr_cl = (_tr_strx_concatv((cur), (_tr_str_lit_len("_", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (method)); _tr_str_release(_tr_cl); _tr_cres; });
#line 611 "src/taumir/ir.tr"
        if (LModule_is_user_fn(self, mangled)) {
#line 611 "src/taumir/ir.tr"
            TrStr _trret1965 = _tr_str_retain(mangled);
            _tr_str_release(cur);
            _tr_str_release(mangled);
            return _trret1965;
        }
#line 612 "src/taumir/ir.tr"
        TrStr _strtmp_t11761 = _tr_str_retain(((ClassLayout*)List_ptr_get(self->classes, ci))->base);
        _tr_str_release(cur);
        cur = _strtmp_t11761;
#line 613 "src/taumir/ir.tr"
        if (((((unsigned long long)(((char*)(_tr_strz(cur))))) == ((unsigned long long)(0LL))) || _tr_str_eqv((cur), (_tr_str_lit_len("", 0LL))))) {
#line 613 "src/taumir/ir.tr"
            _tr_str_release(cur);
            _tr_str_release(mangled);
            return _tr_str_lit_len("", 0LL);
        }
#line 614 "src/taumir/ir.tr"
        depth = (depth + 1LL);
        _tr_str_release(mangled);
    }
#line 615 "src/taumir/ir.tr"
    _tr_str_release(cur);
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr LModule_field_cls(LModule* self, TrStr cls, TrStr fld) {
#line 619 "src/taumir/ir.tr"
    long long ci = LModule_class_index(self, cls);
#line 620 "src/taumir/ir.tr"
    if ((ci < 0LL)) {
#line 620 "src/taumir/ir.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 621 "src/taumir/ir.tr"
    long long fi = ClassLayout_field_index(((ClassLayout*)List_ptr_get(self->classes, ci)), fld);
#line 622 "src/taumir/ir.tr"
    if ((fi < 0LL)) {
#line 622 "src/taumir/ir.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 623 "src/taumir/ir.tr"
    return List_TrStr_get(((ClassLayout*)List_ptr_get(self->classes, ci))->fcls, fi);
}

__attribute__((hot)) void LModule_add_enum(LModule* self, EnumLayout* el) {
#line 627 "src/taumir/ir.tr"
    List_ptr_append(self->enums, _tr_obj_retain(el));
}

__attribute__((hot)) long long LModule_enum_index(LModule* self, TrStr name) {
#line 630 "src/taumir/ir.tr"
    if ((((unsigned long long)(((char*)(_tr_strz(name))))) == ((unsigned long long)(0LL)))) {
#line 630 "src/taumir/ir.tr"
        return (-1LL);
    }
#line 631 "src/taumir/ir.tr"
    long long i = 0LL;
#line 632 "src/taumir/ir.tr"
    while ((i < self->enums->len)) {
#line 633 "src/taumir/ir.tr"
        if (_tr_str_eqv((((EnumLayout*)List_ptr_get(self->enums, i))->name), (name))) {
#line 633 "src/taumir/ir.tr"
            return i;
        }
#line 634 "src/taumir/ir.tr"
        i = (i + 1LL);
    }
#line 635 "src/taumir/ir.tr"
    return (-1LL);
}

__attribute__((hot)) bool LModule_is_enum(LModule* self, TrStr name) {
#line 638 "src/taumir/ir.tr"
    return (LModule_enum_index(self, name) >= 0LL);
}

__attribute__((hot)) long long LModule_enum_size(LModule* self, TrStr name) {
#line 642 "src/taumir/ir.tr"
    long long ei = LModule_enum_index(self, name);
#line 643 "src/taumir/ir.tr"
    if ((ei < 0LL)) {
#line 643 "src/taumir/ir.tr"
        return 8LL;
    }
#line 644 "src/taumir/ir.tr"
    long long mx = 0LL;
#line 645 "src/taumir/ir.tr"
    long long vi = 0LL;
#line 646 "src/taumir/ir.tr"
    while ((vi < ((EnumLayout*)List_ptr_get(self->enums, ei))->variants->len)) {
#line 647 "src/taumir/ir.tr"
        long long n = ((VariantLayout*)List_ptr_get(((EnumLayout*)List_ptr_get(self->enums, ei))->variants, vi))->fields->len;
#line 648 "src/taumir/ir.tr"
        if ((n > mx)) {
#line 648 "src/taumir/ir.tr"
            mx = n;
        }
#line 649 "src/taumir/ir.tr"
        vi = (vi + 1LL);
    }
#line 650 "src/taumir/ir.tr"
    return ((1LL + mx) * 8LL);
}

__attribute__((hot)) long long LModule_enum_variant_index(LModule* self, TrStr ename, TrStr vname) {
#line 653 "src/taumir/ir.tr"
    long long ei = LModule_enum_index(self, ename);
#line 654 "src/taumir/ir.tr"
    if ((ei < 0LL)) {
#line 654 "src/taumir/ir.tr"
        return (-1LL);
    }
#line 655 "src/taumir/ir.tr"
    return EnumLayout_variant_index(((EnumLayout*)List_ptr_get(self->enums, ei)), vname);
}

__attribute__((hot)) void LModule_add_iface(LModule* self, TrStr name) {
#line 659 "src/taumir/ir.tr"
    List_TrStr_append(self->ifaces, name);
}

__attribute__((hot)) bool LModule_is_iface(LModule* self, TrStr name) {
#line 662 "src/taumir/ir.tr"
    if ((((unsigned long long)(((char*)(_tr_strz(name))))) == ((unsigned long long)(0LL)))) {
#line 662 "src/taumir/ir.tr"
        return false;
    }
#line 663 "src/taumir/ir.tr"
    long long i = 0LL;
#line 664 "src/taumir/ir.tr"
    while ((i < self->ifaces->len)) {
#line 665 "src/taumir/ir.tr"
        if (({ TrStr _cmpa_t11762 = (List_TrStr_get(self->ifaces, i)); TrStr _cmpb_t11763 = (name); _Bool _cmpr_t11764 = _tr_str_eqv(_cmpa_t11762, _cmpb_t11763); _tr_str_release(_cmpa_t11762); _cmpr_t11764; })) {
#line 665 "src/taumir/ir.tr"
            return true;
        }
#line 666 "src/taumir/ir.tr"
        i = (i + 1LL);
    }
#line 667 "src/taumir/ir.tr"
    return false;
}

__attribute__((hot)) LInst* box_linst(LInst i) {
#line 60 "src/taumir/ir.tr"
    /* unsafe block */
#line 61 "src/taumir/ir.tr"
    LInst* p = ((LInst*)_tr_c_calloc((size_t)(1LL), sizeof(LInst)));
#line 62 "src/taumir/ir.tr"
    (*p = i);
#line 63 "src/taumir/ir.tr"
    return p;
}

__attribute__((hot)) bool _ir_bytes_eq(TrStr a, TrStr b, long long n) {
#line 68 "src/taumir/ir.tr"
    char* pa = ((char*)(_tr_strz(a)));
#line 69 "src/taumir/ir.tr"
    char* pb = ((char*)(_tr_strz(b)));
#line 70 "src/taumir/ir.tr"
    long long i = 0LL;
#line 71 "src/taumir/ir.tr"
    while ((i < n)) {
#line 72 "src/taumir/ir.tr"
        if (({ __auto_type _ord_t11765 = ((*_TR_PTR_OFF(pa, i))); __auto_type _wr = ((_ord_t11765 != (*_TR_PTR_OFF(pb, i)))); _wr; })) {
#line 72 "src/taumir/ir.tr"
            return false;
        }
#line 73 "src/taumir/ir.tr"
        i = (i + 1LL);
    }
#line 74 "src/taumir/ir.tr"
    return true;
}

