#include "tauraro_types.h"


__attribute__((malloc,returns_nonnull,hot)) AstType* AstType_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 34 "src/ast.tr"
    AstType* t = ((AstType*)_tr_obj_alloc(sizeof(AstType)));
#line 35 "src/ast.tr"
    t->name = _tr_str_retain(name);
#line 36 "src/ast.tr"
    { void* _cfn_t628 = (void*)((void*)List_ptr_new()); void* _cfo_t628 = (void*)(t->args); t->args = (List_ptr*)_cfn_t628; _tr_ar_coll(_cfo_t628, ({ static const _TrDropDesc _tdd_t627 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t627; })); }
#line 37 "src/ast.tr"
    t->from_param = _tr_str_lit_len("", 0LL);
#line 38 "src/ast.tr"
    { void* _cfn_t630 = (void*)((void*)List_TrStr_new()); void* _cfo_t630 = (void*)(t->from_regions); t->from_regions = (List_TrStr*)_cfn_t630; _tr_ar_coll(_cfo_t630, ({ static const _TrDropDesc _tdd_t629 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t629; })); }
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
    { void* _cfn_t632 = (void*)((void*)List_ptr_new()); void* _cfo_t632 = (void*)(t->args); t->args = (List_ptr*)_cfn_t632; _tr_ar_coll(_cfo_t632, ({ static const _TrDropDesc _tdd_t631 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t631; })); }
#line 50 "src/ast.tr"
    List_ptr_append(t->args, arg);
#line 51 "src/ast.tr"
    t->from_param = _tr_str_lit_len("", 0LL);
#line 52 "src/ast.tr"
    { void* _cfn_t634 = (void*)((void*)List_TrStr_new()); void* _cfo_t634 = (void*)(t->from_regions); t->from_regions = (List_TrStr*)_cfn_t634; _tr_ar_coll(_cfo_t634, ({ static const _TrDropDesc _tdd_t633 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t633; })); }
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
    TrStr _sfo_t635 = g->target;
    g->target = _tr_str_retain(target);
    _tr_str_release(_sfo_t635);
#line 66 "src/ast.tr"
    { void* _cfn_t637 = (void*)((void*)List_ptr_new()); void* _cfo_t637 = (void*)(g->bounds); g->bounds = (List_ptr*)_cfn_t637; _tr_ar_coll(_cfo_t637, ({ static const _TrDropDesc _tdd_t636 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t636; })); }
#line 67 "src/ast.tr"
    return g;
}

__attribute__((malloc,returns_nonnull,hot)) Decorator* Decorator_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 77 "src/ast.tr"
    Decorator* d = ((Decorator*)_tr_obj_alloc(sizeof(Decorator)));
#line 78 "src/ast.tr"
    TrStr _sfo_t638 = d->name;
    d->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t638);
#line 79 "src/ast.tr"
    { void* _cfn_t640 = (void*)((void*)List_ptr_new()); void* _cfo_t640 = (void*)(d->args); d->args = (List_ptr*)_cfn_t640; _tr_ar_coll(_cfo_t640, ({ static const _TrDropDesc _tdd_t639 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t639; })); }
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
    { void* _cfn_t642 = (void*)((void*)List_ptr_new()); void* _cfo_t642 = (void*)(c->ifs); c->ifs = (List_ptr*)_cfn_t642; _tr_ar_coll(_cfo_t642, ({ static const _TrDropDesc _tdd_t641 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t641; })); }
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
    TrStr _sfo_t643 = p->text;
    p->text = _tr_str_retain(s);
    _tr_str_release(_sfo_t643);
#line 161 "src/ast.tr"
    p->text_len = blen;
#line 162 "src/ast.tr"
    p->expr = (Expr*)(0LL);
#line 163 "src/ast.tr"
    TrStr _sfo_t644 = p->fmt_spec;
    p->fmt_spec = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t644);
#line 164 "src/ast.tr"
    { void* _cfn_t646 = (void*)((void*)List_ptr_new()); void* _cfo_t646 = (void*)(p->spec_args); p->spec_args = (List_ptr*)_cfn_t646; _tr_ar_coll(_cfo_t646, ({ static const _TrDropDesc _tdd_t645 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t645; })); }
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
    TrStr _sfo_t647 = p->text;
    p->text = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t647);
#line 171 "src/ast.tr"
    p->text_len = 0LL;
#line 172 "src/ast.tr"
    p->expr = e;
