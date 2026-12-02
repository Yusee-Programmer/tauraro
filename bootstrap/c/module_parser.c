#include "tauraro_types.h"

TrStr Parser__peek_cmp_op(Parser* self);

__attribute__((malloc,returns_nonnull,hot)) Parser* Parser_init(List_Token* tokens, List_i64* lines) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 129 "src/parser.tr"
    Parser* p = ((Parser*)_tr_obj_alloc(sizeof(Parser)));
#line 130 "src/parser.tr"
    p->tokens = ((List_Token*)_tr_coll_retain(tokens));
#line 131 "src/parser.tr"
    { void* _cfn_t697 = (void*)(((List_i64*)_tr_coll_retain(lines))); void* _cfo_t697 = (void*)(p->lines); p->lines = (List_i64*)_cfn_t697; _tr_ar_coll(_cfo_t697, ({ static const _TrDropDesc _tdd_t696 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t696; })); }
#line 132 "src/parser.tr"
    { void* _cfn_t699 = (void*)((void*)List_i64_new()); void* _cfo_t699 = (void*)(p->cols); p->cols = (List_i64*)_cfn_t699; _tr_ar_coll(_cfo_t699, ({ static const _TrDropDesc _tdd_t698 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t698; })); }
#line 133 "src/parser.tr"
    TrStr _sfo_t700 = p->src_text;
    p->src_text = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t700);
#line 134 "src/parser.tr"
    p->pos = 0LL;
#line 135 "src/parser.tr"
    p->error_count = 0LL;
#line 136 "src/parser.tr"
    p->aug_ctr = 0LL;
#line 137 "src/parser.tr"
    TrStr _sfo_t701 = p->current_file;
    p->current_file = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t701);
#line 138 "src/parser.tr"
    { void* _cfn_t704 = (void*)(_tr_dict_new(8LL)); void* _cfo_t704 = (void*)(p->import_aliases); p->import_aliases = (TrMap*)_cfn_t704; _tr_ar_coll(_cfo_t704, ({ static const _TrDropDesc _tdd_t702 = {_TR_DK_STRBOX, 0, 0}; static const _TrDropDesc _tdd_t703 = {_TR_DK_DICT, &_tdd_t702, 0}; &_tdd_t703; })); }
#line 139 "src/parser.tr"
    { void* _cfn_t706 = (void*)((void*)List_TrStr_new()); void* _cfo_t706 = (void*)(p->pub_globals); p->pub_globals = (List_TrStr*)_cfn_t706; _tr_ar_coll(_cfo_t706, ({ static const _TrDropDesc _tdd_t705 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t705; })); }
#line 140 "src/parser.tr"
    p->pending_unsafe = false;
#line 141 "src/parser.tr"
    { void* _cfn_t708 = (void*)((void*)List_i64_new()); void* _cfo_t708 = (void*)(p->decl_lines); p->decl_lines = (List_i64*)_cfn_t708; _tr_ar_coll(_cfo_t708, ({ static const _TrDropDesc _tdd_t707 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t707; })); }
#line 142 "src/parser.tr"
    return p;
}

__attribute__((hot)) void Parser_take_unsafe_def(Parser* self) {
#line 147 "src/parser.tr"
    if ((({ __auto_type _ord_t709 = (Parser_peek(self)); __auto_type _wr = ((_ord_t709.tag == Token_make_KwUnsafe().tag)); _wr; }) && ((self->pos + 1LL) < self->tokens->len))) {
#line 148 "src/parser.tr"
        if (({ __auto_type _ord_t710 = (List_Token_get(self->tokens, (self->pos + 1LL))); __auto_type _wr = ((_ord_t710.tag == Token_make_KwDef().tag)); _wr; })) {
#line 149 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 150 "src/parser.tr"
            self->pending_unsafe = true;
        }
    }
}

__attribute__((hot)) Token Parser_peek(Parser* self) {
#line 153 "src/parser.tr"
    if ((self->pos < self->tokens->len)) {
#line 154 "src/parser.tr"
        return List_Token_get(self->tokens, self->pos);
    }
#line 155 "src/parser.tr"
    return Token_make_Eof();
}

