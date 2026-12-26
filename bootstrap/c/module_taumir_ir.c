#include "tauraro_types.h"

bool _ir_bytes_eq(TrStr a, TrStr b, long long n);

__attribute__((malloc,returns_nonnull,hot)) LBlock* LBlock_init(long long id) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 83 "src/taumir/ir.tr"
    LBlock* b = ((LBlock*)_tr_obj_alloc(sizeof(LBlock)));
#line 84 "src/taumir/ir.tr"
    b->id = id;
#line 85 "src/taumir/ir.tr"
    { void* _cfn_t18155 = (void*)((void*)List_ptr_new()); void* _cfo_t18155 = (void*)(b->insts); b->insts = (List_ptr*)_cfn_t18155; _tr_ar_coll(_cfo_t18155, ({ static const _TrDropDesc _tdd_t18154 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t18154; })); }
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
    TrStr _sfo_t18156 = f->name;
    f->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t18156);
#line 125 "src/taumir/ir.tr"
    f->is_main = false;
#line 126 "src/taumir/ir.tr"
    { void* _cfn_t18159 = (void*)((void*)List_ptr_new()); void* _cfo_t18159 = (void*)(f->blocks); f->blocks = (List_ptr*)_cfn_t18159; _tr_ar_coll(_cfo_t18159, ({ static const _TrDropDesc _tdd_t18157 = {_TR_DK_OBJ, 0, _trdrop_LBlock}; static const _TrDropDesc _tdd_t18158 = {_TR_DK_LIST_PTR, &_tdd_t18157, 0}; &_tdd_t18158; })); }
#line 127 "src/taumir/ir.tr"
    f->cur = (-1LL);
#line 128 "src/taumir/ir.tr"
    f->n_vregs = 0LL;
#line 129 "src/taumir/ir.tr"
    { void* _cfn_t18161 = (void*)((void*)List_i64_new()); void* _cfo_t18161 = (void*)(f->vreg_types); f->vreg_types = (List_i64*)_cfn_t18161; _tr_ar_coll(_cfo_t18161, ({ static const _TrDropDesc _tdd_t18160 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t18160; })); }
#line 130 "src/taumir/ir.tr"
    { void* _cfn_t18163 = (void*)((void*)List_TrStr_new()); void* _cfo_t18163 = (void*)(f->vars); f->vars = (List_TrStr*)_cfn_t18163; _tr_ar_coll(_cfo_t18163, ({ static const _TrDropDesc _tdd_t18162 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t18162; })); }
#line 131 "src/taumir/ir.tr"
    { void* _cfn_t18165 = (void*)((void*)List_i64_new()); void* _cfo_t18165 = (void*)(f->var_types); f->var_types = (List_i64*)_cfn_t18165; _tr_ar_coll(_cfo_t18165, ({ static const _TrDropDesc _tdd_t18164 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t18164; })); }
#line 132 "src/taumir/ir.tr"
    { void* _cfn_t18167 = (void*)((void*)List_TrStr_new()); void* _cfo_t18167 = (void*)(f->var_cls); f->var_cls = (List_TrStr*)_cfn_t18167; _tr_ar_coll(_cfo_t18167, ({ static const _TrDropDesc _tdd_t18166 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t18166; })); }
#line 133 "src/taumir/ir.tr"
    { void* _cfn_t18169 = (void*)((void*)List_i64_new()); void* _cfo_t18169 = (void*)(f->var_arr); f->var_arr = (List_i64*)_cfn_t18169; _tr_ar_coll(_cfo_t18169, ({ static const _TrDropDesc _tdd_t18168 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t18168; })); }
#line 134 "src/taumir/ir.tr"
    { void* _cfn_t18171 = (void*)((void*)List_TrStr_new()); void* _cfo_t18171 = (void*)(f->params); f->params = (List_TrStr*)_cfn_t18171; _tr_ar_coll(_cfo_t18171, ({ static const _TrDropDesc _tdd_t18170 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t18170; })); }
#line 135 "src/taumir/ir.tr"
    f->tmp_ctr = 0LL;
