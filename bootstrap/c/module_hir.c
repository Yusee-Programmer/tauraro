#include "tauraro_types.h"


__attribute__((malloc,returns_nonnull,hot)) HirFStringPart* HirFStringPart_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 80 "src/hir.tr"
    HirFStringPart* p = ((HirFStringPart*)_tr_obj_alloc(sizeof(HirFStringPart)));
#line 81 "src/hir.tr"
    p->is_expr = false;
#line 82 "src/hir.tr"
    TrStr _sfo_t1754 = p->text;
    p->text = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t1754);
#line 83 "src/hir.tr"
    p->text_len = 0LL;
#line 84 "src/hir.tr"
    p->expr = (HirExpr*)(0LL);
#line 85 "src/hir.tr"
    TrStr _sfo_t1755 = p->fmt_spec;
    p->fmt_spec = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t1755);
#line 86 "src/hir.tr"
    { void* _cfn_t1757 = (void*)((void*)List_ptr_new()); void* _cfo_t1757 = (void*)(p->spec_args); p->spec_args = (List_ptr*)_cfn_t1757; _tr_ar_coll(_cfo_t1757, ({ static const _TrDropDesc _tdd_t1756 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1756; })); }
#line 87 "src/hir.tr"
    return p;
}

__attribute__((malloc,returns_nonnull,hot)) HirMatchArm* HirMatchArm_init(Pattern pat, HirBlock* body) {
#line 98 "src/hir.tr"
    HirMatchArm* a = ((HirMatchArm*)_tr_obj_alloc(sizeof(HirMatchArm)));
#line 99 "src/hir.tr"
    a->pat = pat;
#line 100 "src/hir.tr"
    HirBlock* _cltmp_t1758 = _tr_obj_retain(body);
    _tr_obj_release(a->body, _trdrop_HirBlock);
    a->body = _cltmp_t1758;
#line 101 "src/hir.tr"
    a->guard = (HirExpr*)(0LL);
#line 102 "src/hir.tr"
    return a;
}

__attribute__((malloc,returns_nonnull,hot)) HirBlock* HirBlock_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 152 "src/hir.tr"
    HirBlock* b = ((HirBlock*)_tr_obj_alloc(sizeof(HirBlock)));
#line 153 "src/hir.tr"
    { void* _cfn_t1760 = (void*)((void*)List_ptr_new()); void* _cfo_t1760 = (void*)(b->stmts); b->stmts = (List_ptr*)_cfn_t1760; _tr_ar_coll(_cfo_t1760, ({ static const _TrDropDesc _tdd_t1759 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1759; })); }
#line 154 "src/hir.tr"
    return b;
}

__attribute__((hot)) void HirBlock_push(HirBlock* self, HirStmt* s) {
#line 157 "src/hir.tr"
    List_ptr_append(self->stmts, s);
}

__attribute__((malloc,returns_nonnull,hot)) HirProgram* HirProgram_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 255 "src/hir.tr"
    HirProgram* p = ((HirProgram*)_tr_obj_alloc(sizeof(HirProgram)));
#line 256 "src/hir.tr"
    { void* _cfn_t1763 = (void*)((void*)List_ptr_new()); void* _cfo_t1763 = (void*)(p->functions); p->functions = (List_ptr*)_cfn_t1763; _tr_ar_coll(_cfo_t1763, ({ static const _TrDropDesc _tdd_t1761 = {_TR_DK_OBJ, 0, _trdrop_HirFunction}; static const _TrDropDesc _tdd_t1762 = {_TR_DK_LIST_PTR, &_tdd_t1761, 0}; &_tdd_t1762; })); }
#line 257 "src/hir.tr"
    { void* _cfn_t1766 = (void*)((void*)List_ptr_new()); void* _cfo_t1766 = (void*)(p->classes); p->classes = (List_ptr*)_cfn_t1766; _tr_ar_coll(_cfo_t1766, ({ static const _TrDropDesc _tdd_t1764 = {_TR_DK_OBJ, 0, _trdrop_HirClass}; static const _TrDropDesc _tdd_t1765 = {_TR_DK_LIST_PTR, &_tdd_t1764, 0}; &_tdd_t1765; })); }
#line 258 "src/hir.tr"
    { void* _cfn_t1769 = (void*)((void*)List_ptr_new()); void* _cfo_t1769 = (void*)(p->enums); p->enums = (List_ptr*)_cfn_t1769; _tr_ar_coll(_cfo_t1769, ({ static const _TrDropDesc _tdd_t1767 = {_TR_DK_OBJ, 0, _trdrop_HirEnum}; static const _TrDropDesc _tdd_t1768 = {_TR_DK_LIST_PTR, &_tdd_t1767, 0}; &_tdd_t1768; })); }
#line 259 "src/hir.tr"
    { void* _cfn_t1772 = (void*)((void*)List_ptr_new()); void* _cfo_t1772 = (void*)(p->interfaces); p->interfaces = (List_ptr*)_cfn_t1772; _tr_ar_coll(_cfo_t1772, ({ static const _TrDropDesc _tdd_t1770 = {_TR_DK_OBJ, 0, _trdrop_HirInterface}; static const _TrDropDesc _tdd_t1771 = {_TR_DK_LIST_PTR, &_tdd_t1770, 0}; &_tdd_t1771; })); }
