#include "tauraro_types.h"


__attribute__((malloc,returns_nonnull,hot)) HirFStringPart* HirFStringPart_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 80 "src/hir.tr"
    HirFStringPart* p = ((HirFStringPart*)_tr_obj_alloc(sizeof(HirFStringPart)));
#line 81 "src/hir.tr"
    p->is_expr = false;
#line 82 "src/hir.tr"
    TrStr _sfo_t1785 = p->text;
    p->text = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t1785);
#line 83 "src/hir.tr"
    p->text_len = 0LL;
#line 84 "src/hir.tr"
    p->expr = (HirExpr*)(0LL);
#line 85 "src/hir.tr"
    TrStr _sfo_t1786 = p->fmt_spec;
    p->fmt_spec = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t1786);
#line 86 "src/hir.tr"
    { void* _cfn_t1788 = (void*)((void*)List_ptr_new()); void* _cfo_t1788 = (void*)(p->spec_args); p->spec_args = (List_ptr*)_cfn_t1788; _tr_ar_coll(_cfo_t1788, ({ static const _TrDropDesc _tdd_t1787 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1787; })); }
#line 87 "src/hir.tr"
    return p;
}

__attribute__((malloc,returns_nonnull,hot)) HirMatchArm* HirMatchArm_init(Pattern pat, HirBlock* body) {
#line 98 "src/hir.tr"
    HirMatchArm* a = ((HirMatchArm*)_tr_obj_alloc(sizeof(HirMatchArm)));
#line 99 "src/hir.tr"
    a->pat = pat;
#line 100 "src/hir.tr"
    HirBlock* _cltmp_t1789 = _tr_obj_retain(body);
    _tr_obj_release(a->body, _trdrop_HirBlock);
    a->body = _cltmp_t1789;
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
    { void* _cfn_t1791 = (void*)((void*)List_ptr_new()); void* _cfo_t1791 = (void*)(b->stmts); b->stmts = (List_ptr*)_cfn_t1791; _tr_ar_coll(_cfo_t1791, ({ static const _TrDropDesc _tdd_t1790 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1790; })); }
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
    { void* _cfn_t1794 = (void*)((void*)List_ptr_new()); void* _cfo_t1794 = (void*)(p->functions); p->functions = (List_ptr*)_cfn_t1794; _tr_ar_coll(_cfo_t1794, ({ static const _TrDropDesc _tdd_t1792 = {_TR_DK_OBJ, 0, _trdrop_HirFunction}; static const _TrDropDesc _tdd_t1793 = {_TR_DK_LIST_PTR, &_tdd_t1792, 0}; &_tdd_t1793; })); }
#line 257 "src/hir.tr"
    { void* _cfn_t1797 = (void*)((void*)List_ptr_new()); void* _cfo_t1797 = (void*)(p->classes); p->classes = (List_ptr*)_cfn_t1797; _tr_ar_coll(_cfo_t1797, ({ static const _TrDropDesc _tdd_t1795 = {_TR_DK_OBJ, 0, _trdrop_HirClass}; static const _TrDropDesc _tdd_t1796 = {_TR_DK_LIST_PTR, &_tdd_t1795, 0}; &_tdd_t1796; })); }
#line 258 "src/hir.tr"
    { void* _cfn_t1800 = (void*)((void*)List_ptr_new()); void* _cfo_t1800 = (void*)(p->enums); p->enums = (List_ptr*)_cfn_t1800; _tr_ar_coll(_cfo_t1800, ({ static const _TrDropDesc _tdd_t1798 = {_TR_DK_OBJ, 0, _trdrop_HirEnum}; static const _TrDropDesc _tdd_t1799 = {_TR_DK_LIST_PTR, &_tdd_t1798, 0}; &_tdd_t1799; })); }
#line 259 "src/hir.tr"
    { void* _cfn_t1803 = (void*)((void*)List_ptr_new()); void* _cfo_t1803 = (void*)(p->interfaces); p->interfaces = (List_ptr*)_cfn_t1803; _tr_ar_coll(_cfo_t1803, ({ static const _TrDropDesc _tdd_t1801 = {_TR_DK_OBJ, 0, _trdrop_HirInterface}; static const _TrDropDesc _tdd_t1802 = {_TR_DK_LIST_PTR, &_tdd_t1801, 0}; &_tdd_t1802; })); }
#line 260 "src/hir.tr"
    { void* _cfn_t1805 = (void*)((void*)List_ptr_new()); void* _cfo_t1805 = (void*)(p->top_level_stmts); p->top_level_stmts = (List_ptr*)_cfn_t1805; _tr_ar_coll(_cfo_t1805, ({ static const _TrDropDesc _tdd_t1804 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1804; })); }
#line 261 "src/hir.tr"
    { void* _cfn_t1808 = (void*)((void*)List_ptr_new()); void* _cfo_t1808 = (void*)(p->extern_funcs); p->extern_funcs = (List_ptr*)_cfn_t1808; _tr_ar_coll(_cfo_t1808, ({ static const _TrDropDesc _tdd_t1806 = {_TR_DK_OBJ, 0, _trdrop_HirFunction}; static const _TrDropDesc _tdd_t1807 = {_TR_DK_LIST_PTR, &_tdd_t1806, 0}; &_tdd_t1807; })); }
#line 262 "src/hir.tr"
    { void* _cfn_t1811 = (void*)((void*)List_ptr_new()); void* _cfo_t1811 = (void*)(p->decorator_defs); p->decorator_defs = (List_ptr*)_cfn_t1811; _tr_ar_coll(_cfo_t1811, ({ static const _TrDropDesc _tdd_t1809 = {_TR_DK_OBJ, 0, _trdrop_HirFunction}; static const _TrDropDesc _tdd_t1810 = {_TR_DK_LIST_PTR, &_tdd_t1809, 0}; &_tdd_t1810; })); }
#line 263 "src/hir.tr"
    { void* _cfn_t1813 = (void*)((void*)List_TrStr_new()); void* _cfo_t1813 = (void*)(p->type_alias_names); p->type_alias_names = (List_TrStr*)_cfn_t1813; _tr_ar_coll(_cfo_t1813, ({ static const _TrDropDesc _tdd_t1812 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1812; })); }
#line 264 "src/hir.tr"
    { void* _cfn_t1815 = (void*)((void*)List_ptr_new()); void* _cfo_t1815 = (void*)(p->type_alias_types); p->type_alias_types = (List_ptr*)_cfn_t1815; _tr_ar_coll(_cfo_t1815, ({ static const _TrDropDesc _tdd_t1814 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1814; })); }
#line 265 "src/hir.tr"
    { void* _cfn_t1817 = (void*)((void*)List_TrStr_new()); void* _cfo_t1817 = (void*)(p->borrow_params); p->borrow_params = (List_TrStr*)_cfn_t1817; _tr_ar_coll(_cfo_t1817, ({ static const _TrDropDesc _tdd_t1816 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1816; })); }
#line 266 "src/hir.tr"
    return p;
}

