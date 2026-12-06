#include "tauraro_types.h"

TrStr Parser__peek_cmp_op(Parser* self);

__attribute__((malloc,returns_nonnull,hot)) Parser* Parser_init(List_Token* tokens, List_i64* lines) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 129 "src/parser.tr"
    Parser* p = ((Parser*)_tr_obj_alloc(sizeof(Parser)));
#line 130 "src/parser.tr"
    p->tokens = ((List_Token*)_tr_coll_retain(tokens));
#line 131 "src/parser.tr"
    { void* _cfn_t718 = (void*)(((List_i64*)_tr_coll_retain(lines))); void* _cfo_t718 = (void*)(p->lines); p->lines = (List_i64*)_cfn_t718; _tr_ar_coll(_cfo_t718, ({ static const _TrDropDesc _tdd_t717 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t717; })); }
#line 132 "src/parser.tr"
    { void* _cfn_t720 = (void*)((void*)List_i64_new()); void* _cfo_t720 = (void*)(p->cols); p->cols = (List_i64*)_cfn_t720; _tr_ar_coll(_cfo_t720, ({ static const _TrDropDesc _tdd_t719 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t719; })); }
#line 133 "src/parser.tr"
    TrStr _sfo_t721 = p->src_text;
    p->src_text = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t721);
#line 134 "src/parser.tr"
    p->pos = 0LL;
#line 135 "src/parser.tr"
    p->error_count = 0LL;
#line 136 "src/parser.tr"
    p->aug_ctr = 0LL;
#line 137 "src/parser.tr"
    TrStr _sfo_t722 = p->current_file;
    p->current_file = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t722);
#line 138 "src/parser.tr"
    { void* _cfn_t725 = (void*)(_tr_dict_new(8LL)); void* _cfo_t725 = (void*)(p->import_aliases); p->import_aliases = (TrMap*)_cfn_t725; _tr_ar_coll(_cfo_t725, ({ static const _TrDropDesc _tdd_t723 = {_TR_DK_STRBOX, 0, 0}; static const _TrDropDesc _tdd_t724 = {_TR_DK_DICT, &_tdd_t723, 0}; &_tdd_t724; })); }
#line 139 "src/parser.tr"
    { void* _cfn_t727 = (void*)((void*)List_TrStr_new()); void* _cfo_t727 = (void*)(p->pub_globals); p->pub_globals = (List_TrStr*)_cfn_t727; _tr_ar_coll(_cfo_t727, ({ static const _TrDropDesc _tdd_t726 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t726; })); }
#line 140 "src/parser.tr"
    p->pending_unsafe = false;
#line 141 "src/parser.tr"
    { void* _cfn_t729 = (void*)((void*)List_i64_new()); void* _cfo_t729 = (void*)(p->decl_lines); p->decl_lines = (List_i64*)_cfn_t729; _tr_ar_coll(_cfo_t729, ({ static const _TrDropDesc _tdd_t728 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t728; })); }
#line 142 "src/parser.tr"
    return p;
}

