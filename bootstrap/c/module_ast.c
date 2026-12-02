#include "tauraro_types.h"


__attribute__((malloc,returns_nonnull,hot)) AstType* AstType_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 34 "src/ast.tr"
    AstType* t = ((AstType*)_tr_obj_alloc(sizeof(AstType)));
#line 35 "src/ast.tr"
    t->name = _tr_str_retain(name);
#line 36 "src/ast.tr"
    { void* _cfn_t569 = (void*)((void*)List_ptr_new()); void* _cfo_t569 = (void*)(t->args); t->args = (List_ptr*)_cfn_t569; _tr_ar_coll(_cfo_t569, ({ static const _TrDropDesc _tdd_t568 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t568; })); }
#line 37 "src/ast.tr"
    t->from_param = _tr_str_lit_len("", 0LL);
#line 38 "src/ast.tr"
    { void* _cfn_t571 = (void*)((void*)List_TrStr_new()); void* _cfo_t571 = (void*)(t->from_regions); t->from_regions = (List_TrStr*)_cfn_t571; _tr_ar_coll(_cfo_t571, ({ static const _TrDropDesc _tdd_t570 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t570; })); }
#line 39 "src/ast.tr"
    t->from_index = (-1LL);
#line 40 "src/ast.tr"
    t->is_borrow = false;
#line 41 "src/ast.tr"
    t->is_mut_borrow = false;
#line 42 "src/ast.tr"
    t->array_size = 0LL;
#line 43 "src/ast.tr"
    t->is_throws = false;
#line 44 "src/ast.tr"
    return t;
}

__attribute__((hot)) AstType* AstType_init_generic(TrStr name, AstType** arg) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 47 "src/ast.tr"
    AstType* t = ((AstType*)_tr_obj_alloc(sizeof(AstType)));
#line 48 "src/ast.tr"
    t->name = _tr_str_retain(name);
#line 49 "src/ast.tr"
    { void* _cfn_t573 = (void*)((void*)List_ptr_new()); void* _cfo_t573 = (void*)(t->args); t->args = (List_ptr*)_cfn_t573; _tr_ar_coll(_cfo_t573, ({ static const _TrDropDesc _tdd_t572 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t572; })); }
#line 50 "src/ast.tr"
    List_ptr_append(t->args, arg);
#line 51 "src/ast.tr"
    t->from_param = _tr_str_lit_len("", 0LL);
#line 52 "src/ast.tr"
    { void* _cfn_t575 = (void*)((void*)List_TrStr_new()); void* _cfo_t575 = (void*)(t->from_regions); t->from_regions = (List_TrStr*)_cfn_t575; _tr_ar_coll(_cfo_t575, ({ static const _TrDropDesc _tdd_t574 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t574; })); }
#line 53 "src/ast.tr"
    t->from_index = (-1LL);
#line 54 "src/ast.tr"
    t->is_borrow = false;
#line 55 "src/ast.tr"
    t->is_mut_borrow = false;
#line 56 "src/ast.tr"
    return t;
}

__attribute__((malloc,returns_nonnull,hot)) GenericConstraint* GenericConstraint_init(TrStr target) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 64 "src/ast.tr"
    GenericConstraint* g = ((GenericConstraint*)_tr_obj_alloc(sizeof(GenericConstraint)));
#line 65 "src/ast.tr"
    TrStr _sfo_t576 = g->target;
    g->target = _tr_str_retain(target);
    _tr_str_release(_sfo_t576);
#line 66 "src/ast.tr"
    { void* _cfn_t578 = (void*)((void*)List_ptr_new()); void* _cfo_t578 = (void*)(g->bounds); g->bounds = (List_ptr*)_cfn_t578; _tr_ar_coll(_cfo_t578, ({ static const _TrDropDesc _tdd_t577 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t577; })); }
#line 67 "src/ast.tr"
    return g;
}

__attribute__((malloc,returns_nonnull,hot)) Decorator* Decorator_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 77 "src/ast.tr"
    Decorator* d = ((Decorator*)_tr_obj_alloc(sizeof(Decorator)));
#line 78 "src/ast.tr"
    TrStr _sfo_t579 = d->name;
    d->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t579);
#line 79 "src/ast.tr"
    { void* _cfn_t581 = (void*)((void*)List_ptr_new()); void* _cfo_t581 = (void*)(d->args); d->args = (List_ptr*)_cfn_t581; _tr_ar_coll(_cfo_t581, ({ static const _TrDropDesc _tdd_t580 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t580; })); }
#line 80 "src/ast.tr"
    return d;
}

