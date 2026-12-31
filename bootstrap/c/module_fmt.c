#include "tauraro_types.h"


__attribute__((malloc,returns_nonnull,hot)) Formatter* Formatter_init(List_i64* c_lines, List_TrStr* c_texts, List_bool* c_trailing) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 51 "src/fmt.tr"
    Formatter* f = ((Formatter*)_tr_obj_alloc(sizeof(Formatter)));
#line 52 "src/fmt.tr"
    f->out = StringBuilder_init(4096LL);
#line 53 "src/fmt.tr"
    f->indent = 0LL;
#line 54 "src/fmt.tr"
    { void* _cfn_t9617 = (void*)(((List_i64*)_tr_coll_retain(c_lines))); void* _cfo_t9617 = (void*)(f->c_lines); f->c_lines = (List_i64*)_cfn_t9617; _tr_ar_coll(_cfo_t9617, ({ static const _TrDropDesc _tdd_t9616 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t9616; })); }
#line 55 "src/fmt.tr"
    { void* _cfn_t9619 = (void*)(((List_TrStr*)_tr_coll_retain(c_texts))); void* _cfo_t9619 = (void*)(f->c_texts); f->c_texts = (List_TrStr*)_cfn_t9619; _tr_ar_coll(_cfo_t9619, ({ static const _TrDropDesc _tdd_t9618 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t9618; })); }
#line 56 "src/fmt.tr"
    { void* _cfn_t9621 = (void*)(((List_bool*)_tr_coll_retain(c_trailing))); void* _cfo_t9621 = (void*)(f->c_trailing); f->c_trailing = (List_bool*)_cfn_t9621; _tr_ar_coll(_cfo_t9621, ({ static const _TrDropDesc _tdd_t9620 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t9620; })); }
#line 57 "src/fmt.tr"
    f->ci = 0LL;
#line 58 "src/fmt.tr"
    f->unsupported = false;
#line 59 "src/fmt.tr"
    f->in_fstring = false;
#line 60 "src/fmt.tr"
    { void* _cfn_t9623 = (void*)((void*)List_i64_new()); void* _cfo_t9623 = (void*)(f->decl_lines); f->decl_lines = (List_i64*)_cfn_t9623; _tr_ar_coll(_cfo_t9623, ({ static const _TrDropDesc _tdd_t9622 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t9622; })); }
#line 61 "src/fmt.tr"
    return f;
}

