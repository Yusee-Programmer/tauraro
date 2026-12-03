#include "tauraro_types.h"

TrStr Parser__peek_cmp_op(Parser* self);

__attribute__((malloc,returns_nonnull,hot)) Parser* Parser_init(List_Token* tokens, List_i64* lines) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 128 "src/parser.tr"
    Parser* p = ((Parser*)_tr_obj_alloc(sizeof(Parser)));
#line 129 "src/parser.tr"
    p->tokens = ((List_Token*)_tr_coll_retain(tokens));
#line 130 "src/parser.tr"
    { void* _cfn_t695 = (void*)(((List_i64*)_tr_coll_retain(lines))); void* _cfo_t695 = (void*)(p->lines); p->lines = (List_i64*)_cfn_t695; _tr_ar_coll(_cfo_t695, ({ static const _TrDropDesc _tdd_t694 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t694; })); }
#line 131 "src/parser.tr"
    { void* _cfn_t697 = (void*)((void*)List_i64_new()); void* _cfo_t697 = (void*)(p->cols); p->cols = (List_i64*)_cfn_t697; _tr_ar_coll(_cfo_t697, ({ static const _TrDropDesc _tdd_t696 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t696; })); }
#line 132 "src/parser.tr"
    TrStr _sfo_t698 = p->src_text;
    p->src_text = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t698);
#line 133 "src/parser.tr"
    p->pos = 0LL;
#line 134 "src/parser.tr"
    p->error_count = 0LL;
#line 135 "src/parser.tr"
    p->aug_ctr = 0LL;
#line 136 "src/parser.tr"
    TrStr _sfo_t699 = p->current_file;
    p->current_file = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t699);
#line 137 "src/parser.tr"
    { void* _cfn_t702 = (void*)(_tr_dict_new(8LL)); void* _cfo_t702 = (void*)(p->import_aliases); p->import_aliases = (TrMap*)_cfn_t702; _tr_ar_coll(_cfo_t702, ({ static const _TrDropDesc _tdd_t700 = {_TR_DK_STRBOX, 0, 0}; static const _TrDropDesc _tdd_t701 = {_TR_DK_DICT, &_tdd_t700, 0}; &_tdd_t701; })); }
#line 138 "src/parser.tr"
    { void* _cfn_t704 = (void*)((void*)List_TrStr_new()); void* _cfo_t704 = (void*)(p->pub_globals); p->pub_globals = (List_TrStr*)_cfn_t704; _tr_ar_coll(_cfo_t704, ({ static const _TrDropDesc _tdd_t703 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t703; })); }
#line 139 "src/parser.tr"
    { void* _cfn_t706 = (void*)((void*)List_i64_new()); void* _cfo_t706 = (void*)(p->decl_lines); p->decl_lines = (List_i64*)_cfn_t706; _tr_ar_coll(_cfo_t706, ({ static const _TrDropDesc _tdd_t705 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t705; })); }
#line 140 "src/parser.tr"
    return p;
}

__attribute__((hot)) Token Parser_peek(Parser* self) {
#line 143 "src/parser.tr"
    if ((self->pos < self->tokens->len)) {
#line 144 "src/parser.tr"
        return List_Token_get(self->tokens, self->pos);
    }
#line 145 "src/parser.tr"
    return Token_make_Eof();
}

