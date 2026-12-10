#include "tauraro_types.h"


__attribute__((malloc,returns_nonnull,hot)) AstType* AstType_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 35 "src/ast.tr"
    AstType* t = ((AstType*)_tr_obj_alloc(sizeof(AstType)));
#line 36 "src/ast.tr"
    t->name = _tr_str_retain(name);
#line 37 "src/ast.tr"
    { void* _cfn_t621 = (void*)((void*)List_ptr_new()); void* _cfo_t621 = (void*)(t->args); t->args = (List_ptr*)_cfn_t621; _tr_ar_coll(_cfo_t621, ({ static const _TrDropDesc _tdd_t620 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t620; })); }
#line 38 "src/ast.tr"
    t->from_param = _tr_str_lit_len("", 0LL);
#line 39 "src/ast.tr"
    { void* _cfn_t623 = (void*)((void*)List_TrStr_new()); void* _cfo_t623 = (void*)(t->from_regions); t->from_regions = (List_TrStr*)_cfn_t623; _tr_ar_coll(_cfo_t623, ({ static const _TrDropDesc _tdd_t622 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t622; })); }
#line 40 "src/ast.tr"
    t->from_index = (-1LL);
#line 41 "src/ast.tr"
    t->is_borrow = false;
#line 42 "src/ast.tr"
    t->is_mut_borrow = false;
#line 43 "src/ast.tr"
    t->is_unique = false;
#line 44 "src/ast.tr"
    t->array_size = 0LL;
#line 45 "src/ast.tr"
    t->is_throws = false;
#line 46 "src/ast.tr"
    return t;
}

__attribute__((hot)) AstType* AstType_init_generic(TrStr name, AstType** arg) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 49 "src/ast.tr"
    AstType* t = ((AstType*)_tr_obj_alloc(sizeof(AstType)));
#line 50 "src/ast.tr"
    t->name = _tr_str_retain(name);
#line 51 "src/ast.tr"
    { void* _cfn_t625 = (void*)((void*)List_ptr_new()); void* _cfo_t625 = (void*)(t->args); t->args = (List_ptr*)_cfn_t625; _tr_ar_coll(_cfo_t625, ({ static const _TrDropDesc _tdd_t624 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t624; })); }
#line 52 "src/ast.tr"
    List_ptr_append(t->args, arg);
#line 53 "src/ast.tr"
    t->from_param = _tr_str_lit_len("", 0LL);
#line 54 "src/ast.tr"
    { void* _cfn_t627 = (void*)((void*)List_TrStr_new()); void* _cfo_t627 = (void*)(t->from_regions); t->from_regions = (List_TrStr*)_cfn_t627; _tr_ar_coll(_cfo_t627, ({ static const _TrDropDesc _tdd_t626 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t626; })); }
#line 55 "src/ast.tr"
    t->from_index = (-1LL);
#line 56 "src/ast.tr"
    t->is_borrow = false;
#line 57 "src/ast.tr"
    t->is_mut_borrow = false;
#line 58 "src/ast.tr"
    t->is_unique = false;
#line 59 "src/ast.tr"
    return t;
}

__attribute__((malloc,returns_nonnull,hot)) GenericConstraint* GenericConstraint_init(TrStr target) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 67 "src/ast.tr"
    GenericConstraint* g = ((GenericConstraint*)_tr_obj_alloc(sizeof(GenericConstraint)));
#line 68 "src/ast.tr"
    TrStr _sfo_t628 = g->target;
    g->target = _tr_str_retain(target);
    _tr_str_release(_sfo_t628);
#line 69 "src/ast.tr"
    { void* _cfn_t630 = (void*)((void*)List_ptr_new()); void* _cfo_t630 = (void*)(g->bounds); g->bounds = (List_ptr*)_cfn_t630; _tr_ar_coll(_cfo_t630, ({ static const _TrDropDesc _tdd_t629 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t629; })); }
#line 70 "src/ast.tr"
    return g;
}

__attribute__((malloc,returns_nonnull,hot)) Decorator* Decorator_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 80 "src/ast.tr"
    Decorator* d = ((Decorator*)_tr_obj_alloc(sizeof(Decorator)));
#line 81 "src/ast.tr"
    TrStr _sfo_t631 = d->name;
    d->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t631);
#line 82 "src/ast.tr"
    { void* _cfn_t633 = (void*)((void*)List_ptr_new()); void* _cfo_t633 = (void*)(d->args); d->args = (List_ptr*)_cfn_t633; _tr_ar_coll(_cfo_t633, ({ static const _TrDropDesc _tdd_t632 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t632; })); }