__attribute__((hot)) void Parser_take_unsafe_def(Parser* self) {
#line 147 "src/parser.tr"
    if ((({ __auto_type _ord_t730 = (Parser_peek(self)); __auto_type _wr = ((_ord_t730.tag == Token_make_KwUnsafe().tag)); _wr; }) && ((self->pos + 1LL) < self->tokens->len))) {
#line 148 "src/parser.tr"
        if (({ __auto_type _ord_t731 = (List_Token_get(self->tokens, (self->pos + 1LL))); __auto_type _wr = ((_ord_t731.tag == Token_make_KwDef().tag)); _wr; })) {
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
        __auto_type _t732 = Parser_peek(self);
        if (_t732.tag == Token_Newline) {
#line 169 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 170 "src/parser.tr"
            going = true;
        } else if (1) {
            __auto_type _ = _t732;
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
        __auto_type _t733 = Parser_peek(self);
        if ((_t733.tag == Token_Newline || _t733.tag == Token_Indent || _t733.tag == Token_Dedent)) {
#line 180 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 181 "src/parser.tr"
            going = true;
        } else if (1) {
            __auto_type _ = _t733;
#line 184 "src/parser.tr"
            /* pass */
        }
    }
}

__attribute__((hot)) void Parser_expect_newline(Parser* self) {
#line 186 "src/parser.tr"
    __auto_type _t734 = Parser_peek(self);
    if ((_t734.tag == Token_Newline || _t734.tag == Token_Semicolon)) {
#line 188 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if ((_t734.tag == Token_Eof || _t734.tag == Token_Dedent || _t734.tag == Token_Indent || _t734.tag == Token_RBrace || _t734.tag == Token_RParen || _t734.tag == Token_RBracket || _t734.tag == Token_Comma)) {
#line 190 "src/parser.tr"
        /* pass */
    } else if ((_t734.tag == Token_KwElse || _t734.tag == Token_KwElif || _t734.tag == Token_KwExcept || _t734.tag == Token_KwFinally || _t734.tag == Token_KwCase)) {
#line 192 "src/parser.tr"
        /* pass */
    } else if (_t734.tag == Token_Error) {
        __auto_type _ = _t734.data.Error.msg;
#line 194 "src/parser.tr"
        /* pass */
    } else if (1) {
        __auto_type _ = _t734;
#line 198 "src/parser.tr"
        if (((self->pos > 0LL) && (self->pos <= self->tokens->len))) {
#line 199 "src/parser.tr"
            __auto_type _t735 = List_Token_get(self->tokens, (self->pos - 1LL));
            if ((_t735.tag == Token_Newline || _t735.tag == Token_Dedent || _t735.tag == Token_Semicolon)) {
                return;
            } else if (1) {
                __auto_type _ = _t735;
                /* pass */
            }
        }
#line 205 "src/parser.tr"
        Parser_emit_diag(self, _tr_str_lit_len("unexpected token after the end of the statement", 47LL), _tr_str_lit_len("each statement goes on its own line (or separate them with ';') - check for a missing operator, comma or ')' before this token.", 127LL));
#line 206 "src/parser.tr"
        while (true) {
#line 207 "src/parser.tr"
            __auto_type _t736 = Parser_peek(self);
            if ((_t736.tag == Token_Newline || _t736.tag == Token_Eof || _t736.tag == Token_Dedent || _t736.tag == Token_Semicolon)) {
#line 209 "src/parser.tr"
                break;
            } else if (1) {
                __auto_type _ = _t736;
                self->pos = (self->pos + 1LL);
            }
        }
    }
}

__attribute__((hot)) void Parser_close_params(Parser* self) {
#line 215 "src/parser.tr"
    if (({ __auto_type _ord_t737 = (Parser_peek(self)); __auto_type _wr = ((_ord_t737.tag == Token_make_RParen().tag)); _wr; })) {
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
    __auto_type _t738 = Parser_peek(self);
    if (_t738.tag == Token_Eof) {
#line 233 "src/parser.tr"
        return true;
    } else if (1) {
        __auto_type _ = _t738;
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
    ({ __auto_type _ord_t739 = (({ TrStr _tr_cl = (c_red(_tr_str_lit_len("error", 5LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); ({ ({ TrStr _ps = ({ TrStr _tr_cl = (_ord_t739); TrStr _tr_cr = (c_bold(msg)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); }); });
#line 266 "src/parser.tr"
    TrStr loc = _tr_str_lit_len("", 0LL);
#line 267 "src/parser.tr"
    if ((_tr_str_lenv((self->current_file)) > 0LL)) {
#line 268 "src/parser.tr"
        TrStr _strtmp_t740 = _tr_str_retain(self->current_file);
        _tr_str_release(loc);
        loc = _strtmp_t740;
    }
#line 269 "src/parser.tr"
    TrStr head = ({ TrStr _tr_cl = (_tr_strx_concatv((loc), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ln)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
#line 270 "src/parser.tr"
    if ((col > 0LL)) {
#line 271 "src/parser.tr"
        ({ TrStr _ap_t741 = (_tr_str_lit_len(":", 1LL)); TrStr _ap_t742 = (_tr_str_wrap(_tr_int_to_str((long long)(col)))); _tr_str_append(&head, _ap_t741); _tr_str_append(&head, _ap_t742); _tr_str_release(_ap_t742); });
    }
#line 272 "src/parser.tr"
    ({ ({ TrStr _ps = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (c_cyan(_tr_str_lit_len("-->", 3LL))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("  ", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (head)); _tr_str_release(_tr_cl); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); });
#line 274 "src/parser.tr"
    if (((_tr_str_lenv((self->src_text)) > 0LL) && (ln > 0LL))) {
#line 275 "src/parser.tr"
        TrStr srcline = ({ TrStr _apt_t743 = _tr_str_retain(self->src_text); __auto_type _wr = (_nth_source_line(_apt_t743, ln)); _tr_str_release(_apt_t743); _wr; });
#line 276 "src/parser.tr"
        long long full_col = col;
#line 277 "src/parser.tr"
        long long col1 = _clip_col(srcline, full_col);
#line 278 "src/parser.tr"
        TrStr _strtmp_t744 = _clip_line(srcline, full_col);
        _tr_str_release(srcline);
        srcline = _strtmp_t744;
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
                ({ __auto_type _ord_t745 = (c_dim(gbar)); __auto_type _ord_t747 = (({ TrStr _tr_cl = (_ord_t745); TrStr _tr_cr = (_spaces((col1 - 1LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _at_t746 = (repeat_char(_tr_str_lit_len("^", 1LL), width)); ({ ({ TrStr _ps = ({ TrStr _tr_cl = (_ord_t747); TrStr _tr_cr = (c_red(_at_t746)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); }); _tr_str_release(_at_t746); });
            }
            _tr_str_release(gnum);
            _tr_str_release(gbar);
        }
        _tr_str_release(srcline);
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
    __auto_type _t748 = Parser_peek(self);
    if (_t748.tag == Token_Ident) {
        __auto_type name = _t748.data.Ident.name;
#line 300 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 301 "src/parser.tr"
        TrStr _trret15 = _tr_str_retain(name);
        return _trret15;
    } else if (_t748.tag == Token_KwInt) {
#line 303 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 304 "src/parser.tr"
        return _tr_str_lit_len("int", 3LL);
    } else if (_t748.tag == Token_KwFloat) {
#line 306 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 307 "src/parser.tr"
        return _tr_str_lit_len("float", 5LL);
    } else if (_t748.tag == Token_KwBool) {
#line 309 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 310 "src/parser.tr"
        return _tr_str_lit_len("bool", 4LL);
    } else if ((_t748.tag == Token_KwStr || _t748.tag == Token_KwString)) {
#line 312 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 313 "src/parser.tr"
        return _tr_str_lit_len("str", 3LL);
    } else if (_t748.tag == Token_KwChar) {
#line 315 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 316 "src/parser.tr"
        return _tr_str_lit_len("char", 4LL);
    } else if (_t748.tag == Token_KwVoid) {
#line 318 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 319 "src/parser.tr"
        return _tr_str_lit_len("void", 4LL);
    } else if (_t748.tag == Token_KwExtend) {
#line 322 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 323 "src/parser.tr"
        return _tr_str_lit_len("extend", 6LL);
    } else if (_t748.tag == Token_KwNone) {
#line 326 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 327 "src/parser.tr"
        return _tr_str_lit_len("None", 4LL);
    } else if (_t748.tag == Token_KwLambda) {
#line 330 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 331 "src/parser.tr"
        return _tr_str_lit_len("lambda", 6LL);
    } else if (_t748.tag == Token_KwSpawn) {
#line 334 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 335 "src/parser.tr"
        return _tr_str_lit_len("spawn", 5LL);
    } else if (_t748.tag == Token_KwAsync) {
#line 338 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 339 "src/parser.tr"
        return _tr_str_lit_len("async", 5LL);
    } else if (1) {
        __auto_type _ = _t748;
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
    __auto_type _t749 = Parser_peek(self);
    if (_t749.tag == Token_KwDef) {
#line 374 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 375 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("def", 3LL);
    } else if (_t749.tag == Token_KwClass) {
#line 377 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 378 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("class", 5LL);
    } else if (_t749.tag == Token_KwEnum) {
#line 380 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 381 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("enum", 4LL);
    } else if (_t749.tag == Token_KwInterface) {
#line 383 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 384 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("interface", 9LL);
    } else if (_t749.tag == Token_KwStruct) {
#line 386 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 387 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("struct", 6LL);
    } else if (_t749.tag == Token_KwIf) {
#line 389 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 390 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("if", 2LL);
    } else if (_t749.tag == Token_KwElif) {
#line 392 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 393 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("elif", 4LL);
    } else if (_t749.tag == Token_KwElse) {
#line 395 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 396 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("else", 4LL);
    } else if (_t749.tag == Token_KwFor) {
#line 398 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 399 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("for", 3LL);
    } else if (_t749.tag == Token_KwWhile) {
#line 401 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 402 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("while", 5LL);
    } else if (_t749.tag == Token_KwLoop) {
#line 404 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 405 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("loop", 4LL);
    } else if (_t749.tag == Token_KwReturn) {
#line 407 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 408 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("return", 6LL);
    } else if (_t749.tag == Token_KwBreak) {
#line 410 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 411 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("break", 5LL);
    } else if (_t749.tag == Token_KwContinue) {
#line 413 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 414 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("continue", 8LL);
    } else if (_t749.tag == Token_KwPass) {
#line 416 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 417 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("pass", 4LL);
    } else if (_t749.tag == Token_KwMatch) {
#line 419 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 420 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("match", 5LL);
    } else if (_t749.tag == Token_KwCase) {
#line 422 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 423 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("case", 4LL);
    } else if (_t749.tag == Token_KwTry) {
#line 425 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 426 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("try", 3LL);
    } else if (_t749.tag == Token_KwExcept) {
#line 428 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 429 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("except", 6LL);
    } else if (_t749.tag == Token_KwFinally) {
#line 431 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 432 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("finally", 7LL);
    } else if (_t749.tag == Token_KwRaise) {
#line 434 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 435 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("raise", 5LL);
    } else if (_t749.tag == Token_KwAssert) {
#line 437 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 438 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("assert", 6LL);
    } else if (_t749.tag == Token_KwWith) {
#line 440 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 441 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("with", 4LL);
    } else if (_t749.tag == Token_KwDefer) {
#line 443 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 444 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("defer", 5LL);
    } else if (_t749.tag == Token_KwAsm) {
#line 446 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 447 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("asm", 3LL);
    } else if (_t749.tag == Token_KwTaskGroup) {
#line 449 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 450 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("taskgroup", 9LL);
    } else if (_t749.tag == Token_KwImplements) {
#line 452 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 453 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("implements", 10LL);
    } else if (_t749.tag == Token_KwImport) {
#line 455 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 456 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("import", 6LL);
    } else if (_t749.tag == Token_KwFrom) {
#line 458 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 459 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("from", 4LL);
    } else if (_t749.tag == Token_KwAs) {
#line 461 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 462 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("as", 2LL);
    } else if (_t749.tag == Token_KwIn) {
#line 464 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 465 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("in", 2LL);
    } else if (_t749.tag == Token_KwMut) {
#line 467 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 468 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("mut", 3LL);
    } else if (_t749.tag == Token_KwShared) {
#line 470 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 471 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("shared", 6LL);
    } else if (_t749.tag == Token_KwExtern) {
#line 473 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 474 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("extern", 6LL);
    } else if (_t749.tag == Token_KwUnsafe) {
#line 476 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 477 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("unsafe", 6LL);
    } else if (_t749.tag == Token_KwThrows) {
#line 479 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 480 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("throws", 6LL);
    } else if (_t749.tag == Token_KwExtends) {
#line 482 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 483 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("extends", 7LL);
    } else if (_t749.tag == Token_KwAwait) {
#line 485 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 486 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("await", 5LL);
    } else if (_t749.tag == Token_KwYield) {
#line 488 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 489 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("yield", 5LL);
    } else if (_t749.tag == Token_KwPub) {
#line 491 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 492 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("pub", 3LL);
    } else if (_t749.tag == Token_KwStatic) {
#line 494 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 495 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("static", 6LL);
    } else if (_t749.tag == Token_KwConst) {
#line 497 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 498 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("const", 5LL);
    } else if (_t749.tag == Token_KwActor) {
#line 500 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 501 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("actor", 5LL);
    } else if (_t749.tag == Token_KwSuper) {
#line 503 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 504 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("super", 5LL);
    } else if (_t749.tag == Token_KwExport) {
#line 506 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 507 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("export", 6LL);
    } else if (_t749.tag == Token_KwDecorator) {
#line 509 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 510 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("decorator", 9LL);
    } else if (_t749.tag == Token_KwMacro) {
#line 512 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 513 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("macro", 5LL);
    } else if (_t749.tag == Token_KwDo) {
#line 515 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 516 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("do", 2LL);
    } else if (_t749.tag == Token_KwSizeOf) {
#line 518 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 519 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("sizeof", 6LL);
    } else if (_t749.tag == Token_KwIs) {
#line 521 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 522 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("is", 2LL);
    } else if (_t749.tag == Token_KwTrue) {
#line 524 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 525 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("true", 4LL);
    } else if (_t749.tag == Token_KwFalse) {
#line 527 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 528 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("false", 5LL);
    } else if (_t749.tag == Token_KwAnd) {
#line 530 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 531 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("and", 3LL);
    } else if (_t749.tag == Token_KwOr) {
#line 533 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 534 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("or", 2LL);
    } else if (_t749.tag == Token_KwNot) {
#line 536 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 537 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("not", 3LL);
    } else if (1) {
        __auto_type _ = _t749;
#line 539 "src/parser.tr"
        /* pass */
    }
#line 540 "src/parser.tr"
    _tr_str_release(base);
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr Parser_consume_module_ident(Parser* self) {
#line 545 "src/parser.tr"
    __auto_type _t750 = Parser_peek(self);
    if (_t750.tag == Token_KwAsync) {
#line 547 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 548 "src/parser.tr"
        return _tr_str_lit_len("async", 5LL);
    } else if (_t750.tag == Token_KwMatch) {
#line 550 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 551 "src/parser.tr"
        return _tr_str_lit_len("match", 5LL);
    } else if (_t750.tag == Token_KwFor) {
#line 553 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 554 "src/parser.tr"
        return _tr_str_lit_len("for", 3LL);
    } else if (_t750.tag == Token_KwIn) {
#line 556 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 557 "src/parser.tr"
        return _tr_str_lit_len("in", 2LL);
    } else if (_t750.tag == Token_KwIs) {
#line 559 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 560 "src/parser.tr"
        return _tr_str_lit_len("is", 2LL);
    } else if (1) {
        __auto_type _ = _t750;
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
    __auto_type _t751 = Parser_peek(self);
    if (_t751.tag == Token_KwNone) {
#line 571 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 572 "src/parser.tr"
        _tr_str_release(name);
        return AstType_init(_tr_str_lit_len("void", 4LL));
    } else if (_t751.tag == Token_LParen) {
#line 575 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 576 "src/parser.tr"
        AstType* tup_t = AstType_init(_tr_str_lit_len("Tuple", 5LL));
#line 577 "src/parser.tr"
        while ((({ __auto_type _ord_t752 = (Parser_peek(self)); __auto_type _wr = ((_ord_t752.tag != Token_make_RParen().tag)); _wr; }) && ({ __auto_type _ord_t753 = (Parser_peek(self)); __auto_type _wr = ((_ord_t753.tag != Token_make_Eof().tag)); _wr; }))) {
#line 578 "src/parser.tr"
            AstType* elem_t = Parser_parse_type(self);
#line 579 "src/parser.tr"
            ({ __auto_type _ord_t754 = (box_asttype(elem_t)); List_ptr_append(tup_t->args, _ord_t754); });
#line 580 "src/parser.tr"
            if (({ __auto_type _ord_t755 = (Parser_peek(self)); __auto_type _wr = ((_ord_t755.tag == Token_make_Comma().tag)); _wr; })) {
#line 580 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
        }
#line 581 "src/parser.tr"
        if (({ __auto_type _ord_t756 = (Parser_peek(self)); __auto_type _wr = ((_ord_t756.tag == Token_make_RParen().tag)); _wr; })) {
#line 581 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 582 "src/parser.tr"
        _tr_str_release(name);
        return tup_t;
    } else if (_t751.tag == Token_LBracket) {
#line 585 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 586 "src/parser.tr"
        AstType* arr_t = AstType_init(_tr_str_lit_len("Array", 5LL));
#line 587 "src/parser.tr"
        AstType* arr_elem = Parser_parse_type(self);
#line 588 "src/parser.tr"
        ({ __auto_type _ord_t757 = (box_asttype(arr_elem)); List_ptr_append(arr_t->args, _ord_t757); });
#line 589 "src/parser.tr"
        if (({ __auto_type _ord_t758 = (Parser_peek(self)); __auto_type _wr = ((_ord_t758.tag == Token_make_Semicolon().tag)); _wr; })) {
#line 590 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 591 "src/parser.tr"
            __auto_type _t759 = Parser_peek(self);
            if (_t759.tag == Token_IntLit) {
                __auto_type arr_sz = _t759.data.IntLit.val;
#line 593 "src/parser.tr"
                arr_t->array_size = arr_sz;
#line 594 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t759;
                /* pass */
            }
        } else if (({ __auto_type _ord_t760 = (Parser_peek(self)); __auto_type _wr = ((_ord_t760.tag == Token_make_RBracket().tag)); _wr; })) {
#line 597 "src/parser.tr"
            Parser_emit_diag(self, _tr_str_lit_len("an array type needs a length", 28LL), _tr_str_lit_len("write a fixed-size array as '[T; N]' (e.g. '[u8; 16]'), or use List[T] for a growable list.", 91LL));
        }
#line 598 "src/parser.tr"
        if (({ __auto_type _ord_t761 = (Parser_peek(self)); __auto_type _wr = ((_ord_t761.tag == Token_make_RBracket().tag)); _wr; })) {
#line 598 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 599 "src/parser.tr"
        _tr_str_release(name);
        return arr_t;
    } else if (_t751.tag == Token_KwDef) {
#line 604 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 605 "src/parser.tr"
        AstType* dfn_t = AstType_init(_tr_str_lit_len("def", 3LL));
#line 606 "src/parser.tr"
        if (({ __auto_type _ord_t762 = (Parser_peek(self)); __auto_type _wr = ((_ord_t762.tag == Token_make_LParen().tag)); _wr; })) {
#line 607 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 608 "src/parser.tr"
            while ((({ __auto_type _ord_t763 = (Parser_peek(self)); __auto_type _wr = ((_ord_t763.tag != Token_make_RParen().tag)); _wr; }) && ({ __auto_type _ord_t764 = (Parser_peek(self)); __auto_type _wr = ((_ord_t764.tag != Token_make_Eof().tag)); _wr; }))) {
#line 609 "src/parser.tr"
                long long dpos0 = self->pos;
#line 610 "src/parser.tr"
                AstType* dpt = Parser_parse_type(self);
#line 611 "src/parser.tr"
                ({ __auto_type _ord_t765 = (box_asttype(dpt)); List_ptr_append(dfn_t->args, _ord_t765); });
#line 612 "src/parser.tr"
                if (({ __auto_type _ord_t766 = (Parser_peek(self)); __auto_type _wr = ((_ord_t766.tag == Token_make_Comma().tag)); _wr; })) {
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
            if (({ __auto_type _ord_t767 = (Parser_peek(self)); __auto_type _wr = ((_ord_t767.tag == Token_make_RParen().tag)); _wr; })) {
#line 614 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
        }
#line 617 "src/parser.tr"
        AstType** dthrows = (AstType**)(0LL);
#line 618 "src/parser.tr"
        if (({ __auto_type _ord_t768 = (Parser_peek(self)); __auto_type _wr = ((_ord_t768.tag == Token_make_KwThrows().tag)); _wr; })) {
#line 619 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 620 "src/parser.tr"
            dthrows = box_asttype(Parser_parse_type(self));
        }
#line 621 "src/parser.tr"
        AstType* dret = AstType_init(_tr_str_lit_len("void", 4LL));
#line 622 "src/parser.tr"
        if (({ __auto_type _ord_t769 = (Parser_peek(self)); __auto_type _wr = ((_ord_t769.tag == Token_make_Arrow().tag)); _wr; })) {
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
        ({ __auto_type _ord_t770 = (box_asttype(dret)); List_ptr_append(dfn_t->args, _ord_t770); });
#line 628 "src/parser.tr"
        _tr_str_release(name);
        return dfn_t;
    } else if (_t751.tag == Token_KwMut) {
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
        __auto_type _ = _t751;
#line 643 "src/parser.tr"
        TrStr _strtmp_t771 = Parser_consume_ident(self);
        _tr_str_release(name);
        name = _strtmp_t771;
    }
#line 645 "src/parser.tr"
    if (_tr_str_eqv((name), (_tr_str_lit_len("", 0LL)))) {
#line 646 "src/parser.tr"
        Parser_emit_diag_prev(self, _tr_str_lit_len("expected a type here", 20LL), _tr_str_lit_len("write a type name such as 'int', 'str', 'List[int]' or a class name.", 68LL));
#line 648 "src/parser.tr"
        __auto_type _t772 = Parser_peek(self);
        if ((_t772.tag == Token_Eof || _t772.tag == Token_RParen || _t772.tag == Token_RBracket)) {
            /* pass */
        } else if (1) {
            __auto_type _ = _t772;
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
    __auto_type _t773 = Parser_peek(self);
    if (_t773.tag == Token_LBracket) {
#line 665 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 666 "src/parser.tr"
        AstType* t = AstType_init(name);
#line 667 "src/parser.tr"
        if (({ __auto_type _ord_t774 = (Parser_peek(self)); __auto_type _wr = ((_ord_t774.tag == Token_make_RBracket().tag)); _wr; })) {
#line 668 "src/parser.tr"
            ({ TrStr _at_t775 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("empty type argument list in '", 29LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[]'", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t776 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("name the type argument(s), e.g. ", 32LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[int].", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t775, _at_t776); _tr_str_release(_at_t775); _tr_str_release(_at_t776); });
        }
#line 669 "src/parser.tr"
        bool going = true;
#line 670 "src/parser.tr"
        while (going) {
#line 671 "src/parser.tr"
            __auto_type _t777 = Parser_peek(self);
            if ((_t777.tag == Token_RBracket || _t777.tag == Token_Eof)) {
#line 673 "src/parser.tr"
                going = false;
            } else if (1) {
                __auto_type _ = _t777;
#line 675 "src/parser.tr"
                /* pass */
            }
#line 676 "src/parser.tr"
            if (going) {
#line 677 "src/parser.tr"
                __auto_type arg_t = Parser_parse_type(self);
#line 678 "src/parser.tr"
                ({ __auto_type _ord_t778 = (box_asttype(arg_t)); List_ptr_append(t->args, _ord_t778); });
#line 679 "src/parser.tr"
                __auto_type _t779 = Parser_peek(self);
                if (_t779.tag == Token_Comma) {
#line 681 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                } else if (_t779.tag == Token_Semicolon) {
#line 686 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 687 "src/parser.tr"
                    __auto_type _t780 = Parser_peek(self);
                    if (_t780.tag == Token_IntLit) {
                        __auto_type gsz = _t780.data.IntLit.val;
#line 689 "src/parser.tr"
                        t->array_size = gsz;
#line 690 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    } else if (1) {
                        __auto_type _ = _t780;
                        /* pass */
                    }
#line 692 "src/parser.tr"
                    going = false;
                } else if (1) {
                    __auto_type _ = _t779;
#line 694 "src/parser.tr"
                    going = false;
                }
            }
        }
#line 695 "src/parser.tr"
        __auto_type _t781 = Parser_peek(self);
        if (_t781.tag == Token_RBracket) {
#line 697 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t781;
#line 699 "src/parser.tr"
            ({ TrStr _at_t782 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '[' in the type '", 26LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[...]'", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t782, _tr_str_lit_len("add the matching ']' after the type arguments.", 46LL)); _tr_str_release(_at_t782); });
        }
#line 700 "src/parser.tr"
        _tr_str_release(name);
        return t;
    } else if (1) {
        __auto_type _ = _t773;
#line 702 "src/parser.tr"
        /* pass */
    }
#line 703 "src/parser.tr"
    return AstType_init(name);
}

__attribute__((hot)) List_ptr* Parser_parse_param_list(Parser* self) {
#line 708 "src/parser.tr"
    List_ptr* pl = (void*)List_ptr_new();
#line 709 "src/parser.tr"
    bool going = true;
#line 710 "src/parser.tr"
    while (going) {
#line 711 "src/parser.tr"
        Parser_skip_newlines_and_indent(self);
#line 712 "src/parser.tr"
        __auto_type _t783 = Parser_peek(self);
        if ((_t783.tag == Token_RParen || _t783.tag == Token_Eof)) {
#line 714 "src/parser.tr"
            going = false;
        } else if (1) {
            __auto_type _ = _t783;
#line 716 "src/parser.tr"
            /* pass */
        }
#line 717 "src/parser.tr"
        if (going) {
#line 718 "src/parser.tr"
            TrStr item_name = Parser_consume_ident(self);
#line 731 "src/parser.tr"
            if (((_tr_str_eqv((item_name), (_tr_str_lit_len("", 0LL))) && ({ __auto_type _ord_t784 = (Parser_peek(self)); __auto_type _wr = ((_ord_t784.tag != Token_make_RParen().tag)); _wr; })) && ({ __auto_type _ord_t785 = (Parser_peek(self)); __auto_type _wr = ((_ord_t785.tag != Token_make_Eof().tag)); _wr; }))) {
#line 732 "src/parser.tr"
                Parser_emit_diag(self, _tr_str_lit_len("expected a parameter name, found a reserved keyword", 51LL), _tr_str_lit_len("reserved words cannot be used as a parameter name (they introduce a new binding, same as a 'mut'/'let' variable) — rename this parameter.", 139LL));
#line 733 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
#line 734 "src/parser.tr"
            if ((!_tr_str_eqv((item_name), (_tr_str_lit_len("", 0LL))))) {
#line 735 "src/parser.tr"
                AstType** ty_ptr = (AstType**)(0LL);
#line 736 "src/parser.tr"
                __auto_type _t786 = Parser_peek(self);
                if (_t786.tag == Token_Colon) {
#line 738 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 739 "src/parser.tr"
                    __auto_type ty = Parser_parse_type(self);
#line 742 "src/parser.tr"
                    if (({ __auto_type _ord_t787 = (Parser_peek(self)); __auto_type _wr = ((_ord_t787.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 743 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
#line 744 "src/parser.tr"
                        ty->from_param = Parser_consume_ident(self);
#line 745 "src/parser.tr"
                        ({ TrStr _apt_t788 = _tr_str_retain(ty->from_param); List_TrStr_append(ty->from_regions, _apt_t788); _tr_str_release(_apt_t788); });
                    }
#line 746 "src/parser.tr"
                    ty_ptr = box_asttype(ty);
                } else if (1) {
                    __auto_type _ = _t786;
#line 752 "src/parser.tr"
                    if (_tr_str_eqv((item_name), (_tr_str_lit_len("ref", 3LL)))) {
#line 753 "src/parser.tr"
                        AstType* bt = Parser_parse_type(self);
#line 754 "src/parser.tr"
                        bt->is_borrow = true;
#line 755 "src/parser.tr"
                        if (({ __auto_type _ord_t789 = (Parser_peek(self)); __auto_type _wr = ((_ord_t789.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 756 "src/parser.tr"
                            self->pos = (self->pos + 1LL);
#line 757 "src/parser.tr"
                            bt->from_param = Parser_consume_ident(self);
#line 758 "src/parser.tr"
                            ({ TrStr _apt_t790 = _tr_str_retain(bt->from_param); List_TrStr_append(bt->from_regions, _apt_t790); _tr_str_release(_apt_t790); });
                        }
#line 759 "src/parser.tr"
                        ty_ptr = box_asttype(bt);
#line 762 "src/parser.tr"
                        TrStr _strtmp_t791 = _tr_str_retain(bt->name);
                        _tr_str_release(item_name);
                        item_name = _strtmp_t791;
                    }
                }
#line 763 "src/parser.tr"
                Param* p = Param_init(item_name, ty_ptr);
#line 764 "src/parser.tr"
                if ((((unsigned long long)(ty_ptr)) != ((unsigned long long)(0LL)))) {
#line 765 "src/parser.tr"
                    if ((*ty_ptr)->is_borrow) {
#line 766 "src/parser.tr"
                        p->is_ref = true;
                    }
#line 767 "src/parser.tr"
                    if ((*ty_ptr)->is_mut_borrow) {
#line 768 "src/parser.tr"
                        p->is_mut_ref = true;
                    }
                }
#line 771 "src/parser.tr"
                if (({ __auto_type _ord_t792 = (Parser_peek(self)); __auto_type _wr = ((_ord_t792.tag == Token_make_DotDotDot().tag)); _wr; })) {
#line 772 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 773 "src/parser.tr"
                    p->is_variadic = true;
                }
#line 774 "src/parser.tr"
                List_ptr_append(pl, _tr_obj_retain(p));
#line 775 "src/parser.tr"
                __auto_type _t793 = Parser_peek(self);
                if (_t793.tag == Token_Comma) {
#line 777 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 778 "src/parser.tr"
                    Parser_skip_newlines_and_indent(self);
                } else if (1) {
                    __auto_type _ = _t793;
#line 780 "src/parser.tr"
                    going = false;
                }
                _tr_obj_release(p, _trdrop_Param);
            } else {
#line 782 "src/parser.tr"
                going = false;
            }
            _tr_str_release(item_name);
        }
    }
#line 783 "src/parser.tr"
    return pl;
}

__attribute__((hot)) Block* Parser_parse_block(Parser* self) {
#line 788 "src/parser.tr"
    Block* b = Block_init();
#line 789 "src/parser.tr"
    bool is_inline = false;
#line 790 "src/parser.tr"
    __auto_type _t794 = Parser_peek(self);
    if (_t794.tag == Token_Indent) {
#line 792 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (_t794.tag == Token_Newline) {
#line 794 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 795 "src/parser.tr"
        Parser_skip_newlines_and_indent(self);
    } else if (1) {
        __auto_type _ = _t794;
#line 797 "src/parser.tr"
        is_inline = true;
    }
#line 799 "src/parser.tr"
    if (is_inline) {
#line 800 "src/parser.tr"
        Block_push(b, box_stmt(Stmt_ctor_SLine(Parser_cur_line(self))));
#line 801 "src/parser.tr"
        Block_push(b, Parser_parse_stmt(self));
#line 802 "src/parser.tr"
        bool semi_going = true;
#line 803 "src/parser.tr"
        while (semi_going) {
#line 804 "src/parser.tr"
            semi_going = false;
#line 805 "src/parser.tr"
            __auto_type _t795 = Parser_peek(self);
            if (_t795.tag == Token_Semicolon) {
#line 808 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 809 "src/parser.tr"
                __auto_type _t796 = Parser_peek(self);
                if ((_t796.tag == Token_Newline || _t796.tag == Token_Eof || _t796.tag == Token_Dedent)) {
#line 811 "src/parser.tr"
                    /* pass */
                } else if (1) {
                    __auto_type _ = _t796;
#line 813 "src/parser.tr"
                    Block_push(b, box_stmt(Stmt_ctor_SLine(Parser_cur_line(self))));
#line 814 "src/parser.tr"
                    Block_push(b, Parser_parse_stmt(self));
#line 815 "src/parser.tr"
                    semi_going = true;
                }
            } else if (1) {
                __auto_type _ = _t795;
#line 819 "src/parser.tr"
                if ((self->pos > 0LL)) {
#line 820 "src/parser.tr"
                    __auto_type _t797 = List_Token_get(self->tokens, (self->pos - 1LL));
                    if (_t797.tag == Token_Semicolon) {
#line 822 "src/parser.tr"
                        __auto_type _t798 = Parser_peek(self);
                        if ((_t798.tag == Token_Newline || _t798.tag == Token_Eof || _t798.tag == Token_Dedent)) {
#line 824 "src/parser.tr"
                            /* pass */
                        } else if (1) {
                            __auto_type _ = _t798;
#line 826 "src/parser.tr"
                            Block_push(b, box_stmt(Stmt_ctor_SLine(Parser_cur_line(self))));
#line 827 "src/parser.tr"
                            Block_push(b, Parser_parse_stmt(self));
#line 828 "src/parser.tr"
                            semi_going = true;
                        }
                    } else if (1) {
                        __auto_type _ = _t797;
#line 830 "src/parser.tr"
                        /* pass */
                    }
                }
            }
        }
#line 831 "src/parser.tr"
        return b;
    }
#line 833 "src/parser.tr"
    bool going = true;
#line 834 "src/parser.tr"
    while (going) {
#line 835 "src/parser.tr"
        __auto_type _t799 = Parser_peek(self);
        if ((_t799.tag == Token_Dedent || _t799.tag == Token_Eof)) {
#line 837 "src/parser.tr"
            going = false;
        } else if (1) {
            __auto_type _ = _t799;
#line 839 "src/parser.tr"
            /* pass */
        }
#line 840 "src/parser.tr"
        if (going) {
#line 841 "src/parser.tr"
            Parser_skip_newlines(self);
#line 842 "src/parser.tr"
            __auto_type _t800 = Parser_peek(self);
            if ((_t800.tag == Token_Dedent || _t800.tag == Token_Eof)) {
#line 844 "src/parser.tr"
                going = false;
            } else if (1) {
                __auto_type _ = _t800;
#line 846 "src/parser.tr"
                /* pass */
            }
#line 847 "src/parser.tr"
            if (going) {
#line 848 "src/parser.tr"
                long long _sline = Parser_cur_line(self);
#line 849 "src/parser.tr"
                __auto_type s = Parser_parse_stmt(self);
#line 850 "src/parser.tr"
                Block_push(b, box_stmt(Stmt_ctor_SLine(_sline)));
#line 851 "src/parser.tr"
                Block_push(b, s);
            }
        }
    }
#line 852 "src/parser.tr"
    __auto_type _t801 = Parser_peek(self);
    if (_t801.tag == Token_Dedent) {
#line 854 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t801;
#line 856 "src/parser.tr"
        /* pass */
    }
#line 857 "src/parser.tr"
    return b;
}

__attribute__((hot)) Stmt* Parser_parse_stmt(Parser* self) {
#line 862 "src/parser.tr"
    __auto_type _t802 = Parser_peek(self);
    if (_t802.tag == Token_KwReturn) {
#line 864 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 865 "src/parser.tr"
        __auto_type _t803 = Parser_peek(self);
        if ((_t803.tag == Token_Newline || _t803.tag == Token_Dedent || _t803.tag == Token_Eof)) {
#line 867 "src/parser.tr"
            return box_stmt(Stmt_ctor_SReturn((Expr*)(0LL)));
        } else if (1) {
            __auto_type _ = _t803;
#line 869 "src/parser.tr"
            /* pass */
        }
#line 870 "src/parser.tr"
        Expr* e = Parser_parse_expr(self);
#line 871 "src/parser.tr"
        Parser_expect_newline(self);
#line 872 "src/parser.tr"
        return box_stmt(Stmt_ctor_SReturn(e));
    } else if (_t802.tag == Token_KwPass) {
#line 874 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 875 "src/parser.tr"
        Parser_expect_newline(self);
#line 876 "src/parser.tr"
        return box_stmt(Stmt_make_SPass());
    } else if (_t802.tag == Token_KwBreak) {
#line 878 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 881 "src/parser.tr"
        Expr* brk_val = (Expr*)(0LL);
#line 882 "src/parser.tr"
        __auto_type _t804 = Parser_peek(self);
        if (_t804.tag == Token_Newline) {
            /* pass */
        } else if (_t804.tag == Token_Dedent) {
            /* pass */
        } else if (_t804.tag == Token_Eof) {
            /* pass */
        } else if (_t804.tag == Token_Semicolon) {
            /* pass */
        } else if (1) {
            __auto_type _ = _t804;
#line 888 "src/parser.tr"
            brk_val = Parser_parse_expr(self);
        }
#line 889 "src/parser.tr"
        Parser_expect_newline(self);
#line 890 "src/parser.tr"
        return box_stmt(Stmt_ctor_SBreak(brk_val));
    } else if (_t802.tag == Token_KwContinue) {
#line 892 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 893 "src/parser.tr"
        Parser_expect_newline(self);
#line 894 "src/parser.tr"
        return box_stmt(Stmt_make_SContinue());
    } else if (_t802.tag == Token_KwRaise) {
#line 896 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 897 "src/parser.tr"
        Expr* e = Parser_parse_expr(self);
#line 898 "src/parser.tr"
        Parser_expect_newline(self);
#line 899 "src/parser.tr"
        return box_stmt(Stmt_ctor_SRaise(e));
    } else if (_t802.tag == Token_KwAsm) {
#line 901 "src/parser.tr"
        return Parser_parse_asm_stmt(self);
    } else if (_t802.tag == Token_KwSpawn) {
#line 903 "src/parser.tr"
        return Parser_parse_spawn_stmt(self);
    } else if (_t802.tag == Token_KwTaskGroup) {
#line 905 "src/parser.tr"
        return Parser_parse_taskgroup_stmt(self);
    } else if (_t802.tag == Token_KwGpu) {
#line 907 "src/parser.tr"
        return Parser_parse_gpu_stmt(self);
    } else if (_t802.tag == Token_KwIf) {
#line 909 "src/parser.tr"
        return Parser_parse_if_stmt(self);
    } else if (_t802.tag == Token_KwWhile) {
#line 911 "src/parser.tr"
        return Parser_parse_while_stmt(self);
    } else if (_t802.tag == Token_KwLoop) {
#line 913 "src/parser.tr"
        return Parser_parse_loop_stmt(self);
    } else if (_t802.tag == Token_KwFor) {
#line 915 "src/parser.tr"
        return Parser_parse_for_stmt(self);
    } else if (_t802.tag == Token_KwMatch) {
#line 917 "src/parser.tr"
        return Parser_parse_match_stmt(self);
    } else if (_t802.tag == Token_KwMut) {
#line 919 "src/parser.tr"
        return Parser_parse_let_stmt(self, true);
    } else if (_t802.tag == Token_KwShared) {
#line 921 "src/parser.tr"
        return Parser_parse_shared_let_stmt(self);
    } else if (_t802.tag == Token_KwConst) {
#line 923 "src/parser.tr"
        return Parser_parse_const_let_stmt(self);
    } else if (_t802.tag == Token_KwUnsafe) {
#line 925 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 926 "src/parser.tr"
        __auto_type _t805 = Parser_peek(self);
        if (_t805.tag == Token_Colon) {
#line 928 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t805;
#line 930 "src/parser.tr"
            /* pass */
        }
#line 931 "src/parser.tr"
        __auto_type body = Parser_parse_block(self);
#line 932 "src/parser.tr"
        Stmt* _trret17 = box_stmt(Stmt_ctor_SUnsafe(body));
        return _trret17;
    } else if (_t802.tag == Token_KwDefer) {
#line 935 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 936 "src/parser.tr"
        Stmt* deferred = Parser_parse_stmt(self);
#line 937 "src/parser.tr"
        return box_stmt(Stmt_ctor_SDefer(deferred));
    } else if (_t802.tag == Token_KwWith) {
#line 939 "src/parser.tr"
        return Parser_parse_with_stmt(self);
    } else if (_t802.tag == Token_KwTry) {
#line 941 "src/parser.tr"
        return Parser_parse_try_stmt(self);
    } else if (_t802.tag == Token_KwAssert) {
#line 943 "src/parser.tr"
        return Parser_parse_assert_stmt(self);
    } else if (_t802.tag == Token_KwFrom) {
#line 946 "src/parser.tr"
        Parser_parse_from_import(self);
#line 947 "src/parser.tr"
        return box_stmt(Stmt_make_SPass());
    } else if (_t802.tag == Token_KwImport) {
#line 949 "src/parser.tr"
        Parser_parse_import(self);
#line 950 "src/parser.tr"
        return box_stmt(Stmt_make_SPass());
    } else if (_t802.tag == Token_KwClass) {
#line 956 "src/parser.tr"
        return box_stmt(Stmt_ctor_SLocalDecl(Parser_parse_decl(self)));
    } else if (_t802.tag == Token_KwEnum) {
#line 958 "src/parser.tr"
        return box_stmt(Stmt_ctor_SLocalDecl(Parser_parse_decl(self)));
    } else if (_t802.tag == Token_KwInterface) {
#line 960 "src/parser.tr"
        return box_stmt(Stmt_ctor_SLocalDecl(Parser_parse_decl(self)));
    } else if (_t802.tag == Token_KwExtend) {
#line 962 "src/parser.tr"
        return box_stmt(Stmt_ctor_SLocalDecl(Parser_parse_decl(self)));
    } else if (_t802.tag == Token_KwDef) {
#line 964 "src/parser.tr"
        long long _ldline = Parser_cur_line(self);
#line 965 "src/parser.tr"
        FunctionDef* _ldf = Parser_parse_function_def(self, false);
#line 966 "src/parser.tr"
        _ldf->line = _ldline;
#line 967 "src/parser.tr"
        Stmt* _trret18 = box_stmt(Stmt_ctor_SLocalDecl(box_decl(Decl_ctor_DFunction(_ldf))));
        return _trret18;
    } else if (1) {
        __auto_type _ = _t802;
#line 969 "src/parser.tr"
        /* pass */
    }
#line 970 "src/parser.tr"
    __auto_type _t806 = Parser_peek(self);
    if (_t806.tag == Token_Ident) {
        __auto_type cs_nm = _t806.data.Ident.name;
#line 972 "src/parser.tr"
        if (_tr_str_eqv((cs_nm), (_tr_str_lit_len("type", 4LL)))) {
#line 976 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 977 "src/parser.tr"
            TrStr _ta_name = Parser_consume_ident(self);
#line 978 "src/parser.tr"
            if (({ __auto_type _ord_t807 = (Parser_peek(self)); __auto_type _wr = ((_ord_t807.tag == Token_make_Eq().tag)); _wr; })) {
#line 979 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 980 "src/parser.tr"
                AstType* _ta_ty = Parser_parse_type(self);
#line 981 "src/parser.tr"
                Parser_expect_newline(self);
#line 982 "src/parser.tr"
                Stmt* _trret19 = box_stmt(Stmt_make_SPass());
                _tr_str_release(_ta_name);
                return _trret19;
            }
            _tr_str_release(_ta_name);
        }
#line 983 "src/parser.tr"
        if (_tr_str_eqv((cs_nm), (_tr_str_lit_len("chan_select", 11LL)))) {
#line 984 "src/parser.tr"
            Stmt* _trret20 = Parser_parse_chan_select_stmt(self);
            return _trret20;
        }
#line 985 "src/parser.tr"
        if (_tr_str_eqv((cs_nm), (_tr_str_lit_len("var", 3LL)))) {
#line 992 "src/parser.tr"
            long long _var_save = self->pos;
#line 993 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 994 "src/parser.tr"
            __auto_type _t808 = Parser_peek(self);
            if (_t808.tag == Token_Ident) {
                __auto_type _ = _t808.data.Ident.name;
#line 996 "src/parser.tr"
                Stmt* _trret21 = Parser_parse_assign_or_expr_stmt(self);
                return _trret21;
            } else if (1) {
                __auto_type _ = _t808;
#line 998 "src/parser.tr"
                self->pos = _var_save;
            }
        }
    } else if (1) {
        __auto_type _ = _t806;
        /* pass */
    }
#line 1000 "src/parser.tr"
    return Parser_parse_assign_or_expr_stmt(self);
}

__attribute__((hot)) Stmt* Parser_parse_try_stmt(Parser* self) {
#line 1003 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1004 "src/parser.tr"
    __auto_type _t809 = Parser_peek(self);
    if (_t809.tag == Token_Colon) {
#line 1006 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t809;
#line 1008 "src/parser.tr"
        /* pass */
    }
#line 1009 "src/parser.tr"
    __auto_type try_body = Parser_parse_block(self);
#line 1010 "src/parser.tr"
    List_ptr* catches = (void*)List_ptr_new();
#line 1011 "src/parser.tr"
    while (({ __auto_type _ord_t810 = (Parser_peek(self)); __auto_type _wr = ((_ord_t810.tag == Token_make_KwExcept().tag)); _wr; })) {
#line 1012 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1013 "src/parser.tr"
        AstType** err_type = (AstType**)(0LL);
#line 1014 "src/parser.tr"
        TrStr err_name = _tr_str_lit_len("", 0LL);
#line 1015 "src/parser.tr"
        if (({ __auto_type _ord_t811 = (Parser_peek(self)); __auto_type _wr = ((_ord_t811.tag != Token_make_Colon().tag)); _wr; })) {
#line 1017 "src/parser.tr"
            bool is_bare_var = false;
#line 1018 "src/parser.tr"
            __auto_type _t812 = Parser_peek(self);
            if (_t812.tag == Token_Ident) {
                __auto_type _ = _t812.data.Ident.name;
#line 1020 "src/parser.tr"
                long long save_pos = self->pos;
#line 1021 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1022 "src/parser.tr"
                if (({ __auto_type _ord_t813 = (Parser_peek(self)); __auto_type _wr = ((_ord_t813.tag == Token_make_Colon().tag)); _wr; })) {
#line 1023 "src/parser.tr"
                    is_bare_var = true;
                }
#line 1024 "src/parser.tr"
                self->pos = save_pos;
            } else if (1) {
                __auto_type _ = _t812;
#line 1026 "src/parser.tr"
                /* pass */
            }
#line 1027 "src/parser.tr"
            if (is_bare_var) {
#line 1028 "src/parser.tr"
                TrStr _strtmp_t814 = Parser_consume_ident(self);
                _tr_str_release(err_name);
                err_name = _strtmp_t814;
            } else {
#line 1030 "src/parser.tr"
                err_type = box_asttype(Parser_parse_type(self));
#line 1031 "src/parser.tr"
                if (({ __auto_type _ord_t815 = (Parser_peek(self)); __auto_type _wr = ((_ord_t815.tag == Token_make_KwAs().tag)); _wr; })) {
#line 1032 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 1033 "src/parser.tr"
                    TrStr _strtmp_t816 = Parser_consume_ident(self);
                    _tr_str_release(err_name);
                    err_name = _strtmp_t816;
                }
            }
        }
#line 1034 "src/parser.tr"
        __auto_type _t817 = Parser_peek(self);
        if (_t817.tag == Token_Colon) {
#line 1036 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t817;
#line 1038 "src/parser.tr"
            /* pass */
        }
#line 1039 "src/parser.tr"
        Block* body = Parser_parse_block(self);
#line 1040 "src/parser.tr"
        CatchClause* c = CatchClause_init(err_name, (Block**)(0LL));
#line 1041 "src/parser.tr"
        { /* unsafe block */
#line 1042 "src/parser.tr"
            Block** body_ptr = ((Block**)_tr_c_calloc((size_t)(1LL), sizeof(Block*)));
#line 1043 "src/parser.tr"
            (*body_ptr = body);
#line 1044 "src/parser.tr"
            c->body = body_ptr;
        }
#line 1045 "src/parser.tr"
        c->err_type = err_type;
#line 1046 "src/parser.tr"
        { /* unsafe block */
#line 1047 "src/parser.tr"
            CatchClause** c_ptr = ((CatchClause**)_tr_c_calloc((size_t)(1LL), sizeof(CatchClause*)));
#line 1048 "src/parser.tr"
            (*c_ptr = c);
#line 1049 "src/parser.tr"
            List_ptr_append(catches, c_ptr);
        }
        _tr_str_release(err_name);
    }
#line 1051 "src/parser.tr"
    Block* finally_b = Block_init();
#line 1052 "src/parser.tr"
    if (({ __auto_type _ord_t818 = (Parser_peek(self)); __auto_type _wr = ((_ord_t818.tag == Token_make_KwFinally().tag)); _wr; })) {
#line 1053 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1054 "src/parser.tr"
        __auto_type _t819 = Parser_peek(self);
        if (_t819.tag == Token_Colon) {
#line 1056 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t819;
#line 1058 "src/parser.tr"
            /* pass */
        }
#line 1059 "src/parser.tr"
        finally_b = Parser_parse_block(self);
    } else if ((catches->len == 0LL)) {
#line 1061 "src/parser.tr"
        Parser_emit_diag(self, _tr_str_lit_len("'try' block has no 'except' or 'finally' clause", 47LL), _tr_str_lit_len("add 'except:' (or 'except Type as e:') after the try block, or a 'finally:' block.", 82LL));
    }
#line 1062 "src/parser.tr"
    Stmt* _trret22 = box_stmt(Stmt_ctor_STry(try_body, catches, finally_b));
    return _trret22;
}

__attribute__((hot)) Stmt* Parser_parse_assert_stmt(Parser* self) {
#line 1065 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1066 "src/parser.tr"
    __auto_type cond = Parser_parse_expr(self);
#line 1067 "src/parser.tr"
    Expr* msg = (Expr*)(0LL);
#line 1068 "src/parser.tr"
    if (({ __auto_type _ord_t820 = (Parser_peek(self)); __auto_type _wr = ((_ord_t820.tag == Token_make_Comma().tag)); _wr; })) {
#line 1069 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1070 "src/parser.tr"
        msg = Parser_parse_expr(self);
    }
#line 1071 "src/parser.tr"
    Parser_expect_newline(self);
#line 1072 "src/parser.tr"
    return box_stmt(Stmt_ctor_SAssert(cond, msg));
}

__attribute__((hot)) Stmt* Parser_parse_with_stmt(Parser* self) {
#line 1075 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1076 "src/parser.tr"
    List_ptr* items = (void*)List_ptr_new();
#line 1077 "src/parser.tr"
    List_TrStr* aliases = (void*)List_TrStr_new();
#line 1078 "src/parser.tr"
    bool going = true;
#line 1079 "src/parser.tr"
    while (going) {
#line 1080 "src/parser.tr"
        Expr* item_e = Parser_parse_expr(self);
#line 1081 "src/parser.tr"
        TrStr alias = _tr_str_lit_len("", 0LL);
#line 1083 "src/parser.tr"
        if ((((unsigned long long)(item_e)) != ((unsigned long long)(0LL)))) {
#line 1084 "src/parser.tr"
            __auto_type _t821 = (*item_e);
            if (_t821.tag == Expr_ECast) {
                __auto_type cast_inner = _t821.data.ECast.expr;
__auto_type cast_ty_ptr = _t821.data.ECast.ty;
#line 1086 "src/parser.tr"
                if ((((unsigned long long)(cast_ty_ptr)) != ((unsigned long long)(0LL)))) {
#line 1087 "src/parser.tr"
                    TrStr _strtmp_t822 = _tr_str_retain((*cast_ty_ptr)->name);
                    _tr_str_release(alias);
                    alias = _strtmp_t822;
                }
#line 1088 "src/parser.tr"
                item_e = cast_inner;
            } else if (1) {
                __auto_type _ = _t821;
                /* pass */
            }
        }
#line 1090 "src/parser.tr"
        List_ptr_append(items, item_e);
#line 1091 "src/parser.tr"
        List_TrStr_append(aliases, alias);
#line 1092 "src/parser.tr"
        if (({ __auto_type _ord_t823 = (Parser_peek(self)); __auto_type _wr = ((_ord_t823.tag == Token_make_Comma().tag)); _wr; })) {
#line 1093 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else {
#line 1095 "src/parser.tr"
            going = false;
        }
        _tr_str_release(alias);
    }
#line 1096 "src/parser.tr"
    __auto_type _t824 = Parser_peek(self);
    if (_t824.tag == Token_Colon) {
#line 1098 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t824;
#line 1100 "src/parser.tr"
        /* pass */
    }
#line 1101 "src/parser.tr"
    Block* body = Parser_parse_block(self);
#line 1102 "src/parser.tr"
    Stmt* _trret23 = box_stmt(Stmt_ctor_SWith(items, aliases, body));
    return _trret23;
}

__attribute__((hot)) Stmt* Parser_parse_asm_stmt(Parser* self) {
#line 1105 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1106 "src/parser.tr"
    __auto_type _t825 = Parser_peek(self);
    if (_t825.tag == Token_LParen) {
#line 1108 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t825;
#line 1110 "src/parser.tr"
        /* pass */
    }
#line 1111 "src/parser.tr"
    List_TrStr* parts = (void*)List_TrStr_new();
#line 1113 "src/parser.tr"
    bool reading = true;
#line 1114 "src/parser.tr"
    while (reading) {
#line 1115 "src/parser.tr"
        __auto_type _t826 = Parser_peek(self);
        if (_t826.tag == Token_StrLit) {
            __auto_type s = _t826.data.StrLit.val;
#line 1117 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1118 "src/parser.tr"
            List_TrStr_append(parts, s);
#line 1119 "src/parser.tr"
            __auto_type _t827 = Parser_peek(self);
            if (_t827.tag == Token_Comma) {
#line 1121 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t827;
                reading = false;
            }
        } else if (1) {
            __auto_type _ = _t826;
            reading = false;
        }
    }
#line 1124 "src/parser.tr"
    __auto_type _t828 = Parser_peek(self);
    if (_t828.tag == Token_RParen) {
#line 1126 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t828;
#line 1128 "src/parser.tr"
        /* pass */
    }
#line 1129 "src/parser.tr"
    Parser_expect_newline(self);
#line 1130 "src/parser.tr"
    TrStr code = _tr_str_lit_len("", 0LL);
#line 1131 "src/parser.tr"
    TrStr outs = _tr_str_lit_len("", 0LL);
#line 1132 "src/parser.tr"
    TrStr ins = _tr_str_lit_len("", 0LL);
#line 1133 "src/parser.tr"
    TrStr clob = _tr_str_lit_len("", 0LL);
#line 1134 "src/parser.tr"
    if ((parts->len > 0LL)) {
#line 1134 "src/parser.tr"
        TrStr _strtmp_t829 = List_TrStr_get(parts, 0LL);
        _tr_str_release(code);
        code = _strtmp_t829;
    }
#line 1135 "src/parser.tr"
    if ((parts->len > 1LL)) {
#line 1135 "src/parser.tr"
        TrStr _strtmp_t830 = List_TrStr_get(parts, 1LL);
        _tr_str_release(outs);
        outs = _strtmp_t830;
    }
#line 1136 "src/parser.tr"
    if ((parts->len > 2LL)) {
#line 1136 "src/parser.tr"
        TrStr _strtmp_t831 = List_TrStr_get(parts, 2LL);
        _tr_str_release(ins);
        ins = _strtmp_t831;
    }
#line 1137 "src/parser.tr"
    if ((parts->len > 3LL)) {
#line 1137 "src/parser.tr"
        TrStr _strtmp_t832 = List_TrStr_get(parts, 3LL);
        _tr_str_release(clob);
        clob = _strtmp_t832;
    }
#line 1138 "src/parser.tr"
    Stmt* _trret24 = box_stmt(Stmt_ctor_SAsm(code, outs, ins, clob));
    List_TrStr_free(parts);
    _tr_str_release(code);
    _tr_str_release(outs);
    _tr_str_release(ins);
    _tr_str_release(clob);
    return _trret24;
}

__attribute__((hot)) Stmt* Parser_parse_spawn_stmt(Parser* self) {
#line 1141 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1142 "src/parser.tr"
    __auto_type e = Parser_parse_expr(self);
#line 1143 "src/parser.tr"
    Parser_expect_newline(self);
#line 1144 "src/parser.tr"
    return box_stmt(Stmt_ctor_SSpawn(e));
}

__attribute__((hot)) Stmt* Parser_parse_taskgroup_stmt(Parser* self) {
#line 1147 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1148 "src/parser.tr"
    __auto_type _t833 = Parser_peek(self);
    if (_t833.tag == Token_Colon) {
#line 1150 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t833;
#line 1152 "src/parser.tr"
        /* pass */
    }
#line 1153 "src/parser.tr"
    __auto_type body = Parser_parse_block(self);
#line 1154 "src/parser.tr"
    Stmt* _trret25 = box_stmt(Stmt_ctor_STaskGroup(body));
    return _trret25;
}

__attribute__((hot)) Stmt* Parser_parse_chan_select_stmt(Parser* self) {
#line 1162 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1163 "src/parser.tr"
    if (({ __auto_type _ord_t834 = (Parser_peek(self)); __auto_type _wr = ((_ord_t834.tag == Token_make_Colon().tag)); _wr; })) {
#line 1163 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 1164 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1165 "src/parser.tr"
    if (({ __auto_type _ord_t835 = (Parser_peek(self)); __auto_type _wr = ((_ord_t835.tag == Token_make_Indent().tag)); _wr; })) {
#line 1165 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 1166 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1167 "src/parser.tr"
    List_ptr* cases = (void*)List_ptr_new();
#line 1168 "src/parser.tr"
    bool going = true;
#line 1169 "src/parser.tr"
    while (going) {
#line 1170 "src/parser.tr"
        __auto_type _t836 = Parser_peek(self);
        if (_t836.tag == Token_KwCase) {
#line 1172 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1174 "src/parser.tr"
            long long arm_kind = (-1LL);
#line 1175 "src/parser.tr"
            TrStr var_nm = _tr_str_lit_len("", 0LL);
#line 1176 "src/parser.tr"
            Expr* chan_e = (Expr*)(0LL);
#line 1177 "src/parser.tr"
            Expr* val_e = (Expr*)(0LL);
#line 1178 "src/parser.tr"
            Expr* timeout_e = (Expr*)(0LL);
#line 1180 "src/parser.tr"
            __auto_type _t837 = Parser_peek(self);
            if (_t837.tag == Token_Ident) {
                __auto_type arm_nm = _t837.data.Ident.name;
#line 1182 "src/parser.tr"
                if (_tr_str_eqv((arm_nm), (_tr_str_lit_len("default", 7LL)))) {
#line 1183 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 1184 "src/parser.tr"
                    if (({ __auto_type _ord_t838 = (Parser_peek(self)); __auto_type _wr = ((_ord_t838.tag == Token_make_Colon().tag)); _wr; })) {
#line 1184 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    }
#line 1185 "src/parser.tr"
                    arm_kind = 3LL;
                } else if (_tr_str_eqv((arm_nm), (_tr_str_lit_len("timeout", 7LL)))) {
#line 1188 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 1189 "src/parser.tr"
                    if (({ __auto_type _ord_t839 = (Parser_peek(self)); __auto_type _wr = ((_ord_t839.tag == Token_make_LParen().tag)); _wr; })) {
#line 1189 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    }
#line 1190 "src/parser.tr"
                    timeout_e = Parser_parse_expr(self);
#line 1191 "src/parser.tr"
                    if (({ __auto_type _ord_t840 = (Parser_peek(self)); __auto_type _wr = ((_ord_t840.tag == Token_make_RParen().tag)); _wr; })) {
#line 1191 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    }
#line 1192 "src/parser.tr"
                    if (({ __auto_type _ord_t841 = (Parser_peek(self)); __auto_type _wr = ((_ord_t841.tag == Token_make_Colon().tag)); _wr; })) {
#line 1192 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    }
#line 1193 "src/parser.tr"
                    arm_kind = 2LL;
                } else {
#line 1197 "src/parser.tr"
                    long long saved = self->pos;
#line 1198 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 1199 "src/parser.tr"
                    __auto_type _t842 = Parser_peek(self);
                    if (_t842.tag == Token_Eq) {
#line 1202 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
#line 1203 "src/parser.tr"
                        chan_e = Parser_parse_expr(self);
#line 1204 "src/parser.tr"
                        if (({ __auto_type _ord_t843 = (Parser_peek(self)); __auto_type _wr = ((_ord_t843.tag == Token_make_Colon().tag)); _wr; })) {
#line 1204 "src/parser.tr"
                            self->pos = (self->pos + 1LL);
                        }
#line 1205 "src/parser.tr"
                        TrStr _strtmp_t844 = _tr_str_retain(arm_nm);
                        _tr_str_release(var_nm);
                        var_nm = _strtmp_t844;
#line 1206 "src/parser.tr"
                        arm_kind = 0LL;
                    } else if (1) {
                        __auto_type _ = _t842;
#line 1209 "src/parser.tr"
                        self->pos = saved;
#line 1210 "src/parser.tr"
                        chan_e = Parser_parse_expr(self);
#line 1211 "src/parser.tr"
                        if (({ __auto_type _ord_t845 = (Parser_peek(self)); __auto_type _wr = ((_ord_t845.tag == Token_make_Colon().tag)); _wr; })) {
#line 1211 "src/parser.tr"
                            self->pos = (self->pos + 1LL);
                        }
#line 1212 "src/parser.tr"
                        arm_kind = 1LL;
                    }
                }
            } else if (1) {
                __auto_type _ = _t837;
#line 1215 "src/parser.tr"
                chan_e = Parser_parse_expr(self);
#line 1216 "src/parser.tr"
                if (({ __auto_type _ord_t846 = (Parser_peek(self)); __auto_type _wr = ((_ord_t846.tag == Token_make_Colon().tag)); _wr; })) {
#line 1216 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                }
#line 1217 "src/parser.tr"
                arm_kind = 1LL;
            }
#line 1218 "src/parser.tr"
            Block* arm_body = Parser_parse_block(self);
#line 1219 "src/parser.tr"
            { /* unsafe block */
#line 1220 "src/parser.tr"
                ChanSelectArm** arm_p = ((ChanSelectArm**)_tr_c_calloc((size_t)(1LL), sizeof(ChanSelectArm*)));
#line 1221 "src/parser.tr"
                if ((arm_kind == 0LL)) {
#line 1222 "src/parser.tr"
                    (*arm_p = ChanSelectArm_init_recv(chan_e, var_nm, arm_body));
                } else if ((arm_kind == 1LL)) {
#line 1224 "src/parser.tr"
                    (*arm_p = ChanSelectArm_init_send(chan_e, (Expr*)(0LL), arm_body));
                } else if ((arm_kind == 2LL)) {
#line 1226 "src/parser.tr"
                    (*arm_p = ChanSelectArm_init_timeout(timeout_e, arm_body));
                } else {
#line 1228 "src/parser.tr"
                    (*arm_p = ChanSelectArm_init_default(arm_body));
                }
#line 1229 "src/parser.tr"
                List_ptr_append(cases, arm_p);
            }
            _tr_str_release(var_nm);
        } else if ((_t836.tag == Token_Dedent || _t836.tag == Token_Eof)) {
#line 1231 "src/parser.tr"
            going = false;
        } else if (_t836.tag == Token_Newline) {
#line 1233 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t836;
#line 1235 "src/parser.tr"
            going = false;
        }
    }
#line 1236 "src/parser.tr"
    if (({ __auto_type _ord_t847 = (Parser_peek(self)); __auto_type _wr = ((_ord_t847.tag == Token_make_Dedent().tag)); _wr; })) {
#line 1236 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 1237 "src/parser.tr"
    return box_stmt(Stmt_ctor_SChanSelect(cases));
}

__attribute__((hot)) Stmt* Parser_parse_gpu_stmt(Parser* self) {
#line 1240 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1241 "src/parser.tr"
    __auto_type _t848 = Parser_peek(self);
    if (_t848.tag == Token_Colon) {
#line 1243 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t848;
#line 1245 "src/parser.tr"
        /* pass */
    }
#line 1246 "src/parser.tr"
    __auto_type body = Parser_parse_block(self);
#line 1247 "src/parser.tr"
    Stmt* _trret26 = box_stmt(Stmt_ctor_SGpuBlock(body));
    return _trret26;
}

__attribute__((hot)) Stmt* Parser_parse_let_stmt(Parser* self, bool is_mut) {
#line 1250 "src/parser.tr"
    if (is_mut) {
#line 1251 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 1253 "src/parser.tr"
    if (({ __auto_type _ord_t849 = (Parser_peek(self)); __auto_type _wr = ((_ord_t849.tag == Token_make_LParen().tag)); _wr; })) {
#line 1254 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1255 "src/parser.tr"
        List_TrStr* pnames = (void*)List_TrStr_new();
#line 1256 "src/parser.tr"
        ({ TrStr _at_t850 = (Parser_consume_ident(self)); List_TrStr_append(pnames, _at_t850); _tr_str_release(_at_t850); });
#line 1257 "src/parser.tr"
        while (({ __auto_type _ord_t851 = (Parser_peek(self)); __auto_type _wr = ((_ord_t851.tag == Token_make_Comma().tag)); _wr; })) {
#line 1258 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1259 "src/parser.tr"
            if (({ __auto_type _ord_t852 = (Parser_peek(self)); __auto_type _wr = ((_ord_t852.tag == Token_make_RParen().tag)); _wr; })) {
#line 1259 "src/parser.tr"
                break;
            }
#line 1260 "src/parser.tr"
            ({ TrStr _at_t853 = (Parser_consume_ident(self)); List_TrStr_append(pnames, _at_t853); _tr_str_release(_at_t853); });
        }
#line 1261 "src/parser.tr"
        if (({ __auto_type _ord_t854 = (Parser_peek(self)); __auto_type _wr = ((_ord_t854.tag == Token_make_RParen().tag)); _wr; })) {
#line 1261 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1262 "src/parser.tr"
        if (({ __auto_type _ord_t855 = (Parser_peek(self)); __auto_type _wr = ((_ord_t855.tag == Token_make_Eq().tag)); _wr; })) {
#line 1262 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1263 "src/parser.tr"
        Expr* pval = Parser_parse_expr(self);
#line 1264 "src/parser.tr"
        Parser_expect_newline(self);
#line 1265 "src/parser.tr"
        return box_stmt(Stmt_ctor_SMultiLet(pnames, is_mut, pval));
    }
#line 1266 "src/parser.tr"
    TrStr name = Parser_consume_ident(self);
#line 1268 "src/parser.tr"
    if (({ __auto_type _ord_t856 = (Parser_peek(self)); __auto_type _wr = ((_ord_t856.tag == Token_make_Comma().tag)); _wr; })) {
#line 1269 "src/parser.tr"
        List_TrStr* names = (void*)List_TrStr_new();
#line 1270 "src/parser.tr"
        List_TrStr_append(names, name);
#line 1271 "src/parser.tr"
        while (({ __auto_type _ord_t857 = (Parser_peek(self)); __auto_type _wr = ((_ord_t857.tag == Token_make_Comma().tag)); _wr; })) {
#line 1272 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1273 "src/parser.tr"
            ({ TrStr _at_t858 = (Parser_consume_ident(self)); List_TrStr_append(names, _at_t858); _tr_str_release(_at_t858); });
        }
#line 1274 "src/parser.tr"
        __auto_type _t859 = Parser_peek(self);
        if (_t859.tag == Token_Eq) {
#line 1276 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t859;
#line 1278 "src/parser.tr"
            /* pass */
        }
#line 1279 "src/parser.tr"
        Expr* val_ptr = Parser_parse_expr(self);
#line 1280 "src/parser.tr"
        Parser_expect_newline(self);
#line 1281 "src/parser.tr"
        Stmt* _trret27 = box_stmt(Stmt_ctor_SMultiLet(names, is_mut, val_ptr));
        _tr_str_release(name);
        return _trret27;
    }
#line 1282 "src/parser.tr"
    AstType** ty_ptr = (AstType**)(0LL);
#line 1283 "src/parser.tr"
    __auto_type _t860 = Parser_peek(self);
    if (_t860.tag == Token_Colon) {
#line 1285 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1286 "src/parser.tr"
        __auto_type ty = Parser_parse_type(self);
#line 1287 "src/parser.tr"
        ty_ptr = box_asttype(ty);
    } else if (1) {
        __auto_type _ = _t860;
#line 1289 "src/parser.tr"
        /* pass */
    }
#line 1290 "src/parser.tr"
    Expr* val_ptr = (Expr*)(0LL);
#line 1291 "src/parser.tr"
    __auto_type _t861 = Parser_peek(self);
    if (_t861.tag == Token_Eq) {
#line 1293 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1294 "src/parser.tr"
        val_ptr = Parser_parse_expr(self);
    } else if (1) {
        __auto_type _ = _t861;
#line 1296 "src/parser.tr"
        /* pass */
    }
#line 1297 "src/parser.tr"
    if (((((unsigned long long)(ty_ptr)) == ((unsigned long long)(0LL))) && (((unsigned long long)(val_ptr)) == ((unsigned long long)(0LL))))) {
#line 1298 "src/parser.tr"
        ({ TrStr _at_t862 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("variable '", 10LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' has neither a type nor an initial value", 41LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t863 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("write 'mut ", 11LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": Type' or 'mut ", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" = value'.", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_prev(self, _at_t862, _at_t863); _tr_str_release(_at_t862); _tr_str_release(_at_t863); });
    }
#line 1299 "src/parser.tr"
    Parser_expect_newline(self);
#line 1300 "src/parser.tr"
    Stmt* _trret28 = box_stmt(Stmt_ctor_SLet(name, Ownership_make_Own(), is_mut, false, false, ty_ptr, val_ptr));
    _tr_str_release(name);
    return _trret28;
}

__attribute__((hot)) Stmt* Parser_parse_shared_let_stmt(Parser* self) {
#line 1303 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1304 "src/parser.tr"
    TrStr name = Parser_consume_ident(self);
#line 1305 "src/parser.tr"
    AstType** ty_ptr = (AstType**)(0LL);
#line 1306 "src/parser.tr"
    __auto_type _t864 = Parser_peek(self);
    if (_t864.tag == Token_Colon) {
#line 1308 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1309 "src/parser.tr"
        __auto_type ty = Parser_parse_type(self);
#line 1310 "src/parser.tr"
        ty_ptr = box_asttype(ty);
    } else if (1) {
        __auto_type _ = _t864;
#line 1312 "src/parser.tr"
        /* pass */
    }
#line 1313 "src/parser.tr"
    Expr* val_ptr = (Expr*)(0LL);
#line 1314 "src/parser.tr"
    __auto_type _t865 = Parser_peek(self);
    if (_t865.tag == Token_Eq) {
#line 1316 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1317 "src/parser.tr"
        val_ptr = Parser_parse_expr(self);
    } else if (1) {
        __auto_type _ = _t865;
#line 1319 "src/parser.tr"
        /* pass */
    }
#line 1320 "src/parser.tr"
    Parser_expect_newline(self);
#line 1321 "src/parser.tr"
    Stmt* _trret29 = box_stmt(Stmt_ctor_SLet(name, Ownership_make_Shared(), true, false, true, ty_ptr, val_ptr));
    _tr_str_release(name);
    return _trret29;
}

__attribute__((hot)) Stmt* Parser_parse_const_let_stmt(Parser* self) {
#line 1324 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1325 "src/parser.tr"
    TrStr name = Parser_consume_ident(self);
#line 1326 "src/parser.tr"
    AstType** ty_ptr = (AstType**)(0LL);
#line 1327 "src/parser.tr"
    __auto_type _t866 = Parser_peek(self);
    if (_t866.tag == Token_Colon) {
#line 1329 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1330 "src/parser.tr"
        __auto_type ty = Parser_parse_type(self);
#line 1331 "src/parser.tr"
        ty_ptr = box_asttype(ty);
    } else if (1) {
        __auto_type _ = _t866;
#line 1333 "src/parser.tr"
        /* pass */
    }
#line 1334 "src/parser.tr"
    Expr* val_ptr = (Expr*)(0LL);
#line 1335 "src/parser.tr"
    __auto_type _t867 = Parser_peek(self);
    if (_t867.tag == Token_Eq) {
#line 1337 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1338 "src/parser.tr"
        val_ptr = Parser_parse_expr(self);
    } else if (1) {
        __auto_type _ = _t867;
#line 1340 "src/parser.tr"
        /* pass */
    }
#line 1341 "src/parser.tr"
    Parser_expect_newline(self);
#line 1342 "src/parser.tr"
    Stmt* _trret30 = box_stmt(Stmt_ctor_SLet(name, Ownership_make_Own(), false, true, false, ty_ptr, val_ptr));
    _tr_str_release(name);
    return _trret30;
}

__attribute__((hot)) void Parser_require_colon_after_cond(Parser* self, TrStr kw) {
#line 1346 "src/parser.tr"
    long long _cc_ln = Parser_cur_line(self);
#line 1347 "src/parser.tr"
    if (((self->pos > 0LL) && ((self->pos - 1LL) < self->lines->len))) {
#line 1347 "src/parser.tr"
        _cc_ln = List_i64_get(self->lines, (self->pos - 1LL));
    }
#line 1348 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1349 "src/parser.tr"
    __auto_type _t868 = Parser_peek(self);
    if (_t868.tag == Token_Colon) {
#line 1351 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t868;
#line 1353 "src/parser.tr"
        ({ TrStr _at_t869 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("expected ':' after the condition of '", 37LL)), (kw))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t870 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("write '", 7LL)), (kw))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" condition:' followed by an indented block.", 43LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_at(self, _cc_ln, 0LL, _at_t869, _at_t870); _tr_str_release(_at_t869); _tr_str_release(_at_t870); });
    }
}

__attribute__((hot)) Stmt* Parser_parse_if_stmt(Parser* self) {
#line 1356 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1357 "src/parser.tr"
    __auto_type cond = Parser_parse_expr(self);
#line 1358 "src/parser.tr"
    Parser_require_colon_after_cond(self, _tr_str_lit_len("if", 2LL));
#line 1359 "src/parser.tr"
    __auto_type then_b = Parser_parse_block(self);
#line 1360 "src/parser.tr"
    List_ptr* elifs = (void*)List_ptr_new();
#line 1361 "src/parser.tr"
    Block* else_b = Block_init();
#line 1362 "src/parser.tr"
    bool going = true;
#line 1363 "src/parser.tr"
    while (going) {
#line 1364 "src/parser.tr"
        going = false;
#line 1365 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1366 "src/parser.tr"
        __auto_type _t871 = Parser_peek(self);
        if (_t871.tag == Token_KwElif) {
#line 1368 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1369 "src/parser.tr"
            __auto_type ec = Parser_parse_expr(self);
#line 1370 "src/parser.tr"
            Parser_require_colon_after_cond(self, _tr_str_lit_len("elif", 4LL));
#line 1371 "src/parser.tr"
            __auto_type eb = Parser_parse_block(self);
#line 1372 "src/parser.tr"
            { /* unsafe block */
#line 1373 "src/parser.tr"
                Block** eb_ptr = ((Block**)_tr_c_calloc((size_t)(1LL), sizeof(Block*)));
#line 1374 "src/parser.tr"
                (*eb_ptr = eb);
#line 1375 "src/parser.tr"
                List_ptr_append(elifs, ElifClause_init(ec, eb_ptr));
            }
#line 1376 "src/parser.tr"
            going = true;
        } else if (_t871.tag == Token_KwElse) {
#line 1378 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1379 "src/parser.tr"
            Parser_skip_newlines(self);
#line 1380 "src/parser.tr"
            __auto_type _t872 = Parser_peek(self);
            if (_t872.tag == Token_Colon) {
#line 1382 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t872;
#line 1384 "src/parser.tr"
                /* pass */
            }
#line 1385 "src/parser.tr"
            else_b = Parser_parse_block(self);
        } else if (1) {
            __auto_type _ = _t871;
#line 1387 "src/parser.tr"
            /* pass */
        }
    }
#line 1388 "src/parser.tr"
    Stmt* _trret31 = box_stmt(Stmt_ctor_SIf(cond, then_b, elifs, else_b));
    return _trret31;
}

__attribute__((hot)) Stmt* Parser_parse_while_stmt(Parser* self) {
#line 1391 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1392 "src/parser.tr"
    __auto_type cond = Parser_parse_expr(self);
#line 1393 "src/parser.tr"
    Parser_require_colon_after_cond(self, _tr_str_lit_len("while", 5LL));
#line 1394 "src/parser.tr"
    __auto_type body = Parser_parse_block(self);
#line 1395 "src/parser.tr"
    Stmt* _trret32 = box_stmt(Stmt_ctor_SWhile(cond, body, (void*)List_ptr_new()));
    return _trret32;
}

__attribute__((hot)) Stmt* Parser_parse_loop_stmt(Parser* self) {
#line 1399 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1400 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1401 "src/parser.tr"
    if (({ __auto_type _ord_t873 = (Parser_peek(self)); __auto_type _wr = ((_ord_t873.tag == Token_make_Colon().tag)); _wr; })) {
#line 1401 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 1402 "src/parser.tr"
    Block* body = Parser_parse_block(self);
#line 1403 "src/parser.tr"
    Stmt* _trret33 = ({ __auto_type _ord_t874 = (box_expr(Expr_ctor_ELitBool(true))); __auto_type _ordc_t876 = ((void*)List_ptr_new()); __auto_type _wr = (box_stmt(Stmt_ctor_SWhile(_ord_t874, body, _ordc_t876))); _wr; });
    return _trret33;
}

__attribute__((hot)) Stmt* Parser_parse_for_stmt(Parser* self) {
#line 1406 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1409 "src/parser.tr"
    bool for_is_ref = false;
#line 1410 "src/parser.tr"
    if (({ __auto_type _ord_t877 = (Parser_peek(self)); __auto_type _wr = ((_ord_t877.tag == Token_make_KwMut().tag)); _wr; })) {
#line 1411 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1412 "src/parser.tr"
        TrStr _mr = Parser_consume_ident(self);
#line 1413 "src/parser.tr"
        for_is_ref = true;
        _tr_str_release(_mr);
    }
#line 1414 "src/parser.tr"
    TrStr var = Parser_consume_ident(self);
#line 1415 "src/parser.tr"
    if (((!for_is_ref) && _tr_str_eqv((var), (_tr_str_lit_len("ref", 3LL))))) {
#line 1416 "src/parser.tr"
        __auto_type _t878 = Parser_peek(self);
        if (_t878.tag == Token_KwIn) {
            /* pass */
        } else if (_t878.tag == Token_Comma) {
            /* pass */
        } else if (1) {
            __auto_type _ = _t878;
#line 1420 "src/parser.tr"
            for_is_ref = true;
#line 1421 "src/parser.tr"
            TrStr _strtmp_t879 = Parser_consume_ident(self);
            _tr_str_release(var);
            var = _strtmp_t879;
        }
    }
#line 1423 "src/parser.tr"
    if (({ __auto_type _ord_t880 = (Parser_peek(self)); __auto_type _wr = ((_ord_t880.tag == Token_make_Comma().tag)); _wr; })) {
#line 1424 "src/parser.tr"
        List_TrStr* unpack_vars = (void*)List_TrStr_new();
#line 1425 "src/parser.tr"
        List_TrStr_append(unpack_vars, var);
#line 1426 "src/parser.tr"
        while (({ __auto_type _ord_t881 = (Parser_peek(self)); __auto_type _wr = ((_ord_t881.tag == Token_make_Comma().tag)); _wr; })) {
#line 1427 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1428 "src/parser.tr"
            ({ TrStr _at_t882 = (Parser_consume_ident(self)); List_TrStr_append(unpack_vars, _at_t882); _tr_str_release(_at_t882); });
        }
#line 1429 "src/parser.tr"
        if (({ __auto_type _ord_t883 = (Parser_peek(self)); __auto_type _wr = ((_ord_t883.tag == Token_make_KwIn().tag)); _wr; })) {
#line 1429 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1430 "src/parser.tr"
        Expr* fu_iter = Parser_parse_expr(self);
#line 1431 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1432 "src/parser.tr"
        if (({ __auto_type _ord_t884 = (Parser_peek(self)); __auto_type _wr = ((_ord_t884.tag == Token_make_Colon().tag)); _wr; })) {
#line 1432 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1433 "src/parser.tr"
        Block* fu_body = Parser_parse_block(self);
#line 1434 "src/parser.tr"
        Stmt* _trret34 = box_stmt(Stmt_ctor_SForUnpack(unpack_vars, fu_iter, fu_body));
        _tr_str_release(var);
        return _trret34;
    }
#line 1435 "src/parser.tr"
    __auto_type _t885 = Parser_peek(self);
    if (_t885.tag == Token_KwIn) {
#line 1437 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t885;
#line 1439 "src/parser.tr"
        /* pass */
    }
#line 1440 "src/parser.tr"
    __auto_type iter_e = Parser_parse_expr(self);
#line 1441 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1442 "src/parser.tr"
    __auto_type _t886 = Parser_peek(self);
    if (_t886.tag == Token_Colon) {
#line 1444 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t886;
#line 1446 "src/parser.tr"
        /* pass */
    }
#line 1447 "src/parser.tr"
    __auto_type body = Parser_parse_block(self);
#line 1448 "src/parser.tr"
    Stmt* _trret35 = box_stmt(Stmt_ctor_SFor(var, iter_e, body, (void*)List_ptr_new(), for_is_ref));
    _tr_str_release(var);
    return _trret35;
}

__attribute__((hot)) Stmt* Parser_parse_match_stmt(Parser* self) {
#line 1451 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1452 "src/parser.tr"
    __auto_type subj = Parser_parse_expr(self);
#line 1453 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1454 "src/parser.tr"
    __auto_type _t887 = Parser_peek(self);
    if (_t887.tag == Token_Colon) {
#line 1456 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t887;
#line 1458 "src/parser.tr"
        /* pass */
    }
#line 1459 "src/parser.tr"
    List_ptr* arms = Parser_parse_match_arms(self);
#line 1460 "src/parser.tr"
    return box_stmt(Stmt_ctor_SMatch(subj, arms));
}

__attribute__((hot)) List_ptr* Parser_parse_match_arms(Parser* self) {
#line 1465 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1466 "src/parser.tr"
    __auto_type _t888 = Parser_peek(self);
    if (_t888.tag == Token_Indent) {
#line 1468 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t888;
#line 1470 "src/parser.tr"
        /* pass */
    }
#line 1471 "src/parser.tr"
    List_ptr* arms = (void*)List_ptr_new();
#line 1472 "src/parser.tr"
    bool going = true;
#line 1473 "src/parser.tr"
    while (going) {
#line 1474 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1475 "src/parser.tr"
        __auto_type _t889 = Parser_peek(self);
        if ((_t889.tag == Token_Dedent || _t889.tag == Token_Eof || _t889.tag == Token_RParen || _t889.tag == Token_RBracket || _t889.tag == Token_RBrace)) {
#line 1480 "src/parser.tr"
            going = false;
        } else if (1) {
            __auto_type _ = _t889;
#line 1482 "src/parser.tr"
            /* pass */
        }
#line 1483 "src/parser.tr"
        if (going) {
#line 1484 "src/parser.tr"
            Pattern pat = Parser_parse_pattern(self);
#line 1485 "src/parser.tr"
            if (({ __auto_type _ord_t890 = (Parser_peek(self)); __auto_type _wr = ((_ord_t890.tag == Token_make_Pipe().tag)); _wr; })) {
#line 1486 "src/parser.tr"
                List_Pattern* or_pats = (void*)List_Pattern_new();
#line 1487 "src/parser.tr"
                List_Pattern_append(or_pats, pat);
#line 1488 "src/parser.tr"
                while (({ __auto_type _ord_t891 = (Parser_peek(self)); __auto_type _wr = ((_ord_t891.tag == Token_make_Pipe().tag)); _wr; })) {
#line 1489 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 1490 "src/parser.tr"
                    List_Pattern_append(or_pats, Parser_parse_pattern(self));
                }
#line 1491 "src/parser.tr"
                pat = Pattern_ctor_POr(or_pats);
            }
#line 1493 "src/parser.tr"
            Expr* guard_expr = (Expr*)(0LL);
#line 1494 "src/parser.tr"
            if (({ __auto_type _ord_t892 = (Parser_peek(self)); __auto_type _wr = ((_ord_t892.tag == Token_make_KwIf().tag)); _wr; })) {
#line 1495 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1496 "src/parser.tr"
                guard_expr = Parser_parse_expr(self);
            }
#line 1497 "src/parser.tr"
            __auto_type _t893 = Parser_peek(self);
            if (_t893.tag == Token_Colon) {
#line 1499 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t893;
#line 1501 "src/parser.tr"
                /* pass */
            }
#line 1502 "src/parser.tr"
            Block* arm_block = Block_init();
#line 1503 "src/parser.tr"
            bool is_block_arm = false;
#line 1504 "src/parser.tr"
            __auto_type _t894 = Parser_peek(self);
            if ((_t894.tag == Token_Newline || _t894.tag == Token_Indent)) {
#line 1506 "src/parser.tr"
                arm_block = Parser_parse_block(self);
#line 1507 "src/parser.tr"
                is_block_arm = true;
            } else if (1) {
                __auto_type _ = _t894;
#line 1509 "src/parser.tr"
                /* pass */
            }
#line 1510 "src/parser.tr"
            if ((!is_block_arm)) {
#line 1511 "src/parser.tr"
                Block_push(arm_block, Parser_parse_stmt(self));
            }
#line 1512 "src/parser.tr"
            Block** ab_ptr = (Block**)(0LL);
#line 1513 "src/parser.tr"
            { /* unsafe block */
#line 1514 "src/parser.tr"
                ab_ptr = ((Block**)_tr_c_calloc((size_t)(1LL), sizeof(Block*)));
#line 1515 "src/parser.tr"
                (*ab_ptr = arm_block);
            }
#line 1516 "src/parser.tr"
            MatchArm* new_arm = MatchArm_init(pat, ab_ptr);
#line 1517 "src/parser.tr"
            new_arm->guard = guard_expr;
#line 1518 "src/parser.tr"
            List_ptr_append(arms, _tr_obj_retain(new_arm));
            _tr_obj_release(new_arm, _trdrop_MatchArm);
        }
    }
#line 1519 "src/parser.tr"
    __auto_type _t895 = Parser_peek(self);
    if (_t895.tag == Token_Dedent) {
#line 1521 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t895;
#line 1523 "src/parser.tr"
        /* pass */
    }
#line 1524 "src/parser.tr"
    return arms;
}

__attribute__((hot)) Pattern Parser_parse_pattern(Parser* self) {
#line 1527 "src/parser.tr"
    __auto_type _t896 = Parser_peek(self);
    if (_t896.tag == Token_KwCase) {
#line 1529 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t896;
#line 1531 "src/parser.tr"
        /* pass */
    }
#line 1532 "src/parser.tr"
    __auto_type _t897 = Parser_peek(self);
    if (_t897.tag == Token_Ident) {
        __auto_type type_name = _t897.data.Ident.name;
#line 1534 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1535 "src/parser.tr"
        __auto_type _t898 = Parser_peek(self);
        if (_t898.tag == Token_Dot) {
#line 1537 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1538 "src/parser.tr"
            TrStr variant = Parser_consume_ident(self);
#line 1539 "src/parser.tr"
            __auto_type _t899 = Parser_peek(self);
            if (_t899.tag == Token_LParen) {
#line 1541 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1542 "src/parser.tr"
                List_TrStr* fields = (void*)List_TrStr_new();
#line 1543 "src/parser.tr"
                List_Pattern* subs = (void*)List_Pattern_new();
#line 1544 "src/parser.tr"
                bool nested = false;
#line 1545 "src/parser.tr"
                while ((({ __auto_type _ord_t900 = (Parser_peek(self)); __auto_type _wr = ((_ord_t900.tag != Token_make_RParen().tag)); _wr; }) && ({ __auto_type _ord_t901 = (Parser_peek(self)); __auto_type _wr = ((_ord_t901.tag != Token_make_Eof().tag)); _wr; }))) {
#line 1546 "src/parser.tr"
                    long long sp_start = self->pos;
#line 1547 "src/parser.tr"
                    Pattern sp = Parser_parse_sub_pattern(self);
#line 1548 "src/parser.tr"
                    if ((self->pos == sp_start)) {
#line 1550 "src/parser.tr"
                        Parser_emit_diag(self, _tr_str_lit_len("unexpected token in a variant pattern", 37LL), _tr_str_lit_len("a payload position takes a name to bind, `_`, a literal or a nested variant pattern, e.g. `case Result.Err(m):`.", 112LL));
#line 1551 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    } else {
#line 1553 "src/parser.tr"
                        __auto_type _t902 = sp;
                        if (_t902.tag == Pattern_PBind) {
                            __auto_type fname = _t902.data.PBind.name;
                            List_TrStr_append(fields, fname);
                        } else if (1) {
                            __auto_type _ = _t902;
#line 1556 "src/parser.tr"
                            nested = true;
#line 1557 "src/parser.tr"
                            List_TrStr_append(fields, _tr_str_lit_len("_", 1LL));
                        }
#line 1558 "src/parser.tr"
                        List_Pattern_append(subs, sp);
                    }
#line 1559 "src/parser.tr"
                    if (({ __auto_type _ord_t903 = (Parser_peek(self)); __auto_type _wr = ((_ord_t903.tag == Token_make_Comma().tag)); _wr; })) {
#line 1560 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    }
                }
#line 1561 "src/parser.tr"
                if (({ __auto_type _ord_t904 = (Parser_peek(self)); __auto_type _wr = ((_ord_t904.tag == Token_make_RParen().tag)); _wr; })) {
#line 1562 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                }
#line 1563 "src/parser.tr"
                if (nested) {
#line 1564 "src/parser.tr"
                    List_TrStr_free(fields);
                    return Pattern_ctor_PVariantNested(type_name, variant, subs);
                }
#line 1565 "src/parser.tr"
                if ((fields->len == 1LL)) {
#line 1566 "src/parser.tr"
                    return ({ TrStr _at_t905 = (List_TrStr_get(fields, 0LL)); __auto_type _wr = (Pattern_ctor_PVariantBind(type_name, variant, _at_t905)); _tr_str_release(_at_t905); _wr; });
                }
#line 1567 "src/parser.tr"
                return Pattern_ctor_PVariantBindMany(type_name, variant, fields);
            } else if (1) {
                __auto_type _ = _t899;
#line 1569 "src/parser.tr"
                /* pass */
            }
#line 1570 "src/parser.tr"
            return Pattern_ctor_PVariant(type_name, variant);
        } else if (1) {
            __auto_type _ = _t898;
#line 1572 "src/parser.tr"
            /* pass */
        }
#line 1573 "src/parser.tr"
        return Pattern_ctor_PBind(type_name);
    } else if (_t897.tag == Token_IntLit) {
        __auto_type v = _t897.data.IntLit.val;
#line 1575 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1576 "src/parser.tr"
        return Pattern_ctor_PLitInt(v);
    } else if (_t897.tag == Token_KwTrue) {
#line 1578 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1579 "src/parser.tr"
        return Pattern_ctor_PLitBool(true);
    } else if (_t897.tag == Token_KwFalse) {
#line 1581 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1582 "src/parser.tr"
        return Pattern_ctor_PLitBool(false);
    } else if (_t897.tag == Token_StrLit) {
        __auto_type s = _t897.data.StrLit.val;
__auto_type blen = _t897.data.StrLit.blen;
#line 1584 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1585 "src/parser.tr"
        return Pattern_ctor_PLitStr(s, blen);
    } else if (1) {
        __auto_type _ = _t897;
#line 1587 "src/parser.tr"
        /* pass */
    }
#line 1588 "src/parser.tr"
    return Pattern_make_PWild();
}

__attribute__((hot)) Pattern Parser_parse_sub_pattern(Parser* self) {
#line 1594 "src/parser.tr"
    __auto_type _t906 = Parser_peek(self);
    if (_t906.tag == Token_Ident) {
        __auto_type _ = _t906.data.Ident.name;
#line 1596 "src/parser.tr"
        if ((((self->pos + 1LL) < self->tokens->len) && ({ __auto_type _ord_t907 = (List_Token_get(self->tokens, (self->pos + 1LL))); __auto_type _wr = ((_ord_t907.tag == Token_make_Dot().tag)); _wr; }))) {
#line 1597 "src/parser.tr"
            return Parser_parse_pattern(self);
        }
#line 1598 "src/parser.tr"
        TrStr nm = Parser_consume_ident(self);
#line 1599 "src/parser.tr"
        return Pattern_ctor_PBind(nm);
    } else if (_t906.tag == Token_Minus) {
#line 1601 "src/parser.tr"
        if (((self->pos + 1LL) < self->tokens->len)) {
#line 1602 "src/parser.tr"
            __auto_type _t908 = List_Token_get(self->tokens, (self->pos + 1LL));
            if (_t908.tag == Token_IntLit) {
                __auto_type nv = _t908.data.IntLit.val;
#line 1604 "src/parser.tr"
                self->pos = (self->pos + 2LL);
#line 1605 "src/parser.tr"
                return Pattern_ctor_PLitInt((0LL - nv));
            } else if (1) {
                __auto_type _ = _t908;
                /* pass */
            }
        }
#line 1607 "src/parser.tr"
        return Pattern_make_PWild();
    } else if (_t906.tag == Token_IntLit) {
        __auto_type _ = _t906.data.IntLit.val;
        return Parser_parse_pattern(self);
    } else if (_t906.tag == Token_StrLit) {
        return Parser_parse_pattern(self);
    } else if (_t906.tag == Token_KwTrue) {
        return Parser_parse_pattern(self);
    } else if (_t906.tag == Token_KwFalse) {
        return Parser_parse_pattern(self);
    } else if (1) {
        __auto_type _ = _t906;
        /* pass */
    }
#line 1613 "src/parser.tr"
    TrStr nm2 = Parser_consume_ident(self);
#line 1614 "src/parser.tr"
    if ((!_tr_str_eqv((nm2), (_tr_str_lit_len("", 0LL))))) {
#line 1614 "src/parser.tr"
        return Pattern_ctor_PBind(nm2);
    }
#line 1615 "src/parser.tr"
    _tr_str_release(nm2);
    return Pattern_make_PWild();
}

__attribute__((hot)) bool Parser__ast_simple(Parser* self, Expr* e) {
#line 1619 "src/parser.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 1619 "src/parser.tr"
        return true;
    }
#line 1620 "src/parser.tr"
    __auto_type _t909 = (*e);
    if (_t909.tag == Expr_EIdent) {
        __auto_type _ = _t909.data.EIdent.name;
        return true;
    } else if (_t909.tag == Expr_ELitInt) {
        __auto_type _ = _t909.data.ELitInt.val;
        return true;
    } else if (_t909.tag == Expr_ELitStr) {
        return true;
    } else if (_t909.tag == Expr_ELitBool) {
        __auto_type _ = _t909.data.ELitBool.val;
        return true;
    } else if (_t909.tag == Expr_EPropAccess) {
        __auto_type o = _t909.data.EPropAccess.obj;
        return Parser__ast_simple(self, o);
    } else if (_t909.tag == Expr_EIndex) {
        __auto_type o = _t909.data.EIndex.obj;
__auto_type i = _t909.data.EIndex._tr_v_index;
        return (Parser__ast_simple(self, o) && Parser__ast_simple(self, i));
    } else if (_t909.tag == Expr_EBinOp) {
        __auto_type a = _t909.data.EBinOp.left;
__auto_type b = _t909.data.EBinOp.right;
        return (Parser__ast_simple(self, a) && Parser__ast_simple(self, b));
    } else if (_t909.tag == Expr_EUnaryOp) {
        __auto_type a = _t909.data.EUnaryOp.expr;
        return Parser__ast_simple(self, a);
    } else if (1) {
        __auto_type _ = _t909;
        return false;
    }
}

__attribute__((hot)) Stmt* Parser_mk_aug(Parser* self, Expr* lhs, TrStr op, Expr* rhs) {
#line 1636 "src/parser.tr"
    Stmt* plain = box_stmt(Stmt_ctor_SAssign(lhs, box_expr(Expr_ctor_EBinOp(op, lhs, rhs))));
#line 1637 "src/parser.tr"
    List_ptr* stmts = (void*)List_ptr_new();
#line 1638 "src/parser.tr"
    __auto_type _t910 = (*lhs);
    if (_t910.tag == Expr_EIndex) {
        __auto_type o = _t910.data.EIndex.obj;
__auto_type i = _t910.data.EIndex._tr_v_index;
#line 1640 "src/parser.tr"
        if ((Parser__ast_simple(self, o) && Parser__ast_simple(self, i))) {
#line 1640 "src/parser.tr"
            List_ptr_free(stmts);
            return plain;
        }
#line 1641 "src/parser.tr"
        Expr* o2 = o;
#line 1642 "src/parser.tr"
        Expr* i2 = i;
#line 1643 "src/parser.tr"
        if ((!Parser__ast_simple(self, o))) {
#line 1644 "src/parser.tr"
            self->aug_ctr = (self->aug_ctr + 1LL);
#line 1645 "src/parser.tr"
            TrStr on = ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(self->aug_ctr)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("_aug", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
#line 1646 "src/parser.tr"
            ({ __auto_type _ord_t911 = (Ownership_make_Own()); __auto_type _ord_t912 = ((AstType**)(0LL)); List_ptr_append(stmts, box_stmt(Stmt_ctor_SLet(on, _ord_t911, true, false, false, _ord_t912, o))); });
#line 1647 "src/parser.tr"
            o2 = box_expr(Expr_ctor_EIdent(on));
            _tr_str_release(on);
        }
#line 1648 "src/parser.tr"
        if ((!Parser__ast_simple(self, i))) {
#line 1649 "src/parser.tr"
            self->aug_ctr = (self->aug_ctr + 1LL);
#line 1650 "src/parser.tr"
            TrStr inm = ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(self->aug_ctr)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("_aug", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
#line 1651 "src/parser.tr"
            ({ __auto_type _ord_t913 = (Ownership_make_Own()); __auto_type _ord_t914 = ((AstType**)(0LL)); List_ptr_append(stmts, box_stmt(Stmt_ctor_SLet(inm, _ord_t913, true, false, false, _ord_t914, i))); });
#line 1652 "src/parser.tr"
            i2 = box_expr(Expr_ctor_EIdent(inm));
            _tr_str_release(inm);
        }
#line 1653 "src/parser.tr"
        Expr* t_node = box_expr(Expr_ctor_EIndex(o2, i2));
#line 1654 "src/parser.tr"
        Expr* r_node = box_expr(Expr_ctor_EIndex(o2, i2));
#line 1655 "src/parser.tr"
        List_ptr_append(stmts, box_stmt(Stmt_ctor_SAssign(t_node, box_expr(Expr_ctor_EBinOp(op, r_node, rhs)))));
    } else if (_t910.tag == Expr_EPropAccess) {
        __auto_type o = _t910.data.EPropAccess.obj;
__auto_type f = _t910.data.EPropAccess.prop;
#line 1657 "src/parser.tr"
        if (Parser__ast_simple(self, o)) {
#line 1657 "src/parser.tr"
            Stmt* _trret36 = plain;
            List_ptr_free(stmts);
            return _trret36;
        }
#line 1658 "src/parser.tr"
        self->aug_ctr = (self->aug_ctr + 1LL);
#line 1659 "src/parser.tr"
        TrStr pn = ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(self->aug_ctr)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("_aug", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
#line 1660 "src/parser.tr"
        ({ __auto_type _ord_t915 = (Ownership_make_Own()); __auto_type _ord_t916 = ((AstType**)(0LL)); List_ptr_append(stmts, box_stmt(Stmt_ctor_SLet(pn, _ord_t915, true, false, false, _ord_t916, o))); });
#line 1661 "src/parser.tr"
        Expr* o3 = box_expr(Expr_ctor_EIdent(pn));
#line 1662 "src/parser.tr"
        Expr* t_node2 = box_expr(Expr_ctor_EPropAccess(o3, f));
#line 1663 "src/parser.tr"
        Expr* r_node2 = box_expr(Expr_ctor_EPropAccess(o3, f));
#line 1664 "src/parser.tr"
        List_ptr_append(stmts, box_stmt(Stmt_ctor_SAssign(t_node2, box_expr(Expr_ctor_EBinOp(op, r_node2, rhs)))));
        _tr_str_release(pn);
    } else if (1) {
        __auto_type _ = _t910;
        List_ptr_free(stmts);
        return plain;
    }
#line 1666 "src/parser.tr"
    Block* blk = Block_init();
#line 1667 "src/parser.tr"
    long long si = 0LL;
#line 1668 "src/parser.tr"
    while ((si < stmts->len)) {
#line 1669 "src/parser.tr"
        ({ __auto_type _ord_t917 = (((Stmt*)List_ptr_get(stmts, si))); List_ptr_append(blk->stmts, _ord_t917); });
#line 1670 "src/parser.tr"
        si = (si + 1LL);
    }
#line 1671 "src/parser.tr"
    Stmt* _trret37 = ({ __auto_type _ord_t918 = (box_expr(Expr_ctor_ELitBool(true))); __auto_type _ordc_t920 = ((void*)List_ptr_new()); __auto_type _ord_t921 = (Block_init()); __auto_type _wr = (box_stmt(Stmt_ctor_SIf(_ord_t918, blk, _ordc_t920, _ord_t921))); _wr; });
    List_ptr_free(stmts);
    return _trret37;
}

__attribute__((hot)) List_ptr* Parser_parse_comp_generators(Parser* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1675 "src/parser.tr"
    List_ptr* generators = (void*)List_ptr_new();
#line 1676 "src/parser.tr"
    while (({ __auto_type _ord_t922 = (Parser_peek(self)); __auto_type _wr = ((_ord_t922.tag == Token_make_KwFor().tag)); _wr; })) {
#line 1677 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1678 "src/parser.tr"
        TrStr target = Parser_consume_ident(self);
#line 1679 "src/parser.tr"
        __auto_type _t923 = Parser_peek(self);
        if (_t923.tag == Token_KwIn) {
#line 1681 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t923;
#line 1683 "src/parser.tr"
            /* pass */
        }
#line 1684 "src/parser.tr"
        Expr* iter = Parser_parse_or_expr(self);
#line 1685 "src/parser.tr"
        List_ptr* ifs = (void*)List_ptr_new();
#line 1686 "src/parser.tr"
        while (({ __auto_type _ord_t924 = (Parser_peek(self)); __auto_type _wr = ((_ord_t924.tag == Token_make_KwIf().tag)); _wr; })) {
#line 1687 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1688 "src/parser.tr"
            List_ptr_append(ifs, Parser_parse_or_expr(self));
        }
#line 1689 "src/parser.tr"
        Comprehension* c = Comprehension_init(target, iter);
#line 1690 "src/parser.tr"
        { void* _cfn_t926 = (void*)(((List_ptr*)_tr_coll_retain(ifs))); void* _cfo_t926 = (void*)(c->ifs); c->ifs = (List_ptr*)_cfn_t926; _tr_ar_coll(_cfo_t926, ({ static const _TrDropDesc _tdd_t925 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t925; })); }
#line 1691 "src/parser.tr"
        { /* unsafe block */
#line 1692 "src/parser.tr"
            Comprehension** c_ptr = ((Comprehension**)_tr_c_calloc((size_t)(1LL), sizeof(Comprehension*)));
#line 1693 "src/parser.tr"
            (*c_ptr = c);
#line 1694 "src/parser.tr"
            List_ptr_append(generators, c_ptr);
        }
        _tr_str_release(target);
        List_ptr_free(ifs);
    }
#line 1695 "src/parser.tr"
    return generators;
}

__attribute__((hot)) Expr* Parser_desugar_collection_comp(Parser* self, Expr* key, Expr* val, List_ptr* gens) {
#line 1700 "src/parser.tr"
    TrStr tmp = ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(self->pos)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("__comp", 6LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
#line 1701 "src/parser.tr"
    Stmt* body_stmt = box_stmt(Stmt_make_SPass());
#line 1702 "src/parser.tr"
    Expr* empty = box_expr(Expr_ctor_ESet((void*)List_ptr_new()));
#line 1703 "src/parser.tr"
    if ((((unsigned long long)(val)) != ((unsigned long long)(0LL)))) {
#line 1704 "src/parser.tr"
        empty = ({ __auto_type _ordc_t928 = ((void*)List_ptr_new()); __auto_type _ordc_t930 = ((void*)List_ptr_new()); __auto_type _wr = (box_expr(Expr_ctor_EDict(_ordc_t928, _ordc_t930))); _wr; });
#line 1705 "src/parser.tr"
        body_stmt = box_stmt(Stmt_ctor_SAssign(box_expr(Expr_ctor_EIndex(box_expr(Expr_ctor_EIdent(tmp)), key)), val));
    } else {
#line 1707 "src/parser.tr"
        List_ptr* margs = (void*)List_ptr_new();
#line 1708 "src/parser.tr"
        List_ptr_append(margs, key);
#line 1709 "src/parser.tr"
        body_stmt = box_stmt(Stmt_ctor_SExpr(box_expr(Expr_ctor_EMethodCall(box_expr(Expr_ctor_EIdent(tmp)), _tr_str_lit_len("add", 3LL), margs))));
    }
#line 1710 "src/parser.tr"
    long long gi = (gens->len - 1LL);
#line 1711 "src/parser.tr"
    while ((gi >= 0LL)) {
#line 1712 "src/parser.tr"
        Comprehension* g = (*((Comprehension**)List_ptr_get(gens, gi)));
#line 1713 "src/parser.tr"
        Block* inner = Block_init();
#line 1714 "src/parser.tr"
        Block_push(inner, body_stmt);
#line 1715 "src/parser.tr"
        Stmt* cur = box_stmt(Stmt_make_SPass());
#line 1716 "src/parser.tr"
        long long ci = (g->ifs->len - 1LL);
#line 1717 "src/parser.tr"
        Block* guarded = inner;
#line 1718 "src/parser.tr"
        while ((ci >= 0LL)) {
#line 1719 "src/parser.tr"
            Block* outer = Block_init();
#line 1720 "src/parser.tr"
            ({ __auto_type _ord_t931 = (((Expr*)List_ptr_get(g->ifs, ci))); __auto_type _ordc_t933 = ((void*)List_ptr_new()); __auto_type _ord_t934 = (Block_init()); Block_push(outer, box_stmt(Stmt_ctor_SIf(_ord_t931, guarded, _ordc_t933, _ord_t934))); });
#line 1721 "src/parser.tr"
            guarded = outer;
#line 1722 "src/parser.tr"
            ci = (ci - 1LL);
        }
#line 1723 "src/parser.tr"
        cur = ({ __auto_type _ord_t935 = (g->target); __auto_type _ord_t936 = (g->iter); __auto_type _ordc_t938 = ((void*)List_ptr_new()); __auto_type _wr = (box_stmt(Stmt_ctor_SFor(_ord_t935, _ord_t936, guarded, _ordc_t938, false))); _wr; });
#line 1724 "src/parser.tr"
        body_stmt = cur;
#line 1725 "src/parser.tr"
        gi = (gi - 1LL);
    }
#line 1726 "src/parser.tr"
    Block* blk = Block_init();
#line 1727 "src/parser.tr"
    ({ __auto_type _ord_t939 = (Ownership_make_Own()); __auto_type _ord_t940 = ((AstType**)(0LL)); Block_push(blk, box_stmt(Stmt_ctor_SLet(tmp, _ord_t939, true, false, false, _ord_t940, empty))); });
#line 1728 "src/parser.tr"
    Block_push(blk, body_stmt);
#line 1729 "src/parser.tr"
    Block_push(blk, box_stmt(Stmt_ctor_SExpr(box_expr(Expr_ctor_EIdent(tmp)))));
#line 1730 "src/parser.tr"
    Expr* _trret38 = box_expr(Expr_ctor_EDo(blk));
    _tr_str_release(tmp);
    return _trret38;
}

__attribute__((hot)) Stmt* Parser_parse_assign_or_expr_stmt(Parser* self) {
#line 1733 "src/parser.tr"
    __auto_type lhs = Parser_parse_expr(self);
#line 1735 "src/parser.tr"
    if (({ __auto_type _ord_t941 = (Parser_peek(self)); __auto_type _wr = ((_ord_t941.tag == Token_make_Comma().tag)); _wr; })) {
#line 1736 "src/parser.tr"
        __auto_type _t942 = (*lhs);
        if (_t942.tag == Expr_EIdent) {
            __auto_type mn0 = _t942.data.EIdent.name;
#line 1738 "src/parser.tr"
            List_TrStr* mnames = (void*)List_TrStr_new();
#line 1739 "src/parser.tr"
            List_TrStr_append(mnames, mn0);
#line 1740 "src/parser.tr"
            while (({ __auto_type _ord_t943 = (Parser_peek(self)); __auto_type _wr = ((_ord_t943.tag == Token_make_Comma().tag)); _wr; })) {
#line 1741 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1742 "src/parser.tr"
                ({ TrStr _at_t944 = (Parser_consume_ident(self)); List_TrStr_append(mnames, _at_t944); _tr_str_release(_at_t944); });
            }
#line 1743 "src/parser.tr"
            if (({ __auto_type _ord_t945 = (Parser_peek(self)); __auto_type _wr = ((_ord_t945.tag == Token_make_Eq().tag)); _wr; })) {
#line 1744 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1745 "src/parser.tr"
                Expr* mrhs = Parser_parse_expr(self);
#line 1746 "src/parser.tr"
                if (({ __auto_type _ord_t946 = (Parser_peek(self)); __auto_type _wr = ((_ord_t946.tag == Token_make_Comma().tag)); _wr; })) {
#line 1747 "src/parser.tr"
                    List_ptr* mitems = (void*)List_ptr_new();
#line 1748 "src/parser.tr"
                    List_ptr_append(mitems, mrhs);
#line 1749 "src/parser.tr"
                    while (({ __auto_type _ord_t947 = (Parser_peek(self)); __auto_type _wr = ((_ord_t947.tag == Token_make_Comma().tag)); _wr; })) {
#line 1750 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
#line 1751 "src/parser.tr"
                        List_ptr_append(mitems, Parser_parse_expr(self));
                    }
#line 1752 "src/parser.tr"
                    mrhs = box_expr(Expr_ctor_ETuple(mitems));
                }
#line 1753 "src/parser.tr"
                Parser_expect_newline(self);
#line 1754 "src/parser.tr"
                Stmt* _trret39 = box_stmt(Stmt_ctor_SMultiLet(mnames, false, mrhs));
                return _trret39;
            }
        } else if (1) {
            __auto_type _ = _t942;
            /* pass */
        }
    }
#line 1756 "src/parser.tr"
    __auto_type _t948 = Parser_peek(self);
    if (_t948.tag == Token_Colon) {
#line 1759 "src/parser.tr"
        __auto_type _t949 = (*lhs);
        if (_t949.tag == Expr_EIdent) {
            __auto_type name = _t949.data.EIdent.name;
#line 1761 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1762 "src/parser.tr"
            AstType* ty = Parser_parse_type(self);
#line 1763 "src/parser.tr"
            Expr* val = (Expr*)(0LL);
#line 1764 "src/parser.tr"
            if (({ __auto_type _ord_t950 = (Parser_peek(self)); __auto_type _wr = ((_ord_t950.tag == Token_make_Eq().tag)); _wr; })) {
#line 1765 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1766 "src/parser.tr"
                val = Parser_parse_expr(self);
            }
#line 1767 "src/parser.tr"
            Parser_expect_newline(self);
#line 1768 "src/parser.tr"
            Stmt* _trret40 = ({ __auto_type _ord_t951 = (Ownership_make_Own()); __auto_type _ord_t952 = (box_asttype(ty)); __auto_type _wr = (box_stmt(Stmt_ctor_SLet(name, _ord_t951, false, false, false, _ord_t952, val))); _wr; });
            return _trret40;
        } else if (1) {
            __auto_type _ = _t949;
            /* pass */
        }
    } else if (_t948.tag == Token_Eq) {
#line 1771 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1772 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1773 "src/parser.tr"
        Parser_expect_newline(self);
#line 1774 "src/parser.tr"
        return box_stmt(Stmt_ctor_SAssign(lhs, rhs));
    } else if (_t948.tag == Token_PlusEq) {
#line 1776 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1777 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1778 "src/parser.tr"
        Parser_expect_newline(self);
#line 1779 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("+", 1LL), rhs);
    } else if (_t948.tag == Token_MinusEq) {
#line 1781 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1782 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1783 "src/parser.tr"
        Parser_expect_newline(self);
#line 1784 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("-", 1LL), rhs);
    } else if (_t948.tag == Token_StarEq) {
#line 1786 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1787 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1788 "src/parser.tr"
        Parser_expect_newline(self);
#line 1789 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("*", 1LL), rhs);
    } else if (_t948.tag == Token_SlashEq) {
#line 1791 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1792 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1793 "src/parser.tr"
        Parser_expect_newline(self);
#line 1794 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("/", 1LL), rhs);
    } else if (_t948.tag == Token_PercentEq) {
#line 1796 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1797 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1798 "src/parser.tr"
        Parser_expect_newline(self);
#line 1799 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("%", 1LL), rhs);
    } else if (_t948.tag == Token_FloorDivEq) {
#line 1801 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1802 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1803 "src/parser.tr"
        Parser_expect_newline(self);
#line 1804 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("//", 2LL), rhs);
    } else if (_t948.tag == Token_StarStarEq) {
#line 1806 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1807 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1808 "src/parser.tr"
        Parser_expect_newline(self);
#line 1809 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("**", 2LL), rhs);
    } else if (_t948.tag == Token_AmpEq) {
#line 1811 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1812 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1813 "src/parser.tr"
        Parser_expect_newline(self);
#line 1814 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("&", 1LL), rhs);
    } else if (_t948.tag == Token_PipeEq) {
#line 1816 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1817 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1818 "src/parser.tr"
        Parser_expect_newline(self);
#line 1819 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("|", 1LL), rhs);
    } else if (_t948.tag == Token_CaretEq) {
#line 1821 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1822 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1823 "src/parser.tr"
        Parser_expect_newline(self);
#line 1824 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("^", 1LL), rhs);
    } else if (_t948.tag == Token_LtLtEq) {
#line 1826 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1827 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1828 "src/parser.tr"
        Parser_expect_newline(self);
#line 1829 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("<<", 2LL), rhs);
    } else if (_t948.tag == Token_GtGtEq) {
#line 1831 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1832 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1833 "src/parser.tr"
        Parser_expect_newline(self);
#line 1834 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len(">>", 2LL), rhs);
    } else if (1) {
        __auto_type _ = _t948;
#line 1836 "src/parser.tr"
        /* pass */
    }
#line 1837 "src/parser.tr"
    Parser_expect_newline(self);
#line 1838 "src/parser.tr"
    return box_stmt(Stmt_ctor_SExpr(lhs));
}

__attribute__((hot)) Expr* Parser_parse_expr(Parser* self) {
#line 1844 "src/parser.tr"
    if (({ __auto_type _ord_t953 = (Parser_peek(self)); __auto_type _wr = ((_ord_t953.tag == Token_make_KwDo().tag)); _wr; })) {
#line 1845 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1846 "src/parser.tr"
        if (({ __auto_type _ord_t954 = (Parser_peek(self)); __auto_type _wr = ((_ord_t954.tag == Token_make_Colon().tag)); _wr; })) {
#line 1846 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1847 "src/parser.tr"
        Block* do_body = Parser_parse_block(self);
#line 1848 "src/parser.tr"
        Expr* _trret41 = box_expr(Expr_ctor_EDo(do_body));
        return _trret41;
    }
#line 1855 "src/parser.tr"
    if (({ __auto_type _ord_t955 = (Parser_peek(self)); __auto_type _wr = ((_ord_t955.tag == Token_make_KwIf().tag)); _wr; })) {
#line 1856 "src/parser.tr"
        return Parser_parse_if_expr(self);
    }
#line 1860 "src/parser.tr"
    if (({ __auto_type _ord_t956 = (Parser_peek(self)); __auto_type _wr = ((_ord_t956.tag == Token_make_KwMatch().tag)); _wr; })) {
#line 1861 "src/parser.tr"
        return Parser_parse_match_expr(self);
    }
#line 1865 "src/parser.tr"
    if (({ __auto_type _ord_t957 = (Parser_peek(self)); __auto_type _wr = ((_ord_t957.tag == Token_make_KwLoop().tag)); _wr; })) {
#line 1866 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1867 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1868 "src/parser.tr"
        if (({ __auto_type _ord_t958 = (Parser_peek(self)); __auto_type _wr = ((_ord_t958.tag == Token_make_Colon().tag)); _wr; })) {
#line 1868 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1869 "src/parser.tr"
        Block* loop_body = Parser_parse_block(self);
#line 1870 "src/parser.tr"
        Expr* _trret42 = box_expr(Expr_ctor_ELoop(loop_body));
        return _trret42;
    }
#line 1871 "src/parser.tr"
    if (({ __auto_type _ord_t959 = (Parser_peek(self)); __auto_type _wr = ((_ord_t959.tag == Token_make_KwWhile().tag)); _wr; })) {
#line 1872 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1873 "src/parser.tr"
        Expr* we_cond = Parser_parse_expr(self);
#line 1874 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1875 "src/parser.tr"
        if (({ __auto_type _ord_t960 = (Parser_peek(self)); __auto_type _wr = ((_ord_t960.tag == Token_make_Colon().tag)); _wr; })) {
#line 1875 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1876 "src/parser.tr"
        Block* we_body = Parser_parse_block(self);
#line 1877 "src/parser.tr"
        Block* we_else = Block_init();
#line 1878 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1879 "src/parser.tr"
        if (({ __auto_type _ord_t961 = (Parser_peek(self)); __auto_type _wr = ((_ord_t961.tag == Token_make_KwElse().tag)); _wr; })) {
#line 1880 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1881 "src/parser.tr"
            Parser_skip_newlines(self);
#line 1882 "src/parser.tr"
            if (({ __auto_type _ord_t962 = (Parser_peek(self)); __auto_type _wr = ((_ord_t962.tag == Token_make_Colon().tag)); _wr; })) {
#line 1882 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
#line 1883 "src/parser.tr"
            we_else = Parser_parse_block(self);
        }
#line 1884 "src/parser.tr"
        Expr* _trret43 = box_expr(Expr_ctor_EWhileExpr(we_cond, we_body, we_else));
        return _trret43;
    }
#line 1885 "src/parser.tr"
    return Parser_parse_ternary(self);
}

__attribute__((hot)) Expr* Parser_parse_match_expr(Parser* self) {
#line 1888 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1889 "src/parser.tr"
    Expr* subj = Parser_parse_expr(self);
#line 1890 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1891 "src/parser.tr"
    if (({ __auto_type _ord_t963 = (Parser_peek(self)); __auto_type _wr = ((_ord_t963.tag == Token_make_Colon().tag)); _wr; })) {
#line 1891 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else {
#line 1892 "src/parser.tr"
        Parser_emit_diag(self, _tr_str_lit_len("expected ':' after the subject of a match expression", 52LL), _tr_str_lit_len("write 'match value:' followed by an indented block of 'case' arms.", 66LL));
    }
#line 1893 "src/parser.tr"
    List_ptr* arms = Parser_parse_match_arms(self);
#line 1894 "src/parser.tr"
    return box_expr(Expr_ctor_EMatch(subj, arms));
}

__attribute__((hot)) Expr* Parser_parse_if_expr(Parser* self) {
#line 1901 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1902 "src/parser.tr"
    Expr* cond = Parser_parse_expr(self);
#line 1903 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1904 "src/parser.tr"
    if (({ __auto_type _ord_t964 = (Parser_peek(self)); __auto_type _wr = ((_ord_t964.tag == Token_make_Colon().tag)); _wr; })) {
#line 1904 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 1905 "src/parser.tr"
    Block* then_b = Parser_parse_block(self);
#line 1906 "src/parser.tr"
    Expr* then_e = box_expr(Expr_ctor_EDo(then_b));
#line 1907 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1908 "src/parser.tr"
    Expr* else_e = box_expr(Expr_ctor_EDo(Block_init()));
#line 1909 "src/parser.tr"
    __auto_type _t965 = Parser_peek(self);
    if (_t965.tag == Token_KwElif) {
#line 1911 "src/parser.tr"
        else_e = Parser_parse_if_expr(self);
    } else if (_t965.tag == Token_KwElse) {
#line 1913 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1914 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1915 "src/parser.tr"
        if (({ __auto_type _ord_t966 = (Parser_peek(self)); __auto_type _wr = ((_ord_t966.tag == Token_make_Colon().tag)); _wr; })) {
#line 1915 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1916 "src/parser.tr"
        Block* else_b = Parser_parse_block(self);
#line 1917 "src/parser.tr"
        else_e = box_expr(Expr_ctor_EDo(else_b));
    } else if (1) {
        __auto_type _ = _t965;
        /* pass */
    }
#line 1919 "src/parser.tr"
    Expr* _trret44 = box_expr(Expr_ctor_EIfElse(cond, then_e, else_e));
    return _trret44;
}

__attribute__((hot)) Expr* Parser_parse_ternary(Parser* self) {
#line 1922 "src/parser.tr"
    Expr* left = Parser_parse_or_expr(self);
#line 1923 "src/parser.tr"
    if (({ __auto_type _ord_t967 = (Parser_peek(self)); __auto_type _wr = ((_ord_t967.tag == Token_make_Newline().tag)); _wr; })) {
#line 1924 "src/parser.tr"
        return left;
    }
#line 1927 "src/parser.tr"
    __auto_type _t968 = (*left);
    if (_t968.tag == Expr_EClosure) {
#line 1929 "src/parser.tr"
        return left;
    } else if (1) {
        __auto_type _ = _t968;
        /* pass */
    }
#line 1931 "src/parser.tr"
    if (({ __auto_type _ord_t969 = (Parser_peek(self)); __auto_type _wr = ((_ord_t969.tag == Token_make_KwIf().tag)); _wr; })) {
#line 1932 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1933 "src/parser.tr"
        Expr* cond = Parser_parse_or_expr(self);
#line 1934 "src/parser.tr"
        if (({ __auto_type _ord_t970 = (Parser_peek(self)); __auto_type _wr = ((_ord_t970.tag == Token_make_KwElse().tag)); _wr; })) {
#line 1935 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1936 "src/parser.tr"
        Expr* else_e = Parser_parse_ternary(self);
#line 1937 "src/parser.tr"
        return box_expr(Expr_ctor_EIfElse(cond, left, else_e));
    }
#line 1938 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_or_expr(Parser* self) {
#line 1941 "src/parser.tr"
    Expr* left = Parser_parse_and_expr(self);
#line 1942 "src/parser.tr"
    while (({ __auto_type _ord_t971 = (Parser_peek(self)); __auto_type _wr = ((_ord_t971.tag == Token_make_KwOr().tag)); _wr; })) {
#line 1943 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1944 "src/parser.tr"
        Parser_skip_newlines_and_indent(self);
#line 1945 "src/parser.tr"
        __auto_type right = Parser_parse_and_expr(self);
#line 1946 "src/parser.tr"
        left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("or", 2LL), left, right));
    }
#line 1947 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_and_expr(Parser* self) {
#line 1950 "src/parser.tr"
    Expr* left = Parser_parse_not_expr(self);
#line 1951 "src/parser.tr"
    while (({ __auto_type _ord_t972 = (Parser_peek(self)); __auto_type _wr = ((_ord_t972.tag == Token_make_KwAnd().tag)); _wr; })) {
#line 1952 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1953 "src/parser.tr"
        Parser_skip_newlines_and_indent(self);
#line 1954 "src/parser.tr"
        __auto_type right = Parser_parse_not_expr(self);
#line 1955 "src/parser.tr"
        left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("and", 3LL), left, right));
    }
#line 1956 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_not_expr(Parser* self) {
#line 1959 "src/parser.tr"
    __auto_type _t973 = Parser_peek(self);
    if (_t973.tag == Token_KwNot) {
#line 1961 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1962 "src/parser.tr"
        return box_expr(Expr_ctor_EUnaryOp(_tr_str_lit_len("not", 3LL), Parser_parse_not_expr(self)));
    } else if (1) {
        __auto_type _ = _t973;
#line 1964 "src/parser.tr"
        /* pass */
    }
#line 1965 "src/parser.tr"
    return Parser_parse_comparison(self);
}

__attribute__((hot)) Expr* Parser_parse_comparison(Parser* self) {
#line 1968 "src/parser.tr"
    Expr* left = Parser_parse_bitor_expr(self);
#line 1970 "src/parser.tr"
    if (({ __auto_type _ord_t974 = (Parser_peek(self)); __auto_type _wr = ((_ord_t974.tag == Token_make_KwNot().tag)); _wr; })) {
#line 1971 "src/parser.tr"
        long long saved_pos = self->pos;
#line 1972 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1973 "src/parser.tr"
        if (({ __auto_type _ord_t975 = (Parser_peek(self)); __auto_type _wr = ((_ord_t975.tag == Token_make_KwIn().tag)); _wr; })) {
#line 1974 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1975 "src/parser.tr"
            return box_expr(Expr_ctor_EUnaryOp(_tr_str_lit_len("not", 3LL), box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("in", 2LL), left, Parser_parse_bitor_expr(self)))));
        }
#line 1976 "src/parser.tr"
        self->pos = saved_pos;
    }
#line 1979 "src/parser.tr"
    List_ptr* operands = (void*)List_ptr_new();
#line 1980 "src/parser.tr"
    List_ptr_append(operands, left);
#line 1981 "src/parser.tr"
    List_TrStr* ops = (void*)List_TrStr_new();
#line 1982 "src/parser.tr"
    while (true) {
#line 1983 "src/parser.tr"
        TrStr op = Parser__peek_cmp_op(self);
#line 1984 "src/parser.tr"
        if (_tr_str_eqv((op), (_tr_str_lit_len("", 0LL)))) {
#line 1984 "src/parser.tr"
            _tr_str_release(op);
            break;
        }
#line 1985 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1986 "src/parser.tr"
        List_TrStr_append(ops, op);
#line 1987 "src/parser.tr"
        List_ptr_append(operands, Parser_parse_bitor_expr(self));
#line 1988 "src/parser.tr"
        if ((_tr_str_eqv((op), (_tr_str_lit_len("is", 2LL))) || _tr_str_eqv((op), (_tr_str_lit_len("in", 2LL))))) {
#line 1988 "src/parser.tr"
            _tr_str_release(op);
            break;
        }
        _tr_str_release(op);
    }
#line 1989 "src/parser.tr"
    if ((ops->len == 0LL)) {
#line 1989 "src/parser.tr"
        Expr* _trret45 = left;
        List_TrStr_free(ops);
        List_ptr_free(operands);
        return _trret45;
    }
#line 1990 "src/parser.tr"
    Expr* result = ({ TrStr _ord_t976 = (List_TrStr_get(ops, 0LL)); __auto_type _ord_t977 = (((Expr*)List_ptr_get(operands, 0LL))); __auto_type _ord_t978 = (((Expr*)List_ptr_get(operands, 1LL))); __auto_type _wr = (box_expr(Expr_ctor_EBinOp(_ord_t976, _ord_t977, _ord_t978))); _tr_str_release(_ord_t976); _wr; });
#line 1991 "src/parser.tr"
    long long ci = 1LL;
#line 1992 "src/parser.tr"
    while ((ci < ops->len)) {
#line 1993 "src/parser.tr"
        Expr* cmp = ({ TrStr _ord_t979 = (List_TrStr_get(ops, ci)); __auto_type _ord_t980 = (((Expr*)List_ptr_get(operands, ci))); __auto_type _ord_t981 = (((Expr*)List_ptr_get(operands, (ci + 1LL)))); __auto_type _wr = (box_expr(Expr_ctor_EBinOp(_ord_t979, _ord_t980, _ord_t981))); _tr_str_release(_ord_t979); _wr; });
#line 1994 "src/parser.tr"
        result = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("and", 3LL), result, cmp));
#line 1995 "src/parser.tr"
        ci = (ci + 1LL);
    }
#line 1996 "src/parser.tr"
    Expr* _trret46 = result;
    List_TrStr_free(ops);
    List_ptr_free(operands);
    return _trret46;
}

__attribute__((hot)) TrStr Parser__peek_cmp_op(Parser* self) {
#line 1999 "src/parser.tr"
    __auto_type _t982 = Parser_peek(self);
    if (_t982.tag == Token_EqEq) {
        return _tr_str_lit_len("==", 2LL);
    } else if (_t982.tag == Token_NotEq) {
        return _tr_str_lit_len("!=", 2LL);
    } else if (_t982.tag == Token_Lt) {
        return _tr_str_lit_len("<", 1LL);
    } else if (_t982.tag == Token_Gt) {
        return _tr_str_lit_len(">", 1LL);
    } else if (_t982.tag == Token_LtEq) {
        return _tr_str_lit_len("<=", 2LL);
    } else if (_t982.tag == Token_GtEq) {
        return _tr_str_lit_len(">=", 2LL);
    } else if (_t982.tag == Token_KwIs) {
        return _tr_str_lit_len("is", 2LL);
    } else if (_t982.tag == Token_KwIn) {
        return _tr_str_lit_len("in", 2LL);
    } else if (1) {
        __auto_type _ = _t982;
        return _tr_str_lit_len("", 0LL);
    }
}

__attribute__((hot)) Expr* Parser_parse_bitor_expr(Parser* self) {
#line 2011 "src/parser.tr"
    Expr* left = Parser_parse_bitxor_expr(self);
#line 2012 "src/parser.tr"
    while (({ __auto_type _ord_t983 = (Parser_peek(self)); __auto_type _wr = ((_ord_t983.tag == Token_make_Pipe().tag)); _wr; })) {
#line 2013 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2014 "src/parser.tr"
        left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("|", 1LL), left, Parser_parse_bitxor_expr(self)));
    }
#line 2015 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_bitxor_expr(Parser* self) {
#line 2018 "src/parser.tr"
    Expr* left = Parser_parse_bitand_expr(self);
#line 2019 "src/parser.tr"
    while (({ __auto_type _ord_t984 = (Parser_peek(self)); __auto_type _wr = ((_ord_t984.tag == Token_make_Caret().tag)); _wr; })) {
#line 2020 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2021 "src/parser.tr"
        left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("^", 1LL), left, Parser_parse_bitand_expr(self)));
    }
#line 2022 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_bitand_expr(Parser* self) {
#line 2025 "src/parser.tr"
    Expr* left = Parser_parse_shift_expr(self);
#line 2026 "src/parser.tr"
    while (({ __auto_type _ord_t985 = (Parser_peek(self)); __auto_type _wr = ((_ord_t985.tag == Token_make_Amp().tag)); _wr; })) {
#line 2027 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2028 "src/parser.tr"
        left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("&", 1LL), left, Parser_parse_shift_expr(self)));
    }
#line 2029 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_shift_expr(Parser* self) {
#line 2032 "src/parser.tr"
    Expr* left = Parser_parse_additive(self);
#line 2033 "src/parser.tr"
    while (true) {
#line 2034 "src/parser.tr"
        __auto_type _t986 = Parser_peek(self);
        if (_t986.tag == Token_LtLt) {
#line 2036 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2037 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("<<", 2LL), left, Parser_parse_additive(self)));
        } else if (_t986.tag == Token_GtGt) {
#line 2039 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2040 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len(">>", 2LL), left, Parser_parse_additive(self)));
        } else if (1) {
            __auto_type _ = _t986;
            break;
        }
    }
#line 2042 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_additive(Parser* self) {
#line 2045 "src/parser.tr"
    Expr* left = Parser_parse_multiplicative(self);
#line 2046 "src/parser.tr"
    while (true) {
#line 2047 "src/parser.tr"
        __auto_type _t987 = Parser_peek(self);
        if (_t987.tag == Token_Plus) {
#line 2049 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2050 "src/parser.tr"
            Parser_skip_newlines_and_indent(self);
#line 2051 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("+", 1LL), left, Parser_parse_multiplicative(self)));
        } else if (_t987.tag == Token_Minus) {
#line 2053 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2054 "src/parser.tr"
            Parser_skip_newlines_and_indent(self);
#line 2055 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("-", 1LL), left, Parser_parse_multiplicative(self)));
        } else if (1) {
            __auto_type _ = _t987;
            break;
        }
    }
#line 2057 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_multiplicative(Parser* self) {
#line 2060 "src/parser.tr"
    Expr* left = Parser_parse_unary(self);
#line 2061 "src/parser.tr"
    while (true) {
#line 2062 "src/parser.tr"
        __auto_type _t988 = Parser_peek(self);
        if (_t988.tag == Token_Star) {
#line 2064 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2065 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("*", 1LL), left, Parser_parse_unary(self)));
        } else if (_t988.tag == Token_Slash) {
#line 2067 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2068 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("/", 1LL), left, Parser_parse_unary(self)));
        } else if (_t988.tag == Token_Percent) {
#line 2070 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2071 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("%", 1LL), left, Parser_parse_unary(self)));
        } else if (_t988.tag == Token_FloorDiv) {
#line 2073 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2074 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("//", 2LL), left, Parser_parse_unary(self)));
        } else if (1) {
            __auto_type _ = _t988;
            break;
        }
    }
#line 2076 "src/parser.tr"
    return left;
}

__attribute__((hot)) Expr* Parser_parse_power(Parser* self) {
#line 2079 "src/parser.tr"
    Expr* base = Parser_parse_postfix(self);
#line 2080 "src/parser.tr"
    if (({ __auto_type _ord_t989 = (Parser_peek(self)); __auto_type _wr = ((_ord_t989.tag == Token_make_StarStar().tag)); _wr; })) {
#line 2081 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2083 "src/parser.tr"
        Expr* exp = Parser_parse_unary(self);
#line 2084 "src/parser.tr"
        return box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("**", 2LL), base, exp));
    }
#line 2085 "src/parser.tr"
    return base;
}

__attribute__((hot)) Expr* Parser_parse_unary(Parser* self) {
#line 2088 "src/parser.tr"
    __auto_type _t990 = Parser_peek(self);
    if (_t990.tag == Token_Minus) {
#line 2090 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2091 "src/parser.tr"
        return box_expr(Expr_ctor_EUnaryOp(_tr_str_lit_len("-", 1LL), Parser_parse_unary(self)));
    } else if (_t990.tag == Token_Tilde) {
#line 2093 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2094 "src/parser.tr"
        return box_expr(Expr_ctor_EUnaryOp(_tr_str_lit_len("~", 1LL), Parser_parse_unary(self)));
    } else if (_t990.tag == Token_Amp) {
#line 2096 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2097 "src/parser.tr"
        return box_expr(Expr_ctor_EUnaryOp(_tr_str_lit_len("&", 1LL), Parser_parse_unary(self)));
    } else if (_t990.tag == Token_Star) {
#line 2099 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2100 "src/parser.tr"
        return box_expr(Expr_ctor_EUnaryOp(_tr_str_lit_len("*", 1LL), Parser_parse_unary(self)));
    } else if (1) {
        __auto_type _ = _t990;
#line 2102 "src/parser.tr"
        /* pass */
    }
#line 2103 "src/parser.tr"
    return Parser_parse_power(self);
}

__attribute__((hot)) Expr* Parser_parse_postfix(Parser* self) {
#line 2106 "src/parser.tr"
    Expr* e = Parser_parse_primary(self);
#line 2107 "src/parser.tr"
    while (true) {
#line 2108 "src/parser.tr"
        __auto_type _t991 = Parser_peek(self);
        if (_t991.tag == Token_Dot) {
#line 2110 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2111 "src/parser.tr"
            TrStr attr = Parser_consume_method_ident(self);
#line 2112 "src/parser.tr"
            if (_tr_str_eqv((attr), (_tr_str_lit_len("", 0LL)))) {
#line 2113 "src/parser.tr"
                Parser_emit_diag(self, _tr_str_lit_len("expected a field or method name after '.'", 41LL), _tr_str_lit_len("write the member name right after the dot, e.g. 'value.len' or 'value.method()'.", 80LL));
            }
#line 2114 "src/parser.tr"
            __auto_type _t992 = Parser_peek(self);
            if (_t992.tag == Token_LParen) {
#line 2116 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2117 "src/parser.tr"
                e = box_expr(Expr_ctor_EMethodCall(e, attr, Parser_parse_arg_list(self)));
            } else if (1) {
                __auto_type _ = _t992;
#line 2119 "src/parser.tr"
                e = box_expr(Expr_ctor_EPropAccess(e, attr));
            }
            _tr_str_release(attr);
        } else if (_t991.tag == Token_LParen) {
#line 2121 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2126 "src/parser.tr"
            __auto_type _t993 = (*e);
            if (_t993.tag == Expr_EIdent) {
                __auto_type _pf_nm = _t993.data.EIdent.name;
#line 2128 "src/parser.tr"
                if (_tr_dict_contains(self->import_aliases, _tr_strz(_pf_nm))) {
#line 2129 "src/parser.tr"
                    e = ({ TrStr _at_t994 = (_tr_str_retain(_tr_str_unbox(_tr_dict_get(self->import_aliases, _tr_strz(_pf_nm))))); __auto_type _wr = (box_expr(Expr_ctor_EIdent(_at_t994))); _tr_str_release(_at_t994); _wr; });
                }
            } else if (1) {
                __auto_type _ = _t993;
#line 2131 "src/parser.tr"
                /* pass */
            }
#line 2132 "src/parser.tr"
            e = box_expr(Expr_ctor_ECall(e, Parser_parse_arg_list(self)));
        } else if (_t991.tag == Token_LBracket) {
#line 2134 "src/parser.tr"
            long long ix_oln = Parser_cur_line(self);
#line 2135 "src/parser.tr"
            long long ix_ocol = Parser_cur_col(self);
#line 2136 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2141 "src/parser.tr"
            Expr* idx = ((Expr*)(0LL));
#line 2142 "src/parser.tr"
            if (({ __auto_type _ord_t995 = (Parser_peek(self)); __auto_type _wr = ((_ord_t995.tag == Token_make_KwDef().tag)); _wr; })) {
#line 2143 "src/parser.tr"
                idx = box_expr(Expr_ctor_ETypeArg(box_asttype(Parser_parse_type(self))));
            } else {
#line 2145 "src/parser.tr"
                idx = Parser_parse_expr(self);
            }
#line 2155 "src/parser.tr"
            List_ptr* _ti_extra = (void*)List_ptr_new();
#line 2156 "src/parser.tr"
            while (({ __auto_type _ord_t996 = (Parser_peek(self)); __auto_type _wr = ((_ord_t996.tag == Token_make_Comma().tag)); _wr; })) {
#line 2157 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2158 "src/parser.tr"
                Parser_skip_newlines_and_indent(self);
#line 2159 "src/parser.tr"
                if (({ __auto_type _ord_t997 = (Parser_peek(self)); __auto_type _wr = ((_ord_t997.tag == Token_make_KwDef().tag)); _wr; })) {
#line 2160 "src/parser.tr"
                    List_ptr_append(_ti_extra, box_expr(Expr_ctor_ETypeArg(box_asttype(Parser_parse_type(self)))));
                } else {
#line 2162 "src/parser.tr"
                    List_ptr_append(_ti_extra, Parser_parse_expr(self));
                }
            }
#line 2163 "src/parser.tr"
            Parser_expect_rbracket(self, ix_oln, ix_ocol, _tr_str_lit_len("this index", 10LL));
#line 2164 "src/parser.tr"
            if ((_ti_extra->len > 0LL)) {
#line 2165 "src/parser.tr"
                List_ptr* _ti_all = (void*)List_ptr_new();
#line 2166 "src/parser.tr"
                List_ptr_append(_ti_all, idx);
#line 2167 "src/parser.tr"
                long long _tj = 0LL;
#line 2168 "src/parser.tr"
                while ((_tj < _ti_extra->len)) {
#line 2169 "src/parser.tr"
                    List_ptr_append(_ti_all, ((Expr*)List_ptr_get(_ti_extra, _tj)));
#line 2170 "src/parser.tr"
                    _tj = (_tj + 1LL);
                }
#line 2171 "src/parser.tr"
                idx = box_expr(Expr_ctor_ETuple(_ti_all));
            }
#line 2172 "src/parser.tr"
            e = box_expr(Expr_ctor_EIndex(e, idx));
            List_ptr_free(_ti_extra);
        } else if (_t991.tag == Token_Question) {
#line 2174 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2175 "src/parser.tr"
            e = box_expr(Expr_ctor_ETryExpr(e));
        } else if (_t991.tag == Token_KwAs) {
#line 2177 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2178 "src/parser.tr"
            e = box_expr(Expr_ctor_ECast(e, box_asttype(Parser_parse_type(self))));
        } else if (1) {
            __auto_type _ = _t991;
            break;
        }
    }
#line 2180 "src/parser.tr"
    return e;
}

__attribute__((hot)) void Parser_emit_diag_at(Parser* self, long long ln, long long col, TrStr msg, TrStr hint) {
#line 2186 "src/parser.tr"
    ({ __auto_type _ord_t998 = (({ TrStr _tr_cl = (c_red(_tr_str_lit_len("error", 5LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); ({ ({ TrStr _ps = ({ TrStr _tr_cl = (_ord_t998); TrStr _tr_cr = (c_bold(msg)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); }); });
#line 2187 "src/parser.tr"
    TrStr loc = _tr_str_lit_len("", 0LL);
#line 2188 "src/parser.tr"
    if ((_tr_str_lenv((self->current_file)) > 0LL)) {
#line 2189 "src/parser.tr"
        TrStr _strtmp_t999 = _tr_str_retain(self->current_file);
        _tr_str_release(loc);
        loc = _strtmp_t999;
    }
#line 2190 "src/parser.tr"
    TrStr head = ({ TrStr _tr_cl = (_tr_strx_concatv((loc), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ln)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
#line 2191 "src/parser.tr"
    if ((col > 0LL)) {
#line 2192 "src/parser.tr"
        ({ TrStr _ap_t1000 = (_tr_str_lit_len(":", 1LL)); TrStr _ap_t1001 = (_tr_str_wrap(_tr_int_to_str((long long)(col)))); _tr_str_append(&head, _ap_t1000); _tr_str_append(&head, _ap_t1001); _tr_str_release(_ap_t1001); });
    }
#line 2193 "src/parser.tr"
    ({ ({ TrStr _ps = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (c_cyan(_tr_str_lit_len("-->", 3LL))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("  ", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (head)); _tr_str_release(_tr_cl); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); });
#line 2194 "src/parser.tr"
    if (((_tr_str_lenv((self->src_text)) > 0LL) && (ln > 0LL))) {
#line 2195 "src/parser.tr"
        TrStr srcline = ({ TrStr _apt_t1002 = _tr_str_retain(self->src_text); __auto_type _wr = (_nth_source_line(_apt_t1002, ln)); _tr_str_release(_apt_t1002); _wr; });
#line 2196 "src/parser.tr"
        long long full_col2 = col;
#line 2197 "src/parser.tr"
        long long col2 = _clip_col(srcline, full_col2);
#line 2198 "src/parser.tr"
        TrStr _strtmp_t1003 = _clip_line(srcline, full_col2);
        _tr_str_release(srcline);
        srcline = _strtmp_t1003;
#line 2199 "src/parser.tr"
        if ((_tr_str_lenv((srcline)) > 0LL)) {
#line 2200 "src/parser.tr"
            TrStr gnum = ({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ln)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("   ", 3LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" | ", 3LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 2201 "src/parser.tr"
            TrStr gbar = ({ TrStr _tr_cl = (_spaces((_tr_str_lenv((gnum)) - 2LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("| ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 2202 "src/parser.tr"
            ({ ({ TrStr _ps = ({ TrStr _tr_cl = (c_dim(gnum)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (srcline)); _tr_str_release(_tr_cl); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); });
#line 2203 "src/parser.tr"
            if ((col > 0LL)) {
#line 2204 "src/parser.tr"
                ({ __auto_type _ord_t1004 = (c_dim(gbar)); __auto_type _ord_t1005 = (({ TrStr _tr_cl = (_ord_t1004); TrStr _tr_cr = (_spaces((col2 - 1LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); ({ ({ TrStr _ps = ({ TrStr _tr_cl = (_ord_t1005); TrStr _tr_cr = (c_red(_tr_str_lit_len("^", 1LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); }); });
            }
            _tr_str_release(gnum);
            _tr_str_release(gbar);
        }
        _tr_str_release(srcline);
    }
#line 2205 "src/parser.tr"
    if ((_tr_str_lenv((hint)) > 0LL)) {
#line 2206 "src/parser.tr"
        ({ ({ TrStr _ps = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (c_green(_tr_str_lit_len("= help", 6LL))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("  ", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (hint)); _tr_str_release(_tr_cl); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); });
    }
#line 2207 "src/parser.tr"
    self->error_count = (self->error_count + 1LL);
    _tr_str_release(loc);
    _tr_str_release(head);
}

__attribute__((hot)) void Parser_expect_rparen(Parser* self, long long oln, long long ocol, TrStr what) {
#line 2214 "src/parser.tr"
    __auto_type _t1006 = Parser_peek(self);
    if (_t1006.tag == Token_RParen) {
#line 2216 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1006;
#line 2218 "src/parser.tr"
        ({ TrStr _at_t1007 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '(' — ", 17LL)), (what))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" is never closed", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_at(self, oln, ocol, _at_t1007, _tr_str_lit_len("add the matching ')'.", 21LL)); _tr_str_release(_at_t1007); });
    }
}

__attribute__((hot)) void Parser_expect_rbracket(Parser* self, long long oln, long long ocol, TrStr what) {
#line 2220 "src/parser.tr"
    __auto_type _t1008 = Parser_peek(self);
    if (_t1008.tag == Token_RBracket) {
#line 2222 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1008;
#line 2224 "src/parser.tr"
        ({ TrStr _at_t1009 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '[' — ", 17LL)), (what))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" is never closed", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_at(self, oln, ocol, _at_t1009, _tr_str_lit_len("add the matching ']'.", 21LL)); _tr_str_release(_at_t1009); });
    }
}

__attribute__((hot)) void Parser_expect_rbrace(Parser* self, long long oln, long long ocol, TrStr what) {
#line 2226 "src/parser.tr"
    __auto_type _t1010 = Parser_peek(self);
    if (_t1010.tag == Token_RBrace) {
#line 2228 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1010;
#line 2230 "src/parser.tr"
        ({ TrStr _at_t1011 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '{' — ", 17LL)), (what))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" is never closed", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_at(self, oln, ocol, _at_t1011, _tr_str_lit_len("add the matching '}'.", 21LL)); _tr_str_release(_at_t1011); });
    }
}

__attribute__((hot)) List_ptr* Parser_parse_arg_list(Parser* self) {
#line 2235 "src/parser.tr"
    long long oln = 0LL;
#line 2236 "src/parser.tr"
    long long ocol = 0LL;
#line 2237 "src/parser.tr"
    if ((self->pos > 0LL)) {
#line 2238 "src/parser.tr"
        oln = List_i64_get(self->lines, (self->pos - 1LL));
#line 2239 "src/parser.tr"
        ocol = List_i64_get(self->cols, (self->pos - 1LL));
    }
#line 2240 "src/parser.tr"
    List_ptr* el = (void*)List_ptr_new();
#line 2241 "src/parser.tr"
    bool going = true;
#line 2242 "src/parser.tr"
    while (going) {
#line 2243 "src/parser.tr"
        Parser_skip_newlines_and_indent(self);
#line 2244 "src/parser.tr"
        __auto_type _t1012 = Parser_peek(self);
        if ((_t1012.tag == Token_RParen || _t1012.tag == Token_Eof)) {
#line 2246 "src/parser.tr"
            going = false;
        } else if (1) {
            __auto_type _ = _t1012;
#line 2248 "src/parser.tr"
            /* pass */
        }
#line 2249 "src/parser.tr"
        if (going) {
#line 2250 "src/parser.tr"
            List_ptr_append(el, Parser_parse_expr(self));
#line 2251 "src/parser.tr"
            __auto_type _t1013 = Parser_peek(self);
            if (_t1013.tag == Token_Comma) {
#line 2253 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2254 "src/parser.tr"
                Parser_skip_newlines_and_indent(self);
            } else if (1) {
                __auto_type _ = _t1013;
#line 2256 "src/parser.tr"
                going = false;
            }
        }
    }
#line 2257 "src/parser.tr"
    Parser_expect_rparen(self, oln, ocol, _tr_str_lit_len("this call's argument list", 25LL));
#line 2258 "src/parser.tr"
    return el;
}

__attribute__((hot)) Expr* Parser_parse_primary(Parser* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 2261 "src/parser.tr"
    __auto_type _t1014 = Parser_peek(self);
    if (_t1014.tag == Token_IntLit) {
        __auto_type v = _t1014.data.IntLit.val;
#line 2263 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2264 "src/parser.tr"
        return box_expr(Expr_ctor_ELitInt(v));
    } else if (_t1014.tag == Token_FloatLit) {
        __auto_type v = _t1014.data.FloatLit.val;
#line 2266 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2267 "src/parser.tr"
        return box_expr(Expr_ctor_ELitFloat(v));
    } else if (_t1014.tag == Token_StrLit) {
        __auto_type s = _t1014.data.StrLit.val;
__auto_type blen = _t1014.data.StrLit.blen;
#line 2269 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2270 "src/parser.tr"
        Expr* _trret47 = box_expr(Expr_ctor_ELitStr(s, blen));
        return _trret47;
    } else if (_t1014.tag == Token_TripleStrLit) {
        __auto_type s = _t1014.data.TripleStrLit.val;
__auto_type blen = _t1014.data.TripleStrLit.blen;
#line 2272 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2273 "src/parser.tr"
        Expr* _trret48 = box_expr(Expr_ctor_ELitStr(s, blen));
        return _trret48;
    } else if (_t1014.tag == Token_RawStrLit) {
        __auto_type s = _t1014.data.RawStrLit.val;
__auto_type blen = _t1014.data.RawStrLit.blen;
#line 2275 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2276 "src/parser.tr"
        Expr* _trret49 = box_expr(Expr_ctor_ERawStr(s, blen));
        return _trret49;
    } else if (_t1014.tag == Token_ByteStrLit) {
        __auto_type s = _t1014.data.ByteStrLit.val;
__auto_type blen = _t1014.data.ByteStrLit.blen;
#line 2278 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2279 "src/parser.tr"
        Expr* _trret50 = box_expr(Expr_ctor_ELitBytes(s, blen));
        return _trret50;
    } else if (_t1014.tag == Token_FStrLit) {
        __auto_type s = _t1014.data.FStrLit.val;
__auto_type blen = _t1014.data.FStrLit.blen;
#line 2281 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2282 "src/parser.tr"
        Expr* _trret51 = Parser_parse_fstring(self, s, blen);
        return _trret51;
    } else if (_t1014.tag == Token_CharLit) {
        __auto_type v = _t1014.data.CharLit.val;
#line 2284 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2285 "src/parser.tr"
        return box_expr(Expr_ctor_ELitChar(v));
    } else if (_t1014.tag == Token_BoolLit) {
        __auto_type v = _t1014.data.BoolLit.val;
#line 2287 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2288 "src/parser.tr"
        return box_expr(Expr_ctor_ELitBool(v));
    } else if (_t1014.tag == Token_KwTrue) {
#line 2290 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2291 "src/parser.tr"
        return box_expr(Expr_ctor_ELitBool(true));
    } else if (_t1014.tag == Token_KwFalse) {
#line 2293 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2294 "src/parser.tr"
        return box_expr(Expr_ctor_ELitBool(false));
    } else if (_t1014.tag == Token_KwNone) {
#line 2296 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2297 "src/parser.tr"
        return box_expr(Expr_make_ELitNone());
    } else if (_t1014.tag == Token_KwInt) {
#line 2299 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2300 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("int", 3LL)));
    } else if (_t1014.tag == Token_KwFloat) {
#line 2302 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2303 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("float", 5LL)));
    } else if (_t1014.tag == Token_KwBool) {
#line 2305 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2306 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("bool", 4LL)));
    } else if ((_t1014.tag == Token_KwStr || _t1014.tag == Token_KwString)) {
#line 2308 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2309 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("str", 3LL)));
    } else if (_t1014.tag == Token_KwChar) {
#line 2311 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2312 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("char", 4LL)));
    } else if (_t1014.tag == Token_KwVoid) {
#line 2314 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2315 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("void", 4LL)));
    } else if (_t1014.tag == Token_KwSuper) {
#line 2317 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2318 "src/parser.tr"
        TrStr super_base = _tr_str_lit_len("", 0LL);
#line 2319 "src/parser.tr"
        if (({ __auto_type _ord_t1015 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1015.tag == Token_make_LParen().tag)); _wr; })) {
#line 2320 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2321 "src/parser.tr"
            TrStr _strtmp_t1016 = Parser_consume_ident(self);
            _tr_str_release(super_base);
            super_base = _strtmp_t1016;
#line 2322 "src/parser.tr"
            if (({ __auto_type _ord_t1017 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1017.tag == Token_make_RParen().tag)); _wr; })) {
#line 2323 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
#line 2324 "src/parser.tr"
            if (({ __auto_type _ord_t1018 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1018.tag == Token_make_Dot().tag)); _wr; })) {
#line 2325 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2326 "src/parser.tr"
                TrStr super_method = Parser_consume_ident(self);
#line 2327 "src/parser.tr"
                if (({ __auto_type _ord_t1019 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1019.tag == Token_make_LParen().tag)); _wr; })) {
#line 2328 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 2329 "src/parser.tr"
                    List_ptr* super_args = Parser_parse_arg_list(self);
#line 2330 "src/parser.tr"
                    Expr* _trret52 = box_expr(Expr_ctor_ESuperMethodCall(super_base, super_method, super_args));
                    _tr_str_release(super_base);
                    _tr_str_release(super_method);
                    return _trret52;
                } else {
#line 2332 "src/parser.tr"
                    Expr* _trret53 = box_expr(Expr_ctor_ESuperPropAccess(super_base, super_method));
                    _tr_str_release(super_base);
                    _tr_str_release(super_method);
                    return _trret53;
                }
                _tr_str_release(super_method);
            }
        }
#line 2333 "src/parser.tr"
        if (({ __auto_type _ord_t1020 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1020.tag == Token_make_Dot().tag)); _wr; })) {
#line 2334 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2335 "src/parser.tr"
            TrStr super_next = Parser_consume_ident(self);
#line 2336 "src/parser.tr"
            if (({ __auto_type _ord_t1021 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1021.tag == Token_make_Dot().tag)); _wr; })) {
#line 2337 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2338 "src/parser.tr"
                TrStr _strtmp_t1022 = _tr_str_retain(super_next);
                _tr_str_release(super_base);
                super_base = _strtmp_t1022;
#line 2339 "src/parser.tr"
                TrStr super_method2 = Parser_consume_ident(self);
#line 2340 "src/parser.tr"
                if (({ __auto_type _ord_t1023 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1023.tag == Token_make_LParen().tag)); _wr; })) {
#line 2341 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 2342 "src/parser.tr"
                    List_ptr* super_args2 = Parser_parse_arg_list(self);
#line 2343 "src/parser.tr"
                    Expr* _trret54 = box_expr(Expr_ctor_ESuperMethodCall(super_base, super_method2, super_args2));
                    _tr_str_release(super_base);
                    _tr_str_release(super_next);
                    _tr_str_release(super_method2);
                    return _trret54;
                } else {
#line 2345 "src/parser.tr"
                    Expr* _trret55 = box_expr(Expr_ctor_ESuperPropAccess(super_base, super_method2));
                    _tr_str_release(super_base);
                    _tr_str_release(super_next);
                    _tr_str_release(super_method2);
                    return _trret55;
                }
                _tr_str_release(super_method2);
            } else {
#line 2347 "src/parser.tr"
                if (({ __auto_type _ord_t1024 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1024.tag == Token_make_LParen().tag)); _wr; })) {
#line 2348 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 2349 "src/parser.tr"
                    List_ptr* super_args3 = Parser_parse_arg_list(self);
#line 2350 "src/parser.tr"
                    Expr* _trret56 = box_expr(Expr_ctor_ESuperMethodCall(_tr_str_lit_len("", 0LL), super_next, super_args3));
                    _tr_str_release(super_base);
                    _tr_str_release(super_next);
                    return _trret56;
                } else {
#line 2352 "src/parser.tr"
                    Expr* _trret57 = box_expr(Expr_ctor_ESuperPropAccess(_tr_str_lit_len("", 0LL), super_next));
                    _tr_str_release(super_base);
                    _tr_str_release(super_next);
                    return _trret57;
                }
            }
            _tr_str_release(super_next);
        }
#line 2353 "src/parser.tr"
        Expr* _trret58 = box_expr(Expr_ctor_EIdent(_tr_str_lit_len("super", 5LL)));
        _tr_str_release(super_base);
        return _trret58;
    } else if (_t1014.tag == Token_Ident) {
        __auto_type name = _t1014.data.Ident.name;
#line 2355 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2358 "src/parser.tr"
        if (({ __auto_type _ord_t1025 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1025.tag == Token_make_Bang().tag)); _wr; })) {
#line 2359 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2360 "src/parser.tr"
            if (({ __auto_type _ord_t1026 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1026.tag == Token_make_LParen().tag)); _wr; })) {
#line 2361 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2362 "src/parser.tr"
                List_ptr* mac_args = Parser_parse_arg_list(self);
#line 2363 "src/parser.tr"
                Expr* _trret59 = box_expr(Expr_ctor_EMacroCall(name, mac_args));
                return _trret59;
            }
        }
#line 2364 "src/parser.tr"
        Expr* _trret60 = box_expr(Expr_ctor_EIdent(name));
        return _trret60;
    } else if (_t1014.tag == Token_KwSizeOf) {
#line 2366 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2367 "src/parser.tr"
        __auto_type _t1027 = Parser_peek(self);
        if (_t1027.tag == Token_LParen) {
#line 2369 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1027;
#line 2371 "src/parser.tr"
            /* pass */
        }
#line 2372 "src/parser.tr"
        AstType** ty = box_asttype(Parser_parse_type(self));
#line 2373 "src/parser.tr"
        __auto_type _t1028 = Parser_peek(self);
        if (_t1028.tag == Token_RParen) {
#line 2375 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1028;
#line 2377 "src/parser.tr"
            /* pass */
        }
#line 2378 "src/parser.tr"
        return box_expr(Expr_ctor_ESizeOf(ty));
    } else if (_t1014.tag == Token_LParen) {
#line 2380 "src/parser.tr"
        long long p_oln = Parser_cur_line(self);
#line 2381 "src/parser.tr"
        long long p_ocol = Parser_cur_col(self);
#line 2382 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2383 "src/parser.tr"
        Parser_skip_newlines(self);
#line 2384 "src/parser.tr"
        if (({ __auto_type _ord_t1029 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1029.tag == Token_make_RParen().tag)); _wr; })) {
#line 2385 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2386 "src/parser.tr"
            return box_expr(Expr_ctor_ETuple((void*)List_ptr_new()));
        }
#line 2387 "src/parser.tr"
        Expr* e = Parser_parse_expr(self);
#line 2388 "src/parser.tr"
        Parser_skip_newlines(self);
#line 2389 "src/parser.tr"
        if (({ __auto_type _ord_t1030 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1030.tag == Token_make_Comma().tag)); _wr; })) {
#line 2390 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2391 "src/parser.tr"
            Parser_skip_newlines(self);
#line 2392 "src/parser.tr"
            List_ptr* items = (void*)List_ptr_new();
#line 2393 "src/parser.tr"
            List_ptr_append(items, e);
#line 2394 "src/parser.tr"
            while ((({ __auto_type _ord_t1031 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1031.tag != Token_make_RParen().tag)); _wr; }) && ({ __auto_type _ord_t1032 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1032.tag != Token_make_Eof().tag)); _wr; }))) {
#line 2395 "src/parser.tr"
                List_ptr_append(items, Parser_parse_expr(self));
#line 2396 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2397 "src/parser.tr"
                if (({ __auto_type _ord_t1033 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1033.tag == Token_make_Comma().tag)); _wr; })) {
#line 2398 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 2399 "src/parser.tr"
                    Parser_skip_newlines(self);
                } else {
#line 2401 "src/parser.tr"
                    break;
                }
            }
#line 2402 "src/parser.tr"
            Parser_expect_rparen(self, p_oln, p_ocol, _tr_str_lit_len("this tuple", 10LL));
#line 2403 "src/parser.tr"
            return box_expr(Expr_ctor_ETuple(items));
        } else {
#line 2405 "src/parser.tr"
            Parser_expect_rparen(self, p_oln, p_ocol, _tr_str_lit_len("this parenthesized expression", 29LL));
#line 2406 "src/parser.tr"
            return e;
        }
    } else if (_t1014.tag == Token_LBracket) {
#line 2408 "src/parser.tr"
        long long lb_oln = Parser_cur_line(self);
#line 2409 "src/parser.tr"
        long long lb_ocol = Parser_cur_col(self);
#line 2410 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2411 "src/parser.tr"
        Parser_skip_newlines(self);
#line 2412 "src/parser.tr"
        if (({ __auto_type _ord_t1034 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1034.tag == Token_make_RBracket().tag)); _wr; })) {
#line 2413 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2414 "src/parser.tr"
            return box_expr(Expr_ctor_EList((void*)List_ptr_new()));
        }
#line 2415 "src/parser.tr"
        Expr* first = Parser_parse_or_expr(self);
#line 2416 "src/parser.tr"
        Parser_skip_newlines(self);
#line 2417 "src/parser.tr"
        if (({ __auto_type _ord_t1035 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1035.tag == Token_make_KwFor().tag)); _wr; })) {
#line 2418 "src/parser.tr"
            List_ptr* generators = (void*)List_ptr_new();
#line 2419 "src/parser.tr"
            while (({ __auto_type _ord_t1036 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1036.tag == Token_make_KwFor().tag)); _wr; })) {
#line 2420 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2421 "src/parser.tr"
                TrStr target = Parser_consume_ident(self);
#line 2422 "src/parser.tr"
                __auto_type _t1037 = Parser_peek(self);
                if (_t1037.tag == Token_KwIn) {
#line 2424 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                } else if (1) {
                    __auto_type _ = _t1037;
#line 2426 "src/parser.tr"
                    /* pass */
                }
#line 2427 "src/parser.tr"
                Expr* iter = Parser_parse_or_expr(self);
#line 2428 "src/parser.tr"
                List_ptr* ifs = (void*)List_ptr_new();
#line 2429 "src/parser.tr"
                while (({ __auto_type _ord_t1038 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1038.tag == Token_make_KwIf().tag)); _wr; })) {
#line 2430 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 2431 "src/parser.tr"
                    List_ptr_append(ifs, Parser_parse_or_expr(self));
                }
#line 2432 "src/parser.tr"
                Comprehension* c = Comprehension_init(target, iter);
#line 2433 "src/parser.tr"
                { void* _cfn_t1040 = (void*)(((List_ptr*)_tr_coll_retain(ifs))); void* _cfo_t1040 = (void*)(c->ifs); c->ifs = (List_ptr*)_cfn_t1040; _tr_ar_coll(_cfo_t1040, ({ static const _TrDropDesc _tdd_t1039 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1039; })); }
#line 2434 "src/parser.tr"
                { /* unsafe block */
#line 2435 "src/parser.tr"
                    Comprehension** c_ptr = ((Comprehension**)_tr_c_calloc((size_t)(1LL), sizeof(Comprehension*)));
#line 2436 "src/parser.tr"
                    (*c_ptr = c);
#line 2437 "src/parser.tr"
                    List_ptr_append(generators, c_ptr);
                }
                _tr_str_release(target);
                List_ptr_free(ifs);
            }
#line 2438 "src/parser.tr"
            Parser_expect_rbracket(self, lb_oln, lb_ocol, _tr_str_lit_len("this list comprehension", 23LL));
#line 2439 "src/parser.tr"
            return box_expr(Expr_ctor_EListComp(first, generators));
        }
#line 2440 "src/parser.tr"
        List_ptr* items = (void*)List_ptr_new();
#line 2441 "src/parser.tr"
        List_ptr_append(items, first);
#line 2442 "src/parser.tr"
        if (({ __auto_type _ord_t1041 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1041.tag == Token_make_Comma().tag)); _wr; })) {
#line 2443 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2444 "src/parser.tr"
            Parser_skip_newlines(self);
#line 2445 "src/parser.tr"
            while ((({ __auto_type _ord_t1042 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1042.tag != Token_make_RBracket().tag)); _wr; }) && ({ __auto_type _ord_t1043 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1043.tag != Token_make_Eof().tag)); _wr; }))) {
#line 2446 "src/parser.tr"
                List_ptr_append(items, Parser_parse_expr(self));
#line 2447 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2448 "src/parser.tr"
                if (({ __auto_type _ord_t1044 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1044.tag == Token_make_Comma().tag)); _wr; })) {
#line 2449 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 2450 "src/parser.tr"
                    Parser_skip_newlines(self);
                } else {
#line 2452 "src/parser.tr"
                    break;
                }
            }
        }
#line 2453 "src/parser.tr"
        Parser_expect_rbracket(self, lb_oln, lb_ocol, _tr_str_lit_len("this list", 9LL));
#line 2454 "src/parser.tr"
        return box_expr(Expr_ctor_EList(items));
    } else if (_t1014.tag == Token_LBrace) {
#line 2456 "src/parser.tr"
        long long br_oln = Parser_cur_line(self);
#line 2457 "src/parser.tr"
        long long br_ocol = Parser_cur_col(self);
#line 2458 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2459 "src/parser.tr"
        Parser_skip_newlines(self);
#line 2460 "src/parser.tr"
        List_ptr* keys = (void*)List_ptr_new();
#line 2461 "src/parser.tr"
        List_ptr* vals = (void*)List_ptr_new();
#line 2462 "src/parser.tr"
        List_ptr* set_items = (void*)List_ptr_new();
#line 2463 "src/parser.tr"
        bool is_set = false;
#line 2464 "src/parser.tr"
        if (({ __auto_type _ord_t1045 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1045.tag != Token_make_RBrace().tag)); _wr; })) {
#line 2465 "src/parser.tr"
            Expr* first = Parser_parse_expr(self);
#line 2466 "src/parser.tr"
            Parser_skip_newlines(self);
#line 2467 "src/parser.tr"
            if (({ __auto_type _ord_t1046 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1046.tag == Token_make_KwFor().tag)); _wr; })) {
#line 2468 "src/parser.tr"
                List_ptr* sgens = Parser_parse_comp_generators(self);
#line 2469 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2470 "src/parser.tr"
                Parser_expect_rbrace(self, br_oln, br_ocol, _tr_str_lit_len("this set comprehension", 22LL));
#line 2471 "src/parser.tr"
                return Parser_desugar_collection_comp(self, first, (Expr*)(0LL), sgens);
            }
#line 2472 "src/parser.tr"
            if (({ __auto_type _ord_t1047 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1047.tag == Token_make_Colon().tag)); _wr; })) {
#line 2473 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2474 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2475 "src/parser.tr"
                Expr* value = Parser_parse_expr(self);
#line 2476 "src/parser.tr"
                if (({ __auto_type _ord_t1048 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1048.tag == Token_make_KwFor().tag)); _wr; })) {
#line 2477 "src/parser.tr"
                    List_ptr* dgens = Parser_parse_comp_generators(self);
#line 2478 "src/parser.tr"
                    Parser_skip_newlines(self);
#line 2479 "src/parser.tr"
                    Parser_expect_rbrace(self, br_oln, br_ocol, _tr_str_lit_len("this dict comprehension", 23LL));
#line 2480 "src/parser.tr"
                    return Parser_desugar_collection_comp(self, first, value, dgens);
                }
#line 2481 "src/parser.tr"
                List_ptr_append(keys, first);
#line 2482 "src/parser.tr"
                List_ptr_append(vals, value);
#line 2483 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2484 "src/parser.tr"
                if (({ __auto_type _ord_t1049 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1049.tag == Token_make_Comma().tag)); _wr; })) {
#line 2485 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                }
#line 2486 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2487 "src/parser.tr"
                while ((({ __auto_type _ord_t1050 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1050.tag != Token_make_RBrace().tag)); _wr; }) && ({ __auto_type _ord_t1051 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1051.tag != Token_make_Eof().tag)); _wr; }))) {
#line 2488 "src/parser.tr"
                    Expr* key = Parser_parse_expr(self);
#line 2489 "src/parser.tr"
                    Parser_skip_newlines(self);
#line 2490 "src/parser.tr"
                    __auto_type _t1052 = Parser_peek(self);
                    if (_t1052.tag == Token_Colon) {
#line 2492 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    } else if (1) {
                        __auto_type _ = _t1052;
#line 2494 "src/parser.tr"
                        /* pass */
                    }
#line 2495 "src/parser.tr"
                    Parser_skip_newlines(self);
#line 2496 "src/parser.tr"
                    Expr* v = Parser_parse_expr(self);
#line 2497 "src/parser.tr"
                    List_ptr_append(keys, key);
#line 2498 "src/parser.tr"
                    List_ptr_append(vals, v);
#line 2499 "src/parser.tr"
                    Parser_skip_newlines(self);
#line 2500 "src/parser.tr"
                    if (({ __auto_type _ord_t1053 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1053.tag == Token_make_Comma().tag)); _wr; })) {
#line 2501 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    } else {
#line 2503 "src/parser.tr"
                        break;
                    }
#line 2504 "src/parser.tr"
                    Parser_skip_newlines(self);
                }
            } else {
#line 2506 "src/parser.tr"
                is_set = true;
#line 2507 "src/parser.tr"
                List_ptr_append(set_items, first);
#line 2508 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2509 "src/parser.tr"
                if (({ __auto_type _ord_t1054 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1054.tag == Token_make_Comma().tag)); _wr; })) {
#line 2510 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                }
#line 2511 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2512 "src/parser.tr"
                while ((({ __auto_type _ord_t1055 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1055.tag != Token_make_RBrace().tag)); _wr; }) && ({ __auto_type _ord_t1056 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1056.tag != Token_make_Eof().tag)); _wr; }))) {
#line 2513 "src/parser.tr"
                    List_ptr_append(set_items, Parser_parse_expr(self));
#line 2514 "src/parser.tr"
                    Parser_skip_newlines(self);
#line 2515 "src/parser.tr"
                    if (({ __auto_type _ord_t1057 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1057.tag == Token_make_Comma().tag)); _wr; })) {
#line 2516 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    } else {
#line 2518 "src/parser.tr"
                        break;
                    }
#line 2519 "src/parser.tr"
                    Parser_skip_newlines(self);
                }
            }
        }
#line 2520 "src/parser.tr"
        Parser_skip_newlines(self);
#line 2521 "src/parser.tr"
        Parser_expect_rbrace(self, br_oln, br_ocol, _tr_str_lit_len("this dict/set literal", 21LL));
#line 2522 "src/parser.tr"
        if (is_set) {
#line 2523 "src/parser.tr"
            return box_expr(Expr_ctor_ESet(set_items));
        } else {
#line 2525 "src/parser.tr"
            return box_expr(Expr_ctor_EDict(keys, vals));
        }
    } else if (_t1014.tag == Token_KwTry) {
#line 2527 "src/parser.tr"
        Stmt* st = Parser_parse_try_stmt(self);
#line 2528 "src/parser.tr"
        __auto_type _t1058 = (*st);
        if (_t1058.tag == Stmt_STry) {
            __auto_type try_body = _t1058.data.STry.try_body;
__auto_type catches = _t1058.data.STry.catches;
__auto_type finally_b = _t1058.data.STry.finally_b;
#line 2530 "src/parser.tr"
            Expr* _trret61 = box_expr(Expr_ctor_ETry(try_body, catches, finally_b));
            return _trret61;
        } else if (1) {
            __auto_type _ = _t1058;
#line 2532 "src/parser.tr"
            /* pass */
        }
    } else if (_t1014.tag == Token_KwAwait) {
#line 2534 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2535 "src/parser.tr"
        return box_expr(Expr_ctor_EAwait(Parser_parse_expr(self)));
    } else if (_t1014.tag == Token_KwYield) {
#line 2537 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2538 "src/parser.tr"
        return box_expr(Expr_ctor_EYield(Parser_parse_expr(self)));
    } else if ((_t1014.tag == Token_KwDef || _t1014.tag == Token_KwAsync)) {
#line 2540 "src/parser.tr"
        bool is_async = false;
#line 2541 "src/parser.tr"
        if (({ __auto_type _ord_t1059 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1059.tag == Token_make_KwAsync().tag)); _wr; })) {
#line 2542 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2543 "src/parser.tr"
            is_async = true;
        }
#line 2544 "src/parser.tr"
        __auto_type _t1060 = Parser_peek(self);
        if (_t1060.tag == Token_KwDef) {
#line 2546 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1060;
#line 2548 "src/parser.tr"
            /* pass */
        }
#line 2549 "src/parser.tr"
        __auto_type _t1061 = Parser_peek(self);
        if (_t1061.tag == Token_LParen) {
#line 2551 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1061;
#line 2553 "src/parser.tr"
            /* pass */
        }
#line 2554 "src/parser.tr"
        List_ptr* params = Parser_parse_param_list(self);
#line 2555 "src/parser.tr"
        Parser_close_params(self);
#line 2556 "src/parser.tr"
        AstType** return_type = (AstType**)(0LL);
#line 2557 "src/parser.tr"
        AstType** clo_throws = (AstType**)(0LL);
#line 2558 "src/parser.tr"
        if (({ __auto_type _ord_t1062 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1062.tag == Token_make_KwThrows().tag)); _wr; })) {
#line 2559 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2560 "src/parser.tr"
            clo_throws = box_asttype(Parser_parse_type(self));
        }
#line 2561 "src/parser.tr"
        if (({ __auto_type _ord_t1063 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1063.tag == Token_make_Arrow().tag)); _wr; })) {
#line 2562 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2563 "src/parser.tr"
            return_type = box_asttype(Parser_parse_type(self));
        }
#line 2564 "src/parser.tr"
        if ((((unsigned long long)(clo_throws)) != ((unsigned long long)(0LL)))) {
#line 2565 "src/parser.tr"
            AstType* clo_rt = AstType_init(_tr_str_lit_len("void", 4LL));
#line 2566 "src/parser.tr"
            if ((((unsigned long long)(return_type)) != ((unsigned long long)(0LL)))) {
#line 2566 "src/parser.tr"
                clo_rt = (*return_type);
            }
#line 2567 "src/parser.tr"
            return_type = box_asttype(throws_result_type(clo_rt, clo_throws));
        }
#line 2568 "src/parser.tr"
        __auto_type _t1064 = Parser_peek(self);
        if (_t1064.tag == Token_Colon) {
#line 2570 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1064;
#line 2572 "src/parser.tr"
            /* pass */
        }
#line 2573 "src/parser.tr"
        Block* body = Parser_parse_block(self);
#line 2574 "src/parser.tr"
        Expr* _trret62 = box_expr(Expr_ctor_EClosure(params, return_type, body, is_async));
        return _trret62;
    } else if (_t1014.tag == Token_KwLambda) {
#line 2578 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2579 "src/parser.tr"
        List_ptr* lparams = (void*)List_ptr_new();
#line 2580 "src/parser.tr"
        while (((({ __auto_type _ord_t1065 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1065.tag != Token_make_Colon().tag)); _wr; }) && ({ __auto_type _ord_t1066 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1066.tag != Token_make_Eof().tag)); _wr; })) && ({ __auto_type _ord_t1067 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1067.tag != Token_make_Newline().tag)); _wr; }))) {
#line 2581 "src/parser.tr"
            TrStr lpn = Parser_consume_ident(self);
#line 2582 "src/parser.tr"
            if (_tr_str_eqv((lpn), (_tr_str_lit_len("", 0LL)))) {
#line 2582 "src/parser.tr"
                _tr_str_release(lpn);
                break;
            }
#line 2583 "src/parser.tr"
            List_ptr_append(lparams, Param_init(lpn, (AstType**)(0LL)));
#line 2584 "src/parser.tr"
            if (({ __auto_type _ord_t1068 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1068.tag == Token_make_Comma().tag)); _wr; })) {
#line 2585 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
            _tr_str_release(lpn);
        }
#line 2586 "src/parser.tr"
        __auto_type _t1069 = Parser_peek(self);
        if (_t1069.tag == Token_Colon) {
#line 2588 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1069;
#line 2590 "src/parser.tr"
            Parser_emit_diag(self, _tr_str_lit_len("expected ':' after the parameters of a 'lambda'", 47LL), _tr_str_lit_len("write `lambda x, y: expr`", 25LL));
        }
#line 2591 "src/parser.tr"
        Expr* lbody_e = Parser_parse_expr(self);
#line 2592 "src/parser.tr"
        Block* lbody = Block_init();
#line 2593 "src/parser.tr"
        Block_push(lbody, box_stmt(Stmt_ctor_SReturn(lbody_e)));
#line 2594 "src/parser.tr"
        Expr* _trret63 = box_expr(Expr_ctor_EClosure(lparams, (AstType**)(0LL), lbody, false));
        return _trret63;
    } else if (_t1014.tag == Token_FStrLit) {
        __auto_type raw = _t1014.data.FStrLit.val;
__auto_type raw_blen = _t1014.data.FStrLit.blen;
#line 2596 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2597 "src/parser.tr"
        Expr* _trret64 = Parser_parse_fstring(self, raw, raw_blen);
        return _trret64;
    } else if (1) {
        __auto_type _ = _t1014;
#line 2599 "src/parser.tr"
        /* pass */
    }
#line 2600 "src/parser.tr"
    if ((!Parser_at_end(self))) {
#line 2601 "src/parser.tr"
        TrStr tok_desc = _tr_str_lit_len("token", 5LL);
#line 2602 "src/parser.tr"
        TrStr hint = _tr_str_lit_len("check for a typo, a missing ':' or unbalanced parentheses/brackets near this point.", 83LL);
#line 2603 "src/parser.tr"
        __auto_type _t1070 = Parser_peek(self);
        if (_t1070.tag == Token_Newline) {
#line 2605 "src/parser.tr"
            TrStr _strtmp_t1071 = _tr_str_lit_len("end of line", 11LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1071;
#line 2606 "src/parser.tr"
            TrStr _strtmp_t1072 = _tr_str_lit_len("an expression was expected before the end of this line - check for a missing value or trailing operator.", 104LL);
            _tr_str_release(hint);
            hint = _strtmp_t1072;
        } else if (_t1070.tag == Token_Indent) {
#line 2608 "src/parser.tr"
            TrStr _strtmp_t1073 = _tr_str_lit_len("indentation", 11LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1073;
#line 2609 "src/parser.tr"
            TrStr _strtmp_t1074 = _tr_str_lit_len("check that this line's indentation matches the surrounding block.", 65LL);
            _tr_str_release(hint);
            hint = _strtmp_t1074;
        } else if (_t1070.tag == Token_Dedent) {
#line 2611 "src/parser.tr"
            TrStr _strtmp_t1075 = _tr_str_lit_len("dedent", 6LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1075;
#line 2612 "src/parser.tr"
            TrStr _strtmp_t1076 = _tr_str_lit_len("check that this block is properly indented and closed.", 54LL);
            _tr_str_release(hint);
            hint = _strtmp_t1076;
        } else if (_t1070.tag == Token_Ident) {
            __auto_type n = _t1070.data.Ident.name;
#line 2614 "src/parser.tr"
            TrStr _strtmp_t1077 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("identifier '", 12LL)), (n))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1077;
#line 2615 "src/parser.tr"
            TrStr _strtmp_t1078 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("an operator, ':' or end of statement was expected before '", 58LL)), (n))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'.", 2LL))); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(hint);
            hint = _strtmp_t1078;
        } else if (_t1070.tag == Token_KwMut) {
            TrStr _strtmp_t1079 = _tr_str_lit_len("keyword 'mut'", 13LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1079;
        } else if (_t1070.tag == Token_KwConst) {
            TrStr _strtmp_t1080 = _tr_str_lit_len("keyword 'const'", 15LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1080;
        } else if (_t1070.tag == Token_KwPub) {
            TrStr _strtmp_t1081 = _tr_str_lit_len("keyword 'pub'", 13LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1081;
        } else if (_t1070.tag == Token_KwReturn) {
            TrStr _strtmp_t1082 = _tr_str_lit_len("keyword 'return'", 16LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1082;
        } else if (_t1070.tag == Token_KwIf) {
            TrStr _strtmp_t1083 = _tr_str_lit_len("keyword 'if'", 12LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1083;
        } else if (_t1070.tag == Token_KwWhile) {
            TrStr _strtmp_t1084 = _tr_str_lit_len("keyword 'while'", 15LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1084;
        } else if (_t1070.tag == Token_Comma) {
#line 2623 "src/parser.tr"
            TrStr _strtmp_t1085 = _tr_str_lit_len("','", 3LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1085;
#line 2624 "src/parser.tr"
            TrStr _strtmp_t1086 = _tr_str_lit_len("remove the extra ',' or add the missing item before it.", 55LL);
            _tr_str_release(hint);
            hint = _strtmp_t1086;
        } else if (_t1070.tag == Token_Colon) {
#line 2626 "src/parser.tr"
            TrStr _strtmp_t1087 = _tr_str_lit_len("':'", 3LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1087;
#line 2627 "src/parser.tr"
            TrStr _strtmp_t1088 = _tr_str_lit_len("remove the extra ':' or check the statement before it is complete.", 66LL);
            _tr_str_release(hint);
            hint = _strtmp_t1088;
        } else if (_t1070.tag == Token_RParen) {
#line 2629 "src/parser.tr"
            TrStr _strtmp_t1089 = _tr_str_lit_len("')'", 3LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1089;
#line 2630 "src/parser.tr"
            TrStr _strtmp_t1090 = _tr_str_lit_len("check for an extra ')' or a missing matching '('.", 49LL);
            _tr_str_release(hint);
            hint = _strtmp_t1090;
        } else if (_t1070.tag == Token_RBracket) {
#line 2632 "src/parser.tr"
            TrStr _strtmp_t1091 = _tr_str_lit_len("']'", 3LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1091;
#line 2633 "src/parser.tr"
            TrStr _strtmp_t1092 = _tr_str_lit_len("check for an extra ']' or a missing matching '['.", 49LL);
            _tr_str_release(hint);
            hint = _strtmp_t1092;
        } else if (_t1070.tag == Token_RBrace) {
#line 2635 "src/parser.tr"
            TrStr _strtmp_t1093 = _tr_str_lit_len("'}'", 3LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t1093;
#line 2636 "src/parser.tr"
            TrStr _strtmp_t1094 = _tr_str_lit_len("check for an extra '}' or a missing matching '{'.", 49LL);
            _tr_str_release(hint);
            hint = _strtmp_t1094;
        } else if (_t1070.tag == Token_Error) {
            __auto_type em = _t1070.data.Error.msg;
#line 2641 "src/parser.tr"
            if ((!_tr_str_eqv((em), (_tr_str_lit_len("?", 1LL))))) {
#line 2641 "src/parser.tr"
                Parser_emit_diag(self, em, _tr_str_lit_len("", 0LL));
            }
#line 2642 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2643 "src/parser.tr"
            Expr* _trret65 = box_expr(Expr_make_ELitNone());
            return _trret65;
        } else if (1) {
            __auto_type _ = _t1070;
            /* pass */
        }
#line 2645 "src/parser.tr"
        if (_tr_str_eqv((tok_desc), (_tr_str_lit_len("token", 5LL)))) {
#line 2648 "src/parser.tr"
            TrStr kw = _tr_str_lit_len("", 0LL);
#line 2649 "src/parser.tr"
            long long kln = Parser_cur_line(self);
#line 2650 "src/parser.tr"
            long long kcol = Parser_cur_col(self);
#line 2651 "src/parser.tr"
            if ((((_tr_str_lenv((self->src_text)) > 0LL) && (kln > 0LL)) && (kcol > 0LL))) {
#line 2652 "src/parser.tr"
                TrStr ksrc = ({ TrStr _apt_t1095 = _tr_str_retain(self->src_text); __auto_type _wr = (_nth_source_line(_apt_t1095, kln)); _tr_str_release(_apt_t1095); _wr; });
#line 2653 "src/parser.tr"
                long long kend = (kcol - 1LL);
#line 2654 "src/parser.tr"
                while (((kend < _tr_str_lenv((ksrc))) && (((_tr_str_char_at_codev((ksrc), kend) >= 97LL) && (_tr_str_char_at_codev((ksrc), kend) <= 122LL)) || (_tr_str_char_at_codev((ksrc), kend) == 95LL)))) {
#line 2655 "src/parser.tr"
                    kend = (kend + 1LL);
                }
#line 2656 "src/parser.tr"
                if ((kend > (kcol - 1LL))) {
#line 2656 "src/parser.tr"
                    TrStr _strtmp_t1096 = _tr_str_slicev((ksrc), (kcol - 1LL), kend);
                    _tr_str_release(kw);
                    kw = _strtmp_t1096;
                }
                _tr_str_release(ksrc);
            }
#line 2657 "src/parser.tr"
            bool kw_ok = ((_tr_str_lenv((kw)) > 1LL) && (_tr_str_lenv((kw)) < 16LL));
#line 2658 "src/parser.tr"
            long long ki = 0LL;
#line 2659 "src/parser.tr"
            while ((kw_ok && (ki < _tr_str_lenv((kw))))) {
#line 2660 "src/parser.tr"
                long long kc = _tr_str_char_at_codev((kw), ki);
#line 2661 "src/parser.tr"
                if ((!(((kc >= 97LL) && (kc <= 122LL)) || (kc == 95LL)))) {
#line 2661 "src/parser.tr"
                    kw_ok = false;
                }
#line 2662 "src/parser.tr"
                ki = (ki + 1LL);
            }
#line 2663 "src/parser.tr"
            if (kw_ok) {
#line 2664 "src/parser.tr"
                TrStr _strtmp_t1097 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("keyword '", 9LL)), (kw))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
                _tr_str_release(tok_desc);
                tok_desc = _strtmp_t1097;
#line 2665 "src/parser.tr"
                TrStr _strtmp_t1098 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (kw))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is a reserved word and cannot be used as a name or value here - rename it (for example '", 90LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (kw)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("_').", 4LL))); _tr_str_release(_tr_cl); _tr_cres; });
                _tr_str_release(hint);
                hint = _strtmp_t1098;
            }
            _tr_str_release(kw);
        }
#line 2666 "src/parser.tr"
        ({ TrStr _at_t1099 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unexpected ", 11LL)), (tok_desc))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" in expression", 14LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t1099, hint); _tr_str_release(_at_t1099); });
#line 2667 "src/parser.tr"
        self->pos = (self->pos + 1LL);
        _tr_str_release(tok_desc);
        _tr_str_release(hint);
    }
#line 2668 "src/parser.tr"
    return box_expr(Expr_make_ELitNone());
}

__attribute__((hot)) Expr* Parser_parse_fstring(Parser* self, TrStr raw, long long raw_blen) {
#line 2690 "src/parser.tr"
    List_ptr* fl = (void*)List_ptr_new();
#line 2691 "src/parser.tr"
    char* p = ((char*)(_tr_strz(raw)));
#line 2692 "src/parser.tr"
    long long i = 0LL;
#line 2693 "src/parser.tr"
    StringBuilder* sb = StringBuilder_init(64LL);
#line 2695 "src/parser.tr"
    while ((i < raw_blen)) {
#line 2696 "src/parser.tr"
        long long c = ((long long)((*_TR_PTR_OFF(p, i))));
#line 2697 "src/parser.tr"
        long long c_next = 0LL;
#line 2698 "src/parser.tr"
        if (((i + 1LL) < raw_blen)) {
#line 2698 "src/parser.tr"
            c_next = ((long long)((*_TR_PTR_OFF(p, (i + 1LL)))));
        }
#line 2700 "src/parser.tr"
        if ((((c == 123LL) && (c_next == 123LL)) || ((c == 125LL) && (c_next == 125LL)))) {
#line 2702 "src/parser.tr"
            StringBuilder_append_char(sb, c);
#line 2703 "src/parser.tr"
            i = (i + 2LL);
        } else if ((c == 123LL)) {
#line 2706 "src/parser.tr"
            if ((sb->buf->len > 0LL)) {
#line 2707 "src/parser.tr"
                ({ TrStr _ord_t1100 = (StringBuilder_to_owned(sb)); __auto_type _ord_t1101 = (sb->buf->len); List_ptr_append(fl, FStringPart_init_text(_ord_t1100, _ord_t1101)); _tr_str_release(_ord_t1100); });
#line 2708 "src/parser.tr"
                sb = StringBuilder_init(64LL);
            }
#line 2710 "src/parser.tr"
            i = (i + 1LL);
#line 2711 "src/parser.tr"
            StringBuilder* expr_sb = StringBuilder_init(64LL);
#line 2712 "src/parser.tr"
            long long depth = 1LL;
#line 2713 "src/parser.tr"
            while (((depth > 0LL) && (i < raw_blen))) {
#line 2714 "src/parser.tr"
                long long ec = ((long long)((*_TR_PTR_OFF(p, i))));
#line 2715 "src/parser.tr"
                if (((ec == 34LL) || (ec == 39LL))) {
#line 2718 "src/parser.tr"
                    StringBuilder_append_char(expr_sb, ec);
#line 2719 "src/parser.tr"
                    i = (i + 1LL);
#line 2720 "src/parser.tr"
                    while (((i < raw_blen) && (((long long)((*_TR_PTR_OFF(p, i)))) != ec))) {
#line 2721 "src/parser.tr"
                        long long sc = ((long long)((*_TR_PTR_OFF(p, i))));
#line 2722 "src/parser.tr"
                        StringBuilder_append_char(expr_sb, sc);
#line 2723 "src/parser.tr"
                        i = (i + 1LL);
#line 2724 "src/parser.tr"
                        if (((sc == 92LL) && (i < raw_blen))) {
#line 2725 "src/parser.tr"
                            StringBuilder_append_char(expr_sb, ((long long)((*_TR_PTR_OFF(p, i)))));
#line 2726 "src/parser.tr"
                            i = (i + 1LL);
                        }
                    }
#line 2727 "src/parser.tr"
                    if ((i < raw_blen)) {
#line 2728 "src/parser.tr"
                        StringBuilder_append_char(expr_sb, ec);
#line 2729 "src/parser.tr"
                        i = (i + 1LL);
                    }
#line 2730 "src/parser.tr"
                    continue;
                }
#line 2731 "src/parser.tr"
                if ((ec == 123LL)) {
#line 2731 "src/parser.tr"
                    depth = (depth + 1LL);
                }
#line 2732 "src/parser.tr"
                if ((ec == 125LL)) {
#line 2732 "src/parser.tr"
                    depth = (depth - 1LL);
                }
#line 2733 "src/parser.tr"
                if ((depth > 0LL)) {
#line 2733 "src/parser.tr"
                    StringBuilder_append_char(expr_sb, ec);
                }
#line 2734 "src/parser.tr"
                i = (i + 1LL);
            }
#line 2738 "src/parser.tr"
            TrStr expr_str = StringObj_as_str(StringBuilder_to_string(expr_sb));
#line 2739 "src/parser.tr"
            TrStr fmt_spec = _tr_str_lit_len("", 0LL);
#line 2740 "src/parser.tr"
            long long colon_pos = _find_fmt_colon(expr_str);
#line 2741 "src/parser.tr"
            if ((colon_pos >= 0LL)) {
#line 2742 "src/parser.tr"
                TrStr _fs = _tr_str_slicev((expr_str), (colon_pos + 1LL), _tr_str_lenv((expr_str)));
#line 2743 "src/parser.tr"
                TrStr _strtmp_t1102 = _tr_str_stripv((_fs));
                _tr_str_release(fmt_spec);
                fmt_spec = _strtmp_t1102;
#line 2744 "src/parser.tr"
                TrStr _es = _tr_str_slicev((expr_str), 0LL, colon_pos);
#line 2745 "src/parser.tr"
                TrStr _strtmp_t1103 = _tr_str_stripv((_es));
                _tr_str_release(expr_str);
                expr_str = _strtmp_t1103;
                _tr_str_release(_fs);
                _tr_str_release(_es);
            }
#line 2746 "src/parser.tr"
            Lexer* lexer = Lexer_init(expr_str);
#line 2747 "src/parser.tr"
            List_Token* _fstr_tokens = Lexer_tokenize(lexer);
#line 2748 "src/parser.tr"
            if ((_fstr_tokens->len > 0LL)) {
#line 2749 "src/parser.tr"
                Parser* parser = Parser_init(_fstr_tokens, lexer->token_lines);
#line 2750 "src/parser.tr"
                Expr* e = Parser_parse_expr(parser);
#line 2751 "src/parser.tr"
                if ((_tr_str_lenv((fmt_spec)) > 0LL)) {
#line 2752 "src/parser.tr"
                    FStringPart* fpart = FStringPart_init_expr_fmt(e, fmt_spec);
#line 2754 "src/parser.tr"
                    long long sk = 0LL;
#line 2755 "src/parser.tr"
                    while ((sk < _tr_str_lenv((fmt_spec)))) {
#line 2756 "src/parser.tr"
                        if ((_tr_str_char_at_codev((fmt_spec), sk) == 123LL)) {
#line 2757 "src/parser.tr"
                            long long se = (sk + 1LL);
#line 2758 "src/parser.tr"
                            while (((se < _tr_str_lenv((fmt_spec))) && (_tr_str_char_at_codev((fmt_spec), se) != 125LL))) {
#line 2758 "src/parser.tr"
                                se = (se + 1LL);
                            }
#line 2759 "src/parser.tr"
                            if ((se >= _tr_str_lenv((fmt_spec)))) {
#line 2759 "src/parser.tr"
                                break;
                            }
#line 2760 "src/parser.tr"
                            TrStr sub_raw = _tr_str_slicev((fmt_spec), (sk + 1LL), se);
#line 2761 "src/parser.tr"
                            TrStr sub_src = _tr_str_stripv((sub_raw));
#line 2762 "src/parser.tr"
                            Lexer* slex = Lexer_init(sub_src);
#line 2763 "src/parser.tr"
                            List_Token* stoks = Lexer_tokenize(slex);
#line 2764 "src/parser.tr"
                            if ((stoks->len > 0LL)) {
#line 2765 "src/parser.tr"
                                Parser* sparser = Parser_init(stoks, slex->token_lines);
#line 2766 "src/parser.tr"
                                ({ __auto_type _ord_t1104 = (Parser_parse_expr(sparser)); List_ptr_append(fpart->spec_args, _ord_t1104); });
                                _tr_obj_release(sparser, _trdrop_Parser);
                            }
#line 2767 "src/parser.tr"
                            sk = (se + 1LL);
                            _tr_str_release(sub_raw);
                            _tr_str_release(sub_src);
                            _tr_obj_release(slex, _trdrop_Lexer);
                        } else {
#line 2769 "src/parser.tr"
                            sk = (sk + 1LL);
                        }
                    }
#line 2770 "src/parser.tr"
                    List_ptr_append(fl, _tr_obj_retain(fpart));
                    _tr_obj_release(fpart, _trdrop_FStringPart);
                } else {
#line 2772 "src/parser.tr"
                    List_ptr_append(fl, FStringPart_init_expr(e));
                }
                _tr_obj_release(parser, _trdrop_Parser);
            }
            _tr_str_release(expr_str);
            _tr_str_release(fmt_spec);
            _tr_obj_release(lexer, _trdrop_Lexer);
            StringBuilder__tr_fn_free(expr_sb);
        } else if (((c == 92LL) && ((i + 1LL) < raw_blen))) {
#line 2774 "src/parser.tr"
            long long esc = ((long long)((*_TR_PTR_OFF(p, (i + 1LL)))));
#line 2775 "src/parser.tr"
            if ((esc == 110LL)) {
#line 2775 "src/parser.tr"
                StringBuilder_append_char(sb, 10LL);
            } else if ((esc == 116LL)) {
#line 2776 "src/parser.tr"
                StringBuilder_append_char(sb, 9LL);
            } else if ((esc == 114LL)) {
#line 2777 "src/parser.tr"
                StringBuilder_append_char(sb, 13LL);
            } else if ((esc == 92LL)) {
#line 2778 "src/parser.tr"
                StringBuilder_append_char(sb, 92LL);
            } else if ((esc == 39LL)) {
#line 2779 "src/parser.tr"
                StringBuilder_append_char(sb, 39LL);
            } else if ((esc == 34LL)) {
#line 2780 "src/parser.tr"
                StringBuilder_append_char(sb, 34LL);
            } else if ((esc == 48LL)) {
#line 2781 "src/parser.tr"
                StringBuilder_append_char(sb, 0LL);
            } else if (((((esc == 120LL) || (esc == 117LL)) || (esc == 85LL)) && _fstr_hex_ok(p, (i + 2LL), raw_blen, esc))) {
#line 2784 "src/parser.tr"
                long long fnd = 2LL;
#line 2785 "src/parser.tr"
                if ((esc == 117LL)) {
#line 2785 "src/parser.tr"
                    fnd = 4LL;
                }
#line 2786 "src/parser.tr"
                if ((esc == 85LL)) {
#line 2786 "src/parser.tr"
                    fnd = 8LL;
                }
#line 2787 "src/parser.tr"
                long long fhv = 0LL;
#line 2788 "src/parser.tr"
                long long fk = 0LL;
#line 2789 "src/parser.tr"
                while ((fk < fnd)) {
#line 2790 "src/parser.tr"
                    fhv = ((fhv * 16LL) + lex_hex_val(((long long)((*_TR_PTR_OFF(p, ((i + 2LL) + fk)))))));
#line 2791 "src/parser.tr"
                    fk = (fk + 1LL);
                }
#line 2792 "src/parser.tr"
                if ((esc == 120LL)) {
#line 2792 "src/parser.tr"
                    StringBuilder_append_char(sb, fhv);
                } else {
#line 2793 "src/parser.tr"
                    lex_append_utf8(sb, fhv);
                }
#line 2794 "src/parser.tr"
                i = (i + fnd);
            } else {
#line 2798 "src/parser.tr"
                StringBuilder_append_char(sb, 92LL);
#line 2799 "src/parser.tr"
                StringBuilder_append_char(sb, esc);
            }
#line 2800 "src/parser.tr"
            i = (i + 2LL);
        } else {
#line 2802 "src/parser.tr"
            StringBuilder_append_char(sb, c);
#line 2803 "src/parser.tr"
            i = (i + 1LL);
        }
    }
#line 2805 "src/parser.tr"
    if ((sb->buf->len > 0LL)) {
#line 2806 "src/parser.tr"
        ({ TrStr _ord_t1105 = (StringBuilder_to_owned(sb)); __auto_type _ord_t1106 = (sb->buf->len); List_ptr_append(fl, FStringPart_init_text(_ord_t1105, _ord_t1106)); _tr_str_release(_ord_t1105); });
    }
#line 2808 "src/parser.tr"
    StringBuilder__tr_fn_free(sb);
    return box_expr(Expr_ctor_EFString(fl));
}

__attribute__((hot)) long long Parser_nesting_too_deep(Parser* self) {
#line 2814 "src/parser.tr"
    long long depth = 0LL;
#line 2815 "src/parser.tr"
    long long indent = 0LL;
#line 2816 "src/parser.tr"
    long long run = 0LL;
#line 2817 "src/parser.tr"
    long long lam = 0LL;
#line 2818 "src/parser.tr"
    bool prev_colon = false;
#line 2819 "src/parser.tr"
    long long i = 0LL;
#line 2820 "src/parser.tr"
    while ((i < self->tokens->len)) {
#line 2821 "src/parser.tr"
        bool is_prefix = false;
#line 2822 "src/parser.tr"
        __auto_type _t1107 = List_Token_get(self->tokens, i);
        if (_t1107.tag == Token_KwLambda) {
#line 2824 "src/parser.tr"
            if (prev_colon) {
#line 2824 "src/parser.tr"
                lam = (lam + 1LL);
            } else {
#line 2825 "src/parser.tr"
                lam = 0LL;
            }
        } else if (_t1107.tag == Token_Colon) {
            /* pass */
        } else if ((_t1107.tag == Token_Newline || _t1107.tag == Token_Comma || _t1107.tag == Token_RParen || _t1107.tag == Token_RBracket || _t1107.tag == Token_RBrace)) {
            lam = 0LL;
        } else if (1) {
            __auto_type _ = _t1107;
            /* pass */
        }
#line 2829 "src/parser.tr"
        prev_colon = ({ __auto_type _ord_t1108 = (List_Token_get(self->tokens, i)); __auto_type _wr = ((_ord_t1108.tag == Token_make_Colon().tag)); _wr; });
#line 2830 "src/parser.tr"
        __auto_type _t1109 = List_Token_get(self->tokens, i);
        if ((_t1109.tag == Token_LParen || _t1109.tag == Token_LBracket || _t1109.tag == Token_LBrace)) {
#line 2832 "src/parser.tr"
            depth = (depth + 1LL);
        } else if ((_t1109.tag == Token_RParen || _t1109.tag == Token_RBracket || _t1109.tag == Token_RBrace)) {
#line 2834 "src/parser.tr"
            if ((depth > 0LL)) {
#line 2834 "src/parser.tr"
                depth = (depth - 1LL);
            }
        } else if (_t1109.tag == Token_Indent) {
#line 2836 "src/parser.tr"
            indent = (indent + 1LL);
        } else if (_t1109.tag == Token_Dedent) {
#line 2838 "src/parser.tr"
            if ((indent > 0LL)) {
#line 2838 "src/parser.tr"
                indent = (indent - 1LL);
            }
        } else if ((_t1109.tag == Token_Minus || _t1109.tag == Token_Tilde || _t1109.tag == Token_KwNot || _t1109.tag == Token_KwAwait || _t1109.tag == Token_Bang)) {
#line 2840 "src/parser.tr"
            is_prefix = true;
        } else if (1) {
            __auto_type _ = _t1109;
#line 2842 "src/parser.tr"
            /* pass */
        }
#line 2843 "src/parser.tr"
        if (is_prefix) {
#line 2843 "src/parser.tr"
            run = (run + 1LL);
        } else {
#line 2844 "src/parser.tr"
            run = 0LL;
        }
#line 2845 "src/parser.tr"
        if (((((depth > 120LL) || (indent > 100LL)) || (run > 120LL)) || (lam > 100LL))) {
#line 2845 "src/parser.tr"
            return i;
        }
#line 2846 "src/parser.tr"
        i = (i + 1LL);
    }
#line 2847 "src/parser.tr"
    return (-1LL);
}

__attribute__((hot)) Program* Parser_parse_program(Parser* self) {
#line 2850 "src/parser.tr"
    Program* prog = Program_init();
#line 2851 "src/parser.tr"
    long long deep_at = Parser_nesting_too_deep(self);
#line 2852 "src/parser.tr"
    if ((deep_at >= 0LL)) {
#line 2853 "src/parser.tr"
        self->pos = deep_at;
#line 2854 "src/parser.tr"
        Parser_emit_diag(self, _tr_str_lit_len("this construct is nested too deeply", 35LL), _tr_str_lit_len("the compiler supports at most 120 nested brackets, 100 nested blocks or 120 chained prefix operators - split the expression or move the inner part into a helper function.", 170LL));
#line 2855 "src/parser.tr"
        self->pos = self->tokens->len;
#line 2856 "src/parser.tr"
        return prog;
    }
#line 2859 "src/parser.tr"
    long long ue_saved = self->pos;
#line 2860 "src/parser.tr"
    long long ue = 0LL;
#line 2861 "src/parser.tr"
    while ((ue < self->tokens->len)) {
#line 2862 "src/parser.tr"
        __auto_type _t1110 = List_Token_get(self->tokens, ue);
        if (_t1110.tag == Token_Error) {
            __auto_type uem = _t1110.data.Error.msg;
#line 2864 "src/parser.tr"
            if (_tr_str_eqv((uem), (_tr_str_lit_len("?", 1LL)))) {
#line 2865 "src/parser.tr"
                self->pos = ue;
#line 2866 "src/parser.tr"
                Parser_emit_diag(self, _tr_str_lit_len("[LEX-2] unexpected character in the source", 42LL), _tr_str_lit_len("remove it, or check the encoding (a stray byte from a bad copy/paste is the usual cause); only identifiers, operators and punctuation may appear outside strings and comments.", 174LL));
            }
        } else if (1) {
            __auto_type _ = _t1110;
            /* pass */
        }
#line 2868 "src/parser.tr"
        ue = (ue + 1LL);
    }
#line 2869 "src/parser.tr"
    self->pos = ue_saved;
#line 2870 "src/parser.tr"
    Parser_skip_newlines_and_indent(self);
#line 2871 "src/parser.tr"
    while ((!Parser_at_end(self))) {
#line 2876 "src/parser.tr"
        bool sk = true;
#line 2877 "src/parser.tr"
        while (sk) {
#line 2878 "src/parser.tr"
            sk = false;
#line 2879 "src/parser.tr"
            __auto_type _t1111 = Parser_peek(self);
            if ((_t1111.tag == Token_Newline || _t1111.tag == Token_Dedent)) {
#line 2881 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2882 "src/parser.tr"
                sk = true;
            } else if (_t1111.tag == Token_Indent) {
#line 2884 "src/parser.tr"
                Parser_emit_diag(self, _tr_str_lit_len("unexpected indentation", 22LL), _tr_str_lit_len("this line is indented but no block was opened above it (a statement ending in ':' and its own line) — remove the extra indentation.", 133LL));
#line 2885 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2886 "src/parser.tr"
                sk = true;
            } else if (1) {
                __auto_type _ = _t1111;
#line 2888 "src/parser.tr"
                /* pass */
            }
        }
#line 2889 "src/parser.tr"
        if ((!Parser_at_end(self))) {
#line 2890 "src/parser.tr"
            ({ __auto_type _ord_t1112 = (Parser_cur_line(self)); List_i64_append(self->decl_lines, _ord_t1112); });
#line 2891 "src/parser.tr"
            Program_push(prog, Parser_parse_decl(self));
        }
    }
#line 2892 "src/parser.tr"
    return prog;
}

__attribute__((hot)) Decl* Parser_parse_decl(Parser* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 2895 "src/parser.tr"
    List_ptr* decorators = (void*)List_ptr_new();
#line 2896 "src/parser.tr"
    while (({ __auto_type _ord_t1113 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1113.tag == Token_make_At().tag)); _wr; })) {
#line 2897 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2898 "src/parser.tr"
        TrStr name = Parser_consume_ident(self);
#line 2899 "src/parser.tr"
        Decorator* d = Decorator_init(name);
#line 2900 "src/parser.tr"
        if (({ __auto_type _ord_t1114 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1114.tag == Token_make_LParen().tag)); _wr; })) {
#line 2901 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2902 "src/parser.tr"
            { void* _cfn_t1116 = (void*)(((List_ptr*)_tr_coll_retain(Parser_parse_arg_list(self)))); void* _cfo_t1116 = (void*)(d->args); d->args = (List_ptr*)_cfn_t1116; _tr_ar_coll(_cfo_t1116, ({ static const _TrDropDesc _tdd_t1115 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1115; })); }
        }
#line 2903 "src/parser.tr"
        List_ptr_append(decorators, _tr_obj_retain(d));
#line 2904 "src/parser.tr"
        Parser_expect_newline(self);
        _tr_str_release(name);
        _tr_obj_release(d, _trdrop_Decorator);
    }
#line 2906 "src/parser.tr"
    bool is_public = false;
#line 2907 "src/parser.tr"
    bool is_export = false;
#line 2910 "src/parser.tr"
    bool _scan_mods = true;
#line 2911 "src/parser.tr"
    while (_scan_mods) {
#line 2912 "src/parser.tr"
        _scan_mods = false;
#line 2913 "src/parser.tr"
        __auto_type _t1117 = Parser_peek(self);
        if (_t1117.tag == Token_KwPub) {
#line 2915 "src/parser.tr"
            is_public = true;
#line 2916 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2917 "src/parser.tr"
            _scan_mods = true;
        } else if (_t1117.tag == Token_KwExport) {
#line 2919 "src/parser.tr"
            is_export = true;
#line 2920 "src/parser.tr"
            is_public = true;
#line 2921 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2922 "src/parser.tr"
            _scan_mods = true;
        } else if (1) {
            __auto_type _ = _t1117;
#line 2924 "src/parser.tr"
            /* pass */
        }
    }
#line 2925 "src/parser.tr"
    Parser_take_unsafe_def(self);
#line 2926 "src/parser.tr"
    __auto_type _t1118 = Parser_peek(self);
    if (_t1118.tag == Token_KwFrom) {
#line 2928 "src/parser.tr"
        Decl* _trret66 = Parser_parse_from_import(self);
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return _trret66;
    } else if (_t1118.tag == Token_KwImport) {
#line 2930 "src/parser.tr"
        Decl* _trret67 = Parser_parse_import(self);
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return _trret67;
    } else if (_t1118.tag == Token_Ident) {
        __auto_type type_kw = _t1118.data.Ident.name;
#line 2935 "src/parser.tr"
        if ((_tr_str_eqv((type_kw), (_tr_str_lit_len("newtype", 7LL))) && ((self->pos + 2LL) < self->tokens->len))) {
#line 2936 "src/parser.tr"
            __auto_type _t1119 = List_Token_get(self->tokens, (self->pos + 1LL));
            if (_t1119.tag == Token_Ident) {
                __auto_type _ntpk = _t1119.data.Ident.name;
#line 2938 "src/parser.tr"
                if (({ __auto_type _ord_t1120 = (List_Token_get(self->tokens, (self->pos + 2LL))); __auto_type _wr = ((_ord_t1120.tag == Token_make_Eq().tag)); _wr; })) {
#line 2939 "src/parser.tr"
                    Decl* _trret68 = Parser_parse_newtype_decl(self, is_public, decorators);
                    return _trret68;
                }
            } else if (1) {
                __auto_type _ = _t1119;
                /* pass */
            }
        }
#line 2942 "src/parser.tr"
        if (_tr_str_eqv((type_kw), (_tr_str_lit_len("type", 4LL)))) {
#line 2943 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2944 "src/parser.tr"
            TrStr alias_name = Parser_consume_ident(self);
#line 2945 "src/parser.tr"
            if (({ __auto_type _ord_t1121 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1121.tag == Token_make_Eq().tag)); _wr; })) {
#line 2946 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2947 "src/parser.tr"
                AstType* target_ty = Parser_parse_type(self);
#line 2948 "src/parser.tr"
                Parser_expect_newline(self);
#line 2949 "src/parser.tr"
                Decl* _trret69 = box_decl(Decl_ctor_DTypeAlias(alias_name, box_asttype(target_ty)));
                _tr_str_release(alias_name);
                return _trret69;
            }
            _tr_str_release(alias_name);
        }
    } else if (_t1118.tag == Token_KwDef) {
#line 2951 "src/parser.tr"
        long long _fline = Parser_cur_line(self);
#line 2952 "src/parser.tr"
        long long _fpos = (self->pos + 1LL);
#line 2953 "src/parser.tr"
        FunctionDef* f = Parser_parse_function_def(self, false);
#line 2954 "src/parser.tr"
        if (((f->body->stmts->len == 0LL) && (!_tr_str_eqv((f->name), (_tr_str_lit_len("", 0LL)))))) {
#line 2957 "src/parser.tr"
            long long _fend = self->pos;
#line 2958 "src/parser.tr"
            self->pos = _fpos;
#line 2959 "src/parser.tr"
            ({ TrStr _at_t1122 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("function '", 10LL)), (f->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' has no body", 13LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t1122, _tr_str_lit_len("add ':' and an indented body (use 'pass' for an empty one), or declare it inside an 'extern \"C\":' block if it is defined in C.", 126LL)); _tr_str_release(_at_t1122); });
#line 2960 "src/parser.tr"
            self->pos = _fend;
        }
#line 2961 "src/parser.tr"
        f->line = _fline;
#line 2962 "src/parser.tr"
        f->is_public = is_public;
#line 2963 "src/parser.tr"
        f->is_export = is_export;
#line 2964 "src/parser.tr"
        { void* _cfn_t1125 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1125 = (void*)(f->decorators); f->decorators = (List_ptr*)_cfn_t1125; _tr_ar_coll(_cfo_t1125, ({ static const _TrDropDesc _tdd_t1123 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1124 = {_TR_DK_LIST_PTR, &_tdd_t1123, 0}; &_tdd_t1124; })); }
#line 2965 "src/parser.tr"
        Decl* _trret70 = box_decl(Decl_ctor_DFunction(f));
        return _trret70;
    } else if (_t1118.tag == Token_KwClass) {
#line 2967 "src/parser.tr"
        long long _cline = Parser_cur_line(self);
#line 2968 "src/parser.tr"
        Decl* c_ptr = Parser_parse_class_decl(self);
#line 2969 "src/parser.tr"
        __auto_type _t1126 = (*c_ptr);
        if (_t1126.tag == Decl_DClass) {
            __auto_type c = _t1126.data.DClass.cls;
#line 2971 "src/parser.tr"
            c->line = _cline;
#line 2972 "src/parser.tr"
            c->is_public = is_public;
#line 2979 "src/parser.tr"
            bool _is_vt = false;
#line 2980 "src/parser.tr"
            long long _dvi = 0LL;
#line 2981 "src/parser.tr"
            while ((_dvi < decorators->len)) {
#line 2982 "src/parser.tr"
                TrStr _dvn = _tr_str_retain(((Decorator*)List_ptr_get(decorators, _dvi))->name);
#line 2983 "src/parser.tr"
                if ((((_tr_str_eqv((_dvn), (_tr_str_lit_len("value_type", 10LL))) || _tr_str_eqv((_dvn), (_tr_str_lit_len("packed", 6LL)))) || _tr_str_eqv((_dvn), (_tr_str_lit_len("aligned", 7LL)))) || _tr_str_eqv((_dvn), (_tr_str_lit_len("union", 5LL))))) {
#line 2983 "src/parser.tr"
                    _is_vt = true;
                }
#line 2984 "src/parser.tr"
                _dvi = (_dvi + 1LL);
                _tr_str_release(_dvn);
            }
#line 2985 "src/parser.tr"
            c->is_class = (!_is_vt);
#line 2986 "src/parser.tr"
            { void* _cfn_t1129 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1129 = (void*)(c->decorators); c->decorators = (List_ptr*)_cfn_t1129; _tr_ar_coll(_cfo_t1129, ({ static const _TrDropDesc _tdd_t1127 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1128 = {_TR_DK_LIST_PTR, &_tdd_t1127, 0}; &_tdd_t1128; })); }
#line 2987 "src/parser.tr"
            { /* unsafe block */
#line 2987 "src/parser.tr"
                (*c_ptr = Decl_ctor_DClass(c));
            }
        } else if (1) {
            __auto_type _ = _t1126;
#line 2989 "src/parser.tr"
            /* pass */
        }
#line 2990 "src/parser.tr"
        return c_ptr;
    } else if (_t1118.tag == Token_KwEnum) {
#line 2992 "src/parser.tr"
        long long _eline = Parser_cur_line(self);
#line 2993 "src/parser.tr"
        Decl* e_ptr = Parser_parse_enum_decl(self);
#line 2994 "src/parser.tr"
        __auto_type _t1130 = (*e_ptr);
        if (_t1130.tag == Decl_DEnum) {
            __auto_type e = _t1130.data.DEnum.enm;
#line 2996 "src/parser.tr"
            e->line = _eline;
#line 2997 "src/parser.tr"
            e->is_public = is_public;
#line 2998 "src/parser.tr"
            { void* _cfn_t1133 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1133 = (void*)(e->decorators); e->decorators = (List_ptr*)_cfn_t1133; _tr_ar_coll(_cfo_t1133, ({ static const _TrDropDesc _tdd_t1131 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1132 = {_TR_DK_LIST_PTR, &_tdd_t1131, 0}; &_tdd_t1132; })); }
#line 2999 "src/parser.tr"
            { /* unsafe block */
#line 2999 "src/parser.tr"
                (*e_ptr = Decl_ctor_DEnum(e));
            }
        } else if (1) {
            __auto_type _ = _t1130;
#line 3001 "src/parser.tr"
            /* pass */
        }
#line 3002 "src/parser.tr"
        return e_ptr;
    } else if (_t1118.tag == Token_KwInterface) {
#line 3004 "src/parser.tr"
        long long _iline = Parser_cur_line(self);
#line 3005 "src/parser.tr"
        Decl* i_ptr = Parser_parse_interface_decl(self);
#line 3006 "src/parser.tr"
        __auto_type _t1134 = (*i_ptr);
        if (_t1134.tag == Decl_DInterface) {
            __auto_type i = _t1134.data.DInterface.iface;
#line 3008 "src/parser.tr"
            i->line = _iline;
#line 3009 "src/parser.tr"
            i->is_public = is_public;
#line 3010 "src/parser.tr"
            { void* _cfn_t1137 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1137 = (void*)(i->decorators); i->decorators = (List_ptr*)_cfn_t1137; _tr_ar_coll(_cfo_t1137, ({ static const _TrDropDesc _tdd_t1135 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1136 = {_TR_DK_LIST_PTR, &_tdd_t1135, 0}; &_tdd_t1136; })); }
#line 3011 "src/parser.tr"
            { /* unsafe block */
#line 3011 "src/parser.tr"
                (*i_ptr = Decl_ctor_DInterface(i));
            }
        } else if (1) {
            __auto_type _ = _t1134;
#line 3013 "src/parser.tr"
            /* pass */
        }
#line 3014 "src/parser.tr"
        return i_ptr;
    } else if (_t1118.tag == Token_KwExtend) {
#line 3016 "src/parser.tr"
        return Parser_parse_extend_decl(self);
    } else if (_t1118.tag == Token_KwDecorator) {
#line 3018 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3019 "src/parser.tr"
        long long _dl = Parser_cur_line(self);
#line 3020 "src/parser.tr"
        FunctionDef* _df = Parser_parse_function_def(self, false);
#line 3021 "src/parser.tr"
        _df->line = _dl;
#line 3022 "src/parser.tr"
        _df->is_public = is_public;
#line 3023 "src/parser.tr"
        Decl* _trret71 = box_decl(Decl_ctor_DDecoratorDef(_df));
        return _trret71;
    } else if (_t1118.tag == Token_KwMacro) {
#line 3028 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3029 "src/parser.tr"
        long long _ml = Parser_cur_line(self);
#line 3030 "src/parser.tr"
        FunctionDef* _mf = Parser_parse_function_def(self, false);
#line 3031 "src/parser.tr"
        _mf->line = _ml;
#line 3032 "src/parser.tr"
        _mf->is_public = is_public;
#line 3033 "src/parser.tr"
        _mf->is_macro = true;
#line 3034 "src/parser.tr"
        Decl* _trret72 = box_decl(Decl_ctor_DDecoratorDef(_mf));
        return _trret72;
    } else if (_t1118.tag == Token_KwExtern) {
#line 3036 "src/parser.tr"
        return Parser_parse_extern_decl(self);
    } else if (_t1118.tag == Token_KwAsync) {
#line 3038 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3039 "src/parser.tr"
        __auto_type _t1138 = Parser_peek(self);
        if (_t1138.tag == Token_KwDef) {
#line 3041 "src/parser.tr"
            FunctionDef* f = Parser_parse_function_def(self, false);
#line 3042 "src/parser.tr"
            f->is_async = true;
#line 3043 "src/parser.tr"
            f->is_public = is_public;
#line 3044 "src/parser.tr"
            f->is_export = is_export;
#line 3045 "src/parser.tr"
            { void* _cfn_t1141 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1141 = (void*)(f->decorators); f->decorators = (List_ptr*)_cfn_t1141; _tr_ar_coll(_cfo_t1141, ({ static const _TrDropDesc _tdd_t1139 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1140 = {_TR_DK_LIST_PTR, &_tdd_t1139, 0}; &_tdd_t1140; })); }
#line 3046 "src/parser.tr"
            Decl* _trret73 = box_decl(Decl_ctor_DFunction(f));
            return _trret73;
        } else if (1) {
            __auto_type _ = _t1138;
#line 3048 "src/parser.tr"
            /* pass */
        }
    } else if (1) {
        __auto_type _ = _t1118;
#line 3050 "src/parser.tr"
        /* pass */
    }
#line 3051 "src/parser.tr"
    Stmt* tl_stmt = Parser_parse_stmt(self);
#line 3052 "src/parser.tr"
    if ((is_public && (((unsigned long long)(tl_stmt)) != ((unsigned long long)(0LL))))) {
#line 3053 "src/parser.tr"
        __auto_type _t1142 = (*tl_stmt);
        if (_t1142.tag == Stmt_SLet) {
            __auto_type pg_name = _t1142.data.SLet.name;
            List_TrStr_append(self->pub_globals, pg_name);
        } else if (_t1142.tag == Stmt_SAssign) {
            __auto_type pg_t = _t1142.data.SAssign.target;
#line 3056 "src/parser.tr"
            __auto_type _t1143 = (*pg_t);
            if (_t1143.tag == Expr_EIdent) {
                __auto_type pg_n = _t1143.data.EIdent.name;
                List_TrStr_append(self->pub_globals, pg_n);
            } else if (1) {
                __auto_type _ = _t1143;
                /* pass */
            }
        } else if (1) {
            __auto_type _ = _t1142;
            /* pass */
        }
    }
#line 3060 "src/parser.tr"
    return box_decl(Decl_ctor_DTopLevelStmt(tl_stmt));
}

__attribute__((hot)) Decl* Parser_parse_from_import(Parser* self) {
#line 3073 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3074 "src/parser.tr"
    TrStr path = Parser_consume_module_ident(self);
#line 3075 "src/parser.tr"
    while (({ __auto_type _ord_t1144 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1144.tag == Token_make_Dot().tag)); _wr; })) {
#line 3076 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3077 "src/parser.tr"
        ({ TrStr _ap_t1145 = (_tr_str_lit_len(".", 1LL)); TrStr _ap_t1146 = (Parser_consume_module_ident(self)); _tr_str_append(&path, _ap_t1145); _tr_str_append(&path, _ap_t1146); _tr_str_release(_ap_t1146); });
    }
#line 3078 "src/parser.tr"
    __auto_type _t1147 = Parser_peek(self);
    if (_t1147.tag == Token_KwImport) {
#line 3080 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1147;
#line 3083 "src/parser.tr"
        ({ TrStr _at_t1148 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("write `from ", 12LL)), (path))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" import Name`.", 14LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _tr_str_lit_len("expected 'import' after the module path in a 'from' import", 58LL), _at_t1148); _tr_str_release(_at_t1148); });
    }
#line 3084 "src/parser.tr"
    List_ptr* il = (void*)List_ptr_new();
#line 3085 "src/parser.tr"
    bool multi = false;
#line 3086 "src/parser.tr"
    __auto_type _t1149 = Parser_peek(self);
    if ((_t1149.tag == Token_LParen || _t1149.tag == Token_LBracket)) {
#line 3088 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3089 "src/parser.tr"
        multi = true;
    } else if (1) {
        __auto_type _ = _t1149;
#line 3091 "src/parser.tr"
        /* pass */
    }
#line 3092 "src/parser.tr"
    bool going = true;
#line 3093 "src/parser.tr"
    while (going) {
#line 3096 "src/parser.tr"
        if (multi) {
#line 3097 "src/parser.tr"
            Parser_skip_newlines_and_indent(self);
        } else {
#line 3099 "src/parser.tr"
            Parser_skip_newlines(self);
        }
#line 3100 "src/parser.tr"
        __auto_type _t1150 = Parser_peek(self);
        if ((_t1150.tag == Token_RParen || _t1150.tag == Token_RBracket || _t1150.tag == Token_Eof)) {
#line 3102 "src/parser.tr"
            going = false;
        } else if ((_t1150.tag == Token_Newline || _t1150.tag == Token_Dedent)) {
#line 3104 "src/parser.tr"
            if ((!multi)) {
#line 3105 "src/parser.tr"
                going = false;
            }
        } else if (1) {
            __auto_type _ = _t1150;
#line 3107 "src/parser.tr"
            /* pass */
        }
#line 3108 "src/parser.tr"
        if (going) {
#line 3112 "src/parser.tr"
            if (({ __auto_type _ord_t1151 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1151.tag == Token_make_Star().tag)); _wr; })) {
#line 3113 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3114 "src/parser.tr"
                List_ptr_append(il, ImportItem_init(_tr_str_lit_len("*", 1LL)));
#line 3115 "src/parser.tr"
                if (({ __auto_type _ord_t1152 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1152.tag == Token_make_Comma().tag)); _wr; })) {
#line 3116 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                } else if ((!multi)) {
#line 3118 "src/parser.tr"
                    going = false;
                }
            } else {
#line 3120 "src/parser.tr"
                TrStr item_name = Parser_consume_ident(self);
#line 3121 "src/parser.tr"
                if ((!_tr_str_eqv((item_name), (_tr_str_lit_len("", 0LL))))) {
#line 3122 "src/parser.tr"
                    ImportItem* item = ImportItem_init(item_name);
#line 3124 "src/parser.tr"
                    if (({ __auto_type _ord_t1153 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1153.tag == Token_make_KwAs().tag)); _wr; })) {
#line 3125 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
#line 3126 "src/parser.tr"
                        TrStr _sfo_t1154 = item->alias;
                        item->alias = Parser_consume_ident(self);
                        _tr_str_release(_sfo_t1154);
#line 3127 "src/parser.tr"
                        if ((!_tr_str_eqv((item->alias), (_tr_str_lit_len("", 0LL))))) {
#line 3130 "src/parser.tr"
                            _tr_dict_set_str(self->import_aliases, _tr_strz(item->alias), _tr_str_box(_tr_str_retain(item->name)));
                        }
                    }
#line 3131 "src/parser.tr"
                    List_ptr_append(il, _tr_obj_retain(item));
#line 3132 "src/parser.tr"
                    if (({ __auto_type _ord_t1155 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1155.tag == Token_make_Comma().tag)); _wr; })) {
#line 3133 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    } else if ((!multi)) {
#line 3135 "src/parser.tr"
                        going = false;
                    }
                    _tr_obj_release(item, _trdrop_ImportItem);
                } else {
#line 3137 "src/parser.tr"
                    going = false;
                }
                _tr_str_release(item_name);
            }
        }
    }
#line 3139 "src/parser.tr"
    if (multi) {
#line 3140 "src/parser.tr"
        __auto_type _t1156 = Parser_peek(self);
        if ((_t1156.tag == Token_RParen || _t1156.tag == Token_RBracket)) {
#line 3142 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1156;
#line 3144 "src/parser.tr"
            /* pass */
        }
    }
#line 3145 "src/parser.tr"
    Parser_expect_newline(self);
#line 3146 "src/parser.tr"
    Decl* _trret74 = box_decl(Decl_ctor_DFromImport(path, il));
    _tr_str_release(path);
    return _trret74;
}

__attribute__((hot)) Decl* Parser_parse_import(Parser* self) {
#line 3149 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3150 "src/parser.tr"
    TrStr path = Parser_consume_module_ident(self);
#line 3151 "src/parser.tr"
    while (({ __auto_type _ord_t1157 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1157.tag == Token_make_Dot().tag)); _wr; })) {
#line 3152 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3155 "src/parser.tr"
        if (({ __auto_type _ord_t1158 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1158.tag == Token_make_Star().tag)); _wr; })) {
#line 3156 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3157 "src/parser.tr"
            Parser_expect_newline(self);
#line 3158 "src/parser.tr"
            List_ptr* ils = (void*)List_ptr_new();
#line 3159 "src/parser.tr"
            List_ptr_append(ils, ImportItem_init(_tr_str_lit_len("*", 1LL)));
#line 3160 "src/parser.tr"
            Decl* _trret75 = box_decl(Decl_ctor_DFromImport(path, ils));
            _tr_str_release(path);
            return _trret75;
        }
#line 3161 "src/parser.tr"
        ({ TrStr _ap_t1159 = (_tr_str_lit_len(".", 1LL)); TrStr _ap_t1160 = (Parser_consume_module_ident(self)); _tr_str_append(&path, _ap_t1159); _tr_str_append(&path, _ap_t1160); _tr_str_release(_ap_t1160); });
    }
#line 3162 "src/parser.tr"
    TrStr alias = _tr_str_lit_len("", 0LL);
#line 3163 "src/parser.tr"
    if (({ __auto_type _ord_t1161 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1161.tag == Token_make_KwAs().tag)); _wr; })) {
#line 3164 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3165 "src/parser.tr"
        TrStr _strtmp_t1162 = Parser_consume_ident(self);
        _tr_str_release(alias);
        alias = _strtmp_t1162;
    }
#line 3166 "src/parser.tr"
    Parser_expect_newline(self);
#line 3167 "src/parser.tr"
    Decl* _trret76 = box_decl(Decl_ctor_DImport(path, alias));
    _tr_str_release(path);
    _tr_str_release(alias);
    return _trret76;
}

__attribute__((hot)) void Parser_parse_generic_bound(Parser* self, TrStr gname, List_ptr* constraints) {
#line 3173 "src/parser.tr"
    if (({ __auto_type _ord_t1163 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1163.tag == Token_make_Colon().tag)); _wr; })) {
#line 3174 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3175 "src/parser.tr"
        GenericConstraint* gc = GenericConstraint_init(gname);
#line 3176 "src/parser.tr"
        ({ __auto_type _ord_t1164 = (box_asttype(Parser_parse_type(self))); List_ptr_append(gc->bounds, _ord_t1164); });
#line 3177 "src/parser.tr"
        while (({ __auto_type _ord_t1165 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1165.tag == Token_make_Plus().tag)); _wr; })) {
#line 3178 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3179 "src/parser.tr"
            ({ __auto_type _ord_t1166 = (box_asttype(Parser_parse_type(self))); List_ptr_append(gc->bounds, _ord_t1166); });
        }
#line 3180 "src/parser.tr"
        List_ptr_append(constraints, _tr_obj_retain(gc));
        _tr_obj_release(gc, _trdrop_GenericConstraint);
    }
}

__attribute__((hot)) FunctionDef* Parser_parse_function_def(Parser* self, bool is_method) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 3183 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3184 "src/parser.tr"
    if ((!is_method)) {
#line 3185 "src/parser.tr"
        __auto_type _t1167 = Parser_peek(self);
        if (_t1167.tag == Token_Ident) {
            __auto_type _ = _t1167.data.Ident.name;
            /* pass */
        } else if (1) {
            __auto_type _ = _t1167;
#line 3188 "src/parser.tr"
            Parser_emit_diag(self, _tr_str_lit_len("expected a function name after 'def'", 36LL), _tr_str_lit_len("write 'def name(params) -> Type:' - the name must be an identifier, not a keyword or symbol.", 92LL));
        }
    }
#line 3189 "src/parser.tr"
    TrStr name = ((is_method) ? (({
#line 3189 "src/parser.tr"
__auto_type _dores = (Parser_consume_method_ident(self));
_dores;
})) : (({
#line 3189 "src/parser.tr"
__auto_type _dores = (Parser_consume_ident(self));
_dores;
})));
#line 3190 "src/parser.tr"
    FunctionDef* f = FunctionDef_init(name);
#line 3191 "src/parser.tr"
    f->is_unsafe = self->pending_unsafe;
#line 3192 "src/parser.tr"
    self->pending_unsafe = false;
#line 3193 "src/parser.tr"
    if (({ __auto_type _ord_t1168 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1168.tag == Token_make_LBracket().tag)); _wr; })) {
#line 3194 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3195 "src/parser.tr"
        while ((((({ __auto_type _ord_t1169 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1169.tag != Token_make_RBracket().tag)); _wr; }) && ({ __auto_type _ord_t1170 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1170.tag != Token_make_Eof().tag)); _wr; })) && ({ __auto_type _ord_t1171 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1171.tag != Token_make_Newline().tag)); _wr; })) && ({ __auto_type _ord_t1172 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1172.tag != Token_make_LParen().tag)); _wr; }))) {
#line 3196 "src/parser.tr"
            TrStr _gpn = Parser_consume_ident(self);
#line 3197 "src/parser.tr"
            if (_tr_str_eqv((_gpn), (_tr_str_lit_len("", 0LL)))) {
#line 3198 "src/parser.tr"
                Parser_emit_diag(self, _tr_str_lit_len("expected a generic parameter name", 33LL), _tr_str_lit_len("write generics as 'def f[T](...)'.", 34LL));
#line 3199 "src/parser.tr"
                _tr_str_release(_gpn);
                break;
            }
#line 3200 "src/parser.tr"
            List_TrStr_append(f->generics, _gpn);
#line 3201 "src/parser.tr"
            Parser_parse_generic_bound(self, _gpn, f->constraints);
#line 3202 "src/parser.tr"
            if (({ __auto_type _ord_t1173 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1173.tag == Token_make_Comma().tag)); _wr; })) {
#line 3203 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
            _tr_str_release(_gpn);
        }