#line 173 "src/ast.tr"
    TrStr _sfo_t648 = p->fmt_spec;
    p->fmt_spec = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t648);
#line 174 "src/ast.tr"
    { void* _cfn_t650 = (void*)((void*)List_ptr_new()); void* _cfo_t650 = (void*)(p->spec_args); p->spec_args = (List_ptr*)_cfn_t650; _tr_ar_coll(_cfo_t650, ({ static const _TrDropDesc _tdd_t649 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t649; })); }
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
    TrStr _sfo_t651 = p->text;
    p->text = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t651);
#line 181 "src/ast.tr"
    p->text_len = 0LL;
#line 182 "src/ast.tr"
    p->expr = e;
#line 183 "src/ast.tr"
    TrStr _sfo_t652 = p->fmt_spec;
    p->fmt_spec = _tr_str_retain(spec);
    _tr_str_release(_sfo_t652);
#line 184 "src/ast.tr"
    { void* _cfn_t654 = (void*)((void*)List_ptr_new()); void* _cfo_t654 = (void*)(p->spec_args); p->spec_args = (List_ptr*)_cfn_t654; _tr_ar_coll(_cfo_t654, ({ static const _TrDropDesc _tdd_t653 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t653; })); }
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
    { void* _cfn_t656 = (void*)((void*)List_ptr_new()); void* _cfo_t656 = (void*)(b->stmts); b->stmts = (List_ptr*)_cfn_t656; _tr_ar_coll(_cfo_t656, ({ static const _TrDropDesc _tdd_t655 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t655; })); }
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
    TrStr _sfo_t657 = p->name;
    p->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t657);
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
#line 383 "src/ast.tr"
    FunctionDef* f = ((FunctionDef*)_tr_obj_alloc(sizeof(FunctionDef)));
#line 384 "src/ast.tr"
    TrStr _sfo_t658 = f->name;
    f->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t658);
#line 385 "src/ast.tr"
    { void* _cfn_t660 = (void*)((void*)List_TrStr_new()); void* _cfo_t660 = (void*)(f->generics); f->generics = (List_TrStr*)_cfn_t660; _tr_ar_coll(_cfo_t660, ({ static const _TrDropDesc _tdd_t659 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t659; })); }
#line 386 "src/ast.tr"
    { void* _cfn_t663 = (void*)((void*)List_ptr_new()); void* _cfo_t663 = (void*)(f->params); f->params = (List_ptr*)_cfn_t663; _tr_ar_coll(_cfo_t663, ({ static const _TrDropDesc _tdd_t661 = {_TR_DK_OBJ, 0, _trdrop_Param}; static const _TrDropDesc _tdd_t662 = {_TR_DK_LIST_PTR, &_tdd_t661, 0}; &_tdd_t662; })); }
#line 387 "src/ast.tr"
    f->ret_ty = (AstType**)(0LL);
#line 388 "src/ast.tr"
    f->throws_ty = (AstType**)(0LL);
#line 389 "src/ast.tr"
    { void* _cfn_t666 = (void*)((void*)List_ptr_new()); void* _cfo_t666 = (void*)(f->decorators); f->decorators = (List_ptr*)_cfn_t666; _tr_ar_coll(_cfo_t666, ({ static const _TrDropDesc _tdd_t664 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t665 = {_TR_DK_LIST_PTR, &_tdd_t664, 0}; &_tdd_t665; })); }
#line 390 "src/ast.tr"
    { void* _cfn_t669 = (void*)((void*)List_ptr_new()); void* _cfo_t669 = (void*)(f->constraints); f->constraints = (List_ptr*)_cfn_t669; _tr_ar_coll(_cfo_t669, ({ static const _TrDropDesc _tdd_t667 = {_TR_DK_OBJ, 0, _trdrop_GenericConstraint}; static const _TrDropDesc _tdd_t668 = {_TR_DK_LIST_PTR, &_tdd_t667, 0}; &_tdd_t668; })); }
#line 391 "src/ast.tr"
    f->is_variadic = false;
#line 392 "src/ast.tr"
    f->is_async = false;
#line 393 "src/ast.tr"
    f->is_extern = false;
#line 394 "src/ast.tr"
    f->is_public = false;
#line 395 "src/ast.tr"
    f->is_export = false;
#line 396 "src/ast.tr"
    f->is_macro = false;
#line 397 "src/ast.tr"
    f->is_lib = false;
#line 398 "src/ast.tr"
    f->is_unsafe = false;