#line 83 "src/ast.tr"
    return d;
}

__attribute__((malloc,returns_nonnull,hot)) Comprehension* Comprehension_init(TrStr target, Expr* iter) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 115 "src/ast.tr"
    Comprehension* c = ((Comprehension*)_tr_obj_alloc(sizeof(Comprehension)));
#line 116 "src/ast.tr"
    c->target = _tr_str_retain(target);
#line 117 "src/ast.tr"
    c->iter = iter;
#line 118 "src/ast.tr"
    { void* _cfn_t635 = (void*)((void*)List_ptr_new()); void* _cfo_t635 = (void*)(c->ifs); c->ifs = (List_ptr*)_cfn_t635; _tr_ar_coll(_cfo_t635, ({ static const _TrDropDesc _tdd_t634 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t634; })); }
#line 119 "src/ast.tr"
    c->is_async = false;
#line 120 "src/ast.tr"
    return c;
}

__attribute__((malloc,returns_nonnull,hot)) CatchClause* CatchClause_init(TrStr err_name, Block** body) {
#line 129 "src/ast.tr"
    CatchClause* c = ((CatchClause*)_tr_obj_alloc(sizeof(CatchClause)));
#line 130 "src/ast.tr"
    c->err_name = _tr_str_retain(err_name);
#line 131 "src/ast.tr"
    c->err_type = (AstType**)(0LL);
#line 132 "src/ast.tr"
    c->body = body;
#line 133 "src/ast.tr"
    return c;
}

__attribute__((malloc,returns_nonnull,hot)) MatchArm* MatchArm_init(Pattern pat, Block** body) {
#line 143 "src/ast.tr"
    MatchArm* a = ((MatchArm*)_tr_obj_alloc(sizeof(MatchArm)));
#line 144 "src/ast.tr"
    a->pat = pat;
#line 145 "src/ast.tr"
    a->guard = (Expr*)(0LL);
#line 146 "src/ast.tr"
    a->body = body;
#line 147 "src/ast.tr"
    return a;
}

__attribute__((hot)) FStringPart* FStringPart_init_text(TrStr s, long long blen) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 161 "src/ast.tr"
    FStringPart* p = ((FStringPart*)_tr_obj_alloc(sizeof(FStringPart)));
#line 162 "src/ast.tr"
    p->is_expr = false;
#line 163 "src/ast.tr"
    TrStr _sfo_t636 = p->text;
    p->text = _tr_str_retain(s);
    _tr_str_release(_sfo_t636);
#line 164 "src/ast.tr"
    p->text_len = blen;
#line 165 "src/ast.tr"
    p->expr = (Expr*)(0LL);
#line 166 "src/ast.tr"
    TrStr _sfo_t637 = p->fmt_spec;
    p->fmt_spec = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t637);
#line 167 "src/ast.tr"
    { void* _cfn_t639 = (void*)((void*)List_ptr_new()); void* _cfo_t639 = (void*)(p->spec_args); p->spec_args = (List_ptr*)_cfn_t639; _tr_ar_coll(_cfo_t639, ({ static const _TrDropDesc _tdd_t638 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t638; })); }
#line 168 "src/ast.tr"
    return p;
}

__attribute__((hot)) FStringPart* FStringPart_init_expr(Expr* e) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 171 "src/ast.tr"
    FStringPart* p = ((FStringPart*)_tr_obj_alloc(sizeof(FStringPart)));
#line 172 "src/ast.tr"
    p->is_expr = true;
#line 173 "src/ast.tr"
    TrStr _sfo_t640 = p->text;
    p->text = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t640);
#line 174 "src/ast.tr"
    p->text_len = 0LL;
#line 175 "src/ast.tr"
    p->expr = e;
#line 176 "src/ast.tr"
    TrStr _sfo_t641 = p->fmt_spec;
    p->fmt_spec = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t641);
#line 177 "src/ast.tr"
    { void* _cfn_t643 = (void*)((void*)List_ptr_new()); void* _cfo_t643 = (void*)(p->spec_args); p->spec_args = (List_ptr*)_cfn_t643; _tr_ar_coll(_cfo_t643, ({ static const _TrDropDesc _tdd_t642 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t642; })); }
#line 178 "src/ast.tr"
    return p;
}

__attribute__((hot)) FStringPart* FStringPart_init_expr_fmt(Expr* e, TrStr spec) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 181 "src/ast.tr"
    FStringPart* p = ((FStringPart*)_tr_obj_alloc(sizeof(FStringPart)));
