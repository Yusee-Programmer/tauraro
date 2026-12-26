#include "tauraro_types.h"

bool _ir_bytes_eq(TrStr a, TrStr b, long long n);

__attribute__((malloc,returns_nonnull,hot)) LBlock* LBlock_init(long long id) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 83 "src/taumir/ir.tr"
    LBlock* b = ((LBlock*)_tr_obj_alloc(sizeof(LBlock)));
#line 84 "src/taumir/ir.tr"
    b->id = id;
#line 85 "src/taumir/ir.tr"
    { void* _cfn_t17719 = (void*)((void*)List_ptr_new()); void* _cfo_t17719 = (void*)(b->insts); b->insts = (List_ptr*)_cfn_t17719; _tr_ar_coll(_cfo_t17719, ({ static const _TrDropDesc _tdd_t17718 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t17718; })); }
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
    TrStr _sfo_t17720 = f->name;
    f->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t17720);
#line 125 "src/taumir/ir.tr"
    f->is_main = false;
#line 126 "src/taumir/ir.tr"
    { void* _cfn_t17723 = (void*)((void*)List_ptr_new()); void* _cfo_t17723 = (void*)(f->blocks); f->blocks = (List_ptr*)_cfn_t17723; _tr_ar_coll(_cfo_t17723, ({ static const _TrDropDesc _tdd_t17721 = {_TR_DK_OBJ, 0, _trdrop_LBlock}; static const _TrDropDesc _tdd_t17722 = {_TR_DK_LIST_PTR, &_tdd_t17721, 0}; &_tdd_t17722; })); }
#line 127 "src/taumir/ir.tr"
    f->cur = (-1LL);
#line 128 "src/taumir/ir.tr"
    f->n_vregs = 0LL;
#line 129 "src/taumir/ir.tr"
    { void* _cfn_t17725 = (void*)((void*)List_i64_new()); void* _cfo_t17725 = (void*)(f->vreg_types); f->vreg_types = (List_i64*)_cfn_t17725; _tr_ar_coll(_cfo_t17725, ({ static const _TrDropDesc _tdd_t17724 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t17724; })); }
#line 130 "src/taumir/ir.tr"
    { void* _cfn_t17727 = (void*)((void*)List_TrStr_new()); void* _cfo_t17727 = (void*)(f->vars); f->vars = (List_TrStr*)_cfn_t17727; _tr_ar_coll(_cfo_t17727, ({ static const _TrDropDesc _tdd_t17726 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t17726; })); }
#line 131 "src/taumir/ir.tr"
    { void* _cfn_t17729 = (void*)((void*)List_i64_new()); void* _cfo_t17729 = (void*)(f->var_types); f->var_types = (List_i64*)_cfn_t17729; _tr_ar_coll(_cfo_t17729, ({ static const _TrDropDesc _tdd_t17728 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t17728; })); }
#line 132 "src/taumir/ir.tr"
    { void* _cfn_t17731 = (void*)((void*)List_TrStr_new()); void* _cfo_t17731 = (void*)(f->var_cls); f->var_cls = (List_TrStr*)_cfn_t17731; _tr_ar_coll(_cfo_t17731, ({ static const _TrDropDesc _tdd_t17730 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t17730; })); }
#line 133 "src/taumir/ir.tr"
    { void* _cfn_t17733 = (void*)((void*)List_i64_new()); void* _cfo_t17733 = (void*)(f->var_arr); f->var_arr = (List_i64*)_cfn_t17733; _tr_ar_coll(_cfo_t17733, ({ static const _TrDropDesc _tdd_t17732 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t17732; })); }
#line 134 "src/taumir/ir.tr"
    { void* _cfn_t17735 = (void*)((void*)List_TrStr_new()); void* _cfo_t17735 = (void*)(f->params); f->params = (List_TrStr*)_cfn_t17735; _tr_ar_coll(_cfo_t17735, ({ static const _TrDropDesc _tdd_t17734 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t17734; })); }
#line 135 "src/taumir/ir.tr"
    f->tmp_ctr = 0LL;
#line 136 "src/taumir/ir.tr"
    { void* _cfn_t17737 = (void*)((void*)List_i64_new()); void* _cfo_t17737 = (void*)(f->loop_cont); f->loop_cont = (List_i64*)_cfn_t17737; _tr_ar_coll(_cfo_t17737, ({ static const _TrDropDesc _tdd_t17736 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t17736; })); }