#line 3204 "src/parser.tr"
        if (({ __auto_type _ord_t1174 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1174.tag == Token_make_RBracket().tag)); _wr; })) {
#line 3205 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else {
#line 3207 "src/parser.tr"
            ({ TrStr _at_t1175 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '[' in the generic parameter list of '", 47LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t1175, _tr_str_lit_len("add the matching ']'.", 21LL)); _tr_str_release(_at_t1175); });
        }
    }
#line 3208 "src/parser.tr"
    if (({ __auto_type _ord_t1176 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1176.tag == Token_make_LParen().tag)); _wr; })) {
#line 3209 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3210 "src/parser.tr"
        { void* _cfn_t1179 = (void*)(((List_ptr*)_tr_coll_retain(Parser_parse_param_list(self)))); void* _cfo_t1179 = (void*)(f->params); f->params = (List_ptr*)_cfn_t1179; _tr_ar_coll(_cfo_t1179, ({ static const _TrDropDesc _tdd_t1177 = {_TR_DK_OBJ, 0, _trdrop_Param}; static const _TrDropDesc _tdd_t1178 = {_TR_DK_LIST_PTR, &_tdd_t1177, 0}; &_tdd_t1178; })); }
#line 3211 "src/parser.tr"
        Parser_close_params(self);
    }
