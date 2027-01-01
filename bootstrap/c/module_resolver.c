#include "tauraro_types.h"


__attribute__((malloc,returns_nonnull,hot)) ModuleResolver* ModuleResolver_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 95 "src/resolver.tr"
    ModuleResolver* r = ((ModuleResolver*)_tr_obj_alloc(sizeof(ModuleResolver)));
#line 96 "src/resolver.tr"
    { void* _cfn_t1942 = (void*)(_tr_dict_new(128LL)); void* _cfo_t1942 = (void*)(r->visited); r->visited = (TrMap*)_cfn_t1942; _tr_ar_coll(_cfo_t1942, ({ static const _TrDropDesc _tdd_t1941 = {_TR_DK_DICT, 0, 0}; &_tdd_t1941; })); }
#line 97 "src/resolver.tr"
    { void* _cfn_t1944 = (void*)((void*)List_ptr_new()); void* _cfo_t1944 = (void*)(r->all_decls); r->all_decls = (List_ptr*)_cfn_t1944; _tr_ar_coll(_cfo_t1944, ({ static const _TrDropDesc _tdd_t1943 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1943; })); }
#line 98 "src/resolver.tr"
    { void* _cfn_t1946 = (void*)((void*)List_TrStr_new()); void* _cfo_t1946 = (void*)(r->search_paths); r->search_paths = (List_TrStr*)_cfn_t1946; _tr_ar_coll(_cfo_t1946, ({ static const _TrDropDesc _tdd_t1945 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1945; })); }
#line 99 "src/resolver.tr"
    { void* _cfn_t1948 = (void*)((void*)List_TrStr_new()); void* _cfo_t1948 = (void*)(r->mod_dot_paths); r->mod_dot_paths = (List_TrStr*)_cfn_t1948; _tr_ar_coll(_cfo_t1948, ({ static const _TrDropDesc _tdd_t1947 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1947; })); }
#line 100 "src/resolver.tr"
    { void* _cfn_t1950 = (void*)((void*)List_TrStr_new()); void* _cfo_t1950 = (void*)(r->mod_file_paths); r->mod_file_paths = (List_TrStr*)_cfn_t1950; _tr_ar_coll(_cfo_t1950, ({ static const _TrDropDesc _tdd_t1949 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1949; })); }
#line 101 "src/resolver.tr"
    { void* _cfn_t1952 = (void*)((void*)List_TrStr_new()); void* _cfo_t1952 = (void*)(r->all_decl_modules); r->all_decl_modules = (List_TrStr*)_cfn_t1952; _tr_ar_coll(_cfo_t1952, ({ static const _TrDropDesc _tdd_t1951 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1951; })); }
#line 102 "src/resolver.tr"
    TrStr _sfo_t1953 = r->current_mod;
    r->current_mod = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t1953);
#line 103 "src/resolver.tr"
    r->parse_errors = 0LL;
#line 104 "src/resolver.tr"
    { void* _cfn_t1956 = (void*)(_tr_dict_new(256LL)); void* _cfo_t1956 = (void*)(r->fn_owner); r->fn_owner = (TrMap*)_cfn_t1956; _tr_ar_coll(_cfo_t1956, ({ static const _TrDropDesc _tdd_t1954 = {_TR_DK_STRBOX, 0, 0}; static const _TrDropDesc _tdd_t1955 = {_TR_DK_DICT, &_tdd_t1954, 0}; &_tdd_t1955; })); }
#line 105 "src/resolver.tr"
    { void* _cfn_t1958 = (void*)((void*)List_TrStr_new()); void* _cfo_t1958 = (void*)(r->import_errors); r->import_errors = (List_TrStr*)_cfn_t1958; _tr_ar_coll(_cfo_t1958, ({ static const _TrDropDesc _tdd_t1957 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1957; })); }
#line 106 "src/resolver.tr"
    { void* _cfn_t1960 = (void*)((void*)List_TrStr_new()); void* _cfo_t1960 = (void*)(r->pending_syms); r->pending_syms = (List_TrStr*)_cfn_t1960; _tr_ar_coll(_cfo_t1960, ({ static const _TrDropDesc _tdd_t1959 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1959; })); }
#line 107 "src/resolver.tr"
    r->last_found = true;
#line 108 "src/resolver.tr"
    { void* _cfn_t1962 = (void*)((void*)List_TrStr_new()); void* _cfo_t1962 = (void*)(r->allow_trusted); r->allow_trusted = (List_TrStr*)_cfn_t1962; _tr_ar_coll(_cfo_t1962, ({ static const _TrDropDesc _tdd_t1961 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1961; })); }
#line 109 "src/resolver.tr"
    r->audit_root = false;
#line 110 "src/resolver.tr"
    { void* _cfn_t1964 = (void*)((void*)List_bool_new()); void* _cfo_t1964 = (void*)(r->allow_used); r->allow_used = (List_bool*)_cfn_t1964; _tr_ar_coll(_cfo_t1964, ({ static const _TrDropDesc _tdd_t1963 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t1963; })); }
#line 111 "src/resolver.tr"
    { void* _cfn_t1966 = (void*)((void*)List_TrStr_new()); void* _cfo_t1966 = (void*)(r->trust_notes); r->trust_notes = (List_TrStr*)_cfn_t1966; _tr_ar_coll(_cfo_t1966, ({ static const _TrDropDesc _tdd_t1965 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1965; })); }
#line 112 "src/resolver.tr"
    { void* _cfn_t1968 = (void*)((void*)List_TrStr_new()); void* _cfo_t1968 = (void*)(r->trust_warnings); r->trust_warnings = (List_TrStr*)_cfn_t1968; _tr_ar_coll(_cfo_t1968, ({ static const _TrDropDesc _tdd_t1967 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1967; })); }
#line 113 "src/resolver.tr"
    { void* _cfn_t1970 = (void*)(_tr_dict_new(8LL)); void* _cfo_t1970 = (void*)(r->root_cache); r->root_cache = (TrMap*)_cfn_t1970; _tr_ar_coll(_cfo_t1970, ({ static const _TrDropDesc _tdd_t1969 = {_TR_DK_DICT, 0, 0}; &_tdd_t1969; })); }
#line 114 "src/resolver.tr"
    { void* _cfn_t1972 = (void*)((void*)List_TrStr_new()); void* _cfo_t1972 = (void*)(r->pub_globals); r->pub_globals = (List_TrStr*)_cfn_t1972; _tr_ar_coll(_cfo_t1972, ({ static const _TrDropDesc _tdd_t1971 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1971; })); }
#line 115 "src/resolver.tr"
    { void* _cfn_t1974 = (void*)((void*)List_TrStr_new()); void* _cfo_t1974 = (void*)(r->loaded_paths); r->loaded_paths = (List_TrStr*)_cfn_t1974; _tr_ar_coll(_cfo_t1974, ({ static const _TrDropDesc _tdd_t1973 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1973; })); }
#line 116 "src/resolver.tr"
    { void* _cfn_t1976 = (void*)((void*)List_TrStr_new()); void* _cfo_t1976 = (void*)(r->loaded_mods); r->loaded_mods = (List_TrStr*)_cfn_t1976; _tr_ar_coll(_cfo_t1976, ({ static const _TrDropDesc _tdd_t1975 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1975; })); }
#line 117 "src/resolver.tr"
    { void* _cfn_t1978 = (void*)((void*)List_bool_new()); void* _cfo_t1978 = (void*)(r->loaded_trusted); r->loaded_trusted = (List_bool*)_cfn_t1978; _tr_ar_coll(_cfo_t1978, ({ static const _TrDropDesc _tdd_t1977 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t1977; })); }
#line 118 "src/resolver.tr"
    { void* _cfn_t1980 = (void*)((void*)List_ptr_new()); void* _cfo_t1980 = (void*)(r->type_refs); r->type_refs = (List_ptr*)_cfn_t1980; _tr_ar_coll(_cfo_t1980, ({ static const _TrDropDesc _tdd_t1979 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1979; })); }
#line 119 "src/resolver.tr"
    { void* _cfn_t1983 = (void*)(_tr_dict_new(8LL)); void* _cfo_t1983 = (void*)(r->module_names); r->module_names = (TrMap*)_cfn_t1983; _tr_ar_coll(_cfo_t1983, ({ static const _TrDropDesc _tdd_t1981 = {_TR_DK_STRBOX, 0, 0}; static const _TrDropDesc _tdd_t1982 = {_TR_DK_DICT, &_tdd_t1981, 0}; &_tdd_t1982; })); }
#line 120 "src/resolver.tr"
    List_TrStr_append(r->search_paths, _tr_str_lit_len(".", 1LL));
#line 121 "src/resolver.tr"
    List_TrStr_append(r->search_paths, _tr_str_lit_len("tauraro", 7LL));
#line 122 "src/resolver.tr"
    List_TrStr_append(r->search_paths, _tr_str_lit_len("..", 2LL));
#line 123 "src/resolver.tr"
    List_TrStr_append(r->search_paths, _tr_str_lit_len("../..", 5LL));
#line 124 "src/resolver.tr"
    List_TrStr_append(r->search_paths, _tr_str_lit_len("std", 3LL));
#line 125 "src/resolver.tr"
    return r;
}