#line 136 "src/taumir/ir.tr"
    { void* _cfn_t18173 = (void*)((void*)List_i64_new()); void* _cfo_t18173 = (void*)(f->loop_cont); f->loop_cont = (List_i64*)_cfn_t18173; _tr_ar_coll(_cfo_t18173, ({ static const _TrDropDesc _tdd_t18172 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t18172; })); }
#line 137 "src/taumir/ir.tr"
    { void* _cfn_t18175 = (void*)((void*)List_i64_new()); void* _cfo_t18175 = (void*)(f->loop_brk); f->loop_brk = (List_i64*)_cfn_t18175; _tr_ar_coll(_cfo_t18175, ({ static const _TrDropDesc _tdd_t18174 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t18174; })); }
#line 138 "src/taumir/ir.tr"
    { void* _cfn_t18177 = (void*)((void*)List_i64_new()); void* _cfo_t18177 = (void*)(f->fresh_strs); f->fresh_strs = (List_i64*)_cfn_t18177; _tr_ar_coll(_cfo_t18177, ({ static const _TrDropDesc _tdd_t18176 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t18176; })); }
#line 139 "src/taumir/ir.tr"
    { void* _cfn_t18179 = (void*)((void*)List_i64_new()); void* _cfo_t18179 = (void*)(f->fresh_objs); f->fresh_objs = (List_i64*)_cfn_t18179; _tr_ar_coll(_cfo_t18179, ({ static const _TrDropDesc _tdd_t18178 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t18178; })); }
#line 140 "src/taumir/ir.tr"
    { void* _cfn_t18181 = (void*)((void*)List_TrStr_new()); void* _cfo_t18181 = (void*)(f->captures); f->captures = (List_TrStr*)_cfn_t18181; _tr_ar_coll(_cfo_t18181, ({ static const _TrDropDesc _tdd_t18180 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t18180; })); }
#line 141 "src/taumir/ir.tr"
    { void* _cfn_t18183 = (void*)((void*)List_i64_new()); void* _cfo_t18183 = (void*)(f->cap_tags); f->cap_tags = (List_i64*)_cfn_t18183; _tr_ar_coll(_cfo_t18183, ({ static const _TrDropDesc _tdd_t18182 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t18182; })); }
#line 142 "src/taumir/ir.tr"
    { void* _cfn_t18185 = (void*)((void*)List_i64_new()); void* _cfo_t18185 = (void*)(f->var_xret); f->var_xret = (List_i64*)_cfn_t18185; _tr_ar_coll(_cfo_t18185, ({ static const _TrDropDesc _tdd_t18184 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t18184; })); }
#line 143 "src/taumir/ir.tr"
    { void* _cfn_t18187 = (void*)((void*)List_i64_new()); void* _cfo_t18187 = (void*)(f->vreg_xret); f->vreg_xret = (List_i64*)_cfn_t18187; _tr_ar_coll(_cfo_t18187, ({ static const _TrDropDesc _tdd_t18186 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t18186; })); }
#line 144 "src/taumir/ir.tr"
    { void* _cfn_t18189 = (void*)((void*)List_i64_new()); void* _cfo_t18189 = (void*)(f->try_blks); f->try_blks = (List_i64*)_cfn_t18189; _tr_ar_coll(_cfo_t18189, ({ static const _TrDropDesc _tdd_t18188 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t18188; })); }
#line 145 "src/taumir/ir.tr"
    { void* _cfn_t18191 = (void*)((void*)List_TrStr_new()); void* _cfo_t18191 = (void*)(f->try_msgs); f->try_msgs = (List_TrStr*)_cfn_t18191; _tr_ar_coll(_cfo_t18191, ({ static const _TrDropDesc _tdd_t18190 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t18190; })); }
#line 146 "src/taumir/ir.tr"
    { void* _cfn_t18193 = (void*)((void*)List_ptr_new()); void* _cfo_t18193 = (void*)(f->defers); f->defers = (List_ptr*)_cfn_t18193; _tr_ar_coll(_cfo_t18193, ({ static const _TrDropDesc _tdd_t18192 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t18192; })); }