__attribute__((hot)) HirExpr* box_hirexpr(HirExpr e) {
#line 271 "src/hir.tr"
    { /* unsafe block */
#line 272 "src/hir.tr"
        HirExpr* p = ((HirExpr*)_tr_c_calloc((size_t)(1LL), sizeof(HirExpr)));
#line 273 "src/hir.tr"
        (_TR_PTR_DEREF(p) = e);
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
        (_TR_PTR_DEREF(p) = s);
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
    __auto_type _t1818 = _TR_PTR_DEREF(e);
    if (_t1818.tag == HirExpr_ELitInt) {
        __auto_type ty = _t1818.data.ELitInt.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_ELitFloat) {
        __auto_type ty = _t1818.data.ELitFloat.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_ELitStr) {
        __auto_type ty = _t1818.data.ELitStr.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_ELitBytes) {
        __auto_type ty = _t1818.data.ELitBytes.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_ERawStr) {
        __auto_type ty = _t1818.data.ERawStr.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_ELitChar) {
        __auto_type ty = _t1818.data.ELitChar.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_ELitBool) {
        __auto_type ty = _t1818.data.ELitBool.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_ELitNone) {
        __auto_type ty = _t1818.data.ELitNone.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_EIdent) {
        __auto_type ty = _t1818.data.EIdent.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_EBinOp) {
        __auto_type ty = _t1818.data.EBinOp.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_EUnaryOp) {
        __auto_type ty = _t1818.data.EUnaryOp.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_ECall) {
        __auto_type ty = _t1818.data.ECall.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_EMethodCall) {
        __auto_type ty = _t1818.data.EMethodCall.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_EPropAccess) {
        __auto_type ty = _t1818.data.EPropAccess.ty;
#line 302 "src/hir.tr"
        if ((_tr_str_eqv((ty->name), (_tr_str_lit_len("Bits", 4LL))) && (ty->args->len > 0LL))) {
#line 302 "src/hir.tr"
            return _TR_PTR_DEREF(((AstType**)List_ptr_get(ty->args, 0LL)));
        }
#line 303 "src/hir.tr"
        return ty;
    } else if (_t1818.tag == HirExpr_EIndex) {
        __auto_type ty = _t1818.data.EIndex.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_ECast) {
        __auto_type ty = _t1818.data.ECast.target_ty;
        return ty;
    } else if (_t1818.tag == HirExpr_EFString) {
        __auto_type ty = _t1818.data.EFString.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_ETryExpr) {
        __auto_type ty = _t1818.data.ETryExpr.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_EClosure) {
        __auto_type _cl_ps = _t1818.data.EClosure.params;
__auto_type _cl_ret = _t1818.data.EClosure.ret_ty;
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
                (_TR_PTR_DEREF(_clp) = ((HirParam*)List_ptr_get(_cl_ps, _cli))->ty);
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
            (_TR_PTR_DEREF(_clrp) = _cl_ret);
#line 323 "src/hir.tr"
            List_ptr_append(_clt->args, _clrp);
        }
#line 324 "src/hir.tr"
        return _clt;
    } else if (_t1818.tag == HirExpr_ESuperMethodCall) {
        __auto_type ty = _t1818.data.ESuperMethodCall.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_ESuperPropAccess) {
        __auto_type ty = _t1818.data.ESuperPropAccess.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_EList) {
        __auto_type ty = _t1818.data.EList.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_ESet) {
        __auto_type ty = _t1818.data.ESet.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_EDict) {
        __auto_type ty = _t1818.data.EDict.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_ETuple) {
        __auto_type ty = _t1818.data.ETuple.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_EListComp) {
        __auto_type ty = _t1818.data.EListComp.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_EGeneratorExpr) {
        __auto_type ty = _t1818.data.EGeneratorExpr.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_ESlice) {
        __auto_type ty = _t1818.data.ESlice.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_EAwait) {
        __auto_type ty = _t1818.data.EAwait.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_EAwaitTimeout) {
        __auto_type ty = _t1818.data.EAwaitTimeout.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_EYield) {
        __auto_type ty = _t1818.data.EYield.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_ETry) {
        __auto_type ty = _t1818.data.ETry.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_ERange) {
        __auto_type ty = _t1818.data.ERange.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_ESizeOf) {
        __auto_type ty = _t1818.data.ESizeOf.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_EIfElse) {
        __auto_type ty = _t1818.data.EIfElse.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_EDo) {
        __auto_type ty = _t1818.data.EDo.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_EMatchExpr) {
        __auto_type ty = _t1818.data.EMatchExpr.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_ELoop) {
        __auto_type ty = _t1818.data.ELoop.ty;
        return ty;
    } else if (_t1818.tag == HirExpr_EWhileExpr) {
        __auto_type ty = _t1818.data.EWhileExpr.ty;
        return ty;
    } else if (1) {
        __auto_type _ = _t1818;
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
        while ((((long long)(_TR_PTR_DEREF(_TR_PTR_OFF(p, i)))) != 0LL)) {
#line 354 "src/hir.tr"
            i = (i + 1LL);
        }
#line 355 "src/hir.tr"
        return i;
    }
}