__attribute__((hot)) Token Parser_advance(Parser* self) {
#line 148 "src/parser.tr"
    Token tok = Parser_peek(self);
#line 149 "src/parser.tr"
    if ((self->pos < self->tokens->len)) {
#line 150 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 151 "src/parser.tr"
    return tok;
}

__attribute__((hot)) void Parser_skip_newlines(Parser* self) {
#line 154 "src/parser.tr"
    bool going = true;
#line 155 "src/parser.tr"
    while (going) {
#line 156 "src/parser.tr"
        going = false;
#line 157 "src/parser.tr"
        __auto_type _t707 = Parser_peek(self);
        if (_t707.tag == Token_Newline) {
#line 159 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 160 "src/parser.tr"
            going = true;
        } else if (1) {
            __auto_type _ = _t707;
#line 163 "src/parser.tr"
            /* pass */
        }
    }
}

__attribute__((hot)) void Parser_skip_newlines_and_indent(Parser* self) {
#line 165 "src/parser.tr"
    bool going = true;
#line 166 "src/parser.tr"
    while (going) {
#line 167 "src/parser.tr"
        going = false;
#line 168 "src/parser.tr"
        __auto_type _t708 = Parser_peek(self);
        if ((_t708.tag == Token_Newline || _t708.tag == Token_Indent || _t708.tag == Token_Dedent)) {
#line 170 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 171 "src/parser.tr"
            going = true;
        } else if (1) {
            __auto_type _ = _t708;
#line 174 "src/parser.tr"
            /* pass */
        }
    }
}

__attribute__((hot)) void Parser_expect_newline(Parser* self) {
#line 176 "src/parser.tr"
    __auto_type _t709 = Parser_peek(self);
    if ((_t709.tag == Token_Newline || _t709.tag == Token_Semicolon)) {
#line 178 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if ((_t709.tag == Token_Eof || _t709.tag == Token_Dedent || _t709.tag == Token_Indent || _t709.tag == Token_RBrace || _t709.tag == Token_RParen || _t709.tag == Token_RBracket || _t709.tag == Token_Comma)) {
#line 180 "src/parser.tr"
        /* pass */
    } else if ((_t709.tag == Token_KwElse || _t709.tag == Token_KwElif || _t709.tag == Token_KwExcept || _t709.tag == Token_KwFinally || _t709.tag == Token_KwCase)) {
#line 182 "src/parser.tr"
        /* pass */
    } else if (_t709.tag == Token_Error) {
        __auto_type _ = _t709.data.Error.msg;
#line 184 "src/parser.tr"
        /* pass */
    } else if (1) {
        __auto_type _ = _t709;
#line 188 "src/parser.tr"
        if (((self->pos > 0LL) && (self->pos <= self->tokens->len))) {
#line 189 "src/parser.tr"
            __auto_type _t710 = List_Token_get(self->tokens, (self->pos - 1LL));
            if ((_t710.tag == Token_Newline || _t710.tag == Token_Dedent || _t710.tag == Token_Semicolon)) {
                return;
            } else if (1) {
                __auto_type _ = _t710;
                /* pass */
            }
        }
#line 195 "src/parser.tr"
        Parser_emit_diag(self, _tr_str_lit_len("unexpected token after the end of the statement", 47LL), _tr_str_lit_len("each statement goes on its own line (or separate them with ';') - check for a missing operator, comma or ')' before this token.", 127LL));
#line 196 "src/parser.tr"
        while (true) {
#line 197 "src/parser.tr"
            __auto_type _t711 = Parser_peek(self);
            if ((_t711.tag == Token_Newline || _t711.tag == Token_Eof || _t711.tag == Token_Dedent || _t711.tag == Token_Semicolon)) {
#line 199 "src/parser.tr"
                break;
            } else if (1) {
                __auto_type _ = _t711;
                self->pos = (self->pos + 1LL);
            }
        }
    }
}

__attribute__((hot)) void Parser_close_params(Parser* self) {
#line 205 "src/parser.tr"
    if (({ __auto_type _ord_t712 = (Parser_peek(self)); __auto_type _wr = ((_ord_t712.tag == Token_make_RParen().tag)); _wr; })) {
#line 206 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else {
#line 208 "src/parser.tr"
        Parser_emit_diag(self, _tr_str_lit_len("expected ')' to close the parameter list", 40LL), _tr_str_lit_len("check for a missing ')' or a stray character in the parameters (a parameter is written 'name: Type').", 101LL));
    }
}

__attribute__((hot)) void Parser_emit_diag_prev(Parser* self, TrStr msg, TrStr hint) {
#line 213 "src/parser.tr"
    if ((self->pos > 0LL)) {
#line 214 "src/parser.tr"
        self->pos = (self->pos - 1LL);
#line 215 "src/parser.tr"
        Parser_emit_diag(self, msg, hint);
#line 216 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else {
#line 218 "src/parser.tr"
        Parser_emit_diag(self, msg, hint);
    }
}

__attribute__((hot)) bool Parser_at_end(Parser* self) {
#line 221 "src/parser.tr"
    __auto_type _t713 = Parser_peek(self);
    if (_t713.tag == Token_Eof) {
#line 223 "src/parser.tr"
        return true;
    } else if (1) {
        __auto_type _ = _t713;
#line 225 "src/parser.tr"
        /* pass */
    }
#line 226 "src/parser.tr"
    return false;
}

__attribute__((hot)) long long Parser_cur_line(Parser* self) {
#line 229 "src/parser.tr"
    if ((self->pos < self->lines->len)) {
#line 230 "src/parser.tr"
        return List_i64_get(self->lines, self->pos);
    }
#line 231 "src/parser.tr"
    if ((self->lines->len > 0LL)) {
#line 232 "src/parser.tr"
        return List_i64_get(self->lines, (self->lines->len - 1LL));
    }
#line 233 "src/parser.tr"
    return 0LL;
}

__attribute__((hot)) long long Parser_cur_col(Parser* self) {
#line 238 "src/parser.tr"
    if ((self->pos < self->cols->len)) {
#line 239 "src/parser.tr"
        return List_i64_get(self->cols, self->pos);
    }
#line 240 "src/parser.tr"
    if ((self->cols->len > 0LL)) {
#line 241 "src/parser.tr"
        return List_i64_get(self->cols, (self->cols->len - 1LL));
    }
#line 242 "src/parser.tr"
    return 0LL;
}

__attribute__((hot)) void Parser_emit_diag(Parser* self, TrStr msg, TrStr hint) {
#line 253 "src/parser.tr"
    long long ln = Parser_cur_line(self);
#line 254 "src/parser.tr"
    long long col = Parser_cur_col(self);
#line 255 "src/parser.tr"
    ({ __auto_type _ord_t714 = (({ TrStr _tr_cl = (c_red(_tr_str_lit_len("error", 5LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); ({ ({ TrStr _ps = ({ TrStr _tr_cl = (_ord_t714); TrStr _tr_cr = (c_bold(msg)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); }); });
#line 256 "src/parser.tr"
    TrStr loc = _tr_str_lit_len("", 0LL);
#line 257 "src/parser.tr"
    if ((_tr_str_lenv((self->current_file)) > 0LL)) {
#line 258 "src/parser.tr"
        TrStr _strtmp_t715 = _tr_str_retain(self->current_file);
        _tr_str_release(loc);
        loc = _strtmp_t715;
    }
#line 259 "src/parser.tr"
    TrStr head = ({ TrStr _tr_cl = (_tr_strx_concatv((loc), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ln)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
#line 260 "src/parser.tr"
    if ((col > 0LL)) {
#line 261 "src/parser.tr"
        ({ TrStr _ap_t716 = (_tr_str_lit_len(":", 1LL)); TrStr _ap_t717 = (_tr_str_wrap(_tr_int_to_str((long long)(col)))); _tr_str_append(&head, _ap_t716); _tr_str_append(&head, _ap_t717); _tr_str_release(_ap_t717); });
    }
#line 262 "src/parser.tr"
    ({ ({ TrStr _ps = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (c_cyan(_tr_str_lit_len("-->", 3LL))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("  ", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (head)); _tr_str_release(_tr_cl); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); });
#line 264 "src/parser.tr"
    if (((_tr_str_lenv((self->src_text)) > 0LL) && (ln > 0LL))) {
#line 265 "src/parser.tr"
        TrStr srcline = ({ TrStr _apt_t718 = _tr_str_retain(self->src_text); __auto_type _wr = (_nth_source_line(_apt_t718, ln)); _tr_str_release(_apt_t718); _wr; });
#line 266 "src/parser.tr"
        long long full_col = col;
#line 267 "src/parser.tr"
        long long col1 = _clip_col(srcline, full_col);
#line 268 "src/parser.tr"
        TrStr _strtmp_t719 = _clip_line(srcline, full_col);
        _tr_str_release(srcline);
        srcline = _strtmp_t719;
#line 269 "src/parser.tr"
        if ((_tr_str_lenv((srcline)) > 0LL)) {
#line 270 "src/parser.tr"
            TrStr gnum = ({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ln)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("   ", 3LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" | ", 3LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 271 "src/parser.tr"
            TrStr gbar = ({ TrStr _tr_cl = (_spaces((_tr_str_lenv((gnum)) - 2LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("| ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 272 "src/parser.tr"
            ({ ({ TrStr _ps = ({ TrStr _tr_cl = (c_dim(gnum)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (srcline)); _tr_str_release(_tr_cl); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); });
#line 273 "src/parser.tr"
            if ((col1 > 0LL)) {
#line 276 "src/parser.tr"
                long long width = 1LL;
#line 277 "src/parser.tr"
                if ((((self->pos + 1LL) < self->cols->len) && ((self->pos + 1LL) < self->lines->len))) {
#line 278 "src/parser.tr"
                    if ((List_i64_get(self->lines, (self->pos + 1LL)) == ln)) {
#line 279 "src/parser.tr"
                        long long d = (List_i64_get(self->cols, (self->pos + 1LL)) - col);
#line 280 "src/parser.tr"
                        if (((d > 0LL) && (d < 200LL))) {
#line 281 "src/parser.tr"
                            width = d;
                        }
                    }
                }
#line 282 "src/parser.tr"
                ({ __auto_type _ord_t720 = (c_dim(gbar)); __auto_type _ord_t722 = (({ TrStr _tr_cl = (_ord_t720); TrStr _tr_cr = (_spaces((col1 - 1LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _at_t721 = (repeat_char(_tr_str_lit_len("^", 1LL), width)); ({ ({ TrStr _ps = ({ TrStr _tr_cl = (_ord_t722); TrStr _tr_cr = (c_red(_at_t721)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); }); _tr_str_release(_at_t721); });
            }
            _tr_str_release(gnum);
        }
    }
#line 283 "src/parser.tr"
    if ((_tr_str_lenv((hint)) > 0LL)) {
#line 284 "src/parser.tr"
        ({ ({ TrStr _ps = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (c_green(_tr_str_lit_len("= help", 6LL))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("  ", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (hint)); _tr_str_release(_tr_cl); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); });
    }
#line 285 "src/parser.tr"
    self->error_count = (self->error_count + 1LL);
    _tr_str_release(loc);
    _tr_str_release(head);
}

__attribute__((hot)) TrStr Parser_consume_ident(Parser* self) {
#line 288 "src/parser.tr"
    __auto_type _t723 = Parser_peek(self);
    if (_t723.tag == Token_Ident) {
        __auto_type name = _t723.data.Ident.name;
#line 290 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 291 "src/parser.tr"
        TrStr _trret15 = _tr_str_retain(name);
        return _trret15;
    } else if (_t723.tag == Token_KwInt) {
#line 293 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 294 "src/parser.tr"
        return _tr_str_lit_len("int", 3LL);
    } else if (_t723.tag == Token_KwFloat) {
#line 296 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 297 "src/parser.tr"
        return _tr_str_lit_len("float", 5LL);
    } else if (_t723.tag == Token_KwBool) {
#line 299 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 300 "src/parser.tr"
        return _tr_str_lit_len("bool", 4LL);
    } else if ((_t723.tag == Token_KwStr || _t723.tag == Token_KwString)) {
#line 302 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 303 "src/parser.tr"
        return _tr_str_lit_len("str", 3LL);
    } else if (_t723.tag == Token_KwChar) {
#line 305 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 306 "src/parser.tr"
        return _tr_str_lit_len("char", 4LL);
    } else if (_t723.tag == Token_KwVoid) {
#line 308 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 309 "src/parser.tr"
        return _tr_str_lit_len("void", 4LL);
    } else if (_t723.tag == Token_KwExtend) {
#line 312 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 313 "src/parser.tr"
        return _tr_str_lit_len("extend", 6LL);
    } else if (_t723.tag == Token_KwNone) {
#line 316 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 317 "src/parser.tr"
        return _tr_str_lit_len("None", 4LL);
    } else if (_t723.tag == Token_KwLambda) {
#line 320 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 321 "src/parser.tr"
        return _tr_str_lit_len("lambda", 6LL);
    } else if (_t723.tag == Token_KwSpawn) {
#line 324 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 325 "src/parser.tr"
        return _tr_str_lit_len("spawn", 5LL);
    } else if (_t723.tag == Token_KwAsync) {
#line 328 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 329 "src/parser.tr"
        return _tr_str_lit_len("async", 5LL);
    } else if (1) {
        __auto_type _ = _t723;
#line 331 "src/parser.tr"
        /* pass */
    }
#line 332 "src/parser.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr Parser_consume_method_ident(Parser* self) {
#line 345 "src/parser.tr"
    TrStr base = Parser_consume_ident(self);
#line 346 "src/parser.tr"
    if ((!_tr_str_eqv((base), (_tr_str_lit_len("", 0LL))))) {
#line 346 "src/parser.tr"
        TrStr _trret16 = _tr_str_retain(base);
        _tr_str_release(base);
        return _trret16;
    }
#line 362 "src/parser.tr"
    __auto_type _t724 = Parser_peek(self);
    if (_t724.tag == Token_KwDef) {
#line 364 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 365 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("def", 3LL);
    } else if (_t724.tag == Token_KwClass) {
#line 367 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 368 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("class", 5LL);
    } else if (_t724.tag == Token_KwEnum) {
#line 370 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 371 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("enum", 4LL);
    } else if (_t724.tag == Token_KwInterface) {
#line 373 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 374 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("interface", 9LL);
    } else if (_t724.tag == Token_KwStruct) {
#line 376 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 377 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("struct", 6LL);
    } else if (_t724.tag == Token_KwIf) {
#line 379 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 380 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("if", 2LL);
    } else if (_t724.tag == Token_KwElif) {
#line 382 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 383 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("elif", 4LL);
    } else if (_t724.tag == Token_KwElse) {
#line 385 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 386 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("else", 4LL);
    } else if (_t724.tag == Token_KwFor) {
#line 388 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 389 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("for", 3LL);
    } else if (_t724.tag == Token_KwWhile) {
#line 391 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 392 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("while", 5LL);
    } else if (_t724.tag == Token_KwLoop) {
#line 394 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 395 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("loop", 4LL);
    } else if (_t724.tag == Token_KwReturn) {
#line 397 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 398 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("return", 6LL);
    } else if (_t724.tag == Token_KwBreak) {
#line 400 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 401 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("break", 5LL);
    } else if (_t724.tag == Token_KwContinue) {
#line 403 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 404 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("continue", 8LL);
    } else if (_t724.tag == Token_KwPass) {
#line 406 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 407 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("pass", 4LL);
    } else if (_t724.tag == Token_KwMatch) {
#line 409 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 410 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("match", 5LL);
    } else if (_t724.tag == Token_KwCase) {
#line 412 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 413 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("case", 4LL);
    } else if (_t724.tag == Token_KwTry) {
#line 415 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 416 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("try", 3LL);
    } else if (_t724.tag == Token_KwExcept) {
#line 418 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 419 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("except", 6LL);
    } else if (_t724.tag == Token_KwFinally) {
#line 421 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 422 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("finally", 7LL);
    } else if (_t724.tag == Token_KwRaise) {
#line 424 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 425 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("raise", 5LL);
    } else if (_t724.tag == Token_KwAssert) {
#line 427 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 428 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("assert", 6LL);
    } else if (_t724.tag == Token_KwWith) {
#line 430 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 431 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("with", 4LL);
    } else if (_t724.tag == Token_KwDefer) {
#line 433 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 434 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("defer", 5LL);
    } else if (_t724.tag == Token_KwAsm) {
#line 436 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 437 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("asm", 3LL);
    } else if (_t724.tag == Token_KwTaskGroup) {
#line 439 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 440 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("taskgroup", 9LL);
    } else if (_t724.tag == Token_KwImplements) {
#line 442 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 443 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("implements", 10LL);
    } else if (_t724.tag == Token_KwImport) {
#line 445 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 446 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("import", 6LL);
    } else if (_t724.tag == Token_KwFrom) {
#line 448 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 449 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("from", 4LL);
    } else if (_t724.tag == Token_KwAs) {
#line 451 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 452 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("as", 2LL);
    } else if (_t724.tag == Token_KwIn) {
#line 454 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 455 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("in", 2LL);
    } else if (_t724.tag == Token_KwMut) {
#line 457 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 458 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("mut", 3LL);
    } else if (_t724.tag == Token_KwShared) {
#line 460 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 461 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("shared", 6LL);
    } else if (_t724.tag == Token_KwExtern) {
#line 463 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 464 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("extern", 6LL);
    } else if (_t724.tag == Token_KwUnsafe) {
#line 466 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 467 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("unsafe", 6LL);
    } else if (_t724.tag == Token_KwThrows) {
#line 469 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 470 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("throws", 6LL);
    } else if (_t724.tag == Token_KwExtends) {
#line 472 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 473 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("extends", 7LL);
    } else if (_t724.tag == Token_KwAwait) {
#line 475 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 476 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("await", 5LL);
    } else if (_t724.tag == Token_KwYield) {
#line 478 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 479 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("yield", 5LL);
    } else if (_t724.tag == Token_KwPub) {
#line 481 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 482 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("pub", 3LL);
    } else if (_t724.tag == Token_KwStatic) {
#line 484 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 485 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("static", 6LL);
    } else if (_t724.tag == Token_KwConst) {
#line 487 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 488 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("const", 5LL);
    } else if (_t724.tag == Token_KwActor) {
#line 490 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 491 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("actor", 5LL);
    } else if (_t724.tag == Token_KwSuper) {
#line 493 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 494 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("super", 5LL);
    } else if (_t724.tag == Token_KwExport) {
#line 496 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 497 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("export", 6LL);
    } else if (_t724.tag == Token_KwDecorator) {
#line 499 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 500 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("decorator", 9LL);
    } else if (_t724.tag == Token_KwMacro) {
#line 502 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 503 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("macro", 5LL);
    } else if (_t724.tag == Token_KwDo) {
#line 505 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 506 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("do", 2LL);
    } else if (_t724.tag == Token_KwSizeOf) {
#line 508 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 509 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("sizeof", 6LL);
    } else if (_t724.tag == Token_KwIs) {
#line 511 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 512 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("is", 2LL);
    } else if (_t724.tag == Token_KwTrue) {
#line 514 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 515 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("true", 4LL);
    } else if (_t724.tag == Token_KwFalse) {
#line 517 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 518 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("false", 5LL);
    } else if (_t724.tag == Token_KwAnd) {
#line 520 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 521 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("and", 3LL);
    } else if (_t724.tag == Token_KwOr) {
#line 523 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 524 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("or", 2LL);
    } else if (_t724.tag == Token_KwNot) {
#line 526 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 527 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("not", 3LL);
    } else if (1) {
        __auto_type _ = _t724;
#line 529 "src/parser.tr"
        /* pass */
    }
#line 530 "src/parser.tr"
    _tr_str_release(base);
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr Parser_consume_module_ident(Parser* self) {
#line 535 "src/parser.tr"
    __auto_type _t725 = Parser_peek(self);
    if (_t725.tag == Token_KwAsync) {
#line 537 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 538 "src/parser.tr"
        return _tr_str_lit_len("async", 5LL);
    } else if (_t725.tag == Token_KwMatch) {
#line 540 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 541 "src/parser.tr"
        return _tr_str_lit_len("match", 5LL);
    } else if (_t725.tag == Token_KwFor) {
#line 543 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 544 "src/parser.tr"
        return _tr_str_lit_len("for", 3LL);
    } else if (_t725.tag == Token_KwIn) {
#line 546 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 547 "src/parser.tr"
        return _tr_str_lit_len("in", 2LL);
    } else if (_t725.tag == Token_KwIs) {
#line 549 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 550 "src/parser.tr"
        return _tr_str_lit_len("is", 2LL);
    } else if (1) {
        __auto_type _ = _t725;
#line 552 "src/parser.tr"
        return Parser_consume_ident(self);
    }
#line 553 "src/parser.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) AstType* Parser_parse_type(Parser* self) {
#line 558 "src/parser.tr"
    TrStr name = _tr_str_lit_len("", 0LL);
#line 559 "src/parser.tr"
    __auto_type _t726 = Parser_peek(self);
    if (_t726.tag == Token_KwNone) {
#line 561 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 562 "src/parser.tr"
        _tr_str_release(name);
        return AstType_init(_tr_str_lit_len("void", 4LL));
    } else if (_t726.tag == Token_LParen) {
#line 565 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 566 "src/parser.tr"
        AstType* tup_t = AstType_init(_tr_str_lit_len("Tuple", 5LL));
#line 567 "src/parser.tr"
        while ((({ __auto_type _ord_t727 = (Parser_peek(self)); __auto_type _wr = ((_ord_t727.tag != Token_make_RParen().tag)); _wr; }) && ({ __auto_type _ord_t728 = (Parser_peek(self)); __auto_type _wr = ((_ord_t728.tag != Token_make_Eof().tag)); _wr; }))) {
#line 568 "src/parser.tr"
            AstType* elem_t = Parser_parse_type(self);
#line 569 "src/parser.tr"
            ({ __auto_type _ord_t729 = (box_asttype(elem_t)); List_ptr_append(tup_t->args, _ord_t729); });
#line 570 "src/parser.tr"
            if (({ __auto_type _ord_t730 = (Parser_peek(self)); __auto_type _wr = ((_ord_t730.tag == Token_make_Comma().tag)); _wr; })) {
#line 570 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
        }
#line 571 "src/parser.tr"
        if (({ __auto_type _ord_t731 = (Parser_peek(self)); __auto_type _wr = ((_ord_t731.tag == Token_make_RParen().tag)); _wr; })) {
#line 571 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 572 "src/parser.tr"
        _tr_str_release(name);
        return tup_t;
    } else if (_t726.tag == Token_LBracket) {
#line 575 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 576 "src/parser.tr"
        AstType* arr_t = AstType_init(_tr_str_lit_len("Array", 5LL));
#line 577 "src/parser.tr"
        AstType* arr_elem = Parser_parse_type(self);
#line 578 "src/parser.tr"
        ({ __auto_type _ord_t732 = (box_asttype(arr_elem)); List_ptr_append(arr_t->args, _ord_t732); });
#line 579 "src/parser.tr"
        if (({ __auto_type _ord_t733 = (Parser_peek(self)); __auto_type _wr = ((_ord_t733.tag == Token_make_Semicolon().tag)); _wr; })) {
#line 580 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 581 "src/parser.tr"
            __auto_type _t734 = Parser_peek(self);
            if (_t734.tag == Token_IntLit) {
                __auto_type arr_sz = _t734.data.IntLit.val;
#line 583 "src/parser.tr"
                arr_t->array_size = arr_sz;
#line 584 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t734;
                /* pass */
            }
        } else if (({ __auto_type _ord_t735 = (Parser_peek(self)); __auto_type _wr = ((_ord_t735.tag == Token_make_RBracket().tag)); _wr; })) {
#line 587 "src/parser.tr"
            Parser_emit_diag(self, _tr_str_lit_len("an array type needs a length", 28LL), _tr_str_lit_len("write a fixed-size array as '[T; N]' (e.g. '[u8; 16]'), or use List[T] for a growable list.", 91LL));
        }
#line 588 "src/parser.tr"
        if (({ __auto_type _ord_t736 = (Parser_peek(self)); __auto_type _wr = ((_ord_t736.tag == Token_make_RBracket().tag)); _wr; })) {
#line 588 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 589 "src/parser.tr"
        _tr_str_release(name);
        return arr_t;
    } else if (_t726.tag == Token_KwDef) {
#line 594 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 595 "src/parser.tr"
        AstType* dfn_t = AstType_init(_tr_str_lit_len("def", 3LL));
#line 596 "src/parser.tr"
        if (({ __auto_type _ord_t737 = (Parser_peek(self)); __auto_type _wr = ((_ord_t737.tag == Token_make_LParen().tag)); _wr; })) {
#line 597 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 598 "src/parser.tr"
            while ((({ __auto_type _ord_t738 = (Parser_peek(self)); __auto_type _wr = ((_ord_t738.tag != Token_make_RParen().tag)); _wr; }) && ({ __auto_type _ord_t739 = (Parser_peek(self)); __auto_type _wr = ((_ord_t739.tag != Token_make_Eof().tag)); _wr; }))) {
#line 599 "src/parser.tr"
                long long dpos0 = self->pos;
#line 600 "src/parser.tr"
                AstType* dpt = Parser_parse_type(self);
#line 601 "src/parser.tr"
                ({ __auto_type _ord_t740 = (box_asttype(dpt)); List_ptr_append(dfn_t->args, _ord_t740); });
#line 602 "src/parser.tr"
                if (({ __auto_type _ord_t741 = (Parser_peek(self)); __auto_type _wr = ((_ord_t741.tag == Token_make_Comma().tag)); _wr; })) {
#line 602 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                }
#line 603 "src/parser.tr"
                if ((self->pos == dpos0)) {
#line 603 "src/parser.tr"
                    break;
                }
            }
#line 604 "src/parser.tr"
            if (({ __auto_type _ord_t742 = (Parser_peek(self)); __auto_type _wr = ((_ord_t742.tag == Token_make_RParen().tag)); _wr; })) {
#line 604 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
        }
#line 607 "src/parser.tr"
        AstType** dthrows = (AstType**)(0LL);
#line 608 "src/parser.tr"
        if (({ __auto_type _ord_t743 = (Parser_peek(self)); __auto_type _wr = ((_ord_t743.tag == Token_make_KwThrows().tag)); _wr; })) {
#line 609 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 610 "src/parser.tr"
            dthrows = box_asttype(Parser_parse_type(self));
        }
#line 611 "src/parser.tr"
        AstType* dret = AstType_init(_tr_str_lit_len("void", 4LL));
#line 612 "src/parser.tr"
        if (({ __auto_type _ord_t744 = (Parser_peek(self)); __auto_type _wr = ((_ord_t744.tag == Token_make_Arrow().tag)); _wr; })) {
#line 613 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 614 "src/parser.tr"
            dret = Parser_parse_type(self);
        }
#line 615 "src/parser.tr"
        if ((((unsigned long long)(dthrows)) != ((unsigned long long)(0LL)))) {
#line 616 "src/parser.tr"
            dret = throws_result_type(dret, dthrows);
        }
#line 617 "src/parser.tr"
        ({ __auto_type _ord_t745 = (box_asttype(dret)); List_ptr_append(dfn_t->args, _ord_t745); });
#line 618 "src/parser.tr"
        _tr_str_release(name);
        return dfn_t;
    } else if (_t726.tag == Token_KwMut) {
#line 622 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 623 "src/parser.tr"
        TrStr mr_name = Parser_consume_ident(self);
#line 624 "src/parser.tr"
        if (_tr_str_eqv((mr_name), (_tr_str_lit_len("ref", 3LL)))) {
#line 625 "src/parser.tr"
            AstType* mr_inner = Parser_parse_type(self);
#line 626 "src/parser.tr"
            mr_inner->is_borrow = true;
#line 627 "src/parser.tr"
            mr_inner->is_mut_borrow = true;
#line 628 "src/parser.tr"
            _tr_str_release(mr_name);
            _tr_str_release(name);
            return mr_inner;
        }
#line 630 "src/parser.tr"
        Parser_emit_diag_prev(self, _tr_str_lit_len("'mut' in a type must be followed by 'ref'", 41LL), _tr_str_lit_len("write 'mut ref T' for an exclusive borrow, or just 'T' for an owned value (mutability is declared on the variable, not the type).", 129LL));
#line 631 "src/parser.tr"
        _tr_str_release(mr_name);
        _tr_str_release(name);
        return AstType_init(_tr_str_lit_len("void", 4LL));
    } else if (1) {
        __auto_type _ = _t726;
#line 633 "src/parser.tr"
        TrStr _strtmp_t746 = Parser_consume_ident(self);
        _tr_str_release(name);
        name = _strtmp_t746;
    }
#line 635 "src/parser.tr"
    if (_tr_str_eqv((name), (_tr_str_lit_len("", 0LL)))) {
#line 636 "src/parser.tr"
        Parser_emit_diag_prev(self, _tr_str_lit_len("expected a type here", 20LL), _tr_str_lit_len("write a type name such as 'int', 'str', 'List[int]' or a class name.", 68LL));
#line 638 "src/parser.tr"
        __auto_type _t747 = Parser_peek(self);
        if ((_t747.tag == Token_Eof || _t747.tag == Token_RParen || _t747.tag == Token_RBracket)) {
            /* pass */
        } else if (1) {
            __auto_type _ = _t747;
            self->pos = (self->pos + 1LL);
        }
#line 641 "src/parser.tr"
        _tr_str_release(name);
        return AstType_init(_tr_str_lit_len("void", 4LL));
    }
#line 647 "src/parser.tr"
    if (_tr_str_eqv((name), (_tr_str_lit_len("ref", 3LL)))) {
#line 648 "src/parser.tr"
        AstType* ref_inner = Parser_parse_type(self);
#line 649 "src/parser.tr"
        ref_inner->is_borrow = true;
#line 650 "src/parser.tr"
        _tr_str_release(name);
        return ref_inner;
    }
#line 653 "src/parser.tr"
    __auto_type _t748 = Parser_peek(self);
    if (_t748.tag == Token_LBracket) {
#line 655 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 656 "src/parser.tr"
        AstType* t = AstType_init(name);
#line 657 "src/parser.tr"
        bool going = true;
#line 658 "src/parser.tr"
        while (going) {
#line 659 "src/parser.tr"
            __auto_type _t749 = Parser_peek(self);
            if ((_t749.tag == Token_RBracket || _t749.tag == Token_Eof)) {
#line 661 "src/parser.tr"
                going = false;
            } else if (1) {
                __auto_type _ = _t749;
#line 663 "src/parser.tr"
                /* pass */
            }
#line 664 "src/parser.tr"
            if (going) {
#line 665 "src/parser.tr"
                __auto_type arg_t = Parser_parse_type(self);
#line 666 "src/parser.tr"
                ({ __auto_type _ord_t750 = (box_asttype(arg_t)); List_ptr_append(t->args, _ord_t750); });
#line 667 "src/parser.tr"
                __auto_type _t751 = Parser_peek(self);
                if (_t751.tag == Token_Comma) {
#line 669 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                } else if (_t751.tag == Token_Semicolon) {
#line 674 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 675 "src/parser.tr"
                    __auto_type _t752 = Parser_peek(self);
                    if (_t752.tag == Token_IntLit) {
                        __auto_type gsz = _t752.data.IntLit.val;
#line 677 "src/parser.tr"
                        t->array_size = gsz;
#line 678 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    } else if (1) {
                        __auto_type _ = _t752;
                        /* pass */
                    }
#line 680 "src/parser.tr"
                    going = false;
                } else if (1) {
                    __auto_type _ = _t751;
#line 682 "src/parser.tr"
                    going = false;
                }
            }
        }
#line 683 "src/parser.tr"
        __auto_type _t753 = Parser_peek(self);
        if (_t753.tag == Token_RBracket) {
#line 685 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t753;
#line 687 "src/parser.tr"
            ({ TrStr _at_t754 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '[' in the type '", 26LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[...]'", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t754, _tr_str_lit_len("add the matching ']' after the type arguments.", 46LL)); _tr_str_release(_at_t754); });
        }
#line 688 "src/parser.tr"
        _tr_str_release(name);
        return t;
    } else if (1) {
        __auto_type _ = _t748;
#line 690 "src/parser.tr"
        /* pass */
    }
#line 691 "src/parser.tr"
    return AstType_init(name);
}

__attribute__((hot)) List_ptr* Parser_parse_param_list(Parser* self) {
#line 696 "src/parser.tr"
    List_ptr* pl = (void*)List_ptr_new();
#line 697 "src/parser.tr"
    bool going = true;
#line 698 "src/parser.tr"
    while (going) {
#line 699 "src/parser.tr"
        Parser_skip_newlines_and_indent(self);
#line 700 "src/parser.tr"
        __auto_type _t755 = Parser_peek(self);
        if ((_t755.tag == Token_RParen || _t755.tag == Token_Eof)) {
#line 702 "src/parser.tr"
            going = false;
        } else if (1) {
            __auto_type _ = _t755;
#line 704 "src/parser.tr"
            /* pass */
        }
#line 705 "src/parser.tr"
        if (going) {
#line 706 "src/parser.tr"
            TrStr item_name = Parser_consume_ident(self);
#line 719 "src/parser.tr"
            if (((_tr_str_eqv((item_name), (_tr_str_lit_len("", 0LL))) && ({ __auto_type _ord_t756 = (Parser_peek(self)); __auto_type _wr = ((_ord_t756.tag != Token_make_RParen().tag)); _wr; })) && ({ __auto_type _ord_t757 = (Parser_peek(self)); __auto_type _wr = ((_ord_t757.tag != Token_make_Eof().tag)); _wr; }))) {
#line 720 "src/parser.tr"
                Parser_emit_diag(self, _tr_str_lit_len("expected a parameter name, found a reserved keyword", 51LL), _tr_str_lit_len("reserved words cannot be used as a parameter name (they introduce a new binding, same as a 'mut'/'let' variable) — rename this parameter.", 139LL));
#line 721 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
#line 722 "src/parser.tr"
            if ((!_tr_str_eqv((item_name), (_tr_str_lit_len("", 0LL))))) {
#line 723 "src/parser.tr"
                AstType** ty_ptr = (AstType**)(0LL);
#line 724 "src/parser.tr"
                __auto_type _t758 = Parser_peek(self);
                if (_t758.tag == Token_Colon) {
#line 726 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 727 "src/parser.tr"
                    __auto_type ty = Parser_parse_type(self);
#line 730 "src/parser.tr"
                    if (({ __auto_type _ord_t759 = (Parser_peek(self)); __auto_type _wr = ((_ord_t759.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 731 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
#line 732 "src/parser.tr"
                        ty->from_param = Parser_consume_ident(self);
#line 733 "src/parser.tr"
                        ({ TrStr _apt_t760 = _tr_str_retain(ty->from_param); List_TrStr_append(ty->from_regions, _apt_t760); _tr_str_release(_apt_t760); });
                    }
#line 734 "src/parser.tr"
                    ty_ptr = box_asttype(ty);
                } else if (1) {
                    __auto_type _ = _t758;
#line 740 "src/parser.tr"
                    if (_tr_str_eqv((item_name), (_tr_str_lit_len("ref", 3LL)))) {
#line 741 "src/parser.tr"
                        AstType* bt = Parser_parse_type(self);
#line 742 "src/parser.tr"
                        bt->is_borrow = true;
#line 743 "src/parser.tr"
                        if (({ __auto_type _ord_t761 = (Parser_peek(self)); __auto_type _wr = ((_ord_t761.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 744 "src/parser.tr"
                            self->pos = (self->pos + 1LL);
#line 745 "src/parser.tr"
                            bt->from_param = Parser_consume_ident(self);
#line 746 "src/parser.tr"
                            ({ TrStr _apt_t762 = _tr_str_retain(bt->from_param); List_TrStr_append(bt->from_regions, _apt_t762); _tr_str_release(_apt_t762); });
                        }
#line 747 "src/parser.tr"
                        ty_ptr = box_asttype(bt);
#line 750 "src/parser.tr"
                        TrStr _strtmp_t763 = _tr_str_retain(bt->name);
                        _tr_str_release(item_name);
                        item_name = _strtmp_t763;
                    }
                }
#line 751 "src/parser.tr"
                Param* p = Param_init(item_name, ty_ptr);
#line 752 "src/parser.tr"
                if ((((unsigned long long)(ty_ptr)) != ((unsigned long long)(0LL)))) {
#line 753 "src/parser.tr"
                    if ((*ty_ptr)->is_borrow) {
#line 754 "src/parser.tr"
                        p->is_ref = true;
                    }
#line 755 "src/parser.tr"
                    if ((*ty_ptr)->is_mut_borrow) {
#line 756 "src/parser.tr"
                        p->is_mut_ref = true;
                    }
                }
#line 759 "src/parser.tr"
                if (({ __auto_type _ord_t764 = (Parser_peek(self)); __auto_type _wr = ((_ord_t764.tag == Token_make_DotDotDot().tag)); _wr; })) {
#line 760 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 761 "src/parser.tr"
                    p->is_variadic = true;
                }
#line 762 "src/parser.tr"
                List_ptr_append(pl, _tr_obj_retain(p));
#line 763 "src/parser.tr"
                __auto_type _t765 = Parser_peek(self);
                if (_t765.tag == Token_Comma) {
#line 765 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 766 "src/parser.tr"
                    Parser_skip_newlines_and_indent(self);
                } else if (1) {
                    __auto_type _ = _t765;
#line 768 "src/parser.tr"
                    going = false;
                }
            } else {
#line 770 "src/parser.tr"
                going = false;
            }
        }
    }
#line 771 "src/parser.tr"
    return pl;
}

__attribute__((hot)) Block* Parser_parse_block(Parser* self) {
#line 776 "src/parser.tr"
    Block* b = Block_init();
#line 777 "src/parser.tr"
    bool is_inline = false;
#line 778 "src/parser.tr"
    __auto_type _t766 = Parser_peek(self);
    if (_t766.tag == Token_Indent) {
#line 780 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (_t766.tag == Token_Newline) {
#line 782 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 783 "src/parser.tr"
        Parser_skip_newlines_and_indent(self);
    } else if (1) {
        __auto_type _ = _t766;
#line 785 "src/parser.tr"
        is_inline = true;
    }
#line 787 "src/parser.tr"
    if (is_inline) {
#line 788 "src/parser.tr"
        Block_push(b, box_stmt(Stmt_ctor_SLine(Parser_cur_line(self))));
#line 789 "src/parser.tr"
        Block_push(b, Parser_parse_stmt(self));
#line 790 "src/parser.tr"
        bool semi_going = true;
#line 791 "src/parser.tr"
        while (semi_going) {
#line 792 "src/parser.tr"
            semi_going = false;
#line 793 "src/parser.tr"
            __auto_type _t767 = Parser_peek(self);
            if (_t767.tag == Token_Semicolon) {
#line 796 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 797 "src/parser.tr"
                __auto_type _t768 = Parser_peek(self);
                if ((_t768.tag == Token_Newline || _t768.tag == Token_Eof || _t768.tag == Token_Dedent)) {
#line 799 "src/parser.tr"
                    /* pass */
                } else if (1) {
                    __auto_type _ = _t768;
#line 801 "src/parser.tr"
                    Block_push(b, box_stmt(Stmt_ctor_SLine(Parser_cur_line(self))));
#line 802 "src/parser.tr"
                    Block_push(b, Parser_parse_stmt(self));
#line 803 "src/parser.tr"
                    semi_going = true;
                }
            } else if (1) {
                __auto_type _ = _t767;
#line 807 "src/parser.tr"
                if ((self->pos > 0LL)) {
#line 808 "src/parser.tr"
                    __auto_type _t769 = List_Token_get(self->tokens, (self->pos - 1LL));
                    if (_t769.tag == Token_Semicolon) {
#line 810 "src/parser.tr"
                        __auto_type _t770 = Parser_peek(self);
                        if ((_t770.tag == Token_Newline || _t770.tag == Token_Eof || _t770.tag == Token_Dedent)) {
#line 812 "src/parser.tr"
                            /* pass */
                        } else if (1) {
                            __auto_type _ = _t770;
#line 814 "src/parser.tr"
                            Block_push(b, box_stmt(Stmt_ctor_SLine(Parser_cur_line(self))));
#line 815 "src/parser.tr"
                            Block_push(b, Parser_parse_stmt(self));
#line 816 "src/parser.tr"
                            semi_going = true;
                        }
                    } else if (1) {
                        __auto_type _ = _t769;
#line 818 "src/parser.tr"
                        /* pass */
                    }
                }
            }
        }
#line 819 "src/parser.tr"
        return b;
    }
#line 821 "src/parser.tr"
    bool going = true;
#line 822 "src/parser.tr"
    while (going) {
#line 823 "src/parser.tr"
        __auto_type _t771 = Parser_peek(self);
        if ((_t771.tag == Token_Dedent || _t771.tag == Token_Eof)) {
#line 825 "src/parser.tr"
            going = false;
        } else if (1) {
            __auto_type _ = _t771;
#line 827 "src/parser.tr"
            /* pass */
        }
#line 828 "src/parser.tr"
        if (going) {
#line 829 "src/parser.tr"
            Parser_skip_newlines(self);
#line 830 "src/parser.tr"
            __auto_type _t772 = Parser_peek(self);
            if ((_t772.tag == Token_Dedent || _t772.tag == Token_Eof)) {
#line 832 "src/parser.tr"
                going = false;
            } else if (1) {
                __auto_type _ = _t772;
#line 834 "src/parser.tr"
                /* pass */
            }
#line 835 "src/parser.tr"
            if (going) {
#line 836 "src/parser.tr"
                long long _sline = Parser_cur_line(self);
#line 837 "src/parser.tr"
                __auto_type s = Parser_parse_stmt(self);
#line 838 "src/parser.tr"
                Block_push(b, box_stmt(Stmt_ctor_SLine(_sline)));
#line 839 "src/parser.tr"
                Block_push(b, s);
            }
        }
    }
#line 840 "src/parser.tr"
    __auto_type _t773 = Parser_peek(self);
    if (_t773.tag == Token_Dedent) {
#line 842 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t773;
#line 844 "src/parser.tr"
        /* pass */
    }
#line 845 "src/parser.tr"
    return b;
}

__attribute__((hot)) Stmt* Parser_parse_stmt(Parser* self) {
#line 850 "src/parser.tr"
    __auto_type _t774 = Parser_peek(self);
    if (_t774.tag == Token_KwReturn) {
#line 852 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 853 "src/parser.tr"
        __auto_type _t775 = Parser_peek(self);
        if ((_t775.tag == Token_Newline || _t775.tag == Token_Dedent || _t775.tag == Token_Eof)) {
#line 855 "src/parser.tr"
            return box_stmt(Stmt_ctor_SReturn((Expr*)(0LL)));
        } else if (1) {
            __auto_type _ = _t775;
#line 857 "src/parser.tr"
            /* pass */
        }
#line 858 "src/parser.tr"
        Expr* e = Parser_parse_expr(self);
#line 859 "src/parser.tr"
        Parser_expect_newline(self);
#line 860 "src/parser.tr"
        return box_stmt(Stmt_ctor_SReturn(e));
    } else if (_t774.tag == Token_KwPass) {
#line 862 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 863 "src/parser.tr"
        Parser_expect_newline(self);
#line 864 "src/parser.tr"
        return box_stmt(Stmt_make_SPass());
    } else if (_t774.tag == Token_KwBreak) {
#line 866 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 869 "src/parser.tr"
        Expr* brk_val = (Expr*)(0LL);
#line 870 "src/parser.tr"
        __auto_type _t776 = Parser_peek(self);
        if (_t776.tag == Token_Newline) {
            /* pass */
        } else if (_t776.tag == Token_Dedent) {
            /* pass */
        } else if (_t776.tag == Token_Eof) {
            /* pass */
        } else if (_t776.tag == Token_Semicolon) {
            /* pass */
        } else if (1) {
            __auto_type _ = _t776;
#line 876 "src/parser.tr"
            brk_val = Parser_parse_expr(self);
        }
#line 877 "src/parser.tr"
        Parser_expect_newline(self);
#line 878 "src/parser.tr"
        return box_stmt(Stmt_ctor_SBreak(brk_val));
    } else if (_t774.tag == Token_KwContinue) {
#line 880 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 881 "src/parser.tr"
        Parser_expect_newline(self);
#line 882 "src/parser.tr"
        return box_stmt(Stmt_make_SContinue());
    } else if (_t774.tag == Token_KwRaise) {
#line 884 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 885 "src/parser.tr"
        Expr* e = Parser_parse_expr(self);
#line 886 "src/parser.tr"
        Parser_expect_newline(self);
#line 887 "src/parser.tr"
        return box_stmt(Stmt_ctor_SRaise(e));
    } else if (_t774.tag == Token_KwAsm) {
#line 889 "src/parser.tr"
        return Parser_parse_asm_stmt(self);
    } else if (_t774.tag == Token_KwSpawn) {
#line 891 "src/parser.tr"
        return Parser_parse_spawn_stmt(self);
    } else if (_t774.tag == Token_KwTaskGroup) {
#line 893 "src/parser.tr"
        return Parser_parse_taskgroup_stmt(self);
    } else if (_t774.tag == Token_KwGpu) {
#line 895 "src/parser.tr"
        return Parser_parse_gpu_stmt(self);
    } else if (_t774.tag == Token_KwIf) {
#line 897 "src/parser.tr"
        return Parser_parse_if_stmt(self);
    } else if (_t774.tag == Token_KwWhile) {
#line 899 "src/parser.tr"
        return Parser_parse_while_stmt(self);
    } else if (_t774.tag == Token_KwLoop) {
#line 901 "src/parser.tr"
        return Parser_parse_loop_stmt(self);
    } else if (_t774.tag == Token_KwFor) {
#line 903 "src/parser.tr"
        return Parser_parse_for_stmt(self);
    } else if (_t774.tag == Token_KwMatch) {
#line 905 "src/parser.tr"
        return Parser_parse_match_stmt(self);
    } else if (_t774.tag == Token_KwMut) {
#line 907 "src/parser.tr"
        return Parser_parse_let_stmt(self, true);
    } else if (_t774.tag == Token_KwShared) {
#line 909 "src/parser.tr"
        return Parser_parse_shared_let_stmt(self);
    } else if (_t774.tag == Token_KwConst) {
#line 911 "src/parser.tr"
        return Parser_parse_const_let_stmt(self);
    } else if (_t774.tag == Token_KwUnsafe) {
#line 913 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 914 "src/parser.tr"
        __auto_type _t777 = Parser_peek(self);
        if (_t777.tag == Token_Colon) {
#line 916 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t777;
#line 918 "src/parser.tr"
            /* pass */
        }
#line 919 "src/parser.tr"
        __auto_type body = Parser_parse_block(self);
#line 920 "src/parser.tr"
        Stmt* _trret17 = box_stmt(Stmt_ctor_SUnsafe(body));
        return _trret17;
    } else if (_t774.tag == Token_KwDefer) {
#line 923 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 924 "src/parser.tr"
        Stmt* deferred = Parser_parse_stmt(self);
#line 925 "src/parser.tr"
        return box_stmt(Stmt_ctor_SDefer(deferred));
    } else if (_t774.tag == Token_KwWith) {
#line 927 "src/parser.tr"
        return Parser_parse_with_stmt(self);
    } else if (_t774.tag == Token_KwTry) {
#line 929 "src/parser.tr"
        return Parser_parse_try_stmt(self);
    } else if (_t774.tag == Token_KwAssert) {
#line 931 "src/parser.tr"
        return Parser_parse_assert_stmt(self);
    } else if (_t774.tag == Token_KwFrom) {
#line 934 "src/parser.tr"
        Parser_parse_from_import(self);
#line 935 "src/parser.tr"
        return box_stmt(Stmt_make_SPass());
    } else if (_t774.tag == Token_KwImport) {
#line 937 "src/parser.tr"
        Parser_parse_import(self);
#line 938 "src/parser.tr"
        return box_stmt(Stmt_make_SPass());
    } else if (_t774.tag == Token_KwClass) {
#line 944 "src/parser.tr"
        return box_stmt(Stmt_ctor_SLocalDecl(Parser_parse_decl(self)));
    } else if (_t774.tag == Token_KwEnum) {
#line 946 "src/parser.tr"
        return box_stmt(Stmt_ctor_SLocalDecl(Parser_parse_decl(self)));
    } else if (_t774.tag == Token_KwInterface) {
#line 948 "src/parser.tr"
        return box_stmt(Stmt_ctor_SLocalDecl(Parser_parse_decl(self)));
    } else if (_t774.tag == Token_KwExtend) {
#line 950 "src/parser.tr"
        return box_stmt(Stmt_ctor_SLocalDecl(Parser_parse_decl(self)));
    } else if (_t774.tag == Token_KwDef) {
#line 952 "src/parser.tr"
        long long _ldline = Parser_cur_line(self);
#line 953 "src/parser.tr"
        FunctionDef* _ldf = Parser_parse_function_def(self, false);
#line 954 "src/parser.tr"
        _ldf->line = _ldline;
#line 955 "src/parser.tr"
        Stmt* _trret18 = box_stmt(Stmt_ctor_SLocalDecl(box_decl(Decl_ctor_DFunction(_ldf))));
        _tr_obj_release(_ldf, _trdrop_FunctionDef);
        return _trret18;
    } else if (1) {
        __auto_type _ = _t774;
#line 957 "src/parser.tr"
        /* pass */
    }
#line 958 "src/parser.tr"
    __auto_type _t778 = Parser_peek(self);
    if (_t778.tag == Token_Ident) {
        __auto_type cs_nm = _t778.data.Ident.name;
#line 960 "src/parser.tr"
        if (_tr_str_eqv((cs_nm), (_tr_str_lit_len("type", 4LL)))) {
#line 964 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 965 "src/parser.tr"
            TrStr _ta_name = Parser_consume_ident(self);
#line 966 "src/parser.tr"
            if (({ __auto_type _ord_t779 = (Parser_peek(self)); __auto_type _wr = ((_ord_t779.tag == Token_make_Eq().tag)); _wr; })) {
#line 967 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 968 "src/parser.tr"
                AstType* _ta_ty = Parser_parse_type(self);
#line 969 "src/parser.tr"
                Parser_expect_newline(self);
#line 970 "src/parser.tr"
                Stmt* _trret19 = box_stmt(Stmt_make_SPass());
                _tr_str_release(_ta_name);
                return _trret19;
            }
        }
#line 971 "src/parser.tr"
        if (_tr_str_eqv((cs_nm), (_tr_str_lit_len("chan_select", 11LL)))) {
#line 972 "src/parser.tr"
            Stmt* _trret20 = Parser_parse_chan_select_stmt(self);
            return _trret20;
        }
#line 973 "src/parser.tr"
        if (_tr_str_eqv((cs_nm), (_tr_str_lit_len("var", 3LL)))) {
#line 980 "src/parser.tr"
            long long _var_save = self->pos;
#line 981 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 982 "src/parser.tr"
            __auto_type _t780 = Parser_peek(self);
            if (_t780.tag == Token_Ident) {
                __auto_type _ = _t780.data.Ident.name;
#line 984 "src/parser.tr"
                Stmt* _trret21 = Parser_parse_assign_or_expr_stmt(self);
                return _trret21;
            } else if (1) {
                __auto_type _ = _t780;
#line 986 "src/parser.tr"
                self->pos = _var_save;
            }
        }
    } else if (1) {
        __auto_type _ = _t778;
        /* pass */
    }
#line 988 "src/parser.tr"
    return Parser_parse_assign_or_expr_stmt(self);
}

__attribute__((hot)) Stmt* Parser_parse_try_stmt(Parser* self) {
#line 991 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 992 "src/parser.tr"
    __auto_type _t781 = Parser_peek(self);
    if (_t781.tag == Token_Colon) {
#line 994 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t781;
#line 996 "src/parser.tr"
        /* pass */
    }
#line 997 "src/parser.tr"
    __auto_type try_body = Parser_parse_block(self);
#line 998 "src/parser.tr"
    List_ptr* catches = (void*)List_ptr_new();
#line 999 "src/parser.tr"
    while (({ __auto_type _ord_t782 = (Parser_peek(self)); __auto_type _wr = ((_ord_t782.tag == Token_make_KwExcept().tag)); _wr; })) {
#line 1000 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1001 "src/parser.tr"
        AstType** err_type = (AstType**)(0LL);
#line 1002 "src/parser.tr"
        TrStr err_name = _tr_str_lit_len("", 0LL);
#line 1003 "src/parser.tr"
        if (({ __auto_type _ord_t783 = (Parser_peek(self)); __auto_type _wr = ((_ord_t783.tag != Token_make_Colon().tag)); _wr; })) {
#line 1005 "src/parser.tr"
            bool is_bare_var = false;
#line 1006 "src/parser.tr"
            __auto_type _t784 = Parser_peek(self);
            if (_t784.tag == Token_Ident) {
                __auto_type _ = _t784.data.Ident.name;
#line 1008 "src/parser.tr"
                long long save_pos = self->pos;
#line 1009 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1010 "src/parser.tr"
                if (({ __auto_type _ord_t785 = (Parser_peek(self)); __auto_type _wr = ((_ord_t785.tag == Token_make_Colon().tag)); _wr; })) {
#line 1011 "src/parser.tr"
                    is_bare_var = true;
                }
#line 1012 "src/parser.tr"
                self->pos = save_pos;
            } else if (1) {
                __auto_type _ = _t784;
#line 1014 "src/parser.tr"
                /* pass */
            }
#line 1015 "src/parser.tr"
            if (is_bare_var) {
#line 1016 "src/parser.tr"
                TrStr _strtmp_t786 = Parser_consume_ident(self);
                _tr_str_release(err_name);
                err_name = _strtmp_t786;
            } else {
#line 1018 "src/parser.tr"
                err_type = box_asttype(Parser_parse_type(self));
#line 1019 "src/parser.tr"
                if (({ __auto_type _ord_t787 = (Parser_peek(self)); __auto_type _wr = ((_ord_t787.tag == Token_make_KwAs().tag)); _wr; })) {
#line 1020 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 1021 "src/parser.tr"
                    TrStr _strtmp_t788 = Parser_consume_ident(self);
                    _tr_str_release(err_name);
                    err_name = _strtmp_t788;
                }
            }
        }
#line 1022 "src/parser.tr"
        __auto_type _t789 = Parser_peek(self);
        if (_t789.tag == Token_Colon) {
#line 1024 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t789;
#line 1026 "src/parser.tr"
            /* pass */
        }
#line 1027 "src/parser.tr"
        Block* body = Parser_parse_block(self);
#line 1028 "src/parser.tr"
        CatchClause* c = CatchClause_init(err_name, (Block**)(0LL));
#line 1029 "src/parser.tr"
        /* unsafe block */
#line 1030 "src/parser.tr"
        Block** body_ptr = ((Block**)_tr_c_calloc((size_t)(1LL), sizeof(Block*)));
#line 1031 "src/parser.tr"
        (*body_ptr = body);
#line 1032 "src/parser.tr"
        c->body = body_ptr;
#line 1033 "src/parser.tr"
        c->err_type = err_type;
#line 1034 "src/parser.tr"
        /* unsafe block */
#line 1035 "src/parser.tr"
        CatchClause** c_ptr = ((CatchClause**)_tr_c_calloc((size_t)(1LL), sizeof(CatchClause*)));
#line 1036 "src/parser.tr"
        (*c_ptr = c);
#line 1037 "src/parser.tr"
        List_ptr_append(catches, c_ptr);
        _tr_str_release(err_name);
    }
#line 1039 "src/parser.tr"
    Block* finally_b = Block_init();
#line 1040 "src/parser.tr"
    if (({ __auto_type _ord_t790 = (Parser_peek(self)); __auto_type _wr = ((_ord_t790.tag == Token_make_KwFinally().tag)); _wr; })) {
#line 1041 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1042 "src/parser.tr"
        __auto_type _t791 = Parser_peek(self);
        if (_t791.tag == Token_Colon) {
#line 1044 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t791;
#line 1046 "src/parser.tr"
            /* pass */
        }
#line 1047 "src/parser.tr"
        finally_b = Parser_parse_block(self);
    } else if ((catches->len == 0LL)) {
#line 1049 "src/parser.tr"
        Parser_emit_diag(self, _tr_str_lit_len("'try' block has no 'except' or 'finally' clause", 47LL), _tr_str_lit_len("add 'except:' (or 'except Type as e:') after the try block, or a 'finally:' block.", 82LL));
    }
#line 1050 "src/parser.tr"
    Stmt* _trret22 = box_stmt(Stmt_ctor_STry(try_body, catches, finally_b));
    return _trret22;
}

__attribute__((hot)) Stmt* Parser_parse_assert_stmt(Parser* self) {
#line 1053 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1054 "src/parser.tr"
    __auto_type cond = Parser_parse_expr(self);
#line 1055 "src/parser.tr"
    Expr* msg = (Expr*)(0LL);
#line 1056 "src/parser.tr"
    if (({ __auto_type _ord_t792 = (Parser_peek(self)); __auto_type _wr = ((_ord_t792.tag == Token_make_Comma().tag)); _wr; })) {
#line 1057 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1058 "src/parser.tr"
        msg = Parser_parse_expr(self);
    }
#line 1059 "src/parser.tr"
    Parser_expect_newline(self);
#line 1060 "src/parser.tr"
    return box_stmt(Stmt_ctor_SAssert(cond, msg));
}

__attribute__((hot)) Stmt* Parser_parse_with_stmt(Parser* self) {
#line 1063 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1064 "src/parser.tr"
    List_ptr* items = (void*)List_ptr_new();
#line 1065 "src/parser.tr"
    List_TrStr* aliases = (void*)List_TrStr_new();
#line 1066 "src/parser.tr"
    bool going = true;
#line 1067 "src/parser.tr"
    while (going) {
#line 1068 "src/parser.tr"
        Expr* item_e = Parser_parse_expr(self);
#line 1069 "src/parser.tr"
        TrStr alias = _tr_str_lit_len("", 0LL);
#line 1071 "src/parser.tr"
        if ((((unsigned long long)(item_e)) != ((unsigned long long)(0LL)))) {
#line 1072 "src/parser.tr"
            __auto_type _t793 = (*item_e);
            if (_t793.tag == Expr_ECast) {
                __auto_type cast_inner = _t793.data.ECast.expr;
__auto_type cast_ty_ptr = _t793.data.ECast.ty;
#line 1074 "src/parser.tr"
                if ((((unsigned long long)(cast_ty_ptr)) != ((unsigned long long)(0LL)))) {
#line 1075 "src/parser.tr"
                    TrStr _strtmp_t794 = _tr_str_retain((*cast_ty_ptr)->name);
                    _tr_str_release(alias);
                    alias = _strtmp_t794;
                }
#line 1076 "src/parser.tr"
                item_e = cast_inner;
            } else if (1) {
                __auto_type _ = _t793;
                /* pass */
            }
        }
#line 1078 "src/parser.tr"
        List_ptr_append(items, item_e);
#line 1079 "src/parser.tr"
        List_TrStr_append(aliases, alias);
#line 1080 "src/parser.tr"
        if (({ __auto_type _ord_t795 = (Parser_peek(self)); __auto_type _wr = ((_ord_t795.tag == Token_make_Comma().tag)); _wr; })) {
#line 1081 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else {
#line 1083 "src/parser.tr"
            going = false;
        }
        _tr_str_release(alias);
    }
#line 1084 "src/parser.tr"
    __auto_type _t796 = Parser_peek(self);
    if (_t796.tag == Token_Colon) {
#line 1086 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t796;
#line 1088 "src/parser.tr"
        /* pass */
    }
#line 1089 "src/parser.tr"
    Block* body = Parser_parse_block(self);
#line 1090 "src/parser.tr"
    Stmt* _trret23 = box_stmt(Stmt_ctor_SWith(items, aliases, body));
    return _trret23;
}

__attribute__((hot)) Stmt* Parser_parse_asm_stmt(Parser* self) {
#line 1093 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1094 "src/parser.tr"
    __auto_type _t797 = Parser_peek(self);
    if (_t797.tag == Token_LParen) {
#line 1096 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t797;
#line 1098 "src/parser.tr"
        /* pass */
    }
#line 1099 "src/parser.tr"
    List_TrStr* parts = (void*)List_TrStr_new();
#line 1101 "src/parser.tr"
    bool reading = true;
#line 1102 "src/parser.tr"
    while (reading) {
#line 1103 "src/parser.tr"
        __auto_type _t798 = Parser_peek(self);
        if (_t798.tag == Token_StrLit) {
            __auto_type s = _t798.data.StrLit.val;
#line 1105 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1106 "src/parser.tr"
            List_TrStr_append(parts, s);
#line 1107 "src/parser.tr"
            __auto_type _t799 = Parser_peek(self);
            if (_t799.tag == Token_Comma) {
#line 1109 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t799;
                reading = false;
            }
        } else if (1) {
            __auto_type _ = _t798;
            reading = false;
        }
    }
#line 1112 "src/parser.tr"
    __auto_type _t800 = Parser_peek(self);
    if (_t800.tag == Token_RParen) {
#line 1114 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t800;
#line 1116 "src/parser.tr"
        /* pass */
    }
#line 1117 "src/parser.tr"
    Parser_expect_newline(self);
#line 1118 "src/parser.tr"
    TrStr code = _tr_str_lit_len("", 0LL);
#line 1119 "src/parser.tr"
    TrStr outs = _tr_str_lit_len("", 0LL);
#line 1120 "src/parser.tr"
    TrStr ins = _tr_str_lit_len("", 0LL);
#line 1121 "src/parser.tr"
    TrStr clob = _tr_str_lit_len("", 0LL);
#line 1122 "src/parser.tr"
    if ((parts->len > 0LL)) {
#line 1122 "src/parser.tr"
        TrStr _strtmp_t801 = List_TrStr_get(parts, 0LL);
        _tr_str_release(code);
        code = _strtmp_t801;
    }
#line 1123 "src/parser.tr"
    if ((parts->len > 1LL)) {
#line 1123 "src/parser.tr"
        TrStr _strtmp_t802 = List_TrStr_get(parts, 1LL);
        _tr_str_release(outs);
        outs = _strtmp_t802;
    }
#line 1124 "src/parser.tr"
    if ((parts->len > 2LL)) {
#line 1124 "src/parser.tr"
        TrStr _strtmp_t803 = List_TrStr_get(parts, 2LL);
        _tr_str_release(ins);
        ins = _strtmp_t803;
    }
#line 1125 "src/parser.tr"
    if ((parts->len > 3LL)) {
#line 1125 "src/parser.tr"
        TrStr _strtmp_t804 = List_TrStr_get(parts, 3LL);
        _tr_str_release(clob);
        clob = _strtmp_t804;
    }
#line 1126 "src/parser.tr"
    Stmt* _trret24 = box_stmt(Stmt_ctor_SAsm(code, outs, ins, clob));
    List_TrStr_free(parts);
    _tr_str_release(code);
    _tr_str_release(outs);
    _tr_str_release(ins);
    _tr_str_release(clob);
    return _trret24;
}

__attribute__((hot)) Stmt* Parser_parse_spawn_stmt(Parser* self) {
#line 1129 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1130 "src/parser.tr"
    __auto_type e = Parser_parse_expr(self);
#line 1131 "src/parser.tr"
    Parser_expect_newline(self);
#line 1132 "src/parser.tr"
    return box_stmt(Stmt_ctor_SSpawn(e));
}

__attribute__((hot)) Stmt* Parser_parse_taskgroup_stmt(Parser* self) {
#line 1135 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1136 "src/parser.tr"
    __auto_type _t805 = Parser_peek(self);
    if (_t805.tag == Token_Colon) {
#line 1138 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t805;
#line 1140 "src/parser.tr"
        /* pass */
    }
#line 1141 "src/parser.tr"
    __auto_type body = Parser_parse_block(self);
#line 1142 "src/parser.tr"
    Stmt* _trret25 = box_stmt(Stmt_ctor_STaskGroup(body));
    return _trret25;
}

__attribute__((hot)) Stmt* Parser_parse_chan_select_stmt(Parser* self) {
#line 1150 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1151 "src/parser.tr"
    if (({ __auto_type _ord_t806 = (Parser_peek(self)); __auto_type _wr = ((_ord_t806.tag == Token_make_Colon().tag)); _wr; })) {
#line 1151 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 1152 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1153 "src/parser.tr"
    if (({ __auto_type _ord_t807 = (Parser_peek(self)); __auto_type _wr = ((_ord_t807.tag == Token_make_Indent().tag)); _wr; })) {
#line 1153 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 1154 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1155 "src/parser.tr"
    List_ptr* cases = (void*)List_ptr_new();
#line 1156 "src/parser.tr"
    bool going = true;
#line 1157 "src/parser.tr"
    while (going) {
#line 1158 "src/parser.tr"
        __auto_type _t808 = Parser_peek(self);
        if (_t808.tag == Token_KwCase) {
#line 1160 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1162 "src/parser.tr"
            long long arm_kind = (-1LL);
#line 1163 "src/parser.tr"
            TrStr var_nm = _tr_str_lit_len("", 0LL);
#line 1164 "src/parser.tr"
            Expr* chan_e = (Expr*)(0LL);
#line 1165 "src/parser.tr"
            Expr* val_e = (Expr*)(0LL);
#line 1166 "src/parser.tr"
            Expr* timeout_e = (Expr*)(0LL);
#line 1168 "src/parser.tr"
            __auto_type _t809 = Parser_peek(self);
            if (_t809.tag == Token_Ident) {
                __auto_type arm_nm = _t809.data.Ident.name;
#line 1170 "src/parser.tr"
                if (_tr_str_eqv((arm_nm), (_tr_str_lit_len("default", 7LL)))) {
#line 1171 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 1172 "src/parser.tr"
                    if (({ __auto_type _ord_t810 = (Parser_peek(self)); __auto_type _wr = ((_ord_t810.tag == Token_make_Colon().tag)); _wr; })) {
#line 1172 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    }
#line 1173 "src/parser.tr"
                    arm_kind = 3LL;
                } else if (_tr_str_eqv((arm_nm), (_tr_str_lit_len("timeout", 7LL)))) {
#line 1176 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 1177 "src/parser.tr"
                    if (({ __auto_type _ord_t811 = (Parser_peek(self)); __auto_type _wr = ((_ord_t811.tag == Token_make_LParen().tag)); _wr; })) {
#line 1177 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    }
#line 1178 "src/parser.tr"
                    timeout_e = Parser_parse_expr(self);
#line 1179 "src/parser.tr"
                    if (({ __auto_type _ord_t812 = (Parser_peek(self)); __auto_type _wr = ((_ord_t812.tag == Token_make_RParen().tag)); _wr; })) {
#line 1179 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    }
#line 1180 "src/parser.tr"
                    if (({ __auto_type _ord_t813 = (Parser_peek(self)); __auto_type _wr = ((_ord_t813.tag == Token_make_Colon().tag)); _wr; })) {
#line 1180 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    }
#line 1181 "src/parser.tr"
                    arm_kind = 2LL;
                } else {
#line 1185 "src/parser.tr"
                    long long saved = self->pos;
#line 1186 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 1187 "src/parser.tr"
                    __auto_type _t814 = Parser_peek(self);
                    if (_t814.tag == Token_Eq) {
#line 1190 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
#line 1191 "src/parser.tr"
                        chan_e = Parser_parse_expr(self);
#line 1192 "src/parser.tr"
                        if (({ __auto_type _ord_t815 = (Parser_peek(self)); __auto_type _wr = ((_ord_t815.tag == Token_make_Colon().tag)); _wr; })) {
#line 1192 "src/parser.tr"
                            self->pos = (self->pos + 1LL);
                        }
#line 1193 "src/parser.tr"
                        TrStr _strtmp_t816 = _tr_str_retain(arm_nm);
                        _tr_str_release(var_nm);
                        var_nm = _strtmp_t816;
#line 1194 "src/parser.tr"
                        arm_kind = 0LL;
                    } else if (1) {
                        __auto_type _ = _t814;
#line 1197 "src/parser.tr"
                        self->pos = saved;
#line 1198 "src/parser.tr"
                        chan_e = Parser_parse_expr(self);
#line 1199 "src/parser.tr"
                        if (({ __auto_type _ord_t817 = (Parser_peek(self)); __auto_type _wr = ((_ord_t817.tag == Token_make_Colon().tag)); _wr; })) {
#line 1199 "src/parser.tr"
                            self->pos = (self->pos + 1LL);
                        }
#line 1200 "src/parser.tr"
                        arm_kind = 1LL;
                    }
                }
            } else if (1) {
                __auto_type _ = _t809;
#line 1203 "src/parser.tr"
                chan_e = Parser_parse_expr(self);
#line 1204 "src/parser.tr"
                if (({ __auto_type _ord_t818 = (Parser_peek(self)); __auto_type _wr = ((_ord_t818.tag == Token_make_Colon().tag)); _wr; })) {
#line 1204 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                }
#line 1205 "src/parser.tr"
                arm_kind = 1LL;
            }
#line 1206 "src/parser.tr"
            Block* arm_body = Parser_parse_block(self);
#line 1207 "src/parser.tr"
            /* unsafe block */
#line 1208 "src/parser.tr"
            ChanSelectArm** arm_p = ((ChanSelectArm**)_tr_c_calloc((size_t)(1LL), sizeof(ChanSelectArm*)));
#line 1209 "src/parser.tr"
            if ((arm_kind == 0LL)) {
#line 1210 "src/parser.tr"
                (*arm_p = ChanSelectArm_init_recv(chan_e, var_nm, arm_body));
            } else if ((arm_kind == 1LL)) {
#line 1212 "src/parser.tr"
                (*arm_p = ChanSelectArm_init_send(chan_e, (Expr*)(0LL), arm_body));
            } else if ((arm_kind == 2LL)) {
#line 1214 "src/parser.tr"
                (*arm_p = ChanSelectArm_init_timeout(timeout_e, arm_body));
            } else {
#line 1216 "src/parser.tr"
                (*arm_p = ChanSelectArm_init_default(arm_body));
            }
#line 1217 "src/parser.tr"
            List_ptr_append(cases, arm_p);
            _tr_str_release(var_nm);
        } else if ((_t808.tag == Token_Dedent || _t808.tag == Token_Eof)) {
#line 1219 "src/parser.tr"
            going = false;
        } else if (_t808.tag == Token_Newline) {
#line 1221 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t808;
#line 1223 "src/parser.tr"
            going = false;
        }
    }
#line 1224 "src/parser.tr"
    if (({ __auto_type _ord_t819 = (Parser_peek(self)); __auto_type _wr = ((_ord_t819.tag == Token_make_Dedent().tag)); _wr; })) {
#line 1224 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 1225 "src/parser.tr"
    return box_stmt(Stmt_ctor_SChanSelect(cases));
}

__attribute__((hot)) Stmt* Parser_parse_gpu_stmt(Parser* self) {
#line 1228 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1229 "src/parser.tr"
    __auto_type _t820 = Parser_peek(self);
    if (_t820.tag == Token_Colon) {
#line 1231 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t820;
#line 1233 "src/parser.tr"
        /* pass */
    }
#line 1234 "src/parser.tr"
    __auto_type body = Parser_parse_block(self);
#line 1235 "src/parser.tr"
    Stmt* _trret26 = box_stmt(Stmt_ctor_SGpuBlock(body));
    return _trret26;
}

__attribute__((hot)) Stmt* Parser_parse_let_stmt(Parser* self, bool is_mut) {
#line 1238 "src/parser.tr"
    if (is_mut) {
#line 1239 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 1241 "src/parser.tr"
    if (({ __auto_type _ord_t821 = (Parser_peek(self)); __auto_type _wr = ((_ord_t821.tag == Token_make_LParen().tag)); _wr; })) {
#line 1242 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1243 "src/parser.tr"
        List_TrStr* pnames = (void*)List_TrStr_new();
#line 1244 "src/parser.tr"
        ({ TrStr _at_t822 = (Parser_consume_ident(self)); List_TrStr_append(pnames, _at_t822); _tr_str_release(_at_t822); });
#line 1245 "src/parser.tr"
        while (({ __auto_type _ord_t823 = (Parser_peek(self)); __auto_type _wr = ((_ord_t823.tag == Token_make_Comma().tag)); _wr; })) {
#line 1246 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1247 "src/parser.tr"
            if (({ __auto_type _ord_t824 = (Parser_peek(self)); __auto_type _wr = ((_ord_t824.tag == Token_make_RParen().tag)); _wr; })) {
#line 1247 "src/parser.tr"
                break;
            }
#line 1248 "src/parser.tr"
            ({ TrStr _at_t825 = (Parser_consume_ident(self)); List_TrStr_append(pnames, _at_t825); _tr_str_release(_at_t825); });
        }
#line 1249 "src/parser.tr"
        if (({ __auto_type _ord_t826 = (Parser_peek(self)); __auto_type _wr = ((_ord_t826.tag == Token_make_RParen().tag)); _wr; })) {
#line 1249 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1250 "src/parser.tr"
        if (({ __auto_type _ord_t827 = (Parser_peek(self)); __auto_type _wr = ((_ord_t827.tag == Token_make_Eq().tag)); _wr; })) {
#line 1250 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1251 "src/parser.tr"
        Expr* pval = Parser_parse_expr(self);
#line 1252 "src/parser.tr"
        Parser_expect_newline(self);
#line 1253 "src/parser.tr"
        return box_stmt(Stmt_ctor_SMultiLet(pnames, is_mut, pval));
    }
#line 1254 "src/parser.tr"
    TrStr name = Parser_consume_ident(self);
#line 1256 "src/parser.tr"
    if (({ __auto_type _ord_t828 = (Parser_peek(self)); __auto_type _wr = ((_ord_t828.tag == Token_make_Comma().tag)); _wr; })) {
#line 1257 "src/parser.tr"
        List_TrStr* names = (void*)List_TrStr_new();
#line 1258 "src/parser.tr"
        List_TrStr_append(names, name);
#line 1259 "src/parser.tr"
        while (({ __auto_type _ord_t829 = (Parser_peek(self)); __auto_type _wr = ((_ord_t829.tag == Token_make_Comma().tag)); _wr; })) {
#line 1260 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1261 "src/parser.tr"
            ({ TrStr _at_t830 = (Parser_consume_ident(self)); List_TrStr_append(names, _at_t830); _tr_str_release(_at_t830); });
        }
#line 1262 "src/parser.tr"
        __auto_type _t831 = Parser_peek(self);
        if (_t831.tag == Token_Eq) {
#line 1264 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t831;
#line 1266 "src/parser.tr"
            /* pass */
        }
#line 1267 "src/parser.tr"
        Expr* val_ptr = Parser_parse_expr(self);
#line 1268 "src/parser.tr"
        Parser_expect_newline(self);
#line 1269 "src/parser.tr"
        Stmt* _trret27 = box_stmt(Stmt_ctor_SMultiLet(names, is_mut, val_ptr));
        _tr_str_release(name);
        return _trret27;
    }
#line 1270 "src/parser.tr"
    AstType** ty_ptr = (AstType**)(0LL);
#line 1271 "src/parser.tr"
    __auto_type _t832 = Parser_peek(self);
    if (_t832.tag == Token_Colon) {
#line 1273 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1274 "src/parser.tr"
        __auto_type ty = Parser_parse_type(self);
#line 1275 "src/parser.tr"
        ty_ptr = box_asttype(ty);
    } else if (1) {
        __auto_type _ = _t832;
#line 1277 "src/parser.tr"
        /* pass */
    }
#line 1278 "src/parser.tr"
    Expr* val_ptr = (Expr*)(0LL);
#line 1279 "src/parser.tr"
    __auto_type _t833 = Parser_peek(self);
    if (_t833.tag == Token_Eq) {
#line 1281 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1282 "src/parser.tr"
        val_ptr = Parser_parse_expr(self);
    } else if (1) {
        __auto_type _ = _t833;
#line 1284 "src/parser.tr"
        /* pass */
    }
#line 1285 "src/parser.tr"
    if (((((unsigned long long)(ty_ptr)) == ((unsigned long long)(0LL))) && (((unsigned long long)(val_ptr)) == ((unsigned long long)(0LL))))) {
#line 1286 "src/parser.tr"
        ({ TrStr _at_t834 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("variable '", 10LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' has neither a type nor an initial value", 41LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t835 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("write 'mut ", 11LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": Type' or 'mut ", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" = value'.", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_prev(self, _at_t834, _at_t835); _tr_str_release(_at_t834); _tr_str_release(_at_t835); });
    }
#line 1287 "src/parser.tr"
    Parser_expect_newline(self);
#line 1288 "src/parser.tr"
    Stmt* _trret28 = box_stmt(Stmt_ctor_SLet(name, Ownership_make_Own(), is_mut, false, false, ty_ptr, val_ptr));
    _tr_str_release(name);
    return _trret28;
}

__attribute__((hot)) Stmt* Parser_parse_shared_let_stmt(Parser* self) {
#line 1291 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1292 "src/parser.tr"
    TrStr name = Parser_consume_ident(self);
#line 1293 "src/parser.tr"
    AstType** ty_ptr = (AstType**)(0LL);
#line 1294 "src/parser.tr"
    __auto_type _t836 = Parser_peek(self);
    if (_t836.tag == Token_Colon) {
#line 1296 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1297 "src/parser.tr"
        __auto_type ty = Parser_parse_type(self);
#line 1298 "src/parser.tr"
        ty_ptr = box_asttype(ty);
    } else if (1) {
        __auto_type _ = _t836;
#line 1300 "src/parser.tr"
        /* pass */
    }
#line 1301 "src/parser.tr"
    Expr* val_ptr = (Expr*)(0LL);
#line 1302 "src/parser.tr"
    __auto_type _t837 = Parser_peek(self);
    if (_t837.tag == Token_Eq) {
#line 1304 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1305 "src/parser.tr"
        val_ptr = Parser_parse_expr(self);
    } else if (1) {
        __auto_type _ = _t837;
#line 1307 "src/parser.tr"
        /* pass */
    }
#line 1308 "src/parser.tr"
    Parser_expect_newline(self);
#line 1309 "src/parser.tr"
    Stmt* _trret29 = box_stmt(Stmt_ctor_SLet(name, Ownership_make_Shared(), true, false, true, ty_ptr, val_ptr));
    _tr_str_release(name);
    return _trret29;
}

__attribute__((hot)) Stmt* Parser_parse_const_let_stmt(Parser* self) {
#line 1312 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1313 "src/parser.tr"
    TrStr name = Parser_consume_ident(self);
#line 1314 "src/parser.tr"
    AstType** ty_ptr = (AstType**)(0LL);
#line 1315 "src/parser.tr"
    __auto_type _t838 = Parser_peek(self);
    if (_t838.tag == Token_Colon) {
#line 1317 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1318 "src/parser.tr"
        __auto_type ty = Parser_parse_type(self);
#line 1319 "src/parser.tr"
        ty_ptr = box_asttype(ty);
    } else if (1) {
        __auto_type _ = _t838;
#line 1321 "src/parser.tr"
        /* pass */
    }
#line 1322 "src/parser.tr"
    Expr* val_ptr = (Expr*)(0LL);
#line 1323 "src/parser.tr"
    __auto_type _t839 = Parser_peek(self);
    if (_t839.tag == Token_Eq) {
#line 1325 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1326 "src/parser.tr"
        val_ptr = Parser_parse_expr(self);
    } else if (1) {
        __auto_type _ = _t839;
#line 1328 "src/parser.tr"
        /* pass */
    }
#line 1329 "src/parser.tr"
    Parser_expect_newline(self);
#line 1330 "src/parser.tr"
    Stmt* _trret30 = box_stmt(Stmt_ctor_SLet(name, Ownership_make_Own(), false, true, false, ty_ptr, val_ptr));
    _tr_str_release(name);
    return _trret30;
}

__attribute__((hot)) void Parser_require_colon_after_cond(Parser* self, TrStr kw) {
#line 1334 "src/parser.tr"
    long long _cc_ln = Parser_cur_line(self);
#line 1335 "src/parser.tr"
    if (((self->pos > 0LL) && ((self->pos - 1LL) < self->lines->len))) {
#line 1335 "src/parser.tr"
        _cc_ln = List_i64_get(self->lines, (self->pos - 1LL));
    }
#line 1336 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1337 "src/parser.tr"
    __auto_type _t840 = Parser_peek(self);
    if (_t840.tag == Token_Colon) {
#line 1339 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t840;
#line 1341 "src/parser.tr"
        ({ TrStr _at_t841 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("expected ':' after the condition of '", 37LL)), (kw))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t842 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("write '", 7LL)), (kw))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" condition:' followed by an indented block.", 43LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_at(self, _cc_ln, 0LL, _at_t841, _at_t842); _tr_str_release(_at_t841); _tr_str_release(_at_t842); });
    }
}

__attribute__((hot)) Stmt* Parser_parse_if_stmt(Parser* self) {
#line 1344 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1345 "src/parser.tr"
    __auto_type cond = Parser_parse_expr(self);
#line 1346 "src/parser.tr"
    Parser_require_colon_after_cond(self, _tr_str_lit_len("if", 2LL));
#line 1347 "src/parser.tr"
    __auto_type then_b = Parser_parse_block(self);
#line 1348 "src/parser.tr"
    List_ptr* elifs = (void*)List_ptr_new();
#line 1349 "src/parser.tr"
    Block* else_b = Block_init();
#line 1350 "src/parser.tr"
    bool going = true;
#line 1351 "src/parser.tr"
    while (going) {
#line 1352 "src/parser.tr"
        going = false;
#line 1353 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1354 "src/parser.tr"
        __auto_type _t843 = Parser_peek(self);
        if (_t843.tag == Token_KwElif) {
#line 1356 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1357 "src/parser.tr"
            __auto_type ec = Parser_parse_expr(self);
#line 1358 "src/parser.tr"
            Parser_require_colon_after_cond(self, _tr_str_lit_len("elif", 4LL));
#line 1359 "src/parser.tr"
            __auto_type eb = Parser_parse_block(self);
#line 1360 "src/parser.tr"
            /* unsafe block */
#line 1361 "src/parser.tr"
            Block** eb_ptr = ((Block**)_tr_c_calloc((size_t)(1LL), sizeof(Block*)));
#line 1362 "src/parser.tr"
            (*eb_ptr = eb);
#line 1363 "src/parser.tr"
            List_ptr_append(elifs, ElifClause_init(ec, eb_ptr));
#line 1364 "src/parser.tr"
            going = true;
        } else if (_t843.tag == Token_KwElse) {
#line 1366 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1367 "src/parser.tr"
            Parser_skip_newlines(self);
#line 1368 "src/parser.tr"
            __auto_type _t844 = Parser_peek(self);
            if (_t844.tag == Token_Colon) {
#line 1370 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t844;
#line 1372 "src/parser.tr"
                /* pass */
            }
#line 1373 "src/parser.tr"
            else_b = Parser_parse_block(self);
        } else if (1) {
            __auto_type _ = _t843;
#line 1375 "src/parser.tr"
            /* pass */
        }
    }
#line 1376 "src/parser.tr"
    Stmt* _trret31 = box_stmt(Stmt_ctor_SIf(cond, then_b, elifs, else_b));
    return _trret31;
}

__attribute__((hot)) Stmt* Parser_parse_while_stmt(Parser* self) {
#line 1379 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1380 "src/parser.tr"
    __auto_type cond = Parser_parse_expr(self);
#line 1381 "src/parser.tr"
    Parser_require_colon_after_cond(self, _tr_str_lit_len("while", 5LL));
#line 1382 "src/parser.tr"
    __auto_type body = Parser_parse_block(self);
#line 1383 "src/parser.tr"
    Stmt* _trret32 = box_stmt(Stmt_ctor_SWhile(cond, body, (void*)List_ptr_new()));
    return _trret32;
}

__attribute__((hot)) Stmt* Parser_parse_loop_stmt(Parser* self) {
#line 1387 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1388 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1389 "src/parser.tr"
    if (({ __auto_type _ord_t845 = (Parser_peek(self)); __auto_type _wr = ((_ord_t845.tag == Token_make_Colon().tag)); _wr; })) {
#line 1389 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 1390 "src/parser.tr"
    Block* body = Parser_parse_block(self);
#line 1391 "src/parser.tr"
    Stmt* _trret33 = ({ __auto_type _ord_t846 = (box_expr(Expr_ctor_ELitBool(true))); __auto_type _ord_t847 = ((void*)List_ptr_new()); __auto_type _wr = (box_stmt(Stmt_ctor_SWhile(_ord_t846, body, _ord_t847))); _wr; });
    return _trret33;
}

__attribute__((hot)) Stmt* Parser_parse_for_stmt(Parser* self) {
#line 1394 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1397 "src/parser.tr"
    bool for_is_ref = false;
#line 1398 "src/parser.tr"
    if (({ __auto_type _ord_t848 = (Parser_peek(self)); __auto_type _wr = ((_ord_t848.tag == Token_make_KwMut().tag)); _wr; })) {
#line 1399 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1400 "src/parser.tr"
        TrStr _mr = Parser_consume_ident(self);
#line 1401 "src/parser.tr"
        for_is_ref = true;
    }
#line 1402 "src/parser.tr"
    TrStr var = Parser_consume_ident(self);
#line 1403 "src/parser.tr"
    if (((!for_is_ref) && _tr_str_eqv((var), (_tr_str_lit_len("ref", 3LL))))) {
#line 1404 "src/parser.tr"
        __auto_type _t849 = Parser_peek(self);
        if (_t849.tag == Token_KwIn) {
            /* pass */
        } else if (_t849.tag == Token_Comma) {
            /* pass */
        } else if (1) {
            __auto_type _ = _t849;
#line 1408 "src/parser.tr"
            for_is_ref = true;
#line 1409 "src/parser.tr"
            TrStr _strtmp_t850 = Parser_consume_ident(self);
            _tr_str_release(var);
            var = _strtmp_t850;
        }
    }
#line 1411 "src/parser.tr"
    if (({ __auto_type _ord_t851 = (Parser_peek(self)); __auto_type _wr = ((_ord_t851.tag == Token_make_Comma().tag)); _wr; })) {
#line 1412 "src/parser.tr"
        List_TrStr* unpack_vars = (void*)List_TrStr_new();
#line 1413 "src/parser.tr"
        List_TrStr_append(unpack_vars, var);
#line 1414 "src/parser.tr"
        while (({ __auto_type _ord_t852 = (Parser_peek(self)); __auto_type _wr = ((_ord_t852.tag == Token_make_Comma().tag)); _wr; })) {
#line 1415 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1416 "src/parser.tr"
            ({ TrStr _at_t853 = (Parser_consume_ident(self)); List_TrStr_append(unpack_vars, _at_t853); _tr_str_release(_at_t853); });
        }
#line 1417 "src/parser.tr"
        if (({ __auto_type _ord_t854 = (Parser_peek(self)); __auto_type _wr = ((_ord_t854.tag == Token_make_KwIn().tag)); _wr; })) {
#line 1417 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1418 "src/parser.tr"
        Expr* fu_iter = Parser_parse_expr(self);
#line 1419 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1420 "src/parser.tr"
        if (({ __auto_type _ord_t855 = (Parser_peek(self)); __auto_type _wr = ((_ord_t855.tag == Token_make_Colon().tag)); _wr; })) {
#line 1420 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1421 "src/parser.tr"
        Block* fu_body = Parser_parse_block(self);
#line 1422 "src/parser.tr"
        Stmt* _trret34 = box_stmt(Stmt_ctor_SForUnpack(unpack_vars, fu_iter, fu_body));
        _tr_str_release(var);
        return _trret34;
    }
#line 1423 "src/parser.tr"
    __auto_type _t856 = Parser_peek(self);
    if (_t856.tag == Token_KwIn) {
#line 1425 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t856;
#line 1427 "src/parser.tr"
        /* pass */
    }
#line 1428 "src/parser.tr"
    __auto_type iter_e = Parser_parse_expr(self);
#line 1429 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1430 "src/parser.tr"
    __auto_type _t857 = Parser_peek(self);
    if (_t857.tag == Token_Colon) {
#line 1432 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t857;
#line 1434 "src/parser.tr"
        /* pass */
    }
#line 1435 "src/parser.tr"
    __auto_type body = Parser_parse_block(self);
#line 1436 "src/parser.tr"
    Stmt* _trret35 = box_stmt(Stmt_ctor_SFor(var, iter_e, body, (void*)List_ptr_new(), for_is_ref));
    _tr_str_release(var);
    return _trret35;
}

__attribute__((hot)) Stmt* Parser_parse_match_stmt(Parser* self) {
#line 1439 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1440 "src/parser.tr"
    __auto_type subj = Parser_parse_expr(self);
#line 1441 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1442 "src/parser.tr"
    __auto_type _t858 = Parser_peek(self);
    if (_t858.tag == Token_Colon) {
#line 1444 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t858;
#line 1446 "src/parser.tr"
        /* pass */
    }
#line 1447 "src/parser.tr"
    List_ptr* arms = Parser_parse_match_arms(self);
#line 1448 "src/parser.tr"
    return box_stmt(Stmt_ctor_SMatch(subj, arms));
}

__attribute__((hot)) List_ptr* Parser_parse_match_arms(Parser* self) {
#line 1453 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1454 "src/parser.tr"
    __auto_type _t859 = Parser_peek(self);
    if (_t859.tag == Token_Indent) {
#line 1456 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t859;
#line 1458 "src/parser.tr"
        /* pass */
    }
#line 1459 "src/parser.tr"
    List_ptr* arms = (void*)List_ptr_new();
#line 1460 "src/parser.tr"
    bool going = true;
#line 1461 "src/parser.tr"
    while (going) {
#line 1462 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1463 "src/parser.tr"
        __auto_type _t860 = Parser_peek(self);
        if ((_t860.tag == Token_Dedent || _t860.tag == Token_Eof || _t860.tag == Token_RParen || _t860.tag == Token_RBracket || _t860.tag == Token_RBrace)) {
#line 1468 "src/parser.tr"
            going = false;
        } else if (1) {
            __auto_type _ = _t860;
#line 1470 "src/parser.tr"
            /* pass */
        }
#line 1471 "src/parser.tr"
        if (going) {
#line 1472 "src/parser.tr"
            Pattern pat = Parser_parse_pattern(self);
#line 1473 "src/parser.tr"
            if (({ __auto_type _ord_t861 = (Parser_peek(self)); __auto_type _wr = ((_ord_t861.tag == Token_make_Pipe().tag)); _wr; })) {
#line 1474 "src/parser.tr"
                List_Pattern* or_pats = (void*)List_Pattern_new();
#line 1475 "src/parser.tr"
                List_Pattern_append(or_pats, pat);
#line 1476 "src/parser.tr"
                while (({ __auto_type _ord_t862 = (Parser_peek(self)); __auto_type _wr = ((_ord_t862.tag == Token_make_Pipe().tag)); _wr; })) {
#line 1477 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 1478 "src/parser.tr"
                    List_Pattern_append(or_pats, Parser_parse_pattern(self));
                }
#line 1479 "src/parser.tr"
                pat = Pattern_ctor_POr(or_pats);
            }
#line 1481 "src/parser.tr"
            Expr* guard_expr = (Expr*)(0LL);
#line 1482 "src/parser.tr"
            if (({ __auto_type _ord_t863 = (Parser_peek(self)); __auto_type _wr = ((_ord_t863.tag == Token_make_KwIf().tag)); _wr; })) {
#line 1483 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1484 "src/parser.tr"
                guard_expr = Parser_parse_expr(self);
            }
#line 1485 "src/parser.tr"
            __auto_type _t864 = Parser_peek(self);
            if (_t864.tag == Token_Colon) {
#line 1487 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t864;
#line 1489 "src/parser.tr"
                /* pass */
            }
#line 1490 "src/parser.tr"
            Block* arm_block = Block_init();
#line 1491 "src/parser.tr"
            bool is_block_arm = false;
#line 1492 "src/parser.tr"
            __auto_type _t865 = Parser_peek(self);
            if ((_t865.tag == Token_Newline || _t865.tag == Token_Indent)) {
#line 1494 "src/parser.tr"
                arm_block = Parser_parse_block(self);
#line 1495 "src/parser.tr"
                is_block_arm = true;
            } else if (1) {
                __auto_type _ = _t865;
#line 1497 "src/parser.tr"
                /* pass */
            }
#line 1498 "src/parser.tr"
            if ((!is_block_arm)) {
#line 1499 "src/parser.tr"
                Block_push(arm_block, Parser_parse_stmt(self));
            }
#line 1500 "src/parser.tr"
            Block** ab_ptr = (Block**)(0LL);
#line 1501 "src/parser.tr"
            /* unsafe block */
#line 1502 "src/parser.tr"
            ab_ptr = ((Block**)_tr_c_calloc((size_t)(1LL), sizeof(Block*)));
#line 1503 "src/parser.tr"
            (*ab_ptr = arm_block);
#line 1504 "src/parser.tr"
            MatchArm* new_arm = MatchArm_init(pat, ab_ptr);
#line 1505 "src/parser.tr"
            new_arm->guard = guard_expr;
#line 1506 "src/parser.tr"
            List_ptr_append(arms, _tr_obj_retain(new_arm));
        }
    }
#line 1507 "src/parser.tr"
    __auto_type _t866 = Parser_peek(self);
    if (_t866.tag == Token_Dedent) {
#line 1509 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t866;
#line 1511 "src/parser.tr"
        /* pass */
    }
#line 1512 "src/parser.tr"
    return arms;
}

__attribute__((hot)) Pattern Parser_parse_pattern(Parser* self) {
#line 1515 "src/parser.tr"
    __auto_type _t867 = Parser_peek(self);
    if (_t867.tag == Token_KwCase) {
#line 1517 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t867;
#line 1519 "src/parser.tr"
        /* pass */
    }
#line 1520 "src/parser.tr"
    __auto_type _t868 = Parser_peek(self);
    if (_t868.tag == Token_Ident) {
        __auto_type type_name = _t868.data.Ident.name;
#line 1522 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1523 "src/parser.tr"
        __auto_type _t869 = Parser_peek(self);
        if (_t869.tag == Token_Dot) {
#line 1525 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1526 "src/parser.tr"
            TrStr variant = Parser_consume_ident(self);
#line 1527 "src/parser.tr"
            __auto_type _t870 = Parser_peek(self);
            if (_t870.tag == Token_LParen) {
#line 1529 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1530 "src/parser.tr"
                List_TrStr* fields = (void*)List_TrStr_new();
#line 1531 "src/parser.tr"
                List_Pattern* subs = (void*)List_Pattern_new();
#line 1532 "src/parser.tr"
                bool nested = false;
#line 1533 "src/parser.tr"
                while ((({ __auto_type _ord_t871 = (Parser_peek(self)); __auto_type _wr = ((_ord_t871.tag != Token_make_RParen().tag)); _wr; }) && ({ __auto_type _ord_t872 = (Parser_peek(self)); __auto_type _wr = ((_ord_t872.tag != Token_make_Eof().tag)); _wr; }))) {
#line 1534 "src/parser.tr"
                    long long sp_start = self->pos;
#line 1535 "src/parser.tr"
                    Pattern sp = Parser_parse_sub_pattern(self);
#line 1536 "src/parser.tr"
                    if ((self->pos == sp_start)) {
#line 1537 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    } else {
#line 1539 "src/parser.tr"
                        __auto_type _t873 = sp;
                        if (_t873.tag == Pattern_PBind) {
                            __auto_type fname = _t873.data.PBind.name;
                            List_TrStr_append(fields, fname);
                        } else if (1) {
                            __auto_type _ = _t873;
#line 1542 "src/parser.tr"
                            nested = true;
#line 1543 "src/parser.tr"
                            List_TrStr_append(fields, _tr_str_lit_len("_", 1LL));
                        }
#line 1544 "src/parser.tr"
                        List_Pattern_append(subs, sp);
                    }
#line 1545 "src/parser.tr"
                    if (({ __auto_type _ord_t874 = (Parser_peek(self)); __auto_type _wr = ((_ord_t874.tag == Token_make_Comma().tag)); _wr; })) {
#line 1546 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    }
                }
#line 1547 "src/parser.tr"
                if (({ __auto_type _ord_t875 = (Parser_peek(self)); __auto_type _wr = ((_ord_t875.tag == Token_make_RParen().tag)); _wr; })) {
#line 1548 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                }
#line 1549 "src/parser.tr"
                if (nested) {
#line 1550 "src/parser.tr"
                    List_TrStr_free(fields);
                    return Pattern_ctor_PVariantNested(type_name, variant, subs);
                }
#line 1551 "src/parser.tr"
                if ((fields->len == 1LL)) {
#line 1552 "src/parser.tr"
                    return ({ TrStr _at_t876 = (List_TrStr_get(fields, 0LL)); __auto_type _wr = (Pattern_ctor_PVariantBind(type_name, variant, _at_t876)); _tr_str_release(_at_t876); _wr; });
                }
#line 1553 "src/parser.tr"
                return Pattern_ctor_PVariantBindMany(type_name, variant, fields);
            } else if (1) {
                __auto_type _ = _t870;
#line 1555 "src/parser.tr"
                /* pass */
            }
#line 1556 "src/parser.tr"
            return Pattern_ctor_PVariant(type_name, variant);
        } else if (1) {
            __auto_type _ = _t869;
#line 1558 "src/parser.tr"
            /* pass */
        }
#line 1559 "src/parser.tr"
        return Pattern_ctor_PBind(type_name);
    } else if (_t868.tag == Token_IntLit) {
        __auto_type v = _t868.data.IntLit.val;
#line 1561 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1562 "src/parser.tr"
        return Pattern_ctor_PLitInt(v);
    } else if (_t868.tag == Token_KwTrue) {
#line 1564 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1565 "src/parser.tr"
        return Pattern_ctor_PLitBool(true);
    } else if (_t868.tag == Token_KwFalse) {
#line 1567 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1568 "src/parser.tr"
        return Pattern_ctor_PLitBool(false);
    } else if (_t868.tag == Token_StrLit) {
        __auto_type s = _t868.data.StrLit.val;
__auto_type blen = _t868.data.StrLit.blen;
#line 1570 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1571 "src/parser.tr"
        return Pattern_ctor_PLitStr(s, blen);
    } else if (1) {
        __auto_type _ = _t868;
#line 1573 "src/parser.tr"
        /* pass */
    }
#line 1574 "src/parser.tr"
    return Pattern_make_PWild();
}

__attribute__((hot)) Pattern Parser_parse_sub_pattern(Parser* self) {
#line 1580 "src/parser.tr"
    __auto_type _t877 = Parser_peek(self);
    if (_t877.tag == Token_Ident) {
        __auto_type _ = _t877.data.Ident.name;
#line 1582 "src/parser.tr"
        if ((((self->pos + 1LL) < self->tokens->len) && ({ __auto_type _ord_t878 = (List_Token_get(self->tokens, (self->pos + 1LL))); __auto_type _wr = ((_ord_t878.tag == Token_make_Dot().tag)); _wr; }))) {
#line 1583 "src/parser.tr"
            return Parser_parse_pattern(self);
        }
#line 1584 "src/parser.tr"
        TrStr nm = Parser_consume_ident(self);
#line 1585 "src/parser.tr"
        return Pattern_ctor_PBind(nm);
    } else if (_t877.tag == Token_Minus) {
#line 1587 "src/parser.tr"
        if (((self->pos + 1LL) < self->tokens->len)) {
#line 1588 "src/parser.tr"
            __auto_type _t879 = List_Token_get(self->tokens, (self->pos + 1LL));
            if (_t879.tag == Token_IntLit) {
                __auto_type nv = _t879.data.IntLit.val;
#line 1590 "src/parser.tr"
                self->pos = (self->pos + 2LL);
#line 1591 "src/parser.tr"
                return Pattern_ctor_PLitInt((0LL - nv));
            } else if (1) {
                __auto_type _ = _t879;
                /* pass */
            }
        }
#line 1593 "src/parser.tr"
        return Pattern_make_PWild();
    } else if (_t877.tag == Token_IntLit) {
        __auto_type _ = _t877.data.IntLit.val;
        return Parser_parse_pattern(self);
    } else if (_t877.tag == Token_StrLit) {
        return Parser_parse_pattern(self);
    } else if (_t877.tag == Token_KwTrue) {
        return Parser_parse_pattern(self);
    } else if (_t877.tag == Token_KwFalse) {
        return Parser_parse_pattern(self);
    } else if (1) {
        __auto_type _ = _t877;
        /* pass */
    }
#line 1599 "src/parser.tr"
    TrStr nm2 = Parser_consume_ident(self);
#line 1600 "src/parser.tr"
    if ((!_tr_str_eqv((nm2), (_tr_str_lit_len("", 0LL))))) {
#line 1600 "src/parser.tr"
        return Pattern_ctor_PBind(nm2);
    }
#line 1601 "src/parser.tr"
    _tr_str_release(nm2);
    return Pattern_make_PWild();
}

__attribute__((hot)) bool Parser__ast_simple(Parser* self, Expr* e) {
#line 1605 "src/parser.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 1605 "src/parser.tr"
        return true;
    }
#line 1606 "src/parser.tr"
    __auto_type _t880 = (*e);
    if (_t880.tag == Expr_EIdent) {
        __auto_type _ = _t880.data.EIdent.name;
        return true;
    } else if (_t880.tag == Expr_ELitInt) {
        __auto_type _ = _t880.data.ELitInt.val;
        return true;
    } else if (_t880.tag == Expr_ELitStr) {
        return true;
    } else if (_t880.tag == Expr_ELitBool) {
        __auto_type _ = _t880.data.ELitBool.val;
        return true;
    } else if (_t880.tag == Expr_EPropAccess) {
        __auto_type o = _t880.data.EPropAccess.obj;
        return Parser__ast_simple(self, o);
    } else if (_t880.tag == Expr_EIndex) {
        __auto_type o = _t880.data.EIndex.obj;
__auto_type i = _t880.data.EIndex._tr_v_index;
        return (Parser__ast_simple(self, o) && Parser__ast_simple(self, i));
    } else if (_t880.tag == Expr_EBinOp) {
        __auto_type a = _t880.data.EBinOp.left;
__auto_type b = _t880.data.EBinOp.right;
        return (Parser__ast_simple(self, a) && Parser__ast_simple(self, b));
    } else if (_t880.tag == Expr_EUnaryOp) {
        __auto_type a = _t880.data.EUnaryOp.expr;
        return Parser__ast_simple(self, a);
    } else if (1) {
        __auto_type _ = _t880;
        return false;
    }
}

__attribute__((hot)) Stmt* Parser_mk_aug(Parser* self, Expr* lhs, TrStr op, Expr* rhs) {
#line 1622 "src/parser.tr"
    Stmt* plain = box_stmt(Stmt_ctor_SAssign(lhs, box_expr(Expr_ctor_EBinOp(op, lhs, rhs))));
#line 1623 "src/parser.tr"
    List_ptr* stmts = (void*)List_ptr_new();
#line 1624 "src/parser.tr"
    __auto_type _t881 = (*lhs);
    if (_t881.tag == Expr_EIndex) {
        __auto_type o = _t881.data.EIndex.obj;
__auto_type i = _t881.data.EIndex._tr_v_index;
#line 1626 "src/parser.tr"
        if ((Parser__ast_simple(self, o) && Parser__ast_simple(self, i))) {
#line 1626 "src/parser.tr"
            List_ptr_free(stmts);
            return plain;
        }
#line 1627 "src/parser.tr"
        Expr* o2 = o;
#line 1628 "src/parser.tr"
        Expr* i2 = i;
#line 1629 "src/parser.tr"
        if ((!Parser__ast_simple(self, o))) {
#line 1630 "src/parser.tr"
            self->aug_ctr = (self->aug_ctr + 1LL);
#line 1631 "src/parser.tr"
            TrStr on = ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(self->aug_ctr)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("_aug", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
#line 1632 "src/parser.tr"
            ({ __auto_type _ord_t882 = (Ownership_make_Own()); __auto_type _ord_t883 = ((AstType**)(0LL)); List_ptr_append(stmts, box_stmt(Stmt_ctor_SLet(on, _ord_t882, true, false, false, _ord_t883, o))); });
#line 1633 "src/parser.tr"
            o2 = box_expr(Expr_ctor_EIdent(on));
            _tr_str_release(on);
        }
#line 1634 "src/parser.tr"
        if ((!Parser__ast_simple(self, i))) {
#line 1635 "src/parser.tr"
            self->aug_ctr = (self->aug_ctr + 1LL);
#line 1636 "src/parser.tr"
            TrStr inm = ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(self->aug_ctr)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("_aug", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
#line 1637 "src/parser.tr"
            ({ __auto_type _ord_t884 = (Ownership_make_Own()); __auto_type _ord_t885 = ((AstType**)(0LL)); List_ptr_append(stmts, box_stmt(Stmt_ctor_SLet(inm, _ord_t884, true, false, false, _ord_t885, i))); });
#line 1638 "src/parser.tr"
            i2 = box_expr(Expr_ctor_EIdent(inm));
            _tr_str_release(inm);
        }
#line 1639 "src/parser.tr"
        Expr* t_node = box_expr(Expr_ctor_EIndex(o2, i2));
#line 1640 "src/parser.tr"
        Expr* r_node = box_expr(Expr_ctor_EIndex(o2, i2));
#line 1641 "src/parser.tr"
        List_ptr_append(stmts, box_stmt(Stmt_ctor_SAssign(t_node, box_expr(Expr_ctor_EBinOp(op, r_node, rhs)))));
    } else if (_t881.tag == Expr_EPropAccess) {
        __auto_type o = _t881.data.EPropAccess.obj;
__auto_type f = _t881.data.EPropAccess.prop;
#line 1643 "src/parser.tr"
        if (Parser__ast_simple(self, o)) {
#line 1643 "src/parser.tr"
            Stmt* _trret36 = plain;
            List_ptr_free(stmts);
            return _trret36;
        }
#line 1644 "src/parser.tr"
        self->aug_ctr = (self->aug_ctr + 1LL);
#line 1645 "src/parser.tr"
        TrStr pn = ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(self->aug_ctr)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("_aug", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
#line 1646 "src/parser.tr"
        ({ __auto_type _ord_t886 = (Ownership_make_Own()); __auto_type _ord_t887 = ((AstType**)(0LL)); List_ptr_append(stmts, box_stmt(Stmt_ctor_SLet(pn, _ord_t886, true, false, false, _ord_t887, o))); });
#line 1647 "src/parser.tr"
        Expr* o3 = box_expr(Expr_ctor_EIdent(pn));
#line 1648 "src/parser.tr"
        Expr* t_node2 = box_expr(Expr_ctor_EPropAccess(o3, f));
#line 1649 "src/parser.tr"
        Expr* r_node2 = box_expr(Expr_ctor_EPropAccess(o3, f));
#line 1650 "src/parser.tr"
        List_ptr_append(stmts, box_stmt(Stmt_ctor_SAssign(t_node2, box_expr(Expr_ctor_EBinOp(op, r_node2, rhs)))));
        _tr_str_release(pn);
    } else if (1) {
        __auto_type _ = _t881;
        List_ptr_free(stmts);
        return plain;
    }
#line 1652 "src/parser.tr"
    Block* blk = Block_init();
#line 1653 "src/parser.tr"
    long long si = 0LL;
#line 1654 "src/parser.tr"
    while ((si < stmts->len)) {
#line 1655 "src/parser.tr"
        ({ __auto_type _ord_t888 = (((Stmt*)List_ptr_get(stmts, si))); List_ptr_append(blk->stmts, _ord_t888); });
#line 1656 "src/parser.tr"
        si = (si + 1LL);
    }
#line 1657 "src/parser.tr"
    Stmt* _trret37 = ({ __auto_type _ord_t889 = (box_expr(Expr_ctor_ELitBool(true))); __auto_type _ord_t890 = ((void*)List_ptr_new()); __auto_type _ord_t891 = (Block_init()); __auto_type _wr = (box_stmt(Stmt_ctor_SIf(_ord_t889, blk, _ord_t890, _ord_t891))); _wr; });
    List_ptr_free(stmts);
    return _trret37;
}

__attribute__((hot)) List_ptr* Parser_parse_comp_generators(Parser* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1661 "src/parser.tr"
    List_ptr* generators = (void*)List_ptr_new();
#line 1662 "src/parser.tr"
    while (({ __auto_type _ord_t892 = (Parser_peek(self)); __auto_type _wr = ((_ord_t892.tag == Token_make_KwFor().tag)); _wr; })) {
#line 1663 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1664 "src/parser.tr"
        TrStr target = Parser_consume_ident(self);
#line 1665 "src/parser.tr"
        __auto_type _t893 = Parser_peek(self);
        if (_t893.tag == Token_KwIn) {
#line 1667 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t893;
#line 1669 "src/parser.tr"
            /* pass */
        }
#line 1670 "src/parser.tr"
        Expr* iter = Parser_parse_or_expr(self);
#line 1671 "src/parser.tr"
        List_ptr* ifs = (void*)List_ptr_new();
#line 1672 "src/parser.tr"
        while (({ __auto_type _ord_t894 = (Parser_peek(self)); __auto_type _wr = ((_ord_t894.tag == Token_make_KwIf().tag)); _wr; })) {
#line 1673 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1674 "src/parser.tr"
            List_ptr_append(ifs, Parser_parse_or_expr(self));
        }
#line 1675 "src/parser.tr"
        Comprehension* c = Comprehension_init(target, iter);
#line 1676 "src/parser.tr"
        { void* _cfn_t896 = (void*)(((List_ptr*)_tr_coll_retain(ifs))); void* _cfo_t896 = (void*)(c->ifs); c->ifs = (List_ptr*)_cfn_t896; _tr_ar_coll(_cfo_t896, ({ static const _TrDropDesc _tdd_t895 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t895; })); }
#line 1677 "src/parser.tr"
        /* unsafe block */
#line 1678 "src/parser.tr"
        Comprehension** c_ptr = ((Comprehension**)_tr_c_calloc((size_t)(1LL), sizeof(Comprehension*)));
#line 1679 "src/parser.tr"
        (*c_ptr = c);
#line 1680 "src/parser.tr"
        List_ptr_append(generators, c_ptr);
        _tr_str_release(target);
        List_ptr_free(ifs);
    }
#line 1681 "src/parser.tr"
    return generators;
}

__attribute__((hot)) Expr* Parser_desugar_collection_comp(Parser* self, Expr* key, Expr* val, List_ptr* gens) {
#line 1686 "src/parser.tr"
    TrStr tmp = ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(self->pos)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("__comp", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
#line 1687 "src/parser.tr"
    Stmt* body_stmt = box_stmt(Stmt_make_SPass());
#line 1688 "src/parser.tr"
    Expr* empty = box_expr(Expr_ctor_ESet((void*)List_ptr_new()));
#line 1689 "src/parser.tr"
    if ((((unsigned long long)(val)) != ((unsigned long long)(0LL)))) {
#line 1690 "src/parser.tr"
        empty = ({ __auto_type _ord_t897 = ((void*)List_ptr_new()); __auto_type _ord_t898 = ((void*)List_ptr_new()); __auto_type _wr = (box_expr(Expr_ctor_EDict(_ord_t897, _ord_t898))); _wr; });
#line 1691 "src/parser.tr"
        body_stmt = box_stmt(Stmt_ctor_SAssign(box_expr(Expr_ctor_EIndex(box_expr(Expr_ctor_EIdent(tmp)), key)), val));
    } else {
#line 1693 "src/parser.tr"
        List_ptr* margs = (void*)List_ptr_new();
#line 1694 "src/parser.tr"
        List_ptr_append(margs, key);
#line 1695 "src/parser.tr"
        body_stmt = box_stmt(Stmt_ctor_SExpr(box_expr(Expr_ctor_EMethodCall(box_expr(Expr_ctor_EIdent(tmp)), _tr_str_lit_len("add", 3LL), margs))));
    }
#line 1696 "src/parser.tr"
    long long gi = (gens->len - 1LL);
#line 1697 "src/parser.tr"
    while ((gi >= 0LL)) {
#line 1698 "src/parser.tr"
        Comprehension* g = (*((Comprehension**)List_ptr_get(gens, gi)));
#line 1699 "src/parser.tr"
        Block* inner = Block_init();
#line 1700 "src/parser.tr"
        Block_push(inner, body_stmt);
#line 1701 "src/parser.tr"
        Stmt* cur = box_stmt(Stmt_make_SPass());
#line 1702 "src/parser.tr"
        long long ci = (g->ifs->len - 1LL);
#line 1703 "src/parser.tr"
        Block* guarded = inner;
#line 1704 "src/parser.tr"
        while ((ci >= 0LL)) {
#line 1705 "src/parser.tr"
            Block* outer = Block_init();
#line 1706 "src/parser.tr"
            ({ __auto_type _ord_t899 = (((Expr*)List_ptr_get(g->ifs, ci))); __auto_type _ord_t900 = ((void*)List_ptr_new()); __auto_type _ord_t901 = (Block_init()); Block_push(outer, box_stmt(Stmt_ctor_SIf(_ord_t899, guarded, _ord_t900, _ord_t901))); });
#line 1707 "src/parser.tr"
            guarded = outer;
#line 1708 "src/parser.tr"
            ci = (ci - 1LL);
        }
#line 1709 "src/parser.tr"
        cur = ({ __auto_type _ord_t902 = (g->target); __auto_type _ord_t903 = (g->iter); __auto_type _ord_t904 = ((void*)List_ptr_new()); __auto_type _wr = (box_stmt(Stmt_ctor_SFor(_ord_t902, _ord_t903, guarded, _ord_t904, false))); _wr; });
#line 1710 "src/parser.tr"
        body_stmt = cur;
#line 1711 "src/parser.tr"
        gi = (gi - 1LL);
    }
#line 1712 "src/parser.tr"
    Block* blk = Block_init();
#line 1713 "src/parser.tr"
    ({ __auto_type _ord_t905 = (Ownership_make_Own()); __auto_type _ord_t906 = ((AstType**)(0LL)); Block_push(blk, box_stmt(Stmt_ctor_SLet(tmp, _ord_t905, true, false, false, _ord_t906, empty))); });
#line 1714 "src/parser.tr"
    Block_push(blk, body_stmt);
#line 1715 "src/parser.tr"
    Block_push(blk, box_stmt(Stmt_ctor_SExpr(box_expr(Expr_ctor_EIdent(tmp)))));
#line 1716 "src/parser.tr"
    Expr* _trret38 = box_expr(Expr_ctor_EDo(blk));
    _tr_str_release(tmp);
    return _trret38;
}

__attribute__((hot)) Stmt* Parser_parse_assign_or_expr_stmt(Parser* self) {
#line 1719 "src/parser.tr"
    __auto_type lhs = Parser_parse_expr(self);
#line 1721 "src/parser.tr"
    if (({ __auto_type _ord_t907 = (Parser_peek(self)); __auto_type _wr = ((_ord_t907.tag == Token_make_Comma().tag)); _wr; })) {
#line 1722 "src/parser.tr"
        __auto_type _t908 = (*lhs);
        if (_t908.tag == Expr_EIdent) {
            __auto_type mn0 = _t908.data.EIdent.name;
#line 1724 "src/parser.tr"
            List_TrStr* mnames = (void*)List_TrStr_new();
#line 1725 "src/parser.tr"
            List_TrStr_append(mnames, mn0);
#line 1726 "src/parser.tr"
            while (({ __auto_type _ord_t909 = (Parser_peek(self)); __auto_type _wr = ((_ord_t909.tag == Token_make_Comma().tag)); _wr; })) {
#line 1727 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1728 "src/parser.tr"
                ({ TrStr _at_t910 = (Parser_consume_ident(self)); List_TrStr_append(mnames, _at_t910); _tr_str_release(_at_t910); });
            }
#line 1729 "src/parser.tr"
            if (({ __auto_type _ord_t911 = (Parser_peek(self)); __auto_type _wr = ((_ord_t911.tag == Token_make_Eq().tag)); _wr; })) {
#line 1730 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1731 "src/parser.tr"
                Expr* mrhs = Parser_parse_expr(self);
#line 1732 "src/parser.tr"
                if (({ __auto_type _ord_t912 = (Parser_peek(self)); __auto_type _wr = ((_ord_t912.tag == Token_make_Comma().tag)); _wr; })) {
#line 1733 "src/parser.tr"
                    List_ptr* mitems = (void*)List_ptr_new();
#line 1734 "src/parser.tr"
                    List_ptr_append(mitems, mrhs);
#line 1735 "src/parser.tr"
                    while (({ __auto_type _ord_t913 = (Parser_peek(self)); __auto_type _wr = ((_ord_t913.tag == Token_make_Comma().tag)); _wr; })) {
#line 1736 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
#line 1737 "src/parser.tr"
                        List_ptr_append(mitems, Parser_parse_expr(self));
                    }
#line 1738 "src/parser.tr"
                    mrhs = box_expr(Expr_ctor_ETuple(mitems));
                }
#line 1739 "src/parser.tr"
                Parser_expect_newline(self);
#line 1740 "src/parser.tr"
                Stmt* _trret39 = box_stmt(Stmt_ctor_SMultiLet(mnames, false, mrhs));
                return _trret39;
            }
        } else if (1) {
            __auto_type _ = _t908;
            /* pass */
        }
    }
#line 1742 "src/parser.tr"
    __auto_type _t914 = Parser_peek(self);
    if (_t914.tag == Token_Colon) {
#line 1745 "src/parser.tr"
        __auto_type _t915 = (*lhs);
        if (_t915.tag == Expr_EIdent) {
            __auto_type name = _t915.data.EIdent.name;
#line 1747 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1748 "src/parser.tr"
            AstType* ty = Parser_parse_type(self);
#line 1749 "src/parser.tr"
            Expr* val = (Expr*)(0LL);
#line 1750 "src/parser.tr"
            if (({ __auto_type _ord_t916 = (Parser_peek(self)); __auto_type _wr = ((_ord_t916.tag == Token_make_Eq().tag)); _wr; })) {
#line 1751 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1752 "src/parser.tr"
                val = Parser_parse_expr(self);
            }
#line 1753 "src/parser.tr"
            Parser_expect_newline(self);
#line 1754 "src/parser.tr"
            Stmt* _trret40 = ({ __auto_type _ord_t917 = (Ownership_make_Own()); __auto_type _ord_t918 = (box_asttype(ty)); __auto_type _wr = (box_stmt(Stmt_ctor_SLet(name, _ord_t917, false, false, false, _ord_t918, val))); _wr; });
            return _trret40;
        } else if (1) {
            __auto_type _ = _t915;
            /* pass */
        }
    } else if (_t914.tag == Token_Eq) {
#line 1757 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1758 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1759 "src/parser.tr"
        Parser_expect_newline(self);
#line 1760 "src/parser.tr"
        return box_stmt(Stmt_ctor_SAssign(lhs, rhs));
    } else if (_t914.tag == Token_PlusEq) {
#line 1762 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1763 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1764 "src/parser.tr"
        Parser_expect_newline(self);
#line 1765 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("+", 1LL), rhs);
    } else if (_t914.tag == Token_MinusEq) {
#line 1767 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1768 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1769 "src/parser.tr"
        Parser_expect_newline(self);
#line 1770 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("-", 1LL), rhs);
    } else if (_t914.tag == Token_StarEq) {
#line 1772 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1773 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1774 "src/parser.tr"
        Parser_expect_newline(self);
#line 1775 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("*", 1LL), rhs);
    } else if (_t914.tag == Token_SlashEq) {
#line 1777 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1778 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1779 "src/parser.tr"
        Parser_expect_newline(self);
#line 1780 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("/", 1LL), rhs);
    } else if (_t914.tag == Token_PercentEq) {
#line 1782 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1783 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1784 "src/parser.tr"
        Parser_expect_newline(self);
#line 1785 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("%", 1LL), rhs);
    } else if (_t914.tag == Token_FloorDivEq) {
#line 1787 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1788 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1789 "src/parser.tr"
        Parser_expect_newline(self);
#line 1790 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("//", 2LL), rhs);
    } else if (_t914.tag == Token_StarStarEq) {
#line 1792 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1793 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1794 "src/parser.tr"
        Parser_expect_newline(self);
#line 1795 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("**", 2LL), rhs);
    } else if (_t914.tag == Token_AmpEq) {
#line 1797 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1798 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1799 "src/parser.tr"
        Parser_expect_newline(self);
#line 1800 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("&", 1LL), rhs);
    } else if (_t914.tag == Token_PipeEq) {
#line 1802 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1803 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1804 "src/parser.tr"
        Parser_expect_newline(self);
#line 1805 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("|", 1LL), rhs);
    } else if (_t914.tag == Token_CaretEq) {
#line 1807 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1808 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1809 "src/parser.tr"
        Parser_expect_newline(self);
#line 1810 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("^", 1LL), rhs);
    } else if (_t914.tag == Token_LtLtEq) {
#line 1812 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1813 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1814 "src/parser.tr"
        Parser_expect_newline(self);
#line 1815 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("<<", 2LL), rhs);
    } else if (_t914.tag == Token_GtGtEq) {
#line 1817 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1818 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1819 "src/parser.tr"
        Parser_expect_newline(self);
#line 1820 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len(">>", 2LL), rhs);
    } else if (1) {
        __auto_type _ = _t914;
#line 1822 "src/parser.tr"
        /* pass */
    }
#line 1823 "src/parser.tr"
    Parser_expect_newline(self);
#line 1824 "src/parser.tr"
    return box_stmt(Stmt_ctor_SExpr(lhs));
}

__attribute__((hot)) Expr* Parser_parse_expr(Parser* self) {
#line 1830 "src/parser.tr"
    if (({ __auto_type _ord_t919 = (Parser_peek(self)); __auto_type _wr = ((_ord_t919.tag == Token_make_KwDo().tag)); _wr; })) {
#line 1831 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1832 "src/parser.tr"
        if (({ __auto_type _ord_t920 = (Parser_peek(self)); __auto_type _wr = ((_ord_t920.tag == Token_make_Colon().tag)); _wr; })) {
#line 1832 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1833 "src/parser.tr"
        Block* do_body = Parser_parse_block(self);
#line 1834 "src/parser.tr"
        Expr* _trret41 = box_expr(Expr_ctor_EDo(do_body));
        return _trret41;
    }
#line 1841 "src/parser.tr"
    if (({ __auto_type _ord_t921 = (Parser_peek(self)); __auto_type _wr = ((_ord_t921.tag == Token_make_KwIf().tag)); _wr; })) {
#line 1842 "src/parser.tr"
        return Parser_parse_if_expr(self);
    }
#line 1846 "src/parser.tr"
    if (({ __auto_type _ord_t922 = (Parser_peek(self)); __auto_type _wr = ((_ord_t922.tag == Token_make_KwMatch().tag)); _wr; })) {
#line 1847 "src/parser.tr"
        return Parser_parse_match_expr(self);
    }
#line 1851 "src/parser.tr"
    if (({ __auto_type _ord_t923 = (Parser_peek(self)); __auto_type _wr = ((_ord_t923.tag == Token_make_KwLoop().tag)); _wr; })) {
#line 1852 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1853 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1854 "src/parser.tr"
        if (({ __auto_type _ord_t924 = (Parser_peek(self)); __auto_type _wr = ((_ord_t924.tag == Token_make_Colon().tag)); _wr; })) {
#line 1854 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1855 "src/parser.tr"
        Block* loop_body = Parser_parse_block(self);
#line 1856 "src/parser.tr"
        Expr* _trret42 = box_expr(Expr_ctor_ELoop(loop_body));
        return _trret42;
    }
#line 1857 "src/parser.tr"
    if (({ __auto_type _ord_t925 = (Parser_peek(self)); __auto_type _wr = ((_ord_t925.tag == Token_make_KwWhile().tag)); _wr; })) {
#line 1858 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1859 "src/parser.tr"
        Expr* we_cond = Parser_parse_expr(self);
#line 1860 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1861 "src/parser.tr"
        if (({ __auto_type _ord_t926 = (Parser_peek(self)); __auto_type _wr = ((_ord_t926.tag == Token_make_Colon().tag)); _wr; })) {
#line 1861 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1862 "src/parser.tr"
        Block* we_body = Parser_parse_block(self);
#line 1863 "src/parser.tr"
        Block* we_else = Block_init();
#line 1864 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1865 "src/parser.tr"
        if (({ __auto_type _ord_t927 = (Parser_peek(self)); __auto_type _wr = ((_ord_t927.tag == Token_make_KwElse().tag)); _wr; })) {
#line 1866 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1867 "src/parser.tr"
            Parser_skip_newlines(self);
#line 1868 "src/parser.tr"
            if (({ __auto_type _ord_t928 = (Parser_peek(self)); __auto_type _wr = ((_ord_t928.tag == Token_make_Colon().tag)); _wr; })) {
#line 1868 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
#line 1869 "src/parser.tr"
            we_else = Parser_parse_block(self);
        }
#line 1870 "src/parser.tr"
        Expr* _trret43 = box_expr(Expr_ctor_EWhileExpr(we_cond, we_body, we_else));
        return _trret43;
    }
#line 1871 "src/parser.tr"
    return Parser_parse_ternary(self);
}

__attribute__((hot)) Expr* Parser_parse_match_expr(Parser* self) {
#line 1874 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1875 "src/parser.tr"
    Expr* subj = Parser_parse_expr(self);
#line 1876 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1877 "src/parser.tr"
    if (({ __auto_type _ord_t929 = (Parser_peek(self)); __auto_type _wr = ((_ord_t929.tag == Token_make_Colon().tag)); _wr; })) {
#line 1877 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else {
#line 1878 "src/parser.tr"
        Parser_emit_diag(self, _tr_str_lit_len("expected ':' after the subject of a match expression", 52LL), _tr_str_lit_len("write 'match value:' followed by an indented block of 'case' arms.", 66LL));
    }
#line 1879 "src/parser.tr"
    List_ptr* arms = Parser_parse_match_arms(self);
#line 1880 "src/parser.tr"
    return box_expr(Expr_ctor_EMatch(subj, arms));
}

__attribute__((hot)) Expr* Parser_parse_if_expr(Parser* self) {
#line 1887 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1888 "src/parser.tr"
    Expr* cond = Parser_parse_expr(self);
#line 1889 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1890 "src/parser.tr"
    if (({ __auto_type _ord_t930 = (Parser_peek(self)); __auto_type _wr = ((_ord_t930.tag == Token_make_Colon().tag)); _wr; })) {
#line 1890 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 1891 "src/parser.tr"
    Block* then_b = Parser_parse_block(self);
#line 1892 "src/parser.tr"
    Expr* then_e = box_expr(Expr_ctor_EDo(then_b));
#line 1893 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1894 "src/parser.tr"
    Expr* else_e = box_expr(Expr_ctor_EDo(Block_init()));
#line 1895 "src/parser.tr"
    __auto_type _t931 = Parser_peek(self);
    if (_t931.tag == Token_KwElif) {
#line 1897 "src/parser.tr"
        else_e = Parser_parse_if_expr(self);
    } else if (_t931.tag == Token_KwElse) {
#line 1899 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1900 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1901 "src/parser.tr"
        if (({ __auto_type _ord_t932 = (Parser_peek(self)); __auto_type _wr = ((_ord_t932.tag == Token_make_Colon().tag)); _wr; })) {
#line 1901 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1902 "src/parser.tr"
        Block* else_b = Parser_parse_block(self);
#line 1903 "src/parser.tr"
        else_e = box_expr(Expr_ctor_EDo(else_b));
    } else if (1) {
        __auto_type _ = _t931;
        /* pass */
    }
#line 1905 "src/parser.tr"
    Expr* _trret44 = box_expr(Expr_ctor_EIfElse(cond, then_e, else_e));
    return _trret44;
}

__attribute__((hot)) Expr* Parser_parse_ternary(Parser* self) {
#line 1908 "src/parser.tr"
    Expr* left = Parser_parse_or_expr(self);
#line 1909 "src/parser.tr"
    if (({ __auto_type _ord_t933 = (Parser_peek(self)); __auto_type _wr = ((_ord_t933.tag == Token_make_Newline().tag)); _wr; })) {
#line 1910 "src/parser.tr"
        return left;
    }
#line 1913 "src/parser.tr"
    __auto_type _t934 = (*left);
    if (_t934.tag == Expr_EClosure) {
#line 1915 "src/parser.tr"
        return left;
    } else if (1) {
        __auto_type _ = _t934;
        /* pass */
    }
#line 1917 "src/parser.tr"
    if (({ __auto_type _ord_t935 = (Parser_peek(self)); __auto_type _wr = ((_ord_t935.tag == Token_make_KwIf().tag)); _wr; })) {
#line 1918 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1919 "src/parser.tr"
        Expr* cond = Parser_parse_or_expr(self);
#line 1920 "src/parser.tr"
        if (({ __auto_type _ord_t936 = (Parser_peek(self)); __auto_type _wr = ((_ord_t936.tag == Token_make_KwElse().tag)); _wr; })) {
#line 1921 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1922 "src/parser.tr"
        Expr* else_e = Parser_parse_ternary(self);
#line 1923 "src/parser.tr"
        return box_expr(Expr_ctor_EIfElse(cond, left, else_e));
    }
#line 1924 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_or_expr(Parser* self) {
#line 1927 "src/parser.tr"
    Expr* left = Parser_parse_and_expr(self);
#line 1928 "src/parser.tr"
    while (({ __auto_type _ord_t937 = (Parser_peek(self)); __auto_type _wr = ((_ord_t937.tag == Token_make_KwOr().tag)); _wr; })) {
#line 1929 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1930 "src/parser.tr"
        Parser_skip_newlines_and_indent(self);
#line 1931 "src/parser.tr"
        __auto_type right = Parser_parse_and_expr(self);
#line 1932 "src/parser.tr"
        left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("or", 2LL), left, right));
    }
#line 1933 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_and_expr(Parser* self) {
#line 1936 "src/parser.tr"
    Expr* left = Parser_parse_not_expr(self);
#line 1937 "src/parser.tr"
    while (({ __auto_type _ord_t938 = (Parser_peek(self)); __auto_type _wr = ((_ord_t938.tag == Token_make_KwAnd().tag)); _wr; })) {
#line 1938 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1939 "src/parser.tr"
        Parser_skip_newlines_and_indent(self);
#line 1940 "src/parser.tr"
        __auto_type right = Parser_parse_not_expr(self);
#line 1941 "src/parser.tr"
        left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("and", 3LL), left, right));
    }
#line 1942 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_not_expr(Parser* self) {
#line 1945 "src/parser.tr"
    __auto_type _t939 = Parser_peek(self);
    if (_t939.tag == Token_KwNot) {
#line 1947 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1948 "src/parser.tr"
        return box_expr(Expr_ctor_EUnaryOp(_tr_str_lit_len("not", 3LL), Parser_parse_not_expr(self)));
    } else if (1) {
        __auto_type _ = _t939;
#line 1950 "src/parser.tr"
        /* pass */
    }
#line 1951 "src/parser.tr"
    return Parser_parse_comparison(self);
}

__attribute__((hot)) Expr* Parser_parse_comparison(Parser* self) {
#line 1954 "src/parser.tr"
    Expr* left = Parser_parse_bitor_expr(self);
#line 1956 "src/parser.tr"
    if (({ __auto_type _ord_t940 = (Parser_peek(self)); __auto_type _wr = ((_ord_t940.tag == Token_make_KwNot().tag)); _wr; })) {
#line 1957 "src/parser.tr"
        long long saved_pos = self->pos;
#line 1958 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1959 "src/parser.tr"
        if (({ __auto_type _ord_t941 = (Parser_peek(self)); __auto_type _wr = ((_ord_t941.tag == Token_make_KwIn().tag)); _wr; })) {
#line 1960 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1961 "src/parser.tr"
            return box_expr(Expr_ctor_EUnaryOp(_tr_str_lit_len("not", 3LL), box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("in", 2LL), left, Parser_parse_bitor_expr(self)))));
        }
#line 1962 "src/parser.tr"
        self->pos = saved_pos;
    }
#line 1965 "src/parser.tr"
    List_ptr* operands = (void*)List_ptr_new();
#line 1966 "src/parser.tr"
    List_ptr_append(operands, left);
#line 1967 "src/parser.tr"
    List_TrStr* ops = (void*)List_TrStr_new();
#line 1968 "src/parser.tr"
    while (true) {
#line 1969 "src/parser.tr"
        TrStr op = Parser__peek_cmp_op(self);
#line 1970 "src/parser.tr"
        if (_tr_str_eqv((op), (_tr_str_lit_len("", 0LL)))) {
#line 1970 "src/parser.tr"
            _tr_str_release(op);
            break;
        }
#line 1971 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1972 "src/parser.tr"
        List_TrStr_append(ops, op);
#line 1973 "src/parser.tr"
        List_ptr_append(operands, Parser_parse_bitor_expr(self));
#line 1974 "src/parser.tr"
        if ((_tr_str_eqv((op), (_tr_str_lit_len("is", 2LL))) || _tr_str_eqv((op), (_tr_str_lit_len("in", 2LL))))) {
#line 1974 "src/parser.tr"
            _tr_str_release(op);
            break;
        }
        _tr_str_release(op);
    }
#line 1975 "src/parser.tr"
    if ((ops->len == 0LL)) {
#line 1975 "src/parser.tr"
        Expr* _trret45 = left;
        List_TrStr_free(ops);
        List_ptr_free(operands);
        return _trret45;
    }
#line 1976 "src/parser.tr"
    Expr* result = ({ TrStr _ord_t942 = (List_TrStr_get(ops, 0LL)); __auto_type _ord_t943 = (((Expr*)List_ptr_get(operands, 0LL))); __auto_type _ord_t944 = (((Expr*)List_ptr_get(operands, 1LL))); __auto_type _wr = (box_expr(Expr_ctor_EBinOp(_ord_t942, _ord_t943, _ord_t944))); _tr_str_release(_ord_t942); _wr; });
#line 1977 "src/parser.tr"
    long long ci = 1LL;
#line 1978 "src/parser.tr"
    while ((ci < ops->len)) {
#line 1979 "src/parser.tr"
        Expr* cmp = ({ TrStr _ord_t945 = (List_TrStr_get(ops, ci)); __auto_type _ord_t946 = (((Expr*)List_ptr_get(operands, ci))); __auto_type _ord_t947 = (((Expr*)List_ptr_get(operands, (ci + 1LL)))); __auto_type _wr = (box_expr(Expr_ctor_EBinOp(_ord_t945, _ord_t946, _ord_t947))); _tr_str_release(_ord_t945); _wr; });
#line 1980 "src/parser.tr"
        result = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("and", 3LL), result, cmp));
#line 1981 "src/parser.tr"
        ci = (ci + 1LL);
    }
#line 1982 "src/parser.tr"
    Expr* _trret46 = result;
    List_TrStr_free(ops);
    List_ptr_free(operands);
    return _trret46;
}

__attribute__((hot)) TrStr Parser__peek_cmp_op(Parser* self) {
#line 1985 "src/parser.tr"
    __auto_type _t948 = Parser_peek(self);
    if (_t948.tag == Token_EqEq) {
        return _tr_str_lit_len("==", 2LL);
    } else if (_t948.tag == Token_NotEq) {
        return _tr_str_lit_len("!=", 2LL);
    } else if (_t948.tag == Token_Lt) {
        return _tr_str_lit_len("<", 1LL);
    } else if (_t948.tag == Token_Gt) {
        return _tr_str_lit_len(">", 1LL);
    } else if (_t948.tag == Token_LtEq) {
        return _tr_str_lit_len("<=", 2LL);
    } else if (_t948.tag == Token_GtEq) {
        return _tr_str_lit_len(">=", 2LL);
    } else if (_t948.tag == Token_KwIs) {
        return _tr_str_lit_len("is", 2LL);
    } else if (_t948.tag == Token_KwIn) {
        return _tr_str_lit_len("in", 2LL);
    } else if (1) {
        __auto_type _ = _t948;
        return _tr_str_lit_len("", 0LL);
    }
}

__attribute__((hot)) Expr* Parser_parse_bitor_expr(Parser* self) {
#line 1997 "src/parser.tr"
    Expr* left = Parser_parse_bitxor_expr(self);
#line 1998 "src/parser.tr"
    while (({ __auto_type _ord_t949 = (Parser_peek(self)); __auto_type _wr = ((_ord_t949.tag == Token_make_Pipe().tag)); _wr; })) {
#line 1999 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2000 "src/parser.tr"
        left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("|", 1LL), left, Parser_parse_bitxor_expr(self)));
    }
#line 2001 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_bitxor_expr(Parser* self) {
#line 2004 "src/parser.tr"
    Expr* left = Parser_parse_bitand_expr(self);
#line 2005 "src/parser.tr"
    while (({ __auto_type _ord_t950 = (Parser_peek(self)); __auto_type _wr = ((_ord_t950.tag == Token_make_Caret().tag)); _wr; })) {
#line 2006 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2007 "src/parser.tr"
        left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("^", 1LL), left, Parser_parse_bitand_expr(self)));
    }
#line 2008 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_bitand_expr(Parser* self) {
#line 2011 "src/parser.tr"
    Expr* left = Parser_parse_shift_expr(self);
#line 2012 "src/parser.tr"
    while (({ __auto_type _ord_t951 = (Parser_peek(self)); __auto_type _wr = ((_ord_t951.tag == Token_make_Amp().tag)); _wr; })) {
#line 2013 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2014 "src/parser.tr"
        left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("&", 1LL), left, Parser_parse_shift_expr(self)));
    }
#line 2015 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_shift_expr(Parser* self) {
#line 2018 "src/parser.tr"
    Expr* left = Parser_parse_additive(self);
#line 2019 "src/parser.tr"
    while (true) {
#line 2020 "src/parser.tr"
        __auto_type _t952 = Parser_peek(self);
        if (_t952.tag == Token_LtLt) {
#line 2022 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2023 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("<<", 2LL), left, Parser_parse_additive(self)));
        } else if (_t952.tag == Token_GtGt) {
#line 2025 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2026 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len(">>", 2LL), left, Parser_parse_additive(self)));
        } else if (1) {
            __auto_type _ = _t952;
            break;
        }
    }
#line 2028 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_additive(Parser* self) {
#line 2031 "src/parser.tr"
    Expr* left = Parser_parse_multiplicative(self);
#line 2032 "src/parser.tr"
    while (true) {
#line 2033 "src/parser.tr"
        __auto_type _t953 = Parser_peek(self);
        if (_t953.tag == Token_Plus) {
#line 2035 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2036 "src/parser.tr"
            Parser_skip_newlines_and_indent(self);
#line 2037 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("+", 1LL), left, Parser_parse_multiplicative(self)));
        } else if (_t953.tag == Token_Minus) {
#line 2039 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2040 "src/parser.tr"
            Parser_skip_newlines_and_indent(self);
#line 2041 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("-", 1LL), left, Parser_parse_multiplicative(self)));
        } else if (1) {
            __auto_type _ = _t953;
            break;
        }
    }
#line 2043 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_multiplicative(Parser* self) {
#line 2046 "src/parser.tr"
    Expr* left = Parser_parse_unary(self);
#line 2047 "src/parser.tr"
    while (true) {
#line 2048 "src/parser.tr"
        __auto_type _t954 = Parser_peek(self);
        if (_t954.tag == Token_Star) {
#line 2050 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2051 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("*", 1LL), left, Parser_parse_unary(self)));
        } else if (_t954.tag == Token_Slash) {
#line 2053 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2054 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("/", 1LL), left, Parser_parse_unary(self)));
        } else if (_t954.tag == Token_Percent) {
#line 2056 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2057 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("%", 1LL), left, Parser_parse_unary(self)));
        } else if (_t954.tag == Token_FloorDiv) {
#line 2059 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2060 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("//", 2LL), left, Parser_parse_unary(self)));
        } else if (1) {
            __auto_type _ = _t954;
            break;
        }
    }
#line 2062 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_power(Parser* self) {
#line 2065 "src/parser.tr"
    Expr* base = Parser_parse_postfix(self);
#line 2066 "src/parser.tr"
    if (({ __auto_type _ord_t955 = (Parser_peek(self)); __auto_type _wr = ((_ord_t955.tag == Token_make_StarStar().tag)); _wr; })) {
#line 2067 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2069 "src/parser.tr"
        Expr* exp = Parser_parse_unary(self);
#line 2070 "src/parser.tr"
        return box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("**", 2LL), base, exp));
    }
#line 2071 "src/parser.tr"
    return base;
}

__attribute__((hot)) Expr* Parser_parse_unary(Parser* self) {
#line 2074 "src/parser.tr"
    __auto_type _t956 = Parser_peek(self);
    if (_t956.tag == Token_Minus) {
#line 2076 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2077 "src/parser.tr"
        return box_expr(Expr_ctor_EUnaryOp(_tr_str_lit_len("-", 1LL), Parser_parse_unary(self)));
    } else if (_t956.tag == Token_Tilde) {
#line 2079 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2080 "src/parser.tr"
        return box_expr(Expr_ctor_EUnaryOp(_tr_str_lit_len("~", 1LL), Parser_parse_unary(self)));
    } else if (_t956.tag == Token_Amp) {
#line 2082 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2083 "src/parser.tr"
        return box_expr(Expr_ctor_EUnaryOp(_tr_str_lit_len("&", 1LL), Parser_parse_unary(self)));
    } else if (_t956.tag == Token_Star) {
#line 2085 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2086 "src/parser.tr"
        return box_expr(Expr_ctor_EUnaryOp(_tr_str_lit_len("*", 1LL), Parser_parse_unary(self)));
    } else if (1) {
        __auto_type _ = _t956;
#line 2088 "src/parser.tr"
        /* pass */
    }
#line 2089 "src/parser.tr"
    return Parser_parse_power(self);
}

__attribute__((hot)) Expr* Parser_parse_postfix(Parser* self) {
#line 2092 "src/parser.tr"
    Expr* e = Parser_parse_primary(self);
#line 2093 "src/parser.tr"
    while (true) {
#line 2094 "src/parser.tr"
        __auto_type _t957 = Parser_peek(self);
        if (_t957.tag == Token_Dot) {
#line 2096 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2097 "src/parser.tr"
            TrStr attr = Parser_consume_method_ident(self);
#line 2098 "src/parser.tr"
            if (_tr_str_eqv((attr), (_tr_str_lit_len("", 0LL)))) {
#line 2099 "src/parser.tr"
                Parser_emit_diag(self, _tr_str_lit_len("expected a field or method name after '.'", 41LL), _tr_str_lit_len("write the member name right after the dot, e.g. 'value.len' or 'value.method()'.", 80LL));
            }
#line 2100 "src/parser.tr"
            __auto_type _t958 = Parser_peek(self);
            if (_t958.tag == Token_LParen) {
#line 2102 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2103 "src/parser.tr"
                e = box_expr(Expr_ctor_EMethodCall(e, attr, Parser_parse_arg_list(self)));
            } else if (1) {
                __auto_type _ = _t958;
#line 2105 "src/parser.tr"
                e = box_expr(Expr_ctor_EPropAccess(e, attr));
            }
            _tr_str_release(attr);
        } else if (_t957.tag == Token_LParen) {
#line 2107 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2112 "src/parser.tr"
            __auto_type _t959 = (*e);
            if (_t959.tag == Expr_EIdent) {
                __auto_type _pf_nm = _t959.data.EIdent.name;
#line 2114 "src/parser.tr"
                if (_tr_dict_contains(self->import_aliases, _tr_strz(_pf_nm))) {
#line 2115 "src/parser.tr"
                    e = ({ TrStr _at_t960 = (_tr_str_retain(_tr_str_unbox(_tr_dict_get(self->import_aliases, _tr_strz(_pf_nm))))); __auto_type _wr = (box_expr(Expr_ctor_EIdent(_at_t960))); _tr_str_release(_at_t960); _wr; });
                }
            } else if (1) {
                __auto_type _ = _t959;
#line 2117 "src/parser.tr"
                /* pass */
            }
#line 2118 "src/parser.tr"
            e = box_expr(Expr_ctor_ECall(e, Parser_parse_arg_list(self)));
        } else if (_t957.tag == Token_LBracket) {
#line 2120 "src/parser.tr"
            long long ix_oln = Parser_cur_line(self);
#line 2121 "src/parser.tr"
            long long ix_ocol = Parser_cur_col(self);
#line 2122 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2127 "src/parser.tr"
            Expr* idx = ((Expr*)(0LL));
#line 2128 "src/parser.tr"
            if (({ __auto_type _ord_t961 = (Parser_peek(self)); __auto_type _wr = ((_ord_t961.tag == Token_make_KwDef().tag)); _wr; })) {
#line 2129 "src/parser.tr"
                idx = box_expr(Expr_ctor_ETypeArg(box_asttype(Parser_parse_type(self))));
            } else {
#line 2131 "src/parser.tr"
                idx = Parser_parse_expr(self);
            }
#line 2141 "src/parser.tr"
            List_ptr* _ti_extra = (void*)List_ptr_new();
#line 2142 "src/parser.tr"
            while (({ __auto_type _ord_t962 = (Parser_peek(self)); __auto_type _wr = ((_ord_t962.tag == Token_make_Comma().tag)); _wr; })) {
#line 2143 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2144 "src/parser.tr"
                Parser_skip_newlines_and_indent(self);
#line 2145 "src/parser.tr"
                if (({ __auto_type _ord_t963 = (Parser_peek(self)); __auto_type _wr = ((_ord_t963.tag == Token_make_KwDef().tag)); _wr; })) {
#line 2146 "src/parser.tr"
                    List_ptr_append(_ti_extra, box_expr(Expr_ctor_ETypeArg(box_asttype(Parser_parse_type(self)))));
                } else {
#line 2148 "src/parser.tr"
                    List_ptr_append(_ti_extra, Parser_parse_expr(self));
                }
            }
#line 2149 "src/parser.tr"
            Parser_expect_rbracket(self, ix_oln, ix_ocol, _tr_str_lit_len("this index", 10LL));
#line 2150 "src/parser.tr"
            if ((_ti_extra->len > 0LL)) {
#line 2151 "src/parser.tr"
                List_ptr* _ti_all = (void*)List_ptr_new();
#line 2152 "src/parser.tr"
                List_ptr_append(_ti_all, idx);
#line 2153 "src/parser.tr"
                long long _tj = 0LL;
#line 2154 "src/parser.tr"
                while ((_tj < _ti_extra->len)) {
#line 2155 "src/parser.tr"
                    List_ptr_append(_ti_all, ((Expr*)List_ptr_get(_ti_extra, _tj)));
#line 2156 "src/parser.tr"
                    _tj = (_tj + 1LL);
                }
#line 2157 "src/parser.tr"
                idx = box_expr(Expr_ctor_ETuple(_ti_all));
            }
#line 2158 "src/parser.tr"
            e = box_expr(Expr_ctor_EIndex(e, idx));
            List_ptr_free(_ti_extra);
        } else if (_t957.tag == Token_Question) {
#line 2160 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2161 "src/parser.tr"
            e = box_expr(Expr_ctor_ETryExpr(e));
        } else if (_t957.tag == Token_KwAs) {
#line 2163 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2164 "src/parser.tr"
            e = box_expr(Expr_ctor_ECast(e, box_asttype(Parser_parse_type(self))));
        } else if (1) {
            __auto_type _ = _t957;
            break;
        }
    }
#line 2166 "src/parser.tr"
    return e;
}

__attribute__((hot)) void Parser_emit_diag_at(Parser* self, long long ln, long long col, TrStr msg, TrStr hint) {
#line 2172 "src/parser.tr"
    ({ __auto_type _ord_t964 = (({ TrStr _tr_cl = (c_red(_tr_str_lit_len("error", 5LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); ({ ({ TrStr _ps = ({ TrStr _tr_cl = (_ord_t964); TrStr _tr_cr = (c_bold(msg)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); }); });
#line 2173 "src/parser.tr"
    TrStr loc = _tr_str_lit_len("", 0LL);
#line 2174 "src/parser.tr"
    if ((_tr_str_lenv((self->current_file)) > 0LL)) {
#line 2175 "src/parser.tr"
        TrStr _strtmp_t965 = _tr_str_retain(self->current_file);
        _tr_str_release(loc);
        loc = _strtmp_t965;
    }
#line 2176 "src/parser.tr"
    TrStr head = ({ TrStr _tr_cl = (_tr_strx_concatv((loc), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ln)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
#line 2177 "src/parser.tr"
    if ((col > 0LL)) {
#line 2178 "src/parser.tr"
        ({ TrStr _ap_t966 = (_tr_str_lit_len(":", 1LL)); TrStr _ap_t967 = (_tr_str_wrap(_tr_int_to_str((long long)(col)))); _tr_str_append(&head, _ap_t966); _tr_str_append(&head, _ap_t967); _tr_str_release(_ap_t967); });
    }
#line 2179 "src/parser.tr"
    ({ ({ TrStr _ps = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (c_cyan(_tr_str_lit_len("-->", 3LL))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("  ", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (head)); _tr_str_release(_tr_cl); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); });
#line 2180 "src/parser.tr"
    if (((_tr_str_lenv((self->src_text)) > 0LL) && (ln > 0LL))) {
#line 2181 "src/parser.tr"
        TrStr srcline = ({ TrStr _apt_t968 = _tr_str_retain(self->src_text); __auto_type _wr = (_nth_source_line(_apt_t968, ln)); _tr_str_release(_apt_t968); _wr; });
#line 2182 "src/parser.tr"
        long long full_col2 = col;
#line 2183 "src/parser.tr"
        long long col2 = _clip_col(srcline, full_col2);
#line 2184 "src/parser.tr"
        TrStr _strtmp_t969 = _clip_line(srcline, full_col2);
        _tr_str_release(srcline);
        srcline = _strtmp_t969;
#line 2185 "src/parser.tr"
        if ((_tr_str_lenv((srcline)) > 0LL)) {
#line 2186 "src/parser.tr"
            TrStr gnum = ({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ln)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("   ", 3LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" | ", 3LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 2187 "src/parser.tr"
            TrStr gbar = ({ TrStr _tr_cl = (_spaces((_tr_str_lenv((gnum)) - 2LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("| ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 2188 "src/parser.tr"
            ({ ({ TrStr _ps = ({ TrStr _tr_cl = (c_dim(gnum)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (srcline)); _tr_str_release(_tr_cl); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); });
#line 2189 "src/parser.tr"
            if ((col > 0LL)) {
#line 2190 "src/parser.tr"
                ({ __auto_type _ord_t970 = (c_dim(gbar)); __auto_type _ord_t971 = (({ TrStr _tr_cl = (_ord_t970); TrStr _tr_cr = (_spaces((col2 - 1LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); ({ ({ TrStr _ps = ({ TrStr _tr_cl = (_ord_t971); TrStr _tr_cr = (c_red(_tr_str_lit_len("^", 1LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); }); });
            }
            _tr_str_release(gnum);
        }
    }
#line 2191 "src/parser.tr"
    if ((_tr_str_lenv((hint)) > 0LL)) {
#line 2192 "src/parser.tr"
        ({ ({ TrStr _ps = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (c_green(_tr_str_lit_len("= help", 6LL))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("  ", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (hint)); _tr_str_release(_tr_cl); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); });
    }
#line 2193 "src/parser.tr"
    self->error_count = (self->error_count + 1LL);
    _tr_str_release(loc);
    _tr_str_release(head);
}

__attribute__((hot)) void Parser_expect_rparen(Parser* self, long long oln, long long ocol, TrStr what) {
#line 2200 "src/parser.tr"
    __auto_type _t972 = Parser_peek(self);
    if (_t972.tag == Token_RParen) {
#line 2202 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t972;
#line 2204 "src/parser.tr"
        ({ TrStr _at_t973 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '(' — ", 17LL)), (what))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" is never closed", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_at(self, oln, ocol, _at_t973, _tr_str_lit_len("add the matching ')'.", 21LL)); _tr_str_release(_at_t973); });
    }
}

__attribute__((hot)) void Parser_expect_rbracket(Parser* self, long long oln, long long ocol, TrStr what) {
#line 2206 "src/parser.tr"
    __auto_type _t974 = Parser_peek(self);
    if (_t974.tag == Token_RBracket) {
#line 2208 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t974;
#line 2210 "src/parser.tr"
        ({ TrStr _at_t975 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '[' — ", 17LL)), (what))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" is never closed", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_at(self, oln, ocol, _at_t975, _tr_str_lit_len("add the matching ']'.", 21LL)); _tr_str_release(_at_t975); });
    }
}

__attribute__((hot)) void Parser_expect_rbrace(Parser* self, long long oln, long long ocol, TrStr what) {
#line 2212 "src/parser.tr"
    __auto_type _t976 = Parser_peek(self);
    if (_t976.tag == Token_RBrace) {
#line 2214 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t976;
#line 2216 "src/parser.tr"
        ({ TrStr _at_t977 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '{' — ", 17LL)), (what))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" is never closed", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_at(self, oln, ocol, _at_t977, _tr_str_lit_len("add the matching '}'.", 21LL)); _tr_str_release(_at_t977); });
    }
}

__attribute__((hot)) List_ptr* Parser_parse_arg_list(Parser* self) {
#line 2221 "src/parser.tr"
    long long oln = 0LL;
#line 2222 "src/parser.tr"
    long long ocol = 0LL;
#line 2223 "src/parser.tr"
    if ((self->pos > 0LL)) {
#line 2224 "src/parser.tr"
        oln = List_i64_get(self->lines, (self->pos - 1LL));
#line 2225 "src/parser.tr"
        ocol = List_i64_get(self->cols, (self->pos - 1LL));
    }
#line 2226 "src/parser.tr"
    List_ptr* el = (void*)List_ptr_new();
#line 2227 "src/parser.tr"
    bool going = true;
#line 2228 "src/parser.tr"
    while (going) {
#line 2229 "src/parser.tr"
        Parser_skip_newlines_and_indent(self);
#line 2230 "src/parser.tr"
        __auto_type _t978 = Parser_peek(self);
        if ((_t978.tag == Token_RParen || _t978.tag == Token_Eof)) {
#line 2232 "src/parser.tr"
            going = false;
        } else if (1) {
            __auto_type _ = _t978;
#line 2234 "src/parser.tr"
            /* pass */
        }
#line 2235 "src/parser.tr"
        if (going) {
#line 2236 "src/parser.tr"
            List_ptr_append(el, Parser_parse_expr(self));
#line 2237 "src/parser.tr"
            __auto_type _t979 = Parser_peek(self);
            if (_t979.tag == Token_Comma) {
#line 2239 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2240 "src/parser.tr"
                Parser_skip_newlines_and_indent(self);
            } else if (1) {
                __auto_type _ = _t979;
#line 2242 "src/parser.tr"
                going = false;
            }
        }
    }
#line 2243 "src/parser.tr"
    Parser_expect_rparen(self, oln, ocol, _tr_str_lit_len("this call's argument list", 25LL));
#line 2244 "src/parser.tr"
    return el;
}

__attribute__((hot)) Expr* Parser_parse_primary(Parser* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 2247 "src/parser.tr"
    __auto_type _t980 = Parser_peek(self);
    if (_t980.tag == Token_IntLit) {
        __auto_type v = _t980.data.IntLit.val;
#line 2249 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2250 "src/parser.tr"
        return box_expr(Expr_ctor_ELitInt(v));
    } else if (_t980.tag == Token_FloatLit) {
        __auto_type v = _t980.data.FloatLit.val;
#line 2252 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2253 "src/parser.tr"
        return box_expr(Expr_ctor_ELitFloat(v));
    } else if (_t980.tag == Token_StrLit) {
        __auto_type s = _t980.data.StrLit.val;
__auto_type blen = _t980.data.StrLit.blen;
#line 2255 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2256 "src/parser.tr"
        Expr* _trret47 = box_expr(Expr_ctor_ELitStr(s, blen));
        return _trret47;
    } else if (_t980.tag == Token_TripleStrLit) {
        __auto_type s = _t980.data.TripleStrLit.val;
__auto_type blen = _t980.data.TripleStrLit.blen;
#line 2258 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2259 "src/parser.tr"
        Expr* _trret48 = box_expr(Expr_ctor_ELitStr(s, blen));
        return _trret48;
    } else if (_t980.tag == Token_RawStrLit) {
        __auto_type s = _t980.data.RawStrLit.val;
__auto_type blen = _t980.data.RawStrLit.blen;
#line 2261 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2262 "src/parser.tr"
        Expr* _trret49 = box_expr(Expr_ctor_ERawStr(s, blen));
        return _trret49;
    } else if (_t980.tag == Token_ByteStrLit) {
        __auto_type s = _t980.data.ByteStrLit.val;
__auto_type blen = _t980.data.ByteStrLit.blen;
#line 2264 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2265 "src/parser.tr"
        Expr* _trret50 = box_expr(Expr_ctor_ELitBytes(s, blen));
        return _trret50;
    } else if (_t980.tag == Token_FStrLit) {
        __auto_type s = _t980.data.FStrLit.val;
__auto_type blen = _t980.data.FStrLit.blen;
#line 2267 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2268 "src/parser.tr"
        Expr* _trret51 = Parser_parse_fstring(self, s, blen);
        return _trret51;
    } else if (_t980.tag == Token_CharLit) {
        __auto_type v = _t980.data.CharLit.val;
#line 2270 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2271 "src/parser.tr"
        return box_expr(Expr_ctor_ELitChar(v));
    } else if (_t980.tag == Token_BoolLit) {
        __auto_type v = _t980.data.BoolLit.val;
#line 2273 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2274 "src/parser.tr"
        return box_expr(Expr_ctor_ELitBool(v));
    } else if (_t980.tag == Token_KwTrue) {
#line 2276 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2277 "src/parser.tr"
        return box_expr(Expr_ctor_ELitBool(true));
    } else if (_t980.tag == Token_KwFalse) {
#line 2279 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2280 "src/parser.tr"
        return box_expr(Expr_ctor_ELitBool(false));
    } else if (_t980.tag == Token_KwNone) {
#line 2282 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2283 "src/parser.tr"
        return box_expr(Expr_make_ELitNone());
    } else if (_t980.tag == Token_KwInt) {
#line 2285 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2286 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("int", 3LL)));
    } else if (_t980.tag == Token_KwFloat) {
#line 2288 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2289 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("float", 5LL)));
    } else if (_t980.tag == Token_KwBool) {
#line 2291 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2292 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("bool", 4LL)));
    } else if ((_t980.tag == Token_KwStr || _t980.tag == Token_KwString)) {
#line 2294 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2295 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("str", 3LL)));
    } else if (_t980.tag == Token_KwChar) {
#line 2297 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2298 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("char", 4LL)));
    } else if (_t980.tag == Token_KwVoid) {
#line 2300 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2301 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("void", 4LL)));
    } else if (_t980.tag == Token_KwSuper) {
#line 2303 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2304 "src/parser.tr"
        TrStr super_base = _tr_str_lit_len("", 0LL);
#line 2305 "src/parser.tr"
        if (({ __auto_type _ord_t981 = (Parser_peek(self)); __auto_type _wr = ((_ord_t981.tag == Token_make_LParen().tag)); _wr; })) {
#line 2306 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2307 "src/parser.tr"
            TrStr _strtmp_t982 = Parser_consume_ident(self);
            _tr_str_release(super_base);
            super_base = _strtmp_t982;
#line 2308 "src/parser.tr"
            if (({ __auto_type _ord_t983 = (Parser_peek(self)); __auto_type _wr = ((_ord_t983.tag == Token_make_RParen().tag)); _wr; })) {
#line 2309 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
#line 2310 "src/parser.tr"
            if (({ __auto_type _ord_t984 = (Parser_peek(self)); __auto_type _wr = ((_ord_t984.tag == Token_make_Dot().tag)); _wr; })) {
#line 2311 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2312 "src/parser.tr"
                TrStr super_method = Parser_consume_ident(self);
#line 2313 "src/parser.tr"
                if (({ __auto_type _ord_t985 = (Parser_peek(self)); __auto_type _wr = ((_ord_t985.tag == Token_make_LParen().tag)); _wr; })) {
#line 2314 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 2315 "src/parser.tr"
                    List_ptr* super_args = Parser_parse_arg_list(self);
#line 2316 "src/parser.tr"
                    Expr* _trret52 = box_expr(Expr_ctor_ESuperMethodCall(super_base, super_method, super_args));
                    _tr_str_release(super_base);
                    _tr_str_release(super_method);
                    return _trret52;
                } else {
#line 2318 "src/parser.tr"
                    Expr* _trret53 = box_expr(Expr_ctor_ESuperPropAccess(super_base, super_method));
                    _tr_str_release(super_base);
                    _tr_str_release(super_method);
                    return _trret53;
                }
            }
        }
#line 2319 "src/parser.tr"
        if (({ __auto_type _ord_t986 = (Parser_peek(self)); __auto_type _wr = ((_ord_t986.tag == Token_make_Dot().tag)); _wr; })) {
#line 2320 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2321 "src/parser.tr"
            TrStr super_next = Parser_consume_ident(self);
#line 2322 "src/parser.tr"
            if (({ __auto_type _ord_t987 = (Parser_peek(self)); __auto_type _wr = ((_ord_t987.tag == Token_make_Dot().tag)); _wr; })) {
#line 2323 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2324 "src/parser.tr"
                TrStr _strtmp_t988 = _tr_str_retain(super_next);
                _tr_str_release(super_base);
                super_base = _strtmp_t988;
#line 2325 "src/parser.tr"
                TrStr super_method2 = Parser_consume_ident(self);
#line 2326 "src/parser.tr"
                if (({ __auto_type _ord_t989 = (Parser_peek(self)); __auto_type _wr = ((_ord_t989.tag == Token_make_LParen().tag)); _wr; })) {
#line 2327 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 2328 "src/parser.tr"
                    List_ptr* super_args2 = Parser_parse_arg_list(self);
#line 2329 "src/parser.tr"
                    Expr* _trret54 = box_expr(Expr_ctor_ESuperMethodCall(super_base, super_method2, super_args2));
                    _tr_str_release(super_base);
                    _tr_str_release(super_next);
                    _tr_str_release(super_method2);
                    return _trret54;
                } else {
#line 2331 "src/parser.tr"
                    Expr* _trret55 = box_expr(Expr_ctor_ESuperPropAccess(super_base, super_method2));
                    _tr_str_release(super_base);
                    _tr_str_release(super_next);
                    _tr_str_release(super_method2);
                    return _trret55;
                }
            } else {
#line 2333 "src/parser.tr"
                if (({ __auto_type _ord_t990 = (Parser_peek(self)); __auto_type _wr = ((_ord_t990.tag == Token_make_LParen().tag)); _wr; })) {
#line 2334 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 2335 "src/parser.tr"
                    List_ptr* super_args3 = Parser_parse_arg_list(self);
#line 2336 "src/parser.tr"
                    Expr* _trret56 = box_expr(Expr_ctor_ESuperMethodCall(_tr_str_lit_len("", 0LL), super_next, super_args3));
                    _tr_str_release(super_base);
                    _tr_str_release(super_next);
                    return _trret56;
                } else {
#line 2338 "src/parser.tr"
                    Expr* _trret57 = box_expr(Expr_ctor_ESuperPropAccess(_tr_str_lit_len("", 0LL), super_next));
                    _tr_str_release(super_base);
                    _tr_str_release(super_next);
                    return _trret57;
                }
            }
        }
#line 2339 "src/parser.tr"
        Expr* _trret58 = box_expr(Expr_ctor_EIdent(_tr_str_lit_len("super", 5LL)));
        _tr_str_release(super_base);
        return _trret58;
    } else if (_t980.tag == Token_Ident) {
        __auto_type name = _t980.data.Ident.name;
#line 2341 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2344 "src/parser.tr"
        if (({ __auto_type _ord_t991 = (Parser_peek(self)); __auto_type _wr = ((_ord_t991.tag == Token_make_Bang().tag)); _wr; })) {
#line 2345 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2346 "src/parser.tr"
            if (({ __auto_type _ord_t992 = (Parser_peek(self)); __auto_type _wr = ((_ord_t992.tag == Token_make_LParen().tag)); _wr; })) {
#line 2347 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2348 "src/parser.tr"
                List_ptr* mac_args = Parser_parse_arg_list(self);
#line 2349 "src/parser.tr"
                Expr* _trret59 = box_expr(Expr_ctor_EMacroCall(name, mac_args));
                return _trret59;
            }
        }
#line 2350 "src/parser.tr"
        Expr* _trret60 = box_expr(Expr_ctor_EIdent(name));
        return _trret60;
    } else if (_t980.tag == Token_KwSizeOf) {
#line 2352 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2353 "src/parser.tr"
        __auto_type _t993 = Parser_peek(self);
        if (_t993.tag == Token_LParen) {
#line 2355 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t993;
#line 2357 "src/parser.tr"
            /* pass */
        }
#line 2358 "src/parser.tr"
        AstType** ty = box_asttype(Parser_parse_type(self));
#line 2359 "src/parser.tr"
        __auto_type _t994 = Parser_peek(self);
        if (_t994.tag == Token_RParen) {
#line 2361 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t994;
#line 2363 "src/parser.tr"
            /* pass */
        }
#line 2364 "src/parser.tr"
        return box_expr(Expr_ctor_ESizeOf(ty));
    } else if (_t980.tag == Token_LParen) {
#line 2366 "src/parser.tr"
        long long p_oln = Parser_cur_line(self);
#line 2367 "src/parser.tr"
        long long p_ocol = Parser_cur_col(self);
#line 2368 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2369 "src/parser.tr"
        Parser_skip_newlines(self);
#line 2370 "src/parser.tr"
        if (({ __auto_type _ord_t995 = (Parser_peek(self)); __auto_type _wr = ((_ord_t995.tag == Token_make_RParen().tag)); _wr; })) {
#line 2371 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2372 "src/parser.tr"
            return box_expr(Expr_ctor_ETuple((void*)List_ptr_new()));
        }
#line 2373 "src/parser.tr"
        Expr* e = Parser_parse_expr(self);
#line 2374 "src/parser.tr"
        Parser_skip_newlines(self);
#line 2375 "src/parser.tr"
        if (({ __auto_type _ord_t996 = (Parser_peek(self)); __auto_type _wr = ((_ord_t996.tag == Token_make_Comma().tag)); _wr; })) {
#line 2376 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2377 "src/parser.tr"
            Parser_skip_newlines(self);
#line 2378 "src/parser.tr"
            List_ptr* items = (void*)List_ptr_new();
#line 2379 "src/parser.tr"
            List_ptr_append(items, e);
#line 2380 "src/parser.tr"
            while ((({ __auto_type _ord_t997 = (Parser_peek(self)); __auto_type _wr = ((_ord_t997.tag != Token_make_RParen().tag)); _wr; }) && ({ __auto_type _ord_t998 = (Parser_peek(self)); __auto_type _wr = ((_ord_t998.tag != Token_make_Eof().tag)); _wr; }))) {
#line 2381 "src/parser.tr"
                List_ptr_append(items, Parser_parse_expr(self));
#line 2382 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2383 "src/parser.tr"
                if (({ __auto_type _ord_t999 = (Parser_peek(self)); __auto_type _wr = ((_ord_t999.tag == Token_make_Comma().tag)); _wr; })) {
#line 2384 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 2385 "src/parser.tr"
                    Parser_skip_newlines(self);
                } else {
#line 2387 "src/parser.tr"
                    break;
                }
            }
#line 2388 "src/parser.tr"
            Parser_expect_rparen(self, p_oln, p_ocol, _tr_str_lit_len("this tuple", 10LL));
#line 2389 "src/parser.tr"
            return box_expr(Expr_ctor_ETuple(items));
        } else {
#line 2391 "src/parser.tr"
            Parser_expect_rparen(self, p_oln, p_ocol, _tr_str_lit_len("this parenthesized expression", 29LL));
#line 2392 "src/parser.tr"
            return e;
        }
    } else if (_t980.tag == Token_LBracket) {
#line 2394 "src/parser.tr"
        long long lb_oln = Parser_cur_line(self);
#line 2395 "src/parser.tr"
        long long lb_ocol = Parser_cur_col(self);
#line 2396 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2397 "src/parser.tr"
        Parser_skip_newlines(self);
#line 2398 "src/parser.tr"
        if (({ __auto_type _ord_t1000 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1000.tag == Token_make_RBracket().tag)); _wr; })) {
#line 2399 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2400 "src/parser.tr"
            return box_expr(Expr_ctor_EList((void*)List_ptr_new()));
        }
#line 2401 "src/parser.tr"
        Expr* first = Parser_parse_or_expr(self);
#line 2402 "src/parser.tr"
        Parser_skip_newlines(self);
#line 2403 "src/parser.tr"
        if (({ __auto_type _ord_t1001 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1001.tag == Token_make_KwFor().tag)); _wr; })) {
#line 2404 "src/parser.tr"
            List_ptr* generators = (void*)List_ptr_new();
#line 2405 "src/parser.tr"
            while (({ __auto_type _ord_t1002 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1002.tag == Token_make_KwFor().tag)); _wr; })) {
#line 2406 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2407 "src/parser.tr"
                TrStr target = Parser_consume_ident(self);
#line 2408 "src/parser.tr"
                __auto_type _t1003 = Parser_peek(self);
                if (_t1003.tag == Token_KwIn) {
#line 2410 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                } else if (1) {
                    __auto_type _ = _t1003;
#line 2412 "src/parser.tr"
                    /* pass */
                }
#line 2413 "src/parser.tr"
                Expr* iter = Parser_parse_or_expr(self);
#line 2414 "src/parser.tr"
                List_ptr* ifs = (void*)List_ptr_new();
#line 2415 "src/parser.tr"
                while (({ __auto_type _ord_t1004 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1004.tag == Token_make_KwIf().tag)); _wr; })) {
#line 2416 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 2417 "src/parser.tr"
                    List_ptr_append(ifs, Parser_parse_or_expr(self));
                }
#line 2418 "src/parser.tr"
                Comprehension* c = Comprehension_init(target, iter);
#line 2419 "src/parser.tr"
                { void* _cfn_t1006 = (void*)(((List_ptr*)_tr_coll_retain(ifs))); void* _cfo_t1006 = (void*)(c->ifs); c->ifs = (List_ptr*)_cfn_t1006; _tr_ar_coll(_cfo_t1006, ({ static const _TrDropDesc _tdd_t1005 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1005; })); }
#line 2420 "src/parser.tr"
                /* unsafe block */
#line 2421 "src/parser.tr"
                Comprehension** c_ptr = ((Comprehension**)_tr_c_calloc((size_t)(1LL), sizeof(Comprehension*)));
#line 2422 "src/parser.tr"
                (*c_ptr = c);
#line 2423 "src/parser.tr"
                List_ptr_append(generators, c_ptr);
                _tr_str_release(target);
                List_ptr_free(ifs);
            }
#line 2424 "src/parser.tr"
            Parser_expect_rbracket(self, lb_oln, lb_ocol, _tr_str_lit_len("this list comprehension", 23LL));
#line 2425 "src/parser.tr"
            return box_expr(Expr_ctor_EListComp(first, generators));
        }
#line 2426 "src/parser.tr"
        List_ptr* items = (void*)List_ptr_new();
#line 2427 "src/parser.tr"
        List_ptr_append(items, first);
#line 2428 "src/parser.tr"
        if (({ __auto_type _ord_t1007 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1007.tag == Token_make_Comma().tag)); _wr; })) {
#line 2429 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2430 "src/parser.tr"
            Parser_skip_newlines(self);
#line 2431 "src/parser.tr"
            while ((({ __auto_type _ord_t1008 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1008.tag != Token_make_RBracket().tag)); _wr; }) && ({ __auto_type _ord_t1009 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1009.tag != Token_make_Eof().tag)); _wr; }))) {
#line 2432 "src/parser.tr"
                List_ptr_append(items, Parser_parse_expr(self));
#line 2433 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2434 "src/parser.tr"
                if (({ __auto_type _ord_t1010 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1010.tag == Token_make_Comma().tag)); _wr; })) {
#line 2435 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 2436 "src/parser.tr"
                    Parser_skip_newlines(self);
                } else {
#line 2438 "src/parser.tr"
                    break;
                }
            }
        }
#line 2439 "src/parser.tr"
        Parser_expect_rbracket(self, lb_oln, lb_ocol, _tr_str_lit_len("this list", 9LL));
#line 2440 "src/parser.tr"
        return box_expr(Expr_ctor_EList(items));
    } else if (_t980.tag == Token_LBrace) {
#line 2442 "src/parser.tr"
        long long br_oln = Parser_cur_line(self);
#line 2443 "src/parser.tr"
        long long br_ocol = Parser_cur_col(self);
#line 2444 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2445 "src/parser.tr"
        Parser_skip_newlines(self);
#line 2446 "src/parser.tr"
        List_ptr* keys = (void*)List_ptr_new();
#line 2447 "src/parser.tr"
        List_ptr* vals = (void*)List_ptr_new();
#line 2448 "src/parser.tr"
        List_ptr* set_items = (void*)List_ptr_new();
#line 2449 "src/parser.tr"
        bool is_set = false;
#line 2450 "src/parser.tr"
        if (({ __auto_type _ord_t1011 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1011.tag != Token_make_RBrace().tag)); _wr; })) {
#line 2451 "src/parser.tr"
            Expr* first = Parser_parse_expr(self);
#line 2452 "src/parser.tr"
            Parser_skip_newlines(self);
#line 2453 "src/parser.tr"
            if (({ __auto_type _ord_t1012 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1012.tag == Token_make_KwFor().tag)); _wr; })) {
#line 2454 "src/parser.tr"
                List_ptr* sgens = Parser_parse_comp_generators(self);
#line 2455 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2456 "src/parser.tr"
                Parser_expect_rbrace(self, br_oln, br_ocol, _tr_str_lit_len("this set comprehension", 22LL));
#line 2457 "src/parser.tr"
                return Parser_desugar_collection_comp(self, first, (Expr*)(0LL), sgens);
            }
#line 2458 "src/parser.tr"
            if (({ __auto_type _ord_t1013 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1013.tag == Token_make_Colon().tag)); _wr; })) {
#line 2459 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2460 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2461 "src/parser.tr"
                Expr* value = Parser_parse_expr(self);
#line 2462 "src/parser.tr"
                if (({ __auto_type _ord_t1014 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1014.tag == Token_make_KwFor().tag)); _wr; })) {
#line 2463 "src/parser.tr"
                    List_ptr* dgens = Parser_parse_comp_generators(self);
#line 2464 "src/parser.tr"
                    Parser_skip_newlines(self);
#line 2465 "src/parser.tr"
                    Parser_expect_rbrace(self, br_oln, br_ocol, _tr_str_lit_len("this dict comprehension", 23LL));
#line 2466 "src/parser.tr"
                    return Parser_desugar_collection_comp(self, first, value, dgens);
                }
#line 2467 "src/parser.tr"
                List_ptr_append(keys, first);
#line 2468 "src/parser.tr"
                List_ptr_append(vals, value);
#line 2469 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2470 "src/parser.tr"
                if (({ __auto_type _ord_t1015 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1015.tag == Token_make_Comma().tag)); _wr; })) {
#line 2471 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                }
#line 2472 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2473 "src/parser.tr"
                while ((({ __auto_type _ord_t1016 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1016.tag != Token_make_RBrace().tag)); _wr; }) && ({ __auto_type _ord_t1017 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1017.tag != Token_make_Eof().tag)); _wr; }))) {
#line 2474 "src/parser.tr"
                    Expr* key = Parser_parse_expr(self);
#line 2475 "src/parser.tr"
                    Parser_skip_newlines(self);
#line 2476 "src/parser.tr"
                    __auto_type _t1018 = Parser_peek(self);
                    if (_t1018.tag == Token_Colon) {
#line 2478 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    } else if (1) {
                        __auto_type _ = _t1018;
#line 2480 "src/parser.tr"
                        /* pass */
                    }
#line 2481 "src/parser.tr"
                    Parser_skip_newlines(self);
#line 2482 "src/parser.tr"
                    Expr* v = Parser_parse_expr(self);
#line 2483 "src/parser.tr"
                    List_ptr_append(keys, key);
#line 2484 "src/parser.tr"
                    List_ptr_append(vals, v);
#line 2485 "src/parser.tr"
                    Parser_skip_newlines(self);
#line 2486 "src/parser.tr"
                    if (({ __auto_type _ord_t1019 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1019.tag == Token_make_Comma().tag)); _wr; })) {
#line 2487 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    } else {
#line 2489 "src/parser.tr"
                        break;
                    }
#line 2490 "src/parser.tr"
                    Parser_skip_newlines(self);
                }
            } else {
#line 2492 "src/parser.tr"
                is_set = true;
#line 2493 "src/parser.tr"
                List_ptr_append(set_items, first);
#line 2494 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2495 "src/parser.tr"
                if (({ __auto_type _ord_t1020 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1020.tag == Token_make_Comma().tag)); _wr; })) {
#line 2496 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                }
#line 2497 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2498 "src/parser.tr"
                while ((({ __auto_type _ord_t1021 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1021.tag != Token_make_RBrace().tag)); _wr; }) && ({ __auto_type _ord_t1022 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1022.tag != Token_make_Eof().tag)); _wr; }))) {
#line 2499 "src/parser.tr"
                    List_ptr_append(set_items, Parser_parse_expr(self));
#line 2500 "src/parser.tr"
                    Parser_skip_newlines(self);
#line 2501 "src/parser.tr"
                    if (({ __auto_type _ord_t1023 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1023.tag == Token_make_Comma().tag)); _wr; })) {
#line 2502 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    } else {
#line 2504 "src/parser.tr"
                        break;
                    }
#line 2505 "src/parser.tr"
                    Parser_skip_newlines(self);
                }
            }
        }
#line 2506 "src/parser.tr"
        Parser_skip_newlines(self);
#line 2507 "src/parser.tr"
        Parser_expect_rbrace(self, br_oln, br_ocol, _tr_str_lit_len("this dict/set literal", 21LL));
#line 2508 "src/parser.tr"
        if (is_set) {
#line 2509 "src/parser.tr"
            return box_expr(Expr_ctor_ESet(set_items));
        } else {
#line 2511 "src/parser.tr"
            return box_expr(Expr_ctor_EDict(keys, vals));
        }
    } else if (_t980.tag == Token_KwTry) {
#line 2513 "src/parser.tr"
        Stmt* st = Parser_parse_try_stmt(self);
#line 2514 "src/parser.tr"
        __auto_type _t1024 = (*st);
        if (_t1024.tag == Stmt_STry) {
            __auto_type try_body = _t1024.data.STry.try_body;
__auto_type catches = _t1024.data.STry.catches;
__auto_type finally_b = _t1024.data.STry.finally_b;
#line 2516 "src/parser.tr"
            Expr* _trret61 = box_expr(Expr_ctor_ETry(try_body, catches, finally_b));
            return _trret61;
        } else if (1) {
            __auto_type _ = _t1024;
#line 2518 "src/parser.tr"
            /* pass */
        }
    } else if (_t980.tag == Token_KwAwait) {
#line 2520 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2521 "src/parser.tr"
        return box_expr(Expr_ctor_EAwait(Parser_parse_expr(self)));
    } else if (_t980.tag == Token_KwYield) {
#line 2523 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2524 "src/parser.tr"
        return box_expr(Expr_ctor_EYield(Parser_parse_expr(self)));
    } else if ((_t980.tag == Token_KwDef || _t980.tag == Token_KwAsync)) {
#line 2526 "src/parser.tr"
        bool is_async = false;
#line 2527 "src/parser.tr"
        if (({ __auto_type _ord_t1025 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1025.tag == Token_make_KwAsync().tag)); _wr; })) {
#line 2528 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2529 "src/parser.tr"
            is_async = true;
        }
#line 2530 "src/parser.tr"
        __auto_type _t1026 = Parser_peek(self);
        if (_t1026.tag == Token_KwDef) {
#line 2532 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1026;
#line 2534 "src/parser.tr"
            /* pass */
        }
#line 2535 "src/parser.tr"
        __auto_type _t1027 = Parser_peek(self);
        if (_t1027.tag == Token_LParen) {
#line 2537 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1027;
#line 2539 "src/parser.tr"
            /* pass */
        }
#line 2540 "src/parser.tr"
        List_ptr* params = Parser_parse_param_list(self);
#line 2541 "src/parser.tr"
        Parser_close_params(self);
#line 2542 "src/parser.tr"
        AstType** return_type = (AstType**)(0LL);
#line 2543 "src/parser.tr"
        AstType** clo_throws = (AstType**)(0LL);
#line 2544 "src/parser.tr"
        if (({ __auto_type _ord_t1028 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1028.tag == Token_make_KwThrows().tag)); _wr; })) {
#line 2545 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2546 "src/parser.tr"
            clo_throws = box_asttype(Parser_parse_type(self));
        }
#line 2547 "src/parser.tr"
        if (({ __auto_type _ord_t1029 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1029.tag == Token_make_Arrow().tag)); _wr; })) {
#line 2548 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2549 "src/parser.tr"
            return_type = box_asttype(Parser_parse_type(self));
        }
#line 2550 "src/parser.tr"
        if ((((unsigned long long)(clo_throws)) != ((unsigned long long)(0LL)))) {
#line 2551 "src/parser.tr"
            AstType* clo_rt = AstType_init(_tr_str_lit_len("void", 4LL));
#line 2552 "src/parser.tr"
            if ((((unsigned long long)(return_type)) != ((unsigned long long)(0LL)))) {
#line 2552 "src/parser.tr"
                clo_rt = (*return_type);
            }
#line 2553 "src/parser.tr"
            return_type = box_asttype(throws_result_type(clo_rt, clo_throws));
        }
#line 2554 "src/parser.tr"
        __auto_type _t1030 = Parser_peek(self);
        if (_t1030.tag == Token_Colon) {
#line 2556 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1030;
#line 2558 "src/parser.tr"
            /* pass */
        }
#line 2559 "src/parser.tr"
        Block* body = Parser_parse_block(self);
#line 2560 "src/parser.tr"
        Expr* _trret62 = box_expr(Expr_ctor_EClosure(params, return_type, body, is_async));
        return _trret62;
    } else if (_t980.tag == Token_KwLambda) {
#line 2564 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2565 "src/parser.tr"
        List_ptr* lparams = (void*)List_ptr_new();
#line 2566 "src/parser.tr"
        while (((({ __auto_type _ord_t1031 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1031.tag != Token_make_Colon().tag)); _wr; }) && ({ __auto_type _ord_t1032 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1032.tag != Token_make_Eof().tag)); _wr; })) && ({ __auto_type _ord_t1033 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1033.tag != Token_make_Newline().tag)); _wr; }))) {
#line 2567 "src/parser.tr"
            TrStr lpn = Parser_consume_ident(self);
#line 2568 "src/parser.tr"
            if (_tr_str_eqv((lpn), (_tr_str_lit_len("", 0LL)))) {
#line 2568 "src/parser.tr"
                _tr_str_release(lpn);
                break;
            }
#line 2569 "src/parser.tr"
            List_ptr_append(lparams, Param_init(lpn, (AstType**)(0LL)));
#line 2570 "src/parser.tr"
            if (({ __auto_type _ord_t1034 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1034.tag == Token_make_Comma().tag)); _wr; })) {
#line 2571 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
            _tr_str_release(lpn);
        }
#line 2572 "src/parser.tr"
        __auto_type _t1035 = Parser_peek(self);
        if (_t1035.tag == Token_Colon) {
#line 2574 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1035;
#line 2576 "src/parser.tr"
            Parser_emit_diag(self, _tr_str_lit_len("expected ':' after the parameters of a 'lambda'", 47LL), _tr_str_lit_len("write `lambda x, y: expr`", 25LL));
        }
#line 2577 "src/parser.tr"
        Expr* lbody_e = Parser_parse_expr(self);
#line 2578 "src/parser.tr"
        Block* lbody = Block_init();
#line 2579 "src/parser.tr"
        Block_push(lbody, box_stmt(Stmt_ctor_SReturn(lbody_e)));
#line 2580 "src/parser.tr"
        Expr* _trret63 = box_expr(Expr_ctor_EClosure(lparams, (AstType**)(0LL), lbody, false));
        return _trret63;
    } else if (_t980.tag == Token_FStrLit) {
        __auto_type raw = _t980.data.FStrLit.val;
__auto_type raw_blen = _t980.data.FStrLit.blen;
#line 2582 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2583 "src/parser.tr"
        Expr* _trret64 = Parser_parse_fstring(self, raw, raw_blen);
        return _trret64;
    } else if (1) {
        __auto_type _ = _t980;
#line 2585 "src/parser.tr"
        /* pass */
    }
#line 2586 "src/parser.tr"
    if ((!Parser_at_end(self))) {
#line 2587 "src/parser.tr"
        TrStr tok_desc = _tr_str_lit_len("token", 5LL);
#line 2588 "src/parser.tr"
        TrStr hint = _tr_str_lit_len("check for a typo, a missing ':' or unbalanced parentheses/brackets near this point.", 83LL);
#line 2589 "src/parser.tr"
        __auto_type _t1036 = Parser_peek(self);
        if (_t1036.tag == Token_Newline) {
#line 2591 "src/parser.tr"
            TrStr _strtmp_t1037 = _tr_str_lit_len("end of line", 11LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1037;
#line 2592 "src/parser.tr"
            TrStr _strtmp_t1038 = _tr_str_lit_len("an expression was expected before the end of this line - check for a missing value or trailing operator.", 104LL);
            _tr_str_release(hint);
            hint = _strtmp_t1038;
        } else if (_t1036.tag == Token_Indent) {
#line 2594 "src/parser.tr"
            TrStr _strtmp_t1039 = _tr_str_lit_len("indentation", 11LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1039;
#line 2595 "src/parser.tr"
            TrStr _strtmp_t1040 = _tr_str_lit_len("check that this line's indentation matches the surrounding block.", 65LL);
            _tr_str_release(hint);
            hint = _strtmp_t1040;
        } else if (_t1036.tag == Token_Dedent) {
#line 2597 "src/parser.tr"
            TrStr _strtmp_t1041 = _tr_str_lit_len("dedent", 6LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1041;
#line 2598 "src/parser.tr"
            TrStr _strtmp_t1042 = _tr_str_lit_len("check that this block is properly indented and closed.", 54LL);
            _tr_str_release(hint);
            hint = _strtmp_t1042;
        } else if (_t1036.tag == Token_Ident) {
            __auto_type n = _t1036.data.Ident.name;
#line 2600 "src/parser.tr"
            TrStr _strtmp_t1043 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("identifier '", 12LL)), (n))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1043;
#line 2601 "src/parser.tr"
            TrStr _strtmp_t1044 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("an operator, ':' or end of statement was expected before '", 58LL)), (n))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'.", 2LL))); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(hint);
            hint = _strtmp_t1044;
        } else if (_t1036.tag == Token_KwMut) {
            TrStr _strtmp_t1045 = _tr_str_lit_len("keyword 'mut'", 13LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1045;
        } else if (_t1036.tag == Token_KwConst) {
            TrStr _strtmp_t1046 = _tr_str_lit_len("keyword 'const'", 15LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1046;
        } else if (_t1036.tag == Token_KwPub) {
            TrStr _strtmp_t1047 = _tr_str_lit_len("keyword 'pub'", 13LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1047;
        } else if (_t1036.tag == Token_KwReturn) {
            TrStr _strtmp_t1048 = _tr_str_lit_len("keyword 'return'", 16LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1048;
        } else if (_t1036.tag == Token_KwIf) {
            TrStr _strtmp_t1049 = _tr_str_lit_len("keyword 'if'", 12LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1049;
        } else if (_t1036.tag == Token_KwWhile) {
            TrStr _strtmp_t1050 = _tr_str_lit_len("keyword 'while'", 15LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1050;
        } else if (_t1036.tag == Token_Comma) {
#line 2609 "src/parser.tr"
            TrStr _strtmp_t1051 = _tr_str_lit_len("','", 3LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1051;
#line 2610 "src/parser.tr"
            TrStr _strtmp_t1052 = _tr_str_lit_len("remove the extra ',' or add the missing item before it.", 55LL);
            _tr_str_release(hint);
            hint = _strtmp_t1052;
        } else if (_t1036.tag == Token_Colon) {
#line 2612 "src/parser.tr"
            TrStr _strtmp_t1053 = _tr_str_lit_len("':'", 3LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1053;
#line 2613 "src/parser.tr"
            TrStr _strtmp_t1054 = _tr_str_lit_len("remove the extra ':' or check the statement before it is complete.", 66LL);
            _tr_str_release(hint);
            hint = _strtmp_t1054;
        } else if (_t1036.tag == Token_RParen) {
#line 2615 "src/parser.tr"
            TrStr _strtmp_t1055 = _tr_str_lit_len("')'", 3LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1055;
#line 2616 "src/parser.tr"
            TrStr _strtmp_t1056 = _tr_str_lit_len("check for an extra ')' or a missing matching '('.", 49LL);
            _tr_str_release(hint);
            hint = _strtmp_t1056;
        } else if (_t1036.tag == Token_RBracket) {
#line 2618 "src/parser.tr"
            TrStr _strtmp_t1057 = _tr_str_lit_len("']'", 3LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1057;
#line 2619 "src/parser.tr"
            TrStr _strtmp_t1058 = _tr_str_lit_len("check for an extra ']' or a missing matching '['.", 49LL);
            _tr_str_release(hint);
            hint = _strtmp_t1058;
        } else if (_t1036.tag == Token_RBrace) {
#line 2621 "src/parser.tr"
            TrStr _strtmp_t1059 = _tr_str_lit_len("'}'", 3LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1059;
#line 2622 "src/parser.tr"
            TrStr _strtmp_t1060 = _tr_str_lit_len("check for an extra '}' or a missing matching '{'.", 49LL);
            _tr_str_release(hint);
            hint = _strtmp_t1060;
        } else if (_t1036.tag == Token_Error) {
            __auto_type em = _t1036.data.Error.msg;
#line 2627 "src/parser.tr"
            if ((!_tr_str_eqv((em), (_tr_str_lit_len("?", 1LL))))) {
#line 2627 "src/parser.tr"
                Parser_emit_diag(self, em, _tr_str_lit_len("", 0LL));
            }
#line 2628 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2629 "src/parser.tr"
            Expr* _trret65 = box_expr(Expr_make_ELitNone());
            return _trret65;
        } else if (1) {
            __auto_type _ = _t1036;
            /* pass */
        }
#line 2631 "src/parser.tr"
        if (_tr_str_eqv((tok_desc), (_tr_str_lit_len("token", 5LL)))) {
#line 2634 "src/parser.tr"
            TrStr kw = _tr_str_lit_len("", 0LL);
#line 2635 "src/parser.tr"
            long long kln = Parser_cur_line(self);
#line 2636 "src/parser.tr"
            long long kcol = Parser_cur_col(self);
#line 2637 "src/parser.tr"
            if ((((_tr_str_lenv((self->src_text)) > 0LL) && (kln > 0LL)) && (kcol > 0LL))) {
#line 2638 "src/parser.tr"
                TrStr ksrc = ({ TrStr _apt_t1061 = _tr_str_retain(self->src_text); __auto_type _wr = (_nth_source_line(_apt_t1061, kln)); _tr_str_release(_apt_t1061); _wr; });
#line 2639 "src/parser.tr"
                long long kend = (kcol - 1LL);
#line 2640 "src/parser.tr"
                while (((kend < _tr_str_lenv((ksrc))) && (((_tr_str_char_at_codev((ksrc), kend) >= 97LL) && (_tr_str_char_at_codev((ksrc), kend) <= 122LL)) || (_tr_str_char_at_codev((ksrc), kend) == 95LL)))) {
#line 2641 "src/parser.tr"
                    kend = (kend + 1LL);
                }
#line 2642 "src/parser.tr"
                if ((kend > (kcol - 1LL))) {
#line 2642 "src/parser.tr"
                    TrStr _strtmp_t1062 = _tr_str_slicev((ksrc), (kcol - 1LL), kend);
                    _tr_str_release(kw);
                    kw = _strtmp_t1062;
                }
            }
#line 2643 "src/parser.tr"
            bool kw_ok = ((_tr_str_lenv((kw)) > 1LL) && (_tr_str_lenv((kw)) < 16LL));
#line 2644 "src/parser.tr"
            long long ki = 0LL;
#line 2645 "src/parser.tr"
            while ((kw_ok && (ki < _tr_str_lenv((kw))))) {
#line 2646 "src/parser.tr"
                long long kc = _tr_str_char_at_codev((kw), ki);
#line 2647 "src/parser.tr"
                if ((!(((kc >= 97LL) && (kc <= 122LL)) || (kc == 95LL)))) {
#line 2647 "src/parser.tr"
                    kw_ok = false;
                }
#line 2648 "src/parser.tr"
                ki = (ki + 1LL);
            }
#line 2649 "src/parser.tr"
            if (kw_ok) {
#line 2650 "src/parser.tr"
                TrStr _strtmp_t1063 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("keyword '", 9LL)), (kw))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
                _tr_str_release(tok_desc);
                tok_desc = _strtmp_t1063;
#line 2651 "src/parser.tr"
                TrStr _strtmp_t1064 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (kw))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is a reserved word and cannot be used as a name or value here - rename it (for example '", 90LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (kw)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("_').", 4LL))); _tr_str_release(_tr_cl); _tr_cres; });
                _tr_str_release(hint);
                hint = _strtmp_t1064;
            }
        }
#line 2652 "src/parser.tr"
        ({ TrStr _at_t1065 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unexpected ", 11LL)), (tok_desc))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" in expression", 14LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t1065, hint); _tr_str_release(_at_t1065); });
#line 2653 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 2654 "src/parser.tr"
    return box_expr(Expr_make_ELitNone());
}

__attribute__((hot)) Expr* Parser_parse_fstring(Parser* self, TrStr raw, long long raw_blen) {
#line 2676 "src/parser.tr"
    List_ptr* fl = (void*)List_ptr_new();
#line 2677 "src/parser.tr"
    char* p = ((char*)(_tr_strz(raw)));
#line 2678 "src/parser.tr"
    long long i = 0LL;
#line 2679 "src/parser.tr"
    StringBuilder* sb = StringBuilder_init(64LL);
#line 2681 "src/parser.tr"
    while ((i < raw_blen)) {
#line 2682 "src/parser.tr"
        long long c = ((long long)((*_TR_PTR_OFF(p, i))));
#line 2683 "src/parser.tr"
        long long c_next = 0LL;
#line 2684 "src/parser.tr"
        if (((i + 1LL) < raw_blen)) {
#line 2684 "src/parser.tr"
            c_next = ((long long)((*_TR_PTR_OFF(p, (i + 1LL)))));
        }
#line 2686 "src/parser.tr"
        if ((((c == 123LL) && (c_next == 123LL)) || ((c == 125LL) && (c_next == 125LL)))) {
#line 2688 "src/parser.tr"
            StringBuilder_append_char(sb, c);
#line 2689 "src/parser.tr"
            i = (i + 2LL);
        } else if ((c == 123LL)) {
#line 2692 "src/parser.tr"
            if ((sb->buf->len > 0LL)) {
#line 2693 "src/parser.tr"
                ({ TrStr _ord_t1066 = (StringBuilder_to_owned(sb)); __auto_type _ord_t1067 = (sb->buf->len); List_ptr_append(fl, FStringPart_init_text(_ord_t1066, _ord_t1067)); _tr_str_release(_ord_t1066); });
#line 2694 "src/parser.tr"
                sb = StringBuilder_init(64LL);
            }
#line 2696 "src/parser.tr"
            i = (i + 1LL);
#line 2697 "src/parser.tr"
            StringBuilder* expr_sb = StringBuilder_init(64LL);
#line 2698 "src/parser.tr"
            long long depth = 1LL;
#line 2699 "src/parser.tr"
            while (((depth > 0LL) && (i < raw_blen))) {
#line 2700 "src/parser.tr"
                long long ec = ((long long)((*_TR_PTR_OFF(p, i))));
#line 2701 "src/parser.tr"
                if (((ec == 34LL) || (ec == 39LL))) {
#line 2704 "src/parser.tr"
                    StringBuilder_append_char(expr_sb, ec);
#line 2705 "src/parser.tr"
                    i = (i + 1LL);
#line 2706 "src/parser.tr"
                    while (((i < raw_blen) && (((long long)((*_TR_PTR_OFF(p, i)))) != ec))) {
#line 2707 "src/parser.tr"
                        long long sc = ((long long)((*_TR_PTR_OFF(p, i))));
#line 2708 "src/parser.tr"
                        StringBuilder_append_char(expr_sb, sc);
#line 2709 "src/parser.tr"
                        i = (i + 1LL);
#line 2710 "src/parser.tr"
                        if (((sc == 92LL) && (i < raw_blen))) {
#line 2711 "src/parser.tr"
                            StringBuilder_append_char(expr_sb, ((long long)((*_TR_PTR_OFF(p, i)))));
#line 2712 "src/parser.tr"
                            i = (i + 1LL);
                        }
                    }
#line 2713 "src/parser.tr"
                    if ((i < raw_blen)) {
#line 2714 "src/parser.tr"
                        StringBuilder_append_char(expr_sb, ec);
#line 2715 "src/parser.tr"
                        i = (i + 1LL);
                    }
#line 2716 "src/parser.tr"
                    continue;
                }
#line 2717 "src/parser.tr"
                if ((ec == 123LL)) {
#line 2717 "src/parser.tr"
                    depth = (depth + 1LL);
                }
#line 2718 "src/parser.tr"
                if ((ec == 125LL)) {
#line 2718 "src/parser.tr"
                    depth = (depth - 1LL);
                }
#line 2719 "src/parser.tr"
                if ((depth > 0LL)) {
#line 2719 "src/parser.tr"
                    StringBuilder_append_char(expr_sb, ec);
                }
#line 2720 "src/parser.tr"
                i = (i + 1LL);
            }
#line 2724 "src/parser.tr"
            TrStr expr_str = StringObj_as_str(StringBuilder_to_string(expr_sb));
#line 2725 "src/parser.tr"
            TrStr fmt_spec = _tr_str_lit_len("", 0LL);
#line 2726 "src/parser.tr"
            long long colon_pos = _find_fmt_colon(expr_str);
#line 2727 "src/parser.tr"
            if ((colon_pos >= 0LL)) {
#line 2728 "src/parser.tr"
                TrStr _fs = _tr_str_slicev((expr_str), (colon_pos + 1LL), _tr_str_lenv((expr_str)));
#line 2729 "src/parser.tr"
                TrStr _strtmp_t1068 = _tr_str_stripv((_fs));
                _tr_str_release(fmt_spec);
                fmt_spec = _strtmp_t1068;
#line 2730 "src/parser.tr"
                TrStr _es = _tr_str_slicev((expr_str), 0LL, colon_pos);
#line 2731 "src/parser.tr"
                TrStr _strtmp_t1069 = _tr_str_stripv((_es));
                _tr_str_release(expr_str);
                expr_str = _strtmp_t1069;
                _tr_str_release(_fs);
                _tr_str_release(_es);
            }
#line 2732 "src/parser.tr"
            Lexer* lexer = Lexer_init(expr_str);
#line 2733 "src/parser.tr"
            List_Token* _fstr_tokens = Lexer_tokenize(lexer);
#line 2734 "src/parser.tr"
            if ((_fstr_tokens->len > 0LL)) {
#line 2735 "src/parser.tr"
                Parser* parser = Parser_init(_fstr_tokens, lexer->token_lines);
#line 2736 "src/parser.tr"
                Expr* e = Parser_parse_expr(parser);
#line 2737 "src/parser.tr"
                if ((_tr_str_lenv((fmt_spec)) > 0LL)) {
#line 2738 "src/parser.tr"
                    FStringPart* fpart = FStringPart_init_expr_fmt(e, fmt_spec);
#line 2740 "src/parser.tr"
                    long long sk = 0LL;
#line 2741 "src/parser.tr"
                    while ((sk < _tr_str_lenv((fmt_spec)))) {
#line 2742 "src/parser.tr"
                        if ((_tr_str_char_at_codev((fmt_spec), sk) == 123LL)) {
#line 2743 "src/parser.tr"
                            long long se = (sk + 1LL);
#line 2744 "src/parser.tr"
                            while (((se < _tr_str_lenv((fmt_spec))) && (_tr_str_char_at_codev((fmt_spec), se) != 125LL))) {
#line 2744 "src/parser.tr"
                                se = (se + 1LL);
                            }
#line 2745 "src/parser.tr"
                            if ((se >= _tr_str_lenv((fmt_spec)))) {
#line 2745 "src/parser.tr"
                                break;
                            }
#line 2746 "src/parser.tr"
                            TrStr sub_raw = _tr_str_slicev((fmt_spec), (sk + 1LL), se);
#line 2747 "src/parser.tr"
                            TrStr sub_src = _tr_str_stripv((sub_raw));
#line 2748 "src/parser.tr"
                            Lexer* slex = Lexer_init(sub_src);
#line 2749 "src/parser.tr"
                            List_Token* stoks = Lexer_tokenize(slex);
#line 2750 "src/parser.tr"
                            if ((stoks->len > 0LL)) {
#line 2751 "src/parser.tr"
                                Parser* sparser = Parser_init(stoks, slex->token_lines);
#line 2752 "src/parser.tr"
                                ({ __auto_type _ord_t1070 = (Parser_parse_expr(sparser)); List_ptr_append(fpart->spec_args, _ord_t1070); });
                                _tr_obj_release(sparser, _trdrop_Parser);
                            }
#line 2753 "src/parser.tr"
                            sk = (se + 1LL);
                            _tr_str_release(sub_raw);
                            _tr_str_release(sub_src);
                            _tr_obj_release(slex, _trdrop_Lexer);
                        } else {
#line 2755 "src/parser.tr"
                            sk = (sk + 1LL);
                        }
                    }
#line 2756 "src/parser.tr"
                    List_ptr_append(fl, _tr_obj_retain(fpart));
                } else {
#line 2758 "src/parser.tr"
                    List_ptr_append(fl, FStringPart_init_expr(e));
                }
                _tr_obj_release(parser, _trdrop_Parser);
            }
            _tr_str_release(expr_str);
            StringBuilder__tr_fn_free(expr_sb);
            _tr_obj_release(lexer, _trdrop_Lexer);
        } else if (((c == 92LL) && ((i + 1LL) < raw_blen))) {
#line 2760 "src/parser.tr"
            long long esc = ((long long)((*_TR_PTR_OFF(p, (i + 1LL)))));
#line 2761 "src/parser.tr"
            if ((esc == 110LL)) {
#line 2761 "src/parser.tr"
                StringBuilder_append_char(sb, 10LL);
            } else if ((esc == 116LL)) {
#line 2762 "src/parser.tr"
                StringBuilder_append_char(sb, 9LL);
            } else if ((esc == 114LL)) {
#line 2763 "src/parser.tr"
                StringBuilder_append_char(sb, 13LL);
            } else if ((esc == 92LL)) {
#line 2764 "src/parser.tr"
                StringBuilder_append_char(sb, 92LL);
            } else if ((esc == 39LL)) {
#line 2765 "src/parser.tr"
                StringBuilder_append_char(sb, 39LL);
            } else if ((esc == 34LL)) {
#line 2766 "src/parser.tr"
                StringBuilder_append_char(sb, 34LL);
            } else if ((esc == 48LL)) {
#line 2767 "src/parser.tr"
                StringBuilder_append_char(sb, 0LL);
            } else if (((((esc == 120LL) || (esc == 117LL)) || (esc == 85LL)) && _fstr_hex_ok(p, (i + 2LL), raw_blen, esc))) {
#line 2770 "src/parser.tr"
                long long fnd = 2LL;
#line 2771 "src/parser.tr"
                if ((esc == 117LL)) {
#line 2771 "src/parser.tr"
                    fnd = 4LL;
                }
#line 2772 "src/parser.tr"
                if ((esc == 85LL)) {
#line 2772 "src/parser.tr"
                    fnd = 8LL;
                }
#line 2773 "src/parser.tr"
                long long fhv = 0LL;
#line 2774 "src/parser.tr"
                long long fk = 0LL;
#line 2775 "src/parser.tr"
                while ((fk < fnd)) {
#line 2776 "src/parser.tr"
                    fhv = ((fhv * 16LL) + lex_hex_val(((long long)((*_TR_PTR_OFF(p, ((i + 2LL) + fk)))))));
#line 2777 "src/parser.tr"
                    fk = (fk + 1LL);
                }
#line 2778 "src/parser.tr"
                if ((esc == 120LL)) {
#line 2778 "src/parser.tr"
                    StringBuilder_append_char(sb, fhv);
                } else {
#line 2779 "src/parser.tr"
                    lex_append_utf8(sb, fhv);
                }
#line 2780 "src/parser.tr"
                i = (i + fnd);
            } else {
#line 2784 "src/parser.tr"
                StringBuilder_append_char(sb, 92LL);
#line 2785 "src/parser.tr"
                StringBuilder_append_char(sb, esc);
            }
#line 2786 "src/parser.tr"
            i = (i + 2LL);
        } else {
#line 2788 "src/parser.tr"
            StringBuilder_append_char(sb, c);
#line 2789 "src/parser.tr"
            i = (i + 1LL);
        }
    }
#line 2791 "src/parser.tr"
    if ((sb->buf->len > 0LL)) {
#line 2792 "src/parser.tr"
        ({ TrStr _ord_t1071 = (StringBuilder_to_owned(sb)); __auto_type _ord_t1072 = (sb->buf->len); List_ptr_append(fl, FStringPart_init_text(_ord_t1071, _ord_t1072)); _tr_str_release(_ord_t1071); });
    }
#line 2794 "src/parser.tr"
    StringBuilder__tr_fn_free(sb);
    return box_expr(Expr_ctor_EFString(fl));
}

__attribute__((hot)) long long Parser_nesting_too_deep(Parser* self) {
#line 2800 "src/parser.tr"
    long long depth = 0LL;
#line 2801 "src/parser.tr"
    long long indent = 0LL;
#line 2802 "src/parser.tr"
    long long run = 0LL;
#line 2803 "src/parser.tr"
    long long lam = 0LL;
#line 2804 "src/parser.tr"
    bool prev_colon = false;
#line 2805 "src/parser.tr"
    long long i = 0LL;
#line 2806 "src/parser.tr"
    while ((i < self->tokens->len)) {
#line 2807 "src/parser.tr"
        bool is_prefix = false;
#line 2808 "src/parser.tr"
        __auto_type _t1073 = List_Token_get(self->tokens, i);
        if (_t1073.tag == Token_KwLambda) {
#line 2810 "src/parser.tr"
            if (prev_colon) {
#line 2810 "src/parser.tr"
                lam = (lam + 1LL);
            } else {
#line 2811 "src/parser.tr"
                lam = 0LL;
            }
        } else if (_t1073.tag == Token_Colon) {
            /* pass */
        } else if ((_t1073.tag == Token_Newline || _t1073.tag == Token_Comma || _t1073.tag == Token_RParen || _t1073.tag == Token_RBracket || _t1073.tag == Token_RBrace)) {
            lam = 0LL;
        } else if (1) {
            __auto_type _ = _t1073;
            /* pass */
        }
#line 2815 "src/parser.tr"
        prev_colon = ({ __auto_type _ord_t1074 = (List_Token_get(self->tokens, i)); __auto_type _wr = ((_ord_t1074.tag == Token_make_Colon().tag)); _wr; });
#line 2816 "src/parser.tr"
        __auto_type _t1075 = List_Token_get(self->tokens, i);
        if ((_t1075.tag == Token_LParen || _t1075.tag == Token_LBracket || _t1075.tag == Token_LBrace)) {
#line 2818 "src/parser.tr"
            depth = (depth + 1LL);
        } else if ((_t1075.tag == Token_RParen || _t1075.tag == Token_RBracket || _t1075.tag == Token_RBrace)) {
#line 2820 "src/parser.tr"
            if ((depth > 0LL)) {
#line 2820 "src/parser.tr"
                depth = (depth - 1LL);
            }
        } else if (_t1075.tag == Token_Indent) {
#line 2822 "src/parser.tr"
            indent = (indent + 1LL);
        } else if (_t1075.tag == Token_Dedent) {
#line 2824 "src/parser.tr"
            if ((indent > 0LL)) {
#line 2824 "src/parser.tr"
                indent = (indent - 1LL);
            }
        } else if ((_t1075.tag == Token_Minus || _t1075.tag == Token_Tilde || _t1075.tag == Token_KwNot || _t1075.tag == Token_KwAwait || _t1075.tag == Token_Bang)) {
#line 2826 "src/parser.tr"
            is_prefix = true;
        } else if (1) {
            __auto_type _ = _t1075;
#line 2828 "src/parser.tr"
            /* pass */
        }
#line 2829 "src/parser.tr"
        if (is_prefix) {
#line 2829 "src/parser.tr"
            run = (run + 1LL);
        } else {
#line 2830 "src/parser.tr"
            run = 0LL;
        }
#line 2831 "src/parser.tr"
        if (((((depth > 120LL) || (indent > 100LL)) || (run > 120LL)) || (lam > 100LL))) {
#line 2831 "src/parser.tr"
            return i;
        }
#line 2832 "src/parser.tr"
        i = (i + 1LL);
    }
#line 2833 "src/parser.tr"
    return (-1LL);
}

__attribute__((hot)) Program* Parser_parse_program(Parser* self) {
#line 2836 "src/parser.tr"
    Program* prog = Program_init();
#line 2837 "src/parser.tr"
    long long deep_at = Parser_nesting_too_deep(self);
#line 2838 "src/parser.tr"
    if ((deep_at >= 0LL)) {
#line 2839 "src/parser.tr"
        self->pos = deep_at;
#line 2840 "src/parser.tr"
        Parser_emit_diag(self, _tr_str_lit_len("this construct is nested too deeply", 35LL), _tr_str_lit_len("the compiler supports at most 120 nested brackets, 100 nested blocks or 120 chained prefix operators - split the expression or move the inner part into a helper function.", 170LL));
#line 2841 "src/parser.tr"
        self->pos = self->tokens->len;
#line 2842 "src/parser.tr"
        return prog;
    }
#line 2845 "src/parser.tr"
    long long ue_saved = self->pos;
#line 2846 "src/parser.tr"
    long long ue = 0LL;
#line 2847 "src/parser.tr"
    while ((ue < self->tokens->len)) {
#line 2848 "src/parser.tr"
        __auto_type _t1076 = List_Token_get(self->tokens, ue);
        if (_t1076.tag == Token_Error) {
            __auto_type uem = _t1076.data.Error.msg;
#line 2850 "src/parser.tr"
            if (_tr_str_eqv((uem), (_tr_str_lit_len("?", 1LL)))) {
#line 2851 "src/parser.tr"
                self->pos = ue;
#line 2852 "src/parser.tr"
                Parser_emit_diag(self, _tr_str_lit_len("[LEX-2] unexpected character in the source", 42LL), _tr_str_lit_len("remove it, or check the encoding (a stray byte from a bad copy/paste is the usual cause); only identifiers, operators and punctuation may appear outside strings and comments.", 174LL));
            }
        } else if (1) {
            __auto_type _ = _t1076;
            /* pass */
        }
#line 2854 "src/parser.tr"
        ue = (ue + 1LL);
    }
#line 2855 "src/parser.tr"
    self->pos = ue_saved;
#line 2856 "src/parser.tr"
    Parser_skip_newlines_and_indent(self);
#line 2857 "src/parser.tr"
    while ((!Parser_at_end(self))) {
#line 2862 "src/parser.tr"
        bool sk = true;
#line 2863 "src/parser.tr"
        while (sk) {
#line 2864 "src/parser.tr"
            sk = false;
#line 2865 "src/parser.tr"
            __auto_type _t1077 = Parser_peek(self);
            if ((_t1077.tag == Token_Newline || _t1077.tag == Token_Dedent)) {
#line 2867 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2868 "src/parser.tr"
                sk = true;
            } else if (_t1077.tag == Token_Indent) {
#line 2870 "src/parser.tr"
                Parser_emit_diag(self, _tr_str_lit_len("unexpected indentation", 22LL), _tr_str_lit_len("this line is indented but no block was opened above it (a statement ending in ':' and its own line) — remove the extra indentation.", 133LL));
#line 2871 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2872 "src/parser.tr"
                sk = true;
            } else if (1) {
                __auto_type _ = _t1077;
#line 2874 "src/parser.tr"
                /* pass */
            }
        }
#line 2875 "src/parser.tr"
        if ((!Parser_at_end(self))) {
#line 2876 "src/parser.tr"
            ({ __auto_type _ord_t1078 = (Parser_cur_line(self)); List_i64_append(self->decl_lines, _ord_t1078); });
#line 2877 "src/parser.tr"
            Program_push(prog, Parser_parse_decl(self));
        }
    }
#line 2878 "src/parser.tr"
    return prog;
}

__attribute__((hot)) Decl* Parser_parse_decl(Parser* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 2881 "src/parser.tr"
    List_ptr* decorators = (void*)List_ptr_new();
#line 2882 "src/parser.tr"
    while (({ __auto_type _ord_t1079 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1079.tag == Token_make_At().tag)); _wr; })) {
#line 2883 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2884 "src/parser.tr"
        TrStr name = Parser_consume_ident(self);
#line 2885 "src/parser.tr"
        Decorator* d = Decorator_init(name);
#line 2886 "src/parser.tr"
        if (({ __auto_type _ord_t1080 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1080.tag == Token_make_LParen().tag)); _wr; })) {
#line 2887 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2888 "src/parser.tr"
            { void* _cfn_t1082 = (void*)(((List_ptr*)_tr_coll_retain(Parser_parse_arg_list(self)))); void* _cfo_t1082 = (void*)(d->args); d->args = (List_ptr*)_cfn_t1082; _tr_ar_coll(_cfo_t1082, ({ static const _TrDropDesc _tdd_t1081 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1081; })); }
        }
#line 2889 "src/parser.tr"
        List_ptr_append(decorators, _tr_obj_retain(d));
#line 2890 "src/parser.tr"
        Parser_expect_newline(self);
        _tr_str_release(name);
        _tr_obj_release(d, _trdrop_Decorator);
    }
#line 2892 "src/parser.tr"
    bool is_public = false;
#line 2893 "src/parser.tr"
    bool is_export = false;
#line 2896 "src/parser.tr"
    bool _scan_mods = true;
#line 2897 "src/parser.tr"
    while (_scan_mods) {
#line 2898 "src/parser.tr"
        _scan_mods = false;
#line 2899 "src/parser.tr"
        __auto_type _t1083 = Parser_peek(self);
        if (_t1083.tag == Token_KwPub) {
#line 2901 "src/parser.tr"
            is_public = true;
#line 2902 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2903 "src/parser.tr"
            _scan_mods = true;
        } else if (_t1083.tag == Token_KwExport) {
#line 2905 "src/parser.tr"
            is_export = true;
#line 2906 "src/parser.tr"
            is_public = true;
#line 2907 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2908 "src/parser.tr"
            _scan_mods = true;
        } else if (1) {
            __auto_type _ = _t1083;
#line 2910 "src/parser.tr"
            /* pass */
        }
    }
#line 2911 "src/parser.tr"
    __auto_type _t1084 = Parser_peek(self);
    if (_t1084.tag == Token_KwFrom) {
#line 2913 "src/parser.tr"
        Decl* _trret66 = Parser_parse_from_import(self);
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return _trret66;
    } else if (_t1084.tag == Token_KwImport) {
#line 2915 "src/parser.tr"
        Decl* _trret67 = Parser_parse_import(self);
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return _trret67;
    } else if (_t1084.tag == Token_Ident) {
        __auto_type type_kw = _t1084.data.Ident.name;
#line 2918 "src/parser.tr"
        if (_tr_str_eqv((type_kw), (_tr_str_lit_len("type", 4LL)))) {
#line 2919 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2920 "src/parser.tr"
            TrStr alias_name = Parser_consume_ident(self);
#line 2921 "src/parser.tr"
            if (({ __auto_type _ord_t1085 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1085.tag == Token_make_Eq().tag)); _wr; })) {
#line 2922 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2923 "src/parser.tr"
                AstType* target_ty = Parser_parse_type(self);
#line 2924 "src/parser.tr"
                Parser_expect_newline(self);
#line 2925 "src/parser.tr"
                Decl* _trret68 = box_decl(Decl_ctor_DTypeAlias(alias_name, box_asttype(target_ty)));
                _tr_str_release(alias_name);
                List_ptr_free_obj(decorators, _trdrop_Decorator);
                return _trret68;
            }
        }
    } else if (_t1084.tag == Token_KwDef) {
#line 2927 "src/parser.tr"
        long long _fline = Parser_cur_line(self);
#line 2928 "src/parser.tr"
        long long _fpos = (self->pos + 1LL);
#line 2929 "src/parser.tr"
        FunctionDef* f = Parser_parse_function_def(self, false);
#line 2930 "src/parser.tr"
        if (((f->body->stmts->len == 0LL) && (!_tr_str_eqv((f->name), (_tr_str_lit_len("", 0LL)))))) {
#line 2933 "src/parser.tr"
            long long _fend = self->pos;
#line 2934 "src/parser.tr"
            self->pos = _fpos;
#line 2935 "src/parser.tr"
            ({ TrStr _at_t1086 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("function '", 10LL)), (f->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' has no body", 13LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t1086, _tr_str_lit_len("add ':' and an indented body (use 'pass' for an empty one), or declare it inside an 'extern \"C\":' block if it is defined in C.", 126LL)); _tr_str_release(_at_t1086); });
#line 2936 "src/parser.tr"
            self->pos = _fend;
        }
#line 2937 "src/parser.tr"
        f->line = _fline;
#line 2938 "src/parser.tr"
        f->is_public = is_public;
#line 2939 "src/parser.tr"
        f->is_export = is_export;
#line 2940 "src/parser.tr"
        { void* _cfn_t1089 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1089 = (void*)(f->decorators); f->decorators = (List_ptr*)_cfn_t1089; _tr_ar_coll(_cfo_t1089, ({ static const _TrDropDesc _tdd_t1087 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1088 = {_TR_DK_LIST_PTR, &_tdd_t1087, 0}; &_tdd_t1088; })); }
#line 2941 "src/parser.tr"
        Decl* _trret69 = box_decl(Decl_ctor_DFunction(f));
        _tr_obj_release(f, _trdrop_FunctionDef);
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return _trret69;
    } else if (_t1084.tag == Token_KwClass) {
#line 2943 "src/parser.tr"
        long long _cline = Parser_cur_line(self);
#line 2944 "src/parser.tr"
        Decl* c_ptr = Parser_parse_class_decl(self);
#line 2945 "src/parser.tr"
        __auto_type _t1090 = (*c_ptr);
        if (_t1090.tag == Decl_DClass) {
            __auto_type c = _t1090.data.DClass.cls;
#line 2947 "src/parser.tr"
            c->line = _cline;
#line 2948 "src/parser.tr"
            c->is_public = is_public;
#line 2955 "src/parser.tr"
            bool _is_vt = false;
#line 2956 "src/parser.tr"
            long long _dvi = 0LL;
#line 2957 "src/parser.tr"
            while ((_dvi < decorators->len)) {
#line 2958 "src/parser.tr"
                TrStr _dvn = _tr_str_retain(((Decorator*)List_ptr_get(decorators, _dvi))->name);
#line 2959 "src/parser.tr"
                if ((((_tr_str_eqv((_dvn), (_tr_str_lit_len("value_type", 10LL))) || _tr_str_eqv((_dvn), (_tr_str_lit_len("packed", 6LL)))) || _tr_str_eqv((_dvn), (_tr_str_lit_len("aligned", 7LL)))) || _tr_str_eqv((_dvn), (_tr_str_lit_len("union", 5LL))))) {
#line 2959 "src/parser.tr"
                    _is_vt = true;
                }
#line 2960 "src/parser.tr"
                _dvi = (_dvi + 1LL);
                _tr_str_release(_dvn);
            }
#line 2961 "src/parser.tr"
            c->is_class = (!_is_vt);
#line 2962 "src/parser.tr"
            { void* _cfn_t1093 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1093 = (void*)(c->decorators); c->decorators = (List_ptr*)_cfn_t1093; _tr_ar_coll(_cfo_t1093, ({ static const _TrDropDesc _tdd_t1091 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1092 = {_TR_DK_LIST_PTR, &_tdd_t1091, 0}; &_tdd_t1092; })); }
#line 2963 "src/parser.tr"
            /* unsafe block */
#line 2963 "src/parser.tr"
            (*c_ptr = Decl_ctor_DClass(c));
        } else if (1) {
            __auto_type _ = _t1090;
#line 2965 "src/parser.tr"
            /* pass */
        }
#line 2966 "src/parser.tr"
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return c_ptr;
    } else if (_t1084.tag == Token_KwEnum) {
#line 2968 "src/parser.tr"
        long long _eline = Parser_cur_line(self);
#line 2969 "src/parser.tr"
        Decl* e_ptr = Parser_parse_enum_decl(self);
#line 2970 "src/parser.tr"
        __auto_type _t1094 = (*e_ptr);
        if (_t1094.tag == Decl_DEnum) {
            __auto_type e = _t1094.data.DEnum.enm;
#line 2972 "src/parser.tr"
            e->line = _eline;
#line 2973 "src/parser.tr"
            e->is_public = is_public;
#line 2974 "src/parser.tr"
            { void* _cfn_t1097 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1097 = (void*)(e->decorators); e->decorators = (List_ptr*)_cfn_t1097; _tr_ar_coll(_cfo_t1097, ({ static const _TrDropDesc _tdd_t1095 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1096 = {_TR_DK_LIST_PTR, &_tdd_t1095, 0}; &_tdd_t1096; })); }
#line 2975 "src/parser.tr"
            /* unsafe block */
#line 2975 "src/parser.tr"
            (*e_ptr = Decl_ctor_DEnum(e));
        } else if (1) {
            __auto_type _ = _t1094;
#line 2977 "src/parser.tr"
            /* pass */
        }
#line 2978 "src/parser.tr"
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return e_ptr;
    } else if (_t1084.tag == Token_KwInterface) {
#line 2980 "src/parser.tr"
        long long _iline = Parser_cur_line(self);
#line 2981 "src/parser.tr"
        Decl* i_ptr = Parser_parse_interface_decl(self);
#line 2982 "src/parser.tr"
        __auto_type _t1098 = (*i_ptr);
        if (_t1098.tag == Decl_DInterface) {
            __auto_type i = _t1098.data.DInterface.iface;
#line 2984 "src/parser.tr"
            i->line = _iline;
#line 2985 "src/parser.tr"
            i->is_public = is_public;
#line 2986 "src/parser.tr"
            { void* _cfn_t1101 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1101 = (void*)(i->decorators); i->decorators = (List_ptr*)_cfn_t1101; _tr_ar_coll(_cfo_t1101, ({ static const _TrDropDesc _tdd_t1099 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1100 = {_TR_DK_LIST_PTR, &_tdd_t1099, 0}; &_tdd_t1100; })); }
#line 2987 "src/parser.tr"
            /* unsafe block */
#line 2987 "src/parser.tr"
            (*i_ptr = Decl_ctor_DInterface(i));
        } else if (1) {
            __auto_type _ = _t1098;
#line 2989 "src/parser.tr"
            /* pass */
        }
#line 2990 "src/parser.tr"
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return i_ptr;
    } else if (_t1084.tag == Token_KwExtend) {
#line 2992 "src/parser.tr"
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return Parser_parse_extend_decl(self);
    } else if (_t1084.tag == Token_KwDecorator) {
#line 2994 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2995 "src/parser.tr"
        long long _dl = Parser_cur_line(self);
#line 2996 "src/parser.tr"
        FunctionDef* _df = Parser_parse_function_def(self, false);
#line 2997 "src/parser.tr"
        _df->line = _dl;
#line 2998 "src/parser.tr"
        _df->is_public = is_public;
#line 2999 "src/parser.tr"
        Decl* _trret70 = box_decl(Decl_ctor_DDecoratorDef(_df));
        _tr_obj_release(_df, _trdrop_FunctionDef);
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return _trret70;
    } else if (_t1084.tag == Token_KwMacro) {
#line 3004 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3005 "src/parser.tr"
        long long _ml = Parser_cur_line(self);
#line 3006 "src/parser.tr"
        FunctionDef* _mf = Parser_parse_function_def(self, false);
#line 3007 "src/parser.tr"
        _mf->line = _ml;
#line 3008 "src/parser.tr"
        _mf->is_public = is_public;
#line 3009 "src/parser.tr"
        _mf->is_macro = true;
#line 3010 "src/parser.tr"
        Decl* _trret71 = box_decl(Decl_ctor_DDecoratorDef(_mf));
        _tr_obj_release(_mf, _trdrop_FunctionDef);
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return _trret71;
    } else if (_t1084.tag == Token_KwExtern) {
#line 3012 "src/parser.tr"
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return Parser_parse_extern_decl(self);
    } else if (_t1084.tag == Token_KwAsync) {
#line 3014 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3015 "src/parser.tr"
        __auto_type _t1102 = Parser_peek(self);
        if (_t1102.tag == Token_KwDef) {
#line 3017 "src/parser.tr"
            FunctionDef* f = Parser_parse_function_def(self, false);
#line 3018 "src/parser.tr"
            f->is_async = true;
#line 3019 "src/parser.tr"
            f->is_public = is_public;
#line 3020 "src/parser.tr"
            f->is_export = is_export;
#line 3021 "src/parser.tr"
            { void* _cfn_t1105 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1105 = (void*)(f->decorators); f->decorators = (List_ptr*)_cfn_t1105; _tr_ar_coll(_cfo_t1105, ({ static const _TrDropDesc _tdd_t1103 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1104 = {_TR_DK_LIST_PTR, &_tdd_t1103, 0}; &_tdd_t1104; })); }
#line 3022 "src/parser.tr"
            Decl* _trret72 = box_decl(Decl_ctor_DFunction(f));
            _tr_obj_release(f, _trdrop_FunctionDef);
            List_ptr_free_obj(decorators, _trdrop_Decorator);
            return _trret72;
        } else if (1) {
            __auto_type _ = _t1102;
#line 3024 "src/parser.tr"
            /* pass */
        }
    } else if (1) {
        __auto_type _ = _t1084;
#line 3026 "src/parser.tr"
        /* pass */
    }
#line 3027 "src/parser.tr"
    Stmt* tl_stmt = Parser_parse_stmt(self);
#line 3028 "src/parser.tr"
    if ((is_public && (((unsigned long long)(tl_stmt)) != ((unsigned long long)(0LL))))) {
#line 3029 "src/parser.tr"
        __auto_type _t1106 = (*tl_stmt);
        if (_t1106.tag == Stmt_SLet) {
            __auto_type pg_name = _t1106.data.SLet.name;
            List_TrStr_append(self->pub_globals, pg_name);
        } else if (_t1106.tag == Stmt_SAssign) {
            __auto_type pg_t = _t1106.data.SAssign.target;
#line 3032 "src/parser.tr"
            __auto_type _t1107 = (*pg_t);
            if (_t1107.tag == Expr_EIdent) {
                __auto_type pg_n = _t1107.data.EIdent.name;
                List_TrStr_append(self->pub_globals, pg_n);
            } else if (1) {
                __auto_type _ = _t1107;
                /* pass */
            }
        } else if (1) {
            __auto_type _ = _t1106;
            /* pass */
        }
    }
#line 3036 "src/parser.tr"
    List_ptr_free_obj(decorators, _trdrop_Decorator);
    return box_decl(Decl_ctor_DTopLevelStmt(tl_stmt));
}

__attribute__((hot)) Decl* Parser_parse_from_import(Parser* self) {
#line 3049 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3050 "src/parser.tr"
    TrStr path = Parser_consume_module_ident(self);
#line 3051 "src/parser.tr"
    while (({ __auto_type _ord_t1108 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1108.tag == Token_make_Dot().tag)); _wr; })) {
#line 3052 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3053 "src/parser.tr"
        ({ TrStr _ap_t1109 = (_tr_str_lit_len(".", 1LL)); TrStr _ap_t1110 = (Parser_consume_module_ident(self)); _tr_str_append(&path, _ap_t1109); _tr_str_append(&path, _ap_t1110); _tr_str_release(_ap_t1110); });
    }
#line 3054 "src/parser.tr"
    __auto_type _t1111 = Parser_peek(self);
    if (_t1111.tag == Token_KwImport) {
#line 3056 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1111;
#line 3058 "src/parser.tr"
        /* pass */
    }
#line 3059 "src/parser.tr"
    List_ptr* il = (void*)List_ptr_new();
#line 3060 "src/parser.tr"
    bool multi = false;
#line 3061 "src/parser.tr"
    __auto_type _t1112 = Parser_peek(self);
    if ((_t1112.tag == Token_LParen || _t1112.tag == Token_LBracket)) {
#line 3063 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3064 "src/parser.tr"
        multi = true;
    } else if (1) {
        __auto_type _ = _t1112;
#line 3066 "src/parser.tr"
        /* pass */
    }
#line 3067 "src/parser.tr"
    bool going = true;
#line 3068 "src/parser.tr"
    while (going) {
#line 3071 "src/parser.tr"
        if (multi) {
#line 3072 "src/parser.tr"
            Parser_skip_newlines_and_indent(self);
        } else {
#line 3074 "src/parser.tr"
            Parser_skip_newlines(self);
        }
#line 3075 "src/parser.tr"
        __auto_type _t1113 = Parser_peek(self);
        if ((_t1113.tag == Token_RParen || _t1113.tag == Token_RBracket || _t1113.tag == Token_Eof)) {
#line 3077 "src/parser.tr"
            going = false;
        } else if ((_t1113.tag == Token_Newline || _t1113.tag == Token_Dedent)) {
#line 3079 "src/parser.tr"
            if ((!multi)) {
#line 3080 "src/parser.tr"
                going = false;
            }
        } else if (1) {
            __auto_type _ = _t1113;
#line 3082 "src/parser.tr"
            /* pass */
        }
#line 3083 "src/parser.tr"
        if (going) {
#line 3087 "src/parser.tr"
            if (({ __auto_type _ord_t1114 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1114.tag == Token_make_Star().tag)); _wr; })) {
#line 3088 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3089 "src/parser.tr"
                List_ptr_append(il, ImportItem_init(_tr_str_lit_len("*", 1LL)));
#line 3090 "src/parser.tr"
                if (({ __auto_type _ord_t1115 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1115.tag == Token_make_Comma().tag)); _wr; })) {
#line 3091 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                } else if ((!multi)) {
#line 3093 "src/parser.tr"
                    going = false;
                }
            } else {
#line 3095 "src/parser.tr"
                TrStr item_name = Parser_consume_ident(self);
#line 3096 "src/parser.tr"
                if ((!_tr_str_eqv((item_name), (_tr_str_lit_len("", 0LL))))) {
#line 3097 "src/parser.tr"
                    ImportItem* item = ImportItem_init(item_name);
#line 3099 "src/parser.tr"
                    if (({ __auto_type _ord_t1116 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1116.tag == Token_make_KwAs().tag)); _wr; })) {
#line 3100 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
#line 3101 "src/parser.tr"
                        TrStr _sfo_t1117 = item->alias;
                        item->alias = Parser_consume_ident(self);
                        _tr_str_release(_sfo_t1117);
#line 3102 "src/parser.tr"
                        if ((!_tr_str_eqv((item->alias), (_tr_str_lit_len("", 0LL))))) {
#line 3105 "src/parser.tr"
                            _tr_dict_set_str(self->import_aliases, _tr_strz(item->alias), _tr_str_box(_tr_str_retain(item->name)));
                        }
                    }
#line 3106 "src/parser.tr"
                    List_ptr_append(il, _tr_obj_retain(item));
#line 3107 "src/parser.tr"
                    if (({ __auto_type _ord_t1118 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1118.tag == Token_make_Comma().tag)); _wr; })) {
#line 3108 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    } else if ((!multi)) {
#line 3110 "src/parser.tr"
                        going = false;
                    }
                } else {
#line 3112 "src/parser.tr"
                    going = false;
                }
            }
        }
    }
#line 3114 "src/parser.tr"
    if (multi) {
#line 3115 "src/parser.tr"
        __auto_type _t1119 = Parser_peek(self);
        if ((_t1119.tag == Token_RParen || _t1119.tag == Token_RBracket)) {
#line 3117 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1119;
#line 3119 "src/parser.tr"
            /* pass */
        }
    }
#line 3120 "src/parser.tr"
    Parser_expect_newline(self);
#line 3121 "src/parser.tr"
    Decl* _trret73 = box_decl(Decl_ctor_DFromImport(path, il));
    _tr_str_release(path);
    return _trret73;
}

__attribute__((hot)) Decl* Parser_parse_import(Parser* self) {
#line 3124 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3125 "src/parser.tr"
    TrStr path = Parser_consume_module_ident(self);
#line 3126 "src/parser.tr"
    while (({ __auto_type _ord_t1120 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1120.tag == Token_make_Dot().tag)); _wr; })) {
#line 3127 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3130 "src/parser.tr"
        if (({ __auto_type _ord_t1121 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1121.tag == Token_make_Star().tag)); _wr; })) {
#line 3131 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3132 "src/parser.tr"
            Parser_expect_newline(self);
#line 3133 "src/parser.tr"
            List_ptr* ils = (void*)List_ptr_new();
#line 3134 "src/parser.tr"
            List_ptr_append(ils, ImportItem_init(_tr_str_lit_len("*", 1LL)));
#line 3135 "src/parser.tr"
            Decl* _trret74 = box_decl(Decl_ctor_DFromImport(path, ils));
            _tr_str_release(path);
            return _trret74;
        }
#line 3136 "src/parser.tr"
        ({ TrStr _ap_t1122 = (_tr_str_lit_len(".", 1LL)); TrStr _ap_t1123 = (Parser_consume_module_ident(self)); _tr_str_append(&path, _ap_t1122); _tr_str_append(&path, _ap_t1123); _tr_str_release(_ap_t1123); });
    }
#line 3137 "src/parser.tr"
    TrStr alias = _tr_str_lit_len("", 0LL);
#line 3138 "src/parser.tr"
    if (({ __auto_type _ord_t1124 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1124.tag == Token_make_KwAs().tag)); _wr; })) {
#line 3139 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3140 "src/parser.tr"
        TrStr _strtmp_t1125 = Parser_consume_ident(self);
        _tr_str_release(alias);
        alias = _strtmp_t1125;
    }
#line 3141 "src/parser.tr"
    Parser_expect_newline(self);
#line 3142 "src/parser.tr"
    Decl* _trret75 = box_decl(Decl_ctor_DImport(path, alias));
    _tr_str_release(path);
    _tr_str_release(alias);
    return _trret75;
}

__attribute__((hot)) void Parser_parse_generic_bound(Parser* self, TrStr gname, List_ptr* constraints) {
#line 3148 "src/parser.tr"
    if (({ __auto_type _ord_t1126 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1126.tag == Token_make_Colon().tag)); _wr; })) {
#line 3149 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3150 "src/parser.tr"
        GenericConstraint* gc = GenericConstraint_init(gname);
#line 3151 "src/parser.tr"
        ({ __auto_type _ord_t1127 = (box_asttype(Parser_parse_type(self))); List_ptr_append(gc->bounds, _ord_t1127); });
#line 3152 "src/parser.tr"
        while (({ __auto_type _ord_t1128 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1128.tag == Token_make_Plus().tag)); _wr; })) {
#line 3153 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3154 "src/parser.tr"
            ({ __auto_type _ord_t1129 = (box_asttype(Parser_parse_type(self))); List_ptr_append(gc->bounds, _ord_t1129); });
        }
#line 3155 "src/parser.tr"
        List_ptr_append(constraints, _tr_obj_retain(gc));
    }
}

__attribute__((hot)) FunctionDef* Parser_parse_function_def(Parser* self, bool is_method) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 3158 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3159 "src/parser.tr"
    if ((!is_method)) {
#line 3160 "src/parser.tr"
        __auto_type _t1130 = Parser_peek(self);
        if (_t1130.tag == Token_Ident) {
            __auto_type _ = _t1130.data.Ident.name;
            /* pass */
        } else if (1) {
            __auto_type _ = _t1130;
#line 3163 "src/parser.tr"
            Parser_emit_diag(self, _tr_str_lit_len("expected a function name after 'def'", 36LL), _tr_str_lit_len("write 'def name(params) -> Type:' - the name must be an identifier, not a keyword or symbol.", 92LL));
        }
    }
#line 3164 "src/parser.tr"
    TrStr name = ((is_method) ? (({
#line 3164 "src/parser.tr"
__auto_type _dores = (Parser_consume_method_ident(self));
_dores;
})) : (({
#line 3164 "src/parser.tr"
__auto_type _dores = (Parser_consume_ident(self));
_dores;
})));
#line 3165 "src/parser.tr"
    FunctionDef* f = FunctionDef_init(name);
#line 3166 "src/parser.tr"
    if (({ __auto_type _ord_t1131 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1131.tag == Token_make_LBracket().tag)); _wr; })) {
#line 3167 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3168 "src/parser.tr"
        while ((((({ __auto_type _ord_t1132 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1132.tag != Token_make_RBracket().tag)); _wr; }) && ({ __auto_type _ord_t1133 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1133.tag != Token_make_Eof().tag)); _wr; })) && ({ __auto_type _ord_t1134 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1134.tag != Token_make_Newline().tag)); _wr; })) && ({ __auto_type _ord_t1135 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1135.tag != Token_make_LParen().tag)); _wr; }))) {
#line 3169 "src/parser.tr"
            TrStr _gpn = Parser_consume_ident(self);
#line 3170 "src/parser.tr"
            if (_tr_str_eqv((_gpn), (_tr_str_lit_len("", 0LL)))) {
#line 3171 "src/parser.tr"
                Parser_emit_diag(self, _tr_str_lit_len("expected a generic parameter name", 33LL), _tr_str_lit_len("write generics as 'def f[T](...)'.", 34LL));
#line 3172 "src/parser.tr"
                _tr_str_release(_gpn);
                break;
            }
#line 3173 "src/parser.tr"
            List_TrStr_append(f->generics, _gpn);
#line 3174 "src/parser.tr"
            Parser_parse_generic_bound(self, _gpn, f->constraints);
#line 3175 "src/parser.tr"
            if (({ __auto_type _ord_t1136 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1136.tag == Token_make_Comma().tag)); _wr; })) {
#line 3176 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
            _tr_str_release(_gpn);
        }
#line 3177 "src/parser.tr"
        if (({ __auto_type _ord_t1137 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1137.tag == Token_make_RBracket().tag)); _wr; })) {
#line 3178 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else {
#line 3180 "src/parser.tr"
            ({ TrStr _at_t1138 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '[' in the generic parameter list of '", 47LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t1138, _tr_str_lit_len("add the matching ']'.", 21LL)); _tr_str_release(_at_t1138); });
        }
    }
#line 3181 "src/parser.tr"
    if (({ __auto_type _ord_t1139 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1139.tag == Token_make_LParen().tag)); _wr; })) {
#line 3182 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3183 "src/parser.tr"
        { void* _cfn_t1142 = (void*)(((List_ptr*)_tr_coll_retain(Parser_parse_param_list(self)))); void* _cfo_t1142 = (void*)(f->params); f->params = (List_ptr*)_cfn_t1142; _tr_ar_coll(_cfo_t1142, ({ static const _TrDropDesc _tdd_t1140 = {_TR_DK_OBJ, 0, _trdrop_Param}; static const _TrDropDesc _tdd_t1141 = {_TR_DK_LIST_PTR, &_tdd_t1140, 0}; &_tdd_t1141; })); }
#line 3184 "src/parser.tr"
        Parser_close_params(self);
    }
#line 3185 "src/parser.tr"
    __auto_type _t1143 = Parser_peek(self);
    if (_t1143.tag == Token_KwThrows) {
#line 3187 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3188 "src/parser.tr"
        f->throws_ty = box_asttype(Parser_parse_type(self));
    } else if (1) {
        __auto_type _ = _t1143;
#line 3190 "src/parser.tr"
        /* pass */
    }
#line 3191 "src/parser.tr"
    if (({ __auto_type _ord_t1144 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1144.tag == Token_make_Arrow().tag)); _wr; })) {
#line 3192 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3193 "src/parser.tr"
        AstType* ret_t = Parser_parse_type(self);
#line 3194 "src/parser.tr"
        if (({ __auto_type _ord_t1145 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1145.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3198 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3199 "src/parser.tr"
            ret_t->from_param = Parser_consume_ident(self);
#line 3200 "src/parser.tr"
            ({ TrStr _apt_t1146 = _tr_str_retain(ret_t->from_param); List_TrStr_append(ret_t->from_regions, _apt_t1146); _tr_str_release(_apt_t1146); });
#line 3201 "src/parser.tr"
            while (({ __auto_type _ord_t1147 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1147.tag == Token_make_Comma().tag)); _wr; })) {
#line 3202 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3203 "src/parser.tr"
                TrStr rgn2 = Parser_consume_ident(self);
#line 3204 "src/parser.tr"
                ret_t->from_param = ({ TrStr _tr_cl = (_tr_strx_concatv((ret_t->from_param), (_tr_str_lit_len(",", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (rgn2)); _tr_str_release(_tr_cl); _tr_cres; });
#line 3205 "src/parser.tr"
                List_TrStr_append(ret_t->from_regions, rgn2);
                _tr_str_release(rgn2);
            }
        }
#line 3206 "src/parser.tr"
        f->ret_ty = box_asttype(ret_t);
    }
#line 3214 "src/parser.tr"
    bool w_is = false;
#line 3215 "src/parser.tr"
    __auto_type _t1148 = Parser_peek(self);
    if (_t1148.tag == Token_Ident) {
        __auto_type wkw0 = _t1148.data.Ident.name;
#line 3217 "src/parser.tr"
        if (_tr_str_eqv((wkw0), (_tr_str_lit_len("where", 5LL)))) {
#line 3217 "src/parser.tr"
            w_is = true;
        }
    } else if (1) {
        __auto_type _ = _t1148;
        /* pass */
    }
#line 3219 "src/parser.tr"
    if (((!w_is) && ({ __auto_type _ord_t1149 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1149.tag == Token_make_Newline().tag)); _wr; }))) {
#line 3223 "src/parser.tr"
        long long scan = self->pos;
#line 3224 "src/parser.tr"
        bool scanning = true;
#line 3225 "src/parser.tr"
        while (scanning) {
#line 3226 "src/parser.tr"
            __auto_type _t1150 = List_Token_get(self->tokens, scan);
            if ((_t1150.tag == Token_Newline || _t1150.tag == Token_Indent)) {
#line 3228 "src/parser.tr"
                scan = (scan + 1LL);
            } else if (1) {
                __auto_type _ = _t1150;
#line 3230 "src/parser.tr"
                scanning = false;
            }
        }
#line 3231 "src/parser.tr"
        __auto_type _t1151 = List_Token_get(self->tokens, scan);
        if (_t1151.tag == Token_Ident) {
            __auto_type wkw1 = _t1151.data.Ident.name;
#line 3233 "src/parser.tr"
            if (_tr_str_eqv((wkw1), (_tr_str_lit_len("where", 5LL)))) {
#line 3234 "src/parser.tr"
                w_is = true;
#line 3235 "src/parser.tr"
                self->pos = scan;
            }
        } else if (1) {
            __auto_type _ = _t1151;
            /* pass */
        }
    }
#line 3237 "src/parser.tr"
    if (w_is) {
#line 3238 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3239 "src/parser.tr"
        bool w_paren = false;
#line 3240 "src/parser.tr"
        if (({ __auto_type _ord_t1152 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1152.tag == Token_make_LParen().tag)); _wr; })) {
#line 3241 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3242 "src/parser.tr"
            w_paren = true;
#line 3243 "src/parser.tr"
            Parser_skip_newlines_and_indent(self);
        }
#line 3244 "src/parser.tr"
        bool w_more = true;
#line 3245 "src/parser.tr"
        while (w_more) {
#line 3246 "src/parser.tr"
            if (w_paren) {
#line 3246 "src/parser.tr"
                Parser_skip_newlines_and_indent(self);
            }
#line 3247 "src/parser.tr"
            if ((w_paren && ({ __auto_type _ord_t1153 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1153.tag == Token_make_RParen().tag)); _wr; }))) {
#line 3248 "src/parser.tr"
                w_more = false;
            } else {
#line 3250 "src/parser.tr"
                TrStr w_a = Parser_consume_ident(self);
#line 3251 "src/parser.tr"
                TrStr w_kw = Parser_consume_ident(self);
#line 3252 "src/parser.tr"
                TrStr w_b = Parser_consume_ident(self);
#line 3253 "src/parser.tr"
                List_TrStr_append(f->outlives_a, w_a);
#line 3254 "src/parser.tr"
                List_TrStr_append(f->outlives_b, w_b);
#line 3255 "src/parser.tr"
                if (w_paren) {
#line 3255 "src/parser.tr"
                    Parser_skip_newlines_and_indent(self);
                }
#line 3256 "src/parser.tr"
                if ((w_paren && ({ __auto_type _ord_t1154 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1154.tag == Token_make_Comma().tag)); _wr; }))) {
#line 3257 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                } else {
#line 3259 "src/parser.tr"
                    w_more = false;
                }
            }
        }
#line 3260 "src/parser.tr"
        if (w_paren) {
#line 3261 "src/parser.tr"
            Parser_skip_newlines_and_indent(self);
#line 3262 "src/parser.tr"
            if (({ __auto_type _ord_t1155 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1155.tag == Token_make_RParen().tag)); _wr; })) {
#line 3263 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
        }
    }
#line 3264 "src/parser.tr"
    if (({ __auto_type _ord_t1156 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1156.tag == Token_make_Colon().tag)); _wr; })) {
#line 3265 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3266 "src/parser.tr"
        f->body = Parser_parse_block(self);
    } else {
#line 3268 "src/parser.tr"
        if (((({ __auto_type _ord_t1157 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1157.tag == Token_make_Newline().tag)); _wr; }) && ((self->pos + 1LL) < self->tokens->len)) && ({ __auto_type _ord_t1158 = (List_Token_get(self->tokens, (self->pos + 1LL))); __auto_type _wr = ((_ord_t1158.tag == Token_make_Indent().tag)); _wr; }))) {
#line 3269 "src/parser.tr"
            ({ TrStr _at_t1159 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("add ':' after the parameter list / return type, e.g. `def ", 58LL)), (f->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("(...) -> int:`.", 15LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_prev(self, _tr_str_lit_len("missing ':' at the end of this function header", 46LL), _at_t1159); _tr_str_release(_at_t1159); });
        }
#line 3270 "src/parser.tr"
        Parser_expect_newline(self);
#line 3271 "src/parser.tr"
        f->body = Block_init();
    }
#line 3272 "src/parser.tr"
    _tr_str_release(name);
    return f;
}

__attribute__((hot)) Decl* Parser_parse_class_decl(Parser* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 3275 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3276 "src/parser.tr"
    TrStr name = Parser_consume_ident(self);
#line 3277 "src/parser.tr"
    if (_tr_str_eqv((name), (_tr_str_lit_len("", 0LL)))) {
#line 3277 "src/parser.tr"
        Parser_emit_diag(self, _tr_str_lit_len("expected a class name after 'class'", 35LL), _tr_str_lit_len("write 'class Name:'.", 20LL));
    }
#line 3278 "src/parser.tr"
    ClassDef* c = ClassDef_init(name);
#line 3279 "src/parser.tr"
    if (({ __auto_type _ord_t1160 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1160.tag == Token_make_LBracket().tag)); _wr; })) {
#line 3280 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3281 "src/parser.tr"
        while ((((({ __auto_type _ord_t1161 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1161.tag != Token_make_RBracket().tag)); _wr; }) && ({ __auto_type _ord_t1162 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1162.tag != Token_make_Eof().tag)); _wr; })) && ({ __auto_type _ord_t1163 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1163.tag != Token_make_Newline().tag)); _wr; })) && ({ __auto_type _ord_t1164 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1164.tag != Token_make_Colon().tag)); _wr; }))) {
#line 3282 "src/parser.tr"
            TrStr _cgpn = Parser_consume_ident(self);
#line 3283 "src/parser.tr"
            if (_tr_str_eqv((_cgpn), (_tr_str_lit_len("", 0LL)))) {
#line 3284 "src/parser.tr"
                Parser_emit_diag(self, _tr_str_lit_len("expected a generic parameter name", 33LL), _tr_str_lit_len("write generics as 'class Box[T]:'.", 34LL));
#line 3285 "src/parser.tr"
                _tr_str_release(_cgpn);
                break;
            }
#line 3286 "src/parser.tr"
            List_TrStr_append(c->generics, _cgpn);
#line 3287 "src/parser.tr"
            Parser_parse_generic_bound(self, _cgpn, c->constraints);
#line 3288 "src/parser.tr"
            if (({ __auto_type _ord_t1165 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1165.tag == Token_make_Comma().tag)); _wr; })) {
#line 3289 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
            _tr_str_release(_cgpn);
        }
#line 3290 "src/parser.tr"
        if (({ __auto_type _ord_t1166 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1166.tag == Token_make_RBracket().tag)); _wr; })) {
#line 3291 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else {
#line 3293 "src/parser.tr"
            ({ TrStr _at_t1167 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '[' in the generic parameter list of class '", 53LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t1167, _tr_str_lit_len("add the matching ']'.", 21LL)); _tr_str_release(_at_t1167); });
        }
    }
#line 3297 "src/parser.tr"
    if (({ __auto_type _ord_t1168 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1168.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3298 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3299 "src/parser.tr"
        ({ TrStr _ord_t1169 = (Parser_consume_ident(self)); List_TrStr_append(c->region_params, _ord_t1169); _tr_str_release(_ord_t1169); });
#line 3300 "src/parser.tr"
        while (({ __auto_type _ord_t1170 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1170.tag == Token_make_Comma().tag)); _wr; })) {
#line 3301 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3302 "src/parser.tr"
            ({ TrStr _ord_t1171 = (Parser_consume_ident(self)); List_TrStr_append(c->region_params, _ord_t1171); _tr_str_release(_ord_t1171); });
        }
    }
#line 3304 "src/parser.tr"
    if (({ __auto_type _ord_t1172 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1172.tag == Token_make_LParen().tag)); _wr; })) {
#line 3305 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3306 "src/parser.tr"
        ({ TrStr _ord_t1173 = (Parser_consume_ident(self)); List_TrStr_append(c->base_classes, _ord_t1173); _tr_str_release(_ord_t1173); });
#line 3307 "src/parser.tr"
        while (({ __auto_type _ord_t1174 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1174.tag == Token_make_Comma().tag)); _wr; })) {
#line 3308 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3309 "src/parser.tr"
            ({ TrStr _ord_t1175 = (Parser_consume_ident(self)); List_TrStr_append(c->base_classes, _ord_t1175); _tr_str_release(_ord_t1175); });
        }