#line 147 "src/taumir/ir.tr"
    { void* _cfn_t18195 = (void*)((void*)List_TrStr_new()); void* _cfo_t18195 = (void*)(f->mutex_unlocks); f->mutex_unlocks = (List_TrStr*)_cfn_t18195; _tr_ar_coll(_cfo_t18195, ({ static const _TrDropDesc _tdd_t18194 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t18194; })); }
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
    ({ LBlock* _ord_t18196 = (LBlock_init(id)); List_ptr_append(self->blocks, _tr_obj_retain(_ord_t18196)); _tr_obj_release(_ord_t18196, _trdrop_LBlock); });
#line 167 "src/taumir/ir.tr"
    return id;
}

__attribute__((hot)) void LFunc_set_cur(LFunc* self, long long id) {
#line 170 "src/taumir/ir.tr"
    self->cur = id;
}

__attribute__((hot)) void LFunc_emit(LFunc* self, LInst i) {
#line 173 "src/taumir/ir.tr"
    ({ __auto_type _ord_t18197 = (box_linst(i)); List_ptr_append(((LBlock*)List_ptr_get(self->blocks, self->cur))->insts, _ord_t18197); });
}

__attribute__((hot)) void LFunc_set_term(LFunc* self, LTerm t) {
#line 179 "src/taumir/ir.tr"
    LBlock* b = ((LBlock*)List_ptr_get(self->blocks, self->cur));
#line 180 "src/taumir/ir.tr"
    __auto_type _t18198 = b->term;
    if (_t18198.tag == LTerm_TUnset) {
        b->term = t;
    } else if (1) {
        __auto_type _ = _t18198;
        /* pass */
    }
}