#line 399 "src/ast.tr"
    f->body = Block_init();
#line 400 "src/ast.tr"
    f->line = 0LL;
#line 401 "src/ast.tr"
    { void* _cfn_t671 = (void*)((void*)List_TrStr_new()); void* _cfo_t671 = (void*)(f->outlives_a); f->outlives_a = (List_TrStr*)_cfn_t671; _tr_ar_coll(_cfo_t671, ({ static const _TrDropDesc _tdd_t670 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t670; })); }
#line 402 "src/ast.tr"
    { void* _cfn_t673 = (void*)((void*)List_TrStr_new()); void* _cfo_t673 = (void*)(f->outlives_b); f->outlives_b = (List_TrStr*)_cfn_t673; _tr_ar_coll(_cfo_t673, ({ static const _TrDropDesc _tdd_t672 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t672; })); }
#line 403 "src/ast.tr"
    return f;
}

__attribute__((malloc,returns_nonnull,hot)) FieldDef* FieldDef_init(TrStr name, AstType** ty) {
#line 413 "src/ast.tr"
    FieldDef* fd = ((FieldDef*)_tr_obj_alloc(sizeof(FieldDef)));
#line 414 "src/ast.tr"
    TrStr _sfo_t674 = fd->name;
    fd->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t674);
#line 415 "src/ast.tr"
    fd->ty = ty;
#line 416 "src/ast.tr"
    fd->default_val = (Expr*)(0LL);
#line 417 "src/ast.tr"
    fd->is_public = false;
#line 418 "src/ast.tr"
    return fd;
}

__attribute__((malloc,returns_nonnull,hot)) ClassDef* ClassDef_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 438 "src/ast.tr"
    ClassDef* c = ((ClassDef*)_tr_obj_alloc(sizeof(ClassDef)));
#line 439 "src/ast.tr"
    TrStr _sfo_t675 = c->name;
    c->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t675);
#line 440 "src/ast.tr"
    { void* _cfn_t677 = (void*)((void*)List_TrStr_new()); void* _cfo_t677 = (void*)(c->generics); c->generics = (List_TrStr*)_cfn_t677; _tr_ar_coll(_cfo_t677, ({ static const _TrDropDesc _tdd_t676 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t676; })); }
#line 441 "src/ast.tr"
    { void* _cfn_t679 = (void*)((void*)List_TrStr_new()); void* _cfo_t679 = (void*)(c->base_classes); c->base_classes = (List_TrStr*)_cfn_t679; _tr_ar_coll(_cfo_t679, ({ static const _TrDropDesc _tdd_t678 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t678; })); }
#line 442 "src/ast.tr"
    { void* _cfn_t681 = (void*)((void*)List_TrStr_new()); void* _cfo_t681 = (void*)(c->iface_names); c->iface_names = (List_TrStr*)_cfn_t681; _tr_ar_coll(_cfo_t681, ({ static const _TrDropDesc _tdd_t680 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t680; })); }
#line 443 "src/ast.tr"
    { void* _cfn_t683 = (void*)((void*)List_ptr_new()); void* _cfo_t683 = (void*)(c->iface_targs); c->iface_targs = (List_ptr*)_cfn_t683; _tr_ar_coll(_cfo_t683, ({ static const _TrDropDesc _tdd_t682 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t682; })); }
#line 444 "src/ast.tr"
    { void* _cfn_t686 = (void*)((void*)List_ptr_new()); void* _cfo_t686 = (void*)(c->fields); c->fields = (List_ptr*)_cfn_t686; _tr_ar_coll(_cfo_t686, ({ static const _TrDropDesc _tdd_t684 = {_TR_DK_OBJ, 0, _trdrop_FieldDef}; static const _TrDropDesc _tdd_t685 = {_TR_DK_LIST_PTR, &_tdd_t684, 0}; &_tdd_t685; })); }
#line 445 "src/ast.tr"
    { void* _cfn_t689 = (void*)((void*)List_ptr_new()); void* _cfo_t689 = (void*)(c->methods); c->methods = (List_ptr*)_cfn_t689; _tr_ar_coll(_cfo_t689, ({ static const _TrDropDesc _tdd_t687 = {_TR_DK_OBJ, 0, _trdrop_FunctionDef}; static const _TrDropDesc _tdd_t688 = {_TR_DK_LIST_PTR, &_tdd_t687, 0}; &_tdd_t688; })); }