#line 182 "src/ast.tr"
    p->is_expr = true;
#line 183 "src/ast.tr"
    TrStr _sfo_t644 = p->text;
    p->text = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t644);
#line 184 "src/ast.tr"
    p->text_len = 0LL;
#line 185 "src/ast.tr"
    p->expr = e;
#line 186 "src/ast.tr"
    TrStr _sfo_t645 = p->fmt_spec;
    p->fmt_spec = _tr_str_retain(spec);
    _tr_str_release(_sfo_t645);
#line 187 "src/ast.tr"
    { void* _cfn_t647 = (void*)((void*)List_ptr_new()); void* _cfo_t647 = (void*)(p->spec_args); p->spec_args = (List_ptr*)_cfn_t647; _tr_ar_coll(_cfo_t647, ({ static const _TrDropDesc _tdd_t646 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t646; })); }
#line 188 "src/ast.tr"
    return p;
}

__attribute__((hot)) ChanSelectArm* ChanSelectArm_init_recv(Expr* chan, TrStr var, Block* body) {
#line 260 "src/ast.tr"
    ChanSelectArm* a = ((ChanSelectArm*)_tr_obj_alloc(sizeof(ChanSelectArm)));
#line 261 "src/ast.tr"
    a->kind = 0LL;
#line 261 "src/ast.tr"
    a->chan_expr = chan;
#line 261 "src/ast.tr"
    a->val_expr = (Expr*)(0LL);
#line 262 "src/ast.tr"
    a->var_name = _tr_str_retain(var);
#line 262 "src/ast.tr"
    a->timeout_ms = (Expr*)(0LL);
#line 262 "src/ast.tr"
    a->body = body;
#line 263 "src/ast.tr"
    return a;
}

__attribute__((hot)) ChanSelectArm* ChanSelectArm_init_send(Expr* chan, Expr* val, Block* body) {
#line 265 "src/ast.tr"
    ChanSelectArm* a = ((ChanSelectArm*)_tr_obj_alloc(sizeof(ChanSelectArm)));
#line 266 "src/ast.tr"
    a->kind = 1LL;
#line 266 "src/ast.tr"
    a->chan_expr = chan;
#line 266 "src/ast.tr"
    a->val_expr = val;
#line 267 "src/ast.tr"
    a->var_name = _tr_str_lit_len("", 0LL);
#line 267 "src/ast.tr"
    a->timeout_ms = (Expr*)(0LL);
#line 267 "src/ast.tr"
    a->body = body;
#line 268 "src/ast.tr"
    return a;
}

__attribute__((hot)) ChanSelectArm* ChanSelectArm_init_timeout(Expr* ms, Block* body) {
#line 270 "src/ast.tr"
    ChanSelectArm* a = ((ChanSelectArm*)_tr_obj_alloc(sizeof(ChanSelectArm)));
#line 271 "src/ast.tr"
    a->kind = 2LL;
#line 271 "src/ast.tr"
    a->chan_expr = (Expr*)(0LL);
#line 271 "src/ast.tr"
    a->val_expr = (Expr*)(0LL);
#line 272 "src/ast.tr"
    a->var_name = _tr_str_lit_len("", 0LL);
#line 272 "src/ast.tr"
    a->timeout_ms = ms;
#line 272 "src/ast.tr"
    a->body = body;
#line 273 "src/ast.tr"
    return a;
}

__attribute__((hot)) ChanSelectArm* ChanSelectArm_init_default(Block* body) {
#line 275 "src/ast.tr"
    ChanSelectArm* a = ((ChanSelectArm*)_tr_obj_alloc(sizeof(ChanSelectArm)));
#line 276 "src/ast.tr"
    a->kind = 3LL;
#line 276 "src/ast.tr"
    a->chan_expr = (Expr*)(0LL);
#line 276 "src/ast.tr"
    a->val_expr = (Expr*)(0LL);
#line 277 "src/ast.tr"
    a->var_name = _tr_str_lit_len("", 0LL);
#line 277 "src/ast.tr"
    a->timeout_ms = (Expr*)(0LL);
#line 277 "src/ast.tr"
    a->body = body;
#line 278 "src/ast.tr"
    return a;
}

__attribute__((malloc,returns_nonnull,hot)) Block* Block_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 317 "src/ast.tr"
    Block* b = ((Block*)_tr_obj_alloc(sizeof(Block)));
