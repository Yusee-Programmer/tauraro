#include "tauraro_types.h"

TrStr Parser__peek_cmp_op(Parser* self);

__attribute__((malloc,returns_nonnull,hot)) Parser* Parser_init(List_Token* tokens, List_i64* lines) {
#line 128 "src/parser.tr"
    Parser* p = ((Parser*)_tr_obj_alloc(sizeof(Parser)));
#line 129 "src/parser.tr"
    p->tokens = tokens;
#line 130 "src/parser.tr"
    p->lines = lines;
#line 131 "src/parser.tr"
    p->cols = (void*)List_i64_new();
#line 132 "src/parser.tr"
    TrStr _sfo_t51 = p->src_text;
    p->src_text = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t51);
#line 133 "src/parser.tr"
    p->pos = 0LL;
#line 134 "src/parser.tr"
    p->error_count = 0LL;
#line 135 "src/parser.tr"
    p->aug_ctr = 0LL;
#line 136 "src/parser.tr"
    TrStr _sfo_t52 = p->current_file;
    p->current_file = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t52);
#line 137 "src/parser.tr"
    p->import_aliases = _tr_dict_new(8LL);
#line 138 "src/parser.tr"
    p->pub_globals = (void*)List_TrStr_new();
#line 139 "src/parser.tr"
    p->decl_lines = (void*)List_i64_new();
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
        __auto_type _t53 = Parser_peek(self);
        if (_t53.tag == Token_Newline) {
#line 159 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 160 "src/parser.tr"
            going = true;
        } else if (1) {
            __auto_type _ = _t53;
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
        __auto_type _t54 = Parser_peek(self);
        if ((_t54.tag == Token_Newline || _t54.tag == Token_Indent || _t54.tag == Token_Dedent)) {
#line 170 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 171 "src/parser.tr"
            going = true;
        } else if (1) {
            __auto_type _ = _t54;
#line 174 "src/parser.tr"
            /* pass */
        }
    }
}

__attribute__((hot)) void Parser_expect_newline(Parser* self) {
#line 176 "src/parser.tr"
    __auto_type _t55 = Parser_peek(self);
    if ((_t55.tag == Token_Newline || _t55.tag == Token_Semicolon)) {
#line 178 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if ((_t55.tag == Token_Eof || _t55.tag == Token_Dedent || _t55.tag == Token_Indent || _t55.tag == Token_RBrace || _t55.tag == Token_RParen || _t55.tag == Token_RBracket || _t55.tag == Token_Comma)) {
#line 180 "src/parser.tr"
        /* pass */
    } else if ((_t55.tag == Token_KwElse || _t55.tag == Token_KwElif || _t55.tag == Token_KwExcept || _t55.tag == Token_KwFinally || _t55.tag == Token_KwCase)) {
#line 182 "src/parser.tr"
        /* pass */
    } else if (_t55.tag == Token_Error) {
        __auto_type _ = _t55.data.Error.msg;
#line 184 "src/parser.tr"
        /* pass */
    } else if (1) {
        __auto_type _ = _t55;
#line 188 "src/parser.tr"
        if (((self->pos > 0LL) && (self->pos <= self->tokens->len))) {
#line 189 "src/parser.tr"
            __auto_type _t56 = List_Token_get(self->tokens, (self->pos - 1LL));
            if ((_t56.tag == Token_Newline || _t56.tag == Token_Dedent || _t56.tag == Token_Semicolon)) {
                return;
            } else if (1) {
                __auto_type _ = _t56;
                /* pass */
            }
        }
#line 195 "src/parser.tr"
        Parser_emit_diag(self, _tr_str_lit_len("unexpected token after the end of the statement", 47LL), _tr_str_lit_len("each statement goes on its own line (or separate them with ';') - check for a missing operator, comma or ')' before this token.", 127LL));
#line 196 "src/parser.tr"
        while (true) {
#line 197 "src/parser.tr"
            __auto_type _t57 = Parser_peek(self);
            if ((_t57.tag == Token_Newline || _t57.tag == Token_Eof || _t57.tag == Token_Dedent || _t57.tag == Token_Semicolon)) {
#line 199 "src/parser.tr"
                break;
            } else if (1) {
                __auto_type _ = _t57;
                self->pos = (self->pos + 1LL);
            }
        }
    }
}