#line 446 "src/ast.tr"
    { void* _cfn_t692 = (void*)((void*)List_ptr_new()); void* _cfo_t692 = (void*)(c->decorators); c->decorators = (List_ptr*)_cfn_t692; _tr_ar_coll(_cfo_t692, ({ static const _TrDropDesc _tdd_t690 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t691 = {_TR_DK_LIST_PTR, &_tdd_t690, 0}; &_tdd_t691; })); }
#line 447 "src/ast.tr"
    { void* _cfn_t695 = (void*)((void*)List_ptr_new()); void* _cfo_t695 = (void*)(c->constraints); c->constraints = (List_ptr*)_cfn_t695; _tr_ar_coll(_cfo_t695, ({ static const _TrDropDesc _tdd_t693 = {_TR_DK_OBJ, 0, _trdrop_GenericConstraint}; static const _TrDropDesc _tdd_t694 = {_TR_DK_LIST_PTR, &_tdd_t693, 0}; &_tdd_t694; })); }
#line 448 "src/ast.tr"
    c->is_public = false;
#line 449 "src/ast.tr"
    c->is_class = true;
#line 450 "src/ast.tr"
    c->line = 0LL;
#line 451 "src/ast.tr"
    TrStr _sfo_t696 = c->docstring;
    c->docstring = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t696);
#line 452 "src/ast.tr"
    { void* _cfn_t698 = (void*)((void*)List_TrStr_new()); void* _cfo_t698 = (void*)(c->region_params); c->region_params = (List_TrStr*)_cfn_t698; _tr_ar_coll(_cfo_t698, ({ static const _TrDropDesc _tdd_t697 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t697; })); }
#line 453 "src/ast.tr"
    return c;
}

__attribute__((malloc,returns_nonnull,hot)) VariantDef* VariantDef_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 461 "src/ast.tr"
    VariantDef* v = ((VariantDef*)_tr_obj_alloc(sizeof(VariantDef)));
#line 462 "src/ast.tr"
    TrStr _sfo_t699 = v->name;
    v->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t699);
#line 463 "src/ast.tr"
    { void* _cfn_t702 = (void*)((void*)List_ptr_new()); void* _cfo_t702 = (void*)(v->fields); v->fields = (List_ptr*)_cfn_t702; _tr_ar_coll(_cfo_t702, ({ static const _TrDropDesc _tdd_t700 = {_TR_DK_OBJ, 0, _trdrop_Param}; static const _TrDropDesc _tdd_t701 = {_TR_DK_LIST_PTR, &_tdd_t700, 0}; &_tdd_t701; })); }
#line 464 "src/ast.tr"
    return v;
}

__attribute__((malloc,returns_nonnull,hot)) EnumDef* EnumDef_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 480 "src/ast.tr"
    EnumDef* e = ((EnumDef*)_tr_obj_alloc(sizeof(EnumDef)));
#line 481 "src/ast.tr"
    TrStr _sfo_t703 = e->name;
    e->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t703);
#line 482 "src/ast.tr"
    { void* _cfn_t705 = (void*)((void*)List_TrStr_new()); void* _cfo_t705 = (void*)(e->generics); e->generics = (List_TrStr*)_cfn_t705; _tr_ar_coll(_cfo_t705, ({ static const _TrDropDesc _tdd_t704 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t704; })); }
#line 483 "src/ast.tr"
    { void* _cfn_t707 = (void*)((void*)List_TrStr_new()); void* _cfo_t707 = (void*)(e->iface_names); e->iface_names = (List_TrStr*)_cfn_t707; _tr_ar_coll(_cfo_t707, ({ static const _TrDropDesc _tdd_t706 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t706; })); }
#line 484 "src/ast.tr"
    { void* _cfn_t710 = (void*)((void*)List_ptr_new()); void* _cfo_t710 = (void*)(e->variants); e->variants = (List_ptr*)_cfn_t710; _tr_ar_coll(_cfo_t710, ({ static const _TrDropDesc _tdd_t708 = {_TR_DK_OBJ, 0, _trdrop_VariantDef}; static const _TrDropDesc _tdd_t709 = {_TR_DK_LIST_PTR, &_tdd_t708, 0}; &_tdd_t709; })); }