__attribute__((malloc,returns_nonnull,hot)) Comprehension* Comprehension_init(TrStr target, Expr* iter) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 112 "src/ast.tr"
    Comprehension* c = ((Comprehension*)_tr_obj_alloc(sizeof(Comprehension)));
#line 113 "src/ast.tr"
    c->target = _tr_str_retain(target);
#line 114 "src/ast.tr"
    c->iter = iter;
#line 115 "src/ast.tr"
    { void* _cfn_t583 = (void*)((void*)List_ptr_new()); void* _cfo_t583 = (void*)(c->ifs); c->ifs = (List_ptr*)_cfn_t583; _tr_ar_coll(_cfo_t583, ({ static const _TrDropDesc _tdd_t582 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t582; })); }
#line 116 "src/ast.tr"
    c->is_async = false;
#line 117 "src/ast.tr"
    return c;
}

__attribute__((malloc,returns_nonnull,hot)) CatchClause* CatchClause_init(TrStr err_name, Block** body) {
#line 126 "src/ast.tr"
    CatchClause* c = ((CatchClause*)_tr_obj_alloc(sizeof(CatchClause)));
#line 127 "src/ast.tr"
    c->err_name = _tr_str_retain(err_name);
#line 128 "src/ast.tr"
    c->err_type = (AstType**)(0LL);
#line 129 "src/ast.tr"
    c->body = body;
#line 130 "src/ast.tr"
    return c;
}

__attribute__((malloc,returns_nonnull,hot)) MatchArm* MatchArm_init(Pattern pat, Block** body) {
#line 140 "src/ast.tr"
    MatchArm* a = ((MatchArm*)_tr_obj_alloc(sizeof(MatchArm)));
#line 141 "src/ast.tr"
    a->pat = pat;
#line 142 "src/ast.tr"
    a->guard = (Expr*)(0LL);
#line 143 "src/ast.tr"
    a->body = body;
#line 144 "src/ast.tr"
    return a;
}

__attribute__((hot)) FStringPart* FStringPart_init_text(TrStr s, long long blen) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 158 "src/ast.tr"
    FStringPart* p = ((FStringPart*)_tr_obj_alloc(sizeof(FStringPart)));
#line 159 "src/ast.tr"
    p->is_expr = false;
#line 160 "src/ast.tr"
    TrStr _sfo_t584 = p->text;
    p->text = _tr_str_retain(s);
    _tr_str_release(_sfo_t584);
#line 161 "src/ast.tr"
    p->text_len = blen;
#line 162 "src/ast.tr"
    p->expr = (Expr*)(0LL);
#line 163 "src/ast.tr"
    TrStr _sfo_t585 = p->fmt_spec;
    p->fmt_spec = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t585);
#line 164 "src/ast.tr"
    { void* _cfn_t587 = (void*)((void*)List_ptr_new()); void* _cfo_t587 = (void*)(p->spec_args); p->spec_args = (List_ptr*)_cfn_t587; _tr_ar_coll(_cfo_t587, ({ static const _TrDropDesc _tdd_t586 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t586; })); }
#line 165 "src/ast.tr"
    return p;
}

__attribute__((hot)) FStringPart* FStringPart_init_expr(Expr* e) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 168 "src/ast.tr"
    FStringPart* p = ((FStringPart*)_tr_obj_alloc(sizeof(FStringPart)));
#line 169 "src/ast.tr"
    p->is_expr = true;
#line 170 "src/ast.tr"
    TrStr _sfo_t588 = p->text;
    p->text = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t588);
#line 171 "src/ast.tr"
    p->text_len = 0LL;
#line 172 "src/ast.tr"
    p->expr = e;
#line 173 "src/ast.tr"
    TrStr _sfo_t589 = p->fmt_spec;
    p->fmt_spec = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t589);
#line 174 "src/ast.tr"
    { void* _cfn_t591 = (void*)((void*)List_ptr_new()); void* _cfo_t591 = (void*)(p->spec_args); p->spec_args = (List_ptr*)_cfn_t591; _tr_ar_coll(_cfo_t591, ({ static const _TrDropDesc _tdd_t590 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t590; })); }
#line 175 "src/ast.tr"
    return p;
}

__attribute__((hot)) FStringPart* FStringPart_init_expr_fmt(Expr* e, TrStr spec) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 178 "src/ast.tr"
    FStringPart* p = ((FStringPart*)_tr_obj_alloc(sizeof(FStringPart)));
#line 179 "src/ast.tr"
    p->is_expr = true;
