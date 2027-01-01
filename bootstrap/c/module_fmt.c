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
    { void* _cfn_t9983 = (void*)(((List_i64*)_tr_coll_retain(c_lines))); void* _cfo_t9983 = (void*)(f->c_lines); f->c_lines = (List_i64*)_cfn_t9983; _tr_ar_coll(_cfo_t9983, ({ static const _TrDropDesc _tdd_t9982 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t9982; })); }
#line 55 "src/fmt.tr"
    { void* _cfn_t9985 = (void*)(((List_TrStr*)_tr_coll_retain(c_texts))); void* _cfo_t9985 = (void*)(f->c_texts); f->c_texts = (List_TrStr*)_cfn_t9985; _tr_ar_coll(_cfo_t9985, ({ static const _TrDropDesc _tdd_t9984 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t9984; })); }
#line 56 "src/fmt.tr"
    { void* _cfn_t9987 = (void*)(((List_bool*)_tr_coll_retain(c_trailing))); void* _cfo_t9987 = (void*)(f->c_trailing); f->c_trailing = (List_bool*)_cfn_t9987; _tr_ar_coll(_cfo_t9987, ({ static const _TrDropDesc _tdd_t9986 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t9986; })); }
#line 57 "src/fmt.tr"
    f->ci = 0LL;
#line 58 "src/fmt.tr"
    f->unsupported = false;
#line 59 "src/fmt.tr"
    f->in_fstring = false;
#line 60 "src/fmt.tr"
    { void* _cfn_t9989 = (void*)((void*)List_i64_new()); void* _cfo_t9989 = (void*)(f->decl_lines); f->decl_lines = (List_i64*)_cfn_t9989; _tr_ar_coll(_cfo_t9989, ({ static const _TrDropDesc _tdd_t9988 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t9988; })); }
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
    return ({ StringObj* _uf_t9990 = (StringBuilder_to_string(sb)); __auto_type _wr = (StringObj_as_str(_uf_t9990)); { if (_uf_t9990) { if (_uf_t9990->data) _tr_free(_uf_t9990->data); _tr_free(_uf_t9990); } } _wr; });
}

__attribute__((hot)) void Formatter_line(Formatter* self, TrStr text) {
#line 73 "src/fmt.tr"
    ({ TrStr _ord_t9991 = (Formatter_pad(self)); StringBuilder_append(self->out, _ord_t9991); _tr_str_release(_ord_t9991); });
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
            ({ TrStr _ord_t9992 = (Formatter_pad(self)); StringBuilder_append(self->out, _ord_t9992); _tr_str_release(_ord_t9992); });
#line 88 "src/fmt.tr"
            StringBuilder_append(self->out, _tr_str_lit_len("#", 1LL));
#line 89 "src/fmt.tr"
            ({ TrStr _ord_t9993 = (List_TrStr_get(self->c_texts, self->ci)); StringBuilder_append(self->out, _ord_t9993); _tr_str_release(_ord_t9993); });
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
                ({ TrStr _ord_t9994 = (Formatter_pad(self)); StringBuilder_append(self->out, _ord_t9994); _tr_str_release(_ord_t9994); });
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
            TrStr _trret1313 = _tr_strx_concatv((_tr_str_lit_len("  #", 3LL)), (txt));
            _tr_str_release(txt);
            return _trret1313;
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
            ({ TrStr _sbt_t9995 = (fmt_hex_escape(c)); StringBuilder_append(sb, _sbt_t9995); _tr_str_release(_sbt_t9995); });
        } else {
#line 138 "src/fmt.tr"
            StringBuilder_append_char(sb, c);
        }
#line 139 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 140 "src/fmt.tr"
    return ({ StringObj* _uf_t9996 = (StringBuilder_to_string(sb)); __auto_type _wr = (StringObj_as_str(_uf_t9996)); { if (_uf_t9996) { if (_uf_t9996->data) _tr_free(_uf_t9996->data); _tr_free(_uf_t9996); } } _wr; });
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
    return ({ StringObj* _uf_t9997 = (StringBuilder_to_string(sb)); __auto_type _wr = (StringObj_as_str(_uf_t9997)); { if (_uf_t9997) { if (_uf_t9997->data) _tr_free(_uf_t9997->data); _tr_free(_uf_t9997); } } _wr; });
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
            ({ TrStr _sbt_t9998 = (fmt_hex_escape(c)); StringBuilder_append(sb, _sbt_t9998); _tr_str_release(_sbt_t9998); });
        } else {
#line 170 "src/fmt.tr"
            StringBuilder_append_char(sb, c);
        }