#line 260 "src/hir.tr"
    { void* _cfn_t1774 = (void*)((void*)List_ptr_new()); void* _cfo_t1774 = (void*)(p->top_level_stmts); p->top_level_stmts = (List_ptr*)_cfn_t1774; _tr_ar_coll(_cfo_t1774, ({ static const _TrDropDesc _tdd_t1773 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1773; })); }
#line 261 "src/hir.tr"
    { void* _cfn_t1777 = (void*)((void*)List_ptr_new()); void* _cfo_t1777 = (void*)(p->extern_funcs); p->extern_funcs = (List_ptr*)_cfn_t1777; _tr_ar_coll(_cfo_t1777, ({ static const _TrDropDesc _tdd_t1775 = {_TR_DK_OBJ, 0, _trdrop_HirFunction}; static const _TrDropDesc _tdd_t1776 = {_TR_DK_LIST_PTR, &_tdd_t1775, 0}; &_tdd_t1776; })); }
#line 262 "src/hir.tr"
    { void* _cfn_t1780 = (void*)((void*)List_ptr_new()); void* _cfo_t1780 = (void*)(p->decorator_defs); p->decorator_defs = (List_ptr*)_cfn_t1780; _tr_ar_coll(_cfo_t1780, ({ static const _TrDropDesc _tdd_t1778 = {_TR_DK_OBJ, 0, _trdrop_HirFunction}; static const _TrDropDesc _tdd_t1779 = {_TR_DK_LIST_PTR, &_tdd_t1778, 0}; &_tdd_t1779; })); }
#line 263 "src/hir.tr"
    { void* _cfn_t1782 = (void*)((void*)List_TrStr_new()); void* _cfo_t1782 = (void*)(p->type_alias_names); p->type_alias_names = (List_TrStr*)_cfn_t1782; _tr_ar_coll(_cfo_t1782, ({ static const _TrDropDesc _tdd_t1781 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1781; })); }
#line 264 "src/hir.tr"
    { void* _cfn_t1784 = (void*)((void*)List_ptr_new()); void* _cfo_t1784 = (void*)(p->type_alias_types); p->type_alias_types = (List_ptr*)_cfn_t1784; _tr_ar_coll(_cfo_t1784, ({ static const _TrDropDesc _tdd_t1783 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1783; })); }
#line 265 "src/hir.tr"
    { void* _cfn_t1786 = (void*)((void*)List_TrStr_new()); void* _cfo_t1786 = (void*)(p->borrow_params); p->borrow_params = (List_TrStr*)_cfn_t1786; _tr_ar_coll(_cfo_t1786, ({ static const _TrDropDesc _tdd_t1785 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1785; })); }
#line 266 "src/hir.tr"
    return p;
}

__attribute__((hot)) HirExpr* box_hirexpr(HirExpr e) {
#line 271 "src/hir.tr"
    { /* unsafe block */
#line 272 "src/hir.tr"
        HirExpr* p = ((HirExpr*)_tr_c_calloc((size_t)(1LL), sizeof(HirExpr)));
#line 273 "src/hir.tr"
        (*p = e);
#line 274 "src/hir.tr"
        return p;
    }
}

__attribute__((hot)) HirStmt* box_hirstmt(HirStmt s) {
#line 277 "src/hir.tr"
    { /* unsafe block */
#line 278 "src/hir.tr"
        HirStmt* p = ((HirStmt*)_tr_c_calloc((size_t)(1LL), sizeof(HirStmt)));
#line 279 "src/hir.tr"
        (*p = s);
#line 280 "src/hir.tr"
        return p;
    }
}

__attribute__((hot)) AstType* hir_expr_type(HirExpr* e) {
#line 283 "src/hir.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 283 "src/hir.tr"
        return AstType_init(_tr_str_lit_len("void", 4LL));
    }
