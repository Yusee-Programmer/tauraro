#include "tauraro_types.h"


__attribute__((malloc,returns_nonnull,hot)) ModuleResolver* ModuleResolver_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 88 "src/resolver.tr"
    ModuleResolver* r = ((ModuleResolver*)_tr_obj_alloc(sizeof(ModuleResolver)));
#line 89 "src/resolver.tr"
    { void* _cfn_t1288 = (void*)(_tr_dict_new(128LL)); void* _cfo_t1288 = (void*)(r->visited); r->visited = (TrMap*)_cfn_t1288; _tr_ar_coll(_cfo_t1288, ({ static const _TrDropDesc _tdd_t1287 = {_TR_DK_DICT, 0, 0}; &_tdd_t1287; })); }
#line 90 "src/resolver.tr"
    { void* _cfn_t1290 = (void*)((void*)List_ptr_new()); void* _cfo_t1290 = (void*)(r->all_decls); r->all_decls = (List_ptr*)_cfn_t1290; _tr_ar_coll(_cfo_t1290, ({ static const _TrDropDesc _tdd_t1289 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1289; })); }
#line 91 "src/resolver.tr"
    { void* _cfn_t1292 = (void*)((void*)List_TrStr_new()); void* _cfo_t1292 = (void*)(r->search_paths); r->search_paths = (List_TrStr*)_cfn_t1292; _tr_ar_coll(_cfo_t1292, ({ static const _TrDropDesc _tdd_t1291 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1291; })); }
#line 92 "src/resolver.tr"
    { void* _cfn_t1294 = (void*)((void*)List_TrStr_new()); void* _cfo_t1294 = (void*)(r->mod_dot_paths); r->mod_dot_paths = (List_TrStr*)_cfn_t1294; _tr_ar_coll(_cfo_t1294, ({ static const _TrDropDesc _tdd_t1293 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1293; })); }
#line 93 "src/resolver.tr"
    { void* _cfn_t1296 = (void*)((void*)List_TrStr_new()); void* _cfo_t1296 = (void*)(r->mod_file_paths); r->mod_file_paths = (List_TrStr*)_cfn_t1296; _tr_ar_coll(_cfo_t1296, ({ static const _TrDropDesc _tdd_t1295 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1295; })); }
#line 94 "src/resolver.tr"
    { void* _cfn_t1298 = (void*)((void*)List_TrStr_new()); void* _cfo_t1298 = (void*)(r->all_decl_modules); r->all_decl_modules = (List_TrStr*)_cfn_t1298; _tr_ar_coll(_cfo_t1298, ({ static const _TrDropDesc _tdd_t1297 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1297; })); }
#line 95 "src/resolver.tr"
    TrStr _sfo_t1299 = r->current_mod;
    r->current_mod = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t1299);
#line 96 "src/resolver.tr"
    r->parse_errors = 0LL;
#line 97 "src/resolver.tr"
    { void* _cfn_t1302 = (void*)(_tr_dict_new(256LL)); void* _cfo_t1302 = (void*)(r->fn_owner); r->fn_owner = (TrMap*)_cfn_t1302; _tr_ar_coll(_cfo_t1302, ({ static const _TrDropDesc _tdd_t1300 = {_TR_DK_STRBOX, 0, 0}; static const _TrDropDesc _tdd_t1301 = {_TR_DK_DICT, &_tdd_t1300, 0}; &_tdd_t1301; })); }
#line 98 "src/resolver.tr"
    { void* _cfn_t1304 = (void*)((void*)List_TrStr_new()); void* _cfo_t1304 = (void*)(r->import_errors); r->import_errors = (List_TrStr*)_cfn_t1304; _tr_ar_coll(_cfo_t1304, ({ static const _TrDropDesc _tdd_t1303 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1303; })); }
#line 99 "src/resolver.tr"
    { void* _cfn_t1306 = (void*)((void*)List_TrStr_new()); void* _cfo_t1306 = (void*)(r->pending_syms); r->pending_syms = (List_TrStr*)_cfn_t1306; _tr_ar_coll(_cfo_t1306, ({ static const _TrDropDesc _tdd_t1305 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1305; })); }
#line 100 "src/resolver.tr"
    r->last_found = true;
#line 101 "src/resolver.tr"
    { void* _cfn_t1308 = (void*)((void*)List_TrStr_new()); void* _cfo_t1308 = (void*)(r->allow_trusted); r->allow_trusted = (List_TrStr*)_cfn_t1308; _tr_ar_coll(_cfo_t1308, ({ static const _TrDropDesc _tdd_t1307 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1307; })); }
#line 102 "src/resolver.tr"
    { void* _cfn_t1310 = (void*)((void*)List_bool_new()); void* _cfo_t1310 = (void*)(r->allow_used); r->allow_used = (List_bool*)_cfn_t1310; _tr_ar_coll(_cfo_t1310, ({ static const _TrDropDesc _tdd_t1309 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t1309; })); }
#line 103 "src/resolver.tr"
    { void* _cfn_t1312 = (void*)((void*)List_TrStr_new()); void* _cfo_t1312 = (void*)(r->trust_notes); r->trust_notes = (List_TrStr*)_cfn_t1312; _tr_ar_coll(_cfo_t1312, ({ static const _TrDropDesc _tdd_t1311 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1311; })); }
#line 104 "src/resolver.tr"
    { void* _cfn_t1314 = (void*)((void*)List_TrStr_new()); void* _cfo_t1314 = (void*)(r->trust_warnings); r->trust_warnings = (List_TrStr*)_cfn_t1314; _tr_ar_coll(_cfo_t1314, ({ static const _TrDropDesc _tdd_t1313 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1313; })); }
#line 105 "src/resolver.tr"
    { void* _cfn_t1316 = (void*)(_tr_dict_new(8LL)); void* _cfo_t1316 = (void*)(r->root_cache); r->root_cache = (TrMap*)_cfn_t1316; _tr_ar_coll(_cfo_t1316, ({ static const _TrDropDesc _tdd_t1315 = {_TR_DK_DICT, 0, 0}; &_tdd_t1315; })); }
#line 106 "src/resolver.tr"
    { void* _cfn_t1318 = (void*)((void*)List_TrStr_new()); void* _cfo_t1318 = (void*)(r->pub_globals); r->pub_globals = (List_TrStr*)_cfn_t1318; _tr_ar_coll(_cfo_t1318, ({ static const _TrDropDesc _tdd_t1317 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1317; })); }
#line 107 "src/resolver.tr"
    List_TrStr_append(r->search_paths, _tr_str_lit_len(".", 1LL));
#line 108 "src/resolver.tr"
    List_TrStr_append(r->search_paths, _tr_str_lit_len("tauraro", 7LL));
#line 109 "src/resolver.tr"
    List_TrStr_append(r->search_paths, _tr_str_lit_len("..", 2LL));
#line 110 "src/resolver.tr"
    List_TrStr_append(r->search_paths, _tr_str_lit_len("../..", 5LL));
#line 111 "src/resolver.tr"
    List_TrStr_append(r->search_paths, _tr_str_lit_len("std", 3LL));
#line 112 "src/resolver.tr"
    return r;
}