#line 3212 "src/parser.tr"
    __auto_type _t1180 = Parser_peek(self);
    if (_t1180.tag == Token_KwThrows) {
#line 3214 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3215 "src/parser.tr"
        f->throws_ty = box_asttype(Parser_parse_type(self));
    } else if (1) {
        __auto_type _ = _t1180;
#line 3217 "src/parser.tr"
        /* pass */
    }
#line 3218 "src/parser.tr"
    if (({ __auto_type _ord_t1181 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1181.tag == Token_make_Arrow().tag)); _wr; })) {
#line 3219 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3220 "src/parser.tr"
        AstType* ret_t = Parser_parse_type(self);
#line 3221 "src/parser.tr"
        if (({ __auto_type _ord_t1182 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1182.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3225 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3226 "src/parser.tr"
            ret_t->from_param = Parser_consume_ident(self);
#line 3227 "src/parser.tr"
            ({ TrStr _apt_t1183 = _tr_str_retain(ret_t->from_param); List_TrStr_append(ret_t->from_regions, _apt_t1183); _tr_str_release(_apt_t1183); });
#line 3228 "src/parser.tr"
            while (({ __auto_type _ord_t1184 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1184.tag == Token_make_Comma().tag)); _wr; })) {
#line 3229 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3230 "src/parser.tr"
                TrStr rgn2 = Parser_consume_ident(self);
#line 3231 "src/parser.tr"
                ret_t->from_param = ({ TrStr _tr_cl = (_tr_strx_concatv((ret_t->from_param), (_tr_str_lit_len(",", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (rgn2)); _tr_str_release(_tr_cl); _tr_cres; });
#line 3232 "src/parser.tr"
                List_TrStr_append(ret_t->from_regions, rgn2);
                _tr_str_release(rgn2);
            }
        }
#line 3233 "src/parser.tr"
        f->ret_ty = box_asttype(ret_t);
    }
#line 3241 "src/parser.tr"
    bool w_is = false;
#line 3242 "src/parser.tr"
    __auto_type _t1185 = Parser_peek(self);
    if (_t1185.tag == Token_Ident) {
        __auto_type wkw0 = _t1185.data.Ident.name;
#line 3244 "src/parser.tr"
        if (_tr_str_eqv((wkw0), (_tr_str_lit_len("where", 5LL)))) {
#line 3244 "src/parser.tr"
            w_is = true;
        }
    } else if (1) {
        __auto_type _ = _t1185;
        /* pass */
    }
#line 3246 "src/parser.tr"
    if (((!w_is) && ({ __auto_type _ord_t1186 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1186.tag == Token_make_Newline().tag)); _wr; }))) {
#line 3250 "src/parser.tr"
        long long scan = self->pos;
#line 3251 "src/parser.tr"
        bool scanning = true;
#line 3252 "src/parser.tr"
        while (scanning) {
#line 3253 "src/parser.tr"
            __auto_type _t1187 = List_Token_get(self->tokens, scan);
            if ((_t1187.tag == Token_Newline || _t1187.tag == Token_Indent)) {
#line 3255 "src/parser.tr"
                scan = (scan + 1LL);
            } else if (1) {
                __auto_type _ = _t1187;
#line 3257 "src/parser.tr"
                scanning = false;
            }
        }
#line 3258 "src/parser.tr"
        __auto_type _t1188 = List_Token_get(self->tokens, scan);
        if (_t1188.tag == Token_Ident) {
            __auto_type wkw1 = _t1188.data.Ident.name;
#line 3260 "src/parser.tr"
            if (_tr_str_eqv((wkw1), (_tr_str_lit_len("where", 5LL)))) {
#line 3261 "src/parser.tr"
                w_is = true;
#line 3262 "src/parser.tr"
                self->pos = scan;
            }
        } else if (1) {
            __auto_type _ = _t1188;
            /* pass */
        }
    }
#line 3264 "src/parser.tr"
    if (w_is) {
#line 3265 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3266 "src/parser.tr"
        bool w_paren = false;
#line 3267 "src/parser.tr"
        if (({ __auto_type _ord_t1189 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1189.tag == Token_make_LParen().tag)); _wr; })) {
#line 3268 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3269 "src/parser.tr"
            w_paren = true;
#line 3270 "src/parser.tr"
            Parser_skip_newlines_and_indent(self);
        }