__attribute__((hot)) bool LFunc_cur_terminated(LFunc* self) {
#line 185 "src/taumir/ir.tr"
    __auto_type _t18199 = ((LBlock*)List_ptr_get(self->blocks, self->cur))->term;
    if (_t18199.tag == LTerm_TUnset) {
        return false;
    } else if (1) {
        __auto_type _ = _t18199;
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
        if (({ TrStr _cmpa_t18200 = (List_TrStr_get(self->vars, i)); TrStr _cmpb_t18201 = (name); _Bool _cmpr_t18202 = _tr_str_eqv(_cmpa_t18200, _cmpb_t18201); _tr_str_release(_cmpa_t18200); _cmpr_t18202; })) {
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
        if (({ TrStr _cmpa_t18203 = (List_TrStr_get(self->vars, i)); TrStr _cmpb_t18204 = (name); _Bool _cmpr_t18205 = _tr_str_eqv(_cmpa_t18203, _cmpb_t18204); _tr_str_release(_cmpa_t18203); _cmpr_t18205; })) {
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
        if (({ TrStr _cmpa_t18206 = (List_TrStr_get(self->captures, i)); TrStr _cmpb_t18207 = (name); _Bool _cmpr_t18208 = _tr_str_eqv(_cmpa_t18206, _cmpb_t18207); _tr_str_release(_cmpa_t18206); _cmpr_t18208; })) {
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
    TrStr _sfo_t18209 = c->name;
    c->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t18209);
#line 291 "src/taumir/ir.tr"
    TrStr _sfo_t18210 = c->base;
    c->base = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t18210);
#line 292 "src/taumir/ir.tr"
    { void* _cfn_t18212 = (void*)((void*)List_TrStr_new()); void* _cfo_t18212 = (void*)(c->fields); c->fields = (List_TrStr*)_cfn_t18212; _tr_ar_coll(_cfo_t18212, ({ static const _TrDropDesc _tdd_t18211 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t18211; })); }
#line 293 "src/taumir/ir.tr"
    { void* _cfn_t18214 = (void*)((void*)List_i64_new()); void* _cfo_t18214 = (void*)(c->ftags); c->ftags = (List_i64*)_cfn_t18214; _tr_ar_coll(_cfo_t18214, ({ static const _TrDropDesc _tdd_t18213 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t18213; })); }
#line 294 "src/taumir/ir.tr"
    { void* _cfn_t18216 = (void*)((void*)List_TrStr_new()); void* _cfo_t18216 = (void*)(c->fcls); c->fcls = (List_TrStr*)_cfn_t18216; _tr_ar_coll(_cfo_t18216, ({ static const _TrDropDesc _tdd_t18215 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t18215; })); }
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
        if (({ TrStr _cmpa_t18217 = (List_TrStr_get(self->fields, i)); TrStr _cmpb_t18218 = (fname); _Bool _cmpr_t18219 = _tr_str_eqv(_cmpa_t18217, _cmpb_t18218); _tr_str_release(_cmpa_t18217); _cmpr_t18219; })) {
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
    TrStr _sfo_t18220 = v->name;
    v->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t18220);
#line 317 "src/taumir/ir.tr"
    { void* _cfn_t18222 = (void*)((void*)List_TrStr_new()); void* _cfo_t18222 = (void*)(v->fields); v->fields = (List_TrStr*)_cfn_t18222; _tr_ar_coll(_cfo_t18222, ({ static const _TrDropDesc _tdd_t18221 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t18221; })); }
#line 318 "src/taumir/ir.tr"
    { void* _cfn_t18224 = (void*)((void*)List_i64_new()); void* _cfo_t18224 = (void*)(v->ftags); v->ftags = (List_i64*)_cfn_t18224; _tr_ar_coll(_cfo_t18224, ({ static const _TrDropDesc _tdd_t18223 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t18223; })); }
#line 319 "src/taumir/ir.tr"
    { void* _cfn_t18226 = (void*)((void*)List_TrStr_new()); void* _cfo_t18226 = (void*)(v->fcls); v->fcls = (List_TrStr*)_cfn_t18226; _tr_ar_coll(_cfo_t18226, ({ static const _TrDropDesc _tdd_t18225 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t18225; })); }
#line 320 "src/taumir/ir.tr"
    return v;
}

__attribute__((malloc,returns_nonnull,hot)) EnumLayout* EnumLayout_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 329 "src/taumir/ir.tr"
    EnumLayout* e = ((EnumLayout*)_tr_obj_alloc(sizeof(EnumLayout)));
#line 330 "src/taumir/ir.tr"
    TrStr _sfo_t18227 = e->name;
    e->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t18227);
#line 331 "src/taumir/ir.tr"
    { void* _cfn_t18230 = (void*)((void*)List_ptr_new()); void* _cfo_t18230 = (void*)(e->variants); e->variants = (List_ptr*)_cfn_t18230; _tr_ar_coll(_cfo_t18230, ({ static const _TrDropDesc _tdd_t18228 = {_TR_DK_OBJ, 0, _trdrop_VariantLayout}; static const _TrDropDesc _tdd_t18229 = {_TR_DK_LIST_PTR, &_tdd_t18228, 0}; &_tdd_t18229; })); }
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
    { void* _cfn_t18233 = (void*)((void*)List_ptr_new()); void* _cfo_t18233 = (void*)(m->funcs); m->funcs = (List_ptr*)_cfn_t18233; _tr_ar_coll(_cfo_t18233, ({ static const _TrDropDesc _tdd_t18231 = {_TR_DK_OBJ, 0, _trdrop_LFunc}; static const _TrDropDesc _tdd_t18232 = {_TR_DK_LIST_PTR, &_tdd_t18231, 0}; &_tdd_t18232; })); }
#line 381 "src/taumir/ir.tr"
    { void* _cfn_t18236 = (void*)((void*)List_ptr_new()); void* _cfo_t18236 = (void*)(m->classes); m->classes = (List_ptr*)_cfn_t18236; _tr_ar_coll(_cfo_t18236, ({ static const _TrDropDesc _tdd_t18234 = {_TR_DK_OBJ, 0, _trdrop_ClassLayout}; static const _TrDropDesc _tdd_t18235 = {_TR_DK_LIST_PTR, &_tdd_t18234, 0}; &_tdd_t18235; })); }
#line 382 "src/taumir/ir.tr"
    { void* _cfn_t18239 = (void*)((void*)List_ptr_new()); void* _cfo_t18239 = (void*)(m->enums); m->enums = (List_ptr*)_cfn_t18239; _tr_ar_coll(_cfo_t18239, ({ static const _TrDropDesc _tdd_t18237 = {_TR_DK_OBJ, 0, _trdrop_EnumLayout}; static const _TrDropDesc _tdd_t18238 = {_TR_DK_LIST_PTR, &_tdd_t18237, 0}; &_tdd_t18238; })); }
#line 383 "src/taumir/ir.tr"
    { void* _cfn_t18241 = (void*)((void*)List_TrStr_new()); void* _cfo_t18241 = (void*)(m->ifaces); m->ifaces = (List_TrStr*)_cfn_t18241; _tr_ar_coll(_cfo_t18241, ({ static const _TrDropDesc _tdd_t18240 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t18240; })); }
#line 384 "src/taumir/ir.tr"
    { void* _cfn_t18243 = (void*)((void*)List_TrStr_new()); void* _cfo_t18243 = (void*)(m->externs); m->externs = (List_TrStr*)_cfn_t18243; _tr_ar_coll(_cfo_t18243, ({ static const _TrDropDesc _tdd_t18242 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t18242; })); }
#line 385 "src/taumir/ir.tr"
    { void* _cfn_t18245 = (void*)((void*)List_TrStr_new()); void* _cfo_t18245 = (void*)(m->fn_names); m->fn_names = (List_TrStr*)_cfn_t18245; _tr_ar_coll(_cfo_t18245, ({ static const _TrDropDesc _tdd_t18244 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t18244; })); }
#line 386 "src/taumir/ir.tr"
    { void* _cfn_t18247 = (void*)((void*)List_i64_new()); void* _cfo_t18247 = (void*)(m->fn_ret); m->fn_ret = (List_i64*)_cfn_t18247; _tr_ar_coll(_cfo_t18247, ({ static const _TrDropDesc _tdd_t18246 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t18246; })); }
#line 387 "src/taumir/ir.tr"
    { void* _cfn_t18249 = (void*)((void*)List_TrStr_new()); void* _cfo_t18249 = (void*)(m->strings); m->strings = (List_TrStr*)_cfn_t18249; _tr_ar_coll(_cfo_t18249, ({ static const _TrDropDesc _tdd_t18248 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t18248; })); }
#line 388 "src/taumir/ir.tr"
    { void* _cfn_t18251 = (void*)((void*)List_i64_new()); void* _cfo_t18251 = (void*)(m->string_lens); m->string_lens = (List_i64*)_cfn_t18251; _tr_ar_coll(_cfo_t18251, ({ static const _TrDropDesc _tdd_t18250 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t18250; })); }
#line 389 "src/taumir/ir.tr"
    { void* _cfn_t18253 = (void*)((void*)List_TrStr_new()); void* _cfo_t18253 = (void*)(m->globals); m->globals = (List_TrStr*)_cfn_t18253; _tr_ar_coll(_cfo_t18253, ({ static const _TrDropDesc _tdd_t18252 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t18252; })); }
#line 390 "src/taumir/ir.tr"
    { void* _cfn_t18255 = (void*)((void*)List_i64_new()); void* _cfo_t18255 = (void*)(m->global_types); m->global_types = (List_i64*)_cfn_t18255; _tr_ar_coll(_cfo_t18255, ({ static const _TrDropDesc _tdd_t18254 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t18254; })); }
#line 391 "src/taumir/ir.tr"
    { void* _cfn_t18257 = (void*)((void*)List_i64_new()); void* _cfo_t18257 = (void*)(m->global_arr); m->global_arr = (List_i64*)_cfn_t18257; _tr_ar_coll(_cfo_t18257, ({ static const _TrDropDesc _tdd_t18256 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t18256; })); }
#line 392 "src/taumir/ir.tr"
    { void* _cfn_t18259 = (void*)((void*)List_ptr_new()); void* _cfo_t18259 = (void*)(m->global_inits); m->global_inits = (List_ptr*)_cfn_t18259; _tr_ar_coll(_cfo_t18259, ({ static const _TrDropDesc _tdd_t18258 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t18258; })); }
#line 393 "src/taumir/ir.tr"
    m->ok = true;
#line 394 "src/taumir/ir.tr"
    TrStr _sfo_t18260 = m->fail_note;
    m->fail_note = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t18260);