__attribute__((hot)) Token Parser_advance(Parser* self) {
#line 158 "src/parser.tr"
    Token tok = Parser_peek(self);
#line 159 "src/parser.tr"
    if ((self->pos < self->tokens->len)) {
#line 160 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 161 "src/parser.tr"
    return tok;
}

__attribute__((hot)) void Parser_skip_newlines(Parser* self) {
#line 164 "src/parser.tr"
    bool going = true;
#line 165 "src/parser.tr"
    while (going) {
#line 166 "src/parser.tr"
        going = false;
#line 167 "src/parser.tr"
        __auto_type _t711 = Parser_peek(self);
        if (_t711.tag == Token_Newline) {
#line 169 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 170 "src/parser.tr"
            going = true;
        } else if (1) {
            __auto_type _ = _t711;
#line 173 "src/parser.tr"
            /* pass */
        }
    }
}

__attribute__((hot)) void Parser_skip_newlines_and_indent(Parser* self) {
#line 175 "src/parser.tr"
    bool going = true;
#line 176 "src/parser.tr"
    while (going) {
#line 177 "src/parser.tr"
        going = false;
#line 178 "src/parser.tr"
        __auto_type _t712 = Parser_peek(self);
        if ((_t712.tag == Token_Newline || _t712.tag == Token_Indent || _t712.tag == Token_Dedent)) {
#line 180 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 181 "src/parser.tr"
            going = true;
        } else if (1) {
            __auto_type _ = _t712;
#line 184 "src/parser.tr"
            /* pass */
        }
    }
}

__attribute__((hot)) void Parser_expect_newline(Parser* self) {
#line 186 "src/parser.tr"
    __auto_type _t713 = Parser_peek(self);
    if ((_t713.tag == Token_Newline || _t713.tag == Token_Semicolon)) {
#line 188 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if ((_t713.tag == Token_Eof || _t713.tag == Token_Dedent || _t713.tag == Token_Indent || _t713.tag == Token_RBrace || _t713.tag == Token_RParen || _t713.tag == Token_RBracket || _t713.tag == Token_Comma)) {
#line 190 "src/parser.tr"
        /* pass */
    } else if ((_t713.tag == Token_KwElse || _t713.tag == Token_KwElif || _t713.tag == Token_KwExcept || _t713.tag == Token_KwFinally || _t713.tag == Token_KwCase)) {
#line 192 "src/parser.tr"
        /* pass */
    } else if (_t713.tag == Token_Error) {
        __auto_type _ = _t713.data.Error.msg;
#line 194 "src/parser.tr"
        /* pass */
    } else if (1) {
        __auto_type _ = _t713;
#line 198 "src/parser.tr"
        if (((self->pos > 0LL) && (self->pos <= self->tokens->len))) {
#line 199 "src/parser.tr"
            __auto_type _t714 = List_Token_get(self->tokens, (self->pos - 1LL));
            if ((_t714.tag == Token_Newline || _t714.tag == Token_Dedent || _t714.tag == Token_Semicolon)) {
                return;
            } else if (1) {
                __auto_type _ = _t714;
                /* pass */
            }
        }
#line 205 "src/parser.tr"
        Parser_emit_diag(self, _tr_str_lit_len("unexpected token after the end of the statement", 47LL), _tr_str_lit_len("each statement goes on its own line (or separate them with ';') - check for a missing operator, comma or ')' before this token.", 127LL));
#line 206 "src/parser.tr"
        while (true) {
#line 207 "src/parser.tr"
            __auto_type _t715 = Parser_peek(self);
            if ((_t715.tag == Token_Newline || _t715.tag == Token_Eof || _t715.tag == Token_Dedent || _t715.tag == Token_Semicolon)) {
#line 209 "src/parser.tr"
                break;
            } else if (1) {
                __auto_type _ = _t715;
                self->pos = (self->pos + 1LL);
            }
        }
    }
}

__attribute__((hot)) void Parser_close_params(Parser* self) {
#line 215 "src/parser.tr"
    if (({ __auto_type _ord_t716 = (Parser_peek(self)); __auto_type _wr = ((_ord_t716.tag == Token_make_RParen().tag)); _wr; })) {
#line 216 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else {
#line 218 "src/parser.tr"
        Parser_emit_diag(self, _tr_str_lit_len("expected ')' to close the parameter list", 40LL), _tr_str_lit_len("check for a missing ')' or a stray character in the parameters (a parameter is written 'name: Type').", 101LL));
    }
}

__attribute__((hot)) void Parser_emit_diag_prev(Parser* self, TrStr msg, TrStr hint) {
#line 223 "src/parser.tr"
    if ((self->pos > 0LL)) {
#line 224 "src/parser.tr"
        self->pos = (self->pos - 1LL);
#line 225 "src/parser.tr"
        Parser_emit_diag(self, msg, hint);
#line 226 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else {
#line 228 "src/parser.tr"
        Parser_emit_diag(self, msg, hint);
    }
}

__attribute__((hot)) bool Parser_at_end(Parser* self) {
#line 231 "src/parser.tr"
    __auto_type _t717 = Parser_peek(self);
    if (_t717.tag == Token_Eof) {
#line 233 "src/parser.tr"
        return true;
    } else if (1) {
        __auto_type _ = _t717;
#line 235 "src/parser.tr"
        /* pass */
    }
#line 236 "src/parser.tr"
    return false;
}

__attribute__((hot)) long long Parser_cur_line(Parser* self) {
#line 239 "src/parser.tr"
    if ((self->pos < self->lines->len)) {
#line 240 "src/parser.tr"
        return List_i64_get(self->lines, self->pos);
    }
#line 241 "src/parser.tr"
    if ((self->lines->len > 0LL)) {
#line 242 "src/parser.tr"
        return List_i64_get(self->lines, (self->lines->len - 1LL));
    }
#line 243 "src/parser.tr"
    return 0LL;
}

__attribute__((hot)) long long Parser_cur_col(Parser* self) {
#line 248 "src/parser.tr"
    if ((self->pos < self->cols->len)) {
#line 249 "src/parser.tr"
        return List_i64_get(self->cols, self->pos);
    }
#line 250 "src/parser.tr"
    if ((self->cols->len > 0LL)) {
#line 251 "src/parser.tr"
        return List_i64_get(self->cols, (self->cols->len - 1LL));
    }
#line 252 "src/parser.tr"
    return 0LL;
}

__attribute__((hot)) void Parser_emit_diag(Parser* self, TrStr msg, TrStr hint) {
#line 263 "src/parser.tr"
    long long ln = Parser_cur_line(self);
#line 264 "src/parser.tr"
    long long col = Parser_cur_col(self);
#line 265 "src/parser.tr"
    ({ __auto_type _ord_t718 = (({ TrStr _tr_cl = (c_red(_tr_str_lit_len("error", 5LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); ({ ({ TrStr _ps = ({ TrStr _tr_cl = (_ord_t718); TrStr _tr_cr = (c_bold(msg)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); }); });
#line 266 "src/parser.tr"
    TrStr loc = _tr_str_lit_len("", 0LL);
#line 267 "src/parser.tr"
    if ((_tr_str_lenv((self->current_file)) > 0LL)) {
#line 268 "src/parser.tr"
        TrStr _strtmp_t719 = _tr_str_retain(self->current_file);
        _tr_str_release(loc);
        loc = _strtmp_t719;
    }
#line 269 "src/parser.tr"
    TrStr head = ({ TrStr _tr_cl = (_tr_strx_concatv((loc), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ln)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
#line 270 "src/parser.tr"
    if ((col > 0LL)) {
#line 271 "src/parser.tr"
        ({ TrStr _ap_t720 = (_tr_str_lit_len(":", 1LL)); TrStr _ap_t721 = (_tr_str_wrap(_tr_int_to_str((long long)(col)))); _tr_str_append(&head, _ap_t720); _tr_str_append(&head, _ap_t721); _tr_str_release(_ap_t721); });
    }
#line 272 "src/parser.tr"
    ({ ({ TrStr _ps = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (c_cyan(_tr_str_lit_len("-->", 3LL))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("  ", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (head)); _tr_str_release(_tr_cl); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); });
#line 274 "src/parser.tr"
    if (((_tr_str_lenv((self->src_text)) > 0LL) && (ln > 0LL))) {
#line 275 "src/parser.tr"
        TrStr srcline = ({ TrStr _apt_t722 = _tr_str_retain(self->src_text); __auto_type _wr = (_nth_source_line(_apt_t722, ln)); _tr_str_release(_apt_t722); _wr; });
#line 276 "src/parser.tr"
        long long full_col = col;
#line 277 "src/parser.tr"
        long long col1 = _clip_col(srcline, full_col);
#line 278 "src/parser.tr"
        TrStr _strtmp_t723 = _clip_line(srcline, full_col);
        _tr_str_release(srcline);
        srcline = _strtmp_t723;
#line 279 "src/parser.tr"
        if ((_tr_str_lenv((srcline)) > 0LL)) {
#line 280 "src/parser.tr"
            TrStr gnum = ({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ln)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("   ", 3LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" | ", 3LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 281 "src/parser.tr"
            TrStr gbar = ({ TrStr _tr_cl = (_spaces((_tr_str_lenv((gnum)) - 2LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("| ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 282 "src/parser.tr"
            ({ ({ TrStr _ps = ({ TrStr _tr_cl = (c_dim(gnum)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (srcline)); _tr_str_release(_tr_cl); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); });
#line 283 "src/parser.tr"
            if ((col1 > 0LL)) {
#line 286 "src/parser.tr"
                long long width = 1LL;
#line 287 "src/parser.tr"
                if ((((self->pos + 1LL) < self->cols->len) && ((self->pos + 1LL) < self->lines->len))) {
#line 288 "src/parser.tr"
                    if ((List_i64_get(self->lines, (self->pos + 1LL)) == ln)) {
#line 289 "src/parser.tr"
                        long long d = (List_i64_get(self->cols, (self->pos + 1LL)) - col);
#line 290 "src/parser.tr"
                        if (((d > 0LL) && (d < 200LL))) {
#line 291 "src/parser.tr"
                            width = d;
                        }
                    }
                }
#line 292 "src/parser.tr"
                ({ __auto_type _ord_t724 = (c_dim(gbar)); __auto_type _ord_t726 = (({ TrStr _tr_cl = (_ord_t724); TrStr _tr_cr = (_spaces((col1 - 1LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _at_t725 = (repeat_char(_tr_str_lit_len("^", 1LL), width)); ({ ({ TrStr _ps = ({ TrStr _tr_cl = (_ord_t726); TrStr _tr_cr = (c_red(_at_t725)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); }); _tr_str_release(_at_t725); });
            }
            _tr_str_release(gnum);
        }
    }
#line 293 "src/parser.tr"
    if ((_tr_str_lenv((hint)) > 0LL)) {
#line 294 "src/parser.tr"
        ({ ({ TrStr _ps = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (c_green(_tr_str_lit_len("= help", 6LL))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("  ", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (hint)); _tr_str_release(_tr_cl); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); });
    }
#line 295 "src/parser.tr"
    self->error_count = (self->error_count + 1LL);
    _tr_str_release(loc);
    _tr_str_release(head);
}

__attribute__((hot)) TrStr Parser_consume_ident(Parser* self) {
#line 298 "src/parser.tr"
    __auto_type _t727 = Parser_peek(self);
    if (_t727.tag == Token_Ident) {
        __auto_type name = _t727.data.Ident.name;
#line 300 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 301 "src/parser.tr"
        TrStr _trret15 = _tr_str_retain(name);
        return _trret15;
    } else if (_t727.tag == Token_KwInt) {
#line 303 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 304 "src/parser.tr"
        return _tr_str_lit_len("int", 3LL);
    } else if (_t727.tag == Token_KwFloat) {
#line 306 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 307 "src/parser.tr"
        return _tr_str_lit_len("float", 5LL);
    } else if (_t727.tag == Token_KwBool) {
#line 309 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 310 "src/parser.tr"
        return _tr_str_lit_len("bool", 4LL);
    } else if ((_t727.tag == Token_KwStr || _t727.tag == Token_KwString)) {
#line 312 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 313 "src/parser.tr"
        return _tr_str_lit_len("str", 3LL);
    } else if (_t727.tag == Token_KwChar) {
#line 315 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 316 "src/parser.tr"
        return _tr_str_lit_len("char", 4LL);
    } else if (_t727.tag == Token_KwVoid) {
#line 318 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 319 "src/parser.tr"
        return _tr_str_lit_len("void", 4LL);
    } else if (_t727.tag == Token_KwExtend) {
#line 322 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 323 "src/parser.tr"
        return _tr_str_lit_len("extend", 6LL);
    } else if (_t727.tag == Token_KwNone) {
#line 326 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 327 "src/parser.tr"
        return _tr_str_lit_len("None", 4LL);
    } else if (_t727.tag == Token_KwLambda) {
#line 330 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 331 "src/parser.tr"
        return _tr_str_lit_len("lambda", 6LL);
    } else if (_t727.tag == Token_KwSpawn) {
#line 334 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 335 "src/parser.tr"
        return _tr_str_lit_len("spawn", 5LL);
    } else if (_t727.tag == Token_KwAsync) {
#line 338 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 339 "src/parser.tr"
        return _tr_str_lit_len("async", 5LL);
    } else if (1) {
        __auto_type _ = _t727;
#line 341 "src/parser.tr"
        /* pass */
    }
#line 342 "src/parser.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr Parser_consume_method_ident(Parser* self) {
#line 355 "src/parser.tr"
    TrStr base = Parser_consume_ident(self);
#line 356 "src/parser.tr"
    if ((!_tr_str_eqv((base), (_tr_str_lit_len("", 0LL))))) {
#line 356 "src/parser.tr"
        TrStr _trret16 = _tr_str_retain(base);
        _tr_str_release(base);
        return _trret16;
    }
#line 372 "src/parser.tr"
    __auto_type _t728 = Parser_peek(self);
    if (_t728.tag == Token_KwDef) {
#line 374 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 375 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("def", 3LL);
    } else if (_t728.tag == Token_KwClass) {
#line 377 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 378 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("class", 5LL);
    } else if (_t728.tag == Token_KwEnum) {
#line 380 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 381 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("enum", 4LL);
    } else if (_t728.tag == Token_KwInterface) {
#line 383 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 384 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("interface", 9LL);
    } else if (_t728.tag == Token_KwStruct) {
#line 386 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 387 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("struct", 6LL);
    } else if (_t728.tag == Token_KwIf) {
#line 389 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 390 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("if", 2LL);
    } else if (_t728.tag == Token_KwElif) {
#line 392 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 393 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("elif", 4LL);
    } else if (_t728.tag == Token_KwElse) {
#line 395 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 396 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("else", 4LL);
    } else if (_t728.tag == Token_KwFor) {
#line 398 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 399 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("for", 3LL);
    } else if (_t728.tag == Token_KwWhile) {
#line 401 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 402 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("while", 5LL);
    } else if (_t728.tag == Token_KwLoop) {
#line 404 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 405 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("loop", 4LL);
    } else if (_t728.tag == Token_KwReturn) {
#line 407 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 408 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("return", 6LL);
    } else if (_t728.tag == Token_KwBreak) {
#line 410 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 411 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("break", 5LL);
    } else if (_t728.tag == Token_KwContinue) {
#line 413 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 414 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("continue", 8LL);
    } else if (_t728.tag == Token_KwPass) {
#line 416 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 417 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("pass", 4LL);
    } else if (_t728.tag == Token_KwMatch) {
#line 419 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 420 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("match", 5LL);
    } else if (_t728.tag == Token_KwCase) {
#line 422 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 423 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("case", 4LL);
    } else if (_t728.tag == Token_KwTry) {
#line 425 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 426 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("try", 3LL);
    } else if (_t728.tag == Token_KwExcept) {
#line 428 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 429 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("except", 6LL);
    } else if (_t728.tag == Token_KwFinally) {
#line 431 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 432 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("finally", 7LL);
    } else if (_t728.tag == Token_KwRaise) {
#line 434 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 435 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("raise", 5LL);
    } else if (_t728.tag == Token_KwAssert) {
#line 437 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 438 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("assert", 6LL);
    } else if (_t728.tag == Token_KwWith) {
#line 440 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 441 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("with", 4LL);
    } else if (_t728.tag == Token_KwDefer) {
#line 443 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 444 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("defer", 5LL);
    } else if (_t728.tag == Token_KwAsm) {
#line 446 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 447 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("asm", 3LL);
    } else if (_t728.tag == Token_KwTaskGroup) {
#line 449 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 450 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("taskgroup", 9LL);
    } else if (_t728.tag == Token_KwImplements) {
#line 452 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 453 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("implements", 10LL);
    } else if (_t728.tag == Token_KwImport) {
#line 455 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 456 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("import", 6LL);
    } else if (_t728.tag == Token_KwFrom) {
#line 458 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 459 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("from", 4LL);
    } else if (_t728.tag == Token_KwAs) {
#line 461 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 462 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("as", 2LL);
    } else if (_t728.tag == Token_KwIn) {
#line 464 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 465 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("in", 2LL);
    } else if (_t728.tag == Token_KwMut) {
#line 467 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 468 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("mut", 3LL);
    } else if (_t728.tag == Token_KwShared) {
#line 470 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 471 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("shared", 6LL);
    } else if (_t728.tag == Token_KwExtern) {
#line 473 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 474 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("extern", 6LL);
    } else if (_t728.tag == Token_KwUnsafe) {
#line 476 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 477 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("unsafe", 6LL);
    } else if (_t728.tag == Token_KwThrows) {
#line 479 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 480 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("throws", 6LL);
    } else if (_t728.tag == Token_KwExtends) {
#line 482 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 483 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("extends", 7LL);
    } else if (_t728.tag == Token_KwAwait) {
#line 485 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 486 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("await", 5LL);
    } else if (_t728.tag == Token_KwYield) {
#line 488 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 489 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("yield", 5LL);
    } else if (_t728.tag == Token_KwPub) {
#line 491 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 492 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("pub", 3LL);
    } else if (_t728.tag == Token_KwStatic) {
#line 494 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 495 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("static", 6LL);
    } else if (_t728.tag == Token_KwConst) {
#line 497 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 498 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("const", 5LL);
    } else if (_t728.tag == Token_KwActor) {
#line 500 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 501 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("actor", 5LL);
    } else if (_t728.tag == Token_KwSuper) {
#line 503 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 504 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("super", 5LL);
    } else if (_t728.tag == Token_KwExport) {
#line 506 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 507 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("export", 6LL);
    } else if (_t728.tag == Token_KwDecorator) {
#line 509 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 510 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("decorator", 9LL);
    } else if (_t728.tag == Token_KwMacro) {
#line 512 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 513 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("macro", 5LL);
    } else if (_t728.tag == Token_KwDo) {
#line 515 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 516 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("do", 2LL);
    } else if (_t728.tag == Token_KwSizeOf) {
#line 518 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 519 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("sizeof", 6LL);
    } else if (_t728.tag == Token_KwIs) {
#line 521 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 522 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("is", 2LL);
    } else if (_t728.tag == Token_KwTrue) {
#line 524 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 525 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("true", 4LL);
    } else if (_t728.tag == Token_KwFalse) {
#line 527 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 528 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("false", 5LL);
    } else if (_t728.tag == Token_KwAnd) {
#line 530 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 531 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("and", 3LL);
    } else if (_t728.tag == Token_KwOr) {
#line 533 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 534 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("or", 2LL);
    } else if (_t728.tag == Token_KwNot) {
#line 536 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 537 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("not", 3LL);
    } else if (1) {
        __auto_type _ = _t728;
#line 539 "src/parser.tr"
        /* pass */
    }
#line 540 "src/parser.tr"
    _tr_str_release(base);
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr Parser_consume_module_ident(Parser* self) {
#line 545 "src/parser.tr"
    __auto_type _t729 = Parser_peek(self);
    if (_t729.tag == Token_KwAsync) {
#line 547 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 548 "src/parser.tr"
        return _tr_str_lit_len("async", 5LL);
    } else if (_t729.tag == Token_KwMatch) {
#line 550 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 551 "src/parser.tr"
        return _tr_str_lit_len("match", 5LL);
    } else if (_t729.tag == Token_KwFor) {
#line 553 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 554 "src/parser.tr"
        return _tr_str_lit_len("for", 3LL);
    } else if (_t729.tag == Token_KwIn) {
#line 556 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 557 "src/parser.tr"
        return _tr_str_lit_len("in", 2LL);
    } else if (_t729.tag == Token_KwIs) {
#line 559 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 560 "src/parser.tr"
        return _tr_str_lit_len("is", 2LL);
    } else if (1) {
        __auto_type _ = _t729;
#line 562 "src/parser.tr"
        return Parser_consume_ident(self);
    }
#line 563 "src/parser.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) AstType* Parser_parse_type(Parser* self) {
#line 568 "src/parser.tr"
    TrStr name = _tr_str_lit_len("", 0LL);
#line 569 "src/parser.tr"
    __auto_type _t730 = Parser_peek(self);
    if (_t730.tag == Token_KwNone) {
#line 571 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 572 "src/parser.tr"
        _tr_str_release(name);
        return AstType_init(_tr_str_lit_len("void", 4LL));
    } else if (_t730.tag == Token_LParen) {
#line 575 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 576 "src/parser.tr"
        AstType* tup_t = AstType_init(_tr_str_lit_len("Tuple", 5LL));
#line 577 "src/parser.tr"
        while ((({ __auto_type _ord_t731 = (Parser_peek(self)); __auto_type _wr = ((_ord_t731.tag != Token_make_RParen().tag)); _wr; }) && ({ __auto_type _ord_t732 = (Parser_peek(self)); __auto_type _wr = ((_ord_t732.tag != Token_make_Eof().tag)); _wr; }))) {
#line 578 "src/parser.tr"
            AstType* elem_t = Parser_parse_type(self);
#line 579 "src/parser.tr"
            ({ __auto_type _ord_t733 = (box_asttype(elem_t)); List_ptr_append(tup_t->args, _ord_t733); });
#line 580 "src/parser.tr"
            if (({ __auto_type _ord_t734 = (Parser_peek(self)); __auto_type _wr = ((_ord_t734.tag == Token_make_Comma().tag)); _wr; })) {
#line 580 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
        }
#line 581 "src/parser.tr"
        if (({ __auto_type _ord_t735 = (Parser_peek(self)); __auto_type _wr = ((_ord_t735.tag == Token_make_RParen().tag)); _wr; })) {
#line 581 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 582 "src/parser.tr"
        _tr_str_release(name);
        return tup_t;
    } else if (_t730.tag == Token_LBracket) {
#line 585 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 586 "src/parser.tr"
        AstType* arr_t = AstType_init(_tr_str_lit_len("Array", 5LL));
#line 587 "src/parser.tr"
        AstType* arr_elem = Parser_parse_type(self);
#line 588 "src/parser.tr"
        ({ __auto_type _ord_t736 = (box_asttype(arr_elem)); List_ptr_append(arr_t->args, _ord_t736); });
#line 589 "src/parser.tr"
        if (({ __auto_type _ord_t737 = (Parser_peek(self)); __auto_type _wr = ((_ord_t737.tag == Token_make_Semicolon().tag)); _wr; })) {
#line 590 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 591 "src/parser.tr"
            __auto_type _t738 = Parser_peek(self);
            if (_t738.tag == Token_IntLit) {
                __auto_type arr_sz = _t738.data.IntLit.val;
#line 593 "src/parser.tr"
                arr_t->array_size = arr_sz;
#line 594 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t738;
                /* pass */
            }
        } else if (({ __auto_type _ord_t739 = (Parser_peek(self)); __auto_type _wr = ((_ord_t739.tag == Token_make_RBracket().tag)); _wr; })) {
#line 597 "src/parser.tr"
            Parser_emit_diag(self, _tr_str_lit_len("an array type needs a length", 28LL), _tr_str_lit_len("write a fixed-size array as '[T; N]' (e.g. '[u8; 16]'), or use List[T] for a growable list.", 91LL));
        }
#line 598 "src/parser.tr"
        if (({ __auto_type _ord_t740 = (Parser_peek(self)); __auto_type _wr = ((_ord_t740.tag == Token_make_RBracket().tag)); _wr; })) {
#line 598 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 599 "src/parser.tr"
        _tr_str_release(name);
        return arr_t;
    } else if (_t730.tag == Token_KwDef) {
#line 604 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 605 "src/parser.tr"
        AstType* dfn_t = AstType_init(_tr_str_lit_len("def", 3LL));
#line 606 "src/parser.tr"
        if (({ __auto_type _ord_t741 = (Parser_peek(self)); __auto_type _wr = ((_ord_t741.tag == Token_make_LParen().tag)); _wr; })) {
#line 607 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 608 "src/parser.tr"
            while ((({ __auto_type _ord_t742 = (Parser_peek(self)); __auto_type _wr = ((_ord_t742.tag != Token_make_RParen().tag)); _wr; }) && ({ __auto_type _ord_t743 = (Parser_peek(self)); __auto_type _wr = ((_ord_t743.tag != Token_make_Eof().tag)); _wr; }))) {
#line 609 "src/parser.tr"
                long long dpos0 = self->pos;
#line 610 "src/parser.tr"
                AstType* dpt = Parser_parse_type(self);
#line 611 "src/parser.tr"
                ({ __auto_type _ord_t744 = (box_asttype(dpt)); List_ptr_append(dfn_t->args, _ord_t744); });
#line 612 "src/parser.tr"
                if (({ __auto_type _ord_t745 = (Parser_peek(self)); __auto_type _wr = ((_ord_t745.tag == Token_make_Comma().tag)); _wr; })) {
#line 612 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                }
#line 613 "src/parser.tr"
                if ((self->pos == dpos0)) {
#line 613 "src/parser.tr"
                    break;
                }
            }
#line 614 "src/parser.tr"
            if (({ __auto_type _ord_t746 = (Parser_peek(self)); __auto_type _wr = ((_ord_t746.tag == Token_make_RParen().tag)); _wr; })) {
#line 614 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
        }
#line 617 "src/parser.tr"
        AstType** dthrows = (AstType**)(0LL);
#line 618 "src/parser.tr"
        if (({ __auto_type _ord_t747 = (Parser_peek(self)); __auto_type _wr = ((_ord_t747.tag == Token_make_KwThrows().tag)); _wr; })) {
#line 619 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 620 "src/parser.tr"
            dthrows = box_asttype(Parser_parse_type(self));
        }
#line 621 "src/parser.tr"
        AstType* dret = AstType_init(_tr_str_lit_len("void", 4LL));
#line 622 "src/parser.tr"
        if (({ __auto_type _ord_t748 = (Parser_peek(self)); __auto_type _wr = ((_ord_t748.tag == Token_make_Arrow().tag)); _wr; })) {
#line 623 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 624 "src/parser.tr"
            dret = Parser_parse_type(self);
        }
#line 625 "src/parser.tr"
        if ((((unsigned long long)(dthrows)) != ((unsigned long long)(0LL)))) {
#line 626 "src/parser.tr"
            dret = throws_result_type(dret, dthrows);
        }
#line 627 "src/parser.tr"
        ({ __auto_type _ord_t749 = (box_asttype(dret)); List_ptr_append(dfn_t->args, _ord_t749); });
#line 628 "src/parser.tr"
        _tr_str_release(name);
        return dfn_t;
    } else if (_t730.tag == Token_KwMut) {
#line 632 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 633 "src/parser.tr"
        TrStr mr_name = Parser_consume_ident(self);
#line 634 "src/parser.tr"
        if (_tr_str_eqv((mr_name), (_tr_str_lit_len("ref", 3LL)))) {
#line 635 "src/parser.tr"
            AstType* mr_inner = Parser_parse_type(self);
#line 636 "src/parser.tr"
            mr_inner->is_borrow = true;
#line 637 "src/parser.tr"
            mr_inner->is_mut_borrow = true;
#line 638 "src/parser.tr"
            _tr_str_release(mr_name);
            _tr_str_release(name);
            return mr_inner;
        }
#line 640 "src/parser.tr"
        Parser_emit_diag_prev(self, _tr_str_lit_len("'mut' in a type must be followed by 'ref'", 41LL), _tr_str_lit_len("write 'mut ref T' for an exclusive borrow, or just 'T' for an owned value (mutability is declared on the variable, not the type).", 129LL));
#line 641 "src/parser.tr"
        _tr_str_release(mr_name);
        _tr_str_release(name);
        return AstType_init(_tr_str_lit_len("void", 4LL));
    } else if (1) {
        __auto_type _ = _t730;
#line 643 "src/parser.tr"
        TrStr _strtmp_t750 = Parser_consume_ident(self);
        _tr_str_release(name);
        name = _strtmp_t750;
    }
#line 645 "src/parser.tr"
    if (_tr_str_eqv((name), (_tr_str_lit_len("", 0LL)))) {
#line 646 "src/parser.tr"
        Parser_emit_diag_prev(self, _tr_str_lit_len("expected a type here", 20LL), _tr_str_lit_len("write a type name such as 'int', 'str', 'List[int]' or a class name.", 68LL));
#line 648 "src/parser.tr"
        __auto_type _t751 = Parser_peek(self);
        if ((_t751.tag == Token_Eof || _t751.tag == Token_RParen || _t751.tag == Token_RBracket)) {
            /* pass */
        } else if (1) {
            __auto_type _ = _t751;
            self->pos = (self->pos + 1LL);
        }
#line 651 "src/parser.tr"
        _tr_str_release(name);
        return AstType_init(_tr_str_lit_len("void", 4LL));
    }
#line 657 "src/parser.tr"
    if (_tr_str_eqv((name), (_tr_str_lit_len("ref", 3LL)))) {
#line 658 "src/parser.tr"
        AstType* ref_inner = Parser_parse_type(self);
#line 659 "src/parser.tr"
        ref_inner->is_borrow = true;
#line 660 "src/parser.tr"
        _tr_str_release(name);
        return ref_inner;
    }
#line 663 "src/parser.tr"
    __auto_type _t752 = Parser_peek(self);
    if (_t752.tag == Token_LBracket) {
#line 665 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 666 "src/parser.tr"
        AstType* t = AstType_init(name);
#line 667 "src/parser.tr"
        bool going = true;
#line 668 "src/parser.tr"
        while (going) {
#line 669 "src/parser.tr"
            __auto_type _t753 = Parser_peek(self);
            if ((_t753.tag == Token_RBracket || _t753.tag == Token_Eof)) {
#line 671 "src/parser.tr"
                going = false;
            } else if (1) {
                __auto_type _ = _t753;
#line 673 "src/parser.tr"
                /* pass */
            }
#line 674 "src/parser.tr"
            if (going) {
#line 675 "src/parser.tr"
                __auto_type arg_t = Parser_parse_type(self);
#line 676 "src/parser.tr"
                ({ __auto_type _ord_t754 = (box_asttype(arg_t)); List_ptr_append(t->args, _ord_t754); });
#line 677 "src/parser.tr"
                __auto_type _t755 = Parser_peek(self);
                if (_t755.tag == Token_Comma) {
#line 679 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                } else if (_t755.tag == Token_Semicolon) {
#line 684 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 685 "src/parser.tr"
                    __auto_type _t756 = Parser_peek(self);
                    if (_t756.tag == Token_IntLit) {
                        __auto_type gsz = _t756.data.IntLit.val;
#line 687 "src/parser.tr"
                        t->array_size = gsz;
#line 688 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    } else if (1) {
                        __auto_type _ = _t756;
                        /* pass */
                    }
#line 690 "src/parser.tr"
                    going = false;
                } else if (1) {
                    __auto_type _ = _t755;
#line 692 "src/parser.tr"
                    going = false;
                }
            }
        }
#line 693 "src/parser.tr"
        __auto_type _t757 = Parser_peek(self);
        if (_t757.tag == Token_RBracket) {
#line 695 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t757;
#line 697 "src/parser.tr"
            ({ TrStr _at_t758 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '[' in the type '", 26LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[...]'", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t758, _tr_str_lit_len("add the matching ']' after the type arguments.", 46LL)); _tr_str_release(_at_t758); });
        }
#line 698 "src/parser.tr"
        _tr_str_release(name);
        return t;
    } else if (1) {
        __auto_type _ = _t752;
#line 700 "src/parser.tr"
        /* pass */
    }
#line 701 "src/parser.tr"
    return AstType_init(name);
}

__attribute__((hot)) List_ptr* Parser_parse_param_list(Parser* self) {
#line 706 "src/parser.tr"
    List_ptr* pl = (void*)List_ptr_new();
#line 707 "src/parser.tr"
    bool going = true;
#line 708 "src/parser.tr"
    while (going) {
#line 709 "src/parser.tr"
        Parser_skip_newlines_and_indent(self);
#line 710 "src/parser.tr"
        __auto_type _t759 = Parser_peek(self);
        if ((_t759.tag == Token_RParen || _t759.tag == Token_Eof)) {
#line 712 "src/parser.tr"
            going = false;
        } else if (1) {
            __auto_type _ = _t759;
#line 714 "src/parser.tr"
            /* pass */
        }
#line 715 "src/parser.tr"
        if (going) {
#line 716 "src/parser.tr"
            TrStr item_name = Parser_consume_ident(self);
#line 729 "src/parser.tr"
            if (((_tr_str_eqv((item_name), (_tr_str_lit_len("", 0LL))) && ({ __auto_type _ord_t760 = (Parser_peek(self)); __auto_type _wr = ((_ord_t760.tag != Token_make_RParen().tag)); _wr; })) && ({ __auto_type _ord_t761 = (Parser_peek(self)); __auto_type _wr = ((_ord_t761.tag != Token_make_Eof().tag)); _wr; }))) {
#line 730 "src/parser.tr"
                Parser_emit_diag(self, _tr_str_lit_len("expected a parameter name, found a reserved keyword", 51LL), _tr_str_lit_len("reserved words cannot be used as a parameter name (they introduce a new binding, same as a 'mut'/'let' variable) — rename this parameter.", 139LL));
#line 731 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
#line 732 "src/parser.tr"
            if ((!_tr_str_eqv((item_name), (_tr_str_lit_len("", 0LL))))) {
#line 733 "src/parser.tr"
                AstType** ty_ptr = (AstType**)(0LL);
#line 734 "src/parser.tr"
                __auto_type _t762 = Parser_peek(self);
                if (_t762.tag == Token_Colon) {
#line 736 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 737 "src/parser.tr"
                    __auto_type ty = Parser_parse_type(self);
#line 740 "src/parser.tr"
                    if (({ __auto_type _ord_t763 = (Parser_peek(self)); __auto_type _wr = ((_ord_t763.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 741 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
#line 742 "src/parser.tr"
                        ty->from_param = Parser_consume_ident(self);
#line 743 "src/parser.tr"
                        ({ TrStr _apt_t764 = _tr_str_retain(ty->from_param); List_TrStr_append(ty->from_regions, _apt_t764); _tr_str_release(_apt_t764); });
                    }
#line 744 "src/parser.tr"
                    ty_ptr = box_asttype(ty);
                } else if (1) {
                    __auto_type _ = _t762;
#line 750 "src/parser.tr"
                    if (_tr_str_eqv((item_name), (_tr_str_lit_len("ref", 3LL)))) {
#line 751 "src/parser.tr"
                        AstType* bt = Parser_parse_type(self);
#line 752 "src/parser.tr"
                        bt->is_borrow = true;
#line 753 "src/parser.tr"
                        if (({ __auto_type _ord_t765 = (Parser_peek(self)); __auto_type _wr = ((_ord_t765.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 754 "src/parser.tr"
                            self->pos = (self->pos + 1LL);
#line 755 "src/parser.tr"
                            bt->from_param = Parser_consume_ident(self);
#line 756 "src/parser.tr"
                            ({ TrStr _apt_t766 = _tr_str_retain(bt->from_param); List_TrStr_append(bt->from_regions, _apt_t766); _tr_str_release(_apt_t766); });
                        }
#line 757 "src/parser.tr"
                        ty_ptr = box_asttype(bt);
#line 760 "src/parser.tr"
                        TrStr _strtmp_t767 = _tr_str_retain(bt->name);
                        _tr_str_release(item_name);
                        item_name = _strtmp_t767;
                    }
                }
#line 761 "src/parser.tr"
                Param* p = Param_init(item_name, ty_ptr);
#line 762 "src/parser.tr"
                if ((((unsigned long long)(ty_ptr)) != ((unsigned long long)(0LL)))) {
#line 763 "src/parser.tr"
                    if ((*ty_ptr)->is_borrow) {
#line 764 "src/parser.tr"
                        p->is_ref = true;
                    }
#line 765 "src/parser.tr"
                    if ((*ty_ptr)->is_mut_borrow) {
#line 766 "src/parser.tr"
                        p->is_mut_ref = true;
                    }
                }
#line 769 "src/parser.tr"
                if (({ __auto_type _ord_t768 = (Parser_peek(self)); __auto_type _wr = ((_ord_t768.tag == Token_make_DotDotDot().tag)); _wr; })) {
#line 770 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 771 "src/parser.tr"
                    p->is_variadic = true;
                }
#line 772 "src/parser.tr"
                List_ptr_append(pl, _tr_obj_retain(p));
#line 773 "src/parser.tr"
                __auto_type _t769 = Parser_peek(self);
                if (_t769.tag == Token_Comma) {
#line 775 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 776 "src/parser.tr"
                    Parser_skip_newlines_and_indent(self);
                } else if (1) {
                    __auto_type _ = _t769;
#line 778 "src/parser.tr"
                    going = false;
                }
            } else {
#line 780 "src/parser.tr"
                going = false;
            }
        }
    }
#line 781 "src/parser.tr"
    return pl;
}

__attribute__((hot)) Block* Parser_parse_block(Parser* self) {
#line 786 "src/parser.tr"
    Block* b = Block_init();
#line 787 "src/parser.tr"
    bool is_inline = false;
#line 788 "src/parser.tr"
    __auto_type _t770 = Parser_peek(self);
    if (_t770.tag == Token_Indent) {
#line 790 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (_t770.tag == Token_Newline) {
#line 792 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 793 "src/parser.tr"
        Parser_skip_newlines_and_indent(self);
    } else if (1) {
        __auto_type _ = _t770;
#line 795 "src/parser.tr"
        is_inline = true;
    }
#line 797 "src/parser.tr"
    if (is_inline) {
#line 798 "src/parser.tr"
        Block_push(b, box_stmt(Stmt_ctor_SLine(Parser_cur_line(self))));
#line 799 "src/parser.tr"
        Block_push(b, Parser_parse_stmt(self));
#line 800 "src/parser.tr"
        bool semi_going = true;
#line 801 "src/parser.tr"
        while (semi_going) {
#line 802 "src/parser.tr"
            semi_going = false;
#line 803 "src/parser.tr"
            __auto_type _t771 = Parser_peek(self);
            if (_t771.tag == Token_Semicolon) {
#line 806 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 807 "src/parser.tr"
                __auto_type _t772 = Parser_peek(self);
                if ((_t772.tag == Token_Newline || _t772.tag == Token_Eof || _t772.tag == Token_Dedent)) {
#line 809 "src/parser.tr"
                    /* pass */
                } else if (1) {
                    __auto_type _ = _t772;
#line 811 "src/parser.tr"
                    Block_push(b, box_stmt(Stmt_ctor_SLine(Parser_cur_line(self))));
#line 812 "src/parser.tr"
                    Block_push(b, Parser_parse_stmt(self));
#line 813 "src/parser.tr"
                    semi_going = true;
                }
            } else if (1) {
                __auto_type _ = _t771;
#line 817 "src/parser.tr"
                if ((self->pos > 0LL)) {
#line 818 "src/parser.tr"
                    __auto_type _t773 = List_Token_get(self->tokens, (self->pos - 1LL));
                    if (_t773.tag == Token_Semicolon) {
#line 820 "src/parser.tr"
                        __auto_type _t774 = Parser_peek(self);
                        if ((_t774.tag == Token_Newline || _t774.tag == Token_Eof || _t774.tag == Token_Dedent)) {
#line 822 "src/parser.tr"
                            /* pass */
                        } else if (1) {
                            __auto_type _ = _t774;
#line 824 "src/parser.tr"
                            Block_push(b, box_stmt(Stmt_ctor_SLine(Parser_cur_line(self))));
#line 825 "src/parser.tr"
                            Block_push(b, Parser_parse_stmt(self));
#line 826 "src/parser.tr"
                            semi_going = true;
                        }
                    } else if (1) {
                        __auto_type _ = _t773;
#line 828 "src/parser.tr"
                        /* pass */
                    }
                }
            }
        }
#line 829 "src/parser.tr"
        return b;
    }
#line 831 "src/parser.tr"
    bool going = true;
#line 832 "src/parser.tr"
    while (going) {
#line 833 "src/parser.tr"
        __auto_type _t775 = Parser_peek(self);
        if ((_t775.tag == Token_Dedent || _t775.tag == Token_Eof)) {
#line 835 "src/parser.tr"
            going = false;
        } else if (1) {
            __auto_type _ = _t775;
#line 837 "src/parser.tr"
            /* pass */
        }
#line 838 "src/parser.tr"
        if (going) {
#line 839 "src/parser.tr"
            Parser_skip_newlines(self);
#line 840 "src/parser.tr"
            __auto_type _t776 = Parser_peek(self);
            if ((_t776.tag == Token_Dedent || _t776.tag == Token_Eof)) {
#line 842 "src/parser.tr"
                going = false;
            } else if (1) {
                __auto_type _ = _t776;
#line 844 "src/parser.tr"
                /* pass */
            }
#line 845 "src/parser.tr"
            if (going) {
#line 846 "src/parser.tr"
                long long _sline = Parser_cur_line(self);
#line 847 "src/parser.tr"
                __auto_type s = Parser_parse_stmt(self);
#line 848 "src/parser.tr"
                Block_push(b, box_stmt(Stmt_ctor_SLine(_sline)));
#line 849 "src/parser.tr"
                Block_push(b, s);
            }
        }
    }
#line 850 "src/parser.tr"
    __auto_type _t777 = Parser_peek(self);
    if (_t777.tag == Token_Dedent) {
#line 852 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t777;
#line 854 "src/parser.tr"
        /* pass */
    }
#line 855 "src/parser.tr"
    return b;
}

__attribute__((hot)) Stmt* Parser_parse_stmt(Parser* self) {
#line 860 "src/parser.tr"
    __auto_type _t778 = Parser_peek(self);
    if (_t778.tag == Token_KwReturn) {
#line 862 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 863 "src/parser.tr"
        __auto_type _t779 = Parser_peek(self);
        if ((_t779.tag == Token_Newline || _t779.tag == Token_Dedent || _t779.tag == Token_Eof)) {
#line 865 "src/parser.tr"
            return box_stmt(Stmt_ctor_SReturn((Expr*)(0LL)));
        } else if (1) {
            __auto_type _ = _t779;
#line 867 "src/parser.tr"
            /* pass */
        }
#line 868 "src/parser.tr"
        Expr* e = Parser_parse_expr(self);
#line 869 "src/parser.tr"
        Parser_expect_newline(self);
#line 870 "src/parser.tr"
        return box_stmt(Stmt_ctor_SReturn(e));
    } else if (_t778.tag == Token_KwPass) {
#line 872 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 873 "src/parser.tr"
        Parser_expect_newline(self);
#line 874 "src/parser.tr"
        return box_stmt(Stmt_make_SPass());
    } else if (_t778.tag == Token_KwBreak) {
#line 876 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 879 "src/parser.tr"
        Expr* brk_val = (Expr*)(0LL);
#line 880 "src/parser.tr"
        __auto_type _t780 = Parser_peek(self);
        if (_t780.tag == Token_Newline) {
            /* pass */
        } else if (_t780.tag == Token_Dedent) {
            /* pass */
        } else if (_t780.tag == Token_Eof) {
            /* pass */
        } else if (_t780.tag == Token_Semicolon) {
            /* pass */
        } else if (1) {
            __auto_type _ = _t780;
#line 886 "src/parser.tr"
            brk_val = Parser_parse_expr(self);
        }
#line 887 "src/parser.tr"
        Parser_expect_newline(self);
#line 888 "src/parser.tr"
        return box_stmt(Stmt_ctor_SBreak(brk_val));
    } else if (_t778.tag == Token_KwContinue) {
#line 890 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 891 "src/parser.tr"
        Parser_expect_newline(self);
#line 892 "src/parser.tr"
        return box_stmt(Stmt_make_SContinue());
    } else if (_t778.tag == Token_KwRaise) {
#line 894 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 895 "src/parser.tr"
        Expr* e = Parser_parse_expr(self);
#line 896 "src/parser.tr"
        Parser_expect_newline(self);
#line 897 "src/parser.tr"
        return box_stmt(Stmt_ctor_SRaise(e));
    } else if (_t778.tag == Token_KwAsm) {
#line 899 "src/parser.tr"
        return Parser_parse_asm_stmt(self);
    } else if (_t778.tag == Token_KwSpawn) {
#line 901 "src/parser.tr"
        return Parser_parse_spawn_stmt(self);
    } else if (_t778.tag == Token_KwTaskGroup) {
#line 903 "src/parser.tr"
        return Parser_parse_taskgroup_stmt(self);
    } else if (_t778.tag == Token_KwGpu) {
#line 905 "src/parser.tr"
        return Parser_parse_gpu_stmt(self);
    } else if (_t778.tag == Token_KwIf) {
#line 907 "src/parser.tr"
        return Parser_parse_if_stmt(self);
    } else if (_t778.tag == Token_KwWhile) {
#line 909 "src/parser.tr"
        return Parser_parse_while_stmt(self);
    } else if (_t778.tag == Token_KwLoop) {
#line 911 "src/parser.tr"
        return Parser_parse_loop_stmt(self);
    } else if (_t778.tag == Token_KwFor) {
#line 913 "src/parser.tr"
        return Parser_parse_for_stmt(self);
    } else if (_t778.tag == Token_KwMatch) {
#line 915 "src/parser.tr"
        return Parser_parse_match_stmt(self);
    } else if (_t778.tag == Token_KwMut) {
#line 917 "src/parser.tr"
        return Parser_parse_let_stmt(self, true);
    } else if (_t778.tag == Token_KwShared) {
#line 919 "src/parser.tr"
        return Parser_parse_shared_let_stmt(self);
    } else if (_t778.tag == Token_KwConst) {
#line 921 "src/parser.tr"
        return Parser_parse_const_let_stmt(self);
    } else if (_t778.tag == Token_KwUnsafe) {
#line 923 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 924 "src/parser.tr"
        __auto_type _t781 = Parser_peek(self);
        if (_t781.tag == Token_Colon) {
#line 926 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t781;
#line 928 "src/parser.tr"
            /* pass */
        }
#line 929 "src/parser.tr"
        __auto_type body = Parser_parse_block(self);
#line 930 "src/parser.tr"
        Stmt* _trret17 = box_stmt(Stmt_ctor_SUnsafe(body));
        return _trret17;
    } else if (_t778.tag == Token_KwDefer) {
#line 933 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 934 "src/parser.tr"
        Stmt* deferred = Parser_parse_stmt(self);
#line 935 "src/parser.tr"
        return box_stmt(Stmt_ctor_SDefer(deferred));
    } else if (_t778.tag == Token_KwWith) {
#line 937 "src/parser.tr"
        return Parser_parse_with_stmt(self);
    } else if (_t778.tag == Token_KwTry) {
#line 939 "src/parser.tr"
        return Parser_parse_try_stmt(self);
    } else if (_t778.tag == Token_KwAssert) {
#line 941 "src/parser.tr"
        return Parser_parse_assert_stmt(self);
    } else if (_t778.tag == Token_KwFrom) {
#line 944 "src/parser.tr"
        Parser_parse_from_import(self);
#line 945 "src/parser.tr"
        return box_stmt(Stmt_make_SPass());
    } else if (_t778.tag == Token_KwImport) {
#line 947 "src/parser.tr"
        Parser_parse_import(self);
#line 948 "src/parser.tr"
        return box_stmt(Stmt_make_SPass());
    } else if (_t778.tag == Token_KwClass) {
#line 954 "src/parser.tr"
        return box_stmt(Stmt_ctor_SLocalDecl(Parser_parse_decl(self)));
    } else if (_t778.tag == Token_KwEnum) {
#line 956 "src/parser.tr"
        return box_stmt(Stmt_ctor_SLocalDecl(Parser_parse_decl(self)));
    } else if (_t778.tag == Token_KwInterface) {
#line 958 "src/parser.tr"
        return box_stmt(Stmt_ctor_SLocalDecl(Parser_parse_decl(self)));
    } else if (_t778.tag == Token_KwExtend) {
#line 960 "src/parser.tr"
        return box_stmt(Stmt_ctor_SLocalDecl(Parser_parse_decl(self)));
    } else if (_t778.tag == Token_KwDef) {
#line 962 "src/parser.tr"
        long long _ldline = Parser_cur_line(self);
#line 963 "src/parser.tr"
        FunctionDef* _ldf = Parser_parse_function_def(self, false);
#line 964 "src/parser.tr"
        _ldf->line = _ldline;
#line 965 "src/parser.tr"
        Stmt* _trret18 = box_stmt(Stmt_ctor_SLocalDecl(box_decl(Decl_ctor_DFunction(_ldf))));
        _tr_obj_release(_ldf, _trdrop_FunctionDef);
        return _trret18;
    } else if (1) {
        __auto_type _ = _t778;
#line 967 "src/parser.tr"
        /* pass */
    }
#line 968 "src/parser.tr"
    __auto_type _t782 = Parser_peek(self);
    if (_t782.tag == Token_Ident) {
        __auto_type cs_nm = _t782.data.Ident.name;
#line 970 "src/parser.tr"
        if (_tr_str_eqv((cs_nm), (_tr_str_lit_len("type", 4LL)))) {
#line 974 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 975 "src/parser.tr"
            TrStr _ta_name = Parser_consume_ident(self);
#line 976 "src/parser.tr"
            if (({ __auto_type _ord_t783 = (Parser_peek(self)); __auto_type _wr = ((_ord_t783.tag == Token_make_Eq().tag)); _wr; })) {
#line 977 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 978 "src/parser.tr"
                AstType* _ta_ty = Parser_parse_type(self);
#line 979 "src/parser.tr"
                Parser_expect_newline(self);
#line 980 "src/parser.tr"
                Stmt* _trret19 = box_stmt(Stmt_make_SPass());
                _tr_str_release(_ta_name);
                return _trret19;
            }
        }
#line 981 "src/parser.tr"
        if (_tr_str_eqv((cs_nm), (_tr_str_lit_len("chan_select", 11LL)))) {
#line 982 "src/parser.tr"
            Stmt* _trret20 = Parser_parse_chan_select_stmt(self);
            return _trret20;
        }
#line 983 "src/parser.tr"
        if (_tr_str_eqv((cs_nm), (_tr_str_lit_len("var", 3LL)))) {
#line 990 "src/parser.tr"
            long long _var_save = self->pos;
#line 991 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 992 "src/parser.tr"
            __auto_type _t784 = Parser_peek(self);
            if (_t784.tag == Token_Ident) {
                __auto_type _ = _t784.data.Ident.name;
#line 994 "src/parser.tr"
                Stmt* _trret21 = Parser_parse_assign_or_expr_stmt(self);
                return _trret21;
            } else if (1) {
                __auto_type _ = _t784;
#line 996 "src/parser.tr"
                self->pos = _var_save;
            }
        }
    } else if (1) {
        __auto_type _ = _t782;
        /* pass */
    }
#line 998 "src/parser.tr"
    return Parser_parse_assign_or_expr_stmt(self);
}

__attribute__((hot)) Stmt* Parser_parse_try_stmt(Parser* self) {
#line 1001 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1002 "src/parser.tr"
    __auto_type _t785 = Parser_peek(self);
    if (_t785.tag == Token_Colon) {
#line 1004 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t785;
#line 1006 "src/parser.tr"
        /* pass */
    }
#line 1007 "src/parser.tr"
    __auto_type try_body = Parser_parse_block(self);
#line 1008 "src/parser.tr"
    List_ptr* catches = (void*)List_ptr_new();
#line 1009 "src/parser.tr"
    while (({ __auto_type _ord_t786 = (Parser_peek(self)); __auto_type _wr = ((_ord_t786.tag == Token_make_KwExcept().tag)); _wr; })) {
#line 1010 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1011 "src/parser.tr"
        AstType** err_type = (AstType**)(0LL);
#line 1012 "src/parser.tr"
        TrStr err_name = _tr_str_lit_len("", 0LL);
#line 1013 "src/parser.tr"
        if (({ __auto_type _ord_t787 = (Parser_peek(self)); __auto_type _wr = ((_ord_t787.tag != Token_make_Colon().tag)); _wr; })) {
#line 1015 "src/parser.tr"
            bool is_bare_var = false;
#line 1016 "src/parser.tr"
            __auto_type _t788 = Parser_peek(self);
            if (_t788.tag == Token_Ident) {
                __auto_type _ = _t788.data.Ident.name;
#line 1018 "src/parser.tr"
                long long save_pos = self->pos;
#line 1019 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1020 "src/parser.tr"
                if (({ __auto_type _ord_t789 = (Parser_peek(self)); __auto_type _wr = ((_ord_t789.tag == Token_make_Colon().tag)); _wr; })) {
#line 1021 "src/parser.tr"
                    is_bare_var = true;
                }
#line 1022 "src/parser.tr"
                self->pos = save_pos;
            } else if (1) {
                __auto_type _ = _t788;
#line 1024 "src/parser.tr"
                /* pass */
            }
#line 1025 "src/parser.tr"
            if (is_bare_var) {
#line 1026 "src/parser.tr"
                TrStr _strtmp_t790 = Parser_consume_ident(self);
                _tr_str_release(err_name);
                err_name = _strtmp_t790;
            } else {
#line 1028 "src/parser.tr"
                err_type = box_asttype(Parser_parse_type(self));
#line 1029 "src/parser.tr"
                if (({ __auto_type _ord_t791 = (Parser_peek(self)); __auto_type _wr = ((_ord_t791.tag == Token_make_KwAs().tag)); _wr; })) {
#line 1030 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 1031 "src/parser.tr"
                    TrStr _strtmp_t792 = Parser_consume_ident(self);
                    _tr_str_release(err_name);
                    err_name = _strtmp_t792;
                }
            }
        }
#line 1032 "src/parser.tr"
        __auto_type _t793 = Parser_peek(self);
        if (_t793.tag == Token_Colon) {
#line 1034 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t793;
#line 1036 "src/parser.tr"
            /* pass */
        }
#line 1037 "src/parser.tr"
        Block* body = Parser_parse_block(self);
#line 1038 "src/parser.tr"
        CatchClause* c = CatchClause_init(err_name, (Block**)(0LL));
#line 1039 "src/parser.tr"
        /* unsafe block */
#line 1040 "src/parser.tr"
        Block** body_ptr = ((Block**)_tr_c_calloc((size_t)(1LL), sizeof(Block*)));
#line 1041 "src/parser.tr"
        (*body_ptr = body);
#line 1042 "src/parser.tr"
        c->body = body_ptr;
#line 1043 "src/parser.tr"
        c->err_type = err_type;
#line 1044 "src/parser.tr"
        /* unsafe block */
#line 1045 "src/parser.tr"
        CatchClause** c_ptr = ((CatchClause**)_tr_c_calloc((size_t)(1LL), sizeof(CatchClause*)));
#line 1046 "src/parser.tr"
        (*c_ptr = c);
#line 1047 "src/parser.tr"
        List_ptr_append(catches, c_ptr);
        _tr_str_release(err_name);
    }
#line 1049 "src/parser.tr"
    Block* finally_b = Block_init();
#line 1050 "src/parser.tr"
    if (({ __auto_type _ord_t794 = (Parser_peek(self)); __auto_type _wr = ((_ord_t794.tag == Token_make_KwFinally().tag)); _wr; })) {
#line 1051 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1052 "src/parser.tr"
        __auto_type _t795 = Parser_peek(self);
        if (_t795.tag == Token_Colon) {
#line 1054 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t795;
#line 1056 "src/parser.tr"
            /* pass */
        }
#line 1057 "src/parser.tr"
        finally_b = Parser_parse_block(self);
    } else if ((catches->len == 0LL)) {
#line 1059 "src/parser.tr"
        Parser_emit_diag(self, _tr_str_lit_len("'try' block has no 'except' or 'finally' clause", 47LL), _tr_str_lit_len("add 'except:' (or 'except Type as e:') after the try block, or a 'finally:' block.", 82LL));
    }
#line 1060 "src/parser.tr"
    Stmt* _trret22 = box_stmt(Stmt_ctor_STry(try_body, catches, finally_b));
    return _trret22;
}

__attribute__((hot)) Stmt* Parser_parse_assert_stmt(Parser* self) {
#line 1063 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1064 "src/parser.tr"
    __auto_type cond = Parser_parse_expr(self);
#line 1065 "src/parser.tr"
    Expr* msg = (Expr*)(0LL);
#line 1066 "src/parser.tr"
    if (({ __auto_type _ord_t796 = (Parser_peek(self)); __auto_type _wr = ((_ord_t796.tag == Token_make_Comma().tag)); _wr; })) {
#line 1067 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1068 "src/parser.tr"
        msg = Parser_parse_expr(self);
    }
#line 1069 "src/parser.tr"
    Parser_expect_newline(self);
#line 1070 "src/parser.tr"
    return box_stmt(Stmt_ctor_SAssert(cond, msg));
}

__attribute__((hot)) Stmt* Parser_parse_with_stmt(Parser* self) {
#line 1073 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1074 "src/parser.tr"
    List_ptr* items = (void*)List_ptr_new();
#line 1075 "src/parser.tr"
    List_TrStr* aliases = (void*)List_TrStr_new();
#line 1076 "src/parser.tr"
    bool going = true;
#line 1077 "src/parser.tr"
    while (going) {
#line 1078 "src/parser.tr"
        Expr* item_e = Parser_parse_expr(self);
#line 1079 "src/parser.tr"
        TrStr alias = _tr_str_lit_len("", 0LL);
#line 1081 "src/parser.tr"
        if ((((unsigned long long)(item_e)) != ((unsigned long long)(0LL)))) {
#line 1082 "src/parser.tr"
            __auto_type _t797 = (*item_e);
            if (_t797.tag == Expr_ECast) {
                __auto_type cast_inner = _t797.data.ECast.expr;
__auto_type cast_ty_ptr = _t797.data.ECast.ty;
#line 1084 "src/parser.tr"
                if ((((unsigned long long)(cast_ty_ptr)) != ((unsigned long long)(0LL)))) {
#line 1085 "src/parser.tr"
                    TrStr _strtmp_t798 = _tr_str_retain((*cast_ty_ptr)->name);
                    _tr_str_release(alias);
                    alias = _strtmp_t798;
                }
#line 1086 "src/parser.tr"
                item_e = cast_inner;
            } else if (1) {
                __auto_type _ = _t797;
                /* pass */
            }
        }
#line 1088 "src/parser.tr"
        List_ptr_append(items, item_e);
#line 1089 "src/parser.tr"
        List_TrStr_append(aliases, alias);
#line 1090 "src/parser.tr"
        if (({ __auto_type _ord_t799 = (Parser_peek(self)); __auto_type _wr = ((_ord_t799.tag == Token_make_Comma().tag)); _wr; })) {
#line 1091 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else {
#line 1093 "src/parser.tr"
            going = false;
        }
        _tr_str_release(alias);
    }
#line 1094 "src/parser.tr"
    __auto_type _t800 = Parser_peek(self);
    if (_t800.tag == Token_Colon) {
#line 1096 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t800;
#line 1098 "src/parser.tr"
        /* pass */
    }
#line 1099 "src/parser.tr"
    Block* body = Parser_parse_block(self);
#line 1100 "src/parser.tr"
    Stmt* _trret23 = box_stmt(Stmt_ctor_SWith(items, aliases, body));
    return _trret23;
}

__attribute__((hot)) Stmt* Parser_parse_asm_stmt(Parser* self) {
#line 1103 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1104 "src/parser.tr"
    __auto_type _t801 = Parser_peek(self);
    if (_t801.tag == Token_LParen) {
#line 1106 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t801;
#line 1108 "src/parser.tr"
        /* pass */
    }
#line 1109 "src/parser.tr"
    List_TrStr* parts = (void*)List_TrStr_new();
#line 1111 "src/parser.tr"
    bool reading = true;
#line 1112 "src/parser.tr"
    while (reading) {
#line 1113 "src/parser.tr"
        __auto_type _t802 = Parser_peek(self);
        if (_t802.tag == Token_StrLit) {
            __auto_type s = _t802.data.StrLit.val;
#line 1115 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1116 "src/parser.tr"
            List_TrStr_append(parts, s);
#line 1117 "src/parser.tr"
            __auto_type _t803 = Parser_peek(self);
            if (_t803.tag == Token_Comma) {
#line 1119 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t803;
                reading = false;
            }
        } else if (1) {
            __auto_type _ = _t802;
            reading = false;
        }
    }
#line 1122 "src/parser.tr"
    __auto_type _t804 = Parser_peek(self);
    if (_t804.tag == Token_RParen) {
#line 1124 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t804;
#line 1126 "src/parser.tr"
        /* pass */
    }
#line 1127 "src/parser.tr"
    Parser_expect_newline(self);
#line 1128 "src/parser.tr"
    TrStr code = _tr_str_lit_len("", 0LL);
#line 1129 "src/parser.tr"
    TrStr outs = _tr_str_lit_len("", 0LL);
#line 1130 "src/parser.tr"
    TrStr ins = _tr_str_lit_len("", 0LL);
#line 1131 "src/parser.tr"
    TrStr clob = _tr_str_lit_len("", 0LL);
#line 1132 "src/parser.tr"
    if ((parts->len > 0LL)) {
#line 1132 "src/parser.tr"
        TrStr _strtmp_t805 = List_TrStr_get(parts, 0LL);
        _tr_str_release(code);
        code = _strtmp_t805;
    }
#line 1133 "src/parser.tr"
    if ((parts->len > 1LL)) {
#line 1133 "src/parser.tr"
        TrStr _strtmp_t806 = List_TrStr_get(parts, 1LL);
        _tr_str_release(outs);
        outs = _strtmp_t806;
    }
#line 1134 "src/parser.tr"
    if ((parts->len > 2LL)) {
#line 1134 "src/parser.tr"
        TrStr _strtmp_t807 = List_TrStr_get(parts, 2LL);
        _tr_str_release(ins);
        ins = _strtmp_t807;
    }
#line 1135 "src/parser.tr"
    if ((parts->len > 3LL)) {
#line 1135 "src/parser.tr"
        TrStr _strtmp_t808 = List_TrStr_get(parts, 3LL);
        _tr_str_release(clob);
        clob = _strtmp_t808;
    }
#line 1136 "src/parser.tr"
    Stmt* _trret24 = box_stmt(Stmt_ctor_SAsm(code, outs, ins, clob));
    List_TrStr_free(parts);
    _tr_str_release(code);
    _tr_str_release(outs);
    _tr_str_release(ins);
    _tr_str_release(clob);
    return _trret24;
}

__attribute__((hot)) Stmt* Parser_parse_spawn_stmt(Parser* self) {
#line 1139 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1140 "src/parser.tr"
    __auto_type e = Parser_parse_expr(self);
#line 1141 "src/parser.tr"
    Parser_expect_newline(self);
#line 1142 "src/parser.tr"
    return box_stmt(Stmt_ctor_SSpawn(e));
}

__attribute__((hot)) Stmt* Parser_parse_taskgroup_stmt(Parser* self) {
#line 1145 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1146 "src/parser.tr"
    __auto_type _t809 = Parser_peek(self);
    if (_t809.tag == Token_Colon) {
#line 1148 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t809;
#line 1150 "src/parser.tr"
        /* pass */
    }
#line 1151 "src/parser.tr"
    __auto_type body = Parser_parse_block(self);
#line 1152 "src/parser.tr"
    Stmt* _trret25 = box_stmt(Stmt_ctor_STaskGroup(body));
    return _trret25;
}

__attribute__((hot)) Stmt* Parser_parse_chan_select_stmt(Parser* self) {
#line 1160 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1161 "src/parser.tr"
    if (({ __auto_type _ord_t810 = (Parser_peek(self)); __auto_type _wr = ((_ord_t810.tag == Token_make_Colon().tag)); _wr; })) {
#line 1161 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 1162 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1163 "src/parser.tr"
    if (({ __auto_type _ord_t811 = (Parser_peek(self)); __auto_type _wr = ((_ord_t811.tag == Token_make_Indent().tag)); _wr; })) {
#line 1163 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 1164 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1165 "src/parser.tr"
    List_ptr* cases = (void*)List_ptr_new();
#line 1166 "src/parser.tr"
    bool going = true;
#line 1167 "src/parser.tr"
    while (going) {
#line 1168 "src/parser.tr"
        __auto_type _t812 = Parser_peek(self);
        if (_t812.tag == Token_KwCase) {
#line 1170 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1172 "src/parser.tr"
            long long arm_kind = (-1LL);
#line 1173 "src/parser.tr"
            TrStr var_nm = _tr_str_lit_len("", 0LL);
#line 1174 "src/parser.tr"
            Expr* chan_e = (Expr*)(0LL);
#line 1175 "src/parser.tr"
            Expr* val_e = (Expr*)(0LL);
#line 1176 "src/parser.tr"
            Expr* timeout_e = (Expr*)(0LL);
#line 1178 "src/parser.tr"
            __auto_type _t813 = Parser_peek(self);
            if (_t813.tag == Token_Ident) {
                __auto_type arm_nm = _t813.data.Ident.name;
#line 1180 "src/parser.tr"
                if (_tr_str_eqv((arm_nm), (_tr_str_lit_len("default", 7LL)))) {
#line 1181 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 1182 "src/parser.tr"
                    if (({ __auto_type _ord_t814 = (Parser_peek(self)); __auto_type _wr = ((_ord_t814.tag == Token_make_Colon().tag)); _wr; })) {
#line 1182 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    }
#line 1183 "src/parser.tr"
                    arm_kind = 3LL;
                } else if (_tr_str_eqv((arm_nm), (_tr_str_lit_len("timeout", 7LL)))) {
#line 1186 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 1187 "src/parser.tr"
                    if (({ __auto_type _ord_t815 = (Parser_peek(self)); __auto_type _wr = ((_ord_t815.tag == Token_make_LParen().tag)); _wr; })) {
#line 1187 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    }
#line 1188 "src/parser.tr"
                    timeout_e = Parser_parse_expr(self);
#line 1189 "src/parser.tr"
                    if (({ __auto_type _ord_t816 = (Parser_peek(self)); __auto_type _wr = ((_ord_t816.tag == Token_make_RParen().tag)); _wr; })) {
#line 1189 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    }
#line 1190 "src/parser.tr"
                    if (({ __auto_type _ord_t817 = (Parser_peek(self)); __auto_type _wr = ((_ord_t817.tag == Token_make_Colon().tag)); _wr; })) {
#line 1190 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    }
#line 1191 "src/parser.tr"
                    arm_kind = 2LL;
                } else {
#line 1195 "src/parser.tr"
                    long long saved = self->pos;
#line 1196 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 1197 "src/parser.tr"
                    __auto_type _t818 = Parser_peek(self);
                    if (_t818.tag == Token_Eq) {
#line 1200 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
#line 1201 "src/parser.tr"
                        chan_e = Parser_parse_expr(self);
#line 1202 "src/parser.tr"
                        if (({ __auto_type _ord_t819 = (Parser_peek(self)); __auto_type _wr = ((_ord_t819.tag == Token_make_Colon().tag)); _wr; })) {
#line 1202 "src/parser.tr"
                            self->pos = (self->pos + 1LL);
                        }
#line 1203 "src/parser.tr"
                        TrStr _strtmp_t820 = _tr_str_retain(arm_nm);
                        _tr_str_release(var_nm);
                        var_nm = _strtmp_t820;
#line 1204 "src/parser.tr"
                        arm_kind = 0LL;
                    } else if (1) {
                        __auto_type _ = _t818;
#line 1207 "src/parser.tr"
                        self->pos = saved;
#line 1208 "src/parser.tr"
                        chan_e = Parser_parse_expr(self);
#line 1209 "src/parser.tr"
                        if (({ __auto_type _ord_t821 = (Parser_peek(self)); __auto_type _wr = ((_ord_t821.tag == Token_make_Colon().tag)); _wr; })) {
#line 1209 "src/parser.tr"
                            self->pos = (self->pos + 1LL);
                        }
#line 1210 "src/parser.tr"
                        arm_kind = 1LL;
                    }
                }
            } else if (1) {
                __auto_type _ = _t813;
#line 1213 "src/parser.tr"
                chan_e = Parser_parse_expr(self);
#line 1214 "src/parser.tr"
                if (({ __auto_type _ord_t822 = (Parser_peek(self)); __auto_type _wr = ((_ord_t822.tag == Token_make_Colon().tag)); _wr; })) {
#line 1214 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                }
#line 1215 "src/parser.tr"
                arm_kind = 1LL;
            }
#line 1216 "src/parser.tr"
            Block* arm_body = Parser_parse_block(self);
#line 1217 "src/parser.tr"
            /* unsafe block */
#line 1218 "src/parser.tr"
            ChanSelectArm** arm_p = ((ChanSelectArm**)_tr_c_calloc((size_t)(1LL), sizeof(ChanSelectArm*)));
#line 1219 "src/parser.tr"
            if ((arm_kind == 0LL)) {
#line 1220 "src/parser.tr"
                (*arm_p = ChanSelectArm_init_recv(chan_e, var_nm, arm_body));
            } else if ((arm_kind == 1LL)) {
#line 1222 "src/parser.tr"
                (*arm_p = ChanSelectArm_init_send(chan_e, (Expr*)(0LL), arm_body));
            } else if ((arm_kind == 2LL)) {
#line 1224 "src/parser.tr"
                (*arm_p = ChanSelectArm_init_timeout(timeout_e, arm_body));
            } else {
#line 1226 "src/parser.tr"
                (*arm_p = ChanSelectArm_init_default(arm_body));
            }
#line 1227 "src/parser.tr"
            List_ptr_append(cases, arm_p);
            _tr_str_release(var_nm);
        } else if ((_t812.tag == Token_Dedent || _t812.tag == Token_Eof)) {
#line 1229 "src/parser.tr"
            going = false;
        } else if (_t812.tag == Token_Newline) {
#line 1231 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t812;
#line 1233 "src/parser.tr"
            going = false;
        }
    }
#line 1234 "src/parser.tr"
    if (({ __auto_type _ord_t823 = (Parser_peek(self)); __auto_type _wr = ((_ord_t823.tag == Token_make_Dedent().tag)); _wr; })) {
#line 1234 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 1235 "src/parser.tr"
    return box_stmt(Stmt_ctor_SChanSelect(cases));
}

__attribute__((hot)) Stmt* Parser_parse_gpu_stmt(Parser* self) {
#line 1238 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1239 "src/parser.tr"
    __auto_type _t824 = Parser_peek(self);
    if (_t824.tag == Token_Colon) {
#line 1241 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t824;
#line 1243 "src/parser.tr"
        /* pass */
    }
#line 1244 "src/parser.tr"
    __auto_type body = Parser_parse_block(self);
#line 1245 "src/parser.tr"
    Stmt* _trret26 = box_stmt(Stmt_ctor_SGpuBlock(body));
    return _trret26;
}

__attribute__((hot)) Stmt* Parser_parse_let_stmt(Parser* self, bool is_mut) {
#line 1248 "src/parser.tr"
    if (is_mut) {
#line 1249 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 1251 "src/parser.tr"
    if (({ __auto_type _ord_t825 = (Parser_peek(self)); __auto_type _wr = ((_ord_t825.tag == Token_make_LParen().tag)); _wr; })) {
#line 1252 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1253 "src/parser.tr"
        List_TrStr* pnames = (void*)List_TrStr_new();
#line 1254 "src/parser.tr"
        ({ TrStr _at_t826 = (Parser_consume_ident(self)); List_TrStr_append(pnames, _at_t826); _tr_str_release(_at_t826); });
#line 1255 "src/parser.tr"
        while (({ __auto_type _ord_t827 = (Parser_peek(self)); __auto_type _wr = ((_ord_t827.tag == Token_make_Comma().tag)); _wr; })) {
#line 1256 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1257 "src/parser.tr"
            if (({ __auto_type _ord_t828 = (Parser_peek(self)); __auto_type _wr = ((_ord_t828.tag == Token_make_RParen().tag)); _wr; })) {
#line 1257 "src/parser.tr"
                break;
            }
#line 1258 "src/parser.tr"
            ({ TrStr _at_t829 = (Parser_consume_ident(self)); List_TrStr_append(pnames, _at_t829); _tr_str_release(_at_t829); });
        }
#line 1259 "src/parser.tr"
        if (({ __auto_type _ord_t830 = (Parser_peek(self)); __auto_type _wr = ((_ord_t830.tag == Token_make_RParen().tag)); _wr; })) {
#line 1259 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1260 "src/parser.tr"
        if (({ __auto_type _ord_t831 = (Parser_peek(self)); __auto_type _wr = ((_ord_t831.tag == Token_make_Eq().tag)); _wr; })) {
#line 1260 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1261 "src/parser.tr"
        Expr* pval = Parser_parse_expr(self);
#line 1262 "src/parser.tr"
        Parser_expect_newline(self);
#line 1263 "src/parser.tr"
        return box_stmt(Stmt_ctor_SMultiLet(pnames, is_mut, pval));
    }
#line 1264 "src/parser.tr"
    TrStr name = Parser_consume_ident(self);
#line 1266 "src/parser.tr"
    if (({ __auto_type _ord_t832 = (Parser_peek(self)); __auto_type _wr = ((_ord_t832.tag == Token_make_Comma().tag)); _wr; })) {
#line 1267 "src/parser.tr"
        List_TrStr* names = (void*)List_TrStr_new();
#line 1268 "src/parser.tr"
        List_TrStr_append(names, name);
#line 1269 "src/parser.tr"
        while (({ __auto_type _ord_t833 = (Parser_peek(self)); __auto_type _wr = ((_ord_t833.tag == Token_make_Comma().tag)); _wr; })) {
#line 1270 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1271 "src/parser.tr"
            ({ TrStr _at_t834 = (Parser_consume_ident(self)); List_TrStr_append(names, _at_t834); _tr_str_release(_at_t834); });
        }
#line 1272 "src/parser.tr"
        __auto_type _t835 = Parser_peek(self);
        if (_t835.tag == Token_Eq) {
#line 1274 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t835;
#line 1276 "src/parser.tr"
            /* pass */
        }
#line 1277 "src/parser.tr"
        Expr* val_ptr = Parser_parse_expr(self);
#line 1278 "src/parser.tr"
        Parser_expect_newline(self);
#line 1279 "src/parser.tr"
        Stmt* _trret27 = box_stmt(Stmt_ctor_SMultiLet(names, is_mut, val_ptr));
        _tr_str_release(name);
        return _trret27;
    }
#line 1280 "src/parser.tr"
    AstType** ty_ptr = (AstType**)(0LL);
#line 1281 "src/parser.tr"
    __auto_type _t836 = Parser_peek(self);
    if (_t836.tag == Token_Colon) {
#line 1283 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1284 "src/parser.tr"
        __auto_type ty = Parser_parse_type(self);
#line 1285 "src/parser.tr"
        ty_ptr = box_asttype(ty);
    } else if (1) {
        __auto_type _ = _t836;
#line 1287 "src/parser.tr"
        /* pass */
    }
#line 1288 "src/parser.tr"
    Expr* val_ptr = (Expr*)(0LL);
#line 1289 "src/parser.tr"
    __auto_type _t837 = Parser_peek(self);
    if (_t837.tag == Token_Eq) {
#line 1291 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1292 "src/parser.tr"
        val_ptr = Parser_parse_expr(self);
    } else if (1) {
        __auto_type _ = _t837;
#line 1294 "src/parser.tr"
        /* pass */
    }
#line 1295 "src/parser.tr"
    if (((((unsigned long long)(ty_ptr)) == ((unsigned long long)(0LL))) && (((unsigned long long)(val_ptr)) == ((unsigned long long)(0LL))))) {
#line 1296 "src/parser.tr"
        ({ TrStr _at_t838 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("variable '", 10LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' has neither a type nor an initial value", 41LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t839 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("write 'mut ", 11LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": Type' or 'mut ", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" = value'.", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_prev(self, _at_t838, _at_t839); _tr_str_release(_at_t838); _tr_str_release(_at_t839); });
    }
#line 1297 "src/parser.tr"
    Parser_expect_newline(self);
#line 1298 "src/parser.tr"
    Stmt* _trret28 = box_stmt(Stmt_ctor_SLet(name, Ownership_make_Own(), is_mut, false, false, ty_ptr, val_ptr));
    _tr_str_release(name);
    return _trret28;
}

__attribute__((hot)) Stmt* Parser_parse_shared_let_stmt(Parser* self) {
#line 1301 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1302 "src/parser.tr"
    TrStr name = Parser_consume_ident(self);
#line 1303 "src/parser.tr"
    AstType** ty_ptr = (AstType**)(0LL);
#line 1304 "src/parser.tr"
    __auto_type _t840 = Parser_peek(self);
    if (_t840.tag == Token_Colon) {
#line 1306 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1307 "src/parser.tr"
        __auto_type ty = Parser_parse_type(self);
#line 1308 "src/parser.tr"
        ty_ptr = box_asttype(ty);
    } else if (1) {
        __auto_type _ = _t840;
#line 1310 "src/parser.tr"
        /* pass */
    }
#line 1311 "src/parser.tr"
    Expr* val_ptr = (Expr*)(0LL);
#line 1312 "src/parser.tr"
    __auto_type _t841 = Parser_peek(self);
    if (_t841.tag == Token_Eq) {
#line 1314 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1315 "src/parser.tr"
        val_ptr = Parser_parse_expr(self);
    } else if (1) {
        __auto_type _ = _t841;
#line 1317 "src/parser.tr"
        /* pass */
    }
#line 1318 "src/parser.tr"
    Parser_expect_newline(self);
#line 1319 "src/parser.tr"
    Stmt* _trret29 = box_stmt(Stmt_ctor_SLet(name, Ownership_make_Shared(), true, false, true, ty_ptr, val_ptr));
    _tr_str_release(name);
    return _trret29;
}

__attribute__((hot)) Stmt* Parser_parse_const_let_stmt(Parser* self) {
#line 1322 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1323 "src/parser.tr"
    TrStr name = Parser_consume_ident(self);
#line 1324 "src/parser.tr"
    AstType** ty_ptr = (AstType**)(0LL);
#line 1325 "src/parser.tr"
    __auto_type _t842 = Parser_peek(self);
    if (_t842.tag == Token_Colon) {
#line 1327 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1328 "src/parser.tr"
        __auto_type ty = Parser_parse_type(self);
#line 1329 "src/parser.tr"
        ty_ptr = box_asttype(ty);
    } else if (1) {
        __auto_type _ = _t842;
#line 1331 "src/parser.tr"
        /* pass */
    }
#line 1332 "src/parser.tr"
    Expr* val_ptr = (Expr*)(0LL);
#line 1333 "src/parser.tr"
    __auto_type _t843 = Parser_peek(self);
    if (_t843.tag == Token_Eq) {
#line 1335 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1336 "src/parser.tr"
        val_ptr = Parser_parse_expr(self);
    } else if (1) {
        __auto_type _ = _t843;
#line 1338 "src/parser.tr"
        /* pass */
    }
#line 1339 "src/parser.tr"
    Parser_expect_newline(self);
#line 1340 "src/parser.tr"
    Stmt* _trret30 = box_stmt(Stmt_ctor_SLet(name, Ownership_make_Own(), false, true, false, ty_ptr, val_ptr));
    _tr_str_release(name);
    return _trret30;
}

__attribute__((hot)) void Parser_require_colon_after_cond(Parser* self, TrStr kw) {
#line 1344 "src/parser.tr"
    long long _cc_ln = Parser_cur_line(self);
#line 1345 "src/parser.tr"
    if (((self->pos > 0LL) && ((self->pos - 1LL) < self->lines->len))) {
#line 1345 "src/parser.tr"
        _cc_ln = List_i64_get(self->lines, (self->pos - 1LL));
    }
#line 1346 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1347 "src/parser.tr"
    __auto_type _t844 = Parser_peek(self);
    if (_t844.tag == Token_Colon) {
#line 1349 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t844;
#line 1351 "src/parser.tr"
        ({ TrStr _at_t845 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("expected ':' after the condition of '", 37LL)), (kw))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t846 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("write '", 7LL)), (kw))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" condition:' followed by an indented block.", 43LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_at(self, _cc_ln, 0LL, _at_t845, _at_t846); _tr_str_release(_at_t845); _tr_str_release(_at_t846); });
    }
}

__attribute__((hot)) Stmt* Parser_parse_if_stmt(Parser* self) {
#line 1354 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1355 "src/parser.tr"
    __auto_type cond = Parser_parse_expr(self);
#line 1356 "src/parser.tr"
    Parser_require_colon_after_cond(self, _tr_str_lit_len("if", 2LL));
#line 1357 "src/parser.tr"
    __auto_type then_b = Parser_parse_block(self);
#line 1358 "src/parser.tr"
    List_ptr* elifs = (void*)List_ptr_new();
#line 1359 "src/parser.tr"
    Block* else_b = Block_init();
#line 1360 "src/parser.tr"
    bool going = true;
#line 1361 "src/parser.tr"
    while (going) {
#line 1362 "src/parser.tr"
        going = false;
#line 1363 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1364 "src/parser.tr"
        __auto_type _t847 = Parser_peek(self);
        if (_t847.tag == Token_KwElif) {
#line 1366 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1367 "src/parser.tr"
            __auto_type ec = Parser_parse_expr(self);
#line 1368 "src/parser.tr"
            Parser_require_colon_after_cond(self, _tr_str_lit_len("elif", 4LL));
#line 1369 "src/parser.tr"
            __auto_type eb = Parser_parse_block(self);
#line 1370 "src/parser.tr"
            /* unsafe block */
#line 1371 "src/parser.tr"
            Block** eb_ptr = ((Block**)_tr_c_calloc((size_t)(1LL), sizeof(Block*)));
#line 1372 "src/parser.tr"
            (*eb_ptr = eb);
#line 1373 "src/parser.tr"
            List_ptr_append(elifs, ElifClause_init(ec, eb_ptr));
#line 1374 "src/parser.tr"
            going = true;
        } else if (_t847.tag == Token_KwElse) {
#line 1376 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1377 "src/parser.tr"
            Parser_skip_newlines(self);
#line 1378 "src/parser.tr"
            __auto_type _t848 = Parser_peek(self);
            if (_t848.tag == Token_Colon) {
#line 1380 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t848;
#line 1382 "src/parser.tr"
                /* pass */
            }
#line 1383 "src/parser.tr"
            else_b = Parser_parse_block(self);
        } else if (1) {
            __auto_type _ = _t847;
#line 1385 "src/parser.tr"
            /* pass */
        }
    }
#line 1386 "src/parser.tr"
    Stmt* _trret31 = box_stmt(Stmt_ctor_SIf(cond, then_b, elifs, else_b));
    return _trret31;
}

__attribute__((hot)) Stmt* Parser_parse_while_stmt(Parser* self) {
#line 1389 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1390 "src/parser.tr"
    __auto_type cond = Parser_parse_expr(self);
#line 1391 "src/parser.tr"
    Parser_require_colon_after_cond(self, _tr_str_lit_len("while", 5LL));
#line 1392 "src/parser.tr"
    __auto_type body = Parser_parse_block(self);
#line 1393 "src/parser.tr"
    Stmt* _trret32 = box_stmt(Stmt_ctor_SWhile(cond, body, (void*)List_ptr_new()));
    return _trret32;
}

__attribute__((hot)) Stmt* Parser_parse_loop_stmt(Parser* self) {
#line 1397 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1398 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1399 "src/parser.tr"
    if (({ __auto_type _ord_t849 = (Parser_peek(self)); __auto_type _wr = ((_ord_t849.tag == Token_make_Colon().tag)); _wr; })) {
#line 1399 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 1400 "src/parser.tr"
    Block* body = Parser_parse_block(self);
#line 1401 "src/parser.tr"
    Stmt* _trret33 = ({ __auto_type _ord_t850 = (box_expr(Expr_ctor_ELitBool(true))); __auto_type _ord_t851 = ((void*)List_ptr_new()); __auto_type _wr = (box_stmt(Stmt_ctor_SWhile(_ord_t850, body, _ord_t851))); _wr; });
    return _trret33;
}

__attribute__((hot)) Stmt* Parser_parse_for_stmt(Parser* self) {
#line 1404 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1407 "src/parser.tr"
    bool for_is_ref = false;
#line 1408 "src/parser.tr"
    if (({ __auto_type _ord_t852 = (Parser_peek(self)); __auto_type _wr = ((_ord_t852.tag == Token_make_KwMut().tag)); _wr; })) {
#line 1409 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1410 "src/parser.tr"
        TrStr _mr = Parser_consume_ident(self);
#line 1411 "src/parser.tr"
        for_is_ref = true;
    }
#line 1412 "src/parser.tr"
    TrStr var = Parser_consume_ident(self);
#line 1413 "src/parser.tr"
    if (((!for_is_ref) && _tr_str_eqv((var), (_tr_str_lit_len("ref", 3LL))))) {
#line 1414 "src/parser.tr"
        __auto_type _t853 = Parser_peek(self);
        if (_t853.tag == Token_KwIn) {
            /* pass */
        } else if (_t853.tag == Token_Comma) {
            /* pass */
        } else if (1) {
            __auto_type _ = _t853;
#line 1418 "src/parser.tr"
            for_is_ref = true;
#line 1419 "src/parser.tr"
            TrStr _strtmp_t854 = Parser_consume_ident(self);
            _tr_str_release(var);
            var = _strtmp_t854;
        }
    }
#line 1421 "src/parser.tr"
    if (({ __auto_type _ord_t855 = (Parser_peek(self)); __auto_type _wr = ((_ord_t855.tag == Token_make_Comma().tag)); _wr; })) {
#line 1422 "src/parser.tr"
        List_TrStr* unpack_vars = (void*)List_TrStr_new();
#line 1423 "src/parser.tr"
        List_TrStr_append(unpack_vars, var);
#line 1424 "src/parser.tr"
        while (({ __auto_type _ord_t856 = (Parser_peek(self)); __auto_type _wr = ((_ord_t856.tag == Token_make_Comma().tag)); _wr; })) {
#line 1425 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1426 "src/parser.tr"
            ({ TrStr _at_t857 = (Parser_consume_ident(self)); List_TrStr_append(unpack_vars, _at_t857); _tr_str_release(_at_t857); });
        }
#line 1427 "src/parser.tr"
        if (({ __auto_type _ord_t858 = (Parser_peek(self)); __auto_type _wr = ((_ord_t858.tag == Token_make_KwIn().tag)); _wr; })) {
#line 1427 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1428 "src/parser.tr"
        Expr* fu_iter = Parser_parse_expr(self);
#line 1429 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1430 "src/parser.tr"
        if (({ __auto_type _ord_t859 = (Parser_peek(self)); __auto_type _wr = ((_ord_t859.tag == Token_make_Colon().tag)); _wr; })) {
#line 1430 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1431 "src/parser.tr"
        Block* fu_body = Parser_parse_block(self);
#line 1432 "src/parser.tr"
        Stmt* _trret34 = box_stmt(Stmt_ctor_SForUnpack(unpack_vars, fu_iter, fu_body));
        _tr_str_release(var);
        return _trret34;
    }
#line 1433 "src/parser.tr"
    __auto_type _t860 = Parser_peek(self);
    if (_t860.tag == Token_KwIn) {
#line 1435 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t860;
#line 1437 "src/parser.tr"
        /* pass */
    }
#line 1438 "src/parser.tr"
    __auto_type iter_e = Parser_parse_expr(self);
#line 1439 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1440 "src/parser.tr"
    __auto_type _t861 = Parser_peek(self);
    if (_t861.tag == Token_Colon) {
#line 1442 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t861;
#line 1444 "src/parser.tr"
        /* pass */
    }
#line 1445 "src/parser.tr"
    __auto_type body = Parser_parse_block(self);
#line 1446 "src/parser.tr"
    Stmt* _trret35 = box_stmt(Stmt_ctor_SFor(var, iter_e, body, (void*)List_ptr_new(), for_is_ref));
    _tr_str_release(var);
    return _trret35;
}

__attribute__((hot)) Stmt* Parser_parse_match_stmt(Parser* self) {
#line 1449 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1450 "src/parser.tr"
    __auto_type subj = Parser_parse_expr(self);
#line 1451 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1452 "src/parser.tr"
    __auto_type _t862 = Parser_peek(self);
    if (_t862.tag == Token_Colon) {
#line 1454 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t862;
#line 1456 "src/parser.tr"
        /* pass */
    }
#line 1457 "src/parser.tr"
    List_ptr* arms = Parser_parse_match_arms(self);
#line 1458 "src/parser.tr"
    return box_stmt(Stmt_ctor_SMatch(subj, arms));
}

__attribute__((hot)) List_ptr* Parser_parse_match_arms(Parser* self) {
#line 1463 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1464 "src/parser.tr"
    __auto_type _t863 = Parser_peek(self);
    if (_t863.tag == Token_Indent) {
#line 1466 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t863;
#line 1468 "src/parser.tr"
        /* pass */
    }
#line 1469 "src/parser.tr"
    List_ptr* arms = (void*)List_ptr_new();
#line 1470 "src/parser.tr"
    bool going = true;
#line 1471 "src/parser.tr"
    while (going) {
#line 1472 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1473 "src/parser.tr"
        __auto_type _t864 = Parser_peek(self);
        if ((_t864.tag == Token_Dedent || _t864.tag == Token_Eof || _t864.tag == Token_RParen || _t864.tag == Token_RBracket || _t864.tag == Token_RBrace)) {
#line 1478 "src/parser.tr"
            going = false;
        } else if (1) {
            __auto_type _ = _t864;
#line 1480 "src/parser.tr"
            /* pass */
        }
#line 1481 "src/parser.tr"
        if (going) {
#line 1482 "src/parser.tr"
            Pattern pat = Parser_parse_pattern(self);
#line 1483 "src/parser.tr"
            if (({ __auto_type _ord_t865 = (Parser_peek(self)); __auto_type _wr = ((_ord_t865.tag == Token_make_Pipe().tag)); _wr; })) {
#line 1484 "src/parser.tr"
                List_Pattern* or_pats = (void*)List_Pattern_new();
#line 1485 "src/parser.tr"
                List_Pattern_append(or_pats, pat);
#line 1486 "src/parser.tr"
                while (({ __auto_type _ord_t866 = (Parser_peek(self)); __auto_type _wr = ((_ord_t866.tag == Token_make_Pipe().tag)); _wr; })) {
#line 1487 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 1488 "src/parser.tr"
                    List_Pattern_append(or_pats, Parser_parse_pattern(self));
                }
#line 1489 "src/parser.tr"
                pat = Pattern_ctor_POr(or_pats);
            }
#line 1491 "src/parser.tr"
            Expr* guard_expr = (Expr*)(0LL);
#line 1492 "src/parser.tr"
            if (({ __auto_type _ord_t867 = (Parser_peek(self)); __auto_type _wr = ((_ord_t867.tag == Token_make_KwIf().tag)); _wr; })) {
#line 1493 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1494 "src/parser.tr"
                guard_expr = Parser_parse_expr(self);
            }
#line 1495 "src/parser.tr"
            __auto_type _t868 = Parser_peek(self);
            if (_t868.tag == Token_Colon) {
#line 1497 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t868;
#line 1499 "src/parser.tr"
                /* pass */
            }
#line 1500 "src/parser.tr"
            Block* arm_block = Block_init();
#line 1501 "src/parser.tr"
            bool is_block_arm = false;
#line 1502 "src/parser.tr"
            __auto_type _t869 = Parser_peek(self);
            if ((_t869.tag == Token_Newline || _t869.tag == Token_Indent)) {
#line 1504 "src/parser.tr"
                arm_block = Parser_parse_block(self);
#line 1505 "src/parser.tr"
                is_block_arm = true;
            } else if (1) {
                __auto_type _ = _t869;
#line 1507 "src/parser.tr"
                /* pass */
            }
#line 1508 "src/parser.tr"
            if ((!is_block_arm)) {
#line 1509 "src/parser.tr"
                Block_push(arm_block, Parser_parse_stmt(self));
            }
#line 1510 "src/parser.tr"
            Block** ab_ptr = (Block**)(0LL);
#line 1511 "src/parser.tr"
            /* unsafe block */
#line 1512 "src/parser.tr"
            ab_ptr = ((Block**)_tr_c_calloc((size_t)(1LL), sizeof(Block*)));
#line 1513 "src/parser.tr"
            (*ab_ptr = arm_block);
#line 1514 "src/parser.tr"
            MatchArm* new_arm = MatchArm_init(pat, ab_ptr);
#line 1515 "src/parser.tr"
            new_arm->guard = guard_expr;
#line 1516 "src/parser.tr"
            List_ptr_append(arms, _tr_obj_retain(new_arm));
        }
    }
#line 1517 "src/parser.tr"
    __auto_type _t870 = Parser_peek(self);
    if (_t870.tag == Token_Dedent) {
#line 1519 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t870;
#line 1521 "src/parser.tr"
        /* pass */
    }
#line 1522 "src/parser.tr"
    return arms;
}

__attribute__((hot)) Pattern Parser_parse_pattern(Parser* self) {
#line 1525 "src/parser.tr"
    __auto_type _t871 = Parser_peek(self);
    if (_t871.tag == Token_KwCase) {
#line 1527 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t871;
#line 1529 "src/parser.tr"
        /* pass */
    }
#line 1530 "src/parser.tr"
    __auto_type _t872 = Parser_peek(self);
    if (_t872.tag == Token_Ident) {
        __auto_type type_name = _t872.data.Ident.name;
#line 1532 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1533 "src/parser.tr"
        __auto_type _t873 = Parser_peek(self);
        if (_t873.tag == Token_Dot) {
#line 1535 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1536 "src/parser.tr"
            TrStr variant = Parser_consume_ident(self);
#line 1537 "src/parser.tr"
            __auto_type _t874 = Parser_peek(self);
            if (_t874.tag == Token_LParen) {
#line 1539 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1540 "src/parser.tr"
                List_TrStr* fields = (void*)List_TrStr_new();
#line 1541 "src/parser.tr"
                List_Pattern* subs = (void*)List_Pattern_new();
#line 1542 "src/parser.tr"
                bool nested = false;
#line 1543 "src/parser.tr"
                while ((({ __auto_type _ord_t875 = (Parser_peek(self)); __auto_type _wr = ((_ord_t875.tag != Token_make_RParen().tag)); _wr; }) && ({ __auto_type _ord_t876 = (Parser_peek(self)); __auto_type _wr = ((_ord_t876.tag != Token_make_Eof().tag)); _wr; }))) {
#line 1544 "src/parser.tr"
                    long long sp_start = self->pos;
#line 1545 "src/parser.tr"
                    Pattern sp = Parser_parse_sub_pattern(self);
#line 1546 "src/parser.tr"
                    if ((self->pos == sp_start)) {
#line 1547 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    } else {
#line 1549 "src/parser.tr"
                        __auto_type _t877 = sp;
                        if (_t877.tag == Pattern_PBind) {
                            __auto_type fname = _t877.data.PBind.name;
                            List_TrStr_append(fields, fname);
                        } else if (1) {
                            __auto_type _ = _t877;
#line 1552 "src/parser.tr"
                            nested = true;
#line 1553 "src/parser.tr"
                            List_TrStr_append(fields, _tr_str_lit_len("_", 1LL));
                        }
#line 1554 "src/parser.tr"
                        List_Pattern_append(subs, sp);
                    }
#line 1555 "src/parser.tr"
                    if (({ __auto_type _ord_t878 = (Parser_peek(self)); __auto_type _wr = ((_ord_t878.tag == Token_make_Comma().tag)); _wr; })) {
#line 1556 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    }
                }
#line 1557 "src/parser.tr"
                if (({ __auto_type _ord_t879 = (Parser_peek(self)); __auto_type _wr = ((_ord_t879.tag == Token_make_RParen().tag)); _wr; })) {
#line 1558 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                }
#line 1559 "src/parser.tr"
                if (nested) {
#line 1560 "src/parser.tr"
                    List_TrStr_free(fields);
                    return Pattern_ctor_PVariantNested(type_name, variant, subs);
                }
#line 1561 "src/parser.tr"
                if ((fields->len == 1LL)) {
#line 1562 "src/parser.tr"
                    return ({ TrStr _at_t880 = (List_TrStr_get(fields, 0LL)); __auto_type _wr = (Pattern_ctor_PVariantBind(type_name, variant, _at_t880)); _tr_str_release(_at_t880); _wr; });
                }
#line 1563 "src/parser.tr"
                return Pattern_ctor_PVariantBindMany(type_name, variant, fields);
            } else if (1) {
                __auto_type _ = _t874;
#line 1565 "src/parser.tr"
                /* pass */
            }
#line 1566 "src/parser.tr"
            return Pattern_ctor_PVariant(type_name, variant);
        } else if (1) {
            __auto_type _ = _t873;
#line 1568 "src/parser.tr"
            /* pass */
        }
#line 1569 "src/parser.tr"
        return Pattern_ctor_PBind(type_name);
    } else if (_t872.tag == Token_IntLit) {
        __auto_type v = _t872.data.IntLit.val;
#line 1571 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1572 "src/parser.tr"
        return Pattern_ctor_PLitInt(v);
    } else if (_t872.tag == Token_KwTrue) {
#line 1574 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1575 "src/parser.tr"
        return Pattern_ctor_PLitBool(true);
    } else if (_t872.tag == Token_KwFalse) {
#line 1577 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1578 "src/parser.tr"
        return Pattern_ctor_PLitBool(false);
    } else if (_t872.tag == Token_StrLit) {
        __auto_type s = _t872.data.StrLit.val;
__auto_type blen = _t872.data.StrLit.blen;
#line 1580 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1581 "src/parser.tr"
        return Pattern_ctor_PLitStr(s, blen);
    } else if (1) {
        __auto_type _ = _t872;
#line 1583 "src/parser.tr"
        /* pass */
    }
#line 1584 "src/parser.tr"
    return Pattern_make_PWild();
}

__attribute__((hot)) Pattern Parser_parse_sub_pattern(Parser* self) {
#line 1590 "src/parser.tr"
    __auto_type _t881 = Parser_peek(self);
    if (_t881.tag == Token_Ident) {
        __auto_type _ = _t881.data.Ident.name;
#line 1592 "src/parser.tr"
        if ((((self->pos + 1LL) < self->tokens->len) && ({ __auto_type _ord_t882 = (List_Token_get(self->tokens, (self->pos + 1LL))); __auto_type _wr = ((_ord_t882.tag == Token_make_Dot().tag)); _wr; }))) {
#line 1593 "src/parser.tr"
            return Parser_parse_pattern(self);
        }
#line 1594 "src/parser.tr"
        TrStr nm = Parser_consume_ident(self);
#line 1595 "src/parser.tr"
        return Pattern_ctor_PBind(nm);
    } else if (_t881.tag == Token_Minus) {
#line 1597 "src/parser.tr"
        if (((self->pos + 1LL) < self->tokens->len)) {
#line 1598 "src/parser.tr"
            __auto_type _t883 = List_Token_get(self->tokens, (self->pos + 1LL));
            if (_t883.tag == Token_IntLit) {
                __auto_type nv = _t883.data.IntLit.val;
#line 1600 "src/parser.tr"
                self->pos = (self->pos + 2LL);
#line 1601 "src/parser.tr"
                return Pattern_ctor_PLitInt((0LL - nv));
            } else if (1) {
                __auto_type _ = _t883;
                /* pass */
            }
        }
#line 1603 "src/parser.tr"
        return Pattern_make_PWild();
    } else if (_t881.tag == Token_IntLit) {
        __auto_type _ = _t881.data.IntLit.val;
        return Parser_parse_pattern(self);
    } else if (_t881.tag == Token_StrLit) {
        return Parser_parse_pattern(self);
    } else if (_t881.tag == Token_KwTrue) {
        return Parser_parse_pattern(self);
    } else if (_t881.tag == Token_KwFalse) {
        return Parser_parse_pattern(self);
    } else if (1) {
        __auto_type _ = _t881;
        /* pass */
    }
#line 1609 "src/parser.tr"
    TrStr nm2 = Parser_consume_ident(self);
#line 1610 "src/parser.tr"
    if ((!_tr_str_eqv((nm2), (_tr_str_lit_len("", 0LL))))) {
#line 1610 "src/parser.tr"
        return Pattern_ctor_PBind(nm2);
    }
#line 1611 "src/parser.tr"
    _tr_str_release(nm2);
    return Pattern_make_PWild();
}

__attribute__((hot)) bool Parser__ast_simple(Parser* self, Expr* e) {
#line 1615 "src/parser.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 1615 "src/parser.tr"
        return true;
    }
#line 1616 "src/parser.tr"
    __auto_type _t884 = (*e);
    if (_t884.tag == Expr_EIdent) {
        __auto_type _ = _t884.data.EIdent.name;
        return true;
    } else if (_t884.tag == Expr_ELitInt) {
        __auto_type _ = _t884.data.ELitInt.val;
        return true;
    } else if (_t884.tag == Expr_ELitStr) {
        return true;
    } else if (_t884.tag == Expr_ELitBool) {
        __auto_type _ = _t884.data.ELitBool.val;
        return true;
    } else if (_t884.tag == Expr_EPropAccess) {
        __auto_type o = _t884.data.EPropAccess.obj;
        return Parser__ast_simple(self, o);
    } else if (_t884.tag == Expr_EIndex) {
        __auto_type o = _t884.data.EIndex.obj;
__auto_type i = _t884.data.EIndex._tr_v_index;
        return (Parser__ast_simple(self, o) && Parser__ast_simple(self, i));
    } else if (_t884.tag == Expr_EBinOp) {
        __auto_type a = _t884.data.EBinOp.left;
__auto_type b = _t884.data.EBinOp.right;
        return (Parser__ast_simple(self, a) && Parser__ast_simple(self, b));
    } else if (_t884.tag == Expr_EUnaryOp) {
        __auto_type a = _t884.data.EUnaryOp.expr;
        return Parser__ast_simple(self, a);
    } else if (1) {
        __auto_type _ = _t884;
        return false;
    }
}

__attribute__((hot)) Stmt* Parser_mk_aug(Parser* self, Expr* lhs, TrStr op, Expr* rhs) {
#line 1632 "src/parser.tr"
    Stmt* plain = box_stmt(Stmt_ctor_SAssign(lhs, box_expr(Expr_ctor_EBinOp(op, lhs, rhs))));
#line 1633 "src/parser.tr"
    List_ptr* stmts = (void*)List_ptr_new();
#line 1634 "src/parser.tr"
    __auto_type _t885 = (*lhs);
    if (_t885.tag == Expr_EIndex) {
        __auto_type o = _t885.data.EIndex.obj;
__auto_type i = _t885.data.EIndex._tr_v_index;
#line 1636 "src/parser.tr"
        if ((Parser__ast_simple(self, o) && Parser__ast_simple(self, i))) {
#line 1636 "src/parser.tr"
            List_ptr_free(stmts);
            return plain;
        }
#line 1637 "src/parser.tr"
        Expr* o2 = o;
#line 1638 "src/parser.tr"
        Expr* i2 = i;
#line 1639 "src/parser.tr"
        if ((!Parser__ast_simple(self, o))) {
#line 1640 "src/parser.tr"
            self->aug_ctr = (self->aug_ctr + 1LL);
#line 1641 "src/parser.tr"
            TrStr on = ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(self->aug_ctr)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("_aug", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
#line 1642 "src/parser.tr"
            ({ __auto_type _ord_t886 = (Ownership_make_Own()); __auto_type _ord_t887 = ((AstType**)(0LL)); List_ptr_append(stmts, box_stmt(Stmt_ctor_SLet(on, _ord_t886, true, false, false, _ord_t887, o))); });
#line 1643 "src/parser.tr"
            o2 = box_expr(Expr_ctor_EIdent(on));
            _tr_str_release(on);
        }
#line 1644 "src/parser.tr"
        if ((!Parser__ast_simple(self, i))) {
#line 1645 "src/parser.tr"
            self->aug_ctr = (self->aug_ctr + 1LL);
#line 1646 "src/parser.tr"
            TrStr inm = ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(self->aug_ctr)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("_aug", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
#line 1647 "src/parser.tr"
            ({ __auto_type _ord_t888 = (Ownership_make_Own()); __auto_type _ord_t889 = ((AstType**)(0LL)); List_ptr_append(stmts, box_stmt(Stmt_ctor_SLet(inm, _ord_t888, true, false, false, _ord_t889, i))); });
#line 1648 "src/parser.tr"
            i2 = box_expr(Expr_ctor_EIdent(inm));
            _tr_str_release(inm);
        }
#line 1649 "src/parser.tr"
        Expr* t_node = box_expr(Expr_ctor_EIndex(o2, i2));
#line 1650 "src/parser.tr"
        Expr* r_node = box_expr(Expr_ctor_EIndex(o2, i2));
#line 1651 "src/parser.tr"
        List_ptr_append(stmts, box_stmt(Stmt_ctor_SAssign(t_node, box_expr(Expr_ctor_EBinOp(op, r_node, rhs)))));
    } else if (_t885.tag == Expr_EPropAccess) {
        __auto_type o = _t885.data.EPropAccess.obj;
__auto_type f = _t885.data.EPropAccess.prop;
#line 1653 "src/parser.tr"
        if (Parser__ast_simple(self, o)) {
#line 1653 "src/parser.tr"
            Stmt* _trret36 = plain;
            List_ptr_free(stmts);
            return _trret36;
        }
#line 1654 "src/parser.tr"
        self->aug_ctr = (self->aug_ctr + 1LL);
#line 1655 "src/parser.tr"
        TrStr pn = ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(self->aug_ctr)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("_aug", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
#line 1656 "src/parser.tr"
        ({ __auto_type _ord_t890 = (Ownership_make_Own()); __auto_type _ord_t891 = ((AstType**)(0LL)); List_ptr_append(stmts, box_stmt(Stmt_ctor_SLet(pn, _ord_t890, true, false, false, _ord_t891, o))); });
#line 1657 "src/parser.tr"
        Expr* o3 = box_expr(Expr_ctor_EIdent(pn));
#line 1658 "src/parser.tr"
        Expr* t_node2 = box_expr(Expr_ctor_EPropAccess(o3, f));
#line 1659 "src/parser.tr"
        Expr* r_node2 = box_expr(Expr_ctor_EPropAccess(o3, f));
#line 1660 "src/parser.tr"
        List_ptr_append(stmts, box_stmt(Stmt_ctor_SAssign(t_node2, box_expr(Expr_ctor_EBinOp(op, r_node2, rhs)))));
        _tr_str_release(pn);
    } else if (1) {
        __auto_type _ = _t885;
        List_ptr_free(stmts);
        return plain;
    }
#line 1662 "src/parser.tr"
    Block* blk = Block_init();
#line 1663 "src/parser.tr"
    long long si = 0LL;
#line 1664 "src/parser.tr"
    while ((si < stmts->len)) {
#line 1665 "src/parser.tr"
        ({ __auto_type _ord_t892 = (((Stmt*)List_ptr_get(stmts, si))); List_ptr_append(blk->stmts, _ord_t892); });
#line 1666 "src/parser.tr"
        si = (si + 1LL);
    }
#line 1667 "src/parser.tr"
    Stmt* _trret37 = ({ __auto_type _ord_t893 = (box_expr(Expr_ctor_ELitBool(true))); __auto_type _ord_t894 = ((void*)List_ptr_new()); __auto_type _ord_t895 = (Block_init()); __auto_type _wr = (box_stmt(Stmt_ctor_SIf(_ord_t893, blk, _ord_t894, _ord_t895))); _wr; });
    List_ptr_free(stmts);
    return _trret37;
}

__attribute__((hot)) List_ptr* Parser_parse_comp_generators(Parser* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1671 "src/parser.tr"
    List_ptr* generators = (void*)List_ptr_new();
#line 1672 "src/parser.tr"
    while (({ __auto_type _ord_t896 = (Parser_peek(self)); __auto_type _wr = ((_ord_t896.tag == Token_make_KwFor().tag)); _wr; })) {
#line 1673 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1674 "src/parser.tr"
        TrStr target = Parser_consume_ident(self);
#line 1675 "src/parser.tr"
        __auto_type _t897 = Parser_peek(self);
        if (_t897.tag == Token_KwIn) {
#line 1677 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t897;
#line 1679 "src/parser.tr"
            /* pass */
        }
#line 1680 "src/parser.tr"
        Expr* iter = Parser_parse_or_expr(self);
#line 1681 "src/parser.tr"
        List_ptr* ifs = (void*)List_ptr_new();
#line 1682 "src/parser.tr"
        while (({ __auto_type _ord_t898 = (Parser_peek(self)); __auto_type _wr = ((_ord_t898.tag == Token_make_KwIf().tag)); _wr; })) {
#line 1683 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1684 "src/parser.tr"
            List_ptr_append(ifs, Parser_parse_or_expr(self));
        }
#line 1685 "src/parser.tr"
        Comprehension* c = Comprehension_init(target, iter);
#line 1686 "src/parser.tr"
        { void* _cfn_t900 = (void*)(((List_ptr*)_tr_coll_retain(ifs))); void* _cfo_t900 = (void*)(c->ifs); c->ifs = (List_ptr*)_cfn_t900; _tr_ar_coll(_cfo_t900, ({ static const _TrDropDesc _tdd_t899 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t899; })); }
#line 1687 "src/parser.tr"
        /* unsafe block */
#line 1688 "src/parser.tr"
        Comprehension** c_ptr = ((Comprehension**)_tr_c_calloc((size_t)(1LL), sizeof(Comprehension*)));
#line 1689 "src/parser.tr"
        (*c_ptr = c);
#line 1690 "src/parser.tr"
        List_ptr_append(generators, c_ptr);
        _tr_str_release(target);
        List_ptr_free(ifs);
    }
#line 1691 "src/parser.tr"
    return generators;
}

__attribute__((hot)) Expr* Parser_desugar_collection_comp(Parser* self, Expr* key, Expr* val, List_ptr* gens) {
#line 1696 "src/parser.tr"
    TrStr tmp = ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(self->pos)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("__comp", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
#line 1697 "src/parser.tr"
    Stmt* body_stmt = box_stmt(Stmt_make_SPass());
#line 1698 "src/parser.tr"
    Expr* empty = box_expr(Expr_ctor_ESet((void*)List_ptr_new()));
#line 1699 "src/parser.tr"
    if ((((unsigned long long)(val)) != ((unsigned long long)(0LL)))) {
#line 1700 "src/parser.tr"
        empty = ({ __auto_type _ord_t901 = ((void*)List_ptr_new()); __auto_type _ord_t902 = ((void*)List_ptr_new()); __auto_type _wr = (box_expr(Expr_ctor_EDict(_ord_t901, _ord_t902))); _wr; });
#line 1701 "src/parser.tr"
        body_stmt = box_stmt(Stmt_ctor_SAssign(box_expr(Expr_ctor_EIndex(box_expr(Expr_ctor_EIdent(tmp)), key)), val));
    } else {
#line 1703 "src/parser.tr"
        List_ptr* margs = (void*)List_ptr_new();
#line 1704 "src/parser.tr"
        List_ptr_append(margs, key);
#line 1705 "src/parser.tr"
        body_stmt = box_stmt(Stmt_ctor_SExpr(box_expr(Expr_ctor_EMethodCall(box_expr(Expr_ctor_EIdent(tmp)), _tr_str_lit_len("add", 3LL), margs))));
    }
#line 1706 "src/parser.tr"
    long long gi = (gens->len - 1LL);
#line 1707 "src/parser.tr"
    while ((gi >= 0LL)) {
#line 1708 "src/parser.tr"
        Comprehension* g = (*((Comprehension**)List_ptr_get(gens, gi)));
#line 1709 "src/parser.tr"
        Block* inner = Block_init();
#line 1710 "src/parser.tr"
        Block_push(inner, body_stmt);
#line 1711 "src/parser.tr"
        Stmt* cur = box_stmt(Stmt_make_SPass());
#line 1712 "src/parser.tr"
        long long ci = (g->ifs->len - 1LL);
#line 1713 "src/parser.tr"
        Block* guarded = inner;
#line 1714 "src/parser.tr"
        while ((ci >= 0LL)) {
#line 1715 "src/parser.tr"
            Block* outer = Block_init();
#line 1716 "src/parser.tr"
            ({ __auto_type _ord_t903 = (((Expr*)List_ptr_get(g->ifs, ci))); __auto_type _ord_t904 = ((void*)List_ptr_new()); __auto_type _ord_t905 = (Block_init()); Block_push(outer, box_stmt(Stmt_ctor_SIf(_ord_t903, guarded, _ord_t904, _ord_t905))); });
#line 1717 "src/parser.tr"
            guarded = outer;
#line 1718 "src/parser.tr"
            ci = (ci - 1LL);
        }
#line 1719 "src/parser.tr"
        cur = ({ __auto_type _ord_t906 = (g->target); __auto_type _ord_t907 = (g->iter); __auto_type _ord_t908 = ((void*)List_ptr_new()); __auto_type _wr = (box_stmt(Stmt_ctor_SFor(_ord_t906, _ord_t907, guarded, _ord_t908, false))); _wr; });
#line 1720 "src/parser.tr"
        body_stmt = cur;
#line 1721 "src/parser.tr"
        gi = (gi - 1LL);
    }
#line 1722 "src/parser.tr"
    Block* blk = Block_init();
#line 1723 "src/parser.tr"
    ({ __auto_type _ord_t909 = (Ownership_make_Own()); __auto_type _ord_t910 = ((AstType**)(0LL)); Block_push(blk, box_stmt(Stmt_ctor_SLet(tmp, _ord_t909, true, false, false, _ord_t910, empty))); });
#line 1724 "src/parser.tr"
    Block_push(blk, body_stmt);
#line 1725 "src/parser.tr"
    Block_push(blk, box_stmt(Stmt_ctor_SExpr(box_expr(Expr_ctor_EIdent(tmp)))));
#line 1726 "src/parser.tr"
    Expr* _trret38 = box_expr(Expr_ctor_EDo(blk));
    _tr_str_release(tmp);
    return _trret38;
}

__attribute__((hot)) Stmt* Parser_parse_assign_or_expr_stmt(Parser* self) {
#line 1729 "src/parser.tr"
    __auto_type lhs = Parser_parse_expr(self);
#line 1731 "src/parser.tr"
    if (({ __auto_type _ord_t911 = (Parser_peek(self)); __auto_type _wr = ((_ord_t911.tag == Token_make_Comma().tag)); _wr; })) {
#line 1732 "src/parser.tr"
        __auto_type _t912 = (*lhs);
        if (_t912.tag == Expr_EIdent) {
            __auto_type mn0 = _t912.data.EIdent.name;
#line 1734 "src/parser.tr"
            List_TrStr* mnames = (void*)List_TrStr_new();
#line 1735 "src/parser.tr"
            List_TrStr_append(mnames, mn0);
#line 1736 "src/parser.tr"
            while (({ __auto_type _ord_t913 = (Parser_peek(self)); __auto_type _wr = ((_ord_t913.tag == Token_make_Comma().tag)); _wr; })) {
#line 1737 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1738 "src/parser.tr"
                ({ TrStr _at_t914 = (Parser_consume_ident(self)); List_TrStr_append(mnames, _at_t914); _tr_str_release(_at_t914); });
            }
#line 1739 "src/parser.tr"
            if (({ __auto_type _ord_t915 = (Parser_peek(self)); __auto_type _wr = ((_ord_t915.tag == Token_make_Eq().tag)); _wr; })) {
#line 1740 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1741 "src/parser.tr"
                Expr* mrhs = Parser_parse_expr(self);
#line 1742 "src/parser.tr"
                if (({ __auto_type _ord_t916 = (Parser_peek(self)); __auto_type _wr = ((_ord_t916.tag == Token_make_Comma().tag)); _wr; })) {
#line 1743 "src/parser.tr"
                    List_ptr* mitems = (void*)List_ptr_new();
#line 1744 "src/parser.tr"
                    List_ptr_append(mitems, mrhs);
#line 1745 "src/parser.tr"
                    while (({ __auto_type _ord_t917 = (Parser_peek(self)); __auto_type _wr = ((_ord_t917.tag == Token_make_Comma().tag)); _wr; })) {
#line 1746 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
#line 1747 "src/parser.tr"
                        List_ptr_append(mitems, Parser_parse_expr(self));
                    }
#line 1748 "src/parser.tr"
                    mrhs = box_expr(Expr_ctor_ETuple(mitems));
                }
#line 1749 "src/parser.tr"
                Parser_expect_newline(self);
#line 1750 "src/parser.tr"
                Stmt* _trret39 = box_stmt(Stmt_ctor_SMultiLet(mnames, false, mrhs));
                return _trret39;
            }
        } else if (1) {
            __auto_type _ = _t912;
            /* pass */
        }
    }
#line 1752 "src/parser.tr"
    __auto_type _t918 = Parser_peek(self);
    if (_t918.tag == Token_Colon) {
#line 1755 "src/parser.tr"
        __auto_type _t919 = (*lhs);
        if (_t919.tag == Expr_EIdent) {
            __auto_type name = _t919.data.EIdent.name;
#line 1757 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1758 "src/parser.tr"
            AstType* ty = Parser_parse_type(self);
#line 1759 "src/parser.tr"
            Expr* val = (Expr*)(0LL);
#line 1760 "src/parser.tr"
            if (({ __auto_type _ord_t920 = (Parser_peek(self)); __auto_type _wr = ((_ord_t920.tag == Token_make_Eq().tag)); _wr; })) {
#line 1761 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1762 "src/parser.tr"
                val = Parser_parse_expr(self);
            }
#line 1763 "src/parser.tr"
            Parser_expect_newline(self);
#line 1764 "src/parser.tr"
            Stmt* _trret40 = ({ __auto_type _ord_t921 = (Ownership_make_Own()); __auto_type _ord_t922 = (box_asttype(ty)); __auto_type _wr = (box_stmt(Stmt_ctor_SLet(name, _ord_t921, false, false, false, _ord_t922, val))); _wr; });
            return _trret40;
        } else if (1) {
            __auto_type _ = _t919;
            /* pass */
        }
    } else if (_t918.tag == Token_Eq) {
#line 1767 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1768 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1769 "src/parser.tr"
        Parser_expect_newline(self);
#line 1770 "src/parser.tr"
        return box_stmt(Stmt_ctor_SAssign(lhs, rhs));
    } else if (_t918.tag == Token_PlusEq) {
#line 1772 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1773 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1774 "src/parser.tr"
        Parser_expect_newline(self);
#line 1775 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("+", 1LL), rhs);
    } else if (_t918.tag == Token_MinusEq) {
#line 1777 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1778 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1779 "src/parser.tr"
        Parser_expect_newline(self);
#line 1780 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("-", 1LL), rhs);
    } else if (_t918.tag == Token_StarEq) {
#line 1782 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1783 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1784 "src/parser.tr"
        Parser_expect_newline(self);
#line 1785 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("*", 1LL), rhs);
    } else if (_t918.tag == Token_SlashEq) {
#line 1787 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1788 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1789 "src/parser.tr"
        Parser_expect_newline(self);
#line 1790 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("/", 1LL), rhs);
    } else if (_t918.tag == Token_PercentEq) {
#line 1792 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1793 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1794 "src/parser.tr"
        Parser_expect_newline(self);
#line 1795 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("%", 1LL), rhs);
    } else if (_t918.tag == Token_FloorDivEq) {
#line 1797 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1798 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1799 "src/parser.tr"
        Parser_expect_newline(self);
#line 1800 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("//", 2LL), rhs);
    } else if (_t918.tag == Token_StarStarEq) {
#line 1802 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1803 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1804 "src/parser.tr"
        Parser_expect_newline(self);
#line 1805 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("**", 2LL), rhs);
    } else if (_t918.tag == Token_AmpEq) {
#line 1807 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1808 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1809 "src/parser.tr"
        Parser_expect_newline(self);
#line 1810 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("&", 1LL), rhs);
    } else if (_t918.tag == Token_PipeEq) {
#line 1812 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1813 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1814 "src/parser.tr"
        Parser_expect_newline(self);
#line 1815 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("|", 1LL), rhs);
    } else if (_t918.tag == Token_CaretEq) {
#line 1817 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1818 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1819 "src/parser.tr"
        Parser_expect_newline(self);
#line 1820 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("^", 1LL), rhs);
    } else if (_t918.tag == Token_LtLtEq) {
#line 1822 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1823 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1824 "src/parser.tr"
        Parser_expect_newline(self);
#line 1825 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("<<", 2LL), rhs);
    } else if (_t918.tag == Token_GtGtEq) {
#line 1827 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1828 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1829 "src/parser.tr"
        Parser_expect_newline(self);
#line 1830 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len(">>", 2LL), rhs);
    } else if (1) {
        __auto_type _ = _t918;
#line 1832 "src/parser.tr"
        /* pass */
    }
#line 1833 "src/parser.tr"
    Parser_expect_newline(self);
#line 1834 "src/parser.tr"
    return box_stmt(Stmt_ctor_SExpr(lhs));
}

__attribute__((hot)) Expr* Parser_parse_expr(Parser* self) {
#line 1840 "src/parser.tr"
    if (({ __auto_type _ord_t923 = (Parser_peek(self)); __auto_type _wr = ((_ord_t923.tag == Token_make_KwDo().tag)); _wr; })) {
#line 1841 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1842 "src/parser.tr"
        if (({ __auto_type _ord_t924 = (Parser_peek(self)); __auto_type _wr = ((_ord_t924.tag == Token_make_Colon().tag)); _wr; })) {
#line 1842 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1843 "src/parser.tr"
        Block* do_body = Parser_parse_block(self);
#line 1844 "src/parser.tr"
        Expr* _trret41 = box_expr(Expr_ctor_EDo(do_body));
        return _trret41;
    }
#line 1851 "src/parser.tr"
    if (({ __auto_type _ord_t925 = (Parser_peek(self)); __auto_type _wr = ((_ord_t925.tag == Token_make_KwIf().tag)); _wr; })) {
#line 1852 "src/parser.tr"
        return Parser_parse_if_expr(self);
    }
#line 1856 "src/parser.tr"
    if (({ __auto_type _ord_t926 = (Parser_peek(self)); __auto_type _wr = ((_ord_t926.tag == Token_make_KwMatch().tag)); _wr; })) {
#line 1857 "src/parser.tr"
        return Parser_parse_match_expr(self);
    }
#line 1861 "src/parser.tr"
    if (({ __auto_type _ord_t927 = (Parser_peek(self)); __auto_type _wr = ((_ord_t927.tag == Token_make_KwLoop().tag)); _wr; })) {
#line 1862 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1863 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1864 "src/parser.tr"
        if (({ __auto_type _ord_t928 = (Parser_peek(self)); __auto_type _wr = ((_ord_t928.tag == Token_make_Colon().tag)); _wr; })) {
#line 1864 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1865 "src/parser.tr"
        Block* loop_body = Parser_parse_block(self);
#line 1866 "src/parser.tr"
        Expr* _trret42 = box_expr(Expr_ctor_ELoop(loop_body));
        return _trret42;
    }
#line 1867 "src/parser.tr"
    if (({ __auto_type _ord_t929 = (Parser_peek(self)); __auto_type _wr = ((_ord_t929.tag == Token_make_KwWhile().tag)); _wr; })) {
#line 1868 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1869 "src/parser.tr"
        Expr* we_cond = Parser_parse_expr(self);
#line 1870 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1871 "src/parser.tr"
        if (({ __auto_type _ord_t930 = (Parser_peek(self)); __auto_type _wr = ((_ord_t930.tag == Token_make_Colon().tag)); _wr; })) {
#line 1871 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1872 "src/parser.tr"
        Block* we_body = Parser_parse_block(self);
#line 1873 "src/parser.tr"
        Block* we_else = Block_init();
#line 1874 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1875 "src/parser.tr"
        if (({ __auto_type _ord_t931 = (Parser_peek(self)); __auto_type _wr = ((_ord_t931.tag == Token_make_KwElse().tag)); _wr; })) {
#line 1876 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1877 "src/parser.tr"
            Parser_skip_newlines(self);
#line 1878 "src/parser.tr"
            if (({ __auto_type _ord_t932 = (Parser_peek(self)); __auto_type _wr = ((_ord_t932.tag == Token_make_Colon().tag)); _wr; })) {
#line 1878 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
#line 1879 "src/parser.tr"
            we_else = Parser_parse_block(self);
        }
#line 1880 "src/parser.tr"
        Expr* _trret43 = box_expr(Expr_ctor_EWhileExpr(we_cond, we_body, we_else));
        return _trret43;
    }
#line 1881 "src/parser.tr"
    return Parser_parse_ternary(self);
}

__attribute__((hot)) Expr* Parser_parse_match_expr(Parser* self) {
#line 1884 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1885 "src/parser.tr"
    Expr* subj = Parser_parse_expr(self);
#line 1886 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1887 "src/parser.tr"
    if (({ __auto_type _ord_t933 = (Parser_peek(self)); __auto_type _wr = ((_ord_t933.tag == Token_make_Colon().tag)); _wr; })) {
#line 1887 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else {
#line 1888 "src/parser.tr"
        Parser_emit_diag(self, _tr_str_lit_len("expected ':' after the subject of a match expression", 52LL), _tr_str_lit_len("write 'match value:' followed by an indented block of 'case' arms.", 66LL));
    }
#line 1889 "src/parser.tr"
    List_ptr* arms = Parser_parse_match_arms(self);
#line 1890 "src/parser.tr"
    return box_expr(Expr_ctor_EMatch(subj, arms));
}

__attribute__((hot)) Expr* Parser_parse_if_expr(Parser* self) {
#line 1897 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1898 "src/parser.tr"
    Expr* cond = Parser_parse_expr(self);
#line 1899 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1900 "src/parser.tr"
    if (({ __auto_type _ord_t934 = (Parser_peek(self)); __auto_type _wr = ((_ord_t934.tag == Token_make_Colon().tag)); _wr; })) {
#line 1900 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 1901 "src/parser.tr"
    Block* then_b = Parser_parse_block(self);
#line 1902 "src/parser.tr"
    Expr* then_e = box_expr(Expr_ctor_EDo(then_b));
#line 1903 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1904 "src/parser.tr"
    Expr* else_e = box_expr(Expr_ctor_EDo(Block_init()));
#line 1905 "src/parser.tr"
    __auto_type _t935 = Parser_peek(self);
    if (_t935.tag == Token_KwElif) {
#line 1907 "src/parser.tr"
        else_e = Parser_parse_if_expr(self);
    } else if (_t935.tag == Token_KwElse) {
#line 1909 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1910 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1911 "src/parser.tr"
        if (({ __auto_type _ord_t936 = (Parser_peek(self)); __auto_type _wr = ((_ord_t936.tag == Token_make_Colon().tag)); _wr; })) {
#line 1911 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1912 "src/parser.tr"
        Block* else_b = Parser_parse_block(self);
#line 1913 "src/parser.tr"
        else_e = box_expr(Expr_ctor_EDo(else_b));
    } else if (1) {
        __auto_type _ = _t935;
        /* pass */
    }
#line 1915 "src/parser.tr"
    Expr* _trret44 = box_expr(Expr_ctor_EIfElse(cond, then_e, else_e));
    return _trret44;
}

__attribute__((hot)) Expr* Parser_parse_ternary(Parser* self) {
#line 1918 "src/parser.tr"
    Expr* left = Parser_parse_or_expr(self);
#line 1919 "src/parser.tr"
    if (({ __auto_type _ord_t937 = (Parser_peek(self)); __auto_type _wr = ((_ord_t937.tag == Token_make_Newline().tag)); _wr; })) {
#line 1920 "src/parser.tr"
        return left;
    }
#line 1923 "src/parser.tr"
    __auto_type _t938 = (*left);
    if (_t938.tag == Expr_EClosure) {
#line 1925 "src/parser.tr"
        return left;
    } else if (1) {
        __auto_type _ = _t938;
        /* pass */
    }
#line 1927 "src/parser.tr"
    if (({ __auto_type _ord_t939 = (Parser_peek(self)); __auto_type _wr = ((_ord_t939.tag == Token_make_KwIf().tag)); _wr; })) {
#line 1928 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1929 "src/parser.tr"
        Expr* cond = Parser_parse_or_expr(self);
#line 1930 "src/parser.tr"
        if (({ __auto_type _ord_t940 = (Parser_peek(self)); __auto_type _wr = ((_ord_t940.tag == Token_make_KwElse().tag)); _wr; })) {
#line 1931 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1932 "src/parser.tr"
        Expr* else_e = Parser_parse_ternary(self);
#line 1933 "src/parser.tr"
        return box_expr(Expr_ctor_EIfElse(cond, left, else_e));
    }
#line 1934 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_or_expr(Parser* self) {
#line 1937 "src/parser.tr"
    Expr* left = Parser_parse_and_expr(self);
#line 1938 "src/parser.tr"
    while (({ __auto_type _ord_t941 = (Parser_peek(self)); __auto_type _wr = ((_ord_t941.tag == Token_make_KwOr().tag)); _wr; })) {
#line 1939 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1940 "src/parser.tr"
        Parser_skip_newlines_and_indent(self);
#line 1941 "src/parser.tr"
        __auto_type right = Parser_parse_and_expr(self);
#line 1942 "src/parser.tr"
        left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("or", 2LL), left, right));
    }
#line 1943 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_and_expr(Parser* self) {
#line 1946 "src/parser.tr"
    Expr* left = Parser_parse_not_expr(self);
#line 1947 "src/parser.tr"
    while (({ __auto_type _ord_t942 = (Parser_peek(self)); __auto_type _wr = ((_ord_t942.tag == Token_make_KwAnd().tag)); _wr; })) {
#line 1948 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1949 "src/parser.tr"
        Parser_skip_newlines_and_indent(self);
#line 1950 "src/parser.tr"
        __auto_type right = Parser_parse_not_expr(self);
#line 1951 "src/parser.tr"
        left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("and", 3LL), left, right));
    }
#line 1952 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_not_expr(Parser* self) {
#line 1955 "src/parser.tr"
    __auto_type _t943 = Parser_peek(self);
    if (_t943.tag == Token_KwNot) {
#line 1957 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1958 "src/parser.tr"
        return box_expr(Expr_ctor_EUnaryOp(_tr_str_lit_len("not", 3LL), Parser_parse_not_expr(self)));
    } else if (1) {
        __auto_type _ = _t943;
#line 1960 "src/parser.tr"
        /* pass */
    }
#line 1961 "src/parser.tr"
    return Parser_parse_comparison(self);
}

__attribute__((hot)) Expr* Parser_parse_comparison(Parser* self) {
#line 1964 "src/parser.tr"
    Expr* left = Parser_parse_bitor_expr(self);
#line 1966 "src/parser.tr"
    if (({ __auto_type _ord_t944 = (Parser_peek(self)); __auto_type _wr = ((_ord_t944.tag == Token_make_KwNot().tag)); _wr; })) {
#line 1967 "src/parser.tr"
        long long saved_pos = self->pos;
#line 1968 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1969 "src/parser.tr"
        if (({ __auto_type _ord_t945 = (Parser_peek(self)); __auto_type _wr = ((_ord_t945.tag == Token_make_KwIn().tag)); _wr; })) {
#line 1970 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1971 "src/parser.tr"
            return box_expr(Expr_ctor_EUnaryOp(_tr_str_lit_len("not", 3LL), box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("in", 2LL), left, Parser_parse_bitor_expr(self)))));
        }
#line 1972 "src/parser.tr"
        self->pos = saved_pos;
    }
#line 1975 "src/parser.tr"
    List_ptr* operands = (void*)List_ptr_new();
#line 1976 "src/parser.tr"
    List_ptr_append(operands, left);
#line 1977 "src/parser.tr"
    List_TrStr* ops = (void*)List_TrStr_new();
#line 1978 "src/parser.tr"
    while (true) {
#line 1979 "src/parser.tr"
        TrStr op = Parser__peek_cmp_op(self);
#line 1980 "src/parser.tr"
        if (_tr_str_eqv((op), (_tr_str_lit_len("", 0LL)))) {
#line 1980 "src/parser.tr"
            _tr_str_release(op);
            break;
        }
#line 1981 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1982 "src/parser.tr"
        List_TrStr_append(ops, op);
#line 1983 "src/parser.tr"
        List_ptr_append(operands, Parser_parse_bitor_expr(self));
#line 1984 "src/parser.tr"
        if ((_tr_str_eqv((op), (_tr_str_lit_len("is", 2LL))) || _tr_str_eqv((op), (_tr_str_lit_len("in", 2LL))))) {
#line 1984 "src/parser.tr"
            _tr_str_release(op);
            break;
        }
        _tr_str_release(op);
    }
#line 1985 "src/parser.tr"
    if ((ops->len == 0LL)) {
#line 1985 "src/parser.tr"
        Expr* _trret45 = left;
        List_TrStr_free(ops);
        List_ptr_free(operands);
        return _trret45;
    }
#line 1986 "src/parser.tr"
    Expr* result = ({ TrStr _ord_t946 = (List_TrStr_get(ops, 0LL)); __auto_type _ord_t947 = (((Expr*)List_ptr_get(operands, 0LL))); __auto_type _ord_t948 = (((Expr*)List_ptr_get(operands, 1LL))); __auto_type _wr = (box_expr(Expr_ctor_EBinOp(_ord_t946, _ord_t947, _ord_t948))); _tr_str_release(_ord_t946); _wr; });
#line 1987 "src/parser.tr"
    long long ci = 1LL;
#line 1988 "src/parser.tr"
    while ((ci < ops->len)) {
#line 1989 "src/parser.tr"
        Expr* cmp = ({ TrStr _ord_t949 = (List_TrStr_get(ops, ci)); __auto_type _ord_t950 = (((Expr*)List_ptr_get(operands, ci))); __auto_type _ord_t951 = (((Expr*)List_ptr_get(operands, (ci + 1LL)))); __auto_type _wr = (box_expr(Expr_ctor_EBinOp(_ord_t949, _ord_t950, _ord_t951))); _tr_str_release(_ord_t949); _wr; });
#line 1990 "src/parser.tr"
        result = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("and", 3LL), result, cmp));
#line 1991 "src/parser.tr"
        ci = (ci + 1LL);
    }
#line 1992 "src/parser.tr"
    Expr* _trret46 = result;
    List_TrStr_free(ops);
    List_ptr_free(operands);
    return _trret46;
}

__attribute__((hot)) TrStr Parser__peek_cmp_op(Parser* self) {
#line 1995 "src/parser.tr"
    __auto_type _t952 = Parser_peek(self);
    if (_t952.tag == Token_EqEq) {
        return _tr_str_lit_len("==", 2LL);
    } else if (_t952.tag == Token_NotEq) {
        return _tr_str_lit_len("!=", 2LL);
    } else if (_t952.tag == Token_Lt) {
        return _tr_str_lit_len("<", 1LL);
    } else if (_t952.tag == Token_Gt) {
        return _tr_str_lit_len(">", 1LL);
    } else if (_t952.tag == Token_LtEq) {
        return _tr_str_lit_len("<=", 2LL);
    } else if (_t952.tag == Token_GtEq) {
        return _tr_str_lit_len(">=", 2LL);
    } else if (_t952.tag == Token_KwIs) {
        return _tr_str_lit_len("is", 2LL);
    } else if (_t952.tag == Token_KwIn) {
        return _tr_str_lit_len("in", 2LL);
    } else if (1) {
        __auto_type _ = _t952;
        return _tr_str_lit_len("", 0LL);
    }
}

__attribute__((hot)) Expr* Parser_parse_bitor_expr(Parser* self) {
#line 2007 "src/parser.tr"
    Expr* left = Parser_parse_bitxor_expr(self);
#line 2008 "src/parser.tr"
    while (({ __auto_type _ord_t953 = (Parser_peek(self)); __auto_type _wr = ((_ord_t953.tag == Token_make_Pipe().tag)); _wr; })) {
#line 2009 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2010 "src/parser.tr"
        left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("|", 1LL), left, Parser_parse_bitxor_expr(self)));
    }
#line 2011 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_bitxor_expr(Parser* self) {
#line 2014 "src/parser.tr"
    Expr* left = Parser_parse_bitand_expr(self);
#line 2015 "src/parser.tr"
    while (({ __auto_type _ord_t954 = (Parser_peek(self)); __auto_type _wr = ((_ord_t954.tag == Token_make_Caret().tag)); _wr; })) {
#line 2016 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2017 "src/parser.tr"
        left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("^", 1LL), left, Parser_parse_bitand_expr(self)));
    }
#line 2018 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_bitand_expr(Parser* self) {
#line 2021 "src/parser.tr"
    Expr* left = Parser_parse_shift_expr(self);
#line 2022 "src/parser.tr"
    while (({ __auto_type _ord_t955 = (Parser_peek(self)); __auto_type _wr = ((_ord_t955.tag == Token_make_Amp().tag)); _wr; })) {
#line 2023 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2024 "src/parser.tr"
        left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("&", 1LL), left, Parser_parse_shift_expr(self)));
    }
#line 2025 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_shift_expr(Parser* self) {
#line 2028 "src/parser.tr"
    Expr* left = Parser_parse_additive(self);
#line 2029 "src/parser.tr"
    while (true) {
#line 2030 "src/parser.tr"
        __auto_type _t956 = Parser_peek(self);
        if (_t956.tag == Token_LtLt) {
#line 2032 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2033 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("<<", 2LL), left, Parser_parse_additive(self)));
        } else if (_t956.tag == Token_GtGt) {
#line 2035 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2036 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len(">>", 2LL), left, Parser_parse_additive(self)));
        } else if (1) {
            __auto_type _ = _t956;
            break;
        }
    }
#line 2038 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_additive(Parser* self) {
#line 2041 "src/parser.tr"
    Expr* left = Parser_parse_multiplicative(self);
#line 2042 "src/parser.tr"
    while (true) {
#line 2043 "src/parser.tr"
        __auto_type _t957 = Parser_peek(self);
        if (_t957.tag == Token_Plus) {
#line 2045 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2046 "src/parser.tr"
            Parser_skip_newlines_and_indent(self);
#line 2047 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("+", 1LL), left, Parser_parse_multiplicative(self)));
        } else if (_t957.tag == Token_Minus) {
#line 2049 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2050 "src/parser.tr"
            Parser_skip_newlines_and_indent(self);
#line 2051 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("-", 1LL), left, Parser_parse_multiplicative(self)));
        } else if (1) {
            __auto_type _ = _t957;
            break;
        }
    }
#line 2053 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_multiplicative(Parser* self) {
#line 2056 "src/parser.tr"
    Expr* left = Parser_parse_unary(self);
#line 2057 "src/parser.tr"
    while (true) {
#line 2058 "src/parser.tr"
        __auto_type _t958 = Parser_peek(self);
        if (_t958.tag == Token_Star) {
#line 2060 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2061 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("*", 1LL), left, Parser_parse_unary(self)));
        } else if (_t958.tag == Token_Slash) {
#line 2063 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2064 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("/", 1LL), left, Parser_parse_unary(self)));
        } else if (_t958.tag == Token_Percent) {
#line 2066 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2067 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("%", 1LL), left, Parser_parse_unary(self)));
        } else if (_t958.tag == Token_FloorDiv) {
#line 2069 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2070 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("//", 2LL), left, Parser_parse_unary(self)));
        } else if (1) {
            __auto_type _ = _t958;
            break;
        }
    }
#line 2072 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_power(Parser* self) {
#line 2075 "src/parser.tr"
    Expr* base = Parser_parse_postfix(self);
#line 2076 "src/parser.tr"
    if (({ __auto_type _ord_t959 = (Parser_peek(self)); __auto_type _wr = ((_ord_t959.tag == Token_make_StarStar().tag)); _wr; })) {
#line 2077 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2079 "src/parser.tr"
        Expr* exp = Parser_parse_unary(self);
#line 2080 "src/parser.tr"
        return box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("**", 2LL), base, exp));
    }
#line 2081 "src/parser.tr"
    return base;
}

__attribute__((hot)) Expr* Parser_parse_unary(Parser* self) {
#line 2084 "src/parser.tr"
    __auto_type _t960 = Parser_peek(self);
    if (_t960.tag == Token_Minus) {
#line 2086 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2087 "src/parser.tr"
        return box_expr(Expr_ctor_EUnaryOp(_tr_str_lit_len("-", 1LL), Parser_parse_unary(self)));
    } else if (_t960.tag == Token_Tilde) {
#line 2089 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2090 "src/parser.tr"
        return box_expr(Expr_ctor_EUnaryOp(_tr_str_lit_len("~", 1LL), Parser_parse_unary(self)));
    } else if (_t960.tag == Token_Amp) {
#line 2092 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2093 "src/parser.tr"
        return box_expr(Expr_ctor_EUnaryOp(_tr_str_lit_len("&", 1LL), Parser_parse_unary(self)));
    } else if (_t960.tag == Token_Star) {
#line 2095 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2096 "src/parser.tr"
        return box_expr(Expr_ctor_EUnaryOp(_tr_str_lit_len("*", 1LL), Parser_parse_unary(self)));
    } else if (1) {
        __auto_type _ = _t960;
#line 2098 "src/parser.tr"
        /* pass */
    }
#line 2099 "src/parser.tr"
    return Parser_parse_power(self);
}

__attribute__((hot)) Expr* Parser_parse_postfix(Parser* self) {
#line 2102 "src/parser.tr"
    Expr* e = Parser_parse_primary(self);
#line 2103 "src/parser.tr"
    while (true) {
#line 2104 "src/parser.tr"
        __auto_type _t961 = Parser_peek(self);
        if (_t961.tag == Token_Dot) {
#line 2106 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2107 "src/parser.tr"
            TrStr attr = Parser_consume_method_ident(self);
#line 2108 "src/parser.tr"
            if (_tr_str_eqv((attr), (_tr_str_lit_len("", 0LL)))) {
#line 2109 "src/parser.tr"
                Parser_emit_diag(self, _tr_str_lit_len("expected a field or method name after '.'", 41LL), _tr_str_lit_len("write the member name right after the dot, e.g. 'value.len' or 'value.method()'.", 80LL));
            }
#line 2110 "src/parser.tr"
            __auto_type _t962 = Parser_peek(self);
            if (_t962.tag == Token_LParen) {
#line 2112 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2113 "src/parser.tr"
                e = box_expr(Expr_ctor_EMethodCall(e, attr, Parser_parse_arg_list(self)));
            } else if (1) {
                __auto_type _ = _t962;
#line 2115 "src/parser.tr"
                e = box_expr(Expr_ctor_EPropAccess(e, attr));
            }
            _tr_str_release(attr);
        } else if (_t961.tag == Token_LParen) {
#line 2117 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2122 "src/parser.tr"
            __auto_type _t963 = (*e);
            if (_t963.tag == Expr_EIdent) {
                __auto_type _pf_nm = _t963.data.EIdent.name;
#line 2124 "src/parser.tr"
                if (_tr_dict_contains(self->import_aliases, _tr_strz(_pf_nm))) {
#line 2125 "src/parser.tr"
                    e = ({ TrStr _at_t964 = (_tr_str_retain(_tr_str_unbox(_tr_dict_get(self->import_aliases, _tr_strz(_pf_nm))))); __auto_type _wr = (box_expr(Expr_ctor_EIdent(_at_t964))); _tr_str_release(_at_t964); _wr; });
                }
            } else if (1) {
                __auto_type _ = _t963;
#line 2127 "src/parser.tr"
                /* pass */
            }
#line 2128 "src/parser.tr"
            e = box_expr(Expr_ctor_ECall(e, Parser_parse_arg_list(self)));
        } else if (_t961.tag == Token_LBracket) {
#line 2130 "src/parser.tr"
            long long ix_oln = Parser_cur_line(self);
#line 2131 "src/parser.tr"
            long long ix_ocol = Parser_cur_col(self);
#line 2132 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2137 "src/parser.tr"
            Expr* idx = ((Expr*)(0LL));
#line 2138 "src/parser.tr"
            if (({ __auto_type _ord_t965 = (Parser_peek(self)); __auto_type _wr = ((_ord_t965.tag == Token_make_KwDef().tag)); _wr; })) {
#line 2139 "src/parser.tr"
                idx = box_expr(Expr_ctor_ETypeArg(box_asttype(Parser_parse_type(self))));
            } else {
#line 2141 "src/parser.tr"
                idx = Parser_parse_expr(self);
            }
#line 2151 "src/parser.tr"
            List_ptr* _ti_extra = (void*)List_ptr_new();
#line 2152 "src/parser.tr"
            while (({ __auto_type _ord_t966 = (Parser_peek(self)); __auto_type _wr = ((_ord_t966.tag == Token_make_Comma().tag)); _wr; })) {
#line 2153 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2154 "src/parser.tr"
                Parser_skip_newlines_and_indent(self);
#line 2155 "src/parser.tr"
                if (({ __auto_type _ord_t967 = (Parser_peek(self)); __auto_type _wr = ((_ord_t967.tag == Token_make_KwDef().tag)); _wr; })) {
#line 2156 "src/parser.tr"
                    List_ptr_append(_ti_extra, box_expr(Expr_ctor_ETypeArg(box_asttype(Parser_parse_type(self)))));
                } else {
#line 2158 "src/parser.tr"
                    List_ptr_append(_ti_extra, Parser_parse_expr(self));
                }
            }
#line 2159 "src/parser.tr"
            Parser_expect_rbracket(self, ix_oln, ix_ocol, _tr_str_lit_len("this index", 10LL));
#line 2160 "src/parser.tr"
            if ((_ti_extra->len > 0LL)) {
#line 2161 "src/parser.tr"
                List_ptr* _ti_all = (void*)List_ptr_new();
#line 2162 "src/parser.tr"
                List_ptr_append(_ti_all, idx);
#line 2163 "src/parser.tr"
                long long _tj = 0LL;
#line 2164 "src/parser.tr"
                while ((_tj < _ti_extra->len)) {
#line 2165 "src/parser.tr"
                    List_ptr_append(_ti_all, ((Expr*)List_ptr_get(_ti_extra, _tj)));
#line 2166 "src/parser.tr"
                    _tj = (_tj + 1LL);
                }
#line 2167 "src/parser.tr"
                idx = box_expr(Expr_ctor_ETuple(_ti_all));
            }
#line 2168 "src/parser.tr"
            e = box_expr(Expr_ctor_EIndex(e, idx));
            List_ptr_free(_ti_extra);
        } else if (_t961.tag == Token_Question) {
#line 2170 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2171 "src/parser.tr"
            e = box_expr(Expr_ctor_ETryExpr(e));
        } else if (_t961.tag == Token_KwAs) {
#line 2173 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2174 "src/parser.tr"
            e = box_expr(Expr_ctor_ECast(e, box_asttype(Parser_parse_type(self))));
        } else if (1) {
            __auto_type _ = _t961;
            break;
        }
    }
#line 2176 "src/parser.tr"
    return e;
}

__attribute__((hot)) void Parser_emit_diag_at(Parser* self, long long ln, long long col, TrStr msg, TrStr hint) {
#line 2182 "src/parser.tr"
    ({ __auto_type _ord_t968 = (({ TrStr _tr_cl = (c_red(_tr_str_lit_len("error", 5LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); ({ ({ TrStr _ps = ({ TrStr _tr_cl = (_ord_t968); TrStr _tr_cr = (c_bold(msg)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); }); });
#line 2183 "src/parser.tr"
    TrStr loc = _tr_str_lit_len("", 0LL);
#line 2184 "src/parser.tr"
    if ((_tr_str_lenv((self->current_file)) > 0LL)) {
#line 2185 "src/parser.tr"
        TrStr _strtmp_t969 = _tr_str_retain(self->current_file);
        _tr_str_release(loc);
        loc = _strtmp_t969;
    }
#line 2186 "src/parser.tr"
    TrStr head = ({ TrStr _tr_cl = (_tr_strx_concatv((loc), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ln)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
#line 2187 "src/parser.tr"
    if ((col > 0LL)) {
#line 2188 "src/parser.tr"
        ({ TrStr _ap_t970 = (_tr_str_lit_len(":", 1LL)); TrStr _ap_t971 = (_tr_str_wrap(_tr_int_to_str((long long)(col)))); _tr_str_append(&head, _ap_t970); _tr_str_append(&head, _ap_t971); _tr_str_release(_ap_t971); });
    }
#line 2189 "src/parser.tr"
    ({ ({ TrStr _ps = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (c_cyan(_tr_str_lit_len("-->", 3LL))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("  ", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (head)); _tr_str_release(_tr_cl); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); });
#line 2190 "src/parser.tr"
    if (((_tr_str_lenv((self->src_text)) > 0LL) && (ln > 0LL))) {
#line 2191 "src/parser.tr"
        TrStr srcline = ({ TrStr _apt_t972 = _tr_str_retain(self->src_text); __auto_type _wr = (_nth_source_line(_apt_t972, ln)); _tr_str_release(_apt_t972); _wr; });
#line 2192 "src/parser.tr"
        long long full_col2 = col;
#line 2193 "src/parser.tr"
        long long col2 = _clip_col(srcline, full_col2);
#line 2194 "src/parser.tr"
        TrStr _strtmp_t973 = _clip_line(srcline, full_col2);
        _tr_str_release(srcline);
        srcline = _strtmp_t973;
#line 2195 "src/parser.tr"
        if ((_tr_str_lenv((srcline)) > 0LL)) {
#line 2196 "src/parser.tr"
            TrStr gnum = ({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ln)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("   ", 3LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" | ", 3LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 2197 "src/parser.tr"
            TrStr gbar = ({ TrStr _tr_cl = (_spaces((_tr_str_lenv((gnum)) - 2LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("| ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 2198 "src/parser.tr"
            ({ ({ TrStr _ps = ({ TrStr _tr_cl = (c_dim(gnum)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (srcline)); _tr_str_release(_tr_cl); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); });
#line 2199 "src/parser.tr"
            if ((col > 0LL)) {
#line 2200 "src/parser.tr"
                ({ __auto_type _ord_t974 = (c_dim(gbar)); __auto_type _ord_t975 = (({ TrStr _tr_cl = (_ord_t974); TrStr _tr_cr = (_spaces((col2 - 1LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); ({ ({ TrStr _ps = ({ TrStr _tr_cl = (_ord_t975); TrStr _tr_cr = (c_red(_tr_str_lit_len("^", 1LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); }); });
            }
            _tr_str_release(gnum);
        }
    }
#line 2201 "src/parser.tr"
    if ((_tr_str_lenv((hint)) > 0LL)) {
#line 2202 "src/parser.tr"
        ({ ({ TrStr _ps = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (c_green(_tr_str_lit_len("= help", 6LL))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("  ", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (hint)); _tr_str_release(_tr_cl); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); });
    }
#line 2203 "src/parser.tr"
    self->error_count = (self->error_count + 1LL);
    _tr_str_release(loc);
    _tr_str_release(head);
}

__attribute__((hot)) void Parser_expect_rparen(Parser* self, long long oln, long long ocol, TrStr what) {
#line 2210 "src/parser.tr"
    __auto_type _t976 = Parser_peek(self);
    if (_t976.tag == Token_RParen) {
#line 2212 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t976;
#line 2214 "src/parser.tr"
        ({ TrStr _at_t977 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '(' — ", 17LL)), (what))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" is never closed", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_at(self, oln, ocol, _at_t977, _tr_str_lit_len("add the matching ')'.", 21LL)); _tr_str_release(_at_t977); });
    }
}

__attribute__((hot)) void Parser_expect_rbracket(Parser* self, long long oln, long long ocol, TrStr what) {
#line 2216 "src/parser.tr"
    __auto_type _t978 = Parser_peek(self);
    if (_t978.tag == Token_RBracket) {
#line 2218 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t978;
#line 2220 "src/parser.tr"
        ({ TrStr _at_t979 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '[' — ", 17LL)), (what))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" is never closed", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_at(self, oln, ocol, _at_t979, _tr_str_lit_len("add the matching ']'.", 21LL)); _tr_str_release(_at_t979); });
    }
}

__attribute__((hot)) void Parser_expect_rbrace(Parser* self, long long oln, long long ocol, TrStr what) {
#line 2222 "src/parser.tr"
    __auto_type _t980 = Parser_peek(self);
    if (_t980.tag == Token_RBrace) {
#line 2224 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t980;
#line 2226 "src/parser.tr"
        ({ TrStr _at_t981 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '{' — ", 17LL)), (what))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" is never closed", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_at(self, oln, ocol, _at_t981, _tr_str_lit_len("add the matching '}'.", 21LL)); _tr_str_release(_at_t981); });
    }
}

__attribute__((hot)) List_ptr* Parser_parse_arg_list(Parser* self) {
#line 2231 "src/parser.tr"
    long long oln = 0LL;
#line 2232 "src/parser.tr"
    long long ocol = 0LL;
#line 2233 "src/parser.tr"
    if ((self->pos > 0LL)) {
#line 2234 "src/parser.tr"
        oln = List_i64_get(self->lines, (self->pos - 1LL));
#line 2235 "src/parser.tr"
        ocol = List_i64_get(self->cols, (self->pos - 1LL));
    }
#line 2236 "src/parser.tr"
    List_ptr* el = (void*)List_ptr_new();
#line 2237 "src/parser.tr"
    bool going = true;
#line 2238 "src/parser.tr"
    while (going) {
#line 2239 "src/parser.tr"
        Parser_skip_newlines_and_indent(self);
#line 2240 "src/parser.tr"
        __auto_type _t982 = Parser_peek(self);
        if ((_t982.tag == Token_RParen || _t982.tag == Token_Eof)) {
#line 2242 "src/parser.tr"
            going = false;
        } else if (1) {
            __auto_type _ = _t982;
#line 2244 "src/parser.tr"
            /* pass */
        }
#line 2245 "src/parser.tr"
        if (going) {
#line 2246 "src/parser.tr"
            List_ptr_append(el, Parser_parse_expr(self));
#line 2247 "src/parser.tr"
            __auto_type _t983 = Parser_peek(self);
            if (_t983.tag == Token_Comma) {
#line 2249 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2250 "src/parser.tr"
                Parser_skip_newlines_and_indent(self);
            } else if (1) {
                __auto_type _ = _t983;
#line 2252 "src/parser.tr"
                going = false;
            }
        }
    }
#line 2253 "src/parser.tr"
    Parser_expect_rparen(self, oln, ocol, _tr_str_lit_len("this call's argument list", 25LL));
#line 2254 "src/parser.tr"
    return el;
}

__attribute__((hot)) Expr* Parser_parse_primary(Parser* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 2257 "src/parser.tr"
    __auto_type _t984 = Parser_peek(self);
    if (_t984.tag == Token_IntLit) {
        __auto_type v = _t984.data.IntLit.val;
#line 2259 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2260 "src/parser.tr"
        return box_expr(Expr_ctor_ELitInt(v));
    } else if (_t984.tag == Token_FloatLit) {
        __auto_type v = _t984.data.FloatLit.val;
#line 2262 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2263 "src/parser.tr"
        return box_expr(Expr_ctor_ELitFloat(v));
    } else if (_t984.tag == Token_StrLit) {
        __auto_type s = _t984.data.StrLit.val;
__auto_type blen = _t984.data.StrLit.blen;
#line 2265 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2266 "src/parser.tr"
        Expr* _trret47 = box_expr(Expr_ctor_ELitStr(s, blen));
        return _trret47;
    } else if (_t984.tag == Token_TripleStrLit) {
        __auto_type s = _t984.data.TripleStrLit.val;
__auto_type blen = _t984.data.TripleStrLit.blen;
#line 2268 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2269 "src/parser.tr"
        Expr* _trret48 = box_expr(Expr_ctor_ELitStr(s, blen));
        return _trret48;
    } else if (_t984.tag == Token_RawStrLit) {
        __auto_type s = _t984.data.RawStrLit.val;
__auto_type blen = _t984.data.RawStrLit.blen;
#line 2271 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2272 "src/parser.tr"
        Expr* _trret49 = box_expr(Expr_ctor_ERawStr(s, blen));
        return _trret49;
    } else if (_t984.tag == Token_ByteStrLit) {
        __auto_type s = _t984.data.ByteStrLit.val;
__auto_type blen = _t984.data.ByteStrLit.blen;
#line 2274 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2275 "src/parser.tr"
        Expr* _trret50 = box_expr(Expr_ctor_ELitBytes(s, blen));
        return _trret50;
    } else if (_t984.tag == Token_FStrLit) {
        __auto_type s = _t984.data.FStrLit.val;
__auto_type blen = _t984.data.FStrLit.blen;
#line 2277 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2278 "src/parser.tr"
        Expr* _trret51 = Parser_parse_fstring(self, s, blen);
        return _trret51;
    } else if (_t984.tag == Token_CharLit) {
        __auto_type v = _t984.data.CharLit.val;
#line 2280 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2281 "src/parser.tr"
        return box_expr(Expr_ctor_ELitChar(v));
    } else if (_t984.tag == Token_BoolLit) {
        __auto_type v = _t984.data.BoolLit.val;
#line 2283 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2284 "src/parser.tr"
        return box_expr(Expr_ctor_ELitBool(v));
    } else if (_t984.tag == Token_KwTrue) {
#line 2286 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2287 "src/parser.tr"
        return box_expr(Expr_ctor_ELitBool(true));
    } else if (_t984.tag == Token_KwFalse) {
#line 2289 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2290 "src/parser.tr"
        return box_expr(Expr_ctor_ELitBool(false));
    } else if (_t984.tag == Token_KwNone) {
#line 2292 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2293 "src/parser.tr"
        return box_expr(Expr_make_ELitNone());
    } else if (_t984.tag == Token_KwInt) {
#line 2295 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2296 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("int", 3LL)));
    } else if (_t984.tag == Token_KwFloat) {
#line 2298 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2299 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("float", 5LL)));
    } else if (_t984.tag == Token_KwBool) {
#line 2301 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2302 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("bool", 4LL)));
    } else if ((_t984.tag == Token_KwStr || _t984.tag == Token_KwString)) {
#line 2304 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2305 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("str", 3LL)));
    } else if (_t984.tag == Token_KwChar) {
#line 2307 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2308 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("char", 4LL)));
    } else if (_t984.tag == Token_KwVoid) {
#line 2310 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2311 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("void", 4LL)));
    } else if (_t984.tag == Token_KwSuper) {
#line 2313 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2314 "src/parser.tr"
        TrStr super_base = _tr_str_lit_len("", 0LL);
#line 2315 "src/parser.tr"
        if (({ __auto_type _ord_t985 = (Parser_peek(self)); __auto_type _wr = ((_ord_t985.tag == Token_make_LParen().tag)); _wr; })) {
#line 2316 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2317 "src/parser.tr"
            TrStr _strtmp_t986 = Parser_consume_ident(self);
            _tr_str_release(super_base);
            super_base = _strtmp_t986;
#line 2318 "src/parser.tr"
            if (({ __auto_type _ord_t987 = (Parser_peek(self)); __auto_type _wr = ((_ord_t987.tag == Token_make_RParen().tag)); _wr; })) {
#line 2319 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
#line 2320 "src/parser.tr"
            if (({ __auto_type _ord_t988 = (Parser_peek(self)); __auto_type _wr = ((_ord_t988.tag == Token_make_Dot().tag)); _wr; })) {
#line 2321 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2322 "src/parser.tr"
                TrStr super_method = Parser_consume_ident(self);
#line 2323 "src/parser.tr"
                if (({ __auto_type _ord_t989 = (Parser_peek(self)); __auto_type _wr = ((_ord_t989.tag == Token_make_LParen().tag)); _wr; })) {
#line 2324 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 2325 "src/parser.tr"
                    List_ptr* super_args = Parser_parse_arg_list(self);
#line 2326 "src/parser.tr"
                    Expr* _trret52 = box_expr(Expr_ctor_ESuperMethodCall(super_base, super_method, super_args));
                    _tr_str_release(super_base);
                    _tr_str_release(super_method);
                    return _trret52;
                } else {
#line 2328 "src/parser.tr"
                    Expr* _trret53 = box_expr(Expr_ctor_ESuperPropAccess(super_base, super_method));
                    _tr_str_release(super_base);
                    _tr_str_release(super_method);
                    return _trret53;
                }
            }
        }
#line 2329 "src/parser.tr"
        if (({ __auto_type _ord_t990 = (Parser_peek(self)); __auto_type _wr = ((_ord_t990.tag == Token_make_Dot().tag)); _wr; })) {
#line 2330 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2331 "src/parser.tr"
            TrStr super_next = Parser_consume_ident(self);
#line 2332 "src/parser.tr"
            if (({ __auto_type _ord_t991 = (Parser_peek(self)); __auto_type _wr = ((_ord_t991.tag == Token_make_Dot().tag)); _wr; })) {
#line 2333 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2334 "src/parser.tr"
                TrStr _strtmp_t992 = _tr_str_retain(super_next);
                _tr_str_release(super_base);
                super_base = _strtmp_t992;
#line 2335 "src/parser.tr"
                TrStr super_method2 = Parser_consume_ident(self);
#line 2336 "src/parser.tr"
                if (({ __auto_type _ord_t993 = (Parser_peek(self)); __auto_type _wr = ((_ord_t993.tag == Token_make_LParen().tag)); _wr; })) {
#line 2337 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 2338 "src/parser.tr"
                    List_ptr* super_args2 = Parser_parse_arg_list(self);
#line 2339 "src/parser.tr"
                    Expr* _trret54 = box_expr(Expr_ctor_ESuperMethodCall(super_base, super_method2, super_args2));
                    _tr_str_release(super_base);
                    _tr_str_release(super_next);
                    _tr_str_release(super_method2);
                    return _trret54;
                } else {
#line 2341 "src/parser.tr"
                    Expr* _trret55 = box_expr(Expr_ctor_ESuperPropAccess(super_base, super_method2));
                    _tr_str_release(super_base);
                    _tr_str_release(super_next);
                    _tr_str_release(super_method2);
                    return _trret55;
                }
            } else {
#line 2343 "src/parser.tr"
                if (({ __auto_type _ord_t994 = (Parser_peek(self)); __auto_type _wr = ((_ord_t994.tag == Token_make_LParen().tag)); _wr; })) {
#line 2344 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 2345 "src/parser.tr"
                    List_ptr* super_args3 = Parser_parse_arg_list(self);
#line 2346 "src/parser.tr"
                    Expr* _trret56 = box_expr(Expr_ctor_ESuperMethodCall(_tr_str_lit_len("", 0LL), super_next, super_args3));
                    _tr_str_release(super_base);
                    _tr_str_release(super_next);
                    return _trret56;
                } else {
#line 2348 "src/parser.tr"
                    Expr* _trret57 = box_expr(Expr_ctor_ESuperPropAccess(_tr_str_lit_len("", 0LL), super_next));
                    _tr_str_release(super_base);
                    _tr_str_release(super_next);
                    return _trret57;
                }
            }
        }
#line 2349 "src/parser.tr"
        Expr* _trret58 = box_expr(Expr_ctor_EIdent(_tr_str_lit_len("super", 5LL)));
        _tr_str_release(super_base);
        return _trret58;
    } else if (_t984.tag == Token_Ident) {
        __auto_type name = _t984.data.Ident.name;
#line 2351 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2354 "src/parser.tr"
        if (({ __auto_type _ord_t995 = (Parser_peek(self)); __auto_type _wr = ((_ord_t995.tag == Token_make_Bang().tag)); _wr; })) {
#line 2355 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2356 "src/parser.tr"
            if (({ __auto_type _ord_t996 = (Parser_peek(self)); __auto_type _wr = ((_ord_t996.tag == Token_make_LParen().tag)); _wr; })) {
#line 2357 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2358 "src/parser.tr"
                List_ptr* mac_args = Parser_parse_arg_list(self);
#line 2359 "src/parser.tr"
                Expr* _trret59 = box_expr(Expr_ctor_EMacroCall(name, mac_args));
                return _trret59;
            }
        }
#line 2360 "src/parser.tr"
        Expr* _trret60 = box_expr(Expr_ctor_EIdent(name));
        return _trret60;
    } else if (_t984.tag == Token_KwSizeOf) {
#line 2362 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2363 "src/parser.tr"
        __auto_type _t997 = Parser_peek(self);
        if (_t997.tag == Token_LParen) {
#line 2365 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t997;
#line 2367 "src/parser.tr"
            /* pass */
        }
#line 2368 "src/parser.tr"
        AstType** ty = box_asttype(Parser_parse_type(self));
#line 2369 "src/parser.tr"
        __auto_type _t998 = Parser_peek(self);
        if (_t998.tag == Token_RParen) {
#line 2371 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t998;
#line 2373 "src/parser.tr"
            /* pass */
        }
#line 2374 "src/parser.tr"
        return box_expr(Expr_ctor_ESizeOf(ty));
    } else if (_t984.tag == Token_LParen) {
#line 2376 "src/parser.tr"
        long long p_oln = Parser_cur_line(self);
#line 2377 "src/parser.tr"
        long long p_ocol = Parser_cur_col(self);
#line 2378 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2379 "src/parser.tr"
        Parser_skip_newlines(self);
#line 2380 "src/parser.tr"
        if (({ __auto_type _ord_t999 = (Parser_peek(self)); __auto_type _wr = ((_ord_t999.tag == Token_make_RParen().tag)); _wr; })) {
#line 2381 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2382 "src/parser.tr"
            return box_expr(Expr_ctor_ETuple((void*)List_ptr_new()));
        }
#line 2383 "src/parser.tr"
        Expr* e = Parser_parse_expr(self);
#line 2384 "src/parser.tr"
        Parser_skip_newlines(self);
#line 2385 "src/parser.tr"
        if (({ __auto_type _ord_t1000 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1000.tag == Token_make_Comma().tag)); _wr; })) {
#line 2386 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2387 "src/parser.tr"
            Parser_skip_newlines(self);
#line 2388 "src/parser.tr"
            List_ptr* items = (void*)List_ptr_new();
#line 2389 "src/parser.tr"
            List_ptr_append(items, e);
#line 2390 "src/parser.tr"
            while ((({ __auto_type _ord_t1001 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1001.tag != Token_make_RParen().tag)); _wr; }) && ({ __auto_type _ord_t1002 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1002.tag != Token_make_Eof().tag)); _wr; }))) {
#line 2391 "src/parser.tr"
                List_ptr_append(items, Parser_parse_expr(self));
#line 2392 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2393 "src/parser.tr"
                if (({ __auto_type _ord_t1003 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1003.tag == Token_make_Comma().tag)); _wr; })) {
#line 2394 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 2395 "src/parser.tr"
                    Parser_skip_newlines(self);
                } else {
#line 2397 "src/parser.tr"
                    break;
                }
            }
#line 2398 "src/parser.tr"
            Parser_expect_rparen(self, p_oln, p_ocol, _tr_str_lit_len("this tuple", 10LL));
#line 2399 "src/parser.tr"
            return box_expr(Expr_ctor_ETuple(items));
        } else {
#line 2401 "src/parser.tr"
            Parser_expect_rparen(self, p_oln, p_ocol, _tr_str_lit_len("this parenthesized expression", 29LL));
#line 2402 "src/parser.tr"
            return e;
        }
    } else if (_t984.tag == Token_LBracket) {
#line 2404 "src/parser.tr"
        long long lb_oln = Parser_cur_line(self);
#line 2405 "src/parser.tr"
        long long lb_ocol = Parser_cur_col(self);
#line 2406 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2407 "src/parser.tr"
        Parser_skip_newlines(self);
#line 2408 "src/parser.tr"
        if (({ __auto_type _ord_t1004 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1004.tag == Token_make_RBracket().tag)); _wr; })) {
#line 2409 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2410 "src/parser.tr"
            return box_expr(Expr_ctor_EList((void*)List_ptr_new()));
        }
#line 2411 "src/parser.tr"
        Expr* first = Parser_parse_or_expr(self);
#line 2412 "src/parser.tr"
        Parser_skip_newlines(self);
#line 2413 "src/parser.tr"
        if (({ __auto_type _ord_t1005 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1005.tag == Token_make_KwFor().tag)); _wr; })) {
#line 2414 "src/parser.tr"
            List_ptr* generators = (void*)List_ptr_new();
#line 2415 "src/parser.tr"
            while (({ __auto_type _ord_t1006 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1006.tag == Token_make_KwFor().tag)); _wr; })) {
#line 2416 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2417 "src/parser.tr"
                TrStr target = Parser_consume_ident(self);
#line 2418 "src/parser.tr"
                __auto_type _t1007 = Parser_peek(self);
                if (_t1007.tag == Token_KwIn) {
#line 2420 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                } else if (1) {
                    __auto_type _ = _t1007;
#line 2422 "src/parser.tr"
                    /* pass */
                }
#line 2423 "src/parser.tr"
                Expr* iter = Parser_parse_or_expr(self);
#line 2424 "src/parser.tr"
                List_ptr* ifs = (void*)List_ptr_new();
#line 2425 "src/parser.tr"
                while (({ __auto_type _ord_t1008 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1008.tag == Token_make_KwIf().tag)); _wr; })) {
#line 2426 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 2427 "src/parser.tr"
                    List_ptr_append(ifs, Parser_parse_or_expr(self));
                }
#line 2428 "src/parser.tr"
                Comprehension* c = Comprehension_init(target, iter);
#line 2429 "src/parser.tr"
                { void* _cfn_t1010 = (void*)(((List_ptr*)_tr_coll_retain(ifs))); void* _cfo_t1010 = (void*)(c->ifs); c->ifs = (List_ptr*)_cfn_t1010; _tr_ar_coll(_cfo_t1010, ({ static const _TrDropDesc _tdd_t1009 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1009; })); }
#line 2430 "src/parser.tr"
                /* unsafe block */
#line 2431 "src/parser.tr"
                Comprehension** c_ptr = ((Comprehension**)_tr_c_calloc((size_t)(1LL), sizeof(Comprehension*)));
#line 2432 "src/parser.tr"
                (*c_ptr = c);
#line 2433 "src/parser.tr"
                List_ptr_append(generators, c_ptr);
                _tr_str_release(target);
                List_ptr_free(ifs);
            }
#line 2434 "src/parser.tr"
            Parser_expect_rbracket(self, lb_oln, lb_ocol, _tr_str_lit_len("this list comprehension", 23LL));
#line 2435 "src/parser.tr"
            return box_expr(Expr_ctor_EListComp(first, generators));
        }
#line 2436 "src/parser.tr"
        List_ptr* items = (void*)List_ptr_new();
#line 2437 "src/parser.tr"
        List_ptr_append(items, first);
#line 2438 "src/parser.tr"
        if (({ __auto_type _ord_t1011 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1011.tag == Token_make_Comma().tag)); _wr; })) {
#line 2439 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2440 "src/parser.tr"
            Parser_skip_newlines(self);
#line 2441 "src/parser.tr"
            while ((({ __auto_type _ord_t1012 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1012.tag != Token_make_RBracket().tag)); _wr; }) && ({ __auto_type _ord_t1013 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1013.tag != Token_make_Eof().tag)); _wr; }))) {
#line 2442 "src/parser.tr"
                List_ptr_append(items, Parser_parse_expr(self));
#line 2443 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2444 "src/parser.tr"
                if (({ __auto_type _ord_t1014 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1014.tag == Token_make_Comma().tag)); _wr; })) {
#line 2445 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 2446 "src/parser.tr"
                    Parser_skip_newlines(self);
                } else {
#line 2448 "src/parser.tr"
                    break;
                }
            }
        }
#line 2449 "src/parser.tr"
        Parser_expect_rbracket(self, lb_oln, lb_ocol, _tr_str_lit_len("this list", 9LL));
#line 2450 "src/parser.tr"
        return box_expr(Expr_ctor_EList(items));
    } else if (_t984.tag == Token_LBrace) {
#line 2452 "src/parser.tr"
        long long br_oln = Parser_cur_line(self);
#line 2453 "src/parser.tr"
        long long br_ocol = Parser_cur_col(self);
#line 2454 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2455 "src/parser.tr"
        Parser_skip_newlines(self);
#line 2456 "src/parser.tr"
        List_ptr* keys = (void*)List_ptr_new();
#line 2457 "src/parser.tr"
        List_ptr* vals = (void*)List_ptr_new();
#line 2458 "src/parser.tr"
        List_ptr* set_items = (void*)List_ptr_new();
#line 2459 "src/parser.tr"
        bool is_set = false;
#line 2460 "src/parser.tr"
        if (({ __auto_type _ord_t1015 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1015.tag != Token_make_RBrace().tag)); _wr; })) {
#line 2461 "src/parser.tr"
            Expr* first = Parser_parse_expr(self);
#line 2462 "src/parser.tr"
            Parser_skip_newlines(self);
#line 2463 "src/parser.tr"
            if (({ __auto_type _ord_t1016 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1016.tag == Token_make_KwFor().tag)); _wr; })) {
#line 2464 "src/parser.tr"
                List_ptr* sgens = Parser_parse_comp_generators(self);
#line 2465 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2466 "src/parser.tr"
                Parser_expect_rbrace(self, br_oln, br_ocol, _tr_str_lit_len("this set comprehension", 22LL));
#line 2467 "src/parser.tr"
                return Parser_desugar_collection_comp(self, first, (Expr*)(0LL), sgens);
            }
#line 2468 "src/parser.tr"
            if (({ __auto_type _ord_t1017 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1017.tag == Token_make_Colon().tag)); _wr; })) {
#line 2469 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2470 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2471 "src/parser.tr"
                Expr* value = Parser_parse_expr(self);
#line 2472 "src/parser.tr"
                if (({ __auto_type _ord_t1018 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1018.tag == Token_make_KwFor().tag)); _wr; })) {
#line 2473 "src/parser.tr"
                    List_ptr* dgens = Parser_parse_comp_generators(self);
#line 2474 "src/parser.tr"
                    Parser_skip_newlines(self);
#line 2475 "src/parser.tr"
                    Parser_expect_rbrace(self, br_oln, br_ocol, _tr_str_lit_len("this dict comprehension", 23LL));
#line 2476 "src/parser.tr"
                    return Parser_desugar_collection_comp(self, first, value, dgens);
                }
#line 2477 "src/parser.tr"
                List_ptr_append(keys, first);
#line 2478 "src/parser.tr"
                List_ptr_append(vals, value);
#line 2479 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2480 "src/parser.tr"
                if (({ __auto_type _ord_t1019 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1019.tag == Token_make_Comma().tag)); _wr; })) {
#line 2481 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                }
#line 2482 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2483 "src/parser.tr"
                while ((({ __auto_type _ord_t1020 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1020.tag != Token_make_RBrace().tag)); _wr; }) && ({ __auto_type _ord_t1021 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1021.tag != Token_make_Eof().tag)); _wr; }))) {
#line 2484 "src/parser.tr"
                    Expr* key = Parser_parse_expr(self);
#line 2485 "src/parser.tr"
                    Parser_skip_newlines(self);
#line 2486 "src/parser.tr"
                    __auto_type _t1022 = Parser_peek(self);
                    if (_t1022.tag == Token_Colon) {
#line 2488 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    } else if (1) {
                        __auto_type _ = _t1022;
#line 2490 "src/parser.tr"
                        /* pass */
                    }
#line 2491 "src/parser.tr"
                    Parser_skip_newlines(self);
#line 2492 "src/parser.tr"
                    Expr* v = Parser_parse_expr(self);
#line 2493 "src/parser.tr"
                    List_ptr_append(keys, key);
#line 2494 "src/parser.tr"
                    List_ptr_append(vals, v);
#line 2495 "src/parser.tr"
                    Parser_skip_newlines(self);
#line 2496 "src/parser.tr"
                    if (({ __auto_type _ord_t1023 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1023.tag == Token_make_Comma().tag)); _wr; })) {
#line 2497 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    } else {
#line 2499 "src/parser.tr"
                        break;
                    }
#line 2500 "src/parser.tr"
                    Parser_skip_newlines(self);
                }
            } else {
#line 2502 "src/parser.tr"
                is_set = true;
#line 2503 "src/parser.tr"
                List_ptr_append(set_items, first);
#line 2504 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2505 "src/parser.tr"
                if (({ __auto_type _ord_t1024 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1024.tag == Token_make_Comma().tag)); _wr; })) {
#line 2506 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                }
#line 2507 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2508 "src/parser.tr"
                while ((({ __auto_type _ord_t1025 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1025.tag != Token_make_RBrace().tag)); _wr; }) && ({ __auto_type _ord_t1026 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1026.tag != Token_make_Eof().tag)); _wr; }))) {
#line 2509 "src/parser.tr"
                    List_ptr_append(set_items, Parser_parse_expr(self));
#line 2510 "src/parser.tr"
                    Parser_skip_newlines(self);
#line 2511 "src/parser.tr"
                    if (({ __auto_type _ord_t1027 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1027.tag == Token_make_Comma().tag)); _wr; })) {
#line 2512 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    } else {
#line 2514 "src/parser.tr"
                        break;
                    }
#line 2515 "src/parser.tr"
                    Parser_skip_newlines(self);
                }
            }
        }
#line 2516 "src/parser.tr"
        Parser_skip_newlines(self);
#line 2517 "src/parser.tr"
        Parser_expect_rbrace(self, br_oln, br_ocol, _tr_str_lit_len("this dict/set literal", 21LL));
#line 2518 "src/parser.tr"
        if (is_set) {
#line 2519 "src/parser.tr"
            return box_expr(Expr_ctor_ESet(set_items));
        } else {
#line 2521 "src/parser.tr"
            return box_expr(Expr_ctor_EDict(keys, vals));
        }
    } else if (_t984.tag == Token_KwTry) {
#line 2523 "src/parser.tr"
        Stmt* st = Parser_parse_try_stmt(self);
#line 2524 "src/parser.tr"
        __auto_type _t1028 = (*st);
        if (_t1028.tag == Stmt_STry) {
            __auto_type try_body = _t1028.data.STry.try_body;
__auto_type catches = _t1028.data.STry.catches;
__auto_type finally_b = _t1028.data.STry.finally_b;
#line 2526 "src/parser.tr"
            Expr* _trret61 = box_expr(Expr_ctor_ETry(try_body, catches, finally_b));
            return _trret61;
        } else if (1) {
            __auto_type _ = _t1028;
#line 2528 "src/parser.tr"
            /* pass */
        }
    } else if (_t984.tag == Token_KwAwait) {
#line 2530 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2531 "src/parser.tr"
        return box_expr(Expr_ctor_EAwait(Parser_parse_expr(self)));
    } else if (_t984.tag == Token_KwYield) {
#line 2533 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2534 "src/parser.tr"
        return box_expr(Expr_ctor_EYield(Parser_parse_expr(self)));
    } else if ((_t984.tag == Token_KwDef || _t984.tag == Token_KwAsync)) {
#line 2536 "src/parser.tr"
        bool is_async = false;
#line 2537 "src/parser.tr"
        if (({ __auto_type _ord_t1029 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1029.tag == Token_make_KwAsync().tag)); _wr; })) {
#line 2538 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2539 "src/parser.tr"
            is_async = true;
        }
#line 2540 "src/parser.tr"
        __auto_type _t1030 = Parser_peek(self);
        if (_t1030.tag == Token_KwDef) {
#line 2542 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1030;
#line 2544 "src/parser.tr"
            /* pass */
        }
#line 2545 "src/parser.tr"
        __auto_type _t1031 = Parser_peek(self);
        if (_t1031.tag == Token_LParen) {
#line 2547 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1031;
#line 2549 "src/parser.tr"
            /* pass */
        }
#line 2550 "src/parser.tr"
        List_ptr* params = Parser_parse_param_list(self);
#line 2551 "src/parser.tr"
        Parser_close_params(self);
#line 2552 "src/parser.tr"
        AstType** return_type = (AstType**)(0LL);
#line 2553 "src/parser.tr"
        AstType** clo_throws = (AstType**)(0LL);
#line 2554 "src/parser.tr"
        if (({ __auto_type _ord_t1032 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1032.tag == Token_make_KwThrows().tag)); _wr; })) {
#line 2555 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2556 "src/parser.tr"
            clo_throws = box_asttype(Parser_parse_type(self));
        }
#line 2557 "src/parser.tr"
        if (({ __auto_type _ord_t1033 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1033.tag == Token_make_Arrow().tag)); _wr; })) {
#line 2558 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2559 "src/parser.tr"
            return_type = box_asttype(Parser_parse_type(self));
        }
#line 2560 "src/parser.tr"
        if ((((unsigned long long)(clo_throws)) != ((unsigned long long)(0LL)))) {
#line 2561 "src/parser.tr"
            AstType* clo_rt = AstType_init(_tr_str_lit_len("void", 4LL));
#line 2562 "src/parser.tr"
            if ((((unsigned long long)(return_type)) != ((unsigned long long)(0LL)))) {
#line 2562 "src/parser.tr"
                clo_rt = (*return_type);
            }
#line 2563 "src/parser.tr"
            return_type = box_asttype(throws_result_type(clo_rt, clo_throws));
        }
#line 2564 "src/parser.tr"
        __auto_type _t1034 = Parser_peek(self);
        if (_t1034.tag == Token_Colon) {
#line 2566 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1034;
#line 2568 "src/parser.tr"
            /* pass */
        }
#line 2569 "src/parser.tr"
        Block* body = Parser_parse_block(self);
#line 2570 "src/parser.tr"
        Expr* _trret62 = box_expr(Expr_ctor_EClosure(params, return_type, body, is_async));
        return _trret62;
    } else if (_t984.tag == Token_KwLambda) {
#line 2574 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2575 "src/parser.tr"
        List_ptr* lparams = (void*)List_ptr_new();
#line 2576 "src/parser.tr"
        while (((({ __auto_type _ord_t1035 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1035.tag != Token_make_Colon().tag)); _wr; }) && ({ __auto_type _ord_t1036 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1036.tag != Token_make_Eof().tag)); _wr; })) && ({ __auto_type _ord_t1037 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1037.tag != Token_make_Newline().tag)); _wr; }))) {
#line 2577 "src/parser.tr"
            TrStr lpn = Parser_consume_ident(self);
#line 2578 "src/parser.tr"
            if (_tr_str_eqv((lpn), (_tr_str_lit_len("", 0LL)))) {
#line 2578 "src/parser.tr"
                _tr_str_release(lpn);
                break;
            }
#line 2579 "src/parser.tr"
            List_ptr_append(lparams, Param_init(lpn, (AstType**)(0LL)));
#line 2580 "src/parser.tr"
            if (({ __auto_type _ord_t1038 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1038.tag == Token_make_Comma().tag)); _wr; })) {
#line 2581 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
            _tr_str_release(lpn);
        }
#line 2582 "src/parser.tr"
        __auto_type _t1039 = Parser_peek(self);
        if (_t1039.tag == Token_Colon) {
#line 2584 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1039;
#line 2586 "src/parser.tr"
            Parser_emit_diag(self, _tr_str_lit_len("expected ':' after the parameters of a 'lambda'", 47LL), _tr_str_lit_len("write `lambda x, y: expr`", 25LL));
        }
#line 2587 "src/parser.tr"
        Expr* lbody_e = Parser_parse_expr(self);
#line 2588 "src/parser.tr"
        Block* lbody = Block_init();
#line 2589 "src/parser.tr"
        Block_push(lbody, box_stmt(Stmt_ctor_SReturn(lbody_e)));
#line 2590 "src/parser.tr"
        Expr* _trret63 = box_expr(Expr_ctor_EClosure(lparams, (AstType**)(0LL), lbody, false));
        return _trret63;
    } else if (_t984.tag == Token_FStrLit) {
        __auto_type raw = _t984.data.FStrLit.val;
__auto_type raw_blen = _t984.data.FStrLit.blen;
#line 2592 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2593 "src/parser.tr"
        Expr* _trret64 = Parser_parse_fstring(self, raw, raw_blen);
        return _trret64;
    } else if (1) {
        __auto_type _ = _t984;
#line 2595 "src/parser.tr"
        /* pass */
    }
#line 2596 "src/parser.tr"
    if ((!Parser_at_end(self))) {
#line 2597 "src/parser.tr"
        TrStr tok_desc = _tr_str_lit_len("token", 5LL);
#line 2598 "src/parser.tr"
        TrStr hint = _tr_str_lit_len("check for a typo, a missing ':' or unbalanced parentheses/brackets near this point.", 83LL);
#line 2599 "src/parser.tr"
        __auto_type _t1040 = Parser_peek(self);
        if (_t1040.tag == Token_Newline) {
#line 2601 "src/parser.tr"
            TrStr _strtmp_t1041 = _tr_str_lit_len("end of line", 11LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1041;
#line 2602 "src/parser.tr"
            TrStr _strtmp_t1042 = _tr_str_lit_len("an expression was expected before the end of this line - check for a missing value or trailing operator.", 104LL);
            _tr_str_release(hint);
            hint = _strtmp_t1042;
        } else if (_t1040.tag == Token_Indent) {
#line 2604 "src/parser.tr"
            TrStr _strtmp_t1043 = _tr_str_lit_len("indentation", 11LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1043;
#line 2605 "src/parser.tr"
            TrStr _strtmp_t1044 = _tr_str_lit_len("check that this line's indentation matches the surrounding block.", 65LL);
            _tr_str_release(hint);
            hint = _strtmp_t1044;
        } else if (_t1040.tag == Token_Dedent) {
#line 2607 "src/parser.tr"
            TrStr _strtmp_t1045 = _tr_str_lit_len("dedent", 6LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1045;
#line 2608 "src/parser.tr"
            TrStr _strtmp_t1046 = _tr_str_lit_len("check that this block is properly indented and closed.", 54LL);
            _tr_str_release(hint);
            hint = _strtmp_t1046;
        } else if (_t1040.tag == Token_Ident) {
            __auto_type n = _t1040.data.Ident.name;
#line 2610 "src/parser.tr"
            TrStr _strtmp_t1047 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("identifier '", 12LL)), (n))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1047;
#line 2611 "src/parser.tr"
            TrStr _strtmp_t1048 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("an operator, ':' or end of statement was expected before '", 58LL)), (n))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'.", 2LL))); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(hint);
            hint = _strtmp_t1048;
        } else if (_t1040.tag == Token_KwMut) {
            TrStr _strtmp_t1049 = _tr_str_lit_len("keyword 'mut'", 13LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1049;
        } else if (_t1040.tag == Token_KwConst) {
            TrStr _strtmp_t1050 = _tr_str_lit_len("keyword 'const'", 15LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1050;
        } else if (_t1040.tag == Token_KwPub) {
            TrStr _strtmp_t1051 = _tr_str_lit_len("keyword 'pub'", 13LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1051;
        } else if (_t1040.tag == Token_KwReturn) {
            TrStr _strtmp_t1052 = _tr_str_lit_len("keyword 'return'", 16LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1052;
        } else if (_t1040.tag == Token_KwIf) {
            TrStr _strtmp_t1053 = _tr_str_lit_len("keyword 'if'", 12LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1053;
        } else if (_t1040.tag == Token_KwWhile) {
            TrStr _strtmp_t1054 = _tr_str_lit_len("keyword 'while'", 15LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1054;
        } else if (_t1040.tag == Token_Comma) {
#line 2619 "src/parser.tr"
            TrStr _strtmp_t1055 = _tr_str_lit_len("','", 3LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1055;
#line 2620 "src/parser.tr"
            TrStr _strtmp_t1056 = _tr_str_lit_len("remove the extra ',' or add the missing item before it.", 55LL);
            _tr_str_release(hint);
            hint = _strtmp_t1056;
        } else if (_t1040.tag == Token_Colon) {
#line 2622 "src/parser.tr"
            TrStr _strtmp_t1057 = _tr_str_lit_len("':'", 3LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1057;
#line 2623 "src/parser.tr"
            TrStr _strtmp_t1058 = _tr_str_lit_len("remove the extra ':' or check the statement before it is complete.", 66LL);
            _tr_str_release(hint);
            hint = _strtmp_t1058;
        } else if (_t1040.tag == Token_RParen) {
#line 2625 "src/parser.tr"
            TrStr _strtmp_t1059 = _tr_str_lit_len("')'", 3LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1059;
#line 2626 "src/parser.tr"
            TrStr _strtmp_t1060 = _tr_str_lit_len("check for an extra ')' or a missing matching '('.", 49LL);
            _tr_str_release(hint);
            hint = _strtmp_t1060;
        } else if (_t1040.tag == Token_RBracket) {
#line 2628 "src/parser.tr"
            TrStr _strtmp_t1061 = _tr_str_lit_len("']'", 3LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1061;
#line 2629 "src/parser.tr"
            TrStr _strtmp_t1062 = _tr_str_lit_len("check for an extra ']' or a missing matching '['.", 49LL);
            _tr_str_release(hint);
            hint = _strtmp_t1062;
        } else if (_t1040.tag == Token_RBrace) {
#line 2631 "src/parser.tr"
            TrStr _strtmp_t1063 = _tr_str_lit_len("'}'", 3LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1063;
#line 2632 "src/parser.tr"
            TrStr _strtmp_t1064 = _tr_str_lit_len("check for an extra '}' or a missing matching '{'.", 49LL);
            _tr_str_release(hint);
            hint = _strtmp_t1064;
        } else if (_t1040.tag == Token_Error) {
            __auto_type em = _t1040.data.Error.msg;
#line 2637 "src/parser.tr"
            if ((!_tr_str_eqv((em), (_tr_str_lit_len("?", 1LL))))) {
#line 2637 "src/parser.tr"
                Parser_emit_diag(self, em, _tr_str_lit_len("", 0LL));
            }
#line 2638 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2639 "src/parser.tr"
            Expr* _trret65 = box_expr(Expr_make_ELitNone());
            return _trret65;
        } else if (1) {
            __auto_type _ = _t1040;
            /* pass */
        }
#line 2641 "src/parser.tr"
        if (_tr_str_eqv((tok_desc), (_tr_str_lit_len("token", 5LL)))) {
#line 2644 "src/parser.tr"
            TrStr kw = _tr_str_lit_len("", 0LL);
#line 2645 "src/parser.tr"
            long long kln = Parser_cur_line(self);
#line 2646 "src/parser.tr"
            long long kcol = Parser_cur_col(self);
#line 2647 "src/parser.tr"
            if ((((_tr_str_lenv((self->src_text)) > 0LL) && (kln > 0LL)) && (kcol > 0LL))) {
#line 2648 "src/parser.tr"
                TrStr ksrc = ({ TrStr _apt_t1065 = _tr_str_retain(self->src_text); __auto_type _wr = (_nth_source_line(_apt_t1065, kln)); _tr_str_release(_apt_t1065); _wr; });
#line 2649 "src/parser.tr"
                long long kend = (kcol - 1LL);
#line 2650 "src/parser.tr"
                while (((kend < _tr_str_lenv((ksrc))) && (((_tr_str_char_at_codev((ksrc), kend) >= 97LL) && (_tr_str_char_at_codev((ksrc), kend) <= 122LL)) || (_tr_str_char_at_codev((ksrc), kend) == 95LL)))) {
#line 2651 "src/parser.tr"
                    kend = (kend + 1LL);
                }
#line 2652 "src/parser.tr"
                if ((kend > (kcol - 1LL))) {
#line 2652 "src/parser.tr"
                    TrStr _strtmp_t1066 = _tr_str_slicev((ksrc), (kcol - 1LL), kend);
                    _tr_str_release(kw);
                    kw = _strtmp_t1066;
                }
            }
#line 2653 "src/parser.tr"
            bool kw_ok = ((_tr_str_lenv((kw)) > 1LL) && (_tr_str_lenv((kw)) < 16LL));
#line 2654 "src/parser.tr"
            long long ki = 0LL;
#line 2655 "src/parser.tr"
            while ((kw_ok && (ki < _tr_str_lenv((kw))))) {
#line 2656 "src/parser.tr"
                long long kc = _tr_str_char_at_codev((kw), ki);
#line 2657 "src/parser.tr"
                if ((!(((kc >= 97LL) && (kc <= 122LL)) || (kc == 95LL)))) {
#line 2657 "src/parser.tr"
                    kw_ok = false;
                }
#line 2658 "src/parser.tr"
                ki = (ki + 1LL);
            }
#line 2659 "src/parser.tr"
            if (kw_ok) {
#line 2660 "src/parser.tr"
                TrStr _strtmp_t1067 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("keyword '", 9LL)), (kw))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
                _tr_str_release(tok_desc);
                tok_desc = _strtmp_t1067;
#line 2661 "src/parser.tr"
                TrStr _strtmp_t1068 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (kw))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is a reserved word and cannot be used as a name or value here - rename it (for example '", 90LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (kw)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("_').", 4LL))); _tr_str_release(_tr_cl); _tr_cres; });
                _tr_str_release(hint);
                hint = _strtmp_t1068;
            }
        }
#line 2662 "src/parser.tr"
        ({ TrStr _at_t1069 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unexpected ", 11LL)), (tok_desc))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" in expression", 14LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t1069, hint); _tr_str_release(_at_t1069); });
#line 2663 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 2664 "src/parser.tr"
    return box_expr(Expr_make_ELitNone());
}

__attribute__((hot)) Expr* Parser_parse_fstring(Parser* self, TrStr raw, long long raw_blen) {
#line 2686 "src/parser.tr"
    List_ptr* fl = (void*)List_ptr_new();
#line 2687 "src/parser.tr"
    char* p = ((char*)(_tr_strz(raw)));
#line 2688 "src/parser.tr"
    long long i = 0LL;
#line 2689 "src/parser.tr"
    StringBuilder* sb = StringBuilder_init(64LL);
#line 2691 "src/parser.tr"
    while ((i < raw_blen)) {
#line 2692 "src/parser.tr"
        long long c = ((long long)((*_TR_PTR_OFF(p, i))));
#line 2693 "src/parser.tr"
        long long c_next = 0LL;
#line 2694 "src/parser.tr"
        if (((i + 1LL) < raw_blen)) {
#line 2694 "src/parser.tr"
            c_next = ((long long)((*_TR_PTR_OFF(p, (i + 1LL)))));
        }
#line 2696 "src/parser.tr"
        if ((((c == 123LL) && (c_next == 123LL)) || ((c == 125LL) && (c_next == 125LL)))) {
#line 2698 "src/parser.tr"
            StringBuilder_append_char(sb, c);
#line 2699 "src/parser.tr"
            i = (i + 2LL);
        } else if ((c == 123LL)) {
#line 2702 "src/parser.tr"
            if ((sb->buf->len > 0LL)) {
#line 2703 "src/parser.tr"
                ({ TrStr _ord_t1070 = (StringBuilder_to_owned(sb)); __auto_type _ord_t1071 = (sb->buf->len); List_ptr_append(fl, FStringPart_init_text(_ord_t1070, _ord_t1071)); _tr_str_release(_ord_t1070); });
#line 2704 "src/parser.tr"
                sb = StringBuilder_init(64LL);
            }
#line 2706 "src/parser.tr"
            i = (i + 1LL);
#line 2707 "src/parser.tr"
            StringBuilder* expr_sb = StringBuilder_init(64LL);
#line 2708 "src/parser.tr"
            long long depth = 1LL;
#line 2709 "src/parser.tr"
            while (((depth > 0LL) && (i < raw_blen))) {
#line 2710 "src/parser.tr"
                long long ec = ((long long)((*_TR_PTR_OFF(p, i))));
#line 2711 "src/parser.tr"
                if (((ec == 34LL) || (ec == 39LL))) {
#line 2714 "src/parser.tr"
                    StringBuilder_append_char(expr_sb, ec);
#line 2715 "src/parser.tr"
                    i = (i + 1LL);
#line 2716 "src/parser.tr"
                    while (((i < raw_blen) && (((long long)((*_TR_PTR_OFF(p, i)))) != ec))) {
#line 2717 "src/parser.tr"
                        long long sc = ((long long)((*_TR_PTR_OFF(p, i))));
#line 2718 "src/parser.tr"
                        StringBuilder_append_char(expr_sb, sc);
#line 2719 "src/parser.tr"
                        i = (i + 1LL);
#line 2720 "src/parser.tr"
                        if (((sc == 92LL) && (i < raw_blen))) {
#line 2721 "src/parser.tr"
                            StringBuilder_append_char(expr_sb, ((long long)((*_TR_PTR_OFF(p, i)))));
#line 2722 "src/parser.tr"
                            i = (i + 1LL);
                        }
                    }
#line 2723 "src/parser.tr"
                    if ((i < raw_blen)) {
#line 2724 "src/parser.tr"
                        StringBuilder_append_char(expr_sb, ec);
#line 2725 "src/parser.tr"
                        i = (i + 1LL);
                    }
#line 2726 "src/parser.tr"
                    continue;
                }
#line 2727 "src/parser.tr"
                if ((ec == 123LL)) {
#line 2727 "src/parser.tr"
                    depth = (depth + 1LL);
                }
#line 2728 "src/parser.tr"
                if ((ec == 125LL)) {
#line 2728 "src/parser.tr"
                    depth = (depth - 1LL);
                }
#line 2729 "src/parser.tr"
                if ((depth > 0LL)) {
#line 2729 "src/parser.tr"
                    StringBuilder_append_char(expr_sb, ec);
                }
#line 2730 "src/parser.tr"
                i = (i + 1LL);
            }
#line 2734 "src/parser.tr"
            TrStr expr_str = StringObj_as_str(StringBuilder_to_string(expr_sb));
#line 2735 "src/parser.tr"
            TrStr fmt_spec = _tr_str_lit_len("", 0LL);
#line 2736 "src/parser.tr"
            long long colon_pos = _find_fmt_colon(expr_str);
#line 2737 "src/parser.tr"
            if ((colon_pos >= 0LL)) {
#line 2738 "src/parser.tr"
                TrStr _fs = _tr_str_slicev((expr_str), (colon_pos + 1LL), _tr_str_lenv((expr_str)));
#line 2739 "src/parser.tr"
                TrStr _strtmp_t1072 = _tr_str_stripv((_fs));
                _tr_str_release(fmt_spec);
                fmt_spec = _strtmp_t1072;
#line 2740 "src/parser.tr"
                TrStr _es = _tr_str_slicev((expr_str), 0LL, colon_pos);
#line 2741 "src/parser.tr"
                TrStr _strtmp_t1073 = _tr_str_stripv((_es));
                _tr_str_release(expr_str);
                expr_str = _strtmp_t1073;
                _tr_str_release(_fs);
                _tr_str_release(_es);
            }
#line 2742 "src/parser.tr"
            Lexer* lexer = Lexer_init(expr_str);
#line 2743 "src/parser.tr"
            List_Token* _fstr_tokens = Lexer_tokenize(lexer);
#line 2744 "src/parser.tr"
            if ((_fstr_tokens->len > 0LL)) {
#line 2745 "src/parser.tr"
                Parser* parser = Parser_init(_fstr_tokens, lexer->token_lines);
#line 2746 "src/parser.tr"
                Expr* e = Parser_parse_expr(parser);
#line 2747 "src/parser.tr"
                if ((_tr_str_lenv((fmt_spec)) > 0LL)) {
#line 2748 "src/parser.tr"
                    FStringPart* fpart = FStringPart_init_expr_fmt(e, fmt_spec);
#line 2750 "src/parser.tr"
                    long long sk = 0LL;
#line 2751 "src/parser.tr"
                    while ((sk < _tr_str_lenv((fmt_spec)))) {
#line 2752 "src/parser.tr"
                        if ((_tr_str_char_at_codev((fmt_spec), sk) == 123LL)) {
#line 2753 "src/parser.tr"
                            long long se = (sk + 1LL);
#line 2754 "src/parser.tr"
                            while (((se < _tr_str_lenv((fmt_spec))) && (_tr_str_char_at_codev((fmt_spec), se) != 125LL))) {
#line 2754 "src/parser.tr"
                                se = (se + 1LL);
                            }
#line 2755 "src/parser.tr"
                            if ((se >= _tr_str_lenv((fmt_spec)))) {
#line 2755 "src/parser.tr"
                                break;
                            }
#line 2756 "src/parser.tr"
                            TrStr sub_raw = _tr_str_slicev((fmt_spec), (sk + 1LL), se);
#line 2757 "src/parser.tr"
                            TrStr sub_src = _tr_str_stripv((sub_raw));
#line 2758 "src/parser.tr"
                            Lexer* slex = Lexer_init(sub_src);
#line 2759 "src/parser.tr"
                            List_Token* stoks = Lexer_tokenize(slex);
#line 2760 "src/parser.tr"
                            if ((stoks->len > 0LL)) {
#line 2761 "src/parser.tr"
                                Parser* sparser = Parser_init(stoks, slex->token_lines);
#line 2762 "src/parser.tr"
                                ({ __auto_type _ord_t1074 = (Parser_parse_expr(sparser)); List_ptr_append(fpart->spec_args, _ord_t1074); });
                                _tr_obj_release(sparser, _trdrop_Parser);
                            }
#line 2763 "src/parser.tr"
                            sk = (se + 1LL);
                            _tr_str_release(sub_raw);
                            _tr_str_release(sub_src);
                            _tr_obj_release(slex, _trdrop_Lexer);
                        } else {
#line 2765 "src/parser.tr"
                            sk = (sk + 1LL);
                        }
                    }
#line 2766 "src/parser.tr"
                    List_ptr_append(fl, _tr_obj_retain(fpart));
                } else {
#line 2768 "src/parser.tr"
                    List_ptr_append(fl, FStringPart_init_expr(e));
                }
                _tr_obj_release(parser, _trdrop_Parser);
            }
            _tr_str_release(expr_str);
            StringBuilder__tr_fn_free(expr_sb);
            _tr_obj_release(lexer, _trdrop_Lexer);
        } else if (((c == 92LL) && ((i + 1LL) < raw_blen))) {
#line 2770 "src/parser.tr"
            long long esc = ((long long)((*_TR_PTR_OFF(p, (i + 1LL)))));
#line 2771 "src/parser.tr"
            if ((esc == 110LL)) {
#line 2771 "src/parser.tr"
                StringBuilder_append_char(sb, 10LL);
            } else if ((esc == 116LL)) {
#line 2772 "src/parser.tr"
                StringBuilder_append_char(sb, 9LL);
            } else if ((esc == 114LL)) {
#line 2773 "src/parser.tr"
                StringBuilder_append_char(sb, 13LL);
            } else if ((esc == 92LL)) {
#line 2774 "src/parser.tr"
                StringBuilder_append_char(sb, 92LL);
            } else if ((esc == 39LL)) {
#line 2775 "src/parser.tr"
                StringBuilder_append_char(sb, 39LL);
            } else if ((esc == 34LL)) {
#line 2776 "src/parser.tr"
                StringBuilder_append_char(sb, 34LL);
            } else if ((esc == 48LL)) {
#line 2777 "src/parser.tr"
                StringBuilder_append_char(sb, 0LL);
            } else if (((((esc == 120LL) || (esc == 117LL)) || (esc == 85LL)) && _fstr_hex_ok(p, (i + 2LL), raw_blen, esc))) {
#line 2780 "src/parser.tr"
                long long fnd = 2LL;
#line 2781 "src/parser.tr"
                if ((esc == 117LL)) {
#line 2781 "src/parser.tr"
                    fnd = 4LL;
                }
#line 2782 "src/parser.tr"
                if ((esc == 85LL)) {
#line 2782 "src/parser.tr"
                    fnd = 8LL;
                }
#line 2783 "src/parser.tr"
                long long fhv = 0LL;
#line 2784 "src/parser.tr"
                long long fk = 0LL;
#line 2785 "src/parser.tr"
                while ((fk < fnd)) {
#line 2786 "src/parser.tr"
                    fhv = ((fhv * 16LL) + lex_hex_val(((long long)((*_TR_PTR_OFF(p, ((i + 2LL) + fk)))))));
#line 2787 "src/parser.tr"
                    fk = (fk + 1LL);
                }
#line 2788 "src/parser.tr"
                if ((esc == 120LL)) {
#line 2788 "src/parser.tr"
                    StringBuilder_append_char(sb, fhv);
                } else {
#line 2789 "src/parser.tr"
                    lex_append_utf8(sb, fhv);
                }
#line 2790 "src/parser.tr"
                i = (i + fnd);
            } else {
#line 2794 "src/parser.tr"
                StringBuilder_append_char(sb, 92LL);
#line 2795 "src/parser.tr"
                StringBuilder_append_char(sb, esc);
            }
#line 2796 "src/parser.tr"
            i = (i + 2LL);
        } else {
#line 2798 "src/parser.tr"
            StringBuilder_append_char(sb, c);
#line 2799 "src/parser.tr"
            i = (i + 1LL);
        }
    }
#line 2801 "src/parser.tr"
    if ((sb->buf->len > 0LL)) {
#line 2802 "src/parser.tr"
        ({ TrStr _ord_t1075 = (StringBuilder_to_owned(sb)); __auto_type _ord_t1076 = (sb->buf->len); List_ptr_append(fl, FStringPart_init_text(_ord_t1075, _ord_t1076)); _tr_str_release(_ord_t1075); });
    }
#line 2804 "src/parser.tr"
    StringBuilder__tr_fn_free(sb);
    return box_expr(Expr_ctor_EFString(fl));
}

__attribute__((hot)) long long Parser_nesting_too_deep(Parser* self) {
#line 2810 "src/parser.tr"
    long long depth = 0LL;
#line 2811 "src/parser.tr"
    long long indent = 0LL;
#line 2812 "src/parser.tr"
    long long run = 0LL;
#line 2813 "src/parser.tr"
    long long lam = 0LL;
#line 2814 "src/parser.tr"
    bool prev_colon = false;
#line 2815 "src/parser.tr"
    long long i = 0LL;
#line 2816 "src/parser.tr"
    while ((i < self->tokens->len)) {
#line 2817 "src/parser.tr"
        bool is_prefix = false;
#line 2818 "src/parser.tr"
        __auto_type _t1077 = List_Token_get(self->tokens, i);
        if (_t1077.tag == Token_KwLambda) {
#line 2820 "src/parser.tr"
            if (prev_colon) {
#line 2820 "src/parser.tr"
                lam = (lam + 1LL);
            } else {
#line 2821 "src/parser.tr"
                lam = 0LL;
            }
        } else if (_t1077.tag == Token_Colon) {
            /* pass */
        } else if ((_t1077.tag == Token_Newline || _t1077.tag == Token_Comma || _t1077.tag == Token_RParen || _t1077.tag == Token_RBracket || _t1077.tag == Token_RBrace)) {
            lam = 0LL;
        } else if (1) {
            __auto_type _ = _t1077;
            /* pass */
        }
#line 2825 "src/parser.tr"
        prev_colon = ({ __auto_type _ord_t1078 = (List_Token_get(self->tokens, i)); __auto_type _wr = ((_ord_t1078.tag == Token_make_Colon().tag)); _wr; });
#line 2826 "src/parser.tr"
        __auto_type _t1079 = List_Token_get(self->tokens, i);
        if ((_t1079.tag == Token_LParen || _t1079.tag == Token_LBracket || _t1079.tag == Token_LBrace)) {
#line 2828 "src/parser.tr"
            depth = (depth + 1LL);
        } else if ((_t1079.tag == Token_RParen || _t1079.tag == Token_RBracket || _t1079.tag == Token_RBrace)) {
#line 2830 "src/parser.tr"
            if ((depth > 0LL)) {
#line 2830 "src/parser.tr"
                depth = (depth - 1LL);
            }
        } else if (_t1079.tag == Token_Indent) {
#line 2832 "src/parser.tr"
            indent = (indent + 1LL);
        } else if (_t1079.tag == Token_Dedent) {
#line 2834 "src/parser.tr"
            if ((indent > 0LL)) {
#line 2834 "src/parser.tr"
                indent = (indent - 1LL);
            }
        } else if ((_t1079.tag == Token_Minus || _t1079.tag == Token_Tilde || _t1079.tag == Token_KwNot || _t1079.tag == Token_KwAwait || _t1079.tag == Token_Bang)) {
#line 2836 "src/parser.tr"
            is_prefix = true;
        } else if (1) {
            __auto_type _ = _t1079;
#line 2838 "src/parser.tr"
            /* pass */
        }
#line 2839 "src/parser.tr"
        if (is_prefix) {
#line 2839 "src/parser.tr"
            run = (run + 1LL);
        } else {
#line 2840 "src/parser.tr"
            run = 0LL;
        }
#line 2841 "src/parser.tr"
        if (((((depth > 120LL) || (indent > 100LL)) || (run > 120LL)) || (lam > 100LL))) {
#line 2841 "src/parser.tr"
            return i;
        }
#line 2842 "src/parser.tr"
        i = (i + 1LL);
    }
#line 2843 "src/parser.tr"
    return (-1LL);
}

__attribute__((hot)) Program* Parser_parse_program(Parser* self) {
#line 2846 "src/parser.tr"
    Program* prog = Program_init();
#line 2847 "src/parser.tr"
    long long deep_at = Parser_nesting_too_deep(self);
#line 2848 "src/parser.tr"
    if ((deep_at >= 0LL)) {
#line 2849 "src/parser.tr"
        self->pos = deep_at;
#line 2850 "src/parser.tr"
        Parser_emit_diag(self, _tr_str_lit_len("this construct is nested too deeply", 35LL), _tr_str_lit_len("the compiler supports at most 120 nested brackets, 100 nested blocks or 120 chained prefix operators - split the expression or move the inner part into a helper function.", 170LL));
#line 2851 "src/parser.tr"
        self->pos = self->tokens->len;
#line 2852 "src/parser.tr"
        return prog;
    }
#line 2855 "src/parser.tr"
    long long ue_saved = self->pos;
#line 2856 "src/parser.tr"
    long long ue = 0LL;
#line 2857 "src/parser.tr"
    while ((ue < self->tokens->len)) {
#line 2858 "src/parser.tr"
        __auto_type _t1080 = List_Token_get(self->tokens, ue);
        if (_t1080.tag == Token_Error) {
            __auto_type uem = _t1080.data.Error.msg;
#line 2860 "src/parser.tr"
            if (_tr_str_eqv((uem), (_tr_str_lit_len("?", 1LL)))) {
#line 2861 "src/parser.tr"
                self->pos = ue;
#line 2862 "src/parser.tr"
                Parser_emit_diag(self, _tr_str_lit_len("[LEX-2] unexpected character in the source", 42LL), _tr_str_lit_len("remove it, or check the encoding (a stray byte from a bad copy/paste is the usual cause); only identifiers, operators and punctuation may appear outside strings and comments.", 174LL));
            }
        } else if (1) {
            __auto_type _ = _t1080;
            /* pass */
        }
#line 2864 "src/parser.tr"
        ue = (ue + 1LL);
    }
#line 2865 "src/parser.tr"
    self->pos = ue_saved;
#line 2866 "src/parser.tr"
    Parser_skip_newlines_and_indent(self);
#line 2867 "src/parser.tr"
    while ((!Parser_at_end(self))) {
#line 2872 "src/parser.tr"
        bool sk = true;
#line 2873 "src/parser.tr"
        while (sk) {
#line 2874 "src/parser.tr"
            sk = false;
#line 2875 "src/parser.tr"
            __auto_type _t1081 = Parser_peek(self);
            if ((_t1081.tag == Token_Newline || _t1081.tag == Token_Dedent)) {
#line 2877 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2878 "src/parser.tr"
                sk = true;
            } else if (_t1081.tag == Token_Indent) {
#line 2880 "src/parser.tr"
                Parser_emit_diag(self, _tr_str_lit_len("unexpected indentation", 22LL), _tr_str_lit_len("this line is indented but no block was opened above it (a statement ending in ':' and its own line) — remove the extra indentation.", 133LL));
#line 2881 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2882 "src/parser.tr"
                sk = true;
            } else if (1) {
                __auto_type _ = _t1081;
#line 2884 "src/parser.tr"
                /* pass */
            }
        }
#line 2885 "src/parser.tr"
        if ((!Parser_at_end(self))) {
#line 2886 "src/parser.tr"
            ({ __auto_type _ord_t1082 = (Parser_cur_line(self)); List_i64_append(self->decl_lines, _ord_t1082); });
#line 2887 "src/parser.tr"
            Program_push(prog, Parser_parse_decl(self));
        }
    }
#line 2888 "src/parser.tr"
    return prog;
}

__attribute__((hot)) Decl* Parser_parse_decl(Parser* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 2891 "src/parser.tr"
    List_ptr* decorators = (void*)List_ptr_new();
#line 2892 "src/parser.tr"
    while (({ __auto_type _ord_t1083 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1083.tag == Token_make_At().tag)); _wr; })) {
#line 2893 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2894 "src/parser.tr"
        TrStr name = Parser_consume_ident(self);
#line 2895 "src/parser.tr"
        Decorator* d = Decorator_init(name);
#line 2896 "src/parser.tr"
        if (({ __auto_type _ord_t1084 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1084.tag == Token_make_LParen().tag)); _wr; })) {
#line 2897 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2898 "src/parser.tr"
            { void* _cfn_t1086 = (void*)(((List_ptr*)_tr_coll_retain(Parser_parse_arg_list(self)))); void* _cfo_t1086 = (void*)(d->args); d->args = (List_ptr*)_cfn_t1086; _tr_ar_coll(_cfo_t1086, ({ static const _TrDropDesc _tdd_t1085 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1085; })); }
        }
#line 2899 "src/parser.tr"
        List_ptr_append(decorators, _tr_obj_retain(d));
#line 2900 "src/parser.tr"
        Parser_expect_newline(self);
        _tr_str_release(name);
        _tr_obj_release(d, _trdrop_Decorator);
    }
#line 2902 "src/parser.tr"
    bool is_public = false;
#line 2903 "src/parser.tr"
    bool is_export = false;
#line 2906 "src/parser.tr"
    bool _scan_mods = true;
#line 2907 "src/parser.tr"
    while (_scan_mods) {
#line 2908 "src/parser.tr"
        _scan_mods = false;
#line 2909 "src/parser.tr"
        __auto_type _t1087 = Parser_peek(self);
        if (_t1087.tag == Token_KwPub) {
#line 2911 "src/parser.tr"
            is_public = true;
#line 2912 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2913 "src/parser.tr"
            _scan_mods = true;
        } else if (_t1087.tag == Token_KwExport) {
#line 2915 "src/parser.tr"
            is_export = true;
#line 2916 "src/parser.tr"
            is_public = true;
#line 2917 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2918 "src/parser.tr"
            _scan_mods = true;
        } else if (1) {
            __auto_type _ = _t1087;
#line 2920 "src/parser.tr"
            /* pass */
        }
    }
#line 2921 "src/parser.tr"
    Parser_take_unsafe_def(self);
#line 2922 "src/parser.tr"
    __auto_type _t1088 = Parser_peek(self);
    if (_t1088.tag == Token_KwFrom) {
#line 2924 "src/parser.tr"
        Decl* _trret66 = Parser_parse_from_import(self);
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return _trret66;
    } else if (_t1088.tag == Token_KwImport) {
#line 2926 "src/parser.tr"
        Decl* _trret67 = Parser_parse_import(self);
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return _trret67;
    } else if (_t1088.tag == Token_Ident) {
        __auto_type type_kw = _t1088.data.Ident.name;
#line 2929 "src/parser.tr"
        if (_tr_str_eqv((type_kw), (_tr_str_lit_len("type", 4LL)))) {
#line 2930 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2931 "src/parser.tr"
            TrStr alias_name = Parser_consume_ident(self);
#line 2932 "src/parser.tr"
            if (({ __auto_type _ord_t1089 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1089.tag == Token_make_Eq().tag)); _wr; })) {
#line 2933 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2934 "src/parser.tr"
                AstType* target_ty = Parser_parse_type(self);
#line 2935 "src/parser.tr"
                Parser_expect_newline(self);
#line 2936 "src/parser.tr"
                Decl* _trret68 = box_decl(Decl_ctor_DTypeAlias(alias_name, box_asttype(target_ty)));
                _tr_str_release(alias_name);
                List_ptr_free_obj(decorators, _trdrop_Decorator);
                return _trret68;
            }
        }
    } else if (_t1088.tag == Token_KwDef) {
#line 2938 "src/parser.tr"
        long long _fline = Parser_cur_line(self);
#line 2939 "src/parser.tr"
        long long _fpos = (self->pos + 1LL);
#line 2940 "src/parser.tr"
        FunctionDef* f = Parser_parse_function_def(self, false);
#line 2941 "src/parser.tr"
        if (((f->body->stmts->len == 0LL) && (!_tr_str_eqv((f->name), (_tr_str_lit_len("", 0LL)))))) {
#line 2944 "src/parser.tr"
            long long _fend = self->pos;
#line 2945 "src/parser.tr"
            self->pos = _fpos;
#line 2946 "src/parser.tr"
            ({ TrStr _at_t1090 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("function '", 10LL)), (f->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' has no body", 13LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t1090, _tr_str_lit_len("add ':' and an indented body (use 'pass' for an empty one), or declare it inside an 'extern \"C\":' block if it is defined in C.", 126LL)); _tr_str_release(_at_t1090); });
#line 2947 "src/parser.tr"
            self->pos = _fend;
        }
#line 2948 "src/parser.tr"
        f->line = _fline;
#line 2949 "src/parser.tr"
        f->is_public = is_public;
#line 2950 "src/parser.tr"
        f->is_export = is_export;
#line 2951 "src/parser.tr"
        { void* _cfn_t1093 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1093 = (void*)(f->decorators); f->decorators = (List_ptr*)_cfn_t1093; _tr_ar_coll(_cfo_t1093, ({ static const _TrDropDesc _tdd_t1091 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1092 = {_TR_DK_LIST_PTR, &_tdd_t1091, 0}; &_tdd_t1092; })); }
#line 2952 "src/parser.tr"
        Decl* _trret69 = box_decl(Decl_ctor_DFunction(f));
        _tr_obj_release(f, _trdrop_FunctionDef);
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return _trret69;
    } else if (_t1088.tag == Token_KwClass) {
#line 2954 "src/parser.tr"
        long long _cline = Parser_cur_line(self);
#line 2955 "src/parser.tr"
        Decl* c_ptr = Parser_parse_class_decl(self);
#line 2956 "src/parser.tr"
        __auto_type _t1094 = (*c_ptr);
        if (_t1094.tag == Decl_DClass) {
            __auto_type c = _t1094.data.DClass.cls;
#line 2958 "src/parser.tr"
            c->line = _cline;
#line 2959 "src/parser.tr"
            c->is_public = is_public;
#line 2966 "src/parser.tr"
            bool _is_vt = false;
#line 2967 "src/parser.tr"
            long long _dvi = 0LL;
#line 2968 "src/parser.tr"
            while ((_dvi < decorators->len)) {
#line 2969 "src/parser.tr"
                TrStr _dvn = _tr_str_retain(((Decorator*)List_ptr_get(decorators, _dvi))->name);
#line 2970 "src/parser.tr"
                if ((((_tr_str_eqv((_dvn), (_tr_str_lit_len("value_type", 10LL))) || _tr_str_eqv((_dvn), (_tr_str_lit_len("packed", 6LL)))) || _tr_str_eqv((_dvn), (_tr_str_lit_len("aligned", 7LL)))) || _tr_str_eqv((_dvn), (_tr_str_lit_len("union", 5LL))))) {
#line 2970 "src/parser.tr"
                    _is_vt = true;
                }
#line 2971 "src/parser.tr"
                _dvi = (_dvi + 1LL);
                _tr_str_release(_dvn);
            }
#line 2972 "src/parser.tr"
            c->is_class = (!_is_vt);
#line 2973 "src/parser.tr"
            { void* _cfn_t1097 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1097 = (void*)(c->decorators); c->decorators = (List_ptr*)_cfn_t1097; _tr_ar_coll(_cfo_t1097, ({ static const _TrDropDesc _tdd_t1095 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1096 = {_TR_DK_LIST_PTR, &_tdd_t1095, 0}; &_tdd_t1096; })); }
#line 2974 "src/parser.tr"
            /* unsafe block */
#line 2974 "src/parser.tr"
            (*c_ptr = Decl_ctor_DClass(c));
        } else if (1) {
            __auto_type _ = _t1094;
#line 2976 "src/parser.tr"
            /* pass */
        }
#line 2977 "src/parser.tr"
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return c_ptr;
    } else if (_t1088.tag == Token_KwEnum) {
#line 2979 "src/parser.tr"
        long long _eline = Parser_cur_line(self);
#line 2980 "src/parser.tr"
        Decl* e_ptr = Parser_parse_enum_decl(self);
#line 2981 "src/parser.tr"
        __auto_type _t1098 = (*e_ptr);
        if (_t1098.tag == Decl_DEnum) {
            __auto_type e = _t1098.data.DEnum.enm;
#line 2983 "src/parser.tr"
            e->line = _eline;
#line 2984 "src/parser.tr"
            e->is_public = is_public;
#line 2985 "src/parser.tr"
            { void* _cfn_t1101 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1101 = (void*)(e->decorators); e->decorators = (List_ptr*)_cfn_t1101; _tr_ar_coll(_cfo_t1101, ({ static const _TrDropDesc _tdd_t1099 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1100 = {_TR_DK_LIST_PTR, &_tdd_t1099, 0}; &_tdd_t1100; })); }
#line 2986 "src/parser.tr"
            /* unsafe block */
#line 2986 "src/parser.tr"
            (*e_ptr = Decl_ctor_DEnum(e));
        } else if (1) {
            __auto_type _ = _t1098;
#line 2988 "src/parser.tr"
            /* pass */
        }
#line 2989 "src/parser.tr"
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return e_ptr;
    } else if (_t1088.tag == Token_KwInterface) {
#line 2991 "src/parser.tr"
        long long _iline = Parser_cur_line(self);
#line 2992 "src/parser.tr"
        Decl* i_ptr = Parser_parse_interface_decl(self);
#line 2993 "src/parser.tr"
        __auto_type _t1102 = (*i_ptr);
        if (_t1102.tag == Decl_DInterface) {
            __auto_type i = _t1102.data.DInterface.iface;
#line 2995 "src/parser.tr"
            i->line = _iline;
#line 2996 "src/parser.tr"
            i->is_public = is_public;
#line 2997 "src/parser.tr"
            { void* _cfn_t1105 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1105 = (void*)(i->decorators); i->decorators = (List_ptr*)_cfn_t1105; _tr_ar_coll(_cfo_t1105, ({ static const _TrDropDesc _tdd_t1103 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1104 = {_TR_DK_LIST_PTR, &_tdd_t1103, 0}; &_tdd_t1104; })); }
#line 2998 "src/parser.tr"
            /* unsafe block */
#line 2998 "src/parser.tr"
            (*i_ptr = Decl_ctor_DInterface(i));
        } else if (1) {
            __auto_type _ = _t1102;
#line 3000 "src/parser.tr"
            /* pass */
        }
#line 3001 "src/parser.tr"
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return i_ptr;
    } else if (_t1088.tag == Token_KwExtend) {
#line 3003 "src/parser.tr"
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return Parser_parse_extend_decl(self);
    } else if (_t1088.tag == Token_KwDecorator) {
#line 3005 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3006 "src/parser.tr"
        long long _dl = Parser_cur_line(self);
#line 3007 "src/parser.tr"
        FunctionDef* _df = Parser_parse_function_def(self, false);
#line 3008 "src/parser.tr"
        _df->line = _dl;
#line 3009 "src/parser.tr"
        _df->is_public = is_public;
#line 3010 "src/parser.tr"
        Decl* _trret70 = box_decl(Decl_ctor_DDecoratorDef(_df));
        _tr_obj_release(_df, _trdrop_FunctionDef);
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return _trret70;
    } else if (_t1088.tag == Token_KwMacro) {
#line 3015 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3016 "src/parser.tr"
        long long _ml = Parser_cur_line(self);
#line 3017 "src/parser.tr"
        FunctionDef* _mf = Parser_parse_function_def(self, false);
#line 3018 "src/parser.tr"
        _mf->line = _ml;
#line 3019 "src/parser.tr"
        _mf->is_public = is_public;
#line 3020 "src/parser.tr"
        _mf->is_macro = true;
#line 3021 "src/parser.tr"
        Decl* _trret71 = box_decl(Decl_ctor_DDecoratorDef(_mf));
        _tr_obj_release(_mf, _trdrop_FunctionDef);
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return _trret71;
    } else if (_t1088.tag == Token_KwExtern) {
#line 3023 "src/parser.tr"
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return Parser_parse_extern_decl(self);
    } else if (_t1088.tag == Token_KwAsync) {
#line 3025 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3026 "src/parser.tr"
        __auto_type _t1106 = Parser_peek(self);
        if (_t1106.tag == Token_KwDef) {
#line 3028 "src/parser.tr"
            FunctionDef* f = Parser_parse_function_def(self, false);
#line 3029 "src/parser.tr"
            f->is_async = true;
#line 3030 "src/parser.tr"
            f->is_public = is_public;
#line 3031 "src/parser.tr"
            f->is_export = is_export;
#line 3032 "src/parser.tr"
            { void* _cfn_t1109 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1109 = (void*)(f->decorators); f->decorators = (List_ptr*)_cfn_t1109; _tr_ar_coll(_cfo_t1109, ({ static const _TrDropDesc _tdd_t1107 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1108 = {_TR_DK_LIST_PTR, &_tdd_t1107, 0}; &_tdd_t1108; })); }
#line 3033 "src/parser.tr"
            Decl* _trret72 = box_decl(Decl_ctor_DFunction(f));
            _tr_obj_release(f, _trdrop_FunctionDef);
            List_ptr_free_obj(decorators, _trdrop_Decorator);
            return _trret72;
        } else if (1) {
            __auto_type _ = _t1106;
#line 3035 "src/parser.tr"
            /* pass */
        }
    } else if (1) {
        __auto_type _ = _t1088;
#line 3037 "src/parser.tr"
        /* pass */
    }
#line 3038 "src/parser.tr"
    Stmt* tl_stmt = Parser_parse_stmt(self);
#line 3039 "src/parser.tr"
    if ((is_public && (((unsigned long long)(tl_stmt)) != ((unsigned long long)(0LL))))) {
#line 3040 "src/parser.tr"
        __auto_type _t1110 = (*tl_stmt);
        if (_t1110.tag == Stmt_SLet) {
            __auto_type pg_name = _t1110.data.SLet.name;
            List_TrStr_append(self->pub_globals, pg_name);
        } else if (_t1110.tag == Stmt_SAssign) {
            __auto_type pg_t = _t1110.data.SAssign.target;
#line 3043 "src/parser.tr"
            __auto_type _t1111 = (*pg_t);
            if (_t1111.tag == Expr_EIdent) {
                __auto_type pg_n = _t1111.data.EIdent.name;
                List_TrStr_append(self->pub_globals, pg_n);
            } else if (1) {
                __auto_type _ = _t1111;
                /* pass */
            }
        } else if (1) {
            __auto_type _ = _t1110;
            /* pass */
        }
    }
#line 3047 "src/parser.tr"
    List_ptr_free_obj(decorators, _trdrop_Decorator);
    return box_decl(Decl_ctor_DTopLevelStmt(tl_stmt));
}

__attribute__((hot)) Decl* Parser_parse_from_import(Parser* self) {
#line 3060 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3061 "src/parser.tr"
    TrStr path = Parser_consume_module_ident(self);
#line 3062 "src/parser.tr"
    while (({ __auto_type _ord_t1112 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1112.tag == Token_make_Dot().tag)); _wr; })) {
#line 3063 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3064 "src/parser.tr"
        ({ TrStr _ap_t1113 = (_tr_str_lit_len(".", 1LL)); TrStr _ap_t1114 = (Parser_consume_module_ident(self)); _tr_str_append(&path, _ap_t1113); _tr_str_append(&path, _ap_t1114); _tr_str_release(_ap_t1114); });
    }
#line 3065 "src/parser.tr"
    __auto_type _t1115 = Parser_peek(self);
    if (_t1115.tag == Token_KwImport) {
#line 3067 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1115;
#line 3069 "src/parser.tr"
        /* pass */
    }
#line 3070 "src/parser.tr"
    List_ptr* il = (void*)List_ptr_new();
#line 3071 "src/parser.tr"
    bool multi = false;
#line 3072 "src/parser.tr"
    __auto_type _t1116 = Parser_peek(self);
    if ((_t1116.tag == Token_LParen || _t1116.tag == Token_LBracket)) {
#line 3074 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3075 "src/parser.tr"
        multi = true;
    } else if (1) {
        __auto_type _ = _t1116;
#line 3077 "src/parser.tr"
        /* pass */
    }
#line 3078 "src/parser.tr"
    bool going = true;
#line 3079 "src/parser.tr"
    while (going) {
#line 3082 "src/parser.tr"
        if (multi) {
#line 3083 "src/parser.tr"
            Parser_skip_newlines_and_indent(self);
        } else {
#line 3085 "src/parser.tr"
            Parser_skip_newlines(self);
        }
#line 3086 "src/parser.tr"
        __auto_type _t1117 = Parser_peek(self);
        if ((_t1117.tag == Token_RParen || _t1117.tag == Token_RBracket || _t1117.tag == Token_Eof)) {
#line 3088 "src/parser.tr"
            going = false;
        } else if ((_t1117.tag == Token_Newline || _t1117.tag == Token_Dedent)) {
#line 3090 "src/parser.tr"
            if ((!multi)) {
#line 3091 "src/parser.tr"
                going = false;
            }
        } else if (1) {
            __auto_type _ = _t1117;
#line 3093 "src/parser.tr"
            /* pass */
        }
#line 3094 "src/parser.tr"
        if (going) {
#line 3098 "src/parser.tr"
            if (({ __auto_type _ord_t1118 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1118.tag == Token_make_Star().tag)); _wr; })) {
#line 3099 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3100 "src/parser.tr"
                List_ptr_append(il, ImportItem_init(_tr_str_lit_len("*", 1LL)));
#line 3101 "src/parser.tr"
                if (({ __auto_type _ord_t1119 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1119.tag == Token_make_Comma().tag)); _wr; })) {
#line 3102 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                } else if ((!multi)) {
#line 3104 "src/parser.tr"
                    going = false;
                }
            } else {
#line 3106 "src/parser.tr"
                TrStr item_name = Parser_consume_ident(self);
#line 3107 "src/parser.tr"
                if ((!_tr_str_eqv((item_name), (_tr_str_lit_len("", 0LL))))) {
#line 3108 "src/parser.tr"
                    ImportItem* item = ImportItem_init(item_name);
#line 3110 "src/parser.tr"
                    if (({ __auto_type _ord_t1120 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1120.tag == Token_make_KwAs().tag)); _wr; })) {
#line 3111 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
#line 3112 "src/parser.tr"
                        TrStr _sfo_t1121 = item->alias;
                        item->alias = Parser_consume_ident(self);
                        _tr_str_release(_sfo_t1121);
#line 3113 "src/parser.tr"
                        if ((!_tr_str_eqv((item->alias), (_tr_str_lit_len("", 0LL))))) {
#line 3116 "src/parser.tr"
                            _tr_dict_set_str(self->import_aliases, _tr_strz(item->alias), _tr_str_box(_tr_str_retain(item->name)));
                        }
                    }
#line 3117 "src/parser.tr"
                    List_ptr_append(il, _tr_obj_retain(item));
#line 3118 "src/parser.tr"
                    if (({ __auto_type _ord_t1122 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1122.tag == Token_make_Comma().tag)); _wr; })) {
#line 3119 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    } else if ((!multi)) {
#line 3121 "src/parser.tr"
                        going = false;
                    }
                } else {
#line 3123 "src/parser.tr"
                    going = false;
                }
            }
        }
    }
#line 3125 "src/parser.tr"
    if (multi) {
#line 3126 "src/parser.tr"
        __auto_type _t1123 = Parser_peek(self);
        if ((_t1123.tag == Token_RParen || _t1123.tag == Token_RBracket)) {
#line 3128 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1123;
#line 3130 "src/parser.tr"
            /* pass */
        }
    }
#line 3131 "src/parser.tr"
    Parser_expect_newline(self);
#line 3132 "src/parser.tr"
    Decl* _trret73 = box_decl(Decl_ctor_DFromImport(path, il));
    _tr_str_release(path);
    return _trret73;
}

__attribute__((hot)) Decl* Parser_parse_import(Parser* self) {
#line 3135 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3136 "src/parser.tr"
    TrStr path = Parser_consume_module_ident(self);
#line 3137 "src/parser.tr"
    while (({ __auto_type _ord_t1124 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1124.tag == Token_make_Dot().tag)); _wr; })) {
#line 3138 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3141 "src/parser.tr"
        if (({ __auto_type _ord_t1125 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1125.tag == Token_make_Star().tag)); _wr; })) {
#line 3142 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3143 "src/parser.tr"
            Parser_expect_newline(self);
#line 3144 "src/parser.tr"
            List_ptr* ils = (void*)List_ptr_new();
#line 3145 "src/parser.tr"
            List_ptr_append(ils, ImportItem_init(_tr_str_lit_len("*", 1LL)));
#line 3146 "src/parser.tr"
            Decl* _trret74 = box_decl(Decl_ctor_DFromImport(path, ils));
            _tr_str_release(path);
            return _trret74;
        }
#line 3147 "src/parser.tr"
        ({ TrStr _ap_t1126 = (_tr_str_lit_len(".", 1LL)); TrStr _ap_t1127 = (Parser_consume_module_ident(self)); _tr_str_append(&path, _ap_t1126); _tr_str_append(&path, _ap_t1127); _tr_str_release(_ap_t1127); });
    }
#line 3148 "src/parser.tr"
    TrStr alias = _tr_str_lit_len("", 0LL);
#line 3149 "src/parser.tr"
    if (({ __auto_type _ord_t1128 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1128.tag == Token_make_KwAs().tag)); _wr; })) {
#line 3150 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3151 "src/parser.tr"
        TrStr _strtmp_t1129 = Parser_consume_ident(self);
        _tr_str_release(alias);
        alias = _strtmp_t1129;
    }
#line 3152 "src/parser.tr"
    Parser_expect_newline(self);
#line 3153 "src/parser.tr"
    Decl* _trret75 = box_decl(Decl_ctor_DImport(path, alias));
    _tr_str_release(path);
    _tr_str_release(alias);
    return _trret75;
}

__attribute__((hot)) void Parser_parse_generic_bound(Parser* self, TrStr gname, List_ptr* constraints) {
#line 3159 "src/parser.tr"
    if (({ __auto_type _ord_t1130 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1130.tag == Token_make_Colon().tag)); _wr; })) {
#line 3160 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3161 "src/parser.tr"
        GenericConstraint* gc = GenericConstraint_init(gname);
#line 3162 "src/parser.tr"
        ({ __auto_type _ord_t1131 = (box_asttype(Parser_parse_type(self))); List_ptr_append(gc->bounds, _ord_t1131); });
#line 3163 "src/parser.tr"
        while (({ __auto_type _ord_t1132 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1132.tag == Token_make_Plus().tag)); _wr; })) {
#line 3164 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3165 "src/parser.tr"
            ({ __auto_type _ord_t1133 = (box_asttype(Parser_parse_type(self))); List_ptr_append(gc->bounds, _ord_t1133); });
        }
#line 3166 "src/parser.tr"
        List_ptr_append(constraints, _tr_obj_retain(gc));
    }
}

__attribute__((hot)) FunctionDef* Parser_parse_function_def(Parser* self, bool is_method) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 3169 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3170 "src/parser.tr"
    if ((!is_method)) {
#line 3171 "src/parser.tr"
        __auto_type _t1134 = Parser_peek(self);
        if (_t1134.tag == Token_Ident) {
            __auto_type _ = _t1134.data.Ident.name;
            /* pass */
        } else if (1) {
            __auto_type _ = _t1134;
#line 3174 "src/parser.tr"
            Parser_emit_diag(self, _tr_str_lit_len("expected a function name after 'def'", 36LL), _tr_str_lit_len("write 'def name(params) -> Type:' - the name must be an identifier, not a keyword or symbol.", 92LL));
        }
    }
#line 3175 "src/parser.tr"
    TrStr name = ((is_method) ? (({
#line 3175 "src/parser.tr"
__auto_type _dores = (Parser_consume_method_ident(self));
_dores;
})) : (({
#line 3175 "src/parser.tr"
__auto_type _dores = (Parser_consume_ident(self));
_dores;
})));
#line 3176 "src/parser.tr"
    FunctionDef* f = FunctionDef_init(name);
#line 3177 "src/parser.tr"
    f->is_unsafe = self->pending_unsafe;
#line 3178 "src/parser.tr"
    self->pending_unsafe = false;
#line 3179 "src/parser.tr"
    if (({ __auto_type _ord_t1135 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1135.tag == Token_make_LBracket().tag)); _wr; })) {
#line 3180 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3181 "src/parser.tr"
        while ((((({ __auto_type _ord_t1136 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1136.tag != Token_make_RBracket().tag)); _wr; }) && ({ __auto_type _ord_t1137 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1137.tag != Token_make_Eof().tag)); _wr; })) && ({ __auto_type _ord_t1138 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1138.tag != Token_make_Newline().tag)); _wr; })) && ({ __auto_type _ord_t1139 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1139.tag != Token_make_LParen().tag)); _wr; }))) {
#line 3182 "src/parser.tr"
            TrStr _gpn = Parser_consume_ident(self);
#line 3183 "src/parser.tr"
            if (_tr_str_eqv((_gpn), (_tr_str_lit_len("", 0LL)))) {
#line 3184 "src/parser.tr"
                Parser_emit_diag(self, _tr_str_lit_len("expected a generic parameter name", 33LL), _tr_str_lit_len("write generics as 'def f[T](...)'.", 34LL));
#line 3185 "src/parser.tr"
                _tr_str_release(_gpn);
                break;
            }
#line 3186 "src/parser.tr"
            List_TrStr_append(f->generics, _gpn);
#line 3187 "src/parser.tr"
            Parser_parse_generic_bound(self, _gpn, f->constraints);
#line 3188 "src/parser.tr"
            if (({ __auto_type _ord_t1140 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1140.tag == Token_make_Comma().tag)); _wr; })) {
#line 3189 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
            _tr_str_release(_gpn);
        }
#line 3190 "src/parser.tr"
        if (({ __auto_type _ord_t1141 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1141.tag == Token_make_RBracket().tag)); _wr; })) {
#line 3191 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else {
#line 3193 "src/parser.tr"
            ({ TrStr _at_t1142 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '[' in the generic parameter list of '", 47LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t1142, _tr_str_lit_len("add the matching ']'.", 21LL)); _tr_str_release(_at_t1142); });
        }
    }
#line 3194 "src/parser.tr"
    if (({ __auto_type _ord_t1143 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1143.tag == Token_make_LParen().tag)); _wr; })) {
#line 3195 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3196 "src/parser.tr"
        { void* _cfn_t1146 = (void*)(((List_ptr*)_tr_coll_retain(Parser_parse_param_list(self)))); void* _cfo_t1146 = (void*)(f->params); f->params = (List_ptr*)_cfn_t1146; _tr_ar_coll(_cfo_t1146, ({ static const _TrDropDesc _tdd_t1144 = {_TR_DK_OBJ, 0, _trdrop_Param}; static const _TrDropDesc _tdd_t1145 = {_TR_DK_LIST_PTR, &_tdd_t1144, 0}; &_tdd_t1145; })); }
#line 3197 "src/parser.tr"
        Parser_close_params(self);
    }
#line 3198 "src/parser.tr"
    __auto_type _t1147 = Parser_peek(self);
    if (_t1147.tag == Token_KwThrows) {
#line 3200 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3201 "src/parser.tr"
        f->throws_ty = box_asttype(Parser_parse_type(self));
    } else if (1) {
        __auto_type _ = _t1147;
#line 3203 "src/parser.tr"
        /* pass */
    }
#line 3204 "src/parser.tr"
    if (({ __auto_type _ord_t1148 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1148.tag == Token_make_Arrow().tag)); _wr; })) {
#line 3205 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3206 "src/parser.tr"
        AstType* ret_t = Parser_parse_type(self);
#line 3207 "src/parser.tr"
        if (({ __auto_type _ord_t1149 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1149.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3211 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3212 "src/parser.tr"
            ret_t->from_param = Parser_consume_ident(self);
#line 3213 "src/parser.tr"
            ({ TrStr _apt_t1150 = _tr_str_retain(ret_t->from_param); List_TrStr_append(ret_t->from_regions, _apt_t1150); _tr_str_release(_apt_t1150); });
#line 3214 "src/parser.tr"
            while (({ __auto_type _ord_t1151 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1151.tag == Token_make_Comma().tag)); _wr; })) {
#line 3215 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3216 "src/parser.tr"
                TrStr rgn2 = Parser_consume_ident(self);
#line 3217 "src/parser.tr"
                ret_t->from_param = ({ TrStr _tr_cl = (_tr_strx_concatv((ret_t->from_param), (_tr_str_lit_len(",", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (rgn2)); _tr_str_release(_tr_cl); _tr_cres; });
#line 3218 "src/parser.tr"
                List_TrStr_append(ret_t->from_regions, rgn2);
                _tr_str_release(rgn2);
            }
        }
#line 3219 "src/parser.tr"
        f->ret_ty = box_asttype(ret_t);
    }
#line 3227 "src/parser.tr"
    bool w_is = false;
#line 3228 "src/parser.tr"
    __auto_type _t1152 = Parser_peek(self);
    if (_t1152.tag == Token_Ident) {
        __auto_type wkw0 = _t1152.data.Ident.name;
#line 3230 "src/parser.tr"
        if (_tr_str_eqv((wkw0), (_tr_str_lit_len("where", 5LL)))) {
#line 3230 "src/parser.tr"
            w_is = true;
        }
    } else if (1) {
        __auto_type _ = _t1152;
        /* pass */
    }
#line 3232 "src/parser.tr"
    if (((!w_is) && ({ __auto_type _ord_t1153 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1153.tag == Token_make_Newline().tag)); _wr; }))) {
#line 3236 "src/parser.tr"
        long long scan = self->pos;
#line 3237 "src/parser.tr"
        bool scanning = true;
#line 3238 "src/parser.tr"
        while (scanning) {
#line 3239 "src/parser.tr"
            __auto_type _t1154 = List_Token_get(self->tokens, scan);
            if ((_t1154.tag == Token_Newline || _t1154.tag == Token_Indent)) {
#line 3241 "src/parser.tr"
                scan = (scan + 1LL);
            } else if (1) {
                __auto_type _ = _t1154;
#line 3243 "src/parser.tr"
                scanning = false;
            }
        }
#line 3244 "src/parser.tr"
        __auto_type _t1155 = List_Token_get(self->tokens, scan);
        if (_t1155.tag == Token_Ident) {
            __auto_type wkw1 = _t1155.data.Ident.name;
#line 3246 "src/parser.tr"
            if (_tr_str_eqv((wkw1), (_tr_str_lit_len("where", 5LL)))) {
#line 3247 "src/parser.tr"
                w_is = true;
#line 3248 "src/parser.tr"
                self->pos = scan;
            }
        } else if (1) {
            __auto_type _ = _t1155;
            /* pass */
        }
    }
#line 3250 "src/parser.tr"
    if (w_is) {
#line 3251 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3252 "src/parser.tr"
        bool w_paren = false;
#line 3253 "src/parser.tr"
        if (({ __auto_type _ord_t1156 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1156.tag == Token_make_LParen().tag)); _wr; })) {
#line 3254 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3255 "src/parser.tr"
            w_paren = true;
#line 3256 "src/parser.tr"
            Parser_skip_newlines_and_indent(self);
        }
#line 3257 "src/parser.tr"
        bool w_more = true;
#line 3258 "src/parser.tr"
        while (w_more) {
#line 3259 "src/parser.tr"
            if (w_paren) {
#line 3259 "src/parser.tr"
                Parser_skip_newlines_and_indent(self);
            }
#line 3260 "src/parser.tr"
            if ((w_paren && ({ __auto_type _ord_t1157 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1157.tag == Token_make_RParen().tag)); _wr; }))) {
#line 3261 "src/parser.tr"
                w_more = false;
            } else {
#line 3263 "src/parser.tr"
                TrStr w_a = Parser_consume_ident(self);
#line 3264 "src/parser.tr"
                TrStr w_kw = Parser_consume_ident(self);
#line 3265 "src/parser.tr"
                TrStr w_b = Parser_consume_ident(self);
#line 3266 "src/parser.tr"
                List_TrStr_append(f->outlives_a, w_a);
#line 3267 "src/parser.tr"
                List_TrStr_append(f->outlives_b, w_b);
#line 3268 "src/parser.tr"
                if (w_paren) {
#line 3268 "src/parser.tr"
                    Parser_skip_newlines_and_indent(self);
                }
#line 3269 "src/parser.tr"
                if ((w_paren && ({ __auto_type _ord_t1158 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1158.tag == Token_make_Comma().tag)); _wr; }))) {
#line 3270 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                } else {
#line 3272 "src/parser.tr"
                    w_more = false;
                }
            }
        }
#line 3273 "src/parser.tr"
        if (w_paren) {
#line 3274 "src/parser.tr"
            Parser_skip_newlines_and_indent(self);
#line 3275 "src/parser.tr"
            if (({ __auto_type _ord_t1159 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1159.tag == Token_make_RParen().tag)); _wr; })) {
#line 3276 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
        }
    }
#line 3277 "src/parser.tr"
    if (({ __auto_type _ord_t1160 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1160.tag == Token_make_Colon().tag)); _wr; })) {
#line 3278 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3279 "src/parser.tr"
        f->body = Parser_parse_block(self);
    } else {
#line 3281 "src/parser.tr"
        if (((({ __auto_type _ord_t1161 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1161.tag == Token_make_Newline().tag)); _wr; }) && ((self->pos + 1LL) < self->tokens->len)) && ({ __auto_type _ord_t1162 = (List_Token_get(self->tokens, (self->pos + 1LL))); __auto_type _wr = ((_ord_t1162.tag == Token_make_Indent().tag)); _wr; }))) {
#line 3282 "src/parser.tr"
            ({ TrStr _at_t1163 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("add ':' after the parameter list / return type, e.g. `def ", 58LL)), (f->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("(...) -> int:`.", 15LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_prev(self, _tr_str_lit_len("missing ':' at the end of this function header", 46LL), _at_t1163); _tr_str_release(_at_t1163); });
        }
#line 3283 "src/parser.tr"
        Parser_expect_newline(self);
#line 3284 "src/parser.tr"
        f->body = Block_init();
    }
#line 3285 "src/parser.tr"
    _tr_str_release(name);
    return f;
}

__attribute__((hot)) Decl* Parser_parse_class_decl(Parser* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 3288 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3289 "src/parser.tr"
    TrStr name = Parser_consume_ident(self);
#line 3290 "src/parser.tr"
    if (_tr_str_eqv((name), (_tr_str_lit_len("", 0LL)))) {
#line 3290 "src/parser.tr"
        Parser_emit_diag(self, _tr_str_lit_len("expected a class name after 'class'", 35LL), _tr_str_lit_len("write 'class Name:'.", 20LL));
    }
#line 3291 "src/parser.tr"
    ClassDef* c = ClassDef_init(name);
#line 3292 "src/parser.tr"
    if (({ __auto_type _ord_t1164 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1164.tag == Token_make_LBracket().tag)); _wr; })) {
#line 3293 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3294 "src/parser.tr"
        while ((((({ __auto_type _ord_t1165 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1165.tag != Token_make_RBracket().tag)); _wr; }) && ({ __auto_type _ord_t1166 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1166.tag != Token_make_Eof().tag)); _wr; })) && ({ __auto_type _ord_t1167 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1167.tag != Token_make_Newline().tag)); _wr; })) && ({ __auto_type _ord_t1168 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1168.tag != Token_make_Colon().tag)); _wr; }))) {
#line 3295 "src/parser.tr"
            TrStr _cgpn = Parser_consume_ident(self);
#line 3296 "src/parser.tr"
            if (_tr_str_eqv((_cgpn), (_tr_str_lit_len("", 0LL)))) {
#line 3297 "src/parser.tr"
                Parser_emit_diag(self, _tr_str_lit_len("expected a generic parameter name", 33LL), _tr_str_lit_len("write generics as 'class Box[T]:'.", 34LL));
#line 3298 "src/parser.tr"
                _tr_str_release(_cgpn);
                break;
            }
#line 3299 "src/parser.tr"
            List_TrStr_append(c->generics, _cgpn);
#line 3300 "src/parser.tr"
            Parser_parse_generic_bound(self, _cgpn, c->constraints);
#line 3301 "src/parser.tr"
            if (({ __auto_type _ord_t1169 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1169.tag == Token_make_Comma().tag)); _wr; })) {
#line 3302 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
            _tr_str_release(_cgpn);
        }