#line 3271 "src/parser.tr"
        bool w_more = true;
#line 3272 "src/parser.tr"
        while (w_more) {
#line 3273 "src/parser.tr"
            if (w_paren) {
#line 3273 "src/parser.tr"
                Parser_skip_newlines_and_indent(self);
            }
#line 3274 "src/parser.tr"
            if ((w_paren && ({ __auto_type _ord_t1190 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1190.tag == Token_make_RParen().tag)); _wr; }))) {
#line 3275 "src/parser.tr"
                w_more = false;
            } else {
#line 3277 "src/parser.tr"
                TrStr w_a = Parser_consume_ident(self);
#line 3278 "src/parser.tr"
                TrStr w_kw = Parser_consume_ident(self);
#line 3279 "src/parser.tr"
                TrStr w_b = Parser_consume_ident(self);
#line 3280 "src/parser.tr"
                List_TrStr_append(f->outlives_a, w_a);
#line 3281 "src/parser.tr"
                List_TrStr_append(f->outlives_b, w_b);
#line 3282 "src/parser.tr"
                if (w_paren) {
#line 3282 "src/parser.tr"
                    Parser_skip_newlines_and_indent(self);
                }
#line 3283 "src/parser.tr"
                if ((w_paren && ({ __auto_type _ord_t1191 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1191.tag == Token_make_Comma().tag)); _wr; }))) {
#line 3284 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                } else {
#line 3286 "src/parser.tr"
                    w_more = false;
                }
                _tr_str_release(w_a);
                _tr_str_release(w_kw);
                _tr_str_release(w_b);
            }
        }
