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
    { void* _cfn_t6464 = (void*)(((List_i64*)_tr_coll_retain(c_lines))); void* _cfo_t6464 = (void*)(f->c_lines); f->c_lines = (List_i64*)_cfn_t6464; _tr_ar_coll(_cfo_t6464, ({ static const _TrDropDesc _tdd_t6463 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6463; })); }
#line 55 "src/fmt.tr"
    { void* _cfn_t6466 = (void*)(((List_TrStr*)_tr_coll_retain(c_texts))); void* _cfo_t6466 = (void*)(f->c_texts); f->c_texts = (List_TrStr*)_cfn_t6466; _tr_ar_coll(_cfo_t6466, ({ static const _TrDropDesc _tdd_t6465 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t6465; })); }
#line 56 "src/fmt.tr"
    { void* _cfn_t6468 = (void*)(((List_bool*)_tr_coll_retain(c_trailing))); void* _cfo_t6468 = (void*)(f->c_trailing); f->c_trailing = (List_bool*)_cfn_t6468; _tr_ar_coll(_cfo_t6468, ({ static const _TrDropDesc _tdd_t6467 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6467; })); }
#line 57 "src/fmt.tr"
    f->ci = 0LL;
#line 58 "src/fmt.tr"
    f->unsupported = false;
#line 59 "src/fmt.tr"
    f->in_fstring = false;
#line 60 "src/fmt.tr"
    { void* _cfn_t6470 = (void*)((void*)List_i64_new()); void* _cfo_t6470 = (void*)(f->decl_lines); f->decl_lines = (List_i64*)_cfn_t6470; _tr_ar_coll(_cfo_t6470, ({ static const _TrDropDesc _tdd_t6469 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t6469; })); }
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
    return StringObj_as_str(StringBuilder_to_string(sb));
}

__attribute__((hot)) void Formatter_line(Formatter* self, TrStr text) {
#line 73 "src/fmt.tr"
    ({ TrStr _ord_t6471 = (Formatter_pad(self)); StringBuilder_append(self->out, _ord_t6471); _tr_str_release(_ord_t6471); });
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
            ({ TrStr _ord_t6472 = (Formatter_pad(self)); StringBuilder_append(self->out, _ord_t6472); _tr_str_release(_ord_t6472); });
#line 88 "src/fmt.tr"
            StringBuilder_append(self->out, _tr_str_lit_len("#", 1LL));
#line 89 "src/fmt.tr"
            ({ TrStr _ord_t6473 = (List_TrStr_get(self->c_texts, self->ci)); StringBuilder_append(self->out, _ord_t6473); _tr_str_release(_ord_t6473); });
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
                ({ TrStr _ord_t6474 = (Formatter_pad(self)); StringBuilder_append(self->out, _ord_t6474); _tr_str_release(_ord_t6474); });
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
            TrStr _trret828 = _tr_strx_concatv((_tr_str_lit_len("  #", 3LL)), (txt));
            _tr_str_release(txt);
            return _trret828;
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
            c = ((long long)((*_TR_PTR_OFF(p, i))));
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
            ({ TrStr _sbt_t6475 = (fmt_hex_escape(c)); StringBuilder_append(sb, _sbt_t6475); _tr_str_release(_sbt_t6475); });
        } else {
#line 138 "src/fmt.tr"
            StringBuilder_append_char(sb, c);
        }
#line 139 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 140 "src/fmt.tr"
    return StringObj_as_str(StringBuilder_to_string(sb));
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
    return StringObj_as_str(StringBuilder_to_string(sb));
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
            c = ((long long)((*_TR_PTR_OFF(p, i))));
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
            ({ TrStr _sbt_t6476 = (fmt_hex_escape(c)); StringBuilder_append(sb, _sbt_t6476); _tr_str_release(_sbt_t6476); });
        } else {
#line 170 "src/fmt.tr"
            StringBuilder_append_char(sb, c);
        }
#line 171 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 172 "src/fmt.tr"
    return StringObj_as_str(StringBuilder_to_string(sb));
}