#line 3303 "src/parser.tr"
        if (({ __auto_type _ord_t1170 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1170.tag == Token_make_RBracket().tag)); _wr; })) {
#line 3304 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else {
#line 3306 "src/parser.tr"
            ({ TrStr _at_t1171 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '[' in the generic parameter list of class '", 53LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t1171, _tr_str_lit_len("add the matching ']'.", 21LL)); _tr_str_release(_at_t1171); });
        }
    }
#line 3310 "src/parser.tr"
    if (({ __auto_type _ord_t1172 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1172.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3311 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3312 "src/parser.tr"
        ({ TrStr _ord_t1173 = (Parser_consume_ident(self)); List_TrStr_append(c->region_params, _ord_t1173); _tr_str_release(_ord_t1173); });
#line 3313 "src/parser.tr"
        while (({ __auto_type _ord_t1174 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1174.tag == Token_make_Comma().tag)); _wr; })) {
#line 3314 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3315 "src/parser.tr"
            ({ TrStr _ord_t1175 = (Parser_consume_ident(self)); List_TrStr_append(c->region_params, _ord_t1175); _tr_str_release(_ord_t1175); });
        }
    }
#line 3317 "src/parser.tr"
    if (({ __auto_type _ord_t1176 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1176.tag == Token_make_LParen().tag)); _wr; })) {
#line 3318 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3319 "src/parser.tr"
        ({ TrStr _ord_t1177 = (Parser_consume_ident(self)); List_TrStr_append(c->base_classes, _ord_t1177); _tr_str_release(_ord_t1177); });
#line 3320 "src/parser.tr"
        while (({ __auto_type _ord_t1178 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1178.tag == Token_make_Comma().tag)); _wr; })) {
#line 3321 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3322 "src/parser.tr"
            ({ TrStr _ord_t1179 = (Parser_consume_ident(self)); List_TrStr_append(c->base_classes, _ord_t1179); _tr_str_release(_ord_t1179); });
        }