#line 137 "src/taumir/ir.tr"
    { void* _cfn_t17739 = (void*)((void*)List_i64_new()); void* _cfo_t17739 = (void*)(f->loop_brk); f->loop_brk = (List_i64*)_cfn_t17739; _tr_ar_coll(_cfo_t17739, ({ static const _TrDropDesc _tdd_t17738 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t17738; })); }
#line 138 "src/taumir/ir.tr"
    { void* _cfn_t17741 = (void*)((void*)List_i64_new()); void* _cfo_t17741 = (void*)(f->fresh_strs); f->fresh_strs = (List_i64*)_cfn_t17741; _tr_ar_coll(_cfo_t17741, ({ static const _TrDropDesc _tdd_t17740 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t17740; })); }
#line 139 "src/taumir/ir.tr"
    { void* _cfn_t17743 = (void*)((void*)List_i64_new()); void* _cfo_t17743 = (void*)(f->fresh_objs); f->fresh_objs = (List_i64*)_cfn_t17743; _tr_ar_coll(_cfo_t17743, ({ static const _TrDropDesc _tdd_t17742 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t17742; })); }
#line 140 "src/taumir/ir.tr"
    { void* _cfn_t17745 = (void*)((void*)List_TrStr_new()); void* _cfo_t17745 = (void*)(f->captures); f->captures = (List_TrStr*)_cfn_t17745; _tr_ar_coll(_cfo_t17745, ({ static const _TrDropDesc _tdd_t17744 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t17744; })); }
#line 141 "src/taumir/ir.tr"
    { void* _cfn_t17747 = (void*)((void*)List_i64_new()); void* _cfo_t17747 = (void*)(f->cap_tags); f->cap_tags = (List_i64*)_cfn_t17747; _tr_ar_coll(_cfo_t17747, ({ static const _TrDropDesc _tdd_t17746 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t17746; })); }
#line 142 "src/taumir/ir.tr"
    { void* _cfn_t17749 = (void*)((void*)List_i64_new()); void* _cfo_t17749 = (void*)(f->var_xret); f->var_xret = (List_i64*)_cfn_t17749; _tr_ar_coll(_cfo_t17749, ({ static const _TrDropDesc _tdd_t17748 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t17748; })); }
#line 143 "src/taumir/ir.tr"
    { void* _cfn_t17751 = (void*)((void*)List_i64_new()); void* _cfo_t17751 = (void*)(f->vreg_xret); f->vreg_xret = (List_i64*)_cfn_t17751; _tr_ar_coll(_cfo_t17751, ({ static const _TrDropDesc _tdd_t17750 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t17750; })); }
#line 144 "src/taumir/ir.tr"
    { void* _cfn_t17753 = (void*)((void*)List_i64_new()); void* _cfo_t17753 = (void*)(f->try_blks); f->try_blks = (List_i64*)_cfn_t17753; _tr_ar_coll(_cfo_t17753, ({ static const _TrDropDesc _tdd_t17752 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t17752; })); }
#line 145 "src/taumir/ir.tr"
    { void* _cfn_t17755 = (void*)((void*)List_TrStr_new()); void* _cfo_t17755 = (void*)(f->try_msgs); f->try_msgs = (List_TrStr*)_cfn_t17755; _tr_ar_coll(_cfo_t17755, ({ static const _TrDropDesc _tdd_t17754 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t17754; })); }
#line 146 "src/taumir/ir.tr"
    { void* _cfn_t17757 = (void*)((void*)List_ptr_new()); void* _cfo_t17757 = (void*)(f->defers); f->defers = (List_ptr*)_cfn_t17757; _tr_ar_coll(_cfo_t17757, ({ static const _TrDropDesc _tdd_t17756 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t17756; })); }
#line 147 "src/taumir/ir.tr"
    { void* _cfn_t17759 = (void*)((void*)List_TrStr_new()); void* _cfo_t17759 = (void*)(f->mutex_unlocks); f->mutex_unlocks = (List_TrStr*)_cfn_t17759; _tr_ar_coll(_cfo_t17759, ({ static const _TrDropDesc _tdd_t17758 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t17758; })); }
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
    ({ LBlock* _ord_t17760 = (LBlock_init(id)); List_ptr_append(self->blocks, _tr_obj_retain(_ord_t17760)); _tr_obj_release(_ord_t17760, _trdrop_LBlock); });