#line 180 "src/ast.tr"
    TrStr _sfo_t592 = p->text;
    p->text = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t592);
#line 181 "src/ast.tr"
    p->text_len = 0LL;
#line 182 "src/ast.tr"
    p->expr = e;
#line 183 "src/ast.tr"
    TrStr _sfo_t593 = p->fmt_spec;
    p->fmt_spec = _tr_str_retain(spec);
    _tr_str_release(_sfo_t593);
#line 184 "src/ast.tr"
    { void* _cfn_t595 = (void*)((void*)List_ptr_new()); void* _cfo_t595 = (void*)(p->spec_args); p->spec_args = (List_ptr*)_cfn_t595; _tr_ar_coll(_cfo_t595, ({ static const _TrDropDesc _tdd_t594 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t594; })); }
#line 185 "src/ast.tr"
    return p;
}

__attribute__((hot)) ChanSelectArm* ChanSelectArm_init_recv(Expr* chan, TrStr var, Block* body) {
#line 257 "src/ast.tr"
    ChanSelectArm* a = ((ChanSelectArm*)_tr_obj_alloc(sizeof(ChanSelectArm)));
#line 258 "src/ast.tr"
    a->kind = 0LL;
#line 258 "src/ast.tr"
    a->chan_expr = chan;
#line 258 "src/ast.tr"
    a->val_expr = (Expr*)(0LL);
#line 259 "src/ast.tr"
    a->var_name = _tr_str_retain(var);
#line 259 "src/ast.tr"
    a->timeout_ms = (Expr*)(0LL);
#line 259 "src/ast.tr"
    a->body = body;
#line 260 "src/ast.tr"
    return a;
}

__attribute__((hot)) ChanSelectArm* ChanSelectArm_init_send(Expr* chan, Expr* val, Block* body) {
#line 262 "src/ast.tr"
    ChanSelectArm* a = ((ChanSelectArm*)_tr_obj_alloc(sizeof(ChanSelectArm)));
#line 263 "src/ast.tr"
    a->kind = 1LL;
#line 263 "src/ast.tr"
    a->chan_expr = chan;
#line 263 "src/ast.tr"
    a->val_expr = val;
#line 264 "src/ast.tr"
    a->var_name = _tr_str_lit_len("", 0LL);
#line 264 "src/ast.tr"
    a->timeout_ms = (Expr*)(0LL);
#line 264 "src/ast.tr"
    a->body = body;
#line 265 "src/ast.tr"
    return a;
}

__attribute__((hot)) ChanSelectArm* ChanSelectArm_init_timeout(Expr* ms, Block* body) {
#line 267 "src/ast.tr"
    ChanSelectArm* a = ((ChanSelectArm*)_tr_obj_alloc(sizeof(ChanSelectArm)));
#line 268 "src/ast.tr"
    a->kind = 2LL;
#line 268 "src/ast.tr"
    a->chan_expr = (Expr*)(0LL);
#line 268 "src/ast.tr"
    a->val_expr = (Expr*)(0LL);
#line 269 "src/ast.tr"
    a->var_name = _tr_str_lit_len("", 0LL);
#line 269 "src/ast.tr"
    a->timeout_ms = ms;
#line 269 "src/ast.tr"
    a->body = body;
#line 270 "src/ast.tr"
    return a;
}

__attribute__((hot)) ChanSelectArm* ChanSelectArm_init_default(Block* body) {
#line 272 "src/ast.tr"
    ChanSelectArm* a = ((ChanSelectArm*)_tr_obj_alloc(sizeof(ChanSelectArm)));
#line 273 "src/ast.tr"
    a->kind = 3LL;
#line 273 "src/ast.tr"
    a->chan_expr = (Expr*)(0LL);
#line 273 "src/ast.tr"
    a->val_expr = (Expr*)(0LL);
#line 274 "src/ast.tr"
    a->var_name = _tr_str_lit_len("", 0LL);
#line 274 "src/ast.tr"
    a->timeout_ms = (Expr*)(0LL);
#line 274 "src/ast.tr"
    a->body = body;
#line 275 "src/ast.tr"
    return a;
}

__attribute__((malloc,returns_nonnull,hot)) Block* Block_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 314 "src/ast.tr"
    Block* b = ((Block*)_tr_obj_alloc(sizeof(Block)));
#line 315 "src/ast.tr"
    { void* _cfn_t597 = (void*)((void*)List_ptr_new()); void* _cfo_t597 = (void*)(b->stmts); b->stmts = (List_ptr*)_cfn_t597; _tr_ar_coll(_cfo_t597, ({ static const _TrDropDesc _tdd_t596 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t596; })); }