#line 3323 "src/parser.tr"
        if (({ __auto_type _ord_t1180 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1180.tag == Token_make_RParen().tag)); _wr; })) {
#line 3324 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
    }
#line 3325 "src/parser.tr"
    if (({ __auto_type _ord_t1181 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1181.tag == Token_make_KwExtends().tag)); _wr; })) {
#line 3326 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3327 "src/parser.tr"
        ({ TrStr _ord_t1182 = (Parser_consume_ident(self)); List_TrStr_append(c->base_classes, _ord_t1182); _tr_str_release(_ord_t1182); });
#line 3328 "src/parser.tr"
        while (({ __auto_type _ord_t1183 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1183.tag == Token_make_Comma().tag)); _wr; })) {
#line 3329 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3330 "src/parser.tr"
            ({ TrStr _ord_t1184 = (Parser_consume_ident(self)); List_TrStr_append(c->base_classes, _ord_t1184); _tr_str_release(_ord_t1184); });
        }
    }
#line 3331 "src/parser.tr"
    if (({ __auto_type _ord_t1185 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1185.tag == Token_make_KwImplements().tag)); _wr; })) {
#line 3332 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3333 "src/parser.tr"
        while (true) {
#line 3334 "src/parser.tr"
            TrStr _im_name = Parser_consume_ident(self);
#line 3335 "src/parser.tr"
            List_TrStr_append(c->iface_names, _im_name);
#line 3336 "src/parser.tr"
            AstType* _im_ty = AstType_init(_im_name);
#line 3337 "src/parser.tr"
            if (({ __auto_type _ord_t1186 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1186.tag == Token_make_LBracket().tag)); _wr; })) {
#line 3338 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3339 "src/parser.tr"
                while ((({ __auto_type _ord_t1187 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1187.tag != Token_make_RBracket().tag)); _wr; }) && ({ __auto_type _ord_t1188 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1188.tag != Token_make_Eof().tag)); _wr; }))) {
#line 3340 "src/parser.tr"
                    ({ __auto_type _ord_t1189 = (box_asttype(Parser_parse_type(self))); List_ptr_append(_im_ty->args, _ord_t1189); });
#line 3341 "src/parser.tr"
                    if (({ __auto_type _ord_t1190 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1190.tag == Token_make_Comma().tag)); _wr; })) {
#line 3341 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    }
                }