#line 318 "src/ast.tr"
    { void* _cfn_t649 = (void*)((void*)List_ptr_new()); void* _cfo_t649 = (void*)(b->stmts); b->stmts = (List_ptr*)_cfn_t649; _tr_ar_coll(_cfo_t649, ({ static const _TrDropDesc _tdd_t648 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t648; })); }
#line 319 "src/ast.tr"
    return b;
}

__attribute__((hot)) void Block_push(Block* self, Stmt* s) {
#line 322 "src/ast.tr"
    List_ptr_append(self->stmts, s);
}

__attribute__((hot)) long long Block_len(Block* self) {
#line 325 "src/ast.tr"
    return self->stmts->len;
}

__attribute__((hot)) Stmt* Block_get(Block* self, long long i) {
#line 328 "src/ast.tr"
    return ((Stmt*)List_ptr_get(self->stmts, i));
}

__attribute__((malloc,returns_nonnull,hot)) ElifClause* ElifClause_init(Expr* cond, Block** body) {
#line 336 "src/ast.tr"
    ElifClause* c = ((ElifClause*)_tr_obj_alloc(sizeof(ElifClause)));
#line 337 "src/ast.tr"
    c->cond = cond;
#line 338 "src/ast.tr"
    c->body = body;
#line 339 "src/ast.tr"
    return c;
}

__attribute__((malloc,returns_nonnull,hot)) Param* Param_init(TrStr name, AstType** ty) {
#line 352 "src/ast.tr"
    Param* p = ((Param*)_tr_obj_alloc(sizeof(Param)));
#line 353 "src/ast.tr"
    TrStr _sfo_t650 = p->name;
    p->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t650);
#line 354 "src/ast.tr"
    p->ty = ty;
#line 355 "src/ast.tr"
    p->is_ref = false;
#line 356 "src/ast.tr"
    p->is_mut_ref = false;
#line 357 "src/ast.tr"
    p->is_variadic = false;
#line 358 "src/ast.tr"
    return p;
}

__attribute__((malloc,returns_nonnull,hot)) FunctionDef* FunctionDef_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 386 "src/ast.tr"
    FunctionDef* f = ((FunctionDef*)_tr_obj_alloc(sizeof(FunctionDef)));
#line 387 "src/ast.tr"
    f->name = _tr_str_retain(name);
#line 388 "src/ast.tr"
    { void* _cfn_t652 = (void*)((void*)List_TrStr_new()); void* _cfo_t652 = (void*)(f->generics); f->generics = (List_TrStr*)_cfn_t652; _tr_ar_coll(_cfo_t652, ({ static const _TrDropDesc _tdd_t651 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t651; })); }
#line 389 "src/ast.tr"
    { void* _cfn_t655 = (void*)((void*)List_ptr_new()); void* _cfo_t655 = (void*)(f->params); f->params = (List_ptr*)_cfn_t655; _tr_ar_coll(_cfo_t655, ({ static const _TrDropDesc _tdd_t653 = {_TR_DK_OBJ, 0, _trdrop_Param}; static const _TrDropDesc _tdd_t654 = {_TR_DK_LIST_PTR, &_tdd_t653, 0}; &_tdd_t654; })); }
#line 390 "src/ast.tr"
    f->ret_ty = (AstType**)(0LL);
#line 391 "src/ast.tr"
    f->throws_ty = (AstType**)(0LL);
#line 392 "src/ast.tr"
    { void* _cfn_t658 = (void*)((void*)List_ptr_new()); void* _cfo_t658 = (void*)(f->decorators); f->decorators = (List_ptr*)_cfn_t658; _tr_ar_coll(_cfo_t658, ({ static const _TrDropDesc _tdd_t656 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t657 = {_TR_DK_LIST_PTR, &_tdd_t656, 0}; &_tdd_t657; })); }
#line 393 "src/ast.tr"
    { void* _cfn_t661 = (void*)((void*)List_ptr_new()); void* _cfo_t661 = (void*)(f->constraints); f->constraints = (List_ptr*)_cfn_t661; _tr_ar_coll(_cfo_t661, ({ static const _TrDropDesc _tdd_t659 = {_TR_DK_OBJ, 0, _trdrop_GenericConstraint}; static const _TrDropDesc _tdd_t660 = {_TR_DK_LIST_PTR, &_tdd_t659, 0}; &_tdd_t660; })); }
#line 394 "src/ast.tr"
    f->is_variadic = false;
#line 395 "src/ast.tr"
    f->is_async = false;