__attribute__((hot)) TrStr Formatter_type_str(Formatter* self, AstType** t) {
#line 176 "src/fmt.tr"
    if ((((unsigned long long)(t)) == ((unsigned long long)(0LL)))) {
#line 176 "src/fmt.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 177 "src/fmt.tr"
    AstType* ty = (*t);
#line 179 "src/fmt.tr"
    if ((_tr_str_eqv((ty->name), (_tr_str_lit_len("ref", 3LL))) && (ty->args->len == 1LL))) {
#line 180 "src/fmt.tr"
        TrStr _trret829 = ({ TrStr _tr_cr = (Formatter_type_str(self, ((AstType**)List_ptr_get(ty->args, 0LL)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("ref ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        return _trret829;
    }
#line 181 "src/fmt.tr"
    if ((_tr_str_eqv((ty->name), (_tr_str_lit_len("mut_ref", 7LL))) && (ty->args->len == 1LL))) {
#line 182 "src/fmt.tr"
        TrStr _trret830 = ({ TrStr _tr_cr = (Formatter_type_str(self, ((AstType**)List_ptr_get(ty->args, 0LL)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("mut ref ", 8LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        return _trret830;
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
                ({ TrStr _ap_t6477 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&ts, _ap_t6477); });
            }
#line 188 "src/fmt.tr"
            ({ TrStr _ap_t6478 = (Formatter_type_str(self, ((AstType**)List_ptr_get(ty->args, ti)))); _tr_str_append(&ts, _ap_t6478); _tr_str_release(_ap_t6478); });
#line 189 "src/fmt.tr"
            ti = (ti + 1LL);
        }
#line 190 "src/fmt.tr"
        TrStr _trret831 = _tr_strx_concatv((ts), (_tr_str_lit_len(")", 1LL)));
        _tr_str_release(ts);
        return _trret831;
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
                ({ TrStr _ap_t6479 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&ds, _ap_t6479); });
            }
#line 197 "src/fmt.tr"
            ({ TrStr _ap_t6480 = (Formatter_type_str(self, ((AstType**)List_ptr_get(ty->args, di)))); _tr_str_append(&ds, _ap_t6480); _tr_str_release(_ap_t6480); });
#line 198 "src/fmt.tr"
            di = (di + 1LL);
        }
#line 199 "src/fmt.tr"
        ({ TrStr _ap_t6481 = (_tr_str_lit_len(")", 1LL)); _tr_str_append(&ds, _ap_t6481); });
#line 200 "src/fmt.tr"
        if ((ty->args->len > 0LL)) {
#line 201 "src/fmt.tr"
            TrStr rt = Formatter_type_str(self, ((AstType**)List_ptr_get(ty->args, (ty->args->len - 1LL))));
#line 202 "src/fmt.tr"
            if (((_tr_str_lenv((rt)) > 0LL) && (!_tr_str_eqv((rt), (_tr_str_lit_len("void", 4LL)))))) {
#line 202 "src/fmt.tr"
                ({ TrStr _ap_t6482 = (_tr_str_lit_len(" -> ", 4LL)); TrStr _ap_t6483 = (rt); _tr_str_append(&ds, _ap_t6482); _tr_str_append(&ds, _ap_t6483); });
            }
            _tr_str_release(rt);
        }
#line 203 "src/fmt.tr"
        TrStr _trret832 = _tr_str_retain(ds);
        _tr_str_release(ds);
        return _trret832;
    }
#line 204 "src/fmt.tr"
    TrStr s = _tr_str_retain(ty->name);
#line 205 "src/fmt.tr"
    if ((ty->args->len > 0LL)) {
#line 206 "src/fmt.tr"
        TrStr _strtmp_t6485 = _tr_strx_concatv((s), (_tr_str_lit_len("[", 1LL)));
        _tr_str_release(s);
        s = _strtmp_t6485;
#line 207 "src/fmt.tr"
        long long i = 0LL;
#line 208 "src/fmt.tr"
        while ((i < ty->args->len)) {
#line 209 "src/fmt.tr"
            if ((i > 0LL)) {
#line 209 "src/fmt.tr"
                TrStr _strtmp_t6487 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
                _tr_str_release(s);
                s = _strtmp_t6487;
            }
#line 210 "src/fmt.tr"
            TrStr _strtmp_t6489 = ({ TrStr _tr_cr = (Formatter_type_str(self, ((AstType**)List_ptr_get(ty->args, i)))); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t6489;
#line 211 "src/fmt.tr"
            i = (i + 1LL);
        }
#line 212 "src/fmt.tr"
        TrStr _strtmp_t6491 = _tr_strx_concatv((s), (_tr_str_lit_len("]", 1LL)));
        _tr_str_release(s);
        s = _strtmp_t6491;
    }
#line 213 "src/fmt.tr"
    if ((_tr_str_lenv((ty->from_param)) > 0LL)) {
#line 214 "src/fmt.tr"
        TrStr _strtmp_t6494 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" from ", 6LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (ty->from_param)); _tr_str_release(_tr_cl); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t6494;
    }
#line 215 "src/fmt.tr"
    TrStr _trret833 = _tr_str_retain(s);
    _tr_str_release(s);
    return _trret833;
}

__attribute__((hot)) bool Formatter_needs_parens(Formatter* self, Expr* e) {
#line 221 "src/fmt.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 221 "src/fmt.tr"
        return false;
    }
#line 222 "src/fmt.tr"
    __auto_type _t6495 = (*e);
    if (_t6495.tag == Expr_EBinOp) {
        return true;
    } else if (_t6495.tag == Expr_EUnaryOp) {
        return true;
    } else if (_t6495.tag == Expr_EIfElse) {
        return true;
    } else if (_t6495.tag == Expr_ETuple) {
        __auto_type _ = _t6495.data.ETuple.items;
        return true;
    } else if (_t6495.tag == Expr_ERange) {
        return true;
    } else if (_t6495.tag == Expr_ECast) {
        return true;
    } else if (1) {
        __auto_type _ = _t6495;
        return false;
    }
}

__attribute__((hot)) TrStr Formatter_operand_str(Formatter* self, Expr* e) {
#line 232 "src/fmt.tr"
    if (Formatter_needs_parens(self, e)) {
#line 233 "src/fmt.tr"
        return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_expr_str(self, e)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("(", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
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
            TrStr _strtmp_t6497 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
            _tr_str_release(s);
            s = _strtmp_t6497;
        }
#line 241 "src/fmt.tr"
        TrStr _strtmp_t6499 = ({ TrStr _tr_cr = (Formatter_expr_str(self, ((Expr*)List_ptr_get(args, i)))); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t6499;
#line 242 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 243 "src/fmt.tr"
    TrStr _trret834 = _tr_str_retain(s);
    _tr_str_release(s);
    return _trret834;
}

__attribute__((hot)) TrStr Formatter_expr_str(Formatter* self, Expr* e) {
#line 246 "src/fmt.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 246 "src/fmt.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 247 "src/fmt.tr"
    __auto_type _t6500 = (*e);
    if (_t6500.tag == Expr_ELitInt) {
        __auto_type v = _t6500.data.ELitInt.val;
        return fmt_int_lit(v);
    } else if (_t6500.tag == Expr_ELitFloat) {
        __auto_type v = _t6500.data.ELitFloat.val;
        return _tr_str_wrap(_tr_float_to_str((double)(v)));
    } else if (_t6500.tag == Expr_ELitStr) {
        __auto_type v = _t6500.data.ELitStr.val;
#line 254 "src/fmt.tr"
        if (self->in_fstring) {
#line 255 "src/fmt.tr"
            TrStr _trret835 = ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_escape_str_sq(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("'", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
            return _trret835;
        }
#line 256 "src/fmt.tr"
        TrStr _trret836 = ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_escape_str(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("\"", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("\"", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret836;
    } else if (_t6500.tag == Expr_ELitBool) {
        __auto_type b = _t6500.data.ELitBool.val;
#line 258 "src/fmt.tr"
        if (b) {
#line 258 "src/fmt.tr"
            return _tr_str_lit_len("True", 4LL);
        }
#line 259 "src/fmt.tr"
        return _tr_str_lit_len("False", 5LL);
    } else if (_t6500.tag == Expr_ELitChar) {
        __auto_type v = _t6500.data.ELitChar.val;
        return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_escape_char(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("'", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t6500.tag == Expr_ELitBytes) {
        __auto_type v = _t6500.data.ELitBytes.val;
        TrStr _trret837 = ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_escape_str(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("b\"", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("\"", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret837;
    } else if (_t6500.tag == Expr_ERawStr) {
        __auto_type v = _t6500.data.ERawStr.val;
        TrStr _trret838 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("r\"", 2LL)), (v))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("\"", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret838;
    } else if (_t6500.tag == Expr_ELitNone) {
        return _tr_str_lit_len("None", 4LL);
    } else if (_t6500.tag == Expr_EIdent) {
        __auto_type nm = _t6500.data.EIdent.name;
        TrStr _trret839 = _tr_str_retain(nm);
        return _trret839;
    } else if (_t6500.tag == Expr_EBinOp) {
        __auto_type op = _t6500.data.EBinOp.op;
__auto_type l = _t6500.data.EBinOp.left;
__auto_type r = _t6500.data.EBinOp.right;
#line 266 "src/fmt.tr"
        TrStr _trret840 = ({ __auto_type _ord_t6501 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (Formatter_operand_str(self, l)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (op)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t6501); TrStr _tr_cr = (Formatter_operand_str(self, r)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
        return _trret840;
    } else if (_t6500.tag == Expr_EUnaryOp) {
        __auto_type op = _t6500.data.EUnaryOp.op;
__auto_type x = _t6500.data.EUnaryOp.expr;
#line 268 "src/fmt.tr"
        if (_tr_str_eqv((op), (_tr_str_lit_len("not", 3LL)))) {
#line 268 "src/fmt.tr"
            TrStr _trret841 = ({ TrStr _tr_cr = (Formatter_operand_str(self, x)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("not ", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
            return _trret841;
        }
#line 269 "src/fmt.tr"
        TrStr _trret842 = ({ TrStr _tr_cr = (Formatter_operand_str(self, x)); TrStr _tr_cres = _tr_strx_concatv((op), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        return _trret842;
    } else if (_t6500.tag == Expr_ECall) {
        __auto_type callee = _t6500.data.ECall.callee;
__auto_type args = _t6500.data.ECall.args;
#line 271 "src/fmt.tr"
        return ({ __auto_type _ord_t6502 = (({ TrStr _tr_cl = (Formatter_expr_str(self, callee)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("(", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6502); TrStr _tr_cr = (Formatter_args_str(self, args)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
    } else if (_t6500.tag == Expr_EMethodCall) {
        __auto_type obj = _t6500.data.EMethodCall.obj;
__auto_type m = _t6500.data.EMethodCall.method;
__auto_type args = _t6500.data.EMethodCall.args;
#line 273 "src/fmt.tr"
        TrStr _trret843 = ({ __auto_type _ord_t6503 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (Formatter_operand_str(self, obj)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (m)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("(", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6503); TrStr _tr_cr = (Formatter_args_str(self, args)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
        return _trret843;
    } else if (_t6500.tag == Expr_EPropAccess) {
        __auto_type obj = _t6500.data.EPropAccess.obj;
__auto_type p = _t6500.data.EPropAccess.prop;
#line 275 "src/fmt.tr"
        TrStr _trret844 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (Formatter_operand_str(self, obj)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (p)); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret844;
    } else if (_t6500.tag == Expr_EIndex) {
        __auto_type obj = _t6500.data.EIndex.obj;
__auto_type idx = _t6500.data.EIndex._tr_v_index;
#line 277 "src/fmt.tr"
        return ({ __auto_type _ord_t6504 = (({ TrStr _tr_cl = (Formatter_operand_str(self, obj)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6504); TrStr _tr_cr = (Formatter_expr_str(self, idx)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("]", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); _wr; });
    } else if (_t6500.tag == Expr_ECast) {
        __auto_type x = _t6500.data.ECast.expr;
__auto_type ty = _t6500.data.ECast.ty;
#line 279 "src/fmt.tr"
        return ({ __auto_type _ord_t6505 = (({ TrStr _tr_cl = (Formatter_operand_str(self, x)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" as ", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t6505); TrStr _tr_cr = (Formatter_type_str(self, ty)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
    } else if (_t6500.tag == Expr_EFString) {
        __auto_type parts = _t6500.data.EFString.parts;
        return Formatter_fstring_str(self, parts);
    } else if (_t6500.tag == Expr_ETryExpr) {
        __auto_type x = _t6500.data.ETryExpr.expr;
        return ({ TrStr _tr_cl = (Formatter_operand_str(self, x)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("?", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t6500.tag == Expr_EClosure) {
        __auto_type params = _t6500.data.EClosure.params;
__auto_type ret_ty = _t6500.data.EClosure.ret_ty;
__auto_type body = _t6500.data.EClosure.body;
__auto_type is_async = _t6500.data.EClosure.is_async;
#line 283 "src/fmt.tr"
        TrStr _trret845 = Formatter_closure_str(self, params, ret_ty, body, is_async);
        return _trret845;
    } else if (_t6500.tag == Expr_ESuperMethodCall) {
        __auto_type base = _t6500.data.ESuperMethodCall.base_class;
__auto_type m = _t6500.data.ESuperMethodCall.method;
__auto_type args = _t6500.data.ESuperMethodCall.args;
#line 285 "src/fmt.tr"
        TrStr _trret846 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("super.", 6LL)), (m))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("(", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (Formatter_args_str(self, args)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret846;
    } else if (_t6500.tag == Expr_ESuperPropAccess) {
        __auto_type base = _t6500.data.ESuperPropAccess.base_class;
__auto_type p = _t6500.data.ESuperPropAccess.prop;
#line 287 "src/fmt.tr"
        TrStr _trret847 = _tr_strx_concatv((_tr_str_lit_len("super.", 6LL)), (p));
        return _trret847;
    } else if (_t6500.tag == Expr_EList) {
        __auto_type items = _t6500.data.EList.items;
        return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_args_str(self, items)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("[", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("]", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t6500.tag == Expr_ESet) {
        __auto_type items = _t6500.data.ESet.items;
        return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_args_str(self, items)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("{", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("}", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t6500.tag == Expr_EDict) {
        __auto_type keys = _t6500.data.EDict.keys;
__auto_type vals = _t6500.data.EDict.vals;
        return Formatter_dict_str(self, keys, vals);
    } else if (_t6500.tag == Expr_ETuple) {
        __auto_type items = _t6500.data.ETuple.items;
        return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_args_str(self, items)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("(", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t6500.tag == Expr_EListComp) {
        __auto_type elem = _t6500.data.EListComp.element;
__auto_type gens = _t6500.data.EListComp.generators;
        return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_comp_str(self, elem, gens)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("[", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("]", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t6500.tag == Expr_EGeneratorExpr) {
        __auto_type elem = _t6500.data.EGeneratorExpr.element;
__auto_type gens = _t6500.data.EGeneratorExpr.generators;
        return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_comp_str(self, elem, gens)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("(", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t6500.tag == Expr_ESlice) {
        __auto_type a = _t6500.data.ESlice.start;
__auto_type b = _t6500.data.ESlice.stop;
__auto_type c = _t6500.data.ESlice.step;
        return Formatter_slice_str(self, a, b, c);
    } else if (_t6500.tag == Expr_EAwait) {
        __auto_type x = _t6500.data.EAwait.expr;
        return ({ TrStr _tr_cr = (Formatter_operand_str(self, x)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("await ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
    } else if (_t6500.tag == Expr_EYield) {
        __auto_type x = _t6500.data.EYield.expr;
#line 297 "src/fmt.tr"
        if ((((unsigned long long)(x)) == ((unsigned long long)(0LL)))) {
#line 297 "src/fmt.tr"
            return _tr_str_lit_len("yield", 5LL);
        }
#line 298 "src/fmt.tr"
        return ({ TrStr _tr_cr = (Formatter_expr_str(self, x)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("yield ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
    } else if (_t6500.tag == Expr_ERange) {
        __auto_type a = _t6500.data.ERange.start;
__auto_type b = _t6500.data.ERange.end;
__auto_type inclusive = _t6500.data.ERange.inclusive;
#line 300 "src/fmt.tr"
        TrStr sep = _tr_str_lit_len("..", 2LL);
#line 301 "src/fmt.tr"
        if (inclusive) {
#line 301 "src/fmt.tr"
            TrStr _strtmp_t6506 = _tr_str_lit_len("..=", 3LL);
            _tr_str_release(sep);
            sep = _strtmp_t6506;
        }
#line 302 "src/fmt.tr"
        TrStr _trret848 = ({ __auto_type _ord_t6507 = (({ TrStr _tr_cl = (Formatter_operand_str(self, a)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (sep)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t6507); TrStr _tr_cr = (Formatter_operand_str(self, b)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
        _tr_str_release(sep);
        return _trret848;
    } else if (_t6500.tag == Expr_ESizeOf) {
        __auto_type ty = _t6500.data.ESizeOf.ty;
        return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_type_str(self, ty)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("sizeof(", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    } else if (_t6500.tag == Expr_EIfElse) {
        __auto_type c = _t6500.data.EIfElse.cond;
__auto_type t = _t6500.data.EIfElse.then_expr;
__auto_type f = _t6500.data.EIfElse.else_expr;
#line 305 "src/fmt.tr"
        return ({ __auto_type _ord_t6508 = (({ TrStr _tr_cl = (Formatter_operand_str(self, t)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" if ", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t6509 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6508); TrStr _tr_cr = (Formatter_operand_str(self, c)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" else ", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t6509); TrStr _tr_cr = (Formatter_operand_str(self, f)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
    } else if (_t6500.tag == Expr_ETypeArg) {
        __auto_type ty = _t6500.data.ETypeArg.ty;
        return Formatter_type_str(self, ty);
    } else if (1) {
        __auto_type _ = _t6500;
#line 308 "src/fmt.tr"
        self->unsupported = true;
#line 309 "src/fmt.tr"
        return _tr_str_lit_len("", 0LL);
    }
}

__attribute__((hot)) TrStr Formatter_fstring_str(Formatter* self, List_ptr* parts) {
#line 312 "src/fmt.tr"
    TrStr s = _tr_str_lit_len("f\"", 2LL);
#line 313 "src/fmt.tr"
    long long i = 0LL;
#line 314 "src/fmt.tr"
    while ((i < parts->len)) {
#line 315 "src/fmt.tr"
        FStringPart* part = ((FStringPart*)List_ptr_get(parts, i));
#line 316 "src/fmt.tr"
        if (part->is_expr) {
#line 317 "src/fmt.tr"
            bool saved = self->in_fstring;
#line 318 "src/fmt.tr"
            self->in_fstring = true;
#line 319 "src/fmt.tr"
            TrStr es = Formatter_expr_str(self, part->expr);
#line 320 "src/fmt.tr"
            self->in_fstring = saved;
#line 321 "src/fmt.tr"
            TrStr _strtmp_t6512 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len("{", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (es)); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t6512;
#line 322 "src/fmt.tr"
            if ((_tr_str_lenv((part->fmt_spec)) > 0LL)) {
#line 323 "src/fmt.tr"
                TrStr _strtmp_t6515 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (part->fmt_spec)); _tr_str_release(_tr_cl); _tr_cres; });
                _tr_str_release(s);
                s = _strtmp_t6515;
            }
#line 324 "src/fmt.tr"
            TrStr _strtmp_t6517 = _tr_strx_concatv((s), (_tr_str_lit_len("}", 1LL)));
            _tr_str_release(s);
            s = _strtmp_t6517;
            _tr_str_release(es);
        } else {
#line 327 "src/fmt.tr"
            TrStr _strtmp_t6521 = ({ TrStr _apt_t6520 = _tr_str_retain(part->text); __auto_type _wr = (({ TrStr _tr_cr = (_tr_str_replacev((_tr_str_replacev((Formatter_escape_str(self, _apt_t6520)), (_tr_str_lit_len("{", 1LL)), (_tr_str_lit_len("{{", 2LL)))), (_tr_str_lit_len("}", 1LL)), (_tr_str_lit_len("}}", 2LL)))); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); _tr_str_release(_apt_t6520); _wr; });
            _tr_str_release(s);
            s = _strtmp_t6521;
        }
#line 328 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 329 "src/fmt.tr"
    TrStr _trret849 = _tr_strx_concatv((s), (_tr_str_lit_len("\"", 1LL)));
    _tr_str_release(s);
    return _trret849;
}

__attribute__((hot)) TrStr Formatter_dict_str(Formatter* self, List_ptr* keys, List_ptr* vals) {
#line 332 "src/fmt.tr"
    if ((keys->len == 0LL)) {
#line 332 "src/fmt.tr"
        return _tr_str_lit_len("{}", 2LL);
    }
#line 333 "src/fmt.tr"
    TrStr s = _tr_str_lit_len("{", 1LL);
#line 334 "src/fmt.tr"
    long long i = 0LL;
#line 335 "src/fmt.tr"
    while ((i < keys->len)) {
#line 336 "src/fmt.tr"
        if ((i > 0LL)) {
#line 336 "src/fmt.tr"
            TrStr _strtmp_t6523 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
            _tr_str_release(s);
            s = _strtmp_t6523;
        }
#line 337 "src/fmt.tr"
        TrStr _strtmp_t6528 = ({ __auto_type _ord_t6527 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_expr_str(self, ((Expr*)List_ptr_get(keys, i)))); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t6527); TrStr _tr_cr = (Formatter_expr_str(self, ((Expr*)List_ptr_get(vals, i)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
        _tr_str_release(s);
        s = _strtmp_t6528;
#line 338 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 339 "src/fmt.tr"
    TrStr _trret850 = _tr_strx_concatv((s), (_tr_str_lit_len("}", 1LL)));
    _tr_str_release(s);
    return _trret850;
}

__attribute__((hot)) TrStr Formatter_comp_str(Formatter* self, Expr* elem, List_ptr* gens) {
#line 342 "src/fmt.tr"
    TrStr s = Formatter_expr_str(self, elem);
#line 343 "src/fmt.tr"
    long long i = 0LL;
#line 344 "src/fmt.tr"
    while ((i < gens->len)) {
#line 345 "src/fmt.tr"
        Comprehension* g = (*((Comprehension**)List_ptr_get(gens, i)));
#line 346 "src/fmt.tr"
        TrStr _strtmp_t6534 = ({ __auto_type _ord_t6533 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" for ", 5LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (g->target)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" in ", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t6533); TrStr _tr_cr = (Formatter_expr_str(self, g->iter)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
        _tr_str_release(s);
        s = _strtmp_t6534;
#line 347 "src/fmt.tr"
        long long j = 0LL;
#line 348 "src/fmt.tr"
        while ((j < g->ifs->len)) {
#line 349 "src/fmt.tr"
            TrStr _strtmp_t6537 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" if ", 4LL)))); TrStr _tr_cr = (Formatter_expr_str(self, ((Expr*)List_ptr_get(g->ifs, j)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t6537;
#line 350 "src/fmt.tr"
            j = (j + 1LL);
        }
#line 351 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 352 "src/fmt.tr"
    TrStr _trret851 = _tr_str_retain(s);
    _tr_str_release(s);
    return _trret851;
}

__attribute__((hot)) TrStr Formatter_slice_str(Formatter* self, Expr* a, Expr* b, Expr* c) {
#line 355 "src/fmt.tr"
    TrStr s = _tr_str_lit_len("", 0LL);
#line 356 "src/fmt.tr"
    if ((((unsigned long long)(a)) != ((unsigned long long)(0LL)))) {
#line 356 "src/fmt.tr"
        TrStr _strtmp_t6539 = ({ TrStr _tr_cr = (Formatter_expr_str(self, a)); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t6539;
    }
#line 357 "src/fmt.tr"
    TrStr _strtmp_t6541 = _tr_strx_concatv((s), (_tr_str_lit_len(":", 1LL)));
    _tr_str_release(s);
    s = _strtmp_t6541;
#line 358 "src/fmt.tr"
    if ((((unsigned long long)(b)) != ((unsigned long long)(0LL)))) {
#line 358 "src/fmt.tr"
        TrStr _strtmp_t6543 = ({ TrStr _tr_cr = (Formatter_expr_str(self, b)); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t6543;
    }
#line 359 "src/fmt.tr"
    if ((((unsigned long long)(c)) != ((unsigned long long)(0LL)))) {
#line 359 "src/fmt.tr"
        TrStr _strtmp_t6546 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (Formatter_expr_str(self, c)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t6546;
    }
#line 360 "src/fmt.tr"
    TrStr _trret852 = _tr_str_retain(s);
    _tr_str_release(s);
    return _trret852;
}

__attribute__((hot)) TrStr Formatter_closure_str(Formatter* self, List_ptr* params, AstType** ret_ty, Block* body, bool is_async) {
#line 363 "src/fmt.tr"
    TrStr s = _tr_str_lit_len("", 0LL);
#line 364 "src/fmt.tr"
    if (is_async) {
#line 364 "src/fmt.tr"
        TrStr _strtmp_t6547 = _tr_str_lit_len("async ", 6LL);
        _tr_str_release(s);
        s = _strtmp_t6547;
    }
#line 365 "src/fmt.tr"
    TrStr _strtmp_t6551 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len("def (", 5LL)))); TrStr _tr_cr = (Formatter_params_str(self, params)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    _tr_str_release(s);
    s = _strtmp_t6551;
#line 366 "src/fmt.tr"
    if ((((unsigned long long)(ret_ty)) != ((unsigned long long)(0LL)))) {
#line 367 "src/fmt.tr"
        TrStr rt = Formatter_type_str(self, ret_ty);
#line 368 "src/fmt.tr"
        if (((_tr_str_lenv((rt)) > 0LL) && (!_tr_str_eqv((rt), (_tr_str_lit_len("void", 4LL)))))) {
#line 368 "src/fmt.tr"
            TrStr _strtmp_t6554 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" -> ", 4LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (rt)); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t6554;
        }
        _tr_str_release(rt);
    }
#line 369 "src/fmt.tr"
    TrStr _strtmp_t6556 = _tr_strx_concatv((s), (_tr_str_lit_len(":", 1LL)));
    _tr_str_release(s);
    s = _strtmp_t6556;
#line 374 "src/fmt.tr"
    Stmt* real = (Stmt*)(0LL);
#line 375 "src/fmt.tr"
    long long _tr_v_count = 0LL;
#line 376 "src/fmt.tr"
    long long i = 0LL;
#line 377 "src/fmt.tr"
    while ((i < body->stmts->len)) {
#line 378 "src/fmt.tr"
        __auto_type _t6557 = (*((Stmt*)List_ptr_get(body->stmts, i)));
        if (_t6557.tag == Stmt_SLine) {
            __auto_type _ = _t6557.data.SLine.n;
            /* pass */
        } else if (1) {
            __auto_type _ = _t6557;
#line 381 "src/fmt.tr"
            _tr_v_count = (_tr_v_count + 1LL);
#line 382 "src/fmt.tr"
            real = ((Stmt*)List_ptr_get(body->stmts, i));
        }
#line 383 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 384 "src/fmt.tr"
    if ((_tr_v_count == 1LL)) {
#line 385 "src/fmt.tr"
        __auto_type _t6558 = (*real);
        if (_t6558.tag == Stmt_SReturn) {
            __auto_type v = _t6558.data.SReturn.val;
#line 387 "src/fmt.tr"
            if ((((unsigned long long)(v)) == ((unsigned long long)(0LL)))) {
#line 387 "src/fmt.tr"
                TrStr _trret853 = _tr_strx_concatv((s), (_tr_str_lit_len(" return", 7LL)));
                _tr_str_release(s);
                return _trret853;
            }
#line 388 "src/fmt.tr"
            TrStr _trret854 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" return ", 8LL)))); TrStr _tr_cr = (Formatter_expr_str(self, v)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            return _trret854;
        } else if (_t6558.tag == Stmt_SExpr) {
            __auto_type e = _t6558.data.SExpr.expr;
            TrStr _trret855 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" ", 1LL)))); TrStr _tr_cr = (Formatter_expr_str(self, e)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            return _trret855;
        } else if (1) {
            __auto_type _ = _t6558;
#line 391 "src/fmt.tr"
            self->unsupported = true;
#line 392 "src/fmt.tr"
            TrStr _trret856 = _tr_str_retain(s);
            _tr_str_release(s);
            return _trret856;
        }
    }
#line 393 "src/fmt.tr"
    self->unsupported = true;
#line 394 "src/fmt.tr"
    TrStr _trret857 = _tr_str_retain(s);
    _tr_str_release(s);
    return _trret857;
}

__attribute__((hot)) TrStr Formatter_params_str(Formatter* self, List_ptr* params) {
#line 398 "src/fmt.tr"
    TrStr s = _tr_str_lit_len("", 0LL);
#line 399 "src/fmt.tr"
    long long i = 0LL;
#line 400 "src/fmt.tr"
    while ((i < params->len)) {
#line 401 "src/fmt.tr"
        if ((i > 0LL)) {
#line 401 "src/fmt.tr"
            TrStr _strtmp_t6560 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
            _tr_str_release(s);
            s = _strtmp_t6560;
        }
#line 402 "src/fmt.tr"
        Param* p = ((Param*)List_ptr_get(params, i));
#line 406 "src/fmt.tr"
        ({ TrStr _ap_t6561 = (p->name); _tr_str_append(&s, _ap_t6561); });
#line 407 "src/fmt.tr"
        TrStr tn = Formatter_type_str(self, p->ty);
#line 408 "src/fmt.tr"
        if (((_tr_str_lenv((tn)) > 0LL) && (!_tr_str_eqv((tn), (_tr_str_lit_len("void", 4LL)))))) {
#line 409 "src/fmt.tr"
            TrStr _strtmp_t6564 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(": ", 2LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (tn)); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t6564;
        }
#line 410 "src/fmt.tr"
        if (p->is_variadic) {
#line 410 "src/fmt.tr"
            TrStr _strtmp_t6566 = _tr_strx_concatv((s), (_tr_str_lit_len("...", 3LL)));
            _tr_str_release(s);
            s = _strtmp_t6566;
        }
#line 411 "src/fmt.tr"
        i = (i + 1LL);
        _tr_str_release(tn);
    }
#line 412 "src/fmt.tr"
    TrStr _trret858 = _tr_str_retain(s);
    _tr_str_release(s);
    return _trret858;
}

__attribute__((hot)) void Formatter_emit_decorators(Formatter* self, List_ptr* decs) {
#line 415 "src/fmt.tr"
    long long i = 0LL;
#line 416 "src/fmt.tr"
    while ((i < decs->len)) {
#line 417 "src/fmt.tr"
        Decorator* d = ((Decorator*)List_ptr_get(decs, i));
#line 418 "src/fmt.tr"
        if ((d->args->len > 0LL)) {
#line 419 "src/fmt.tr"
            ({ __auto_type _ord_t6567 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("@", 1LL)), (d->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("(", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t6568 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6567); TrStr _tr_cr = (Formatter_args_str(self, d->args)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_line(self, _at_t6568); _tr_str_release(_at_t6568); });
        } else {
#line 421 "src/fmt.tr"
            ({ TrStr _at_t6569 = (_tr_strx_concatv((_tr_str_lit_len("@", 1LL)), (d->name))); Formatter_line(self, _at_t6569); _tr_str_release(_at_t6569); });
        }
#line 422 "src/fmt.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void Formatter_emit_block(Formatter* self, Block* b) {
#line 427 "src/fmt.tr"
    long long cur_line = 0LL;
#line 428 "src/fmt.tr"
    long long i = 0LL;
#line 429 "src/fmt.tr"
    while ((i < b->stmts->len)) {
#line 430 "src/fmt.tr"
        Stmt* sp = ((Stmt*)List_ptr_get(b->stmts, i));
#line 431 "src/fmt.tr"
        __auto_type _t6570 = (*sp);
        if (_t6570.tag == Stmt_SLine) {
            __auto_type n = _t6570.data.SLine.n;
#line 433 "src/fmt.tr"
            Formatter_flush_standalone_before(self, n);
#line 434 "src/fmt.tr"
            cur_line = n;
        } else if (1) {
            __auto_type _ = _t6570;
#line 436 "src/fmt.tr"
            Formatter_emit_stmt(self, sp, cur_line);
        }
#line 437 "src/fmt.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void Formatter_emit_simple(Formatter* self, TrStr text, long long src_line) {
#line 441 "src/fmt.tr"
    ({ TrStr _ord_t6571 = (Formatter_pad(self)); StringBuilder_append(self->out, _ord_t6571); _tr_str_release(_ord_t6571); });
#line 442 "src/fmt.tr"
    StringBuilder_append(self->out, text);
#line 443 "src/fmt.tr"
    ({ TrStr _ord_t6572 = (Formatter_trailing_for(self, src_line)); StringBuilder_append(self->out, _ord_t6572); _tr_str_release(_ord_t6572); });
#line 444 "src/fmt.tr"
    StringBuilder_append(self->out, _tr_str_lit_len("\n", 1LL));
}

__attribute__((hot)) void Formatter_emit_stmt(Formatter* self, Stmt* sp, long long src_line) {
#line 447 "src/fmt.tr"
    __auto_type _t6573 = (*sp);
    if (_t6573.tag == Stmt_SExpr) {
        __auto_type e = _t6573.data.SExpr.expr;
        ({ TrStr _at_t6574 = (Formatter_expr_str(self, e)); Formatter_emit_simple(self, _at_t6574, src_line); _tr_str_release(_at_t6574); });
    } else if (_t6573.tag == Stmt_SLet) {
        __auto_type name = _t6573.data.SLet.name;
__auto_type own = _t6573.data.SLet.ownership;
__auto_type is_mut = _t6573.data.SLet.is_mut;
__auto_type is_const = _t6573.data.SLet.is_const;
__auto_type is_shared = _t6573.data.SLet.is_shared;
__auto_type ty = _t6573.data.SLet.ty;
__auto_type val = _t6573.data.SLet.val;
#line 450 "src/fmt.tr"
        ({ TrStr _at_t6575 = (Formatter_let_str(self, name, own, is_mut, is_const, is_shared, ty, val)); Formatter_emit_simple(self, _at_t6575, src_line); _tr_str_release(_at_t6575); });
    } else if (_t6573.tag == Stmt_SMultiLet) {
        __auto_type names = _t6573.data.SMultiLet.names;
__auto_type is_mut = _t6573.data.SMultiLet.is_mut;
__auto_type val = _t6573.data.SMultiLet.val;
#line 452 "src/fmt.tr"
        TrStr pfx = _tr_str_lit_len("", 0LL);
#line 453 "src/fmt.tr"
        if (is_mut) {
#line 453 "src/fmt.tr"
            TrStr _strtmp_t6576 = _tr_str_lit_len("mut ", 4LL);
            _tr_str_release(pfx);
            pfx = _strtmp_t6576;
        }
#line 454 "src/fmt.tr"
        TrStr ns = _tr_str_lit_len("", 0LL);
#line 455 "src/fmt.tr"
        long long k = 0LL;
#line 456 "src/fmt.tr"
        while ((k < names->len)) {
#line 457 "src/fmt.tr"
            if ((k > 0LL)) {
#line 457 "src/fmt.tr"
                ({ TrStr _ap_t6577 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&ns, _ap_t6577); });
            }
#line 458 "src/fmt.tr"
            ({ TrStr _ap_t6578 = (List_TrStr_get(names, k)); _tr_str_append(&ns, _ap_t6578); _tr_str_release(_ap_t6578); });
#line 459 "src/fmt.tr"
            k = (k + 1LL);
        }
#line 460 "src/fmt.tr"
        ({ TrStr _at_t6579 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((pfx), (ns))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" = ", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (Formatter_expr_str(self, val)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t6579, src_line); _tr_str_release(_at_t6579); });
        _tr_str_release(pfx);
        _tr_str_release(ns);
    } else if (_t6573.tag == Stmt_SAssign) {
        __auto_type t = _t6573.data.SAssign.target;
__auto_type v = _t6573.data.SAssign.val;
#line 462 "src/fmt.tr"
        ({ __auto_type _ord_t6580 = (({ TrStr _tr_cl = (Formatter_expr_str(self, t)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" = ", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t6581 = (({ TrStr _tr_cl = (_ord_t6580); TrStr _tr_cr = (Formatter_expr_str(self, v)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t6581, src_line); _tr_str_release(_at_t6581); });
    } else if (_t6573.tag == Stmt_SReturn) {
        __auto_type v = _t6573.data.SReturn.val;
#line 464 "src/fmt.tr"
        if ((((unsigned long long)(v)) == ((unsigned long long)(0LL)))) {
#line 464 "src/fmt.tr"
            Formatter_emit_simple(self, _tr_str_lit_len("return", 6LL), src_line);
        } else {
#line 465 "src/fmt.tr"
            ({ TrStr _at_t6582 = (({ TrStr _tr_cr = (Formatter_expr_str(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("return ", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t6582, src_line); _tr_str_release(_at_t6582); });
        }
    } else if (_t6573.tag == Stmt_SBreak) {
        __auto_type bv = _t6573.data.SBreak.val;
#line 467 "src/fmt.tr"
        if ((((unsigned long long)(bv)) == ((unsigned long long)(0LL)))) {
#line 467 "src/fmt.tr"
            Formatter_emit_simple(self, _tr_str_lit_len("break", 5LL), src_line);
        } else {
#line 468 "src/fmt.tr"
            ({ TrStr _at_t6583 = (({ TrStr _tr_cr = (Formatter_expr_str(self, bv)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("break ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t6583, src_line); _tr_str_release(_at_t6583); });
        }
    } else if (_t6573.tag == Stmt_SContinue) {
        Formatter_emit_simple(self, _tr_str_lit_len("continue", 8LL), src_line);
    } else if (_t6573.tag == Stmt_SPass) {
        Formatter_emit_simple(self, _tr_str_lit_len("pass", 4LL), src_line);
    } else if (_t6573.tag == Stmt_SRaise) {
        __auto_type v = _t6573.data.SRaise.val;
        ({ TrStr _at_t6584 = (({ TrStr _tr_cr = (Formatter_expr_str(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("raise ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t6584, src_line); _tr_str_release(_at_t6584); });
    } else if (_t6573.tag == Stmt_SAssert) {
        __auto_type c = _t6573.data.SAssert.cond;
__auto_type m = _t6573.data.SAssert.msg;
#line 473 "src/fmt.tr"
        if ((((unsigned long long)(m)) == ((unsigned long long)(0LL)))) {
#line 473 "src/fmt.tr"
            ({ TrStr _at_t6585 = (({ TrStr _tr_cr = (Formatter_expr_str(self, c)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("assert ", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t6585, src_line); _tr_str_release(_at_t6585); });
        } else {
#line 474 "src/fmt.tr"
            ({ __auto_type _ord_t6586 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_expr_str(self, c)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("assert ", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(", ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t6587 = (({ TrStr _tr_cl = (_ord_t6586); TrStr _tr_cr = (Formatter_expr_str(self, m)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t6587, src_line); _tr_str_release(_at_t6587); });
        }
    } else if (_t6573.tag == Stmt_SUnsafe) {
        __auto_type body = _t6573.data.SUnsafe.body;
#line 476 "src/fmt.tr"
        Formatter_emit_simple(self, _tr_str_lit_len("unsafe:", 7LL), src_line);
#line 477 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 478 "src/fmt.tr"
        Formatter_emit_block(self, body);
#line 479 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t6573.tag == Stmt_SIf) {
        __auto_type cond = _t6573.data.SIf.cond;
__auto_type then_b = _t6573.data.SIf.then_b;
__auto_type elifs = _t6573.data.SIf.elifs;
__auto_type else_b = _t6573.data.SIf.else_b;
#line 481 "src/fmt.tr"
        ({ TrStr _at_t6588 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_expr_str(self, cond)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("if ", 3LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_emit_simple(self, _at_t6588, src_line); _tr_str_release(_at_t6588); });
#line 482 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 483 "src/fmt.tr"
        Formatter_emit_block(self, then_b);
#line 484 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
#line 485 "src/fmt.tr"
        long long ei = 0LL;
#line 486 "src/fmt.tr"
        while ((ei < elifs->len)) {
#line 487 "src/fmt.tr"
            ElifClause* ec = ((ElifClause*)List_ptr_get(elifs, ei));
#line 488 "src/fmt.tr"
            ({ TrStr _at_t6589 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_expr_str(self, ec->cond)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("elif ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_line(self, _at_t6589); _tr_str_release(_at_t6589); });
#line 489 "src/fmt.tr"
            self->indent = (self->indent + 1LL);
#line 490 "src/fmt.tr"
            Formatter_emit_block(self, (*ec->body));
#line 491 "src/fmt.tr"
            self->indent = (self->indent - 1LL);
#line 492 "src/fmt.tr"
            ei = (ei + 1LL);
        }
#line 493 "src/fmt.tr"
        if ((else_b->stmts->len > 0LL)) {
#line 494 "src/fmt.tr"
            Formatter_line(self, _tr_str_lit_len("else:", 5LL));
#line 495 "src/fmt.tr"
            self->indent = (self->indent + 1LL);
#line 496 "src/fmt.tr"
            Formatter_emit_block(self, else_b);
#line 497 "src/fmt.tr"
            self->indent = (self->indent - 1LL);
        }
    } else if (_t6573.tag == Stmt_SWhile) {
        __auto_type cond = _t6573.data.SWhile.cond;
__auto_type body = _t6573.data.SWhile.body;
__auto_type decs = _t6573.data.SWhile.decorators;
#line 499 "src/fmt.tr"
        ({ TrStr _at_t6590 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_expr_str(self, cond)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("while ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_emit_simple(self, _at_t6590, src_line); _tr_str_release(_at_t6590); });
#line 500 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 501 "src/fmt.tr"
        Formatter_emit_block(self, body);
#line 502 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t6573.tag == Stmt_SFor) {
        __auto_type var = _t6573.data.SFor.var;
__auto_type it = _t6573.data.SFor.iter;
__auto_type body = _t6573.data.SFor.body;
__auto_type decs = _t6573.data.SFor.decorators;
#line 504 "src/fmt.tr"
        ({ TrStr _at_t6591 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("for ", 4LL)), (var))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" in ", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (Formatter_expr_str(self, it)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_emit_simple(self, _at_t6591, src_line); _tr_str_release(_at_t6591); });
#line 505 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 506 "src/fmt.tr"
        Formatter_emit_block(self, body);
#line 507 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t6573.tag == Stmt_SForUnpack) {
        __auto_type vars = _t6573.data.SForUnpack.vars;
__auto_type it = _t6573.data.SForUnpack.iter;
__auto_type body = _t6573.data.SForUnpack.body;
#line 509 "src/fmt.tr"
        TrStr vs = _tr_str_lit_len("", 0LL);
#line 510 "src/fmt.tr"
        long long k = 0LL;
#line 511 "src/fmt.tr"
        while ((k < vars->len)) {
#line 512 "src/fmt.tr"
            if ((k > 0LL)) {
#line 512 "src/fmt.tr"
                ({ TrStr _ap_t6592 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&vs, _ap_t6592); });
            }
#line 513 "src/fmt.tr"
            ({ TrStr _ap_t6593 = (List_TrStr_get(vars, k)); _tr_str_append(&vs, _ap_t6593); _tr_str_release(_ap_t6593); });
#line 514 "src/fmt.tr"
            k = (k + 1LL);
        }
#line 515 "src/fmt.tr"
        ({ TrStr _at_t6594 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("for ", 4LL)), (vs))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" in ", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (Formatter_expr_str(self, it)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_emit_simple(self, _at_t6594, src_line); _tr_str_release(_at_t6594); });
#line 516 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 517 "src/fmt.tr"
        Formatter_emit_block(self, body);
#line 518 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
        _tr_str_release(vs);
    } else if (_t6573.tag == Stmt_SMatch) {
        __auto_type e = _t6573.data.SMatch.expr;
__auto_type arms = _t6573.data.SMatch.arms;
#line 520 "src/fmt.tr"
        ({ TrStr _at_t6595 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_expr_str(self, e)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("match ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_emit_simple(self, _at_t6595, src_line); _tr_str_release(_at_t6595); });
#line 521 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 522 "src/fmt.tr"
        long long ai = 0LL;
#line 523 "src/fmt.tr"
        while ((ai < arms->len)) {
#line 524 "src/fmt.tr"
            MatchArm* arm = ((MatchArm*)List_ptr_get(arms, ai));
#line 525 "src/fmt.tr"
            TrStr head = ({ TrStr _tr_cr = (Formatter_pattern_str(self, arm->pat)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("case ", 5LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
#line 526 "src/fmt.tr"
            if ((((unsigned long long)(arm->guard)) != ((unsigned long long)(0LL)))) {
#line 527 "src/fmt.tr"
                ({ TrStr _ap_t6596 = (_tr_str_lit_len(" if ", 4LL)); TrStr _ap_t6597 = (Formatter_expr_str(self, arm->guard)); _tr_str_append(&head, _ap_t6596); _tr_str_append(&head, _ap_t6597); _tr_str_release(_ap_t6597); });
            }
#line 528 "src/fmt.tr"
            ({ TrStr _at_t6598 = (_tr_strx_concatv((head), (_tr_str_lit_len(":", 1LL)))); Formatter_line(self, _at_t6598); _tr_str_release(_at_t6598); });
#line 529 "src/fmt.tr"
            self->indent = (self->indent + 1LL);
#line 530 "src/fmt.tr"
            Formatter_emit_block(self, (*arm->body));
#line 531 "src/fmt.tr"
            self->indent = (self->indent - 1LL);
#line 532 "src/fmt.tr"
            ai = (ai + 1LL);
            _tr_str_release(head);
        }
#line 533 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t6573.tag == Stmt_STry) {
        __auto_type try_b = _t6573.data.STry.try_body;
__auto_type catches = _t6573.data.STry.catches;
__auto_type finally_b = _t6573.data.STry.finally_b;
#line 535 "src/fmt.tr"
        Formatter_emit_simple(self, _tr_str_lit_len("try:", 4LL), src_line);
#line 536 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 537 "src/fmt.tr"
        Formatter_emit_block(self, try_b);
#line 538 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
#line 539 "src/fmt.tr"
        long long ci2 = 0LL;
#line 540 "src/fmt.tr"
        while ((ci2 < catches->len)) {
#line 541 "src/fmt.tr"
            CatchClause* cc = (*((CatchClause**)List_ptr_get(catches, ci2)));
#line 542 "src/fmt.tr"
            TrStr head = _tr_str_lit_len("except", 6LL);
#line 543 "src/fmt.tr"
            if ((((unsigned long long)(cc->err_type)) != ((unsigned long long)(0LL)))) {
#line 544 "src/fmt.tr"
                TrStr et = Formatter_type_str(self, cc->err_type);
#line 545 "src/fmt.tr"
                if (((_tr_str_lenv((et)) > 0LL) && (!_tr_str_eqv((et), (_tr_str_lit_len("void", 4LL)))))) {
#line 546 "src/fmt.tr"
                    ({ TrStr _ap_t6599 = (_tr_str_lit_len(" ", 1LL)); TrStr _ap_t6600 = (et); _tr_str_append(&head, _ap_t6599); _tr_str_append(&head, _ap_t6600); });
                }
                _tr_str_release(et);
            }
#line 547 "src/fmt.tr"
            if ((_tr_str_lenv((cc->err_name)) > 0LL)) {
#line 548 "src/fmt.tr"
                ({ TrStr _ap_t6601 = (_tr_str_lit_len(" as ", 4LL)); TrStr _ap_t6602 = (cc->err_name); _tr_str_append(&head, _ap_t6601); _tr_str_append(&head, _ap_t6602); });
            }
#line 549 "src/fmt.tr"
            ({ TrStr _at_t6603 = (_tr_strx_concatv((head), (_tr_str_lit_len(":", 1LL)))); Formatter_line(self, _at_t6603); _tr_str_release(_at_t6603); });
#line 550 "src/fmt.tr"
            self->indent = (self->indent + 1LL);
#line 551 "src/fmt.tr"
            Formatter_emit_block(self, (*cc->body));
#line 552 "src/fmt.tr"
            self->indent = (self->indent - 1LL);
#line 553 "src/fmt.tr"
            ci2 = (ci2 + 1LL);
            _tr_str_release(head);
        }
#line 554 "src/fmt.tr"
        if ((finally_b->stmts->len > 0LL)) {
#line 555 "src/fmt.tr"
            Formatter_line(self, _tr_str_lit_len("finally:", 8LL));
#line 556 "src/fmt.tr"
            self->indent = (self->indent + 1LL);
#line 557 "src/fmt.tr"
            Formatter_emit_block(self, finally_b);
#line 558 "src/fmt.tr"
            self->indent = (self->indent - 1LL);
        }
    } else if (_t6573.tag == Stmt_SWith) {
        __auto_type items = _t6573.data.SWith.items;
__auto_type aliases = _t6573.data.SWith.aliases;
__auto_type body = _t6573.data.SWith.body;
#line 560 "src/fmt.tr"
        TrStr hs = _tr_str_lit_len("with ", 5LL);
#line 561 "src/fmt.tr"
        long long k = 0LL;
#line 562 "src/fmt.tr"
        while ((k < items->len)) {
#line 563 "src/fmt.tr"
            if ((k > 0LL)) {
#line 563 "src/fmt.tr"
                ({ TrStr _ap_t6604 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&hs, _ap_t6604); });
            }
#line 564 "src/fmt.tr"
            ({ TrStr _ap_t6605 = (Formatter_expr_str(self, ((Expr*)List_ptr_get(items, k)))); _tr_str_append(&hs, _ap_t6605); _tr_str_release(_ap_t6605); });
#line 565 "src/fmt.tr"
            if (((k < aliases->len) && (_tr_str_lenv((List_TrStr_get(aliases, k))) > 0LL))) {
#line 566 "src/fmt.tr"
                ({ TrStr _ap_t6606 = (_tr_str_lit_len(" as ", 4LL)); TrStr _ap_t6607 = (List_TrStr_get(aliases, k)); _tr_str_append(&hs, _ap_t6606); _tr_str_append(&hs, _ap_t6607); _tr_str_release(_ap_t6607); });
            }
#line 567 "src/fmt.tr"
            k = (k + 1LL);
        }
#line 568 "src/fmt.tr"
        ({ TrStr _at_t6608 = (_tr_strx_concatv((hs), (_tr_str_lit_len(":", 1LL)))); Formatter_emit_simple(self, _at_t6608, src_line); _tr_str_release(_at_t6608); });
#line 569 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 570 "src/fmt.tr"
        Formatter_emit_block(self, body);
#line 571 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
        _tr_str_release(hs);
    } else if (_t6573.tag == Stmt_SSpawn) {
        __auto_type e = _t6573.data.SSpawn.expr;
        ({ TrStr _at_t6609 = (({ TrStr _tr_cr = (Formatter_expr_str(self, e)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("spawn ", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_emit_simple(self, _at_t6609, src_line); _tr_str_release(_at_t6609); });
    } else if (_t6573.tag == Stmt_STaskGroup) {
        __auto_type body = _t6573.data.STaskGroup.body;
#line 574 "src/fmt.tr"
        Formatter_emit_simple(self, _tr_str_lit_len("task_group:", 11LL), src_line);
#line 575 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 576 "src/fmt.tr"
        Formatter_emit_block(self, body);
#line 577 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t6573.tag == Stmt_SDefer) {
        __auto_type inner = _t6573.data.SDefer.stmt;
#line 579 "src/fmt.tr"
        ({ TrStr _ord_t6610 = (Formatter_pad(self)); StringBuilder_append(self->out, _ord_t6610); _tr_str_release(_ord_t6610); });
#line 580 "src/fmt.tr"
        StringBuilder_append(self->out, _tr_str_lit_len("defer ", 6LL));
#line 582 "src/fmt.tr"
        Formatter_emit_inline_stmt(self, inner);
#line 583 "src/fmt.tr"
        StringBuilder_append(self->out, _tr_str_lit_len("\n", 1LL));
    } else if (_t6573.tag == Stmt_SGpuBlock) {
        __auto_type body = _t6573.data.SGpuBlock.body;
#line 585 "src/fmt.tr"
        Formatter_emit_simple(self, _tr_str_lit_len("gpu:", 4LL), src_line);
#line 586 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 587 "src/fmt.tr"
        Formatter_emit_block(self, body);
#line 588 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t6573.tag == Stmt_SLocalDecl) {
        __auto_type d = _t6573.data.SLocalDecl.decl;
        Formatter_emit_decl(self, d);
    } else if (1) {
        __auto_type _ = _t6573;
#line 593 "src/fmt.tr"
        self->unsupported = true;
    }
}

__attribute__((hot)) void Formatter_emit_inline_stmt(Formatter* self, Stmt* sp) {
#line 598 "src/fmt.tr"
    __auto_type _t6611 = (*sp);
    if (_t6611.tag == Stmt_SExpr) {
        __auto_type e = _t6611.data.SExpr.expr;
        ({ TrStr _ord_t6612 = (Formatter_expr_str(self, e)); StringBuilder_append(self->out, _ord_t6612); _tr_str_release(_ord_t6612); });
    } else if (_t6611.tag == Stmt_SReturn) {
        __auto_type v = _t6611.data.SReturn.val;
#line 601 "src/fmt.tr"
        if ((((unsigned long long)(v)) == ((unsigned long long)(0LL)))) {
#line 601 "src/fmt.tr"
            StringBuilder_append(self->out, _tr_str_lit_len("return", 6LL));
        } else {
#line 602 "src/fmt.tr"
            ({ TrStr _ord_t6613 = (({ TrStr _tr_cr = (Formatter_expr_str(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("return ", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); StringBuilder_append(self->out, _ord_t6613); _tr_str_release(_ord_t6613); });
        }
    } else if (_t6611.tag == Stmt_SAssign) {
        __auto_type t = _t6611.data.SAssign.target;
__auto_type v = _t6611.data.SAssign.val;
        ({ __auto_type _ord_t6614 = (({ TrStr _tr_cl = (Formatter_expr_str(self, t)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" = ", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t6615 = (({ TrStr _tr_cl = (_ord_t6614); TrStr _tr_cr = (Formatter_expr_str(self, v)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); StringBuilder_append(self->out, _ord_t6615); _tr_str_release(_ord_t6615); });
    } else if (1) {
        __auto_type _ = _t6611;
        /* pass */
    }
}

__attribute__((hot)) TrStr Formatter_let_str(Formatter* self, TrStr name, Ownership own, bool is_mut, bool is_const, bool is_shared, AstType** ty, Expr* val) {
#line 609 "src/fmt.tr"
    TrStr s = _tr_str_lit_len("", 0LL);
#line 610 "src/fmt.tr"
    if (is_const) {
#line 610 "src/fmt.tr"
        TrStr _strtmp_t6616 = _tr_str_lit_len("const ", 6LL);
        _tr_str_release(s);
        s = _strtmp_t6616;
    } else if (is_shared) {
#line 611 "src/fmt.tr"
        TrStr _strtmp_t6617 = _tr_str_lit_len("shared ", 7LL);
        _tr_str_release(s);
        s = _strtmp_t6617;
    } else if (is_mut) {
#line 612 "src/fmt.tr"
        TrStr _strtmp_t6618 = _tr_str_lit_len("mut ", 4LL);
        _tr_str_release(s);
        s = _strtmp_t6618;
    }
#line 613 "src/fmt.tr"
    ({ TrStr _ap_t6619 = (name); _tr_str_append(&s, _ap_t6619); });
#line 614 "src/fmt.tr"
    TrStr tn = Formatter_type_str(self, ty);
#line 615 "src/fmt.tr"
    if (((_tr_str_lenv((tn)) > 0LL) && (!_tr_str_eqv((tn), (_tr_str_lit_len("void", 4LL)))))) {
#line 616 "src/fmt.tr"
        TrStr _strtmp_t6622 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(": ", 2LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (tn)); _tr_str_release(_tr_cl); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t6622;
    }
#line 617 "src/fmt.tr"
    if ((((unsigned long long)(val)) != ((unsigned long long)(0LL)))) {
#line 618 "src/fmt.tr"
        TrStr _strtmp_t6625 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" = ", 3LL)))); TrStr _tr_cr = (Formatter_expr_str(self, val)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t6625;
    }
#line 619 "src/fmt.tr"
    TrStr _trret859 = _tr_str_retain(s);
    _tr_str_release(s);
    _tr_str_release(tn);
    return _trret859;
}

__attribute__((hot)) TrStr Formatter_pattern_str(Formatter* self, Pattern p) {
#line 622 "src/fmt.tr"
    __auto_type _t6626 = p;
    if (_t6626.tag == Pattern_PWild) {
        return _tr_str_lit_len("_", 1LL);
    } else if (_t6626.tag == Pattern_PBind) {
        __auto_type n = _t6626.data.PBind.name;
        TrStr _trret860 = _tr_str_retain(n);
        return _trret860;
    } else if (_t6626.tag == Pattern_PLitInt) {
        __auto_type v = _t6626.data.PLitInt.val;
        return fmt_int_lit(v);
    } else if (_t6626.tag == Pattern_PLitStr) {
        __auto_type v = _t6626.data.PLitStr.val;
        TrStr _trret861 = ({ TrStr _tr_cl = (({ TrStr _tr_cr = (Formatter_escape_str(self, v)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("\"", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("\"", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret861;
    } else if (_t6626.tag == Pattern_PLitBool) {
        __auto_type b = _t6626.data.PLitBool.val;
#line 628 "src/fmt.tr"
        if (b) {
#line 628 "src/fmt.tr"
            return _tr_str_lit_len("True", 4LL);
        }
#line 629 "src/fmt.tr"
        return _tr_str_lit_len("False", 5LL);
    } else if (_t6626.tag == Pattern_PVariant) {
        __auto_type tn = _t6626.data.PVariant.type_name;
__auto_type vn = _t6626.data.PVariant.variant;
        TrStr _trret862 = ({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (vn)); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret862;
    } else if (_t6626.tag == Pattern_PVariantBind) {
        __auto_type tn = _t6626.data.PVariantBind.type_name;
__auto_type vn = _t6626.data.PVariantBind.variant;
__auto_type f = _t6626.data.PVariantBind.field;
        TrStr _trret863 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (vn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("(", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (f)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret863;
    } else if (_t6626.tag == Pattern_PVariantBindMany) {
        __auto_type tn = _t6626.data.PVariantBindMany.type_name;
__auto_type vn = _t6626.data.PVariantBindMany.variant;
__auto_type fs = _t6626.data.PVariantBindMany.fields;
#line 633 "src/fmt.tr"
        TrStr s = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (vn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("(", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 634 "src/fmt.tr"
        long long i = 0LL;
#line 635 "src/fmt.tr"
        while ((i < fs->len)) {
#line 636 "src/fmt.tr"
            if ((i > 0LL)) {
#line 636 "src/fmt.tr"
                TrStr _strtmp_t6628 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
                _tr_str_release(s);
                s = _strtmp_t6628;
            }
#line 637 "src/fmt.tr"
            TrStr _strtmp_t6630 = ({ TrStr _tr_cr = (List_TrStr_get(fs, i)); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t6630;
#line 638 "src/fmt.tr"
            i = (i + 1LL);
        }
#line 639 "src/fmt.tr"
        TrStr _trret864 = _tr_strx_concatv((s), (_tr_str_lit_len(")", 1LL)));
        _tr_str_release(s);
        return _trret864;
    } else if (_t6626.tag == Pattern_PVariantNested) {
        __auto_type tn = _t6626.data.PVariantNested.type_name;
__auto_type vn = _t6626.data.PVariantNested.variant;
__auto_type subs = _t6626.data.PVariantNested.subs;
#line 641 "src/fmt.tr"
        TrStr s = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (vn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("(", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 642 "src/fmt.tr"
        long long i = 0LL;
#line 643 "src/fmt.tr"
        while ((i < subs->len)) {
#line 644 "src/fmt.tr"
            if ((i > 0LL)) {
#line 644 "src/fmt.tr"
                TrStr _strtmp_t6632 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
                _tr_str_release(s);
                s = _strtmp_t6632;
            }
#line 645 "src/fmt.tr"
            TrStr _strtmp_t6634 = ({ TrStr _tr_cr = (Formatter_pattern_str(self, List_Pattern_get(subs, i))); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t6634;
#line 646 "src/fmt.tr"
            i = (i + 1LL);
        }
#line 647 "src/fmt.tr"
        TrStr _trret865 = _tr_strx_concatv((s), (_tr_str_lit_len(")", 1LL)));
        _tr_str_release(s);
        return _trret865;
    } else if (_t6626.tag == Pattern_PTuple) {
        __auto_type a = _t6626.data.PTuple.first;
__auto_type b = _t6626.data.PTuple.second;
        TrStr _trret866 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("(", 1LL)), (a))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(", ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (b)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret866;
    } else if (_t6626.tag == Pattern_POr) {
        __auto_type pats = _t6626.data.POr.patterns;
#line 650 "src/fmt.tr"
        TrStr s = _tr_str_lit_len("", 0LL);
#line 651 "src/fmt.tr"
        long long i = 0LL;
#line 652 "src/fmt.tr"
        while ((i < pats->len)) {
#line 653 "src/fmt.tr"
            if ((i > 0LL)) {
#line 653 "src/fmt.tr"
                TrStr _strtmp_t6636 = _tr_strx_concatv((s), (_tr_str_lit_len(" | ", 3LL)));
                _tr_str_release(s);
                s = _strtmp_t6636;
            }
#line 654 "src/fmt.tr"
            TrStr _strtmp_t6638 = ({ TrStr _tr_cr = (Formatter_pattern_str(self, List_Pattern_get(pats, i))); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t6638;
#line 655 "src/fmt.tr"
            i = (i + 1LL);
        }
#line 656 "src/fmt.tr"
        TrStr _trret867 = _tr_str_retain(s);
        _tr_str_release(s);
        return _trret867;
    } else if (1) {
        __auto_type _ = _t6626;
        return _tr_str_lit_len("_", 1LL);
    }
}

__attribute__((hot)) TrStr Formatter_fn_header(Formatter* self, FunctionDef* f) {
#line 661 "src/fmt.tr"
    TrStr s = _tr_str_lit_len("", 0LL);
#line 662 "src/fmt.tr"
    if (f->is_public) {
#line 662 "src/fmt.tr"
        TrStr _strtmp_t6639 = _tr_str_lit_len("pub ", 4LL);
        _tr_str_release(s);
        s = _strtmp_t6639;
    }
#line 663 "src/fmt.tr"
    if (f->is_async) {
#line 663 "src/fmt.tr"
        TrStr _strtmp_t6641 = _tr_strx_concatv((s), (_tr_str_lit_len("async ", 6LL)));
        _tr_str_release(s);
        s = _strtmp_t6641;
    }
#line 664 "src/fmt.tr"
    if (f->is_unsafe) {
#line 664 "src/fmt.tr"
        TrStr _strtmp_t6643 = _tr_strx_concatv((s), (_tr_str_lit_len("unsafe ", 7LL)));
        _tr_str_release(s);
        s = _strtmp_t6643;
    }
#line 665 "src/fmt.tr"
    TrStr _strtmp_t6646 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len("def ", 4LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (f->name)); _tr_str_release(_tr_cl); _tr_cres; });
    _tr_str_release(s);
    s = _strtmp_t6646;
#line 666 "src/fmt.tr"
    if ((f->generics->len > 0LL)) {
#line 667 "src/fmt.tr"
        TrStr _strtmp_t6648 = _tr_strx_concatv((s), (_tr_str_lit_len("[", 1LL)));
        _tr_str_release(s);
        s = _strtmp_t6648;
#line 668 "src/fmt.tr"
        long long gi = 0LL;
#line 669 "src/fmt.tr"
        while ((gi < f->generics->len)) {
#line 670 "src/fmt.tr"
            if ((gi > 0LL)) {
#line 670 "src/fmt.tr"
                TrStr _strtmp_t6650 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
                _tr_str_release(s);
                s = _strtmp_t6650;
            }
#line 671 "src/fmt.tr"
            TrStr _strtmp_t6652 = ({ TrStr _tr_cr = (List_TrStr_get(f->generics, gi)); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t6652;
#line 672 "src/fmt.tr"
            gi = (gi + 1LL);
        }
#line 673 "src/fmt.tr"
        TrStr _strtmp_t6654 = _tr_strx_concatv((s), (_tr_str_lit_len("]", 1LL)));
        _tr_str_release(s);
        s = _strtmp_t6654;
    }
#line 674 "src/fmt.tr"
    TrStr _strtmp_t6658 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len("(", 1LL)))); TrStr _tr_cr = (Formatter_params_str(self, f->params)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
    _tr_str_release(s);
    s = _strtmp_t6658;
#line 677 "src/fmt.tr"
    if ((((unsigned long long)(f->throws_ty)) != ((unsigned long long)(0LL)))) {
#line 678 "src/fmt.tr"
        TrStr tt = Formatter_type_str(self, f->throws_ty);
#line 679 "src/fmt.tr"
        if ((_tr_str_lenv((tt)) > 0LL)) {
#line 679 "src/fmt.tr"
            TrStr _strtmp_t6661 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" throws ", 8LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (tt)); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t6661;
        }
        _tr_str_release(tt);
    }
#line 680 "src/fmt.tr"
    if ((((unsigned long long)(f->ret_ty)) != ((unsigned long long)(0LL)))) {
#line 681 "src/fmt.tr"
        TrStr rt = Formatter_type_str(self, f->ret_ty);
#line 682 "src/fmt.tr"
        if (((_tr_str_lenv((rt)) > 0LL) && (!_tr_str_eqv((rt), (_tr_str_lit_len("void", 4LL)))))) {
#line 682 "src/fmt.tr"
            TrStr _strtmp_t6664 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" -> ", 4LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (rt)); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(s);
            s = _strtmp_t6664;
        }
        _tr_str_release(rt);
    }
#line 683 "src/fmt.tr"
    TrStr _trret868 = _tr_strx_concatv((s), (_tr_str_lit_len(":", 1LL)));
    _tr_str_release(s);
    return _trret868;
}

__attribute__((hot)) void Formatter_emit_function(Formatter* self, FunctionDef* f) {
#line 686 "src/fmt.tr"
    Formatter_flush_standalone_before(self, f->line);
#line 687 "src/fmt.tr"
    Formatter_emit_decorators(self, f->decorators);
#line 688 "src/fmt.tr"
    ({ TrStr _ord_t6665 = (Formatter_pad(self)); StringBuilder_append(self->out, _ord_t6665); _tr_str_release(_ord_t6665); });
#line 689 "src/fmt.tr"
    ({ TrStr _ord_t6666 = (Formatter_fn_header(self, f)); StringBuilder_append(self->out, _ord_t6666); _tr_str_release(_ord_t6666); });
#line 690 "src/fmt.tr"
    ({ TrStr _ord_t6667 = (Formatter_trailing_for(self, f->line)); StringBuilder_append(self->out, _ord_t6667); _tr_str_release(_ord_t6667); });
#line 691 "src/fmt.tr"
    StringBuilder_append(self->out, _tr_str_lit_len("\n", 1LL));
#line 692 "src/fmt.tr"
    self->indent = (self->indent + 1LL);
#line 693 "src/fmt.tr"
    if ((f->body->stmts->len == 0LL)) {
#line 694 "src/fmt.tr"
        Formatter_line(self, _tr_str_lit_len("pass", 4LL));
    } else {
#line 696 "src/fmt.tr"
        Formatter_emit_block(self, f->body);
    }
#line 697 "src/fmt.tr"
    self->indent = (self->indent - 1LL);
}

__attribute__((hot)) void Formatter_emit_class(Formatter* self, ClassDef* c, TrStr kw) {
#line 700 "src/fmt.tr"
    Formatter_flush_standalone_before(self, c->line);
#line 701 "src/fmt.tr"
    Formatter_emit_decorators(self, c->decorators);
#line 702 "src/fmt.tr"
    TrStr head = _tr_str_lit_len("", 0LL);
#line 703 "src/fmt.tr"
    if (c->is_public) {
#line 703 "src/fmt.tr"
        TrStr _strtmp_t6668 = _tr_str_lit_len("pub ", 4LL);
        _tr_str_release(head);
        head = _strtmp_t6668;
    }
#line 704 "src/fmt.tr"
    ({ TrStr _ap_t6669 = (kw); TrStr _ap_t6670 = (_tr_str_lit_len(" ", 1LL)); TrStr _ap_t6671 = (c->name); _tr_str_append(&head, _ap_t6669); _tr_str_append(&head, _ap_t6670); _tr_str_append(&head, _ap_t6671); });
#line 705 "src/fmt.tr"
    if ((c->generics->len > 0LL)) {
#line 706 "src/fmt.tr"
        ({ TrStr _ap_t6672 = (_tr_str_lit_len("[", 1LL)); _tr_str_append(&head, _ap_t6672); });
#line 707 "src/fmt.tr"
        long long gi = 0LL;
#line 708 "src/fmt.tr"
        while ((gi < c->generics->len)) {
#line 709 "src/fmt.tr"
            if ((gi > 0LL)) {
#line 709 "src/fmt.tr"
                ({ TrStr _ap_t6673 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&head, _ap_t6673); });
            }
#line 710 "src/fmt.tr"
            ({ TrStr _ap_t6674 = (List_TrStr_get(c->generics, gi)); _tr_str_append(&head, _ap_t6674); _tr_str_release(_ap_t6674); });
#line 711 "src/fmt.tr"
            gi = (gi + 1LL);
        }
#line 712 "src/fmt.tr"
        ({ TrStr _ap_t6675 = (_tr_str_lit_len("]", 1LL)); _tr_str_append(&head, _ap_t6675); });
    }
#line 713 "src/fmt.tr"
    if ((c->base_classes->len > 0LL)) {
#line 714 "src/fmt.tr"
        ({ TrStr _ap_t6676 = (_tr_str_lit_len(" extends ", 9LL)); TrStr _ap_t6677 = (List_TrStr_get(c->base_classes, 0LL)); _tr_str_append(&head, _ap_t6676); _tr_str_append(&head, _ap_t6677); _tr_str_release(_ap_t6677); });
#line 715 "src/fmt.tr"
        long long bi = 1LL;
#line 716 "src/fmt.tr"
        while ((bi < c->base_classes->len)) {
#line 717 "src/fmt.tr"
            ({ TrStr _ap_t6678 = (_tr_str_lit_len(", ", 2LL)); TrStr _ap_t6679 = (List_TrStr_get(c->base_classes, bi)); _tr_str_append(&head, _ap_t6678); _tr_str_append(&head, _ap_t6679); _tr_str_release(_ap_t6679); });
#line 718 "src/fmt.tr"
            bi = (bi + 1LL);
        }
    }
#line 719 "src/fmt.tr"
    if ((c->iface_names->len > 0LL)) {
#line 720 "src/fmt.tr"
        ({ TrStr _ap_t6680 = (_tr_str_lit_len(" implements ", 12LL)); _tr_str_append(&head, _ap_t6680); });
#line 721 "src/fmt.tr"
        long long ii = 0LL;
#line 722 "src/fmt.tr"
        while ((ii < c->iface_names->len)) {
#line 723 "src/fmt.tr"
            if ((ii > 0LL)) {
#line 723 "src/fmt.tr"
                ({ TrStr _ap_t6681 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&head, _ap_t6681); });
            }
#line 724 "src/fmt.tr"
            ({ TrStr _ap_t6682 = (List_TrStr_get(c->iface_names, ii)); _tr_str_append(&head, _ap_t6682); _tr_str_release(_ap_t6682); });
#line 725 "src/fmt.tr"
            ii = (ii + 1LL);
        }
    }
#line 726 "src/fmt.tr"
    ({ TrStr _at_t6683 = (_tr_strx_concatv((head), (_tr_str_lit_len(":", 1LL)))); Formatter_line(self, _at_t6683); _tr_str_release(_at_t6683); });
#line 727 "src/fmt.tr"
    self->indent = (self->indent + 1LL);
#line 728 "src/fmt.tr"
    bool had_body = false;
#line 729 "src/fmt.tr"
    long long fi = 0LL;
#line 730 "src/fmt.tr"
    while ((fi < c->fields->len)) {
#line 731 "src/fmt.tr"
        FieldDef* fld = ((FieldDef*)List_ptr_get(c->fields, fi));
#line 732 "src/fmt.tr"
        TrStr fs = ({ __auto_type _ord_t6684 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("pub ", 4LL)), (fld->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t6684); TrStr _tr_cr = (Formatter_type_str(self, fld->ty)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
#line 733 "src/fmt.tr"
        if ((((unsigned long long)(fld->default_val)) != ((unsigned long long)(0LL)))) {
#line 734 "src/fmt.tr"
            ({ TrStr _ap_t6685 = (_tr_str_lit_len(" = ", 3LL)); TrStr _ap_t6686 = (Formatter_expr_str(self, fld->default_val)); _tr_str_append(&fs, _ap_t6685); _tr_str_append(&fs, _ap_t6686); _tr_str_release(_ap_t6686); });
        }
#line 735 "src/fmt.tr"
        Formatter_line(self, fs);
#line 736 "src/fmt.tr"
        had_body = true;
#line 737 "src/fmt.tr"
        fi = (fi + 1LL);
        _tr_str_release(fs);
    }
#line 738 "src/fmt.tr"
    long long mi = 0LL;
#line 739 "src/fmt.tr"
    while ((mi < c->methods->len)) {
#line 740 "src/fmt.tr"
        Formatter_emit_function(self, ((FunctionDef*)List_ptr_get(c->methods, mi)));
#line 741 "src/fmt.tr"
        had_body = true;
#line 742 "src/fmt.tr"
        mi = (mi + 1LL);
    }
#line 743 "src/fmt.tr"
    if ((!had_body)) {
#line 744 "src/fmt.tr"
        Formatter_line(self, _tr_str_lit_len("pass", 4LL));
    }
#line 745 "src/fmt.tr"
    self->indent = (self->indent - 1LL);
    _tr_str_release(head);
}

__attribute__((hot)) void Formatter_emit_enum(Formatter* self, EnumDef* e) {
#line 748 "src/fmt.tr"
    Formatter_flush_standalone_before(self, e->line);
#line 749 "src/fmt.tr"
    Formatter_emit_decorators(self, e->decorators);
#line 750 "src/fmt.tr"
    TrStr head = _tr_str_lit_len("", 0LL);
#line 751 "src/fmt.tr"
    if (e->is_public) {
#line 751 "src/fmt.tr"
        TrStr _strtmp_t6687 = _tr_str_lit_len("pub ", 4LL);
        _tr_str_release(head);
        head = _strtmp_t6687;
    }
#line 752 "src/fmt.tr"
    ({ TrStr _ap_t6688 = (_tr_str_lit_len("enum ", 5LL)); TrStr _ap_t6689 = (e->name); _tr_str_append(&head, _ap_t6688); _tr_str_append(&head, _ap_t6689); });
#line 753 "src/fmt.tr"
    if ((e->generics->len > 0LL)) {
#line 754 "src/fmt.tr"
        ({ TrStr _ap_t6690 = (_tr_str_lit_len("[", 1LL)); _tr_str_append(&head, _ap_t6690); });
#line 755 "src/fmt.tr"
        long long gi = 0LL;
#line 756 "src/fmt.tr"
        while ((gi < e->generics->len)) {
#line 757 "src/fmt.tr"
            if ((gi > 0LL)) {
#line 757 "src/fmt.tr"
                ({ TrStr _ap_t6691 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&head, _ap_t6691); });
            }
#line 758 "src/fmt.tr"
            ({ TrStr _ap_t6692 = (List_TrStr_get(e->generics, gi)); _tr_str_append(&head, _ap_t6692); _tr_str_release(_ap_t6692); });
#line 759 "src/fmt.tr"
            gi = (gi + 1LL);
        }
#line 760 "src/fmt.tr"
        ({ TrStr _ap_t6693 = (_tr_str_lit_len("]", 1LL)); _tr_str_append(&head, _ap_t6693); });
    }
#line 761 "src/fmt.tr"
    ({ TrStr _at_t6694 = (_tr_strx_concatv((head), (_tr_str_lit_len(":", 1LL)))); Formatter_line(self, _at_t6694); _tr_str_release(_at_t6694); });
#line 762 "src/fmt.tr"
    self->indent = (self->indent + 1LL);
#line 763 "src/fmt.tr"
    long long vi = 0LL;
#line 764 "src/fmt.tr"
    while ((vi < e->variants->len)) {
#line 765 "src/fmt.tr"
        VariantDef* v = ((VariantDef*)List_ptr_get(e->variants, vi));
#line 766 "src/fmt.tr"
        if ((v->fields->len > 0LL)) {
#line 767 "src/fmt.tr"
            ({ __auto_type _ord_t6695 = (_tr_strx_concatv((v->name), (_tr_str_lit_len("(", 1LL)))); TrStr _at_t6696 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t6695); TrStr _tr_cr = (Formatter_params_str(self, v->fields)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_line(self, _at_t6696); _tr_str_release(_at_t6696); });
        } else {
#line 769 "src/fmt.tr"
            ({ TrStr _apt_t6697 = _tr_str_retain(v->name); Formatter_line(self, _apt_t6697); _tr_str_release(_apt_t6697); });
        }
#line 770 "src/fmt.tr"
        vi = (vi + 1LL);
    }
#line 771 "src/fmt.tr"
    long long mi = 0LL;
#line 772 "src/fmt.tr"
    while ((mi < e->methods->len)) {
#line 773 "src/fmt.tr"
        Formatter_emit_function(self, ((FunctionDef*)List_ptr_get(e->methods, mi)));
#line 774 "src/fmt.tr"
        mi = (mi + 1LL);
    }
#line 775 "src/fmt.tr"
    self->indent = (self->indent - 1LL);
    _tr_str_release(head);
}

__attribute__((hot)) void Formatter_emit_interface(Formatter* self, InterfaceDef* it) {
#line 778 "src/fmt.tr"
    Formatter_flush_standalone_before(self, it->line);
#line 779 "src/fmt.tr"
    TrStr head = _tr_str_lit_len("", 0LL);
#line 780 "src/fmt.tr"
    if (it->is_public) {
#line 780 "src/fmt.tr"
        TrStr _strtmp_t6698 = _tr_str_lit_len("pub ", 4LL);
        _tr_str_release(head);
        head = _strtmp_t6698;
    }
#line 781 "src/fmt.tr"
    ({ TrStr _ap_t6699 = (_tr_str_lit_len("interface ", 10LL)); TrStr _ap_t6700 = (it->name); _tr_str_append(&head, _ap_t6699); _tr_str_append(&head, _ap_t6700); });
#line 782 "src/fmt.tr"
    if ((it->generics->len > 0LL)) {
#line 783 "src/fmt.tr"
        ({ TrStr _ap_t6701 = (_tr_str_lit_len("[", 1LL)); _tr_str_append(&head, _ap_t6701); });
#line 784 "src/fmt.tr"
        long long gi = 0LL;
#line 785 "src/fmt.tr"
        while ((gi < it->generics->len)) {
#line 786 "src/fmt.tr"
            if ((gi > 0LL)) {
#line 786 "src/fmt.tr"
                ({ TrStr _ap_t6702 = (_tr_str_lit_len(", ", 2LL)); _tr_str_append(&head, _ap_t6702); });
            }
#line 787 "src/fmt.tr"
            ({ TrStr _ap_t6703 = (List_TrStr_get(it->generics, gi)); _tr_str_append(&head, _ap_t6703); _tr_str_release(_ap_t6703); });
#line 788 "src/fmt.tr"
            gi = (gi + 1LL);
        }
#line 789 "src/fmt.tr"
        ({ TrStr _ap_t6704 = (_tr_str_lit_len("]", 1LL)); _tr_str_append(&head, _ap_t6704); });
    }
#line 790 "src/fmt.tr"
    ({ TrStr _at_t6705 = (_tr_strx_concatv((head), (_tr_str_lit_len(":", 1LL)))); Formatter_line(self, _at_t6705); _tr_str_release(_at_t6705); });
#line 791 "src/fmt.tr"
    self->indent = (self->indent + 1LL);
#line 792 "src/fmt.tr"
    long long mi = 0LL;
#line 793 "src/fmt.tr"
    while ((mi < it->methods->len)) {
#line 794 "src/fmt.tr"
        Formatter_emit_function(self, ((FunctionDef*)List_ptr_get(it->methods, mi)));
#line 795 "src/fmt.tr"
        mi = (mi + 1LL);
    }
#line 796 "src/fmt.tr"
    if ((it->methods->len == 0LL)) {
#line 796 "src/fmt.tr"
        Formatter_line(self, _tr_str_lit_len("pass", 4LL));
    }
#line 797 "src/fmt.tr"
    self->indent = (self->indent - 1LL);
    _tr_str_release(head);
}

__attribute__((hot)) void Formatter_emit_decl(Formatter* self, Decl* dp) {
#line 800 "src/fmt.tr"
    __auto_type _t6706 = (*dp);
    if (_t6706.tag == Decl_DFunction) {
        __auto_type f = _t6706.data.DFunction.func;
        Formatter_emit_function(self, f);
    } else if (_t6706.tag == Decl_DDecoratorDef) {
        __auto_type f = _t6706.data.DDecoratorDef.func;
#line 803 "src/fmt.tr"
        Formatter_flush_standalone_before(self, f->line);
#line 806 "src/fmt.tr"
        ({ TrStr _at_t6707 = (({ TrStr _tr_cr = (Formatter_fn_header(self, f)); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("decorator ", 10LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_line(self, _at_t6707); _tr_str_release(_at_t6707); });
#line 807 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 808 "src/fmt.tr"
        if ((f->body->stmts->len == 0LL)) {
#line 808 "src/fmt.tr"
            Formatter_line(self, _tr_str_lit_len("pass", 4LL));
        } else {
#line 809 "src/fmt.tr"
            Formatter_emit_block(self, f->body);
        }
#line 810 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t6706.tag == Decl_DClass) {
        __auto_type c = _t6706.data.DClass.cls;
        Formatter_emit_class(self, c, _tr_str_lit_len("class", 5LL));
    } else if (_t6706.tag == Decl_DActor) {
        __auto_type c = _t6706.data.DActor.cls;
        Formatter_emit_class(self, c, _tr_str_lit_len("actor", 5LL));
    } else if (_t6706.tag == Decl_DEnum) {
        __auto_type e = _t6706.data.DEnum.enm;
        Formatter_emit_enum(self, e);
    } else if (_t6706.tag == Decl_DInterface) {
        __auto_type it = _t6706.data.DInterface.iface;
        Formatter_emit_interface(self, it);
    } else if (_t6706.tag == Decl_DExtend) {
        __auto_type target = _t6706.data.DExtend.target;
__auto_type methods = _t6706.data.DExtend.methods;
#line 816 "src/fmt.tr"
        ({ TrStr _at_t6708 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("extend ", 7LL)), (target))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_line(self, _at_t6708); _tr_str_release(_at_t6708); });
#line 817 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 818 "src/fmt.tr"
        long long mi = 0LL;
#line 819 "src/fmt.tr"
        while ((mi < methods->len)) {
#line 820 "src/fmt.tr"
            Formatter_emit_function(self, ((FunctionDef*)List_ptr_get(methods, mi)));
#line 821 "src/fmt.tr"
            mi = (mi + 1LL);
        }
#line 822 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t6706.tag == Decl_DImport) {
        __auto_type path = _t6706.data.DImport.path;
__auto_type alias = _t6706.data.DImport.alias;
#line 824 "src/fmt.tr"
        if ((_tr_str_lenv((alias)) > 0LL)) {
#line 824 "src/fmt.tr"
            ({ TrStr _at_t6709 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("import ", 7LL)), (path))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" as ", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (alias)); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_line(self, _at_t6709); _tr_str_release(_at_t6709); });
        } else {
#line 825 "src/fmt.tr"
            ({ TrStr _at_t6710 = (_tr_strx_concatv((_tr_str_lit_len("import ", 7LL)), (path))); Formatter_line(self, _at_t6710); _tr_str_release(_at_t6710); });
        }
    } else if (_t6706.tag == Decl_DFromImport) {
        __auto_type path = _t6706.data.DFromImport.path;
__auto_type items = _t6706.data.DFromImport.items;
#line 827 "src/fmt.tr"
        TrStr s = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("from ", 5LL)), (path))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" import ", 8LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 828 "src/fmt.tr"
        long long i = 0LL;
#line 829 "src/fmt.tr"
        while ((i < items->len)) {
#line 830 "src/fmt.tr"
            if ((i > 0LL)) {
#line 830 "src/fmt.tr"
                TrStr _strtmp_t6712 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
                _tr_str_release(s);
                s = _strtmp_t6712;
            }
#line 831 "src/fmt.tr"
            ImportItem* it = ((ImportItem*)List_ptr_get(items, i));
#line 832 "src/fmt.tr"
            ({ TrStr _ap_t6713 = (it->name); _tr_str_append(&s, _ap_t6713); });
#line 833 "src/fmt.tr"
            if ((_tr_str_lenv((it->alias)) > 0LL)) {
#line 833 "src/fmt.tr"
                TrStr _strtmp_t6716 = ({ TrStr _tr_cl = (_tr_strx_concatv((s), (_tr_str_lit_len(" as ", 4LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (it->alias)); _tr_str_release(_tr_cl); _tr_cres; });
                _tr_str_release(s);
                s = _strtmp_t6716;
            }
#line 834 "src/fmt.tr"
            i = (i + 1LL);
        }
#line 835 "src/fmt.tr"
        Formatter_line(self, s);
        _tr_str_release(s);
    } else if (_t6706.tag == Decl_DExtern) {
        __auto_type abi = _t6706.data.DExtern.abi;
__auto_type functions = _t6706.data.DExtern.functions;
#line 837 "src/fmt.tr"
        ({ TrStr _at_t6717 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("extern \"", 8LL)), (abi))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("\":", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); Formatter_line(self, _at_t6717); _tr_str_release(_at_t6717); });
#line 838 "src/fmt.tr"
        self->indent = (self->indent + 1LL);
#line 839 "src/fmt.tr"
        long long fi = 0LL;
#line 840 "src/fmt.tr"
        while ((fi < functions->len)) {
#line 841 "src/fmt.tr"
            ({ TrStr _at_t6718 = (Formatter_fn_header_no_colon(self, ((FunctionDef*)List_ptr_get(functions, fi)))); Formatter_line(self, _at_t6718); _tr_str_release(_at_t6718); });
#line 842 "src/fmt.tr"
            fi = (fi + 1LL);
        }
#line 843 "src/fmt.tr"
        self->indent = (self->indent - 1LL);
    } else if (_t6706.tag == Decl_DTypeAlias) {
        __auto_type name = _t6706.data.DTypeAlias.name;
__auto_type target = _t6706.data.DTypeAlias.target;
#line 845 "src/fmt.tr"
        ({ TrStr _at_t6719 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("type ", 5LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" = ", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (Formatter_type_str(self, target)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); Formatter_line(self, _at_t6719); _tr_str_release(_at_t6719); });
    } else if (_t6706.tag == Decl_DTopLevelStmt) {
        __auto_type s = _t6706.data.DTopLevelStmt.stmt;
#line 847 "src/fmt.tr"
        Formatter_emit_stmt(self, s, 0LL);
    } else if (1) {
        __auto_type _ = _t6706;
        /* pass */
    }
}

__attribute__((hot)) TrStr Formatter_fn_header_no_colon(Formatter* self, FunctionDef* f) {
#line 852 "src/fmt.tr"
    TrStr h = Formatter_fn_header(self, f);
#line 853 "src/fmt.tr"
    if (((_tr_str_lenv((h)) > 0LL) && ({ __auto_type _ord_t6720 = ((_tr_str_lenv((h)) - 1LL)); __auto_type _ord_t6721 = (_tr_str_lenv((h))); __auto_type _wr = (({ TrStr _cmpa_t6722 = (_tr_str_slicev((h), _ord_t6720, _ord_t6721)); TrStr _cmpb_t6723 = (_tr_str_lit_len(":", 1LL)); _Bool _cmpr_t6724 = _tr_str_eqv(_cmpa_t6722, _cmpb_t6723); _tr_str_release(_cmpa_t6722); _cmpr_t6724; })); _wr; }))) {
#line 854 "src/fmt.tr"
        TrStr _trret869 = _tr_str_slicev((h), 0LL, (_tr_str_lenv((h)) - 1LL));
        _tr_str_release(h);
        return _trret869;
    }
#line 855 "src/fmt.tr"
    TrStr _trret870 = _tr_str_retain(h);
    _tr_str_release(h);
    return _trret870;
}

__attribute__((hot)) bool Formatter_is_block_decl(Formatter* self, Decl* dp) {
#line 860 "src/fmt.tr"
    __auto_type _t6725 = (*dp);
    if (_t6725.tag == Decl_DFunction) {
        __auto_type _ = _t6725.data.DFunction.func;
        return true;
    } else if (_t6725.tag == Decl_DDecoratorDef) {
        __auto_type _ = _t6725.data.DDecoratorDef.func;
        return true;
    } else if (_t6725.tag == Decl_DClass) {
        __auto_type _ = _t6725.data.DClass.cls;
        return true;
    } else if (_t6725.tag == Decl_DActor) {
        __auto_type _ = _t6725.data.DActor.cls;
        return true;
    } else if (_t6725.tag == Decl_DEnum) {
        __auto_type _ = _t6725.data.DEnum.enm;
        return true;
    } else if (_t6725.tag == Decl_DInterface) {
        __auto_type _ = _t6725.data.DInterface.iface;
        return true;
    } else if (_t6725.tag == Decl_DExtend) {
        return true;
    } else if (_t6725.tag == Decl_DExtern) {
        return true;
    } else if (1) {
        __auto_type _ = _t6725;
        return false;
    }
}

__attribute__((hot)) TrStr Formatter_format_program(Formatter* self, Program* prog) {
#line 872 "src/fmt.tr"
    long long i = 0LL;
#line 873 "src/fmt.tr"
    while ((i < prog->decls->len)) {
#line 874 "src/fmt.tr"
        Decl* dp = ((Decl*)List_ptr_get(prog->decls, i));
#line 877 "src/fmt.tr"
        if ((((i > 0LL) && Formatter_is_block_decl(self, dp)) && (self->out->buf->len > 0LL))) {
#line 878 "src/fmt.tr"
            StringBuilder_append(self->out, _tr_str_lit_len("\n", 1LL));
        }
#line 881 "src/fmt.tr"
        if ((i < self->decl_lines->len)) {
#line 881 "src/fmt.tr"
            Formatter_flush_standalone_before(self, List_i64_get(self->decl_lines, i));
        }
#line 882 "src/fmt.tr"
        Formatter_emit_decl(self, dp);
#line 883 "src/fmt.tr"
        i = (i + 1LL);
    }
#line 884 "src/fmt.tr"
    Formatter_flush_remaining(self);
#line 885 "src/fmt.tr"
    return StringObj_as_str(StringBuilder_to_string(self->out));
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
        TrStr _strtmp_t6726 = ({ TrStr _tr_cl = (_tr_str_slicev((_tr_str_lit_len("0123456789", 10LL)), d, (d + 1LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (digits)); _tr_str_release(_tr_cl); _tr_cres; });
        _tr_str_release(digits);
        digits = _strtmp_t6726;
#line 29 "src/fmt.tr"
        u = _tr_udiv((unsigned long long)(u), (unsigned long long)(((unsigned long long)(10LL))));
    }
#line 30 "src/fmt.tr"
    TrStr _trret826 = _tr_str_retain(digits);
    _tr_str_release(digits);
    return _trret826;
}

__attribute__((hot)) TrStr fmt_hex_escape(long long c) {
#line 34 "src/fmt.tr"
    TrStr h = _tr_str_lit_len("0123456789abcdef", 16LL);
#line 35 "src/fmt.tr"
    TrStr _trret827 = ({ __auto_type _ord_t6727 = (({ TrStr _tr_cr = (_tr_str_slicev((h), _tr_idiv((long long)(c), (long long)(16LL)), (_tr_idiv((long long)(c), (long long)(16LL)) + 1LL))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("\\x", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t6727); TrStr _tr_cr = (_tr_str_slicev((h), _tr_imod((long long)(c), (long long)(16LL)), (_tr_imod((long long)(c), (long long)(16LL)) + 1LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
    _tr_str_release(h);
    return _trret827;
}