#line 3342 "src/parser.tr"
                if (({ __auto_type _ord_t1191 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1191.tag == Token_make_RBracket().tag)); _wr; })) {
#line 3342 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                }
            }
#line 3343 "src/parser.tr"
            ({ __auto_type _ord_t1192 = (box_asttype(_im_ty)); List_ptr_append(c->iface_targs, _ord_t1192); });
#line 3344 "src/parser.tr"
            if (({ __auto_type _ord_t1193 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1193.tag == Token_make_Comma().tag)); _wr; })) {
#line 3345 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else {
#line 3346 "src/parser.tr"
                _tr_str_release(_im_name);
                break;
            }
            _tr_str_release(_im_name);
        }
    }
#line 3351 "src/parser.tr"
    bool inline_body = false;
#line 3352 "src/parser.tr"
    if (({ __auto_type _ord_t1194 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1194.tag == Token_make_Colon().tag)); _wr; })) {
#line 3353 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3354 "src/parser.tr"
        __auto_type _t1195 = Parser_peek(self);
        if ((_t1195.tag == Token_Newline || _t1195.tag == Token_Eof)) {
#line 3356 "src/parser.tr"
            /* pass */
        } else if (1) {
            __auto_type _ = _t1195;
#line 3358 "src/parser.tr"
            inline_body = true;
        }
    } else {
#line 3360 "src/parser.tr"
        ({ TrStr _at_t1196 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("expected ':' after the header of class '", 40LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t1196, _tr_str_lit_len("a class header is 'class Name[T]:' (optionally followed by '(Base)'), with the members indented on the following lines.", 119LL)); _tr_str_release(_at_t1196); });
#line 3361 "src/parser.tr"
        while (true) {
#line 3362 "src/parser.tr"
            __auto_type _t1197 = Parser_peek(self);
            if ((_t1197.tag == Token_Newline || _t1197.tag == Token_Eof || _t1197.tag == Token_Colon)) {
                break;
            } else if (1) {
                __auto_type _ = _t1197;
                self->pos = (self->pos + 1LL);
            }
        }
    }