__attribute__((hot)) TrStr Formatter_pad(Formatter* self) {
#line 65 "src/fmt.tr"
    StringBuilder* sb = StringBuilder_init(((self->indent * 4LL) + 1LL));
#line 66 "src/fmt.tr"
    long long i = 0LL;
#line 67 "src/fmt.tr"
    while ((i < (self->indent * 4LL))) {
#line 68 "src/fmt.tr"
        StringBuilder_append_char(sb, 32LL);
#line 69 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 70 "src/fmt.tr"
    return ({ StringObj* _uf_t9624 = (StringBuilder_to_string(sb)); __auto_type _wr = (StringObj_as_str(_uf_t9624)); { if (_uf_t9624) { if (_uf_t9624->data) _tr_free(_uf_t9624->data); _tr_free(_uf_t9624); } } _wr; });
}

__attribute__((hot)) void Formatter_line(Formatter* self, TrStr text) {
#line 73 "src/fmt.tr"
    ({ TrStr _ord_t9625 = (Formatter_pad(self)); StringBuilder_append(self->out, _ord_t9625); _tr_str_release(_ord_t9625); });
#line 74 "src/fmt.tr"
    StringBuilder_append(self->out, text);
#line 75 "src/fmt.tr"
    StringBuilder_append(self->out, _tr_str_lit_len("\n", 1LL));
}

__attribute__((hot)) void Formatter_flush_standalone_before(Formatter* self, long long line_no) {
#line 81 "src/fmt.tr"
    while ((self->ci < self->c_lines->len)) {
#line 82 "src/fmt.tr"
        if ((List_i64_get(self->c_lines, self->ci) >= line_no)) {
#line 82 "src/fmt.tr"
            break;
        }
#line 83 "src/fmt.tr"
        if (List_bool_get(self->c_trailing, self->ci)) {
#line 87 "src/fmt.tr"
            ({ TrStr _ord_t9626 = (Formatter_pad(self)); StringBuilder_append(self->out, _ord_t9626); _tr_str_release(_ord_t9626); });
#line 88 "src/fmt.tr"
            StringBuilder_append(self->out, _tr_str_lit_len("#", 1LL));
#line 89 "src/fmt.tr"
            ({ TrStr _ord_t9627 = (List_TrStr_get(self->c_texts, self->ci)); StringBuilder_append(self->out, _ord_t9627); _tr_str_release(_ord_t9627); });
#line 90 "src/fmt.tr"
            StringBuilder_append(self->out, _tr_str_lit_len("\n", 1LL));
        } else {
#line 92 "src/fmt.tr"
            TrStr txt = List_TrStr_get(self->c_texts, self->ci);
#line 93 "src/fmt.tr"
            if ((_tr_str_lenv((txt)) == 0LL)) {
#line 94 "src/fmt.tr"
                StringBuilder_append(self->out, _tr_str_lit_len("#\n", 2LL));
            } else {
#line 96 "src/fmt.tr"
                ({ TrStr _ord_t9628 = (Formatter_pad(self)); StringBuilder_append(self->out, _ord_t9628); _tr_str_release(_ord_t9628); });
#line 97 "src/fmt.tr"
                StringBuilder_append(self->out, _tr_str_lit_len("#", 1LL));
#line 98 "src/fmt.tr"
                StringBuilder_append(self->out, txt);
#line 99 "src/fmt.tr"
                StringBuilder_append(self->out, _tr_str_lit_len("\n", 1LL));
            }
            _tr_str_release(txt);
        }
#line 100 "src/fmt.tr"
        self->ci = (self->ci + 1LL);
    }
}

__attribute__((hot)) TrStr Formatter_trailing_for(Formatter* self, long long line_no) {
#line 105 "src/fmt.tr"
    if ((self->ci < self->c_lines->len)) {
#line 106 "src/fmt.tr"
        if ((List_bool_get(self->c_trailing, self->ci) && (List_i64_get(self->c_lines, self->ci) == line_no))) {
#line 107 "src/fmt.tr"
            TrStr txt = List_TrStr_get(self->c_texts, self->ci);
#line 108 "src/fmt.tr"
            self->ci = (self->ci + 1LL);
#line 109 "src/fmt.tr"
            TrStr _trret1273 = _tr_strx_concatv((_tr_str_lit_len("  #", 3LL)), (txt));
            _tr_str_release(txt);
            return _trret1273;
        }
    }
#line 110 "src/fmt.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) void Formatter_flush_remaining(Formatter* self) {
#line 113 "src/fmt.tr"
    while ((self->ci < self->c_lines->len)) {
#line 114 "src/fmt.tr"
        TrStr txt = List_TrStr_get(self->c_texts, self->ci);
#line 115 "src/fmt.tr"
        if ((_tr_str_lenv((txt)) == 0LL)) {
#line 116 "src/fmt.tr"
            StringBuilder_append(self->out, _tr_str_lit_len("#\n", 2LL));
        } else {
#line 118 "src/fmt.tr"
            StringBuilder_append(self->out, _tr_str_lit_len("#", 1LL));
#line 119 "src/fmt.tr"
            StringBuilder_append(self->out, txt);
#line 120 "src/fmt.tr"
            StringBuilder_append(self->out, _tr_str_lit_len("\n", 1LL));
        }
#line 121 "src/fmt.tr"
        self->ci = (self->ci + 1LL);
        _tr_str_release(txt);
    }
}

__attribute__((hot)) TrStr Formatter_escape_str(Formatter* self, TrStr s) {
#line 125 "src/fmt.tr"
    StringBuilder* sb = StringBuilder_init((_tr_str_lenv((s)) + 2LL));
#line 126 "src/fmt.tr"
    char* p = ((char*)(_tr_strz(s)));
#line 127 "src/fmt.tr"
    long long i = 0LL;
#line 128 "src/fmt.tr"
    long long n = _tr_str_lenv((s));
#line 129 "src/fmt.tr"
    while ((i < n)) {
#line 130 "src/fmt.tr"
        long long c = 0LL;
#line 131 "src/fmt.tr"
        { /* unsafe block */
#line 131 "src/fmt.tr"
            c = ((long long)(_TR_PTR_DEREF(_TR_PTR_OFF(p, i))));
        }
#line 132 "src/fmt.tr"
        if ((c == 92LL)) {
#line 132 "src/fmt.tr"
            StringBuilder_append(sb, _tr_str_lit_len("\\\\", 2LL));
        } else if ((c == 34LL)) {
#line 133 "src/fmt.tr"
            StringBuilder_append(sb, _tr_str_lit_len("\\\"", 2LL));
        } else if ((c == 10LL)) {
#line 134 "src/fmt.tr"
            StringBuilder_append(sb, _tr_str_lit_len("\\n", 2LL));
        } else if ((c == 9LL)) {
#line 135 "src/fmt.tr"
            StringBuilder_append(sb, _tr_str_lit_len("\\t", 2LL));
        } else if ((c == 13LL)) {
#line 136 "src/fmt.tr"
            StringBuilder_append(sb, _tr_str_lit_len("\\r", 2LL));
        } else if ((((c >= 0LL) && (c < 32LL)) || (c == 127LL))) {
#line 137 "src/fmt.tr"
            ({ TrStr _sbt_t9629 = (fmt_hex_escape(c)); StringBuilder_append(sb, _sbt_t9629); _tr_str_release(_sbt_t9629); });
        } else {
#line 138 "src/fmt.tr"
            StringBuilder_append_char(sb, c);
        }
#line 139 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 140 "src/fmt.tr"
    return ({ StringObj* _uf_t9630 = (StringBuilder_to_string(sb)); __auto_type _wr = (StringObj_as_str(_uf_t9630)); { if (_uf_t9630) { if (_uf_t9630->data) _tr_free(_uf_t9630->data); _tr_free(_uf_t9630); } } _wr; });
}

__attribute__((hot)) TrStr Formatter_escape_char(Formatter* self, long long v) {
#line 145 "src/fmt.tr"
    if ((v == 0LL)) {
#line 145 "src/fmt.tr"
        return _tr_str_lit_len("\\0", 2LL);
    }
#line 146 "src/fmt.tr"
    if ((v == 92LL)) {
#line 146 "src/fmt.tr"
        return _tr_str_lit_len("\\\\", 2LL);
    }
#line 147 "src/fmt.tr"
    if ((v == 39LL)) {
#line 147 "src/fmt.tr"
        return _tr_str_lit_len("\\'", 2LL);
    }
#line 148 "src/fmt.tr"
    if ((v == 10LL)) {
#line 148 "src/fmt.tr"
        return _tr_str_lit_len("\\n", 2LL);
    }
#line 149 "src/fmt.tr"
    if ((v == 9LL)) {
#line 149 "src/fmt.tr"
        return _tr_str_lit_len("\\t", 2LL);
    }
#line 150 "src/fmt.tr"
    if ((v == 13LL)) {
#line 150 "src/fmt.tr"
        return _tr_str_lit_len("\\r", 2LL);
    }
#line 151 "src/fmt.tr"
    StringBuilder* sb = StringBuilder_init(2LL);
#line 152 "src/fmt.tr"
    StringBuilder_append_char(sb, v);
#line 153 "src/fmt.tr"
    return ({ StringObj* _uf_t9631 = (StringBuilder_to_string(sb)); __auto_type _wr = (StringObj_as_str(_uf_t9631)); { if (_uf_t9631) { if (_uf_t9631->data) _tr_free(_uf_t9631->data); _tr_free(_uf_t9631); } } _wr; });
}

__attribute__((hot)) TrStr Formatter_escape_str_sq(Formatter* self, TrStr s) {
#line 157 "src/fmt.tr"
    StringBuilder* sb = StringBuilder_init((_tr_str_lenv((s)) + 2LL));
#line 158 "src/fmt.tr"
    char* p = ((char*)(_tr_strz(s)));
#line 159 "src/fmt.tr"
    long long i = 0LL;
#line 160 "src/fmt.tr"
    long long n = _tr_str_lenv((s));
#line 161 "src/fmt.tr"
    while ((i < n)) {
#line 162 "src/fmt.tr"
        long long c = 0LL;
#line 163 "src/fmt.tr"
        { /* unsafe block */
#line 163 "src/fmt.tr"
            c = ((long long)(_TR_PTR_DEREF(_TR_PTR_OFF(p, i))));
        }
#line 164 "src/fmt.tr"
        if ((c == 92LL)) {
#line 164 "src/fmt.tr"
            StringBuilder_append(sb, _tr_str_lit_len("\\\\", 2LL));
        } else if ((c == 39LL)) {
#line 165 "src/fmt.tr"
            StringBuilder_append(sb, _tr_str_lit_len("\\'", 2LL));
        } else if ((c == 10LL)) {
#line 166 "src/fmt.tr"
            StringBuilder_append(sb, _tr_str_lit_len("\\n", 2LL));
        } else if ((c == 9LL)) {
#line 167 "src/fmt.tr"
            StringBuilder_append(sb, _tr_str_lit_len("\\t", 2LL));
        } else if ((c == 13LL)) {
#line 168 "src/fmt.tr"
            StringBuilder_append(sb, _tr_str_lit_len("\\r", 2LL));
        } else if ((((c >= 0LL) && (c < 32LL)) || (c == 127LL))) {
#line 169 "src/fmt.tr"
            ({ TrStr _sbt_t9632 = (fmt_hex_escape(c)); StringBuilder_append(sb, _sbt_t9632); _tr_str_release(_sbt_t9632); });
        } else {
#line 170 "src/fmt.tr"
            StringBuilder_append_char(sb, c);
        }
#line 171 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 172 "src/fmt.tr"
    return ({ StringObj* _uf_t9633 = (StringBuilder_to_string(sb)); __auto_type _wr = (StringObj_as_str(_uf_t9633)); { if (_uf_t9633) { if (_uf_t9633->data) _tr_free(_uf_t9633->data); _tr_free(_uf_t9633); } } _wr; });
}

__attribute__((hot)) TrStr Formatter_type_str(Formatter* self, AstType** t) {
#line 176 "src/fmt.tr"
    if ((((unsigned long long)(t)) == ((unsigned long long)(0LL)))) {
#line 176 "src/fmt.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 177 "src/fmt.tr"
    AstType* ty = _TR_PTR_DEREF(t);
#line 179 "src/fmt.tr"
    if ((_tr_str_eqv((ty->name), (_tr_str_lit_len("ref", 3LL))) && (ty->args->len == 1LL))) {
#line 180 "src/fmt.tr"
        TrStr _trret1274 = ({ TrStr _tr_cr = (Formatter_type_str(self, ((AstType**)List_ptr_get(ty->args, 0LL)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("ref ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        return _trret1274;
    }
#line 181 "src/fmt.tr"
    if ((_tr_str_eqv((ty->name), (_tr_str_lit_len("mut_ref", 7LL))) && (ty->args->len == 1LL))) {
#line 182 "src/fmt.tr"
        TrStr _trret1275 = ({ TrStr _tr_cr = (Formatter_type_str(self, ((AstType**)List_ptr_get(ty->args, 0LL)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("mut ref ", 8LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        return _trret1275;
    }
#line 183 "src/fmt.tr"
    if (_tr_str_eqv((ty->name), (_tr_str_lit_len("Tuple", 5LL)))) {
#line 184 "src/fmt.tr"
        TrStr ts = _tr_str_lit_len("(", 1LL);
#line 185 "src/fmt.tr"
        long long ti = 0LL;
#line 186 "src/fmt.tr"
        while ((ti < ty->args->len)) {
#line 187 "src/fmt.tr"
            if ((ti > 0LL)) {
#line 187 "src/fmt.tr"
                ({ TrStr _ap_t9634 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&ts, _ap_t9634); });
            }
#line 188 "src/fmt.tr"
            ({ TrStr _ap_t9635 = (Formatter_type_str(self, ((AstType**)List_ptr_get(ty->args, ti)))); _tr_str_append(&ts, _ap_t9635); _tr_str_release(_ap_t9635); });
#line 189 "src/fmt.tr"
            ti = (ti + 1LL);
        }
#line 190 "src/fmt.tr"
        TrStr _trret1276 = _tr_strx_concatv((ts), (_tr_str_lit_len(")", 1LL)));
        _tr_str_release(ts);
        return _trret1276;
    }
#line 191 "src/fmt.tr"
    if (_tr_str_eqv((ty->name), (_tr_str_lit_len("def", 3LL)))) {
#line 193 "src/fmt.tr"
        TrStr ds = _tr_str_lit_len("def(", 4LL);
#line 194 "src/fmt.tr"
        long long di = 0LL;
#line 195 "src/fmt.tr"
        while ((di < (ty->args->len - 1LL))) {
#line 196 "src/fmt.tr"
            if ((di > 0LL)) {
#line 196 "src/fmt.tr"
                ({ TrStr _ap_t9636 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&ds, _ap_t9636); });
            }
#line 197 "src/fmt.tr"
            ({ TrStr _ap_t9637 = (Formatter_type_str(self, ((AstType**)List_ptr_get(ty->args, di)))); _tr_str_append(&ds, _ap_t9637); _tr_str_release(_ap_t9637); });
#line 198 "src/fmt.tr"
            di = (di + 1LL);
        }
#line 199 "src/fmt.tr"
        ({ TrStr _ap_t9638 = (_tr_str_lit_len(")", 1LL)); _tr_str_append(&ds, _ap_t9638); });
#line 200 "src/fmt.tr"
        if ((ty->args->len > 0LL)) {
#line 201 "src/fmt.tr"
            TrStr rt = Formatter_type_str(self, ((AstType**)List_ptr_get(ty->args, (ty->args->len - 1LL))));
#line 202 "src/fmt.tr"
            if (((_tr_str_lenv((rt)) > 0LL) && (!_tr_str_eqv((rt), (_tr_str_lit_len("void", 4LL)))))) {
#line 202 "src/fmt.tr"
                ({ TrStr _ap_t9639 = (_tr_str_lit_len(" -> ", 4LL)); TrStr _ap_t9640 = (rt); _tr_str_append(&ds, _ap_t9639); _tr_str_append(&ds, _ap_t9640); });
            }
            _tr_str_release(rt);
        }
#line 203 "src/fmt.tr"
        TrStr _trret1277 = ds;
        /* pass */
        return _trret1277;
    }
#line 204 "src/fmt.tr"
    TrStr s = _tr_str_retain(ty->name);
#line 205 "src/fmt.tr"
    if ((ty->args->len > 0LL)) {
#line 206 "src/fmt.tr"
        TrStr _strtmp_t9642 = _tr_strx_concatv((s), (_tr_str_lit_len("[", 1LL)));
        _tr_str_release(s);
        s = _strtmp_t9642;
#line 207 "src/fmt.tr"
        long long i = 0LL;
#line 208 "src/fmt.tr"
        while ((i < ty->args->len)) {
#line 209 "src/fmt.tr"
            if ((i > 0LL)) {
#line 209 "src/fmt.tr"
                TrStr _strtmp_t9644 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
                _tr_str_release(s);
                s = _strtmp_t9644;
            }
#line 210 "src/fmt.tr"
            TrStr _strtmp_t9646 = ({ TrStr _tr_cr = (Formatter_type_str(self, ((AstType**)List_ptr_get(ty->args, i)))); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t9646;
#line 211 "src/fmt.tr"
            i = (i + 1LL);
        }
#line 212 "src/fmt.tr"
        TrStr _strtmp_t9648 = _tr_strx_concatv((s), (_tr_str_lit_len("]", 1LL)));
        _tr_str_release(s);
        s = _strtmp_t9648;
    }
#line 213 "src/fmt.tr"
    if ((_tr_str_lenv((ty->from_param)) > 0LL)) {
#line 214 "src/fmt.tr"
        TrStr _strtmp_t9651 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" from ", 6LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (ty->from_param)); _tr_str_release(_tr_cl); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t9651;
    }
#line 215 "src/fmt.tr"
    TrStr _trret1278 = s;
    /* pass */
    return _trret1278;
}

__attribute__((hot)) bool Formatter_needs_parens(Formatter* self, Expr* e) {
#line 221 "src/fmt.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 221 "src/fmt.tr"
        return false;
    }
#line 222 "src/fmt.tr"
    __auto_type _t9652 = _TR_PTR_DEREF(e);
    if (_t9652.tag == Expr_EBinOp) {
        return true;
    } else if (_t9652.tag == Expr_EUnaryOp) {
        return true;
    } else if (_t9652.tag == Expr_EIfElse) {
        return true;
    } else if (_t9652.tag == Expr_ETuple) {
        __auto_type _ = _t9652.data.ETuple.items;
        return true;
    } else if (_t9652.tag == Expr_ERange) {
        return true;
    } else if (_t9652.tag == Expr_ECast) {
        return true;
    } else if (1) {
        __auto_type _ = _t9652;
        return false;
    }
}

__attribute__((hot)) TrStr Formatter_operand_str(Formatter* self, Expr* e) {
#line 232 "src/fmt.tr"
    if (Formatter_needs_parens(self, e)) {
#line 233 "src/fmt.tr"
        return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_expr_str(self, e)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("(", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    }
#line 234 "src/fmt.tr"
    return Formatter_expr_str(self, e);
}

__attribute__((hot)) TrStr Formatter_args_str(Formatter* self, List_ptr* args) {
#line 237 "src/fmt.tr"
    TrStr s = _tr_str_lit_len("", 0LL);
#line 238 "src/fmt.tr"
    long long i = 0LL;
#line 239 "src/fmt.tr"
    while ((i < args->len)) {
#line 240 "src/fmt.tr"
        if ((i > 0LL)) {
#line 240 "src/fmt.tr"
            TrStr _strtmp_t9654 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
            _tr_str_release(s);
            s = _strtmp_t9654;
        }
#line 241 "src/fmt.tr"
        TrStr _strtmp_t9656 = ({ TrStr _tr_cr = (Formatter_expr_str(self, ((Expr*)List_ptr_get(args, i)))); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t9656;
#line 242 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 243 "src/fmt.tr"
    TrStr _trret1279 = s;
    /* pass */
    return _trret1279;
}

__attribute__((hot)) TrStr Formatter_expr_str(Formatter* self, Expr* e) {
#line 246 "src/fmt.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 246 "src/fmt.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 247 "src/fmt.tr"
    __auto_type _t9657 = _TR_PTR_DEREF(e);
    if (_t9657.tag == Expr_ELitInt) {
        __auto_type v = _t9657.data.ELitInt.val;
        return fmt_int_lit(v);
    } else if (_t9657.tag == Expr_ELitFloat) {
        __auto_type v = _t9657.data.ELitFloat.val;
        return _tr_str_wrap(_tr_float_to_str((double)(v)));
    } else if (_t9657.tag == Expr_ELitStr) {
        __auto_type v = _t9657.data.ELitStr.val;
#line 254 "src/fmt.tr"
        if (self->in_fstring) {
#line 255 "src/fmt.tr"
            TrStr _trret1280 = ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_escape_str_sq(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("'", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
            return _trret1280;
        }
#line 256 "src/fmt.tr"
        TrStr _trret1281 = ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_escape_str(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("\"", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("\"", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret1281;
    } else if (_t9657.tag == Expr_ELitBool) {
        __auto_type b = _t9657.data.ELitBool.val;
#line 258 "src/fmt.tr"
        if (b) {
#line 258 "src/fmt.tr"
            return _tr_str_lit_len("True", 4LL);
        }
#line 259 "src/fmt.tr"
        return _tr_str_lit_len("False", 5LL);
    } else if (_t9657.tag == Expr_ELitChar) {
        __auto_type v = _t9657.data.ELitChar.val;
        return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_escape_char(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("'", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t9657.tag == Expr_ELitBytes) {
        __auto_type v = _t9657.data.ELitBytes.val;
        TrStr _trret1282 = ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_escape_str(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("b\"", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("\"", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret1282;
    } else if (_t9657.tag == Expr_ERawStr) {
        __auto_type v = _t9657.data.ERawStr.val;
        TrStr _trret1283 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("r\"", 2LL)), (v))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("\"", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret1283;
    } else if (_t9657.tag == Expr_ELitNone) {
        return _tr_str_lit_len("None", 4LL);
    } else if (_t9657.tag == Expr_EIdent) {
        __auto_type nm = _t9657.data.EIdent.name;
        TrStr _trret1284 = _tr_str_retain(nm);
        return _trret1284;
    } else if (_t9657.tag == Expr_EBinOp) {
        __auto_type op = _t9657.data.EBinOp.op;
__auto_type l = _t9657.data.EBinOp.left;
__auto_type r = _t9657.data.EBinOp.right;
#line 266 "src/fmt.tr"
        TrStr _trret1285 = ({ __auto_type _ord_t9658 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (Formatter_operand_str(self, l)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (op)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t9658); TrStr _tr_cr = (Formatter_operand_str(self, r)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
        return _trret1285;
    } else if (_t9657.tag == Expr_EUnaryOp) {
        __auto_type op = _t9657.data.EUnaryOp.op;
__auto_type x = _t9657.data.EUnaryOp.expr;
#line 268 "src/fmt.tr"
        if (_tr_str_eqv((op), (_tr_str_lit_len("not", 3LL)))) {
#line 268 "src/fmt.tr"
            TrStr _trret1286 = ({ TrStr _tr_cr = (Formatter_operand_str(self, x)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("not ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
            return _trret1286;
        }
#line 269 "src/fmt.tr"
        TrStr _trret1287 = ({ TrStr _tr_cr = (Formatter_operand_str(self, x)); TrStr _tr_cres = _tr_strx_concatv((op), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        return _trret1287;
    } else if (_t9657.tag == Expr_ECall) {
        __auto_type callee = _t9657.data.ECall.callee;
__auto_type args = _t9657.data.ECall.args;
#line 271 "src/fmt.tr"
        return ({ __auto_type _ord_t9659 = (({ TrStr _tr_cl = (Formatter_expr_str(self, callee)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("(", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t9659); TrStr _tr_cr = (Formatter_args_str(self, args)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
    } else if (_t9657.tag == Expr_EMethodCall) {
        __auto_type obj = _t9657.data.EMethodCall.obj;
__auto_type m = _t9657.data.EMethodCall.method;
__auto_type args = _t9657.data.EMethodCall.args;
#line 273 "src/fmt.tr"
        TrStr _trret1288 = ({ __auto_type _ord_t9660 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (Formatter_operand_str(self, obj)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (m)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("(", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t9660); TrStr _tr_cr = (Formatter_args_str(self, args)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
        return _trret1288;
    } else if (_t9657.tag == Expr_EPropAccess) {
        __auto_type obj = _t9657.data.EPropAccess.obj;
__auto_type p = _t9657.data.EPropAccess.prop;
#line 275 "src/fmt.tr"
        TrStr _trret1289 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (Formatter_operand_str(self, obj)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (p)); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret1289;
    } else if (_t9657.tag == Expr_EIndex) {
        __auto_type obj = _t9657.data.EIndex.obj;
__auto_type idx = _t9657.data.EIndex._tr_v_index;
#line 277 "src/fmt.tr"
        __auto_type _t9661 = _TR_PTR_DEREF(idx);
        if (_t9661.tag == Expr_ETuple) {
            __auto_type _ft = _t9661.data.ETuple.items;
#line 279 "src/fmt.tr"
            if ((_ft->len == 1LL)) {
#line 280 "src/fmt.tr"
                __auto_type _t9662 = _TR_PTR_DEREF(((Expr*)List_ptr_get(_ft, 0LL)));
                if (_t9662.tag == Expr_ETuple) {
                    __auto_type _ = _t9662.data.ETuple.items;
                    return ({ __auto_type _ord_t9663 = (({ TrStr _tr_cl = (Formatter_operand_str(self, obj)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("[", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t9663); TrStr _tr_cr = (Formatter_expr_str(self, ((Expr*)List_ptr_get(_ft, 0LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("]", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
                } else if (1) {
                    __auto_type _ = _t9662;
                    /* pass */
                }
            }
        } else if (1) {
            __auto_type _ = _t9661;
            /* pass */
        }
#line 284 "src/fmt.tr"
        return ({ __auto_type _ord_t9664 = (({ TrStr _tr_cl = (Formatter_operand_str(self, obj)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("[", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t9664); TrStr _tr_cr = (Formatter_expr_str(self, idx)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("]", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
    } else if (_t9657.tag == Expr_ECast) {
        __auto_type x = _t9657.data.ECast.expr;
__auto_type ty = _t9657.data.ECast.ty;
#line 286 "src/fmt.tr"
        return ({ __auto_type _ord_t9665 = (({ TrStr _tr_cl = (Formatter_operand_str(self, x)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" as ", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t9665); TrStr _tr_cr = (Formatter_type_str(self, ty)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
    } else if (_t9657.tag == Expr_EFString) {
        __auto_type parts = _t9657.data.EFString.parts;
        return Formatter_fstring_str(self, parts);
    } else if (_t9657.tag == Expr_ETryExpr) {
        __auto_type x = _t9657.data.ETryExpr.expr;
        return ({ TrStr _tr_cl = (Formatter_operand_str(self, x)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("?", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t9657.tag == Expr_EClosure) {
        __auto_type params = _t9657.data.EClosure.params;
__auto_type ret_ty = _t9657.data.EClosure.ret_ty;
__auto_type body = _t9657.data.EClosure.body;
__auto_type is_async = _t9657.data.EClosure.is_async;
#line 290 "src/fmt.tr"
        TrStr _trret1290 = Formatter_closure_str(self, params, ret_ty, body, is_async);
        return _trret1290;
    } else if (_t9657.tag == Expr_ESuperMethodCall) {
        __auto_type base = _t9657.data.ESuperMethodCall.base_class;
__auto_type m = _t9657.data.ESuperMethodCall.method;
__auto_type args = _t9657.data.ESuperMethodCall.args;
#line 292 "src/fmt.tr"
        TrStr _trret1291 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("super.", 6LL)), (m))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("(", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (Formatter_args_str(self, args)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret1291;
    } else if (_t9657.tag == Expr_ESuperPropAccess) {
        __auto_type base = _t9657.data.ESuperPropAccess.base_class;
__auto_type p = _t9657.data.ESuperPropAccess.prop;
#line 294 "src/fmt.tr"
        TrStr _trret1292 = _tr_strx_concatv((_tr_str_lit_len("super.", 6LL)), (p));
        return _trret1292;
    } else if (_t9657.tag == Expr_EList) {
        __auto_type items = _t9657.data.EList.items;
        return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_args_str(self, items)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("[", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("]", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t9657.tag == Expr_ESet) {
        __auto_type items = _t9657.data.ESet.items;
        return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_args_str(self, items)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("{", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("}", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t9657.tag == Expr_EDict) {
        __auto_type keys = _t9657.data.EDict.keys;
__auto_type vals = _t9657.data.EDict.vals;
        return Formatter_dict_str(self, keys, vals);
    } else if (_t9657.tag == Expr_ETuple) {
        __auto_type items = _t9657.data.ETuple.items;
        return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_args_str(self, items)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("(", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t9657.tag == Expr_EListComp) {
        __auto_type elem = _t9657.data.EListComp.element;
__auto_type gens = _t9657.data.EListComp.generators;
        return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_comp_str(self, elem, gens)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("[", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("]", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t9657.tag == Expr_EGeneratorExpr) {
        __auto_type elem = _t9657.data.EGeneratorExpr.element;
__auto_type gens = _t9657.data.EGeneratorExpr.generators;
        return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_comp_str(self, elem, gens)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("(", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t9657.tag == Expr_ESlice) {
        __auto_type a = _t9657.data.ESlice.start;
__auto_type b = _t9657.data.ESlice.stop;
__auto_type c = _t9657.data.ESlice.step;
        return Formatter_slice_str(self, a, b, c);
    } else if (_t9657.tag == Expr_EAwait) {
        __auto_type x = _t9657.data.EAwait.expr;
        return ({ TrStr _tr_cr = (Formatter_operand_str(self, x)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("await ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
    } else if (_t9657.tag == Expr_EYield) {
        __auto_type x = _t9657.data.EYield.expr;
#line 304 "src/fmt.tr"
        if ((((unsigned long long)(x)) == ((unsigned long long)(0LL)))) {
#line 304 "src/fmt.tr"
            return _tr_str_lit_len("yield", 5LL);
        }
#line 305 "src/fmt.tr"
        return ({ TrStr _tr_cr = (Formatter_expr_str(self, x)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("yield ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
    } else if (_t9657.tag == Expr_ERange) {
        __auto_type a = _t9657.data.ERange.start;
__auto_type b = _t9657.data.ERange.end;
__auto_type inclusive = _t9657.data.ERange.inclusive;
#line 307 "src/fmt.tr"
        TrStr sep = _tr_str_lit_len("..", 2LL);
#line 308 "src/fmt.tr"
        if (inclusive) {
#line 308 "src/fmt.tr"
            TrStr _strtmp_t9666 = _tr_str_lit_len("..=", 3LL);
            _tr_str_release(sep);
            sep = _strtmp_t9666;
        }
#line 309 "src/fmt.tr"
        TrStr _trret1293 = ({ __auto_type _ord_t9667 = (({ TrStr _tr_cl = (Formatter_operand_str(self, a)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (sep)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t9667); TrStr _tr_cr = (Formatter_operand_str(self, b)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
        _tr_str_release(sep);
        return _trret1293;
    } else if (_t9657.tag == Expr_ESizeOf) {
        __auto_type ty = _t9657.data.ESizeOf.ty;
        return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_type_str(self, ty)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("sizeof(", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t9657.tag == Expr_EIfElse) {
        __auto_type c = _t9657.data.EIfElse.cond;
__auto_type t = _t9657.data.EIfElse.then_expr;
__auto_type f = _t9657.data.EIfElse.else_expr;
#line 312 "src/fmt.tr"
        return ({ __auto_type _ord_t9668 = (({ TrStr _tr_cl = (Formatter_operand_str(self, t)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" if ", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t9669 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t9668); TrStr _tr_cr = (Formatter_operand_str(self, c)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" else ", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t9669); TrStr _tr_cr = (Formatter_operand_str(self, f)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
    } else if (_t9657.tag == Expr_ETypeArg) {
        __auto_type ty = _t9657.data.ETypeArg.ty;
        return Formatter_type_str(self, ty);
    } else if (1) {
        __auto_type _ = _t9657;
#line 315 "src/fmt.tr"
        self->unsupported = true;
#line 316 "src/fmt.tr"
        return _tr_str_lit_len("", 0LL);
    }
}

__attribute__((hot)) TrStr Formatter_fstring_str(Formatter* self, List_ptr* parts) {
#line 319 "src/fmt.tr"
    TrStr s = _tr_str_lit_len("f\"", 2LL);
#line 320 "src/fmt.tr"
    long long i = 0LL;
#line 321 "src/fmt.tr"
    while ((i < parts->len)) {
#line 322 "src/fmt.tr"
        FStringPart* part = ((FStringPart*)List_ptr_get(parts, i));
#line 323 "src/fmt.tr"
        if (part->is_expr) {
#line 324 "src/fmt.tr"
            bool saved = self->in_fstring;
#line 325 "src/fmt.tr"
            self->in_fstring = true;
#line 326 "src/fmt.tr"
            TrStr es = Formatter_expr_str(self, part->expr);
#line 327 "src/fmt.tr"
            self->in_fstring = saved;
#line 328 "src/fmt.tr"
            TrStr _strtmp_t9672 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len("{", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (es)); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t9672;
#line 329 "src/fmt.tr"
            if ((_tr_str_lenv((part->fmt_spec)) > 0LL)) {
#line 330 "src/fmt.tr"
                TrStr _strtmp_t9675 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (part->fmt_spec)); _tr_str_release(_tr_cl); _tr_cres; });
                _tr_str_release(s);
                s = _strtmp_t9675;
            }
#line 331 "src/fmt.tr"
            TrStr _strtmp_t9677 = _tr_strx_concatv((s), (_tr_str_lit_len("}", 1LL)));
            _tr_str_release(s);
            s = _strtmp_t9677;
            _tr_str_release(es);
        } else {
#line 334 "src/fmt.tr"
            TrStr _strtmp_t9685 = ({ TrStr _apt_t9682 = _tr_str_retain(part->text); TrStr _rt_t9683 = (Formatter_escape_str(self, _apt_t9682)); TrStr _rt_t9684 = (_tr_str_replacev((_rt_t9683), (_tr_str_lit_len("{", 1LL)), (_tr_str_lit_len("{{", 2LL)))); __auto_type _wr = (({ TrStr _tr_cr = (_tr_str_replacev((_rt_t9684), (_tr_str_lit_len("}", 1LL)), (_tr_str_lit_len("}}", 2LL)))); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); _tr_str_release(_apt_t9682); _tr_str_release(_rt_t9683); _tr_str_release(_rt_t9684); _wr; });
            _tr_str_release(s);
            s = _strtmp_t9685;
        }
#line 335 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 336 "src/fmt.tr"
    TrStr _trret1294 = _tr_strx_concatv((s), (_tr_str_lit_len("\"", 1LL)));
    _tr_str_release(s);
    return _trret1294;
}

__attribute__((hot)) TrStr Formatter_dict_str(Formatter* self, List_ptr* keys, List_ptr* vals) {
#line 339 "src/fmt.tr"
    if ((keys->len == 0LL)) {
#line 339 "src/fmt.tr"
        return _tr_str_lit_len("{}", 2LL);
    }
#line 340 "src/fmt.tr"
    TrStr s = _tr_str_lit_len("{", 1LL);
#line 341 "src/fmt.tr"
    long long i = 0LL;
#line 342 "src/fmt.tr"
    while ((i < keys->len)) {
#line 343 "src/fmt.tr"
        if ((i > 0LL)) {
#line 343 "src/fmt.tr"
            TrStr _strtmp_t9687 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
            _tr_str_release(s);
            s = _strtmp_t9687;
        }
#line 344 "src/fmt.tr"
        TrStr _strtmp_t9692 = ({ __auto_type _ord_t9691 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_expr_str(self, ((Expr*)List_ptr_get(keys, i)))); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t9691); TrStr _tr_cr = (Formatter_expr_str(self, ((Expr*)List_ptr_get(vals, i)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
        _tr_str_release(s);
        s = _strtmp_t9692;
#line 345 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 346 "src/fmt.tr"
    TrStr _trret1295 = _tr_strx_concatv((s), (_tr_str_lit_len("}", 1LL)));
    _tr_str_release(s);
    return _trret1295;
}

__attribute__((hot)) TrStr Formatter_comp_str(Formatter* self, Expr* elem, List_ptr* gens) {
#line 349 "src/fmt.tr"
    TrStr s = Formatter_expr_str(self, elem);
#line 350 "src/fmt.tr"
    long long i = 0LL;
#line 351 "src/fmt.tr"
    while ((i < gens->len)) {
#line 352 "src/fmt.tr"
        Comprehension* g = _TR_PTR_DEREF(((Comprehension**)List_ptr_get(gens, i)));
#line 353 "src/fmt.tr"
        TrStr _strtmp_t9698 = ({ __auto_type _ord_t9697 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" for ", 5LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (g->target)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" in ", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t9697); TrStr _tr_cr = (Formatter_expr_str(self, g->iter)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
        _tr_str_release(s);
        s = _strtmp_t9698;
#line 354 "src/fmt.tr"
        long long j = 0LL;
#line 355 "src/fmt.tr"
        while ((j < g->ifs->len)) {
#line 356 "src/fmt.tr"
            TrStr _strtmp_t9701 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" if ", 4LL)))); TrStr _tr_cr = (Formatter_expr_str(self, ((Expr*)List_ptr_get(g->ifs, j)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t9701;
#line 357 "src/fmt.tr"
            j = (j + 1LL);
        }
#line 358 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 359 "src/fmt.tr"
    TrStr _trret1296 = s;
    /* pass */
    return _trret1296;
}

__attribute__((hot)) TrStr Formatter_slice_str(Formatter* self, Expr* a, Expr* b, Expr* c) {
#line 362 "src/fmt.tr"
    TrStr s = _tr_str_lit_len("", 0LL);
#line 363 "src/fmt.tr"
    if ((((unsigned long long)(a)) != ((unsigned long long)(0LL)))) {
#line 363 "src/fmt.tr"
        TrStr _strtmp_t9703 = ({ TrStr _tr_cr = (Formatter_expr_str(self, a)); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t9703;
    }
#line 364 "src/fmt.tr"
    TrStr _strtmp_t9705 = _tr_strx_concatv((s), (_tr_str_lit_len(":", 1LL)));
    _tr_str_release(s);
    s = _strtmp_t9705;
#line 365 "src/fmt.tr"
    if ((((unsigned long long)(b)) != ((unsigned long long)(0LL)))) {
#line 365 "src/fmt.tr"
        TrStr _strtmp_t9707 = ({ TrStr _tr_cr = (Formatter_expr_str(self, b)); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t9707;
    }
#line 366 "src/fmt.tr"
    if ((((unsigned long long)(c)) != ((unsigned long long)(0LL)))) {
#line 366 "src/fmt.tr"
        TrStr _strtmp_t9710 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (Formatter_expr_str(self, c)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t9710;
    }
#line 367 "src/fmt.tr"
    TrStr _trret1297 = s;
    /* pass */
    return _trret1297;
}

__attribute__((hot)) TrStr Formatter_closure_str(Formatter* self, List_ptr* params, AstType** ret_ty, Block* body, bool is_async) {
#line 370 "src/fmt.tr"
    TrStr s = _tr_str_lit_len("", 0LL);
#line 371 "src/fmt.tr"
    if (is_async) {
#line 371 "src/fmt.tr"
        TrStr _strtmp_t9711 = _tr_str_lit_len("async ", 6LL);
        _tr_str_release(s);
        s = _strtmp_t9711;
    }
#line 372 "src/fmt.tr"
    TrStr _strtmp_t9715 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len("def (", 5LL)))); TrStr _tr_cr = (Formatter_params_str(self, params)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    _tr_str_release(s);
    s = _strtmp_t9715;
#line 373 "src/fmt.tr"
    if ((((unsigned long long)(ret_ty)) != ((unsigned long long)(0LL)))) {
#line 374 "src/fmt.tr"
        TrStr rt = Formatter_type_str(self, ret_ty);
#line 375 "src/fmt.tr"
        if (((_tr_str_lenv((rt)) > 0LL) && (!_tr_str_eqv((rt), (_tr_str_lit_len("void", 4LL)))))) {
#line 375 "src/fmt.tr"
            TrStr _strtmp_t9718 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" -> ", 4LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (rt)); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t9718;
        }
        _tr_str_release(rt);
    }
#line 376 "src/fmt.tr"
    TrStr _strtmp_t9720 = _tr_strx_concatv((s), (_tr_str_lit_len(":", 1LL)));
    _tr_str_release(s);
    s = _strtmp_t9720;
#line 381 "src/fmt.tr"
    Stmt* real = (Stmt*)(0LL);
#line 382 "src/fmt.tr"
    long long _tr_v_count = 0LL;
#line 383 "src/fmt.tr"
    long long i = 0LL;
#line 384 "src/fmt.tr"
    while ((i < body->stmts->len)) {
#line 385 "src/fmt.tr"
        __auto_type _t9721 = _TR_PTR_DEREF(((Stmt*)List_ptr_get(body->stmts, i)));
        if (_t9721.tag == Stmt_SLine) {
            __auto_type _ = _t9721.data.SLine.n;
            /* pass */
        } else if (1) {
            __auto_type _ = _t9721;
#line 388 "src/fmt.tr"
            _tr_v_count = (_tr_v_count + 1LL);
#line 389 "src/fmt.tr"
            real = ((Stmt*)List_ptr_get(body->stmts, i));
        }
#line 390 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 391 "src/fmt.tr"
    if ((_tr_v_count == 1LL)) {
#line 392 "src/fmt.tr"
        __auto_type _t9722 = _TR_PTR_DEREF(real);
        if (_t9722.tag == Stmt_SReturn) {
            __auto_type v = _t9722.data.SReturn.val;
#line 394 "src/fmt.tr"
            if ((((unsigned long long)(v)) == ((unsigned long long)(0LL)))) {
#line 394 "src/fmt.tr"
                TrStr _trret1298 = _tr_strx_concatv((s), (_tr_str_lit_len(" return", 7LL)));
                _tr_str_release(s);
                return _trret1298;
            }
#line 395 "src/fmt.tr"
            TrStr _trret1299 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" return ", 8LL)))); TrStr _tr_cr = (Formatter_expr_str(self, v)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            return _trret1299;
        } else if (_t9722.tag == Stmt_SExpr) {
            __auto_type e = _t9722.data.SExpr.expr;
            TrStr _trret1300 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" ", 1LL)))); TrStr _tr_cr = (Formatter_expr_str(self, e)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            return _trret1300;
        } else if (1) {
            __auto_type _ = _t9722;
#line 398 "src/fmt.tr"
            self->unsupported = true;
#line 399 "src/fmt.tr"
            TrStr _trret1301 = _tr_str_retain(s);
            _tr_str_release(s);
            return _trret1301;
        }
    }
#line 400 "src/fmt.tr"
    self->unsupported = true;
#line 401 "src/fmt.tr"
    TrStr _trret1302 = s;
    /* pass */
    return _trret1302;
}

__attribute__((hot)) TrStr Formatter_params_str(Formatter* self, List_ptr* params) {
#line 405 "src/fmt.tr"
    TrStr s = _tr_str_lit_len("", 0LL);
#line 406 "src/fmt.tr"
    long long i = 0LL;
#line 407 "src/fmt.tr"
    while ((i < params->len)) {
#line 408 "src/fmt.tr"
        if ((i > 0LL)) {
#line 408 "src/fmt.tr"
            TrStr _strtmp_t9724 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
            _tr_str_release(s);
            s = _strtmp_t9724;
        }
#line 409 "src/fmt.tr"
        Param* p = ((Param*)List_ptr_get(params, i));
#line 413 "src/fmt.tr"
        ({ TrStr _ap_t9725 = (p->name); _tr_str_append(&s, _ap_t9725); });
#line 414 "src/fmt.tr"
        TrStr tn = Formatter_type_str(self, p->ty);
#line 415 "src/fmt.tr"
        if (((_tr_str_lenv((tn)) > 0LL) && (!_tr_str_eqv((tn), (_tr_str_lit_len("void", 4LL)))))) {
#line 416 "src/fmt.tr"
            TrStr _strtmp_t9728 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(": ", 2LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (tn)); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t9728;
        }
#line 417 "src/fmt.tr"
        if (p->is_variadic) {
#line 417 "src/fmt.tr"
            TrStr _strtmp_t9730 = _tr_strx_concatv((s), (_tr_str_lit_len("...", 3LL)));
            _tr_str_release(s);
            s = _strtmp_t9730;
        }
#line 418 "src/fmt.tr"
        i = (i + 1LL);
        _tr_str_release(tn);
    }
#line 419 "src/fmt.tr"
    TrStr _trret1303 = s;
    /* pass */
    return _trret1303;
}

__attribute__((hot)) void Formatter_emit_decorators(Formatter* self, List_ptr* decs) {
#line 422 "src/fmt.tr"
    long long i = 0LL;
#line 423 "src/fmt.tr"
    while ((i < decs->len)) {
#line 424 "src/fmt.tr"
        Decorator* d = ((Decorator*)List_ptr_get(decs, i));
#line 425 "src/fmt.tr"
        if ((d->args->len > 0LL)) {
#line 426 "src/fmt.tr"
            ({ __auto_type _ord_t9731 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("@", 1LL)), (d->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("(", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t9732 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t9731); TrStr _tr_cr = (Formatter_args_str(self, d->args)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_line(self, _at_t9732); _tr_str_release(_at_t9732); });
        } else {
#line 428 "src/fmt.tr"
            ({ TrStr _at_t9733 = (_tr_strx_concatv((_tr_str_lit_len("@", 1LL)), (d->name))); Formatter_line(self, _at_t9733); _tr_str_release(_at_t9733); });
        }
#line 429 "src/fmt.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void Formatter_emit_block(Formatter* self, Block* b) {
#line 434 "src/fmt.tr"
    long long cur_line = 0LL;
#line 435 "src/fmt.tr"
    long long i = 0LL;
#line 436 "src/fmt.tr"
    while ((i < b->stmts->len)) {
#line 437 "src/fmt.tr"
        Stmt* sp = ((Stmt*)List_ptr_get(b->stmts, i));
#line 438 "src/fmt.tr"
        __auto_type _t9734 = _TR_PTR_DEREF(sp);
        if (_t9734.tag == Stmt_SLine) {
            __auto_type n = _t9734.data.SLine.n;
#line 440 "src/fmt.tr"
            Formatter_flush_standalone_before(self, n);
#line 441 "src/fmt.tr"
            cur_line = n;
        } else if (1) {
            __auto_type _ = _t9734;
#line 443 "src/fmt.tr"
            Formatter_emit_stmt(self, sp, cur_line);
        }
#line 444 "src/fmt.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void Formatter_emit_simple(Formatter* self, TrStr text, long long src_line) {
#line 448 "src/fmt.tr"
    ({ TrStr _ord_t9735 = (Formatter_pad(self)); StringBuilder_append(self->out, _ord_t9735); _tr_str_release(_ord_t9735); });
#line 449 "src/fmt.tr"
    StringBuilder_append(self->out, text);
#line 450 "src/fmt.tr"
    ({ TrStr _ord_t9736 = (Formatter_trailing_for(self, src_line)); StringBuilder_append(self->out, _ord_t9736); _tr_str_release(_ord_t9736); });
#line 451 "src/fmt.tr"
    StringBuilder_append(self->out, _tr_str_lit_len("\n", 1LL));
}

__attribute__((hot)) void Formatter_emit_stmt(Formatter* self, Stmt* sp, long long src_line) {
#line 454 "src/fmt.tr"
    __auto_type _t9737 = _TR_PTR_DEREF(sp);
    if (_t9737.tag == Stmt_SExpr) {
        __auto_type e = _t9737.data.SExpr.expr;
        ({ TrStr _at_t9738 = (Formatter_expr_str(self, e)); Formatter_emit_simple(self, _at_t9738, src_line); _tr_str_release(_at_t9738); });
    } else if (_t9737.tag == Stmt_SLet) {
        __auto_type name = _t9737.data.SLet.name;
__auto_type own = _t9737.data.SLet.ownership;
__auto_type is_mut = _t9737.data.SLet.is_mut;
__auto_type is_const = _t9737.data.SLet.is_const;
__auto_type is_shared = _t9737.data.SLet.is_shared;
__auto_type ty = _t9737.data.SLet.ty;
__auto_type val = _t9737.data.SLet.val;
#line 457 "src/fmt.tr"
        ({ TrStr _at_t9739 = (Formatter_let_str(self, name, own, is_mut, is_const, is_shared, ty, val)); Formatter_emit_simple(self, _at_t9739, src_line); _tr_str_release(_at_t9739); });
    } else if (_t9737.tag == Stmt_SMultiLet) {
        __auto_type names = _t9737.data.SMultiLet.names;
__auto_type is_mut = _t9737.data.SMultiLet.is_mut;
__auto_type val = _t9737.data.SMultiLet.val;
#line 459 "src/fmt.tr"
        TrStr pfx = _tr_str_lit_len("", 0LL);
#line 460 "src/fmt.tr"
        if (is_mut) {
#line 460 "src/fmt.tr"
            TrStr _strtmp_t9740 = _tr_str_lit_len("mut ", 4LL);
            _tr_str_release(pfx);
            pfx = _strtmp_t9740;
        }
#line 461 "src/fmt.tr"
        TrStr ns = _tr_str_lit_len("", 0LL);
#line 462 "src/fmt.tr"
        long long k = 0LL;
#line 463 "src/fmt.tr"
        while ((k < names->len)) {
#line 464 "src/fmt.tr"
            if ((k > 0LL)) {
#line 464 "src/fmt.tr"
                ({ TrStr _ap_t9741 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&ns, _ap_t9741); });
            }
#line 465 "src/fmt.tr"
            ({ TrStr _ap_t9742 = (List_TrStr_get(names, k)); _tr_str_append(&ns, _ap_t9742); _tr_str_release(_ap_t9742); });
#line 466 "src/fmt.tr"
            k = (k + 1LL);
        }
#line 467 "src/fmt.tr"
        ({ TrStr _at_t9743 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((pfx), (ns))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" = ", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (Formatter_expr_str(self, val)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t9743, src_line); _tr_str_release(_at_t9743); });
        _tr_str_release(pfx);
        _tr_str_release(ns);
    } else if (_t9737.tag == Stmt_SAssign) {
        __auto_type t = _t9737.data.SAssign.target;
__auto_type v = _t9737.data.SAssign.val;
#line 469 "src/fmt.tr"
        ({ __auto_type _ord_t9744 = (({ TrStr _tr_cl = (Formatter_expr_str(self, t)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" = ", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t9745 = (({ TrStr _tr_cl = (_ord_t9744); TrStr _tr_cr = (Formatter_expr_str(self, v)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t9745, src_line); _tr_str_release(_at_t9745); });
    } else if (_t9737.tag == Stmt_SReturn) {
        __auto_type v = _t9737.data.SReturn.val;
#line 471 "src/fmt.tr"
        if ((((unsigned long long)(v)) == ((unsigned long long)(0LL)))) {
#line 471 "src/fmt.tr"
            Formatter_emit_simple(self, _tr_str_lit_len("return", 6LL), src_line);
        } else {
#line 472 "src/fmt.tr"
            ({ TrStr _at_t9746 = (({ TrStr _tr_cr = (Formatter_expr_str(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("return ", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t9746, src_line); _tr_str_release(_at_t9746); });
        }
    } else if (_t9737.tag == Stmt_SBreak) {
        __auto_type bv = _t9737.data.SBreak.val;
#line 474 "src/fmt.tr"
        if ((((unsigned long long)(bv)) == ((unsigned long long)(0LL)))) {
#line 474 "src/fmt.tr"
            Formatter_emit_simple(self, _tr_str_lit_len("break", 5LL), src_line);
        } else {
#line 475 "src/fmt.tr"
            ({ TrStr _at_t9747 = (({ TrStr _tr_cr = (Formatter_expr_str(self, bv)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("break ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t9747, src_line); _tr_str_release(_at_t9747); });
        }
    } else if (_t9737.tag == Stmt_SContinue) {
        Formatter_emit_simple(self, _tr_str_lit_len("continue", 8LL), src_line);
    } else if (_t9737.tag == Stmt_SPass) {
        Formatter_emit_simple(self, _tr_str_lit_len("pass", 4LL), src_line);
    } else if (_t9737.tag == Stmt_SRaise) {
        __auto_type v = _t9737.data.SRaise.val;
        ({ TrStr _at_t9748 = (({ TrStr _tr_cr = (Formatter_expr_str(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("raise ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t9748, src_line); _tr_str_release(_at_t9748); });
    } else if (_t9737.tag == Stmt_SAssert) {
        __auto_type c = _t9737.data.SAssert.cond;
__auto_type m = _t9737.data.SAssert.msg;
#line 480 "src/fmt.tr"
        if ((((unsigned long long)(m)) == ((unsigned long long)(0LL)))) {
#line 480 "src/fmt.tr"
            ({ TrStr _at_t9749 = (({ TrStr _tr_cr = (Formatter_expr_str(self, c)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("assert ", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t9749, src_line); _tr_str_release(_at_t9749); });
        } else {
#line 481 "src/fmt.tr"
            ({ __auto_type _ord_t9750 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_expr_str(self, c)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("assert ", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(", ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t9751 = (({ TrStr _tr_cl = (_ord_t9750); TrStr _tr_cr = (Formatter_expr_str(self, m)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t9751, src_line); _tr_str_release(_at_t9751); });
        }
    } else if (_t9737.tag == Stmt_SUnsafe) {
        __auto_type body = _t9737.data.SUnsafe.body;
#line 483 "src/fmt.tr"
        Formatter_emit_simple(self, _tr_str_lit_len("unsafe:", 7LL), src_line);
#line 484 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 485 "src/fmt.tr"
        Formatter_emit_block(self, body);
#line 486 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t9737.tag == Stmt_SIf) {
        __auto_type cond = _t9737.data.SIf.cond;
__auto_type then_b = _t9737.data.SIf.then_b;
__auto_type elifs = _t9737.data.SIf.elifs;
__auto_type else_b = _t9737.data.SIf.else_b;
#line 488 "src/fmt.tr"
        ({ TrStr _at_t9752 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_expr_str(self, cond)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("if ", 3LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_emit_simple(self, _at_t9752, src_line); _tr_str_release(_at_t9752); });
#line 489 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 490 "src/fmt.tr"
        Formatter_emit_block(self, then_b);
#line 491 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
#line 492 "src/fmt.tr"
        long long ei = 0LL;
#line 493 "src/fmt.tr"
        while ((ei < elifs->len)) {
#line 494 "src/fmt.tr"
            ElifClause* ec = ((ElifClause*)List_ptr_get(elifs, ei));
#line 495 "src/fmt.tr"
            ({ TrStr _at_t9753 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_expr_str(self, ec->cond)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("elif ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_line(self, _at_t9753); _tr_str_release(_at_t9753); });
#line 496 "src/fmt.tr"
            self->indent = (self->indent + 1LL);
#line 497 "src/fmt.tr"
            Formatter_emit_block(self, _TR_PTR_DEREF(ec->body));
#line 498 "src/fmt.tr"
            self->indent = (self->indent - 1LL);
#line 499 "src/fmt.tr"
            ei = (ei + 1LL);
        }
#line 500 "src/fmt.tr"
        if ((else_b->stmts->len > 0LL)) {
#line 501 "src/fmt.tr"
            Formatter_line(self, _tr_str_lit_len("else:", 5LL));
#line 502 "src/fmt.tr"
            self->indent = (self->indent + 1LL);
#line 503 "src/fmt.tr"
            Formatter_emit_block(self, else_b);
#line 504 "src/fmt.tr"
            self->indent = (self->indent - 1LL);
        }
    } else if (_t9737.tag == Stmt_SWhile) {
        __auto_type cond = _t9737.data.SWhile.cond;
__auto_type body = _t9737.data.SWhile.body;
__auto_type decs = _t9737.data.SWhile.decorators;
#line 506 "src/fmt.tr"
        ({ TrStr _at_t9754 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_expr_str(self, cond)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("while ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_emit_simple(self, _at_t9754, src_line); _tr_str_release(_at_t9754); });
#line 507 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 508 "src/fmt.tr"
        Formatter_emit_block(self, body);
#line 509 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t9737.tag == Stmt_SFor) {
        __auto_type var = _t9737.data.SFor.var;
__auto_type it = _t9737.data.SFor.iter;
__auto_type body = _t9737.data.SFor.body;
__auto_type decs = _t9737.data.SFor.decorators;
#line 511 "src/fmt.tr"
        ({ TrStr _at_t9755 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("for ", 4LL)), (var))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" in ", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (Formatter_expr_str(self, it)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_emit_simple(self, _at_t9755, src_line); _tr_str_release(_at_t9755); });
#line 512 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 513 "src/fmt.tr"
        Formatter_emit_block(self, body);
#line 514 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t9737.tag == Stmt_SForUnpack) {
        __auto_type vars = _t9737.data.SForUnpack.vars;
__auto_type it = _t9737.data.SForUnpack.iter;
__auto_type body = _t9737.data.SForUnpack.body;
#line 516 "src/fmt.tr"
        TrStr vs = _tr_str_lit_len("", 0LL);
#line 517 "src/fmt.tr"
        long long k = 0LL;
#line 518 "src/fmt.tr"
        while ((k < vars->len)) {
#line 519 "src/fmt.tr"
            if ((k > 0LL)) {
#line 519 "src/fmt.tr"
                ({ TrStr _ap_t9756 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&vs, _ap_t9756); });
            }
#line 520 "src/fmt.tr"
            ({ TrStr _ap_t9757 = (List_TrStr_get(vars, k)); _tr_str_append(&vs, _ap_t9757); _tr_str_release(_ap_t9757); });
#line 521 "src/fmt.tr"
            k = (k + 1LL);
        }
#line 522 "src/fmt.tr"
        ({ TrStr _at_t9758 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("for ", 4LL)), (vs))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" in ", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (Formatter_expr_str(self, it)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_emit_simple(self, _at_t9758, src_line); _tr_str_release(_at_t9758); });
#line 523 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 524 "src/fmt.tr"
        Formatter_emit_block(self, body);
#line 525 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
        _tr_str_release(vs);
    } else if (_t9737.tag == Stmt_SMatch) {
        __auto_type e = _t9737.data.SMatch.expr;
__auto_type arms = _t9737.data.SMatch.arms;
#line 527 "src/fmt.tr"
        ({ TrStr _at_t9759 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_expr_str(self, e)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("match ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_emit_simple(self, _at_t9759, src_line); _tr_str_release(_at_t9759); });
#line 528 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 529 "src/fmt.tr"
        long long ai = 0LL;
#line 530 "src/fmt.tr"
        while ((ai < arms->len)) {
#line 531 "src/fmt.tr"
            MatchArm* arm = ((MatchArm*)List_ptr_get(arms, ai));
#line 532 "src/fmt.tr"
            TrStr head = ({ TrStr _tr_cr = (Formatter_pattern_str(self, arm->pat)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("case ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
#line 533 "src/fmt.tr"
            if ((((unsigned long long)(arm->guard)) != ((unsigned long long)(0LL)))) {
#line 534 "src/fmt.tr"
                ({ TrStr _ap_t9760 = (_tr_str_lit_len(" if ", 4LL)); TrStr _ap_t9761 = (Formatter_expr_str(self, arm->guard)); _tr_str_append(&head, _ap_t9760); _tr_str_append(&head, _ap_t9761); _tr_str_release(_ap_t9761); });
            }
#line 535 "src/fmt.tr"
            ({ TrStr _at_t9762 = (_tr_strx_concatv((head), (_tr_str_lit_len(":", 1LL)))); Formatter_line(self, _at_t9762); _tr_str_release(_at_t9762); });
#line 536 "src/fmt.tr"
            self->indent = (self->indent + 1LL);
#line 537 "src/fmt.tr"
            Formatter_emit_block(self, _TR_PTR_DEREF(arm->body));
#line 538 "src/fmt.tr"
            self->indent = (self->indent - 1LL);
#line 539 "src/fmt.tr"
            ai = (ai + 1LL);
            _tr_str_release(head);
        }
#line 540 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t9737.tag == Stmt_STry) {
        __auto_type try_b = _t9737.data.STry.try_body;
__auto_type catches = _t9737.data.STry.catches;
__auto_type finally_b = _t9737.data.STry.finally_b;
#line 542 "src/fmt.tr"
        Formatter_emit_simple(self, _tr_str_lit_len("try:", 4LL), src_line);
#line 543 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 544 "src/fmt.tr"
        Formatter_emit_block(self, try_b);
#line 545 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
#line 546 "src/fmt.tr"
        long long ci2 = 0LL;
#line 547 "src/fmt.tr"
        while ((ci2 < catches->len)) {
#line 548 "src/fmt.tr"
            CatchClause* cc = _TR_PTR_DEREF(((CatchClause**)List_ptr_get(catches, ci2)));
#line 549 "src/fmt.tr"
            TrStr head = _tr_str_lit_len("except", 6LL);
#line 550 "src/fmt.tr"
            if ((((unsigned long long)(cc->err_type)) != ((unsigned long long)(0LL)))) {
#line 551 "src/fmt.tr"
                TrStr et = Formatter_type_str(self, cc->err_type);
#line 552 "src/fmt.tr"
                if (((_tr_str_lenv((et)) > 0LL) && (!_tr_str_eqv((et), (_tr_str_lit_len("void", 4LL)))))) {
#line 553 "src/fmt.tr"
                    ({ TrStr _ap_t9763 = (_tr_str_lit_len(" ", 1LL)); TrStr _ap_t9764 = (et); _tr_str_append(&head, _ap_t9763); _tr_str_append(&head, _ap_t9764); });
                }
                _tr_str_release(et);
            }
#line 554 "src/fmt.tr"
            if ((_tr_str_lenv((cc->err_name)) > 0LL)) {
#line 555 "src/fmt.tr"
                ({ TrStr _ap_t9765 = (_tr_str_lit_len(" as ", 4LL)); TrStr _ap_t9766 = (cc->err_name); _tr_str_append(&head, _ap_t9765); _tr_str_append(&head, _ap_t9766); });
            }
#line 556 "src/fmt.tr"
            ({ TrStr _at_t9767 = (_tr_strx_concatv((head), (_tr_str_lit_len(":", 1LL)))); Formatter_line(self, _at_t9767); _tr_str_release(_at_t9767); });
#line 557 "src/fmt.tr"
            self->indent = (self->indent + 1LL);
#line 558 "src/fmt.tr"
            Formatter_emit_block(self, _TR_PTR_DEREF(cc->body));
#line 559 "src/fmt.tr"
            self->indent = (self->indent - 1LL);
#line 560 "src/fmt.tr"
            ci2 = (ci2 + 1LL);
            _tr_str_release(head);
        }
#line 561 "src/fmt.tr"
        if ((finally_b->stmts->len > 0LL)) {
#line 562 "src/fmt.tr"
            Formatter_line(self, _tr_str_lit_len("finally:", 8LL));
#line 563 "src/fmt.tr"
            self->indent = (self->indent + 1LL);
#line 564 "src/fmt.tr"
            Formatter_emit_block(self, finally_b);
#line 565 "src/fmt.tr"
            self->indent = (self->indent - 1LL);
        }
    } else if (_t9737.tag == Stmt_SWith) {
        __auto_type items = _t9737.data.SWith.items;
__auto_type aliases = _t9737.data.SWith.aliases;
__auto_type body = _t9737.data.SWith.body;
#line 567 "src/fmt.tr"
        TrStr hs = _tr_str_lit_len("with ", 5LL);
#line 568 "src/fmt.tr"
        long long k = 0LL;
#line 569 "src/fmt.tr"
        while ((k < items->len)) {
#line 570 "src/fmt.tr"
            if ((k > 0LL)) {
#line 570 "src/fmt.tr"
                ({ TrStr _ap_t9768 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&hs, _ap_t9768); });
            }
#line 571 "src/fmt.tr"
            ({ TrStr _ap_t9769 = (Formatter_expr_str(self, ((Expr*)List_ptr_get(items, k)))); _tr_str_append(&hs, _ap_t9769); _tr_str_release(_ap_t9769); });
#line 572 "src/fmt.tr"
            if (((k < aliases->len) && ({ TrStr _rt_t9770 = (List_TrStr_get(aliases, k)); __auto_type _wr = ((_tr_str_lenv((_rt_t9770)) > 0LL)); _tr_str_release(_rt_t9770); _wr; }))) {
#line 573 "src/fmt.tr"
                ({ TrStr _ap_t9771 = (_tr_str_lit_len(" as ", 4LL)); TrStr _ap_t9772 = (List_TrStr_get(aliases, k)); _tr_str_append(&hs, _ap_t9771); _tr_str_append(&hs, _ap_t9772); _tr_str_release(_ap_t9772); });
            }
#line 574 "src/fmt.tr"
            k = (k + 1LL);
        }
#line 575 "src/fmt.tr"
        ({ TrStr _at_t9773 = (_tr_strx_concatv((hs), (_tr_str_lit_len(":", 1LL)))); Formatter_emit_simple(self, _at_t9773, src_line); _tr_str_release(_at_t9773); });
#line 576 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 577 "src/fmt.tr"
        Formatter_emit_block(self, body);
#line 578 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
        _tr_str_release(hs);
    } else if (_t9737.tag == Stmt_SSpawn) {
        __auto_type e = _t9737.data.SSpawn.expr;
        ({ TrStr _at_t9774 = (({ TrStr _tr_cr = (Formatter_expr_str(self, e)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("spawn ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t9774, src_line); _tr_str_release(_at_t9774); });
    } else if (_t9737.tag == Stmt_STaskGroup) {
        __auto_type body = _t9737.data.STaskGroup.body;
#line 581 "src/fmt.tr"
        Formatter_emit_simple(self, _tr_str_lit_len("task_group:", 11LL), src_line);
#line 582 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 583 "src/fmt.tr"
        Formatter_emit_block(self, body);
#line 584 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t9737.tag == Stmt_SDefer) {
        __auto_type inner = _t9737.data.SDefer.stmt;
#line 586 "src/fmt.tr"
        ({ TrStr _ord_t9775 = (Formatter_pad(self)); StringBuilder_append(self->out, _ord_t9775); _tr_str_release(_ord_t9775); });
#line 587 "src/fmt.tr"
        StringBuilder_append(self->out, _tr_str_lit_len("defer ", 6LL));
#line 589 "src/fmt.tr"
        Formatter_emit_inline_stmt(self, inner);
#line 590 "src/fmt.tr"
        StringBuilder_append(self->out, _tr_str_lit_len("\n", 1LL));
    } else if (_t9737.tag == Stmt_SGpuBlock) {
        __auto_type body = _t9737.data.SGpuBlock.body;
#line 592 "src/fmt.tr"
        Formatter_emit_simple(self, _tr_str_lit_len("gpu:", 4LL), src_line);
#line 593 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 594 "src/fmt.tr"
        Formatter_emit_block(self, body);
#line 595 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t9737.tag == Stmt_SLocalDecl) {
        __auto_type d = _t9737.data.SLocalDecl.decl;
        Formatter_emit_decl(self, d);
    } else if (1) {
        __auto_type _ = _t9737;
#line 600 "src/fmt.tr"
        self->unsupported = true;
    }
}

__attribute__((hot)) void Formatter_emit_inline_stmt(Formatter* self, Stmt* sp) {
#line 605 "src/fmt.tr"
    __auto_type _t9776 = _TR_PTR_DEREF(sp);
    if (_t9776.tag == Stmt_SExpr) {
        __auto_type e = _t9776.data.SExpr.expr;
        ({ TrStr _ord_t9777 = (Formatter_expr_str(self, e)); StringBuilder_append(self->out, _ord_t9777); _tr_str_release(_ord_t9777); });
    } else if (_t9776.tag == Stmt_SReturn) {
        __auto_type v = _t9776.data.SReturn.val;
#line 608 "src/fmt.tr"
        if ((((unsigned long long)(v)) == ((unsigned long long)(0LL)))) {
#line 608 "src/fmt.tr"
            StringBuilder_append(self->out, _tr_str_lit_len("return", 6LL));
        } else {
#line 609 "src/fmt.tr"
            ({ TrStr _ord_t9778 = (({ TrStr _tr_cr = (Formatter_expr_str(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("return ", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); StringBuilder_append(self->out, _ord_t9778); _tr_str_release(_ord_t9778); });
        }
    } else if (_t9776.tag == Stmt_SAssign) {
        __auto_type t = _t9776.data.SAssign.target;
__auto_type v = _t9776.data.SAssign.val;
        ({ __auto_type _ord_t9779 = (({ TrStr _tr_cl = (Formatter_expr_str(self, t)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" = ", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t9780 = (({ TrStr _tr_cl = (_ord_t9779); TrStr _tr_cr = (Formatter_expr_str(self, v)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); StringBuilder_append(self->out, _ord_t9780); _tr_str_release(_ord_t9780); });
    } else if (1) {
        __auto_type _ = _t9776;
        /* pass */
    }
}

__attribute__((hot)) TrStr Formatter_let_str(Formatter* self, TrStr name, Ownership own, bool is_mut, bool is_const, bool is_shared, AstType** ty, Expr* val) {
#line 616 "src/fmt.tr"
    TrStr s = _tr_str_lit_len("", 0LL);
#line 617 "src/fmt.tr"
    if (is_const) {
#line 617 "src/fmt.tr"
        TrStr _strtmp_t9781 = _tr_str_lit_len("const ", 6LL);
        _tr_str_release(s);
        s = _strtmp_t9781;
    } else if (is_shared) {
#line 618 "src/fmt.tr"
        TrStr _strtmp_t9782 = _tr_str_lit_len("shared ", 7LL);
        _tr_str_release(s);
        s = _strtmp_t9782;
    } else if (is_mut) {
#line 619 "src/fmt.tr"
        TrStr _strtmp_t9783 = _tr_str_lit_len("mut ", 4LL);
        _tr_str_release(s);
        s = _strtmp_t9783;
    }
#line 620 "src/fmt.tr"
    ({ TrStr _ap_t9784 = (name); _tr_str_append(&s, _ap_t9784); });
#line 621 "src/fmt.tr"
    TrStr tn = Formatter_type_str(self, ty);
#line 622 "src/fmt.tr"
    if (((_tr_str_lenv((tn)) > 0LL) && (!_tr_str_eqv((tn), (_tr_str_lit_len("void", 4LL)))))) {
#line 623 "src/fmt.tr"
        TrStr _strtmp_t9787 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(": ", 2LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (tn)); _tr_str_release(_tr_cl); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t9787;
    }
#line 624 "src/fmt.tr"
    if ((((unsigned long long)(val)) != ((unsigned long long)(0LL)))) {
#line 625 "src/fmt.tr"
        TrStr _strtmp_t9790 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" = ", 3LL)))); TrStr _tr_cr = (Formatter_expr_str(self, val)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t9790;
    }
#line 626 "src/fmt.tr"
    TrStr _trret1304 = s;
    /* pass */
    _tr_str_release(tn);
    return _trret1304;
}

__attribute__((hot)) TrStr Formatter_pattern_str(Formatter* self, Pattern p) {
#line 629 "src/fmt.tr"
    __auto_type _t9791 = p;
    if (_t9791.tag == Pattern_PWild) {
        return _tr_str_lit_len("_", 1LL);
    } else if (_t9791.tag == Pattern_PBind) {
        __auto_type n = _t9791.data.PBind.name;
        TrStr _trret1305 = _tr_str_retain(n);
        return _trret1305;
    } else if (_t9791.tag == Pattern_PLitInt) {
        __auto_type v = _t9791.data.PLitInt.val;
        return fmt_int_lit(v);
    } else if (_t9791.tag == Pattern_PLitStr) {
        __auto_type v = _t9791.data.PLitStr.val;
        TrStr _trret1306 = ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_escape_str(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("\"", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("\"", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret1306;
    } else if (_t9791.tag == Pattern_PLitBool) {
        __auto_type b = _t9791.data.PLitBool.val;
#line 635 "src/fmt.tr"
        if (b) {
#line 635 "src/fmt.tr"
            return _tr_str_lit_len("True", 4LL);
        }
#line 636 "src/fmt.tr"
        return _tr_str_lit_len("False", 5LL);
    } else if (_t9791.tag == Pattern_PVariant) {
        __auto_type tn = _t9791.data.PVariant.type_name;
__auto_type vn = _t9791.data.PVariant.variant;
        TrStr _trret1307 = ({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (vn)); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret1307;
    } else if (_t9791.tag == Pattern_PVariantBind) {
        __auto_type tn = _t9791.data.PVariantBind.type_name;
__auto_type vn = _t9791.data.PVariantBind.variant;
__auto_type f = _t9791.data.PVariantBind.field;
        TrStr _trret1308 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (vn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("(", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (f)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret1308;
    } else if (_t9791.tag == Pattern_PVariantBindMany) {
        __auto_type tn = _t9791.data.PVariantBindMany.type_name;
__auto_type vn = _t9791.data.PVariantBindMany.variant;
__auto_type fs = _t9791.data.PVariantBindMany.fields;
#line 640 "src/fmt.tr"
        TrStr s = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (vn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("(", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 641 "src/fmt.tr"
        long long i = 0LL;
#line 642 "src/fmt.tr"
        while ((i < fs->len)) {
#line 643 "src/fmt.tr"
            if ((i > 0LL)) {
#line 643 "src/fmt.tr"
                TrStr _strtmp_t9793 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
                _tr_str_release(s);
                s = _strtmp_t9793;
            }
#line 644 "src/fmt.tr"
            TrStr _strtmp_t9795 = ({ TrStr _tr_cr = (List_TrStr_get(fs, i)); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t9795;
#line 645 "src/fmt.tr"
            i = (i + 1LL);
        }
#line 646 "src/fmt.tr"
        TrStr _trret1309 = _tr_strx_concatv((s), (_tr_str_lit_len(")", 1LL)));
        _tr_str_release(s);
        return _trret1309;
    } else if (_t9791.tag == Pattern_PVariantNested) {
        __auto_type tn = _t9791.data.PVariantNested.type_name;
__auto_type vn = _t9791.data.PVariantNested.variant;
__auto_type subs = _t9791.data.PVariantNested.subs;
#line 648 "src/fmt.tr"
        TrStr s = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (vn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("(", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 649 "src/fmt.tr"
        long long i = 0LL;
#line 650 "src/fmt.tr"
        while ((i < subs->len)) {
#line 651 "src/fmt.tr"
            if ((i > 0LL)) {
#line 651 "src/fmt.tr"
                TrStr _strtmp_t9797 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
                _tr_str_release(s);
                s = _strtmp_t9797;
            }
#line 652 "src/fmt.tr"
            TrStr _strtmp_t9799 = ({ TrStr _tr_cr = (Formatter_pattern_str(self, List_Pattern_get(subs, i))); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t9799;
#line 653 "src/fmt.tr"
            i = (i + 1LL);
        }
#line 654 "src/fmt.tr"
        TrStr _trret1310 = _tr_strx_concatv((s), (_tr_str_lit_len(")", 1LL)));
        _tr_str_release(s);
        return _trret1310;
    } else if (_t9791.tag == Pattern_PTuple) {
        __auto_type a = _t9791.data.PTuple.first;
__auto_type b = _t9791.data.PTuple.second;
        TrStr _trret1311 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("(", 1LL)), (a))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(", ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (b)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret1311;
    } else if (_t9791.tag == Pattern_POr) {
        __auto_type pats = _t9791.data.POr.patterns;
#line 657 "src/fmt.tr"
        TrStr s = _tr_str_lit_len("", 0LL);
#line 658 "src/fmt.tr"
        long long i = 0LL;
#line 659 "src/fmt.tr"
        while ((i < pats->len)) {
#line 660 "src/fmt.tr"
            if ((i > 0LL)) {
#line 660 "src/fmt.tr"
                TrStr _strtmp_t9801 = _tr_strx_concatv((s), (_tr_str_lit_len(" | ", 3LL)));
                _tr_str_release(s);
                s = _strtmp_t9801;
            }
#line 661 "src/fmt.tr"
            TrStr _strtmp_t9803 = ({ TrStr _tr_cr = (Formatter_pattern_str(self, List_Pattern_get(pats, i))); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t9803;
#line 662 "src/fmt.tr"
            i = (i + 1LL);
        }
#line 663 "src/fmt.tr"
        TrStr _trret1312 = s;
        /* pass */
        return _trret1312;
    } else if (1) {
        __auto_type _ = _t9791;
        return _tr_str_lit_len("_", 1LL);
    }
}

__attribute__((hot)) TrStr Formatter_fn_header(Formatter* self, FunctionDef* f) {
#line 668 "src/fmt.tr"
    TrStr s = _tr_str_lit_len("", 0LL);
#line 669 "src/fmt.tr"
    if (f->is_public) {
#line 669 "src/fmt.tr"
        TrStr _strtmp_t9804 = _tr_str_lit_len("pub ", 4LL);
        _tr_str_release(s);
        s = _strtmp_t9804;
    }
#line 670 "src/fmt.tr"
    if (f->is_async) {
#line 670 "src/fmt.tr"
        TrStr _strtmp_t9806 = _tr_strx_concatv((s), (_tr_str_lit_len("async ", 6LL)));
        _tr_str_release(s);
        s = _strtmp_t9806;
    }
#line 671 "src/fmt.tr"
    if (f->is_unsafe) {
#line 671 "src/fmt.tr"
        TrStr _strtmp_t9808 = _tr_strx_concatv((s), (_tr_str_lit_len("unsafe ", 7LL)));
        _tr_str_release(s);
        s = _strtmp_t9808;
    }
#line 672 "src/fmt.tr"
    TrStr _strtmp_t9811 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len("def ", 4LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (f->name)); _tr_str_release(_tr_cl); _tr_cres; });
    _tr_str_release(s);
    s = _strtmp_t9811;
#line 673 "src/fmt.tr"
    if ((f->generics->len > 0LL)) {
#line 674 "src/fmt.tr"
        TrStr _strtmp_t9813 = _tr_strx_concatv((s), (_tr_str_lit_len("[", 1LL)));
        _tr_str_release(s);
        s = _strtmp_t9813;
#line 675 "src/fmt.tr"
        long long gi = 0LL;
#line 676 "src/fmt.tr"
        while ((gi < f->generics->len)) {
#line 677 "src/fmt.tr"
            if ((gi > 0LL)) {
#line 677 "src/fmt.tr"
                TrStr _strtmp_t9815 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
                _tr_str_release(s);
                s = _strtmp_t9815;
            }
#line 678 "src/fmt.tr"
            TrStr _strtmp_t9817 = ({ TrStr _tr_cr = (List_TrStr_get(f->generics, gi)); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t9817;
#line 679 "src/fmt.tr"
            gi = (gi + 1LL);
        }
#line 680 "src/fmt.tr"
        TrStr _strtmp_t9819 = _tr_strx_concatv((s), (_tr_str_lit_len("]", 1LL)));
        _tr_str_release(s);
        s = _strtmp_t9819;
    }
#line 681 "src/fmt.tr"
    TrStr _strtmp_t9823 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len("(", 1LL)))); TrStr _tr_cr = (Formatter_params_str(self, f->params)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    _tr_str_release(s);
    s = _strtmp_t9823;
#line 684 "src/fmt.tr"
    if ((((unsigned long long)(f->throws_ty)) != ((unsigned long long)(0LL)))) {
#line 685 "src/fmt.tr"
        TrStr tt = Formatter_type_str(self, f->throws_ty);
#line 686 "src/fmt.tr"
        if ((_tr_str_lenv((tt)) > 0LL)) {
#line 686 "src/fmt.tr"
            TrStr _strtmp_t9826 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" throws ", 8LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (tt)); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t9826;
        }
        _tr_str_release(tt);
    }
#line 687 "src/fmt.tr"
    if ((((unsigned long long)(f->ret_ty)) != ((unsigned long long)(0LL)))) {
#line 688 "src/fmt.tr"
        TrStr rt = Formatter_type_str(self, f->ret_ty);
#line 689 "src/fmt.tr"
        if (((_tr_str_lenv((rt)) > 0LL) && (!_tr_str_eqv((rt), (_tr_str_lit_len("void", 4LL)))))) {
#line 689 "src/fmt.tr"
            TrStr _strtmp_t9829 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" -> ", 4LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (rt)); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t9829;
        }
        _tr_str_release(rt);
    }
#line 690 "src/fmt.tr"
    TrStr _trret1313 = _tr_strx_concatv((s), (_tr_str_lit_len(":", 1LL)));
    _tr_str_release(s);
    return _trret1313;
}

__attribute__((hot)) void Formatter_emit_function(Formatter* self, FunctionDef* f) {
#line 693 "src/fmt.tr"
    Formatter_flush_standalone_before(self, f->line);
#line 694 "src/fmt.tr"
    Formatter_emit_decorators(self, f->decorators);
#line 695 "src/fmt.tr"
    ({ TrStr _ord_t9830 = (Formatter_pad(self)); StringBuilder_append(self->out, _ord_t9830); _tr_str_release(_ord_t9830); });
#line 696 "src/fmt.tr"
    ({ TrStr _ord_t9831 = (Formatter_fn_header(self, f)); StringBuilder_append(self->out, _ord_t9831); _tr_str_release(_ord_t9831); });
#line 697 "src/fmt.tr"
    ({ TrStr _ord_t9832 = (Formatter_trailing_for(self, f->line)); StringBuilder_append(self->out, _ord_t9832); _tr_str_release(_ord_t9832); });
#line 698 "src/fmt.tr"
    StringBuilder_append(self->out, _tr_str_lit_len("\n", 1LL));
#line 699 "src/fmt.tr"
    self->indent = (self->indent + 1LL);
#line 700 "src/fmt.tr"
    if ((f->body->stmts->len == 0LL)) {
#line 701 "src/fmt.tr"
        Formatter_line(self, _tr_str_lit_len("pass", 4LL));
    } else {
#line 703 "src/fmt.tr"
        Formatter_emit_block(self, f->body);
    }
#line 704 "src/fmt.tr"
    self->indent = (self->indent - 1LL);
}

__attribute__((hot)) void Formatter_emit_class(Formatter* self, ClassDef* c, TrStr kw) {
#line 707 "src/fmt.tr"
    Formatter_flush_standalone_before(self, c->line);
#line 709 "src/fmt.tr"
    long long nti = 0LL;
#line 710 "src/fmt.tr"
    while ((nti < c->decorators->len)) {
#line 711 "src/fmt.tr"
        if ((_tr_str_eqv((((Decorator*)List_ptr_get(c->decorators, nti))->name), (_tr_str_lit_len("newtype", 7LL))) && (c->fields->len == 1LL))) {
#line 712 "src/fmt.tr"
            long long ntd = 0LL;
#line 713 "src/fmt.tr"
            while ((ntd < c->decorators->len)) {
#line 714 "src/fmt.tr"
                TrStr ntdn = _tr_str_retain(((Decorator*)List_ptr_get(c->decorators, ntd))->name);
#line 715 "src/fmt.tr"
                if (((!_tr_str_eqv((ntdn), (_tr_str_lit_len("newtype", 7LL)))) && (!_tr_str_eqv((ntdn), (_tr_str_lit_len("value_type", 10LL)))))) {
#line 716 "src/fmt.tr"
                    if ((((Decorator*)List_ptr_get(c->decorators, ntd))->args->len > 0LL)) {
#line 716 "src/fmt.tr"
                        ({ TrStr _at_t9833 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("@", 1LL)), (ntdn))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("(", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (Formatter_args_str(self, ((Decorator*)List_ptr_get(c->decorators, ntd))->args)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_line(self, _at_t9833); _tr_str_release(_at_t9833); });
                    } else {
#line 717 "src/fmt.tr"
                        ({ TrStr _at_t9834 = (_tr_strx_concatv((_tr_str_lit_len("@", 1LL)), (ntdn))); Formatter_line(self, _at_t9834); _tr_str_release(_at_t9834); });
                    }
                }
#line 718 "src/fmt.tr"
                ntd = (ntd + 1LL);
                _tr_str_release(ntdn);
            }
#line 719 "src/fmt.tr"
            TrStr nth = _tr_str_lit_len("", 0LL);
#line 720 "src/fmt.tr"
            if (c->is_public) {
#line 720 "src/fmt.tr"
                TrStr _strtmp_t9835 = _tr_str_lit_len("pub ", 4LL);
                _tr_str_release(nth);
                nth = _strtmp_t9835;
            }
#line 721 "src/fmt.tr"
            ({ __auto_type _ord_t9836 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((nth), (_tr_str_lit_len("newtype ", 8LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (c->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" = ", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t9837 = (({ TrStr _tr_cl = (_ord_t9836); TrStr _tr_cr = (Formatter_type_str(self, ((FieldDef*)List_ptr_get(c->fields, 0LL))->ty)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_line(self, _at_t9837); _tr_str_release(_at_t9837); });
#line 722 "src/fmt.tr"
            _tr_str_release(nth);
            return;
        }
#line 723 "src/fmt.tr"
        nti = (nti + 1LL);
    }
#line 724 "src/fmt.tr"
    Formatter_emit_decorators(self, c->decorators);
#line 725 "src/fmt.tr"
    TrStr head = _tr_str_lit_len("", 0LL);
#line 726 "src/fmt.tr"
    if (c->is_public) {
#line 726 "src/fmt.tr"
        TrStr _strtmp_t9838 = _tr_str_lit_len("pub ", 4LL);
        _tr_str_release(head);
        head = _strtmp_t9838;
    }
#line 727 "src/fmt.tr"
    ({ TrStr _ap_t9839 = (kw); TrStr _ap_t9840 = (_tr_str_lit_len(" ", 1LL)); TrStr _ap_t9841 = (c->name); _tr_str_append(&head, _ap_t9839); _tr_str_append(&head, _ap_t9840); _tr_str_append(&head, _ap_t9841); });
#line 728 "src/fmt.tr"
    if ((c->generics->len > 0LL)) {
#line 729 "src/fmt.tr"
        ({ TrStr _ap_t9842 = (_tr_str_lit_len("[", 1LL)); _tr_str_append(&head, _ap_t9842); });
#line 730 "src/fmt.tr"
        long long gi = 0LL;
#line 731 "src/fmt.tr"
        while ((gi < c->generics->len)) {
#line 732 "src/fmt.tr"
            if ((gi > 0LL)) {
#line 732 "src/fmt.tr"
                ({ TrStr _ap_t9843 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&head, _ap_t9843); });
            }
#line 733 "src/fmt.tr"
            ({ TrStr _ap_t9844 = (List_TrStr_get(c->generics, gi)); _tr_str_append(&head, _ap_t9844); _tr_str_release(_ap_t9844); });
#line 734 "src/fmt.tr"
            gi = (gi + 1LL);
        }
#line 735 "src/fmt.tr"
        ({ TrStr _ap_t9845 = (_tr_str_lit_len("]", 1LL)); _tr_str_append(&head, _ap_t9845); });
    }
#line 736 "src/fmt.tr"
    if ((c->base_classes->len > 0LL)) {
#line 737 "src/fmt.tr"
        ({ TrStr _ap_t9846 = (_tr_str_lit_len(" extends ", 9LL)); TrStr _ap_t9847 = (List_TrStr_get(c->base_classes, 0LL)); _tr_str_append(&head, _ap_t9846); _tr_str_append(&head, _ap_t9847); _tr_str_release(_ap_t9847); });
#line 738 "src/fmt.tr"
        long long bi = 1LL;
#line 739 "src/fmt.tr"
        while ((bi < c->base_classes->len)) {
#line 740 "src/fmt.tr"
            ({ TrStr _ap_t9848 = (_tr_str_lit_len(", ", 2LL)); TrStr _ap_t9849 = (List_TrStr_get(c->base_classes, bi)); _tr_str_append(&head, _ap_t9848); _tr_str_append(&head, _ap_t9849); _tr_str_release(_ap_t9849); });
#line 741 "src/fmt.tr"
            bi = (bi + 1LL);
        }
    }
#line 742 "src/fmt.tr"
    if ((c->iface_names->len > 0LL)) {
#line 743 "src/fmt.tr"
        ({ TrStr _ap_t9850 = (_tr_str_lit_len(" implements ", 12LL)); _tr_str_append(&head, _ap_t9850); });
#line 744 "src/fmt.tr"
        long long ii = 0LL;
#line 745 "src/fmt.tr"
        while ((ii < c->iface_names->len)) {
#line 746 "src/fmt.tr"
            if ((ii > 0LL)) {
#line 746 "src/fmt.tr"
                ({ TrStr _ap_t9851 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&head, _ap_t9851); });
            }
#line 747 "src/fmt.tr"
            ({ TrStr _ap_t9852 = (List_TrStr_get(c->iface_names, ii)); _tr_str_append(&head, _ap_t9852); _tr_str_release(_ap_t9852); });
#line 748 "src/fmt.tr"
            ii = (ii + 1LL);
        }
    }
#line 749 "src/fmt.tr"
    ({ TrStr _at_t9853 = (_tr_strx_concatv((head), (_tr_str_lit_len(":", 1LL)))); Formatter_line(self, _at_t9853); _tr_str_release(_at_t9853); });
#line 750 "src/fmt.tr"
    self->indent = (self->indent + 1LL);
#line 751 "src/fmt.tr"
    bool had_body = false;
#line 752 "src/fmt.tr"
    long long fi = 0LL;
#line 753 "src/fmt.tr"
    while ((fi < c->fields->len)) {
#line 754 "src/fmt.tr"
        FieldDef* fld = ((FieldDef*)List_ptr_get(c->fields, fi));
#line 755 "src/fmt.tr"
        TrStr fs = ({ __auto_type _ord_t9854 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("pub ", 4LL)), (fld->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t9854); TrStr _tr_cr = (Formatter_type_str(self, fld->ty)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
#line 756 "src/fmt.tr"
        if ((((unsigned long long)(fld->default_val)) != ((unsigned long long)(0LL)))) {
#line 757 "src/fmt.tr"
            ({ TrStr _ap_t9855 = (_tr_str_lit_len(" = ", 3LL)); TrStr _ap_t9856 = (Formatter_expr_str(self, fld->default_val)); _tr_str_append(&fs, _ap_t9855); _tr_str_append(&fs, _ap_t9856); _tr_str_release(_ap_t9856); });
        }
#line 758 "src/fmt.tr"
        Formatter_line(self, fs);
#line 759 "src/fmt.tr"
        had_body = true;
#line 760 "src/fmt.tr"
        fi = (fi + 1LL);
        _tr_str_release(fs);
    }
#line 761 "src/fmt.tr"
    long long mi = 0LL;
#line 762 "src/fmt.tr"
    while ((mi < c->methods->len)) {
#line 763 "src/fmt.tr"
        Formatter_emit_function(self, ((FunctionDef*)List_ptr_get(c->methods, mi)));
#line 764 "src/fmt.tr"
        had_body = true;
#line 765 "src/fmt.tr"
        mi = (mi + 1LL);
    }
#line 766 "src/fmt.tr"
    if ((!had_body)) {
#line 767 "src/fmt.tr"
        Formatter_line(self, _tr_str_lit_len("pass", 4LL));
    }
#line 768 "src/fmt.tr"
    self->indent = (self->indent - 1LL);
    _tr_str_release(head);
}

__attribute__((hot)) void Formatter_emit_enum(Formatter* self, EnumDef* e) {
#line 771 "src/fmt.tr"
    Formatter_flush_standalone_before(self, e->line);
#line 772 "src/fmt.tr"
    Formatter_emit_decorators(self, e->decorators);
#line 773 "src/fmt.tr"
    TrStr head = _tr_str_lit_len("", 0LL);
#line 774 "src/fmt.tr"
    if (e->is_public) {
#line 774 "src/fmt.tr"
        TrStr _strtmp_t9857 = _tr_str_lit_len("pub ", 4LL);
        _tr_str_release(head);
        head = _strtmp_t9857;
    }
#line 775 "src/fmt.tr"
    ({ TrStr _ap_t9858 = (_tr_str_lit_len("enum ", 5LL)); TrStr _ap_t9859 = (e->name); _tr_str_append(&head, _ap_t9858); _tr_str_append(&head, _ap_t9859); });
#line 776 "src/fmt.tr"
    if ((e->generics->len > 0LL)) {
#line 777 "src/fmt.tr"
        ({ TrStr _ap_t9860 = (_tr_str_lit_len("[", 1LL)); _tr_str_append(&head, _ap_t9860); });
#line 778 "src/fmt.tr"
        long long gi = 0LL;
#line 779 "src/fmt.tr"
        while ((gi < e->generics->len)) {
#line 780 "src/fmt.tr"
            if ((gi > 0LL)) {
#line 780 "src/fmt.tr"
                ({ TrStr _ap_t9861 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&head, _ap_t9861); });
            }
#line 781 "src/fmt.tr"
            ({ TrStr _ap_t9862 = (List_TrStr_get(e->generics, gi)); _tr_str_append(&head, _ap_t9862); _tr_str_release(_ap_t9862); });
#line 782 "src/fmt.tr"
            gi = (gi + 1LL);
        }
#line 783 "src/fmt.tr"
        ({ TrStr _ap_t9863 = (_tr_str_lit_len("]", 1LL)); _tr_str_append(&head, _ap_t9863); });
    }
#line 784 "src/fmt.tr"
    ({ TrStr _at_t9864 = (_tr_strx_concatv((head), (_tr_str_lit_len(":", 1LL)))); Formatter_line(self, _at_t9864); _tr_str_release(_at_t9864); });
#line 785 "src/fmt.tr"
    self->indent = (self->indent + 1LL);
#line 786 "src/fmt.tr"
    long long vi = 0LL;
#line 787 "src/fmt.tr"
    while ((vi < e->variants->len)) {
#line 788 "src/fmt.tr"
        VariantDef* v = ((VariantDef*)List_ptr_get(e->variants, vi));
#line 789 "src/fmt.tr"
        if ((v->fields->len > 0LL)) {
#line 790 "src/fmt.tr"
            ({ __auto_type _ord_t9865 = (_tr_strx_concatv((v->name), (_tr_str_lit_len("(", 1LL)))); TrStr _at_t9866 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t9865); TrStr _tr_cr = (Formatter_params_str(self, v->fields)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_line(self, _at_t9866); _tr_str_release(_at_t9866); });
        } else {
#line 792 "src/fmt.tr"
            ({ TrStr _apt_t9867 = _tr_str_retain(v->name); Formatter_line(self, _apt_t9867); _tr_str_release(_apt_t9867); });
        }
#line 793 "src/fmt.tr"
        vi = (vi + 1LL);
    }
#line 794 "src/fmt.tr"
    long long mi = 0LL;
#line 795 "src/fmt.tr"
    while ((mi < e->methods->len)) {
#line 796 "src/fmt.tr"
        Formatter_emit_function(self, ((FunctionDef*)List_ptr_get(e->methods, mi)));
#line 797 "src/fmt.tr"
        mi = (mi + 1LL);
    }
#line 798 "src/fmt.tr"
    self->indent = (self->indent - 1LL);
    _tr_str_release(head);
}

__attribute__((hot)) void Formatter_emit_interface(Formatter* self, InterfaceDef* it) {
#line 801 "src/fmt.tr"
    Formatter_flush_standalone_before(self, it->line);
#line 802 "src/fmt.tr"
    TrStr head = _tr_str_lit_len("", 0LL);
#line 803 "src/fmt.tr"
    if (it->is_public) {
#line 803 "src/fmt.tr"
        TrStr _strtmp_t9868 = _tr_str_lit_len("pub ", 4LL);
        _tr_str_release(head);
        head = _strtmp_t9868;
    }
#line 804 "src/fmt.tr"
    ({ TrStr _ap_t9869 = (_tr_str_lit_len("interface ", 10LL)); TrStr _ap_t9870 = (it->name); _tr_str_append(&head, _ap_t9869); _tr_str_append(&head, _ap_t9870); });
#line 805 "src/fmt.tr"
    if ((it->generics->len > 0LL)) {
#line 806 "src/fmt.tr"
        ({ TrStr _ap_t9871 = (_tr_str_lit_len("[", 1LL)); _tr_str_append(&head, _ap_t9871); });
#line 807 "src/fmt.tr"
        long long gi = 0LL;
#line 808 "src/fmt.tr"
        while ((gi < it->generics->len)) {
#line 809 "src/fmt.tr"
            if ((gi > 0LL)) {
#line 809 "src/fmt.tr"
                ({ TrStr _ap_t9872 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&head, _ap_t9872); });
            }
#line 810 "src/fmt.tr"
            ({ TrStr _ap_t9873 = (List_TrStr_get(it->generics, gi)); _tr_str_append(&head, _ap_t9873); _tr_str_release(_ap_t9873); });
#line 811 "src/fmt.tr"
            gi = (gi + 1LL);
        }
#line 812 "src/fmt.tr"
        ({ TrStr _ap_t9874 = (_tr_str_lit_len("]", 1LL)); _tr_str_append(&head, _ap_t9874); });
    }
#line 813 "src/fmt.tr"
    ({ TrStr _at_t9875 = (_tr_strx_concatv((head), (_tr_str_lit_len(":", 1LL)))); Formatter_line(self, _at_t9875); _tr_str_release(_at_t9875); });
#line 814 "src/fmt.tr"
    self->indent = (self->indent + 1LL);
#line 815 "src/fmt.tr"
    long long mi = 0LL;
#line 816 "src/fmt.tr"
    while ((mi < it->methods->len)) {
#line 817 "src/fmt.tr"
        Formatter_emit_function(self, ((FunctionDef*)List_ptr_get(it->methods, mi)));
#line 818 "src/fmt.tr"
        mi = (mi + 1LL);
    }
#line 819 "src/fmt.tr"
    if ((it->methods->len == 0LL)) {
#line 819 "src/fmt.tr"
        Formatter_line(self, _tr_str_lit_len("pass", 4LL));
    }
#line 820 "src/fmt.tr"
    self->indent = (self->indent - 1LL);
    _tr_str_release(head);
}

__attribute__((hot)) void Formatter_emit_decl(Formatter* self, Decl* dp) {
#line 823 "src/fmt.tr"
    __auto_type _t9876 = _TR_PTR_DEREF(dp);
    if (_t9876.tag == Decl_DFunction) {
        __auto_type f = _t9876.data.DFunction.func;
        Formatter_emit_function(self, f);
    } else if (_t9876.tag == Decl_DDecoratorDef) {
        __auto_type f = _t9876.data.DDecoratorDef.func;
#line 826 "src/fmt.tr"
        Formatter_flush_standalone_before(self, f->line);
#line 829 "src/fmt.tr"
        ({ TrStr _at_t9877 = (({ TrStr _tr_cr = (Formatter_fn_header(self, f)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("decorator ", 10LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_line(self, _at_t9877); _tr_str_release(_at_t9877); });
#line 830 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 831 "src/fmt.tr"
        if ((f->body->stmts->len == 0LL)) {
#line 831 "src/fmt.tr"
            Formatter_line(self, _tr_str_lit_len("pass", 4LL));
        } else {
#line 832 "src/fmt.tr"
            Formatter_emit_block(self, f->body);
        }
#line 833 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t9876.tag == Decl_DClass) {
        __auto_type c = _t9876.data.DClass.cls;
        Formatter_emit_class(self, c, _tr_str_lit_len("class", 5LL));
    } else if (_t9876.tag == Decl_DActor) {
        __auto_type c = _t9876.data.DActor.cls;
        Formatter_emit_class(self, c, _tr_str_lit_len("actor", 5LL));
    } else if (_t9876.tag == Decl_DEnum) {
        __auto_type e = _t9876.data.DEnum.enm;
        Formatter_emit_enum(self, e);
    } else if (_t9876.tag == Decl_DInterface) {
        __auto_type it = _t9876.data.DInterface.iface;
        Formatter_emit_interface(self, it);
    } else if (_t9876.tag == Decl_DExtend) {
        __auto_type target = _t9876.data.DExtend.target;
__auto_type methods = _t9876.data.DExtend.methods;
#line 839 "src/fmt.tr"
        ({ TrStr _at_t9878 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("extend ", 7LL)), (target))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_line(self, _at_t9878); _tr_str_release(_at_t9878); });
#line 840 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 841 "src/fmt.tr"
        long long mi = 0LL;
#line 842 "src/fmt.tr"
        while ((mi < methods->len)) {
#line 843 "src/fmt.tr"
            Formatter_emit_function(self, ((FunctionDef*)List_ptr_get(methods, mi)));
#line 844 "src/fmt.tr"
            mi = (mi + 1LL);
        }
#line 845 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t9876.tag == Decl_DImport) {
        __auto_type path = _t9876.data.DImport.path;
__auto_type alias = _t9876.data.DImport.alias;
#line 847 "src/fmt.tr"
        if ((_tr_str_lenv((alias)) > 0LL)) {
#line 847 "src/fmt.tr"
            ({ TrStr _at_t9879 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("import ", 7LL)), (path))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" as ", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (alias)); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_line(self, _at_t9879); _tr_str_release(_at_t9879); });
        } else {
#line 848 "src/fmt.tr"
            ({ TrStr _at_t9880 = (_tr_strx_concatv((_tr_str_lit_len("import ", 7LL)), (path))); Formatter_line(self, _at_t9880); _tr_str_release(_at_t9880); });
        }
    } else if (_t9876.tag == Decl_DFromImport) {
        __auto_type path = _t9876.data.DFromImport.path;
__auto_type items = _t9876.data.DFromImport.items;
#line 850 "src/fmt.tr"
        TrStr s = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("from ", 5LL)), (path))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" import ", 8LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 851 "src/fmt.tr"
        long long i = 0LL;
#line 852 "src/fmt.tr"
        while ((i < items->len)) {
#line 853 "src/fmt.tr"
            if ((i > 0LL)) {
#line 853 "src/fmt.tr"
                TrStr _strtmp_t9882 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
                _tr_str_release(s);
                s = _strtmp_t9882;
            }
#line 854 "src/fmt.tr"
            ImportItem* it = ((ImportItem*)List_ptr_get(items, i));
#line 855 "src/fmt.tr"
            ({ TrStr _ap_t9883 = (it->name); _tr_str_append(&s, _ap_t9883); });
#line 856 "src/fmt.tr"
            if ((_tr_str_lenv((it->alias)) > 0LL)) {
#line 856 "src/fmt.tr"
                TrStr _strtmp_t9886 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" as ", 4LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (it->alias)); _tr_str_release(_tr_cl); _tr_cres; });
                _tr_str_release(s);
                s = _strtmp_t9886;
            }
#line 857 "src/fmt.tr"
            i = (i + 1LL);
        }
#line 858 "src/fmt.tr"
        Formatter_line(self, s);
        _tr_str_release(s);
    } else if (_t9876.tag == Decl_DExtern) {
        __auto_type abi = _t9876.data.DExtern.abi;
__auto_type functions = _t9876.data.DExtern.functions;
#line 860 "src/fmt.tr"
        ({ TrStr _at_t9887 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("extern \"", 8LL)), (abi))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("\":", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_line(self, _at_t9887); _tr_str_release(_at_t9887); });
#line 861 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 862 "src/fmt.tr"
        long long fi = 0LL;
#line 863 "src/fmt.tr"
        while ((fi < functions->len)) {
#line 864 "src/fmt.tr"
            ({ TrStr _at_t9888 = (Formatter_fn_header_no_colon(self, ((FunctionDef*)List_ptr_get(functions, fi)))); Formatter_line(self, _at_t9888); _tr_str_release(_at_t9888); });
#line 865 "src/fmt.tr"
            fi = (fi + 1LL);
        }
#line 866 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t9876.tag == Decl_DTypeAlias) {
        __auto_type name = _t9876.data.DTypeAlias.name;
__auto_type target = _t9876.data.DTypeAlias.target;
#line 868 "src/fmt.tr"
        ({ TrStr _at_t9889 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("type ", 5LL)), (name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" = ", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (Formatter_type_str(self, target)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_line(self, _at_t9889); _tr_str_release(_at_t9889); });
    } else if (_t9876.tag == Decl_DTopLevelStmt) {
        __auto_type s = _t9876.data.DTopLevelStmt.stmt;
#line 870 "src/fmt.tr"
        Formatter_emit_stmt(self, s, 0LL);
    } else if (1) {
        __auto_type _ = _t9876;
        /* pass */
    }
}

__attribute__((hot)) TrStr Formatter_fn_header_no_colon(Formatter* self, FunctionDef* f) {
#line 875 "src/fmt.tr"
    TrStr h = Formatter_fn_header(self, f);
#line 876 "src/fmt.tr"
    if (((_tr_str_lenv((h)) > 0LL) && ({ __auto_type _ord_t9890 = ((_tr_str_lenv((h)) - 1LL)); __auto_type _ord_t9891 = (_tr_str_lenv((h))); __auto_type _wr = (({ TrStr _cmpa_t9892 = (_tr_str_slicev((h), _ord_t9890, _ord_t9891)); TrStr _cmpb_t9893 = (_tr_str_lit_len(":", 1LL)); _Bool _cmpr_t9894 = _tr_str_eqv(_cmpa_t9892, _cmpb_t9893); _tr_str_release(_cmpa_t9892); _cmpr_t9894; })); _wr; }))) {
#line 877 "src/fmt.tr"
        TrStr _trret1314 = _tr_str_slicev((h), 0LL, (_tr_str_lenv((h)) - 1LL));
        _tr_str_release(h);
        return _trret1314;
    }
#line 878 "src/fmt.tr"
    TrStr _trret1315 = h;
    /* pass */
    return _trret1315;
}

__attribute__((hot)) bool Formatter_is_block_decl(Formatter* self, Decl* dp) {
#line 883 "src/fmt.tr"
    __auto_type _t9895 = _TR_PTR_DEREF(dp);
    if (_t9895.tag == Decl_DFunction) {
        __auto_type _ = _t9895.data.DFunction.func;
        return true;
    } else if (_t9895.tag == Decl_DDecoratorDef) {
        __auto_type _ = _t9895.data.DDecoratorDef.func;
        return true;
    } else if (_t9895.tag == Decl_DClass) {
        __auto_type bc = _t9895.data.DClass.cls;
#line 888 "src/fmt.tr"
        long long bci = 0LL;
#line 889 "src/fmt.tr"
        while ((bci < bc->decorators->len)) {
#line 890 "src/fmt.tr"
            if (_tr_str_eqv((((Decorator*)List_ptr_get(bc->decorators, bci))->name), (_tr_str_lit_len("newtype", 7LL)))) {
#line 890 "src/fmt.tr"
                return false;
            }
#line 891 "src/fmt.tr"
            bci = (bci + 1LL);
        }
#line 892 "src/fmt.tr"
        return true;
    } else if (_t9895.tag == Decl_DActor) {
        __auto_type _ = _t9895.data.DActor.cls;
        return true;
    } else if (_t9895.tag == Decl_DEnum) {
        __auto_type _ = _t9895.data.DEnum.enm;
        return true;
    } else if (_t9895.tag == Decl_DInterface) {
        __auto_type _ = _t9895.data.DInterface.iface;
        return true;
    } else if (_t9895.tag == Decl_DExtend) {
        return true;
    } else if (_t9895.tag == Decl_DExtern) {
        return true;
    } else if (1) {
        __auto_type _ = _t9895;
        return false;
    }
}

__attribute__((hot)) TrStr Formatter_format_program(Formatter* self, Program* prog) {
#line 901 "src/fmt.tr"
    long long i = 0LL;
#line 902 "src/fmt.tr"
    while ((i < prog->decls->len)) {
#line 903 "src/fmt.tr"
        Decl* dp = ((Decl*)List_ptr_get(prog->decls, i));
#line 906 "src/fmt.tr"
        if ((((i > 0LL) && Formatter_is_block_decl(self, dp)) && (self->out->buf->len > 0LL))) {
#line 907 "src/fmt.tr"
            StringBuilder_append(self->out, _tr_str_lit_len("\n", 1LL));
        }
#line 910 "src/fmt.tr"
        if ((i < self->decl_lines->len)) {
#line 910 "src/fmt.tr"
            Formatter_flush_standalone_before(self, List_i64_get(self->decl_lines, i));
        }
#line 911 "src/fmt.tr"
        Formatter_emit_decl(self, dp);
#line 912 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 913 "src/fmt.tr"
    Formatter_flush_remaining(self);
#line 914 "src/fmt.tr"
    return ({ StringObj* _uf_t9896 = (StringBuilder_to_string(self->out)); __auto_type _wr = (StringObj_as_str(_uf_t9896)); { if (_uf_t9896) { if (_uf_t9896->data) _tr_free(_uf_t9896->data); _tr_free(_uf_t9896); } } _wr; });
}

__attribute__((hot)) TrStr fmt_int_lit(long long v) {
#line 23 "src/fmt.tr"
    if ((v >= 0LL)) {
#line 23 "src/fmt.tr"
        return _tr_str_wrap(_tr_int_to_str((long long)(v)));
    }
#line 24 "src/fmt.tr"
    unsigned long long u = ((unsigned long long)(v));
#line 25 "src/fmt.tr"
    TrStr digits = _tr_str_lit_len("", 0LL);
#line 26 "src/fmt.tr"
    while ((u > ((unsigned long long)(0LL)))) {
#line 27 "src/fmt.tr"
        long long d = ((long long)(_tr_umod((unsigned long long)(u), (unsigned long long)(((unsigned long long)(10LL))))));
#line 28 "src/fmt.tr"
        TrStr _strtmp_t9897 = ({ TrStr _tr_cl = (_tr_str_slicev((_tr_str_lit_len("0123456789", 10LL)), d, (d + 1LL))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (digits)); _tr_str_release(_tr_cl); _tr_cres; });
        _tr_str_release(digits);
        digits = _strtmp_t9897;
#line 29 "src/fmt.tr"
        u = _tr_udiv((unsigned long long)(u), (unsigned long long)(((unsigned long long)(10LL))));
    }
#line 30 "src/fmt.tr"
    TrStr _trret1271 = digits;
    /* pass */
    return _trret1271;
}

__attribute__((hot)) TrStr fmt_hex_escape(long long c) {
#line 34 "src/fmt.tr"
    TrStr h = _tr_str_lit_len("0123456789abcdef", 16LL);
#line 35 "src/fmt.tr"
    TrStr _trret1272 = ({ __auto_type _ord_t9898 = (({ TrStr _tr_cr = (_tr_str_slicev((h), _tr_idiv((long long)(c), (long long)(16LL)), (_tr_idiv((long long)(c), (long long)(16LL)) + 1LL))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("\\x", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t9898); TrStr _tr_cr = (_tr_str_slicev((h), _tr_imod((long long)(c), (long long)(16LL)), (_tr_imod((long long)(c), (long long)(16LL)) + 1LL))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
    _tr_str_release(h);
    return _trret1272;
}