#line 3287 "src/parser.tr"
        if (w_paren) {
#line 3288 "src/parser.tr"
            Parser_skip_newlines_and_indent(self);
#line 3289 "src/parser.tr"
            if (({ __auto_type _ord_t1192 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1192.tag == Token_make_RParen().tag)); _wr; })) {
#line 3290 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
        }
    }
#line 3291 "src/parser.tr"
    if (({ __auto_type _ord_t1193 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1193.tag == Token_make_Colon().tag)); _wr; })) {
#line 3292 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3293 "src/parser.tr"
        f->body = Parser_parse_block(self);
    } else {
#line 3295 "src/parser.tr"
        if (((({ __auto_type _ord_t1194 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1194.tag == Token_make_Newline().tag)); _wr; }) && ((self->pos + 1LL) < self->tokens->len)) && ({ __auto_type _ord_t1195 = (List_Token_get(self->tokens, (self->pos + 1LL))); __auto_type _wr = ((_ord_t1195.tag == Token_make_Indent().tag)); _wr; }))) {
#line 3296 "src/parser.tr"
            ({ TrStr _at_t1196 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("add ':' after the parameter list / return type, e.g. `def ", 58LL)), (f->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("(...) -> int:`.", 15LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_prev(self, _tr_str_lit_len("missing ':' at the end of this function header", 46LL), _at_t1196); _tr_str_release(_at_t1196); });
        }
#line 3297 "src/parser.tr"
        Parser_expect_newline(self);
#line 3298 "src/parser.tr"
        f->body = Block_init();
    }