#line 3365 "src/parser.tr"
    if (inline_body) {
#line 3366 "src/parser.tr"
        bool inl = true;
#line 3367 "src/parser.tr"
        while (inl) {
#line 3368 "src/parser.tr"
            bool in_pub = false;
#line 3369 "src/parser.tr"
            __auto_type _t1198 = Parser_peek(self);
            if (_t1198.tag == Token_KwPub) {
#line 3371 "src/parser.tr"
                in_pub = true;
#line 3372 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t1198;
#line 3374 "src/parser.tr"
                /* pass */
            }
#line 3375 "src/parser.tr"
            __auto_type _t1199 = Parser_peek(self);
            if (_t1199.tag == Token_KwPass) {
#line 3377 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (_t1199.tag == Token_KwDef) {
#line 3379 "src/parser.tr"
                long long _iml = Parser_cur_line(self);
#line 3380 "src/parser.tr"
                FunctionDef* im = Parser_parse_function_def(self, true);
#line 3381 "src/parser.tr"
                im->line = _iml;
#line 3382 "src/parser.tr"
                im->is_public = in_pub;
#line 3383 "src/parser.tr"
                List_ptr_append(c->methods, _tr_obj_retain(im));
                _tr_obj_release(im, _trdrop_FunctionDef);
            } else if (_t1199.tag == Token_Ident) {
                __auto_type ifn = _t1199.data.Ident.name;
#line 3385 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3386 "src/parser.tr"
                AstType** ity = (AstType**)(0LL);
#line 3387 "src/parser.tr"
                if (({ __auto_type _ord_t1200 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1200.tag == Token_make_Colon().tag)); _wr; })) {
#line 3388 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 3389 "src/parser.tr"
                    ity = box_asttype(Parser_parse_type(self));
                }
#line 3390 "src/parser.tr"
                FieldDef* ifd = FieldDef_init(ifn, ity);
#line 3391 "src/parser.tr"
                ifd->is_public = in_pub;
#line 3392 "src/parser.tr"
                List_ptr_append(c->fields, _tr_obj_retain(ifd));
                _tr_obj_release(ifd, _trdrop_FieldDef);
            } else if (1) {
                __auto_type _ = _t1199;
#line 3394 "src/parser.tr"
                inl = false;
            }