#line 396 "src/ast.tr"
    f->is_extern = false;
#line 397 "src/ast.tr"
    f->is_public = false;
#line 398 "src/ast.tr"
    f->is_export = false;
#line 399 "src/ast.tr"
    f->is_macro = false;
#line 400 "src/ast.tr"
    f->is_lib = false;
#line 401 "src/ast.tr"
    f->is_unsafe = false;
#line 402 "src/ast.tr"
    f->body = Block_init();
#line 403 "src/ast.tr"
    f->line = 0LL;
#line 404 "src/ast.tr"
    { void* _cfn_t663 = (void*)((void*)List_TrStr_new()); void* _cfo_t663 = (void*)(f->outlives_a); f->outlives_a = (List_TrStr*)_cfn_t663; _tr_ar_coll(_cfo_t663, ({ static const _TrDropDesc _tdd_t662 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t662; })); }
#line 405 "src/ast.tr"
    { void* _cfn_t665 = (void*)((void*)List_TrStr_new()); void* _cfo_t665 = (void*)(f->outlives_b); f->outlives_b = (List_TrStr*)_cfn_t665; _tr_ar_coll(_cfo_t665, ({ static const _TrDropDesc _tdd_t664 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t664; })); }
#line 406 "src/ast.tr"
    return f;
}

__attribute__((malloc,returns_nonnull,hot)) FieldDef* FieldDef_init(TrStr name, AstType** ty) {
#line 416 "src/ast.tr"
    FieldDef* fd = ((FieldDef*)_tr_obj_alloc(sizeof(FieldDef)));
#line 417 "src/ast.tr"
    TrStr _sfo_t666 = fd->name;
    fd->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t666);
#line 418 "src/ast.tr"
    fd->ty = ty;
#line 419 "src/ast.tr"
    fd->default_val = (Expr*)(0LL);
#line 420 "src/ast.tr"
    fd->is_public = false;
#line 421 "src/ast.tr"
    return fd;
}

__attribute__((malloc,returns_nonnull,hot)) ClassDef* ClassDef_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 441 "src/ast.tr"
    ClassDef* c = ((ClassDef*)_tr_obj_alloc(sizeof(ClassDef)));
#line 442 "src/ast.tr"
    TrStr _sfo_t667 = c->name;
    c->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t667);
#line 443 "src/ast.tr"
    { void* _cfn_t669 = (void*)((void*)List_TrStr_new()); void* _cfo_t669 = (void*)(c->generics); c->generics = (List_TrStr*)_cfn_t669; _tr_ar_coll(_cfo_t669, ({ static const _TrDropDesc _tdd_t668 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t668; })); }
#line 444 "src/ast.tr"
    { void* _cfn_t671 = (void*)((void*)List_TrStr_new()); void* _cfo_t671 = (void*)(c->base_classes); c->base_classes = (List_TrStr*)_cfn_t671; _tr_ar_coll(_cfo_t671, ({ static const _TrDropDesc _tdd_t670 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t670; })); }
#line 445 "src/ast.tr"
    { void* _cfn_t673 = (void*)((void*)List_TrStr_new()); void* _cfo_t673 = (void*)(c->iface_names); c->iface_names = (List_TrStr*)_cfn_t673; _tr_ar_coll(_cfo_t673, ({ static const _TrDropDesc _tdd_t672 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t672; })); }
#line 446 "src/ast.tr"
    { void* _cfn_t675 = (void*)((void*)List_ptr_new()); void* _cfo_t675 = (void*)(c->iface_targs); c->iface_targs = (List_ptr*)_cfn_t675; _tr_ar_coll(_cfo_t675, ({ static const _TrDropDesc _tdd_t674 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t674; })); }
#line 447 "src/ast.tr"
    { void* _cfn_t678 = (void*)((void*)List_ptr_new()); void* _cfo_t678 = (void*)(c->fields); c->fields = (List_ptr*)_cfn_t678; _tr_ar_coll(_cfo_t678, ({ static const _TrDropDesc _tdd_t676 = {_TR_DK_OBJ, 0, _trdrop_FieldDef}; static const _TrDropDesc _tdd_t677 = {_TR_DK_LIST_PTR, &_tdd_t676, 0}; &_tdd_t677; })); }
#line 448 "src/ast.tr"
    { void* _cfn_t680 = (void*)((void*)List_ptr_new()); void* _cfo_t680 = (void*)(c->methods); c->methods = (List_ptr*)_cfn_t680; _tr_ar_coll(_cfo_t680, ({ static const _TrDropDesc _tdd_t679 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t679; })); }