#line 3310 "src/parser.tr"
        if (({ __auto_type _ord_t1176 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1176.tag == Token_make_RParen().tag)); _wr; })) {
#line 3311 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
    }
#line 3312 "src/parser.tr"
    if (({ __auto_type _ord_t1177 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1177.tag == Token_make_KwExtends().tag)); _wr; })) {
#line 3313 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3314 "src/parser.tr"
        ({ TrStr _ord_t1178 = (Parser_consume_ident(self)); List_TrStr_append(c->base_classes, _ord_t1178); _tr_str_release(_ord_t1178); });
#line 3315 "src/parser.tr"
        while (({ __auto_type _ord_t1179 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1179.tag == Token_make_Comma().tag)); _wr; })) {
#line 3316 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3317 "src/parser.tr"
            ({ TrStr _ord_t1180 = (Parser_consume_ident(self)); List_TrStr_append(c->base_classes, _ord_t1180); _tr_str_release(_ord_t1180); });
        }
    }
#line 3318 "src/parser.tr"
    if (({ __auto_type _ord_t1181 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1181.tag == Token_make_KwImplements().tag)); _wr; })) {
#line 3319 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3320 "src/parser.tr"
        while (true) {
#line 3321 "src/parser.tr"
            TrStr _im_name = Parser_consume_ident(self);
#line 3322 "src/parser.tr"
            List_TrStr_append(c->iface_names, _im_name);
#line 3323 "src/parser.tr"
            AstType* _im_ty = AstType_init(_im_name);
#line 3324 "src/parser.tr"
            if (({ __auto_type _ord_t1182 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1182.tag == Token_make_LBracket().tag)); _wr; })) {
#line 3325 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3326 "src/parser.tr"
                while ((({ __auto_type _ord_t1183 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1183.tag != Token_make_RBracket().tag)); _wr; }) && ({ __auto_type _ord_t1184 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1184.tag != Token_make_Eof().tag)); _wr; }))) {
#line 3327 "src/parser.tr"
                    ({ __auto_type _ord_t1185 = (box_asttype(Parser_parse_type(self))); List_ptr_append(_im_ty->args, _ord_t1185); });
#line 3328 "src/parser.tr"
                    if (({ __auto_type _ord_t1186 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1186.tag == Token_make_Comma().tag)); _wr; })) {
#line 3328 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    }
                }