#line 316 "src/ast.tr"
    return b;
}

__attribute__((hot)) void Block_push(Block* self, Stmt* s) {
#line 319 "src/ast.tr"
    List_ptr_append(self->stmts, s);
}

__attribute__((hot)) long long Block_len(Block* self) {
#line 322 "src/ast.tr"
    return self->stmts->len;
}

__attribute__((hot)) Stmt* Block_get(Block* self, long long i) {
#line 325 "src/ast.tr"
    return ((Stmt*)List_ptr_get(self->stmts, i));
}

__attribute__((malloc,returns_nonnull,hot)) ElifClause* ElifClause_init(Expr* cond, Block** body) {
#line 333 "src/ast.tr"
    ElifClause* c = ((ElifClause*)_tr_obj_alloc(sizeof(ElifClause)));
#line 334 "src/ast.tr"
    c->cond = cond;
#line 335 "src/ast.tr"
    c->body = body;
#line 336 "src/ast.tr"
    return c;
}

__attribute__((malloc,returns_nonnull,hot)) Param* Param_init(TrStr name, AstType** ty) {
#line 349 "src/ast.tr"
    Param* p = ((Param*)_tr_obj_alloc(sizeof(Param)));
#line 350 "src/ast.tr"
    TrStr _sfo_t598 = p->name;
    p->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t598);
#line 351 "src/ast.tr"
    p->ty = ty;
#line 352 "src/ast.tr"
    p->is_ref = false;
#line 353 "src/ast.tr"
    p->is_mut_ref = false;
#line 354 "src/ast.tr"
    p->is_variadic = false;
#line 355 "src/ast.tr"
    return p;
}

__attribute__((malloc,returns_nonnull,hot)) FunctionDef* FunctionDef_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 382 "src/ast.tr"
    FunctionDef* f = ((FunctionDef*)_tr_obj_alloc(sizeof(FunctionDef)));
#line 383 "src/ast.tr"
    TrStr _sfo_t599 = f->name;
    f->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t599);
#line 384 "src/ast.tr"
    { void* _cfn_t601 = (void*)((void*)List_TrStr_new()); void* _cfo_t601 = (void*)(f->generics); f->generics = (List_TrStr*)_cfn_t601; _tr_ar_coll(_cfo_t601, ({ static const _TrDropDesc _tdd_t600 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t600; })); }
#line 385 "src/ast.tr"
    { void* _cfn_t604 = (void*)((void*)List_ptr_new()); void* _cfo_t604 = (void*)(f->params); f->params = (List_ptr*)_cfn_t604; _tr_ar_coll(_cfo_t604, ({ static const _TrDropDesc _tdd_t602 = {_TR_DK_OBJ, 0, _trdrop_Param}; static const _TrDropDesc _tdd_t603 = {_TR_DK_LIST_PTR, &_tdd_t602, 0}; &_tdd_t603; })); }
#line 386 "src/ast.tr"
    f->ret_ty = (AstType**)(0LL);
#line 387 "src/ast.tr"
    f->throws_ty = (AstType**)(0LL);
#line 388 "src/ast.tr"
    { void* _cfn_t607 = (void*)((void*)List_ptr_new()); void* _cfo_t607 = (void*)(f->decorators); f->decorators = (List_ptr*)_cfn_t607; _tr_ar_coll(_cfo_t607, ({ static const _TrDropDesc _tdd_t605 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t606 = {_TR_DK_LIST_PTR, &_tdd_t605, 0}; &_tdd_t606; })); }
#line 389 "src/ast.tr"
    { void* _cfn_t610 = (void*)((void*)List_ptr_new()); void* _cfo_t610 = (void*)(f->constraints); f->constraints = (List_ptr*)_cfn_t610; _tr_ar_coll(_cfo_t610, ({ static const _TrDropDesc _tdd_t608 = {_TR_DK_OBJ, 0, _trdrop_GenericConstraint}; static const _TrDropDesc _tdd_t609 = {_TR_DK_LIST_PTR, &_tdd_t608, 0}; &_tdd_t609; })); }
#line 390 "src/ast.tr"
    f->is_variadic = false;
#line 391 "src/ast.tr"
    f->is_async = false;
#line 392 "src/ast.tr"
    f->is_extern = false;
#line 393 "src/ast.tr"
    f->is_public = false;
#line 394 "src/ast.tr"
    f->is_export = false;
#line 395 "src/ast.tr"
    f->is_macro = false;
#line 396 "src/ast.tr"
    f->is_lib = false;