#line 167 "src/taumir/ir.tr"
    return id;
}

__attribute__((hot)) void LFunc_set_cur(LFunc* self, long long id) {
#line 170 "src/taumir/ir.tr"
    self->cur = id;
}

__attribute__((hot)) void LFunc_emit(LFunc* self, LInst i) {
#line 173 "src/taumir/ir.tr"
    ({ __auto_type _ord_t17761 = (box_linst(i)); List_ptr_append(((LBlock*)List_ptr_get(self->blocks, self->cur))->insts, _ord_t17761); });
}

__attribute__((hot)) void LFunc_set_term(LFunc* self, LTerm t) {
#line 179 "src/taumir/ir.tr"
    LBlock* b = ((LBlock*)List_ptr_get(self->blocks, self->cur));
#line 180 "src/taumir/ir.tr"
    __auto_type _t17762 = b->term;
    if (_t17762.tag == LTerm_TUnset) {
        b->term = t;
    } else if (1) {
        __auto_type _ = _t17762;
        /* pass */
    }
}

__attribute__((hot)) bool LFunc_cur_terminated(LFunc* self) {
#line 185 "src/taumir/ir.tr"
    __auto_type _t17763 = ((LBlock*)List_ptr_get(self->blocks, self->cur))->term;
    if (_t17763.tag == LTerm_TUnset) {
        return false;
    } else if (1) {
        __auto_type _ = _t17763;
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
        if (({ TrStr _cmpa_t17764 = (List_TrStr_get(self->vars, i)); TrStr _cmpb_t17765 = (name); _Bool _cmpr_t17766 = _tr_str_eqv(_cmpa_t17764, _cmpb_t17765); _tr_str_release(_cmpa_t17764); _cmpr_t17766; })) {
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
        if (({ TrStr _cmpa_t17767 = (List_TrStr_get(self->vars, i)); TrStr _cmpb_t17768 = (name); _Bool _cmpr_t17769 = _tr_str_eqv(_cmpa_t17767, _cmpb_t17768); _tr_str_release(_cmpa_t17767); _cmpr_t17769; })) {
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
        if (({ TrStr _cmpa_t17770 = (List_TrStr_get(self->captures, i)); TrStr _cmpb_t17771 = (name); _Bool _cmpr_t17772 = _tr_str_eqv(_cmpa_t17770, _cmpb_t17771); _tr_str_release(_cmpa_t17770); _cmpr_t17772; })) {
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
    TrStr _sfo_t17773 = c->name;
    c->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t17773);
#line 291 "src/taumir/ir.tr"
    TrStr _sfo_t17774 = c->base;
    c->base = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t17774);
#line 292 "src/taumir/ir.tr"
    { void* _cfn_t17776 = (void*)((void*)List_TrStr_new()); void* _cfo_t17776 = (void*)(c->fields); c->fields = (List_TrStr*)_cfn_t17776; _tr_ar_coll(_cfo_t17776, ({ static const _TrDropDesc _tdd_t17775 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t17775; })); }
#line 293 "src/taumir/ir.tr"
    { void* _cfn_t17778 = (void*)((void*)List_i64_new()); void* _cfo_t17778 = (void*)(c->ftags); c->ftags = (List_i64*)_cfn_t17778; _tr_ar_coll(_cfo_t17778, ({ static const _TrDropDesc _tdd_t17777 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t17777; })); }
#line 294 "src/taumir/ir.tr"
    { void* _cfn_t17780 = (void*)((void*)List_TrStr_new()); void* _cfo_t17780 = (void*)(c->fcls); c->fcls = (List_TrStr*)_cfn_t17780; _tr_ar_coll(_cfo_t17780, ({ static const _TrDropDesc _tdd_t17779 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t17779; })); }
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
        if (({ TrStr _cmpa_t17781 = (List_TrStr_get(self->fields, i)); TrStr _cmpb_t17782 = (fname); _Bool _cmpr_t17783 = _tr_str_eqv(_cmpa_t17781, _cmpb_t17782); _tr_str_release(_cmpa_t17781); _cmpr_t17783; })) {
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
    TrStr _sfo_t17784 = v->name;
    v->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t17784);
#line 317 "src/taumir/ir.tr"
    { void* _cfn_t17786 = (void*)((void*)List_TrStr_new()); void* _cfo_t17786 = (void*)(v->fields); v->fields = (List_TrStr*)_cfn_t17786; _tr_ar_coll(_cfo_t17786, ({ static const _TrDropDesc _tdd_t17785 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t17785; })); }
#line 318 "src/taumir/ir.tr"
    { void* _cfn_t17788 = (void*)((void*)List_i64_new()); void* _cfo_t17788 = (void*)(v->ftags); v->ftags = (List_i64*)_cfn_t17788; _tr_ar_coll(_cfo_t17788, ({ static const _TrDropDesc _tdd_t17787 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t17787; })); }
#line 319 "src/taumir/ir.tr"
    { void* _cfn_t17790 = (void*)((void*)List_TrStr_new()); void* _cfo_t17790 = (void*)(v->fcls); v->fcls = (List_TrStr*)_cfn_t17790; _tr_ar_coll(_cfo_t17790, ({ static const _TrDropDesc _tdd_t17789 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t17789; })); }
#line 320 "src/taumir/ir.tr"
    return v;
}

__attribute__((malloc,returns_nonnull,hot)) EnumLayout* EnumLayout_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 329 "src/taumir/ir.tr"
    EnumLayout* e = ((EnumLayout*)_tr_obj_alloc(sizeof(EnumLayout)));
#line 330 "src/taumir/ir.tr"
    TrStr _sfo_t17791 = e->name;
    e->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t17791);
#line 331 "src/taumir/ir.tr"
    { void* _cfn_t17794 = (void*)((void*)List_ptr_new()); void* _cfo_t17794 = (void*)(e->variants); e->variants = (List_ptr*)_cfn_t17794; _tr_ar_coll(_cfo_t17794, ({ static const _TrDropDesc _tdd_t17792 = {_TR_DK_OBJ, 0, _trdrop_VariantLayout}; static const _TrDropDesc _tdd_t17793 = {_TR_DK_LIST_PTR, &_tdd_t17792, 0}; &_tdd_t17793; })); }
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
    { void* _cfn_t17797 = (void*)((void*)List_ptr_new()); void* _cfo_t17797 = (void*)(m->funcs); m->funcs = (List_ptr*)_cfn_t17797; _tr_ar_coll(_cfo_t17797, ({ static const _TrDropDesc _tdd_t17795 = {_TR_DK_OBJ, 0, _trdrop_LFunc}; static const _TrDropDesc _tdd_t17796 = {_TR_DK_LIST_PTR, &_tdd_t17795, 0}; &_tdd_t17796; })); }
#line 381 "src/taumir/ir.tr"
    { void* _cfn_t17800 = (void*)((void*)List_ptr_new()); void* _cfo_t17800 = (void*)(m->classes); m->classes = (List_ptr*)_cfn_t17800; _tr_ar_coll(_cfo_t17800, ({ static const _TrDropDesc _tdd_t17798 = {_TR_DK_OBJ, 0, _trdrop_ClassLayout}; static const _TrDropDesc _tdd_t17799 = {_TR_DK_LIST_PTR, &_tdd_t17798, 0}; &_tdd_t17799; })); }
#line 382 "src/taumir/ir.tr"
    { void* _cfn_t17803 = (void*)((void*)List_ptr_new()); void* _cfo_t17803 = (void*)(m->enums); m->enums = (List_ptr*)_cfn_t17803; _tr_ar_coll(_cfo_t17803, ({ static const _TrDropDesc _tdd_t17801 = {_TR_DK_OBJ, 0, _trdrop_EnumLayout}; static const _TrDropDesc _tdd_t17802 = {_TR_DK_LIST_PTR, &_tdd_t17801, 0}; &_tdd_t17802; })); }
#line 383 "src/taumir/ir.tr"
    { void* _cfn_t17805 = (void*)((void*)List_TrStr_new()); void* _cfo_t17805 = (void*)(m->ifaces); m->ifaces = (List_TrStr*)_cfn_t17805; _tr_ar_coll(_cfo_t17805, ({ static const _TrDropDesc _tdd_t17804 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t17804; })); }
#line 384 "src/taumir/ir.tr"
    { void* _cfn_t17807 = (void*)((void*)List_TrStr_new()); void* _cfo_t17807 = (void*)(m->externs); m->externs = (List_TrStr*)_cfn_t17807; _tr_ar_coll(_cfo_t17807, ({ static const _TrDropDesc _tdd_t17806 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t17806; })); }
#line 385 "src/taumir/ir.tr"
    { void* _cfn_t17809 = (void*)((void*)List_TrStr_new()); void* _cfo_t17809 = (void*)(m->fn_names); m->fn_names = (List_TrStr*)_cfn_t17809; _tr_ar_coll(_cfo_t17809, ({ static const _TrDropDesc _tdd_t17808 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t17808; })); }
#line 386 "src/taumir/ir.tr"
    { void* _cfn_t17811 = (void*)((void*)List_i64_new()); void* _cfo_t17811 = (void*)(m->fn_ret); m->fn_ret = (List_i64*)_cfn_t17811; _tr_ar_coll(_cfo_t17811, ({ static const _TrDropDesc _tdd_t17810 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t17810; })); }
#line 387 "src/taumir/ir.tr"
    { void* _cfn_t17813 = (void*)((void*)List_TrStr_new()); void* _cfo_t17813 = (void*)(m->strings); m->strings = (List_TrStr*)_cfn_t17813; _tr_ar_coll(_cfo_t17813, ({ static const _TrDropDesc _tdd_t17812 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t17812; })); }
#line 388 "src/taumir/ir.tr"
    { void* _cfn_t17815 = (void*)((void*)List_i64_new()); void* _cfo_t17815 = (void*)(m->string_lens); m->string_lens = (List_i64*)_cfn_t17815; _tr_ar_coll(_cfo_t17815, ({ static const _TrDropDesc _tdd_t17814 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t17814; })); }
#line 389 "src/taumir/ir.tr"
    { void* _cfn_t17817 = (void*)((void*)List_TrStr_new()); void* _cfo_t17817 = (void*)(m->globals); m->globals = (List_TrStr*)_cfn_t17817; _tr_ar_coll(_cfo_t17817, ({ static const _TrDropDesc _tdd_t17816 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t17816; })); }
#line 390 "src/taumir/ir.tr"
    { void* _cfn_t17819 = (void*)((void*)List_i64_new()); void* _cfo_t17819 = (void*)(m->global_types); m->global_types = (List_i64*)_cfn_t17819; _tr_ar_coll(_cfo_t17819, ({ static const _TrDropDesc _tdd_t17818 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t17818; })); }
#line 391 "src/taumir/ir.tr"
    { void* _cfn_t17821 = (void*)((void*)List_i64_new()); void* _cfo_t17821 = (void*)(m->global_arr); m->global_arr = (List_i64*)_cfn_t17821; _tr_ar_coll(_cfo_t17821, ({ static const _TrDropDesc _tdd_t17820 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t17820; })); }
#line 392 "src/taumir/ir.tr"
    { void* _cfn_t17823 = (void*)((void*)List_ptr_new()); void* _cfo_t17823 = (void*)(m->global_inits); m->global_inits = (List_ptr*)_cfn_t17823; _tr_ar_coll(_cfo_t17823, ({ static const _TrDropDesc _tdd_t17822 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t17822; })); }
#line 393 "src/taumir/ir.tr"
    m->ok = true;
#line 394 "src/taumir/ir.tr"
    TrStr _sfo_t17824 = m->fail_note;
    m->fail_note = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t17824);