#line 395 "src/taumir/ir.tr"
    { void* _cfn_t18262 = (void*)((void*)List_TrStr_new()); void* _cfo_t18262 = (void*)(m->unavail_names); m->unavail_names = (List_TrStr*)_cfn_t18262; _tr_ar_coll(_cfo_t18262, ({ static const _TrDropDesc _tdd_t18261 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t18261; })); }
#line 396 "src/taumir/ir.tr"
    { void* _cfn_t18264 = (void*)((void*)List_TrStr_new()); void* _cfo_t18264 = (void*)(m->unavail_notes); m->unavail_notes = (List_TrStr*)_cfn_t18264; _tr_ar_coll(_cfo_t18264, ({ static const _TrDropDesc _tdd_t18263 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t18263; })); }
#line 397 "src/taumir/ir.tr"
    { void* _cfn_t18266 = (void*)((void*)List_TrStr_new()); void* _cfo_t18266 = (void*)(m->subst_names); m->subst_names = (List_TrStr*)_cfn_t18266; _tr_ar_coll(_cfo_t18266, ({ static const _TrDropDesc _tdd_t18265 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t18265; })); }
#line 398 "src/taumir/ir.tr"
    { void* _cfn_t18268 = (void*)((void*)List_ptr_new()); void* _cfo_t18268 = (void*)(m->subst_tys); m->subst_tys = (List_ptr*)_cfn_t18268; _tr_ar_coll(_cfo_t18268, ({ static const _TrDropDesc _tdd_t18267 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t18267; })); }