#line 3329 "src/parser.tr"
                if (({ __auto_type _ord_t1187 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1187.tag == Token_make_RBracket().tag)); _wr; })) {
#line 3329 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                }
            }
#line 3330 "src/parser.tr"
            ({ __auto_type _ord_t1188 = (box_asttype(_im_ty)); List_ptr_append(c->iface_targs, _ord_t1188); });
#line 3331 "src/parser.tr"
            if (({ __auto_type _ord_t1189 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1189.tag == Token_make_Comma().tag)); _wr; })) {
#line 3332 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else {
#line 3333 "src/parser.tr"
                _tr_str_release(_im_name);
                break;
            }
            _tr_str_release(_im_name);
        }
    }
#line 3338 "src/parser.tr"
    bool inline_body = false;
#line 3339 "src/parser.tr"
    if (({ __auto_type _ord_t1190 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1190.tag == Token_make_Colon().tag)); _wr; })) {
#line 3340 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3341 "src/parser.tr"
        __auto_type _t1191 = Parser_peek(self);
        if ((_t1191.tag == Token_Newline || _t1191.tag == Token_Eof)) {
#line 3343 "src/parser.tr"
            /* pass */
        } else if (1) {
            __auto_type _ = _t1191;
#line 3345 "src/parser.tr"
            inline_body = true;
        }
    } else {
#line 3347 "src/parser.tr"
        ({ TrStr _at_t1192 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("expected ':' after the header of class '", 40LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t1192, _tr_str_lit_len("a class header is 'class Name[T]:' (optionally followed by '(Base)'), with the members indented on the following lines.", 119LL)); _tr_str_release(_at_t1192); });
#line 3348 "src/parser.tr"
        while (true) {
#line 3349 "src/parser.tr"
            __auto_type _t1193 = Parser_peek(self);
            if ((_t1193.tag == Token_Newline || _t1193.tag == Token_Eof || _t1193.tag == Token_Colon)) {
                break;
            } else if (1) {
                __auto_type _ = _t1193;
                self->pos = (self->pos + 1LL);
            }
        }
    }