#line 449 "src/ast.tr"
    { void* _cfn_t683 = (void*)((void*)List_ptr_new()); void* _cfo_t683 = (void*)(c->decorators); c->decorators = (List_ptr*)_cfn_t683; _tr_ar_coll(_cfo_t683, ({ static const _TrDropDesc _tdd_t681 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t682 = {_TR_DK_LIST_PTR, &_tdd_t681, 0}; &_tdd_t682; })); }
#line 450 "src/ast.tr"
    { void* _cfn_t686 = (void*)((void*)List_ptr_new()); void* _cfo_t686 = (void*)(c->constraints); c->constraints = (List_ptr*)_cfn_t686; _tr_ar_coll(_cfo_t686, ({ static const _TrDropDesc _tdd_t684 = {_TR_DK_OBJ, 0, _trdrop_GenericConstraint}; static const _TrDropDesc _tdd_t685 = {_TR_DK_LIST_PTR, &_tdd_t684, 0}; &_tdd_t685; })); }
#line 451 "src/ast.tr"
    c->is_public = false;
#line 452 "src/ast.tr"
    c->is_class = true;
#line 453 "src/ast.tr"
    c->line = 0LL;
#line 454 "src/ast.tr"
    TrStr _sfo_t687 = c->docstring;
    c->docstring = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t687);
#line 455 "src/ast.tr"
    { void* _cfn_t689 = (void*)((void*)List_TrStr_new()); void* _cfo_t689 = (void*)(c->region_params); c->region_params = (List_TrStr*)_cfn_t689; _tr_ar_coll(_cfo_t689, ({ static const _TrDropDesc _tdd_t688 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t688; })); }
#line 456 "src/ast.tr"
    return c;
}

__attribute__((malloc,returns_nonnull,hot)) VariantDef* VariantDef_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 464 "src/ast.tr"
    VariantDef* v = ((VariantDef*)_tr_obj_alloc(sizeof(VariantDef)));
#line 465 "src/ast.tr"
    TrStr _sfo_t690 = v->name;
    v->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t690);
#line 466 "src/ast.tr"
    { void* _cfn_t693 = (void*)((void*)List_ptr_new()); void* _cfo_t693 = (void*)(v->fields); v->fields = (List_ptr*)_cfn_t693; _tr_ar_coll(_cfo_t693, ({ static const _TrDropDesc _tdd_t691 = {_TR_DK_OBJ, 0, _trdrop_Param}; static const _TrDropDesc _tdd_t692 = {_TR_DK_LIST_PTR, &_tdd_t691, 0}; &_tdd_t692; })); }
#line 467 "src/ast.tr"
    return v;
}

__attribute__((malloc,returns_nonnull,hot)) EnumDef* EnumDef_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 483 "src/ast.tr"
    EnumDef* e = ((EnumDef*)_tr_obj_alloc(sizeof(EnumDef)));
#line 484 "src/ast.tr"
    TrStr _sfo_t694 = e->name;
    e->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t694);
#line 485 "src/ast.tr"
    { void* _cfn_t696 = (void*)((void*)List_TrStr_new()); void* _cfo_t696 = (void*)(e->generics); e->generics = (List_TrStr*)_cfn_t696; _tr_ar_coll(_cfo_t696, ({ static const _TrDropDesc _tdd_t695 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t695; })); }
#line 486 "src/ast.tr"
    { void* _cfn_t698 = (void*)((void*)List_TrStr_new()); void* _cfo_t698 = (void*)(e->iface_names); e->iface_names = (List_TrStr*)_cfn_t698; _tr_ar_coll(_cfo_t698, ({ static const _TrDropDesc _tdd_t697 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t697; })); }
#line 487 "src/ast.tr"
    { void* _cfn_t701 = (void*)((void*)List_ptr_new()); void* _cfo_t701 = (void*)(e->variants); e->variants = (List_ptr*)_cfn_t701; _tr_ar_coll(_cfo_t701, ({ static const _TrDropDesc _tdd_t699 = {_TR_DK_OBJ, 0, _trdrop_VariantDef}; static const _TrDropDesc _tdd_t700 = {_TR_DK_LIST_PTR, &_tdd_t699, 0}; &_tdd_t700; })); }
#line 488 "src/ast.tr"
    { void* _cfn_t703 = (void*)((void*)List_ptr_new()); void* _cfo_t703 = (void*)(e->methods); e->methods = (List_ptr*)_cfn_t703; _tr_ar_coll(_cfo_t703, ({ static const _TrDropDesc _tdd_t702 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t702; })); }