__attribute__((hot)) void ModuleResolver_add_search_path(ModuleResolver* self, TrStr p) {
#line 115 "src/resolver.tr"
    if (_tr_str_eqv((p), (_tr_str_lit_len("", 0LL)))) {
#line 115 "src/resolver.tr"
        return;
    }
#line 116 "src/resolver.tr"
    long long i = 0LL;
#line 117 "src/resolver.tr"
    while ((i < self->search_paths->len)) {
#line 118 "src/resolver.tr"
        if (({ TrStr _cmpa_t1319 = (List_TrStr_get(self->search_paths, i)); TrStr _cmpb_t1320 = (p); _Bool _cmpr_t1321 = _tr_str_eqv(_cmpa_t1319, _cmpb_t1320); _tr_str_release(_cmpa_t1319); _cmpr_t1321; })) {
#line 118 "src/resolver.tr"
            return;
        }
#line 119 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 120 "src/resolver.tr"
    List_TrStr_append(self->search_paths, p);
}

__attribute__((hot)) TrStr ModuleResolver_dir_of_path(ModuleResolver* self, TrStr path) {
#line 124 "src/resolver.tr"
    char* p = ((char*)(_tr_strz(path)));
#line 125 "src/resolver.tr"
    long long n = 0LL;
#line 126 "src/resolver.tr"
    while ((((long long)((*_TR_PTR_OFF(p, n)))) != 0LL)) {
#line 126 "src/resolver.tr"
        n = (n + 1LL);
    }
#line 127 "src/resolver.tr"
    long long last = (0LL - 1LL);
#line 128 "src/resolver.tr"
    long long i = 0LL;
#line 129 "src/resolver.tr"
    while ((i < n)) {
#line 130 "src/resolver.tr"
        long long c = ((long long)((*_TR_PTR_OFF(p, i))));
#line 131 "src/resolver.tr"
        if (((c == 47LL) || (c == 92LL))) {
#line 131 "src/resolver.tr"
            last = i;
        }
#line 132 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 133 "src/resolver.tr"
    if ((last < 0LL)) {
#line 133 "src/resolver.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 134 "src/resolver.tr"
    return _tr_str_slicev((path), 0LL, last);
}

__attribute__((hot)) TrStr ModuleResolver_base_of_path(ModuleResolver* self, TrStr path) {
#line 138 "src/resolver.tr"
    char* p = ((char*)(_tr_strz(path)));
#line 139 "src/resolver.tr"
    long long n = 0LL;
#line 140 "src/resolver.tr"
    while ((((long long)((*_TR_PTR_OFF(p, n)))) != 0LL)) {
#line 140 "src/resolver.tr"
        n = (n + 1LL);
    }
#line 141 "src/resolver.tr"
    long long last = (0LL - 1LL);
#line 142 "src/resolver.tr"
    long long i = 0LL;
#line 143 "src/resolver.tr"
    while ((i < n)) {
#line 144 "src/resolver.tr"
        long long c = ((long long)((*_TR_PTR_OFF(p, i))));
#line 145 "src/resolver.tr"
        if (((c == 47LL) || (c == 92LL))) {
#line 145 "src/resolver.tr"
            last = i;
        }
#line 146 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 147 "src/resolver.tr"
    return _tr_str_slicev((path), (last + 1LL), n);
}

__attribute__((hot)) Program* ModuleResolver_resolve_main(ModuleResolver* self, TrStr main_path) {
#line 157 "src/resolver.tr"
    long long dir_end = 0LL;
#line 158 "src/resolver.tr"
    long long ci = 0LL;
#line 159 "src/resolver.tr"
    char* mp = ((char*)(_tr_strz(main_path)));
#line 160 "src/resolver.tr"
    while ((((long long)((*_TR_PTR_OFF(mp, ci)))) != 0LL)) {
#line 161 "src/resolver.tr"
        long long ch = ((long long)((*_TR_PTR_OFF(mp, ci))));
#line 162 "src/resolver.tr"
        if (((ch == 47LL) || (ch == 92LL))) {
#line 163 "src/resolver.tr"
            dir_end = ci;
        }
#line 164 "src/resolver.tr"
        ci = (ci + 1LL);
    }
#line 165 "src/resolver.tr"
    if ((dir_end > 0LL)) {
#line 167 "src/resolver.tr"
        TrStr dir_str = _tr_str_lit_len("", 0LL);
#line 168 "src/resolver.tr"
        /* unsafe block */
#line 169 "src/resolver.tr"
        TrStr _strtmp_t1322 = _tr_str_slicev((main_path), 0LL, dir_end);
        _tr_str_release(dir_str);
        dir_str = _strtmp_t1322;
#line 170 "src/resolver.tr"
        List_TrStr_append(self->search_paths, dir_str);
#line 174 "src/resolver.tr"
        long long par_end = 0LL;
#line 175 "src/resolver.tr"
        long long pj = 0LL;
#line 176 "src/resolver.tr"
        char* dp = ((char*)(_tr_strz(dir_str)));
#line 177 "src/resolver.tr"
        while ((((long long)((*_TR_PTR_OFF(dp, pj)))) != 0LL)) {
#line 178 "src/resolver.tr"
            long long dch = ((long long)((*_TR_PTR_OFF(dp, pj))));
#line 179 "src/resolver.tr"
            if (((dch == 47LL) || (dch == 92LL))) {
#line 179 "src/resolver.tr"
                par_end = pj;
            }
#line 180 "src/resolver.tr"
            pj = (pj + 1LL);
        }
#line 186 "src/resolver.tr"
        TrStr parent_dir = _tr_str_lit_len(".", 1LL);
#line 187 "src/resolver.tr"
        if ((par_end > 0LL)) {
#line 188 "src/resolver.tr"
            /* unsafe block */
#line 189 "src/resolver.tr"
            TrStr _strtmp_t1323 = _tr_str_slicev((dir_str), 0LL, par_end);
            _tr_str_release(parent_dir);
            parent_dir = _strtmp_t1323;
#line 190 "src/resolver.tr"
            List_TrStr_append(self->search_paths, parent_dir);
#line 191 "src/resolver.tr"
            long long gp_end = 0LL;
#line 192 "src/resolver.tr"
            long long gj = 0LL;
#line 193 "src/resolver.tr"
            char* gp_p = ((char*)(_tr_strz(parent_dir)));
#line 194 "src/resolver.tr"
            while ((((long long)((*_TR_PTR_OFF(gp_p, gj)))) != 0LL)) {
#line 195 "src/resolver.tr"
                long long gch = ((long long)((*_TR_PTR_OFF(gp_p, gj))));
#line 196 "src/resolver.tr"
                if (((gch == 47LL) || (gch == 92LL))) {
#line 196 "src/resolver.tr"
                    gp_end = gj;
                }
#line 197 "src/resolver.tr"
                gj = (gj + 1LL);
            }
#line 198 "src/resolver.tr"
            if ((gp_end > 0LL)) {
#line 199 "src/resolver.tr"
                TrStr gp_dir = _tr_str_lit_len("", 0LL);
#line 200 "src/resolver.tr"
                /* unsafe block */
#line 201 "src/resolver.tr"
                TrStr _strtmp_t1324 = _tr_str_slicev((parent_dir), 0LL, gp_end);
                _tr_str_release(gp_dir);
                gp_dir = _strtmp_t1324;
#line 202 "src/resolver.tr"
                List_TrStr_append(self->search_paths, gp_dir);
                _tr_str_release(gp_dir);
            }
        }
#line 210 "src/resolver.tr"
        void* vh = _tr_opendir(_tr_strz(parent_dir));
#line 211 "src/resolver.tr"
        if ((((unsigned long long)(vh)) != ((unsigned long long)(0LL)))) {
#line 212 "src/resolver.tr"
            TrStr vname = _tr_str_wrap(_tr_readdir(vh));
#line 213 "src/resolver.tr"
            while ((!_tr_str_eqv((vname), (_tr_str_lit_len("", 0LL))))) {
#line 214 "src/resolver.tr"
                if (((!_tr_str_eqv((vname), (_tr_str_lit_len(".", 1LL)))) && (!_tr_str_eqv((vname), (_tr_str_lit_len("..", 2LL)))))) {
#line 215 "src/resolver.tr"
                    TrStr vpkg_src = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((parent_dir), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (vname)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("/src", 4LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 216 "src/resolver.tr"
                    if (_tr_dir_exists(_tr_strz(vpkg_src))) {
#line 217 "src/resolver.tr"
                        List_TrStr_append(self->search_paths, vpkg_src);
                    }
                }
#line 218 "src/resolver.tr"
                TrStr _strtmp_t1325 = _tr_str_wrap(_tr_readdir(vh));
                _tr_str_release(vname);
                vname = _strtmp_t1325;
            }
#line 219 "src/resolver.tr"
            _tr_closedir(vh);
            _tr_str_release(vname);
        }
    }
#line 220 "src/resolver.tr"
    ModuleResolver_resolve_file(self, main_path, true);
#line 221 "src/resolver.tr"
    Program* p = Program_init();
#line 222 "src/resolver.tr"
    long long i = 0LL;
#line 223 "src/resolver.tr"
    while ((i < self->all_decls->len)) {
#line 224 "src/resolver.tr"
        Program_push(p, ((Decl*)List_ptr_get(self->all_decls, i)));
#line 225 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 226 "src/resolver.tr"
    return p;
}

__attribute__((hot)) long long ModuleResolver__import_line(ModuleResolver* self, TrStr source, TrStr mod_path) {
#line 230 "src/resolver.tr"
    long long n = _tr_str_lenv((source));
#line 231 "src/resolver.tr"
    long long start = 0LL;
#line 232 "src/resolver.tr"
    long long line_no = 1LL;
#line 233 "src/resolver.tr"
    long long i = 0LL;
#line 234 "src/resolver.tr"
    while ((i <= n)) {
#line 235 "src/resolver.tr"
        if (((i == n) || ({ TrStr _cmpa_t1326 = (_tr_str_slicev((source), i, (i + 1LL))); TrStr _cmpb_t1327 = (_tr_str_lit_len("\n", 1LL)); _Bool _cmpr_t1328 = _tr_str_eqv(_cmpa_t1326, _cmpb_t1327); _tr_str_release(_cmpa_t1326); _cmpr_t1328; }))) {
#line 236 "src/resolver.tr"
            TrStr l = _tr_str_stripv((_tr_str_slicev((source), start, i)));
#line 237 "src/resolver.tr"
            if (((_tr_str_starts_withv((l), (_tr_str_lit_len("import ", 7LL))) || _tr_str_starts_withv((l), (_tr_str_lit_len("from ", 5LL)))) && (_tr_str_index_ofv((l), (mod_path)) >= 0LL))) {
#line 237 "src/resolver.tr"
                long long _trret159 = line_no;
                _tr_str_release(l);
                return _trret159;
            }
#line 238 "src/resolver.tr"
            start = (i + 1LL);
#line 239 "src/resolver.tr"
            line_no = (line_no + 1LL);
            _tr_str_release(l);
        }
#line 240 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 241 "src/resolver.tr"
    return 0LL;
}

__attribute__((hot)) bool ModuleResolver__program_declares(ModuleResolver* self, TrStr name) {
#line 245 "src/resolver.tr"
    long long k = 0LL;
#line 246 "src/resolver.tr"
    while ((k < self->all_decls->len)) {
#line 247 "src/resolver.tr"
        __auto_type _t1329 = (*((Decl*)List_ptr_get(self->all_decls, k)));
        if (_t1329.tag == Decl_DFunction) {
            __auto_type f = _t1329.data.DFunction.func;
#line 249 "src/resolver.tr"
            if (_tr_str_eqv((f->name), (name))) {
#line 249 "src/resolver.tr"
                return true;
            }
        } else if (_t1329.tag == Decl_DClass) {
            __auto_type c = _t1329.data.DClass.cls;
#line 251 "src/resolver.tr"
            if (_tr_str_eqv((c->name), (name))) {
#line 251 "src/resolver.tr"
                return true;
            }
        } else if (_t1329.tag == Decl_DActor) {
            __auto_type c = _t1329.data.DActor.cls;
#line 253 "src/resolver.tr"
            if (_tr_str_eqv((c->name), (name))) {
#line 253 "src/resolver.tr"
                return true;
            }
        } else if (_t1329.tag == Decl_DEnum) {
            __auto_type e = _t1329.data.DEnum.enm;
#line 255 "src/resolver.tr"
            if (_tr_str_eqv((e->name), (name))) {
#line 255 "src/resolver.tr"
                return true;
            }
        } else if (_t1329.tag == Decl_DInterface) {
            __auto_type i = _t1329.data.DInterface.iface;
#line 257 "src/resolver.tr"
            if (_tr_str_eqv((i->name), (name))) {
#line 257 "src/resolver.tr"
                return true;
            }
        } else if (_t1329.tag == Decl_DTypeAlias) {
            __auto_type an = _t1329.data.DTypeAlias.name;
#line 259 "src/resolver.tr"
            if (_tr_str_eqv((an), (name))) {
#line 259 "src/resolver.tr"
                return true;
            }
        } else if (_t1329.tag == Decl_DDecoratorDef) {
            __auto_type f = _t1329.data.DDecoratorDef.func;
#line 261 "src/resolver.tr"
            if (_tr_str_eqv((f->name), (name))) {
#line 261 "src/resolver.tr"
                return true;
            }
        } else if (_t1329.tag == Decl_DExtern) {
            __auto_type fns = _t1329.data.DExtern.functions;
#line 263 "src/resolver.tr"
            long long ei = 0LL;
#line 264 "src/resolver.tr"
            while ((ei < fns->len)) {
#line 265 "src/resolver.tr"
                if (_tr_str_eqv((((FunctionDef*)List_ptr_get(fns, ei))->name), (name))) {
#line 265 "src/resolver.tr"
                    return true;
                }
#line 266 "src/resolver.tr"
                ei = (ei + 1LL);
            }
        } else if (_t1329.tag == Decl_DTopLevelStmt) {
            __auto_type gs = _t1329.data.DTopLevelStmt.stmt;
#line 268 "src/resolver.tr"
            __auto_type _t1330 = (*gs);
            if (_t1330.tag == Stmt_SLet) {
                __auto_type gn = _t1330.data.SLet.name;
#line 270 "src/resolver.tr"
                if (_tr_str_eqv((gn), (name))) {
#line 270 "src/resolver.tr"
                    return true;
                }
            } else if (1) {
                __auto_type _ = _t1330;
                /* pass */
            }
        } else if (1) {
            __auto_type _ = _t1329;
            /* pass */
        }
#line 273 "src/resolver.tr"
        k = (k + 1LL);
    }
#line 274 "src/resolver.tr"
    return false;
}

__attribute__((hot)) bool ModuleResolver__import_builtin_word(ModuleResolver* self, TrStr n) {
#line 278 "src/resolver.tr"
    if (((((((((((((((_tr_str_eqv((n), (_tr_str_lit_len("int", 3LL))) || _tr_str_eqv((n), (_tr_str_lit_len("float", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("bool", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("char", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("str", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("List", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Map", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Set", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Option", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Result", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Tuple", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Array", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Pointer", 7LL))))) {
#line 278 "src/resolver.tr"
        return true;
    }
#line 279 "src/resolver.tr"
    if (((((((((((((((((((_tr_str_eqv((n), (_tr_str_lit_len("Shared", 6LL))) || _tr_str_eqv((n), (_tr_str_lit_len("Weak", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Chan", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Channel", 7LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Atomic", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Mutex", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("RwLock", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Thread", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("ThreadPool", 10LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("ThreadLocal", 11LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("StringBuilder", 13LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("StringObj", 9LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Bytes", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("String", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Any", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Future", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Task", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("AsyncTask", 9LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("AsyncPool", 9LL))))) {
#line 279 "src/resolver.tr"
        return true;
    }
#line 280 "src/resolver.tr"
    return false;
}

__attribute__((hot)) long long ModuleResolver__import_visibility(ModuleResolver* self, TrStr mod, TrStr name) {
#line 285 "src/resolver.tr"
    TrStr mfile = _tr_str_lit_len("", 0LL);
#line 286 "src/resolver.tr"
    long long mi = 0LL;
#line 287 "src/resolver.tr"
    while ((mi < self->mod_dot_paths->len)) {
#line 288 "src/resolver.tr"
        if ((({ TrStr _cmpa_t1331 = (List_TrStr_get(self->mod_dot_paths, mi)); TrStr _cmpb_t1332 = (mod); _Bool _cmpr_t1333 = _tr_str_eqv(_cmpa_t1331, _cmpb_t1332); _tr_str_release(_cmpa_t1331); _cmpr_t1333; }) && (mi < self->mod_file_paths->len))) {
#line 288 "src/resolver.tr"
            TrStr _strtmp_t1334 = List_TrStr_get(self->mod_file_paths, mi);
            _tr_str_release(mfile);
            mfile = _strtmp_t1334;
        }
#line 289 "src/resolver.tr"
        mi = (mi + 1LL);
    }
#line 290 "src/resolver.tr"
    long long res = (0LL - 1LL);
#line 291 "src/resolver.tr"
    long long k = 0LL;
#line 292 "src/resolver.tr"
    while (((k < self->all_decls->len) && (k < self->all_decl_modules->len))) {
#line 293 "src/resolver.tr"
        if (({ TrStr _cmpa_t1335 = (List_TrStr_get(self->all_decl_modules, k)); TrStr _cmpb_t1336 = (mod); _Bool _cmpr_t1337 = _tr_str_eqv(_cmpa_t1335, _cmpb_t1336); _tr_str_release(_cmpa_t1335); _cmpr_t1337; })) {
#line 294 "src/resolver.tr"
            long long hit = (0LL - 1LL);
#line 295 "src/resolver.tr"
            __auto_type _t1338 = (*((Decl*)List_ptr_get(self->all_decls, k)));
            if (_t1338.tag == Decl_DFunction) {
                __auto_type f = _t1338.data.DFunction.func;
#line 297 "src/resolver.tr"
                if (_tr_str_eqv((f->name), (name))) {
#line 298 "src/resolver.tr"
                    hit = 0LL;
#line 299 "src/resolver.tr"
                    if (f->is_public) {
#line 299 "src/resolver.tr"
                        hit = 1LL;
                    }
                }
            } else if (_t1338.tag == Decl_DClass) {
                __auto_type c = _t1338.data.DClass.cls;
#line 301 "src/resolver.tr"
                if (_tr_str_eqv((c->name), (name))) {
#line 302 "src/resolver.tr"
                    hit = 0LL;
#line 303 "src/resolver.tr"
                    if (c->is_public) {
#line 303 "src/resolver.tr"
                        hit = 1LL;
                    }
                }
            } else if (_t1338.tag == Decl_DActor) {
                __auto_type c2 = _t1338.data.DActor.cls;
#line 305 "src/resolver.tr"
                if (_tr_str_eqv((c2->name), (name))) {
#line 306 "src/resolver.tr"
                    hit = 0LL;
#line 307 "src/resolver.tr"
                    if (c2->is_public) {
#line 307 "src/resolver.tr"
                        hit = 1LL;
                    }
                }
            } else if (_t1338.tag == Decl_DEnum) {
                __auto_type e = _t1338.data.DEnum.enm;
#line 309 "src/resolver.tr"
                if (_tr_str_eqv((e->name), (name))) {
#line 310 "src/resolver.tr"
                    hit = 0LL;
#line 311 "src/resolver.tr"
                    if (e->is_public) {
#line 311 "src/resolver.tr"
                        hit = 1LL;
                    }
                }
            } else if (_t1338.tag == Decl_DInterface) {
                __auto_type it = _t1338.data.DInterface.iface;
#line 313 "src/resolver.tr"
                if (_tr_str_eqv((it->name), (name))) {
#line 314 "src/resolver.tr"
                    hit = 0LL;
#line 315 "src/resolver.tr"
                    if (it->is_public) {
#line 315 "src/resolver.tr"
                        hit = 1LL;
                    }
                }
            } else if (_t1338.tag == Decl_DDecoratorDef) {
                __auto_type df = _t1338.data.DDecoratorDef.func;
#line 317 "src/resolver.tr"
                if (_tr_str_eqv((df->name), (name))) {
#line 318 "src/resolver.tr"
                    hit = 0LL;
#line 319 "src/resolver.tr"
                    if (df->is_public) {
#line 319 "src/resolver.tr"
                        hit = 1LL;
                    }
                }
            } else if (_t1338.tag == Decl_DTypeAlias) {
                __auto_type an = _t1338.data.DTypeAlias.name;
#line 321 "src/resolver.tr"
                if (_tr_str_eqv((an), (name))) {
#line 321 "src/resolver.tr"
                    hit = 1LL;
                }
            } else if (_t1338.tag == Decl_DExtern) {
                __auto_type efs = _t1338.data.DExtern.functions;
#line 323 "src/resolver.tr"
                long long ei = 0LL;
#line 324 "src/resolver.tr"
                while ((ei < efs->len)) {
#line 325 "src/resolver.tr"
                    if (_tr_str_eqv((((FunctionDef*)List_ptr_get(efs, ei))->name), (name))) {
#line 325 "src/resolver.tr"
                        hit = 1LL;
                    }
#line 326 "src/resolver.tr"
                    ei = (ei + 1LL);
                }
            } else if (_t1338.tag == Decl_DTopLevelStmt) {
                __auto_type gs = _t1338.data.DTopLevelStmt.stmt;
#line 328 "src/resolver.tr"
                __auto_type _t1339 = (*gs);
                if (_t1339.tag == Stmt_SLet) {
                    __auto_type gn = _t1339.data.SLet.name;
#line 330 "src/resolver.tr"
                    if (_tr_str_eqv((gn), (name))) {
#line 331 "src/resolver.tr"
                        hit = 0LL;
#line 332 "src/resolver.tr"
                        if ((_tr_str_eqv((mfile), (_tr_str_lit_len("", 0LL))) || ({ __auto_type _ord_t1341 = (self->pub_globals); TrStr _at_t1340 = (({ TrStr _tr_cl = (_tr_strx_concatv((mfile), (_tr_str_lit_len("|", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (gn)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ModuleResolver__has_str(self, _ord_t1341, _at_t1340)); _tr_str_release(_at_t1340); _wr; }))) {
#line 332 "src/resolver.tr"
                            hit = 1LL;
                        }
                    }
                } else if (1) {
                    __auto_type _ = _t1339;
                    /* pass */
                }
            } else if (1) {
                __auto_type _ = _t1338;
                /* pass */
            }
#line 335 "src/resolver.tr"
            if ((hit == 1LL)) {
#line 335 "src/resolver.tr"
                _tr_str_release(mfile);
                return 1LL;
            }
#line 336 "src/resolver.tr"
            if ((hit == 0LL)) {
#line 336 "src/resolver.tr"
                res = 0LL;
            }
        }
#line 337 "src/resolver.tr"
        k = (k + 1LL);
    }
#line 338 "src/resolver.tr"
    long long _trret160 = res;
    _tr_str_release(mfile);
    return _trret160;
}

__attribute__((hot)) bool ModuleResolver__has_str(ModuleResolver* self, List_TrStr* v, TrStr s) {
#line 341 "src/resolver.tr"
    long long i = 0LL;
#line 342 "src/resolver.tr"
    while ((i < v->len)) {
#line 343 "src/resolver.tr"
        if (({ TrStr _cmpa_t1342 = (List_TrStr_get(v, i)); TrStr _cmpb_t1343 = (s); _Bool _cmpr_t1344 = _tr_str_eqv(_cmpa_t1342, _cmpb_t1343); _tr_str_release(_cmpa_t1342); _cmpr_t1344; })) {
#line 343 "src/resolver.tr"
            return true;
        }
#line 344 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 345 "src/resolver.tr"
    return false;
}

__attribute__((hot)) void ModuleResolver_check_imported_symbols(ModuleResolver* self) {
#line 350 "src/resolver.tr"
    long long k = 0LL;
#line 351 "src/resolver.tr"
    while ((k < self->pending_syms->len)) {
#line 352 "src/resolver.tr"
        List_TrStr* parts = _tr_str_splitv((List_TrStr_get(self->pending_syms, k)), (_tr_str_lit_len("|", 1LL)));
#line 353 "src/resolver.tr"
        if ((parts->len == 4LL)) {
#line 354 "src/resolver.tr"
            TrStr nm = List_TrStr_get(parts, 3LL);
#line 355 "src/resolver.tr"
            if ((((!_tr_str_eqv((nm), (_tr_str_lit_len("*", 1LL)))) && (!_tr_str_eqv((nm), (_tr_str_lit_len("", 0LL))))) && ({ TrStr _at_t1345 = (List_TrStr_get(parts, 2LL)); __auto_type _wr = ((ModuleResolver__import_visibility(self, _at_t1345, nm) == 0LL)); _tr_str_release(_at_t1345); _wr; }))) {
#line 356 "src/resolver.tr"
                ({ __auto_type _ord_t1346 = (({ TrStr _tr_cl = (List_TrStr_get(parts, 0LL)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t1347 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t1346); TrStr _tr_cr = (List_TrStr_get(parts, 1LL)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [V-1] '", 9LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is private to module '", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t1348 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t1347); TrStr _tr_cr = (List_TrStr_get(parts, 2LL)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("': it is declared without `pub`, so it cannot be imported.\n      FIX: add `pub` to its declaration if it is part of '", 117LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t1349 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t1348); TrStr _tr_cr = (List_TrStr_get(parts, 2LL)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("''s API, or use one of the module's public names instead.", 57LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->import_errors, _ord_t1349); _tr_str_release(_ord_t1349); });
            }
#line 357 "src/resolver.tr"
            if (((((!_tr_str_eqv((nm), (_tr_str_lit_len("*", 1LL)))) && (!_tr_str_eqv((nm), (_tr_str_lit_len("", 0LL))))) && (!ModuleResolver__import_builtin_word(self, nm))) && (!ModuleResolver__program_declares(self, nm)))) {
#line 358 "src/resolver.tr"
                TrStr sub = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_str_replacev((List_TrStr_get(parts, 2LL)), (_tr_str_lit_len(".", 1LL)), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("/", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; });
#line 359 "src/resolver.tr"
                bool found_sub = false;
#line 360 "src/resolver.tr"
                long long si = 0LL;
#line 361 "src/resolver.tr"
                while ((si < self->search_paths->len)) {
#line 362 "src/resolver.tr"
                    if ((({ TrStr _at_t1350 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (List_TrStr_get(self->search_paths, si)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("/", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (sub)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".tr", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (file_exists(_at_t1350)); _tr_str_release(_at_t1350); _wr; }) || ({ TrStr _at_t1351 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (List_TrStr_get(self->search_paths, si)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("/", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (sub)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("/mod.tr", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (file_exists(_at_t1351)); _tr_str_release(_at_t1351); _wr; }))) {
#line 362 "src/resolver.tr"
                        found_sub = true;
                    }
#line 363 "src/resolver.tr"
                    si = (si + 1LL);
                }
#line 364 "src/resolver.tr"
                if ((!found_sub)) {
#line 365 "src/resolver.tr"
                    ({ __auto_type _ord_t1352 = (({ TrStr _tr_cl = (List_TrStr_get(parts, 0LL)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t1353 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t1352); TrStr _tr_cr = (List_TrStr_get(parts, 1LL)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [N-7] Module '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t1354 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t1353); TrStr _tr_cr = (List_TrStr_get(parts, 2LL)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' has no symbol '", 17LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'.\n      FIX: check the spelling of '", 37LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', or the module it is imported from.", 37LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->import_errors, _ord_t1354); _tr_str_release(_ord_t1354); });
                }
            }
        }
#line 366 "src/resolver.tr"
        k = (k + 1LL);
        List_TrStr_free(parts);
    }
}

__attribute__((hot)) void ModuleResolver_resolve_file(ModuleResolver* self, TrStr path, bool is_root) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 372 "src/resolver.tr"
    if (_tr_dict_contains(self->visited, _tr_strz(path))) {
#line 372 "src/resolver.tr"
        return;
    }
#line 373 "src/resolver.tr"
    _tr_dict_set(self->visited, _tr_strz(path), true);
#line 375 "src/resolver.tr"
    TrStr source = read_file(path);
#line 376 "src/resolver.tr"
    if (_tr_str_eqv((source), (_tr_str_lit_len("", 0LL)))) {
#line 378 "src/resolver.tr"
        char* p_ptr = ((char*)(_tr_strz(path)));
#line 379 "src/resolver.tr"
        long long slen = 0LL;
#line 380 "src/resolver.tr"
        while ((((long long)((*_TR_PTR_OFF(p_ptr, slen)))) != 0LL)) {
#line 381 "src/resolver.tr"
            slen = (slen + 1LL);
        }
#line 382 "src/resolver.tr"
        bool has_tr = false;
#line 383 "src/resolver.tr"
        if ((slen >= 3LL)) {
#line 384 "src/resolver.tr"
            if ((((long long)((*_TR_PTR_OFF(p_ptr, (slen - 3LL))))) == 46LL)) {
#line 385 "src/resolver.tr"
                if ((((long long)((*_TR_PTR_OFF(p_ptr, (slen - 2LL))))) == 116LL)) {
#line 386 "src/resolver.tr"
                    if ((((long long)((*_TR_PTR_OFF(p_ptr, (slen - 1LL))))) == 114LL)) {
#line 387 "src/resolver.tr"
                        has_tr = true;
                    }
                }
            }
        }
#line 388 "src/resolver.tr"
        if ((!has_tr)) {
#line 389 "src/resolver.tr"
            TrStr _strtmp_t1356 = ({ TrStr _at_t1355 = (_tr_strx_concatv((path), (_tr_str_lit_len(".tr", 3LL)))); __auto_type _wr = (read_file(_at_t1355)); _tr_str_release(_at_t1355); _wr; });
            _tr_str_release(source);
            source = _strtmp_t1356;
        }
#line 390 "src/resolver.tr"
        if (_tr_str_eqv((source), (_tr_str_lit_len("", 0LL)))) {
#line 390 "src/resolver.tr"
            _tr_str_release(source);
            return;
        }
    }
#line 393 "src/resolver.tr"
    char* nul_p = ((char*)(_tr_strz(source)));
#line 394 "src/resolver.tr"
    long long nul_n = _tr_str_lenv((source));
#line 395 "src/resolver.tr"
    long long nul_at = (-1LL);
#line 396 "src/resolver.tr"
    long long nul_i = 0LL;
#line 397 "src/resolver.tr"
    while ((nul_i < nul_n)) {
#line 398 "src/resolver.tr"
        if ((((long long)((*_TR_PTR_OFF(nul_p, nul_i)))) == 0LL)) {
#line 399 "src/resolver.tr"
            nul_at = nul_i;
#line 400 "src/resolver.tr"
            break;
        }
#line 401 "src/resolver.tr"
        nul_i = (nul_i + 1LL);
    }
#line 402 "src/resolver.tr"
    if (((((nul_at < 0LL) && (_tr_file_size(_tr_strz(path)) > (nul_n + 0LL))) && (_tr_file_size(_tr_strz(path)) > 0LL)) && (nul_n < _tr_file_size(_tr_strz(path))))) {
#line 403 "src/resolver.tr"
        nul_at = nul_n;
    }
#line 404 "src/resolver.tr"
    if ((nul_at >= 0LL)) {
#line 405 "src/resolver.tr"
        self->parse_errors = (self->parse_errors + 1LL);
#line 406 "src/resolver.tr"
        ({ ({ TrStr _ps = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("error: [LEX-1] ", 15LL)), (path))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" contains a NUL byte (offset ", 29LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(nul_at)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("); source files must be text.", 29LL))); _tr_str_release(_tr_cl); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); });
#line 407 "src/resolver.tr"
        ({ printf("%s", _tr_strz(_tr_str_lit_len("  = help: remove the stray NUL (0x00) byte - it would silently truncate the rest of the file.", 93LL))); printf("\n"); });
#line 408 "src/resolver.tr"
        _tr_str_release(source);
        return;
    }
#line 415 "src/resolver.tr"
    bool file_trusted = (ModuleResolver__path_is_lib(self, path) || ModuleResolver__trust_pragma_honoured(self, path, source));
#line 417 "src/resolver.tr"
    ({ TrStr _aet_t1357 = (_tr_strx_concatv((_tr_str_lit_len("parsing ", 8LL)), (path))); _tr_set_ice_ctx(_aet_t1357.data); _tr_str_release(_aet_t1357); });
#line 418 "src/resolver.tr"
    Lexer* lexer = Lexer_init(source);
#line 419 "src/resolver.tr"
    List_Token* tokens = Lexer_tokenize(lexer);
#line 420 "src/resolver.tr"
    ModuleResolver__dedupe_private_fns(self, tokens, path, is_root, file_trusted);
#line 421 "src/resolver.tr"
    Parser* parser = Parser_init(tokens, lexer->token_lines);
#line 422 "src/resolver.tr"
    TrStr _sfo_t1358 = parser->current_file;
    parser->current_file = _tr_str_retain(path);
    _tr_str_release(_sfo_t1358);
#line 423 "src/resolver.tr"
    { void* _cfn_t1360 = (void*)(((List_i64*)_tr_coll_retain(lexer->token_cols))); void* _cfo_t1360 = (void*)(parser->cols); parser->cols = (List_i64*)_cfn_t1360; _tr_ar_coll(_cfo_t1360, ({ static const _TrDropDesc _tdd_t1359 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t1359; })); }
#line 424 "src/resolver.tr"
    TrStr _sfo_t1361 = parser->src_text;
    parser->src_text = _tr_str_retain(source);
    _tr_str_release(_sfo_t1361);
#line 425 "src/resolver.tr"
    Program* prog = Parser_parse_program(parser);
#line 426 "src/resolver.tr"
    self->parse_errors = (self->parse_errors + parser->error_count);
#line 427 "src/resolver.tr"
    long long pgi = 0LL;
#line 428 "src/resolver.tr"
    while ((pgi < parser->pub_globals->len)) {
#line 429 "src/resolver.tr"
        ({ TrStr _ord_t1362 = (({ TrStr _tr_cl = (_tr_strx_concatv((path), (_tr_str_lit_len("|", 1LL)))); TrStr _tr_cr = (List_TrStr_get(parser->pub_globals, pgi)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(self->pub_globals, _ord_t1362); _tr_str_release(_ord_t1362); });
#line 430 "src/resolver.tr"
        pgi = (pgi + 1LL);
    }
#line 433 "src/resolver.tr"
    long long i = 0LL;
#line 434 "src/resolver.tr"
    while ((i < Program_len(prog))) {
#line 435 "src/resolver.tr"
        Decl* decl_ptr = Program_get(prog, i);
#line 436 "src/resolver.tr"
        __auto_type _t1363 = (*decl_ptr);
        if (_t1363.tag == Decl_DImport) {
            __auto_type mod_path = _t1363.data.DImport.path;
__auto_type alias = _t1363.data.DImport.alias;
#line 438 "src/resolver.tr"
            ModuleResolver_resolve_module_path(self, mod_path);
#line 439 "src/resolver.tr"
            if ((!self->last_found)) {
#line 440 "src/resolver.tr"
                ({ TrStr _ord_t1364 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((path), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ModuleResolver__import_line(self, source, mod_path))))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [N-7] Module '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (mod_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' was not found.\n      FIX: check the module path (dots for directories), or add its directory to TAURARO_PATH.", 111LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->import_errors, _ord_t1364); _tr_str_release(_ord_t1364); });
            }
        } else if (_t1363.tag == Decl_DFromImport) {
            __auto_type mod_path = _t1363.data.DFromImport.path;
__auto_type items = _t1363.data.DFromImport.items;
#line 442 "src/resolver.tr"
            ModuleResolver_resolve_module_path(self, mod_path);
#line 443 "src/resolver.tr"
            if ((!self->last_found)) {
#line 444 "src/resolver.tr"
                ({ TrStr _ord_t1365 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((path), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ModuleResolver__import_line(self, source, mod_path))))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [N-7] Module '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (mod_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' was not found.\n      FIX: check the module path (dots for directories), or add its directory to TAURARO_PATH.", 111LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->import_errors, _ord_t1365); _tr_str_release(_ord_t1365); });
            } else {
#line 446 "src/resolver.tr"
                long long ii = 0LL;
#line 447 "src/resolver.tr"
                while ((ii < items->len)) {
#line 448 "src/resolver.tr"
                    ({ __auto_type _ord_t1366 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((path), (_tr_str_lit_len("|", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ModuleResolver__import_line(self, source, mod_path))))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("|", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (mod_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("|", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t1367 = (({ TrStr _tr_cl = (_ord_t1366); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (((ImportItem*)List_ptr_get(items, ii))->name)); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->pending_syms, _ord_t1367); _tr_str_release(_ord_t1367); });
#line 449 "src/resolver.tr"
                    ii = (ii + 1LL);
                }
            }
        } else if (1) {
            __auto_type _ = _t1363;
#line 459 "src/resolver.tr"
            if (file_trusted) {
#line 460 "src/resolver.tr"
                ModuleResolver__mark_decl_lib(self, decl_ptr);
            }
#line 461 "src/resolver.tr"
            List_ptr_append(self->all_decls, decl_ptr);
#line 462 "src/resolver.tr"
            ({ TrStr _apt_t1368 = _tr_str_retain(self->current_mod); List_TrStr_append(self->all_decl_modules, _apt_t1368); _tr_str_release(_apt_t1368); });
        }
#line 463 "src/resolver.tr"
        i = (i + 1LL);
    }
    _tr_str_release(source);
    _tr_obj_release(lexer, _trdrop_Lexer);
    _tr_obj_release(parser, _trdrop_Parser);
    _tr_obj_release(prog, _trdrop_Program);
}

__attribute__((hot)) void ModuleResolver__dedupe_private_fns(ModuleResolver* self, List_Token* tokens, TrStr path, bool is_root, bool trusted) {
#line 472 "src/resolver.tr"
    bool exempt = (((is_root || trusted) || ModuleResolver__contains(self, path, _tr_str_lit_len("core/", 5LL))) || ModuleResolver__contains(self, path, _tr_str_lit_len("core\\", 5LL)));
#line 473 "src/resolver.tr"
    TrMap* renames = _tr_dict_new(8LL);
#line 474 "src/resolver.tr"
    long long depth = 0LL;
#line 475 "src/resolver.tr"
    long long i = 0LL;
#line 476 "src/resolver.tr"
    while ((i < tokens->len)) {
#line 477 "src/resolver.tr"
        long long nxt = 0LL;
#line 478 "src/resolver.tr"
        __auto_type _t1369 = List_Token_get(tokens, i);
        if (_t1369.tag == Token_Indent) {
            depth = (depth + 1LL);
        } else if (_t1369.tag == Token_Dedent) {
            depth = (depth - 1LL);
        } else if (_t1369.tag == Token_KwDef) {
#line 482 "src/resolver.tr"
            if (((depth == 0LL) && ((i + 1LL) < tokens->len))) {
#line 483 "src/resolver.tr"
                bool is_pub = false;
#line 484 "src/resolver.tr"
                if ((i > 0LL)) {
#line 485 "src/resolver.tr"
                    __auto_type _t1370 = List_Token_get(tokens, (i - 1LL));
                    if (_t1370.tag == Token_KwPub) {
                        is_pub = true;
                    } else if (1) {
                        __auto_type _ = _t1370;
                        /* pass */
                    }
                }
#line 488 "src/resolver.tr"
                if ((!is_pub)) {
#line 489 "src/resolver.tr"
                    __auto_type _t1371 = List_Token_get(tokens, (i + 1LL));
                    if (_t1371.tag == Token_Ident) {
                        __auto_type nm = _t1371.data.Ident.name;
#line 491 "src/resolver.tr"
                        if (((!_tr_str_eqv((nm), (_tr_str_lit_len("main", 4LL)))) && (!_tr_str_starts_withv((nm), (_tr_str_lit_len("_tr", 3LL)))))) {
#line 492 "src/resolver.tr"
                            if (_tr_dict_contains(self->fn_owner, _tr_strz(nm))) {
#line 493 "src/resolver.tr"
                                if ((({ TrStr _cmpa_t1372 = (_tr_str_retain(_tr_str_unbox(_tr_dict_get(self->fn_owner, _tr_strz(nm))))); TrStr _cmpb_t1373 = (path); _Bool _cmpr_t1374 = !_tr_str_eqv(_cmpa_t1372, _cmpb_t1373); _tr_str_release(_cmpa_t1372); _cmpr_t1374; }) && (!exempt))) {
#line 494 "src/resolver.tr"
                                    ({ TrStr _dvt_t1375 = (({ TrStr _tr_cl = (_tr_strx_concatv((nm), (_tr_str_lit_len("__", 2LL)))); TrStr _tr_cr = (ModuleResolver__path_tag(self, path)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _tr_dict_set_str(renames, _tr_strz(nm), _tr_str_box(_tr_str_retain(_dvt_t1375))); _tr_str_release(_dvt_t1375); });
                                }
                            } else {
#line 496 "src/resolver.tr"
                                _tr_dict_set_str(self->fn_owner, _tr_strz(nm), _tr_str_box(_tr_str_retain(path)));
                            }
                        }
                    } else if (1) {
                        __auto_type _ = _t1371;
                        /* pass */
                    }
                }
            }
        } else if (1) {
            __auto_type _ = _t1369;
            /* pass */
        }
#line 499 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 500 "src/resolver.tr"
    if ((((long long)renames->len) == 0LL)) {
#line 500 "src/resolver.tr"
        Dict_free_strval(renames);
        return;
    }
#line 501 "src/resolver.tr"
    depth = 0LL;
#line 502 "src/resolver.tr"
    i = 0LL;
#line 503 "src/resolver.tr"
    while ((i < tokens->len)) {
#line 504 "src/resolver.tr"
        Token tk = List_Token_get(tokens, i);
#line 505 "src/resolver.tr"
        __auto_type _t1376 = tk;
        if (_t1376.tag == Token_Indent) {
            depth = (depth + 1LL);
        } else if (_t1376.tag == Token_Dedent) {
            depth = (depth - 1LL);
        } else if (_t1376.tag == Token_Ident) {
            __auto_type nm = _t1376.data.Ident.name;
#line 509 "src/resolver.tr"
            if (_tr_dict_contains(renames, _tr_strz(nm))) {
#line 510 "src/resolver.tr"
                bool prev_dot = false;
#line 511 "src/resolver.tr"
                bool prev_def = false;
#line 512 "src/resolver.tr"
                bool prev_open = false;
#line 513 "src/resolver.tr"
                if ((i > 0LL)) {
#line 514 "src/resolver.tr"
                    __auto_type _t1377 = List_Token_get(tokens, (i - 1LL));
                    if (_t1377.tag == Token_Dot) {
                        prev_dot = true;
                    } else if (_t1377.tag == Token_KwDef) {
                        prev_def = true;
                    } else if (_t1377.tag == Token_LParen) {
                        prev_open = true;
                    } else if (_t1377.tag == Token_Comma) {
                        prev_open = true;
                    } else if (1) {
                        __auto_type _ = _t1377;
                        /* pass */
                    }
                }
#line 520 "src/resolver.tr"
                bool next_call = false;
#line 521 "src/resolver.tr"
                bool next_arg_end = false;
#line 522 "src/resolver.tr"
                if (((i + 1LL) < tokens->len)) {
#line 523 "src/resolver.tr"
                    __auto_type _t1378 = List_Token_get(tokens, (i + 1LL));
                    if (_t1378.tag == Token_LParen) {
                        next_call = true;
                    } else if (_t1378.tag == Token_Comma) {
                        next_arg_end = true;
                    } else if (_t1378.tag == Token_RParen) {
                        next_arg_end = true;
                    } else if (1) {
                        __auto_type _ = _t1378;
                        /* pass */
                    }
                }
#line 528 "src/resolver.tr"
                bool hit = false;
#line 529 "src/resolver.tr"
                if ((!prev_dot)) {
#line 530 "src/resolver.tr"
                    if (prev_def) {
#line 531 "src/resolver.tr"
                        hit = ((depth == 0LL) && next_call);
                    } else if (next_call) {
#line 533 "src/resolver.tr"
                        hit = true;
                    } else if ((prev_open && next_arg_end)) {
#line 535 "src/resolver.tr"
                        hit = true;
                    }
                }
#line 536 "src/resolver.tr"
                if (hit) {
#line 536 "src/resolver.tr"
                    tokens->data[(_tr_bounds_check(i, tokens->len), i)] = ({ TrStr _at_t1379 = (_tr_str_retain(_tr_str_unbox(_tr_dict_get(renames, _tr_strz(nm))))); __auto_type _wr = (Token_ctor_Ident(_at_t1379)); _tr_str_release(_at_t1379); _wr; });
                }
            }
        } else if (1) {
            __auto_type _ = _t1376;
            /* pass */
        }
#line 538 "src/resolver.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) TrStr ModuleResolver__path_tag(ModuleResolver* self, TrStr path) {
#line 542 "src/resolver.tr"
    StringBuilder* sb = StringBuilder_init((_tr_str_lenv((path)) + 1LL));
#line 543 "src/resolver.tr"
    long long i = 0LL;
#line 544 "src/resolver.tr"
    while ((i < _tr_str_lenv((path)))) {
#line 545 "src/resolver.tr"
        long long c = _tr_str_char_at_codev((path), i);
#line 546 "src/resolver.tr"
        if (((((c >= 48LL) && (c <= 57LL)) || ((c >= 65LL) && (c <= 90LL))) || ((c >= 97LL) && (c <= 122LL)))) {
#line 547 "src/resolver.tr"
            StringBuilder_append_char(sb, c);
        } else {
#line 549 "src/resolver.tr"
            StringBuilder_append_char(sb, 95LL);
        }
#line 550 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 551 "src/resolver.tr"
    TrStr out = StringBuilder_to_owned(sb);
#line 552 "src/resolver.tr"
    StringBuilder__tr_fn_free(sb);
#line 553 "src/resolver.tr"
    TrStr _trret161 = _tr_str_retain(out);
    _tr_str_release(out);
    return _trret161;
}

__attribute__((hot)) bool ModuleResolver__path_is_lib(ModuleResolver* self, TrStr path) {
#line 561 "src/resolver.tr"
    return ModuleResolver__under_tauraro_dir(self, path, _tr_str_lit_len("std", 3LL));
}

__attribute__((hot)) bool ModuleResolver__under_tauraro_dir(ModuleResolver* self, TrStr path, TrStr seg) {
#line 565 "src/resolver.tr"
    long long n = _tr_str_lenv((path));
#line 566 "src/resolver.tr"
    long long start = 0LL;
#line 567 "src/resolver.tr"
    long long i = 0LL;
#line 568 "src/resolver.tr"
    while ((i < n)) {
#line 569 "src/resolver.tr"
        long long c = _tr_str_char_at_codev((path), i);
#line 570 "src/resolver.tr"
        if (((c == 47LL) || (c == 92LL))) {
#line 571 "src/resolver.tr"
            if (((i > start) && ({ TrStr _cmpa_t1380 = (_tr_str_slicev((path), start, i)); TrStr _cmpb_t1381 = (seg); _Bool _cmpr_t1382 = _tr_str_eqv(_cmpa_t1380, _cmpb_t1381); _tr_str_release(_cmpa_t1380); _cmpr_t1382; }))) {
#line 572 "src/resolver.tr"
                TrStr parent = _tr_str_lit_len(".", 1LL);
#line 573 "src/resolver.tr"
                if ((start > 0LL)) {
#line 573 "src/resolver.tr"
                    TrStr _strtmp_t1383 = _tr_str_slicev((path), 0LL, (start - 1LL));
                    _tr_str_release(parent);
                    parent = _strtmp_t1383;
                }
#line 574 "src/resolver.tr"
                if (ModuleResolver__is_tauraro_root(self, parent)) {
#line 574 "src/resolver.tr"
                    _tr_str_release(parent);
                    return true;
                }
            }
#line 575 "src/resolver.tr"
            start = (i + 1LL);
        }
#line 576 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 577 "src/resolver.tr"
    return false;
}

__attribute__((hot)) bool ModuleResolver__is_tauraro_root(ModuleResolver* self, TrStr dir) {
#line 580 "src/resolver.tr"
    if (_tr_dict_contains(self->root_cache, _tr_strz(dir))) {
#line 580 "src/resolver.tr"
        return ((bool)(uintptr_t)_tr_dict_get(self->root_cache, _tr_strz(dir)));
    }
#line 581 "src/resolver.tr"
    bool ok = ({ TrStr _at_t1384 = (_tr_strx_concatv((dir), (_tr_str_lit_len("/runtime/tauraro_rt.h", 21LL)))); __auto_type _wr = (file_exists(_at_t1384)); _tr_str_release(_at_t1384); _wr; });
#line 582 "src/resolver.tr"
    _tr_dict_set(self->root_cache, _tr_strz(dir), ok);
#line 583 "src/resolver.tr"
    return ok;
}

__attribute__((hot)) bool ModuleResolver__trust_pragma_honoured(ModuleResolver* self, TrStr path, TrStr source) {
#line 590 "src/resolver.tr"
    if ((!ModuleResolver__source_is_trusted(self, source))) {
#line 590 "src/resolver.tr"
        return false;
    }
#line 591 "src/resolver.tr"
    if (((ModuleResolver__path_is_lib(self, path) || ModuleResolver__under_tauraro_dir(self, path, _tr_str_lit_len("src", 3LL))) || ModuleResolver__under_tauraro_dir(self, path, _tr_str_lit_len("tools", 5LL)))) {
#line 591 "src/resolver.tr"
        return true;
    }
#line 592 "src/resolver.tr"
    TrStr base = ModuleResolver_base_of_path(self, path);
#line 593 "src/resolver.tr"
    if (_tr_str_ends_withv((base), (_tr_str_lit_len(".tr", 3LL)))) {
#line 593 "src/resolver.tr"
        TrStr _strtmp_t1385 = _tr_str_slicev((base), 0LL, (_tr_str_lenv((base)) - 3LL));
        _tr_str_release(base);
        base = _strtmp_t1385;
    }
#line 594 "src/resolver.tr"
    TrStr noext = _tr_str_retain(path);
#line 595 "src/resolver.tr"
    if (_tr_str_ends_withv((noext), (_tr_str_lit_len(".tr", 3LL)))) {
#line 595 "src/resolver.tr"
        TrStr _strtmp_t1386 = _tr_str_slicev((noext), 0LL, (_tr_str_lenv((noext)) - 3LL));
        _tr_str_release(noext);
        noext = _strtmp_t1386;
    }
#line 596 "src/resolver.tr"
    long long ai = 0LL;
#line 597 "src/resolver.tr"
    while ((ai < self->allow_trusted->len)) {
#line 598 "src/resolver.tr"
        TrStr want = List_TrStr_get(self->allow_trusted, ai);
#line 599 "src/resolver.tr"
        if ((((_tr_str_eqv((want), (path)) || _tr_str_eqv((want), (noext))) || ((!_tr_str_eqv((self->current_mod), (_tr_str_lit_len("", 0LL)))) && _tr_str_eqv((want), (self->current_mod)))) || (_tr_str_eqv((self->current_mod), (_tr_str_lit_len("", 0LL))) && _tr_str_eqv((want), (base))))) {
#line 600 "src/resolver.tr"
            List_bool_set(self->allow_used, ai, true);
#line 601 "src/resolver.tr"
            ({ TrStr _at_t1387 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("module '", 8LL)), (want))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' (", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(") is trusted by --allow-trusted: its raw-pointer code is exempt from [P-2] and from the --strict checks.", 104LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->trust_notes, _at_t1387); _tr_str_release(_at_t1387); });
#line 602 "src/resolver.tr"
            _tr_str_release(base);
            _tr_str_release(noext);
            _tr_str_release(want);
            return true;
        }
#line 603 "src/resolver.tr"
        ai = (ai + 1LL);
        _tr_str_release(want);
    }
#line 604 "src/resolver.tr"
    long long tl = ModuleResolver__line_of(self, source, _tr_str_lit_len("@trusted", 8LL));
#line 605 "src/resolver.tr"
    ({ __auto_type _ord_t1388 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((path), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(tl)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [U-2] the `# @trusted` pragma of this module is ignored: only the standard library and the compiler's own modules may declare themselves trusted, so its raw-pointer code is still checked ([P-2], and the --strict checks).\n      FIX: put raw-pointer operations in `unsafe:` blocks, or vouch for the module explicitly with `--allow-trusted=", 339LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t1389 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t1388); TrStr _tr_cr = (ModuleResolver__mod_label(self, path)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("`.", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->trust_warnings, _ord_t1389); _tr_str_release(_ord_t1389); });
#line 606 "src/resolver.tr"
    _tr_str_release(base);
    _tr_str_release(noext);
    return false;
}

__attribute__((hot)) TrStr ModuleResolver__mod_label(ModuleResolver* self, TrStr path) {
#line 609 "src/resolver.tr"
    if ((!_tr_str_eqv((self->current_mod), (_tr_str_lit_len("", 0LL))))) {
#line 609 "src/resolver.tr"
        return _tr_str_retain(self->current_mod);
    }
#line 610 "src/resolver.tr"
    TrStr base = ModuleResolver_base_of_path(self, path);
#line 611 "src/resolver.tr"
    if (_tr_str_ends_withv((base), (_tr_str_lit_len(".tr", 3LL)))) {
#line 611 "src/resolver.tr"
        TrStr _strtmp_t1390 = _tr_str_slicev((base), 0LL, (_tr_str_lenv((base)) - 3LL));
        _tr_str_release(base);
        base = _strtmp_t1390;
    }
#line 612 "src/resolver.tr"
    TrStr _trret162 = _tr_str_retain(base);
    _tr_str_release(base);
    return _trret162;
}

__attribute__((hot)) long long ModuleResolver__line_of(ModuleResolver* self, TrStr source, TrStr needle) {
#line 616 "src/resolver.tr"
    long long at = _tr_str_index_ofv((source), (needle));
#line 617 "src/resolver.tr"
    if ((at < 0LL)) {
#line 617 "src/resolver.tr"
        return 1LL;
    }
#line 618 "src/resolver.tr"
    long long ln = 1LL;
#line 619 "src/resolver.tr"
    long long i = 0LL;
#line 620 "src/resolver.tr"
    while ((i < at)) {
#line 621 "src/resolver.tr"
        if ((_tr_str_char_at_codev((source), i) == 10LL)) {
#line 621 "src/resolver.tr"
            ln = (ln + 1LL);
        }
#line 622 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 623 "src/resolver.tr"
    return ln;
}

__attribute__((hot)) bool ModuleResolver__source_is_trusted(ModuleResolver* self, TrStr source) {
#line 627 "src/resolver.tr"
    long long n = _tr_str_lenv((source));
#line 628 "src/resolver.tr"
    long long lim = 400LL;
#line 629 "src/resolver.tr"
    if ((n < lim)) {
#line 629 "src/resolver.tr"
        lim = n;
    }
#line 630 "src/resolver.tr"
    if ((lim <= 0LL)) {
#line 630 "src/resolver.tr"
        return false;
    }
#line 631 "src/resolver.tr"
    return ({ TrStr _at_t1391 = (_tr_str_slicev((source), 0LL, lim)); __auto_type _wr = (ModuleResolver__contains(self, _at_t1391, _tr_str_lit_len("@trusted", 8LL))); _tr_str_release(_at_t1391); _wr; });
}

__attribute__((hot)) bool ModuleResolver__contains(ModuleResolver* self, TrStr hay, TrStr needle) {
#line 634 "src/resolver.tr"
    long long hl = _tr_str_lenv((hay));
#line 635 "src/resolver.tr"
    long long nl = _tr_str_lenv((needle));
#line 636 "src/resolver.tr"
    if (((nl == 0LL) || (nl > hl))) {
#line 636 "src/resolver.tr"
        return false;
    }
#line 637 "src/resolver.tr"
    long long i = 0LL;
#line 638 "src/resolver.tr"
    while (((i + nl) <= hl)) {
#line 639 "src/resolver.tr"
        if (({ TrStr _cmpa_t1392 = (_tr_str_slicev((hay), i, (i + nl))); TrStr _cmpb_t1393 = (needle); _Bool _cmpr_t1394 = _tr_str_eqv(_cmpa_t1392, _cmpb_t1393); _tr_str_release(_cmpa_t1392); _cmpr_t1394; })) {
#line 639 "src/resolver.tr"
            return true;
        }
#line 640 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 641 "src/resolver.tr"
    return false;
}

__attribute__((hot)) void ModuleResolver__mark_decl_lib(ModuleResolver* self, Decl* dp) {
#line 645 "src/resolver.tr"
    if ((((unsigned long long)(dp)) == ((unsigned long long)(0LL)))) {
#line 645 "src/resolver.tr"
        return;
    }
#line 646 "src/resolver.tr"
    __auto_type _t1395 = (*dp);
    if (_t1395.tag == Decl_DFunction) {
        __auto_type f = _t1395.data.DFunction.func;
        f->is_lib = true;
    } else if (_t1395.tag == Decl_DClass) {
        __auto_type c = _t1395.data.DClass.cls;
        ModuleResolver__mark_methods_lib(self, c);
    } else if (_t1395.tag == Decl_DActor) {
        __auto_type c = _t1395.data.DActor.cls;
        ModuleResolver__mark_methods_lib(self, c);
    } else if (_t1395.tag == Decl_DExtend) {
        __auto_type ms = _t1395.data.DExtend.methods;
#line 651 "src/resolver.tr"
        long long i = 0LL;
#line 652 "src/resolver.tr"
        while ((i < ms->len)) {
#line 653 "src/resolver.tr"
            ((FunctionDef*)List_ptr_get(ms, i))->is_lib = true;
#line 654 "src/resolver.tr"
            i = (i + 1LL);
        }
    } else if (1) {
        __auto_type _ = _t1395;
        /* pass */
    }
}

__attribute__((hot)) void ModuleResolver__mark_methods_lib(ModuleResolver* self, ClassDef* c) {
#line 658 "src/resolver.tr"
    long long i = 0LL;
#line 659 "src/resolver.tr"
    while ((i < c->methods->len)) {
#line 660 "src/resolver.tr"
        ((FunctionDef*)List_ptr_get(c->methods, i))->is_lib = true;
#line 661 "src/resolver.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void ModuleResolver_resolve_recursive(ModuleResolver* self, TrStr path) {
#line 665 "src/resolver.tr"
    ModuleResolver_resolve_file(self, path, false);
}

__attribute__((hot)) void ModuleResolver_resolve_module_path(ModuleResolver* self, TrStr mod_path) {
#line 675 "src/resolver.tr"
    long long n = 0LL;
#line 676 "src/resolver.tr"
    char* p = ((char*)(_tr_strz(mod_path)));
#line 677 "src/resolver.tr"
    while ((((long long)((*_TR_PTR_OFF(p, n)))) != 0LL)) {
#line 677 "src/resolver.tr"
        n = (n + 1LL);
    }
#line 678 "src/resolver.tr"
    TrStr dir_path = _tr_str_slicev((mod_path), 0LL, n);
#line 679 "src/resolver.tr"
    char* bp = ((char*)(_tr_strz(dir_path)));
#line 680 "src/resolver.tr"
    long long j = 0LL;
#line 681 "src/resolver.tr"
    while ((j < n)) {
#line 682 "src/resolver.tr"
        if ((((long long)((*_TR_PTR_OFF(bp, j)))) == 46LL)) {
#line 683 "src/resolver.tr"
            /* unsafe block */
#line 683 "src/resolver.tr"
            (*_TR_PTR_OFF(bp, j) = ((char)(47LL)));
        }
#line 684 "src/resolver.tr"
        j = (j + 1LL);
    }
#line 687 "src/resolver.tr"
    TrStr saved_mod = _tr_str_retain(self->current_mod);
#line 688 "src/resolver.tr"
    TrStr _sfo_t1396 = self->current_mod;
    self->current_mod = _tr_str_retain(mod_path);
    _tr_str_release(_sfo_t1396);
#line 691 "src/resolver.tr"
    long long sidx = 0LL;
#line 692 "src/resolver.tr"
    while ((sidx < self->search_paths->len)) {
#line 693 "src/resolver.tr"
        TrStr base = List_TrStr_get(self->search_paths, sidx);
#line 696 "src/resolver.tr"
        TrStr pkg_path = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((base), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (dir_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("/mod.tr", 7LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 697 "src/resolver.tr"
        if (file_exists(pkg_path)) {
#line 704 "src/resolver.tr"
            ({ TrStr _at_t1397 = (({ TrStr _tr_cl = (_tr_strx_concatv((base), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (dir_path)); _tr_str_release(_tr_cl); _tr_cres; })); ModuleResolver_add_search_path(self, _at_t1397); _tr_str_release(_at_t1397); });
#line 705 "src/resolver.tr"
            ({ TrStr _at_t1398 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((base), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (dir_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("/src", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); ModuleResolver_add_search_path(self, _at_t1398); _tr_str_release(_at_t1398); });
#line 706 "src/resolver.tr"
            bool already = _tr_dict_contains(self->visited, _tr_strz(pkg_path));
#line 707 "src/resolver.tr"
            ModuleResolver_resolve_file(self, pkg_path, false);
#line 708 "src/resolver.tr"
            if ((!already)) {
#line 709 "src/resolver.tr"
                List_TrStr_append(self->mod_dot_paths, mod_path);
#line 710 "src/resolver.tr"
                List_TrStr_append(self->mod_file_paths, pkg_path);
            }
#line 711 "src/resolver.tr"
            TrStr _sfo_t1399 = self->current_mod;
            self->current_mod = _tr_str_retain(saved_mod);
            _tr_str_release(_sfo_t1399);
#line 712 "src/resolver.tr"
            self->last_found = true;
#line 713 "src/resolver.tr"
            _tr_str_release(dir_path);
            _tr_str_release(saved_mod);
            _tr_str_release(base);
            _tr_str_release(pkg_path);
            return;
        }
#line 716 "src/resolver.tr"
        TrStr flat_path = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((base), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (dir_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".tr", 3LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 717 "src/resolver.tr"
        if (file_exists(flat_path)) {
#line 718 "src/resolver.tr"
            bool already = _tr_dict_contains(self->visited, _tr_strz(flat_path));
#line 719 "src/resolver.tr"
            ModuleResolver_resolve_file(self, flat_path, false);
#line 720 "src/resolver.tr"
            if ((!already)) {
#line 721 "src/resolver.tr"
                List_TrStr_append(self->mod_dot_paths, mod_path);
#line 722 "src/resolver.tr"
                List_TrStr_append(self->mod_file_paths, flat_path);
            }
#line 723 "src/resolver.tr"
            TrStr _sfo_t1400 = self->current_mod;
            self->current_mod = _tr_str_retain(saved_mod);
            _tr_str_release(_sfo_t1400);
#line 724 "src/resolver.tr"
            self->last_found = true;
#line 725 "src/resolver.tr"
            _tr_str_release(dir_path);
            _tr_str_release(saved_mod);
            _tr_str_release(base);
            _tr_str_release(pkg_path);
            _tr_str_release(flat_path);
            return;
        }
#line 733 "src/resolver.tr"
        TrStr pkg_src_path = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((base), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (dir_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("/src/", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (ModuleResolver_base_of_path(self, dir_path)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".tr", 3LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 734 "src/resolver.tr"
        if (file_exists(pkg_src_path)) {
#line 740 "src/resolver.tr"
            ({ TrStr _at_t1401 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((base), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (dir_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("/src", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); ModuleResolver_add_search_path(self, _at_t1401); _tr_str_release(_at_t1401); });
#line 741 "src/resolver.tr"
            bool already3 = _tr_dict_contains(self->visited, _tr_strz(pkg_src_path));
#line 742 "src/resolver.tr"
            ModuleResolver_resolve_file(self, pkg_src_path, false);
#line 743 "src/resolver.tr"
            if ((!already3)) {
#line 744 "src/resolver.tr"
                List_TrStr_append(self->mod_dot_paths, mod_path);
#line 745 "src/resolver.tr"
                List_TrStr_append(self->mod_file_paths, pkg_src_path);
            }
#line 746 "src/resolver.tr"
            TrStr _sfo_t1402 = self->current_mod;
            self->current_mod = _tr_str_retain(saved_mod);
            _tr_str_release(_sfo_t1402);
#line 747 "src/resolver.tr"
            self->last_found = true;
#line 748 "src/resolver.tr"
            _tr_str_release(dir_path);
            _tr_str_release(saved_mod);
            _tr_str_release(base);
            _tr_str_release(pkg_path);
            _tr_str_release(flat_path);
            _tr_str_release(pkg_src_path);
            return;
        }
#line 750 "src/resolver.tr"
        sidx = (sidx + 1LL);
        _tr_str_release(base);
        _tr_str_release(pkg_path);
        _tr_str_release(flat_path);
        _tr_str_release(pkg_src_path);
    }
#line 752 "src/resolver.tr"
    TrStr _sfo_t1403 = self->current_mod;
    self->current_mod = _tr_str_retain(saved_mod);
    _tr_str_release(_sfo_t1403);
#line 753 "src/resolver.tr"
    self->last_found = false;
    _tr_str_release(dir_path);
    _tr_str_release(saved_mod);
}

__attribute__((hot)) bool decl_is_pub(Decl d) {
#line 38 "src/resolver.tr"
    __auto_type _t1404 = d;
    if (_t1404.tag == Decl_DFunction) {
        __auto_type f = _t1404.data.DFunction.func;
#line 40 "src/resolver.tr"
        bool _trret153 = f->is_public;
        return _trret153;
    } else if (_t1404.tag == Decl_DClass) {
        __auto_type c = _t1404.data.DClass.cls;
#line 42 "src/resolver.tr"
        bool _trret154 = c->is_public;
        return _trret154;
    } else if (_t1404.tag == Decl_DEnum) {
        __auto_type e = _t1404.data.DEnum.enm;
#line 44 "src/resolver.tr"
        bool _trret155 = e->is_public;
        return _trret155;
    } else if (_t1404.tag == Decl_DInterface) {
        __auto_type i = _t1404.data.DInterface.iface;
#line 46 "src/resolver.tr"
        bool _trret156 = i->is_public;
        return _trret156;
    } else if (_t1404.tag == Decl_DActor) {
        __auto_type c = _t1404.data.DActor.cls;
#line 48 "src/resolver.tr"
        bool _trret157 = c->is_public;
        return _trret157;
    } else if (_t1404.tag == Decl_DExtern) {
        __auto_type abi = _t1404.data.DExtern.abi;
__auto_type funcs = _t1404.data.DExtern.functions;
#line 50 "src/resolver.tr"
        return true;
    } else if (_t1404.tag == Decl_DExtend) {
        __auto_type target = _t1404.data.DExtend.target;
__auto_type methods = _t1404.data.DExtend.methods;
#line 52 "src/resolver.tr"
        return true;
    } else if (_t1404.tag == Decl_DDecoratorDef) {
        __auto_type f = _t1404.data.DDecoratorDef.func;
#line 54 "src/resolver.tr"
        bool _trret158 = f->is_public;
        return _trret158;
    } else if (1) {
        __auto_type _ = _t1404;
#line 56 "src/resolver.tr"
        return false;
    }
}