#line 3352 "src/parser.tr"
    if (inline_body) {
#line 3353 "src/parser.tr"
        bool inl = true;
#line 3354 "src/parser.tr"
        while (inl) {
#line 3355 "src/parser.tr"
            bool in_pub = false;
#line 3356 "src/parser.tr"
            __auto_type _t1194 = Parser_peek(self);
            if (_t1194.tag == Token_KwPub) {
#line 3358 "src/parser.tr"
                in_pub = true;
#line 3359 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t1194;
#line 3361 "src/parser.tr"
                /* pass */
            }
#line 3362 "src/parser.tr"
            __auto_type _t1195 = Parser_peek(self);
            if (_t1195.tag == Token_KwPass) {
#line 3364 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (_t1195.tag == Token_KwDef) {
#line 3366 "src/parser.tr"
                long long _iml = Parser_cur_line(self);
#line 3367 "src/parser.tr"
                FunctionDef* im = Parser_parse_function_def(self, true);
#line 3368 "src/parser.tr"
                im->line = _iml;
#line 3369 "src/parser.tr"
                im->is_public = in_pub;
#line 3370 "src/parser.tr"
                List_ptr_append(c->methods, _tr_obj_retain(im));
                _tr_obj_release(im, _trdrop_FunctionDef);
            } else if (_t1195.tag == Token_Ident) {
                __auto_type ifn = _t1195.data.Ident.name;
#line 3372 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3373 "src/parser.tr"
                AstType** ity = (AstType**)(0LL);
#line 3374 "src/parser.tr"
                if (({ __auto_type _ord_t1196 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1196.tag == Token_make_Colon().tag)); _wr; })) {
#line 3375 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 3376 "src/parser.tr"
                    ity = box_asttype(Parser_parse_type(self));
                }
#line 3377 "src/parser.tr"
                FieldDef* ifd = FieldDef_init(ifn, ity);
#line 3378 "src/parser.tr"
                ifd->is_public = in_pub;
#line 3379 "src/parser.tr"
                List_ptr_append(c->fields, _tr_obj_retain(ifd));
                _tr_obj_release(ifd, _trdrop_FieldDef);
            } else if (1) {
                __auto_type _ = _t1195;
#line 3381 "src/parser.tr"
                inl = false;
            }