#line 395 "src/taumir/ir.tr"
    { void* _cfn_t17826 = (void*)((void*)List_TrStr_new()); void* _cfo_t17826 = (void*)(m->unavail_names); m->unavail_names = (List_TrStr*)_cfn_t17826; _tr_ar_coll(_cfo_t17826, ({ static const _TrDropDesc _tdd_t17825 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t17825; })); }
#line 396 "src/taumir/ir.tr"
    { void* _cfn_t17828 = (void*)((void*)List_TrStr_new()); void* _cfo_t17828 = (void*)(m->unavail_notes); m->unavail_notes = (List_TrStr*)_cfn_t17828; _tr_ar_coll(_cfo_t17828, ({ static const _TrDropDesc _tdd_t17827 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t17827; })); }
#line 397 "src/taumir/ir.tr"
    { void* _cfn_t17830 = (void*)((void*)List_TrStr_new()); void* _cfo_t17830 = (void*)(m->subst_names); m->subst_names = (List_TrStr*)_cfn_t17830; _tr_ar_coll(_cfo_t17830, ({ static const _TrDropDesc _tdd_t17829 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t17829; })); }
#line 398 "src/taumir/ir.tr"
    { void* _cfn_t17832 = (void*)((void*)List_ptr_new()); void* _cfo_t17832 = (void*)(m->subst_tys); m->subst_tys = (List_ptr*)_cfn_t17832; _tr_ar_coll(_cfo_t17832, ({ static const _TrDropDesc _tdd_t17831 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t17831; })); }