#line 485 "src/ast.tr"
    { void* _cfn_t713 = (void*)((void*)List_ptr_new()); void* _cfo_t713 = (void*)(e->methods); e->methods = (List_ptr*)_cfn_t713; _tr_ar_coll(_cfo_t713, ({ static const _TrDropDesc _tdd_t711 = {_TR_DK_OBJ, 0, _trdrop_FunctionDef}; static const _TrDropDesc _tdd_t712 = {_TR_DK_LIST_PTR, &_tdd_t711, 0}; &_tdd_t712; })); }
#line 486 "src/ast.tr"
    { void* _cfn_t716 = (void*)((void*)List_ptr_new()); void* _cfo_t716 = (void*)(e->decorators); e->decorators = (List_ptr*)_cfn_t716; _tr_ar_coll(_cfo_t716, ({ static const _TrDropDesc _tdd_t714 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t715 = {_TR_DK_LIST_PTR, &_tdd_t714, 0}; &_tdd_t715; })); }
#line 487 "src/ast.tr"
    e->is_public = false;
#line 488 "src/ast.tr"
    e->line = 0LL;
#line 489 "src/ast.tr"
    { void* _cfn_t718 = (void*)((void*)List_TrStr_new()); void* _cfo_t718 = (void*)(e->region_params); e->region_params = (List_TrStr*)_cfn_t718; _tr_ar_coll(_cfo_t718, ({ static const _TrDropDesc _tdd_t717 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t717; })); }
#line 490 "src/ast.tr"
    return e;
}

__attribute__((malloc,returns_nonnull,hot)) InterfaceDef* InterfaceDef_init(TrStr name) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 504 "src/ast.tr"
    InterfaceDef* i = ((InterfaceDef*)_tr_obj_alloc(sizeof(InterfaceDef)));
#line 505 "src/ast.tr"
    TrStr _sfo_t719 = i->name;
    i->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t719);
#line 506 "src/ast.tr"
    { void* _cfn_t721 = (void*)((void*)List_TrStr_new()); void* _cfo_t721 = (void*)(i->generics); i->generics = (List_TrStr*)_cfn_t721; _tr_ar_coll(_cfo_t721, ({ static const _TrDropDesc _tdd_t720 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t720; })); }
#line 507 "src/ast.tr"
    { void* _cfn_t724 = (void*)((void*)List_ptr_new()); void* _cfo_t724 = (void*)(i->methods); i->methods = (List_ptr*)_cfn_t724; _tr_ar_coll(_cfo_t724, ({ static const _TrDropDesc _tdd_t722 = {_TR_DK_OBJ, 0, _trdrop_FunctionDef}; static const _TrDropDesc _tdd_t723 = {_TR_DK_LIST_PTR, &_tdd_t722, 0}; &_tdd_t723; })); }
#line 508 "src/ast.tr"
    i->is_public = false;
#line 509 "src/ast.tr"
    i->line = 0LL;
#line 510 "src/ast.tr"
    { void* _cfn_t727 = (void*)((void*)List_ptr_new()); void* _cfo_t727 = (void*)(i->decorators); i->decorators = (List_ptr*)_cfn_t727; _tr_ar_coll(_cfo_t727, ({ static const _TrDropDesc _tdd_t725 = {_TR_DK_OBJ, 0, _trdrop_Decorator}; static const _TrDropDesc _tdd_t726 = {_TR_DK_LIST_PTR, &_tdd_t725, 0}; &_tdd_t726; })); }
#line 511 "src/ast.tr"
    { void* _cfn_t729 = (void*)((void*)List_TrStr_new()); void* _cfo_t729 = (void*)(i->region_params); i->region_params = (List_TrStr*)_cfn_t729; _tr_ar_coll(_cfo_t729, ({ static const _TrDropDesc _tdd_t728 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t728; })); }
#line 512 "src/ast.tr"
    return i;
}

__attribute__((malloc,returns_nonnull,hot)) ImportItem* ImportItem_init(TrStr name) {
#line 520 "src/ast.tr"
    ImportItem* it = ((ImportItem*)_tr_obj_alloc(sizeof(ImportItem)));
#line 521 "src/ast.tr"
    TrStr _sfo_t730 = it->name;
    it->name = _tr_str_retain(name);
    _tr_str_release(_sfo_t730);
#line 522 "src/ast.tr"
    TrStr _sfo_t731 = it->alias;
    it->alias = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t731);
#line 523 "src/ast.tr"
    return it;
}

__attribute__((malloc,returns_nonnull,hot)) Program* Program_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 544 "src/ast.tr"
    Program* p = ((Program*)_tr_obj_alloc(sizeof(Program)));