#line 3382 "src/parser.tr"
            __auto_type _t1197 = Parser_peek(self);
            if (_t1197.tag == Token_Semicolon) {
#line 3384 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t1197;
#line 3386 "src/parser.tr"
                inl = false;
            }
        }
#line 3387 "src/parser.tr"
        if (({ __auto_type _ord_t1198 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1198.tag == Token_make_Newline().tag)); _wr; })) {
#line 3388 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 3389 "src/parser.tr"
        Decl* _trret76 = box_decl(Decl_ctor_DClass(c));
        _tr_str_release(name);
        _tr_obj_release(c, _trdrop_ClassDef);
        return _trret76;
    }
#line 3390 "src/parser.tr"
    Parser_skip_newlines(self);
#line 3391 "src/parser.tr"
    __auto_type _t1199 = Parser_peek(self);
    if (_t1199.tag == Token_Indent) {
#line 3393 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1199;
#line 3395 "src/parser.tr"
        /* pass */
    }
#line 3396 "src/parser.tr"
    bool going = true;
#line 3397 "src/parser.tr"
    while (going) {
#line 3398 "src/parser.tr"
        Parser_skip_newlines(self);
#line 3401 "src/parser.tr"
        if (_tr_str_eqv((c->docstring), (_tr_str_lit_len("", 0LL)))) {
#line 3402 "src/parser.tr"
            __auto_type _t1200 = Parser_peek(self);
            if (_t1200.tag == Token_TripleStrLit) {
                __auto_type _ds = _t1200.data.TripleStrLit.val;
#line 3404 "src/parser.tr"
                TrStr _sfo_t1201 = c->docstring;
                c->docstring = _tr_str_retain(_ds);
                _tr_str_release(_sfo_t1201);
#line 3405 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3406 "src/parser.tr"
                Parser_skip_newlines(self);
            } else if (1) {
                __auto_type _ = _t1200;
#line 3408 "src/parser.tr"
                /* pass */
            }
        }
#line 3409 "src/parser.tr"
        List_ptr* decorators = (void*)List_ptr_new();
#line 3410 "src/parser.tr"
        while (({ __auto_type _ord_t1202 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1202.tag == Token_make_At().tag)); _wr; })) {
#line 3411 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3412 "src/parser.tr"
            TrStr dname = Parser_consume_ident(self);
#line 3413 "src/parser.tr"
            Decorator* d = Decorator_init(dname);
#line 3414 "src/parser.tr"
            if (({ __auto_type _ord_t1203 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1203.tag == Token_make_LParen().tag)); _wr; })) {
#line 3415 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3416 "src/parser.tr"
                { void* _cfn_t1205 = (void*)(((List_ptr*)_tr_coll_retain(Parser_parse_arg_list(self)))); void* _cfo_t1205 = (void*)(d->args); d->args = (List_ptr*)_cfn_t1205; _tr_ar_coll(_cfo_t1205, ({ static const _TrDropDesc _tdd_t1204 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1204; })); }
            }