__attribute__((hot)) void Parser_close_params(Parser* self) {
#line 205 "src/parser.tr"
    if (({ __auto_type _ord_t58 = (Parser_peek(self)); __auto_type _wr = ((_ord_t58.tag == Token_make_RParen().tag)); _wr; })) {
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
    __auto_type _t59 = Parser_peek(self);
    if (_t59.tag == Token_Eof) {
#line 223 "src/parser.tr"
        return true;
    } else if (1) {
        __auto_type _ = _t59;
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
    ({ __auto_type _ord_t60 = (({ TrStr _tr_cl = (c_red(_tr_str_lit_len("error", 5LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); ({ ({ TrStr _ps = ({ TrStr _tr_cl = (_ord_t60); TrStr _tr_cr = (c_bold(msg)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); }); });
#line 256 "src/parser.tr"
    TrStr loc = _tr_str_lit_len("", 0LL);
#line 257 "src/parser.tr"
    if ((_tr_str_lenv((self->current_file)) > 0LL)) {
#line 258 "src/parser.tr"
        TrStr _strtmp_t61 = _tr_str_retain(self->current_file);
        _tr_str_release(loc);
        loc = _strtmp_t61;
    }
#line 259 "src/parser.tr"
    TrStr head = ({ TrStr _tr_cl = (_tr_strx_concatv((loc), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ln)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
#line 260 "src/parser.tr"
    if ((col > 0LL)) {
#line 261 "src/parser.tr"
        ({ TrStr _ap_t62 = (_tr_str_lit_len(":", 1LL)); TrStr _ap_t63 = (_tr_str_wrap(_tr_int_to_str((long long)(col)))); _tr_str_append(&head, _ap_t62); _tr_str_append(&head, _ap_t63); _tr_str_release(_ap_t63); });
    }
#line 262 "src/parser.tr"
    ({ ({ TrStr _ps = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (c_cyan(_tr_str_lit_len("-->", 3LL))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("  ", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (head)); _tr_str_release(_tr_cl); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); });
#line 264 "src/parser.tr"
    if (((_tr_str_lenv((self->src_text)) > 0LL) && (ln > 0LL))) {
#line 265 "src/parser.tr"
        TrStr srcline = ({ TrStr _apt_t64 = _tr_str_retain(self->src_text); __auto_type _wr = (_nth_source_line(_apt_t64, ln)); _tr_str_release(_apt_t64); _wr; });
#line 266 "src/parser.tr"
        long long full_col = col;
#line 267 "src/parser.tr"
        long long col1 = _clip_col(srcline, full_col);
#line 268 "src/parser.tr"
        TrStr _strtmp_t65 = _clip_line(srcline, full_col);
        _tr_str_release(srcline);
        srcline = _strtmp_t65;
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
                ({ __auto_type _ord_t66 = (c_dim(gbar)); __auto_type _ord_t68 = (({ TrStr _tr_cl = (_ord_t66); TrStr _tr_cr = (_spaces((col1 - 1LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _at_t67 = (repeat_char(_tr_str_lit_len("^", 1LL), width)); ({ ({ TrStr _ps = ({ TrStr _tr_cl = (_ord_t68); TrStr _tr_cr = (c_red(_at_t67)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); }); _tr_str_release(_at_t67); });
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
    __auto_type _t69 = Parser_peek(self);
    if (_t69.tag == Token_Ident) {
        __auto_type name = _t69.data.Ident.name;
#line 290 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 291 "src/parser.tr"
        TrStr _trret15 = _tr_str_retain(name);
        return _trret15;
    } else if (_t69.tag == Token_KwInt) {
#line 293 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 294 "src/parser.tr"
        return _tr_str_lit_len("int", 3LL);
    } else if (_t69.tag == Token_KwFloat) {
#line 296 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 297 "src/parser.tr"
        return _tr_str_lit_len("float", 5LL);
    } else if (_t69.tag == Token_KwBool) {
#line 299 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 300 "src/parser.tr"
        return _tr_str_lit_len("bool", 4LL);
    } else if ((_t69.tag == Token_KwStr || _t69.tag == Token_KwString)) {
#line 302 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 303 "src/parser.tr"
        return _tr_str_lit_len("str", 3LL);
    } else if (_t69.tag == Token_KwChar) {
#line 305 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 306 "src/parser.tr"
        return _tr_str_lit_len("char", 4LL);
    } else if (_t69.tag == Token_KwVoid) {
#line 308 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 309 "src/parser.tr"
        return _tr_str_lit_len("void", 4LL);
    } else if (_t69.tag == Token_KwExtend) {
#line 312 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 313 "src/parser.tr"
        return _tr_str_lit_len("extend", 6LL);
    } else if (_t69.tag == Token_KwNone) {
#line 316 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 317 "src/parser.tr"
        return _tr_str_lit_len("None", 4LL);
    } else if (_t69.tag == Token_KwLambda) {
#line 320 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 321 "src/parser.tr"
        return _tr_str_lit_len("lambda", 6LL);
    } else if (_t69.tag == Token_KwSpawn) {
#line 324 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 325 "src/parser.tr"
        return _tr_str_lit_len("spawn", 5LL);
    } else if (_t69.tag == Token_KwAsync) {
#line 328 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 329 "src/parser.tr"
        return _tr_str_lit_len("async", 5LL);
    } else if (1) {
        __auto_type _ = _t69;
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
    __auto_type _t70 = Parser_peek(self);
    if (_t70.tag == Token_KwDef) {
#line 364 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 365 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("def", 3LL);
    } else if (_t70.tag == Token_KwClass) {
#line 367 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 368 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("class", 5LL);
    } else if (_t70.tag == Token_KwEnum) {
#line 370 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 371 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("enum", 4LL);
    } else if (_t70.tag == Token_KwInterface) {
#line 373 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 374 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("interface", 9LL);
    } else if (_t70.tag == Token_KwStruct) {
#line 376 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 377 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("struct", 6LL);
    } else if (_t70.tag == Token_KwIf) {
#line 379 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 380 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("if", 2LL);
    } else if (_t70.tag == Token_KwElif) {
#line 382 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 383 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("elif", 4LL);
    } else if (_t70.tag == Token_KwElse) {
#line 385 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 386 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("else", 4LL);
    } else if (_t70.tag == Token_KwFor) {
#line 388 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 389 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("for", 3LL);
    } else if (_t70.tag == Token_KwWhile) {
#line 391 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 392 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("while", 5LL);
    } else if (_t70.tag == Token_KwLoop) {
#line 394 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 395 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("loop", 4LL);
    } else if (_t70.tag == Token_KwReturn) {
#line 397 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 398 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("return", 6LL);
    } else if (_t70.tag == Token_KwBreak) {
#line 400 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 401 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("break", 5LL);
    } else if (_t70.tag == Token_KwContinue) {
#line 403 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 404 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("continue", 8LL);
    } else if (_t70.tag == Token_KwPass) {
#line 406 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 407 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("pass", 4LL);
    } else if (_t70.tag == Token_KwMatch) {
#line 409 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 410 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("match", 5LL);
    } else if (_t70.tag == Token_KwCase) {
#line 412 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 413 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("case", 4LL);
    } else if (_t70.tag == Token_KwTry) {
#line 415 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 416 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("try", 3LL);
    } else if (_t70.tag == Token_KwExcept) {
#line 418 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 419 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("except", 6LL);
    } else if (_t70.tag == Token_KwFinally) {
#line 421 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 422 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("finally", 7LL);
    } else if (_t70.tag == Token_KwRaise) {
#line 424 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 425 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("raise", 5LL);
    } else if (_t70.tag == Token_KwAssert) {
#line 427 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 428 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("assert", 6LL);
    } else if (_t70.tag == Token_KwWith) {
#line 430 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 431 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("with", 4LL);
    } else if (_t70.tag == Token_KwDefer) {
#line 433 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 434 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("defer", 5LL);
    } else if (_t70.tag == Token_KwAsm) {
#line 436 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 437 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("asm", 3LL);
    } else if (_t70.tag == Token_KwTaskGroup) {
#line 439 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 440 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("taskgroup", 9LL);
    } else if (_t70.tag == Token_KwImplements) {
#line 442 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 443 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("implements", 10LL);
    } else if (_t70.tag == Token_KwImport) {
#line 445 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 446 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("import", 6LL);
    } else if (_t70.tag == Token_KwFrom) {
#line 448 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 449 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("from", 4LL);
    } else if (_t70.tag == Token_KwAs) {
#line 451 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 452 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("as", 2LL);
    } else if (_t70.tag == Token_KwIn) {
#line 454 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 455 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("in", 2LL);
    } else if (_t70.tag == Token_KwMut) {
#line 457 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 458 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("mut", 3LL);
    } else if (_t70.tag == Token_KwShared) {
#line 460 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 461 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("shared", 6LL);
    } else if (_t70.tag == Token_KwExtern) {
#line 463 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 464 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("extern", 6LL);
    } else if (_t70.tag == Token_KwUnsafe) {
#line 466 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 467 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("unsafe", 6LL);
    } else if (_t70.tag == Token_KwThrows) {
#line 469 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 470 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("throws", 6LL);
    } else if (_t70.tag == Token_KwExtends) {
#line 472 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 473 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("extends", 7LL);
    } else if (_t70.tag == Token_KwAwait) {
#line 475 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 476 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("await", 5LL);
    } else if (_t70.tag == Token_KwYield) {
#line 478 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 479 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("yield", 5LL);
    } else if (_t70.tag == Token_KwPub) {
#line 481 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 482 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("pub", 3LL);
    } else if (_t70.tag == Token_KwStatic) {
#line 484 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 485 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("static", 6LL);
    } else if (_t70.tag == Token_KwConst) {
#line 487 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 488 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("const", 5LL);
    } else if (_t70.tag == Token_KwActor) {
#line 490 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 491 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("actor", 5LL);
    } else if (_t70.tag == Token_KwSuper) {
#line 493 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 494 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("super", 5LL);
    } else if (_t70.tag == Token_KwExport) {
#line 496 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 497 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("export", 6LL);
    } else if (_t70.tag == Token_KwDecorator) {
#line 499 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 500 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("decorator", 9LL);
    } else if (_t70.tag == Token_KwMacro) {
#line 502 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 503 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("macro", 5LL);
    } else if (_t70.tag == Token_KwDo) {
#line 505 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 506 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("do", 2LL);
    } else if (_t70.tag == Token_KwSizeOf) {
#line 508 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 509 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("sizeof", 6LL);
    } else if (_t70.tag == Token_KwIs) {
#line 511 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 512 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("is", 2LL);
    } else if (_t70.tag == Token_KwTrue) {
#line 514 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 515 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("true", 4LL);
    } else if (_t70.tag == Token_KwFalse) {
#line 517 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 518 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("false", 5LL);
    } else if (_t70.tag == Token_KwAnd) {
#line 520 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 521 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("and", 3LL);
    } else if (_t70.tag == Token_KwOr) {
#line 523 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 524 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("or", 2LL);
    } else if (_t70.tag == Token_KwNot) {
#line 526 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 527 "src/parser.tr"
        _tr_str_release(base);
        return _tr_str_lit_len("not", 3LL);
    } else if (1) {
        __auto_type _ = _t70;
#line 529 "src/parser.tr"
        /* pass */
    }
#line 530 "src/parser.tr"
    _tr_str_release(base);
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr Parser_consume_module_ident(Parser* self) {
#line 535 "src/parser.tr"
    __auto_type _t71 = Parser_peek(self);
    if (_t71.tag == Token_KwAsync) {
#line 537 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 538 "src/parser.tr"
        return _tr_str_lit_len("async", 5LL);
    } else if (_t71.tag == Token_KwMatch) {
#line 540 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 541 "src/parser.tr"
        return _tr_str_lit_len("match", 5LL);
    } else if (_t71.tag == Token_KwFor) {
#line 543 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 544 "src/parser.tr"
        return _tr_str_lit_len("for", 3LL);
    } else if (_t71.tag == Token_KwIn) {
#line 546 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 547 "src/parser.tr"
        return _tr_str_lit_len("in", 2LL);
    } else if (_t71.tag == Token_KwIs) {
#line 549 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 550 "src/parser.tr"
        return _tr_str_lit_len("is", 2LL);
    } else if (1) {
        __auto_type _ = _t71;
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
    __auto_type _t72 = Parser_peek(self);
    if (_t72.tag == Token_KwNone) {
#line 561 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 562 "src/parser.tr"
        _tr_str_release(name);
        return AstType_init(_tr_str_lit_len("void", 4LL));
    } else if (_t72.tag == Token_LParen) {
#line 565 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 566 "src/parser.tr"
        AstType* tup_t = AstType_init(_tr_str_lit_len("Tuple", 5LL));
#line 567 "src/parser.tr"
        while ((({ __auto_type _ord_t73 = (Parser_peek(self)); __auto_type _wr = ((_ord_t73.tag != Token_make_RParen().tag)); _wr; }) && ({ __auto_type _ord_t74 = (Parser_peek(self)); __auto_type _wr = ((_ord_t74.tag != Token_make_Eof().tag)); _wr; }))) {
#line 568 "src/parser.tr"
            AstType* elem_t = Parser_parse_type(self);
#line 569 "src/parser.tr"
            ({ __auto_type _ord_t75 = (box_asttype(elem_t)); List_ptr_append(tup_t->args, _ord_t75); });
#line 570 "src/parser.tr"
            if (({ __auto_type _ord_t76 = (Parser_peek(self)); __auto_type _wr = ((_ord_t76.tag == Token_make_Comma().tag)); _wr; })) {
#line 570 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
        }
#line 571 "src/parser.tr"
        if (({ __auto_type _ord_t77 = (Parser_peek(self)); __auto_type _wr = ((_ord_t77.tag == Token_make_RParen().tag)); _wr; })) {
#line 571 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 572 "src/parser.tr"
        _tr_str_release(name);
        return tup_t;
    } else if (_t72.tag == Token_LBracket) {
#line 575 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 576 "src/parser.tr"
        AstType* arr_t = AstType_init(_tr_str_lit_len("Array", 5LL));
#line 577 "src/parser.tr"
        AstType* arr_elem = Parser_parse_type(self);
#line 578 "src/parser.tr"
        ({ __auto_type _ord_t78 = (box_asttype(arr_elem)); List_ptr_append(arr_t->args, _ord_t78); });
#line 579 "src/parser.tr"
        if (({ __auto_type _ord_t79 = (Parser_peek(self)); __auto_type _wr = ((_ord_t79.tag == Token_make_Semicolon().tag)); _wr; })) {
#line 580 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 581 "src/parser.tr"
            __auto_type _t80 = Parser_peek(self);
            if (_t80.tag == Token_IntLit) {
                __auto_type arr_sz = _t80.data.IntLit.val;
#line 583 "src/parser.tr"
                arr_t->array_size = arr_sz;
#line 584 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t80;
                /* pass */
            }
        } else if (({ __auto_type _ord_t81 = (Parser_peek(self)); __auto_type _wr = ((_ord_t81.tag == Token_make_RBracket().tag)); _wr; })) {
#line 587 "src/parser.tr"
            Parser_emit_diag(self, _tr_str_lit_len("an array type needs a length", 28LL), _tr_str_lit_len("write a fixed-size array as '[T; N]' (e.g. '[u8; 16]'), or use List[T] for a growable list.", 91LL));
        }
#line 588 "src/parser.tr"
        if (({ __auto_type _ord_t82 = (Parser_peek(self)); __auto_type _wr = ((_ord_t82.tag == Token_make_RBracket().tag)); _wr; })) {
#line 588 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 589 "src/parser.tr"
        _tr_str_release(name);
        return arr_t;
    } else if (_t72.tag == Token_KwDef) {
#line 594 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 595 "src/parser.tr"
        AstType* dfn_t = AstType_init(_tr_str_lit_len("def", 3LL));
#line 596 "src/parser.tr"
        if (({ __auto_type _ord_t83 = (Parser_peek(self)); __auto_type _wr = ((_ord_t83.tag == Token_make_LParen().tag)); _wr; })) {
#line 597 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 598 "src/parser.tr"
            while ((({ __auto_type _ord_t84 = (Parser_peek(self)); __auto_type _wr = ((_ord_t84.tag != Token_make_RParen().tag)); _wr; }) && ({ __auto_type _ord_t85 = (Parser_peek(self)); __auto_type _wr = ((_ord_t85.tag != Token_make_Eof().tag)); _wr; }))) {
#line 599 "src/parser.tr"
                long long dpos0 = self->pos;
#line 600 "src/parser.tr"
                AstType* dpt = Parser_parse_type(self);
#line 601 "src/parser.tr"
                ({ __auto_type _ord_t86 = (box_asttype(dpt)); List_ptr_append(dfn_t->args, _ord_t86); });
#line 602 "src/parser.tr"
                if (({ __auto_type _ord_t87 = (Parser_peek(self)); __auto_type _wr = ((_ord_t87.tag == Token_make_Comma().tag)); _wr; })) {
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
            if (({ __auto_type _ord_t88 = (Parser_peek(self)); __auto_type _wr = ((_ord_t88.tag == Token_make_RParen().tag)); _wr; })) {
#line 604 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
        }
#line 607 "src/parser.tr"
        AstType** dthrows = (AstType**)(0LL);
#line 608 "src/parser.tr"
        if (({ __auto_type _ord_t89 = (Parser_peek(self)); __auto_type _wr = ((_ord_t89.tag == Token_make_KwThrows().tag)); _wr; })) {
#line 609 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 610 "src/parser.tr"
            dthrows = box_asttype(Parser_parse_type(self));
        }
#line 611 "src/parser.tr"
        AstType* dret = AstType_init(_tr_str_lit_len("void", 4LL));
#line 612 "src/parser.tr"
        if (({ __auto_type _ord_t90 = (Parser_peek(self)); __auto_type _wr = ((_ord_t90.tag == Token_make_Arrow().tag)); _wr; })) {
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
        ({ __auto_type _ord_t91 = (box_asttype(dret)); List_ptr_append(dfn_t->args, _ord_t91); });
#line 618 "src/parser.tr"
        _tr_str_release(name);
        return dfn_t;
    } else if (_t72.tag == Token_KwMut) {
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
        __auto_type _ = _t72;
#line 633 "src/parser.tr"
        TrStr _strtmp_t92 = Parser_consume_ident(self);
        _tr_str_release(name);
        name = _strtmp_t92;
    }
#line 635 "src/parser.tr"
    if (_tr_str_eqv((name), (_tr_str_lit_len("", 0LL)))) {
#line 636 "src/parser.tr"
        Parser_emit_diag_prev(self, _tr_str_lit_len("expected a type here", 20LL), _tr_str_lit_len("write a type name such as 'int', 'str', 'List[int]' or a class name.", 68LL));
#line 638 "src/parser.tr"
        __auto_type _t93 = Parser_peek(self);
        if ((_t93.tag == Token_Eof || _t93.tag == Token_RParen || _t93.tag == Token_RBracket)) {
            /* pass */
        } else if (1) {
            __auto_type _ = _t93;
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
    __auto_type _t94 = Parser_peek(self);
    if (_t94.tag == Token_LBracket) {
#line 655 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 656 "src/parser.tr"
        AstType* t = AstType_init(name);
#line 657 "src/parser.tr"
        bool going = true;
#line 658 "src/parser.tr"
        while (going) {
#line 659 "src/parser.tr"
            __auto_type _t95 = Parser_peek(self);
            if ((_t95.tag == Token_RBracket || _t95.tag == Token_Eof)) {
#line 661 "src/parser.tr"
                going = false;
            } else if (1) {
                __auto_type _ = _t95;
#line 663 "src/parser.tr"
                /* pass */
            }
#line 664 "src/parser.tr"
            if (going) {
#line 665 "src/parser.tr"
                __auto_type arg_t = Parser_parse_type(self);
#line 666 "src/parser.tr"
                ({ __auto_type _ord_t96 = (box_asttype(arg_t)); List_ptr_append(t->args, _ord_t96); });
#line 667 "src/parser.tr"
                __auto_type _t97 = Parser_peek(self);
                if (_t97.tag == Token_Comma) {
#line 669 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                } else if (_t97.tag == Token_Semicolon) {
#line 674 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 675 "src/parser.tr"
                    __auto_type _t98 = Parser_peek(self);
                    if (_t98.tag == Token_IntLit) {
                        __auto_type gsz = _t98.data.IntLit.val;
#line 677 "src/parser.tr"
                        t->array_size = gsz;
#line 678 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    } else if (1) {
                        __auto_type _ = _t98;
                        /* pass */
                    }
#line 680 "src/parser.tr"
                    going = false;
                } else if (1) {
                    __auto_type _ = _t97;
#line 682 "src/parser.tr"
                    going = false;
                }
            }
        }
#line 683 "src/parser.tr"
        __auto_type _t99 = Parser_peek(self);
        if (_t99.tag == Token_RBracket) {
#line 685 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t99;
#line 687 "src/parser.tr"
            ({ TrStr _at_t100 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '[' in the type '", 26LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("[...]'", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t100, _tr_str_lit_len("add the matching ']' after the type arguments.", 46LL)); _tr_str_release(_at_t100); });
        }
#line 688 "src/parser.tr"
        _tr_str_release(name);
        return t;
    } else if (1) {
        __auto_type _ = _t94;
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
        __auto_type _t101 = Parser_peek(self);
        if ((_t101.tag == Token_RParen || _t101.tag == Token_Eof)) {
#line 702 "src/parser.tr"
            going = false;
        } else if (1) {
            __auto_type _ = _t101;
#line 704 "src/parser.tr"
            /* pass */
        }
#line 705 "src/parser.tr"
        if (going) {
#line 706 "src/parser.tr"
            TrStr item_name = Parser_consume_ident(self);
#line 719 "src/parser.tr"
            if (((_tr_str_eqv((item_name), (_tr_str_lit_len("", 0LL))) && ({ __auto_type _ord_t102 = (Parser_peek(self)); __auto_type _wr = ((_ord_t102.tag != Token_make_RParen().tag)); _wr; })) && ({ __auto_type _ord_t103 = (Parser_peek(self)); __auto_type _wr = ((_ord_t103.tag != Token_make_Eof().tag)); _wr; }))) {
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
                __auto_type _t104 = Parser_peek(self);
                if (_t104.tag == Token_Colon) {
#line 726 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 727 "src/parser.tr"
                    __auto_type ty = Parser_parse_type(self);
#line 730 "src/parser.tr"
                    if (({ __auto_type _ord_t105 = (Parser_peek(self)); __auto_type _wr = ((_ord_t105.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 731 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
#line 732 "src/parser.tr"
                        ty->from_param = Parser_consume_ident(self);
#line 733 "src/parser.tr"
                        ({ TrStr _apt_t106 = _tr_str_retain(ty->from_param); List_TrStr_append(ty->from_regions, _apt_t106); _tr_str_release(_apt_t106); });
                    }
#line 734 "src/parser.tr"
                    ty_ptr = box_asttype(ty);
                } else if (1) {
                    __auto_type _ = _t104;
#line 740 "src/parser.tr"
                    if (_tr_str_eqv((item_name), (_tr_str_lit_len("ref", 3LL)))) {
#line 741 "src/parser.tr"
                        AstType* bt = Parser_parse_type(self);
#line 742 "src/parser.tr"
                        bt->is_borrow = true;
#line 743 "src/parser.tr"
                        if (({ __auto_type _ord_t107 = (Parser_peek(self)); __auto_type _wr = ((_ord_t107.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 744 "src/parser.tr"
                            self->pos = (self->pos + 1LL);
#line 745 "src/parser.tr"
                            bt->from_param = Parser_consume_ident(self);
#line 746 "src/parser.tr"
                            ({ TrStr _apt_t108 = _tr_str_retain(bt->from_param); List_TrStr_append(bt->from_regions, _apt_t108); _tr_str_release(_apt_t108); });
                        }
#line 747 "src/parser.tr"
                        ty_ptr = box_asttype(bt);
#line 750 "src/parser.tr"
                        TrStr _strtmp_t109 = _tr_str_retain(bt->name);
                        _tr_str_release(item_name);
                        item_name = _strtmp_t109;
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
                if (({ __auto_type _ord_t110 = (Parser_peek(self)); __auto_type _wr = ((_ord_t110.tag == Token_make_DotDotDot().tag)); _wr; })) {
#line 760 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 761 "src/parser.tr"
                    p->is_variadic = true;
                }
#line 762 "src/parser.tr"
                List_ptr_append(pl, _tr_obj_retain(p));
#line 763 "src/parser.tr"
                __auto_type _t111 = Parser_peek(self);
                if (_t111.tag == Token_Comma) {
#line 765 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 766 "src/parser.tr"
                    Parser_skip_newlines_and_indent(self);
                } else if (1) {
                    __auto_type _ = _t111;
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
    __auto_type _t112 = Parser_peek(self);
    if (_t112.tag == Token_Indent) {
#line 780 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (_t112.tag == Token_Newline) {
#line 782 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 783 "src/parser.tr"
        Parser_skip_newlines_and_indent(self);
    } else if (1) {
        __auto_type _ = _t112;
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
            __auto_type _t113 = Parser_peek(self);
            if (_t113.tag == Token_Semicolon) {
#line 796 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 797 "src/parser.tr"
                __auto_type _t114 = Parser_peek(self);
                if ((_t114.tag == Token_Newline || _t114.tag == Token_Eof || _t114.tag == Token_Dedent)) {
#line 799 "src/parser.tr"
                    /* pass */
                } else if (1) {
                    __auto_type _ = _t114;
#line 801 "src/parser.tr"
                    Block_push(b, box_stmt(Stmt_ctor_SLine(Parser_cur_line(self))));
#line 802 "src/parser.tr"
                    Block_push(b, Parser_parse_stmt(self));
#line 803 "src/parser.tr"
                    semi_going = true;
                }
            } else if (1) {
                __auto_type _ = _t113;
#line 807 "src/parser.tr"
                if ((self->pos > 0LL)) {
#line 808 "src/parser.tr"
                    __auto_type _t115 = List_Token_get(self->tokens, (self->pos - 1LL));
                    if (_t115.tag == Token_Semicolon) {
#line 810 "src/parser.tr"
                        __auto_type _t116 = Parser_peek(self);
                        if ((_t116.tag == Token_Newline || _t116.tag == Token_Eof || _t116.tag == Token_Dedent)) {
#line 812 "src/parser.tr"
                            /* pass */
                        } else if (1) {
                            __auto_type _ = _t116;
#line 814 "src/parser.tr"
                            Block_push(b, box_stmt(Stmt_ctor_SLine(Parser_cur_line(self))));
#line 815 "src/parser.tr"
                            Block_push(b, Parser_parse_stmt(self));
#line 816 "src/parser.tr"
                            semi_going = true;
                        }
                    } else if (1) {
                        __auto_type _ = _t115;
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
        __auto_type _t117 = Parser_peek(self);
        if ((_t117.tag == Token_Dedent || _t117.tag == Token_Eof)) {
#line 825 "src/parser.tr"
            going = false;
        } else if (1) {
            __auto_type _ = _t117;
#line 827 "src/parser.tr"
            /* pass */
        }
#line 828 "src/parser.tr"
        if (going) {
#line 829 "src/parser.tr"
            Parser_skip_newlines(self);
#line 830 "src/parser.tr"
            __auto_type _t118 = Parser_peek(self);
            if ((_t118.tag == Token_Dedent || _t118.tag == Token_Eof)) {
#line 832 "src/parser.tr"
                going = false;
            } else if (1) {
                __auto_type _ = _t118;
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
    __auto_type _t119 = Parser_peek(self);
    if (_t119.tag == Token_Dedent) {
#line 842 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t119;
#line 844 "src/parser.tr"
        /* pass */
    }
#line 845 "src/parser.tr"
    return b;
}

__attribute__((hot)) Stmt* Parser_parse_stmt(Parser* self) {
#line 850 "src/parser.tr"
    __auto_type _t120 = Parser_peek(self);
    if (_t120.tag == Token_KwReturn) {
#line 852 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 853 "src/parser.tr"
        __auto_type _t121 = Parser_peek(self);
        if ((_t121.tag == Token_Newline || _t121.tag == Token_Dedent || _t121.tag == Token_Eof)) {
#line 855 "src/parser.tr"
            return box_stmt(Stmt_ctor_SReturn((Expr*)(0LL)));
        } else if (1) {
            __auto_type _ = _t121;
#line 857 "src/parser.tr"
            /* pass */
        }
#line 858 "src/parser.tr"
        Expr* e = Parser_parse_expr(self);
#line 859 "src/parser.tr"
        Parser_expect_newline(self);
#line 860 "src/parser.tr"
        return box_stmt(Stmt_ctor_SReturn(e));
    } else if (_t120.tag == Token_KwPass) {
#line 862 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 863 "src/parser.tr"
        Parser_expect_newline(self);
#line 864 "src/parser.tr"
        return box_stmt(Stmt_make_SPass());
    } else if (_t120.tag == Token_KwBreak) {
#line 866 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 869 "src/parser.tr"
        Expr* brk_val = (Expr*)(0LL);
#line 870 "src/parser.tr"
        __auto_type _t122 = Parser_peek(self);
        if (_t122.tag == Token_Newline) {
            /* pass */
        } else if (_t122.tag == Token_Dedent) {
            /* pass */
        } else if (_t122.tag == Token_Eof) {
            /* pass */
        } else if (_t122.tag == Token_Semicolon) {
            /* pass */
        } else if (1) {
            __auto_type _ = _t122;
#line 876 "src/parser.tr"
            brk_val = Parser_parse_expr(self);
        }
#line 877 "src/parser.tr"
        Parser_expect_newline(self);
#line 878 "src/parser.tr"
        return box_stmt(Stmt_ctor_SBreak(brk_val));
    } else if (_t120.tag == Token_KwContinue) {
#line 880 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 881 "src/parser.tr"
        Parser_expect_newline(self);
#line 882 "src/parser.tr"
        return box_stmt(Stmt_make_SContinue());
    } else if (_t120.tag == Token_KwRaise) {
#line 884 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 885 "src/parser.tr"
        Expr* e = Parser_parse_expr(self);
#line 886 "src/parser.tr"
        Parser_expect_newline(self);
#line 887 "src/parser.tr"
        return box_stmt(Stmt_ctor_SRaise(e));
    } else if (_t120.tag == Token_KwAsm) {
#line 889 "src/parser.tr"
        return Parser_parse_asm_stmt(self);
    } else if (_t120.tag == Token_KwSpawn) {
#line 891 "src/parser.tr"
        return Parser_parse_spawn_stmt(self);
    } else if (_t120.tag == Token_KwTaskGroup) {
#line 893 "src/parser.tr"
        return Parser_parse_taskgroup_stmt(self);
    } else if (_t120.tag == Token_KwGpu) {
#line 895 "src/parser.tr"
        return Parser_parse_gpu_stmt(self);
    } else if (_t120.tag == Token_KwIf) {
#line 897 "src/parser.tr"
        return Parser_parse_if_stmt(self);
    } else if (_t120.tag == Token_KwWhile) {
#line 899 "src/parser.tr"
        return Parser_parse_while_stmt(self);
    } else if (_t120.tag == Token_KwLoop) {
#line 901 "src/parser.tr"
        return Parser_parse_loop_stmt(self);
    } else if (_t120.tag == Token_KwFor) {
#line 903 "src/parser.tr"
        return Parser_parse_for_stmt(self);
    } else if (_t120.tag == Token_KwMatch) {
#line 905 "src/parser.tr"
        return Parser_parse_match_stmt(self);
    } else if (_t120.tag == Token_KwMut) {
#line 907 "src/parser.tr"
        return Parser_parse_let_stmt(self, true);
    } else if (_t120.tag == Token_KwShared) {
#line 909 "src/parser.tr"
        return Parser_parse_shared_let_stmt(self);
    } else if (_t120.tag == Token_KwConst) {
#line 911 "src/parser.tr"
        return Parser_parse_const_let_stmt(self);
    } else if (_t120.tag == Token_KwUnsafe) {
#line 913 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 914 "src/parser.tr"
        __auto_type _t123 = Parser_peek(self);
        if (_t123.tag == Token_Colon) {
#line 916 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t123;
#line 918 "src/parser.tr"
            /* pass */
        }
#line 919 "src/parser.tr"
        __auto_type body = Parser_parse_block(self);
#line 920 "src/parser.tr"
        Stmt* _trret17 = box_stmt(Stmt_ctor_SUnsafe(body));
        return _trret17;
    } else if (_t120.tag == Token_KwDefer) {
#line 923 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 924 "src/parser.tr"
        Stmt* deferred = Parser_parse_stmt(self);
#line 925 "src/parser.tr"
        return box_stmt(Stmt_ctor_SDefer(deferred));
    } else if (_t120.tag == Token_KwWith) {
#line 927 "src/parser.tr"
        return Parser_parse_with_stmt(self);
    } else if (_t120.tag == Token_KwTry) {
#line 929 "src/parser.tr"
        return Parser_parse_try_stmt(self);
    } else if (_t120.tag == Token_KwAssert) {
#line 931 "src/parser.tr"
        return Parser_parse_assert_stmt(self);
    } else if (_t120.tag == Token_KwFrom) {
#line 934 "src/parser.tr"
        Parser_parse_from_import(self);
#line 935 "src/parser.tr"
        return box_stmt(Stmt_make_SPass());
    } else if (_t120.tag == Token_KwImport) {
#line 937 "src/parser.tr"
        Parser_parse_import(self);
#line 938 "src/parser.tr"
        return box_stmt(Stmt_make_SPass());
    } else if (_t120.tag == Token_KwClass) {
#line 944 "src/parser.tr"
        return box_stmt(Stmt_ctor_SLocalDecl(Parser_parse_decl(self)));
    } else if (_t120.tag == Token_KwEnum) {
#line 946 "src/parser.tr"
        return box_stmt(Stmt_ctor_SLocalDecl(Parser_parse_decl(self)));
    } else if (_t120.tag == Token_KwInterface) {
#line 948 "src/parser.tr"
        return box_stmt(Stmt_ctor_SLocalDecl(Parser_parse_decl(self)));
    } else if (_t120.tag == Token_KwExtend) {
#line 950 "src/parser.tr"
        return box_stmt(Stmt_ctor_SLocalDecl(Parser_parse_decl(self)));
    } else if (_t120.tag == Token_KwDef) {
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
        __auto_type _ = _t120;
#line 957 "src/parser.tr"
        /* pass */
    }
#line 958 "src/parser.tr"
    __auto_type _t124 = Parser_peek(self);
    if (_t124.tag == Token_Ident) {
        __auto_type cs_nm = _t124.data.Ident.name;
#line 960 "src/parser.tr"
        if (_tr_str_eqv((cs_nm), (_tr_str_lit_len("type", 4LL)))) {
#line 964 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 965 "src/parser.tr"
            TrStr _ta_name = Parser_consume_ident(self);
#line 966 "src/parser.tr"
            if (({ __auto_type _ord_t125 = (Parser_peek(self)); __auto_type _wr = ((_ord_t125.tag == Token_make_Eq().tag)); _wr; })) {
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
            __auto_type _t126 = Parser_peek(self);
            if (_t126.tag == Token_Ident) {
                __auto_type _ = _t126.data.Ident.name;
#line 984 "src/parser.tr"
                Stmt* _trret21 = Parser_parse_assign_or_expr_stmt(self);
                return _trret21;
            } else if (1) {
                __auto_type _ = _t126;
#line 986 "src/parser.tr"
                self->pos = _var_save;
            }
        }
    } else if (1) {
        __auto_type _ = _t124;
        /* pass */
    }
#line 988 "src/parser.tr"
    return Parser_parse_assign_or_expr_stmt(self);
}

__attribute__((hot)) Stmt* Parser_parse_try_stmt(Parser* self) {
#line 991 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 992 "src/parser.tr"
    __auto_type _t127 = Parser_peek(self);
    if (_t127.tag == Token_Colon) {
#line 994 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t127;
#line 996 "src/parser.tr"
        /* pass */
    }
#line 997 "src/parser.tr"
    __auto_type try_body = Parser_parse_block(self);
#line 998 "src/parser.tr"
    List_ptr* catches = (void*)List_ptr_new();
#line 999 "src/parser.tr"
    while (({ __auto_type _ord_t128 = (Parser_peek(self)); __auto_type _wr = ((_ord_t128.tag == Token_make_KwExcept().tag)); _wr; })) {
#line 1000 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1001 "src/parser.tr"
        AstType** err_type = (AstType**)(0LL);
#line 1002 "src/parser.tr"
        TrStr err_name = _tr_str_lit_len("", 0LL);
#line 1003 "src/parser.tr"
        if (({ __auto_type _ord_t129 = (Parser_peek(self)); __auto_type _wr = ((_ord_t129.tag != Token_make_Colon().tag)); _wr; })) {
#line 1005 "src/parser.tr"
            bool is_bare_var = false;
#line 1006 "src/parser.tr"
            __auto_type _t130 = Parser_peek(self);
            if (_t130.tag == Token_Ident) {
                __auto_type _ = _t130.data.Ident.name;
#line 1008 "src/parser.tr"
                long long save_pos = self->pos;
#line 1009 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1010 "src/parser.tr"
                if (({ __auto_type _ord_t131 = (Parser_peek(self)); __auto_type _wr = ((_ord_t131.tag == Token_make_Colon().tag)); _wr; })) {
#line 1011 "src/parser.tr"
                    is_bare_var = true;
                }
#line 1012 "src/parser.tr"
                self->pos = save_pos;
            } else if (1) {
                __auto_type _ = _t130;
#line 1014 "src/parser.tr"
                /* pass */
            }
#line 1015 "src/parser.tr"
            if (is_bare_var) {
#line 1016 "src/parser.tr"
                TrStr _strtmp_t132 = Parser_consume_ident(self);
                _tr_str_release(err_name);
                err_name = _strtmp_t132;
            } else {
#line 1018 "src/parser.tr"
                err_type = box_asttype(Parser_parse_type(self));
#line 1019 "src/parser.tr"
                if (({ __auto_type _ord_t133 = (Parser_peek(self)); __auto_type _wr = ((_ord_t133.tag == Token_make_KwAs().tag)); _wr; })) {
#line 1020 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 1021 "src/parser.tr"
                    TrStr _strtmp_t134 = Parser_consume_ident(self);
                    _tr_str_release(err_name);
                    err_name = _strtmp_t134;
                }
            }
        }
#line 1022 "src/parser.tr"
        __auto_type _t135 = Parser_peek(self);
        if (_t135.tag == Token_Colon) {
#line 1024 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t135;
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
    if (({ __auto_type _ord_t136 = (Parser_peek(self)); __auto_type _wr = ((_ord_t136.tag == Token_make_KwFinally().tag)); _wr; })) {
#line 1041 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1042 "src/parser.tr"
        __auto_type _t137 = Parser_peek(self);
        if (_t137.tag == Token_Colon) {
#line 1044 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t137;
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
    if (({ __auto_type _ord_t138 = (Parser_peek(self)); __auto_type _wr = ((_ord_t138.tag == Token_make_Comma().tag)); _wr; })) {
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
            __auto_type _t139 = (*item_e);
            if (_t139.tag == Expr_ECast) {
                __auto_type cast_inner = _t139.data.ECast.expr;
__auto_type cast_ty_ptr = _t139.data.ECast.ty;
#line 1074 "src/parser.tr"
                if ((((unsigned long long)(cast_ty_ptr)) != ((unsigned long long)(0LL)))) {
#line 1075 "src/parser.tr"
                    TrStr _strtmp_t140 = _tr_str_retain((*cast_ty_ptr)->name);
                    _tr_str_release(alias);
                    alias = _strtmp_t140;
                }
#line 1076 "src/parser.tr"
                item_e = cast_inner;
            } else if (1) {
                __auto_type _ = _t139;
                /* pass */
            }
        }
#line 1078 "src/parser.tr"
        List_ptr_append(items, item_e);
#line 1079 "src/parser.tr"
        List_TrStr_append(aliases, alias);
#line 1080 "src/parser.tr"
        if (({ __auto_type _ord_t141 = (Parser_peek(self)); __auto_type _wr = ((_ord_t141.tag == Token_make_Comma().tag)); _wr; })) {
#line 1081 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else {
#line 1083 "src/parser.tr"
            going = false;
        }
        _tr_str_release(alias);
    }
#line 1084 "src/parser.tr"
    __auto_type _t142 = Parser_peek(self);
    if (_t142.tag == Token_Colon) {
#line 1086 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t142;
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
    __auto_type _t143 = Parser_peek(self);
    if (_t143.tag == Token_LParen) {
#line 1096 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t143;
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
        __auto_type _t144 = Parser_peek(self);
        if (_t144.tag == Token_StrLit) {
            __auto_type s = _t144.data.StrLit.val;
#line 1105 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1106 "src/parser.tr"
            List_TrStr_append(parts, s);
#line 1107 "src/parser.tr"
            __auto_type _t145 = Parser_peek(self);
            if (_t145.tag == Token_Comma) {
#line 1109 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t145;
                reading = false;
            }
        } else if (1) {
            __auto_type _ = _t144;
            reading = false;
        }
    }
#line 1112 "src/parser.tr"
    __auto_type _t146 = Parser_peek(self);
    if (_t146.tag == Token_RParen) {
#line 1114 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t146;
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
        TrStr _strtmp_t147 = List_TrStr_get(parts, 0LL);
        _tr_str_release(code);
        code = _strtmp_t147;
    }
#line 1123 "src/parser.tr"
    if ((parts->len > 1LL)) {
#line 1123 "src/parser.tr"
        TrStr _strtmp_t148 = List_TrStr_get(parts, 1LL);
        _tr_str_release(outs);
        outs = _strtmp_t148;
    }
#line 1124 "src/parser.tr"
    if ((parts->len > 2LL)) {
#line 1124 "src/parser.tr"
        TrStr _strtmp_t149 = List_TrStr_get(parts, 2LL);
        _tr_str_release(ins);
        ins = _strtmp_t149;
    }
#line 1125 "src/parser.tr"
    if ((parts->len > 3LL)) {
#line 1125 "src/parser.tr"
        TrStr _strtmp_t150 = List_TrStr_get(parts, 3LL);
        _tr_str_release(clob);
        clob = _strtmp_t150;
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
    __auto_type _t151 = Parser_peek(self);
    if (_t151.tag == Token_Colon) {
#line 1138 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t151;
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
    if (({ __auto_type _ord_t152 = (Parser_peek(self)); __auto_type _wr = ((_ord_t152.tag == Token_make_Colon().tag)); _wr; })) {
#line 1151 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 1152 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1153 "src/parser.tr"
    if (({ __auto_type _ord_t153 = (Parser_peek(self)); __auto_type _wr = ((_ord_t153.tag == Token_make_Indent().tag)); _wr; })) {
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
        __auto_type _t154 = Parser_peek(self);
        if (_t154.tag == Token_KwCase) {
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
            __auto_type _t155 = Parser_peek(self);
            if (_t155.tag == Token_Ident) {
                __auto_type arm_nm = _t155.data.Ident.name;
#line 1170 "src/parser.tr"
                if (_tr_str_eqv((arm_nm), (_tr_str_lit_len("default", 7LL)))) {
#line 1171 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 1172 "src/parser.tr"
                    if (({ __auto_type _ord_t156 = (Parser_peek(self)); __auto_type _wr = ((_ord_t156.tag == Token_make_Colon().tag)); _wr; })) {
#line 1172 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    }
#line 1173 "src/parser.tr"
                    arm_kind = 3LL;
                } else if (_tr_str_eqv((arm_nm), (_tr_str_lit_len("timeout", 7LL)))) {
#line 1176 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 1177 "src/parser.tr"
                    if (({ __auto_type _ord_t157 = (Parser_peek(self)); __auto_type _wr = ((_ord_t157.tag == Token_make_LParen().tag)); _wr; })) {
#line 1177 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    }
#line 1178 "src/parser.tr"
                    timeout_e = Parser_parse_expr(self);
#line 1179 "src/parser.tr"
                    if (({ __auto_type _ord_t158 = (Parser_peek(self)); __auto_type _wr = ((_ord_t158.tag == Token_make_RParen().tag)); _wr; })) {
#line 1179 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    }
#line 1180 "src/parser.tr"
                    if (({ __auto_type _ord_t159 = (Parser_peek(self)); __auto_type _wr = ((_ord_t159.tag == Token_make_Colon().tag)); _wr; })) {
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
                    __auto_type _t160 = Parser_peek(self);
                    if (_t160.tag == Token_Eq) {
#line 1190 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
#line 1191 "src/parser.tr"
                        chan_e = Parser_parse_expr(self);
#line 1192 "src/parser.tr"
                        if (({ __auto_type _ord_t161 = (Parser_peek(self)); __auto_type _wr = ((_ord_t161.tag == Token_make_Colon().tag)); _wr; })) {
#line 1192 "src/parser.tr"
                            self->pos = (self->pos + 1LL);
                        }
#line 1193 "src/parser.tr"
                        TrStr _strtmp_t162 = _tr_str_retain(arm_nm);
                        _tr_str_release(var_nm);
                        var_nm = _strtmp_t162;
#line 1194 "src/parser.tr"
                        arm_kind = 0LL;
                    } else if (1) {
                        __auto_type _ = _t160;
#line 1197 "src/parser.tr"
                        self->pos = saved;
#line 1198 "src/parser.tr"
                        chan_e = Parser_parse_expr(self);
#line 1199 "src/parser.tr"
                        if (({ __auto_type _ord_t163 = (Parser_peek(self)); __auto_type _wr = ((_ord_t163.tag == Token_make_Colon().tag)); _wr; })) {
#line 1199 "src/parser.tr"
                            self->pos = (self->pos + 1LL);
                        }
#line 1200 "src/parser.tr"
                        arm_kind = 1LL;
                    }
                }
            } else if (1) {
                __auto_type _ = _t155;
#line 1203 "src/parser.tr"
                chan_e = Parser_parse_expr(self);
#line 1204 "src/parser.tr"
                if (({ __auto_type _ord_t164 = (Parser_peek(self)); __auto_type _wr = ((_ord_t164.tag == Token_make_Colon().tag)); _wr; })) {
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
        } else if ((_t154.tag == Token_Dedent || _t154.tag == Token_Eof)) {
#line 1219 "src/parser.tr"
            going = false;
        } else if (_t154.tag == Token_Newline) {
#line 1221 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t154;
#line 1223 "src/parser.tr"
            going = false;
        }
    }
#line 1224 "src/parser.tr"
    if (({ __auto_type _ord_t165 = (Parser_peek(self)); __auto_type _wr = ((_ord_t165.tag == Token_make_Dedent().tag)); _wr; })) {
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
    __auto_type _t166 = Parser_peek(self);
    if (_t166.tag == Token_Colon) {
#line 1231 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t166;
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
    if (({ __auto_type _ord_t167 = (Parser_peek(self)); __auto_type _wr = ((_ord_t167.tag == Token_make_LParen().tag)); _wr; })) {
#line 1242 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1243 "src/parser.tr"
        List_TrStr* pnames = (void*)List_TrStr_new();
#line 1244 "src/parser.tr"
        ({ TrStr _at_t168 = (Parser_consume_ident(self)); List_TrStr_append(pnames, _at_t168); _tr_str_release(_at_t168); });
#line 1245 "src/parser.tr"
        while (({ __auto_type _ord_t169 = (Parser_peek(self)); __auto_type _wr = ((_ord_t169.tag == Token_make_Comma().tag)); _wr; })) {
#line 1246 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1247 "src/parser.tr"
            if (({ __auto_type _ord_t170 = (Parser_peek(self)); __auto_type _wr = ((_ord_t170.tag == Token_make_RParen().tag)); _wr; })) {
#line 1247 "src/parser.tr"
                break;
            }
#line 1248 "src/parser.tr"
            ({ TrStr _at_t171 = (Parser_consume_ident(self)); List_TrStr_append(pnames, _at_t171); _tr_str_release(_at_t171); });
        }
#line 1249 "src/parser.tr"
        if (({ __auto_type _ord_t172 = (Parser_peek(self)); __auto_type _wr = ((_ord_t172.tag == Token_make_RParen().tag)); _wr; })) {
#line 1249 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1250 "src/parser.tr"
        if (({ __auto_type _ord_t173 = (Parser_peek(self)); __auto_type _wr = ((_ord_t173.tag == Token_make_Eq().tag)); _wr; })) {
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
    if (({ __auto_type _ord_t174 = (Parser_peek(self)); __auto_type _wr = ((_ord_t174.tag == Token_make_Comma().tag)); _wr; })) {
#line 1257 "src/parser.tr"
        List_TrStr* names = (void*)List_TrStr_new();
#line 1258 "src/parser.tr"
        List_TrStr_append(names, name);
#line 1259 "src/parser.tr"
        while (({ __auto_type _ord_t175 = (Parser_peek(self)); __auto_type _wr = ((_ord_t175.tag == Token_make_Comma().tag)); _wr; })) {
#line 1260 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1261 "src/parser.tr"
            ({ TrStr _at_t176 = (Parser_consume_ident(self)); List_TrStr_append(names, _at_t176); _tr_str_release(_at_t176); });
        }
#line 1262 "src/parser.tr"
        __auto_type _t177 = Parser_peek(self);
        if (_t177.tag == Token_Eq) {
#line 1264 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t177;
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
    __auto_type _t178 = Parser_peek(self);
    if (_t178.tag == Token_Colon) {
#line 1273 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1274 "src/parser.tr"
        __auto_type ty = Parser_parse_type(self);
#line 1275 "src/parser.tr"
        ty_ptr = box_asttype(ty);
    } else if (1) {
        __auto_type _ = _t178;
#line 1277 "src/parser.tr"
        /* pass */
    }
#line 1278 "src/parser.tr"
    Expr* val_ptr = (Expr*)(0LL);
#line 1279 "src/parser.tr"
    __auto_type _t179 = Parser_peek(self);
    if (_t179.tag == Token_Eq) {
#line 1281 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1282 "src/parser.tr"
        val_ptr = Parser_parse_expr(self);
    } else if (1) {
        __auto_type _ = _t179;
#line 1284 "src/parser.tr"
        /* pass */
    }
#line 1285 "src/parser.tr"
    if (((((unsigned long long)(ty_ptr)) == ((unsigned long long)(0LL))) && (((unsigned long long)(val_ptr)) == ((unsigned long long)(0LL))))) {
#line 1286 "src/parser.tr"
        ({ TrStr _at_t180 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("variable '", 10LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' has neither a type nor an initial value", 41LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t181 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("write 'mut ", 11LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": Type' or 'mut ", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" = value'.", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_prev(self, _at_t180, _at_t181); _tr_str_release(_at_t180); _tr_str_release(_at_t181); });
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
    __auto_type _t182 = Parser_peek(self);
    if (_t182.tag == Token_Colon) {
#line 1296 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1297 "src/parser.tr"
        __auto_type ty = Parser_parse_type(self);
#line 1298 "src/parser.tr"
        ty_ptr = box_asttype(ty);
    } else if (1) {
        __auto_type _ = _t182;
#line 1300 "src/parser.tr"
        /* pass */
    }
#line 1301 "src/parser.tr"
    Expr* val_ptr = (Expr*)(0LL);
#line 1302 "src/parser.tr"
    __auto_type _t183 = Parser_peek(self);
    if (_t183.tag == Token_Eq) {
#line 1304 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1305 "src/parser.tr"
        val_ptr = Parser_parse_expr(self);
    } else if (1) {
        __auto_type _ = _t183;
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
    __auto_type _t184 = Parser_peek(self);
    if (_t184.tag == Token_Colon) {
#line 1317 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1318 "src/parser.tr"
        __auto_type ty = Parser_parse_type(self);
#line 1319 "src/parser.tr"
        ty_ptr = box_asttype(ty);
    } else if (1) {
        __auto_type _ = _t184;
#line 1321 "src/parser.tr"
        /* pass */
    }
#line 1322 "src/parser.tr"
    Expr* val_ptr = (Expr*)(0LL);
#line 1323 "src/parser.tr"
    __auto_type _t185 = Parser_peek(self);
    if (_t185.tag == Token_Eq) {
#line 1325 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1326 "src/parser.tr"
        val_ptr = Parser_parse_expr(self);
    } else if (1) {
        __auto_type _ = _t185;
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
    __auto_type _t186 = Parser_peek(self);
    if (_t186.tag == Token_Colon) {
#line 1339 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t186;
#line 1341 "src/parser.tr"
        ({ TrStr _at_t187 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("expected ':' after the condition of '", 37LL)), (kw))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t188 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("write '", 7LL)), (kw))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" condition:' followed by an indented block.", 43LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_at(self, _cc_ln, 0LL, _at_t187, _at_t188); _tr_str_release(_at_t187); _tr_str_release(_at_t188); });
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
        __auto_type _t189 = Parser_peek(self);
        if (_t189.tag == Token_KwElif) {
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
        } else if (_t189.tag == Token_KwElse) {
#line 1366 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1367 "src/parser.tr"
            Parser_skip_newlines(self);
#line 1368 "src/parser.tr"
            __auto_type _t190 = Parser_peek(self);
            if (_t190.tag == Token_Colon) {
#line 1370 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t190;
#line 1372 "src/parser.tr"
                /* pass */
            }
#line 1373 "src/parser.tr"
            else_b = Parser_parse_block(self);
        } else if (1) {
            __auto_type _ = _t189;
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
    if (({ __auto_type _ord_t191 = (Parser_peek(self)); __auto_type _wr = ((_ord_t191.tag == Token_make_Colon().tag)); _wr; })) {
#line 1389 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 1390 "src/parser.tr"
    Block* body = Parser_parse_block(self);
#line 1391 "src/parser.tr"
    Stmt* _trret33 = ({ __auto_type _ord_t192 = (box_expr(Expr_ctor_ELitBool(true))); __auto_type _ord_t193 = ((void*)List_ptr_new()); __auto_type _wr = (box_stmt(Stmt_ctor_SWhile(_ord_t192, body, _ord_t193))); _wr; });
    return _trret33;
}

__attribute__((hot)) Stmt* Parser_parse_for_stmt(Parser* self) {
#line 1394 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 1397 "src/parser.tr"
    bool for_is_ref = false;
#line 1398 "src/parser.tr"
    if (({ __auto_type _ord_t194 = (Parser_peek(self)); __auto_type _wr = ((_ord_t194.tag == Token_make_KwMut().tag)); _wr; })) {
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
        __auto_type _t195 = Parser_peek(self);
        if (_t195.tag == Token_KwIn) {
            /* pass */
        } else if (_t195.tag == Token_Comma) {
            /* pass */
        } else if (1) {
            __auto_type _ = _t195;
#line 1408 "src/parser.tr"
            for_is_ref = true;
#line 1409 "src/parser.tr"
            TrStr _strtmp_t196 = Parser_consume_ident(self);
            _tr_str_release(var);
            var = _strtmp_t196;
        }
    }
#line 1411 "src/parser.tr"
    if (({ __auto_type _ord_t197 = (Parser_peek(self)); __auto_type _wr = ((_ord_t197.tag == Token_make_Comma().tag)); _wr; })) {
#line 1412 "src/parser.tr"
        List_TrStr* unpack_vars = (void*)List_TrStr_new();
#line 1413 "src/parser.tr"
        List_TrStr_append(unpack_vars, var);
#line 1414 "src/parser.tr"
        while (({ __auto_type _ord_t198 = (Parser_peek(self)); __auto_type _wr = ((_ord_t198.tag == Token_make_Comma().tag)); _wr; })) {
#line 1415 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1416 "src/parser.tr"
            ({ TrStr _at_t199 = (Parser_consume_ident(self)); List_TrStr_append(unpack_vars, _at_t199); _tr_str_release(_at_t199); });
        }
#line 1417 "src/parser.tr"
        if (({ __auto_type _ord_t200 = (Parser_peek(self)); __auto_type _wr = ((_ord_t200.tag == Token_make_KwIn().tag)); _wr; })) {
#line 1417 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1418 "src/parser.tr"
        Expr* fu_iter = Parser_parse_expr(self);
#line 1419 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1420 "src/parser.tr"
        if (({ __auto_type _ord_t201 = (Parser_peek(self)); __auto_type _wr = ((_ord_t201.tag == Token_make_Colon().tag)); _wr; })) {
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
    __auto_type _t202 = Parser_peek(self);
    if (_t202.tag == Token_KwIn) {
#line 1425 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t202;
#line 1427 "src/parser.tr"
        /* pass */
    }
#line 1428 "src/parser.tr"
    __auto_type iter_e = Parser_parse_expr(self);
#line 1429 "src/parser.tr"
    Parser_skip_newlines(self);
#line 1430 "src/parser.tr"
    __auto_type _t203 = Parser_peek(self);
    if (_t203.tag == Token_Colon) {
#line 1432 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t203;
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
    __auto_type _t204 = Parser_peek(self);
    if (_t204.tag == Token_Colon) {
#line 1444 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t204;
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
    __auto_type _t205 = Parser_peek(self);
    if (_t205.tag == Token_Indent) {
#line 1456 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t205;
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
        __auto_type _t206 = Parser_peek(self);
        if ((_t206.tag == Token_Dedent || _t206.tag == Token_Eof || _t206.tag == Token_RParen || _t206.tag == Token_RBracket || _t206.tag == Token_RBrace)) {
#line 1468 "src/parser.tr"
            going = false;
        } else if (1) {
            __auto_type _ = _t206;
#line 1470 "src/parser.tr"
            /* pass */
        }
#line 1471 "src/parser.tr"
        if (going) {
#line 1472 "src/parser.tr"
            Pattern pat = Parser_parse_pattern(self);
#line 1473 "src/parser.tr"
            if (({ __auto_type _ord_t207 = (Parser_peek(self)); __auto_type _wr = ((_ord_t207.tag == Token_make_Pipe().tag)); _wr; })) {
#line 1474 "src/parser.tr"
                List_Pattern* or_pats = (void*)List_Pattern_new();
#line 1475 "src/parser.tr"
                List_Pattern_append(or_pats, pat);
#line 1476 "src/parser.tr"
                while (({ __auto_type _ord_t208 = (Parser_peek(self)); __auto_type _wr = ((_ord_t208.tag == Token_make_Pipe().tag)); _wr; })) {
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
            if (({ __auto_type _ord_t209 = (Parser_peek(self)); __auto_type _wr = ((_ord_t209.tag == Token_make_KwIf().tag)); _wr; })) {
#line 1483 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1484 "src/parser.tr"
                guard_expr = Parser_parse_expr(self);
            }
#line 1485 "src/parser.tr"
            __auto_type _t210 = Parser_peek(self);
            if (_t210.tag == Token_Colon) {
#line 1487 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t210;
#line 1489 "src/parser.tr"
                /* pass */
            }
#line 1490 "src/parser.tr"
            Block* arm_block = Block_init();
#line 1491 "src/parser.tr"
            bool is_block_arm = false;
#line 1492 "src/parser.tr"
            __auto_type _t211 = Parser_peek(self);
            if ((_t211.tag == Token_Newline || _t211.tag == Token_Indent)) {
#line 1494 "src/parser.tr"
                arm_block = Parser_parse_block(self);
#line 1495 "src/parser.tr"
                is_block_arm = true;
            } else if (1) {
                __auto_type _ = _t211;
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
    __auto_type _t212 = Parser_peek(self);
    if (_t212.tag == Token_Dedent) {
#line 1509 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t212;
#line 1511 "src/parser.tr"
        /* pass */
    }
#line 1512 "src/parser.tr"
    return arms;
}

__attribute__((hot)) Pattern Parser_parse_pattern(Parser* self) {
#line 1515 "src/parser.tr"
    __auto_type _t213 = Parser_peek(self);
    if (_t213.tag == Token_KwCase) {
#line 1517 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t213;
#line 1519 "src/parser.tr"
        /* pass */
    }
#line 1520 "src/parser.tr"
    __auto_type _t214 = Parser_peek(self);
    if (_t214.tag == Token_Ident) {
        __auto_type type_name = _t214.data.Ident.name;
#line 1522 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1523 "src/parser.tr"
        __auto_type _t215 = Parser_peek(self);
        if (_t215.tag == Token_Dot) {
#line 1525 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1526 "src/parser.tr"
            TrStr variant = Parser_consume_ident(self);
#line 1527 "src/parser.tr"
            __auto_type _t216 = Parser_peek(self);
            if (_t216.tag == Token_LParen) {
#line 1529 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1530 "src/parser.tr"
                List_TrStr* fields = (void*)List_TrStr_new();
#line 1531 "src/parser.tr"
                List_Pattern* subs = (void*)List_Pattern_new();
#line 1532 "src/parser.tr"
                bool nested = false;
#line 1533 "src/parser.tr"
                while ((({ __auto_type _ord_t217 = (Parser_peek(self)); __auto_type _wr = ((_ord_t217.tag != Token_make_RParen().tag)); _wr; }) && ({ __auto_type _ord_t218 = (Parser_peek(self)); __auto_type _wr = ((_ord_t218.tag != Token_make_Eof().tag)); _wr; }))) {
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
                        __auto_type _t219 = sp;
                        if (_t219.tag == Pattern_PBind) {
                            __auto_type fname = _t219.data.PBind.name;
                            List_TrStr_append(fields, fname);
                        } else if (1) {
                            __auto_type _ = _t219;
#line 1542 "src/parser.tr"
                            nested = true;
#line 1543 "src/parser.tr"
                            List_TrStr_append(fields, _tr_str_lit_len("_", 1LL));
                        }
#line 1544 "src/parser.tr"
                        List_Pattern_append(subs, sp);
                    }
#line 1545 "src/parser.tr"
                    if (({ __auto_type _ord_t220 = (Parser_peek(self)); __auto_type _wr = ((_ord_t220.tag == Token_make_Comma().tag)); _wr; })) {
#line 1546 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    }
                }
#line 1547 "src/parser.tr"
                if (({ __auto_type _ord_t221 = (Parser_peek(self)); __auto_type _wr = ((_ord_t221.tag == Token_make_RParen().tag)); _wr; })) {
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
                    return ({ TrStr _at_t222 = (List_TrStr_get(fields, 0LL)); __auto_type _wr = (Pattern_ctor_PVariantBind(type_name, variant, _at_t222)); _tr_str_release(_at_t222); _wr; });
                }
#line 1553 "src/parser.tr"
                return Pattern_ctor_PVariantBindMany(type_name, variant, fields);
            } else if (1) {
                __auto_type _ = _t216;
#line 1555 "src/parser.tr"
                /* pass */
            }
#line 1556 "src/parser.tr"
            return Pattern_ctor_PVariant(type_name, variant);
        } else if (1) {
            __auto_type _ = _t215;
#line 1558 "src/parser.tr"
            /* pass */
        }
#line 1559 "src/parser.tr"
        return Pattern_ctor_PBind(type_name);
    } else if (_t214.tag == Token_IntLit) {
        __auto_type v = _t214.data.IntLit.val;
#line 1561 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1562 "src/parser.tr"
        return Pattern_ctor_PLitInt(v);
    } else if (_t214.tag == Token_KwTrue) {
#line 1564 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1565 "src/parser.tr"
        return Pattern_ctor_PLitBool(true);
    } else if (_t214.tag == Token_KwFalse) {
#line 1567 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1568 "src/parser.tr"
        return Pattern_ctor_PLitBool(false);
    } else if (_t214.tag == Token_StrLit) {
        __auto_type s = _t214.data.StrLit.val;
__auto_type blen = _t214.data.StrLit.blen;
#line 1570 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1571 "src/parser.tr"
        return Pattern_ctor_PLitStr(s, blen);
    } else if (1) {
        __auto_type _ = _t214;
#line 1573 "src/parser.tr"
        /* pass */
    }
#line 1574 "src/parser.tr"
    return Pattern_make_PWild();
}

__attribute__((hot)) Pattern Parser_parse_sub_pattern(Parser* self) {
#line 1580 "src/parser.tr"
    __auto_type _t223 = Parser_peek(self);
    if (_t223.tag == Token_Ident) {
        __auto_type _ = _t223.data.Ident.name;
#line 1582 "src/parser.tr"
        if ((((self->pos + 1LL) < self->tokens->len) && ({ __auto_type _ord_t224 = (List_Token_get(self->tokens, (self->pos + 1LL))); __auto_type _wr = ((_ord_t224.tag == Token_make_Dot().tag)); _wr; }))) {
#line 1583 "src/parser.tr"
            return Parser_parse_pattern(self);
        }
#line 1584 "src/parser.tr"
        TrStr nm = Parser_consume_ident(self);
#line 1585 "src/parser.tr"
        return Pattern_ctor_PBind(nm);
    } else if (_t223.tag == Token_Minus) {
#line 1587 "src/parser.tr"
        if (((self->pos + 1LL) < self->tokens->len)) {
#line 1588 "src/parser.tr"
            __auto_type _t225 = List_Token_get(self->tokens, (self->pos + 1LL));
            if (_t225.tag == Token_IntLit) {
                __auto_type nv = _t225.data.IntLit.val;
#line 1590 "src/parser.tr"
                self->pos = (self->pos + 2LL);
#line 1591 "src/parser.tr"
                return Pattern_ctor_PLitInt((0LL - nv));
            } else if (1) {
                __auto_type _ = _t225;
                /* pass */
            }
        }
#line 1593 "src/parser.tr"
        return Pattern_make_PWild();
    } else if (_t223.tag == Token_IntLit) {
        __auto_type _ = _t223.data.IntLit.val;
        return Parser_parse_pattern(self);
    } else if (_t223.tag == Token_StrLit) {
        return Parser_parse_pattern(self);
    } else if (_t223.tag == Token_KwTrue) {
        return Parser_parse_pattern(self);
    } else if (_t223.tag == Token_KwFalse) {
        return Parser_parse_pattern(self);
    } else if (1) {
        __auto_type _ = _t223;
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
    __auto_type _t226 = (*e);
    if (_t226.tag == Expr_EIdent) {
        __auto_type _ = _t226.data.EIdent.name;
        return true;
    } else if (_t226.tag == Expr_ELitInt) {
        __auto_type _ = _t226.data.ELitInt.val;
        return true;
    } else if (_t226.tag == Expr_ELitStr) {
        return true;
    } else if (_t226.tag == Expr_ELitBool) {
        __auto_type _ = _t226.data.ELitBool.val;
        return true;
    } else if (_t226.tag == Expr_EPropAccess) {
        __auto_type o = _t226.data.EPropAccess.obj;
        return Parser__ast_simple(self, o);
    } else if (_t226.tag == Expr_EIndex) {
        __auto_type o = _t226.data.EIndex.obj;
__auto_type i = _t226.data.EIndex._tr_v_index;
        return (Parser__ast_simple(self, o) && Parser__ast_simple(self, i));
    } else if (_t226.tag == Expr_EBinOp) {
        __auto_type a = _t226.data.EBinOp.left;
__auto_type b = _t226.data.EBinOp.right;
        return (Parser__ast_simple(self, a) && Parser__ast_simple(self, b));
    } else if (_t226.tag == Expr_EUnaryOp) {
        __auto_type a = _t226.data.EUnaryOp.expr;
        return Parser__ast_simple(self, a);
    } else if (1) {
        __auto_type _ = _t226;
        return false;
    }
}

__attribute__((hot)) Stmt* Parser_mk_aug(Parser* self, Expr* lhs, TrStr op, Expr* rhs) {
#line 1622 "src/parser.tr"
    Stmt* plain = box_stmt(Stmt_ctor_SAssign(lhs, box_expr(Expr_ctor_EBinOp(op, lhs, rhs))));
#line 1623 "src/parser.tr"
    List_ptr* stmts = (void*)List_ptr_new();
#line 1624 "src/parser.tr"
    __auto_type _t227 = (*lhs);
    if (_t227.tag == Expr_EIndex) {
        __auto_type o = _t227.data.EIndex.obj;
__auto_type i = _t227.data.EIndex._tr_v_index;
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
            ({ __auto_type _ord_t228 = (Ownership_make_Own()); __auto_type _ord_t229 = ((AstType**)(0LL)); List_ptr_append(stmts, box_stmt(Stmt_ctor_SLet(on, _ord_t228, true, false, false, _ord_t229, o))); });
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
            ({ __auto_type _ord_t230 = (Ownership_make_Own()); __auto_type _ord_t231 = ((AstType**)(0LL)); List_ptr_append(stmts, box_stmt(Stmt_ctor_SLet(inm, _ord_t230, true, false, false, _ord_t231, i))); });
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
    } else if (_t227.tag == Expr_EPropAccess) {
        __auto_type o = _t227.data.EPropAccess.obj;
__auto_type f = _t227.data.EPropAccess.prop;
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
        ({ __auto_type _ord_t232 = (Ownership_make_Own()); __auto_type _ord_t233 = ((AstType**)(0LL)); List_ptr_append(stmts, box_stmt(Stmt_ctor_SLet(pn, _ord_t232, true, false, false, _ord_t233, o))); });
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
        __auto_type _ = _t227;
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
        ({ __auto_type _ord_t234 = (((Stmt*)List_ptr_get(stmts, si))); List_ptr_append(blk->stmts, _ord_t234); });
#line 1656 "src/parser.tr"
        si = (si + 1LL);
    }
#line 1657 "src/parser.tr"
    Stmt* _trret37 = ({ __auto_type _ord_t235 = (box_expr(Expr_ctor_ELitBool(true))); __auto_type _ord_t236 = ((void*)List_ptr_new()); __auto_type _ord_t237 = (Block_init()); __auto_type _wr = (box_stmt(Stmt_ctor_SIf(_ord_t235, blk, _ord_t236, _ord_t237))); _wr; });
    List_ptr_free(stmts);
    return _trret37;
}

__attribute__((hot)) List_ptr* Parser_parse_comp_generators(Parser* self) {
#line 1661 "src/parser.tr"
    List_ptr* generators = (void*)List_ptr_new();
#line 1662 "src/parser.tr"
    while (({ __auto_type _ord_t238 = (Parser_peek(self)); __auto_type _wr = ((_ord_t238.tag == Token_make_KwFor().tag)); _wr; })) {
#line 1663 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1664 "src/parser.tr"
        TrStr target = Parser_consume_ident(self);
#line 1665 "src/parser.tr"
        __auto_type _t239 = Parser_peek(self);
        if (_t239.tag == Token_KwIn) {
#line 1667 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t239;
#line 1669 "src/parser.tr"
            /* pass */
        }
#line 1670 "src/parser.tr"
        Expr* iter = Parser_parse_or_expr(self);
#line 1671 "src/parser.tr"
        List_ptr* ifs = (void*)List_ptr_new();
#line 1672 "src/parser.tr"
        while (({ __auto_type _ord_t240 = (Parser_peek(self)); __auto_type _wr = ((_ord_t240.tag == Token_make_KwIf().tag)); _wr; })) {
#line 1673 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1674 "src/parser.tr"
            List_ptr_append(ifs, Parser_parse_or_expr(self));
        }
#line 1675 "src/parser.tr"
        Comprehension* c = Comprehension_init(target, iter);
#line 1676 "src/parser.tr"
        c->ifs = ifs;
#line 1677 "src/parser.tr"
        /* unsafe block */
#line 1678 "src/parser.tr"
        Comprehension** c_ptr = ((Comprehension**)_tr_c_calloc((size_t)(1LL), sizeof(Comprehension*)));
#line 1679 "src/parser.tr"
        (*c_ptr = c);
#line 1680 "src/parser.tr"
        List_ptr_append(generators, c_ptr);
        _tr_str_release(target);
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
        empty = ({ __auto_type _ord_t241 = ((void*)List_ptr_new()); __auto_type _ord_t242 = ((void*)List_ptr_new()); __auto_type _wr = (box_expr(Expr_ctor_EDict(_ord_t241, _ord_t242))); _wr; });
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
            ({ __auto_type _ord_t243 = (((Expr*)List_ptr_get(g->ifs, ci))); __auto_type _ord_t244 = ((void*)List_ptr_new()); __auto_type _ord_t245 = (Block_init()); Block_push(outer, box_stmt(Stmt_ctor_SIf(_ord_t243, guarded, _ord_t244, _ord_t245))); });
#line 1707 "src/parser.tr"
            guarded = outer;
#line 1708 "src/parser.tr"
            ci = (ci - 1LL);
        }
#line 1709 "src/parser.tr"
        cur = ({ __auto_type _ord_t246 = (g->target); __auto_type _ord_t247 = (g->iter); __auto_type _ord_t248 = ((void*)List_ptr_new()); __auto_type _wr = (box_stmt(Stmt_ctor_SFor(_ord_t246, _ord_t247, guarded, _ord_t248, false))); _wr; });
#line 1710 "src/parser.tr"
        body_stmt = cur;
#line 1711 "src/parser.tr"
        gi = (gi - 1LL);
    }
#line 1712 "src/parser.tr"
    Block* blk = Block_init();
#line 1713 "src/parser.tr"
    ({ __auto_type _ord_t249 = (Ownership_make_Own()); __auto_type _ord_t250 = ((AstType**)(0LL)); Block_push(blk, box_stmt(Stmt_ctor_SLet(tmp, _ord_t249, true, false, false, _ord_t250, empty))); });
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
    if (({ __auto_type _ord_t251 = (Parser_peek(self)); __auto_type _wr = ((_ord_t251.tag == Token_make_Comma().tag)); _wr; })) {
#line 1722 "src/parser.tr"
        __auto_type _t252 = (*lhs);
        if (_t252.tag == Expr_EIdent) {
            __auto_type mn0 = _t252.data.EIdent.name;
#line 1724 "src/parser.tr"
            List_TrStr* mnames = (void*)List_TrStr_new();
#line 1725 "src/parser.tr"
            List_TrStr_append(mnames, mn0);
#line 1726 "src/parser.tr"
            while (({ __auto_type _ord_t253 = (Parser_peek(self)); __auto_type _wr = ((_ord_t253.tag == Token_make_Comma().tag)); _wr; })) {
#line 1727 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1728 "src/parser.tr"
                ({ TrStr _at_t254 = (Parser_consume_ident(self)); List_TrStr_append(mnames, _at_t254); _tr_str_release(_at_t254); });
            }
#line 1729 "src/parser.tr"
            if (({ __auto_type _ord_t255 = (Parser_peek(self)); __auto_type _wr = ((_ord_t255.tag == Token_make_Eq().tag)); _wr; })) {
#line 1730 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1731 "src/parser.tr"
                Expr* mrhs = Parser_parse_expr(self);
#line 1732 "src/parser.tr"
                if (({ __auto_type _ord_t256 = (Parser_peek(self)); __auto_type _wr = ((_ord_t256.tag == Token_make_Comma().tag)); _wr; })) {
#line 1733 "src/parser.tr"
                    List_ptr* mitems = (void*)List_ptr_new();
#line 1734 "src/parser.tr"
                    List_ptr_append(mitems, mrhs);
#line 1735 "src/parser.tr"
                    while (({ __auto_type _ord_t257 = (Parser_peek(self)); __auto_type _wr = ((_ord_t257.tag == Token_make_Comma().tag)); _wr; })) {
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
            __auto_type _ = _t252;
            /* pass */
        }
    }
#line 1742 "src/parser.tr"
    __auto_type _t258 = Parser_peek(self);
    if (_t258.tag == Token_Colon) {
#line 1745 "src/parser.tr"
        __auto_type _t259 = (*lhs);
        if (_t259.tag == Expr_EIdent) {
            __auto_type name = _t259.data.EIdent.name;
#line 1747 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1748 "src/parser.tr"
            AstType* ty = Parser_parse_type(self);
#line 1749 "src/parser.tr"
            Expr* val = (Expr*)(0LL);
#line 1750 "src/parser.tr"
            if (({ __auto_type _ord_t260 = (Parser_peek(self)); __auto_type _wr = ((_ord_t260.tag == Token_make_Eq().tag)); _wr; })) {
#line 1751 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 1752 "src/parser.tr"
                val = Parser_parse_expr(self);
            }
#line 1753 "src/parser.tr"
            Parser_expect_newline(self);
#line 1754 "src/parser.tr"
            Stmt* _trret40 = ({ __auto_type _ord_t261 = (Ownership_make_Own()); __auto_type _ord_t262 = (box_asttype(ty)); __auto_type _wr = (box_stmt(Stmt_ctor_SLet(name, _ord_t261, false, false, false, _ord_t262, val))); _wr; });
            return _trret40;
        } else if (1) {
            __auto_type _ = _t259;
            /* pass */
        }
    } else if (_t258.tag == Token_Eq) {
#line 1757 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1758 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1759 "src/parser.tr"
        Parser_expect_newline(self);
#line 1760 "src/parser.tr"
        return box_stmt(Stmt_ctor_SAssign(lhs, rhs));
    } else if (_t258.tag == Token_PlusEq) {
#line 1762 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1763 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1764 "src/parser.tr"
        Parser_expect_newline(self);
#line 1765 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("+", 1LL), rhs);
    } else if (_t258.tag == Token_MinusEq) {
#line 1767 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1768 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1769 "src/parser.tr"
        Parser_expect_newline(self);
#line 1770 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("-", 1LL), rhs);
    } else if (_t258.tag == Token_StarEq) {
#line 1772 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1773 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1774 "src/parser.tr"
        Parser_expect_newline(self);
#line 1775 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("*", 1LL), rhs);
    } else if (_t258.tag == Token_SlashEq) {
#line 1777 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1778 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1779 "src/parser.tr"
        Parser_expect_newline(self);
#line 1780 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("/", 1LL), rhs);
    } else if (_t258.tag == Token_PercentEq) {
#line 1782 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1783 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1784 "src/parser.tr"
        Parser_expect_newline(self);
#line 1785 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("%", 1LL), rhs);
    } else if (_t258.tag == Token_FloorDivEq) {
#line 1787 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1788 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1789 "src/parser.tr"
        Parser_expect_newline(self);
#line 1790 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("//", 2LL), rhs);
    } else if (_t258.tag == Token_StarStarEq) {
#line 1792 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1793 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1794 "src/parser.tr"
        Parser_expect_newline(self);
#line 1795 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("**", 2LL), rhs);
    } else if (_t258.tag == Token_AmpEq) {
#line 1797 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1798 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1799 "src/parser.tr"
        Parser_expect_newline(self);
#line 1800 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("&", 1LL), rhs);
    } else if (_t258.tag == Token_PipeEq) {
#line 1802 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1803 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1804 "src/parser.tr"
        Parser_expect_newline(self);
#line 1805 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("|", 1LL), rhs);
    } else if (_t258.tag == Token_CaretEq) {
#line 1807 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1808 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1809 "src/parser.tr"
        Parser_expect_newline(self);
#line 1810 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("^", 1LL), rhs);
    } else if (_t258.tag == Token_LtLtEq) {
#line 1812 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1813 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1814 "src/parser.tr"
        Parser_expect_newline(self);
#line 1815 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len("<<", 2LL), rhs);
    } else if (_t258.tag == Token_GtGtEq) {
#line 1817 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1818 "src/parser.tr"
        Expr* rhs = Parser_parse_expr(self);
#line 1819 "src/parser.tr"
        Parser_expect_newline(self);
#line 1820 "src/parser.tr"
        return Parser_mk_aug(self, lhs, _tr_str_lit_len(">>", 2LL), rhs);
    } else if (1) {
        __auto_type _ = _t258;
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
    if (({ __auto_type _ord_t263 = (Parser_peek(self)); __auto_type _wr = ((_ord_t263.tag == Token_make_KwDo().tag)); _wr; })) {
#line 1831 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1832 "src/parser.tr"
        if (({ __auto_type _ord_t264 = (Parser_peek(self)); __auto_type _wr = ((_ord_t264.tag == Token_make_Colon().tag)); _wr; })) {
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
    if (({ __auto_type _ord_t265 = (Parser_peek(self)); __auto_type _wr = ((_ord_t265.tag == Token_make_KwIf().tag)); _wr; })) {
#line 1842 "src/parser.tr"
        return Parser_parse_if_expr(self);
    }
#line 1846 "src/parser.tr"
    if (({ __auto_type _ord_t266 = (Parser_peek(self)); __auto_type _wr = ((_ord_t266.tag == Token_make_KwMatch().tag)); _wr; })) {
#line 1847 "src/parser.tr"
        return Parser_parse_match_expr(self);
    }
#line 1851 "src/parser.tr"
    if (({ __auto_type _ord_t267 = (Parser_peek(self)); __auto_type _wr = ((_ord_t267.tag == Token_make_KwLoop().tag)); _wr; })) {
#line 1852 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1853 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1854 "src/parser.tr"
        if (({ __auto_type _ord_t268 = (Parser_peek(self)); __auto_type _wr = ((_ord_t268.tag == Token_make_Colon().tag)); _wr; })) {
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
    if (({ __auto_type _ord_t269 = (Parser_peek(self)); __auto_type _wr = ((_ord_t269.tag == Token_make_KwWhile().tag)); _wr; })) {
#line 1858 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1859 "src/parser.tr"
        Expr* we_cond = Parser_parse_expr(self);
#line 1860 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1861 "src/parser.tr"
        if (({ __auto_type _ord_t270 = (Parser_peek(self)); __auto_type _wr = ((_ord_t270.tag == Token_make_Colon().tag)); _wr; })) {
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
        if (({ __auto_type _ord_t271 = (Parser_peek(self)); __auto_type _wr = ((_ord_t271.tag == Token_make_KwElse().tag)); _wr; })) {
#line 1866 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 1867 "src/parser.tr"
            Parser_skip_newlines(self);
#line 1868 "src/parser.tr"
            if (({ __auto_type _ord_t272 = (Parser_peek(self)); __auto_type _wr = ((_ord_t272.tag == Token_make_Colon().tag)); _wr; })) {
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
    if (({ __auto_type _ord_t273 = (Parser_peek(self)); __auto_type _wr = ((_ord_t273.tag == Token_make_Colon().tag)); _wr; })) {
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
    if (({ __auto_type _ord_t274 = (Parser_peek(self)); __auto_type _wr = ((_ord_t274.tag == Token_make_Colon().tag)); _wr; })) {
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
    __auto_type _t275 = Parser_peek(self);
    if (_t275.tag == Token_KwElif) {
#line 1897 "src/parser.tr"
        else_e = Parser_parse_if_expr(self);
    } else if (_t275.tag == Token_KwElse) {
#line 1899 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1900 "src/parser.tr"
        Parser_skip_newlines(self);
#line 1901 "src/parser.tr"
        if (({ __auto_type _ord_t276 = (Parser_peek(self)); __auto_type _wr = ((_ord_t276.tag == Token_make_Colon().tag)); _wr; })) {
#line 1901 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
#line 1902 "src/parser.tr"
        Block* else_b = Parser_parse_block(self);
#line 1903 "src/parser.tr"
        else_e = box_expr(Expr_ctor_EDo(else_b));
    } else if (1) {
        __auto_type _ = _t275;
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
    if (({ __auto_type _ord_t277 = (Parser_peek(self)); __auto_type _wr = ((_ord_t277.tag == Token_make_Newline().tag)); _wr; })) {
#line 1910 "src/parser.tr"
        return left;
    }
#line 1913 "src/parser.tr"
    __auto_type _t278 = (*left);
    if (_t278.tag == Expr_EClosure) {
#line 1915 "src/parser.tr"
        return left;
    } else if (1) {
        __auto_type _ = _t278;
        /* pass */
    }
#line 1917 "src/parser.tr"
    if (({ __auto_type _ord_t279 = (Parser_peek(self)); __auto_type _wr = ((_ord_t279.tag == Token_make_KwIf().tag)); _wr; })) {
#line 1918 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1919 "src/parser.tr"
        Expr* cond = Parser_parse_or_expr(self);
#line 1920 "src/parser.tr"
        if (({ __auto_type _ord_t280 = (Parser_peek(self)); __auto_type _wr = ((_ord_t280.tag == Token_make_KwElse().tag)); _wr; })) {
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
    while (({ __auto_type _ord_t281 = (Parser_peek(self)); __auto_type _wr = ((_ord_t281.tag == Token_make_KwOr().tag)); _wr; })) {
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
    while (({ __auto_type _ord_t282 = (Parser_peek(self)); __auto_type _wr = ((_ord_t282.tag == Token_make_KwAnd().tag)); _wr; })) {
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
    __auto_type _t283 = Parser_peek(self);
    if (_t283.tag == Token_KwNot) {
#line 1947 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1948 "src/parser.tr"
        return box_expr(Expr_ctor_EUnaryOp(_tr_str_lit_len("not", 3LL), Parser_parse_not_expr(self)));
    } else if (1) {
        __auto_type _ = _t283;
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
    if (({ __auto_type _ord_t284 = (Parser_peek(self)); __auto_type _wr = ((_ord_t284.tag == Token_make_KwNot().tag)); _wr; })) {
#line 1957 "src/parser.tr"
        long long saved_pos = self->pos;
#line 1958 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 1959 "src/parser.tr"
        if (({ __auto_type _ord_t285 = (Parser_peek(self)); __auto_type _wr = ((_ord_t285.tag == Token_make_KwIn().tag)); _wr; })) {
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
    Expr* result = ({ TrStr _ord_t286 = (List_TrStr_get(ops, 0LL)); __auto_type _ord_t287 = (((Expr*)List_ptr_get(operands, 0LL))); __auto_type _ord_t288 = (((Expr*)List_ptr_get(operands, 1LL))); __auto_type _wr = (box_expr(Expr_ctor_EBinOp(_ord_t286, _ord_t287, _ord_t288))); _tr_str_release(_ord_t286); _wr; });
#line 1977 "src/parser.tr"
    long long ci = 1LL;
#line 1978 "src/parser.tr"
    while ((ci < ops->len)) {
#line 1979 "src/parser.tr"
        Expr* cmp = ({ TrStr _ord_t289 = (List_TrStr_get(ops, ci)); __auto_type _ord_t290 = (((Expr*)List_ptr_get(operands, ci))); __auto_type _ord_t291 = (((Expr*)List_ptr_get(operands, (ci + 1LL)))); __auto_type _wr = (box_expr(Expr_ctor_EBinOp(_ord_t289, _ord_t290, _ord_t291))); _tr_str_release(_ord_t289); _wr; });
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
    __auto_type _t292 = Parser_peek(self);
    if (_t292.tag == Token_EqEq) {
        return _tr_str_lit_len("==", 2LL);
    } else if (_t292.tag == Token_NotEq) {
        return _tr_str_lit_len("!=", 2LL);
    } else if (_t292.tag == Token_Lt) {
        return _tr_str_lit_len("<", 1LL);
    } else if (_t292.tag == Token_Gt) {
        return _tr_str_lit_len(">", 1LL);
    } else if (_t292.tag == Token_LtEq) {
        return _tr_str_lit_len("<=", 2LL);
    } else if (_t292.tag == Token_GtEq) {
        return _tr_str_lit_len(">=", 2LL);
    } else if (_t292.tag == Token_KwIs) {
        return _tr_str_lit_len("is", 2LL);
    } else if (_t292.tag == Token_KwIn) {
        return _tr_str_lit_len("in", 2LL);
    } else if (1) {
        __auto_type _ = _t292;
        return _tr_str_lit_len("", 0LL);
    }
}

__attribute__((hot)) Expr* Parser_parse_bitor_expr(Parser* self) {
#line 1997 "src/parser.tr"
    Expr* left = Parser_parse_bitxor_expr(self);
#line 1998 "src/parser.tr"
    while (({ __auto_type _ord_t293 = (Parser_peek(self)); __auto_type _wr = ((_ord_t293.tag == Token_make_Pipe().tag)); _wr; })) {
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
    while (({ __auto_type _ord_t294 = (Parser_peek(self)); __auto_type _wr = ((_ord_t294.tag == Token_make_Caret().tag)); _wr; })) {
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
    while (({ __auto_type _ord_t295 = (Parser_peek(self)); __auto_type _wr = ((_ord_t295.tag == Token_make_Amp().tag)); _wr; })) {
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
        __auto_type _t296 = Parser_peek(self);
        if (_t296.tag == Token_LtLt) {
#line 2022 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2023 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("<<", 2LL), left, Parser_parse_additive(self)));
        } else if (_t296.tag == Token_GtGt) {
#line 2025 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2026 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len(">>", 2LL), left, Parser_parse_additive(self)));
        } else if (1) {
            __auto_type _ = _t296;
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
        __auto_type _t297 = Parser_peek(self);
        if (_t297.tag == Token_Plus) {
#line 2035 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2036 "src/parser.tr"
            Parser_skip_newlines_and_indent(self);
#line 2037 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("+", 1LL), left, Parser_parse_multiplicative(self)));
        } else if (_t297.tag == Token_Minus) {
#line 2039 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2040 "src/parser.tr"
            Parser_skip_newlines_and_indent(self);
#line 2041 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("-", 1LL), left, Parser_parse_multiplicative(self)));
        } else if (1) {
            __auto_type _ = _t297;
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
        __auto_type _t298 = Parser_peek(self);
        if (_t298.tag == Token_Star) {
#line 2050 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2051 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("*", 1LL), left, Parser_parse_unary(self)));
        } else if (_t298.tag == Token_Slash) {
#line 2053 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2054 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("/", 1LL), left, Parser_parse_unary(self)));
        } else if (_t298.tag == Token_Percent) {
#line 2056 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2057 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("%", 1LL), left, Parser_parse_unary(self)));
        } else if (_t298.tag == Token_FloorDiv) {
#line 2059 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2060 "src/parser.tr"
            left = box_expr(Expr_ctor_EBinOp(_tr_str_lit_len("//", 2LL), left, Parser_parse_unary(self)));
        } else if (1) {
            __auto_type _ = _t298;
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
    if (({ __auto_type _ord_t299 = (Parser_peek(self)); __auto_type _wr = ((_ord_t299.tag == Token_make_StarStar().tag)); _wr; })) {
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
    __auto_type _t300 = Parser_peek(self);
    if (_t300.tag == Token_Minus) {
#line 2076 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2077 "src/parser.tr"
        return box_expr(Expr_ctor_EUnaryOp(_tr_str_lit_len("-", 1LL), Parser_parse_unary(self)));
    } else if (_t300.tag == Token_Tilde) {
#line 2079 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2080 "src/parser.tr"
        return box_expr(Expr_ctor_EUnaryOp(_tr_str_lit_len("~", 1LL), Parser_parse_unary(self)));
    } else if (_t300.tag == Token_Amp) {
#line 2082 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2083 "src/parser.tr"
        return box_expr(Expr_ctor_EUnaryOp(_tr_str_lit_len("&", 1LL), Parser_parse_unary(self)));
    } else if (_t300.tag == Token_Star) {
#line 2085 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2086 "src/parser.tr"
        return box_expr(Expr_ctor_EUnaryOp(_tr_str_lit_len("*", 1LL), Parser_parse_unary(self)));
    } else if (1) {
        __auto_type _ = _t300;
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
        __auto_type _t301 = Parser_peek(self);
        if (_t301.tag == Token_Dot) {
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
            __auto_type _t302 = Parser_peek(self);
            if (_t302.tag == Token_LParen) {
#line 2102 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2103 "src/parser.tr"
                e = box_expr(Expr_ctor_EMethodCall(e, attr, Parser_parse_arg_list(self)));
            } else if (1) {
                __auto_type _ = _t302;
#line 2105 "src/parser.tr"
                e = box_expr(Expr_ctor_EPropAccess(e, attr));
            }
            _tr_str_release(attr);
        } else if (_t301.tag == Token_LParen) {
#line 2107 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2112 "src/parser.tr"
            __auto_type _t303 = (*e);
            if (_t303.tag == Expr_EIdent) {
                __auto_type _pf_nm = _t303.data.EIdent.name;
#line 2114 "src/parser.tr"
                if (_tr_dict_contains(self->import_aliases, _tr_strz(_pf_nm))) {
#line 2115 "src/parser.tr"
                    e = ({ TrStr _at_t304 = (_tr_str_retain(_tr_str_unbox(_tr_dict_get(self->import_aliases, _tr_strz(_pf_nm))))); __auto_type _wr = (box_expr(Expr_ctor_EIdent(_at_t304))); _tr_str_release(_at_t304); _wr; });
                }
            } else if (1) {
                __auto_type _ = _t303;
#line 2117 "src/parser.tr"
                /* pass */
            }
#line 2118 "src/parser.tr"
            e = box_expr(Expr_ctor_ECall(e, Parser_parse_arg_list(self)));
        } else if (_t301.tag == Token_LBracket) {
#line 2120 "src/parser.tr"
            long long ix_oln = Parser_cur_line(self);
#line 2121 "src/parser.tr"
            long long ix_ocol = Parser_cur_col(self);
#line 2122 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2127 "src/parser.tr"
            Expr* idx = ((Expr*)(0LL));
#line 2128 "src/parser.tr"
            if (({ __auto_type _ord_t305 = (Parser_peek(self)); __auto_type _wr = ((_ord_t305.tag == Token_make_KwDef().tag)); _wr; })) {
#line 2129 "src/parser.tr"
                idx = box_expr(Expr_ctor_ETypeArg(box_asttype(Parser_parse_type(self))));
            } else {
#line 2131 "src/parser.tr"
                idx = Parser_parse_expr(self);
            }
#line 2141 "src/parser.tr"
            List_ptr* _ti_extra = (void*)List_ptr_new();
#line 2142 "src/parser.tr"
            while (({ __auto_type _ord_t306 = (Parser_peek(self)); __auto_type _wr = ((_ord_t306.tag == Token_make_Comma().tag)); _wr; })) {
#line 2143 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2144 "src/parser.tr"
                Parser_skip_newlines_and_indent(self);
#line 2145 "src/parser.tr"
                if (({ __auto_type _ord_t307 = (Parser_peek(self)); __auto_type _wr = ((_ord_t307.tag == Token_make_KwDef().tag)); _wr; })) {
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
        } else if (_t301.tag == Token_Question) {
#line 2160 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2161 "src/parser.tr"
            e = box_expr(Expr_ctor_ETryExpr(e));
        } else if (_t301.tag == Token_KwAs) {
#line 2163 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2164 "src/parser.tr"
            e = box_expr(Expr_ctor_ECast(e, box_asttype(Parser_parse_type(self))));
        } else if (1) {
            __auto_type _ = _t301;
            break;
        }
    }
#line 2166 "src/parser.tr"
    return e;
}

__attribute__((hot)) void Parser_emit_diag_at(Parser* self, long long ln, long long col, TrStr msg, TrStr hint) {
#line 2172 "src/parser.tr"
    ({ __auto_type _ord_t308 = (({ TrStr _tr_cl = (c_red(_tr_str_lit_len("error", 5LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": ", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); ({ ({ TrStr _ps = ({ TrStr _tr_cl = (_ord_t308); TrStr _tr_cr = (c_bold(msg)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); }); });
#line 2173 "src/parser.tr"
    TrStr loc = _tr_str_lit_len("", 0LL);
#line 2174 "src/parser.tr"
    if ((_tr_str_lenv((self->current_file)) > 0LL)) {
#line 2175 "src/parser.tr"
        TrStr _strtmp_t309 = _tr_str_retain(self->current_file);
        _tr_str_release(loc);
        loc = _strtmp_t309;
    }
#line 2176 "src/parser.tr"
    TrStr head = ({ TrStr _tr_cl = (_tr_strx_concatv((loc), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ln)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
#line 2177 "src/parser.tr"
    if ((col > 0LL)) {
#line 2178 "src/parser.tr"
        ({ TrStr _ap_t310 = (_tr_str_lit_len(":", 1LL)); TrStr _ap_t311 = (_tr_str_wrap(_tr_int_to_str((long long)(col)))); _tr_str_append(&head, _ap_t310); _tr_str_append(&head, _ap_t311); _tr_str_release(_ap_t311); });
    }
#line 2179 "src/parser.tr"
    ({ ({ TrStr _ps = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (c_cyan(_tr_str_lit_len("-->", 3LL))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("  ", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" ", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (head)); _tr_str_release(_tr_cl); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); });
#line 2180 "src/parser.tr"
    if (((_tr_str_lenv((self->src_text)) > 0LL) && (ln > 0LL))) {
#line 2181 "src/parser.tr"
        TrStr srcline = ({ TrStr _apt_t312 = _tr_str_retain(self->src_text); __auto_type _wr = (_nth_source_line(_apt_t312, ln)); _tr_str_release(_apt_t312); _wr; });
#line 2182 "src/parser.tr"
        long long full_col2 = col;
#line 2183 "src/parser.tr"
        long long col2 = _clip_col(srcline, full_col2);
#line 2184 "src/parser.tr"
        TrStr _strtmp_t313 = _clip_line(srcline, full_col2);
        _tr_str_release(srcline);
        srcline = _strtmp_t313;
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
                ({ __auto_type _ord_t314 = (c_dim(gbar)); __auto_type _ord_t315 = (({ TrStr _tr_cl = (_ord_t314); TrStr _tr_cr = (_spaces((col2 - 1LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); ({ ({ TrStr _ps = ({ TrStr _tr_cl = (_ord_t315); TrStr _tr_cr = (c_red(_tr_str_lit_len("^", 1LL))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); }); });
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
    __auto_type _t316 = Parser_peek(self);
    if (_t316.tag == Token_RParen) {
#line 2202 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t316;
#line 2204 "src/parser.tr"
        ({ TrStr _at_t317 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '(' — ", 17LL)), (what))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" is never closed", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_at(self, oln, ocol, _at_t317, _tr_str_lit_len("add the matching ')'.", 21LL)); _tr_str_release(_at_t317); });
    }
}

__attribute__((hot)) void Parser_expect_rbracket(Parser* self, long long oln, long long ocol, TrStr what) {
#line 2206 "src/parser.tr"
    __auto_type _t318 = Parser_peek(self);
    if (_t318.tag == Token_RBracket) {
#line 2208 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t318;
#line 2210 "src/parser.tr"
        ({ TrStr _at_t319 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '[' — ", 17LL)), (what))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" is never closed", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_at(self, oln, ocol, _at_t319, _tr_str_lit_len("add the matching ']'.", 21LL)); _tr_str_release(_at_t319); });
    }
}

__attribute__((hot)) void Parser_expect_rbrace(Parser* self, long long oln, long long ocol, TrStr what) {
#line 2212 "src/parser.tr"
    __auto_type _t320 = Parser_peek(self);
    if (_t320.tag == Token_RBrace) {
#line 2214 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t320;
#line 2216 "src/parser.tr"
        ({ TrStr _at_t321 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '{' — ", 17LL)), (what))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" is never closed", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_at(self, oln, ocol, _at_t321, _tr_str_lit_len("add the matching '}'.", 21LL)); _tr_str_release(_at_t321); });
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
        __auto_type _t322 = Parser_peek(self);
        if ((_t322.tag == Token_RParen || _t322.tag == Token_Eof)) {
#line 2232 "src/parser.tr"
            going = false;
        } else if (1) {
            __auto_type _ = _t322;
#line 2234 "src/parser.tr"
            /* pass */
        }
#line 2235 "src/parser.tr"
        if (going) {
#line 2236 "src/parser.tr"
            List_ptr_append(el, Parser_parse_expr(self));
#line 2237 "src/parser.tr"
            __auto_type _t323 = Parser_peek(self);
            if (_t323.tag == Token_Comma) {
#line 2239 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2240 "src/parser.tr"
                Parser_skip_newlines_and_indent(self);
            } else if (1) {
                __auto_type _ = _t323;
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
#line 2247 "src/parser.tr"
    __auto_type _t324 = Parser_peek(self);
    if (_t324.tag == Token_IntLit) {
        __auto_type v = _t324.data.IntLit.val;
#line 2249 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2250 "src/parser.tr"
        return box_expr(Expr_ctor_ELitInt(v));
    } else if (_t324.tag == Token_FloatLit) {
        __auto_type v = _t324.data.FloatLit.val;
#line 2252 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2253 "src/parser.tr"
        return box_expr(Expr_ctor_ELitFloat(v));
    } else if (_t324.tag == Token_StrLit) {
        __auto_type s = _t324.data.StrLit.val;
__auto_type blen = _t324.data.StrLit.blen;
#line 2255 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2256 "src/parser.tr"
        Expr* _trret47 = box_expr(Expr_ctor_ELitStr(s, blen));
        return _trret47;
    } else if (_t324.tag == Token_TripleStrLit) {
        __auto_type s = _t324.data.TripleStrLit.val;
__auto_type blen = _t324.data.TripleStrLit.blen;
#line 2258 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2259 "src/parser.tr"
        Expr* _trret48 = box_expr(Expr_ctor_ELitStr(s, blen));
        return _trret48;
    } else if (_t324.tag == Token_RawStrLit) {
        __auto_type s = _t324.data.RawStrLit.val;
__auto_type blen = _t324.data.RawStrLit.blen;
#line 2261 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2262 "src/parser.tr"
        Expr* _trret49 = box_expr(Expr_ctor_ERawStr(s, blen));
        return _trret49;
    } else if (_t324.tag == Token_ByteStrLit) {
        __auto_type s = _t324.data.ByteStrLit.val;
__auto_type blen = _t324.data.ByteStrLit.blen;
#line 2264 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2265 "src/parser.tr"
        Expr* _trret50 = box_expr(Expr_ctor_ELitBytes(s, blen));
        return _trret50;
    } else if (_t324.tag == Token_FStrLit) {
        __auto_type s = _t324.data.FStrLit.val;
__auto_type blen = _t324.data.FStrLit.blen;
#line 2267 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2268 "src/parser.tr"
        Expr* _trret51 = Parser_parse_fstring(self, s, blen);
        return _trret51;
    } else if (_t324.tag == Token_CharLit) {
        __auto_type v = _t324.data.CharLit.val;
#line 2270 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2271 "src/parser.tr"
        return box_expr(Expr_ctor_ELitChar(v));
    } else if (_t324.tag == Token_BoolLit) {
        __auto_type v = _t324.data.BoolLit.val;
#line 2273 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2274 "src/parser.tr"
        return box_expr(Expr_ctor_ELitBool(v));
    } else if (_t324.tag == Token_KwTrue) {
#line 2276 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2277 "src/parser.tr"
        return box_expr(Expr_ctor_ELitBool(true));
    } else if (_t324.tag == Token_KwFalse) {
#line 2279 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2280 "src/parser.tr"
        return box_expr(Expr_ctor_ELitBool(false));
    } else if (_t324.tag == Token_KwNone) {
#line 2282 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2283 "src/parser.tr"
        return box_expr(Expr_make_ELitNone());
    } else if (_t324.tag == Token_KwInt) {
#line 2285 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2286 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("int", 3LL)));
    } else if (_t324.tag == Token_KwFloat) {
#line 2288 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2289 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("float", 5LL)));
    } else if (_t324.tag == Token_KwBool) {
#line 2291 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2292 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("bool", 4LL)));
    } else if ((_t324.tag == Token_KwStr || _t324.tag == Token_KwString)) {
#line 2294 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2295 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("str", 3LL)));
    } else if (_t324.tag == Token_KwChar) {
#line 2297 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2298 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("char", 4LL)));
    } else if (_t324.tag == Token_KwVoid) {
#line 2300 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2301 "src/parser.tr"
        return box_expr(Expr_ctor_EIdent(_tr_str_lit_len("void", 4LL)));
    } else if (_t324.tag == Token_KwSuper) {
#line 2303 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2304 "src/parser.tr"
        TrStr super_base = _tr_str_lit_len("", 0LL);
#line 2305 "src/parser.tr"
        if (({ __auto_type _ord_t325 = (Parser_peek(self)); __auto_type _wr = ((_ord_t325.tag == Token_make_LParen().tag)); _wr; })) {
#line 2306 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2307 "src/parser.tr"
            TrStr _strtmp_t326 = Parser_consume_ident(self);
            _tr_str_release(super_base);
            super_base = _strtmp_t326;
#line 2308 "src/parser.tr"
            if (({ __auto_type _ord_t327 = (Parser_peek(self)); __auto_type _wr = ((_ord_t327.tag == Token_make_RParen().tag)); _wr; })) {
#line 2309 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
#line 2310 "src/parser.tr"
            if (({ __auto_type _ord_t328 = (Parser_peek(self)); __auto_type _wr = ((_ord_t328.tag == Token_make_Dot().tag)); _wr; })) {
#line 2311 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2312 "src/parser.tr"
                TrStr super_method = Parser_consume_ident(self);
#line 2313 "src/parser.tr"
                if (({ __auto_type _ord_t329 = (Parser_peek(self)); __auto_type _wr = ((_ord_t329.tag == Token_make_LParen().tag)); _wr; })) {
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
        if (({ __auto_type _ord_t330 = (Parser_peek(self)); __auto_type _wr = ((_ord_t330.tag == Token_make_Dot().tag)); _wr; })) {
#line 2320 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2321 "src/parser.tr"
            TrStr super_next = Parser_consume_ident(self);
#line 2322 "src/parser.tr"
            if (({ __auto_type _ord_t331 = (Parser_peek(self)); __auto_type _wr = ((_ord_t331.tag == Token_make_Dot().tag)); _wr; })) {
#line 2323 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2324 "src/parser.tr"
                TrStr _strtmp_t332 = _tr_str_retain(super_next);
                _tr_str_release(super_base);
                super_base = _strtmp_t332;
#line 2325 "src/parser.tr"
                TrStr super_method2 = Parser_consume_ident(self);
#line 2326 "src/parser.tr"
                if (({ __auto_type _ord_t333 = (Parser_peek(self)); __auto_type _wr = ((_ord_t333.tag == Token_make_LParen().tag)); _wr; })) {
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
                if (({ __auto_type _ord_t334 = (Parser_peek(self)); __auto_type _wr = ((_ord_t334.tag == Token_make_LParen().tag)); _wr; })) {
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
    } else if (_t324.tag == Token_Ident) {
        __auto_type name = _t324.data.Ident.name;
#line 2341 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2344 "src/parser.tr"
        if (({ __auto_type _ord_t335 = (Parser_peek(self)); __auto_type _wr = ((_ord_t335.tag == Token_make_Bang().tag)); _wr; })) {
#line 2345 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2346 "src/parser.tr"
            if (({ __auto_type _ord_t336 = (Parser_peek(self)); __auto_type _wr = ((_ord_t336.tag == Token_make_LParen().tag)); _wr; })) {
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
    } else if (_t324.tag == Token_KwSizeOf) {
#line 2352 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2353 "src/parser.tr"
        __auto_type _t337 = Parser_peek(self);
        if (_t337.tag == Token_LParen) {
#line 2355 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t337;
#line 2357 "src/parser.tr"
            /* pass */
        }
#line 2358 "src/parser.tr"
        AstType** ty = box_asttype(Parser_parse_type(self));
#line 2359 "src/parser.tr"
        __auto_type _t338 = Parser_peek(self);
        if (_t338.tag == Token_RParen) {
#line 2361 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t338;
#line 2363 "src/parser.tr"
            /* pass */
        }
#line 2364 "src/parser.tr"
        return box_expr(Expr_ctor_ESizeOf(ty));
    } else if (_t324.tag == Token_LParen) {
#line 2366 "src/parser.tr"
        long long p_oln = Parser_cur_line(self);
#line 2367 "src/parser.tr"
        long long p_ocol = Parser_cur_col(self);
#line 2368 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2369 "src/parser.tr"
        Parser_skip_newlines(self);
#line 2370 "src/parser.tr"
        if (({ __auto_type _ord_t339 = (Parser_peek(self)); __auto_type _wr = ((_ord_t339.tag == Token_make_RParen().tag)); _wr; })) {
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
        if (({ __auto_type _ord_t340 = (Parser_peek(self)); __auto_type _wr = ((_ord_t340.tag == Token_make_Comma().tag)); _wr; })) {
#line 2376 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2377 "src/parser.tr"
            Parser_skip_newlines(self);
#line 2378 "src/parser.tr"
            List_ptr* items = (void*)List_ptr_new();
#line 2379 "src/parser.tr"
            List_ptr_append(items, e);
#line 2380 "src/parser.tr"
            while ((({ __auto_type _ord_t341 = (Parser_peek(self)); __auto_type _wr = ((_ord_t341.tag != Token_make_RParen().tag)); _wr; }) && ({ __auto_type _ord_t342 = (Parser_peek(self)); __auto_type _wr = ((_ord_t342.tag != Token_make_Eof().tag)); _wr; }))) {
#line 2381 "src/parser.tr"
                List_ptr_append(items, Parser_parse_expr(self));
#line 2382 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2383 "src/parser.tr"
                if (({ __auto_type _ord_t343 = (Parser_peek(self)); __auto_type _wr = ((_ord_t343.tag == Token_make_Comma().tag)); _wr; })) {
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
    } else if (_t324.tag == Token_LBracket) {
#line 2394 "src/parser.tr"
        long long lb_oln = Parser_cur_line(self);
#line 2395 "src/parser.tr"
        long long lb_ocol = Parser_cur_col(self);
#line 2396 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2397 "src/parser.tr"
        Parser_skip_newlines(self);
#line 2398 "src/parser.tr"
        if (({ __auto_type _ord_t344 = (Parser_peek(self)); __auto_type _wr = ((_ord_t344.tag == Token_make_RBracket().tag)); _wr; })) {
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
        if (({ __auto_type _ord_t345 = (Parser_peek(self)); __auto_type _wr = ((_ord_t345.tag == Token_make_KwFor().tag)); _wr; })) {
#line 2404 "src/parser.tr"
            List_ptr* generators = (void*)List_ptr_new();
#line 2405 "src/parser.tr"
            while (({ __auto_type _ord_t346 = (Parser_peek(self)); __auto_type _wr = ((_ord_t346.tag == Token_make_KwFor().tag)); _wr; })) {
#line 2406 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2407 "src/parser.tr"
                TrStr target = Parser_consume_ident(self);
#line 2408 "src/parser.tr"
                __auto_type _t347 = Parser_peek(self);
                if (_t347.tag == Token_KwIn) {
#line 2410 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                } else if (1) {
                    __auto_type _ = _t347;
#line 2412 "src/parser.tr"
                    /* pass */
                }
#line 2413 "src/parser.tr"
                Expr* iter = Parser_parse_or_expr(self);
#line 2414 "src/parser.tr"
                List_ptr* ifs = (void*)List_ptr_new();
#line 2415 "src/parser.tr"
                while (({ __auto_type _ord_t348 = (Parser_peek(self)); __auto_type _wr = ((_ord_t348.tag == Token_make_KwIf().tag)); _wr; })) {
#line 2416 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 2417 "src/parser.tr"
                    List_ptr_append(ifs, Parser_parse_or_expr(self));
                }
#line 2418 "src/parser.tr"
                Comprehension* c = Comprehension_init(target, iter);
#line 2419 "src/parser.tr"
                c->ifs = ifs;
#line 2420 "src/parser.tr"
                /* unsafe block */
#line 2421 "src/parser.tr"
                Comprehension** c_ptr = ((Comprehension**)_tr_c_calloc((size_t)(1LL), sizeof(Comprehension*)));
#line 2422 "src/parser.tr"
                (*c_ptr = c);
#line 2423 "src/parser.tr"
                List_ptr_append(generators, c_ptr);
                _tr_str_release(target);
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
        if (({ __auto_type _ord_t349 = (Parser_peek(self)); __auto_type _wr = ((_ord_t349.tag == Token_make_Comma().tag)); _wr; })) {
#line 2429 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2430 "src/parser.tr"
            Parser_skip_newlines(self);
#line 2431 "src/parser.tr"
            while ((({ __auto_type _ord_t350 = (Parser_peek(self)); __auto_type _wr = ((_ord_t350.tag != Token_make_RBracket().tag)); _wr; }) && ({ __auto_type _ord_t351 = (Parser_peek(self)); __auto_type _wr = ((_ord_t351.tag != Token_make_Eof().tag)); _wr; }))) {
#line 2432 "src/parser.tr"
                List_ptr_append(items, Parser_parse_expr(self));
#line 2433 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2434 "src/parser.tr"
                if (({ __auto_type _ord_t352 = (Parser_peek(self)); __auto_type _wr = ((_ord_t352.tag == Token_make_Comma().tag)); _wr; })) {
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
    } else if (_t324.tag == Token_LBrace) {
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
        if (({ __auto_type _ord_t353 = (Parser_peek(self)); __auto_type _wr = ((_ord_t353.tag != Token_make_RBrace().tag)); _wr; })) {
#line 2451 "src/parser.tr"
            Expr* first = Parser_parse_expr(self);
#line 2452 "src/parser.tr"
            Parser_skip_newlines(self);
#line 2453 "src/parser.tr"
            if (({ __auto_type _ord_t354 = (Parser_peek(self)); __auto_type _wr = ((_ord_t354.tag == Token_make_KwFor().tag)); _wr; })) {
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
            if (({ __auto_type _ord_t355 = (Parser_peek(self)); __auto_type _wr = ((_ord_t355.tag == Token_make_Colon().tag)); _wr; })) {
#line 2459 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2460 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2461 "src/parser.tr"
                Expr* value = Parser_parse_expr(self);
#line 2462 "src/parser.tr"
                if (({ __auto_type _ord_t356 = (Parser_peek(self)); __auto_type _wr = ((_ord_t356.tag == Token_make_KwFor().tag)); _wr; })) {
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
                if (({ __auto_type _ord_t357 = (Parser_peek(self)); __auto_type _wr = ((_ord_t357.tag == Token_make_Comma().tag)); _wr; })) {
#line 2471 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                }
#line 2472 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2473 "src/parser.tr"
                while ((({ __auto_type _ord_t358 = (Parser_peek(self)); __auto_type _wr = ((_ord_t358.tag != Token_make_RBrace().tag)); _wr; }) && ({ __auto_type _ord_t359 = (Parser_peek(self)); __auto_type _wr = ((_ord_t359.tag != Token_make_Eof().tag)); _wr; }))) {
#line 2474 "src/parser.tr"
                    Expr* key = Parser_parse_expr(self);
#line 2475 "src/parser.tr"
                    Parser_skip_newlines(self);
#line 2476 "src/parser.tr"
                    __auto_type _t360 = Parser_peek(self);
                    if (_t360.tag == Token_Colon) {
#line 2478 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    } else if (1) {
                        __auto_type _ = _t360;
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
                    if (({ __auto_type _ord_t361 = (Parser_peek(self)); __auto_type _wr = ((_ord_t361.tag == Token_make_Comma().tag)); _wr; })) {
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
                if (({ __auto_type _ord_t362 = (Parser_peek(self)); __auto_type _wr = ((_ord_t362.tag == Token_make_Comma().tag)); _wr; })) {
#line 2496 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                }
#line 2497 "src/parser.tr"
                Parser_skip_newlines(self);
#line 2498 "src/parser.tr"
                while ((({ __auto_type _ord_t363 = (Parser_peek(self)); __auto_type _wr = ((_ord_t363.tag != Token_make_RBrace().tag)); _wr; }) && ({ __auto_type _ord_t364 = (Parser_peek(self)); __auto_type _wr = ((_ord_t364.tag != Token_make_Eof().tag)); _wr; }))) {
#line 2499 "src/parser.tr"
                    List_ptr_append(set_items, Parser_parse_expr(self));
#line 2500 "src/parser.tr"
                    Parser_skip_newlines(self);
#line 2501 "src/parser.tr"
                    if (({ __auto_type _ord_t365 = (Parser_peek(self)); __auto_type _wr = ((_ord_t365.tag == Token_make_Comma().tag)); _wr; })) {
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
    } else if (_t324.tag == Token_KwTry) {
#line 2513 "src/parser.tr"
        Stmt* st = Parser_parse_try_stmt(self);
#line 2514 "src/parser.tr"
        __auto_type _t366 = (*st);
        if (_t366.tag == Stmt_STry) {
            __auto_type try_body = _t366.data.STry.try_body;
__auto_type catches = _t366.data.STry.catches;
__auto_type finally_b = _t366.data.STry.finally_b;
#line 2516 "src/parser.tr"
            Expr* _trret61 = box_expr(Expr_ctor_ETry(try_body, catches, finally_b));
            return _trret61;
        } else if (1) {
            __auto_type _ = _t366;
#line 2518 "src/parser.tr"
            /* pass */
        }
    } else if (_t324.tag == Token_KwAwait) {
#line 2520 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2521 "src/parser.tr"
        return box_expr(Expr_ctor_EAwait(Parser_parse_expr(self)));
    } else if (_t324.tag == Token_KwYield) {
#line 2523 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2524 "src/parser.tr"
        return box_expr(Expr_ctor_EYield(Parser_parse_expr(self)));
    } else if ((_t324.tag == Token_KwDef || _t324.tag == Token_KwAsync)) {
#line 2526 "src/parser.tr"
        bool is_async = false;
#line 2527 "src/parser.tr"
        if (({ __auto_type _ord_t367 = (Parser_peek(self)); __auto_type _wr = ((_ord_t367.tag == Token_make_KwAsync().tag)); _wr; })) {
#line 2528 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2529 "src/parser.tr"
            is_async = true;
        }
#line 2530 "src/parser.tr"
        __auto_type _t368 = Parser_peek(self);
        if (_t368.tag == Token_KwDef) {
#line 2532 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t368;
#line 2534 "src/parser.tr"
            /* pass */
        }
#line 2535 "src/parser.tr"
        __auto_type _t369 = Parser_peek(self);
        if (_t369.tag == Token_LParen) {
#line 2537 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t369;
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
        if (({ __auto_type _ord_t370 = (Parser_peek(self)); __auto_type _wr = ((_ord_t370.tag == Token_make_KwThrows().tag)); _wr; })) {
#line 2545 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2546 "src/parser.tr"
            clo_throws = box_asttype(Parser_parse_type(self));
        }
#line 2547 "src/parser.tr"
        if (({ __auto_type _ord_t371 = (Parser_peek(self)); __auto_type _wr = ((_ord_t371.tag == Token_make_Arrow().tag)); _wr; })) {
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
        __auto_type _t372 = Parser_peek(self);
        if (_t372.tag == Token_Colon) {
#line 2556 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t372;
#line 2558 "src/parser.tr"
            /* pass */
        }
#line 2559 "src/parser.tr"
        Block* body = Parser_parse_block(self);
#line 2560 "src/parser.tr"
        Expr* _trret62 = box_expr(Expr_ctor_EClosure(params, return_type, body, is_async));
        return _trret62;
    } else if (_t324.tag == Token_KwLambda) {
#line 2564 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2565 "src/parser.tr"
        List_ptr* lparams = (void*)List_ptr_new();
#line 2566 "src/parser.tr"
        while (((({ __auto_type _ord_t373 = (Parser_peek(self)); __auto_type _wr = ((_ord_t373.tag != Token_make_Colon().tag)); _wr; }) && ({ __auto_type _ord_t374 = (Parser_peek(self)); __auto_type _wr = ((_ord_t374.tag != Token_make_Eof().tag)); _wr; })) && ({ __auto_type _ord_t375 = (Parser_peek(self)); __auto_type _wr = ((_ord_t375.tag != Token_make_Newline().tag)); _wr; }))) {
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
            if (({ __auto_type _ord_t376 = (Parser_peek(self)); __auto_type _wr = ((_ord_t376.tag == Token_make_Comma().tag)); _wr; })) {
#line 2571 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
            _tr_str_release(lpn);
        }
#line 2572 "src/parser.tr"
        __auto_type _t377 = Parser_peek(self);
        if (_t377.tag == Token_Colon) {
#line 2574 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t377;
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
    } else if (_t324.tag == Token_FStrLit) {
        __auto_type raw = _t324.data.FStrLit.val;
__auto_type raw_blen = _t324.data.FStrLit.blen;
#line 2582 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2583 "src/parser.tr"
        Expr* _trret64 = Parser_parse_fstring(self, raw, raw_blen);
        return _trret64;
    } else if (1) {
        __auto_type _ = _t324;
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
        __auto_type _t378 = Parser_peek(self);
        if (_t378.tag == Token_Newline) {
#line 2591 "src/parser.tr"
            TrStr _strtmp_t379 = _tr_str_lit_len("end of line", 11LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t379;
#line 2592 "src/parser.tr"
            TrStr _strtmp_t380 = _tr_str_lit_len("an expression was expected before the end of this line - check for a missing value or trailing operator.", 104LL);
            _tr_str_release(hint);
            hint = _strtmp_t380;
        } else if (_t378.tag == Token_Indent) {
#line 2594 "src/parser.tr"
            TrStr _strtmp_t381 = _tr_str_lit_len("indentation", 11LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t381;
#line 2595 "src/parser.tr"
            TrStr _strtmp_t382 = _tr_str_lit_len("check that this line's indentation matches the surrounding block.", 65LL);
            _tr_str_release(hint);
            hint = _strtmp_t382;
        } else if (_t378.tag == Token_Dedent) {
#line 2597 "src/parser.tr"
            TrStr _strtmp_t383 = _tr_str_lit_len("dedent", 6LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t383;
#line 2598 "src/parser.tr"
            TrStr _strtmp_t384 = _tr_str_lit_len("check that this block is properly indented and closed.", 54LL);
            _tr_str_release(hint);
            hint = _strtmp_t384;
        } else if (_t378.tag == Token_Ident) {
            __auto_type n = _t378.data.Ident.name;
#line 2600 "src/parser.tr"
            TrStr _strtmp_t385 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("identifier '", 12LL)), (n))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t385;
#line 2601 "src/parser.tr"
            TrStr _strtmp_t386 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("an operator, ':' or end of statement was expected before '", 58LL)), (n))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'.", 2LL))); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(hint);
            hint = _strtmp_t386;
        } else if (_t378.tag == Token_KwMut) {
            TrStr _strtmp_t387 = _tr_str_lit_len("keyword 'mut'", 13LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t387;
        } else if (_t378.tag == Token_KwConst) {
            TrStr _strtmp_t388 = _tr_str_lit_len("keyword 'const'", 15LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t388;
        } else if (_t378.tag == Token_KwPub) {
            TrStr _strtmp_t389 = _tr_str_lit_len("keyword 'pub'", 13LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t389;
        } else if (_t378.tag == Token_KwReturn) {
            TrStr _strtmp_t390 = _tr_str_lit_len("keyword 'return'", 16LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t390;
        } else if (_t378.tag == Token_KwIf) {
            TrStr _strtmp_t391 = _tr_str_lit_len("keyword 'if'", 12LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t391;
        } else if (_t378.tag == Token_KwWhile) {
            TrStr _strtmp_t392 = _tr_str_lit_len("keyword 'while'", 15LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t392;
        } else if (_t378.tag == Token_Comma) {
#line 2609 "src/parser.tr"
            TrStr _strtmp_t393 = _tr_str_lit_len("','", 3LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t393;
#line 2610 "src/parser.tr"
            TrStr _strtmp_t394 = _tr_str_lit_len("remove the extra ',' or add the missing item before it.", 55LL);
            _tr_str_release(hint);
            hint = _strtmp_t394;
        } else if (_t378.tag == Token_Colon) {
#line 2612 "src/parser.tr"
            TrStr _strtmp_t395 = _tr_str_lit_len("':'", 3LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t395;
#line 2613 "src/parser.tr"
            TrStr _strtmp_t396 = _tr_str_lit_len("remove the extra ':' or check the statement before it is complete.", 66LL);
            _tr_str_release(hint);
            hint = _strtmp_t396;
        } else if (_t378.tag == Token_RParen) {
#line 2615 "src/parser.tr"
            TrStr _strtmp_t397 = _tr_str_lit_len("')'", 3LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t397;
#line 2616 "src/parser.tr"
            TrStr _strtmp_t398 = _tr_str_lit_len("check for an extra ')' or a missing matching '('.", 49LL);
            _tr_str_release(hint);
            hint = _strtmp_t398;
        } else if (_t378.tag == Token_RBracket) {
#line 2618 "src/parser.tr"
            TrStr _strtmp_t399 = _tr_str_lit_len("']'", 3LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t399;
#line 2619 "src/parser.tr"
            TrStr _strtmp_t400 = _tr_str_lit_len("check for an extra ']' or a missing matching '['.", 49LL);
            _tr_str_release(hint);
            hint = _strtmp_t400;
        } else if (_t378.tag == Token_RBrace) {
#line 2621 "src/parser.tr"
            TrStr _strtmp_t401 = _tr_str_lit_len("'}'", 3LL);
            _tr_str_release(tok_desc);
            tok_desc = _strtmp_t401;
#line 2622 "src/parser.tr"
            TrStr _strtmp_t402 = _tr_str_lit_len("check for an extra '}' or a missing matching '{'.", 49LL);
            _tr_str_release(hint);
            hint = _strtmp_t402;
        } else if (_t378.tag == Token_Error) {
            __auto_type em = _t378.data.Error.msg;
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
            __auto_type _ = _t378;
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
                TrStr ksrc = ({ TrStr _apt_t403 = _tr_str_retain(self->src_text); __auto_type _wr = (_nth_source_line(_apt_t403, kln)); _tr_str_release(_apt_t403); _wr; });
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
                    TrStr _strtmp_t404 = _tr_str_slicev((ksrc), (kcol - 1LL), kend);
                    _tr_str_release(kw);
                    kw = _strtmp_t404;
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
                TrStr _strtmp_t405 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("keyword '", 9LL)), (kw))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
                _tr_str_release(tok_desc);
                tok_desc = _strtmp_t405;
#line 2651 "src/parser.tr"
                TrStr _strtmp_t406 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (kw))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is a reserved word and cannot be used as a name or value here - rename it (for example '", 90LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (kw)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("_').", 4LL))); _tr_str_release(_tr_cl); _tr_cres; });
                _tr_str_release(hint);
                hint = _strtmp_t406;
            }
        }
#line 2652 "src/parser.tr"
        ({ TrStr _at_t407 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unexpected ", 11LL)), (tok_desc))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" in expression", 14LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t407, hint); _tr_str_release(_at_t407); });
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
                ({ TrStr _ord_t408 = (StringBuilder_to_owned(sb)); __auto_type _ord_t409 = (sb->buf->len); List_ptr_append(fl, FStringPart_init_text(_ord_t408, _ord_t409)); _tr_str_release(_ord_t408); });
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
                TrStr _strtmp_t410 = _tr_str_stripv((_fs));
                _tr_str_release(fmt_spec);
                fmt_spec = _strtmp_t410;
#line 2730 "src/parser.tr"
                TrStr _es = _tr_str_slicev((expr_str), 0LL, colon_pos);
#line 2731 "src/parser.tr"
                TrStr _strtmp_t411 = _tr_str_stripv((_es));
                _tr_str_release(expr_str);
                expr_str = _strtmp_t411;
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
                                ({ __auto_type _ord_t412 = (Parser_parse_expr(sparser)); List_ptr_append(fpart->spec_args, _ord_t412); });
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
        ({ TrStr _ord_t413 = (StringBuilder_to_owned(sb)); __auto_type _ord_t414 = (sb->buf->len); List_ptr_append(fl, FStringPart_init_text(_ord_t413, _ord_t414)); _tr_str_release(_ord_t413); });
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
        __auto_type _t415 = List_Token_get(self->tokens, i);
        if (_t415.tag == Token_KwLambda) {
#line 2810 "src/parser.tr"
            if (prev_colon) {
#line 2810 "src/parser.tr"
                lam = (lam + 1LL);
            } else {
#line 2811 "src/parser.tr"
                lam = 0LL;
            }
        } else if (_t415.tag == Token_Colon) {
            /* pass */
        } else if ((_t415.tag == Token_Newline || _t415.tag == Token_Comma || _t415.tag == Token_RParen || _t415.tag == Token_RBracket || _t415.tag == Token_RBrace)) {
            lam = 0LL;
        } else if (1) {
            __auto_type _ = _t415;
            /* pass */
        }
#line 2815 "src/parser.tr"
        prev_colon = ({ __auto_type _ord_t416 = (List_Token_get(self->tokens, i)); __auto_type _wr = ((_ord_t416.tag == Token_make_Colon().tag)); _wr; });
#line 2816 "src/parser.tr"
        __auto_type _t417 = List_Token_get(self->tokens, i);
        if ((_t417.tag == Token_LParen || _t417.tag == Token_LBracket || _t417.tag == Token_LBrace)) {
#line 2818 "src/parser.tr"
            depth = (depth + 1LL);
        } else if ((_t417.tag == Token_RParen || _t417.tag == Token_RBracket || _t417.tag == Token_RBrace)) {
#line 2820 "src/parser.tr"
            if ((depth > 0LL)) {
#line 2820 "src/parser.tr"
                depth = (depth - 1LL);
            }
        } else if (_t417.tag == Token_Indent) {
#line 2822 "src/parser.tr"
            indent = (indent + 1LL);
        } else if (_t417.tag == Token_Dedent) {
#line 2824 "src/parser.tr"
            if ((indent > 0LL)) {
#line 2824 "src/parser.tr"
                indent = (indent - 1LL);
            }
        } else if ((_t417.tag == Token_Minus || _t417.tag == Token_Tilde || _t417.tag == Token_KwNot || _t417.tag == Token_KwAwait || _t417.tag == Token_Bang)) {
#line 2826 "src/parser.tr"
            is_prefix = true;
        } else if (1) {
            __auto_type _ = _t417;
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
        __auto_type _t418 = List_Token_get(self->tokens, ue);
        if (_t418.tag == Token_Error) {
            __auto_type uem = _t418.data.Error.msg;
#line 2850 "src/parser.tr"
            if (_tr_str_eqv((uem), (_tr_str_lit_len("?", 1LL)))) {
#line 2851 "src/parser.tr"
                self->pos = ue;
#line 2852 "src/parser.tr"
                Parser_emit_diag(self, _tr_str_lit_len("[LEX-2] unexpected character in the source", 42LL), _tr_str_lit_len("remove it, or check the encoding (a stray byte from a bad copy/paste is the usual cause); only identifiers, operators and punctuation may appear outside strings and comments.", 174LL));
            }
        } else if (1) {
            __auto_type _ = _t418;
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
            __auto_type _t419 = Parser_peek(self);
            if ((_t419.tag == Token_Newline || _t419.tag == Token_Dedent)) {
#line 2867 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2868 "src/parser.tr"
                sk = true;
            } else if (_t419.tag == Token_Indent) {
#line 2870 "src/parser.tr"
                Parser_emit_diag(self, _tr_str_lit_len("unexpected indentation", 22LL), _tr_str_lit_len("this line is indented but no block was opened above it (a statement ending in ':' and its own line) — remove the extra indentation.", 133LL));
#line 2871 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 2872 "src/parser.tr"
                sk = true;
            } else if (1) {
                __auto_type _ = _t419;
#line 2874 "src/parser.tr"
                /* pass */
            }
        }
#line 2875 "src/parser.tr"
        if ((!Parser_at_end(self))) {
#line 2876 "src/parser.tr"
            ({ __auto_type _ord_t420 = (Parser_cur_line(self)); List_i64_append(self->decl_lines, _ord_t420); });
#line 2877 "src/parser.tr"
            Program_push(prog, Parser_parse_decl(self));
        }
    }
#line 2878 "src/parser.tr"
    return prog;
}

__attribute__((hot)) Decl* Parser_parse_decl(Parser* self) {
#line 2881 "src/parser.tr"
    List_ptr* decorators = (void*)List_ptr_new();
#line 2882 "src/parser.tr"
    while (({ __auto_type _ord_t421 = (Parser_peek(self)); __auto_type _wr = ((_ord_t421.tag == Token_make_At().tag)); _wr; })) {
#line 2883 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 2884 "src/parser.tr"
        TrStr name = Parser_consume_ident(self);
#line 2885 "src/parser.tr"
        Decorator* d = Decorator_init(name);
#line 2886 "src/parser.tr"
        if (({ __auto_type _ord_t422 = (Parser_peek(self)); __auto_type _wr = ((_ord_t422.tag == Token_make_LParen().tag)); _wr; })) {
#line 2887 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2888 "src/parser.tr"
            d->args = Parser_parse_arg_list(self);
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
        __auto_type _t423 = Parser_peek(self);
        if (_t423.tag == Token_KwPub) {
#line 2901 "src/parser.tr"
            is_public = true;
#line 2902 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2903 "src/parser.tr"
            _scan_mods = true;
        } else if (_t423.tag == Token_KwExport) {
#line 2905 "src/parser.tr"
            is_export = true;
#line 2906 "src/parser.tr"
            is_public = true;
#line 2907 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2908 "src/parser.tr"
            _scan_mods = true;
        } else if (1) {
            __auto_type _ = _t423;
#line 2910 "src/parser.tr"
            /* pass */
        }
    }
#line 2911 "src/parser.tr"
    __auto_type _t424 = Parser_peek(self);
    if (_t424.tag == Token_KwFrom) {
#line 2913 "src/parser.tr"
        Decl* _trret66 = Parser_parse_from_import(self);
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return _trret66;
    } else if (_t424.tag == Token_KwImport) {
#line 2915 "src/parser.tr"
        Decl* _trret67 = Parser_parse_import(self);
        List_ptr_free_obj(decorators, _trdrop_Decorator);
        return _trret67;
    } else if (_t424.tag == Token_Ident) {
        __auto_type type_kw = _t424.data.Ident.name;
#line 2918 "src/parser.tr"
        if (_tr_str_eqv((type_kw), (_tr_str_lit_len("type", 4LL)))) {
#line 2919 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 2920 "src/parser.tr"
            TrStr alias_name = Parser_consume_ident(self);
#line 2921 "src/parser.tr"
            if (({ __auto_type _ord_t425 = (Parser_peek(self)); __auto_type _wr = ((_ord_t425.tag == Token_make_Eq().tag)); _wr; })) {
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
    } else if (_t424.tag == Token_KwDef) {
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
            ({ TrStr _at_t426 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("function '", 10LL)), (f->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' has no body", 13LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t426, _tr_str_lit_len("add ':' and an indented body (use 'pass' for an empty one), or declare it inside an 'extern \"C\":' block if it is defined in C.", 126LL)); _tr_str_release(_at_t426); });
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
        f->decorators = decorators;
#line 2941 "src/parser.tr"
        Decl* _trret69 = box_decl(Decl_ctor_DFunction(f));
        _tr_obj_release(f, _trdrop_FunctionDef);
        return _trret69;
    } else if (_t424.tag == Token_KwClass) {
#line 2943 "src/parser.tr"
        long long _cline = Parser_cur_line(self);
#line 2944 "src/parser.tr"
        Decl* c_ptr = Parser_parse_class_decl(self);
#line 2945 "src/parser.tr"
        __auto_type _t427 = (*c_ptr);
        if (_t427.tag == Decl_DClass) {
            __auto_type c = _t427.data.DClass.cls;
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
            c->decorators = decorators;
#line 2963 "src/parser.tr"
            /* unsafe block */
#line 2963 "src/parser.tr"
            (*c_ptr = Decl_ctor_DClass(c));
        } else if (1) {
            __auto_type _ = _t427;
#line 2965 "src/parser.tr"
            /* pass */
        }
#line 2966 "src/parser.tr"
        return c_ptr;
    } else if (_t424.tag == Token_KwEnum) {
#line 2968 "src/parser.tr"
        long long _eline = Parser_cur_line(self);
#line 2969 "src/parser.tr"
        Decl* e_ptr = Parser_parse_enum_decl(self);
#line 2970 "src/parser.tr"
        __auto_type _t428 = (*e_ptr);
        if (_t428.tag == Decl_DEnum) {
            __auto_type e = _t428.data.DEnum.enm;
#line 2972 "src/parser.tr"
            e->line = _eline;
#line 2973 "src/parser.tr"
            e->is_public = is_public;
#line 2974 "src/parser.tr"
            e->decorators = decorators;
#line 2975 "src/parser.tr"
            /* unsafe block */
#line 2975 "src/parser.tr"
            (*e_ptr = Decl_ctor_DEnum(e));
        } else if (1) {
            __auto_type _ = _t428;
#line 2977 "src/parser.tr"
            /* pass */
        }
#line 2978 "src/parser.tr"
        return e_ptr;
    } else if (_t424.tag == Token_KwInterface) {
#line 2980 "src/parser.tr"
        long long _iline = Parser_cur_line(self);
#line 2981 "src/parser.tr"
        Decl* i_ptr = Parser_parse_interface_decl(self);
#line 2982 "src/parser.tr"
        __auto_type _t429 = (*i_ptr);
        if (_t429.tag == Decl_DInterface) {
            __auto_type i = _t429.data.DInterface.iface;
#line 2984 "src/parser.tr"
            i->line = _iline;
#line 2985 "src/parser.tr"
            i->is_public = is_public;
#line 2986 "src/parser.tr"
            i->decorators = decorators;
#line 2987 "src/parser.tr"
            /* unsafe block */
#line 2987 "src/parser.tr"
            (*i_ptr = Decl_ctor_DInterface(i));
        } else if (1) {
            __auto_type _ = _t429;
#line 2989 "src/parser.tr"
            /* pass */
        }
#line 2990 "src/parser.tr"
        return i_ptr;
    } else if (_t424.tag == Token_KwExtend) {
#line 2992 "src/parser.tr"
        return Parser_parse_extend_decl(self);
    } else if (_t424.tag == Token_KwDecorator) {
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
        return _trret70;
    } else if (_t424.tag == Token_KwMacro) {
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
        return _trret71;
    } else if (_t424.tag == Token_KwExtern) {
#line 3012 "src/parser.tr"
        return Parser_parse_extern_decl(self);
    } else if (_t424.tag == Token_KwAsync) {
#line 3014 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3015 "src/parser.tr"
        __auto_type _t430 = Parser_peek(self);
        if (_t430.tag == Token_KwDef) {
#line 3017 "src/parser.tr"
            FunctionDef* f = Parser_parse_function_def(self, false);
#line 3018 "src/parser.tr"
            f->is_async = true;
#line 3019 "src/parser.tr"
            f->is_public = is_public;
#line 3020 "src/parser.tr"
            f->is_export = is_export;
#line 3021 "src/parser.tr"
            f->decorators = decorators;
#line 3022 "src/parser.tr"
            Decl* _trret72 = box_decl(Decl_ctor_DFunction(f));
            _tr_obj_release(f, _trdrop_FunctionDef);
            return _trret72;
        } else if (1) {
            __auto_type _ = _t430;
#line 3024 "src/parser.tr"
            /* pass */
        }
    } else if (1) {
        __auto_type _ = _t424;
#line 3026 "src/parser.tr"
        /* pass */
    }
#line 3027 "src/parser.tr"
    Stmt* tl_stmt = Parser_parse_stmt(self);
#line 3028 "src/parser.tr"
    if ((is_public && (((unsigned long long)(tl_stmt)) != ((unsigned long long)(0LL))))) {
#line 3029 "src/parser.tr"
        __auto_type _t431 = (*tl_stmt);
        if (_t431.tag == Stmt_SLet) {
            __auto_type pg_name = _t431.data.SLet.name;
            List_TrStr_append(self->pub_globals, pg_name);
        } else if (_t431.tag == Stmt_SAssign) {
            __auto_type pg_t = _t431.data.SAssign.target;
#line 3032 "src/parser.tr"
            __auto_type _t432 = (*pg_t);
            if (_t432.tag == Expr_EIdent) {
                __auto_type pg_n = _t432.data.EIdent.name;
                List_TrStr_append(self->pub_globals, pg_n);
            } else if (1) {
                __auto_type _ = _t432;
                /* pass */
            }
        } else if (1) {
            __auto_type _ = _t431;
            /* pass */
        }
    }
#line 3036 "src/parser.tr"
    return box_decl(Decl_ctor_DTopLevelStmt(tl_stmt));
}

__attribute__((hot)) Decl* Parser_parse_from_import(Parser* self) {
#line 3049 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3050 "src/parser.tr"
    TrStr path = Parser_consume_module_ident(self);
#line 3051 "src/parser.tr"
    while (({ __auto_type _ord_t433 = (Parser_peek(self)); __auto_type _wr = ((_ord_t433.tag == Token_make_Dot().tag)); _wr; })) {
#line 3052 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3053 "src/parser.tr"
        ({ TrStr _ap_t434 = (_tr_str_lit_len(".", 1LL)); TrStr _ap_t435 = (Parser_consume_module_ident(self)); _tr_str_append(&path, _ap_t434); _tr_str_append(&path, _ap_t435); _tr_str_release(_ap_t435); });
    }
#line 3054 "src/parser.tr"
    __auto_type _t436 = Parser_peek(self);
    if (_t436.tag == Token_KwImport) {
#line 3056 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t436;
#line 3058 "src/parser.tr"
        /* pass */
    }
#line 3059 "src/parser.tr"
    List_ptr* il = (void*)List_ptr_new();
#line 3060 "src/parser.tr"
    bool multi = false;
#line 3061 "src/parser.tr"
    __auto_type _t437 = Parser_peek(self);
    if ((_t437.tag == Token_LParen || _t437.tag == Token_LBracket)) {
#line 3063 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3064 "src/parser.tr"
        multi = true;
    } else if (1) {
        __auto_type _ = _t437;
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
        __auto_type _t438 = Parser_peek(self);
        if ((_t438.tag == Token_RParen || _t438.tag == Token_RBracket || _t438.tag == Token_Eof)) {
#line 3077 "src/parser.tr"
            going = false;
        } else if ((_t438.tag == Token_Newline || _t438.tag == Token_Dedent)) {
#line 3079 "src/parser.tr"
            if ((!multi)) {
#line 3080 "src/parser.tr"
                going = false;
            }
        } else if (1) {
            __auto_type _ = _t438;
#line 3082 "src/parser.tr"
            /* pass */
        }
#line 3083 "src/parser.tr"
        if (going) {
#line 3087 "src/parser.tr"
            if (({ __auto_type _ord_t439 = (Parser_peek(self)); __auto_type _wr = ((_ord_t439.tag == Token_make_Star().tag)); _wr; })) {
#line 3088 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3089 "src/parser.tr"
                List_ptr_append(il, ImportItem_init(_tr_str_lit_len("*", 1LL)));
#line 3090 "src/parser.tr"
                if (({ __auto_type _ord_t440 = (Parser_peek(self)); __auto_type _wr = ((_ord_t440.tag == Token_make_Comma().tag)); _wr; })) {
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
                    if (({ __auto_type _ord_t441 = (Parser_peek(self)); __auto_type _wr = ((_ord_t441.tag == Token_make_KwAs().tag)); _wr; })) {
#line 3100 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
#line 3101 "src/parser.tr"
                        TrStr _sfo_t442 = item->alias;
                        item->alias = Parser_consume_ident(self);
                        _tr_str_release(_sfo_t442);
#line 3102 "src/parser.tr"
                        if ((!_tr_str_eqv((item->alias), (_tr_str_lit_len("", 0LL))))) {
#line 3105 "src/parser.tr"
                            _tr_dict_set_str(self->import_aliases, _tr_strz(item->alias), _tr_str_box(_tr_str_retain(item->name)));
                        }
                    }
#line 3106 "src/parser.tr"
                    List_ptr_append(il, _tr_obj_retain(item));
#line 3107 "src/parser.tr"
                    if (({ __auto_type _ord_t443 = (Parser_peek(self)); __auto_type _wr = ((_ord_t443.tag == Token_make_Comma().tag)); _wr; })) {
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
        __auto_type _t444 = Parser_peek(self);
        if ((_t444.tag == Token_RParen || _t444.tag == Token_RBracket)) {
#line 3117 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t444;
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
    while (({ __auto_type _ord_t445 = (Parser_peek(self)); __auto_type _wr = ((_ord_t445.tag == Token_make_Dot().tag)); _wr; })) {
#line 3127 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3130 "src/parser.tr"
        if (({ __auto_type _ord_t446 = (Parser_peek(self)); __auto_type _wr = ((_ord_t446.tag == Token_make_Star().tag)); _wr; })) {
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
        ({ TrStr _ap_t447 = (_tr_str_lit_len(".", 1LL)); TrStr _ap_t448 = (Parser_consume_module_ident(self)); _tr_str_append(&path, _ap_t447); _tr_str_append(&path, _ap_t448); _tr_str_release(_ap_t448); });
    }
#line 3137 "src/parser.tr"
    TrStr alias = _tr_str_lit_len("", 0LL);
#line 3138 "src/parser.tr"
    if (({ __auto_type _ord_t449 = (Parser_peek(self)); __auto_type _wr = ((_ord_t449.tag == Token_make_KwAs().tag)); _wr; })) {
#line 3139 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3140 "src/parser.tr"
        TrStr _strtmp_t450 = Parser_consume_ident(self);
        _tr_str_release(alias);
        alias = _strtmp_t450;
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
    if (({ __auto_type _ord_t451 = (Parser_peek(self)); __auto_type _wr = ((_ord_t451.tag == Token_make_Colon().tag)); _wr; })) {
#line 3149 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3150 "src/parser.tr"
        GenericConstraint* gc = GenericConstraint_init(gname);
#line 3151 "src/parser.tr"
        ({ __auto_type _ord_t452 = (box_asttype(Parser_parse_type(self))); List_ptr_append(gc->bounds, _ord_t452); });
#line 3152 "src/parser.tr"
        while (({ __auto_type _ord_t453 = (Parser_peek(self)); __auto_type _wr = ((_ord_t453.tag == Token_make_Plus().tag)); _wr; })) {
#line 3153 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3154 "src/parser.tr"
            ({ __auto_type _ord_t454 = (box_asttype(Parser_parse_type(self))); List_ptr_append(gc->bounds, _ord_t454); });
        }
#line 3155 "src/parser.tr"
        List_ptr_append(constraints, _tr_obj_retain(gc));
    }
}

__attribute__((hot)) FunctionDef* Parser_parse_function_def(Parser* self, bool is_method) {
#line 3158 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3159 "src/parser.tr"
    if ((!is_method)) {
#line 3160 "src/parser.tr"
        __auto_type _t455 = Parser_peek(self);
        if (_t455.tag == Token_Ident) {
            __auto_type _ = _t455.data.Ident.name;
            /* pass */
        } else if (1) {
            __auto_type _ = _t455;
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
    if (({ __auto_type _ord_t456 = (Parser_peek(self)); __auto_type _wr = ((_ord_t456.tag == Token_make_LBracket().tag)); _wr; })) {
#line 3167 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3168 "src/parser.tr"
        while ((((({ __auto_type _ord_t457 = (Parser_peek(self)); __auto_type _wr = ((_ord_t457.tag != Token_make_RBracket().tag)); _wr; }) && ({ __auto_type _ord_t458 = (Parser_peek(self)); __auto_type _wr = ((_ord_t458.tag != Token_make_Eof().tag)); _wr; })) && ({ __auto_type _ord_t459 = (Parser_peek(self)); __auto_type _wr = ((_ord_t459.tag != Token_make_Newline().tag)); _wr; })) && ({ __auto_type _ord_t460 = (Parser_peek(self)); __auto_type _wr = ((_ord_t460.tag != Token_make_LParen().tag)); _wr; }))) {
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
            if (({ __auto_type _ord_t461 = (Parser_peek(self)); __auto_type _wr = ((_ord_t461.tag == Token_make_Comma().tag)); _wr; })) {
#line 3176 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
            _tr_str_release(_gpn);
        }
#line 3177 "src/parser.tr"
        if (({ __auto_type _ord_t462 = (Parser_peek(self)); __auto_type _wr = ((_ord_t462.tag == Token_make_RBracket().tag)); _wr; })) {
#line 3178 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else {
#line 3180 "src/parser.tr"
            ({ TrStr _at_t463 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '[' in the generic parameter list of '", 47LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t463, _tr_str_lit_len("add the matching ']'.", 21LL)); _tr_str_release(_at_t463); });
        }
    }
#line 3181 "src/parser.tr"
    if (({ __auto_type _ord_t464 = (Parser_peek(self)); __auto_type _wr = ((_ord_t464.tag == Token_make_LParen().tag)); _wr; })) {
#line 3182 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3183 "src/parser.tr"
        f->params = Parser_parse_param_list(self);
#line 3184 "src/parser.tr"
        Parser_close_params(self);
    }
#line 3185 "src/parser.tr"
    __auto_type _t465 = Parser_peek(self);
    if (_t465.tag == Token_KwThrows) {
#line 3187 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3188 "src/parser.tr"
        f->throws_ty = box_asttype(Parser_parse_type(self));
    } else if (1) {
        __auto_type _ = _t465;
#line 3190 "src/parser.tr"
        /* pass */
    }
#line 3191 "src/parser.tr"
    if (({ __auto_type _ord_t466 = (Parser_peek(self)); __auto_type _wr = ((_ord_t466.tag == Token_make_Arrow().tag)); _wr; })) {
#line 3192 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3193 "src/parser.tr"
        AstType* ret_t = Parser_parse_type(self);
#line 3194 "src/parser.tr"
        if (({ __auto_type _ord_t467 = (Parser_peek(self)); __auto_type _wr = ((_ord_t467.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3198 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3199 "src/parser.tr"
            ret_t->from_param = Parser_consume_ident(self);
#line 3200 "src/parser.tr"
            ({ TrStr _apt_t468 = _tr_str_retain(ret_t->from_param); List_TrStr_append(ret_t->from_regions, _apt_t468); _tr_str_release(_apt_t468); });
#line 3201 "src/parser.tr"
            while (({ __auto_type _ord_t469 = (Parser_peek(self)); __auto_type _wr = ((_ord_t469.tag == Token_make_Comma().tag)); _wr; })) {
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
    __auto_type _t470 = Parser_peek(self);
    if (_t470.tag == Token_Ident) {
        __auto_type wkw0 = _t470.data.Ident.name;
#line 3217 "src/parser.tr"
        if (_tr_str_eqv((wkw0), (_tr_str_lit_len("where", 5LL)))) {
#line 3217 "src/parser.tr"
            w_is = true;
        }
    } else if (1) {
        __auto_type _ = _t470;
        /* pass */
    }
#line 3219 "src/parser.tr"
    if (((!w_is) && ({ __auto_type _ord_t471 = (Parser_peek(self)); __auto_type _wr = ((_ord_t471.tag == Token_make_Newline().tag)); _wr; }))) {
#line 3223 "src/parser.tr"
        long long scan = self->pos;
#line 3224 "src/parser.tr"
        bool scanning = true;
#line 3225 "src/parser.tr"
        while (scanning) {
#line 3226 "src/parser.tr"
            __auto_type _t472 = List_Token_get(self->tokens, scan);
            if ((_t472.tag == Token_Newline || _t472.tag == Token_Indent)) {
#line 3228 "src/parser.tr"
                scan = (scan + 1LL);
            } else if (1) {
                __auto_type _ = _t472;
#line 3230 "src/parser.tr"
                scanning = false;
            }
        }
#line 3231 "src/parser.tr"
        __auto_type _t473 = List_Token_get(self->tokens, scan);
        if (_t473.tag == Token_Ident) {
            __auto_type wkw1 = _t473.data.Ident.name;
#line 3233 "src/parser.tr"
            if (_tr_str_eqv((wkw1), (_tr_str_lit_len("where", 5LL)))) {
#line 3234 "src/parser.tr"
                w_is = true;
#line 3235 "src/parser.tr"
                self->pos = scan;
            }
        } else if (1) {
            __auto_type _ = _t473;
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
        if (({ __auto_type _ord_t474 = (Parser_peek(self)); __auto_type _wr = ((_ord_t474.tag == Token_make_LParen().tag)); _wr; })) {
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
            if ((w_paren && ({ __auto_type _ord_t475 = (Parser_peek(self)); __auto_type _wr = ((_ord_t475.tag == Token_make_RParen().tag)); _wr; }))) {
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
                if ((w_paren && ({ __auto_type _ord_t476 = (Parser_peek(self)); __auto_type _wr = ((_ord_t476.tag == Token_make_Comma().tag)); _wr; }))) {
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
            if (({ __auto_type _ord_t477 = (Parser_peek(self)); __auto_type _wr = ((_ord_t477.tag == Token_make_RParen().tag)); _wr; })) {
#line 3263 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
        }
    }
#line 3264 "src/parser.tr"
    if (({ __auto_type _ord_t478 = (Parser_peek(self)); __auto_type _wr = ((_ord_t478.tag == Token_make_Colon().tag)); _wr; })) {
#line 3265 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3266 "src/parser.tr"
        f->body = Parser_parse_block(self);
    } else {
#line 3268 "src/parser.tr"
        if (((({ __auto_type _ord_t479 = (Parser_peek(self)); __auto_type _wr = ((_ord_t479.tag == Token_make_Newline().tag)); _wr; }) && ((self->pos + 1LL) < self->tokens->len)) && ({ __auto_type _ord_t480 = (List_Token_get(self->tokens, (self->pos + 1LL))); __auto_type _wr = ((_ord_t480.tag == Token_make_Indent().tag)); _wr; }))) {
#line 3269 "src/parser.tr"
            ({ TrStr _at_t481 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("add ':' after the parameter list / return type, e.g. `def ", 58LL)), (f->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("(...) -> int:`.", 15LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag_prev(self, _tr_str_lit_len("missing ':' at the end of this function header", 46LL), _at_t481); _tr_str_release(_at_t481); });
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
    if (({ __auto_type _ord_t482 = (Parser_peek(self)); __auto_type _wr = ((_ord_t482.tag == Token_make_LBracket().tag)); _wr; })) {
#line 3280 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3281 "src/parser.tr"
        while ((((({ __auto_type _ord_t483 = (Parser_peek(self)); __auto_type _wr = ((_ord_t483.tag != Token_make_RBracket().tag)); _wr; }) && ({ __auto_type _ord_t484 = (Parser_peek(self)); __auto_type _wr = ((_ord_t484.tag != Token_make_Eof().tag)); _wr; })) && ({ __auto_type _ord_t485 = (Parser_peek(self)); __auto_type _wr = ((_ord_t485.tag != Token_make_Newline().tag)); _wr; })) && ({ __auto_type _ord_t486 = (Parser_peek(self)); __auto_type _wr = ((_ord_t486.tag != Token_make_Colon().tag)); _wr; }))) {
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
            if (({ __auto_type _ord_t487 = (Parser_peek(self)); __auto_type _wr = ((_ord_t487.tag == Token_make_Comma().tag)); _wr; })) {
#line 3289 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
            _tr_str_release(_cgpn);
        }
#line 3290 "src/parser.tr"
        if (({ __auto_type _ord_t488 = (Parser_peek(self)); __auto_type _wr = ((_ord_t488.tag == Token_make_RBracket().tag)); _wr; })) {
#line 3291 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else {
#line 3293 "src/parser.tr"
            ({ TrStr _at_t489 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unclosed '[' in the generic parameter list of class '", 53LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t489, _tr_str_lit_len("add the matching ']'.", 21LL)); _tr_str_release(_at_t489); });
        }
    }
#line 3297 "src/parser.tr"
    if (({ __auto_type _ord_t490 = (Parser_peek(self)); __auto_type _wr = ((_ord_t490.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3298 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3299 "src/parser.tr"
        ({ TrStr _ord_t491 = (Parser_consume_ident(self)); List_TrStr_append(c->region_params, _ord_t491); _tr_str_release(_ord_t491); });
#line 3300 "src/parser.tr"
        while (({ __auto_type _ord_t492 = (Parser_peek(self)); __auto_type _wr = ((_ord_t492.tag == Token_make_Comma().tag)); _wr; })) {
#line 3301 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3302 "src/parser.tr"
            ({ TrStr _ord_t493 = (Parser_consume_ident(self)); List_TrStr_append(c->region_params, _ord_t493); _tr_str_release(_ord_t493); });
        }
    }
#line 3304 "src/parser.tr"
    if (({ __auto_type _ord_t494 = (Parser_peek(self)); __auto_type _wr = ((_ord_t494.tag == Token_make_LParen().tag)); _wr; })) {
#line 3305 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3306 "src/parser.tr"
        ({ TrStr _ord_t495 = (Parser_consume_ident(self)); List_TrStr_append(c->base_classes, _ord_t495); _tr_str_release(_ord_t495); });
#line 3307 "src/parser.tr"
        while (({ __auto_type _ord_t496 = (Parser_peek(self)); __auto_type _wr = ((_ord_t496.tag == Token_make_Comma().tag)); _wr; })) {
#line 3308 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3309 "src/parser.tr"
            ({ TrStr _ord_t497 = (Parser_consume_ident(self)); List_TrStr_append(c->base_classes, _ord_t497); _tr_str_release(_ord_t497); });
        }
#line 3310 "src/parser.tr"
        if (({ __auto_type _ord_t498 = (Parser_peek(self)); __auto_type _wr = ((_ord_t498.tag == Token_make_RParen().tag)); _wr; })) {
#line 3311 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
    }
#line 3312 "src/parser.tr"
    if (({ __auto_type _ord_t499 = (Parser_peek(self)); __auto_type _wr = ((_ord_t499.tag == Token_make_KwExtends().tag)); _wr; })) {
#line 3313 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3314 "src/parser.tr"
        ({ TrStr _ord_t500 = (Parser_consume_ident(self)); List_TrStr_append(c->base_classes, _ord_t500); _tr_str_release(_ord_t500); });
#line 3315 "src/parser.tr"
        while (({ __auto_type _ord_t501 = (Parser_peek(self)); __auto_type _wr = ((_ord_t501.tag == Token_make_Comma().tag)); _wr; })) {
#line 3316 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3317 "src/parser.tr"
            ({ TrStr _ord_t502 = (Parser_consume_ident(self)); List_TrStr_append(c->base_classes, _ord_t502); _tr_str_release(_ord_t502); });
        }
    }
#line 3318 "src/parser.tr"
    if (({ __auto_type _ord_t503 = (Parser_peek(self)); __auto_type _wr = ((_ord_t503.tag == Token_make_KwImplements().tag)); _wr; })) {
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
            if (({ __auto_type _ord_t504 = (Parser_peek(self)); __auto_type _wr = ((_ord_t504.tag == Token_make_LBracket().tag)); _wr; })) {
#line 3325 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3326 "src/parser.tr"
                while ((({ __auto_type _ord_t505 = (Parser_peek(self)); __auto_type _wr = ((_ord_t505.tag != Token_make_RBracket().tag)); _wr; }) && ({ __auto_type _ord_t506 = (Parser_peek(self)); __auto_type _wr = ((_ord_t506.tag != Token_make_Eof().tag)); _wr; }))) {
#line 3327 "src/parser.tr"
                    ({ __auto_type _ord_t507 = (box_asttype(Parser_parse_type(self))); List_ptr_append(_im_ty->args, _ord_t507); });
#line 3328 "src/parser.tr"
                    if (({ __auto_type _ord_t508 = (Parser_peek(self)); __auto_type _wr = ((_ord_t508.tag == Token_make_Comma().tag)); _wr; })) {
#line 3328 "src/parser.tr"
                        self->pos = (self->pos + 1LL);
                    }
                }
#line 3329 "src/parser.tr"
                if (({ __auto_type _ord_t509 = (Parser_peek(self)); __auto_type _wr = ((_ord_t509.tag == Token_make_RBracket().tag)); _wr; })) {
#line 3329 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
                }
            }
#line 3330 "src/parser.tr"
            ({ __auto_type _ord_t510 = (box_asttype(_im_ty)); List_ptr_append(c->iface_targs, _ord_t510); });
#line 3331 "src/parser.tr"
            if (({ __auto_type _ord_t511 = (Parser_peek(self)); __auto_type _wr = ((_ord_t511.tag == Token_make_Comma().tag)); _wr; })) {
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
    if (({ __auto_type _ord_t512 = (Parser_peek(self)); __auto_type _wr = ((_ord_t512.tag == Token_make_Colon().tag)); _wr; })) {
#line 3340 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3341 "src/parser.tr"
        __auto_type _t513 = Parser_peek(self);
        if ((_t513.tag == Token_Newline || _t513.tag == Token_Eof)) {
#line 3343 "src/parser.tr"
            /* pass */
        } else if (1) {
            __auto_type _ = _t513;
#line 3345 "src/parser.tr"
            inline_body = true;
        }
    } else {
#line 3347 "src/parser.tr"
        ({ TrStr _at_t514 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("expected ':' after the header of class '", 40LL)), (name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t514, _tr_str_lit_len("a class header is 'class Name[T]:' (optionally followed by '(Base)'), with the members indented on the following lines.", 119LL)); _tr_str_release(_at_t514); });
#line 3348 "src/parser.tr"
        while (true) {
#line 3349 "src/parser.tr"
            __auto_type _t515 = Parser_peek(self);
            if ((_t515.tag == Token_Newline || _t515.tag == Token_Eof || _t515.tag == Token_Colon)) {
                break;
            } else if (1) {
                __auto_type _ = _t515;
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
            __auto_type _t516 = Parser_peek(self);
            if (_t516.tag == Token_KwPub) {
#line 3358 "src/parser.tr"
                in_pub = true;
#line 3359 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t516;
#line 3361 "src/parser.tr"
                /* pass */
            }
#line 3362 "src/parser.tr"
            __auto_type _t517 = Parser_peek(self);
            if (_t517.tag == Token_KwPass) {
#line 3364 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (_t517.tag == Token_KwDef) {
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
            } else if (_t517.tag == Token_Ident) {
                __auto_type ifn = _t517.data.Ident.name;
#line 3372 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3373 "src/parser.tr"
                AstType** ity = (AstType**)(0LL);
#line 3374 "src/parser.tr"
                if (({ __auto_type _ord_t518 = (Parser_peek(self)); __auto_type _wr = ((_ord_t518.tag == Token_make_Colon().tag)); _wr; })) {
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
                __auto_type _ = _t517;
#line 3381 "src/parser.tr"
                inl = false;
            }
#line 3382 "src/parser.tr"
            __auto_type _t519 = Parser_peek(self);
            if (_t519.tag == Token_Semicolon) {
#line 3384 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t519;
#line 3386 "src/parser.tr"
                inl = false;
            }
        }
#line 3387 "src/parser.tr"
        if (({ __auto_type _ord_t520 = (Parser_peek(self)); __auto_type _wr = ((_ord_t520.tag == Token_make_Newline().tag)); _wr; })) {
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
    __auto_type _t521 = Parser_peek(self);
    if (_t521.tag == Token_Indent) {
#line 3393 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t521;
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
            __auto_type _t522 = Parser_peek(self);
            if (_t522.tag == Token_TripleStrLit) {
                __auto_type _ds = _t522.data.TripleStrLit.val;
#line 3404 "src/parser.tr"
                TrStr _sfo_t523 = c->docstring;
                c->docstring = _tr_str_retain(_ds);
                _tr_str_release(_sfo_t523);
#line 3405 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3406 "src/parser.tr"
                Parser_skip_newlines(self);
            } else if (1) {
                __auto_type _ = _t522;
#line 3408 "src/parser.tr"
                /* pass */
            }
        }
#line 3409 "src/parser.tr"
        List_ptr* decorators = (void*)List_ptr_new();
#line 3410 "src/parser.tr"
        while (({ __auto_type _ord_t524 = (Parser_peek(self)); __auto_type _wr = ((_ord_t524.tag == Token_make_At().tag)); _wr; })) {
#line 3411 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3412 "src/parser.tr"
            TrStr dname = Parser_consume_ident(self);
#line 3413 "src/parser.tr"
            Decorator* d = Decorator_init(dname);
#line 3414 "src/parser.tr"
            if (({ __auto_type _ord_t525 = (Parser_peek(self)); __auto_type _wr = ((_ord_t525.tag == Token_make_LParen().tag)); _wr; })) {
#line 3415 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3416 "src/parser.tr"
                d->args = Parser_parse_arg_list(self);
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
        __auto_type _t526 = Parser_peek(self);
        if (_t526.tag == Token_KwPub) {
#line 3423 "src/parser.tr"
            is_p = true;
#line 3424 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t526;
#line 3426 "src/parser.tr"
            /* pass */
        }
#line 3427 "src/parser.tr"
        __auto_type _t527 = Parser_peek(self);
        if ((_t527.tag == Token_Dedent || _t527.tag == Token_Eof)) {
#line 3429 "src/parser.tr"
            going = false;
        } else if (_t527.tag == Token_KwDef) {
#line 3431 "src/parser.tr"
            long long _mline = Parser_cur_line(self);
#line 3432 "src/parser.tr"
            FunctionDef* m = Parser_parse_function_def(self, true);
#line 3433 "src/parser.tr"
            m->line = _mline;
#line 3434 "src/parser.tr"
            m->is_public = is_p;
#line 3435 "src/parser.tr"
            m->decorators = decorators;
#line 3436 "src/parser.tr"
            List_ptr_append(c->methods, _tr_obj_retain(m));
            _tr_obj_release(m, _trdrop_FunctionDef);
        } else if (_t527.tag == Token_KwAsync) {
#line 3438 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3439 "src/parser.tr"
            __auto_type _t528 = Parser_peek(self);
            if (_t528.tag == Token_KwDef) {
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
                m->decorators = decorators;
#line 3447 "src/parser.tr"
                List_ptr_append(c->methods, _tr_obj_retain(m));
                _tr_obj_release(m, _trdrop_FunctionDef);
            } else if (1) {
                __auto_type _ = _t528;
#line 3449 "src/parser.tr"
                /* pass */
            }
        } else if (_t527.tag == Token_Ident) {
            __auto_type fname = _t527.data.Ident.name;
#line 3451 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3452 "src/parser.tr"
            AstType** ty_ptr = (AstType**)(0LL);
#line 3453 "src/parser.tr"
            if (({ __auto_type _ord_t529 = (Parser_peek(self)); __auto_type _wr = ((_ord_t529.tag == Token_make_Colon().tag)); _wr; })) {
#line 3454 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3455 "src/parser.tr"
                AstType* fty = Parser_parse_type(self);
#line 3460 "src/parser.tr"
                if (({ __auto_type _ord_t530 = (Parser_peek(self)); __auto_type _wr = ((_ord_t530.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3461 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 3462 "src/parser.tr"
                    fty->from_param = Parser_consume_ident(self);
#line 3463 "src/parser.tr"
                    ({ TrStr _apt_t531 = _tr_str_retain(fty->from_param); List_TrStr_append(fty->from_regions, _apt_t531); _tr_str_release(_apt_t531); });
#line 3464 "src/parser.tr"
                    while (({ __auto_type _ord_t532 = (Parser_peek(self)); __auto_type _wr = ((_ord_t532.tag == Token_make_Comma().tag)); _wr; })) {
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
        } else if (_t527.tag == Token_KwPass) {
#line 3475 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3476 "src/parser.tr"
            Parser_expect_newline(self);
        } else if (1) {
            __auto_type _ = _t527;
#line 3478 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
    }
#line 3479 "src/parser.tr"
    if (({ __auto_type _ord_t533 = (Parser_peek(self)); __auto_type _wr = ((_ord_t533.tag == Token_make_Dedent().tag)); _wr; })) {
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
#line 3484 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3485 "src/parser.tr"
    TrStr name = Parser_consume_ident(self);
#line 3486 "src/parser.tr"
    EnumDef* e = EnumDef_init(name);
#line 3490 "src/parser.tr"
    if (({ __auto_type _ord_t534 = (Parser_peek(self)); __auto_type _wr = ((_ord_t534.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3491 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3492 "src/parser.tr"
        ({ TrStr _ord_t535 = (Parser_consume_ident(self)); List_TrStr_append(e->region_params, _ord_t535); _tr_str_release(_ord_t535); });
#line 3493 "src/parser.tr"
        while (({ __auto_type _ord_t536 = (Parser_peek(self)); __auto_type _wr = ((_ord_t536.tag == Token_make_Comma().tag)); _wr; })) {
#line 3494 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3495 "src/parser.tr"
            ({ TrStr _ord_t537 = (Parser_consume_ident(self)); List_TrStr_append(e->region_params, _ord_t537); _tr_str_release(_ord_t537); });
        }
    }
#line 3496 "src/parser.tr"
    if (({ __auto_type _ord_t538 = (Parser_peek(self)); __auto_type _wr = ((_ord_t538.tag == Token_make_KwImplements().tag)); _wr; })) {
#line 3497 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3498 "src/parser.tr"
        while (true) {
#line 3499 "src/parser.tr"
            ({ TrStr _ord_t539 = (Parser_consume_ident(self)); List_TrStr_append(e->iface_names, _ord_t539); _tr_str_release(_ord_t539); });
#line 3500 "src/parser.tr"
            if (({ __auto_type _ord_t540 = (Parser_peek(self)); __auto_type _wr = ((_ord_t540.tag == Token_make_Comma().tag)); _wr; })) {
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
    if (({ __auto_type _ord_t541 = (Parser_peek(self)); __auto_type _wr = ((_ord_t541.tag == Token_make_Colon().tag)); _wr; })) {
#line 3508 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3509 "src/parser.tr"
        __auto_type _t542 = Parser_peek(self);
        if ((_t542.tag == Token_Newline || _t542.tag == Token_Eof)) {
#line 3511 "src/parser.tr"
            /* pass */
        } else if (1) {
            __auto_type _ = _t542;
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
            __auto_type _t543 = Parser_peek(self);
            if (_t543.tag == Token_KwPass) {
#line 3519 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (_t543.tag == Token_Ident) {
                __auto_type evn = _t543.data.Ident.name;
#line 3521 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3522 "src/parser.tr"
                VariantDef* evd = VariantDef_init(evn);
#line 3523 "src/parser.tr"
                if (({ __auto_type _ord_t544 = (Parser_peek(self)); __auto_type _wr = ((_ord_t544.tag == Token_make_LParen().tag)); _wr; })) {
#line 3524 "src/parser.tr"
                    self->pos = (self->pos + 1LL);
#line 3525 "src/parser.tr"
                    evd->fields = Parser_parse_param_list(self);
#line 3526 "src/parser.tr"
                    Parser_close_params(self);
                }
#line 3527 "src/parser.tr"
                List_ptr_append(e->variants, _tr_obj_retain(evd));
                _tr_obj_release(evd, _trdrop_VariantDef);
            } else if (1) {
                __auto_type _ = _t543;
#line 3529 "src/parser.tr"
                einl = false;
            }
#line 3530 "src/parser.tr"
            __auto_type _t545 = Parser_peek(self);
            if ((_t545.tag == Token_Comma || _t545.tag == Token_Semicolon)) {
#line 3532 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t545;
#line 3534 "src/parser.tr"
                einl = false;
            }
        }
#line 3535 "src/parser.tr"
        if (({ __auto_type _ord_t546 = (Parser_peek(self)); __auto_type _wr = ((_ord_t546.tag == Token_make_Newline().tag)); _wr; })) {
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
    __auto_type _t547 = Parser_peek(self);
    if (_t547.tag == Token_Indent) {
#line 3541 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t547;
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
        while (({ __auto_type _ord_t548 = (Parser_peek(self)); __auto_type _wr = ((_ord_t548.tag == Token_make_At().tag)); _wr; })) {
#line 3549 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3550 "src/parser.tr"
            TrStr dname = Parser_consume_ident(self);
#line 3551 "src/parser.tr"
            Decorator* d = Decorator_init(dname);
#line 3552 "src/parser.tr"
            if (({ __auto_type _ord_t549 = (Parser_peek(self)); __auto_type _wr = ((_ord_t549.tag == Token_make_LParen().tag)); _wr; })) {
#line 3553 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3554 "src/parser.tr"
                d->args = Parser_parse_arg_list(self);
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
        __auto_type _t550 = Parser_peek(self);
        if (_t550.tag == Token_KwPub) {
#line 3561 "src/parser.tr"
            is_p = true;
#line 3562 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t550;
#line 3564 "src/parser.tr"
            /* pass */
        }
#line 3565 "src/parser.tr"
        __auto_type _t551 = Parser_peek(self);
        if ((_t551.tag == Token_Dedent || _t551.tag == Token_Eof)) {
#line 3567 "src/parser.tr"
            going = false;
        } else if (_t551.tag == Token_Ident) {
            __auto_type vname = _t551.data.Ident.name;
#line 3569 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3570 "src/parser.tr"
            VariantDef* vd = VariantDef_init(vname);
#line 3571 "src/parser.tr"
            if (({ __auto_type _ord_t552 = (Parser_peek(self)); __auto_type _wr = ((_ord_t552.tag == Token_make_LParen().tag)); _wr; })) {
#line 3572 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3573 "src/parser.tr"
                vd->fields = Parser_parse_param_list(self);
#line 3574 "src/parser.tr"
                Parser_close_params(self);
            }
#line 3575 "src/parser.tr"
            List_ptr_append(e->variants, _tr_obj_retain(vd));
#line 3576 "src/parser.tr"
            Parser_expect_newline(self);
            _tr_obj_release(vd, _trdrop_VariantDef);
        } else if (_t551.tag == Token_KwDef) {
#line 3578 "src/parser.tr"
            FunctionDef* m = Parser_parse_function_def(self, true);
#line 3579 "src/parser.tr"
            m->is_public = is_p;
#line 3580 "src/parser.tr"
            m->decorators = decorators;
#line 3581 "src/parser.tr"
            List_ptr_append(e->methods, _tr_obj_retain(m));
            _tr_obj_release(m, _trdrop_FunctionDef);
        } else if (_t551.tag == Token_KwPass) {
#line 3583 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3584 "src/parser.tr"
            Parser_expect_newline(self);
        } else if (1) {
            __auto_type _ = _t551;
#line 3586 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
    }
#line 3587 "src/parser.tr"
    if (({ __auto_type _ord_t553 = (Parser_peek(self)); __auto_type _wr = ((_ord_t553.tag == Token_make_Dedent().tag)); _wr; })) {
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
    if (({ __auto_type _ord_t554 = (Parser_peek(self)); __auto_type _wr = ((_ord_t554.tag == Token_make_LBracket().tag)); _wr; })) {
#line 3597 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3598 "src/parser.tr"
        while ((({ __auto_type _ord_t555 = (Parser_peek(self)); __auto_type _wr = ((_ord_t555.tag != Token_make_RBracket().tag)); _wr; }) && ({ __auto_type _ord_t556 = (Parser_peek(self)); __auto_type _wr = ((_ord_t556.tag != Token_make_Eof().tag)); _wr; }))) {
#line 3599 "src/parser.tr"
            TrStr gname = Parser_consume_ident(self);
#line 3600 "src/parser.tr"
            if ((!_tr_str_eqv((gname), (_tr_str_lit_len("", 0LL))))) {
#line 3600 "src/parser.tr"
                List_TrStr_append(i->generics, gname);
            }
#line 3601 "src/parser.tr"
            if (({ __auto_type _ord_t557 = (Parser_peek(self)); __auto_type _wr = ((_ord_t557.tag == Token_make_Comma().tag)); _wr; })) {
#line 3601 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
            _tr_str_release(gname);
        }
#line 3602 "src/parser.tr"
        if (({ __auto_type _ord_t558 = (Parser_peek(self)); __auto_type _wr = ((_ord_t558.tag == Token_make_RBracket().tag)); _wr; })) {
#line 3602 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
    }
#line 3605 "src/parser.tr"
    if (({ __auto_type _ord_t559 = (Parser_peek(self)); __auto_type _wr = ((_ord_t559.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3606 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3607 "src/parser.tr"
        ({ TrStr _ord_t560 = (Parser_consume_ident(self)); List_TrStr_append(i->region_params, _ord_t560); _tr_str_release(_ord_t560); });
#line 3608 "src/parser.tr"
        while (({ __auto_type _ord_t561 = (Parser_peek(self)); __auto_type _wr = ((_ord_t561.tag == Token_make_Comma().tag)); _wr; })) {
#line 3609 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3610 "src/parser.tr"
            ({ TrStr _ord_t562 = (Parser_consume_ident(self)); List_TrStr_append(i->region_params, _ord_t562); _tr_str_release(_ord_t562); });
        }
    }
#line 3613 "src/parser.tr"
    bool i_inline = false;
#line 3614 "src/parser.tr"
    if (({ __auto_type _ord_t563 = (Parser_peek(self)); __auto_type _wr = ((_ord_t563.tag == Token_make_Colon().tag)); _wr; })) {
#line 3615 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3616 "src/parser.tr"
        __auto_type _t564 = Parser_peek(self);
        if ((_t564.tag == Token_Newline || _t564.tag == Token_Eof)) {
#line 3618 "src/parser.tr"
            /* pass */
        } else if (1) {
            __auto_type _ = _t564;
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
            __auto_type _t565 = Parser_peek(self);
            if (_t565.tag == Token_KwPub) {
#line 3627 "src/parser.tr"
                i_pub = true;
#line 3628 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t565;
#line 3630 "src/parser.tr"
                /* pass */
            }
#line 3631 "src/parser.tr"
            __auto_type _t566 = Parser_peek(self);
            if (_t566.tag == Token_KwPass) {
#line 3633 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (_t566.tag == Token_KwDef) {
#line 3635 "src/parser.tr"
                FunctionDef* im2 = Parser_parse_function_def(self, true);
#line 3636 "src/parser.tr"
                im2->is_public = i_pub;
#line 3637 "src/parser.tr"
                List_ptr_append(i->methods, _tr_obj_retain(im2));
                _tr_obj_release(im2, _trdrop_FunctionDef);
            } else if (1) {
                __auto_type _ = _t566;
#line 3639 "src/parser.tr"
                iinl = false;
            }
#line 3640 "src/parser.tr"
            __auto_type _t567 = Parser_peek(self);
            if (_t567.tag == Token_Semicolon) {
#line 3642 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            } else if (1) {
                __auto_type _ = _t567;
#line 3644 "src/parser.tr"
                iinl = false;
            }
        }
#line 3645 "src/parser.tr"
        if (({ __auto_type _ord_t568 = (Parser_peek(self)); __auto_type _wr = ((_ord_t568.tag == Token_make_Newline().tag)); _wr; })) {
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
    __auto_type _t569 = Parser_peek(self);
    if (_t569.tag == Token_Indent) {
#line 3651 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t569;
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
        __auto_type _t570 = Parser_peek(self);
        if (_t570.tag == Token_KwPub) {
#line 3660 "src/parser.tr"
            is_p = true;
#line 3661 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t570;
#line 3663 "src/parser.tr"
            /* pass */
        }
#line 3664 "src/parser.tr"
        __auto_type _t571 = Parser_peek(self);
        if ((_t571.tag == Token_Dedent || _t571.tag == Token_Eof)) {
#line 3666 "src/parser.tr"
            going = false;
        } else if (_t571.tag == Token_KwDef) {
#line 3668 "src/parser.tr"
            FunctionDef* m = Parser_parse_function_def(self, true);
#line 3669 "src/parser.tr"
            m->is_public = is_p;
#line 3670 "src/parser.tr"
            List_ptr_append(i->methods, _tr_obj_retain(m));
            _tr_obj_release(m, _trdrop_FunctionDef);
        } else if (_t571.tag == Token_KwPass) {
#line 3672 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3673 "src/parser.tr"
            Parser_expect_newline(self);
        } else if (1) {
            __auto_type _ = _t571;
#line 3675 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
    }
#line 3676 "src/parser.tr"
    if (({ __auto_type _ord_t572 = (Parser_peek(self)); __auto_type _wr = ((_ord_t572.tag == Token_make_Dedent().tag)); _wr; })) {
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
#line 3681 "src/parser.tr"
    self->pos = (self->pos + 1LL);
#line 3682 "src/parser.tr"
    TrStr target = Parser_consume_ident(self);
#line 3687 "src/parser.tr"
    if (({ __auto_type _ord_t573 = (Parser_peek(self)); __auto_type _wr = ((_ord_t573.tag == Token_make_KwFrom().tag)); _wr; })) {
#line 3688 "src/parser.tr"
        self->pos = (self->pos + 1LL);
#line 3689 "src/parser.tr"
        TrStr _erg = Parser_consume_ident(self);
#line 3690 "src/parser.tr"
        while (({ __auto_type _ord_t574 = (Parser_peek(self)); __auto_type _wr = ((_ord_t574.tag == Token_make_Comma().tag)); _wr; })) {
#line 3691 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3692 "src/parser.tr"
            TrStr _strtmp_t575 = Parser_consume_ident(self);
            _tr_str_release(_erg);
            _erg = _strtmp_t575;
        }
    }
#line 3693 "src/parser.tr"
    if (({ __auto_type _ord_t576 = (Parser_peek(self)); __auto_type _wr = ((_ord_t576.tag == Token_make_Colon().tag)); _wr; })) {
#line 3694 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 3695 "src/parser.tr"
    Parser_skip_newlines(self);
#line 3696 "src/parser.tr"
    __auto_type _t577 = Parser_peek(self);
    if (_t577.tag == Token_Indent) {
#line 3698 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t577;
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
        while (({ __auto_type _ord_t578 = (Parser_peek(self)); __auto_type _wr = ((_ord_t578.tag == Token_make_At().tag)); _wr; })) {
#line 3707 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3708 "src/parser.tr"
            TrStr dname = Parser_consume_ident(self);
#line 3709 "src/parser.tr"
            Decorator* d = Decorator_init(dname);
#line 3710 "src/parser.tr"
            if (({ __auto_type _ord_t579 = (Parser_peek(self)); __auto_type _wr = ((_ord_t579.tag == Token_make_LParen().tag)); _wr; })) {
#line 3711 "src/parser.tr"
                self->pos = (self->pos + 1LL);
#line 3712 "src/parser.tr"
                d->args = Parser_parse_arg_list(self);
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
        __auto_type _t580 = Parser_peek(self);
        if (_t580.tag == Token_KwPub) {
#line 3719 "src/parser.tr"
            is_p = true;
#line 3720 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t580;
#line 3722 "src/parser.tr"
            /* pass */
        }
#line 3723 "src/parser.tr"
        __auto_type _t581 = Parser_peek(self);
        if ((_t581.tag == Token_Dedent || _t581.tag == Token_Eof)) {
#line 3725 "src/parser.tr"
            going = false;
        } else if (_t581.tag == Token_KwDef) {
#line 3727 "src/parser.tr"
            FunctionDef* m = Parser_parse_function_def(self, true);
#line 3728 "src/parser.tr"
            m->is_public = is_p;
#line 3729 "src/parser.tr"
            m->decorators = decorators;
#line 3730 "src/parser.tr"
            List_ptr_append(fl, _tr_obj_retain(m));
            _tr_obj_release(m, _trdrop_FunctionDef);
        } else if (_t581.tag == Token_KwAsync) {
#line 3743 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3744 "src/parser.tr"
            __auto_type _t582 = Parser_peek(self);
            if (_t582.tag == Token_KwDef) {
#line 3746 "src/parser.tr"
                FunctionDef* am = Parser_parse_function_def(self, true);
#line 3747 "src/parser.tr"
                am->is_async = true;
#line 3748 "src/parser.tr"
                am->is_public = is_p;
#line 3749 "src/parser.tr"
                am->decorators = decorators;
#line 3750 "src/parser.tr"
                List_ptr_append(fl, _tr_obj_retain(am));
                _tr_obj_release(am, _trdrop_FunctionDef);
            } else if (1) {
                __auto_type _ = _t582;
#line 3752 "src/parser.tr"
                /* pass */
            }
        } else if (_t581.tag == Token_KwPass) {
#line 3754 "src/parser.tr"
            self->pos = (self->pos + 1LL);
#line 3755 "src/parser.tr"
            Parser_expect_newline(self);
        } else if (_t581.tag == Token_Ident) {
            __auto_type _xn = _t581.data.Ident.name;
#line 3757 "src/parser.tr"
            if (is_p) {
#line 3758 "src/parser.tr"
                ({ TrStr _at_t583 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("expected 'def' to declare a method of '", 39LL)), (target))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', found '", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_xn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t584 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("write 'pub def ", 15LL)), (_xn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("(self, ...)'; an extend block holds only methods.", 49LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t583, _at_t584); _tr_str_release(_at_t583); _tr_str_release(_at_t584); });
            }
#line 3759 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t581;
#line 3761 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        }
    }
#line 3762 "src/parser.tr"
    if (({ __auto_type _ord_t585 = (Parser_peek(self)); __auto_type _wr = ((_ord_t585.tag == Token_make_Dedent().tag)); _wr; })) {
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
    __auto_type _t586 = Parser_peek(self);
    if (_t586.tag == Token_StrLit) {
        __auto_type s = _t586.data.StrLit.val;
#line 3772 "src/parser.tr"
        TrStr _strtmp_t587 = _tr_str_retain(s);
        _tr_str_release(abi);
        abi = _strtmp_t587;
#line 3773 "src/parser.tr"
        if ((((((!_tr_str_eqv((abi), (_tr_str_lit_len("C", 1LL)))) && (!_tr_str_eqv((abi), (_tr_str_lit_len("C++", 3LL))))) && (!_tr_str_eqv((abi), (_tr_str_lit_len("CPP", 3LL))))) && (!_tr_str_eqv((abi), (_tr_str_lit_len("c", 1LL))))) && (!_tr_str_eqv((abi), (_tr_str_lit_len("cpp", 3LL)))))) {
#line 3774 "src/parser.tr"
            ({ TrStr _at_t588 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("unknown extern ABI \"", 20LL)), (abi))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("\"", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); Parser_emit_diag(self, _at_t588, _tr_str_lit_len("only extern \"C\" (and \"C++\"/\"CPP\", which also bind through C) are supported - expose the function with a C ABI.", 110LL)); _tr_str_release(_at_t588); });
        }
#line 3775 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t586;
#line 3777 "src/parser.tr"
        /* pass */
    }
#line 3778 "src/parser.tr"
    if (({ __auto_type _ord_t589 = (Parser_peek(self)); __auto_type _wr = ((_ord_t589.tag == Token_make_Colon().tag)); _wr; })) {
#line 3779 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    }
#line 3780 "src/parser.tr"
    Parser_skip_newlines(self);
#line 3781 "src/parser.tr"
    __auto_type _t590 = Parser_peek(self);
    if (_t590.tag == Token_Indent) {
#line 3783 "src/parser.tr"
        self->pos = (self->pos + 1LL);
    } else if (1) {
        __auto_type _ = _t590;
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
        __auto_type _t591 = Parser_peek(self);
        if (_t591.tag == Token_KwPub) {
#line 3793 "src/parser.tr"
            is_p = true;
#line 3794 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t591;
#line 3796 "src/parser.tr"
            /* pass */
        }
#line 3797 "src/parser.tr"
        __auto_type _t592 = Parser_peek(self);
        if ((_t592.tag == Token_Dedent || _t592.tag == Token_Eof)) {
#line 3799 "src/parser.tr"
            going = false;
        } else if (_t592.tag == Token_KwDef) {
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
        } else if (_t592.tag == Token_StrLit) {
#line 3813 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if ((_t592.tag == Token_KwPass || _t592.tag == Token_Newline || _t592.tag == Token_Indent)) {
#line 3815 "src/parser.tr"
            self->pos = (self->pos + 1LL);
        } else if (1) {
            __auto_type _ = _t592;
#line 3819 "src/parser.tr"
            Parser_emit_diag(self, _tr_str_lit_len("[LEX-3] unexpected token in an `extern` block", 45LL), _tr_str_lit_len("each line declares one C function: `def name(param: Type, ...) -> Type` - check for an extra ')' or a missing ':'.", 114LL));
#line 3820 "src/parser.tr"
            while (((({ __auto_type _ord_t593 = (Parser_peek(self)); __auto_type _wr = ((_ord_t593.tag != Token_make_Newline().tag)); _wr; }) && ({ __auto_type _ord_t594 = (Parser_peek(self)); __auto_type _wr = ((_ord_t594.tag != Token_make_Dedent().tag)); _wr; })) && ({ __auto_type _ord_t595 = (Parser_peek(self)); __auto_type _wr = ((_ord_t595.tag != Token_make_Eof().tag)); _wr; }))) {
#line 3821 "src/parser.tr"
                self->pos = (self->pos + 1LL);
            }
        }
    }
#line 3822 "src/parser.tr"
    if (({ __auto_type _ord_t596 = (Parser_peek(self)); __auto_type _wr = ((_ord_t596.tag == Token_make_Dedent().tag)); _wr; })) {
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
    ({ __auto_type _ord_t597 = (box_asttype(ret)); List_ptr_append(rt->args, _ord_t597); });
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
        TrStr _strtmp_t598 = _tr_strx_concatv((_tr_str_lit_len("...", 3LL)), (out));
        _tr_str_release(out);
        out = _strtmp_t598;
    }
#line 82 "src/parser.tr"
    if ((en < _tr_str_lenv((line)))) {
#line 82 "src/parser.tr"
        ({ TrStr _ap_t599 = (_tr_str_lit_len("...", 3LL)); _tr_str_append(&out, _ap_t599); });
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