#line 399 "src/taumir/ir.tr"
    { void* _cfn_t17834 = (void*)((void*)List_TrStr_new()); void* _cfo_t17834 = (void*)(m->extfn_names); m->extfn_names = (List_TrStr*)_cfn_t17834; _tr_ar_coll(_cfo_t17834, ({ static const _TrDropDesc _tdd_t17833 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t17833; })); }
#line 400 "src/taumir/ir.tr"
    { void* _cfn_t17836 = (void*)((void*)List_i64_new()); void* _cfo_t17836 = (void*)(m->extfn_ret); m->extfn_ret = (List_i64*)_cfn_t17836; _tr_ar_coll(_cfo_t17836, ({ static const _TrDropDesc _tdd_t17835 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t17835; })); }
#line 401 "src/taumir/ir.tr"
    { void* _cfn_t17838 = (void*)((void*)List_TrStr_new()); void* _cfo_t17838 = (void*)(m->fn_owned_names); m->fn_owned_names = (List_TrStr*)_cfn_t17838; _tr_ar_coll(_cfo_t17838, ({ static const _TrDropDesc _tdd_t17837 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t17837; })); }
#line 402 "src/taumir/ir.tr"
    { void* _cfn_t17840 = (void*)((void*)List_TrStr_new()); void* _cfo_t17840 = (void*)(m->overloaded_sigs); m->overloaded_sigs = (List_TrStr*)_cfn_t17840; _tr_ar_coll(_cfo_t17840, ({ static const _TrDropDesc _tdd_t17839 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t17839; })); }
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
        if (({ TrStr _cmpa_t17841 = (List_TrStr_get(self->overloaded_sigs, i)); TrStr _cmpb_t17842 = (key); _Bool _cmpr_t17843 = _tr_str_eqv(_cmpa_t17841, _cmpb_t17842); _tr_str_release(_cmpa_t17841); _cmpr_t17843; })) {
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
                TrStr _trret2769 = _tr_str_retain(mm);
                _tr_str_release(cur);
                _tr_str_release(mm);
                return _trret2769;
            }
            _tr_str_release(mm);
        }