#line 397 "src/ast.tr"
    f->body = Block_init();
#line 398 "src/ast.tr"
    f->line = 0LL;
#line 399 "src/ast.tr"
    { void* _cfn_t612 = (void*)((void*)List_TrStr_new()); void* _cfo_t612 = (void*)(f->outlives_a); f->outlives_a = (List_TrStr*)_cfn_t612; _tr_ar_coll(_cfo_t612, ({ static const _TrDropDesc _tdd_t611 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t611; })); }
#line 400 "src/ast.tr"
    { void* _cfn_t614 = (void*)((void*)List_TrStr_new()); void* _cfo_t614 = (void*)(f->outlives_b); f->outlives_b = (List_TrStr*)_cfn_t614; _tr_ar_coll(_cfo_t614, ({ static const _TrDropDesc _tdd_t613 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t613; })); }
#line 401 "src/ast.tr"
    return f;
}

__attribute__((malloc,returns_nonnull,hot)) FieldDef* FieldDef_init(TrStr name, AstType** ty) {
#line 411 "src/ast.tr"
    FieldDef* fd = ((FieldDef*)_tr_obj_alloc(sizeof(FieldDef)));
#line 412 "src/ast.tr"
    TrStr _sfo_t615 = fd->name;
    fd->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t615);
#line 413 "src/ast.tr"
    fd->ty = ty;
#line 414 "src/ast.tr"
    fd->default_val = (Expr*)(0LL);
#line 415 "src/ast.tr"
    fd->is_public = false;
#line 416 "src/ast.tr"
    return fd;
}

__attribute__((malloc,returns_nonnull,hot)) ClassDef* ClassDef_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 436 "src/ast.tr"
    ClassDef* c = ((ClassDef*)_tr_obj_alloc(sizeof(ClassDef)));
#line 437 "src/ast.tr"
    TrStr _sfo_t616 = c->name;
    c->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t616);
#line 438 "src/ast.tr"
    { void* _cfn_t618 = (void*)((void*)List_TrStr_new()); void* _cfo_t618 = (void*)(c->generics); c->generics = (List_TrStr*)_cfn_t618; _tr_ar_coll(_cfo_t618, ({ static const _TrDropDesc _tdd_t617 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t617; })); }
#line 439 "src/ast.tr"
    { void* _cfn_t620 = (void*)((void*)List_TrStr_new()); void* _cfo_t620 = (void*)(c->base_classes); c->base_classes = (List_TrStr*)_cfn_t620; _tr_ar_coll(_cfo_t620, ({ static const _TrDropDesc _tdd_t619 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t619; })); }
#line 440 "src/ast.tr"
    { void* _cfn_t622 = (void*)((void*)List_TrStr_new()); void* _cfo_t622 = (void*)(c->iface_names); c->iface_names = (List_TrStr*)_cfn_t622; _tr_ar_coll(_cfo_t622, ({ static const _TrDropDesc _tdd_t621 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t621; })); }
#line 441 "src/ast.tr"
    { void* _cfn_t624 = (void*)((void*)List_ptr_new()); void* _cfo_t624 = (void*)(c->iface_targs); c->iface_targs = (List_ptr*)_cfn_t624; _tr_ar_coll(_cfo_t624, ({ static const _TrDropDesc _tdd_t623 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t623; })); }
#line 442 "src/ast.tr"
    { void* _cfn_t627 = (void*)((void*)List_ptr_new()); void* _cfo_t627 = (void*)(c->fields); c->fields = (List_ptr*)_cfn_t627; _tr_ar_coll(_cfo_t627, ({ static const _TrDropDesc _tdd_t625 = {_TR_DK_OBJ, 0, _trdrop_FieldDef}; static const _TrDropDesc _tdd_t626 = {_TR_DK_LIST_PTR, &_tdd_t625, 0}; &_tdd_t626; })); }
#line 443 "src/ast.tr"
    { void* _cfn_t630 = (void*)((void*)List_ptr_new()); void* _cfo_t630 = (void*)(c->methods); c->methods = (List_ptr*)_cfn_t630; _tr_ar_coll(_cfo_t630, ({ static const _TrDropDesc _tdd_t628 = {_TR_DK_OBJ, 0, _trdrop_FunctionDef}; static const _TrDropDesc _tdd_t629 = {_TR_DK_LIST_PTR, &_tdd_t628, 0}; &_tdd_t629; })); }