#line 3395 "src/parser.tr"
            __auto_type _t1201 = Parser_peek(self);
            if (_t1201.tag == Token_Semicolon) {
#line 3397 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t1201;
#line 3399 "src/parser.tr"
                inl = false;
            }
        }
#line 3400 "src/parser.tr"
        if (({ __auto_type _ord_t1202 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1202.tag == Token_make_Newline().tag)); _wr; })) {
#line 3401 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 3402 "src/parser.tr"
        Decl* _trret76 = box_decl(Decl_ctor_DClass(c));
        _tr_str_release(name);
        _tr_obj_release(c, _trdrop_ClassDef);
        return _trret76;
    }
#line 3403 "src/parser.tr"
    Parser_skip_newlines(self);
#line 3404 "src/parser.tr"
    __auto_type _t1203 = Parser_peek(self);
    if (_t1203.tag == Token_Indent) {
#line 3406 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1203;
#line 3408 "src/parser.tr"
        /* pass */
    }
#line 3409 "src/parser.tr"
    bool going = true;
#line 3410 "src/parser.tr"
    while (going) {
#line 3411 "src/parser.tr"
        Parser_skip_newlines(self);
#line 3414 "src/parser.tr"
        if (_tr_str_eqv((c->docstring), (_tr_str_lit_len("", 0LL)))) {
#line 3415 "src/parser.tr"
            __auto_type _t1204 = Parser_peek(self);
            if (_t1204.tag == Token_TripleStrLit) {
                __auto_type _ds = _t1204.data.TripleStrLit.val;
#line 3417 "src/parser.tr"
                TrStr _sfo_t1205 = c->docstring;
                c->docstring = _tr_str_retain(_ds);
                _tr_str_release(_sfo_t1205);
#line 3418 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3419 "src/parser.tr"
                Parser_skip_newlines(self);
            } else if (1) {
                __auto_type _ = _t1204;
#line 3421 "src/parser.tr"
                /* pass */
            }
        }
#line 3422 "src/parser.tr"
        List_ptr* decorators = (void*)List_ptr_new();
#line 3423 "src/parser.tr"
        while (({ __auto_type _ord_t1206 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1206.tag == Token_make_At().tag)); _wr; })) {
#line 3424 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3425 "src/parser.tr"
            TrStr dname = Parser_consume_ident(self);
#line 3426 "src/parser.tr"
            Decorator* d = Decorator_init(dname);
#line 3427 "src/parser.tr"
            if (({ __auto_type _ord_t1207 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1207.tag == Token_make_LParen().tag)); _wr; })) {
#line 3428 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3429 "src/parser.tr"
                { void* _cfn_t1209 = (void*)(((List_ptr*)_tr_coll_retain(Parser_parse_arg_list(self)))); void* _cfo_t1209 = (void*)(d->args); d->args = (List_ptr*)_cfn_t1209; _tr_ar_coll(_cfo_t1209, ({ static const _TrDropDesc _tdd_t1208 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1208; })); }
            }