#line 171 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 172 "src/fmt.tr"
    return ({ StringObj* _uf_t9999 = (StringBuilder_to_string(sb)); __auto_type _wr = (StringObj_as_str(_uf_t9999)); { if (_uf_t9999) { if (_uf_t9999->data) _tr_free(_uf_t9999->data); _tr_free(_uf_t9999); } } _wr; });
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
        TrStr _trret1314 = ({ TrStr _tr_cr = (Formatter_type_str(self, ((AstType**)List_ptr_get(ty->args, 0LL)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("ref ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        return _trret1314;
    }
#line 181 "src/fmt.tr"
    if ((_tr_str_eqv((ty->name), (_tr_str_lit_len("mut_ref", 7LL))) && (ty->args->len == 1LL))) {
#line 182 "src/fmt.tr"
        TrStr _trret1315 = ({ TrStr _tr_cr = (Formatter_type_str(self, ((AstType**)List_ptr_get(ty->args, 0LL)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("mut ref ", 8LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        return _trret1315;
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
                ({ TrStr _ap_t10000 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&ts, _ap_t10000); });
            }
#line 188 "src/fmt.tr"
            ({ TrStr _ap_t10001 = (Formatter_type_str(self, ((AstType**)List_ptr_get(ty->args, ti)))); _tr_str_append(&ts, _ap_t10001); _tr_str_release(_ap_t10001); });
#line 189 "src/fmt.tr"
            ti = (ti + 1LL);
        }
#line 190 "src/fmt.tr"
        TrStr _trret1316 = _tr_strx_concatv((ts), (_tr_str_lit_len(")", 1LL)));
        _tr_str_release(ts);
        return _trret1316;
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
                ({ TrStr _ap_t10002 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&ds, _ap_t10002); });
            }
#line 197 "src/fmt.tr"
            ({ TrStr _ap_t10003 = (Formatter_type_str(self, ((AstType**)List_ptr_get(ty->args, di)))); _tr_str_append(&ds, _ap_t10003); _tr_str_release(_ap_t10003); });
#line 198 "src/fmt.tr"
            di = (di + 1LL);
        }
#line 199 "src/fmt.tr"
        ({ TrStr _ap_t10004 = (_tr_str_lit_len(")", 1LL)); _tr_str_append(&ds, _ap_t10004); });
#line 200 "src/fmt.tr"
        if ((ty->args->len > 0LL)) {
#line 201 "src/fmt.tr"
            TrStr rt = Formatter_type_str(self, ((AstType**)List_ptr_get(ty->args, (ty->args->len - 1LL))));
#line 202 "src/fmt.tr"
            if (((_tr_str_lenv((rt)) > 0LL) && (!_tr_str_eqv((rt), (_tr_str_lit_len("void", 4LL)))))) {
#line 202 "src/fmt.tr"
                ({ TrStr _ap_t10005 = (_tr_str_lit_len(" -> ", 4LL)); TrStr _ap_t10006 = (rt); _tr_str_append(&ds, _ap_t10005); _tr_str_append(&ds, _ap_t10006); });
            }
            _tr_str_release(rt);
        }
#line 203 "src/fmt.tr"
        TrStr _trret1317 = ds;
        /* pass */
        return _trret1317;
    }
#line 204 "src/fmt.tr"
    TrStr s = _tr_str_retain(ty->name);
#line 205 "src/fmt.tr"
    if ((ty->args->len > 0LL)) {
#line 206 "src/fmt.tr"
        TrStr _strtmp_t10008 = _tr_strx_concatv((s), (_tr_str_lit_len("[", 1LL)));
        _tr_str_release(s);
        s = _strtmp_t10008;
#line 207 "src/fmt.tr"
        long long i = 0LL;
#line 208 "src/fmt.tr"
        while ((i < ty->args->len)) {
#line 209 "src/fmt.tr"
            if ((i > 0LL)) {
#line 209 "src/fmt.tr"
                TrStr _strtmp_t10010 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
                _tr_str_release(s);
                s = _strtmp_t10010;
            }
#line 210 "src/fmt.tr"
            TrStr _strtmp_t10012 = ({ TrStr _tr_cr = (Formatter_type_str(self, ((AstType**)List_ptr_get(ty->args, i)))); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t10012;
#line 211 "src/fmt.tr"
            i = (i + 1LL);
        }
#line 212 "src/fmt.tr"
        TrStr _strtmp_t10014 = _tr_strx_concatv((s), (_tr_str_lit_len("]", 1LL)));
        _tr_str_release(s);
        s = _strtmp_t10014;
    }
#line 213 "src/fmt.tr"
    if ((_tr_str_lenv((ty->from_param)) > 0LL)) {
#line 214 "src/fmt.tr"
        TrStr _strtmp_t10017 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" from ", 6LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (ty->from_param)); _tr_str_release(_tr_cl); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t10017;
    }
#line 215 "src/fmt.tr"
    TrStr _trret1318 = s;
    /* pass */
    return _trret1318;
}

__attribute__((hot)) bool Formatter_needs_parens(Formatter* self, Expr* e) {
#line 221 "src/fmt.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 221 "src/fmt.tr"
        return false;
    }
#line 222 "src/fmt.tr"
    __auto_type _t10018 = _TR_PTR_DEREF(e);
    if (_t10018.tag == Expr_EBinOp) {
        return true;
    } else if (_t10018.tag == Expr_EUnaryOp) {
        return true;
    } else if (_t10018.tag == Expr_EIfElse) {
        return true;
    } else if (_t10018.tag == Expr_ETuple) {
        __auto_type _ = _t10018.data.ETuple.items;
        return true;
    } else if (_t10018.tag == Expr_ERange) {
        return true;
    } else if (_t10018.tag == Expr_ECast) {
        return true;
    } else if (1) {
        __auto_type _ = _t10018;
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
            TrStr _strtmp_t10020 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
            _tr_str_release(s);
            s = _strtmp_t10020;
        }
#line 241 "src/fmt.tr"
        TrStr _strtmp_t10022 = ({ TrStr _tr_cr = (Formatter_expr_str(self, ((Expr*)List_ptr_get(args, i)))); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t10022;
#line 242 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 243 "src/fmt.tr"
    TrStr _trret1319 = s;
    /* pass */
    return _trret1319;
}

__attribute__((hot)) TrStr Formatter_expr_str(Formatter* self, Expr* e) {
#line 246 "src/fmt.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 246 "src/fmt.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 247 "src/fmt.tr"
    __auto_type _t10023 = _TR_PTR_DEREF(e);
    if (_t10023.tag == Expr_ELitInt) {
        __auto_type v = _t10023.data.ELitInt.val;
        return fmt_int_lit(v);
    } else if (_t10023.tag == Expr_ELitFloat) {
        __auto_type v = _t10023.data.ELitFloat.val;
        return _tr_str_wrap(_tr_float_to_str((double)(v)));
    } else if (_t10023.tag == Expr_ELitStr) {
        __auto_type v = _t10023.data.ELitStr.val;
#line 254 "src/fmt.tr"
        if (self->in_fstring) {
#line 255 "src/fmt.tr"
            TrStr _trret1320 = ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_escape_str_sq(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("'", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
            return _trret1320;
        }
#line 256 "src/fmt.tr"
        TrStr _trret1321 = ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_escape_str(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("\"", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("\"", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret1321;
    } else if (_t10023.tag == Expr_ELitBool) {
        __auto_type b = _t10023.data.ELitBool.val;
#line 258 "src/fmt.tr"
        if (b) {
#line 258 "src/fmt.tr"
            return _tr_str_lit_len("True", 4LL);
        }
#line 259 "src/fmt.tr"
        return _tr_str_lit_len("False", 5LL);
    } else if (_t10023.tag == Expr_ELitChar) {
        __auto_type v = _t10023.data.ELitChar.val;
        return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_escape_char(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("'", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t10023.tag == Expr_ELitBytes) {
        __auto_type v = _t10023.data.ELitBytes.val;
        TrStr _trret1322 = ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_escape_str(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("b\"", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("\"", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret1322;
    } else if (_t10023.tag == Expr_ERawStr) {
        __auto_type v = _t10023.data.ERawStr.val;
        TrStr _trret1323 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("r\"", 2LL)), (v))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("\"", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret1323;
    } else if (_t10023.tag == Expr_ELitNone) {
        return _tr_str_lit_len("None", 4LL);
    } else if (_t10023.tag == Expr_EIdent) {
        __auto_type nm = _t10023.data.EIdent.name;
        TrStr _trret1324 = _tr_str_retain(nm);
        return _trret1324;
    } else if (_t10023.tag == Expr_EBinOp) {
        __auto_type op = _t10023.data.EBinOp.op;
__auto_type l = _t10023.data.EBinOp.left;
__auto_type r = _t10023.data.EBinOp.right;
#line 266 "src/fmt.tr"
        TrStr _trret1325 = ({ __auto_type _ord_t10024 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (Formatter_operand_str(self, l)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (op)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t10024); TrStr _tr_cr = (Formatter_operand_str(self, r)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
        return _trret1325;
    } else if (_t10023.tag == Expr_EUnaryOp) {
        __auto_type op = _t10023.data.EUnaryOp.op;
__auto_type x = _t10023.data.EUnaryOp.expr;
#line 268 "src/fmt.tr"
        if (_tr_str_eqv((op), (_tr_str_lit_len("not", 3LL)))) {
#line 268 "src/fmt.tr"
            TrStr _trret1326 = ({ TrStr _tr_cr = (Formatter_operand_str(self, x)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("not ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
            return _trret1326;
        }
#line 269 "src/fmt.tr"
        TrStr _trret1327 = ({ TrStr _tr_cr = (Formatter_operand_str(self, x)); TrStr _tr_cres = _tr_strx_concatv((op), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        return _trret1327;
    } else if (_t10023.tag == Expr_ECall) {
        __auto_type callee = _t10023.data.ECall.callee;
__auto_type args = _t10023.data.ECall.args;
#line 271 "src/fmt.tr"
        return ({ __auto_type _ord_t10025 = (({ TrStr _tr_cl = (Formatter_expr_str(self, callee)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("(", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t10025); TrStr _tr_cr = (Formatter_args_str(self, args)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
    } else if (_t10023.tag == Expr_EMethodCall) {
        __auto_type obj = _t10023.data.EMethodCall.obj;
__auto_type m = _t10023.data.EMethodCall.method;
__auto_type args = _t10023.data.EMethodCall.args;
#line 273 "src/fmt.tr"
        TrStr _trret1328 = ({ __auto_type _ord_t10026 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (Formatter_operand_str(self, obj)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (m)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("(", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t10026); TrStr _tr_cr = (Formatter_args_str(self, args)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
        return _trret1328;
    } else if (_t10023.tag == Expr_EPropAccess) {
        __auto_type obj = _t10023.data.EPropAccess.obj;
__auto_type p = _t10023.data.EPropAccess.prop;
#line 275 "src/fmt.tr"
        TrStr _trret1329 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (Formatter_operand_str(self, obj)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (p)); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret1329;
    } else if (_t10023.tag == Expr_EIndex) {
        __auto_type obj = _t10023.data.EIndex.obj;
__auto_type idx = _t10023.data.EIndex._tr_v_index;
#line 277 "src/fmt.tr"
        __auto_type _t10027 = _TR_PTR_DEREF(idx);
        if (_t10027.tag == Expr_ETuple) {
            __auto_type _ft = _t10027.data.ETuple.items;
#line 279 "src/fmt.tr"
            if ((_ft->len == 1LL)) {
#line 280 "src/fmt.tr"
                __auto_type _t10028 = _TR_PTR_DEREF(((Expr*)List_ptr_get(_ft, 0LL)));
                if (_t10028.tag == Expr_ETuple) {
                    __auto_type _ = _t10028.data.ETuple.items;
                    return ({ __auto_type _ord_t10029 = (({ TrStr _tr_cl = (Formatter_operand_str(self, obj)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("[", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t10029); TrStr _tr_cr = (Formatter_expr_str(self, ((Expr*)List_ptr_get(_ft, 0LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("]", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
                } else if (1) {
                    __auto_type _ = _t10028;
                    /* pass */
                }
            }
        } else if (1) {
            __auto_type _ = _t10027;
            /* pass */
        }
#line 284 "src/fmt.tr"
        return ({ __auto_type _ord_t10030 = (({ TrStr _tr_cl = (Formatter_operand_str(self, obj)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("[", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t10030); TrStr _tr_cr = (Formatter_expr_str(self, idx)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("]", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
    } else if (_t10023.tag == Expr_ECast) {
        __auto_type x = _t10023.data.ECast.expr;
__auto_type ty = _t10023.data.ECast.ty;
#line 286 "src/fmt.tr"
        return ({ __auto_type _ord_t10031 = (({ TrStr _tr_cl = (Formatter_operand_str(self, x)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" as ", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t10031); TrStr _tr_cr = (Formatter_type_str(self, ty)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
    } else if (_t10023.tag == Expr_EFString) {
        __auto_type parts = _t10023.data.EFString.parts;
        return Formatter_fstring_str(self, parts);
    } else if (_t10023.tag == Expr_ETryExpr) {
        __auto_type x = _t10023.data.ETryExpr.expr;
        return ({ TrStr _tr_cl = (Formatter_operand_str(self, x)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("?", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t10023.tag == Expr_EClosure) {
        __auto_type params = _t10023.data.EClosure.params;
__auto_type ret_ty = _t10023.data.EClosure.ret_ty;
__auto_type body = _t10023.data.EClosure.body;
__auto_type is_async = _t10023.data.EClosure.is_async;
#line 290 "src/fmt.tr"
        TrStr _trret1330 = Formatter_closure_str(self, params, ret_ty, body, is_async);
        return _trret1330;
    } else if (_t10023.tag == Expr_ESuperMethodCall) {
        __auto_type base = _t10023.data.ESuperMethodCall.base_class;
__auto_type m = _t10023.data.ESuperMethodCall.method;
__auto_type args = _t10023.data.ESuperMethodCall.args;
#line 292 "src/fmt.tr"
        TrStr _trret1331 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("super.", 6LL)), (m))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("(", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (Formatter_args_str(self, args)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret1331;
    } else if (_t10023.tag == Expr_ESuperPropAccess) {
        __auto_type base = _t10023.data.ESuperPropAccess.base_class;
__auto_type p = _t10023.data.ESuperPropAccess.prop;
#line 294 "src/fmt.tr"
        TrStr _trret1332 = _tr_strx_concatv((_tr_str_lit_len("super.", 6LL)), (p));
        return _trret1332;
    } else if (_t10023.tag == Expr_EList) {
        __auto_type items = _t10023.data.EList.items;
        return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_args_str(self, items)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("[", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("]", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t10023.tag == Expr_ESet) {
        __auto_type items = _t10023.data.ESet.items;
        return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_args_str(self, items)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("{", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("}", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t10023.tag == Expr_EDict) {
        __auto_type keys = _t10023.data.EDict.keys;
__auto_type vals = _t10023.data.EDict.vals;
        return Formatter_dict_str(self, keys, vals);
    } else if (_t10023.tag == Expr_ETuple) {
        __auto_type items = _t10023.data.ETuple.items;
        return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_args_str(self, items)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("(", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t10023.tag == Expr_EListComp) {
        __auto_type elem = _t10023.data.EListComp.element;
__auto_type gens = _t10023.data.EListComp.generators;
        return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_comp_str(self, elem, gens)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("[", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("]", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t10023.tag == Expr_EGeneratorExpr) {
        __auto_type elem = _t10023.data.EGeneratorExpr.element;
__auto_type gens = _t10023.data.EGeneratorExpr.generators;
        return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_comp_str(self, elem, gens)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("(", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t10023.tag == Expr_ESlice) {
        __auto_type a = _t10023.data.ESlice.start;
__auto_type b = _t10023.data.ESlice.stop;
__auto_type c = _t10023.data.ESlice.step;
        return Formatter_slice_str(self, a, b, c);
    } else if (_t10023.tag == Expr_EAwait) {
        __auto_type x = _t10023.data.EAwait.expr;
        return ({ TrStr _tr_cr = (Formatter_operand_str(self, x)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("await ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
    } else if (_t10023.tag == Expr_EYield) {
        __auto_type x = _t10023.data.EYield.expr;
#line 304 "src/fmt.tr"
        if ((((unsigned long long)(x)) == ((unsigned long long)(0LL)))) {
#line 304 "src/fmt.tr"
            return _tr_str_lit_len("yield", 5LL);
        }
#line 305 "src/fmt.tr"
        return ({ TrStr _tr_cr = (Formatter_expr_str(self, x)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("yield ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
    } else if (_t10023.tag == Expr_ERange) {
        __auto_type a = _t10023.data.ERange.start;
__auto_type b = _t10023.data.ERange.end;
__auto_type inclusive = _t10023.data.ERange.inclusive;
#line 307 "src/fmt.tr"
        TrStr sep = _tr_str_lit_len("..", 2LL);
#line 308 "src/fmt.tr"
        if (inclusive) {
#line 308 "src/fmt.tr"
            TrStr _strtmp_t10032 = _tr_str_lit_len("..=", 3LL);
            _tr_str_release(sep);
            sep = _strtmp_t10032;
        }
#line 309 "src/fmt.tr"
        TrStr _trret1333 = ({ __auto_type _ord_t10033 = (({ TrStr _tr_cl = (Formatter_operand_str(self, a)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (sep)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t10033); TrStr _tr_cr = (Formatter_operand_str(self, b)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
        _tr_str_release(sep);
        return _trret1333;
    } else if (_t10023.tag == Expr_ESizeOf) {
        __auto_type ty = _t10023.data.ESizeOf.ty;
        return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_type_str(self, ty)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("sizeof(", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t10023.tag == Expr_EIfElse) {
        __auto_type c = _t10023.data.EIfElse.cond;
__auto_type t = _t10023.data.EIfElse.then_expr;
__auto_type f = _t10023.data.EIfElse.else_expr;
#line 312 "src/fmt.tr"
        return ({ __auto_type _ord_t10034 = (({ TrStr _tr_cl = (Formatter_operand_str(self, t)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" if ", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t10035 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t10034); TrStr _tr_cr = (Formatter_operand_str(self, c)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" else ", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t10035); TrStr _tr_cr = (Formatter_operand_str(self, f)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
    } else if (_t10023.tag == Expr_ETypeArg) {
        __auto_type ty = _t10023.data.ETypeArg.ty;
        return Formatter_type_str(self, ty);
    } else if (1) {
        __auto_type _ = _t10023;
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
            TrStr _strtmp_t10038 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len("{", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (es)); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t10038;
#line 329 "src/fmt.tr"
            if ((_tr_str_lenv((part->fmt_spec)) > 0LL)) {
#line 330 "src/fmt.tr"
                TrStr _strtmp_t10041 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (part->fmt_spec)); _tr_str_release(_tr_cl); _tr_cres; });
                _tr_str_release(s);
                s = _strtmp_t10041;
            }
#line 331 "src/fmt.tr"
            TrStr _strtmp_t10043 = _tr_strx_concatv((s), (_tr_str_lit_len("}", 1LL)));
            _tr_str_release(s);
            s = _strtmp_t10043;
            _tr_str_release(es);
        } else {
#line 334 "src/fmt.tr"
            TrStr _strtmp_t10051 = ({ TrStr _apt_t10048 = _tr_str_retain(part->text); TrStr _rt_t10049 = (Formatter_escape_str(self, _apt_t10048)); TrStr _rt_t10050 = (_tr_str_replacev((_rt_t10049), (_tr_str_lit_len("{", 1LL)), (_tr_str_lit_len("{{", 2LL)))); __auto_type _wr = (({ TrStr _tr_cr = (_tr_str_replacev((_rt_t10050), (_tr_str_lit_len("}", 1LL)), (_tr_str_lit_len("}}", 2LL)))); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); _tr_str_release(_apt_t10048); _tr_str_release(_rt_t10049); _tr_str_release(_rt_t10050); _wr; });
            _tr_str_release(s);
            s = _strtmp_t10051;
        }
#line 335 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 336 "src/fmt.tr"
    TrStr _trret1334 = _tr_strx_concatv((s), (_tr_str_lit_len("\"", 1LL)));
    _tr_str_release(s);
    return _trret1334;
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
            TrStr _strtmp_t10053 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
            _tr_str_release(s);
            s = _strtmp_t10053;
        }
#line 344 "src/fmt.tr"
        TrStr _strtmp_t10058 = ({ __auto_type _ord_t10057 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_expr_str(self, ((Expr*)List_ptr_get(keys, i)))); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t10057); TrStr _tr_cr = (Formatter_expr_str(self, ((Expr*)List_ptr_get(vals, i)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
        _tr_str_release(s);
        s = _strtmp_t10058;
#line 345 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 346 "src/fmt.tr"
    TrStr _trret1335 = _tr_strx_concatv((s), (_tr_str_lit_len("}", 1LL)));
    _tr_str_release(s);
    return _trret1335;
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
        TrStr _strtmp_t10064 = ({ __auto_type _ord_t10063 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" for ", 5LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (g->target)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" in ", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t10063); TrStr _tr_cr = (Formatter_expr_str(self, g->iter)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
        _tr_str_release(s);
        s = _strtmp_t10064;
#line 354 "src/fmt.tr"
        long long j = 0LL;
#line 355 "src/fmt.tr"
        while ((j < g->ifs->len)) {
#line 356 "src/fmt.tr"
            TrStr _strtmp_t10067 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" if ", 4LL)))); TrStr _tr_cr = (Formatter_expr_str(self, ((Expr*)List_ptr_get(g->ifs, j)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t10067;
#line 357 "src/fmt.tr"
            j = (j + 1LL);
        }
#line 358 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 359 "src/fmt.tr"
    TrStr _trret1336 = s;
    /* pass */
    return _trret1336;
}

__attribute__((hot)) TrStr Formatter_slice_str(Formatter* self, Expr* a, Expr* b, Expr* c) {
#line 362 "src/fmt.tr"
    TrStr s = _tr_str_lit_len("", 0LL);
#line 363 "src/fmt.tr"
    if ((((unsigned long long)(a)) != ((unsigned long long)(0LL)))) {
#line 363 "src/fmt.tr"
        TrStr _strtmp_t10069 = ({ TrStr _tr_cr = (Formatter_expr_str(self, a)); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t10069;
    }
#line 364 "src/fmt.tr"
    TrStr _strtmp_t10071 = _tr_strx_concatv((s), (_tr_str_lit_len(":", 1LL)));
    _tr_str_release(s);
    s = _strtmp_t10071;
#line 365 "src/fmt.tr"
    if ((((unsigned long long)(b)) != ((unsigned long long)(0LL)))) {
#line 365 "src/fmt.tr"
        TrStr _strtmp_t10073 = ({ TrStr _tr_cr = (Formatter_expr_str(self, b)); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t10073;
    }
#line 366 "src/fmt.tr"
    if ((((unsigned long long)(c)) != ((unsigned long long)(0LL)))) {
#line 366 "src/fmt.tr"
        TrStr _strtmp_t10076 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (Formatter_expr_str(self, c)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t10076;
    }
#line 367 "src/fmt.tr"
    TrStr _trret1337 = s;
    /* pass */
    return _trret1337;
}

__attribute__((hot)) TrStr Formatter_closure_str(Formatter* self, List_ptr* params, AstType** ret_ty, Block* body, bool is_async) {
#line 370 "src/fmt.tr"
    TrStr s = _tr_str_lit_len("", 0LL);
#line 371 "src/fmt.tr"
    if (is_async) {
#line 371 "src/fmt.tr"
        TrStr _strtmp_t10077 = _tr_str_lit_len("async ", 6LL);
        _tr_str_release(s);
        s = _strtmp_t10077;
    }
#line 372 "src/fmt.tr"
    TrStr _strtmp_t10081 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len("def (", 5LL)))); TrStr _tr_cr = (Formatter_params_str(self, params)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    _tr_str_release(s);
    s = _strtmp_t10081;
#line 373 "src/fmt.tr"
    if ((((unsigned long long)(ret_ty)) != ((unsigned long long)(0LL)))) {
#line 374 "src/fmt.tr"
        TrStr rt = Formatter_type_str(self, ret_ty);
#line 375 "src/fmt.tr"
        if (((_tr_str_lenv((rt)) > 0LL) && (!_tr_str_eqv((rt), (_tr_str_lit_len("void", 4LL)))))) {
#line 375 "src/fmt.tr"
            TrStr _strtmp_t10084 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" -> ", 4LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (rt)); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t10084;
        }
        _tr_str_release(rt);
    }
#line 376 "src/fmt.tr"
    TrStr _strtmp_t10086 = _tr_strx_concatv((s), (_tr_str_lit_len(":", 1LL)));
    _tr_str_release(s);
    s = _strtmp_t10086;
#line 381 "src/fmt.tr"
    Stmt* real = (Stmt*)(0LL);
#line 382 "src/fmt.tr"
    long long _tr_v_count = 0LL;
#line 383 "src/fmt.tr"
    long long i = 0LL;
#line 384 "src/fmt.tr"
    while ((i < body->stmts->len)) {
#line 385 "src/fmt.tr"
        __auto_type _t10087 = _TR_PTR_DEREF(((Stmt*)List_ptr_get(body->stmts, i)));
        if (_t10087.tag == Stmt_SLine) {
            __auto_type _ = _t10087.data.SLine.n;
            /* pass */
        } else if (1) {
            __auto_type _ = _t10087;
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
        __auto_type _t10088 = _TR_PTR_DEREF(real);
        if (_t10088.tag == Stmt_SReturn) {
            __auto_type v = _t10088.data.SReturn.val;
#line 394 "src/fmt.tr"
            if ((((unsigned long long)(v)) == ((unsigned long long)(0LL)))) {
#line 394 "src/fmt.tr"
                TrStr _trret1338 = _tr_strx_concatv((s), (_tr_str_lit_len(" return", 7LL)));
                _tr_str_release(s);
                return _trret1338;
            }
#line 395 "src/fmt.tr"
            TrStr _trret1339 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" return ", 8LL)))); TrStr _tr_cr = (Formatter_expr_str(self, v)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            return _trret1339;
        } else if (_t10088.tag == Stmt_SExpr) {
            __auto_type e = _t10088.data.SExpr.expr;
            TrStr _trret1340 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" ", 1LL)))); TrStr _tr_cr = (Formatter_expr_str(self, e)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            return _trret1340;
        } else if (1) {
            __auto_type _ = _t10088;
#line 398 "src/fmt.tr"
            self->unsupported = true;
#line 399 "src/fmt.tr"
            TrStr _trret1341 = _tr_str_retain(s);
            _tr_str_release(s);
            return _trret1341;
        }
    }
#line 400 "src/fmt.tr"
    self->unsupported = true;
#line 401 "src/fmt.tr"
    TrStr _trret1342 = s;
    /* pass */
    return _trret1342;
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
            TrStr _strtmp_t10090 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
            _tr_str_release(s);
            s = _strtmp_t10090;
        }
#line 409 "src/fmt.tr"
        Param* p = ((Param*)List_ptr_get(params, i));
#line 413 "src/fmt.tr"
        ({ TrStr _ap_t10091 = (p->name); _tr_str_append(&s, _ap_t10091); });
#line 414 "src/fmt.tr"
        TrStr tn = Formatter_type_str(self, p->ty);
#line 415 "src/fmt.tr"
        if (((_tr_str_lenv((tn)) > 0LL) && (!_tr_str_eqv((tn), (_tr_str_lit_len("void", 4LL)))))) {
#line 416 "src/fmt.tr"
            TrStr _strtmp_t10094 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(": ", 2LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (tn)); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t10094;
        }
#line 417 "src/fmt.tr"
        if (p->is_variadic) {
#line 417 "src/fmt.tr"
            TrStr _strtmp_t10096 = _tr_strx_concatv((s), (_tr_str_lit_len("...", 3LL)));
            _tr_str_release(s);
            s = _strtmp_t10096;
        }
#line 418 "src/fmt.tr"
        i = (i + 1LL);
        _tr_str_release(tn);
    }
#line 419 "src/fmt.tr"
    TrStr _trret1343 = s;
    /* pass */
    return _trret1343;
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
            ({ __auto_type _ord_t10097 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("@", 1LL)), (d->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("(", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t10098 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t10097); TrStr _tr_cr = (Formatter_args_str(self, d->args)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_line(self, _at_t10098); _tr_str_release(_at_t10098); });
        } else {
#line 428 "src/fmt.tr"
            ({ TrStr _at_t10099 = (_tr_strx_concatv((_tr_str_lit_len("@", 1LL)), (d->name))); Formatter_line(self, _at_t10099); _tr_str_release(_at_t10099); });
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
        __auto_type _t10100 = _TR_PTR_DEREF(sp);
        if (_t10100.tag == Stmt_SLine) {
            __auto_type n = _t10100.data.SLine.n;
#line 440 "src/fmt.tr"
            Formatter_flush_standalone_before(self, n);
#line 441 "src/fmt.tr"
            cur_line = n;
        } else if (1) {
            __auto_type _ = _t10100;
#line 443 "src/fmt.tr"
            Formatter_emit_stmt(self, sp, cur_line);
        }
#line 444 "src/fmt.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void Formatter_emit_simple(Formatter* self, TrStr text, long long src_line) {
#line 448 "src/fmt.tr"
    ({ TrStr _ord_t10101 = (Formatter_pad(self)); StringBuilder_append(self->out, _ord_t10101); _tr_str_release(_ord_t10101); });
#line 449 "src/fmt.tr"
    StringBuilder_append(self->out, text);
#line 450 "src/fmt.tr"
    ({ TrStr _ord_t10102 = (Formatter_trailing_for(self, src_line)); StringBuilder_append(self->out, _ord_t10102); _tr_str_release(_ord_t10102); });
#line 451 "src/fmt.tr"
    StringBuilder_append(self->out, _tr_str_lit_len("\n", 1LL));
}

__attribute__((hot)) void Formatter_emit_stmt(Formatter* self, Stmt* sp, long long src_line) {
#line 454 "src/fmt.tr"
    __auto_type _t10103 = _TR_PTR_DEREF(sp);
    if (_t10103.tag == Stmt_SExpr) {
        __auto_type e = _t10103.data.SExpr.expr;
        ({ TrStr _at_t10104 = (Formatter_expr_str(self, e)); Formatter_emit_simple(self, _at_t10104, src_line); _tr_str_release(_at_t10104); });
    } else if (_t10103.tag == Stmt_SLet) {
        __auto_type name = _t10103.data.SLet.name;
__auto_type own = _t10103.data.SLet.ownership;
__auto_type is_mut = _t10103.data.SLet.is_mut;
__auto_type is_const = _t10103.data.SLet.is_const;
__auto_type is_shared = _t10103.data.SLet.is_shared;
__auto_type ty = _t10103.data.SLet.ty;
__auto_type val = _t10103.data.SLet.val;
#line 457 "src/fmt.tr"
        ({ TrStr _at_t10105 = (Formatter_let_str(self, name, own, is_mut, is_const, is_shared, ty, val)); Formatter_emit_simple(self, _at_t10105, src_line); _tr_str_release(_at_t10105); });
    } else if (_t10103.tag == Stmt_SMultiLet) {
        __auto_type names = _t10103.data.SMultiLet.names;
__auto_type is_mut = _t10103.data.SMultiLet.is_mut;
__auto_type val = _t10103.data.SMultiLet.val;
#line 459 "src/fmt.tr"
        TrStr pfx = _tr_str_lit_len("", 0LL);
#line 460 "src/fmt.tr"
        if (is_mut) {
#line 460 "src/fmt.tr"
            TrStr _strtmp_t10106 = _tr_str_lit_len("mut ", 4LL);
            _tr_str_release(pfx);
            pfx = _strtmp_t10106;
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
                ({ TrStr _ap_t10107 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&ns, _ap_t10107); });
            }
#line 465 "src/fmt.tr"
            ({ TrStr _ap_t10108 = (List_TrStr_get(names, k)); _tr_str_append(&ns, _ap_t10108); _tr_str_release(_ap_t10108); });
#line 466 "src/fmt.tr"
            k = (k + 1LL);
        }
#line 467 "src/fmt.tr"
        ({ TrStr _at_t10109 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((pfx), (ns))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" = ", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (Formatter_expr_str(self, val)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t10109, src_line); _tr_str_release(_at_t10109); });
        _tr_str_release(pfx);
        _tr_str_release(ns);
    } else if (_t10103.tag == Stmt_SAssign) {
        __auto_type t = _t10103.data.SAssign.target;
__auto_type v = _t10103.data.SAssign.val;
#line 469 "src/fmt.tr"
        ({ __auto_type _ord_t10110 = (({ TrStr _tr_cl = (Formatter_expr_str(self, t)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" = ", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t10111 = (({ TrStr _tr_cl = (_ord_t10110); TrStr _tr_cr = (Formatter_expr_str(self, v)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t10111, src_line); _tr_str_release(_at_t10111); });
    } else if (_t10103.tag == Stmt_SReturn) {
        __auto_type v = _t10103.data.SReturn.val;
#line 471 "src/fmt.tr"
        if ((((unsigned long long)(v)) == ((unsigned long long)(0LL)))) {
#line 471 "src/fmt.tr"
            Formatter_emit_simple(self, _tr_str_lit_len("return", 6LL), src_line);
        } else {
#line 472 "src/fmt.tr"
            ({ TrStr _at_t10112 = (({ TrStr _tr_cr = (Formatter_expr_str(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("return ", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t10112, src_line); _tr_str_release(_at_t10112); });
        }
    } else if (_t10103.tag == Stmt_SBreak) {
        __auto_type bv = _t10103.data.SBreak.val;
#line 474 "src/fmt.tr"
        if ((((unsigned long long)(bv)) == ((unsigned long long)(0LL)))) {
#line 474 "src/fmt.tr"
            Formatter_emit_simple(self, _tr_str_lit_len("break", 5LL), src_line);
        } else {
#line 475 "src/fmt.tr"
            ({ TrStr _at_t10113 = (({ TrStr _tr_cr = (Formatter_expr_str(self, bv)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("break ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t10113, src_line); _tr_str_release(_at_t10113); });
        }
    } else if (_t10103.tag == Stmt_SContinue) {
        Formatter_emit_simple(self, _tr_str_lit_len("continue", 8LL), src_line);
    } else if (_t10103.tag == Stmt_SPass) {
        Formatter_emit_simple(self, _tr_str_lit_len("pass", 4LL), src_line);
    } else if (_t10103.tag == Stmt_SRaise) {
        __auto_type v = _t10103.data.SRaise.val;
        ({ TrStr _at_t10114 = (({ TrStr _tr_cr = (Formatter_expr_str(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("raise ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t10114, src_line); _tr_str_release(_at_t10114); });
    } else if (_t10103.tag == Stmt_SAssert) {
        __auto_type c = _t10103.data.SAssert.cond;
__auto_type m = _t10103.data.SAssert.msg;
#line 480 "src/fmt.tr"
        if ((((unsigned long long)(m)) == ((unsigned long long)(0LL)))) {
#line 480 "src/fmt.tr"
            ({ TrStr _at_t10115 = (({ TrStr _tr_cr = (Formatter_expr_str(self, c)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("assert ", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t10115, src_line); _tr_str_release(_at_t10115); });
        } else {
#line 481 "src/fmt.tr"
            ({ __auto_type _ord_t10116 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_expr_str(self, c)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("assert ", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(", ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t10117 = (({ TrStr _tr_cl = (_ord_t10116); TrStr _tr_cr = (Formatter_expr_str(self, m)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t10117, src_line); _tr_str_release(_at_t10117); });
        }
    } else if (_t10103.tag == Stmt_SUnsafe) {
        __auto_type body = _t10103.data.SUnsafe.body;
#line 483 "src/fmt.tr"
        Formatter_emit_simple(self, _tr_str_lit_len("unsafe:", 7LL), src_line);
#line 484 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 485 "src/fmt.tr"
        Formatter_emit_block(self, body);
#line 486 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t10103.tag == Stmt_SIf) {
        __auto_type cond = _t10103.data.SIf.cond;
__auto_type then_b = _t10103.data.SIf.then_b;
__auto_type elifs = _t10103.data.SIf.elifs;
__auto_type else_b = _t10103.data.SIf.else_b;
#line 488 "src/fmt.tr"
        ({ TrStr _at_t10118 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_expr_str(self, cond)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("if ", 3LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_emit_simple(self, _at_t10118, src_line); _tr_str_release(_at_t10118); });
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
            ({ TrStr _at_t10119 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_expr_str(self, ec->cond)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("elif ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_line(self, _at_t10119); _tr_str_release(_at_t10119); });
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
    } else if (_t10103.tag == Stmt_SWhile) {
        __auto_type cond = _t10103.data.SWhile.cond;
__auto_type body = _t10103.data.SWhile.body;
__auto_type decs = _t10103.data.SWhile.decorators;
#line 506 "src/fmt.tr"
        ({ TrStr _at_t10120 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_expr_str(self, cond)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("while ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_emit_simple(self, _at_t10120, src_line); _tr_str_release(_at_t10120); });
#line 507 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 508 "src/fmt.tr"
        Formatter_emit_block(self, body);
#line 509 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t10103.tag == Stmt_SFor) {
        __auto_type var = _t10103.data.SFor.var;
__auto_type it = _t10103.data.SFor.iter;
__auto_type body = _t10103.data.SFor.body;
__auto_type decs = _t10103.data.SFor.decorators;
#line 511 "src/fmt.tr"
        ({ TrStr _at_t10121 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("for ", 4LL)), (var))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" in ", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (Formatter_expr_str(self, it)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_emit_simple(self, _at_t10121, src_line); _tr_str_release(_at_t10121); });
#line 512 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 513 "src/fmt.tr"
        Formatter_emit_block(self, body);
#line 514 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t10103.tag == Stmt_SForUnpack) {
        __auto_type vars = _t10103.data.SForUnpack.vars;
__auto_type it = _t10103.data.SForUnpack.iter;
__auto_type body = _t10103.data.SForUnpack.body;
#line 516 "src/fmt.tr"
        TrStr vs = _tr_str_lit_len("", 0LL);
#line 517 "src/fmt.tr"
        long long k = 0LL;
#line 518 "src/fmt.tr"
        while ((k < vars->len)) {
#line 519 "src/fmt.tr"
            if ((k > 0LL)) {
#line 519 "src/fmt.tr"
                ({ TrStr _ap_t10122 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&vs, _ap_t10122); });
            }
#line 520 "src/fmt.tr"
            ({ TrStr _ap_t10123 = (List_TrStr_get(vars, k)); _tr_str_append(&vs, _ap_t10123); _tr_str_release(_ap_t10123); });
#line 521 "src/fmt.tr"
            k = (k + 1LL);
        }
#line 522 "src/fmt.tr"
        ({ TrStr _at_t10124 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("for ", 4LL)), (vs))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" in ", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (Formatter_expr_str(self, it)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_emit_simple(self, _at_t10124, src_line); _tr_str_release(_at_t10124); });
#line 523 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 524 "src/fmt.tr"
        Formatter_emit_block(self, body);
#line 525 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
        _tr_str_release(vs);
    } else if (_t10103.tag == Stmt_SMatch) {
        __auto_type e = _t10103.data.SMatch.expr;
__auto_type arms = _t10103.data.SMatch.arms;
#line 527 "src/fmt.tr"
        ({ TrStr _at_t10125 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_expr_str(self, e)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("match ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_emit_simple(self, _at_t10125, src_line); _tr_str_release(_at_t10125); });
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
                ({ TrStr _ap_t10126 = (_tr_str_lit_len(" if ", 4LL)); TrStr _ap_t10127 = (Formatter_expr_str(self, arm->guard)); _tr_str_append(&head, _ap_t10126); _tr_str_append(&head, _ap_t10127); _tr_str_release(_ap_t10127); });
            }
#line 535 "src/fmt.tr"
            ({ TrStr _at_t10128 = (_tr_strx_concatv((head), (_tr_str_lit_len(":", 1LL)))); Formatter_line(self, _at_t10128); _tr_str_release(_at_t10128); });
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
    } else if (_t10103.tag == Stmt_STry) {
        __auto_type try_b = _t10103.data.STry.try_body;
__auto_type catches = _t10103.data.STry.catches;
__auto_type finally_b = _t10103.data.STry.finally_b;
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
                    ({ TrStr _ap_t10129 = (_tr_str_lit_len(" ", 1LL)); TrStr _ap_t10130 = (et); _tr_str_append(&head, _ap_t10129); _tr_str_append(&head, _ap_t10130); });
                }
                _tr_str_release(et);
            }
#line 554 "src/fmt.tr"
            if ((_tr_str_lenv((cc->err_name)) > 0LL)) {
#line 555 "src/fmt.tr"
                ({ TrStr _ap_t10131 = (_tr_str_lit_len(" as ", 4LL)); TrStr _ap_t10132 = (cc->err_name); _tr_str_append(&head, _ap_t10131); _tr_str_append(&head, _ap_t10132); });
            }
#line 556 "src/fmt.tr"
            ({ TrStr _at_t10133 = (_tr_strx_concatv((head), (_tr_str_lit_len(":", 1LL)))); Formatter_line(self, _at_t10133); _tr_str_release(_at_t10133); });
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
    } else if (_t10103.tag == Stmt_SWith) {
        __auto_type items = _t10103.data.SWith.items;
__auto_type aliases = _t10103.data.SWith.aliases;
__auto_type body = _t10103.data.SWith.body;
#line 567 "src/fmt.tr"
        TrStr hs = _tr_str_lit_len("with ", 5LL);
#line 568 "src/fmt.tr"
        long long k = 0LL;
#line 569 "src/fmt.tr"
        while ((k < items->len)) {
#line 570 "src/fmt.tr"
            if ((k > 0LL)) {
#line 570 "src/fmt.tr"
                ({ TrStr _ap_t10134 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&hs, _ap_t10134); });
            }
#line 571 "src/fmt.tr"
            ({ TrStr _ap_t10135 = (Formatter_expr_str(self, ((Expr*)List_ptr_get(items, k)))); _tr_str_append(&hs, _ap_t10135); _tr_str_release(_ap_t10135); });
#line 572 "src/fmt.tr"
            if (((k < aliases->len) && ({ TrStr _rt_t10136 = (List_TrStr_get(aliases, k)); __auto_type _wr = ((_tr_str_lenv((_rt_t10136)) > 0LL)); _tr_str_release(_rt_t10136); _wr; }))) {
#line 573 "src/fmt.tr"
                ({ TrStr _ap_t10137 = (_tr_str_lit_len(" as ", 4LL)); TrStr _ap_t10138 = (List_TrStr_get(aliases, k)); _tr_str_append(&hs, _ap_t10137); _tr_str_append(&hs, _ap_t10138); _tr_str_release(_ap_t10138); });
            }
#line 574 "src/fmt.tr"
            k = (k + 1LL);
        }
#line 575 "src/fmt.tr"
        ({ TrStr _at_t10139 = (_tr_strx_concatv((hs), (_tr_str_lit_len(":", 1LL)))); Formatter_emit_simple(self, _at_t10139, src_line); _tr_str_release(_at_t10139); });
#line 576 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 577 "src/fmt.tr"
        Formatter_emit_block(self, body);
#line 578 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
        _tr_str_release(hs);
    } else if (_t10103.tag == Stmt_SSpawn) {
        __auto_type e = _t10103.data.SSpawn.expr;
        ({ TrStr _at_t10140 = (({ TrStr _tr_cr = (Formatter_expr_str(self, e)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("spawn ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t10140, src_line); _tr_str_release(_at_t10140); });
    } else if (_t10103.tag == Stmt_STaskGroup) {
        __auto_type body = _t10103.data.STaskGroup.body;
#line 581 "src/fmt.tr"
        Formatter_emit_simple(self, _tr_str_lit_len("task_group:", 11LL), src_line);
#line 582 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 583 "src/fmt.tr"
        Formatter_emit_block(self, body);
#line 584 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t10103.tag == Stmt_SDefer) {
        __auto_type inner = _t10103.data.SDefer.stmt;
#line 586 "src/fmt.tr"
        ({ TrStr _ord_t10141 = (Formatter_pad(self)); StringBuilder_append(self->out, _ord_t10141); _tr_str_release(_ord_t10141); });
#line 587 "src/fmt.tr"
        StringBuilder_append(self->out, _tr_str_lit_len("defer ", 6LL));
#line 589 "src/fmt.tr"
        Formatter_emit_inline_stmt(self, inner);
#line 590 "src/fmt.tr"
        StringBuilder_append(self->out, _tr_str_lit_len("\n", 1LL));
    } else if (_t10103.tag == Stmt_SGpuBlock) {
        __auto_type body = _t10103.data.SGpuBlock.body;
#line 592 "src/fmt.tr"
        Formatter_emit_simple(self, _tr_str_lit_len("gpu:", 4LL), src_line);
#line 593 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 594 "src/fmt.tr"
        Formatter_emit_block(self, body);
#line 595 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t10103.tag == Stmt_SLocalDecl) {
        __auto_type d = _t10103.data.SLocalDecl.decl;
        Formatter_emit_decl(self, d);
    } else if (1) {
        __auto_type _ = _t10103;
#line 600 "src/fmt.tr"
        self->unsupported = true;
    }
}

__attribute__((hot)) void Formatter_emit_inline_stmt(Formatter* self, Stmt* sp) {
#line 605 "src/fmt.tr"
    __auto_type _t10142 = _TR_PTR_DEREF(sp);
    if (_t10142.tag == Stmt_SExpr) {
        __auto_type e = _t10142.data.SExpr.expr;
        ({ TrStr _ord_t10143 = (Formatter_expr_str(self, e)); StringBuilder_append(self->out, _ord_t10143); _tr_str_release(_ord_t10143); });
    } else if (_t10142.tag == Stmt_SReturn) {
        __auto_type v = _t10142.data.SReturn.val;
#line 608 "src/fmt.tr"
        if ((((unsigned long long)(v)) == ((unsigned long long)(0LL)))) {
#line 608 "src/fmt.tr"
            StringBuilder_append(self->out, _tr_str_lit_len("return", 6LL));
        } else {
#line 609 "src/fmt.tr"
            ({ TrStr _ord_t10144 = (({ TrStr _tr_cr = (Formatter_expr_str(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("return ", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); StringBuilder_append(self->out, _ord_t10144); _tr_str_release(_ord_t10144); });
        }
    } else if (_t10142.tag == Stmt_SAssign) {
        __auto_type t = _t10142.data.SAssign.target;
__auto_type v = _t10142.data.SAssign.val;
        ({ __auto_type _ord_t10145 = (({ TrStr _tr_cl = (Formatter_expr_str(self, t)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" = ", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t10146 = (({ TrStr _tr_cl = (_ord_t10145); TrStr _tr_cr = (Formatter_expr_str(self, v)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); StringBuilder_append(self->out, _ord_t10146); _tr_str_release(_ord_t10146); });
    } else if (1) {
        __auto_type _ = _t10142;
        /* pass */
    }
}

__attribute__((hot)) TrStr Formatter_let_str(Formatter* self, TrStr name, Ownership own, bool is_mut, bool is_const, bool is_shared, AstType** ty, Expr* val) {
#line 616 "src/fmt.tr"
    TrStr s = _tr_str_lit_len("", 0LL);
#line 617 "src/fmt.tr"
    if (is_const) {
#line 617 "src/fmt.tr"
        TrStr _strtmp_t10147 = _tr_str_lit_len("const ", 6LL);
        _tr_str_release(s);
        s = _strtmp_t10147;
    } else if (is_shared) {
#line 618 "src/fmt.tr"
        TrStr _strtmp_t10148 = _tr_str_lit_len("shared ", 7LL);
        _tr_str_release(s);
        s = _strtmp_t10148;
    } else if (is_mut) {
#line 619 "src/fmt.tr"
        TrStr _strtmp_t10149 = _tr_str_lit_len("mut ", 4LL);
        _tr_str_release(s);
        s = _strtmp_t10149;
    }
#line 620 "src/fmt.tr"
    ({ TrStr _ap_t10150 = (name); _tr_str_append(&s, _ap_t10150); });
#line 621 "src/fmt.tr"
    TrStr tn = Formatter_type_str(self, ty);
#line 622 "src/fmt.tr"
    if (((_tr_str_lenv((tn)) > 0LL) && (!_tr_str_eqv((tn), (_tr_str_lit_len("void", 4LL)))))) {
#line 623 "src/fmt.tr"
        TrStr _strtmp_t10153 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(": ", 2LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (tn)); _tr_str_release(_tr_cl); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t10153;
    }
#line 624 "src/fmt.tr"
    if ((((unsigned long long)(val)) != ((unsigned long long)(0LL)))) {
#line 625 "src/fmt.tr"
        TrStr _strtmp_t10156 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" = ", 3LL)))); TrStr _tr_cr = (Formatter_expr_str(self, val)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t10156;
    }
#line 626 "src/fmt.tr"
    TrStr _trret1344 = s;
    /* pass */
    _tr_str_release(tn);
    return _trret1344;
}

__attribute__((hot)) TrStr Formatter_pattern_str(Formatter* self, Pattern p) {
#line 629 "src/fmt.tr"
    __auto_type _t10157 = p;
    if (_t10157.tag == Pattern_PWild) {
        return _tr_str_lit_len("_", 1LL);
    } else if (_t10157.tag == Pattern_PBind) {
        __auto_type n = _t10157.data.PBind.name;
        TrStr _trret1345 = _tr_str_retain(n);
        return _trret1345;
    } else if (_t10157.tag == Pattern_PLitInt) {
        __auto_type v = _t10157.data.PLitInt.val;
        return fmt_int_lit(v);
    } else if (_t10157.tag == Pattern_PLitStr) {
        __auto_type v = _t10157.data.PLitStr.val;
        TrStr _trret1346 = ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_escape_str(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("\"", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("\"", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret1346;
    } else if (_t10157.tag == Pattern_PLitBool) {
        __auto_type b = _t10157.data.PLitBool.val;
#line 635 "src/fmt.tr"
        if (b) {
#line 635 "src/fmt.tr"
            return _tr_str_lit_len("True", 4LL);
        }
#line 636 "src/fmt.tr"
        return _tr_str_lit_len("False", 5LL);
    } else if (_t10157.tag == Pattern_PVariant) {
        __auto_type tn = _t10157.data.PVariant.type_name;
__auto_type vn = _t10157.data.PVariant.variant;
        TrStr _trret1347 = ({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (vn)); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret1347;
    } else if (_t10157.tag == Pattern_PVariantBind) {
        __auto_type tn = _t10157.data.PVariantBind.type_name;
__auto_type vn = _t10157.data.PVariantBind.variant;
__auto_type f = _t10157.data.PVariantBind.field;
        TrStr _trret1348 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (vn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("(", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (f)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret1348;
    } else if (_t10157.tag == Pattern_PVariantBindMany) {
        __auto_type tn = _t10157.data.PVariantBindMany.type_name;
__auto_type vn = _t10157.data.PVariantBindMany.variant;
__auto_type fs = _t10157.data.PVariantBindMany.fields;
#line 640 "src/fmt.tr"
        TrStr s = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (vn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("(", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 641 "src/fmt.tr"
        long long i = 0LL;
#line 642 "src/fmt.tr"
        while ((i < fs->len)) {
#line 643 "src/fmt.tr"
            if ((i > 0LL)) {
#line 643 "src/fmt.tr"
                TrStr _strtmp_t10159 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
                _tr_str_release(s);
                s = _strtmp_t10159;
            }
#line 644 "src/fmt.tr"
            TrStr _strtmp_t10161 = ({ TrStr _tr_cr = (List_TrStr_get(fs, i)); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t10161;
#line 645 "src/fmt.tr"
            i = (i + 1LL);
        }
#line 646 "src/fmt.tr"
        TrStr _trret1349 = _tr_strx_concatv((s), (_tr_str_lit_len(")", 1LL)));
        _tr_str_release(s);
        return _trret1349;
    } else if (_t10157.tag == Pattern_PVariantNested) {
        __auto_type tn = _t10157.data.PVariantNested.type_name;
__auto_type vn = _t10157.data.PVariantNested.variant;
__auto_type subs = _t10157.data.PVariantNested.subs;
#line 648 "src/fmt.tr"
        TrStr s = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (vn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("(", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 649 "src/fmt.tr"
        long long i = 0LL;
#line 650 "src/fmt.tr"
        while ((i < subs->len)) {
#line 651 "src/fmt.tr"
            if ((i > 0LL)) {
#line 651 "src/fmt.tr"
                TrStr _strtmp_t10163 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
                _tr_str_release(s);
                s = _strtmp_t10163;
            }
#line 652 "src/fmt.tr"
            TrStr _strtmp_t10165 = ({ TrStr _tr_cr = (Formatter_pattern_str(self, List_Pattern_get(subs, i))); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t10165;
#line 653 "src/fmt.tr"
            i = (i + 1LL);
        }
#line 654 "src/fmt.tr"
        TrStr _trret1350 = _tr_strx_concatv((s), (_tr_str_lit_len(")", 1LL)));
        _tr_str_release(s);
        return _trret1350;
    } else if (_t10157.tag == Pattern_PTuple) {
        __auto_type a = _t10157.data.PTuple.first;
__auto_type b = _t10157.data.PTuple.second;
        TrStr _trret1351 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("(", 1LL)), (a))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(", ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (b)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret1351;
    } else if (_t10157.tag == Pattern_POr) {
        __auto_type pats = _t10157.data.POr.patterns;
#line 657 "src/fmt.tr"
        TrStr s = _tr_str_lit_len("", 0LL);
#line 658 "src/fmt.tr"
        long long i = 0LL;
#line 659 "src/fmt.tr"
        while ((i < pats->len)) {
#line 660 "src/fmt.tr"
            if ((i > 0LL)) {
#line 660 "src/fmt.tr"
                TrStr _strtmp_t10167 = _tr_strx_concatv((s), (_tr_str_lit_len(" | ", 3LL)));
                _tr_str_release(s);
                s = _strtmp_t10167;
            }
#line 661 "src/fmt.tr"
            TrStr _strtmp_t10169 = ({ TrStr _tr_cr = (Formatter_pattern_str(self, List_Pattern_get(pats, i))); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t10169;
#line 662 "src/fmt.tr"
            i = (i + 1LL);
        }
#line 663 "src/fmt.tr"
        TrStr _trret1352 = s;
        /* pass */
        return _trret1352;
    } else if (1) {
        __auto_type _ = _t10157;
        return _tr_str_lit_len("_", 1LL);
    }
}

__attribute__((hot)) TrStr Formatter_fn_header(Formatter* self, FunctionDef* f) {
#line 668 "src/fmt.tr"
    TrStr s = _tr_str_lit_len("", 0LL);
#line 669 "src/fmt.tr"
    if (f->is_public) {
#line 669 "src/fmt.tr"
        TrStr _strtmp_t10170 = _tr_str_lit_len("pub ", 4LL);
        _tr_str_release(s);
        s = _strtmp_t10170;
    }
#line 670 "src/fmt.tr"
    if (f->is_async) {
#line 670 "src/fmt.tr"
        TrStr _strtmp_t10172 = _tr_strx_concatv((s), (_tr_str_lit_len("async ", 6LL)));
        _tr_str_release(s);
        s = _strtmp_t10172;
    }
#line 671 "src/fmt.tr"
    if (f->is_unsafe) {
#line 671 "src/fmt.tr"
        TrStr _strtmp_t10174 = _tr_strx_concatv((s), (_tr_str_lit_len("unsafe ", 7LL)));
        _tr_str_release(s);
        s = _strtmp_t10174;
    }
#line 672 "src/fmt.tr"
    TrStr _strtmp_t10177 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len("def ", 4LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (f->name)); _tr_str_release(_tr_cl); _tr_cres; });
    _tr_str_release(s);
    s = _strtmp_t10177;
#line 673 "src/fmt.tr"
    if ((f->generics->len > 0LL)) {
#line 674 "src/fmt.tr"
        TrStr _strtmp_t10179 = _tr_strx_concatv((s), (_tr_str_lit_len("[", 1LL)));
        _tr_str_release(s);
        s = _strtmp_t10179;
#line 675 "src/fmt.tr"
        long long gi = 0LL;
#line 676 "src/fmt.tr"
        while ((gi < f->generics->len)) {
#line 677 "src/fmt.tr"
            if ((gi > 0LL)) {
#line 677 "src/fmt.tr"
                TrStr _strtmp_t10181 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
                _tr_str_release(s);
                s = _strtmp_t10181;
            }
#line 678 "src/fmt.tr"
            TrStr _strtmp_t10183 = ({ TrStr _tr_cr = (List_TrStr_get(f->generics, gi)); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t10183;
#line 679 "src/fmt.tr"
            gi = (gi + 1LL);
        }
#line 680 "src/fmt.tr"
        TrStr _strtmp_t10185 = _tr_strx_concatv((s), (_tr_str_lit_len("]", 1LL)));
        _tr_str_release(s);
        s = _strtmp_t10185;
    }
#line 681 "src/fmt.tr"
    TrStr _strtmp_t10189 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len("(", 1LL)))); TrStr _tr_cr = (Formatter_params_str(self, f->params)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    _tr_str_release(s);
    s = _strtmp_t10189;
#line 684 "src/fmt.tr"
    if ((((unsigned long long)(f->throws_ty)) != ((unsigned long long)(0LL)))) {
#line 685 "src/fmt.tr"
        TrStr tt = Formatter_type_str(self, f->throws_ty);
#line 686 "src/fmt.tr"
        if ((_tr_str_lenv((tt)) > 0LL)) {
#line 686 "src/fmt.tr"
            TrStr _strtmp_t10192 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" throws ", 8LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (tt)); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t10192;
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
            TrStr _strtmp_t10195 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" -> ", 4LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (rt)); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t10195;
        }
        _tr_str_release(rt);
    }
#line 690 "src/fmt.tr"
    TrStr _trret1353 = _tr_strx_concatv((s), (_tr_str_lit_len(":", 1LL)));
    _tr_str_release(s);
    return _trret1353;
}

__attribute__((hot)) void Formatter_emit_function(Formatter* self, FunctionDef* f) {
#line 693 "src/fmt.tr"
    Formatter_flush_standalone_before(self, f->line);
#line 694 "src/fmt.tr"
    Formatter_emit_decorators(self, f->decorators);
#line 695 "src/fmt.tr"
    ({ TrStr _ord_t10196 = (Formatter_pad(self)); StringBuilder_append(self->out, _ord_t10196); _tr_str_release(_ord_t10196); });
#line 696 "src/fmt.tr"
    ({ TrStr _ord_t10197 = (Formatter_fn_header(self, f)); StringBuilder_append(self->out, _ord_t10197); _tr_str_release(_ord_t10197); });
#line 697 "src/fmt.tr"
    ({ TrStr _ord_t10198 = (Formatter_trailing_for(self, f->line)); StringBuilder_append(self->out, _ord_t10198); _tr_str_release(_ord_t10198); });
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
                        ({ TrStr _at_t10199 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("@", 1LL)), (ntdn))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("(", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (Formatter_args_str(self, ((Decorator*)List_ptr_get(c->decorators, ntd))->args)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_line(self, _at_t10199); _tr_str_release(_at_t10199); });
                    } else {
#line 717 "src/fmt.tr"
                        ({ TrStr _at_t10200 = (_tr_strx_concatv((_tr_str_lit_len("@", 1LL)), (ntdn))); Formatter_line(self, _at_t10200); _tr_str_release(_at_t10200); });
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
                TrStr _strtmp_t10201 = _tr_str_lit_len("pub ", 4LL);
                _tr_str_release(nth);
                nth = _strtmp_t10201;
            }
#line 721 "src/fmt.tr"
            ({ __auto_type _ord_t10202 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((nth), (_tr_str_lit_len("newtype ", 8LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (c->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" = ", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t10203 = (({ TrStr _tr_cl = (_ord_t10202); TrStr _tr_cr = (Formatter_type_str(self, ((FieldDef*)List_ptr_get(c->fields, 0LL))->ty)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_line(self, _at_t10203); _tr_str_release(_at_t10203); });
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
        TrStr _strtmp_t10204 = _tr_str_lit_len("pub ", 4LL);
        _tr_str_release(head);
        head = _strtmp_t10204;
    }
#line 727 "src/fmt.tr"
    ({ TrStr _ap_t10205 = (kw); TrStr _ap_t10206 = (_tr_str_lit_len(" ", 1LL)); TrStr _ap_t10207 = (c->name); _tr_str_append(&head, _ap_t10205); _tr_str_append(&head, _ap_t10206); _tr_str_append(&head, _ap_t10207); });
#line 728 "src/fmt.tr"
    if ((c->generics->len > 0LL)) {
#line 729 "src/fmt.tr"
        ({ TrStr _ap_t10208 = (_tr_str_lit_len("[", 1LL)); _tr_str_append(&head, _ap_t10208); });
#line 730 "src/fmt.tr"
        long long gi = 0LL;
#line 731 "src/fmt.tr"
        while ((gi < c->generics->len)) {
#line 732 "src/fmt.tr"
            if ((gi > 0LL)) {
#line 732 "src/fmt.tr"
                ({ TrStr _ap_t10209 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&head, _ap_t10209); });
            }
#line 733 "src/fmt.tr"
            ({ TrStr _ap_t10210 = (List_TrStr_get(c->generics, gi)); _tr_str_append(&head, _ap_t10210); _tr_str_release(_ap_t10210); });
#line 734 "src/fmt.tr"
            gi = (gi + 1LL);
        }
#line 735 "src/fmt.tr"
        ({ TrStr _ap_t10211 = (_tr_str_lit_len("]", 1LL)); _tr_str_append(&head, _ap_t10211); });
    }
#line 736 "src/fmt.tr"
    if ((c->base_classes->len > 0LL)) {
#line 737 "src/fmt.tr"
        ({ TrStr _ap_t10212 = (_tr_str_lit_len(" extends ", 9LL)); TrStr _ap_t10213 = (List_TrStr_get(c->base_classes, 0LL)); _tr_str_append(&head, _ap_t10212); _tr_str_append(&head, _ap_t10213); _tr_str_release(_ap_t10213); });
#line 738 "src/fmt.tr"
        long long bi = 1LL;
#line 739 "src/fmt.tr"
        while ((bi < c->base_classes->len)) {
#line 740 "src/fmt.tr"
            ({ TrStr _ap_t10214 = (_tr_str_lit_len(", ", 2LL)); TrStr _ap_t10215 = (List_TrStr_get(c->base_classes, bi)); _tr_str_append(&head, _ap_t10214); _tr_str_append(&head, _ap_t10215); _tr_str_release(_ap_t10215); });
#line 741 "src/fmt.tr"
            bi = (bi + 1LL);
        }
    }
#line 742 "src/fmt.tr"
    if ((c->iface_names->len > 0LL)) {
#line 743 "src/fmt.tr"
        ({ TrStr _ap_t10216 = (_tr_str_lit_len(" implements ", 12LL)); _tr_str_append(&head, _ap_t10216); });
#line 744 "src/fmt.tr"
        long long ii = 0LL;
#line 745 "src/fmt.tr"
        while ((ii < c->iface_names->len)) {
#line 746 "src/fmt.tr"
            if ((ii > 0LL)) {
#line 746 "src/fmt.tr"
                ({ TrStr _ap_t10217 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&head, _ap_t10217); });
            }
#line 747 "src/fmt.tr"
            ({ TrStr _ap_t10218 = (List_TrStr_get(c->iface_names, ii)); _tr_str_append(&head, _ap_t10218); _tr_str_release(_ap_t10218); });
#line 748 "src/fmt.tr"
            ii = (ii + 1LL);
        }
    }
#line 749 "src/fmt.tr"
    ({ TrStr _at_t10219 = (_tr_strx_concatv((head), (_tr_str_lit_len(":", 1LL)))); Formatter_line(self, _at_t10219); _tr_str_release(_at_t10219); });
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
        TrStr fs = ({ __auto_type _ord_t10220 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("pub ", 4LL)), (fld->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t10220); TrStr _tr_cr = (Formatter_type_str(self, fld->ty)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
#line 756 "src/fmt.tr"
        if ((((unsigned long long)(fld->default_val)) != ((unsigned long long)(0LL)))) {
#line 757 "src/fmt.tr"
            ({ TrStr _ap_t10221 = (_tr_str_lit_len(" = ", 3LL)); TrStr _ap_t10222 = (Formatter_expr_str(self, fld->default_val)); _tr_str_append(&fs, _ap_t10221); _tr_str_append(&fs, _ap_t10222); _tr_str_release(_ap_t10222); });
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
        TrStr _strtmp_t10223 = _tr_str_lit_len("pub ", 4LL);
        _tr_str_release(head);
        head = _strtmp_t10223;
    }
#line 775 "src/fmt.tr"
    ({ TrStr _ap_t10224 = (_tr_str_lit_len("enum ", 5LL)); TrStr _ap_t10225 = (e->name); _tr_str_append(&head, _ap_t10224); _tr_str_append(&head, _ap_t10225); });
#line 776 "src/fmt.tr"
    if ((e->generics->len > 0LL)) {
#line 777 "src/fmt.tr"
        ({ TrStr _ap_t10226 = (_tr_str_lit_len("[", 1LL)); _tr_str_append(&head, _ap_t10226); });
#line 778 "src/fmt.tr"
        long long gi = 0LL;
#line 779 "src/fmt.tr"
        while ((gi < e->generics->len)) {
#line 780 "src/fmt.tr"
            if ((gi > 0LL)) {
#line 780 "src/fmt.tr"
                ({ TrStr _ap_t10227 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&head, _ap_t10227); });
            }
#line 781 "src/fmt.tr"
            ({ TrStr _ap_t10228 = (List_TrStr_get(e->generics, gi)); _tr_str_append(&head, _ap_t10228); _tr_str_release(_ap_t10228); });
#line 782 "src/fmt.tr"
            gi = (gi + 1LL);
        }
#line 783 "src/fmt.tr"
        ({ TrStr _ap_t10229 = (_tr_str_lit_len("]", 1LL)); _tr_str_append(&head, _ap_t10229); });
    }
#line 784 "src/fmt.tr"
    ({ TrStr _at_t10230 = (_tr_strx_concatv((head), (_tr_str_lit_len(":", 1LL)))); Formatter_line(self, _at_t10230); _tr_str_release(_at_t10230); });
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
            if (_tr_str_eqv((((Param*)List_ptr_get(v->fields, 0LL))->name), (_tr_str_lit_len("_0", 2LL)))) {
#line 792 "src/fmt.tr"
                TrStr tys = _tr_str_lit_len("", 0LL);
#line 793 "src/fmt.tr"
                long long fi = 0LL;
#line 794 "src/fmt.tr"
                while ((fi < v->fields->len)) {
#line 795 "src/fmt.tr"
                    if ((fi > 0LL)) {
#line 795 "src/fmt.tr"
                        ({ TrStr _ap_t10231 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&tys, _ap_t10231); });
                    }
#line 796 "src/fmt.tr"
                    ({ TrStr _ap_t10232 = (Formatter_type_str(self, ((Param*)List_ptr_get(v->fields, fi))->ty)); _tr_str_append(&tys, _ap_t10232); _tr_str_release(_ap_t10232); });
#line 797 "src/fmt.tr"
                    fi = (fi + 1LL);
                }
#line 798 "src/fmt.tr"
                ({ TrStr _at_t10233 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((v->name), (_tr_str_lit_len("(", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (tys)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_line(self, _at_t10233); _tr_str_release(_at_t10233); });
                _tr_str_release(tys);
            } else {
#line 800 "src/fmt.tr"
                ({ __auto_type _ord_t10234 = (_tr_strx_concatv((v->name), (_tr_str_lit_len("(", 1LL)))); TrStr _at_t10235 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t10234); TrStr _tr_cr = (Formatter_params_str(self, v->fields)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_line(self, _at_t10235); _tr_str_release(_at_t10235); });
            }
        } else {
#line 802 "src/fmt.tr"
            ({ TrStr _apt_t10236 = _tr_str_retain(v->name); Formatter_line(self, _apt_t10236); _tr_str_release(_apt_t10236); });
        }
#line 803 "src/fmt.tr"
        vi = (vi + 1LL);
    }
#line 804 "src/fmt.tr"
    long long mi = 0LL;
#line 805 "src/fmt.tr"
    while ((mi < e->methods->len)) {
#line 806 "src/fmt.tr"
        Formatter_emit_function(self, ((FunctionDef*)List_ptr_get(e->methods, mi)));
#line 807 "src/fmt.tr"
        mi = (mi + 1LL);
    }
#line 808 "src/fmt.tr"
    self->indent = (self->indent - 1LL);
    _tr_str_release(head);
}

__attribute__((hot)) void Formatter_emit_interface(Formatter* self, InterfaceDef* it) {
#line 811 "src/fmt.tr"
    Formatter_flush_standalone_before(self, it->line);
#line 812 "src/fmt.tr"
    TrStr head = _tr_str_lit_len("", 0LL);
#line 813 "src/fmt.tr"
    if (it->is_public) {
#line 813 "src/fmt.tr"
        TrStr _strtmp_t10237 = _tr_str_lit_len("pub ", 4LL);
        _tr_str_release(head);
        head = _strtmp_t10237;
    }
#line 814 "src/fmt.tr"
    ({ TrStr _ap_t10238 = (_tr_str_lit_len("interface ", 10LL)); TrStr _ap_t10239 = (it->name); _tr_str_append(&head, _ap_t10238); _tr_str_append(&head, _ap_t10239); });
#line 815 "src/fmt.tr"
    if ((it->generics->len > 0LL)) {
#line 816 "src/fmt.tr"
        ({ TrStr _ap_t10240 = (_tr_str_lit_len("[", 1LL)); _tr_str_append(&head, _ap_t10240); });
#line 817 "src/fmt.tr"
        long long gi = 0LL;
#line 818 "src/fmt.tr"
        while ((gi < it->generics->len)) {
#line 819 "src/fmt.tr"
            if ((gi > 0LL)) {
#line 819 "src/fmt.tr"
                ({ TrStr _ap_t10241 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&head, _ap_t10241); });
            }
#line 820 "src/fmt.tr"
            ({ TrStr _ap_t10242 = (List_TrStr_get(it->generics, gi)); _tr_str_append(&head, _ap_t10242); _tr_str_release(_ap_t10242); });
#line 821 "src/fmt.tr"
            gi = (gi + 1LL);
        }
#line 822 "src/fmt.tr"
        ({ TrStr _ap_t10243 = (_tr_str_lit_len("]", 1LL)); _tr_str_append(&head, _ap_t10243); });
    }
#line 823 "src/fmt.tr"
    ({ TrStr _at_t10244 = (_tr_strx_concatv((head), (_tr_str_lit_len(":", 1LL)))); Formatter_line(self, _at_t10244); _tr_str_release(_at_t10244); });
#line 824 "src/fmt.tr"
    self->indent = (self->indent + 1LL);
#line 825 "src/fmt.tr"
    long long mi = 0LL;
#line 826 "src/fmt.tr"
    while ((mi < it->methods->len)) {
#line 827 "src/fmt.tr"
        Formatter_emit_function(self, ((FunctionDef*)List_ptr_get(it->methods, mi)));
#line 828 "src/fmt.tr"
        mi = (mi + 1LL);
    }
#line 829 "src/fmt.tr"
    if ((it->methods->len == 0LL)) {
#line 829 "src/fmt.tr"
        Formatter_line(self, _tr_str_lit_len("pass", 4LL));
    }
#line 830 "src/fmt.tr"
    self->indent = (self->indent - 1LL);
    _tr_str_release(head);
}

__attribute__((hot)) void Formatter_emit_decl(Formatter* self, Decl* dp) {
#line 833 "src/fmt.tr"
    __auto_type _t10245 = _TR_PTR_DEREF(dp);
    if (_t10245.tag == Decl_DFunction) {
        __auto_type f = _t10245.data.DFunction.func;
        Formatter_emit_function(self, f);
    } else if (_t10245.tag == Decl_DDecoratorDef) {
        __auto_type f = _t10245.data.DDecoratorDef.func;
#line 836 "src/fmt.tr"
        Formatter_flush_standalone_before(self, f->line);
#line 839 "src/fmt.tr"
        ({ TrStr _at_t10246 = (({ TrStr _tr_cr = (Formatter_fn_header(self, f)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("decorator ", 10LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_line(self, _at_t10246); _tr_str_release(_at_t10246); });
#line 840 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 841 "src/fmt.tr"
        if ((f->body->stmts->len == 0LL)) {
#line 841 "src/fmt.tr"
            Formatter_line(self, _tr_str_lit_len("pass", 4LL));
        } else {
#line 842 "src/fmt.tr"
            Formatter_emit_block(self, f->body);
        }
#line 843 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t10245.tag == Decl_DClass) {
        __auto_type c = _t10245.data.DClass.cls;
        Formatter_emit_class(self, c, _tr_str_lit_len("class", 5LL));
    } else if (_t10245.tag == Decl_DActor) {
        __auto_type c = _t10245.data.DActor.cls;
        Formatter_emit_class(self, c, _tr_str_lit_len("actor", 5LL));
    } else if (_t10245.tag == Decl_DEnum) {
        __auto_type e = _t10245.data.DEnum.enm;
        Formatter_emit_enum(self, e);
    } else if (_t10245.tag == Decl_DInterface) {
        __auto_type it = _t10245.data.DInterface.iface;
        Formatter_emit_interface(self, it);
    } else if (_t10245.tag == Decl_DExtend) {
        __auto_type target = _t10245.data.DExtend.target;
__auto_type methods = _t10245.data.DExtend.methods;
#line 849 "src/fmt.tr"
        ({ TrStr _at_t10247 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("extend ", 7LL)), (target))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_line(self, _at_t10247); _tr_str_release(_at_t10247); });
#line 850 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 851 "src/fmt.tr"
        long long mi = 0LL;
#line 852 "src/fmt.tr"
        while ((mi < methods->len)) {
#line 853 "src/fmt.tr"
            Formatter_emit_function(self, ((FunctionDef*)List_ptr_get(methods, mi)));
#line 854 "src/fmt.tr"
            mi = (mi + 1LL);
        }
#line 855 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t10245.tag == Decl_DImport) {
        __auto_type path = _t10245.data.DImport.path;
__auto_type alias = _t10245.data.DImport.alias;
#line 857 "src/fmt.tr"
        if ((_tr_str_lenv((alias)) > 0LL)) {
#line 857 "src/fmt.tr"
            ({ TrStr _at_t10248 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("import ", 7LL)), (path))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" as ", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (alias)); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_line(self, _at_t10248); _tr_str_release(_at_t10248); });
        } else {
#line 858 "src/fmt.tr"
            ({ TrStr _at_t10249 = (_tr_strx_concatv((_tr_str_lit_len("import ", 7LL)), (path))); Formatter_line(self, _at_t10249); _tr_str_release(_at_t10249); });
        }
    } else if (_t10245.tag == Decl_DFromImport) {
        __auto_type path = _t10245.data.DFromImport.path;
__auto_type items = _t10245.data.DFromImport.items;
#line 860 "src/fmt.tr"
        TrStr s = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("from ", 5LL)), (path))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" import ", 8LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 861 "src/fmt.tr"
        long long i = 0LL;
#line 862 "src/fmt.tr"
        while ((i < items->len)) {
#line 863 "src/fmt.tr"
            if ((i > 0LL)) {
#line 863 "src/fmt.tr"
                TrStr _strtmp_t10251 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
                _tr_str_release(s);
                s = _strtmp_t10251;
            }
#line 864 "src/fmt.tr"
            ImportItem* it = ((ImportItem*)List_ptr_get(items, i));
#line 865 "src/fmt.tr"
            ({ TrStr _ap_t10252 = (it->name); _tr_str_append(&s, _ap_t10252); });
#line 866 "src/fmt.tr"
            if ((_tr_str_lenv((it->alias)) > 0LL)) {
#line 866 "src/fmt.tr"
                TrStr _strtmp_t10255 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" as ", 4LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (it->alias)); _tr_str_release(_tr_cl); _tr_cres; });
                _tr_str_release(s);
                s = _strtmp_t10255;
            }
#line 867 "src/fmt.tr"
            i = (i + 1LL);
        }
#line 868 "src/fmt.tr"
        Formatter_line(self, s);
        _tr_str_release(s);
    } else if (_t10245.tag == Decl_DExtern) {
        __auto_type abi = _t10245.data.DExtern.abi;
__auto_type functions = _t10245.data.DExtern.functions;
#line 870 "src/fmt.tr"
        ({ TrStr _at_t10256 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("extern \"", 8LL)), (abi))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("\":", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_line(self, _at_t10256); _tr_str_release(_at_t10256); });
#line 871 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 872 "src/fmt.tr"
        long long fi = 0LL;
#line 873 "src/fmt.tr"
        while ((fi < functions->len)) {
#line 874 "src/fmt.tr"
            ({ TrStr _at_t10257 = (Formatter_fn_header_no_colon(self, ((FunctionDef*)List_ptr_get(functions, fi)))); Formatter_line(self, _at_t10257); _tr_str_release(_at_t10257); });
#line 875 "src/fmt.tr"
            fi = (fi + 1LL);
        }
#line 876 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t10245.tag == Decl_DTypeAlias) {
        __auto_type name = _t10245.data.DTypeAlias.name;
__auto_type target = _t10245.data.DTypeAlias.target;
#line 878 "src/fmt.tr"
        ({ TrStr _at_t10258 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("type ", 5LL)), (name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" = ", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (Formatter_type_str(self, target)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_line(self, _at_t10258); _tr_str_release(_at_t10258); });
    } else if (_t10245.tag == Decl_DTopLevelStmt) {
        __auto_type s = _t10245.data.DTopLevelStmt.stmt;
#line 880 "src/fmt.tr"
        Formatter_emit_stmt(self, s, 0LL);
    } else if (1) {
        __auto_type _ = _t10245;
        /* pass */
    }
}

__attribute__((hot)) TrStr Formatter_fn_header_no_colon(Formatter* self, FunctionDef* f) {
#line 885 "src/fmt.tr"
    TrStr h = Formatter_fn_header(self, f);
#line 886 "src/fmt.tr"
    if (((_tr_str_lenv((h)) > 0LL) && ({ __auto_type _ord_t10259 = ((_tr_str_lenv((h)) - 1LL)); __auto_type _ord_t10260 = (_tr_str_lenv((h))); __auto_type _wr = (({ TrStr _cmpa_t10261 = (_tr_str_slicev((h), _ord_t10259, _ord_t10260)); TrStr _cmpb_t10262 = (_tr_str_lit_len(":", 1LL)); _Bool _cmpr_t10263 = _tr_str_eqv(_cmpa_t10261, _cmpb_t10262); _tr_str_release(_cmpa_t10261); _cmpr_t10263; })); _wr; }))) {
#line 887 "src/fmt.tr"
        TrStr _trret1354 = _tr_str_slicev((h), 0LL, (_tr_str_lenv((h)) - 1LL));
        _tr_str_release(h);
        return _trret1354;
    }
#line 888 "src/fmt.tr"
    TrStr _trret1355 = h;
    /* pass */
    return _trret1355;
}

__attribute__((hot)) bool Formatter_is_block_decl(Formatter* self, Decl* dp) {
#line 893 "src/fmt.tr"
    __auto_type _t10264 = _TR_PTR_DEREF(dp);
    if (_t10264.tag == Decl_DFunction) {
        __auto_type _ = _t10264.data.DFunction.func;
        return true;
    } else if (_t10264.tag == Decl_DDecoratorDef) {
        __auto_type _ = _t10264.data.DDecoratorDef.func;
        return true;
    } else if (_t10264.tag == Decl_DClass) {
        __auto_type bc = _t10264.data.DClass.cls;
#line 898 "src/fmt.tr"
        long long bci = 0LL;
#line 899 "src/fmt.tr"
        while ((bci < bc->decorators->len)) {
#line 900 "src/fmt.tr"
            if (_tr_str_eqv((((Decorator*)List_ptr_get(bc->decorators, bci))->name), (_tr_str_lit_len("newtype", 7LL)))) {
#line 900 "src/fmt.tr"
                return false;
            }
#line 901 "src/fmt.tr"
            bci = (bci + 1LL);
        }
#line 902 "src/fmt.tr"
        return true;
    } else if (_t10264.tag == Decl_DActor) {
        __auto_type _ = _t10264.data.DActor.cls;
        return true;
    } else if (_t10264.tag == Decl_DEnum) {
        __auto_type _ = _t10264.data.DEnum.enm;
        return true;
    } else if (_t10264.tag == Decl_DInterface) {
        __auto_type _ = _t10264.data.DInterface.iface;
        return true;
    } else if (_t10264.tag == Decl_DExtend) {
        return true;
    } else if (_t10264.tag == Decl_DExtern) {
        return true;
    } else if (1) {
        __auto_type _ = _t10264;
        return false;
    }
}

__attribute__((hot)) TrStr Formatter_format_program(Formatter* self, Program* prog) {
#line 911 "src/fmt.tr"
    long long i = 0LL;
#line 912 "src/fmt.tr"
    while ((i < prog->decls->len)) {
#line 913 "src/fmt.tr"
        Decl* dp = ((Decl*)List_ptr_get(prog->decls, i));
#line 916 "src/fmt.tr"
        if ((((i > 0LL) && Formatter_is_block_decl(self, dp)) && (self->out->buf->len > 0LL))) {
#line 917 "src/fmt.tr"
            StringBuilder_append(self->out, _tr_str_lit_len("\n", 1LL));
        }
#line 920 "src/fmt.tr"
        if ((i < self->decl_lines->len)) {
#line 920 "src/fmt.tr"
            Formatter_flush_standalone_before(self, List_i64_get(self->decl_lines, i));
        }
#line 921 "src/fmt.tr"
        Formatter_emit_decl(self, dp);
#line 922 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 923 "src/fmt.tr"
    Formatter_flush_remaining(self);
#line 924 "src/fmt.tr"
    return ({ StringObj* _uf_t10265 = (StringBuilder_to_string(self->out)); __auto_type _wr = (StringObj_as_str(_uf_t10265)); { if (_uf_t10265) { if (_uf_t10265->data) _tr_free(_uf_t10265->data); _tr_free(_uf_t10265); } } _wr; });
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
        TrStr _strtmp_t10266 = ({ TrStr _tr_cl = (_tr_str_slicev((_tr_str_lit_len("0123456789", 10LL)), d, (d + 1LL))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (digits)); _tr_str_release(_tr_cl); _tr_cres; });
        _tr_str_release(digits);
        digits = _strtmp_t10266;
#line 29 "src/fmt.tr"
        u = _tr_udiv((unsigned long long)(u), (unsigned long long)(((unsigned long long)(10LL))));
    }
#line 30 "src/fmt.tr"
    TrStr _trret1311 = digits;
    /* pass */
    return _trret1311;
}

__attribute__((hot)) TrStr fmt_hex_escape(long long c) {
#line 34 "src/fmt.tr"
    TrStr h = _tr_str_lit_len("0123456789abcdef", 16LL);
#line 35 "src/fmt.tr"
    TrStr _trret1312 = ({ __auto_type _ord_t10267 = (({ TrStr _tr_cr = (_tr_str_slicev((h), _tr_idiv((long long)(c), (long long)(16LL)), (_tr_idiv((long long)(c), (long long)(16LL)) + 1LL))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("\\x", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t10267); TrStr _tr_cr = (_tr_str_slicev((h), _tr_imod((long long)(c), (long long)(16LL)), (_tr_imod((long long)(c), (long long)(16LL)) + 1LL))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
    _tr_str_release(h);
    return _trret1312;
}