#line 399 "src/taumir/ir.tr"
    { void* _cfn_t18270 = (void*)((void*)List_TrStr_new()); void* _cfo_t18270 = (void*)(m->extfn_names); m->extfn_names = (List_TrStr*)_cfn_t18270; _tr_ar_coll(_cfo_t18270, ({ static const _TrDropDesc _tdd_t18269 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t18269; })); }
#line 400 "src/taumir/ir.tr"
    { void* _cfn_t18272 = (void*)((void*)List_i64_new()); void* _cfo_t18272 = (void*)(m->extfn_ret); m->extfn_ret = (List_i64*)_cfn_t18272; _tr_ar_coll(_cfo_t18272, ({ static const _TrDropDesc _tdd_t18271 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t18271; })); }
#line 401 "src/taumir/ir.tr"
    { void* _cfn_t18274 = (void*)((void*)List_TrStr_new()); void* _cfo_t18274 = (void*)(m->fn_owned_names); m->fn_owned_names = (List_TrStr*)_cfn_t18274; _tr_ar_coll(_cfo_t18274, ({ static const _TrDropDesc _tdd_t18273 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t18273; })); }
#line 402 "src/taumir/ir.tr"
    { void* _cfn_t18276 = (void*)((void*)List_TrStr_new()); void* _cfo_t18276 = (void*)(m->overloaded_sigs); m->overloaded_sigs = (List_TrStr*)_cfn_t18276; _tr_ar_coll(_cfo_t18276, ({ static const _TrDropDesc _tdd_t18275 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t18275; })); }
#line 403 "src/taumir/ir.tr"
    m->target_llvm = false;
#line 404 "src/taumir/ir.tr"
    m->no_heap = false;
#line 405 "src/taumir/ir.tr"
    return m;
}