#line 434 "src/taumir/ir.tr"
        TrStr mangled = ({ TrStr _tr_cl = (_tr_strx_concatv((cur), (_tr_str_lit_len("_", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (method)); _tr_str_release(_tr_cl); _tr_cres; });
#line 435 "src/taumir/ir.tr"
        if (LModule_is_user_fn(self, mangled)) {
#line 435 "src/taumir/ir.tr"
            TrStr _trret2770 = _tr_str_retain(mangled);
            _tr_str_release(cur);
            _tr_str_release(mangled);
            return _trret2770;
        }
#line 436 "src/taumir/ir.tr"
        TrStr _strtmp_t17844 = _tr_str_retain(((ClassLayout*)List_ptr_get(self->classes, ci))->base);
        _tr_str_release(cur);
        cur = _strtmp_t17844;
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
        if (({ TrStr _cmpa_t17845 = (List_TrStr_get(self->globals, i)); TrStr _cmpb_t17846 = (name); _Bool _cmpr_t17847 = _tr_str_eqv(_cmpa_t17845, _cmpb_t17846); _tr_str_release(_cmpa_t17845); _cmpr_t17847; })) {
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
        if (({ TrStr _cmpa_t17848 = (List_TrStr_get(self->globals, i)); TrStr _cmpb_t17849 = (name); _Bool _cmpr_t17850 = _tr_str_eqv(_cmpa_t17848, _cmpb_t17849); _tr_str_release(_cmpa_t17848); _cmpr_t17850; })) {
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
        if (({ TrStr _cmpa_t17851 = (List_TrStr_get(self->fn_names, i)); TrStr _cmpb_t17852 = (name); _Bool _cmpr_t17853 = _tr_str_eqv(_cmpa_t17851, _cmpb_t17852); _tr_str_release(_cmpa_t17851); _cmpr_t17853; })) {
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
        if (((List_i64_get(self->string_lens, i) == blen) && ({ TrStr _at_t17854 = (List_TrStr_get(self->strings, i)); __auto_type _wr = (_ir_bytes_eq(_at_t17854, s, blen)); _tr_str_release(_at_t17854); _wr; }))) {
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
        if (({ TrStr _cmpa_t17855 = (List_TrStr_get(self->externs, i)); TrStr _cmpb_t17856 = (name); _Bool _cmpr_t17857 = _tr_str_eqv(_cmpa_t17855, _cmpb_t17856); _tr_str_release(_cmpa_t17855); _cmpr_t17857; })) {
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
        if (({ TrStr _cmpa_t17858 = (List_TrStr_get(self->fn_names, i)); TrStr _cmpb_t17859 = (name); _Bool _cmpr_t17860 = _tr_str_eqv(_cmpa_t17858, _cmpb_t17859); _tr_str_release(_cmpa_t17858); _cmpr_t17860; })) {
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
        if (({ TrStr _cmpa_t17861 = (List_TrStr_get(self->extfn_names, i)); TrStr _cmpb_t17862 = (name); _Bool _cmpr_t17863 = _tr_str_eqv(_cmpa_t17861, _cmpb_t17862); _tr_str_release(_cmpa_t17861); _cmpr_t17863; })) {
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
        if (({ TrStr _cmpa_t17864 = (List_TrStr_get(self->extfn_names, i)); TrStr _cmpb_t17865 = (name); _Bool _cmpr_t17866 = _tr_str_eqv(_cmpa_t17864, _cmpb_t17865); _tr_str_release(_cmpa_t17864); _cmpr_t17866; })) {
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
        if (({ TrStr _cmpa_t17867 = (List_TrStr_get(self->fn_owned_names, i)); TrStr _cmpb_t17868 = (name); _Bool _cmpr_t17869 = _tr_str_eqv(_cmpa_t17867, _cmpb_t17868); _tr_str_release(_cmpa_t17867); _cmpr_t17869; })) {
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
        if (({ TrStr _cmpa_t17870 = (List_TrStr_get(self->fn_owned_names, i)); TrStr _cmpb_t17871 = (name); _Bool _cmpr_t17872 = _tr_str_eqv(_cmpa_t17870, _cmpb_t17871); _tr_str_release(_cmpa_t17870); _cmpr_t17872; })) {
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
        if (({ TrStr _cmpa_t17873 = (List_TrStr_get(self->unavail_names, i)); TrStr _cmpb_t17874 = (name); _Bool _cmpr_t17875 = _tr_str_eqv(_cmpa_t17873, _cmpb_t17874); _tr_str_release(_cmpa_t17873); _cmpr_t17875; })) {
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
            TrStr _trret2771 = _tr_str_retain(mangled);
            _tr_str_release(cur);
            _tr_str_release(mangled);
            return _trret2771;
        }
#line 612 "src/taumir/ir.tr"
        TrStr _strtmp_t17876 = _tr_str_retain(((ClassLayout*)List_ptr_get(self->classes, ci))->base);
        _tr_str_release(cur);
        cur = _strtmp_t17876;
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
        if (({ TrStr _cmpa_t17877 = (List_TrStr_get(self->ifaces, i)); TrStr _cmpb_t17878 = (name); _Bool _cmpr_t17879 = _tr_str_eqv(_cmpa_t17877, _cmpb_t17878); _tr_str_release(_cmpa_t17877); _cmpr_t17879; })) {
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
        if (({ __auto_type _ord_t17880 = (_TR_PTR_DEREF(_TR_PTR_OFF(pa, i))); __auto_type _wr = ((_ord_t17880 != _TR_PTR_DEREF(_TR_PTR_OFF(pb, i)))); _wr; })) {
#line 72 "src/taumir/ir.tr"
            return false;
        }
#line 73 "src/taumir/ir.tr"
        i = (i + 1LL);
    }
#line 74 "src/taumir/ir.tr"
    return true;
}