#line 3417 "src/parser.tr"
            List_ptr_append(decorators, _tr_obj_retain(d));
#line 3418 "src/parser.tr"
            Parser_expect_newline(self);
            _tr_str_release(dname);
            _tr_obj_release(d, _trdrop_Decorator);
        }
#line 3420 "src/parser.tr"
        bool is_p = false;
#line 3421 "src/parser.tr"
        __auto_type _t1206 = Parser_peek(self);
        if (_t1206.tag == Token_KwPub) {
#line 3423 "src/parser.tr"
            is_p = true;
#line 3424 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1206;
#line 3426 "src/parser.tr"
            /* pass */
        }
#line 3427 "src/parser.tr"
        __auto_type _t1207 = Parser_peek(self);
        if ((_t1207.tag == Token_Dedent || _t1207.tag == Token_Eof)) {
#line 3429 "src/parser.tr"
            going = false;
        } else if (_t1207.tag == Token_KwDef) {
#line 3431 "src/parser.tr"
            long long _mline = Parser_cur_line(self);
#line 3432 "src/parser.tr"
            FunctionDef* m = Parser_parse_function_def(self, true);
#line 3433 "src/parser.tr"
            m->line = _mline;
#line 3434 "src/parser.tr"
            m->is_public = is_p;
#line 3435 "src/parser.tr"
            { void* _cfn_t1210 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1210 = (void*)(m->decorators); m->decorators = (List_ptr*)_cfn_t1210; _tr_ar_coll(_cfo_t1210, ({ static const _TrDropDesc _tdd_t1208 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1209 = {_TR_DK_LIST_PTR, &_tdd_t1208, 0}; &_tdd_t1209; })); }
#line 3436 "src/parser.tr"
            List_ptr_append(c->methods, _tr_obj_retain(m));
            _tr_obj_release(m, _trdrop_FunctionDef);
        } else if (_t1207.tag == Token_KwAsync) {
#line 3438 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3439 "src/parser.tr"
            __auto_type _t1211 = Parser_peek(self);
            if (_t1211.tag == Token_KwDef) {
#line 3441 "src/parser.tr"
                long long _mline = Parser_cur_line(self);
#line 3442 "src/parser.tr"
                FunctionDef* m = Parser_parse_function_def(self, true);
#line 3443 "src/parser.tr"
                m->line = _mline;
#line 3444 "src/parser.tr"
                m->is_async = true;
#line 3445 "src/parser.tr"
                m->is_public = is_p;
#line 3446 "src/parser.tr"
                { void* _cfn_t1214 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1214 = (void*)(m->decorators); m->decorators = (List_ptr*)_cfn_t1214; _tr_ar_coll(_cfo_t1214, ({ static const _TrDropDesc _tdd_t1212 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1213 = {_TR_DK_LIST_PTR, &_tdd_t1212, 0}; &_tdd_t1213; })); }
#line 3447 "src/parser.tr"
                List_ptr_append(c->methods, _tr_obj_retain(m));
                _tr_obj_release(m, _trdrop_FunctionDef);
            } else if (1) {
                __auto_type _ = _t1211;
#line 3449 "src/parser.tr"
                /* pass */
            }
        } else if (_t1207.tag == Token_Ident) {
            __auto_type fname = _t1207.data.Ident.name;
#line 3451 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3452 "src/parser.tr"
            AstType** ty_ptr = (AstType**)(0LL);
#line 3453 "src/parser.tr"
            if (({ __auto_type _ord_t1215 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1215.tag == Token_make_Colon().tag)); _wr; })) {
#line 3454 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3455 "src/parser.tr"
                AstType* fty = Parser_parse_type(self);
#line 3460 "src/parser.tr"
                if (({ __auto_type _ord_t1216 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1216.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3461 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 3462 "src/parser.tr"
                    fty->from_param = Parser_consume_ident(self);
#line 3463 "src/parser.tr"
                    ({ TrStr _apt_t1217 = _tr_str_retain(fty->from_param); List_TrStr_append(fty->from_regions, _apt_t1217); _tr_str_release(_apt_t1217); });
#line 3464 "src/parser.tr"
                    while (({ __auto_type _ord_t1218 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1218.tag == Token_make_Comma().tag)); _wr; })) {
#line 3465 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
#line 3466 "src/parser.tr"
                        TrStr frgn2 = Parser_consume_ident(self);
#line 3467 "src/parser.tr"
                        fty->from_param = ({ TrStr _tr_cl = (_tr_strx_concatv((fty->from_param), (_tr_str_lit_len(",", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (frgn2)); _tr_str_release(_tr_cl); _tr_cres; });
#line 3468 "src/parser.tr"
                        List_TrStr_append(fty->from_regions, frgn2);
                        _tr_str_release(frgn2);
                    }
                }
#line 3469 "src/parser.tr"
                ty_ptr = box_asttype(fty);
            }
#line 3470 "src/parser.tr"
            FieldDef* fld = FieldDef_init(fname, ty_ptr);
#line 3471 "src/parser.tr"
            fld->is_public = is_p;
#line 3472 "src/parser.tr"
            List_ptr_append(c->fields, _tr_obj_retain(fld));
#line 3473 "src/parser.tr"
            Parser_expect_newline(self);
            _tr_obj_release(fld, _trdrop_FieldDef);
        } else if (_t1207.tag == Token_KwPass) {
#line 3475 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3476 "src/parser.tr"
            Parser_expect_newline(self);
        } else if (1) {
            __auto_type _ = _t1207;
#line 3478 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
        List_ptr_free_obj(decorators, _trdrop_Decorator);
    }
#line 3479 "src/parser.tr"
    if (({ __auto_type _ord_t1219 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1219.tag == Token_make_Dedent().tag)); _wr; })) {
#line 3480 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 3481 "src/parser.tr"
    Decl* _trret77 = box_decl(Decl_ctor_DClass(c));
    _tr_str_release(name);
    _tr_obj_release(c, _trdrop_ClassDef);
    return _trret77;
}