#line 3299 "src/parser.tr"
    _tr_str_release(name);
    return f;
}

__attribute__((hot)) Decl* Parser_parse_newtype_decl(Parser* self, bool is_public, List_ptr* decorators) {
#line 3304 "src/parser.tr"
    long long ntl = Parser_cur_line(self);
#line 3305 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3306 "src/parser.tr"
    TrStr nn = Parser_consume_ident(self);
#line 3307 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3308 "src/parser.tr"
    AstType* nty = Parser_parse_type(self);
#line 3309 "src/parser.tr"
    Parser_expect_newline(self);
#line 3310 "src/parser.tr"
    ClassDef* c = ClassDef_init(nn);
#line 3311 "src/parser.tr"
    c->line = ntl;
#line 3312 "src/parser.tr"
    c->is_public = is_public;
#line 3313 "src/parser.tr"
    c->is_class = false;
#line 3314 "src/parser.tr"
    long long ndi = 0LL;
#line 3315 "src/parser.tr"
    while ((ndi < decorators->len)) {
#line 3316 "src/parser.tr"
        ({ __auto_type _ord_t1197 = (((Decorator*)List_ptr_get(decorators, ndi))); List_ptr_append(c->decorators, _tr_obj_retain(_ord_t1197)); });
#line 3317 "src/parser.tr"
        ndi = (ndi + 1LL);
    }
#line 3318 "src/parser.tr"
    ({ Decorator* _ord_t1198 = (Decorator_init(_tr_str_lit_len("value_type", 10LL))); List_ptr_append(c->decorators, _tr_obj_retain(_ord_t1198)); _tr_obj_release(_ord_t1198, _trdrop_Decorator); });
#line 3319 "src/parser.tr"
    ({ Decorator* _ord_t1199 = (Decorator_init(_tr_str_lit_len("newtype", 7LL))); List_ptr_append(c->decorators, _tr_obj_retain(_ord_t1199)); _tr_obj_release(_ord_t1199, _trdrop_Decorator); });
#line 3320 "src/parser.tr"
    FieldDef* fld = FieldDef_init(_tr_str_lit_len("value", 5LL), box_asttype(nty));
#line 3321 "src/parser.tr"
    fld->is_public = true;
#line 3322 "src/parser.tr"
    List_ptr_append(c->fields, _tr_obj_retain(fld));
#line 3324 "src/parser.tr"
    FunctionDef* fi = FunctionDef_init(_tr_str_lit_len("init", 4LL));
#line 3325 "src/parser.tr"
    fi->line = ntl;
#line 3326 "src/parser.tr"
    fi->is_public = is_public;
#line 3327 "src/parser.tr"
    ({ Param* _ord_t1200 = (Param_init(_tr_str_lit_len("value", 5LL), box_asttype(nty))); List_ptr_append(fi->params, _tr_obj_retain(_ord_t1200)); _tr_obj_release(_ord_t1200, _trdrop_Param); });
#line 3328 "src/parser.tr"
    fi->ret_ty = box_asttype(AstType_init(nn));
#line 3329 "src/parser.tr"
    ({ __auto_type _ord_t1201 = (Ownership_make_Own()); __auto_type _ord_t1202 = ((AstType**)(0LL)); __auto_type _ord_t1203 = (box_expr(Expr_ctor_EIdent(nn))); __auto_type _ordc_t1205 = ((void*)List_ptr_new()); __auto_type _ord_t1206 = (box_expr(Expr_ctor_ECall(_ord_t1203, _ordc_t1205))); __auto_type _ord_t1207 = (box_stmt(Stmt_ctor_SLet(_tr_str_lit_len("_nt", 3LL), _ord_t1201, true, false, false, _ord_t1202, _ord_t1206))); List_ptr_append(fi->body->stmts, _ord_t1207); });
#line 3330 "src/parser.tr"
    ({ __auto_type _ord_t1208 = (box_expr(Expr_ctor_EPropAccess(box_expr(Expr_ctor_EIdent(_tr_str_lit_len("_nt", 3LL))), _tr_str_lit_len("value", 5LL)))); __auto_type _ord_t1209 = (box_expr(Expr_ctor_EIdent(_tr_str_lit_len("value", 5LL)))); __auto_type _ord_t1210 = (box_stmt(Stmt_ctor_SAssign(_ord_t1208, _ord_t1209))); List_ptr_append(fi->body->stmts, _ord_t1210); });
#line 3331 "src/parser.tr"
    ({ __auto_type _ord_t1211 = (box_stmt(Stmt_ctor_SReturn(box_expr(Expr_ctor_EIdent(_tr_str_lit_len("_nt", 3LL)))))); List_ptr_append(fi->body->stmts, _ord_t1211); });
#line 3332 "src/parser.tr"
    List_ptr_append(c->methods, fi);
#line 3333 "src/parser.tr"
    TrStr tn = _tr_str_retain(nty->name);
#line 3334 "src/parser.tr"
    bool is_num = ((nty->args->len == 0LL) && ((((((((((((((_tr_str_eqv((tn), (_tr_str_lit_len("int", 3LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("i8", 2LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("i16", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("i32", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("i64", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("u8", 2LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("u16", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("u32", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("u64", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("usize", 5LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("isize", 5LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("float", 5LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("f32", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("f64", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("char", 4LL)))));
#line 3335 "src/parser.tr"
    List_TrStr* ops = (void*)List_TrStr_new();
#line 3336 "src/parser.tr"
    if ((is_num || ((nty->args->len == 0LL) && _tr_str_eqv((tn), (_tr_str_lit_len("bool", 4LL)))))) {
#line 3337 "src/parser.tr"
        List_TrStr_append(ops, _tr_str_lit_len("==", 2LL));
#line 3338 "src/parser.tr"
        List_TrStr_append(ops, _tr_str_lit_len("!=", 2LL));
    }
#line 3339 "src/parser.tr"
    if (is_num) {
#line 3340 "src/parser.tr"
        List_TrStr_append(ops, _tr_str_lit_len("<", 1LL));
#line 3341 "src/parser.tr"
        List_TrStr_append(ops, _tr_str_lit_len("<=", 2LL));
#line 3342 "src/parser.tr"
        List_TrStr_append(ops, _tr_str_lit_len(">", 1LL));
#line 3343 "src/parser.tr"
        List_TrStr_append(ops, _tr_str_lit_len(">=", 2LL));
    }
#line 3344 "src/parser.tr"
    long long oi = 0LL;
#line 3345 "src/parser.tr"
    while ((oi < ops->len)) {
#line 3346 "src/parser.tr"
        TrStr op = List_TrStr_get(ops, oi);
#line 3347 "src/parser.tr"
        TrStr dn = _tr_str_lit_len("__eq__", 6LL);
#line 3348 "src/parser.tr"
        if (_tr_str_eqv((op), (_tr_str_lit_len("!=", 2LL)))) {
#line 3348 "src/parser.tr"
            TrStr _strtmp_t1212 = _tr_str_lit_len("__ne__", 6LL);
            _tr_str_release(dn);
            dn = _strtmp_t1212;
        }
#line 3349 "src/parser.tr"
        if (_tr_str_eqv((op), (_tr_str_lit_len("<", 1LL)))) {
#line 3349 "src/parser.tr"
            TrStr _strtmp_t1213 = _tr_str_lit_len("__lt__", 6LL);
            _tr_str_release(dn);
            dn = _strtmp_t1213;
        }
#line 3350 "src/parser.tr"
        if (_tr_str_eqv((op), (_tr_str_lit_len("<=", 2LL)))) {
#line 3350 "src/parser.tr"
            TrStr _strtmp_t1214 = _tr_str_lit_len("__le__", 6LL);
            _tr_str_release(dn);
            dn = _strtmp_t1214;
        }
#line 3351 "src/parser.tr"
        if (_tr_str_eqv((op), (_tr_str_lit_len(">", 1LL)))) {
#line 3351 "src/parser.tr"
            TrStr _strtmp_t1215 = _tr_str_lit_len("__gt__", 6LL);
            _tr_str_release(dn);
            dn = _strtmp_t1215;
        }
#line 3352 "src/parser.tr"
        if (_tr_str_eqv((op), (_tr_str_lit_len(">=", 2LL)))) {
#line 3352 "src/parser.tr"
            TrStr _strtmp_t1216 = _tr_str_lit_len("__ge__", 6LL);
            _tr_str_release(dn);
            dn = _strtmp_t1216;
        }
#line 3353 "src/parser.tr"
        FunctionDef* fm = FunctionDef_init(dn);
#line 3354 "src/parser.tr"
        fm->line = ntl;
#line 3355 "src/parser.tr"
        fm->is_public = is_public;
#line 3356 "src/parser.tr"
        ({ Param* _ord_t1217 = (Param_init(_tr_str_lit_len("self", 4LL), (AstType**)(0LL))); List_ptr_append(fm->params, _tr_obj_retain(_ord_t1217)); _tr_obj_release(_ord_t1217, _trdrop_Param); });
#line 3357 "src/parser.tr"
        ({ Param* _ord_t1218 = (Param_init(_tr_str_lit_len("other", 5LL), box_asttype(AstType_init(nn)))); List_ptr_append(fm->params, _tr_obj_retain(_ord_t1218)); _tr_obj_release(_ord_t1218, _trdrop_Param); });
#line 3358 "src/parser.tr"
        fm->ret_ty = box_asttype(AstType_init(_tr_str_lit_len("bool", 4LL)));
#line 3359 "src/parser.tr"
        Expr* lhs = box_expr(Expr_ctor_EPropAccess(box_expr(Expr_ctor_EIdent(_tr_str_lit_len("self", 4LL))), _tr_str_lit_len("value", 5LL)));
#line 3360 "src/parser.tr"
        Expr* rhs = box_expr(Expr_ctor_EPropAccess(box_expr(Expr_ctor_EIdent(_tr_str_lit_len("other", 5LL))), _tr_str_lit_len("value", 5LL)));
#line 3361 "src/parser.tr"
        ({ __auto_type _ord_t1219 = (box_stmt(Stmt_ctor_SReturn(box_expr(Expr_ctor_EBinOp(op, lhs, rhs))))); List_ptr_append(fm->body->stmts, _ord_t1219); });
#line 3362 "src/parser.tr"
        List_ptr_append(c->methods, fm);
#line 3363 "src/parser.tr"
        oi = (oi + 1LL);
        _tr_str_release(op);
        _tr_str_release(dn);
    }
#line 3364 "src/parser.tr"
    Decl* _trret77 = box_decl(Decl_ctor_DClass(c));
    _tr_str_release(nn);
    _tr_obj_release(c, _trdrop_ClassDef);
    _tr_obj_release(fld, _trdrop_FieldDef);
    _tr_str_release(tn);
    List_TrStr_free(ops);
    return _trret77;
}

__attribute__((hot)) Decl* Parser_parse_class_decl(Parser* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 3367 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3368 "src/parser.tr"
    TrStr name = Parser_consume_ident(self);
#line 3369 "src/parser.tr"
    if (_tr_str_eqv((name), (_tr_str_lit_len("", 0LL)))) {
#line 3369 "src/parser.tr"
        Parser_emit_diag(self, _tr_str_lit_len("expected a class name after 'class'", 35LL), _tr_str_lit_len("write 'class Name:'.", 20LL));
    }
#line 3370 "src/parser.tr"
    ClassDef* c = ClassDef_init(name);
#line 3371 "src/parser.tr"
    if (({ __auto_type _ord_t1220 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1220.tag == Token_make_LBracket().tag)); _wr; })) {
#line 3372 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3373 "src/parser.tr"
        while ((((({ __auto_type _ord_t1221 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1221.tag != Token_make_RBracket().tag)); _wr; }) && ({ __auto_type _ord_t1222 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1222.tag != Token_make_Eof().tag)); _wr; })) && ({ __auto_type _ord_t1223 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1223.tag != Token_make_Newline().tag)); _wr; })) && ({ __auto_type _ord_t1224 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1224.tag != Token_make_Colon().tag)); _wr; }))) {
#line 3374 "src/parser.tr"
            TrStr _cgpn = Parser_consume_ident(self);
#line 3375 "src/parser.tr"
            if (_tr_str_eqv((_cgpn), (_tr_str_lit_len("", 0LL)))) {
#line 3376 "src/parser.tr"
                Parser_emit_diag(self, _tr_str_lit_len("expected a generic parameter name", 33LL), _tr_str_lit_len("write generics as 'class Box[T]:'.", 34LL));
#line 3377 "src/parser.tr"
                _tr_str_release(_cgpn);
                break;
            }
#line 3378 "src/parser.tr"
            List_TrStr_append(c->generics, _cgpn);
#line 3379 "src/parser.tr"
            Parser_parse_generic_bound(self, _cgpn, c->constraints);
#line 3380 "src/parser.tr"
            if (({ __auto_type _ord_t1225 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1225.tag == Token_make_Comma().tag)); _wr; })) {
#line 3381 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
            _tr_str_release(_cgpn);
        }
#line 3382 "src/parser.tr"
        if (({ __auto_type _ord_t1226 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1226.tag == Token_make_RBracket().tag)); _wr; })) {
#line 3383 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else {
#line 3385 "src/parser.tr"
            ({ TrStr _at_t1227 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '[' in the generic parameter list of class '", 53LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t1227, _tr_str_lit_len("add the matching ']'.", 21LL)); _tr_str_release(_at_t1227); });
        }
    }
#line 3389 "src/parser.tr"
    if (({ __auto_type _ord_t1228 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1228.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3390 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3391 "src/parser.tr"
        ({ TrStr _ord_t1229 = (Parser_consume_ident(self)); List_TrStr_append(c->region_params, _ord_t1229); _tr_str_release(_ord_t1229); });
#line 3392 "src/parser.tr"
        while (({ __auto_type _ord_t1230 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1230.tag == Token_make_Comma().tag)); _wr; })) {
#line 3393 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3394 "src/parser.tr"
            ({ TrStr _ord_t1231 = (Parser_consume_ident(self)); List_TrStr_append(c->region_params, _ord_t1231); _tr_str_release(_ord_t1231); });
        }
    }
#line 3396 "src/parser.tr"
    if (({ __auto_type _ord_t1232 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1232.tag == Token_make_LParen().tag)); _wr; })) {
#line 3397 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3398 "src/parser.tr"
        ({ TrStr _ord_t1233 = (Parser_consume_ident(self)); List_TrStr_append(c->base_classes, _ord_t1233); _tr_str_release(_ord_t1233); });
#line 3399 "src/parser.tr"
        while (({ __auto_type _ord_t1234 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1234.tag == Token_make_Comma().tag)); _wr; })) {
#line 3400 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3401 "src/parser.tr"
            ({ TrStr _ord_t1235 = (Parser_consume_ident(self)); List_TrStr_append(c->base_classes, _ord_t1235); _tr_str_release(_ord_t1235); });
        }
#line 3402 "src/parser.tr"
        if (({ __auto_type _ord_t1236 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1236.tag == Token_make_RParen().tag)); _wr; })) {
#line 3403 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
    }
#line 3404 "src/parser.tr"
    if (({ __auto_type _ord_t1237 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1237.tag == Token_make_KwExtends().tag)); _wr; })) {
#line 3405 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3406 "src/parser.tr"
        ({ TrStr _ord_t1238 = (Parser_consume_ident(self)); List_TrStr_append(c->base_classes, _ord_t1238); _tr_str_release(_ord_t1238); });
#line 3407 "src/parser.tr"
        while (({ __auto_type _ord_t1239 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1239.tag == Token_make_Comma().tag)); _wr; })) {
#line 3408 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3409 "src/parser.tr"
            ({ TrStr _ord_t1240 = (Parser_consume_ident(self)); List_TrStr_append(c->base_classes, _ord_t1240); _tr_str_release(_ord_t1240); });
        }
    }
#line 3410 "src/parser.tr"
    if (({ __auto_type _ord_t1241 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1241.tag == Token_make_KwImplements().tag)); _wr; })) {
#line 3411 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3412 "src/parser.tr"
        while (true) {
#line 3413 "src/parser.tr"
            TrStr _im_name = Parser_consume_ident(self);
#line 3414 "src/parser.tr"
            List_TrStr_append(c->iface_names, _im_name);
#line 3415 "src/parser.tr"
            AstType* _im_ty = AstType_init(_im_name);
#line 3416 "src/parser.tr"
            if (({ __auto_type _ord_t1242 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1242.tag == Token_make_LBracket().tag)); _wr; })) {
#line 3417 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3418 "src/parser.tr"
                while ((({ __auto_type _ord_t1243 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1243.tag != Token_make_RBracket().tag)); _wr; }) && ({ __auto_type _ord_t1244 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1244.tag != Token_make_Eof().tag)); _wr; }))) {
#line 3419 "src/parser.tr"
                    ({ __auto_type _ord_t1245 = (box_asttype(Parser_parse_type(self))); List_ptr_append(_im_ty->args, _ord_t1245); });
#line 3420 "src/parser.tr"
                    if (({ __auto_type _ord_t1246 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1246.tag == Token_make_Comma().tag)); _wr; })) {
#line 3420 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    }
                }
#line 3421 "src/parser.tr"
                if (({ __auto_type _ord_t1247 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1247.tag == Token_make_RBracket().tag)); _wr; })) {
#line 3421 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                }
            }
#line 3422 "src/parser.tr"
            ({ __auto_type _ord_t1248 = (box_asttype(_im_ty)); List_ptr_append(c->iface_targs, _ord_t1248); });
#line 3423 "src/parser.tr"
            if (({ __auto_type _ord_t1249 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1249.tag == Token_make_Comma().tag)); _wr; })) {
#line 3424 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else {
#line 3425 "src/parser.tr"
                _tr_str_release(_im_name);
                break;
            }
            _tr_str_release(_im_name);
        }
    }
#line 3430 "src/parser.tr"
    bool inline_body = false;
#line 3431 "src/parser.tr"
    if (({ __auto_type _ord_t1250 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1250.tag == Token_make_Colon().tag)); _wr; })) {
#line 3432 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3433 "src/parser.tr"
        __auto_type _t1251 = Parser_peek(self);
        if ((_t1251.tag == Token_Newline || _t1251.tag == Token_Eof)) {
#line 3435 "src/parser.tr"
            /* pass */
        } else if (1) {
            __auto_type _ = _t1251;
#line 3437 "src/parser.tr"
            inline_body = true;
        }
    } else {
#line 3439 "src/parser.tr"
        ({ TrStr _at_t1252 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("expected ':' after the header of class '", 40LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t1252, _tr_str_lit_len("a class header is 'class Name[T]:' (optionally followed by '(Base)'), with the members indented on the following lines.", 119LL)); _tr_str_release(_at_t1252); });
#line 3440 "src/parser.tr"
        while (true) {
#line 3441 "src/parser.tr"
            __auto_type _t1253 = Parser_peek(self);
            if ((_t1253.tag == Token_Newline || _t1253.tag == Token_Eof || _t1253.tag == Token_Colon)) {
                break;
            } else if (1) {
                __auto_type _ = _t1253;
                self->pos = (self->pos + 1LL);
            }
        }
    }
#line 3444 "src/parser.tr"
    if (inline_body) {
#line 3445 "src/parser.tr"
        bool inl = true;
#line 3446 "src/parser.tr"
        while (inl) {
#line 3447 "src/parser.tr"
            bool in_pub = false;
#line 3448 "src/parser.tr"
            __auto_type _t1254 = Parser_peek(self);
            if (_t1254.tag == Token_KwPub) {
#line 3450 "src/parser.tr"
                in_pub = true;
#line 3451 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t1254;
#line 3453 "src/parser.tr"
                /* pass */
            }
#line 3454 "src/parser.tr"
            __auto_type _t1255 = Parser_peek(self);
            if (_t1255.tag == Token_KwPass) {
#line 3456 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (_t1255.tag == Token_KwDef) {
#line 3458 "src/parser.tr"
                long long _iml = Parser_cur_line(self);
#line 3459 "src/parser.tr"
                FunctionDef* im = Parser_parse_function_def(self, true);
#line 3460 "src/parser.tr"
                im->line = _iml;
#line 3461 "src/parser.tr"
                im->is_public = in_pub;
#line 3462 "src/parser.tr"
                List_ptr_append(c->methods, im);
            } else if (_t1255.tag == Token_Ident) {
                __auto_type ifn = _t1255.data.Ident.name;
#line 3464 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3465 "src/parser.tr"
                AstType** ity = (AstType**)(0LL);
#line 3466 "src/parser.tr"
                if (({ __auto_type _ord_t1256 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1256.tag == Token_make_Colon().tag)); _wr; })) {
#line 3467 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 3468 "src/parser.tr"
                    ity = box_asttype(Parser_parse_type(self));
                }
#line 3469 "src/parser.tr"
                FieldDef* ifd = FieldDef_init(ifn, ity);
#line 3470 "src/parser.tr"
                ifd->is_public = in_pub;
#line 3471 "src/parser.tr"
                List_ptr_append(c->fields, _tr_obj_retain(ifd));
                _tr_obj_release(ifd, _trdrop_FieldDef);
            } else if (1) {
                __auto_type _ = _t1255;
#line 3473 "src/parser.tr"
                inl = false;
            }
#line 3474 "src/parser.tr"
            __auto_type _t1257 = Parser_peek(self);
            if (_t1257.tag == Token_Semicolon) {
#line 3476 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t1257;
#line 3478 "src/parser.tr"
                inl = false;
            }
        }
#line 3479 "src/parser.tr"
        if (({ __auto_type _ord_t1258 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1258.tag == Token_make_Newline().tag)); _wr; })) {
#line 3480 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 3481 "src/parser.tr"
        Decl* _trret78 = box_decl(Decl_ctor_DClass(c));
        _tr_str_release(name);
        _tr_obj_release(c, _trdrop_ClassDef);
        return _trret78;
    }
#line 3482 "src/parser.tr"
    Parser_skip_newlines(self);
#line 3483 "src/parser.tr"
    __auto_type _t1259 = Parser_peek(self);
    if (_t1259.tag == Token_Indent) {
#line 3485 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1259;
#line 3487 "src/parser.tr"
        /* pass */
    }
#line 3488 "src/parser.tr"
    bool going = true;
#line 3489 "src/parser.tr"
    while (going) {
#line 3490 "src/parser.tr"
        Parser_skip_newlines(self);
#line 3493 "src/parser.tr"
        if (_tr_str_eqv((c->docstring), (_tr_str_lit_len("", 0LL)))) {
#line 3494 "src/parser.tr"
            __auto_type _t1260 = Parser_peek(self);
            if (_t1260.tag == Token_TripleStrLit) {
                __auto_type _ds = _t1260.data.TripleStrLit.val;
#line 3496 "src/parser.tr"
                TrStr _sfo_t1261 = c->docstring;
                c->docstring = _tr_str_retain(_ds);
                _tr_str_release(_sfo_t1261);
#line 3497 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3498 "src/parser.tr"
                Parser_skip_newlines(self);
            } else if (1) {
                __auto_type _ = _t1260;
#line 3500 "src/parser.tr"
                /* pass */
            }
        }
#line 3501 "src/parser.tr"
        List_ptr* decorators = (void*)List_ptr_new();
#line 3502 "src/parser.tr"
        while (({ __auto_type _ord_t1262 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1262.tag == Token_make_At().tag)); _wr; })) {
#line 3503 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3504 "src/parser.tr"
            TrStr dname = Parser_consume_ident(self);
#line 3505 "src/parser.tr"
            Decorator* d = Decorator_init(dname);
#line 3506 "src/parser.tr"
            if (({ __auto_type _ord_t1263 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1263.tag == Token_make_LParen().tag)); _wr; })) {
#line 3507 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3508 "src/parser.tr"
                { void* _cfn_t1265 = (void*)(((List_ptr*)_tr_coll_retain(Parser_parse_arg_list(self)))); void* _cfo_t1265 = (void*)(d->args); d->args = (List_ptr*)_cfn_t1265; _tr_ar_coll(_cfo_t1265, ({ static const _TrDropDesc _tdd_t1264 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1264; })); }
            }
#line 3509 "src/parser.tr"
            List_ptr_append(decorators, _tr_obj_retain(d));
#line 3510 "src/parser.tr"
            Parser_expect_newline(self);
            _tr_str_release(dname);
            _tr_obj_release(d, _trdrop_Decorator);
        }
#line 3512 "src/parser.tr"
        bool is_p = false;
#line 3513 "src/parser.tr"
        __auto_type _t1266 = Parser_peek(self);
        if (_t1266.tag == Token_KwPub) {
#line 3515 "src/parser.tr"
            is_p = true;
#line 3516 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1266;
#line 3518 "src/parser.tr"
            /* pass */
        }
#line 3519 "src/parser.tr"
        Parser_take_unsafe_def(self);