#line 489 "src/ast.tr"
    { void* _cfn_t706 = (void*)((void*)List_ptr_new()); void* _cfo_t706 = (void*)(e->decorators); e->decorators = (List_ptr*)_cfn_t706; _tr_ar_coll(_cfo_t706, ({ static const _TrDropDesc _tdd_t704 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t705 = {_TR_DK_LIST_PTR, &_tdd_t704, 0}; &_tdd_t705; })); }
#line 490 "src/ast.tr"
    e->is_public = false;
#line 491 "src/ast.tr"
    e->line = 0LL;
#line 492 "src/ast.tr"
    { void* _cfn_t708 = (void*)((void*)List_TrStr_new()); void* _cfo_t708 = (void*)(e->region_params); e->region_params = (List_TrStr*)_cfn_t708; _tr_ar_coll(_cfo_t708, ({ static const _TrDropDesc _tdd_t707 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t707; })); }
#line 493 "src/ast.tr"
    return e;
}

__attribute__((malloc,returns_nonnull,hot)) InterfaceDef* InterfaceDef_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 507 "src/ast.tr"
    InterfaceDef* i = ((InterfaceDef*)_tr_obj_alloc(sizeof(InterfaceDef)));
#line 508 "src/ast.tr"
    TrStr _sfo_t709 = i->name;
    i->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t709);
#line 509 "src/ast.tr"
    { void* _cfn_t711 = (void*)((void*)List_TrStr_new()); void* _cfo_t711 = (void*)(i->generics); i->generics = (List_TrStr*)_cfn_t711; _tr_ar_coll(_cfo_t711, ({ static const _TrDropDesc _tdd_t710 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t710; })); }
#line 510 "src/ast.tr"
    { void* _cfn_t713 = (void*)((void*)List_ptr_new()); void* _cfo_t713 = (void*)(i->methods); i->methods = (List_ptr*)_cfn_t713; _tr_ar_coll(_cfo_t713, ({ static const _TrDropDesc _tdd_t712 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t712; })); }
#line 511 "src/ast.tr"
    i->is_public = false;
#line 512 "src/ast.tr"
    i->line = 0LL;
#line 513 "src/ast.tr"
    { void* _cfn_t716 = (void*)((void*)List_ptr_new()); void* _cfo_t716 = (void*)(i->decorators); i->decorators = (List_ptr*)_cfn_t716; _tr_ar_coll(_cfo_t716, ({ static const _TrDropDesc _tdd_t714 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t715 = {_TR_DK_LIST_PTR, &_tdd_t714, 0}; &_tdd_t715; })); }
#line 514 "src/ast.tr"
    { void* _cfn_t718 = (void*)((void*)List_TrStr_new()); void* _cfo_t718 = (void*)(i->region_params); i->region_params = (List_TrStr*)_cfn_t718; _tr_ar_coll(_cfo_t718, ({ static const _TrDropDesc _tdd_t717 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t717; })); }
#line 515 "src/ast.tr"
    return i;
}

__attribute__((malloc,returns_nonnull,hot)) ImportItem* ImportItem_init(TrStr name) {
#line 523 "src/ast.tr"
    ImportItem* it = ((ImportItem*)_tr_obj_alloc(sizeof(ImportItem)));
#line 524 "src/ast.tr"
    TrStr _sfo_t719 = it->name;
    it->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t719);
#line 525 "src/ast.tr"
    TrStr _sfo_t720 = it->alias;
    it->alias = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t720);
#line 526 "src/ast.tr"
    return it;
}

__attribute__((malloc,returns_nonnull,hot)) Program* Program_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 547 "src/ast.tr"
    Program* p = ((Program*)_tr_obj_alloc(sizeof(Program)));
#line 548 "src/ast.tr"
    { void* _cfn_t722 = (void*)((void*)List_ptr_new()); void* _cfo_t722 = (void*)(p->decls); p->decls = (List_ptr*)_cfn_t722; _tr_ar_coll(_cfo_t722, ({ static const _TrDropDesc _tdd_t721 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t721; })); }
#line 549 "src/ast.tr"
    return p;
}

__attribute__((hot)) void Program_push(Program* self, Decl* d) {
#line 552 "src/ast.tr"
    List_ptr_append(self->decls, d);
}

__attribute__((hot)) long long Program_len(Program* self) {
#line 555 "src/ast.tr"
    return self->decls->len;
}