__attribute__((hot)) Decl* Parser_parse_enum_decl(Parser* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 3484 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3485 "src/parser.tr"
    TrStr name = Parser_consume_ident(self);
#line 3486 "src/parser.tr"
    EnumDef* e = EnumDef_init(name);
#line 3490 "src/parser.tr"
    if (({ __auto_type _ord_t1220 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1220.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3491 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3492 "src/parser.tr"
        ({ TrStr _ord_t1221 = (Parser_consume_ident(self)); List_TrStr_append(e->region_params, _ord_t1221); _tr_str_release(_ord_t1221); });
#line 3493 "src/parser.tr"
        while (({ __auto_type _ord_t1222 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1222.tag == Token_make_Comma().tag)); _wr; })) {
#line 3494 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3495 "src/parser.tr"
            ({ TrStr _ord_t1223 = (Parser_consume_ident(self)); List_TrStr_append(e->region_params, _ord_t1223); _tr_str_release(_ord_t1223); });
        }
    }
#line 3496 "src/parser.tr"
    if (({ __auto_type _ord_t1224 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1224.tag == Token_make_KwImplements().tag)); _wr; })) {
#line 3497 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3498 "src/parser.tr"
        while (true) {
#line 3499 "src/parser.tr"
            ({ TrStr _ord_t1225 = (Parser_consume_ident(self)); List_TrStr_append(e->iface_names, _ord_t1225); _tr_str_release(_ord_t1225); });
#line 3500 "src/parser.tr"
            if (({ __auto_type _ord_t1226 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1226.tag == Token_make_Comma().tag)); _wr; })) {
#line 3501 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else {
#line 3502 "src/parser.tr"
                break;
            }
        }
    }
#line 3506 "src/parser.tr"
    bool e_inline = false;
#line 3507 "src/parser.tr"
    if (({ __auto_type _ord_t1227 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1227.tag == Token_make_Colon().tag)); _wr; })) {
#line 3508 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3509 "src/parser.tr"
        __auto_type _t1228 = Parser_peek(self);
        if ((_t1228.tag == Token_Newline || _t1228.tag == Token_Eof)) {
#line 3511 "src/parser.tr"
            /* pass */
        } else if (1) {
            __auto_type _ = _t1228;
#line 3513 "src/parser.tr"
            e_inline = true;
        }
    }
#line 3514 "src/parser.tr"
    if (e_inline) {
#line 3515 "src/parser.tr"
        bool einl = true;
#line 3516 "src/parser.tr"
        while (einl) {
#line 3517 "src/parser.tr"
            __auto_type _t1229 = Parser_peek(self);
            if (_t1229.tag == Token_KwPass) {
#line 3519 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (_t1229.tag == Token_Ident) {
                __auto_type evn = _t1229.data.Ident.name;
#line 3521 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3522 "src/parser.tr"
                VariantDef* evd = VariantDef_init(evn);
#line 3523 "src/parser.tr"
                if (({ __auto_type _ord_t1230 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1230.tag == Token_make_LParen().tag)); _wr; })) {
#line 3524 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 3525 "src/parser.tr"
                    { void* _cfn_t1233 = (void*)(((List_ptr*)_tr_coll_retain(Parser_parse_param_list(self)))); void* _cfo_t1233 = (void*)(evd->fields); evd->fields = (List_ptr*)_cfn_t1233; _tr_ar_coll(_cfo_t1233, ({ static const _TrDropDesc _tdd_t1231 = {_TR_DK_OBJ, 0, _trdrop_Param}; static const _TrDropDesc _tdd_t1232 = {_TR_DK_LIST_PTR, &_tdd_t1231, 0}; &_tdd_t1232; })); }
#line 3526 "src/parser.tr"
                    Parser_close_params(self);
                }
#line 3527 "src/parser.tr"
                List_ptr_append(e->variants, _tr_obj_retain(evd));
                _tr_obj_release(evd, _trdrop_VariantDef);
            } else if (1) {
                __auto_type _ = _t1229;
#line 3529 "src/parser.tr"
                einl = false;
            }
#line 3530 "src/parser.tr"
            __auto_type _t1234 = Parser_peek(self);
            if ((_t1234.tag == Token_Comma || _t1234.tag == Token_Semicolon)) {
#line 3532 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t1234;
#line 3534 "src/parser.tr"
                einl = false;
            }
        }
#line 3535 "src/parser.tr"
        if (({ __auto_type _ord_t1235 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1235.tag == Token_make_Newline().tag)); _wr; })) {
#line 3536 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 3537 "src/parser.tr"
        Decl* _trret78 = box_decl(Decl_ctor_DEnum(e));
        _tr_str_release(name);
        _tr_obj_release(e, _trdrop_EnumDef);
        return _trret78;
    }
#line 3538 "src/parser.tr"
    Parser_skip_newlines(self);
#line 3539 "src/parser.tr"
    __auto_type _t1236 = Parser_peek(self);
    if (_t1236.tag == Token_Indent) {
#line 3541 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1236;
#line 3543 "src/parser.tr"
        /* pass */
    }
#line 3544 "src/parser.tr"
    bool going = true;
#line 3545 "src/parser.tr"
    while (going) {
#line 3546 "src/parser.tr"
        Parser_skip_newlines(self);
#line 3547 "src/parser.tr"
        List_ptr* decorators = (void*)List_ptr_new();
#line 3548 "src/parser.tr"
        while (({ __auto_type _ord_t1237 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1237.tag == Token_make_At().tag)); _wr; })) {
#line 3549 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3550 "src/parser.tr"
            TrStr dname = Parser_consume_ident(self);
#line 3551 "src/parser.tr"
            Decorator* d = Decorator_init(dname);
#line 3552 "src/parser.tr"
            if (({ __auto_type _ord_t1238 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1238.tag == Token_make_LParen().tag)); _wr; })) {
#line 3553 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3554 "src/parser.tr"
                { void* _cfn_t1240 = (void*)(((List_ptr*)_tr_coll_retain(Parser_parse_arg_list(self)))); void* _cfo_t1240 = (void*)(d->args); d->args = (List_ptr*)_cfn_t1240; _tr_ar_coll(_cfo_t1240, ({ static const _TrDropDesc _tdd_t1239 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1239; })); }
            }
#line 3555 "src/parser.tr"
            List_ptr_append(decorators, _tr_obj_retain(d));
#line 3556 "src/parser.tr"
            Parser_expect_newline(self);
            _tr_str_release(dname);
            _tr_obj_release(d, _trdrop_Decorator);
        }
#line 3558 "src/parser.tr"
        bool is_p = false;
#line 3559 "src/parser.tr"
        __auto_type _t1241 = Parser_peek(self);
        if (_t1241.tag == Token_KwPub) {
#line 3561 "src/parser.tr"
            is_p = true;
#line 3562 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1241;
#line 3564 "src/parser.tr"
            /* pass */
        }
#line 3565 "src/parser.tr"
        __auto_type _t1242 = Parser_peek(self);
        if ((_t1242.tag == Token_Dedent || _t1242.tag == Token_Eof)) {
#line 3567 "src/parser.tr"
            going = false;
        } else if (_t1242.tag == Token_Ident) {
            __auto_type vname = _t1242.data.Ident.name;
#line 3569 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3570 "src/parser.tr"
            VariantDef* vd = VariantDef_init(vname);
#line 3571 "src/parser.tr"
            if (({ __auto_type _ord_t1243 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1243.tag == Token_make_LParen().tag)); _wr; })) {
#line 3572 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3573 "src/parser.tr"
                { void* _cfn_t1246 = (void*)(((List_ptr*)_tr_coll_retain(Parser_parse_param_list(self)))); void* _cfo_t1246 = (void*)(vd->fields); vd->fields = (List_ptr*)_cfn_t1246; _tr_ar_coll(_cfo_t1246, ({ static const _TrDropDesc _tdd_t1244 = {_TR_DK_OBJ, 0, _trdrop_Param}; static const _TrDropDesc _tdd_t1245 = {_TR_DK_LIST_PTR, &_tdd_t1244, 0}; &_tdd_t1245; })); }
#line 3574 "src/parser.tr"
                Parser_close_params(self);
            }
#line 3575 "src/parser.tr"
            List_ptr_append(e->variants, _tr_obj_retain(vd));
#line 3576 "src/parser.tr"
            Parser_expect_newline(self);
            _tr_obj_release(vd, _trdrop_VariantDef);
        } else if (_t1242.tag == Token_KwDef) {
#line 3578 "src/parser.tr"
            FunctionDef* m = Parser_parse_function_def(self, true);
#line 3579 "src/parser.tr"
            m->is_public = is_p;
#line 3580 "src/parser.tr"
            { void* _cfn_t1249 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1249 = (void*)(m->decorators); m->decorators = (List_ptr*)_cfn_t1249; _tr_ar_coll(_cfo_t1249, ({ static const _TrDropDesc _tdd_t1247 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1248 = {_TR_DK_LIST_PTR, &_tdd_t1247, 0}; &_tdd_t1248; })); }
#line 3581 "src/parser.tr"
            List_ptr_append(e->methods, _tr_obj_retain(m));
            _tr_obj_release(m, _trdrop_FunctionDef);
        } else if (_t1242.tag == Token_KwPass) {
#line 3583 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3584 "src/parser.tr"
            Parser_expect_newline(self);
        } else if (1) {
            __auto_type _ = _t1242;
#line 3586 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
        List_ptr_free_obj(decorators, _trdrop_Decorator);
    }
#line 3587 "src/parser.tr"
    if (({ __auto_type _ord_t1250 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1250.tag == Token_make_Dedent().tag)); _wr; })) {
#line 3588 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 3589 "src/parser.tr"
    Decl* _trret79 = box_decl(Decl_ctor_DEnum(e));
    _tr_str_release(name);
    _tr_obj_release(e, _trdrop_EnumDef);
    return _trret79;
}

__attribute__((hot)) Decl* Parser_parse_interface_decl(Parser* self) {
#line 3592 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3593 "src/parser.tr"
    TrStr name = Parser_consume_ident(self);
#line 3594 "src/parser.tr"
    InterfaceDef* i = InterfaceDef_init(name);
#line 3596 "src/parser.tr"
    if (({ __auto_type _ord_t1251 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1251.tag == Token_make_LBracket().tag)); _wr; })) {
#line 3597 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3598 "src/parser.tr"
        while ((({ __auto_type _ord_t1252 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1252.tag != Token_make_RBracket().tag)); _wr; }) && ({ __auto_type _ord_t1253 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1253.tag != Token_make_Eof().tag)); _wr; }))) {
#line 3599 "src/parser.tr"
            TrStr gname = Parser_consume_ident(self);
#line 3600 "src/parser.tr"
            if ((!_tr_str_eqv((gname), (_tr_str_lit_len("", 0LL))))) {
#line 3600 "src/parser.tr"
                List_TrStr_append(i->generics, gname);
            }
#line 3601 "src/parser.tr"
            if (({ __auto_type _ord_t1254 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1254.tag == Token_make_Comma().tag)); _wr; })) {
#line 3601 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
            _tr_str_release(gname);
        }
#line 3602 "src/parser.tr"
        if (({ __auto_type _ord_t1255 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1255.tag == Token_make_RBracket().tag)); _wr; })) {
#line 3602 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
    }
#line 3605 "src/parser.tr"
    if (({ __auto_type _ord_t1256 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1256.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3606 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3607 "src/parser.tr"
        ({ TrStr _ord_t1257 = (Parser_consume_ident(self)); List_TrStr_append(i->region_params, _ord_t1257); _tr_str_release(_ord_t1257); });
#line 3608 "src/parser.tr"
        while (({ __auto_type _ord_t1258 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1258.tag == Token_make_Comma().tag)); _wr; })) {
#line 3609 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3610 "src/parser.tr"
            ({ TrStr _ord_t1259 = (Parser_consume_ident(self)); List_TrStr_append(i->region_params, _ord_t1259); _tr_str_release(_ord_t1259); });
        }
    }
#line 3613 "src/parser.tr"
    bool i_inline = false;
#line 3614 "src/parser.tr"
    if (({ __auto_type _ord_t1260 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1260.tag == Token_make_Colon().tag)); _wr; })) {
#line 3615 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3616 "src/parser.tr"
        __auto_type _t1261 = Parser_peek(self);
        if ((_t1261.tag == Token_Newline || _t1261.tag == Token_Eof)) {
#line 3618 "src/parser.tr"
            /* pass */
        } else if (1) {
            __auto_type _ = _t1261;
#line 3620 "src/parser.tr"
            i_inline = true;
        }
    }
#line 3621 "src/parser.tr"
    if (i_inline) {
#line 3622 "src/parser.tr"
        bool iinl = true;
#line 3623 "src/parser.tr"
        while (iinl) {
#line 3624 "src/parser.tr"
            bool i_pub = false;
#line 3625 "src/parser.tr"
            __auto_type _t1262 = Parser_peek(self);
            if (_t1262.tag == Token_KwPub) {
#line 3627 "src/parser.tr"
                i_pub = true;
#line 3628 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t1262;
#line 3630 "src/parser.tr"
                /* pass */
            }
#line 3631 "src/parser.tr"
            __auto_type _t1263 = Parser_peek(self);
            if (_t1263.tag == Token_KwPass) {
#line 3633 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (_t1263.tag == Token_KwDef) {
#line 3635 "src/parser.tr"
                FunctionDef* im2 = Parser_parse_function_def(self, true);
#line 3636 "src/parser.tr"
                im2->is_public = i_pub;
#line 3637 "src/parser.tr"
                List_ptr_append(i->methods, _tr_obj_retain(im2));
                _tr_obj_release(im2, _trdrop_FunctionDef);
            } else if (1) {
                __auto_type _ = _t1263;
#line 3639 "src/parser.tr"
                iinl = false;
            }
#line 3640 "src/parser.tr"
            __auto_type _t1264 = Parser_peek(self);
            if (_t1264.tag == Token_Semicolon) {
#line 3642 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t1264;
#line 3644 "src/parser.tr"
                iinl = false;
            }
        }
#line 3645 "src/parser.tr"
        if (({ __auto_type _ord_t1265 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1265.tag == Token_make_Newline().tag)); _wr; })) {
#line 3646 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 3647 "src/parser.tr"
        Decl* _trret80 = box_decl(Decl_ctor_DInterface(i));
        _tr_str_release(name);
        _tr_obj_release(i, _trdrop_InterfaceDef);
        return _trret80;
    }
#line 3648 "src/parser.tr"
    Parser_skip_newlines(self);
#line 3649 "src/parser.tr"
    __auto_type _t1266 = Parser_peek(self);
    if (_t1266.tag == Token_Indent) {
#line 3651 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1266;
#line 3653 "src/parser.tr"
        /* pass */
    }
#line 3654 "src/parser.tr"
    bool going = true;
#line 3655 "src/parser.tr"
    while (going) {
#line 3656 "src/parser.tr"
        Parser_skip_newlines(self);
#line 3657 "src/parser.tr"
        bool is_p = false;
#line 3658 "src/parser.tr"
        __auto_type _t1267 = Parser_peek(self);
        if (_t1267.tag == Token_KwPub) {
#line 3660 "src/parser.tr"
            is_p = true;
#line 3661 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1267;
#line 3663 "src/parser.tr"
            /* pass */
        }
#line 3664 "src/parser.tr"
        __auto_type _t1268 = Parser_peek(self);
        if ((_t1268.tag == Token_Dedent || _t1268.tag == Token_Eof)) {
#line 3666 "src/parser.tr"
            going = false;
        } else if (_t1268.tag == Token_KwDef) {
#line 3668 "src/parser.tr"
            FunctionDef* m = Parser_parse_function_def(self, true);
#line 3669 "src/parser.tr"
            m->is_public = is_p;
#line 3670 "src/parser.tr"
            List_ptr_append(i->methods, _tr_obj_retain(m));
            _tr_obj_release(m, _trdrop_FunctionDef);
        } else if (_t1268.tag == Token_KwPass) {
#line 3672 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3673 "src/parser.tr"
            Parser_expect_newline(self);
        } else if (1) {
            __auto_type _ = _t1268;
#line 3675 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
    }
#line 3676 "src/parser.tr"
    if (({ __auto_type _ord_t1269 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1269.tag == Token_make_Dedent().tag)); _wr; })) {
#line 3677 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 3678 "src/parser.tr"
    Decl* _trret81 = box_decl(Decl_ctor_DInterface(i));
    _tr_str_release(name);
    _tr_obj_release(i, _trdrop_InterfaceDef);
    return _trret81;
}

__attribute__((hot)) Decl* Parser_parse_extend_decl(Parser* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 3681 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3682 "src/parser.tr"
    TrStr target = Parser_consume_ident(self);
#line 3687 "src/parser.tr"
    if (({ __auto_type _ord_t1270 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1270.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3688 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3689 "src/parser.tr"
        TrStr _erg = Parser_consume_ident(self);
#line 3690 "src/parser.tr"
        while (({ __auto_type _ord_t1271 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1271.tag == Token_make_Comma().tag)); _wr; })) {
#line 3691 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3692 "src/parser.tr"
            TrStr _strtmp_t1272 = Parser_consume_ident(self);
            _tr_str_release(_erg);
            _erg = _strtmp_t1272;
        }
    }
#line 3693 "src/parser.tr"
    if (({ __auto_type _ord_t1273 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1273.tag == Token_make_Colon().tag)); _wr; })) {
#line 3694 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 3695 "src/parser.tr"
    Parser_skip_newlines(self);
#line 3696 "src/parser.tr"
    __auto_type _t1274 = Parser_peek(self);
    if (_t1274.tag == Token_Indent) {
#line 3698 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1274;
#line 3700 "src/parser.tr"
        /* pass */
    }
#line 3701 "src/parser.tr"
    List_ptr* fl = (void*)List_ptr_new();
#line 3702 "src/parser.tr"
    bool going = true;
#line 3703 "src/parser.tr"
    while (going) {
#line 3704 "src/parser.tr"
        Parser_skip_newlines(self);
#line 3705 "src/parser.tr"
        List_ptr* decorators = (void*)List_ptr_new();
#line 3706 "src/parser.tr"
        while (({ __auto_type _ord_t1275 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1275.tag == Token_make_At().tag)); _wr; })) {
#line 3707 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3708 "src/parser.tr"
            TrStr dname = Parser_consume_ident(self);
#line 3709 "src/parser.tr"
            Decorator* d = Decorator_init(dname);
#line 3710 "src/parser.tr"
            if (({ __auto_type _ord_t1276 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1276.tag == Token_make_LParen().tag)); _wr; })) {
#line 3711 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3712 "src/parser.tr"
                { void* _cfn_t1278 = (void*)(((List_ptr*)_tr_coll_retain(Parser_parse_arg_list(self)))); void* _cfo_t1278 = (void*)(d->args); d->args = (List_ptr*)_cfn_t1278; _tr_ar_coll(_cfo_t1278, ({ static const _TrDropDesc _tdd_t1277 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1277; })); }
            }
#line 3713 "src/parser.tr"
            List_ptr_append(decorators, _tr_obj_retain(d));
#line 3714 "src/parser.tr"
            Parser_expect_newline(self);
            _tr_str_release(dname);
            _tr_obj_release(d, _trdrop_Decorator);
        }
#line 3716 "src/parser.tr"
        bool is_p = false;
#line 3717 "src/parser.tr"
        __auto_type _t1279 = Parser_peek(self);
        if (_t1279.tag == Token_KwPub) {
#line 3719 "src/parser.tr"
            is_p = true;
#line 3720 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1279;
#line 3722 "src/parser.tr"
            /* pass */
        }
#line 3723 "src/parser.tr"
        __auto_type _t1280 = Parser_peek(self);
        if ((_t1280.tag == Token_Dedent || _t1280.tag == Token_Eof)) {
#line 3725 "src/parser.tr"
            going = false;
        } else if (_t1280.tag == Token_KwDef) {
#line 3727 "src/parser.tr"
            FunctionDef* m = Parser_parse_function_def(self, true);
#line 3728 "src/parser.tr"
            m->is_public = is_p;
#line 3729 "src/parser.tr"
            { void* _cfn_t1283 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1283 = (void*)(m->decorators); m->decorators = (List_ptr*)_cfn_t1283; _tr_ar_coll(_cfo_t1283, ({ static const _TrDropDesc _tdd_t1281 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1282 = {_TR_DK_LIST_PTR, &_tdd_t1281, 0}; &_tdd_t1282; })); }
#line 3730 "src/parser.tr"
            List_ptr_append(fl, _tr_obj_retain(m));
            _tr_obj_release(m, _trdrop_FunctionDef);
        } else if (_t1280.tag == Token_KwAsync) {
#line 3743 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3744 "src/parser.tr"
            __auto_type _t1284 = Parser_peek(self);
            if (_t1284.tag == Token_KwDef) {
#line 3746 "src/parser.tr"
                FunctionDef* am = Parser_parse_function_def(self, true);
#line 3747 "src/parser.tr"
                am->is_async = true;
#line 3748 "src/parser.tr"
                am->is_public = is_p;
#line 3749 "src/parser.tr"
                { void* _cfn_t1287 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1287 = (void*)(am->decorators); am->decorators = (List_ptr*)_cfn_t1287; _tr_ar_coll(_cfo_t1287, ({ static const _TrDropDesc _tdd_t1285 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1286 = {_TR_DK_LIST_PTR, &_tdd_t1285, 0}; &_tdd_t1286; })); }
#line 3750 "src/parser.tr"
                List_ptr_append(fl, _tr_obj_retain(am));
                _tr_obj_release(am, _trdrop_FunctionDef);
            } else if (1) {
                __auto_type _ = _t1284;
#line 3752 "src/parser.tr"
                /* pass */
            }
        } else if (_t1280.tag == Token_KwPass) {
#line 3754 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3755 "src/parser.tr"
            Parser_expect_newline(self);
        } else if (_t1280.tag == Token_Ident) {
            __auto_type _xn = _t1280.data.Ident.name;
#line 3757 "src/parser.tr"
            if (is_p) {
#line 3758 "src/parser.tr"
                ({ TrStr _at_t1288 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("expected 'def' to declare a method of '", 39LL)), (target))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', found '", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_xn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t1289 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("write 'pub def ", 15LL)), (_xn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("(self, ...)'; an extend block holds only methods.", 49LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t1288, _at_t1289); _tr_str_release(_at_t1288); _tr_str_release(_at_t1289); });
            }
#line 3759 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1280;
#line 3761 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
        List_ptr_free_obj(decorators, _trdrop_Decorator);
    }
#line 3762 "src/parser.tr"
    if (({ __auto_type _ord_t1290 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1290.tag == Token_make_Dedent().tag)); _wr; })) {
#line 3763 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 3764 "src/parser.tr"
    Decl d = Decl_ctor_DExtend(target, fl);
#line 3765 "src/parser.tr"
    Decl* _trret82 = box_decl(d);
    _tr_str_release(target);
    return _trret82;
}

__attribute__((hot)) Decl* Parser_parse_extern_decl(Parser* self) {
#line 3768 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3769 "src/parser.tr"
    TrStr abi = _tr_str_lit_len("C", 1LL);
#line 3770 "src/parser.tr"
    __auto_type _t1291 = Parser_peek(self);
    if (_t1291.tag == Token_StrLit) {
        __auto_type s = _t1291.data.StrLit.val;
#line 3772 "src/parser.tr"
        TrStr _strtmp_t1292 = _tr_str_retain(s);
        _tr_str_release(abi);
        abi = _strtmp_t1292;
#line 3773 "src/parser.tr"
        if ((((((!_tr_str_eqv((abi), (_tr_str_lit_len("C", 1LL)))) && (!_tr_str_eqv((abi), (_tr_str_lit_len("C++", 3LL))))) && (!_tr_str_eqv((abi), (_tr_str_lit_len("CPP", 3LL))))) && (!_tr_str_eqv((abi), (_tr_str_lit_len("c", 1LL))))) && (!_tr_str_eqv((abi), (_tr_str_lit_len("cpp", 3LL)))))) {
#line 3774 "src/parser.tr"
            ({ TrStr _at_t1293 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unknown extern ABI \"", 20LL)), (abi))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("\"", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t1293, _tr_str_lit_len("only extern \"C\" (and \"C++\"/\"CPP\", which also bind through C) are supported - expose the function with a C ABI.", 110LL)); _tr_str_release(_at_t1293); });
        }
#line 3775 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1291;
#line 3777 "src/parser.tr"
        /* pass */
    }
#line 3778 "src/parser.tr"
    if (({ __auto_type _ord_t1294 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1294.tag == Token_make_Colon().tag)); _wr; })) {
#line 3779 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 3780 "src/parser.tr"
    Parser_skip_newlines(self);
#line 3781 "src/parser.tr"
    __auto_type _t1295 = Parser_peek(self);
    if (_t1295.tag == Token_Indent) {
#line 3783 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1295;
#line 3785 "src/parser.tr"
        /* pass */
    }
#line 3786 "src/parser.tr"
    List_ptr* fl = (void*)List_ptr_new();
#line 3787 "src/parser.tr"
    bool going = true;
#line 3788 "src/parser.tr"
    while (going) {
#line 3789 "src/parser.tr"
        Parser_skip_newlines(self);
#line 3790 "src/parser.tr"
        bool is_p = false;
#line 3791 "src/parser.tr"
        __auto_type _t1296 = Parser_peek(self);
        if (_t1296.tag == Token_KwPub) {
#line 3793 "src/parser.tr"
            is_p = true;
#line 3794 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1296;
#line 3796 "src/parser.tr"
            /* pass */
        }
#line 3797 "src/parser.tr"
        __auto_type _t1297 = Parser_peek(self);
        if ((_t1297.tag == Token_Dedent || _t1297.tag == Token_Eof)) {
#line 3799 "src/parser.tr"
            going = false;
        } else if (_t1297.tag == Token_KwDef) {
#line 3801 "src/parser.tr"
            FunctionDef* m = Parser_parse_function_def(self, false);
#line 3802 "src/parser.tr"
            m->is_public = is_p;
#line 3806 "src/parser.tr"
            if ((m->params->len > 0LL)) {
#line 3807 "src/parser.tr"
                Param* _ext_last = ((Param*)List_ptr_get(m->params, (m->params->len - 1LL)));
#line 3808 "src/parser.tr"
                if (_ext_last->is_variadic) {
#line 3809 "src/parser.tr"
                    ((Param*)List_ptr_pop(m->params));
#line 3810 "src/parser.tr"
                    m->is_variadic = true;
                }
            }
#line 3811 "src/parser.tr"
            List_ptr_append(fl, _tr_obj_retain(m));
            _tr_obj_release(m, _trdrop_FunctionDef);
        } else if (_t1297.tag == Token_StrLit) {
#line 3813 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if ((_t1297.tag == Token_KwPass || _t1297.tag == Token_Newline || _t1297.tag == Token_Indent)) {
#line 3815 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1297;
#line 3819 "src/parser.tr"
            Parser_emit_diag(self, _tr_str_lit_len("[LEX-3] unexpected token in an `extern` block", 45LL), _tr_str_lit_len("each line declares one C function: `def name(param: Type, ...) -> Type` - check for an extra ')' or a missing ':'.", 114LL));
#line 3820 "src/parser.tr"
            while (((({ __auto_type _ord_t1298 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1298.tag != Token_make_Newline().tag)); _wr; }) && ({ __auto_type _ord_t1299 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1299.tag != Token_make_Dedent().tag)); _wr; })) && ({ __auto_type _ord_t1300 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1300.tag != Token_make_Eof().tag)); _wr; }))) {
#line 3821 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
        }
    }
#line 3822 "src/parser.tr"
    if (({ __auto_type _ord_t1301 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1301.tag == Token_make_Dedent().tag)); _wr; })) {
#line 3823 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 3824 "src/parser.tr"
    Decl* _trret83 = box_decl(Decl_ctor_DExtern(abi, fl));
    _tr_str_release(abi);
    return _trret83;
}

__attribute__((hot)) Expr* box_expr(Expr e) {
#line 14 "src/parser.tr"
    /* unsafe block */
#line 15 "src/parser.tr"
    Expr* p = ((Expr*)_tr_c_calloc((size_t)(1LL), sizeof(Expr)));
#line 16 "src/parser.tr"
    (*p = e);
#line 17 "src/parser.tr"
    return p;
}

__attribute__((hot)) AstType* throws_result_type(AstType* ret, AstType** err) {
#line 22 "src/parser.tr"
    AstType* rt = AstType_init(_tr_str_lit_len("Result", 6LL));
#line 23 "src/parser.tr"
    ({ __auto_type _ord_t1302 = (box_asttype(ret)); List_ptr_append(rt->args, _ord_t1302); });
#line 24 "src/parser.tr"
    List_ptr_append(rt->args, err);
#line 25 "src/parser.tr"
    rt->is_throws = true;
#line 26 "src/parser.tr"
    return rt;
}

__attribute__((hot)) Stmt* box_stmt(Stmt s) {
#line 29 "src/parser.tr"
    /* unsafe block */
#line 30 "src/parser.tr"
    Stmt* p = ((Stmt*)_tr_c_calloc((size_t)(1LL), sizeof(Stmt)));
#line 31 "src/parser.tr"
    (*p = s);
#line 32 "src/parser.tr"
    return p;
}

__attribute__((hot)) Decl* box_decl(Decl d) {
#line 35 "src/parser.tr"
    /* unsafe block */
#line 36 "src/parser.tr"
    Decl* p = ((Decl*)_tr_c_calloc((size_t)(1LL), sizeof(Decl)));
#line 37 "src/parser.tr"
    (*p = d);
#line 38 "src/parser.tr"
    return p;
}

__attribute__((hot)) AstType** box_asttype(AstType* t) {
#line 41 "src/parser.tr"
    /* unsafe block */
#line 42 "src/parser.tr"
    AstType** p = ((AstType**)_tr_c_calloc((size_t)(1LL), sizeof(AstType*)));
#line 43 "src/parser.tr"
    (*p = t);
#line 44 "src/parser.tr"
    return p;
}

__attribute__((hot)) TrStr _nth_source_line(TrStr src, long long n) {
#line 49 "src/parser.tr"
    if ((n <= 0LL)) {
#line 49 "src/parser.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 50 "src/parser.tr"
    char* p = ((char*)(_tr_strz(src)));
#line 51 "src/parser.tr"
    long long i = 0LL;
#line 52 "src/parser.tr"
    long long line = 1LL;
#line 53 "src/parser.tr"
    StringBuilder* sb = StringBuilder_init(80LL);
#line 54 "src/parser.tr"
    while (true) {
#line 55 "src/parser.tr"
        long long c = 0LL;
#line 56 "src/parser.tr"
        /* unsafe block */
#line 57 "src/parser.tr"
        c = ((long long)((*_TR_PTR_OFF(p, i))));
#line 58 "src/parser.tr"
        if ((c == 0LL)) {
#line 58 "src/parser.tr"
            break;
        }
#line 59 "src/parser.tr"
        if ((line == n)) {
#line 60 "src/parser.tr"
            if (((c == 10LL) || (c == 13LL))) {
#line 60 "src/parser.tr"
                break;
            }
#line 61 "src/parser.tr"
            StringBuilder_append_char(sb, c);
        } else if ((line > n)) {
#line 63 "src/parser.tr"
            break;
        }
#line 64 "src/parser.tr"
        if ((c == 10LL)) {
#line 64 "src/parser.tr"
            line = (line + 1LL);
        }
#line 65 "src/parser.tr"
        i = (i + 1LL);
    }
#line 66 "src/parser.tr"
    return StringObj_as_str(StringBuilder_to_string(sb));
}

__attribute__((hot)) long long _clip_start(TrStr line, long long col) {
#line 71 "src/parser.tr"
    if ((_tr_str_lenv((line)) <= 160LL)) {
#line 71 "src/parser.tr"
        return 0LL;
    }
#line 72 "src/parser.tr"
    if ((col > 100LL)) {
#line 72 "src/parser.tr"
        return (col - 61LL);
    }
#line 73 "src/parser.tr"
    return 0LL;
}

__attribute__((hot)) TrStr _clip_line(TrStr line, long long col) {
#line 76 "src/parser.tr"
    if ((_tr_str_lenv((line)) <= 160LL)) {
#line 76 "src/parser.tr"
        return _tr_str_retain(line);
    }
#line 77 "src/parser.tr"
    long long st = _clip_start(line, col);
#line 78 "src/parser.tr"
    long long en = (st + 150LL);
#line 79 "src/parser.tr"
    if ((en > _tr_str_lenv((line)))) {
#line 79 "src/parser.tr"
        en = _tr_str_lenv((line));
    }
#line 80 "src/parser.tr"
    TrStr out = _tr_str_slicev((line), st, en);
#line 81 "src/parser.tr"
    if ((st > 0LL)) {
#line 81 "src/parser.tr"
        TrStr _strtmp_t1303 = _tr_strx_concatv((_tr_str_lit_len("...", 3LL)), (out));
        _tr_str_release(out);
        out = _strtmp_t1303;
    }
#line 82 "src/parser.tr"
    if ((en < _tr_str_lenv((line)))) {
#line 82 "src/parser.tr"
        ({ TrStr _ap_t1304 = (_tr_str_lit_len("...", 3LL)); _tr_str_append(&out, _ap_t1304); });
    }
#line 83 "src/parser.tr"
    TrStr _trret14 = _tr_str_retain(out);
    _tr_str_release(out);
    return _trret14;
}

__attribute__((hot)) long long _clip_col(TrStr line, long long col) {
#line 86 "src/parser.tr"
    long long st = _clip_start(line, col);
#line 87 "src/parser.tr"
    if ((st > 0LL)) {
#line 87 "src/parser.tr"
        return ((col - st) + 3LL);
    }
#line 88 "src/parser.tr"
    return col;
}

__attribute__((hot)) TrStr _spaces(long long n) {
#line 92 "src/parser.tr"
    StringBuilder* sb = StringBuilder_init((n + 1LL));
#line 93 "src/parser.tr"
    long long i = 0LL;
#line 94 "src/parser.tr"
    while ((i < n)) {
#line 95 "src/parser.tr"
        StringBuilder_append_char(sb, 32LL);
#line 96 "src/parser.tr"
        i = (i + 1LL);
    }
#line 97 "src/parser.tr"
    return StringObj_as_str(StringBuilder_to_string(sb));
}

__attribute__((hot)) bool _fstr_hex_ok(char* p, long long at, long long n, long long esc) {
#line 3831 "src/parser.tr"
    long long nd = 2LL;
#line 3832 "src/parser.tr"
    if ((esc == 117LL)) {
#line 3832 "src/parser.tr"
        nd = 4LL;
    }
#line 3833 "src/parser.tr"
    if ((esc == 85LL)) {
#line 3833 "src/parser.tr"
        nd = 8LL;
    }
#line 3834 "src/parser.tr"
    if (((at + nd) > n)) {
#line 3834 "src/parser.tr"
        return false;
    }
#line 3835 "src/parser.tr"
    long long v = 0LL;
#line 3836 "src/parser.tr"
    long long k = 0LL;
#line 3837 "src/parser.tr"
    while ((k < nd)) {
#line 3838 "src/parser.tr"
        long long h = lex_hex_val(((long long)((*_TR_PTR_OFF(p, (at + k))))));
#line 3839 "src/parser.tr"
        if ((h < 0LL)) {
#line 3839 "src/parser.tr"
            return false;
        }
#line 3840 "src/parser.tr"
        v = ((v * 16LL) + h);
#line 3841 "src/parser.tr"
        k = (k + 1LL);
    }
#line 3842 "src/parser.tr"
    if (((esc != 120LL) && (v > 1114111LL))) {
#line 3842 "src/parser.tr"
        return false;
    }
#line 3843 "src/parser.tr"
    return true;
}

__attribute__((hot)) long long _find_fmt_colon(TrStr s) {
#line 3846 "src/parser.tr"
    long long i = 0LL;
#line 3847 "src/parser.tr"
    long long n = _tr_str_lenv((s));
#line 3848 "src/parser.tr"
    long long depth = 0LL;
#line 3849 "src/parser.tr"
    while ((i < n)) {
#line 3850 "src/parser.tr"
        long long c = _tr_str_char_at_codev((s), i);
#line 3851 "src/parser.tr"
        if (((c == 34LL) || (c == 39LL))) {
#line 3853 "src/parser.tr"
            long long qc = c;
#line 3854 "src/parser.tr"
            i = (i + 1LL);
#line 3855 "src/parser.tr"
            while (((i < n) && (_tr_str_char_at_codev((s), i) != qc))) {
#line 3856 "src/parser.tr"
                if ((_tr_str_char_at_codev((s), i) == 92LL)) {
#line 3856 "src/parser.tr"
                    i = (i + 1LL);
                }
#line 3857 "src/parser.tr"
                i = (i + 1LL);
            }
        } else if ((((c == 40LL) || (c == 91LL)) || (c == 123LL))) {
#line 3858 "src/parser.tr"
            depth = (depth + 1LL);
        } else if ((((c == 41LL) || (c == 93LL)) || (c == 125LL))) {
#line 3859 "src/parser.tr"
            depth = (depth - 1LL);
        } else if (((c == 58LL) && (depth == 0LL))) {
#line 3860 "src/parser.tr"
            return i;
        }
#line 3861 "src/parser.tr"
        i = (i + 1LL);
    }
#line 3862 "src/parser.tr"
    return (-1LL);
}

