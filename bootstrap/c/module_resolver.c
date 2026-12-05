#include "tauraro_types.h"


__attribute__((malloc,returns_nonnull,hot)) ModuleResolver* ModuleResolver_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 89 "src/resolver.tr"
    ModuleResolver* r = ((ModuleResolver*)_tr_obj_alloc(sizeof(ModuleResolver)));
#line 90 "src/resolver.tr"
    { void* _cfn_t1336 = (void*)(_tr_dict_new(128LL)); void* _cfo_t1336 = (void*)(r->visited); r->visited = (TrMap*)_cfn_t1336; _tr_ar_coll(_cfo_t1336, ({ static const _TrDropDesc _tdd_t1335 = {_TR_DK_DICT, 0, 0}; &_tdd_t1335; })); }
#line 91 "src/resolver.tr"
    { void* _cfn_t1338 = (void*)((void*)List_ptr_new()); void* _cfo_t1338 = (void*)(r->all_decls); r->all_decls = (List_ptr*)_cfn_t1338; _tr_ar_coll(_cfo_t1338, ({ static const _TrDropDesc _tdd_t1337 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1337; })); }
#line 92 "src/resolver.tr"
    { void* _cfn_t1340 = (void*)((void*)List_TrStr_new()); void* _cfo_t1340 = (void*)(r->search_paths); r->search_paths = (List_TrStr*)_cfn_t1340; _tr_ar_coll(_cfo_t1340, ({ static const _TrDropDesc _tdd_t1339 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1339; })); }
#line 93 "src/resolver.tr"
    { void* _cfn_t1342 = (void*)((void*)List_TrStr_new()); void* _cfo_t1342 = (void*)(r->mod_dot_paths); r->mod_dot_paths = (List_TrStr*)_cfn_t1342; _tr_ar_coll(_cfo_t1342, ({ static const _TrDropDesc _tdd_t1341 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1341; })); }
#line 94 "src/resolver.tr"
    { void* _cfn_t1344 = (void*)((void*)List_TrStr_new()); void* _cfo_t1344 = (void*)(r->mod_file_paths); r->mod_file_paths = (List_TrStr*)_cfn_t1344; _tr_ar_coll(_cfo_t1344, ({ static const _TrDropDesc _tdd_t1343 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1343; })); }
#line 95 "src/resolver.tr"
    { void* _cfn_t1346 = (void*)((void*)List_TrStr_new()); void* _cfo_t1346 = (void*)(r->all_decl_modules); r->all_decl_modules = (List_TrStr*)_cfn_t1346; _tr_ar_coll(_cfo_t1346, ({ static const _TrDropDesc _tdd_t1345 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1345; })); }
#line 96 "src/resolver.tr"
    TrStr _sfo_t1347 = r->current_mod;
    r->current_mod = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t1347);
#line 97 "src/resolver.tr"
    r->parse_errors = 0LL;
#line 98 "src/resolver.tr"
    { void* _cfn_t1350 = (void*)(_tr_dict_new(256LL)); void* _cfo_t1350 = (void*)(r->fn_owner); r->fn_owner = (TrMap*)_cfn_t1350; _tr_ar_coll(_cfo_t1350, ({ static const _TrDropDesc _tdd_t1348 = {_TR_DK_STRBOX, 0, 0}; static const _TrDropDesc _tdd_t1349 = {_TR_DK_DICT, &_tdd_t1348, 0}; &_tdd_t1349; })); }
#line 99 "src/resolver.tr"
    { void* _cfn_t1352 = (void*)((void*)List_TrStr_new()); void* _cfo_t1352 = (void*)(r->import_errors); r->import_errors = (List_TrStr*)_cfn_t1352; _tr_ar_coll(_cfo_t1352, ({ static const _TrDropDesc _tdd_t1351 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1351; })); }
#line 100 "src/resolver.tr"
    { void* _cfn_t1354 = (void*)((void*)List_TrStr_new()); void* _cfo_t1354 = (void*)(r->pending_syms); r->pending_syms = (List_TrStr*)_cfn_t1354; _tr_ar_coll(_cfo_t1354, ({ static const _TrDropDesc _tdd_t1353 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1353; })); }
#line 101 "src/resolver.tr"
    r->last_found = true;
#line 102 "src/resolver.tr"
    { void* _cfn_t1356 = (void*)((void*)List_TrStr_new()); void* _cfo_t1356 = (void*)(r->allow_trusted); r->allow_trusted = (List_TrStr*)_cfn_t1356; _tr_ar_coll(_cfo_t1356, ({ static const _TrDropDesc _tdd_t1355 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1355; })); }
#line 103 "src/resolver.tr"
    r->audit_root = false;
#line 104 "src/resolver.tr"
    { void* _cfn_t1358 = (void*)((void*)List_bool_new()); void* _cfo_t1358 = (void*)(r->allow_used); r->allow_used = (List_bool*)_cfn_t1358; _tr_ar_coll(_cfo_t1358, ({ static const _TrDropDesc _tdd_t1357 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t1357; })); }
#line 105 "src/resolver.tr"
    { void* _cfn_t1360 = (void*)((void*)List_TrStr_new()); void* _cfo_t1360 = (void*)(r->trust_notes); r->trust_notes = (List_TrStr*)_cfn_t1360; _tr_ar_coll(_cfo_t1360, ({ static const _TrDropDesc _tdd_t1359 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1359; })); }
#line 106 "src/resolver.tr"
    { void* _cfn_t1362 = (void*)((void*)List_TrStr_new()); void* _cfo_t1362 = (void*)(r->trust_warnings); r->trust_warnings = (List_TrStr*)_cfn_t1362; _tr_ar_coll(_cfo_t1362, ({ static const _TrDropDesc _tdd_t1361 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1361; })); }
#line 107 "src/resolver.tr"
    { void* _cfn_t1364 = (void*)(_tr_dict_new(8LL)); void* _cfo_t1364 = (void*)(r->root_cache); r->root_cache = (TrMap*)_cfn_t1364; _tr_ar_coll(_cfo_t1364, ({ static const _TrDropDesc _tdd_t1363 = {_TR_DK_DICT, 0, 0}; &_tdd_t1363; })); }
#line 108 "src/resolver.tr"
    { void* _cfn_t1366 = (void*)((void*)List_TrStr_new()); void* _cfo_t1366 = (void*)(r->pub_globals); r->pub_globals = (List_TrStr*)_cfn_t1366; _tr_ar_coll(_cfo_t1366, ({ static const _TrDropDesc _tdd_t1365 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1365; })); }
#line 109 "src/resolver.tr"
    List_TrStr_append(r->search_paths, _tr_str_lit_len(".", 1LL));
#line 110 "src/resolver.tr"
    List_TrStr_append(r->search_paths, _tr_str_lit_len("tauraro", 7LL));
#line 111 "src/resolver.tr"
    List_TrStr_append(r->search_paths, _tr_str_lit_len("..", 2LL));
#line 112 "src/resolver.tr"
    List_TrStr_append(r->search_paths, _tr_str_lit_len("../..", 5LL));
#line 113 "src/resolver.tr"
    List_TrStr_append(r->search_paths, _tr_str_lit_len("std", 3LL));
#line 114 "src/resolver.tr"
    return r;
}