#line 3520 "src/parser.tr"
        __auto_type _t1267 = Parser_peek(self);
        if ((_t1267.tag == Token_Dedent || _t1267.tag == Token_Eof)) {
#line 3522 "src/parser.tr"
            going = false;
        } else if (_t1267.tag == Token_KwDef) {
#line 3524 "src/parser.tr"
            long long _mline = Parser_cur_line(self);
#line 3525 "src/parser.tr"
            FunctionDef* m = Parser_parse_function_def(self, true);
#line 3526 "src/parser.tr"
            m->line = _mline;
#line 3527 "src/parser.tr"
            m->is_public = is_p;
#line 3528 "src/parser.tr"
            { void* _cfn_t1270 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1270 = (void*)(m->decorators); m->decorators = (List_ptr*)_cfn_t1270; _tr_ar_coll(_cfo_t1270, ({ static const _TrDropDesc _tdd_t1268 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1269 = {_TR_DK_LIST_PTR, &_tdd_t1268, 0}; &_tdd_t1269; })); }
#line 3529 "src/parser.tr"
            List_ptr_append(c->methods, m);
        } else if (_t1267.tag == Token_KwAsync) {
#line 3531 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3532 "src/parser.tr"
            __auto_type _t1271 = Parser_peek(self);
            if (_t1271.tag == Token_KwDef) {
#line 3534 "src/parser.tr"
                long long _mline = Parser_cur_line(self);
#line 3535 "src/parser.tr"
                FunctionDef* m = Parser_parse_function_def(self, true);
#line 3536 "src/parser.tr"
                m->line = _mline;
#line 3537 "src/parser.tr"
                m->is_async = true;
#line 3538 "src/parser.tr"
                m->is_public = is_p;
#line 3539 "src/parser.tr"
                { void* _cfn_t1274 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1274 = (void*)(m->decorators); m->decorators = (List_ptr*)_cfn_t1274; _tr_ar_coll(_cfo_t1274, ({ static const _TrDropDesc _tdd_t1272 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1273 = {_TR_DK_LIST_PTR, &_tdd_t1272, 0}; &_tdd_t1273; })); }
#line 3540 "src/parser.tr"
                List_ptr_append(c->methods, m);
            } else if (1) {
                __auto_type _ = _t1271;
#line 3542 "src/parser.tr"
                /* pass */
            }
        } else if (_t1267.tag == Token_Ident) {
            __auto_type fname = _t1267.data.Ident.name;
#line 3544 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3545 "src/parser.tr"
            AstType** ty_ptr = (AstType**)(0LL);
#line 3546 "src/parser.tr"
            if (({ __auto_type _ord_t1275 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1275.tag == Token_make_Colon().tag)); _wr; })) {
#line 3547 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3548 "src/parser.tr"
                AstType* fty = Parser_parse_type(self);
#line 3553 "src/parser.tr"
                if (({ __auto_type _ord_t1276 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1276.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3554 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 3555 "src/parser.tr"
                    fty->from_param = Parser_consume_ident(self);
#line 3556 "src/parser.tr"
                    ({ TrStr _apt_t1277 = _tr_str_retain(fty->from_param); List_TrStr_append(fty->from_regions, _apt_t1277); _tr_str_release(_apt_t1277); });
#line 3557 "src/parser.tr"
                    while (({ __auto_type _ord_t1278 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1278.tag == Token_make_Comma().tag)); _wr; })) {
#line 3558 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
#line 3559 "src/parser.tr"
                        TrStr frgn2 = Parser_consume_ident(self);
#line 3560 "src/parser.tr"
                        fty->from_param = ({ TrStr _tr_cl = (_tr_strx_concatv((fty->from_param), (_tr_str_lit_len(",", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (frgn2)); _tr_str_release(_tr_cl); _tr_cres; });
#line 3561 "src/parser.tr"
                        List_TrStr_append(fty->from_regions, frgn2);
                        _tr_str_release(frgn2);
                    }
                }
#line 3562 "src/parser.tr"
                ty_ptr = box_asttype(fty);
            }
#line 3563 "src/parser.tr"
            FieldDef* fld = FieldDef_init(fname, ty_ptr);
#line 3564 "src/parser.tr"
            fld->is_public = is_p;
#line 3565 "src/parser.tr"
            List_ptr_append(c->fields, _tr_obj_retain(fld));
#line 3566 "src/parser.tr"
            __auto_type _t1279 = Parser_peek(self);
            if ((_t1279.tag == Token_RParen || _t1279.tag == Token_RBracket || _t1279.tag == Token_RBrace)) {
#line 3569 "src/parser.tr"
                Parser_emit_diag(self, _tr_str_lit_len("unexpected closing bracket in a field type", 42LL), _tr_str_lit_len("write the field as `name: Type[Arg]` on its own line.", 53LL));
            } else if (1) {
                __auto_type _ = _t1279;
                /* pass */
            }
#line 3571 "src/parser.tr"
            Parser_expect_newline(self);
            _tr_obj_release(fld, _trdrop_FieldDef);
        } else if (_t1267.tag == Token_KwPass) {
#line 3573 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3574 "src/parser.tr"
            Parser_expect_newline(self);
        } else if (1) {
            __auto_type _ = _t1267;
#line 3576 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
        List_ptr_free_obj(decorators, _trdrop_Decorator);
    }
#line 3577 "src/parser.tr"
    if (({ __auto_type _ord_t1280 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1280.tag == Token_make_Dedent().tag)); _wr; })) {
#line 3578 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 3579 "src/parser.tr"
    Decl* _trret79 = box_decl(Decl_ctor_DClass(c));
    _tr_str_release(name);
    _tr_obj_release(c, _trdrop_ClassDef);
    return _trret79;
}

__attribute__((hot)) Decl* Parser_parse_enum_decl(Parser* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 3582 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3583 "src/parser.tr"
    TrStr name = Parser_consume_ident(self);
#line 3584 "src/parser.tr"
    EnumDef* e = EnumDef_init(name);
#line 3588 "src/parser.tr"
    if (({ __auto_type _ord_t1281 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1281.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3589 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3590 "src/parser.tr"
        ({ TrStr _ord_t1282 = (Parser_consume_ident(self)); List_TrStr_append(e->region_params, _ord_t1282); _tr_str_release(_ord_t1282); });
#line 3591 "src/parser.tr"
        while (({ __auto_type _ord_t1283 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1283.tag == Token_make_Comma().tag)); _wr; })) {
#line 3592 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3593 "src/parser.tr"
            ({ TrStr _ord_t1284 = (Parser_consume_ident(self)); List_TrStr_append(e->region_params, _ord_t1284); _tr_str_release(_ord_t1284); });
        }
    }
#line 3594 "src/parser.tr"
    if (({ __auto_type _ord_t1285 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1285.tag == Token_make_KwImplements().tag)); _wr; })) {
#line 3595 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3596 "src/parser.tr"
        while (true) {
#line 3597 "src/parser.tr"
            ({ TrStr _ord_t1286 = (Parser_consume_ident(self)); List_TrStr_append(e->iface_names, _ord_t1286); _tr_str_release(_ord_t1286); });
#line 3598 "src/parser.tr"
            if (({ __auto_type _ord_t1287 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1287.tag == Token_make_Comma().tag)); _wr; })) {
#line 3599 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else {
#line 3600 "src/parser.tr"
                break;
            }
        }
    }
#line 3604 "src/parser.tr"
    bool e_inline = false;
#line 3605 "src/parser.tr"
    if (({ __auto_type _ord_t1288 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1288.tag == Token_make_Colon().tag)); _wr; })) {
#line 3606 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3607 "src/parser.tr"
        __auto_type _t1289 = Parser_peek(self);
        if ((_t1289.tag == Token_Newline || _t1289.tag == Token_Eof)) {
#line 3609 "src/parser.tr"
            /* pass */
        } else if (1) {
            __auto_type _ = _t1289;
#line 3611 "src/parser.tr"
            e_inline = true;
        }
    }
#line 3612 "src/parser.tr"
    if (e_inline) {
#line 3613 "src/parser.tr"
        bool einl = true;
#line 3614 "src/parser.tr"
        while (einl) {
#line 3615 "src/parser.tr"
            __auto_type _t1290 = Parser_peek(self);
            if (_t1290.tag == Token_KwPass) {
#line 3617 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (_t1290.tag == Token_Ident) {
                __auto_type evn = _t1290.data.Ident.name;
#line 3619 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3620 "src/parser.tr"
                VariantDef* evd = VariantDef_init(evn);
#line 3621 "src/parser.tr"
                if (({ __auto_type _ord_t1291 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1291.tag == Token_make_LParen().tag)); _wr; })) {
#line 3622 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 3623 "src/parser.tr"
                    { void* _cfn_t1294 = (void*)(((List_ptr*)_tr_coll_retain(Parser_parse_param_list(self)))); void* _cfo_t1294 = (void*)(evd->fields); evd->fields = (List_ptr*)_cfn_t1294; _tr_ar_coll(_cfo_t1294, ({ static const _TrDropDesc _tdd_t1292 = {_TR_DK_OBJ, 0, _trdrop_Param}; static const _TrDropDesc _tdd_t1293 = {_TR_DK_LIST_PTR, &_tdd_t1292, 0}; &_tdd_t1293; })); }
#line 3624 "src/parser.tr"
                    Parser_close_params(self);
                }
#line 3625 "src/parser.tr"
                List_ptr_append(e->variants, _tr_obj_retain(evd));
                _tr_obj_release(evd, _trdrop_VariantDef);
            } else if (1) {
                __auto_type _ = _t1290;
#line 3627 "src/parser.tr"
                einl = false;
            }
#line 3628 "src/parser.tr"
            __auto_type _t1295 = Parser_peek(self);
            if ((_t1295.tag == Token_Comma || _t1295.tag == Token_Semicolon)) {
#line 3630 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t1295;
#line 3632 "src/parser.tr"
                einl = false;
            }
        }
#line 3633 "src/parser.tr"
        if (({ __auto_type _ord_t1296 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1296.tag == Token_make_Newline().tag)); _wr; })) {
#line 3634 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 3635 "src/parser.tr"
        Decl* _trret80 = box_decl(Decl_ctor_DEnum(e));
        _tr_str_release(name);
        _tr_obj_release(e, _trdrop_EnumDef);
        return _trret80;
    }
#line 3636 "src/parser.tr"
    Parser_skip_newlines(self);
#line 3637 "src/parser.tr"
    __auto_type _t1297 = Parser_peek(self);
    if (_t1297.tag == Token_Indent) {
#line 3639 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1297;
#line 3641 "src/parser.tr"
        /* pass */
    }
#line 3642 "src/parser.tr"
    bool going = true;
#line 3643 "src/parser.tr"
    while (going) {
#line 3644 "src/parser.tr"
        Parser_skip_newlines(self);
#line 3645 "src/parser.tr"
        List_ptr* decorators = (void*)List_ptr_new();
#line 3646 "src/parser.tr"
        while (({ __auto_type _ord_t1298 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1298.tag == Token_make_At().tag)); _wr; })) {
#line 3647 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3648 "src/parser.tr"
            TrStr dname = Parser_consume_ident(self);
#line 3649 "src/parser.tr"
            Decorator* d = Decorator_init(dname);
#line 3650 "src/parser.tr"
            if (({ __auto_type _ord_t1299 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1299.tag == Token_make_LParen().tag)); _wr; })) {
#line 3651 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3652 "src/parser.tr"
                { void* _cfn_t1301 = (void*)(((List_ptr*)_tr_coll_retain(Parser_parse_arg_list(self)))); void* _cfo_t1301 = (void*)(d->args); d->args = (List_ptr*)_cfn_t1301; _tr_ar_coll(_cfo_t1301, ({ static const _TrDropDesc _tdd_t1300 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1300; })); }
            }
#line 3653 "src/parser.tr"
            List_ptr_append(decorators, _tr_obj_retain(d));
#line 3654 "src/parser.tr"
            Parser_expect_newline(self);
            _tr_str_release(dname);
            _tr_obj_release(d, _trdrop_Decorator);
        }
#line 3656 "src/parser.tr"
        bool is_p = false;
#line 3657 "src/parser.tr"
        __auto_type _t1302 = Parser_peek(self);
        if (_t1302.tag == Token_KwPub) {
#line 3659 "src/parser.tr"
            is_p = true;
#line 3660 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1302;
#line 3662 "src/parser.tr"
            /* pass */
        }
#line 3663 "src/parser.tr"
        Parser_take_unsafe_def(self);
#line 3664 "src/parser.tr"
        __auto_type _t1303 = Parser_peek(self);
        if ((_t1303.tag == Token_Dedent || _t1303.tag == Token_Eof)) {
#line 3666 "src/parser.tr"
            going = false;
        } else if (_t1303.tag == Token_Ident) {
            __auto_type vname = _t1303.data.Ident.name;
#line 3668 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3669 "src/parser.tr"
            VariantDef* vd = VariantDef_init(vname);
#line 3670 "src/parser.tr"
            if (({ __auto_type _ord_t1304 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1304.tag == Token_make_LParen().tag)); _wr; })) {
#line 3671 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3672 "src/parser.tr"
                { void* _cfn_t1307 = (void*)(((List_ptr*)_tr_coll_retain(Parser_parse_param_list(self)))); void* _cfo_t1307 = (void*)(vd->fields); vd->fields = (List_ptr*)_cfn_t1307; _tr_ar_coll(_cfo_t1307, ({ static const _TrDropDesc _tdd_t1305 = {_TR_DK_OBJ, 0, _trdrop_Param}; static const _TrDropDesc _tdd_t1306 = {_TR_DK_LIST_PTR, &_tdd_t1305, 0}; &_tdd_t1306; })); }
#line 3673 "src/parser.tr"
                Parser_close_params(self);
            }
#line 3674 "src/parser.tr"
            List_ptr_append(e->variants, _tr_obj_retain(vd));
#line 3675 "src/parser.tr"
            Parser_expect_newline(self);
            _tr_obj_release(vd, _trdrop_VariantDef);
        } else if (_t1303.tag == Token_KwDef) {
#line 3677 "src/parser.tr"
            FunctionDef* m = Parser_parse_function_def(self, true);
#line 3678 "src/parser.tr"
            m->is_public = is_p;
#line 3679 "src/parser.tr"
            { void* _cfn_t1310 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1310 = (void*)(m->decorators); m->decorators = (List_ptr*)_cfn_t1310; _tr_ar_coll(_cfo_t1310, ({ static const _TrDropDesc _tdd_t1308 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1309 = {_TR_DK_LIST_PTR, &_tdd_t1308, 0}; &_tdd_t1309; })); }
#line 3680 "src/parser.tr"
            List_ptr_append(e->methods, m);
        } else if (_t1303.tag == Token_KwPass) {
#line 3682 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3683 "src/parser.tr"
            Parser_expect_newline(self);
        } else if (1) {
            __auto_type _ = _t1303;
#line 3685 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
        List_ptr_free_obj(decorators, _trdrop_Decorator);
    }
#line 3686 "src/parser.tr"
    if (({ __auto_type _ord_t1311 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1311.tag == Token_make_Dedent().tag)); _wr; })) {
#line 3687 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 3688 "src/parser.tr"
    Decl* _trret81 = box_decl(Decl_ctor_DEnum(e));
    _tr_str_release(name);
    _tr_obj_release(e, _trdrop_EnumDef);
    return _trret81;
}

__attribute__((hot)) Decl* Parser_parse_interface_decl(Parser* self) {
#line 3691 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3692 "src/parser.tr"
    TrStr name = Parser_consume_ident(self);
#line 3693 "src/parser.tr"
    InterfaceDef* i = InterfaceDef_init(name);
#line 3695 "src/parser.tr"
    if (({ __auto_type _ord_t1312 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1312.tag == Token_make_LBracket().tag)); _wr; })) {
#line 3696 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3697 "src/parser.tr"
        while ((({ __auto_type _ord_t1313 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1313.tag != Token_make_RBracket().tag)); _wr; }) && ({ __auto_type _ord_t1314 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1314.tag != Token_make_Eof().tag)); _wr; }))) {
#line 3698 "src/parser.tr"
            TrStr gname = Parser_consume_ident(self);
#line 3699 "src/parser.tr"
            if ((!_tr_str_eqv((gname), (_tr_str_lit_len("", 0LL))))) {
#line 3699 "src/parser.tr"
                List_TrStr_append(i->generics, gname);
            }
#line 3700 "src/parser.tr"
            if (({ __auto_type _ord_t1315 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1315.tag == Token_make_Comma().tag)); _wr; })) {
#line 3700 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
            _tr_str_release(gname);
        }
#line 3701 "src/parser.tr"
        if (({ __auto_type _ord_t1316 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1316.tag == Token_make_RBracket().tag)); _wr; })) {
#line 3701 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
    }
#line 3704 "src/parser.tr"
    if (({ __auto_type _ord_t1317 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1317.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3705 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3706 "src/parser.tr"
        ({ TrStr _ord_t1318 = (Parser_consume_ident(self)); List_TrStr_append(i->region_params, _ord_t1318); _tr_str_release(_ord_t1318); });
#line 3707 "src/parser.tr"
        while (({ __auto_type _ord_t1319 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1319.tag == Token_make_Comma().tag)); _wr; })) {
#line 3708 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3709 "src/parser.tr"
            ({ TrStr _ord_t1320 = (Parser_consume_ident(self)); List_TrStr_append(i->region_params, _ord_t1320); _tr_str_release(_ord_t1320); });
        }
    }
#line 3712 "src/parser.tr"
    bool i_inline = false;
#line 3713 "src/parser.tr"
    if (({ __auto_type _ord_t1321 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1321.tag == Token_make_Colon().tag)); _wr; })) {
#line 3714 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3715 "src/parser.tr"
        __auto_type _t1322 = Parser_peek(self);
        if ((_t1322.tag == Token_Newline || _t1322.tag == Token_Eof)) {
#line 3717 "src/parser.tr"
            /* pass */
        } else if (1) {
            __auto_type _ = _t1322;
#line 3719 "src/parser.tr"
            i_inline = true;
        }
    }
#line 3720 "src/parser.tr"
    if (i_inline) {
#line 3721 "src/parser.tr"
        bool iinl = true;
#line 3722 "src/parser.tr"
        while (iinl) {
#line 3723 "src/parser.tr"
            bool i_pub = false;
#line 3724 "src/parser.tr"
            __auto_type _t1323 = Parser_peek(self);
            if (_t1323.tag == Token_KwPub) {
#line 3726 "src/parser.tr"
                i_pub = true;
#line 3727 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t1323;
#line 3729 "src/parser.tr"
                /* pass */
            }
#line 3730 "src/parser.tr"
            __auto_type _t1324 = Parser_peek(self);
            if (_t1324.tag == Token_KwPass) {
#line 3732 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (_t1324.tag == Token_KwDef) {
#line 3734 "src/parser.tr"
                FunctionDef* im2 = Parser_parse_function_def(self, true);
#line 3735 "src/parser.tr"
                im2->is_public = i_pub;
#line 3736 "src/parser.tr"
                List_ptr_append(i->methods, im2);
            } else if (1) {
                __auto_type _ = _t1324;
#line 3738 "src/parser.tr"
                iinl = false;
            }
#line 3739 "src/parser.tr"
            __auto_type _t1325 = Parser_peek(self);
            if (_t1325.tag == Token_Semicolon) {
#line 3741 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t1325;
#line 3743 "src/parser.tr"
                iinl = false;
            }
        }
#line 3744 "src/parser.tr"
        if (({ __auto_type _ord_t1326 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1326.tag == Token_make_Newline().tag)); _wr; })) {
#line 3745 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 3746 "src/parser.tr"
        Decl* _trret82 = box_decl(Decl_ctor_DInterface(i));
        _tr_str_release(name);
        _tr_obj_release(i, _trdrop_InterfaceDef);
        return _trret82;
    }
#line 3747 "src/parser.tr"
    Parser_skip_newlines(self);
#line 3748 "src/parser.tr"
    __auto_type _t1327 = Parser_peek(self);
    if (_t1327.tag == Token_Indent) {
#line 3750 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1327;
#line 3752 "src/parser.tr"
        /* pass */
    }
#line 3753 "src/parser.tr"
    bool going = true;
#line 3754 "src/parser.tr"
    while (going) {
#line 3755 "src/parser.tr"
        Parser_skip_newlines(self);
#line 3756 "src/parser.tr"
        bool is_p = false;
#line 3757 "src/parser.tr"
        __auto_type _t1328 = Parser_peek(self);
        if (_t1328.tag == Token_KwPub) {
#line 3759 "src/parser.tr"
            is_p = true;
#line 3760 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1328;
#line 3762 "src/parser.tr"
            /* pass */
        }
#line 3763 "src/parser.tr"
        Parser_take_unsafe_def(self);
#line 3764 "src/parser.tr"
        __auto_type _t1329 = Parser_peek(self);
        if ((_t1329.tag == Token_Dedent || _t1329.tag == Token_Eof)) {
#line 3766 "src/parser.tr"
            going = false;
        } else if (_t1329.tag == Token_KwDef) {
#line 3768 "src/parser.tr"
            FunctionDef* m = Parser_parse_function_def(self, true);
#line 3769 "src/parser.tr"
            m->is_public = is_p;
#line 3770 "src/parser.tr"
            List_ptr_append(i->methods, m);
        } else if (_t1329.tag == Token_KwPass) {
#line 3772 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3773 "src/parser.tr"
            Parser_expect_newline(self);
        } else if (1) {
            __auto_type _ = _t1329;
#line 3775 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
    }
#line 3776 "src/parser.tr"
    if (({ __auto_type _ord_t1330 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1330.tag == Token_make_Dedent().tag)); _wr; })) {
#line 3777 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 3778 "src/parser.tr"
    Decl* _trret83 = box_decl(Decl_ctor_DInterface(i));
    _tr_str_release(name);
    _tr_obj_release(i, _trdrop_InterfaceDef);
    return _trret83;
}

__attribute__((hot)) Decl* Parser_parse_extend_decl(Parser* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 3781 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3782 "src/parser.tr"
    TrStr target = Parser_consume_ident(self);
#line 3787 "src/parser.tr"
    if (({ __auto_type _ord_t1331 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1331.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3788 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3789 "src/parser.tr"
        TrStr _erg = Parser_consume_ident(self);
#line 3790 "src/parser.tr"
        while (({ __auto_type _ord_t1332 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1332.tag == Token_make_Comma().tag)); _wr; })) {
#line 3791 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3792 "src/parser.tr"
            TrStr _strtmp_t1333 = Parser_consume_ident(self);
            _tr_str_release(_erg);
            _erg = _strtmp_t1333;
        }
        _tr_str_release(_erg);
    }
#line 3793 "src/parser.tr"
    if (({ __auto_type _ord_t1334 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1334.tag == Token_make_Colon().tag)); _wr; })) {
#line 3794 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 3795 "src/parser.tr"
    Parser_skip_newlines(self);
#line 3796 "src/parser.tr"
    __auto_type _t1335 = Parser_peek(self);
    if (_t1335.tag == Token_Indent) {
#line 3798 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1335;
#line 3800 "src/parser.tr"
        /* pass */
    }
#line 3801 "src/parser.tr"
    List_ptr* fl = (void*)List_ptr_new();
#line 3802 "src/parser.tr"
    bool going = true;
#line 3803 "src/parser.tr"
    while (going) {
#line 3804 "src/parser.tr"
        Parser_skip_newlines(self);
#line 3805 "src/parser.tr"
        List_ptr* decorators = (void*)List_ptr_new();
#line 3806 "src/parser.tr"
        while (({ __auto_type _ord_t1336 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1336.tag == Token_make_At().tag)); _wr; })) {
#line 3807 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3808 "src/parser.tr"
            TrStr dname = Parser_consume_ident(self);
#line 3809 "src/parser.tr"
            Decorator* d = Decorator_init(dname);
#line 3810 "src/parser.tr"
            if (({ __auto_type _ord_t1337 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1337.tag == Token_make_LParen().tag)); _wr; })) {
#line 3811 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3812 "src/parser.tr"
                { void* _cfn_t1339 = (void*)(((List_ptr*)_tr_coll_retain(Parser_parse_arg_list(self)))); void* _cfo_t1339 = (void*)(d->args); d->args = (List_ptr*)_cfn_t1339; _tr_ar_coll(_cfo_t1339, ({ static const _TrDropDesc _tdd_t1338 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1338; })); }
            }
#line 3813 "src/parser.tr"
            List_ptr_append(decorators, _tr_obj_retain(d));
#line 3814 "src/parser.tr"
            Parser_expect_newline(self);
            _tr_str_release(dname);
            _tr_obj_release(d, _trdrop_Decorator);
        }
#line 3816 "src/parser.tr"
        bool is_p = false;
#line 3817 "src/parser.tr"
        __auto_type _t1340 = Parser_peek(self);
        if (_t1340.tag == Token_KwPub) {
#line 3819 "src/parser.tr"
            is_p = true;
#line 3820 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1340;
#line 3822 "src/parser.tr"
            /* pass */
        }
#line 3823 "src/parser.tr"
        Parser_take_unsafe_def(self);
#line 3824 "src/parser.tr"
        __auto_type _t1341 = Parser_peek(self);
        if ((_t1341.tag == Token_Dedent || _t1341.tag == Token_Eof)) {
#line 3826 "src/parser.tr"
            going = false;
        } else if (_t1341.tag == Token_KwDef) {
#line 3828 "src/parser.tr"
            FunctionDef* m = Parser_parse_function_def(self, true);
#line 3829 "src/parser.tr"
            m->is_public = is_p;
#line 3830 "src/parser.tr"
            { void* _cfn_t1344 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1344 = (void*)(m->decorators); m->decorators = (List_ptr*)_cfn_t1344; _tr_ar_coll(_cfo_t1344, ({ static const _TrDropDesc _tdd_t1342 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1343 = {_TR_DK_LIST_PTR, &_tdd_t1342, 0}; &_tdd_t1343; })); }
#line 3831 "src/parser.tr"
            List_ptr_append(fl, m);
        } else if (_t1341.tag == Token_KwAsync) {
#line 3844 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3845 "src/parser.tr"
            __auto_type _t1345 = Parser_peek(self);
            if (_t1345.tag == Token_KwDef) {
#line 3847 "src/parser.tr"
                FunctionDef* am = Parser_parse_function_def(self, true);
#line 3848 "src/parser.tr"
                am->is_async = true;
#line 3849 "src/parser.tr"
                am->is_public = is_p;
#line 3850 "src/parser.tr"
                { void* _cfn_t1348 = (void*)(((List_ptr*)_tr_coll_retain(decorators))); void* _cfo_t1348 = (void*)(am->decorators); am->decorators = (List_ptr*)_cfn_t1348; _tr_ar_coll(_cfo_t1348, ({ static const _TrDropDesc _tdd_t1346 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t1347 = {_TR_DK_LIST_PTR, &_tdd_t1346, 0}; &_tdd_t1347; })); }
#line 3851 "src/parser.tr"
                List_ptr_append(fl, am);
            } else if (1) {
                __auto_type _ = _t1345;
#line 3853 "src/parser.tr"
                /* pass */
            }
        } else if (_t1341.tag == Token_KwPass) {
#line 3855 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3856 "src/parser.tr"
            Parser_expect_newline(self);
        } else if (_t1341.tag == Token_Ident) {
            __auto_type _xn = _t1341.data.Ident.name;
#line 3858 "src/parser.tr"
            if (is_p) {
#line 3859 "src/parser.tr"
                ({ TrStr _at_t1349 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("expected 'def' to declare a method of '", 39LL)), (target))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', found '", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_xn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t1350 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("write 'pub def ", 15LL)), (_xn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("(self, ...)'; an extend block holds only methods.", 49LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t1349, _at_t1350); _tr_str_release(_at_t1349); _tr_str_release(_at_t1350); });
            }
#line 3860 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1341;
#line 3862 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
        List_ptr_free_obj(decorators, _trdrop_Decorator);
    }
#line 3863 "src/parser.tr"
    if (({ __auto_type _ord_t1351 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1351.tag == Token_make_Dedent().tag)); _wr; })) {
#line 3864 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 3865 "src/parser.tr"
    Decl d = Decl_ctor_DExtend(target, fl);
#line 3866 "src/parser.tr"
    Decl* _trret84 = box_decl(d);
    _tr_str_release(target);
    return _trret84;
}

__attribute__((hot)) Decl* Parser_parse_extern_decl(Parser* self) {
#line 3869 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3870 "src/parser.tr"
    TrStr abi = _tr_str_lit_len("C", 1LL);
#line 3871 "src/parser.tr"
    __auto_type _t1352 = Parser_peek(self);
    if (_t1352.tag == Token_StrLit) {
        __auto_type s = _t1352.data.StrLit.val;
#line 3873 "src/parser.tr"
        TrStr _strtmp_t1353 = _tr_str_retain(s);
        _tr_str_release(abi);
        abi = _strtmp_t1353;
#line 3874 "src/parser.tr"
        if ((((((!_tr_str_eqv((abi), (_tr_str_lit_len("C", 1LL)))) && (!_tr_str_eqv((abi), (_tr_str_lit_len("C++", 3LL))))) && (!_tr_str_eqv((abi), (_tr_str_lit_len("CPP", 3LL))))) && (!_tr_str_eqv((abi), (_tr_str_lit_len("c", 1LL))))) && (!_tr_str_eqv((abi), (_tr_str_lit_len("cpp", 3LL)))))) {
#line 3875 "src/parser.tr"
            ({ TrStr _at_t1354 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unknown extern ABI \"", 20LL)), (abi))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("\"", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t1354, _tr_str_lit_len("only extern \"C\" (and \"C++\"/\"CPP\", which also bind through C) are supported - expose the function with a C ABI.", 110LL)); _tr_str_release(_at_t1354); });
        }
#line 3876 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1352;
#line 3878 "src/parser.tr"
        /* pass */
    }
#line 3879 "src/parser.tr"
    if (({ __auto_type _ord_t1355 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1355.tag == Token_make_Colon().tag)); _wr; })) {
#line 3880 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 3881 "src/parser.tr"
    Parser_skip_newlines(self);
#line 3882 "src/parser.tr"
    __auto_type _t1356 = Parser_peek(self);
    if (_t1356.tag == Token_Indent) {
#line 3884 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t1356;
#line 3886 "src/parser.tr"
        /* pass */
    }
#line 3887 "src/parser.tr"
    List_ptr* fl = (void*)List_ptr_new();
#line 3888 "src/parser.tr"
    bool going = true;
#line 3889 "src/parser.tr"
    while (going) {
#line 3890 "src/parser.tr"
        Parser_skip_newlines(self);
#line 3891 "src/parser.tr"
        bool is_p = false;
#line 3892 "src/parser.tr"
        __auto_type _t1357 = Parser_peek(self);
        if (_t1357.tag == Token_KwPub) {
#line 3894 "src/parser.tr"
            is_p = true;
#line 3895 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1357;
#line 3897 "src/parser.tr"
            /* pass */
        }
#line 3898 "src/parser.tr"
        Parser_take_unsafe_def(self);
#line 3899 "src/parser.tr"
        __auto_type _t1358 = Parser_peek(self);
        if ((_t1358.tag == Token_Dedent || _t1358.tag == Token_Eof)) {
#line 3901 "src/parser.tr"
            going = false;
        } else if (_t1358.tag == Token_KwDef) {
#line 3903 "src/parser.tr"
            FunctionDef* m = Parser_parse_function_def(self, false);
#line 3904 "src/parser.tr"
            m->is_public = is_p;
#line 3908 "src/parser.tr"
            if ((m->params->len > 0LL)) {
#line 3909 "src/parser.tr"
                Param* _ext_last = ((Param*)List_ptr_get(m->params, (m->params->len - 1LL)));
#line 3910 "src/parser.tr"
                if (_ext_last->is_variadic) {
#line 3911 "src/parser.tr"
                    ((Param*)List_ptr_pop(m->params));
#line 3912 "src/parser.tr"
                    m->is_variadic = true;
                }
            }
#line 3913 "src/parser.tr"
            List_ptr_append(fl, m);
        } else if (_t1358.tag == Token_StrLit) {
#line 3915 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if ((_t1358.tag == Token_KwPass || _t1358.tag == Token_Newline || _t1358.tag == Token_Indent)) {
#line 3917 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t1358;
#line 3921 "src/parser.tr"
            Parser_emit_diag(self, _tr_str_lit_len("[LEX-3] unexpected token in an `extern` block", 45LL), _tr_str_lit_len("each line declares one C function: `def name(param: Type, ...) -> Type` - check for an extra ')' or a missing ':'.", 114LL));
#line 3922 "src/parser.tr"
            while (((({ __auto_type _ord_t1359 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1359.tag != Token_make_Newline().tag)); _wr; }) && ({ __auto_type _ord_t1360 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1360.tag != Token_make_Dedent().tag)); _wr; })) && ({ __auto_type _ord_t1361 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1361.tag != Token_make_Eof().tag)); _wr; }))) {
#line 3923 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
        }
    }
#line 3924 "src/parser.tr"
    if (({ __auto_type _ord_t1362 = (Parser_peek(self)); __auto_type _wr = ((_ord_t1362.tag == Token_make_Dedent().tag)); _wr; })) {
#line 3925 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 3926 "src/parser.tr"
    Decl* _trret85 = box_decl(Decl_ctor_DExtern(abi, fl));
    _tr_str_release(abi);
    return _trret85;
}

__attribute__((hot)) Expr* box_expr(Expr e) {
#line 14 "src/parser.tr"
    { /* unsafe block */
#line 15 "src/parser.tr"
        Expr* p = ((Expr*)_tr_c_calloc((size_t)(1LL), sizeof(Expr)));
#line 16 "src/parser.tr"
        (*p = e);
#line 17 "src/parser.tr"
        return p;
    }
}

__attribute__((hot)) AstType* throws_result_type(AstType* ret, AstType** err) {
#line 22 "src/parser.tr"
    AstType* rt = AstType_init(_tr_str_lit_len("Result", 6LL));
#line 23 "src/parser.tr"
    ({ __auto_type _ord_t1363 = (box_asttype(ret)); List_ptr_append(rt->args, _ord_t1363); });
#line 24 "src/parser.tr"
    List_ptr_append(rt->args, err);
#line 25 "src/parser.tr"
    rt->is_throws = true;
#line 26 "src/parser.tr"
    return rt;
}

__attribute__((hot)) Stmt* box_stmt(Stmt s) {
#line 29 "src/parser.tr"
    { /* unsafe block */
#line 30 "src/parser.tr"
        Stmt* p = ((Stmt*)_tr_c_calloc((size_t)(1LL), sizeof(Stmt)));
#line 31 "src/parser.tr"
        (*p = s);
#line 32 "src/parser.tr"
        return p;
    }
}

__attribute__((hot)) Decl* box_decl(Decl d) {
#line 35 "src/parser.tr"
    { /* unsafe block */
#line 36 "src/parser.tr"
        Decl* p = ((Decl*)_tr_c_calloc((size_t)(1LL), sizeof(Decl)));
#line 37 "src/parser.tr"
        (*p = d);
#line 38 "src/parser.tr"
        return p;
    }
}

__attribute__((hot)) AstType** box_asttype(AstType* t) {
#line 41 "src/parser.tr"
    { /* unsafe block */
#line 42 "src/parser.tr"
        AstType** p = ((AstType**)_tr_c_calloc((size_t)(1LL), sizeof(AstType*)));
#line 43 "src/parser.tr"
        (*p = t);
#line 44 "src/parser.tr"
        return p;
    }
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
        { /* unsafe block */
#line 57 "src/parser.tr"
            c = ((long long)((*_TR_PTR_OFF(p, i))));
        }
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
        TrStr _strtmp_t1364 = _tr_strx_concatv((_tr_str_lit_len("...", 3LL)), (out));
        _tr_str_release(out);
        out = _strtmp_t1364;
    }
#line 82 "src/parser.tr"
    if ((en < _tr_str_lenv((line)))) {
#line 82 "src/parser.tr"
        ({ TrStr _ap_t1365 = (_tr_str_lit_len("...", 3LL)); _tr_str_append(&out, _ap_t1365); });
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
#line 3933 "src/parser.tr"
    long long nd = 2LL;
#line 3934 "src/parser.tr"
    if ((esc == 117LL)) {
#line 3934 "src/parser.tr"
        nd = 4LL;
    }
#line 3935 "src/parser.tr"
    if ((esc == 85LL)) {
#line 3935 "src/parser.tr"
        nd = 8LL;
    }
#line 3936 "src/parser.tr"
    if (((at + nd) > n)) {
#line 3936 "src/parser.tr"
        return false;
    }
#line 3937 "src/parser.tr"
    long long v = 0LL;
#line 3938 "src/parser.tr"
    long long k = 0LL;
#line 3939 "src/parser.tr"
    while ((k < nd)) {
#line 3940 "src/parser.tr"
        long long h = lex_hex_val(((long long)((*_TR_PTR_OFF(p, (at + k))))));
#line 3941 "src/parser.tr"
        if ((h < 0LL)) {
#line 3941 "src/parser.tr"
            return false;
        }
#line 3942 "src/parser.tr"
        v = ((v * 16LL) + h);
#line 3943 "src/parser.tr"
        k = (k + 1LL);
    }
#line 3944 "src/parser.tr"
    if (((esc != 120LL) && (v > 1114111LL))) {
#line 3944 "src/parser.tr"
        return false;
    }
#line 3945 "src/parser.tr"
    return true;
}

__attribute__((hot)) long long _find_fmt_colon(TrStr s) {
#line 3948 "src/parser.tr"
    long long i = 0LL;
#line 3949 "src/parser.tr"
    long long n = _tr_str_lenv((s));
#line 3950 "src/parser.tr"
    long long depth = 0LL;
#line 3951 "src/parser.tr"
    while ((i < n)) {
#line 3952 "src/parser.tr"
        long long c = _tr_str_char_at_codev((s), i);
#line 3953 "src/parser.tr"
        if (((c == 34LL) || (c == 39LL))) {
#line 3955 "src/parser.tr"
            long long qc = c;
#line 3956 "src/parser.tr"
            i = (i + 1LL);
#line 3957 "src/parser.tr"
            while (((i < n) && (_tr_str_char_at_codev((s), i) != qc))) {
#line 3958 "src/parser.tr"
                if ((_tr_str_char_at_codev((s), i) == 92LL)) {
#line 3958 "src/parser.tr"
                    i = (i + 1LL);
                }
#line 3959 "src/parser.tr"
                i = (i + 1LL);
            }
        } else if ((((c == 40LL) || (c == 91LL)) || (c == 123LL))) {
#line 3960 "src/parser.tr"
            depth = (depth + 1LL);
        } else if ((((c == 41LL) || (c == 93LL)) || (c == 125LL))) {
#line 3961 "src/parser.tr"
            depth = (depth - 1LL);
        } else if (((c == 58LL) && (depth == 0LL))) {
#line 3962 "src/parser.tr"
            return i;
        }
#line 3963 "src/parser.tr"
        i = (i + 1LL);
    }
#line 3964 "src/parser.tr"
    return (-1LL);
}