#line 545 "src/ast.tr"
    { void* _cfn_t733 = (void*)((void*)List_ptr_new()); void* _cfo_t733 = (void*)(p->decls); p->decls = (List_ptr*)_cfn_t733; _tr_ar_coll(_cfo_t733, ({ static const _TrDropDesc _tdd_t732 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t732; })); }
#line 546 "src/ast.tr"
    return p;
}

__attribute__((hot)) void Program_push(Program* self, Decl* d) {
#line 549 "src/ast.tr"
    List_ptr_append(self->decls, d);
}

__attribute__((hot)) long long Program_len(Program* self) {
#line 552 "src/ast.tr"
    return self->decls->len;
}

__attribute__((hot)) Decl* Program_get(Program* self, long long i) {
#line 555 "src/ast.tr"
    return ((Decl*)List_ptr_get(self->decls, i));
}

__attribute__((hot)) TrStr unify_generic(AstType* pty, AstType* aty, TrStr gp) {
#line 563 "src/ast.tr"
    if (_tr_str_eqv((pty->name), (gp))) {
#line 564 "src/ast.tr"
        if (((_tr_str_eqv((aty->name), (_tr_str_lit_len("", 0LL))) || _tr_str_eqv((aty->name), (_tr_str_lit_len("void", 4LL)))) || _tr_str_eqv((aty->name), (gp)))) {
#line 564 "src/ast.tr"
            return _tr_str_lit_len("", 0LL);
        }
#line 565 "src/ast.tr"
        return _tr_str_retain(aty->name);
    }
#line 566 "src/ast.tr"
    if (((pty->args->len == 0LL) || (!_tr_str_eqv((pty->name), (aty->name))))) {
#line 566 "src/ast.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 567 "src/ast.tr"
    long long i = 0LL;
#line 568 "src/ast.tr"
    while (((i < pty->args->len) && (i < aty->args->len))) {
#line 569 "src/ast.tr"
        TrStr r = ({ __auto_type _ord_t734 = ((*((AstType**)List_ptr_get(pty->args, i)))); __auto_type _wr = (unify_generic(_ord_t734, (*((AstType**)List_ptr_get(aty->args, i))), gp)); _wr; });
#line 570 "src/ast.tr"
        if ((!_tr_str_eqv((r), (_tr_str_lit_len("", 0LL))))) {
#line 570 "src/ast.tr"
            TrStr _trret13 = _tr_str_retain(r);
            _tr_str_release(r);
            return _trret13;
        }
#line 571 "src/ast.tr"
        i = (i + 1LL);
        _tr_str_release(r);
    }
#line 572 "src/ast.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) bool type_mentions(AstType* ty, TrStr gp) {
#line 576 "src/ast.tr"
    if (_tr_str_eqv((ty->name), (gp))) {
#line 576 "src/ast.tr"
        return true;
    }
#line 577 "src/ast.tr"
    long long i = 0LL;
#line 578 "src/ast.tr"
    while ((i < ty->args->len)) {
#line 579 "src/ast.tr"
        if (type_mentions((*((AstType**)List_ptr_get(ty->args, i))), gp)) {
#line 579 "src/ast.tr"
            return true;
        }
#line 580 "src/ast.tr"
        i = (i + 1LL);
    }
#line 581 "src/ast.tr"
    return false;
}

__attribute__((hot)) void _dummy_instantiations() {
#line 584 "src/ast.tr"
    List_ptr* v1 = (void*)List_ptr_new();
#line 585 "src/ast.tr"
    List_ptr* v2 = (void*)List_ptr_new();
#line 586 "src/ast.tr"
    List_Pattern* v3 = (void*)List_Pattern_new();
#line 587 "src/ast.tr"
    List_ptr* v4 = (void*)List_ptr_new();
#line 588 "src/ast.tr"
    List_ptr* v5 = (void*)List_ptr_new();
#line 589 "src/ast.tr"
    List_ptr* v6 = (void*)List_ptr_new();
#line 590 "src/ast.tr"
    List_ptr* v7 = (void*)List_ptr_new();
#line 591 "src/ast.tr"
    List_ptr* v8 = (void*)List_ptr_new();
#line 592 "src/ast.tr"
    List_ptr* v9 = (void*)List_ptr_new();
#line 593 "src/ast.tr"
    List_ptr* v10 = (void*)List_ptr_new();
#line 594 "src/ast.tr"
    List_ptr* v11 = (void*)List_ptr_new();
#line 595 "src/ast.tr"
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