#line 444 "src/ast.tr"
    { void* _cfn_t633 = (void*)((void*)List_ptr_new()); void* _cfo_t633 = (void*)(c->decorators); c->decorators = (List_ptr*)_cfn_t633; _tr_ar_coll(_cfo_t633, ({ static const _TrDropDesc _tdd_t631 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t632 = {_TR_DK_LIST_PTR, &_tdd_t631, 0}; &_tdd_t632; })); }
#line 445 "src/ast.tr"
    { void* _cfn_t636 = (void*)((void*)List_ptr_new()); void* _cfo_t636 = (void*)(c->constraints); c->constraints = (List_ptr*)_cfn_t636; _tr_ar_coll(_cfo_t636, ({ static const _TrDropDesc _tdd_t634 = {_TR_DK_OBJ, 0, _trdrop_GenericConstraint}; static const _TrDropDesc _tdd_t635 = {_TR_DK_LIST_PTR, &_tdd_t634, 0}; &_tdd_t635; })); }
#line 446 "src/ast.tr"
    c->is_public = false;
#line 447 "src/ast.tr"
    c->is_class = true;
#line 448 "src/ast.tr"
    c->line = 0LL;
#line 449 "src/ast.tr"
    TrStr _sfo_t637 = c->docstring;
    c->docstring = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t637);
#line 450 "src/ast.tr"
    { void* _cfn_t639 = (void*)((void*)List_TrStr_new()); void* _cfo_t639 = (void*)(c->region_params); c->region_params = (List_TrStr*)_cfn_t639; _tr_ar_coll(_cfo_t639, ({ static const _TrDropDesc _tdd_t638 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t638; })); }
#line 451 "src/ast.tr"
    return c;
}

__attribute__((malloc,returns_nonnull,hot)) VariantDef* VariantDef_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 459 "src/ast.tr"
    VariantDef* v = ((VariantDef*)_tr_obj_alloc(sizeof(VariantDef)));
#line 460 "src/ast.tr"
    TrStr _sfo_t640 = v->name;
    v->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t640);
#line 461 "src/ast.tr"
    { void* _cfn_t643 = (void*)((void*)List_ptr_new()); void* _cfo_t643 = (void*)(v->fields); v->fields = (List_ptr*)_cfn_t643; _tr_ar_coll(_cfo_t643, ({ static const _TrDropDesc _tdd_t641 = {_TR_DK_OBJ, 0, _trdrop_Param}; static const _TrDropDesc _tdd_t642 = {_TR_DK_LIST_PTR, &_tdd_t641, 0}; &_tdd_t642; })); }
#line 462 "src/ast.tr"
    return v;
}

__attribute__((malloc,returns_nonnull,hot)) EnumDef* EnumDef_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 478 "src/ast.tr"
    EnumDef* e = ((EnumDef*)_tr_obj_alloc(sizeof(EnumDef)));
#line 479 "src/ast.tr"
    TrStr _sfo_t644 = e->name;
    e->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t644);
#line 480 "src/ast.tr"
    { void* _cfn_t646 = (void*)((void*)List_TrStr_new()); void* _cfo_t646 = (void*)(e->generics); e->generics = (List_TrStr*)_cfn_t646; _tr_ar_coll(_cfo_t646, ({ static const _TrDropDesc _tdd_t645 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t645; })); }
#line 481 "src/ast.tr"
    { void* _cfn_t648 = (void*)((void*)List_TrStr_new()); void* _cfo_t648 = (void*)(e->iface_names); e->iface_names = (List_TrStr*)_cfn_t648; _tr_ar_coll(_cfo_t648, ({ static const _TrDropDesc _tdd_t647 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t647; })); }
#line 482 "src/ast.tr"
    { void* _cfn_t651 = (void*)((void*)List_ptr_new()); void* _cfo_t651 = (void*)(e->variants); e->variants = (List_ptr*)_cfn_t651; _tr_ar_coll(_cfo_t651, ({ static const _TrDropDesc _tdd_t649 = {_TR_DK_OBJ, 0, _trdrop_VariantDef}; static const _TrDropDesc _tdd_t650 = {_TR_DK_LIST_PTR, &_tdd_t649, 0}; &_tdd_t650; })); }
#line 483 "src/ast.tr"
    { void* _cfn_t654 = (void*)((void*)List_ptr_new()); void* _cfo_t654 = (void*)(e->methods); e->methods = (List_ptr*)_cfn_t654; _tr_ar_coll(_cfo_t654, ({ static const _TrDropDesc _tdd_t652 = {_TR_DK_OBJ, 0, _trdrop_FunctionDef}; static const _TrDropDesc _tdd_t653 = {_TR_DK_LIST_PTR, &_tdd_t652, 0}; &_tdd_t653; })); }