__attribute__((hot)) void ModuleResolver_add_search_path(ModuleResolver* self, TrStr p) {
#line 128 "src/resolver.tr"
    if (_tr_str_eqv((p), (_tr_str_lit_len("", 0LL)))) {
#line 128 "src/resolver.tr"
        return;
    }
#line 129 "src/resolver.tr"
    long long i = 0LL;
#line 130 "src/resolver.tr"
    while ((i < self->search_paths->len)) {
#line 131 "src/resolver.tr"
        if (({ TrStr _cmpa_t1984 = (List_TrStr_get(self->search_paths, i)); TrStr _cmpb_t1985 = (p); _Bool _cmpr_t1986 = _tr_str_eqv(_cmpa_t1984, _cmpb_t1985); _tr_str_release(_cmpa_t1984); _cmpr_t1986; })) {
#line 131 "src/resolver.tr"
            return;
        }
#line 132 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 133 "src/resolver.tr"
    List_TrStr_append(self->search_paths, p);
}

__attribute__((hot)) TrStr ModuleResolver_dir_of_path(ModuleResolver* self, TrStr path) {
#line 137 "src/resolver.tr"
    char* p = ((char*)(_tr_strz(path)));
#line 138 "src/resolver.tr"
    long long n = 0LL;
#line 139 "src/resolver.tr"
    while ((((long long)(_TR_PTR_DEREF(_TR_PTR_OFF(p, n)))) != 0LL)) {
#line 139 "src/resolver.tr"
        n = (n + 1LL);
    }
#line 140 "src/resolver.tr"
    long long last = (0LL - 1LL);
#line 141 "src/resolver.tr"
    long long i = 0LL;
#line 142 "src/resolver.tr"
    while ((i < n)) {
#line 143 "src/resolver.tr"
        long long c = ((long long)(_TR_PTR_DEREF(_TR_PTR_OFF(p, i))));
#line 144 "src/resolver.tr"
        if (((c == 47LL) || (c == 92LL))) {
#line 144 "src/resolver.tr"
            last = i;
        }
#line 145 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 146 "src/resolver.tr"
    if ((last < 0LL)) {
#line 146 "src/resolver.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 147 "src/resolver.tr"
    return _tr_str_slicev((path), 0LL, last);
}

__attribute__((hot)) TrStr ModuleResolver_base_of_path(ModuleResolver* self, TrStr path) {
#line 151 "src/resolver.tr"
    char* p = ((char*)(_tr_strz(path)));
#line 152 "src/resolver.tr"
    long long n = 0LL;
#line 153 "src/resolver.tr"
    while ((((long long)(_TR_PTR_DEREF(_TR_PTR_OFF(p, n)))) != 0LL)) {
#line 153 "src/resolver.tr"
        n = (n + 1LL);
    }
#line 154 "src/resolver.tr"
    long long last = (0LL - 1LL);
#line 155 "src/resolver.tr"
    long long i = 0LL;
#line 156 "src/resolver.tr"
    while ((i < n)) {
#line 157 "src/resolver.tr"
        long long c = ((long long)(_TR_PTR_DEREF(_TR_PTR_OFF(p, i))));
#line 158 "src/resolver.tr"
        if (((c == 47LL) || (c == 92LL))) {
#line 158 "src/resolver.tr"
            last = i;
        }
#line 159 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 160 "src/resolver.tr"
    return _tr_str_slicev((path), (last + 1LL), n);
}

__attribute__((hot)) Program* ModuleResolver_resolve_main(ModuleResolver* self, TrStr main_path) {
#line 170 "src/resolver.tr"
    long long dir_end = 0LL;
#line 171 "src/resolver.tr"
    long long ci = 0LL;
#line 172 "src/resolver.tr"
    char* mp = ((char*)(_tr_strz(main_path)));
#line 173 "src/resolver.tr"
    while ((((long long)(_TR_PTR_DEREF(_TR_PTR_OFF(mp, ci)))) != 0LL)) {
#line 174 "src/resolver.tr"
        long long ch = ((long long)(_TR_PTR_DEREF(_TR_PTR_OFF(mp, ci))));
#line 175 "src/resolver.tr"
        if (((ch == 47LL) || (ch == 92LL))) {
#line 176 "src/resolver.tr"
            dir_end = ci;
        }
#line 177 "src/resolver.tr"
        ci = (ci + 1LL);
    }
#line 178 "src/resolver.tr"
    if ((dir_end > 0LL)) {
#line 180 "src/resolver.tr"
        TrStr dir_str = _tr_str_lit_len("", 0LL);
#line 181 "src/resolver.tr"
        { /* unsafe block */
#line 182 "src/resolver.tr"
            TrStr _strtmp_t1987 = _tr_str_slicev((main_path), 0LL, dir_end);
            _tr_str_release(dir_str);
            dir_str = _strtmp_t1987;
        }
#line 183 "src/resolver.tr"
        List_TrStr_append(self->search_paths, dir_str);
#line 187 "src/resolver.tr"
        long long par_end = 0LL;
#line 188 "src/resolver.tr"
        long long pj = 0LL;
#line 189 "src/resolver.tr"
        char* dp = ((char*)(_tr_strz(dir_str)));
#line 190 "src/resolver.tr"
        while ((((long long)(_TR_PTR_DEREF(_TR_PTR_OFF(dp, pj)))) != 0LL)) {
#line 191 "src/resolver.tr"
            long long dch = ((long long)(_TR_PTR_DEREF(_TR_PTR_OFF(dp, pj))));
#line 192 "src/resolver.tr"
            if (((dch == 47LL) || (dch == 92LL))) {
#line 192 "src/resolver.tr"
                par_end = pj;
            }
#line 193 "src/resolver.tr"
            pj = (pj + 1LL);
        }
#line 199 "src/resolver.tr"
        TrStr parent_dir = _tr_str_lit_len(".", 1LL);
#line 200 "src/resolver.tr"
        if ((par_end > 0LL)) {
#line 201 "src/resolver.tr"
            { /* unsafe block */
#line 202 "src/resolver.tr"
                TrStr _strtmp_t1988 = _tr_str_slicev((dir_str), 0LL, par_end);
                _tr_str_release(parent_dir);
                parent_dir = _strtmp_t1988;
            }
#line 203 "src/resolver.tr"
            List_TrStr_append(self->search_paths, parent_dir);
#line 204 "src/resolver.tr"
            long long gp_end = 0LL;
#line 205 "src/resolver.tr"
            long long gj = 0LL;
#line 206 "src/resolver.tr"
            char* gp_p = ((char*)(_tr_strz(parent_dir)));
#line 207 "src/resolver.tr"
            while ((((long long)(_TR_PTR_DEREF(_TR_PTR_OFF(gp_p, gj)))) != 0LL)) {
#line 208 "src/resolver.tr"
                long long gch = ((long long)(_TR_PTR_DEREF(_TR_PTR_OFF(gp_p, gj))));
#line 209 "src/resolver.tr"
                if (((gch == 47LL) || (gch == 92LL))) {
#line 209 "src/resolver.tr"
                    gp_end = gj;
                }
#line 210 "src/resolver.tr"
                gj = (gj + 1LL);
            }
#line 211 "src/resolver.tr"
            if ((gp_end > 0LL)) {
#line 212 "src/resolver.tr"
                TrStr gp_dir = _tr_str_lit_len("", 0LL);
#line 213 "src/resolver.tr"
                { /* unsafe block */
#line 214 "src/resolver.tr"
                    TrStr _strtmp_t1989 = _tr_str_slicev((parent_dir), 0LL, gp_end);
                    _tr_str_release(gp_dir);
                    gp_dir = _strtmp_t1989;
                }
#line 215 "src/resolver.tr"
                List_TrStr_append(self->search_paths, gp_dir);
                _tr_str_release(gp_dir);
            }
        }
#line 223 "src/resolver.tr"
        void* vh = _tr_opendir(_tr_strz(parent_dir));
#line 224 "src/resolver.tr"
        if ((((unsigned long long)(intptr_t)(vh)) != ((unsigned long long)(0LL)))) {
#line 225 "src/resolver.tr"
            TrStr vname = _tr_str_wrap(_tr_readdir(vh));
#line 226 "src/resolver.tr"
            while ((!_tr_str_eqv((vname), (_tr_str_lit_len("", 0LL))))) {
#line 227 "src/resolver.tr"
                if (((!_tr_str_eqv((vname), (_tr_str_lit_len(".", 1LL)))) && (!_tr_str_eqv((vname), (_tr_str_lit_len("..", 2LL)))))) {
#line 228 "src/resolver.tr"
                    TrStr vpkg_src = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((parent_dir), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (vname)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("/src", 4LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 229 "src/resolver.tr"
                    if (_tr_dir_exists(_tr_strz(vpkg_src))) {
#line 230 "src/resolver.tr"
                        List_TrStr_append(self->search_paths, vpkg_src);
                    }
                    _tr_str_release(vpkg_src);
                }
#line 231 "src/resolver.tr"
                TrStr _strtmp_t1990 = _tr_str_wrap(_tr_readdir(vh));
                _tr_str_release(vname);
                vname = _strtmp_t1990;
            }
#line 232 "src/resolver.tr"
            _tr_closedir(vh);
            _tr_str_release(vname);
        }
        _tr_str_release(dir_str);
        _tr_str_release(parent_dir);
    }
#line 233 "src/resolver.tr"
    ModuleResolver_resolve_file(self, main_path, true);
#line 234 "src/resolver.tr"
    ModuleResolver_expand_scalar_aliases(self);
#line 235 "src/resolver.tr"
    Program* p = Program_init();
#line 236 "src/resolver.tr"
    long long i = 0LL;
#line 237 "src/resolver.tr"
    while ((i < self->all_decls->len)) {
#line 238 "src/resolver.tr"
        Program_push(p, ((Decl*)List_ptr_get(self->all_decls, i)));
#line 239 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 240 "src/resolver.tr"
    return p;
}

__attribute__((hot)) void ModuleResolver_check_ambiguous_imports(ModuleResolver* self) {
#line 246 "src/resolver.tr"
    TrMap* owner = _tr_dict_new(64LL);
#line 247 "src/resolver.tr"
    long long k = 0LL;
#line 248 "src/resolver.tr"
    while (((k < self->all_decls->len) && (k < self->all_decl_modules->len))) {
#line 249 "src/resolver.tr"
        __auto_type _t1993 = _TR_PTR_DEREF(((Decl*)List_ptr_get(self->all_decls, k)));
        if (_t1993.tag == Decl_DFunction) {
            __auto_type f = _t1993.data.DFunction.func;
#line 251 "src/resolver.tr"
            if (((f->is_public && (!f->is_lib)) && (!_tr_str_eqv((f->name), (_tr_str_lit_len("main", 4LL)))))) {
#line 252 "src/resolver.tr"
                TrStr m = List_TrStr_get(self->all_decl_modules, k);
#line 253 "src/resolver.tr"
                if ((_tr_dict_containsv(owner, f->name) && ({ TrStr _cmpa_t1994 = (_tr_str_retain(_tr_str_unbox(_tr_dict_getv(owner, f->name)))); TrStr _cmpb_t1995 = (m); _Bool _cmpr_t1996 = !_tr_str_eqv(_cmpa_t1994, _cmpb_t1995); _tr_str_release(_cmpa_t1994); _cmpr_t1996; }))) {
#line 254 "src/resolver.tr"
                    ({ __auto_type _ord_t1998 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("[N-13] `pub def ", 16LL)), (f->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("` is declared by both ", 22LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t1997 = (_tr_str_retain(_tr_str_unbox(_tr_dict_getv(owner, f->name)))); __auto_type _ord_t1999 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t1998); TrStr _tr_cr = (ModuleResolver__mod_shown(self, _at_t1997)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" and ", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t2000 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t1999); TrStr _tr_cr = (ModuleResolver__mod_shown(self, m)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": an import of '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t2001 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t2000); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (f->name)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' would be ambiguous.\n      FIX: rename one of the functions (module functions share one namespace).", 100LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->import_errors, _ord_t2001); _tr_str_release(_at_t1997); _tr_str_release(_ord_t2001); });
                } else {
#line 255 "src/resolver.tr"
                    _tr_dict_set_str(owner, _tr_strz(f->name), _tr_str_box(_tr_str_retain(m)));
                }
                _tr_str_release(m);
            }
        } else if (1) {
            __auto_type _ = _t1993;
            /* pass */
        }
#line 257 "src/resolver.tr"
        k = (k + 1LL);
    }
#line 258 "src/resolver.tr"
    TrMap* from_seen = _tr_dict_new(16LL);
#line 259 "src/resolver.tr"
    long long p = 0LL;
#line 260 "src/resolver.tr"
    while ((p < self->pending_syms->len)) {
#line 261 "src/resolver.tr"
        List_TrStr* parts = ({ TrStr _rt_t2004 = (List_TrStr_get(self->pending_syms, p)); __auto_type _wr = (_tr_str_splitv((_rt_t2004), (_tr_str_lit_len("|", 1LL)))); _tr_str_release(_rt_t2004); _wr; });
#line 262 "src/resolver.tr"
        p = (p + 1LL);
#line 263 "src/resolver.tr"
        if ((parts->len != 4LL)) {
#line 263 "src/resolver.tr"
            List_TrStr_free(parts);
            continue;
        }
#line 264 "src/resolver.tr"
        TrStr nm = List_TrStr_get(parts, 3LL);
#line 265 "src/resolver.tr"
        TrStr md = List_TrStr_get(parts, 2LL);
#line 266 "src/resolver.tr"
        if ((_tr_str_eqv((nm), (_tr_str_lit_len("*", 1LL))) || (!ModuleResolver__declares_pub_fn(self, md, nm)))) {
#line 266 "src/resolver.tr"
            List_TrStr_free(parts);
            _tr_str_release(nm);
            _tr_str_release(md);
            continue;
        }
#line 267 "src/resolver.tr"
        TrStr key = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (List_TrStr_get(parts, 0LL)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("|", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; });
#line 268 "src/resolver.tr"
        if ((_tr_dict_containsv(from_seen, key) && ({ TrStr _cmpa_t2006 = (_tr_str_retain(_tr_str_unbox(_tr_dict_getv(from_seen, key)))); TrStr _cmpb_t2007 = (md); _Bool _cmpr_t2008 = !_tr_str_eqv(_cmpa_t2006, _cmpb_t2007); _tr_str_release(_cmpa_t2006); _cmpr_t2008; }))) {
#line 269 "src/resolver.tr"
            ({ __auto_type _ord_t2009 = (({ TrStr _tr_cl = (List_TrStr_get(parts, 0LL)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t2010 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t2009); TrStr _tr_cr = (List_TrStr_get(parts, 1LL)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": [N-13] '", 10LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is imported from both '", 25LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t2011 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t2010); TrStr _tr_cr = (_tr_str_retain(_tr_str_unbox(_tr_dict_getv(from_seen, key)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' and '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (md)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("', which each declare it: the name is ambiguous.\n      FIX: import it from one of the modules only.", 99LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->import_errors, _ord_t2011); _tr_str_release(_ord_t2011); });
        } else {
#line 270 "src/resolver.tr"
            _tr_dict_set_str(from_seen, _tr_strz(key), _tr_str_box(_tr_str_retain(md)));
        }
        List_TrStr_free(parts);
        _tr_str_release(nm);
        _tr_str_release(md);
        _tr_str_release(key);
    }
    _tr_drop_val((void*)(owner), ({ static const _TrDropDesc _tdd_t2012 = {_TR_DK_STRBOX, 0, 0}; static const _TrDropDesc _tdd_t2013 = {_TR_DK_DICT, &_tdd_t2012, 0}; &_tdd_t2013; }));
    _tr_drop_val((void*)(from_seen), ({ static const _TrDropDesc _tdd_t2014 = {_TR_DK_STRBOX, 0, 0}; static const _TrDropDesc _tdd_t2015 = {_TR_DK_DICT, &_tdd_t2014, 0}; &_tdd_t2015; }));
}

__attribute__((hot)) TrStr ModuleResolver__mod_shown(ModuleResolver* self, TrStr m) {
#line 273 "src/resolver.tr"
    if (_tr_str_eqv((m), (_tr_str_lit_len("", 0LL)))) {
#line 273 "src/resolver.tr"
        return _tr_str_lit_len("the main file", 13LL);
    }
#line 274 "src/resolver.tr"
    return ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("module '", 8LL)), (m))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
}

__attribute__((hot)) bool ModuleResolver__declares_pub_fn(ModuleResolver* self, TrStr mod, TrStr name) {
#line 277 "src/resolver.tr"
    long long k = 0LL;
#line 278 "src/resolver.tr"
    while (((k < self->all_decls->len) && (k < self->all_decl_modules->len))) {
#line 279 "src/resolver.tr"
        if (({ TrStr _cmpa_t2016 = (List_TrStr_get(self->all_decl_modules, k)); TrStr _cmpb_t2017 = (mod); _Bool _cmpr_t2018 = _tr_str_eqv(_cmpa_t2016, _cmpb_t2017); _tr_str_release(_cmpa_t2016); _cmpr_t2018; })) {
#line 280 "src/resolver.tr"
            __auto_type _t2019 = _TR_PTR_DEREF(((Decl*)List_ptr_get(self->all_decls, k)));
            if (_t2019.tag == Decl_DFunction) {
                __auto_type f = _t2019.data.DFunction.func;
#line 282 "src/resolver.tr"
                if ((_tr_str_eqv((f->name), (name)) && f->is_public)) {
#line 282 "src/resolver.tr"
                    return true;
                }
            } else if (1) {
                __auto_type _ = _t2019;
                /* pass */
            }
        }
#line 284 "src/resolver.tr"
        k = (k + 1LL);
    }
#line 285 "src/resolver.tr"
    return false;
}

__attribute__((hot)) void ModuleResolver_expand_scalar_aliases(ModuleResolver* self) {
#line 291 "src/resolver.tr"
    TrMap* al = _tr_dict_new(16LL);
#line 292 "src/resolver.tr"
    List_TrStr* names = (void*)List_TrStr_new();
#line 293 "src/resolver.tr"
    long long i = 0LL;
#line 294 "src/resolver.tr"
    while ((i < self->all_decls->len)) {
#line 295 "src/resolver.tr"
        __auto_type _t2023 = _TR_PTR_DEREF(((Decl*)List_ptr_get(self->all_decls, i)));
        if (_t2023.tag == Decl_DTypeAlias) {
            __auto_type an = _t2023.data.DTypeAlias.name;
__auto_type tp = _t2023.data.DTypeAlias.target;
#line 297 "src/resolver.tr"
            if (((((unsigned long long)(intptr_t)(tp)) != ((unsigned long long)(0LL))) && (_TR_PTR_DEREF(tp)->args->len == 0LL))) {
#line 298 "src/resolver.tr"
                _tr_dict_set_str(al, _tr_strz(an), _tr_str_box(_tr_str_retain(_TR_PTR_DEREF(tp)->name)));
#line 299 "src/resolver.tr"
                List_TrStr_append(names, an);
            }
        } else if (1) {
            __auto_type _ = _t2023;
            /* pass */
        }
#line 301 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 302 "src/resolver.tr"
    if ((names->len == 0LL)) {
#line 302 "src/resolver.tr"
        _tr_drop_val((void*)(al), ({ static const _TrDropDesc _tdd_t2024 = {_TR_DK_STRBOX, 0, 0}; static const _TrDropDesc _tdd_t2025 = {_TR_DK_DICT, &_tdd_t2024, 0}; &_tdd_t2025; }));
        List_TrStr_free(names);
        return;
    }
#line 303 "src/resolver.tr"
    TrMap* final_ty = _tr_dict_new(16LL);
#line 304 "src/resolver.tr"
    i = 0LL;
#line 305 "src/resolver.tr"
    while ((i < names->len)) {
#line 306 "src/resolver.tr"
        TrStr cur = List_TrStr_get(names, i);
#line 307 "src/resolver.tr"
        long long hops = 0LL;
#line 308 "src/resolver.tr"
        while ((_tr_dict_containsv(al, cur) && (hops < 16LL))) {
#line 309 "src/resolver.tr"
            TrStr _strtmp_t2028 = _tr_str_retain(_tr_str_unbox(_tr_dict_getv(al, cur)));
            _tr_str_release(cur);
            cur = _strtmp_t2028;
#line 310 "src/resolver.tr"
            hops = (hops + 1LL);
        }
#line 311 "src/resolver.tr"
        if (ModuleResolver__is_scalar_type_name(self, cur)) {
#line 311 "src/resolver.tr"
            ({ TrStr _dkt_t2029 = (List_TrStr_get(names, i)); _tr_dict_set_str(final_ty, _tr_strz(_dkt_t2029), _tr_str_box(_tr_str_retain(cur))); _tr_str_release(_dkt_t2029); });
        }
#line 312 "src/resolver.tr"
        i = (i + 1LL);
        _tr_str_release(cur);
    }
#line 313 "src/resolver.tr"
    i = 0LL;
#line 314 "src/resolver.tr"
    while ((i < self->type_refs->len)) {
#line 315 "src/resolver.tr"
        AstType* t = ((AstType*)List_ptr_get(self->type_refs, i));
#line 316 "src/resolver.tr"
        if (((t->args->len == 0LL) && _tr_dict_containsv(final_ty, t->name))) {
#line 316 "src/resolver.tr"
            t->name = _tr_str_retain(_tr_str_unbox(_tr_dict_getv(final_ty, t->name)));
        }
#line 317 "src/resolver.tr"
        i = (i + 1LL);
    }
    _tr_drop_val((void*)(al), ({ static const _TrDropDesc _tdd_t2030 = {_TR_DK_STRBOX, 0, 0}; static const _TrDropDesc _tdd_t2031 = {_TR_DK_DICT, &_tdd_t2030, 0}; &_tdd_t2031; }));
    List_TrStr_free(names);
    _tr_drop_val((void*)(final_ty), ({ static const _TrDropDesc _tdd_t2032 = {_TR_DK_STRBOX, 0, 0}; static const _TrDropDesc _tdd_t2033 = {_TR_DK_DICT, &_tdd_t2032, 0}; &_tdd_t2033; }));
}

__attribute__((hot)) bool ModuleResolver__is_scalar_type_name(ModuleResolver* self, TrStr n) {
#line 320 "src/resolver.tr"
    if (((((_tr_str_eqv((n), (_tr_str_lit_len("int", 3LL))) || _tr_str_eqv((n), (_tr_str_lit_len("float", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("bool", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("char", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("str", 3LL))))) {
#line 320 "src/resolver.tr"
        return true;
    }
#line 321 "src/resolver.tr"
    if ((((((((_tr_str_eqv((n), (_tr_str_lit_len("i8", 2LL))) || _tr_str_eqv((n), (_tr_str_lit_len("i16", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("i32", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("i64", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("u8", 2LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("u16", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("u32", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("u64", 3LL))))) {
#line 321 "src/resolver.tr"
        return true;
    }
#line 322 "src/resolver.tr"
    if ((((_tr_str_eqv((n), (_tr_str_lit_len("usize", 5LL))) || _tr_str_eqv((n), (_tr_str_lit_len("isize", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("f32", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("f64", 3LL))))) {
#line 322 "src/resolver.tr"
        return true;
    }
#line 323 "src/resolver.tr"
    return ((_tr_str_starts_withv((n), (_tr_str_lit_len("c_", 2LL))) && (!_tr_str_eqv((n), (_tr_str_lit_len("c_void", 6LL))))) && (!_tr_str_eqv((n), (_tr_str_lit_len("c_void_ptr", 10LL)))));
}

__attribute__((hot)) long long ModuleResolver__import_line(ModuleResolver* self, TrStr source, TrStr mod_path) {
#line 327 "src/resolver.tr"
    long long n = _tr_str_lenv((source));
#line 328 "src/resolver.tr"
    long long start = 0LL;
#line 329 "src/resolver.tr"
    long long line_no = 1LL;
#line 330 "src/resolver.tr"
    long long i = 0LL;
#line 331 "src/resolver.tr"
    while ((i <= n)) {
#line 332 "src/resolver.tr"
        if (((i == n) || ({ TrStr _cmpa_t2034 = (_tr_str_slicev((source), i, (i + 1LL))); TrStr _cmpb_t2035 = (_tr_str_lit_len("\n", 1LL)); _Bool _cmpr_t2036 = _tr_str_eqv(_cmpa_t2034, _cmpb_t2035); _tr_str_release(_cmpa_t2034); _cmpr_t2036; }))) {
#line 333 "src/resolver.tr"
            TrStr l = ({ TrStr _rt_t2037 = (_tr_str_slicev((source), start, i)); __auto_type _wr = (_tr_str_stripv((_rt_t2037))); _tr_str_release(_rt_t2037); _wr; });
#line 334 "src/resolver.tr"
            if (((_tr_str_starts_withv((l), (_tr_str_lit_len("import ", 7LL))) || _tr_str_starts_withv((l), (_tr_str_lit_len("from ", 5LL)))) && (_tr_str_index_ofv((l), (mod_path)) >= 0LL))) {
#line 334 "src/resolver.tr"
                long long _trret194 = line_no;
                _tr_str_release(l);
                return _trret194;
            }
#line 335 "src/resolver.tr"
            start = (i + 1LL);
#line 336 "src/resolver.tr"
            line_no = (line_no + 1LL);
            _tr_str_release(l);
        }
#line 337 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 338 "src/resolver.tr"
    return 0LL;
}

__attribute__((hot)) bool ModuleResolver__program_declares(ModuleResolver* self, TrStr name) {
#line 342 "src/resolver.tr"
    long long k = 0LL;
#line 343 "src/resolver.tr"
    while ((k < self->all_decls->len)) {
#line 344 "src/resolver.tr"
        __auto_type _t2038 = _TR_PTR_DEREF(((Decl*)List_ptr_get(self->all_decls, k)));
        if (_t2038.tag == Decl_DFunction) {
            __auto_type f = _t2038.data.DFunction.func;
#line 346 "src/resolver.tr"
            if (_tr_str_eqv((f->name), (name))) {
#line 346 "src/resolver.tr"
                return true;
            }
        } else if (_t2038.tag == Decl_DClass) {
            __auto_type c = _t2038.data.DClass.cls;
#line 348 "src/resolver.tr"
            if (_tr_str_eqv((c->name), (name))) {
#line 348 "src/resolver.tr"
                return true;
            }
        } else if (_t2038.tag == Decl_DActor) {
            __auto_type c = _t2038.data.DActor.cls;
#line 350 "src/resolver.tr"
            if (_tr_str_eqv((c->name), (name))) {
#line 350 "src/resolver.tr"
                return true;
            }
        } else if (_t2038.tag == Decl_DEnum) {
            __auto_type e = _t2038.data.DEnum.enm;
#line 352 "src/resolver.tr"
            if (_tr_str_eqv((e->name), (name))) {
#line 352 "src/resolver.tr"
                return true;
            }
        } else if (_t2038.tag == Decl_DInterface) {
            __auto_type i = _t2038.data.DInterface.iface;
#line 354 "src/resolver.tr"
            if (_tr_str_eqv((i->name), (name))) {
#line 354 "src/resolver.tr"
                return true;
            }
        } else if (_t2038.tag == Decl_DTypeAlias) {
            __auto_type an = _t2038.data.DTypeAlias.name;
#line 356 "src/resolver.tr"
            if (_tr_str_eqv((an), (name))) {
#line 356 "src/resolver.tr"
                return true;
            }
        } else if (_t2038.tag == Decl_DDecoratorDef) {
            __auto_type f = _t2038.data.DDecoratorDef.func;
#line 358 "src/resolver.tr"
            if (_tr_str_eqv((f->name), (name))) {
#line 358 "src/resolver.tr"
                return true;
            }
        } else if (_t2038.tag == Decl_DExtern) {
            __auto_type fns = _t2038.data.DExtern.functions;
#line 360 "src/resolver.tr"
            long long ei = 0LL;
#line 361 "src/resolver.tr"
            while ((ei < fns->len)) {
#line 362 "src/resolver.tr"
                if (_tr_str_eqv((((FunctionDef*)List_ptr_get(fns, ei))->name), (name))) {
#line 362 "src/resolver.tr"
                    return true;
                }
#line 363 "src/resolver.tr"
                ei = (ei + 1LL);
            }
        } else if (_t2038.tag == Decl_DTopLevelStmt) {
            __auto_type gs = _t2038.data.DTopLevelStmt.stmt;
#line 365 "src/resolver.tr"
            __auto_type _t2039 = _TR_PTR_DEREF(gs);
            if (_t2039.tag == Stmt_SLet) {
                __auto_type gn = _t2039.data.SLet.name;
#line 367 "src/resolver.tr"
                if (_tr_str_eqv((gn), (name))) {
#line 367 "src/resolver.tr"
                    return true;
                }
            } else if (1) {
                __auto_type _ = _t2039;
                /* pass */
            }
        } else if (1) {
            __auto_type _ = _t2038;
            /* pass */
        }
#line 370 "src/resolver.tr"
        k = (k + 1LL);
    }
#line 371 "src/resolver.tr"
    return false;
}

__attribute__((hot)) bool ModuleResolver__import_builtin_word(ModuleResolver* self, TrStr n) {
#line 375 "src/resolver.tr"
    if (((((((((((((((_tr_str_eqv((n), (_tr_str_lit_len("int", 3LL))) || _tr_str_eqv((n), (_tr_str_lit_len("float", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("bool", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("char", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("str", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("List", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Map", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Set", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Option", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Result", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Tuple", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Array", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Pointer", 7LL))))) {
#line 375 "src/resolver.tr"
        return true;
    }
#line 376 "src/resolver.tr"
    if (((((((((((((((((((_tr_str_eqv((n), (_tr_str_lit_len("Shared", 6LL))) || _tr_str_eqv((n), (_tr_str_lit_len("Weak", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Chan", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Channel", 7LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Atomic", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Mutex", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("RwLock", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Thread", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("ThreadPool", 10LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("ThreadLocal", 11LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("StringBuilder", 13LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("StringObj", 9LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Bytes", 5LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("String", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Any", 3LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Future", 6LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("Task", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("AsyncTask", 9LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("AsyncPool", 9LL))))) {
#line 376 "src/resolver.tr"
        return true;
    }
#line 377 "src/resolver.tr"
    return false;
}

__attribute__((hot)) long long ModuleResolver__import_visibility(ModuleResolver* self, TrStr mod, TrStr name) {
#line 382 "src/resolver.tr"
    TrStr mfile = _tr_str_lit_len("", 0LL);
#line 383 "src/resolver.tr"
    long long mi = 0LL;
#line 384 "src/resolver.tr"
    while ((mi < self->mod_dot_paths->len)) {
#line 385 "src/resolver.tr"
        if ((({ TrStr _cmpa_t2040 = (List_TrStr_get(self->mod_dot_paths, mi)); TrStr _cmpb_t2041 = (mod); _Bool _cmpr_t2042 = _tr_str_eqv(_cmpa_t2040, _cmpb_t2041); _tr_str_release(_cmpa_t2040); _cmpr_t2042; }) && (mi < self->mod_file_paths->len))) {
#line 385 "src/resolver.tr"
            TrStr _strtmp_t2043 = List_TrStr_get(self->mod_file_paths, mi);
            _tr_str_release(mfile);
            mfile = _strtmp_t2043;
        }
#line 386 "src/resolver.tr"
        mi = (mi + 1LL);
    }
#line 387 "src/resolver.tr"
    long long res = (0LL - 1LL);
#line 388 "src/resolver.tr"
    long long k = 0LL;
#line 389 "src/resolver.tr"
    while (((k < self->all_decls->len) && (k < self->all_decl_modules->len))) {
#line 390 "src/resolver.tr"
        if (({ TrStr _cmpa_t2044 = (List_TrStr_get(self->all_decl_modules, k)); TrStr _cmpb_t2045 = (mod); _Bool _cmpr_t2046 = _tr_str_eqv(_cmpa_t2044, _cmpb_t2045); _tr_str_release(_cmpa_t2044); _cmpr_t2046; })) {
#line 391 "src/resolver.tr"
            long long hit = (0LL - 1LL);
#line 392 "src/resolver.tr"
            __auto_type _t2047 = _TR_PTR_DEREF(((Decl*)List_ptr_get(self->all_decls, k)));
            if (_t2047.tag == Decl_DFunction) {
                __auto_type f = _t2047.data.DFunction.func;
#line 394 "src/resolver.tr"
                if (_tr_str_eqv((f->name), (name))) {
#line 395 "src/resolver.tr"
                    hit = 0LL;
#line 396 "src/resolver.tr"
                    if (f->is_public) {
#line 396 "src/resolver.tr"
                        hit = 1LL;
                    }
                }
            } else if (_t2047.tag == Decl_DClass) {
                __auto_type c = _t2047.data.DClass.cls;
#line 398 "src/resolver.tr"
                if (_tr_str_eqv((c->name), (name))) {
#line 399 "src/resolver.tr"
                    hit = 0LL;
#line 400 "src/resolver.tr"
                    if (c->is_public) {
#line 400 "src/resolver.tr"
                        hit = 1LL;
                    }
                }
            } else if (_t2047.tag == Decl_DActor) {
                __auto_type c2 = _t2047.data.DActor.cls;
#line 402 "src/resolver.tr"
                if (_tr_str_eqv((c2->name), (name))) {
#line 403 "src/resolver.tr"
                    hit = 0LL;
#line 404 "src/resolver.tr"
                    if (c2->is_public) {
#line 404 "src/resolver.tr"
                        hit = 1LL;
                    }
                }
            } else if (_t2047.tag == Decl_DEnum) {
                __auto_type e = _t2047.data.DEnum.enm;
#line 406 "src/resolver.tr"
                if (_tr_str_eqv((e->name), (name))) {
#line 407 "src/resolver.tr"
                    hit = 0LL;
#line 408 "src/resolver.tr"
                    if (e->is_public) {
#line 408 "src/resolver.tr"
                        hit = 1LL;
                    }
                }
            } else if (_t2047.tag == Decl_DInterface) {
                __auto_type it = _t2047.data.DInterface.iface;
#line 410 "src/resolver.tr"
                if (_tr_str_eqv((it->name), (name))) {
#line 411 "src/resolver.tr"
                    hit = 0LL;
#line 412 "src/resolver.tr"
                    if (it->is_public) {
#line 412 "src/resolver.tr"
                        hit = 1LL;
                    }
                }
            } else if (_t2047.tag == Decl_DDecoratorDef) {
                __auto_type df = _t2047.data.DDecoratorDef.func;
#line 414 "src/resolver.tr"
                if (_tr_str_eqv((df->name), (name))) {
#line 415 "src/resolver.tr"
                    hit = 0LL;
#line 416 "src/resolver.tr"
                    if (df->is_public) {
#line 416 "src/resolver.tr"
                        hit = 1LL;
                    }
                }
            } else if (_t2047.tag == Decl_DTypeAlias) {
                __auto_type an = _t2047.data.DTypeAlias.name;
#line 418 "src/resolver.tr"
                if (_tr_str_eqv((an), (name))) {
#line 418 "src/resolver.tr"
                    hit = 1LL;
                }
            } else if (_t2047.tag == Decl_DExtern) {
                __auto_type efs = _t2047.data.DExtern.functions;
#line 420 "src/resolver.tr"
                long long ei = 0LL;
#line 421 "src/resolver.tr"
                while ((ei < efs->len)) {
#line 422 "src/resolver.tr"
                    if (_tr_str_eqv((((FunctionDef*)List_ptr_get(efs, ei))->name), (name))) {
#line 422 "src/resolver.tr"
                        hit = 1LL;
                    }
#line 423 "src/resolver.tr"
                    ei = (ei + 1LL);
                }
            } else if (_t2047.tag == Decl_DTopLevelStmt) {
                __auto_type gs = _t2047.data.DTopLevelStmt.stmt;
#line 425 "src/resolver.tr"
                __auto_type _t2048 = _TR_PTR_DEREF(gs);
                if (_t2048.tag == Stmt_SLet) {
                    __auto_type gn = _t2048.data.SLet.name;
#line 427 "src/resolver.tr"
                    if (_tr_str_eqv((gn), (name))) {
#line 428 "src/resolver.tr"
                        hit = 0LL;
#line 429 "src/resolver.tr"
                        if ((_tr_str_eqv((mfile), (_tr_str_lit_len("", 0LL))) || ({ __auto_type _ord_t2050 = (self->pub_globals); TrStr _at_t2049 = (({ TrStr _tr_cl = (_tr_strx_concatv((mfile), (_tr_str_lit_len("|", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (gn)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (ModuleResolver__has_str(self, _ord_t2050, _at_t2049)); _tr_str_release(_at_t2049); _wr; }))) {
#line 429 "src/resolver.tr"
                            hit = 1LL;
                        }
                    }
                } else if (1) {
                    __auto_type _ = _t2048;
                    /* pass */
                }
            } else if (1) {
                __auto_type _ = _t2047;
                /* pass */
            }
#line 432 "src/resolver.tr"
            if ((hit == 1LL)) {
#line 432 "src/resolver.tr"
                _tr_str_release(mfile);
                return 1LL;
            }
#line 433 "src/resolver.tr"
            if ((hit == 0LL)) {
#line 433 "src/resolver.tr"
                res = 0LL;
            }
        }
#line 434 "src/resolver.tr"
        k = (k + 1LL);
    }
#line 435 "src/resolver.tr"
    long long _trret195 = res;
    _tr_str_release(mfile);
    return _trret195;
}

__attribute__((hot)) bool ModuleResolver__has_str(ModuleResolver* self, List_TrStr* v, TrStr s) {
#line 438 "src/resolver.tr"
    long long i = 0LL;
#line 439 "src/resolver.tr"
    while ((i < v->len)) {
#line 440 "src/resolver.tr"
        if (({ TrStr _cmpa_t2051 = (List_TrStr_get(v, i)); TrStr _cmpb_t2052 = (s); _Bool _cmpr_t2053 = _tr_str_eqv(_cmpa_t2051, _cmpb_t2052); _tr_str_release(_cmpa_t2051); _cmpr_t2053; })) {
#line 440 "src/resolver.tr"
            return true;
        }
#line 441 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 442 "src/resolver.tr"
    return false;
}

__attribute__((hot)) void ModuleResolver_check_imported_symbols(ModuleResolver* self) {
#line 447 "src/resolver.tr"
    long long k = 0LL;
#line 448 "src/resolver.tr"
    while ((k < self->pending_syms->len)) {
#line 449 "src/resolver.tr"
        List_TrStr* parts = ({ TrStr _rt_t2054 = (List_TrStr_get(self->pending_syms, k)); __auto_type _wr = (_tr_str_splitv((_rt_t2054), (_tr_str_lit_len("|", 1LL)))); _tr_str_release(_rt_t2054); _wr; });
#line 450 "src/resolver.tr"
        if ((parts->len == 4LL)) {
#line 451 "src/resolver.tr"
            TrStr nm = List_TrStr_get(parts, 3LL);
#line 452 "src/resolver.tr"
            if ((((!_tr_str_eqv((nm), (_tr_str_lit_len("*", 1LL)))) && (!_tr_str_eqv((nm), (_tr_str_lit_len("", 0LL))))) && ({ TrStr _at_t2056 = (List_TrStr_get(parts, 2LL)); __auto_type _wr = ((ModuleResolver__import_visibility(self, _at_t2056, nm) == 0LL)); _tr_str_release(_at_t2056); _wr; }))) {
#line 453 "src/resolver.tr"
                ({ __auto_type _ord_t2057 = (({ TrStr _tr_cl = (List_TrStr_get(parts, 0LL)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t2058 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t2057); TrStr _tr_cr = (List_TrStr_get(parts, 1LL)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": [V-1] '", 9LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is private to module '", 24LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t2059 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t2058); TrStr _tr_cr = (List_TrStr_get(parts, 2LL)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("': it is declared without `pub`, so it cannot be imported.\n      FIX: add `pub` to its declaration if it is part of '", 117LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t2060 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t2059); TrStr _tr_cr = (List_TrStr_get(parts, 2LL)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("''s API, or use one of the module's public names instead.", 57LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->import_errors, _ord_t2060); _tr_str_release(_ord_t2060); });
            }
#line 454 "src/resolver.tr"
            if (((((!_tr_str_eqv((nm), (_tr_str_lit_len("*", 1LL)))) && (!_tr_str_eqv((nm), (_tr_str_lit_len("", 0LL))))) && (!ModuleResolver__import_builtin_word(self, nm))) && (!ModuleResolver__program_declares(self, nm)))) {
#line 455 "src/resolver.tr"
                TrStr sub = ({ TrStr _rt_t2061 = (List_TrStr_get(parts, 2LL)); __auto_type _wr = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_str_replacev((_rt_t2061), (_tr_str_lit_len(".", 1LL)), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("/", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); _tr_str_release(_rt_t2061); _wr; });
#line 456 "src/resolver.tr"
                bool found_sub = false;
#line 457 "src/resolver.tr"
                long long si = 0LL;
#line 458 "src/resolver.tr"
                while ((si < self->search_paths->len)) {
#line 459 "src/resolver.tr"
                    if ((({ TrStr _at_t2062 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (List_TrStr_get(self->search_paths, si)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("/", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (sub)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".tr", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (file_exists(_at_t2062)); _tr_str_release(_at_t2062); _wr; }) || ({ TrStr _at_t2063 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (List_TrStr_get(self->search_paths, si)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("/", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (sub)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("/mod.tr", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (file_exists(_at_t2063)); _tr_str_release(_at_t2063); _wr; }))) {
#line 459 "src/resolver.tr"
                        found_sub = true;
                    }
#line 460 "src/resolver.tr"
                    si = (si + 1LL);
                }
#line 461 "src/resolver.tr"
                if ((!found_sub)) {
#line 462 "src/resolver.tr"
                    ({ __auto_type _ord_t2064 = (({ TrStr _tr_cl = (List_TrStr_get(parts, 0LL)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t2065 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t2064); TrStr _tr_cr = (List_TrStr_get(parts, 1LL)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": [N-7] Module '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t2066 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t2065); TrStr _tr_cr = (List_TrStr_get(parts, 2LL)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' has no symbol '", 17LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'.\n      FIX: check the spelling of '", 37LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (nm)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("', or the module it is imported from.", 37LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->import_errors, _ord_t2066); _tr_str_release(_ord_t2066); });
                }
                _tr_str_release(sub);
            }
            _tr_str_release(nm);
        }
#line 463 "src/resolver.tr"
        k = (k + 1LL);
        List_TrStr_free(parts);
    }
}

__attribute__((hot)) void ModuleResolver_resolve_file(ModuleResolver* self, TrStr path, bool is_root) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 469 "src/resolver.tr"
    if (_tr_dict_containsv(self->visited, path)) {
#line 469 "src/resolver.tr"
        return;
    }
#line 470 "src/resolver.tr"
    _tr_dict_setv(self->visited, path, true);
#line 472 "src/resolver.tr"
    TrStr source = read_file(path);
#line 473 "src/resolver.tr"
    if (_tr_str_eqv((source), (_tr_str_lit_len("", 0LL)))) {
#line 475 "src/resolver.tr"
        char* p_ptr = ((char*)(_tr_strz(path)));
#line 476 "src/resolver.tr"
        long long slen = 0LL;
#line 477 "src/resolver.tr"
        while ((((long long)(_TR_PTR_DEREF(_TR_PTR_OFF(p_ptr, slen)))) != 0LL)) {
#line 478 "src/resolver.tr"
            slen = (slen + 1LL);
        }
#line 479 "src/resolver.tr"
        bool has_tr = false;
#line 480 "src/resolver.tr"
        if ((slen >= 3LL)) {
#line 481 "src/resolver.tr"
            if ((((long long)(_TR_PTR_DEREF(_TR_PTR_OFF(p_ptr, (slen - 3LL))))) == 46LL)) {
#line 482 "src/resolver.tr"
                if ((((long long)(_TR_PTR_DEREF(_TR_PTR_OFF(p_ptr, (slen - 2LL))))) == 116LL)) {
#line 483 "src/resolver.tr"
                    if ((((long long)(_TR_PTR_DEREF(_TR_PTR_OFF(p_ptr, (slen - 1LL))))) == 114LL)) {
#line 484 "src/resolver.tr"
                        has_tr = true;
                    }
                }
            }
        }
#line 485 "src/resolver.tr"
        if ((!has_tr)) {
#line 486 "src/resolver.tr"
            TrStr _strtmp_t2068 = ({ TrStr _at_t2067 = (_tr_strx_concatv((path), (_tr_str_lit_len(".tr", 3LL)))); __auto_type _wr = (read_file(_at_t2067)); _tr_str_release(_at_t2067); _wr; });
            _tr_str_release(source);
            source = _strtmp_t2068;
        }
#line 487 "src/resolver.tr"
        if (_tr_str_eqv((source), (_tr_str_lit_len("", 0LL)))) {
#line 487 "src/resolver.tr"
            _tr_str_release(source);
            return;
        }
    }
#line 490 "src/resolver.tr"
    char* nul_p = ((char*)(_tr_strz(source)));
#line 491 "src/resolver.tr"
    long long nul_n = _tr_str_lenv((source));
#line 492 "src/resolver.tr"
    long long nul_at = (-1LL);
#line 493 "src/resolver.tr"
    long long nul_i = 0LL;
#line 494 "src/resolver.tr"
    while ((nul_i < nul_n)) {
#line 495 "src/resolver.tr"
        if ((((long long)(_TR_PTR_DEREF(_TR_PTR_OFF(nul_p, nul_i)))) == 0LL)) {
#line 496 "src/resolver.tr"
            nul_at = nul_i;
#line 497 "src/resolver.tr"
            break;
        }
#line 498 "src/resolver.tr"
        nul_i = (nul_i + 1LL);
    }
#line 499 "src/resolver.tr"
    if (((((nul_at < 0LL) && (_tr_file_size(_tr_strz(path)) > (nul_n + 0LL))) && (_tr_file_size(_tr_strz(path)) > 0LL)) && (nul_n < _tr_file_size(_tr_strz(path))))) {
#line 500 "src/resolver.tr"
        nul_at = nul_n;
    }
#line 501 "src/resolver.tr"
    if ((nul_at >= 0LL)) {
#line 502 "src/resolver.tr"
        self->parse_errors = (self->parse_errors + 1LL);
#line 503 "src/resolver.tr"
        ({ ({ TrStr _ps = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("error: [LEX-1] ", 15LL)), (path))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" contains a NUL byte (offset ", 29LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(nul_at)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("); source files must be text.", 29LL))); _tr_str_release(_tr_cl); _tr_cres; }); printf("%s", _tr_strz(_ps)); _tr_str_release(_ps); }); printf("\n"); });
#line 504 "src/resolver.tr"
        ({ printf("%s", _tr_strz(_tr_str_lit_len("  = help: remove the stray NUL (0x00) byte - it would silently truncate the rest of the file.", 93LL))); printf("\n"); });
#line 505 "src/resolver.tr"
        _tr_str_release(source);
        return;
    }
#line 512 "src/resolver.tr"
    bool file_trusted = (ModuleResolver__path_is_lib(self, path) || ModuleResolver__trust_pragma_honoured(self, path, source));
#line 513 "src/resolver.tr"
    if ((is_root && self->audit_root)) {
#line 513 "src/resolver.tr"
        file_trusted = false;
    }
#line 514 "src/resolver.tr"
    List_TrStr_append(self->loaded_paths, path);
#line 515 "src/resolver.tr"
    ({ TrStr _apt_t2069 = _tr_str_retain(self->current_mod); List_TrStr_append(self->loaded_mods, _apt_t2069); _tr_str_release(_apt_t2069); });
#line 516 "src/resolver.tr"
    List_bool_append(self->loaded_trusted, file_trusted);
#line 518 "src/resolver.tr"
    ({ TrStr _aet_t2070 = (_tr_strx_concatv((_tr_str_lit_len("parsing ", 8LL)), (path))); _tr_set_ice_ctx(_aet_t2070.data); _tr_str_release(_aet_t2070); });
#line 519 "src/resolver.tr"
    Lexer* lexer = Lexer_init(source);
#line 520 "src/resolver.tr"
    List_Token* tokens = Lexer_tokenize(lexer);
#line 521 "src/resolver.tr"
    ModuleResolver__dedupe_private_fns(self, tokens, path, is_root, file_trusted);
#line 522 "src/resolver.tr"
    Parser* parser = Parser_init(tokens, lexer->token_lines);
#line 523 "src/resolver.tr"
    TrStr _sfo_t2071 = parser->current_file;
    parser->current_file = _tr_str_retain(path);
    _tr_str_release(_sfo_t2071);
#line 524 "src/resolver.tr"
    { void* _cfn_t2073 = (void*)(((List_i64*)_tr_coll_retain(lexer->token_cols))); void* _cfo_t2073 = (void*)(parser->cols); parser->cols = (List_i64*)_cfn_t2073; _tr_ar_coll(_cfo_t2073, ({ static const _TrDropDesc _tdd_t2072 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2072; })); }
#line 525 "src/resolver.tr"
    TrStr _sfo_t2074 = parser->src_text;
    parser->src_text = _tr_str_retain(source);
    _tr_str_release(_sfo_t2074);
#line 526 "src/resolver.tr"
    Program* prog = Parser_parse_program(parser);
#line 527 "src/resolver.tr"
    self->parse_errors = (self->parse_errors + parser->error_count);
#line 528 "src/resolver.tr"
    long long pgi = 0LL;
#line 529 "src/resolver.tr"
    while ((pgi < parser->pub_globals->len)) {
#line 530 "src/resolver.tr"
        ({ TrStr _ord_t2075 = (({ TrStr _tr_cl = (_tr_strx_concatv((path), (_tr_str_lit_len("|", 1LL)))); TrStr _tr_cr = (List_TrStr_get(parser->pub_globals, pgi)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(self->pub_globals, _ord_t2075); _tr_str_release(_ord_t2075); });
#line 531 "src/resolver.tr"
        pgi = (pgi + 1LL);
    }
#line 532 "src/resolver.tr"
    long long tri = 0LL;
#line 533 "src/resolver.tr"
    while ((tri < parser->type_refs->len)) {
#line 534 "src/resolver.tr"
        ({ __auto_type _ord_t2076 = (((AstType*)List_ptr_get(parser->type_refs, tri))); List_ptr_append(self->type_refs, _ord_t2076); });
#line 535 "src/resolver.tr"
        tri = (tri + 1LL);
    }
#line 538 "src/resolver.tr"
    long long i = 0LL;
#line 539 "src/resolver.tr"
    while ((i < Program_len(prog))) {
#line 540 "src/resolver.tr"
        Decl* decl_ptr = Program_get(prog, i);
#line 541 "src/resolver.tr"
        __auto_type _t2077 = _TR_PTR_DEREF(decl_ptr);
        if (_t2077.tag == Decl_DImport) {
            __auto_type mod_path = _t2077.data.DImport.path;
__auto_type alias = _t2077.data.DImport.alias;
#line 544 "src/resolver.tr"
            long long im_dot = _tr_str_index_ofv((mod_path), (_tr_str_lit_len(".", 1LL)));
#line 545 "src/resolver.tr"
            TrStr im_head = _tr_str_retain(mod_path);
#line 546 "src/resolver.tr"
            if ((im_dot > 0LL)) {
#line 546 "src/resolver.tr"
                TrStr _strtmp_t2078 = _tr_str_slicev((mod_path), 0LL, im_dot);
                _tr_str_release(im_head);
                im_head = _strtmp_t2078;
            }
#line 547 "src/resolver.tr"
            _tr_dict_set_str(self->module_names, _tr_strz(im_head), _tr_str_box(_tr_str_retain(mod_path)));
#line 548 "src/resolver.tr"
            TrStr im_last = im_head;
#line 549 "src/resolver.tr"
            if ((im_dot > 0LL)) {
#line 550 "src/resolver.tr"
                List_TrStr* im_parts = _tr_str_splitv((mod_path), (_tr_str_lit_len(".", 1LL)));
#line 551 "src/resolver.tr"
                TrStr _strtmp_t2079 = List_TrStr_get(im_parts, (im_parts->len - 1LL));
                _tr_str_release(im_last);
                im_last = _strtmp_t2079;
                List_TrStr_free(im_parts);
            }
#line 552 "src/resolver.tr"
            _tr_dict_set_str(self->module_names, _tr_strz(im_last), _tr_str_box(_tr_str_retain(mod_path)));
#line 553 "src/resolver.tr"
            if ((!_tr_str_eqv((alias), (_tr_str_lit_len("", 0LL))))) {
#line 553 "src/resolver.tr"
                _tr_dict_set_str(self->module_names, _tr_strz(alias), _tr_str_box(_tr_str_retain(mod_path)));
            }
#line 554 "src/resolver.tr"
            ModuleResolver_resolve_module_path(self, mod_path);
#line 555 "src/resolver.tr"
            if ((!self->last_found)) {
#line 556 "src/resolver.tr"
                ({ TrStr _ord_t2080 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((path), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ModuleResolver__import_line(self, source, mod_path))))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": [N-7] Module '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (mod_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' was not found.\n      FIX: check the module path (dots for directories), or add its directory to TAURARO_PATH.", 111LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->import_errors, _ord_t2080); _tr_str_release(_ord_t2080); });
            }
            /* pass */
            _tr_str_release(im_last);
        } else if (_t2077.tag == Decl_DFromImport) {
            __auto_type mod_path = _t2077.data.DFromImport.path;
__auto_type items = _t2077.data.DFromImport.items;
#line 558 "src/resolver.tr"
            ModuleResolver_resolve_module_path(self, mod_path);
#line 559 "src/resolver.tr"
            if ((!self->last_found)) {
#line 560 "src/resolver.tr"
                ({ TrStr _ord_t2081 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((path), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ModuleResolver__import_line(self, source, mod_path))))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": [N-7] Module '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (mod_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' was not found.\n      FIX: check the module path (dots for directories), or add its directory to TAURARO_PATH.", 111LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->import_errors, _ord_t2081); _tr_str_release(_ord_t2081); });
            } else {
#line 562 "src/resolver.tr"
                long long ii = 0LL;
#line 563 "src/resolver.tr"
                while ((ii < items->len)) {
#line 564 "src/resolver.tr"
                    ({ __auto_type _ord_t2082 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((path), (_tr_str_lit_len("|", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ModuleResolver__import_line(self, source, mod_path))))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("|", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (mod_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("|", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t2083 = (({ TrStr _tr_cl = (_ord_t2082); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (((ImportItem*)List_ptr_get(items, ii))->name)); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->pending_syms, _ord_t2083); _tr_str_release(_ord_t2083); });
#line 565 "src/resolver.tr"
                    ii = (ii + 1LL);
                }
            }
        } else if (1) {
            __auto_type _ = _t2077;
#line 575 "src/resolver.tr"
            if (file_trusted) {
#line 576 "src/resolver.tr"
                ModuleResolver__mark_decl_lib(self, decl_ptr);
            }
#line 579 "src/resolver.tr"
            if ((file_trusted || ModuleResolver__contains(self, source, _tr_str_lit_len("# tauraro-cpp-shim:", 19LL)))) {
#line 580 "src/resolver.tr"
                __auto_type _t2084 = _TR_PTR_DEREF(decl_ptr);
                if (_t2084.tag == Decl_DExtern) {
                    __auto_type efs = _t2084.data.DExtern.functions;
#line 582 "src/resolver.tr"
                    { /* unsafe block */
#line 582 "src/resolver.tr"
                        (_TR_PTR_DEREF(decl_ptr) = Decl_ctor_DExtern(_tr_str_lit_len("tauraro", 7LL), efs));
                    }
                } else if (1) {
                    __auto_type _ = _t2084;
                    /* pass */
                }
            }
#line 584 "src/resolver.tr"
            List_ptr_append(self->all_decls, decl_ptr);
#line 585 "src/resolver.tr"
            ({ TrStr _apt_t2085 = _tr_str_retain(self->current_mod); List_TrStr_append(self->all_decl_modules, _apt_t2085); _tr_str_release(_apt_t2085); });
        }
#line 586 "src/resolver.tr"
        i = (i + 1LL);
    }
    _tr_str_release(source);
    _tr_obj_release(lexer, _trdrop_Lexer);
    _tr_obj_release(parser, _trdrop_Parser);
    _tr_obj_release(prog, _trdrop_Program);
    List_Token_free(tokens);
}

__attribute__((hot)) void ModuleResolver__dedupe_private_fns(ModuleResolver* self, List_Token* tokens, TrStr path, bool is_root, bool trusted) {
#line 595 "src/resolver.tr"
    bool exempt = (((is_root || trusted) || ModuleResolver__contains(self, path, _tr_str_lit_len("core/", 5LL))) || ModuleResolver__contains(self, path, _tr_str_lit_len("core\\", 5LL)));
#line 596 "src/resolver.tr"
    TrMap* renames = _tr_dict_new(8LL);
#line 597 "src/resolver.tr"
    long long depth = 0LL;
#line 598 "src/resolver.tr"
    long long i = 0LL;
#line 599 "src/resolver.tr"
    while ((i < tokens->len)) {
#line 600 "src/resolver.tr"
        long long nxt = 0LL;
#line 601 "src/resolver.tr"
        __auto_type _t2088 = List_Token_get(tokens, i);
        if (_t2088.tag == Token_Indent) {
            depth = (depth + 1LL);
        } else if (_t2088.tag == Token_Dedent) {
            depth = (depth - 1LL);
        } else if (_t2088.tag == Token_KwDef) {
#line 605 "src/resolver.tr"
            if (((depth == 0LL) && ((i + 1LL) < tokens->len))) {
#line 606 "src/resolver.tr"
                bool is_pub = false;
#line 607 "src/resolver.tr"
                if ((i > 0LL)) {
#line 608 "src/resolver.tr"
                    __auto_type _t2089 = List_Token_get(tokens, (i - 1LL));
                    if (_t2089.tag == Token_KwPub) {
                        is_pub = true;
                    } else if (1) {
                        __auto_type _ = _t2089;
                        /* pass */
                    }
                }
#line 611 "src/resolver.tr"
                if ((!is_pub)) {
#line 612 "src/resolver.tr"
                    __auto_type _t2090 = List_Token_get(tokens, (i + 1LL));
                    if (_t2090.tag == Token_Ident) {
                        __auto_type nm = _t2090.data.Ident.name;
#line 614 "src/resolver.tr"
                        if (((!_tr_str_eqv((nm), (_tr_str_lit_len("main", 4LL)))) && (!_tr_str_starts_withv((nm), (_tr_str_lit_len("_tr", 3LL)))))) {
#line 615 "src/resolver.tr"
                            if (_tr_dict_containsv(self->fn_owner, nm)) {
#line 616 "src/resolver.tr"
                                if ((({ TrStr _cmpa_t2091 = (_tr_str_retain(_tr_str_unbox(_tr_dict_getv(self->fn_owner, nm)))); TrStr _cmpb_t2092 = (path); _Bool _cmpr_t2093 = !_tr_str_eqv(_cmpa_t2091, _cmpb_t2092); _tr_str_release(_cmpa_t2091); _cmpr_t2093; }) && (!exempt))) {
#line 617 "src/resolver.tr"
                                    ({ TrStr _dvt_t2094 = (({ TrStr _tr_cl = (_tr_strx_concatv((nm), (_tr_str_lit_len("__", 2LL)))); TrStr _tr_cr = (ModuleResolver__path_tag(self, path)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _tr_dict_set_str(renames, _tr_strz(nm), _tr_str_box(_tr_str_retain(_dvt_t2094))); _tr_str_release(_dvt_t2094); });
                                }
                            } else {
#line 619 "src/resolver.tr"
                                _tr_dict_set_str(self->fn_owner, _tr_strz(nm), _tr_str_box(_tr_str_retain(path)));
                            }
                        }
                    } else if (1) {
                        __auto_type _ = _t2090;
                        /* pass */
                    }
                }
            }
        } else if (1) {
            __auto_type _ = _t2088;
            /* pass */
        }
#line 622 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 623 "src/resolver.tr"
    if ((((long long)renames->len) == 0LL)) {
#line 623 "src/resolver.tr"
        _tr_drop_val((void*)(renames), ({ static const _TrDropDesc _tdd_t2095 = {_TR_DK_STRBOX, 0, 0}; static const _TrDropDesc _tdd_t2096 = {_TR_DK_DICT, &_tdd_t2095, 0}; &_tdd_t2096; }));
        return;
    }
#line 624 "src/resolver.tr"
    depth = 0LL;
#line 625 "src/resolver.tr"
    i = 0LL;
#line 626 "src/resolver.tr"
    while ((i < tokens->len)) {
#line 627 "src/resolver.tr"
        Token tk = List_Token_get(tokens, i);
#line 628 "src/resolver.tr"
        __auto_type _t2097 = tk;
        if (_t2097.tag == Token_Indent) {
            depth = (depth + 1LL);
        } else if (_t2097.tag == Token_Dedent) {
            depth = (depth - 1LL);
        } else if (_t2097.tag == Token_Ident) {
            __auto_type nm = _t2097.data.Ident.name;
#line 632 "src/resolver.tr"
            if (_tr_dict_containsv(renames, nm)) {
#line 633 "src/resolver.tr"
                bool prev_dot = false;
#line 634 "src/resolver.tr"
                bool prev_def = false;
#line 635 "src/resolver.tr"
                bool prev_open = false;
#line 636 "src/resolver.tr"
                if ((i > 0LL)) {
#line 637 "src/resolver.tr"
                    __auto_type _t2098 = List_Token_get(tokens, (i - 1LL));
                    if (_t2098.tag == Token_Dot) {
                        prev_dot = true;
                    } else if (_t2098.tag == Token_KwDef) {
                        prev_def = true;
                    } else if (_t2098.tag == Token_LParen) {
                        prev_open = true;
                    } else if (_t2098.tag == Token_Comma) {
                        prev_open = true;
                    } else if (1) {
                        __auto_type _ = _t2098;
                        /* pass */
                    }
                }
#line 643 "src/resolver.tr"
                bool next_call = false;
#line 644 "src/resolver.tr"
                bool next_arg_end = false;
#line 645 "src/resolver.tr"
                if (((i + 1LL) < tokens->len)) {
#line 646 "src/resolver.tr"
                    __auto_type _t2099 = List_Token_get(tokens, (i + 1LL));
                    if (_t2099.tag == Token_LParen) {
                        next_call = true;
                    } else if (_t2099.tag == Token_Comma) {
                        next_arg_end = true;
                    } else if (_t2099.tag == Token_RParen) {
                        next_arg_end = true;
                    } else if (1) {
                        __auto_type _ = _t2099;
                        /* pass */
                    }
                }
#line 651 "src/resolver.tr"
                bool hit = false;
#line 652 "src/resolver.tr"
                if ((!prev_dot)) {
#line 653 "src/resolver.tr"
                    if (prev_def) {
#line 654 "src/resolver.tr"
                        hit = ((depth == 0LL) && next_call);
                    } else if (next_call) {
#line 656 "src/resolver.tr"
                        hit = true;
                    } else if ((prev_open && next_arg_end)) {
#line 658 "src/resolver.tr"
                        hit = true;
                    }
                }
#line 659 "src/resolver.tr"
                if (hit) {
#line 659 "src/resolver.tr"
                    ({ TrStr _at_t2100 = (_tr_str_retain(_tr_str_unbox(_tr_dict_getv(renames, nm)))); List_Token_set_owned(tokens, (long long)(i), Token_ctor_Ident(_at_t2100)); _tr_str_release(_at_t2100); });
                }
            }
        } else if (1) {
            __auto_type _ = _t2097;
            /* pass */
        }
#line 661 "src/resolver.tr"
        i = (i + 1LL);
    }
    _tr_drop_val((void*)(renames), ({ static const _TrDropDesc _tdd_t2101 = {_TR_DK_STRBOX, 0, 0}; static const _TrDropDesc _tdd_t2102 = {_TR_DK_DICT, &_tdd_t2101, 0}; &_tdd_t2102; }));
}

__attribute__((hot)) TrStr ModuleResolver__path_tag(ModuleResolver* self, TrStr path) {
#line 665 "src/resolver.tr"
    StringBuilder* sb = StringBuilder_init((_tr_str_lenv((path)) + 1LL));
#line 666 "src/resolver.tr"
    long long i = 0LL;
#line 667 "src/resolver.tr"
    while ((i < _tr_str_lenv((path)))) {
#line 668 "src/resolver.tr"
        long long c = _tr_str_char_at_codev((path), i);
#line 669 "src/resolver.tr"
        if (((((c >= 48LL) && (c <= 57LL)) || ((c >= 65LL) && (c <= 90LL))) || ((c >= 97LL) && (c <= 122LL)))) {
#line 670 "src/resolver.tr"
            StringBuilder_append_char(sb, c);
        } else {
#line 672 "src/resolver.tr"
            StringBuilder_append_char(sb, 95LL);
        }
#line 673 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 674 "src/resolver.tr"
    TrStr out = StringBuilder_to_owned(sb);
#line 675 "src/resolver.tr"
    StringBuilder__tr_fn_free(sb);
#line 676 "src/resolver.tr"
    TrStr _trret196 = out;
    /* pass */
    return _trret196;
}

__attribute__((hot)) bool ModuleResolver__path_is_lib(ModuleResolver* self, TrStr path) {
#line 684 "src/resolver.tr"
    return ModuleResolver__under_tauraro_dir(self, path, _tr_str_lit_len("std", 3LL));
}

__attribute__((hot)) bool ModuleResolver__under_tauraro_dir(ModuleResolver* self, TrStr path, TrStr seg) {
#line 688 "src/resolver.tr"
    long long n = _tr_str_lenv((path));
#line 689 "src/resolver.tr"
    long long start = 0LL;
#line 690 "src/resolver.tr"
    long long i = 0LL;
#line 691 "src/resolver.tr"
    while ((i < n)) {
#line 692 "src/resolver.tr"
        long long c = _tr_str_char_at_codev((path), i);
#line 693 "src/resolver.tr"
        if (((c == 47LL) || (c == 92LL))) {
#line 694 "src/resolver.tr"
            if (((i > start) && ({ TrStr _cmpa_t2103 = (_tr_str_slicev((path), start, i)); TrStr _cmpb_t2104 = (seg); _Bool _cmpr_t2105 = _tr_str_eqv(_cmpa_t2103, _cmpb_t2104); _tr_str_release(_cmpa_t2103); _cmpr_t2105; }))) {
#line 695 "src/resolver.tr"
                TrStr parent = _tr_str_lit_len(".", 1LL);
#line 696 "src/resolver.tr"
                if ((start > 0LL)) {
#line 696 "src/resolver.tr"
                    TrStr _strtmp_t2106 = _tr_str_slicev((path), 0LL, (start - 1LL));
                    _tr_str_release(parent);
                    parent = _strtmp_t2106;
                }
#line 697 "src/resolver.tr"
                if (ModuleResolver__is_tauraro_root(self, parent)) {
#line 697 "src/resolver.tr"
                    _tr_str_release(parent);
                    return true;
                }
                _tr_str_release(parent);
            }
#line 698 "src/resolver.tr"
            start = (i + 1LL);
        }
#line 699 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 700 "src/resolver.tr"
    return false;
}

__attribute__((hot)) bool ModuleResolver__is_tauraro_root(ModuleResolver* self, TrStr dir) {
#line 703 "src/resolver.tr"
    if (_tr_dict_containsv(self->root_cache, dir)) {
#line 703 "src/resolver.tr"
        return ((bool)(uintptr_t)_tr_dict_getv(self->root_cache, dir));
    }
#line 704 "src/resolver.tr"
    bool ok = ({ TrStr _at_t2107 = (_tr_strx_concatv((dir), (_tr_str_lit_len("/runtime/tauraro_rt.h", 21LL)))); __auto_type _wr = (file_exists(_at_t2107)); _tr_str_release(_at_t2107); _wr; });
#line 705 "src/resolver.tr"
    _tr_dict_setv(self->root_cache, dir, ok);
#line 706 "src/resolver.tr"
    return ok;
}

__attribute__((hot)) bool ModuleResolver__trust_pragma_honoured(ModuleResolver* self, TrStr path, TrStr source) {
#line 713 "src/resolver.tr"
    if ((!ModuleResolver__source_is_trusted(self, source))) {
#line 713 "src/resolver.tr"
        return false;
    }
#line 714 "src/resolver.tr"
    if (((ModuleResolver__path_is_lib(self, path) || ModuleResolver__under_tauraro_dir(self, path, _tr_str_lit_len("src", 3LL))) || ModuleResolver__under_tauraro_dir(self, path, _tr_str_lit_len("tools", 5LL)))) {
#line 714 "src/resolver.tr"
        return true;
    }
#line 715 "src/resolver.tr"
    TrStr base = ModuleResolver_base_of_path(self, path);
#line 716 "src/resolver.tr"
    if (_tr_str_ends_withv((base), (_tr_str_lit_len(".tr", 3LL)))) {
#line 716 "src/resolver.tr"
        TrStr _strtmp_t2108 = _tr_str_slicev((base), 0LL, (_tr_str_lenv((base)) - 3LL));
        _tr_str_release(base);
        base = _strtmp_t2108;
    }
#line 717 "src/resolver.tr"
    TrStr noext = _tr_str_retain(path);
#line 718 "src/resolver.tr"
    if (_tr_str_ends_withv((noext), (_tr_str_lit_len(".tr", 3LL)))) {
#line 718 "src/resolver.tr"
        TrStr _strtmp_t2109 = _tr_str_slicev((noext), 0LL, (_tr_str_lenv((noext)) - 3LL));
        _tr_str_release(noext);
        noext = _strtmp_t2109;
    }
#line 719 "src/resolver.tr"
    long long ai = 0LL;
#line 720 "src/resolver.tr"
    while ((ai < self->allow_trusted->len)) {
#line 721 "src/resolver.tr"
        TrStr want = List_TrStr_get(self->allow_trusted, ai);
#line 722 "src/resolver.tr"
        if ((((_tr_str_eqv((want), (path)) || _tr_str_eqv((want), (noext))) || ((!_tr_str_eqv((self->current_mod), (_tr_str_lit_len("", 0LL)))) && _tr_str_eqv((want), (self->current_mod)))) || (_tr_str_eqv((self->current_mod), (_tr_str_lit_len("", 0LL))) && _tr_str_eqv((want), (base))))) {
#line 723 "src/resolver.tr"
            List_bool_set(self->allow_used, ai, true);
#line 724 "src/resolver.tr"
            ({ TrStr _at_t2110 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("module '", 8LL)), (want))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' (", 3LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(") is trusted by --allow-trusted: its raw-pointer code is exempt from [P-2] and from the --strict checks.", 104LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->trust_notes, _at_t2110); _tr_str_release(_at_t2110); });
#line 725 "src/resolver.tr"
            _tr_str_release(base);
            _tr_str_release(noext);
            _tr_str_release(want);
            return true;
        }
#line 726 "src/resolver.tr"
        ai = (ai + 1LL);
        _tr_str_release(want);
    }
#line 727 "src/resolver.tr"
    long long tl = ModuleResolver__line_of(self, source, _tr_str_lit_len("@trusted", 8LL));
#line 728 "src/resolver.tr"
    ({ __auto_type _ord_t2111 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((path), (_tr_str_lit_len(":", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(tl)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": [U-2] the `# @trusted` pragma of this module is ignored: only the standard library and the compiler's own modules may declare themselves trusted, so its raw-pointer code is still checked ([P-2], and the --strict checks).\n      FIX: put raw-pointer operations in `unsafe:` blocks, or vouch for the module explicitly with `--allow-trusted=", 339LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t2112 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t2111); TrStr _tr_cr = (ModuleResolver__mod_label(self, path)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("`.", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(self->trust_warnings, _ord_t2112); _tr_str_release(_ord_t2112); });
#line 729 "src/resolver.tr"
    _tr_str_release(base);
    _tr_str_release(noext);
    return false;
}

__attribute__((hot)) TrStr ModuleResolver__mod_label(ModuleResolver* self, TrStr path) {
#line 732 "src/resolver.tr"
    if ((!_tr_str_eqv((self->current_mod), (_tr_str_lit_len("", 0LL))))) {
#line 732 "src/resolver.tr"
        return _tr_str_retain(self->current_mod);
    }
#line 733 "src/resolver.tr"
    TrStr base = ModuleResolver_base_of_path(self, path);
#line 734 "src/resolver.tr"
    if (_tr_str_ends_withv((base), (_tr_str_lit_len(".tr", 3LL)))) {
#line 734 "src/resolver.tr"
        TrStr _strtmp_t2113 = _tr_str_slicev((base), 0LL, (_tr_str_lenv((base)) - 3LL));
        _tr_str_release(base);
        base = _strtmp_t2113;
    }
#line 735 "src/resolver.tr"
    TrStr _trret197 = base;
    /* pass */
    return _trret197;
}

__attribute__((hot)) long long ModuleResolver__line_of(ModuleResolver* self, TrStr source, TrStr needle) {
#line 739 "src/resolver.tr"
    long long at = _tr_str_index_ofv((source), (needle));
#line 740 "src/resolver.tr"
    if ((at < 0LL)) {
#line 740 "src/resolver.tr"
        return 1LL;
    }
#line 741 "src/resolver.tr"
    long long ln = 1LL;
#line 742 "src/resolver.tr"
    long long i = 0LL;
#line 743 "src/resolver.tr"
    while ((i < at)) {
#line 744 "src/resolver.tr"
        if ((_tr_str_char_at_codev((source), i) == 10LL)) {
#line 744 "src/resolver.tr"
            ln = (ln + 1LL);
        }
#line 745 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 746 "src/resolver.tr"
    return ln;
}

__attribute__((hot)) bool ModuleResolver__source_is_trusted(ModuleResolver* self, TrStr source) {
#line 750 "src/resolver.tr"
    long long n = _tr_str_lenv((source));
#line 751 "src/resolver.tr"
    long long lim = 400LL;
#line 752 "src/resolver.tr"
    if ((n < lim)) {
#line 752 "src/resolver.tr"
        lim = n;
    }
#line 753 "src/resolver.tr"
    if ((lim <= 0LL)) {
#line 753 "src/resolver.tr"
        return false;
    }
#line 754 "src/resolver.tr"
    return ({ TrStr _at_t2114 = (_tr_str_slicev((source), 0LL, lim)); __auto_type _wr = (ModuleResolver__contains(self, _at_t2114, _tr_str_lit_len("@trusted", 8LL))); _tr_str_release(_at_t2114); _wr; });
}

__attribute__((hot)) bool ModuleResolver__contains(ModuleResolver* self, TrStr hay, TrStr needle) {
#line 757 "src/resolver.tr"
    long long hl = _tr_str_lenv((hay));
#line 758 "src/resolver.tr"
    long long nl = _tr_str_lenv((needle));
#line 759 "src/resolver.tr"
    if (((nl == 0LL) || (nl > hl))) {
#line 759 "src/resolver.tr"
        return false;
    }
#line 760 "src/resolver.tr"
    long long i = 0LL;
#line 761 "src/resolver.tr"
    while (((i + nl) <= hl)) {
#line 762 "src/resolver.tr"
        if (({ TrStr _cmpa_t2115 = (_tr_str_slicev((hay), i, (i + nl))); TrStr _cmpb_t2116 = (needle); _Bool _cmpr_t2117 = _tr_str_eqv(_cmpa_t2115, _cmpb_t2116); _tr_str_release(_cmpa_t2115); _cmpr_t2117; })) {
#line 762 "src/resolver.tr"
            return true;
        }
#line 763 "src/resolver.tr"
        i = (i + 1LL);
    }
#line 764 "src/resolver.tr"
    return false;
}

__attribute__((hot)) void ModuleResolver__mark_decl_lib(ModuleResolver* self, Decl* dp) {
#line 768 "src/resolver.tr"
    if ((((unsigned long long)(intptr_t)(dp)) == ((unsigned long long)(0LL)))) {
#line 768 "src/resolver.tr"
        return;
    }
#line 769 "src/resolver.tr"
    __auto_type _t2118 = _TR_PTR_DEREF(dp);
    if (_t2118.tag == Decl_DFunction) {
        __auto_type f = _t2118.data.DFunction.func;
        f->is_lib = true;
    } else if (_t2118.tag == Decl_DClass) {
        __auto_type c = _t2118.data.DClass.cls;
        ModuleResolver__mark_methods_lib(self, c);
    } else if (_t2118.tag == Decl_DActor) {
        __auto_type c = _t2118.data.DActor.cls;
        ModuleResolver__mark_methods_lib(self, c);
    } else if (_t2118.tag == Decl_DExtend) {
        __auto_type ms = _t2118.data.DExtend.methods;
#line 774 "src/resolver.tr"
        long long i = 0LL;
#line 775 "src/resolver.tr"
        while ((i < ms->len)) {
#line 776 "src/resolver.tr"
            ((FunctionDef*)List_ptr_get(ms, i))->is_lib = true;
#line 777 "src/resolver.tr"
            i = (i + 1LL);
        }
    } else if (1) {
        __auto_type _ = _t2118;
        /* pass */
    }
}

__attribute__((hot)) void ModuleResolver__mark_methods_lib(ModuleResolver* self, ClassDef* c) {
#line 781 "src/resolver.tr"
    long long i = 0LL;
#line 782 "src/resolver.tr"
    while ((i < c->methods->len)) {
#line 783 "src/resolver.tr"
        ((FunctionDef*)List_ptr_get(c->methods, i))->is_lib = true;
#line 784 "src/resolver.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void ModuleResolver_resolve_recursive(ModuleResolver* self, TrStr path) {
#line 788 "src/resolver.tr"
    ModuleResolver_resolve_file(self, path, false);
}

__attribute__((hot)) void ModuleResolver_resolve_module_path(ModuleResolver* self, TrStr mod_path) {
#line 798 "src/resolver.tr"
    long long n = 0LL;
#line 799 "src/resolver.tr"
    char* p = ((char*)(_tr_strz(mod_path)));
#line 800 "src/resolver.tr"
    while ((((long long)(_TR_PTR_DEREF(_TR_PTR_OFF(p, n)))) != 0LL)) {
#line 800 "src/resolver.tr"
        n = (n + 1LL);
    }
#line 801 "src/resolver.tr"
    TrStr dir_path = _tr_str_slicev((mod_path), 0LL, n);
#line 802 "src/resolver.tr"
    char* bp = ((char*)(_tr_strz(dir_path)));
#line 803 "src/resolver.tr"
    long long j = 0LL;
#line 804 "src/resolver.tr"
    while ((j < n)) {
#line 805 "src/resolver.tr"
        if ((((long long)(_TR_PTR_DEREF(_TR_PTR_OFF(bp, j)))) == 46LL)) {
#line 806 "src/resolver.tr"
            { /* unsafe block */
#line 806 "src/resolver.tr"
                (_TR_PTR_DEREF(_TR_PTR_OFF(bp, j)) = ((char)(47LL)));
            }
        }
#line 807 "src/resolver.tr"
        j = (j + 1LL);
    }
#line 810 "src/resolver.tr"
    TrStr saved_mod = _tr_str_retain(self->current_mod);
#line 811 "src/resolver.tr"
    TrStr _sfo_t2119 = self->current_mod;
    self->current_mod = _tr_str_retain(mod_path);
    _tr_str_release(_sfo_t2119);
#line 814 "src/resolver.tr"
    long long sidx = 0LL;
#line 815 "src/resolver.tr"
    while ((sidx < self->search_paths->len)) {
#line 816 "src/resolver.tr"
        TrStr base = List_TrStr_get(self->search_paths, sidx);
#line 819 "src/resolver.tr"
        TrStr pkg_path = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((base), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (dir_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("/mod.tr", 7LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 820 "src/resolver.tr"
        if (file_exists(pkg_path)) {
#line 827 "src/resolver.tr"
            ({ TrStr _at_t2120 = (({ TrStr _tr_cl = (_tr_strx_concatv((base), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (dir_path)); _tr_str_release(_tr_cl); _tr_cres; })); ModuleResolver_add_search_path(self, _at_t2120); _tr_str_release(_at_t2120); });
#line 828 "src/resolver.tr"
            ({ TrStr _at_t2121 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((base), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (dir_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("/src", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); ModuleResolver_add_search_path(self, _at_t2121); _tr_str_release(_at_t2121); });
#line 829 "src/resolver.tr"
            __auto_type already = _tr_dict_containsv(self->visited, pkg_path);
#line 830 "src/resolver.tr"
            ModuleResolver_resolve_file(self, pkg_path, false);
#line 831 "src/resolver.tr"
            if ((!already)) {
#line 832 "src/resolver.tr"
                List_TrStr_append(self->mod_dot_paths, mod_path);
#line 833 "src/resolver.tr"
                List_TrStr_append(self->mod_file_paths, pkg_path);
            }
#line 834 "src/resolver.tr"
            TrStr _sfo_t2122 = self->current_mod;
            self->current_mod = _tr_str_retain(saved_mod);
            _tr_str_release(_sfo_t2122);
#line 835 "src/resolver.tr"
            self->last_found = true;
#line 836 "src/resolver.tr"
            _tr_str_release(dir_path);
            _tr_str_release(saved_mod);
            _tr_str_release(base);
            _tr_str_release(pkg_path);
            return;
        }
#line 839 "src/resolver.tr"
        TrStr flat_path = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((base), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (dir_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".tr", 3LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 840 "src/resolver.tr"
        if (file_exists(flat_path)) {
#line 841 "src/resolver.tr"
            __auto_type already = _tr_dict_containsv(self->visited, flat_path);
#line 842 "src/resolver.tr"
            ModuleResolver_resolve_file(self, flat_path, false);
#line 843 "src/resolver.tr"
            if ((!already)) {
#line 844 "src/resolver.tr"
                List_TrStr_append(self->mod_dot_paths, mod_path);
#line 845 "src/resolver.tr"
                List_TrStr_append(self->mod_file_paths, flat_path);
            }
#line 846 "src/resolver.tr"
            TrStr _sfo_t2123 = self->current_mod;
            self->current_mod = _tr_str_retain(saved_mod);
            _tr_str_release(_sfo_t2123);
#line 847 "src/resolver.tr"
            self->last_found = true;
#line 848 "src/resolver.tr"
            _tr_str_release(dir_path);
            _tr_str_release(saved_mod);
            _tr_str_release(base);
            _tr_str_release(pkg_path);
            _tr_str_release(flat_path);
            return;
        }
#line 856 "src/resolver.tr"
        TrStr pkg_src_path = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((base), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (dir_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("/src/", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cr = (ModuleResolver_base_of_path(self, dir_path)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".tr", 3LL))); _tr_str_release(_tr_cl); _tr_cres; });
#line 857 "src/resolver.tr"
        if (file_exists(pkg_src_path)) {
#line 863 "src/resolver.tr"
            ({ TrStr _at_t2124 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((base), (_tr_str_lit_len("/", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (dir_path)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("/src", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); ModuleResolver_add_search_path(self, _at_t2124); _tr_str_release(_at_t2124); });
#line 864 "src/resolver.tr"
            __auto_type already3 = _tr_dict_containsv(self->visited, pkg_src_path);
#line 865 "src/resolver.tr"
            ModuleResolver_resolve_file(self, pkg_src_path, false);
#line 866 "src/resolver.tr"
            if ((!already3)) {
#line 867 "src/resolver.tr"
                List_TrStr_append(self->mod_dot_paths, mod_path);
#line 868 "src/resolver.tr"
                List_TrStr_append(self->mod_file_paths, pkg_src_path);
            }
#line 869 "src/resolver.tr"
            TrStr _sfo_t2125 = self->current_mod;
            self->current_mod = _tr_str_retain(saved_mod);
            _tr_str_release(_sfo_t2125);
#line 870 "src/resolver.tr"
            self->last_found = true;
#line 871 "src/resolver.tr"
            _tr_str_release(dir_path);
            _tr_str_release(saved_mod);
            _tr_str_release(base);
            _tr_str_release(pkg_path);
            _tr_str_release(flat_path);
            _tr_str_release(pkg_src_path);
            return;
        }
#line 873 "src/resolver.tr"
        sidx = (sidx + 1LL);
        _tr_str_release(base);
        _tr_str_release(pkg_path);
        _tr_str_release(flat_path);
        _tr_str_release(pkg_src_path);
    }
#line 875 "src/resolver.tr"
    TrStr _sfo_t2126 = self->current_mod;
    self->current_mod = _tr_str_retain(saved_mod);
    _tr_str_release(_sfo_t2126);
#line 876 "src/resolver.tr"
    self->last_found = false;
    _tr_str_release(dir_path);
    _tr_str_release(saved_mod);
}

__attribute__((hot)) bool decl_is_pub(Decl d) {
#line 38 "src/resolver.tr"
    __auto_type _t2127 = d;
    if (_t2127.tag == Decl_DFunction) {
        __auto_type f = _t2127.data.DFunction.func;
#line 40 "src/resolver.tr"
        bool _trret188 = f->is_public;
        return _trret188;
    } else if (_t2127.tag == Decl_DClass) {
        __auto_type c = _t2127.data.DClass.cls;
#line 42 "src/resolver.tr"
        bool _trret189 = c->is_public;
        return _trret189;
    } else if (_t2127.tag == Decl_DEnum) {
        __auto_type e = _t2127.data.DEnum.enm;
#line 44 "src/resolver.tr"
        bool _trret190 = e->is_public;
        return _trret190;
    } else if (_t2127.tag == Decl_DInterface) {
        __auto_type i = _t2127.data.DInterface.iface;
#line 46 "src/resolver.tr"
        bool _trret191 = i->is_public;
        return _trret191;
    } else if (_t2127.tag == Decl_DActor) {
        __auto_type c = _t2127.data.DActor.cls;
#line 48 "src/resolver.tr"
        bool _trret192 = c->is_public;
        return _trret192;
    } else if (_t2127.tag == Decl_DExtern) {
        __auto_type abi = _t2127.data.DExtern.abi;
__auto_type funcs = _t2127.data.DExtern.functions;
#line 50 "src/resolver.tr"
        return true;
    } else if (_t2127.tag == Decl_DExtend) {
        __auto_type target = _t2127.data.DExtend.target;
__auto_type methods = _t2127.data.DExtend.methods;
#line 52 "src/resolver.tr"
        return true;
    } else if (_t2127.tag == Decl_DDecoratorDef) {
        __auto_type f = _t2127.data.DDecoratorDef.func;
#line 54 "src/resolver.tr"
        bool _trret193 = f->is_public;
        return _trret193;
    } else if (1) {
        __auto_type _ = _t2127;
#line 56 "src/resolver.tr"
        return false;
    }
}