__attribute__((hot)) void ModuleResolver_add_search_path(ModuleResolver* self, TrStr p) {
#line 117 "src/resolver.tr"
    if (_tr_str_eqv((p), (_tr_str_lit_len("", 0LL)))) {
#line 117 "src/resolver.tr"
        return;
    }
#line 118 "src/resolver.tr"
    long long i = 0LL;
#line 119 "src/resolver.tr"
    while ((i < self->search_paths->len)) {
#line 120 "src/resolver.tr"
        if (({ TrStr _cmpa_t1367 = (List_TrStr_get(self->search_paths, i)); TrStr _cmpb_t1368 = (p); _Bool _cmpr_t1369 = _tr_str_eqv(_cmpa_t1367, _cmpb_t1368); _tr_str_release(_cmpa_t1367); _cmpr_t1369; })) {
#line 120 "src/resolver.tr"
            return;
        }
#line 121 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 122 "src/resolver.tr"
    List_TrStr_append(self->search_paths, p);
}

__attribute__((hot)) TrStr ModuleResolver_dir_of_path(ModuleResolver* self, TrStr path) {
#line 126 "src/resolver.tr"
    char* p = ((char*)(_tr_strz(path)));
#line 127 "src/resolver.tr"
    long long n = 0LL;
#line 128 "src/resolver.tr"
    while ((((long long)((*_TR_PTR_OFF(p, n)))) != 0LL)) {
#line 128 "src/resolver.tr"
        n = (n + 1LL);
    }
#line 129 "src/resolver.tr"
    long long last = (0LL - 1LL);
#line 130 "src/resolver.tr"
    long long i = 0LL;
#line 131 "src/resolver.tr"
    while ((i < n)) {
#line 132 "src/resolver.tr"
        long long c = ((long long)((*_TR_PTR_OFF(p, i))));
#line 133 "src/resolver.tr"
        if (((c == 47LL) || (c == 92LL))) {
#line 133 "src/resolver.tr"
            last = i;
        }
#line 134 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 135 "src/resolver.tr"
    if ((last < 0LL)) {
#line 135 "src/resolver.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 136 "src/resolver.tr"
    return _tr_str_slicev((path), 0LL, last);
}

__attribute__((hot)) TrStr ModuleResolver_base_of_path(ModuleResolver* self, TrStr path) {
#line 140 "src/resolver.tr"
    char* p = ((char*)(_tr_strz(path)));
#line 141 "src/resolver.tr"
    long long n = 0LL;
#line 142 "src/resolver.tr"
    while ((((long long)((*_TR_PTR_OFF(p, n)))) != 0LL)) {
#line 142 "src/resolver.tr"
        n = (n + 1LL);
    }
#line 143 "src/resolver.tr"
    long long last = (0LL - 1LL);
#line 144 "src/resolver.tr"
    long long i = 0LL;
#line 145 "src/resolver.tr"
    while ((i < n)) {
#line 146 "src/resolver.tr"
        long long c = ((long long)((*_TR_PTR_OFF(p, i))));
#line 147 "src/resolver.tr"
        if (((c == 47LL) || (c == 92LL))) {
#line 147 "src/resolver.tr"
            last = i;
        }
#line 148 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 149 "src/resolver.tr"
    return _tr_str_slicev((path), (last + 1LL), n);
}

__attribute__((hot)) Program* ModuleResolver_resolve_main(ModuleResolver* self, TrStr main_path) {
#line 159 "src/resolver.tr"
    long long dir_end = 0LL;
#line 160 "src/resolver.tr"
    long long ci = 0LL;
#line 161 "src/resolver.tr"
    char* mp = ((char*)(_tr_strz(main_path)));
#line 162 "src/resolver.tr"
    while ((((long long)((*_TR_PTR_OFF(mp, ci)))) != 0LL)) {
#line 163 "src/resolver.tr"
        long long ch = ((long long)((*_TR_PTR_OFF(mp, ci))));
#line 164 "src/resolver.tr"
        if (((ch == 47LL) || (ch == 92LL))) {
#line 165 "src/resolver.tr"
            dir_end = ci;
        }
#line 166 "src/resolver.tr"
        ci = (ci + 1LL);
    }
#line 167 "src/resolver.tr"
    if ((dir_end > 0LL)) {
#line 169 "src/resolver.tr"
        TrStr dir_str = _tr_str_lit_len("", 0LL);
#line 170 "src/resolver.tr"
        { /* unsafe block */
#line 171 "src/resolver.tr"
            TrStr _strtmp_t1370 = _tr_str_slicev((main_path), 0LL, dir_end);
            _tr_str_release(dir_str);
            dir_str = _strtmp_t1370;
        }
#line 172 "src/resolver.tr"
        List_TrStr_append(self->search_paths, dir_str);
#line 176 "src/resolver.tr"
        long long par_end = 0LL;
#line 177 "src/resolver.tr"
        long long pj = 0LL;
#line 178 "src/resolver.tr"
        char* dp = ((char*)(_tr_strz(dir_str)));
#line 179 "src/resolver.tr"
        while ((((long long)((*_TR_PTR_OFF(dp, pj)))) != 0LL)) {
#line 180 "src/resolver.tr"
            long long dch = ((long long)((*_TR_PTR_OFF(dp, pj))));
#line 181 "src/resolver.tr"
            if (((dch == 47LL) || (dch == 92LL))) {
#line 181 "src/resolver.tr"
                par_end = pj;
            }
#line 182 "src/resolver.tr"
            pj = (pj + 1LL);
        }
#line 188 "src/resolver.tr"
        TrStr parent_dir = _tr_str_lit_len(".", 1LL);
#line 189 "src/resolver.tr"
        if ((par_end > 0LL)) {
#line 190 "src/resolver.tr"
            { /* unsafe block */
#line 191 "src/resolver.tr"
                TrStr _strtmp_t1371 = _tr_str_slicev((dir_str), 0LL, par_end);
                _tr_str_release(parent_dir);
                parent_dir = _strtmp_t1371;
            }
#line 192 "src/resolver.tr"
            List_TrStr_append(self->search_paths, parent_dir);
#line 193 "src/resolver.tr"
            long long gp_end = 0LL;
#line 194 "src/resolver.tr"
            long long gj = 0LL;
#line 195 "src/resolver.tr"
            char* gp_p = ((char*)(_tr_strz(parent_dir)));
#line 196 "src/resolver.tr"
            while ((((long long)((*_TR_PTR_OFF(gp_p, gj)))) != 0LL)) {
#line 197 "src/resolver.tr"
                long long gch = ((long long)((*_TR_PTR_OFF(gp_p, gj))));
#line 198 "src/resolver.tr"
                if (((gch == 47LL) || (gch == 92LL))) {
#line 198 "src/resolver.tr"
                    gp_end = gj;
                }
#line 199 "src/resolver.tr"
                gj = (gj + 1LL);
            }
#line 200 "src/resolver.tr"
            if ((gp_end > 0LL)) {
#line 201 "src/resolver.tr"
                TrStr gp_dir = _tr_str_lit_len("", 0LL);
#line 202 "src/resolver.tr"
                { /* unsafe block */
#line 203 "src/resolver.tr"
                    TrStr _strtmp_t1372 = _tr_str_slicev((parent_dir), 0LL, gp_end);
                    _tr_str_release(gp_dir);
                    gp_dir = _strtmp_t1372;
                }
#line 204 "src/resolver.tr"
                List_TrStr_append(self->search_paths, gp_dir);
                _tr_str_release(gp_dir);
            }
        }
#line 212 "src/resolver.tr"
        void* vh = _tr_opendir(_tr_strz(parent_dir));
#line 213 "src/resolver.tr"
        if ((((unsigned long long)(vh)) != ((unsigned long long)(0LL)))) {
#line 214 "src/resolver.tr"
            TrStr vname = _tr_str_wrap(_tr_readdir(vh));
#line 215 "src/resolver.tr"
            while ((!_tr_str_eqv((vname), (_tr_str_lit_len("", 0LL))))) {
#line 216 "src/resolver.tr"
                if (((!_tr_str_eqv((vname), (_tr_str_lit_len(".", 1LL)))) && (!_tr_str_eqv((vname), (_tr_str_lit_len("..", 2LL)))))) {
#line 217 "src/resolver.tr"
                    TrStr vpkg_src = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((parent_dir), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (vname)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("/src", 4LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 218 "src/resolver.tr"
                    if (_tr_dir_exists(_tr_strz(vpkg_src))) {
#line 219 "src/resolver.tr"
                        List_TrStr_append(self->search_paths, vpkg_src);
                    }
                    _tr_str_release(vpkg_src);
                }
#line 220 "src/resolver.tr"
                TrStr _strtmp_t1373 = _tr_str_wrap(_tr_readdir(vh));
                _tr_str_release(vname);
                vname = _strtmp_t1373;
            }
#line 221 "src/resolver.tr"
            _tr_closedir(vh);
            _tr_str_release(vname);
        }
        _tr_str_release(dir_str);
        _tr_str_release(parent_dir);
    }
#line 222 "src/resolver.tr"
    ModuleResolver_resolve_file(self, main_path, true);
#line 223 "src/resolver.tr"
    Program* p = Program_init();
#line 224 "src/resolver.tr"
    long long i = 0LL;
#line 225 "src/resolver.tr"
    while ((i < self->all_decls->len)) {
#line 226 "src/resolver.tr"
        Program_push(p, ((Decl*)List_ptr_get(self->all_decls, i)));
#line 227 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 228 "src/resolver.tr"
    return p;
}

__attribute__((hot)) long long ModuleResolver__import_line(ModuleResolver* self, TrStr source, TrStr mod_path) {
#line 232 "src/resolver.tr"
    long long n = _tr_str_lenv((source));
#line 233 "src/resolver.tr"
    long long start = 0LL;
#line 234 "src/resolver.tr"
    long long line_no = 1LL;
#line 235 "src/resolver.tr"
    long long i = 0LL;
#line 236 "src/resolver.tr"
    while ((i <= n)) {
#line 237 "src/resolver.tr"
        if (((i == n) || ({ TrStr _cmpa_t1374 = (_tr_str_slicev((source), i, (i + 1LL))); TrStr _cmpb_t1375 = (_tr_str_lit_len("\n", 1LL)); _Bool _cmpr_t1376 = _tr_str_eqv(_cmpa_t1374, _cmpb_t1375); _tr_str_release(_cmpa_t1374); _cmpr_t1376; }))) {
#line 238 "src/resolver.tr"
            TrStr l = _tr_str_stripv((_tr_str_slicev((source), start, i)));
#line 239 "src/resolver.tr"
            if (((_tr_str_starts_withv((l), (_tr_str_lit_len("import ", 7LL))) || _tr_str_starts_withv((l), (_tr_str_lit_len("from ", 5LL)))) && (_tr_str_index_ofv((l), (mod_path)) >= 0LL))) {
#line 239 "src/resolver.tr"
                long long _trret159 = line_no;
                _tr_str_release(l);
                return _trret159;
            }
#line 240 "src/resolver.tr"
            start = (i + 1LL);
#line 241 "src/resolver.tr"
            line_no = (line_no + 1LL);
            _tr_str_release(l);
        }
#line 242 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 243 "src/resolver.tr"
    return 0LL;
}

__attribute__((hot)) bool ModuleResolver__program_declares(ModuleResolver* self, TrStr name) {
#line 247 "src/resolver.tr"
    long long k = 0LL;
#line 248 "src/resolver.tr"
    while ((k < self->all_decls->len)) {
#line 249 "src/resolver.tr"
        __auto_type _t1377 = (*((Decl*)List_ptr_get(self->all_decls, k)));
        if (_t1377.tag == Decl_DFunction) {
            __auto_type f = _t1377.data.DFunction.func;
#line 251 "src/resolver.tr"
            if (_tr_str_eqv((f->name), (name))) {
#line 251 "src/resolver.tr"
                return true;
            }
        } else if (_t1377.tag == Decl_DClass) {
            __auto_type c = _t1377.data.DClass.cls;
#line 253 "src/resolver.tr"
            if (_tr_str_eqv((c->name), (name))) {
#line 253 "src/resolver.tr"
                return true;
            }
        } else if (_t1377.tag == Decl_DActor) {
            __auto_type c = _t1377.data.DActor.cls;
#line 255 "src/resolver.tr"
            if (_tr_str_eqv((c->name), (name))) {
#line 255 "src/resolver.tr"
                return true;
            }
        } else if (_t1377.tag == Decl_DEnum) {
            __auto_type e = _t1377.data.DEnum.enm;
#line 257 "src/resolver.tr"
            if (_tr_str_eqv((e->name), (name))) {
#line 257 "src/resolver.tr"
                return true;
            }
        } else if (_t1377.tag == Decl_DInterface) {
            __auto_type i = _t1377.data.DInterface.iface;
#line 259 "src/resolver.tr"
            if (_tr_str_eqv((i->name), (name))) {
#line 259 "src/resolver.tr"
                return true;
            }
        } else if (_t1377.tag == Decl_DTypeAlias) {
            __auto_type an = _t1377.data.DTypeAlias.name;
#line 261 "src/resolver.tr"
            if (_tr_str_eqv((an), (name))) {
#line 261 "src/resolver.tr"
                return true;
            }
        } else if (_t1377.tag == Decl_DDecoratorDef) {
            __auto_type f = _t1377.data.DDecoratorDef.func;
#line 263 "src/resolver.tr"
            if (_tr_str_eqv((f->name), (name))) {
#line 263 "src/resolver.tr"
                return true;
            }
        } else if (_t1377.tag == Decl_DExtern) {
            __auto_type fns = _t1377.data.DExtern.functions;
#line 265 "src/resolver.tr"
            long long ei = 0LL;
#line 266 "src/resolver.tr"
            while ((ei < fns->len)) {
#line 267 "src/resolver.tr"
                if (_tr_str_eqv((((FunctionDef*)List_ptr_get(fns, ei))->name), (name))) {
#line 267 "src/resolver.tr"
                    return true;
                }
#line 268 "src/resolver.tr"
                ei = (ei + 1LL);
            }
        } else if (_t1377.tag == Decl_DTopLevelStmt) {
            __auto_type gs = _t1377.data.DTopLevelStmt.stmt;
#line 270 "src/resolver.tr"
            __auto_type _t1378 = (*gs);
            if (_t1378.tag == Stmt_SLet) {
                __auto_type gn = _t1378.data.SLet.name;
#line 272 "src/resolver.tr"
                if (_tr_str_eqv((gn), (name))) {
#line 272 "src/resolver.tr"
                    return true;
                }
            } else if (1) {
                __auto_type _ = _t1378;
                /* pass */
            }
        } else if (1) {
            __auto_type _ = _t1377;
            /* pass */
        }
#line 275 "src/resolver.tr"
        k = (k + 1LL);
    }
#line 276 "src/resolver.tr"
    return false;
}

__attribute__((hot)) bool ModuleResolver__import_builtin_word(ModuleResolver* self, TrStr n) {
#line 280 "src/resolver.tr"
    if (((((((((((((((_tr_str_eqv((n), (_tr_str_lit_len("int", 3LL))) || _tr_str_eqv((n), (_tr_str_lit_len("float", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("bool", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("char", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("str", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("List", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Map", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Set", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Option", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Result", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Tuple", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Array", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Pointer", 7LL))))) {
#line 280 "src/resolver.tr"
        return true;
    }
#line 281 "src/resolver.tr"
    if (((((((((((((((((((_tr_str_eqv((n), (_tr_str_lit_len("Shared", 6LL))) || _tr_str_eqv((n), (_tr_str_lit_len("Weak", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Chan", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Channel", 7LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Atomic", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Mutex", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("RwLock", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Thread", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("ThreadPool", 10LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("ThreadLocal", 11LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("StringBuilder", 13LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("StringObj", 9LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Bytes", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("String", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Any", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Future", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Task", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("AsyncTask", 9LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("AsyncPool", 9LL))))) {
#line 281 "src/resolver.tr"
        return true;
    }
#line 282 "src/resolver.tr"
    return false;
}

__attribute__((hot)) long long ModuleResolver__import_visibility(ModuleResolver* self, TrStr mod, TrStr name) {
#line 287 "src/resolver.tr"
    TrStr mfile = _tr_str_lit_len("", 0LL);
#line 288 "src/resolver.tr"
    long long mi = 0LL;
#line 289 "src/resolver.tr"
    while ((mi < self->mod_dot_paths->len)) {
#line 290 "src/resolver.tr"
        if ((({ TrStr _cmpa_t1379 = (List_TrStr_get(self->mod_dot_paths, mi)); TrStr _cmpb_t1380 = (mod); _Bool _cmpr_t1381 = _tr_str_eqv(_cmpa_t1379, _cmpb_t1380); _tr_str_release(_cmpa_t1379); _cmpr_t1381; }) && (mi < self->mod_file_paths->len))) {
#line 290 "src/resolver.tr"
            TrStr _strtmp_t1382 = List_TrStr_get(self->mod_file_paths, mi);
            _tr_str_release(mfile);
            mfile = _strtmp_t1382;
        }
#line 291 "src/resolver.tr"
        mi = (mi + 1LL);
    }
#line 292 "src/resolver.tr"
    long long res = (0LL - 1LL);
#line 293 "src/resolver.tr"
    long long k = 0LL;
#line 294 "src/resolver.tr"
    while (((k < self->all_decls->len) && (k < self->all_decl_modules->len))) {
#line 295 "src/resolver.tr"
        if (({ TrStr _cmpa_t1383 = (List_TrStr_get(self->all_decl_modules, k)); TrStr _cmpb_t1384 = (mod); _Bool _cmpr_t1385 = _tr_str_eqv(_cmpa_t1383, _cmpb_t1384); _tr_str_release(_cmpa_t1383); _cmpr_t1385; })) {
#line 296 "src/resolver.tr"
            long long hit = (0LL - 1LL);
#line 297 "src/resolver.tr"
            __auto_type _t1386 = (*((Decl*)List_ptr_get(self->all_decls, k)));
            if (_t1386.tag == Decl_DFunction) {
                __auto_type f = _t1386.data.DFunction.func;
#line 299 "src/resolver.tr"
                if (_tr_str_eqv((f->name), (name))) {
#line 300 "src/resolver.tr"
                    hit = 0LL;
#line 301 "src/resolver.tr"
                    if (f->is_public) {
#line 301 "src/resolver.tr"
                        hit = 1LL;
                    }
                }
            } else if (_t1386.tag == Decl_DClass) {
                __auto_type c = _t1386.data.DClass.cls;
#line 303 "src/resolver.tr"
                if (_tr_str_eqv((c->name), (name))) {
#line 304 "src/resolver.tr"
                    hit = 0LL;
#line 305 "src/resolver.tr"
                    if (c->is_public) {
#line 305 "src/resolver.tr"
                        hit = 1LL;
                    }
                }
            } else if (_t1386.tag == Decl_DActor) {
                __auto_type c2 = _t1386.data.DActor.cls;
#line 307 "src/resolver.tr"
                if (_tr_str_eqv((c2->name), (name))) {
#line 308 "src/resolver.tr"
                    hit = 0LL;
#line 309 "src/resolver.tr"
                    if (c2->is_public) {
#line 309 "src/resolver.tr"
                        hit = 1LL;
                    }
                }
            } else if (_t1386.tag == Decl_DEnum) {
                __auto_type e = _t1386.data.DEnum.enm;
#line 311 "src/resolver.tr"
                if (_tr_str_eqv((e->name), (name))) {
#line 312 "src/resolver.tr"
                    hit = 0LL;
#line 313 "src/resolver.tr"
                    if (e->is_public) {
#line 313 "src/resolver.tr"
                        hit = 1LL;
                    }
                }
            } else if (_t1386.tag == Decl_DInterface) {
                __auto_type it = _t1386.data.DInterface.iface;
#line 315 "src/resolver.tr"
                if (_tr_str_eqv((it->name), (name))) {
#line 316 "src/resolver.tr"
                    hit = 0LL;
#line 317 "src/resolver.tr"
                    if (it->is_public) {
#line 317 "src/resolver.tr"
                        hit = 1LL;
                    }
                }
            } else if (_t1386.tag == Decl_DDecoratorDef) {
                __auto_type df = _t1386.data.DDecoratorDef.func;
#line 319 "src/resolver.tr"
                if (_tr_str_eqv((df->name), (name))) {
#line 320 "src/resolver.tr"
                    hit = 0LL;
#line 321 "src/resolver.tr"
                    if (df->is_public) {
#line 321 "src/resolver.tr"
                        hit = 1LL;
                    }
                }
            } else if (_t1386.tag == Decl_DTypeAlias) {
                __auto_type an = _t1386.data.DTypeAlias.name;
#line 323 "src/resolver.tr"
                if (_tr_str_eqv((an), (name))) {
#line 323 "src/resolver.tr"
                    hit = 1LL;
                }
            } else if (_t1386.tag == Decl_DExtern) {
                __auto_type efs = _t1386.data.DExtern.functions;
#line 325 "src/resolver.tr"
                long long ei = 0LL;
#line 326 "src/resolver.tr"
                while ((ei < efs->len)) {
#line 327 "src/resolver.tr"
                    if (_tr_str_eqv((((FunctionDef*)List_ptr_get(efs, ei))->name), (name))) {
#line 327 "src/resolver.tr"
                        hit = 1LL;
                    }
#line 328 "src/resolver.tr"
                    ei = (ei + 1LL);
                }
            } else if (_t1386.tag == Decl_DTopLevelStmt) {
                __auto_type gs = _t1386.data.DTopLevelStmt.stmt;
#line 330 "src/resolver.tr"
                __auto_type _t1387 = (*gs);
                if (_t1387.tag == Stmt_SLet) {
                    __auto_type gn = _t1387.data.SLet.name;
#line 332 "src/resolver.tr"
                    if (_tr_str_eqv((gn), (name))) {
#line 333 "src/resolver.tr"
                        hit = 0LL;
#line 334 "src/resolver.tr"
                        if ((_tr_str_eqv((mfile), (_tr_str_lit_len("", 0LL))) || ({ __auto_type _ord_t1389 = (self->pub_globals); TrStr _at_t1388 = (({ TrStr _tr_cl = (_tr_strx_concatv((mfile), (_tr_str_lit_len("|", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (gn)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ModuleResolver__has_str(self, _ord_t1389, _at_t1388)); _tr_str_release(_at_t1388); _wr; }))) {
#line 334 "src/resolver.tr"
                            hit = 1LL;
                        }
                    }
                } else if (1) {
                    __auto_type _ = _t1387;
                    /* pass */
                }
            } else if (1) {
                __auto_type _ = _t1386;
                /* pass */
            }
#line 337 "src/resolver.tr"
            if ((hit == 1LL)) {
#line 337 "src/resolver.tr"
                _tr_str_release(mfile);
                return 1LL;
            }
#line 338 "src/resolver.tr"
            if ((hit == 0LL)) {
#line 338 "src/resolver.tr"
                res = 0LL;
            }
        }
#line 339 "src/resolver.tr"
        k = (k + 1LL);
    }
#line 340 "src/resolver.tr"
    long long _trret160 = res;
    _tr_str_release(mfile);
    return _trret160;
}

__attribute__((hot)) bool ModuleResolver__has_str(ModuleResolver* self, List_TrStr* v, TrStr s) {
#line 343 "src/resolver.tr"
    long long i = 0LL;
#line 344 "src/resolver.tr"
    while ((i < v->len)) {
#line 345 "src/resolver.tr"
        if (({ TrStr _cmpa_t1390 = (List_TrStr_get(v, i)); TrStr _cmpb_t1391 = (s); _Bool _cmpr_t1392 = _tr_str_eqv(_cmpa_t1390, _cmpb_t1391); _tr_str_release(_cmpa_t1390); _cmpr_t1392; })) {
#line 345 "src/resolver.tr"
            return true;
        }
#line 346 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 347 "src/resolver.tr"
    return false;
}

__attribute__((hot)) void ModuleResolver_check_imported_symbols(ModuleResolver* self) {
#line 352 "src/resolver.tr"
    long long k = 0LL;
#line 353 "src/resolver.tr"
    while ((k < self->pending_syms->len)) {
#line 354 "src/resolver.tr"
        List_TrStr* parts = _tr_str_splitv((List_TrStr_get(self->pending_syms, k)), (_tr_str_lit_len("|", 1LL)));
#line 355 "src/resolver.tr"
        if ((parts->len == 4LL)) {
#line 356 "src/resolver.tr"
            TrStr nm = List_TrStr_get(parts, 3LL);
#line 357 "src/resolver.tr"
            if ((((!_tr_str_eqv((nm), (_tr_str_lit_len("*", 1LL)))) && (!_tr_str_eqv((nm), (_tr_str_lit_len("", 0LL))))) && ({ TrStr _at_t1393 = (List_TrStr_get(parts, 2LL)); __auto_type _wr = ((ModuleResolver__import_visibility(self, _at_t1393, nm) == 0LL)); _tr_str_release(_at_t1393); _wr; }))) {
#line 358 "src/resolver.tr"
                ({ __auto_type _ord_t1394 = (({ TrStr _tr_cl = (List_TrStr_get(parts, 0LL)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t1395 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t1394); TrStr _tr_cr = (List_TrStr_get(parts, 1LL)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [V-1] '", 9LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is private to module '", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t1396 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t1395); TrStr _tr_cr = (List_TrStr_get(parts, 2LL)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("': it is declared without `pub`, so it cannot be imported.\n      FIX: add `pub` to its declaration if it is part of '", 117LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t1397 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t1396); TrStr _tr_cr = (List_TrStr_get(parts, 2LL)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("''s API, or use one of the module's public names instead.", 57LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->import_errors, _ord_t1397); _tr_str_release(_ord_t1397); });
            }
#line 359 "src/resolver.tr"
            if (((((!_tr_str_eqv((nm), (_tr_str_lit_len("*", 1LL)))) && (!_tr_str_eqv((nm), (_tr_str_lit_len("", 0LL))))) && (!ModuleResolver__import_builtin_word(self, nm))) && (!ModuleResolver__program_declares(self, nm)))) {
#line 360 "src/resolver.tr"
                TrStr sub = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_str_replacev((List_TrStr_get(parts, 2LL)), (_tr_str_lit_len(".", 1LL)), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("/", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; });
#line 361 "src/resolver.tr"
                bool found_sub = false;
#line 362 "src/resolver.tr"
                long long si = 0LL;
#line 363 "src/resolver.tr"
                while ((si < self->search_paths->len)) {
#line 364 "src/resolver.tr"
                    if ((({ TrStr _at_t1398 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (List_TrStr_get(self->search_paths, si)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("/", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (sub)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".tr", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (file_exists(_at_t1398)); _tr_str_release(_at_t1398); _wr; }) || ({ TrStr _at_t1399 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (List_TrStr_get(self->search_paths, si)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("/", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (sub)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("/mod.tr", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (file_exists(_at_t1399)); _tr_str_release(_at_t1399); _wr; }))) {
#line 364 "src/resolver.tr"
                        found_sub = true;
                    }
#line 365 "src/resolver.tr"
                    si = (si + 1LL);
                }
#line 366 "src/resolver.tr"
                if ((!found_sub)) {
#line 367 "src/resolver.tr"
                    ({ __auto_type _ord_t1400 = (({ TrStr _tr_cl = (List_TrStr_get(parts, 0LL)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t1401 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t1400); TrStr _tr_cr = (List_TrStr_get(parts, 1LL)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [N-7] Module '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t1402 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t1401); TrStr _tr_cr = (List_TrStr_get(parts, 2LL)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' has no symbol '", 17LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'.\n      FIX: check the spelling of '", 37LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', or the module it is imported from.", 37LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->import_errors, _ord_t1402); _tr_str_release(_ord_t1402); });
                }
                _tr_str_release(sub);
            }
            _tr_str_release(nm);
        }
#line 368 "src/resolver.tr"
        k = (k + 1LL);
        List_TrStr_free(parts);
    }
}

__attribute__((hot)) void ModuleResolver_resolve_file(ModuleResolver* self, TrStr path, bool is_root) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 374 "src/resolver.tr"
    if (_tr_dict_contains(self->visited, _tr_strz(path))) {
#line 374 "src/resolver.tr"
        return;
    }
#line 375 "src/resolver.tr"
    _tr_dict_set(self->visited, _tr_strz(path), true);
#line 377 "src/resolver.tr"
    TrStr source = read_file(path);
#line 378 "src/resolver.tr"
    if (_tr_str_eqv((source), (_tr_str_lit_len("", 0LL)))) {
#line 380 "src/resolver.tr"
        char* p_ptr = ((char*)(_tr_strz(path)));
#line 381 "src/resolver.tr"
        long long slen = 0LL;
#line 382 "src/resolver.tr"
        while ((((long long)((*_TR_PTR_OFF(p_ptr, slen)))) != 0LL)) {
#line 383 "src/resolver.tr"
            slen = (slen + 1LL);
        }
#line 384 "src/resolver.tr"
        bool has_tr = false;
#line 385 "src/resolver.tr"
        if ((slen >= 3LL)) {
#line 386 "src/resolver.tr"
            if ((((long long)((*_TR_PTR_OFF(p_ptr, (slen - 3LL))))) == 46LL)) {
#line 387 "src/resolver.tr"
                if ((((long long)((*_TR_PTR_OFF(p_ptr, (slen - 2LL))))) == 116LL)) {
#line 388 "src/resolver.tr"
                    if ((((long long)((*_TR_PTR_OFF(p_ptr, (slen - 1LL))))) == 114LL)) {
#line 389 "src/resolver.tr"
                        has_tr = true;
                    }
                }
            }
        }
#line 390 "src/resolver.tr"
        if ((!has_tr)) {
#line 391 "src/resolver.tr"
            TrStr _strtmp_t1404 = ({ TrStr _at_t1403 = (_tr_strx_concatv((path), (_tr_str_lit_len(".tr", 3LL)))); __auto_type _wr = (read_file(_at_t1403)); _tr_str_release(_at_t1403); _wr; });
            _tr_str_release(source);
            source = _strtmp_t1404;
        }
#line 392 "src/resolver.tr"
        if (_tr_str_eqv((source), (_tr_str_lit_len("", 0LL)))) {
#line 392 "src/resolver.tr"
            _tr_str_release(source);
            return;
        }
    }
#line 395 "src/resolver.tr"
    char* nul_p = ((char*)(_tr_strz(source)));
#line 396 "src/resolver.tr"
    long long nul_n = _tr_str_lenv((source));
#line 397 "src/resolver.tr"
    long long nul_at = (-1LL);
#line 398 "src/resolver.tr"
    long long nul_i = 0LL;
#line 399 "src/resolver.tr"
    while ((nul_i < nul_n)) {
#line 400 "src/resolver.tr"
        if ((((long long)((*_TR_PTR_OFF(nul_p, nul_i)))) == 0LL)) {
#line 401 "src/resolver.tr"
            nul_at = nul_i;
#line 402 "src/resolver.tr"
            break;
        }
#line 403 "src/resolver.tr"
        nul_i = (nul_i + 1LL);
    }
#line 404 "src/resolver.tr"
    if (((((nul_at < 0LL) && (_tr_file_size(_tr_strz(path)) > (nul_n + 0LL))) && (_tr_file_size(_tr_strz(path)) > 0LL)) && (nul_n < _tr_file_size(_tr_strz(path))))) {
#line 405 "src/resolver.tr"
        nul_at = nul_n;
    }
#line 406 "src/resolver.tr"
    if ((nul_at >= 0LL)) {
#line 407 "src/resolver.tr"
        self->parse_errors = (self->parse_errors + 1LL);
#line 408 "src/resolver.tr"
        ({ ({ TrStr _ps = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("error: [LEX-1] ", 15LL)), (path))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" contains a NUL byte (offset ", 29LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(nul_at)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("); source files must be text.", 29LL))); _tr_str_release(_tr_cl); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); });
#line 409 "src/resolver.tr"
        ({ printf("%s", _tr_strz(_tr_str_lit_len("  = help: remove the stray NUL (0x00) byte - it would silently truncate the rest of the file.", 93LL))); printf("\n"); });
#line 410 "src/resolver.tr"
        _tr_str_release(source);
        return;
    }
#line 417 "src/resolver.tr"
    bool file_trusted = (ModuleResolver__path_is_lib(self, path) || ModuleResolver__trust_pragma_honoured(self, path, source));
#line 418 "src/resolver.tr"
    if ((is_root && self->audit_root)) {
#line 418 "src/resolver.tr"
        file_trusted = false;
    }
#line 420 "src/resolver.tr"
    ({ TrStr _aet_t1405 = (_tr_strx_concatv((_tr_str_lit_len("parsing ", 8LL)), (path))); _tr_set_ice_ctx(_aet_t1405.data); _tr_str_release(_aet_t1405); });
#line 421 "src/resolver.tr"
    Lexer* lexer = Lexer_init(source);
#line 422 "src/resolver.tr"
    List_Token* tokens = Lexer_tokenize(lexer);
#line 423 "src/resolver.tr"
    ModuleResolver__dedupe_private_fns(self, tokens, path, is_root, file_trusted);
#line 424 "src/resolver.tr"
    Parser* parser = Parser_init(tokens, lexer->token_lines);
#line 425 "src/resolver.tr"
    TrStr _sfo_t1406 = parser->current_file;
    parser->current_file = _tr_str_retain(path);
    _tr_str_release(_sfo_t1406);
#line 426 "src/resolver.tr"
    { void* _cfn_t1408 = (void*)(((List_i64*)_tr_coll_retain(lexer->token_cols))); void* _cfo_t1408 = (void*)(parser->cols); parser->cols = (List_i64*)_cfn_t1408; _tr_ar_coll(_cfo_t1408, ({ static const _TrDropDesc _tdd_t1407 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t1407; })); }
#line 427 "src/resolver.tr"
    TrStr _sfo_t1409 = parser->src_text;
    parser->src_text = _tr_str_retain(source);
    _tr_str_release(_sfo_t1409);
#line 428 "src/resolver.tr"
    Program* prog = Parser_parse_program(parser);
#line 429 "src/resolver.tr"
    self->parse_errors = (self->parse_errors + parser->error_count);
#line 430 "src/resolver.tr"
    long long pgi = 0LL;
#line 431 "src/resolver.tr"
    while ((pgi < parser->pub_globals->len)) {
#line 432 "src/resolver.tr"
        ({ TrStr _ord_t1410 = (({ TrStr _tr_cl = (_tr_strx_concatv((path), (_tr_str_lit_len("|", 1LL)))); TrStr _tr_cr = (List_TrStr_get(parser->pub_globals, pgi)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(self->pub_globals, _ord_t1410); _tr_str_release(_ord_t1410); });
#line 433 "src/resolver.tr"
        pgi = (pgi + 1LL);
    }
#line 436 "src/resolver.tr"
    long long i = 0LL;
#line 437 "src/resolver.tr"
    while ((i < Program_len(prog))) {
#line 438 "src/resolver.tr"
        Decl* decl_ptr = Program_get(prog, i);
#line 439 "src/resolver.tr"
        __auto_type _t1411 = (*decl_ptr);
        if (_t1411.tag == Decl_DImport) {
            __auto_type mod_path = _t1411.data.DImport.path;
__auto_type alias = _t1411.data.DImport.alias;
#line 441 "src/resolver.tr"
            ModuleResolver_resolve_module_path(self, mod_path);
#line 442 "src/resolver.tr"
            if ((!self->last_found)) {
#line 443 "src/resolver.tr"
                ({ TrStr _ord_t1412 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((path), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ModuleResolver__import_line(self, source, mod_path))))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [N-7] Module '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (mod_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' was not found.\n      FIX: check the module path (dots for directories), or add its directory to TAURARO_PATH.", 111LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->import_errors, _ord_t1412); _tr_str_release(_ord_t1412); });
            }
        } else if (_t1411.tag == Decl_DFromImport) {
            __auto_type mod_path = _t1411.data.DFromImport.path;
__auto_type items = _t1411.data.DFromImport.items;
#line 445 "src/resolver.tr"
            ModuleResolver_resolve_module_path(self, mod_path);
#line 446 "src/resolver.tr"
            if ((!self->last_found)) {
#line 447 "src/resolver.tr"
                ({ TrStr _ord_t1413 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((path), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ModuleResolver__import_line(self, source, mod_path))))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [N-7] Module '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (mod_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' was not found.\n      FIX: check the module path (dots for directories), or add its directory to TAURARO_PATH.", 111LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->import_errors, _ord_t1413); _tr_str_release(_ord_t1413); });
            } else {
#line 449 "src/resolver.tr"
                long long ii = 0LL;
#line 450 "src/resolver.tr"
                while ((ii < items->len)) {
#line 451 "src/resolver.tr"
                    ({ __auto_type _ord_t1414 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((path), (_tr_str_lit_len("|", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ModuleResolver__import_line(self, source, mod_path))))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("|", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (mod_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("|", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t1415 = (({ TrStr _tr_cl = (_ord_t1414); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (((ImportItem*)List_ptr_get(items, ii))->name)); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->pending_syms, _ord_t1415); _tr_str_release(_ord_t1415); });
#line 452 "src/resolver.tr"
                    ii = (ii + 1LL);
                }
            }
        } else if (1) {
            __auto_type _ = _t1411;
#line 462 "src/resolver.tr"
            if (file_trusted) {
#line 463 "src/resolver.tr"
                ModuleResolver__mark_decl_lib(self, decl_ptr);
            }
#line 464 "src/resolver.tr"
            List_ptr_append(self->all_decls, decl_ptr);
#line 465 "src/resolver.tr"
            ({ TrStr _apt_t1416 = _tr_str_retain(self->current_mod); List_TrStr_append(self->all_decl_modules, _apt_t1416); _tr_str_release(_apt_t1416); });
        }
#line 466 "src/resolver.tr"
        i = (i + 1LL);
    }
    _tr_str_release(source);
    _tr_obj_release(lexer, _trdrop_Lexer);
    _tr_obj_release(parser, _trdrop_Parser);
    _tr_obj_release(prog, _trdrop_Program);
}

__attribute__((hot)) void ModuleResolver__dedupe_private_fns(ModuleResolver* self, List_Token* tokens, TrStr path, bool is_root, bool trusted) {
#line 475 "src/resolver.tr"
    bool exempt = (((is_root || trusted) || ModuleResolver__contains(self, path, _tr_str_lit_len("core/", 5LL))) || ModuleResolver__contains(self, path, _tr_str_lit_len("core\\", 5LL)));
#line 476 "src/resolver.tr"
    TrMap* renames = _tr_dict_new(8LL);
#line 477 "src/resolver.tr"
    long long depth = 0LL;
#line 478 "src/resolver.tr"
    long long i = 0LL;
#line 479 "src/resolver.tr"
    while ((i < tokens->len)) {
#line 480 "src/resolver.tr"
        long long nxt = 0LL;
#line 481 "src/resolver.tr"
        __auto_type _t1417 = List_Token_get(tokens, i);
        if (_t1417.tag == Token_Indent) {
            depth = (depth + 1LL);
        } else if (_t1417.tag == Token_Dedent) {
            depth = (depth - 1LL);
        } else if (_t1417.tag == Token_KwDef) {
#line 485 "src/resolver.tr"
            if (((depth == 0LL) && ((i + 1LL) < tokens->len))) {
#line 486 "src/resolver.tr"
                bool is_pub = false;
#line 487 "src/resolver.tr"
                if ((i > 0LL)) {
#line 488 "src/resolver.tr"
                    __auto_type _t1418 = List_Token_get(tokens, (i - 1LL));
                    if (_t1418.tag == Token_KwPub) {
                        is_pub = true;
                    } else if (1) {
                        __auto_type _ = _t1418;
                        /* pass */
                    }
                }
#line 491 "src/resolver.tr"
                if ((!is_pub)) {
#line 492 "src/resolver.tr"
                    __auto_type _t1419 = List_Token_get(tokens, (i + 1LL));
                    if (_t1419.tag == Token_Ident) {
                        __auto_type nm = _t1419.data.Ident.name;
#line 494 "src/resolver.tr"
                        if (((!_tr_str_eqv((nm), (_tr_str_lit_len("main", 4LL)))) && (!_tr_str_starts_withv((nm), (_tr_str_lit_len("_tr", 3LL)))))) {
#line 495 "src/resolver.tr"
                            if (_tr_dict_contains(self->fn_owner, _tr_strz(nm))) {
#line 496 "src/resolver.tr"
                                if ((({ TrStr _cmpa_t1420 = (_tr_str_retain(_tr_str_unbox(_tr_dict_get(self->fn_owner, _tr_strz(nm))))); TrStr _cmpb_t1421 = (path); _Bool _cmpr_t1422 = !_tr_str_eqv(_cmpa_t1420, _cmpb_t1421); _tr_str_release(_cmpa_t1420); _cmpr_t1422; }) && (!exempt))) {
#line 497 "src/resolver.tr"
                                    ({ TrStr _dvt_t1423 = (({ TrStr _tr_cl = (_tr_strx_concatv((nm), (_tr_str_lit_len("__", 2LL)))); TrStr _tr_cr = (ModuleResolver__path_tag(self, path)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _tr_dict_set_str(renames, _tr_strz(nm), _tr_str_box(_tr_str_retain(_dvt_t1423))); _tr_str_release(_dvt_t1423); });
                                }
                            } else {
#line 499 "src/resolver.tr"
                                _tr_dict_set_str(self->fn_owner, _tr_strz(nm), _tr_str_box(_tr_str_retain(path)));
                            }
                        }
                    } else if (1) {
                        __auto_type _ = _t1419;
                        /* pass */
                    }
                }
            }
        } else if (1) {
            __auto_type _ = _t1417;
            /* pass */
        }
#line 502 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 503 "src/resolver.tr"
    if ((((long long)renames->len) == 0LL)) {
#line 503 "src/resolver.tr"
        Dict_free_strval(renames);
        return;
    }
#line 504 "src/resolver.tr"
    depth = 0LL;
#line 505 "src/resolver.tr"
    i = 0LL;
#line 506 "src/resolver.tr"
    while ((i < tokens->len)) {
#line 507 "src/resolver.tr"
        Token tk = List_Token_get(tokens, i);
#line 508 "src/resolver.tr"
        __auto_type _t1424 = tk;
        if (_t1424.tag == Token_Indent) {
            depth = (depth + 1LL);
        } else if (_t1424.tag == Token_Dedent) {
            depth = (depth - 1LL);
        } else if (_t1424.tag == Token_Ident) {
            __auto_type nm = _t1424.data.Ident.name;
#line 512 "src/resolver.tr"
            if (_tr_dict_contains(renames, _tr_strz(nm))) {
#line 513 "src/resolver.tr"
                bool prev_dot = false;
#line 514 "src/resolver.tr"
                bool prev_def = false;
#line 515 "src/resolver.tr"
                bool prev_open = false;
#line 516 "src/resolver.tr"
                if ((i > 0LL)) {
#line 517 "src/resolver.tr"
                    __auto_type _t1425 = List_Token_get(tokens, (i - 1LL));
                    if (_t1425.tag == Token_Dot) {
                        prev_dot = true;
                    } else if (_t1425.tag == Token_KwDef) {
                        prev_def = true;
                    } else if (_t1425.tag == Token_LParen) {
                        prev_open = true;
                    } else if (_t1425.tag == Token_Comma) {
                        prev_open = true;
                    } else if (1) {
                        __auto_type _ = _t1425;
                        /* pass */
                    }
                }
#line 523 "src/resolver.tr"
                bool next_call = false;
#line 524 "src/resolver.tr"
                bool next_arg_end = false;
#line 525 "src/resolver.tr"
                if (((i + 1LL) < tokens->len)) {
#line 526 "src/resolver.tr"
                    __auto_type _t1426 = List_Token_get(tokens, (i + 1LL));
                    if (_t1426.tag == Token_LParen) {
                        next_call = true;
                    } else if (_t1426.tag == Token_Comma) {
                        next_arg_end = true;
                    } else if (_t1426.tag == Token_RParen) {
                        next_arg_end = true;
                    } else if (1) {
                        __auto_type _ = _t1426;
                        /* pass */
                    }
                }
#line 531 "src/resolver.tr"
                bool hit = false;
#line 532 "src/resolver.tr"
                if ((!prev_dot)) {
#line 533 "src/resolver.tr"
                    if (prev_def) {
#line 534 "src/resolver.tr"
                        hit = ((depth == 0LL) && next_call);
                    } else if (next_call) {
#line 536 "src/resolver.tr"
                        hit = true;
                    } else if ((prev_open && next_arg_end)) {
#line 538 "src/resolver.tr"
                        hit = true;
                    }
                }
#line 539 "src/resolver.tr"
                if (hit) {
#line 539 "src/resolver.tr"
                    tokens->data[(_tr_bounds_check(i, tokens->len), i)] = ({ TrStr _at_t1427 = (_tr_str_retain(_tr_str_unbox(_tr_dict_get(renames, _tr_strz(nm))))); __auto_type _wr = (Token_ctor_Ident(_at_t1427)); _tr_str_release(_at_t1427); _wr; });
                }
            }
        } else if (1) {
            __auto_type _ = _t1424;
            /* pass */
        }
#line 541 "src/resolver.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) TrStr ModuleResolver__path_tag(ModuleResolver* self, TrStr path) {
#line 545 "src/resolver.tr"
    StringBuilder* sb = StringBuilder_init((_tr_str_lenv((path)) + 1LL));
#line 546 "src/resolver.tr"
    long long i = 0LL;
#line 547 "src/resolver.tr"
    while ((i < _tr_str_lenv((path)))) {
#line 548 "src/resolver.tr"
        long long c = _tr_str_char_at_codev((path), i);
#line 549 "src/resolver.tr"
        if (((((c >= 48LL) && (c <= 57LL)) || ((c >= 65LL) && (c <= 90LL))) || ((c >= 97LL) && (c <= 122LL)))) {
#line 550 "src/resolver.tr"
            StringBuilder_append_char(sb, c);
        } else {
#line 552 "src/resolver.tr"
            StringBuilder_append_char(sb, 95LL);
        }
#line 553 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 554 "src/resolver.tr"
    TrStr out = StringBuilder_to_owned(sb);
#line 555 "src/resolver.tr"
    StringBuilder__tr_fn_free(sb);
#line 556 "src/resolver.tr"
    TrStr _trret161 = _tr_str_retain(out);
    _tr_str_release(out);
    return _trret161;
}

__attribute__((hot)) bool ModuleResolver__path_is_lib(ModuleResolver* self, TrStr path) {
#line 564 "src/resolver.tr"
    return ModuleResolver__under_tauraro_dir(self, path, _tr_str_lit_len("std", 3LL));
}

__attribute__((hot)) bool ModuleResolver__under_tauraro_dir(ModuleResolver* self, TrStr path, TrStr seg) {
#line 568 "src/resolver.tr"
    long long n = _tr_str_lenv((path));
#line 569 "src/resolver.tr"
    long long start = 0LL;
#line 570 "src/resolver.tr"
    long long i = 0LL;
#line 571 "src/resolver.tr"
    while ((i < n)) {
#line 572 "src/resolver.tr"
        long long c = _tr_str_char_at_codev((path), i);
#line 573 "src/resolver.tr"
        if (((c == 47LL) || (c == 92LL))) {
#line 574 "src/resolver.tr"
            if (((i > start) && ({ TrStr _cmpa_t1428 = (_tr_str_slicev((path), start, i)); TrStr _cmpb_t1429 = (seg); _Bool _cmpr_t1430 = _tr_str_eqv(_cmpa_t1428, _cmpb_t1429); _tr_str_release(_cmpa_t1428); _cmpr_t1430; }))) {
#line 575 "src/resolver.tr"
                TrStr parent = _tr_str_lit_len(".", 1LL);
#line 576 "src/resolver.tr"
                if ((start > 0LL)) {
#line 576 "src/resolver.tr"
                    TrStr _strtmp_t1431 = _tr_str_slicev((path), 0LL, (start - 1LL));
                    _tr_str_release(parent);
                    parent = _strtmp_t1431;
                }
#line 577 "src/resolver.tr"
                if (ModuleResolver__is_tauraro_root(self, parent)) {
#line 577 "src/resolver.tr"
                    _tr_str_release(parent);
                    return true;
                }
                _tr_str_release(parent);
            }
#line 578 "src/resolver.tr"
            start = (i + 1LL);
        }
#line 579 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 580 "src/resolver.tr"
    return false;
}

__attribute__((hot)) bool ModuleResolver__is_tauraro_root(ModuleResolver* self, TrStr dir) {
#line 583 "src/resolver.tr"
    if (_tr_dict_contains(self->root_cache, _tr_strz(dir))) {
#line 583 "src/resolver.tr"
        return ((bool)(uintptr_t)_tr_dict_get(self->root_cache, _tr_strz(dir)));
    }
#line 584 "src/resolver.tr"
    bool ok = ({ TrStr _at_t1432 = (_tr_strx_concatv((dir), (_tr_str_lit_len("/runtime/tauraro_rt.h", 21LL)))); __auto_type _wr = (file_exists(_at_t1432)); _tr_str_release(_at_t1432); _wr; });
#line 585 "src/resolver.tr"
    _tr_dict_set(self->root_cache, _tr_strz(dir), ok);
#line 586 "src/resolver.tr"
    return ok;
}

__attribute__((hot)) bool ModuleResolver__trust_pragma_honoured(ModuleResolver* self, TrStr path, TrStr source) {
#line 593 "src/resolver.tr"
    if ((!ModuleResolver__source_is_trusted(self, source))) {
#line 593 "src/resolver.tr"
        return false;
    }
#line 594 "src/resolver.tr"
    if (((ModuleResolver__path_is_lib(self, path) || ModuleResolver__under_tauraro_dir(self, path, _tr_str_lit_len("src", 3LL))) || ModuleResolver__under_tauraro_dir(self, path, _tr_str_lit_len("tools", 5LL)))) {
#line 594 "src/resolver.tr"
        return true;
    }
#line 595 "src/resolver.tr"
    TrStr base = ModuleResolver_base_of_path(self, path);
#line 596 "src/resolver.tr"
    if (_tr_str_ends_withv((base), (_tr_str_lit_len(".tr", 3LL)))) {
#line 596 "src/resolver.tr"
        TrStr _strtmp_t1433 = _tr_str_slicev((base), 0LL, (_tr_str_lenv((base)) - 3LL));
        _tr_str_release(base);
        base = _strtmp_t1433;
    }
#line 597 "src/resolver.tr"
    TrStr noext = _tr_str_retain(path);
#line 598 "src/resolver.tr"
    if (_tr_str_ends_withv((noext), (_tr_str_lit_len(".tr", 3LL)))) {
#line 598 "src/resolver.tr"
        TrStr _strtmp_t1434 = _tr_str_slicev((noext), 0LL, (_tr_str_lenv((noext)) - 3LL));
        _tr_str_release(noext);
        noext = _strtmp_t1434;
    }
#line 599 "src/resolver.tr"
    long long ai = 0LL;
#line 600 "src/resolver.tr"
    while ((ai < self->allow_trusted->len)) {
#line 601 "src/resolver.tr"
        TrStr want = List_TrStr_get(self->allow_trusted, ai);
#line 602 "src/resolver.tr"
        if ((((_tr_str_eqv((want), (path)) || _tr_str_eqv((want), (noext))) || ((!_tr_str_eqv((self->current_mod), (_tr_str_lit_len("", 0LL)))) && _tr_str_eqv((want), (self->current_mod)))) || (_tr_str_eqv((self->current_mod), (_tr_str_lit_len("", 0LL))) && _tr_str_eqv((want), (base))))) {
#line 603 "src/resolver.tr"
            List_bool_set(self->allow_used, ai, true);
#line 604 "src/resolver.tr"
            ({ TrStr _at_t1435 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("module '", 8LL)), (want))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' (", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(") is trusted by --allow-trusted: its raw-pointer code is exempt from [P-2] and from the --strict checks.", 104LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->trust_notes, _at_t1435); _tr_str_release(_at_t1435); });
#line 605 "src/resolver.tr"
            _tr_str_release(base);
            _tr_str_release(noext);
            _tr_str_release(want);
            return true;
        }
#line 606 "src/resolver.tr"
        ai = (ai + 1LL);
        _tr_str_release(want);
    }
#line 607 "src/resolver.tr"
    long long tl = ModuleResolver__line_of(self, source, _tr_str_lit_len("@trusted", 8LL));
#line 608 "src/resolver.tr"
    ({ __auto_type _ord_t1436 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((path), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(tl)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(": [U-2] the `# @trusted` pragma of this module is ignored: only the standard library and the compiler's own modules may declare themselves trusted, so its raw-pointer code is still checked ([P-2], and the --strict checks).\n      FIX: put raw-pointer operations in `unsafe:` blocks, or vouch for the module explicitly with `--allow-trusted=", 339LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t1437 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t1436); TrStr _tr_cr = (ModuleResolver__mod_label(self, path)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("`.", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->trust_warnings, _ord_t1437); _tr_str_release(_ord_t1437); });
#line 609 "src/resolver.tr"
    _tr_str_release(base);
    _tr_str_release(noext);
    return false;
}

__attribute__((hot)) TrStr ModuleResolver__mod_label(ModuleResolver* self, TrStr path) {
#line 612 "src/resolver.tr"
    if ((!_tr_str_eqv((self->current_mod), (_tr_str_lit_len("", 0LL))))) {
#line 612 "src/resolver.tr"
        return _tr_str_retain(self->current_mod);
    }
#line 613 "src/resolver.tr"
    TrStr base = ModuleResolver_base_of_path(self, path);
#line 614 "src/resolver.tr"
    if (_tr_str_ends_withv((base), (_tr_str_lit_len(".tr", 3LL)))) {
#line 614 "src/resolver.tr"
        TrStr _strtmp_t1438 = _tr_str_slicev((base), 0LL, (_tr_str_lenv((base)) - 3LL));
        _tr_str_release(base);
        base = _strtmp_t1438;
    }
#line 615 "src/resolver.tr"
    TrStr _trret162 = _tr_str_retain(base);
    _tr_str_release(base);
    return _trret162;
}

__attribute__((hot)) long long ModuleResolver__line_of(ModuleResolver* self, TrStr source, TrStr needle) {
#line 619 "src/resolver.tr"
    long long at = _tr_str_index_ofv((source), (needle));
#line 620 "src/resolver.tr"
    if ((at < 0LL)) {
#line 620 "src/resolver.tr"
        return 1LL;
    }
#line 621 "src/resolver.tr"
    long long ln = 1LL;
#line 622 "src/resolver.tr"
    long long i = 0LL;
#line 623 "src/resolver.tr"
    while ((i < at)) {
#line 624 "src/resolver.tr"
        if ((_tr_str_char_at_codev((source), i) == 10LL)) {
#line 624 "src/resolver.tr"
            ln = (ln + 1LL);
        }
#line 625 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 626 "src/resolver.tr"
    return ln;
}

__attribute__((hot)) bool ModuleResolver__source_is_trusted(ModuleResolver* self, TrStr source) {
#line 630 "src/resolver.tr"
    long long n = _tr_str_lenv((source));
#line 631 "src/resolver.tr"
    long long lim = 400LL;
#line 632 "src/resolver.tr"
    if ((n < lim)) {
#line 632 "src/resolver.tr"
        lim = n;
    }
#line 633 "src/resolver.tr"
    if ((lim <= 0LL)) {
#line 633 "src/resolver.tr"
        return false;
    }
#line 634 "src/resolver.tr"
    return ({ TrStr _at_t1439 = (_tr_str_slicev((source), 0LL, lim)); __auto_type _wr = (ModuleResolver__contains(self, _at_t1439, _tr_str_lit_len("@trusted", 8LL))); _tr_str_release(_at_t1439); _wr; });
}

__attribute__((hot)) bool ModuleResolver__contains(ModuleResolver* self, TrStr hay, TrStr needle) {
#line 637 "src/resolver.tr"
    long long hl = _tr_str_lenv((hay));
#line 638 "src/resolver.tr"
    long long nl = _tr_str_lenv((needle));
#line 639 "src/resolver.tr"
    if (((nl == 0LL) || (nl > hl))) {
#line 639 "src/resolver.tr"
        return false;
    }
#line 640 "src/resolver.tr"
    long long i = 0LL;
#line 641 "src/resolver.tr"
    while (((i + nl) <= hl)) {
#line 642 "src/resolver.tr"
        if (({ TrStr _cmpa_t1440 = (_tr_str_slicev((hay), i, (i + nl))); TrStr _cmpb_t1441 = (needle); _Bool _cmpr_t1442 = _tr_str_eqv(_cmpa_t1440, _cmpb_t1441); _tr_str_release(_cmpa_t1440); _cmpr_t1442; })) {
#line 642 "src/resolver.tr"
            return true;
        }
#line 643 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 644 "src/resolver.tr"
    return false;
}

__attribute__((hot)) void ModuleResolver__mark_decl_lib(ModuleResolver* self, Decl* dp) {
#line 648 "src/resolver.tr"
    if ((((unsigned long long)(dp)) == ((unsigned long long)(0LL)))) {
#line 648 "src/resolver.tr"
        return;
    }
#line 649 "src/resolver.tr"
    __auto_type _t1443 = (*dp);
    if (_t1443.tag == Decl_DFunction) {
        __auto_type f = _t1443.data.DFunction.func;
        f->is_lib = true;
    } else if (_t1443.tag == Decl_DClass) {
        __auto_type c = _t1443.data.DClass.cls;
        ModuleResolver__mark_methods_lib(self, c);
    } else if (_t1443.tag == Decl_DActor) {
        __auto_type c = _t1443.data.DActor.cls;
        ModuleResolver__mark_methods_lib(self, c);
    } else if (_t1443.tag == Decl_DExtend) {
        __auto_type ms = _t1443.data.DExtend.methods;
#line 654 "src/resolver.tr"
        long long i = 0LL;
#line 655 "src/resolver.tr"
        while ((i < ms->len)) {
#line 656 "src/resolver.tr"
            ((FunctionDef*)List_ptr_get(ms, i))->is_lib = true;
#line 657 "src/resolver.tr"
            i = (i + 1LL);
        }
    } else if (1) {
        __auto_type _ = _t1443;
        /* pass */
    }
}

__attribute__((hot)) void ModuleResolver__mark_methods_lib(ModuleResolver* self, ClassDef* c) {
#line 661 "src/resolver.tr"
    long long i = 0LL;
#line 662 "src/resolver.tr"
    while ((i < c->methods->len)) {
#line 663 "src/resolver.tr"
        ((FunctionDef*)List_ptr_get(c->methods, i))->is_lib = true;
#line 664 "src/resolver.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void ModuleResolver_resolve_recursive(ModuleResolver* self, TrStr path) {
#line 668 "src/resolver.tr"
    ModuleResolver_resolve_file(self, path, false);
}

__attribute__((hot)) void ModuleResolver_resolve_module_path(ModuleResolver* self, TrStr mod_path) {
#line 678 "src/resolver.tr"
    long long n = 0LL;
#line 679 "src/resolver.tr"
    char* p = ((char*)(_tr_strz(mod_path)));
#line 680 "src/resolver.tr"
    while ((((long long)((*_TR_PTR_OFF(p, n)))) != 0LL)) {
#line 680 "src/resolver.tr"
        n = (n + 1LL);
    }
#line 681 "src/resolver.tr"
    TrStr dir_path = _tr_str_slicev((mod_path), 0LL, n);
#line 682 "src/resolver.tr"
    char* bp = ((char*)(_tr_strz(dir_path)));
#line 683 "src/resolver.tr"
    long long j = 0LL;
#line 684 "src/resolver.tr"
    while ((j < n)) {
#line 685 "src/resolver.tr"
        if ((((long long)((*_TR_PTR_OFF(bp, j)))) == 46LL)) {
#line 686 "src/resolver.tr"
            { /* unsafe block */
#line 686 "src/resolver.tr"
                (*_TR_PTR_OFF(bp, j) = ((char)(47LL)));
            }
        }
#line 687 "src/resolver.tr"
        j = (j + 1LL);
    }
#line 690 "src/resolver.tr"
    TrStr saved_mod = _tr_str_retain(self->current_mod);
#line 691 "src/resolver.tr"
    TrStr _sfo_t1444 = self->current_mod;
    self->current_mod = _tr_str_retain(mod_path);
    _tr_str_release(_sfo_t1444);
#line 694 "src/resolver.tr"
    long long sidx = 0LL;
#line 695 "src/resolver.tr"
    while ((sidx < self->search_paths->len)) {
#line 696 "src/resolver.tr"
        TrStr base = List_TrStr_get(self->search_paths, sidx);
#line 699 "src/resolver.tr"
        TrStr pkg_path = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((base), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (dir_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("/mod.tr", 7LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 700 "src/resolver.tr"
        if (file_exists(pkg_path)) {
#line 707 "src/resolver.tr"
            ({ TrStr _at_t1445 = (({ TrStr _tr_cl = (_tr_strx_concatv((base), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (dir_path)); _tr_str_release(_tr_cl); _tr_cres; })); ModuleResolver_add_search_path(self, _at_t1445); _tr_str_release(_at_t1445); });
#line 708 "src/resolver.tr"
            ({ TrStr _at_t1446 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((base), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (dir_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("/src", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); ModuleResolver_add_search_path(self, _at_t1446); _tr_str_release(_at_t1446); });
#line 709 "src/resolver.tr"
            bool already = _tr_dict_contains(self->visited, _tr_strz(pkg_path));
#line 710 "src/resolver.tr"
            ModuleResolver_resolve_file(self, pkg_path, false);
#line 711 "src/resolver.tr"
            if ((!already)) {
#line 712 "src/resolver.tr"
                List_TrStr_append(self->mod_dot_paths, mod_path);
#line 713 "src/resolver.tr"
                List_TrStr_append(self->mod_file_paths, pkg_path);
            }
#line 714 "src/resolver.tr"
            TrStr _sfo_t1447 = self->current_mod;
            self->current_mod = _tr_str_retain(saved_mod);
            _tr_str_release(_sfo_t1447);
#line 715 "src/resolver.tr"
            self->last_found = true;
#line 716 "src/resolver.tr"
            _tr_str_release(dir_path);
            _tr_str_release(saved_mod);
            _tr_str_release(base);
            _tr_str_release(pkg_path);
            return;
        }
#line 719 "src/resolver.tr"
        TrStr flat_path = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((base), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (dir_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".tr", 3LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 720 "src/resolver.tr"
        if (file_exists(flat_path)) {
#line 721 "src/resolver.tr"
            bool already = _tr_dict_contains(self->visited, _tr_strz(flat_path));
#line 722 "src/resolver.tr"
            ModuleResolver_resolve_file(self, flat_path, false);
#line 723 "src/resolver.tr"
            if ((!already)) {
#line 724 "src/resolver.tr"
                List_TrStr_append(self->mod_dot_paths, mod_path);
#line 725 "src/resolver.tr"
                List_TrStr_append(self->mod_file_paths, flat_path);
            }
#line 726 "src/resolver.tr"
            TrStr _sfo_t1448 = self->current_mod;
            self->current_mod = _tr_str_retain(saved_mod);
            _tr_str_release(_sfo_t1448);
#line 727 "src/resolver.tr"
            self->last_found = true;
#line 728 "src/resolver.tr"
            _tr_str_release(dir_path);
            _tr_str_release(saved_mod);
            _tr_str_release(base);
            _tr_str_release(pkg_path);
            _tr_str_release(flat_path);
            return;
        }
#line 736 "src/resolver.tr"
        TrStr pkg_src_path = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((base), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (dir_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("/src/", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (ModuleResolver_base_of_path(self, dir_path)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".tr", 3LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 737 "src/resolver.tr"
        if (file_exists(pkg_src_path)) {
#line 743 "src/resolver.tr"
            ({ TrStr _at_t1449 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((base), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (dir_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("/src", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); ModuleResolver_add_search_path(self, _at_t1449); _tr_str_release(_at_t1449); });
#line 744 "src/resolver.tr"
            bool already3 = _tr_dict_contains(self->visited, _tr_strz(pkg_src_path));
#line 745 "src/resolver.tr"
            ModuleResolver_resolve_file(self, pkg_src_path, false);
#line 746 "src/resolver.tr"
            if ((!already3)) {
#line 747 "src/resolver.tr"
                List_TrStr_append(self->mod_dot_paths, mod_path);
#line 748 "src/resolver.tr"
                List_TrStr_append(self->mod_file_paths, pkg_src_path);
            }
#line 749 "src/resolver.tr"
            TrStr _sfo_t1450 = self->current_mod;
            self->current_mod = _tr_str_retain(saved_mod);
            _tr_str_release(_sfo_t1450);
#line 750 "src/resolver.tr"
            self->last_found = true;
#line 751 "src/resolver.tr"
            _tr_str_release(dir_path);
            _tr_str_release(saved_mod);
            _tr_str_release(base);
            _tr_str_release(pkg_path);
            _tr_str_release(flat_path);
            _tr_str_release(pkg_src_path);
            return;
        }
#line 753 "src/resolver.tr"
        sidx = (sidx + 1LL);
        _tr_str_release(base);
        _tr_str_release(pkg_path);
        _tr_str_release(flat_path);
        _tr_str_release(pkg_src_path);
    }
#line 755 "src/resolver.tr"
    TrStr _sfo_t1451 = self->current_mod;
    self->current_mod = _tr_str_retain(saved_mod);
    _tr_str_release(_sfo_t1451);
#line 756 "src/resolver.tr"
    self->last_found = false;
    _tr_str_release(dir_path);
    _tr_str_release(saved_mod);
}

__attribute__((hot)) bool decl_is_pub(Decl d) {
#line 38 "src/resolver.tr"
    __auto_type _t1452 = d;
    if (_t1452.tag == Decl_DFunction) {
        __auto_type f = _t1452.data.DFunction.func;
#line 40 "src/resolver.tr"
        bool _trret153 = f->is_public;
        return _trret153;
    } else if (_t1452.tag == Decl_DClass) {
        __auto_type c = _t1452.data.DClass.cls;
#line 42 "src/resolver.tr"
        bool _trret154 = c->is_public;
        return _trret154;
    } else if (_t1452.tag == Decl_DEnum) {
        __auto_type e = _t1452.data.DEnum.enm;
#line 44 "src/resolver.tr"
        bool _trret155 = e->is_public;
        return _trret155;
    } else if (_t1452.tag == Decl_DInterface) {
        __auto_type i = _t1452.data.DInterface.iface;
#line 46 "src/resolver.tr"
        bool _trret156 = i->is_public;
        return _trret156;
    } else if (_t1452.tag == Decl_DActor) {
        __auto_type c = _t1452.data.DActor.cls;
#line 48 "src/resolver.tr"
        bool _trret157 = c->is_public;
        return _trret157;
    } else if (_t1452.tag == Decl_DExtern) {
        __auto_type abi = _t1452.data.DExtern.abi;
__auto_type funcs = _t1452.data.DExtern.functions;
#line 50 "src/resolver.tr"
        return true;
    } else if (_t1452.tag == Decl_DExtend) {
        __auto_type target = _t1452.data.DExtend.target;
__auto_type methods = _t1452.data.DExtend.methods;
#line 52 "src/resolver.tr"
        return true;
    } else if (_t1452.tag == Decl_DDecoratorDef) {
        __auto_type f = _t1452.data.DDecoratorDef.func;
#line 54 "src/resolver.tr"
        bool _trret158 = f->is_public;
        return _trret158;
    } else if (1) {
        __auto_type _ = _t1452;
#line 56 "src/resolver.tr"
        return false;
    }
}