#line 284 "src/hir.tr"
    __auto_type _t1787 = (*e);
    if (_t1787.tag == HirExpr_ELitInt) {
        __auto_type ty = _t1787.data.ELitInt.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_ELitFloat) {
        __auto_type ty = _t1787.data.ELitFloat.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_ELitStr) {
        __auto_type ty = _t1787.data.ELitStr.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_ELitBytes) {
        __auto_type ty = _t1787.data.ELitBytes.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_ERawStr) {
        __auto_type ty = _t1787.data.ERawStr.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_ELitChar) {
        __auto_type ty = _t1787.data.ELitChar.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_ELitBool) {
        __auto_type ty = _t1787.data.ELitBool.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_ELitNone) {
        __auto_type ty = _t1787.data.ELitNone.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_EIdent) {
        __auto_type ty = _t1787.data.EIdent.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_EBinOp) {
        __auto_type ty = _t1787.data.EBinOp.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_EUnaryOp) {
        __auto_type ty = _t1787.data.EUnaryOp.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_ECall) {
        __auto_type ty = _t1787.data.ECall.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_EMethodCall) {
        __auto_type ty = _t1787.data.EMethodCall.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_EPropAccess) {
        __auto_type ty = _t1787.data.EPropAccess.ty;
#line 302 "src/hir.tr"
        if ((_tr_str_eqv((ty->name), (_tr_str_lit_len("Bits", 4LL))) && (ty->args->len > 0LL))) {
#line 302 "src/hir.tr"
            return (*((AstType**)List_ptr_get(ty->args, 0LL)));
        }
#line 303 "src/hir.tr"
        return ty;
    } else if (_t1787.tag == HirExpr_EIndex) {
        __auto_type ty = _t1787.data.EIndex.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_ECast) {
        __auto_type ty = _t1787.data.ECast.target_ty;
        return ty;
    } else if (_t1787.tag == HirExpr_EFString) {
        __auto_type ty = _t1787.data.EFString.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_ETryExpr) {
        __auto_type ty = _t1787.data.ETryExpr.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_EClosure) {
        __auto_type _cl_ps = _t1787.data.EClosure.params;
__auto_type _cl_ret = _t1787.data.EClosure.ret_ty;
#line 312 "src/hir.tr"
        AstType* _clt = AstType_init(_tr_str_lit_len("def", 3LL));
#line 313 "src/hir.tr"
        long long _cli = 0LL;
#line 314 "src/hir.tr"
        while ((_cli < _cl_ps->len)) {
#line 315 "src/hir.tr"
            { /* unsafe block */
#line 316 "src/hir.tr"
                AstType** _clp = ((AstType**)_tr_c_calloc((size_t)(1LL), sizeof(AstType*)));
#line 317 "src/hir.tr"
                (*_clp = ((HirParam*)List_ptr_get(_cl_ps, _cli))->ty);
#line 318 "src/hir.tr"
                List_ptr_append(_clt->args, _clp);
            }
#line 319 "src/hir.tr"
            _cli = (_cli + 1LL);
        }
#line 320 "src/hir.tr"
        { /* unsafe block */
#line 321 "src/hir.tr"
            AstType** _clrp = ((AstType**)_tr_c_calloc((size_t)(1LL), sizeof(AstType*)));
#line 322 "src/hir.tr"
            (*_clrp = _cl_ret);
#line 323 "src/hir.tr"
            List_ptr_append(_clt->args, _clrp);
        }
#line 324 "src/hir.tr"
        return _clt;
    } else if (_t1787.tag == HirExpr_ESuperMethodCall) {
        __auto_type ty = _t1787.data.ESuperMethodCall.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_ESuperPropAccess) {
        __auto_type ty = _t1787.data.ESuperPropAccess.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_EList) {
        __auto_type ty = _t1787.data.EList.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_ESet) {
        __auto_type ty = _t1787.data.ESet.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_EDict) {
        __auto_type ty = _t1787.data.EDict.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_ETuple) {
        __auto_type ty = _t1787.data.ETuple.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_EListComp) {
        __auto_type ty = _t1787.data.EListComp.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_EGeneratorExpr) {
        __auto_type ty = _t1787.data.EGeneratorExpr.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_ESlice) {
        __auto_type ty = _t1787.data.ESlice.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_EAwait) {
        __auto_type ty = _t1787.data.EAwait.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_EAwaitTimeout) {
        __auto_type ty = _t1787.data.EAwaitTimeout.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_EYield) {
        __auto_type ty = _t1787.data.EYield.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_ETry) {
        __auto_type ty = _t1787.data.ETry.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_ERange) {
        __auto_type ty = _t1787.data.ERange.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_ESizeOf) {
        __auto_type ty = _t1787.data.ESizeOf.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_EIfElse) {
        __auto_type ty = _t1787.data.EIfElse.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_EDo) {
        __auto_type ty = _t1787.data.EDo.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_EMatchExpr) {
        __auto_type ty = _t1787.data.EMatchExpr.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_ELoop) {
        __auto_type ty = _t1787.data.ELoop.ty;
        return ty;
    } else if (_t1787.tag == HirExpr_EWhileExpr) {
        __auto_type ty = _t1787.data.EWhileExpr.ty;
        return ty;
    } else if (1) {
        __auto_type _ = _t1787;
#line 346 "src/hir.tr"
        /* pass */
    }
#line 347 "src/hir.tr"
    return AstType_init(_tr_str_lit_len("void", 4LL));
}

__attribute__((hot)) long long _tr_str_len(TrStr s) {
#line 350 "src/hir.tr"
    { /* unsafe block */
#line 351 "src/hir.tr"
        char* p = ((char*)(_tr_strz(s)));
#line 352 "src/hir.tr"
        long long i = 0LL;
#line 353 "src/hir.tr"
        while ((((long long)((*_TR_PTR_OFF(p, i)))) != 0LL)) {
#line 354 "src/hir.tr"
            i = (i + 1LL);
        }
#line 355 "src/hir.tr"
        return i;
    }
}