__attribute__((hot)) Decl* Program_get(Program* self, long long i) {
#line 558 "src/ast.tr"
    return ((Decl*)List_ptr_get(self->decls, i));
}

__attribute__((hot)) TrStr unify_generic(AstType* pty, AstType* aty, TrStr gp) {
#line 566 "src/ast.tr"
    if (_tr_str_eqv((pty->name), (gp))) {
#line 567 "src/ast.tr"
        if (((_tr_str_eqv((aty->name), (_tr_str_lit_len("", 0LL))) || _tr_str_eqv((aty->name), (_tr_str_lit_len("void", 4LL)))) || _tr_str_eqv((aty->name), (gp)))) {
#line 567 "src/ast.tr"
            return _tr_str_lit_len("", 0LL);
        }
#line 568 "src/ast.tr"
        return _tr_str_retain(aty->name);
    }
#line 569 "src/ast.tr"
    if (((pty->args->len == 0LL) || (!_tr_str_eqv((pty->name), (aty->name))))) {
#line 569 "src/ast.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 570 "src/ast.tr"
    long long i = 0LL;
#line 571 "src/ast.tr"
    while (((i < pty->args->len) && (i < aty->args->len))) {
#line 572 "src/ast.tr"
        TrStr r = ({ __auto_type _ord_t723 = ((*((AstType**)List_ptr_get(pty->args, i)))); __auto_type _wr = (unify_generic(_ord_t723, (*((AstType**)List_ptr_get(aty->args, i))), gp)); _wr; });
#line 573 "src/ast.tr"
        if ((!_tr_str_eqv((r), (_tr_str_lit_len("", 0LL))))) {
#line 573 "src/ast.tr"
            TrStr _trret13 = _tr_str_retain(r);
            _tr_str_release(r);
            return _trret13;
        }
#line 574 "src/ast.tr"
        i = (i + 1LL);
        _tr_str_release(r);
    }
#line 575 "src/ast.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) bool type_mentions(AstType* ty, TrStr gp) {
#line 579 "src/ast.tr"
    if (_tr_str_eqv((ty->name), (gp))) {
#line 579 "src/ast.tr"
        return true;
    }
#line 580 "src/ast.tr"
    long long i = 0LL;
#line 581 "src/ast.tr"
    while ((i < ty->args->len)) {
#line 582 "src/ast.tr"
        if (type_mentions((*((AstType**)List_ptr_get(ty->args, i))), gp)) {
#line 582 "src/ast.tr"
            return true;
        }
#line 583 "src/ast.tr"
        i = (i + 1LL);
    }
#line 584 "src/ast.tr"
    return false;
}

__attribute__((hot)) void _dummy_instantiations() {
#line 587 "src/ast.tr"
    List_ptr* v1 = (void*)List_ptr_new();
#line 588 "src/ast.tr"
    List_ptr* v2 = (void*)List_ptr_new();
#line 589 "src/ast.tr"
    List_Pattern* v3 = (void*)List_Pattern_new();
#line 590 "src/ast.tr"
    List_ptr* v4 = (void*)List_ptr_new();
#line 591 "src/ast.tr"
    List_ptr* v5 = (void*)List_ptr_new();
#line 592 "src/ast.tr"
    List_ptr* v6 = (void*)List_ptr_new();
#line 593 "src/ast.tr"
    List_ptr* v7 = (void*)List_ptr_new();
#line 594 "src/ast.tr"
    List_ptr* v8 = (void*)List_ptr_new();
#line 595 "src/ast.tr"
    List_ptr* v9 = (void*)List_ptr_new();
#line 596 "src/ast.tr"
    List_ptr* v10 = (void*)List_ptr_new();
#line 597 "src/ast.tr"
    List_ptr* v11 = (void*)List_ptr_new();
#line 598 "src/ast.tr"
    List_ptr* v12 = (void*)List_ptr_new();
    List_ptr_free_obj(v4, _trdrop_ImportItem);
    List_ptr_free_obj(v5, _trdrop_Decorator);
    List_ptr_free_obj(v6, _trdrop_Param);
    List_ptr_free_obj(v7, _trdrop_VariantDef);
    List_ptr_free(v8);
    List_ptr_free_obj(v9, _trdrop_FieldDef);
    List_ptr_free(v1);
    List_ptr_free(v2);
    List_Pattern_free(v3);
    List_ptr_free(v10);
    List_ptr_free(v11);
    List_ptr_free(v12);
}