#line 484 "src/ast.tr"
    { void* _cfn_t657 = (void*)((void*)List_ptr_new()); void* _cfo_t657 = (void*)(e->decorators); e->decorators = (List_ptr*)_cfn_t657; _tr_ar_coll(_cfo_t657, ({ static const _TrDropDesc _tdd_t655 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t656 = {_TR_DK_LIST_PTR, &_tdd_t655, 0}; &_tdd_t656; })); }
#line 485 "src/ast.tr"
    e->is_public = false;
#line 486 "src/ast.tr"
    e->line = 0LL;
#line 487 "src/ast.tr"
    { void* _cfn_t659 = (void*)((void*)List_TrStr_new()); void* _cfo_t659 = (void*)(e->region_params); e->region_params = (List_TrStr*)_cfn_t659; _tr_ar_coll(_cfo_t659, ({ static const _TrDropDesc _tdd_t658 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t658; })); }
#line 488 "src/ast.tr"
    return e;
}

__attribute__((malloc,returns_nonnull,hot)) InterfaceDef* InterfaceDef_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 502 "src/ast.tr"
    InterfaceDef* i = ((InterfaceDef*)_tr_obj_alloc(sizeof(InterfaceDef)));
#line 503 "src/ast.tr"
    TrStr _sfo_t660 = i->name;
    i->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t660);
#line 504 "src/ast.tr"
    { void* _cfn_t662 = (void*)((void*)List_TrStr_new()); void* _cfo_t662 = (void*)(i->generics); i->generics = (List_TrStr*)_cfn_t662; _tr_ar_coll(_cfo_t662, ({ static const _TrDropDesc _tdd_t661 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t661; })); }
#line 505 "src/ast.tr"
    { void* _cfn_t665 = (void*)((void*)List_ptr_new()); void* _cfo_t665 = (void*)(i->methods); i->methods = (List_ptr*)_cfn_t665; _tr_ar_coll(_cfo_t665, ({ static const _TrDropDesc _tdd_t663 = {_TR_DK_OBJ, 0, _trdrop_FunctionDef}; static const _TrDropDesc _tdd_t664 = {_TR_DK_LIST_PTR, &_tdd_t663, 0}; &_tdd_t664; })); }
#line 506 "src/ast.tr"
    i->is_public = false;
#line 507 "src/ast.tr"
    i->line = 0LL;
#line 508 "src/ast.tr"
    { void* _cfn_t668 = (void*)((void*)List_ptr_new()); void* _cfo_t668 = (void*)(i->decorators); i->decorators = (List_ptr*)_cfn_t668; _tr_ar_coll(_cfo_t668, ({ static const _TrDropDesc _tdd_t666 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t667 = {_TR_DK_LIST_PTR, &_tdd_t666, 0}; &_tdd_t667; })); }
#line 509 "src/ast.tr"
    { void* _cfn_t670 = (void*)((void*)List_TrStr_new()); void* _cfo_t670 = (void*)(i->region_params); i->region_params = (List_TrStr*)_cfn_t670; _tr_ar_coll(_cfo_t670, ({ static const _TrDropDesc _tdd_t669 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t669; })); }
#line 510 "src/ast.tr"
    return i;
}

__attribute__((malloc,returns_nonnull,hot)) ImportItem* ImportItem_init(TrStr name) {
#line 518 "src/ast.tr"
    ImportItem* it = ((ImportItem*)_tr_obj_alloc(sizeof(ImportItem)));
#line 519 "src/ast.tr"
    TrStr _sfo_t671 = it->name;
    it->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t671);
#line 520 "src/ast.tr"
    TrStr _sfo_t672 = it->alias;
    it->alias = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t672);
#line 521 "src/ast.tr"
    return it;
}

__attribute__((malloc,returns_nonnull,hot)) Program* Program_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 542 "src/ast.tr"
    Program* p = ((Program*)_tr_obj_alloc(sizeof(Program)));
#line 543 "src/ast.tr"
    { void* _cfn_t674 = (void*)((void*)List_ptr_new()); void* _cfo_t674 = (void*)(p->decls); p->decls = (List_ptr*)_cfn_t674; _tr_ar_coll(_cfo_t674, ({ static const _TrDropDesc _tdd_t673 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t673; })); }
#line 544 "src/ast.tr"
    return p;
}

__attribute__((hot)) void Program_push(Program* self, Decl* d) {
#line 547 "src/ast.tr"
    List_ptr_append(self->decls, d);
}