__attribute__((hot)) void LModule_mark_overloaded(LModule* self, TrStr cls, TrStr method) {
#line 411 "src/taumir/ir.tr"
    TrStr key = ({ TrStr _tr_cl = (_tr_strx_concatv((cls), (_tr_str_lit_len("_", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (method)); _tr_str_release(_tr_cl); _tr_cres; });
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
    TrStr key = ({ TrStr _tr_cl = (_tr_strx_concatv((cls), (_tr_str_lit_len("_", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (method)); _tr_str_release(_tr_cl); _tr_cres; });
#line 417 "src/taumir/ir.tr"
    long long i = 0LL;
#line 418 "src/taumir/ir.tr"
    while ((i < self->overloaded_sigs->len)) {
#line 419 "src/taumir/ir.tr"
        if (({ TrStr _cmpa_t18277 = (List_TrStr_get(self->overloaded_sigs, i)); TrStr _cmpb_t18278 = (key); _Bool _cmpr_t18279 = _tr_str_eqv(_cmpa_t18277, _cmpb_t18278); _tr_str_release(_cmpa_t18277); _cmpr_t18279; })) {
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
            TrStr mm = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((cur), (_tr_str_lit_len("_", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (method)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("_", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(argc)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("arg", 3LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 433 "src/taumir/ir.tr"
            if (LModule_is_user_fn(self, mm)) {
#line 433 "src/taumir/ir.tr"
                TrStr _trret2827 = _tr_str_retain(mm);
                _tr_str_release(cur);
                _tr_str_release(mm);
                return _trret2827;
            }
            _tr_str_release(mm);
        }
#line 434 "src/taumir/ir.tr"
        TrStr mangled = ({ TrStr _tr_cl = (_tr_strx_concatv((cur), (_tr_str_lit_len("_", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (method)); _tr_str_release(_tr_cl); _tr_cres; });
#line 435 "src/taumir/ir.tr"
        if (LModule_is_user_fn(self, mangled)) {
#line 435 "src/taumir/ir.tr"
            TrStr _trret2828 = _tr_str_retain(mangled);
            _tr_str_release(cur);
            _tr_str_release(mangled);
            return _trret2828;
        }
#line 436 "src/taumir/ir.tr"
        TrStr _strtmp_t18280 = _tr_str_retain(((ClassLayout*)List_ptr_get(self->classes, ci))->base);
        _tr_str_release(cur);
        cur = _strtmp_t18280;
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
        if (({ TrStr _cmpa_t18281 = (List_TrStr_get(self->globals, i)); TrStr _cmpb_t18282 = (name); _Bool _cmpr_t18283 = _tr_str_eqv(_cmpa_t18281, _cmpb_t18282); _tr_str_release(_cmpa_t18281); _cmpr_t18283; })) {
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
        if (({ TrStr _cmpa_t18284 = (List_TrStr_get(self->globals, i)); TrStr _cmpb_t18285 = (name); _Bool _cmpr_t18286 = _tr_str_eqv(_cmpa_t18284, _cmpb_t18285); _tr_str_release(_cmpa_t18284); _cmpr_t18286; })) {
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
        if (({ TrStr _cmpa_t18287 = (List_TrStr_get(self->fn_names, i)); TrStr _cmpb_t18288 = (name); _Bool _cmpr_t18289 = _tr_str_eqv(_cmpa_t18287, _cmpb_t18288); _tr_str_release(_cmpa_t18287); _cmpr_t18289; })) {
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
        if (((List_i64_get(self->string_lens, i) == blen) && ({ TrStr _at_t18290 = (List_TrStr_get(self->strings, i)); __auto_type _wr = (_ir_bytes_eq(_at_t18290, s, blen)); _tr_str_release(_at_t18290); _wr; }))) {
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
        if (({ TrStr _cmpa_t18291 = (List_TrStr_get(self->externs, i)); TrStr _cmpb_t18292 = (name); _Bool _cmpr_t18293 = _tr_str_eqv(_cmpa_t18291, _cmpb_t18292); _tr_str_release(_cmpa_t18291); _cmpr_t18293; })) {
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
        if (({ TrStr _cmpa_t18294 = (List_TrStr_get(self->fn_names, i)); TrStr _cmpb_t18295 = (name); _Bool _cmpr_t18296 = _tr_str_eqv(_cmpa_t18294, _cmpb_t18295); _tr_str_release(_cmpa_t18294); _cmpr_t18296; })) {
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
        if (({ TrStr _cmpa_t18297 = (List_TrStr_get(self->extfn_names, i)); TrStr _cmpb_t18298 = (name); _Bool _cmpr_t18299 = _tr_str_eqv(_cmpa_t18297, _cmpb_t18298); _tr_str_release(_cmpa_t18297); _cmpr_t18299; })) {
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
        if (({ TrStr _cmpa_t18300 = (List_TrStr_get(self->extfn_names, i)); TrStr _cmpb_t18301 = (name); _Bool _cmpr_t18302 = _tr_str_eqv(_cmpa_t18300, _cmpb_t18301); _tr_str_release(_cmpa_t18300); _cmpr_t18302; })) {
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
        if (({ TrStr _cmpa_t18303 = (List_TrStr_get(self->fn_owned_names, i)); TrStr _cmpb_t18304 = (name); _Bool _cmpr_t18305 = _tr_str_eqv(_cmpa_t18303, _cmpb_t18304); _tr_str_release(_cmpa_t18303); _cmpr_t18305; })) {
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
        if (({ TrStr _cmpa_t18306 = (List_TrStr_get(self->fn_owned_names, i)); TrStr _cmpb_t18307 = (name); _Bool _cmpr_t18308 = _tr_str_eqv(_cmpa_t18306, _cmpb_t18307); _tr_str_release(_cmpa_t18306); _cmpr_t18308; })) {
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
        if (({ TrStr _cmpa_t18309 = (List_TrStr_get(self->unavail_names, i)); TrStr _cmpb_t18310 = (name); _Bool _cmpr_t18311 = _tr_str_eqv(_cmpa_t18309, _cmpb_t18310); _tr_str_release(_cmpa_t18309); _cmpr_t18311; })) {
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
        TrStr mangled = ({ TrStr _tr_cl = (_tr_strx_concatv((cur), (_tr_str_lit_len("_", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (method)); _tr_str_release(_tr_cl); _tr_cres; });
#line 611 "src/taumir/ir.tr"
        if (LModule_is_user_fn(self, mangled)) {
#line 611 "src/taumir/ir.tr"
            TrStr _trret2829 = _tr_str_retain(mangled);
            _tr_str_release(cur);
            _tr_str_release(mangled);
            return _trret2829;
        }
#line 612 "src/taumir/ir.tr"
        TrStr _strtmp_t18312 = _tr_str_retain(((ClassLayout*)List_ptr_get(self->classes, ci))->base);
        _tr_str_release(cur);
        cur = _strtmp_t18312;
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
        if (({ TrStr _cmpa_t18313 = (List_TrStr_get(self->ifaces, i)); TrStr _cmpb_t18314 = (name); _Bool _cmpr_t18315 = _tr_str_eqv(_cmpa_t18313, _cmpb_t18314); _tr_str_release(_cmpa_t18313); _cmpr_t18315; })) {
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
    { /* unsafe block */
#line 61 "src/taumir/ir.tr"
        LInst* p = ((LInst*)_tr_c_calloc((size_t)(1LL), sizeof(LInst)));
#line 62 "src/taumir/ir.tr"
        (_TR_PTR_DEREF(p) = i);
#line 63 "src/taumir/ir.tr"
        return p;
    }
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
        if (({ __auto_type _ord_t18316 = (_TR_PTR_DEREF(_TR_PTR_OFF(pa, i))); __auto_type _wr = ((_ord_t18316 != _TR_PTR_DEREF(_TR_PTR_OFF(pb, i)))); _wr; })) {
#line 72 "src/taumir/ir.tr"
            return false;
        }
#line 73 "src/taumir/ir.tr"
        i = (i + 1LL);
    }
#line 74 "src/taumir/ir.tr"
    return true;
}