#line 3430 "src/parser.tr"
            List_ptr_append(decorators, _tr_obj_retain(d));
#line 3431 "src/parser.tr"
            Parser_expect_newline(self);
            _tr_str_release(dname);
            _tr_obj_release(d, _trdrop_Decorator);
        }
#line 3433 "src/parser.tr"
        bool is_p = false;
#line 3434 "src/parser.tr"
        __auto_type _t1210 = Parser_peek(self);
        if (_t1210.tag == Token_KwPub) {
#line 3436 "src/parser.tr"
            is_p = true;
#line 3437 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1210;
#line 3439 "src/parser.tr"
            /* pass */
        }
#line 3440 "src/parser.tr"
        Parser_take_unsafe_def(self);
#line 3441 "src/parser.tr"
        __auto_type _t1211 = Parser_peek(self);
        if ((_t1211.tag == Token_Dedent || _t1211.tag == Token_Eof)) {
#line 3443 "src/parser.tr"
            going = false;
        } else if (_t1211.tag == Token_KwDef) {
#line 3445 "src/parser.tr"
            long long _mline = Parser_cur_line(self);
#line 3446 "src/parser.tr"
            FunctionDef* m = Parser_parse_function_def(self, true);
#line 3447 "src/parser.tr"
            m->line = _mline;
#line 3448 "src/parser.tr"
            m->is_public = is_p;
#line 3449 "src/parser.tr"
            { void* _cfn_t1214 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1214 = (void*)(m->decorators); m->decorators = (List_ptr*)_cfn_t1214; _tr_ar_coll(_cfo_t1214, ({ static const _TrDropDesc _tdd_t1212 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1213 = {_TR_DK_LIST_PTR, &_tdd_t1212, 0}; &_tdd_t1213; })); }
#line 3450 "src/parser.tr"
            List_ptr_append(c->methods, _tr_obj_retain(m));
            _tr_obj_release(m, _trdrop_FunctionDef);
        } else if (_t1211.tag == Token_KwAsync) {
#line 3452 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3453 "src/parser.tr"
            __auto_type _t1215 = Parser_peek(self);
            if (_t1215.tag == Token_KwDef) {
#line 3455 "src/parser.tr"
                long long _mline = Parser_cur_line(self);
#line 3456 "src/parser.tr"
                FunctionDef* m = Parser_parse_function_def(self, true);
#line 3457 "src/parser.tr"
                m->line = _mline;
#line 3458 "src/parser.tr"
                m->is_async = true;
#line 3459 "src/parser.tr"
                m->is_public = is_p;
#line 3460 "src/parser.tr"
                { void* _cfn_t1218 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1218 = (void*)(m->decorators); m->decorators = (List_ptr*)_cfn_t1218; _tr_ar_coll(_cfo_t1218, ({ static const _TrDropDesc _tdd_t1216 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1217 = {_TR_DK_LIST_PTR, &_tdd_t1216, 0}; &_tdd_t1217; })); }
#line 3461 "src/parser.tr"
                List_ptr_append(c->methods, _tr_obj_retain(m));
                _tr_obj_release(m, _trdrop_FunctionDef);
            } else if (1) {
                __auto_type _ = _t1215;
#line 3463 "src/parser.tr"
                /* pass */
            }
        } else if (_t1211.tag == Token_Ident) {
            __auto_type fname = _t1211.data.Ident.name;
#line 3465 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3466 "src/parser.tr"
            AstType** ty_ptr = (AstType**)(0LL);
#line 3467 "src/parser.tr"
            if (({ __auto_type _ord_t1219 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1219.tag == Token_make_Colon().tag)); _wr; })) {
#line 3468 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3469 "src/parser.tr"
                AstType* fty = Parser_parse_type(self);
#line 3474 "src/parser.tr"
                if (({ __auto_type _ord_t1220 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1220.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3475 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 3476 "src/parser.tr"
                    fty->from_param = Parser_consume_ident(self);
#line 3477 "src/parser.tr"
                    ({ TrStr _apt_t1221 = _tr_str_retain(fty->from_param); List_TrStr_append(fty->from_regions, _apt_t1221); _tr_str_release(_apt_t1221); });
#line 3478 "src/parser.tr"
                    while (({ __auto_type _ord_t1222 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1222.tag == Token_make_Comma().tag)); _wr; })) {
#line 3479 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
#line 3480 "src/parser.tr"
                        TrStr frgn2 = Parser_consume_ident(self);
#line 3481 "src/parser.tr"
                        fty->from_param = ({ TrStr _tr_cl = (_tr_strx_concatv((fty->from_param), (_tr_str_lit_len(",", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (frgn2)); _tr_str_release(_tr_cl); _tr_cres; });
#line 3482 "src/parser.tr"
                        List_TrStr_append(fty->from_regions, frgn2);
                        _tr_str_release(frgn2);
                    }
                }
#line 3483 "src/parser.tr"
                ty_ptr = box_asttype(fty);
            }
#line 3484 "src/parser.tr"
            FieldDef* fld = FieldDef_init(fname, ty_ptr);
#line 3485 "src/parser.tr"
            fld->is_public = is_p;
#line 3486 "src/parser.tr"
            List_ptr_append(c->fields, _tr_obj_retain(fld));
#line 3487 "src/parser.tr"
            Parser_expect_newline(self);
            _tr_obj_release(fld, _trdrop_FieldDef);
        } else if (_t1211.tag == Token_KwPass) {
#line 3489 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3490 "src/parser.tr"
            Parser_expect_newline(self);
        } else if (1) {
            __auto_type _ = _t1211;
#line 3492 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
        List_ptr_free_obj(decorators, _trdrop_Decorator);
    }
#line 3493 "src/parser.tr"
    if (({ __auto_type _ord_t1223 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1223.tag == Token_make_Dedent().tag)); _wr; })) {
#line 3494 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 3495 "src/parser.tr"
    Decl* _trret77 = box_decl(Decl_ctor_DClass(c));
    _tr_str_release(name);
    _tr_obj_release(c, _trdrop_ClassDef);
    return _trret77;
}

__attribute__((hot)) Decl* Parser_parse_enum_decl(Parser* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 3498 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3499 "src/parser.tr"
    TrStr name = Parser_consume_ident(self);
#line 3500 "src/parser.tr"
    EnumDef* e = EnumDef_init(name);
#line 3504 "src/parser.tr"
    if (({ __auto_type _ord_t1224 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1224.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3505 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3506 "src/parser.tr"
        ({ TrStr _ord_t1225 = (Parser_consume_ident(self)); List_TrStr_append(e->region_params, _ord_t1225); _tr_str_release(_ord_t1225); });
#line 3507 "src/parser.tr"
        while (({ __auto_type _ord_t1226 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1226.tag == Token_make_Comma().tag)); _wr; })) {
#line 3508 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3509 "src/parser.tr"
            ({ TrStr _ord_t1227 = (Parser_consume_ident(self)); List_TrStr_append(e->region_params, _ord_t1227); _tr_str_release(_ord_t1227); });
        }
    }
#line 3510 "src/parser.tr"
    if (({ __auto_type _ord_t1228 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1228.tag == Token_make_KwImplements().tag)); _wr; })) {
#line 3511 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3512 "src/parser.tr"
        while (true) {
#line 3513 "src/parser.tr"
            ({ TrStr _ord_t1229 = (Parser_consume_ident(self)); List_TrStr_append(e->iface_names, _ord_t1229); _tr_str_release(_ord_t1229); });
#line 3514 "src/parser.tr"
            if (({ __auto_type _ord_t1230 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1230.tag == Token_make_Comma().tag)); _wr; })) {
#line 3515 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else {
#line 3516 "src/parser.tr"
                break;
            }
        }
    }
#line 3520 "src/parser.tr"
    bool e_inline = false;
#line 3521 "src/parser.tr"
    if (({ __auto_type _ord_t1231 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1231.tag == Token_make_Colon().tag)); _wr; })) {
#line 3522 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3523 "src/parser.tr"
        __auto_type _t1232 = Parser_peek(self);
        if ((_t1232.tag == Token_Newline || _t1232.tag == Token_Eof)) {
#line 3525 "src/parser.tr"
            /* pass */
        } else if (1) {
            __auto_type _ = _t1232;
#line 3527 "src/parser.tr"
            e_inline = true;
        }
    }
#line 3528 "src/parser.tr"
    if (e_inline) {
#line 3529 "src/parser.tr"
        bool einl = true;
#line 3530 "src/parser.tr"
        while (einl) {
#line 3531 "src/parser.tr"
            __auto_type _t1233 = Parser_peek(self);
            if (_t1233.tag == Token_KwPass) {
#line 3533 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (_t1233.tag == Token_Ident) {
                __auto_type evn = _t1233.data.Ident.name;
#line 3535 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3536 "src/parser.tr"
                VariantDef* evd = VariantDef_init(evn);
#line 3537 "src/parser.tr"
                if (({ __auto_type _ord_t1234 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1234.tag == Token_make_LParen().tag)); _wr; })) {
#line 3538 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 3539 "src/parser.tr"
                    { void* _cfn_t1237 = (void*)(((List_ptr*)_tr_coll_retain(Parser_parse_param_list(self)))); void* _cfo_t1237 = (void*)(evd->fields); evd->fields = (List_ptr*)_cfn_t1237; _tr_ar_coll(_cfo_t1237, ({ static const _TrDropDesc _tdd_t1235 = {_TR_DK_OBJ, 0, _trdrop_Param}; static const _TrDropDesc _tdd_t1236 = {_TR_DK_LIST_PTR, &_tdd_t1235, 0}; &_tdd_t1236; })); }
#line 3540 "src/parser.tr"
                    Parser_close_params(self);
                }
#line 3541 "src/parser.tr"
                List_ptr_append(e->variants, _tr_obj_retain(evd));
                _tr_obj_release(evd, _trdrop_VariantDef);
            } else if (1) {
                __auto_type _ = _t1233;
#line 3543 "src/parser.tr"
                einl = false;
            }
#line 3544 "src/parser.tr"
            __auto_type _t1238 = Parser_peek(self);
            if ((_t1238.tag == Token_Comma || _t1238.tag == Token_Semicolon)) {
#line 3546 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t1238;
#line 3548 "src/parser.tr"
                einl = false;
            }
        }
#line 3549 "src/parser.tr"
        if (({ __auto_type _ord_t1239 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1239.tag == Token_make_Newline().tag)); _wr; })) {
#line 3550 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 3551 "src/parser.tr"
        Decl* _trret78 = box_decl(Decl_ctor_DEnum(e));
        _tr_str_release(name);
        _tr_obj_release(e, _trdrop_EnumDef);
        return _trret78;
    }
#line 3552 "src/parser.tr"
    Parser_skip_newlines(self);
#line 3553 "src/parser.tr"
    __auto_type _t1240 = Parser_peek(self);
    if (_t1240.tag == Token_Indent) {
#line 3555 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1240;
#line 3557 "src/parser.tr"
        /* pass */
    }
#line 3558 "src/parser.tr"
    bool going = true;
#line 3559 "src/parser.tr"
    while (going) {
#line 3560 "src/parser.tr"
        Parser_skip_newlines(self);
#line 3561 "src/parser.tr"
        List_ptr* decorators = (void*)List_ptr_new();
#line 3562 "src/parser.tr"
        while (({ __auto_type _ord_t1241 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1241.tag == Token_make_At().tag)); _wr; })) {
#line 3563 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3564 "src/parser.tr"
            TrStr dname = Parser_consume_ident(self);
#line 3565 "src/parser.tr"
            Decorator* d = Decorator_init(dname);
#line 3566 "src/parser.tr"
            if (({ __auto_type _ord_t1242 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1242.tag == Token_make_LParen().tag)); _wr; })) {
#line 3567 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3568 "src/parser.tr"
                { void* _cfn_t1244 = (void*)(((List_ptr*)_tr_coll_retain(Parser_parse_arg_list(self)))); void* _cfo_t1244 = (void*)(d->args); d->args = (List_ptr*)_cfn_t1244; _tr_ar_coll(_cfo_t1244, ({ static const _TrDropDesc _tdd_t1243 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1243; })); }
            }
#line 3569 "src/parser.tr"
            List_ptr_append(decorators, _tr_obj_retain(d));
#line 3570 "src/parser.tr"
            Parser_expect_newline(self);
            _tr_str_release(dname);
            _tr_obj_release(d, _trdrop_Decorator);
        }
#line 3572 "src/parser.tr"
        bool is_p = false;
#line 3573 "src/parser.tr"
        __auto_type _t1245 = Parser_peek(self);
        if (_t1245.tag == Token_KwPub) {
#line 3575 "src/parser.tr"
            is_p = true;
#line 3576 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1245;
#line 3578 "src/parser.tr"
            /* pass */
        }
#line 3579 "src/parser.tr"
        Parser_take_unsafe_def(self);
#line 3580 "src/parser.tr"
        __auto_type _t1246 = Parser_peek(self);
        if ((_t1246.tag == Token_Dedent || _t1246.tag == Token_Eof)) {
#line 3582 "src/parser.tr"
            going = false;
        } else if (_t1246.tag == Token_Ident) {
            __auto_type vname = _t1246.data.Ident.name;
#line 3584 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3585 "src/parser.tr"
            VariantDef* vd = VariantDef_init(vname);
#line 3586 "src/parser.tr"
            if (({ __auto_type _ord_t1247 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1247.tag == Token_make_LParen().tag)); _wr; })) {
#line 3587 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3588 "src/parser.tr"
                { void* _cfn_t1250 = (void*)(((List_ptr*)_tr_coll_retain(Parser_parse_param_list(self)))); void* _cfo_t1250 = (void*)(vd->fields); vd->fields = (List_ptr*)_cfn_t1250; _tr_ar_coll(_cfo_t1250, ({ static const _TrDropDesc _tdd_t1248 = {_TR_DK_OBJ, 0, _trdrop_Param}; static const _TrDropDesc _tdd_t1249 = {_TR_DK_LIST_PTR, &_tdd_t1248, 0}; &_tdd_t1249; })); }
#line 3589 "src/parser.tr"
                Parser_close_params(self);
            }
#line 3590 "src/parser.tr"
            List_ptr_append(e->variants, _tr_obj_retain(vd));
#line 3591 "src/parser.tr"
            Parser_expect_newline(self);
            _tr_obj_release(vd, _trdrop_VariantDef);
        } else if (_t1246.tag == Token_KwDef) {
#line 3593 "src/parser.tr"
            FunctionDef* m = Parser_parse_function_def(self, true);
#line 3594 "src/parser.tr"
            m->is_public = is_p;
#line 3595 "src/parser.tr"
            { void* _cfn_t1253 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1253 = (void*)(m->decorators); m->decorators = (List_ptr*)_cfn_t1253; _tr_ar_coll(_cfo_t1253, ({ static const _TrDropDesc _tdd_t1251 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1252 = {_TR_DK_LIST_PTR, &_tdd_t1251, 0}; &_tdd_t1252; })); }
#line 3596 "src/parser.tr"
            List_ptr_append(e->methods, _tr_obj_retain(m));
            _tr_obj_release(m, _trdrop_FunctionDef);
        } else if (_t1246.tag == Token_KwPass) {
#line 3598 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3599 "src/parser.tr"
            Parser_expect_newline(self);
        } else if (1) {
            __auto_type _ = _t1246;
#line 3601 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
        List_ptr_free_obj(decorators, _trdrop_Decorator);
    }
#line 3602 "src/parser.tr"
    if (({ __auto_type _ord_t1254 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1254.tag == Token_make_Dedent().tag)); _wr; })) {
#line 3603 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 3604 "src/parser.tr"
    Decl* _trret79 = box_decl(Decl_ctor_DEnum(e));
    _tr_str_release(name);
    _tr_obj_release(e, _trdrop_EnumDef);
    return _trret79;
}

__attribute__((hot)) Decl* Parser_parse_interface_decl(Parser* self) {
#line 3607 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3608 "src/parser.tr"
    TrStr name = Parser_consume_ident(self);
#line 3609 "src/parser.tr"
    InterfaceDef* i = InterfaceDef_init(name);
#line 3611 "src/parser.tr"
    if (({ __auto_type _ord_t1255 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1255.tag == Token_make_LBracket().tag)); _wr; })) {
#line 3612 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3613 "src/parser.tr"
        while ((({ __auto_type _ord_t1256 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1256.tag != Token_make_RBracket().tag)); _wr; }) && ({ __auto_type _ord_t1257 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1257.tag != Token_make_Eof().tag)); _wr; }))) {
#line 3614 "src/parser.tr"
            TrStr gname = Parser_consume_ident(self);
#line 3615 "src/parser.tr"
            if ((!_tr_str_eqv((gname), (_tr_str_lit_len("", 0LL))))) {
#line 3615 "src/parser.tr"
                List_TrStr_append(i->generics, gname);
            }
#line 3616 "src/parser.tr"
            if (({ __auto_type _ord_t1258 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1258.tag == Token_make_Comma().tag)); _wr; })) {
#line 3616 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
            _tr_str_release(gname);
        }
#line 3617 "src/parser.tr"
        if (({ __auto_type _ord_t1259 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1259.tag == Token_make_RBracket().tag)); _wr; })) {
#line 3617 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
    }
#line 3620 "src/parser.tr"
    if (({ __auto_type _ord_t1260 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1260.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3621 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3622 "src/parser.tr"
        ({ TrStr _ord_t1261 = (Parser_consume_ident(self)); List_TrStr_append(i->region_params, _ord_t1261); _tr_str_release(_ord_t1261); });
#line 3623 "src/parser.tr"
        while (({ __auto_type _ord_t1262 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1262.tag == Token_make_Comma().tag)); _wr; })) {
#line 3624 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3625 "src/parser.tr"
            ({ TrStr _ord_t1263 = (Parser_consume_ident(self)); List_TrStr_append(i->region_params, _ord_t1263); _tr_str_release(_ord_t1263); });
        }
    }
#line 3628 "src/parser.tr"
    bool i_inline = false;
#line 3629 "src/parser.tr"
    if (({ __auto_type _ord_t1264 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1264.tag == Token_make_Colon().tag)); _wr; })) {
#line 3630 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3631 "src/parser.tr"
        __auto_type _t1265 = Parser_peek(self);
        if ((_t1265.tag == Token_Newline || _t1265.tag == Token_Eof)) {
#line 3633 "src/parser.tr"
            /* pass */
        } else if (1) {
            __auto_type _ = _t1265;
#line 3635 "src/parser.tr"
            i_inline = true;
        }
    }
#line 3636 "src/parser.tr"
    if (i_inline) {
#line 3637 "src/parser.tr"
        bool iinl = true;
#line 3638 "src/parser.tr"
        while (iinl) {
#line 3639 "src/parser.tr"
            bool i_pub = false;
#line 3640 "src/parser.tr"
            __auto_type _t1266 = Parser_peek(self);
            if (_t1266.tag == Token_KwPub) {
#line 3642 "src/parser.tr"
                i_pub = true;
#line 3643 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t1266;
#line 3645 "src/parser.tr"
                /* pass */
            }
#line 3646 "src/parser.tr"
            __auto_type _t1267 = Parser_peek(self);
            if (_t1267.tag == Token_KwPass) {
#line 3648 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (_t1267.tag == Token_KwDef) {
#line 3650 "src/parser.tr"
                FunctionDef* im2 = Parser_parse_function_def(self, true);
#line 3651 "src/parser.tr"
                im2->is_public = i_pub;
#line 3652 "src/parser.tr"
                List_ptr_append(i->methods, _tr_obj_retain(im2));
                _tr_obj_release(im2, _trdrop_FunctionDef);
            } else if (1) {
                __auto_type _ = _t1267;
#line 3654 "src/parser.tr"
                iinl = false;
            }
#line 3655 "src/parser.tr"
            __auto_type _t1268 = Parser_peek(self);
            if (_t1268.tag == Token_Semicolon) {
#line 3657 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t1268;
#line 3659 "src/parser.tr"
                iinl = false;
            }
        }
#line 3660 "src/parser.tr"
        if (({ __auto_type _ord_t1269 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1269.tag == Token_make_Newline().tag)); _wr; })) {
#line 3661 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 3662 "src/parser.tr"
        Decl* _trret80 = box_decl(Decl_ctor_DInterface(i));
        _tr_str_release(name);
        _tr_obj_release(i, _trdrop_InterfaceDef);
        return _trret80;
    }
#line 3663 "src/parser.tr"
    Parser_skip_newlines(self);
#line 3664 "src/parser.tr"
    __auto_type _t1270 = Parser_peek(self);
    if (_t1270.tag == Token_Indent) {
#line 3666 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1270;
#line 3668 "src/parser.tr"
        /* pass */
    }
#line 3669 "src/parser.tr"
    bool going = true;
#line 3670 "src/parser.tr"
    while (going) {
#line 3671 "src/parser.tr"
        Parser_skip_newlines(self);
#line 3672 "src/parser.tr"
        bool is_p = false;
#line 3673 "src/parser.tr"
        __auto_type _t1271 = Parser_peek(self);
        if (_t1271.tag == Token_KwPub) {
#line 3675 "src/parser.tr"
            is_p = true;
#line 3676 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1271;
#line 3678 "src/parser.tr"
            /* pass */
        }
#line 3679 "src/parser.tr"
        Parser_take_unsafe_def(self);
#line 3680 "src/parser.tr"
        __auto_type _t1272 = Parser_peek(self);
        if ((_t1272.tag == Token_Dedent || _t1272.tag == Token_Eof)) {
#line 3682 "src/parser.tr"
            going = false;
        } else if (_t1272.tag == Token_KwDef) {
#line 3684 "src/parser.tr"
            FunctionDef* m = Parser_parse_function_def(self, true);
#line 3685 "src/parser.tr"
            m->is_public = is_p;
#line 3686 "src/parser.tr"
            List_ptr_append(i->methods, _tr_obj_retain(m));
            _tr_obj_release(m, _trdrop_FunctionDef);
        } else if (_t1272.tag == Token_KwPass) {
#line 3688 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3689 "src/parser.tr"
            Parser_expect_newline(self);
        } else if (1) {
            __auto_type _ = _t1272;
#line 3691 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
    }
#line 3692 "src/parser.tr"
    if (({ __auto_type _ord_t1273 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1273.tag == Token_make_Dedent().tag)); _wr; })) {
#line 3693 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 3694 "src/parser.tr"
    Decl* _trret81 = box_decl(Decl_ctor_DInterface(i));
    _tr_str_release(name);
    _tr_obj_release(i, _trdrop_InterfaceDef);
    return _trret81;
}

__attribute__((hot)) Decl* Parser_parse_extend_decl(Parser* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 3697 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3698 "src/parser.tr"
    TrStr target = Parser_consume_ident(self);
#line 3703 "src/parser.tr"
    if (({ __auto_type _ord_t1274 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1274.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3704 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3705 "src/parser.tr"
        TrStr _erg = Parser_consume_ident(self);
#line 3706 "src/parser.tr"
        while (({ __auto_type _ord_t1275 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1275.tag == Token_make_Comma().tag)); _wr; })) {
#line 3707 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3708 "src/parser.tr"
            TrStr _strtmp_t1276 = Parser_consume_ident(self);
            _tr_str_release(_erg);
            _erg = _strtmp_t1276;
        }
    }
#line 3709 "src/parser.tr"
    if (({ __auto_type _ord_t1277 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1277.tag == Token_make_Colon().tag)); _wr; })) {
#line 3710 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 3711 "src/parser.tr"
    Parser_skip_newlines(self);
#line 3712 "src/parser.tr"
    __auto_type _t1278 = Parser_peek(self);
    if (_t1278.tag == Token_Indent) {
#line 3714 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1278;
#line 3716 "src/parser.tr"
        /* pass */
    }
#line 3717 "src/parser.tr"
    List_ptr* fl = (void*)List_ptr_new();
#line 3718 "src/parser.tr"
    bool going = true;
#line 3719 "src/parser.tr"
    while (going) {
#line 3720 "src/parser.tr"
        Parser_skip_newlines(self);
#line 3721 "src/parser.tr"
        List_ptr* decorators = (void*)List_ptr_new();
#line 3722 "src/parser.tr"
        while (({ __auto_type _ord_t1279 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1279.tag == Token_make_At().tag)); _wr; })) {
#line 3723 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3724 "src/parser.tr"
            TrStr dname = Parser_consume_ident(self);
#line 3725 "src/parser.tr"
            Decorator* d = Decorator_init(dname);
#line 3726 "src/parser.tr"
            if (({ __auto_type _ord_t1280 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1280.tag == Token_make_LParen().tag)); _wr; })) {
#line 3727 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3728 "src/parser.tr"
                { void* _cfn_t1282 = (void*)(((List_ptr*)_tr_coll_retain(Parser_parse_arg_list(self)))); void* _cfo_t1282 = (void*)(d->args); d->args = (List_ptr*)_cfn_t1282; _tr_ar_coll(_cfo_t1282, ({ static const _TrDropDesc _tdd_t1281 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1281; })); }
            }
#line 3729 "src/parser.tr"
            List_ptr_append(decorators, _tr_obj_retain(d));
#line 3730 "src/parser.tr"
            Parser_expect_newline(self);
            _tr_str_release(dname);
            _tr_obj_release(d, _trdrop_Decorator);
        }
#line 3732 "src/parser.tr"
        bool is_p = false;
#line 3733 "src/parser.tr"
        __auto_type _t1283 = Parser_peek(self);
        if (_t1283.tag == Token_KwPub) {
#line 3735 "src/parser.tr"
            is_p = true;
#line 3736 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1283;
#line 3738 "src/parser.tr"
            /* pass */
        }
#line 3739 "src/parser.tr"
        Parser_take_unsafe_def(self);
#line 3740 "src/parser.tr"
        __auto_type _t1284 = Parser_peek(self);
        if ((_t1284.tag == Token_Dedent || _t1284.tag == Token_Eof)) {
#line 3742 "src/parser.tr"
            going = false;
        } else if (_t1284.tag == Token_KwDef) {
#line 3744 "src/parser.tr"
            FunctionDef* m = Parser_parse_function_def(self, true);
#line 3745 "src/parser.tr"
            m->is_public = is_p;
#line 3746 "src/parser.tr"
            { void* _cfn_t1287 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1287 = (void*)(m->decorators); m->decorators = (List_ptr*)_cfn_t1287; _tr_ar_coll(_cfo_t1287, ({ static const _TrDropDesc _tdd_t1285 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1286 = {_TR_DK_LIST_PTR, &_tdd_t1285, 0}; &_tdd_t1286; })); }
#line 3747 "src/parser.tr"
            List_ptr_append(fl, _tr_obj_retain(m));
            _tr_obj_release(m, _trdrop_FunctionDef);
        } else if (_t1284.tag == Token_KwAsync) {
#line 3760 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3761 "src/parser.tr"
            __auto_type _t1288 = Parser_peek(self);
            if (_t1288.tag == Token_KwDef) {
#line 3763 "src/parser.tr"
                FunctionDef* am = Parser_parse_function_def(self, true);
#line 3764 "src/parser.tr"
                am->is_async = true;
#line 3765 "src/parser.tr"
                am->is_public = is_p;
#line 3766 "src/parser.tr"
                { void* _cfn_t1291 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1291 = (void*)(am->decorators); am->decorators = (List_ptr*)_cfn_t1291; _tr_ar_coll(_cfo_t1291, ({ static const _TrDropDesc _tdd_t1289 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1290 = {_TR_DK_LIST_PTR, &_tdd_t1289, 0}; &_tdd_t1290; })); }
#line 3767 "src/parser.tr"
                List_ptr_append(fl, _tr_obj_retain(am));
                _tr_obj_release(am, _trdrop_FunctionDef);
            } else if (1) {
                __auto_type _ = _t1288;
#line 3769 "src/parser.tr"
                /* pass */
            }
        } else if (_t1284.tag == Token_KwPass) {
#line 3771 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3772 "src/parser.tr"
            Parser_expect_newline(self);
        } else if (_t1284.tag == Token_Ident) {
            __auto_type _xn = _t1284.data.Ident.name;
#line 3774 "src/parser.tr"
            if (is_p) {
#line 3775 "src/parser.tr"
                ({ TrStr _at_t1292 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("expected 'def' to declare a method of '", 39LL)), (target))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', found '", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_xn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t1293 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("write 'pub def ", 15LL)), (_xn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("(self, ...)'; an extend block holds only methods.", 49LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t1292, _at_t1293); _tr_str_release(_at_t1292); _tr_str_release(_at_t1293); });
            }
#line 3776 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1284;
#line 3778 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
        List_ptr_free_obj(decorators, _trdrop_Decorator);
    }
#line 3779 "src/parser.tr"
    if (({ __auto_type _ord_t1294 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1294.tag == Token_make_Dedent().tag)); _wr; })) {
#line 3780 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 3781 "src/parser.tr"
    Decl d = Decl_ctor_DExtend(target, fl);
#line 3782 "src/parser.tr"
    Decl* _trret82 = box_decl(d);
    _tr_str_release(target);
    return _trret82;
}

__attribute__((hot)) Decl* Parser_parse_extern_decl(Parser* self) {
#line 3785 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3786 "src/parser.tr"
    TrStr abi = _tr_str_lit_len("C", 1LL);
#line 3787 "src/parser.tr"
    __auto_type _t1295 = Parser_peek(self);
    if (_t1295.tag == Token_StrLit) {
        __auto_type s = _t1295.data.StrLit.val;
#line 3789 "src/parser.tr"
        TrStr _strtmp_t1296 = _tr_str_retain(s);
        _tr_str_release(abi);
        abi = _strtmp_t1296;
#line 3790 "src/parser.tr"
        if ((((((!_tr_str_eqv((abi), (_tr_str_lit_len("C", 1LL)))) && (!_tr_str_eqv((abi), (_tr_str_lit_len("C++", 3LL))))) && (!_tr_str_eqv((abi), (_tr_str_lit_len("CPP", 3LL))))) && (!_tr_str_eqv((abi), (_tr_str_lit_len("c", 1LL))))) && (!_tr_str_eqv((abi), (_tr_str_lit_len("cpp", 3LL)))))) {
#line 3791 "src/parser.tr"
            ({ TrStr _at_t1297 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unknown extern ABI \"", 20LL)), (abi))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("\"", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t1297, _tr_str_lit_len("only extern \"C\" (and \"C++\"/\"CPP\", which also bind through C) are supported - expose the function with a C ABI.", 110LL)); _tr_str_release(_at_t1297); });
        }
#line 3792 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1295;
#line 3794 "src/parser.tr"
        /* pass */
    }
#line 3795 "src/parser.tr"
    if (({ __auto_type _ord_t1298 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1298.tag == Token_make_Colon().tag)); _wr; })) {
#line 3796 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 3797 "src/parser.tr"
    Parser_skip_newlines(self);
#line 3798 "src/parser.tr"
    __auto_type _t1299 = Parser_peek(self);
    if (_t1299.tag == Token_Indent) {
#line 3800 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1299;
#line 3802 "src/parser.tr"
        /* pass */
    }
#line 3803 "src/parser.tr"
    List_ptr* fl = (void*)List_ptr_new();
#line 3804 "src/parser.tr"
    bool going = true;
#line 3805 "src/parser.tr"
    while (going) {
#line 3806 "src/parser.tr"
        Parser_skip_newlines(self);
#line 3807 "src/parser.tr"
        bool is_p = false;
#line 3808 "src/parser.tr"
        __auto_type _t1300 = Parser_peek(self);
        if (_t1300.tag == Token_KwPub) {
#line 3810 "src/parser.tr"
            is_p = true;
#line 3811 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1300;
#line 3813 "src/parser.tr"
            /* pass */
        }
#line 3814 "src/parser.tr"
        Parser_take_unsafe_def(self);
#line 3815 "src/parser.tr"
        __auto_type _t1301 = Parser_peek(self);
        if ((_t1301.tag == Token_Dedent || _t1301.tag == Token_Eof)) {
#line 3817 "src/parser.tr"
            going = false;
        } else if (_t1301.tag == Token_KwDef) {
#line 3819 "src/parser.tr"
            FunctionDef* m = Parser_parse_function_def(self, false);
#line 3820 "src/parser.tr"
            m->is_public = is_p;
#line 3824 "src/parser.tr"
            if ((m->params->len > 0LL)) {
#line 3825 "src/parser.tr"
                Param* _ext_last = ((Param*)List_ptr_get(m->params, (m->params->len - 1LL)));
#line 3826 "src/parser.tr"
                if (_ext_last->is_variadic) {
#line 3827 "src/parser.tr"
                    ((Param*)List_ptr_pop(m->params));
#line 3828 "src/parser.tr"
                    m->is_variadic = true;
                }
            }
#line 3829 "src/parser.tr"
            List_ptr_append(fl, _tr_obj_retain(m));
            _tr_obj_release(m, _trdrop_FunctionDef);
        } else if (_t1301.tag == Token_StrLit) {
#line 3831 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if ((_t1301.tag == Token_KwPass || _t1301.tag == Token_Newline || _t1301.tag == Token_Indent)) {
#line 3833 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1301;
#line 3837 "src/parser.tr"
            Parser_emit_diag(self, _tr_str_lit_len("[LEX-3] unexpected token in an `extern` block", 45LL), _tr_str_lit_len("each line declares one C function: `def name(param: Type, ...) -> Type` - check for an extra ')' or a missing ':'.", 114LL));
#line 3838 "src/parser.tr"
            while (((({ __auto_type _ord_t1302 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1302.tag != Token_make_Newline().tag)); _wr; }) && ({ __auto_type _ord_t1303 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1303.tag != Token_make_Dedent().tag)); _wr; })) && ({ __auto_type _ord_t1304 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1304.tag != Token_make_Eof().tag)); _wr; }))) {
#line 3839 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
        }
    }
#line 3840 "src/parser.tr"
    if (({ __auto_type _ord_t1305 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1305.tag == Token_make_Dedent().tag)); _wr; })) {
#line 3841 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 3842 "src/parser.tr"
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
    ({ __auto_type _ord_t1306 = (box_asttype(ret)); List_ptr_append(rt->args, _ord_t1306); });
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
        TrStr _strtmp_t1307 = _tr_strx_concatv((_tr_str_lit_len("...", 3LL)), (out));
        _tr_str_release(out);
        out = _strtmp_t1307;
    }
#line 82 "src/parser.tr"
    if ((en < _tr_str_lenv((line)))) {
#line 82 "src/parser.tr"
        ({ TrStr _ap_t1308 = (_tr_str_lit_len("...", 3LL)); _tr_str_append(&out, _ap_t1308); });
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
#line 3849 "src/parser.tr"
    long long nd = 2LL;
#line 3850 "src/parser.tr"
    if ((esc == 117LL)) {
#line 3850 "src/parser.tr"
        nd = 4LL;
    }
#line 3851 "src/parser.tr"
    if ((esc == 85LL)) {
#line 3851 "src/parser.tr"
        nd = 8LL;
    }
#line 3852 "src/parser.tr"
    if (((at + nd) > n)) {
#line 3852 "src/parser.tr"
        return false;
    }
#line 3853 "src/parser.tr"
    long long v = 0LL;
#line 3854 "src/parser.tr"
    long long k = 0LL;
#line 3855 "src/parser.tr"
    while ((k < nd)) {
#line 3856 "src/parser.tr"
        long long h = lex_hex_val(((long long)((*_TR_PTR_OFF(p, (at + k))))));
#line 3857 "src/parser.tr"
        if ((h < 0LL)) {
#line 3857 "src/parser.tr"
            return false;
        }
#line 3858 "src/parser.tr"
        v = ((v * 16LL) + h);
#line 3859 "src/parser.tr"
        k = (k + 1LL);
    }
#line 3860 "src/parser.tr"
    if (((esc != 120LL) && (v > 1114111LL))) {
#line 3860 "src/parser.tr"
        return false;
    }
#line 3861 "src/parser.tr"
    return true;
}

__attribute__((hot)) long long _find_fmt_colon(TrStr s) {
#line 3864 "src/parser.tr"
    long long i = 0LL;
#line 3865 "src/parser.tr"
    long long n = _tr_str_lenv((s));
#line 3866 "src/parser.tr"
    long long depth = 0LL;
#line 3867 "src/parser.tr"
    while ((i < n)) {
#line 3868 "src/parser.tr"
        long long c = _tr_str_char_at_codev((s), i);
#line 3869 "src/parser.tr"
        if (((c == 34LL) || (c == 39LL))) {
#line 3871 "src/parser.tr"
            long long qc = c;
#line 3872 "src/parser.tr"
            i = (i + 1LL);
#line 3873 "src/parser.tr"
            while (((i < n) && (_tr_str_char_at_codev((s), i) != qc))) {
#line 3874 "src/parser.tr"
                if ((_tr_str_char_at_codev((s), i) == 92LL)) {
#line 3874 "src/parser.tr"
                    i = (i + 1LL);
                }
#line 3875 "src/parser.tr"
                i = (i + 1LL);
            }
        } else if ((((c == 40LL) || (c == 91LL)) || (c == 123LL))) {
#line 3876 "src/parser.tr"
            depth = (depth + 1LL);
        } else if ((((c == 41LL) || (c == 93LL)) || (c == 125LL))) {
#line 3877 "src/parser.tr"
            depth = (depth - 1LL);
        } else if (((c == 58LL) && (depth == 0LL))) {
#line 3878 "src/parser.tr"
            return i;
        }
#line 3879 "src/parser.tr"
        i = (i + 1LL);
    }
#line 3880 "src/parser.tr"
    return (-1LL);
}