__attribute__((hot)) long long Program_len(Program* self) {
#line 550 "src/ast.tr"
    return self->decls->len;
}

__attribute__((hot)) Decl* Program_get(Program* self, long long i) {
#line 553 "src/ast.tr"
    return ((Decl*)List_ptr_get(self->decls, i));
}

__attribute__((hot)) TrStr unify_generic(AstType* pty, AstType* aty, TrStr gp) {
#line 561 "src/ast.tr"
    if (_tr_str_eqv((pty->name), (gp))) {
#line 562 "src/ast.tr"
        if (((_tr_str_eqv((aty->name), (_tr_str_lit_len("", 0LL))) || _tr_str_eqv((aty->name), (_tr_str_lit_len("void", 4LL)))) || _tr_str_eqv((aty->name), (gp)))) {
#line 562 "src/ast.tr"
            return _tr_str_lit_len("", 0LL);
        }
#line 563 "src/ast.tr"
        return _tr_str_retain(aty->name);
    }
#line 564 "src/ast.tr"
    if (((pty->args->len == 0LL) || (!_tr_str_eqv((pty->name), (aty->name))))) {
#line 564 "src/ast.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 565 "src/ast.tr"
    long long i = 0LL;
#line 566 "src/ast.tr"
    while (((i < pty->args->len) && (i < aty->args->len))) {
#line 567 "src/ast.tr"
        TrStr r = ({ __auto_type _ord_t675 = ((*((AstType**)List_ptr_get(pty->args, i)))); __auto_type _wr = (unify_generic(_ord_t675, (*((AstType**)List_ptr_get(aty->args, i))), gp)); _wr; });
#line 568 "src/ast.tr"
        if ((!_tr_str_eqv((r), (_tr_str_lit_len("", 0LL))))) {
#line 568 "src/ast.tr"
            TrStr _trret13 = _tr_str_retain(r);
            _tr_str_release(r);
            return _trret13;
        }
#line 569 "src/ast.tr"
        i = (i + 1LL);
        _tr_str_release(r);
    }
#line 570 "src/ast.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) bool type_mentions(AstType* ty, TrStr gp) {
#line 574 "src/ast.tr"
    if (_tr_str_eqv((ty->name), (gp))) {
#line 574 "src/ast.tr"
        return true;
    }
#line 575 "src/ast.tr"
    long long i = 0LL;
#line 576 "src/ast.tr"
    while ((i < ty->args->len)) {
#line 577 "src/ast.tr"
        if (type_mentions((*((AstType**)List_ptr_get(ty->args, i))), gp)) {
#line 577 "src/ast.tr"
            return true;
        }
#line 578 "src/ast.tr"
        i = (i + 1LL);
    }
#line 579 "src/ast.tr"
    return false;
}

__attribute__((hot)) void _dummy_instantiations() {
#line 582 "src/ast.tr"
    List_ptr* v1 = (void*)List_ptr_new();
#line 583 "src/ast.tr"
    List_ptr* v2 = (void*)List_ptr_new();
#line 584 "src/ast.tr"
    List_Pattern* v3 = (void*)List_Pattern_new();
#line 585 "src/ast.tr"
    List_ptr* v4 = (void*)List_ptr_new();
#line 586 "src/ast.tr"
    List_ptr* v5 = (void*)List_ptr_new();
#line 587 "src/ast.tr"
    List_ptr* v6 = (void*)List_ptr_new();
#line 588 "src/ast.tr"
    List_ptr* v7 = (void*)List_ptr_new();
#line 589 "src/ast.tr"
    List_ptr* v8 = (void*)List_ptr_new();
#line 590 "src/ast.tr"
    List_ptr* v9 = (void*)List_ptr_new();
#line 591 "src/ast.tr"
    List_ptr* v10 = (void*)List_ptr_new();
#line 592 "src/ast.tr"
    List_ptr* v11 = (void*)List_ptr_new();
#line 593 "src/ast.tr"
    List_ptr* v12 = (void*)List_ptr_new();
    List_ptr_free_obj(v4, _trdrop_ImportItem);
    List_ptr_free_obj(v5, _trdrop_Decorator);
    List_ptr_free_obj(v6, _trdrop_Param);
    List_ptr_free_obj(v7, _trdrop_VariantDef);
    List_ptr_free_obj(v8, _trdrop_FunctionDef);
    List_ptr_free_obj(v9, _trdrop_FieldDef);
    List_ptr_free(v1);
    List_ptr_free(v2);
    List_Pattern_free(v3);
    List_ptr_free(v10);
    List_ptr_free(v11);
    List_ptr_free(v12);
}

