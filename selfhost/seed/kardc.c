#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
typedef struct { int _unused; } kd_allocator;
static void kd_print(long long v) { printf("%lld\n", v); }
static void kd_print_f64(double x) { printf("%g\n", x); }
_Noreturn void kd_unreachable(void) { fputs("reached unreachable code\n", stderr); exit(101); }
static int kd_argc_v = 0;
static char **kd_argv_v = 0;

typedef struct { uint8_t *ptr; uintptr_t len; } kd_slice_uint8_t;
static inline uint8_t kd_slice_uint8_t_get(kd_slice_uint8_t s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr[i]; }
static inline uint8_t *kd_slice_uint8_t_at(kd_slice_uint8_t s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr + i; }
static inline kd_slice_uint8_t kd_slice_uint8_t_alloc(uintptr_t n) { kd_slice_uint8_t s; s.ptr = malloc(n * sizeof(uint8_t)); if (!s.ptr && n != 0) { fputs("panic: out of memory\n", stderr); exit(101); } s.len = n; return s; }
typedef struct { kd_slice_uint8_t kd_buf; uintptr_t kd_count; } kd_struct_StrBuilder;
typedef struct { uint64_t *ptr; uintptr_t len; } kd_slice_uint64_t;
static inline uint64_t kd_slice_uint64_t_get(kd_slice_uint64_t s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr[i]; }
static inline uint64_t *kd_slice_uint64_t_at(kd_slice_uint64_t s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr + i; }
static inline kd_slice_uint64_t kd_slice_uint64_t_alloc(uintptr_t n) { kd_slice_uint64_t s; s.ptr = malloc(n * sizeof(uint64_t)); if (!s.ptr && n != 0) { fputs("panic: out of memory\n", stderr); exit(101); } s.len = n; return s; }
typedef struct { kd_slice_uint64_t kd_words; uintptr_t kd_nbits; } kd_struct_BitSet;
typedef struct { uint64_t kd_state; } kd_struct_Rng;
typedef struct { uint32_t kd_state; } kd_struct_Crc32;
typedef struct { uintptr_t kd_off; uintptr_t kd_len; } kd_struct_SpanPair;
typedef struct { kd_slice_uint8_t kd_src; uint8_t kd_sep; uintptr_t kd_pos; uintptr_t kd_cur_off; uintptr_t kd_cur_len; bool kd_done; } kd_struct_Splitter;
typedef struct { kd_slice_uint8_t kd_src; kd_slice_uint8_t kd_sep; uintptr_t kd_pos; uintptr_t kd_cur_off; uintptr_t kd_cur_len; bool kd_done; } kd_struct_StrSplitter;
typedef struct { uint8_t kd_kind; double kd_num; uintptr_t kd_str_off; uintptr_t kd_str_len; uintptr_t kd_key_off; uintptr_t kd_key_len; int32_t kd_first_child; int32_t kd_last_child; int32_t kd_next_sibling; int32_t kd_child_count; } kd_struct_JsonNode;
typedef struct { kd_struct_JsonNode *ptr; uintptr_t len; } kd_slice_struct_JsonNode;
static inline kd_struct_JsonNode kd_slice_struct_JsonNode_get(kd_slice_struct_JsonNode s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr[i]; }
static inline kd_struct_JsonNode *kd_slice_struct_JsonNode_at(kd_slice_struct_JsonNode s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr + i; }
static inline kd_slice_struct_JsonNode kd_slice_struct_JsonNode_alloc(uintptr_t n) { kd_slice_struct_JsonNode s; s.ptr = malloc(n * sizeof(kd_struct_JsonNode)); if (!s.ptr && n != 0) { fputs("panic: out of memory\n", stderr); exit(101); } s.len = n; return s; }
typedef struct { kd_slice_uint8_t kd_src; kd_slice_struct_JsonNode kd_nodes; uintptr_t kd_count; int32_t kd_root_idx; bool kd_ok; uintptr_t kd_err_pos; uintptr_t kd_pos; uintptr_t kd_scratch_off; uintptr_t kd_scratch_len; } kd_struct_Json;
typedef struct { int64_t *ptr; uintptr_t len; } kd_slice_int64_t;
static inline int64_t kd_slice_int64_t_get(kd_slice_int64_t s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr[i]; }
static inline int64_t *kd_slice_int64_t_at(kd_slice_int64_t s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr + i; }
static inline kd_slice_int64_t kd_slice_int64_t_alloc(uintptr_t n) { kd_slice_int64_t s; s.ptr = malloc(n * sizeof(int64_t)); if (!s.ptr && n != 0) { fputs("panic: out of memory\n", stderr); exit(101); } s.len = n; return s; }
typedef struct { kd_slice_int64_t kd_items; uintptr_t kd_count; } kd_struct_Heap;
typedef struct { int64_t kd_y; int64_t kd_m; int64_t kd_d; } kd_struct_CivilDate;
typedef struct { bool kd_ok; kd_struct_CivilDate kd_date; } kd_struct_ParsedDate;
typedef struct { uint32_t data[8]; } kd_arr_uint32_t_8;
static inline uint32_t kd_arr_uint32_t_8_get(kd_arr_uint32_t_8 a, int64_t i) { if (i < 0 || (uint64_t)i >= 8) { fputs("panic: array index out of bounds\n", stderr); exit(101); } return a.data[i]; }
static inline uint32_t *kd_arr_uint32_t_8_at(const kd_arr_uint32_t_8 *a, int64_t i) { if (i < 0 || (uint64_t)i >= 8) { fputs("panic: array index out of bounds\n", stderr); exit(101); } return (uint32_t *)a->data + i; }
typedef struct { uint8_t data[64]; } kd_arr_uint8_t_64;
static inline uint8_t kd_arr_uint8_t_64_get(kd_arr_uint8_t_64 a, int64_t i) { if (i < 0 || (uint64_t)i >= 64) { fputs("panic: array index out of bounds\n", stderr); exit(101); } return a.data[i]; }
static inline uint8_t *kd_arr_uint8_t_64_at(const kd_arr_uint8_t_64 *a, int64_t i) { if (i < 0 || (uint64_t)i >= 64) { fputs("panic: array index out of bounds\n", stderr); exit(101); } return (uint8_t *)a->data + i; }
typedef struct { kd_arr_uint32_t_8 kd_h; kd_arr_uint8_t_64 kd_buf; uintptr_t kd_buf_len; uint64_t kd_total; } kd_struct_Sha256;
typedef struct { uint32_t kd_cp; uintptr_t kd_size; bool kd_ok; } kd_struct_Utf8Cp;
typedef struct { kd_struct_SpanPair *ptr; uintptr_t len; } kd_slice_struct_SpanPair;
static inline kd_struct_SpanPair kd_slice_struct_SpanPair_get(kd_slice_struct_SpanPair s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr[i]; }
static inline kd_struct_SpanPair *kd_slice_struct_SpanPair_at(kd_slice_struct_SpanPair s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr + i; }
static inline kd_slice_struct_SpanPair kd_slice_struct_SpanPair_alloc(uintptr_t n) { kd_slice_struct_SpanPair s; s.ptr = malloc(n * sizeof(kd_struct_SpanPair)); if (!s.ptr && n != 0) { fputs("panic: out of memory\n", stderr); exit(101); } s.len = n; return s; }
typedef struct { kd_slice_uint8_t kd_data; uintptr_t kd_dlen; kd_slice_struct_SpanPair kd_spans; uintptr_t kd_count; } kd_struct_CsvRow;
typedef struct { kd_slice_uint8_t kd_src; uintptr_t kd_pos; kd_struct_CsvRow kd_row; uintptr_t kd_rec; } kd_struct_CsvReader;
typedef struct { double kd_min; double kd_max; } kd_struct_MinMaxF64;
typedef struct { kd_slice_int64_t kd_limbs; uintptr_t kd_n; bool kd_neg; } kd_struct_BigInt;
typedef struct { kd_struct_BigInt kd_q; int64_t kd_r; } kd_struct_BigDivMod;
typedef struct { uint8_t kd_kind; uintptr_t kd_off; uintptr_t kd_len; } kd_struct_Token;
typedef struct { kd_slice_uint8_t kd_src; uintptr_t kd_pos; bool kd_failed; uint8_t kd_err_code; uintptr_t kd_err_pos; } kd_struct_Lexer;
typedef struct { uint8_t kd_kind; int32_t kd_a; int32_t kd_b; int32_t kd_c; int32_t kd_next; uintptr_t kd_off; uintptr_t kd_len; uintptr_t kd_xoff; uintptr_t kd_xlen; uintptr_t kd_yoff; uintptr_t kd_ylen; uintptr_t kd_zoff; uintptr_t kd_zlen; int64_t kd_val; int64_t kd_val2; int64_t kd_flags; } kd_struct_Node;
typedef struct { int32_t kd_head; int32_t kd_tail; } kd_struct_Chain;
typedef struct { kd_struct_Token *ptr; uintptr_t len; } kd_slice_struct_Token;
static inline kd_struct_Token kd_slice_struct_Token_get(kd_slice_struct_Token s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr[i]; }
static inline kd_struct_Token *kd_slice_struct_Token_at(kd_slice_struct_Token s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr + i; }
static inline kd_slice_struct_Token kd_slice_struct_Token_alloc(uintptr_t n) { kd_slice_struct_Token s; s.ptr = malloc(n * sizeof(kd_struct_Token)); if (!s.ptr && n != 0) { fputs("panic: out of memory\n", stderr); exit(101); } s.len = n; return s; }
typedef struct { kd_struct_Node *ptr; uintptr_t len; } kd_slice_struct_Node;
static inline kd_struct_Node kd_slice_struct_Node_get(kd_slice_struct_Node s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr[i]; }
static inline kd_struct_Node *kd_slice_struct_Node_at(kd_slice_struct_Node s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr + i; }
static inline kd_slice_struct_Node kd_slice_struct_Node_alloc(uintptr_t n) { kd_slice_struct_Node s; s.ptr = malloc(n * sizeof(kd_struct_Node)); if (!s.ptr && n != 0) { fputs("panic: out of memory\n", stderr); exit(101); } s.len = n; return s; }
typedef struct { kd_slice_uint8_t kd_src; kd_slice_struct_Token kd_toks; uintptr_t kd_pos; kd_slice_struct_Node kd_nodes; uintptr_t kd_count; bool kd_failed; int64_t kd_ecode; uintptr_t kd_epos; uintptr_t kd_last_off; uintptr_t kd_last_len; int32_t kd_sb_fields; int32_t kd_sb_methods; int32_t kd_root; } kd_struct_Parser;
typedef struct { int64_t kd_kind; int64_t kd_code; uintptr_t kd_pos; kd_slice_uint8_t kd_src; kd_slice_struct_Node kd_nodes; int32_t kd_root; int64_t kd_first_import; } kd_struct_MrOut;
typedef struct { uintptr_t kd_poff; uintptr_t kd_plen; int64_t kd_state; } kd_struct_MrFile;
typedef struct { int32_t *ptr; uintptr_t len; } kd_slice_int32_t;
static inline int32_t kd_slice_int32_t_get(kd_slice_int32_t s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr[i]; }
static inline int32_t *kd_slice_int32_t_at(kd_slice_int32_t s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr + i; }
static inline kd_slice_int32_t kd_slice_int32_t_alloc(uintptr_t n) { kd_slice_int32_t s; s.ptr = malloc(n * sizeof(int32_t)); if (!s.ptr && n != 0) { fputs("panic: out of memory\n", stderr); exit(101); } s.len = n; return s; }
typedef struct { kd_struct_MrFile *ptr; uintptr_t len; } kd_slice_struct_MrFile;
static inline kd_struct_MrFile kd_slice_struct_MrFile_get(kd_slice_struct_MrFile s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr[i]; }
static inline kd_struct_MrFile *kd_slice_struct_MrFile_at(kd_slice_struct_MrFile s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr + i; }
static inline kd_slice_struct_MrFile kd_slice_struct_MrFile_alloc(uintptr_t n) { kd_slice_struct_MrFile s; s.ptr = malloc(n * sizeof(kd_struct_MrFile)); if (!s.ptr && n != 0) { fputs("panic: out of memory\n", stderr); exit(101); } s.len = n; return s; }
typedef struct { kd_slice_uint8_t kd_src; uintptr_t kd_src_len; kd_slice_struct_Node kd_nodes; uintptr_t kd_nd_len; kd_slice_int32_t kd_flat; uintptr_t kd_fl_len; kd_slice_uint8_t kd_pbuf; uintptr_t kd_pb_len; kd_slice_struct_MrFile kd_files; uintptr_t kd_f_len; int64_t kd_kind; int64_t kd_code; uintptr_t kd_pos; uintptr_t kd_std_off; uintptr_t kd_std_len; int64_t kd_first_import; } kd_struct_Mr;
typedef struct { kd_slice_uint8_t kd_src; kd_slice_struct_Node kd_nodes; bool kd_found; kd_slice_uint8_t kd_word; uintptr_t kd_pos; int32_t kd_root; } kd_struct_SsDet;
typedef struct { int64_t kd_kind; int64_t kd_val; } kd_struct_EvOut;
typedef struct { bool kd_found; int64_t kd_ty; int64_t kd_m; } kd_struct_LkOut;
typedef struct { int64_t kd_lt; int64_t kd_rt; } kd_struct_TyPair;
typedef struct { bool kd_ok; int64_t kd_ty; bool kd_mutable; } kd_struct_RbOut;
typedef struct { int64_t kd_code; uintptr_t kd_pos; } kd_struct_SsOut;
typedef struct { uintptr_t *ptr; uintptr_t len; } kd_slice_uintptr_t;
static inline uintptr_t kd_slice_uintptr_t_get(kd_slice_uintptr_t s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr[i]; }
static inline uintptr_t *kd_slice_uintptr_t_at(kd_slice_uintptr_t s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr + i; }
static inline kd_slice_uintptr_t kd_slice_uintptr_t_alloc(uintptr_t n) { kd_slice_uintptr_t s; s.ptr = malloc(n * sizeof(uintptr_t)); if (!s.ptr && n != 0) { fputs("panic: out of memory\n", stderr); exit(101); } s.len = n; return s; }
typedef struct { bool *ptr; uintptr_t len; } kd_slice_bool;
static inline bool kd_slice_bool_get(kd_slice_bool s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr[i]; }
static inline bool *kd_slice_bool_at(kd_slice_bool s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr + i; }
static inline kd_slice_bool kd_slice_bool_alloc(uintptr_t n) { kd_slice_bool s; s.ptr = malloc(n * sizeof(bool)); if (!s.ptr && n != 0) { fputs("panic: out of memory\n", stderr); exit(101); } s.len = n; return s; }
typedef struct { kd_slice_uint8_t kd_src; kd_slice_struct_Node kd_nodes; int64_t kd_dcode; uintptr_t kd_dpos; kd_slice_uintptr_t kd_fn_noff; kd_slice_uintptr_t kd_fn_nlen; kd_slice_int32_t kd_fn_node; uintptr_t kd_fn_count; kd_slice_uintptr_t kd_co_noff; kd_slice_uintptr_t kd_co_nlen; kd_slice_int64_t kd_co_kind; kd_slice_int64_t kd_co_val; kd_slice_int64_t kd_co_ty; uintptr_t kd_co_count; kd_slice_uintptr_t kd_sb_noff; kd_slice_uintptr_t kd_sb_nlen; kd_slice_int64_t kd_sb_ty; kd_slice_int64_t kd_sb_mut; uintptr_t kd_sb_count; kd_slice_uintptr_t kd_sc_start; uintptr_t kd_sc_count; kd_slice_int64_t kd_ar_elem; kd_slice_int64_t kd_ar_alen; uintptr_t kd_ar_count; kd_slice_int64_t kd_sl_elem; uintptr_t kd_sl_count; kd_slice_int64_t kd_pp_pointee; uintptr_t kd_pp_count; kd_slice_uintptr_t kd_st_noff; kd_slice_uintptr_t kd_st_nlen; kd_slice_uintptr_t kd_st_fstart; kd_slice_uintptr_t kd_st_fcount; uintptr_t kd_st_count; kd_slice_uintptr_t kd_fd_noff; kd_slice_uintptr_t kd_fd_nlen; kd_slice_int64_t kd_fd_ty; uintptr_t kd_fd_count; kd_slice_int64_t kd_mt_owner; kd_slice_uintptr_t kd_mt_noff; kd_slice_uintptr_t kd_mt_nlen; kd_slice_int32_t kd_mt_node; kd_slice_bool kd_mt_ismethod; kd_slice_bool kd_mt_isptr; uintptr_t kd_mt_count; int64_t kd_self_ty; bool kd_in_test; int64_t kd_loop_depth; int64_t kd_ret_ty; } kd_struct_Ck;
typedef struct { kd_slice_uint8_t kd_src; kd_slice_struct_Node kd_nodes; bool kd_found; kd_slice_uint8_t kd_word; uintptr_t kd_pos; int32_t kd_droot; int32_t kd_dfn; bool kd_dmeth; int32_t kd_dctor; bool kd_dself; } kd_struct_Det;
typedef struct { int32_t kd_rt0; bool kd_ok; } kd_struct_GcSub;
typedef struct { bool kd_ok; bool kd_isb; int64_t kd_val; } kd_struct_EvRes;
typedef struct { bool kd_is_loop; int32_t kd_cont; int64_t kd_raw_fi; uintptr_t kd_loff; uintptr_t kd_llen; int64_t kd_lblid; int64_t kd_dstart; int64_t kd_vstart; } kd_struct_EmScope;
typedef struct { uintptr_t kd_off; uintptr_t kd_len; int64_t kd_ty; } kd_struct_VtEnt;
typedef struct { uintptr_t kd_off; uintptr_t kd_len; int64_t kd_ret; int32_t kd_node; bool kd_live; int64_t kd_pstart; int64_t kd_pcount; } kd_struct_FnSig;
typedef struct { uintptr_t kd_off; uintptr_t kd_len; bool kd_isb; int64_t kd_val; } kd_struct_CEnt;
typedef struct { uintptr_t kd_off; uintptr_t kd_len; } kd_struct_PendName;
typedef struct { kd_struct_EmScope *ptr; uintptr_t len; } kd_slice_struct_EmScope;
static inline kd_struct_EmScope kd_slice_struct_EmScope_get(kd_slice_struct_EmScope s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr[i]; }
static inline kd_struct_EmScope *kd_slice_struct_EmScope_at(kd_slice_struct_EmScope s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr + i; }
static inline kd_slice_struct_EmScope kd_slice_struct_EmScope_alloc(uintptr_t n) { kd_slice_struct_EmScope s; s.ptr = malloc(n * sizeof(kd_struct_EmScope)); if (!s.ptr && n != 0) { fputs("panic: out of memory\n", stderr); exit(101); } s.len = n; return s; }
typedef struct { kd_struct_VtEnt *ptr; uintptr_t len; } kd_slice_struct_VtEnt;
static inline kd_struct_VtEnt kd_slice_struct_VtEnt_get(kd_slice_struct_VtEnt s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr[i]; }
static inline kd_struct_VtEnt *kd_slice_struct_VtEnt_at(kd_slice_struct_VtEnt s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr + i; }
static inline kd_slice_struct_VtEnt kd_slice_struct_VtEnt_alloc(uintptr_t n) { kd_slice_struct_VtEnt s; s.ptr = malloc(n * sizeof(kd_struct_VtEnt)); if (!s.ptr && n != 0) { fputs("panic: out of memory\n", stderr); exit(101); } s.len = n; return s; }
typedef struct { kd_struct_FnSig *ptr; uintptr_t len; } kd_slice_struct_FnSig;
static inline kd_struct_FnSig kd_slice_struct_FnSig_get(kd_slice_struct_FnSig s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr[i]; }
static inline kd_struct_FnSig *kd_slice_struct_FnSig_at(kd_slice_struct_FnSig s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr + i; }
static inline kd_slice_struct_FnSig kd_slice_struct_FnSig_alloc(uintptr_t n) { kd_slice_struct_FnSig s; s.ptr = malloc(n * sizeof(kd_struct_FnSig)); if (!s.ptr && n != 0) { fputs("panic: out of memory\n", stderr); exit(101); } s.len = n; return s; }
typedef struct { kd_struct_CEnt *ptr; uintptr_t len; } kd_slice_struct_CEnt;
static inline kd_struct_CEnt kd_slice_struct_CEnt_get(kd_slice_struct_CEnt s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr[i]; }
static inline kd_struct_CEnt *kd_slice_struct_CEnt_at(kd_slice_struct_CEnt s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr + i; }
static inline kd_slice_struct_CEnt kd_slice_struct_CEnt_alloc(uintptr_t n) { kd_slice_struct_CEnt s; s.ptr = malloc(n * sizeof(kd_struct_CEnt)); if (!s.ptr && n != 0) { fputs("panic: out of memory\n", stderr); exit(101); } s.len = n; return s; }
typedef struct { kd_slice_uint8_t kd_src; kd_slice_struct_Node kd_nodes; int32_t kd_root; kd_slice_uint8_t kd_out; uintptr_t kd_out_len; int64_t kd_indent; kd_slice_struct_EmScope kd_scopes; uintptr_t kd_sc_len; kd_slice_int32_t kd_defers; kd_slice_bool kd_derr; uintptr_t kd_df_len; kd_slice_struct_VtEnt kd_vts; uintptr_t kd_vt_len; kd_slice_struct_FnSig kd_fns; uintptr_t kd_fn_len; kd_slice_struct_CEnt kd_consts; uintptr_t kd_ct_len; int64_t kd_cur_ret; int64_t kd_str_count; int64_t kd_idx_count; kd_slice_int64_t kd_slices; uintptr_t kd_sl_len; kd_slice_int64_t kd_ar_elem; kd_slice_int64_t kd_ar_len_; uintptr_t kd_ar_count; int64_t kd_for_count; kd_slice_int64_t kd_st_name_off; kd_slice_int64_t kd_st_name_len; kd_slice_int64_t kd_st_f_start; kd_slice_int64_t kd_st_f_count; uintptr_t kd_st_count; kd_slice_int64_t kd_sf_name_off; kd_slice_int64_t kd_sf_name_len; kd_slice_int64_t kd_sf_ty; uintptr_t kd_sf_count; kd_slice_int64_t kd_mt_sid; kd_slice_int64_t kd_mt_noff; kd_slice_int64_t kd_mt_nlen; kd_slice_int64_t kd_mt_ret; kd_slice_int32_t kd_mt_node; kd_slice_bool kd_mt_live; uintptr_t kd_mt_count; kd_slice_int64_t kd_fp_ty; uintptr_t kd_fp_count; kd_slice_int64_t kd_mt_p_start; kd_slice_int64_t kd_mt_p_count; kd_slice_int64_t kd_en_name_off; kd_slice_int64_t kd_en_name_len; kd_slice_int64_t kd_en_v_start; kd_slice_int64_t kd_en_v_count; uintptr_t kd_en_count; kd_slice_int64_t kd_un_name_off; kd_slice_int64_t kd_un_name_len; kd_slice_int64_t kd_un_v_start; kd_slice_int64_t kd_un_v_count; uintptr_t kd_un_count; kd_slice_int64_t kd_uv_name_off; kd_slice_int64_t kd_uv_name_len; kd_slice_int64_t kd_uv_ty; uintptr_t kd_uv_count; kd_slice_int64_t kd_opt_inners; uintptr_t kd_opt_count; kd_slice_int64_t kd_eu_payloads; uintptr_t kd_eu_count; kd_slice_int64_t kd_pt_pointees; kd_slice_bool kd_pt_local; uintptr_t kd_pt_count; uintptr_t kd_pend_loff; int64_t kd_pend_lblid; int64_t kd_label_seq; uintptr_t kd_pend_llen; kd_slice_int64_t kd_er_off; kd_slice_int64_t kd_er_len; uintptr_t kd_er_count; int64_t kd_try_count; int64_t kd_catch_count; int64_t kd_if_count; kd_slice_int64_t kd_ev_name_off; kd_slice_int64_t kd_ev_name_len; kd_slice_int64_t kd_ev_val; uintptr_t kd_ev_count; kd_slice_int64_t kd_gf_noff; kd_slice_int64_t kd_gf_nlen; kd_slice_int32_t kd_gf_node; uintptr_t kd_gf_count; kd_slice_int64_t kd_in_gf; kd_slice_int64_t kd_in_astart; kd_slice_int64_t kd_in_acount; uintptr_t kd_in_count; kd_slice_bool kd_ia_isty; kd_slice_int64_t kd_ia_val; uintptr_t kd_ia_count; kd_slice_int64_t kd_sb_noff; kd_slice_int64_t kd_sb_nlen; kd_slice_bool kd_sb_isty; kd_slice_int64_t kd_sb_val; uintptr_t kd_sb_len; uintptr_t kd_sb_start; uintptr_t kd_sb_end; bool kd_ev_vsubst; kd_slice_int64_t kd_tc_noff; kd_slice_int64_t kd_tc_nlen; kd_slice_int32_t kd_tc_node; uintptr_t kd_tc_count; kd_slice_uint8_t kd_nm_buf; uintptr_t kd_nm_len; kd_slice_int64_t kd_si_st; kd_slice_int64_t kd_si_tc; kd_slice_int64_t kd_si_astart; kd_slice_int64_t kd_si_acount; uintptr_t kd_si_count; kd_slice_int64_t kd_sa_code; uintptr_t kd_sa_count; kd_slice_int64_t kd_pq_si; uintptr_t kd_pq_count; uintptr_t kd_pq_next; kd_slice_int64_t kd_al_noff; kd_slice_int64_t kd_al_nlen; kd_slice_int64_t kd_al_code; uintptr_t kd_al_count; int64_t kd_self_code; kd_slice_int64_t kd_mt_si; bool kd_uses_panic; bool kd_uses_io; bool kd_uses_fileout; bool kd_uses_argv; bool kd_uses_arg; bool kd_is_test; } kd_struct_Em;
typedef struct { kd_slice_uintptr_t kd_offs; kd_slice_uintptr_t kd_lens; uintptr_t kd_len; } kd_struct_PendList;
typedef struct { kd_slice_struct_SpanPair kd_items; uintptr_t kd_count; } kd_struct_ArrayList__struct_SpanPair;
typedef struct { kd_slice_struct_Token kd_items; uintptr_t kd_count; } kd_struct_ArrayList__struct_Token;
typedef struct { bool has; int64_t val; } kd_opt_int64_t;
static inline int64_t kd_opt_int64_t_orelse(kd_opt_int64_t o, int64_t d) { return o.has ? o.val : d; }
static inline int64_t kd_opt_int64_t_unwrap(kd_opt_int64_t o) { if (!o.has) { fputs("panic: unwrapped a null optional\n", stderr); exit(101); } return o.val; }
typedef struct { bool has; double val; } kd_opt_double;
static inline double kd_opt_double_orelse(kd_opt_double o, double d) { return o.has ? o.val : d; }
static inline double kd_opt_double_unwrap(kd_opt_double o) { if (!o.has) { fputs("panic: unwrapped a null optional\n", stderr); exit(101); } return o.val; }
typedef struct { bool has; uint64_t val; } kd_opt_uint64_t;
static inline uint64_t kd_opt_uint64_t_orelse(kd_opt_uint64_t o, uint64_t d) { return o.has ? o.val : d; }
static inline uint64_t kd_opt_uint64_t_unwrap(kd_opt_uint64_t o) { if (!o.has) { fputs("panic: unwrapped a null optional\n", stderr); exit(101); } return o.val; }
typedef struct { bool has; kd_struct_BigInt val; } kd_opt_struct_BigInt;
static inline kd_struct_BigInt kd_opt_struct_BigInt_orelse(kd_opt_struct_BigInt o, kd_struct_BigInt d) { return o.has ? o.val : d; }
static inline kd_struct_BigInt kd_opt_struct_BigInt_unwrap(kd_opt_struct_BigInt o) { if (!o.has) { fputs("panic: unwrapped a null optional\n", stderr); exit(101); } return o.val; }
typedef struct { int32_t err; } kd_err_void;
typedef struct { int32_t err; int32_t val; } kd_err_int32_t;
static inline int32_t kd_err_int32_t_catch(kd_err_int32_t e, int32_t d) { return e.err == 0 ? e.val : d; }
typedef struct { uint32_t data[64]; } kd_arr_uint32_t_64;
static inline uint32_t kd_arr_uint32_t_64_get(kd_arr_uint32_t_64 a, int64_t i) { if (i < 0 || (uint64_t)i >= 64) { fputs("panic: array index out of bounds\n", stderr); exit(101); } return a.data[i]; }
static inline uint32_t *kd_arr_uint32_t_64_at(const kd_arr_uint32_t_64 *a, int64_t i) { if (i < 0 || (uint64_t)i >= 64) { fputs("panic: array index out of bounds\n", stderr); exit(101); } return (uint32_t *)a->data + i; }
typedef struct { uint32_t data[16]; } kd_arr_uint32_t_16;
static inline uint32_t kd_arr_uint32_t_16_get(kd_arr_uint32_t_16 a, int64_t i) { if (i < 0 || (uint64_t)i >= 16) { fputs("panic: array index out of bounds\n", stderr); exit(101); } return a.data[i]; }
static inline uint32_t *kd_arr_uint32_t_16_at(const kd_arr_uint32_t_16 *a, int64_t i) { if (i < 0 || (uint64_t)i >= 16) { fputs("panic: array index out of bounds\n", stderr); exit(101); } return (uint32_t *)a->data + i; }
typedef struct { double *ptr; uintptr_t len; } kd_slice_double;
static inline double kd_slice_double_get(kd_slice_double s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr[i]; }
static inline double *kd_slice_double_at(kd_slice_double s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } return s.ptr + i; }
static inline kd_slice_double kd_slice_double_alloc(uintptr_t n) { kd_slice_double s; s.ptr = malloc(n * sizeof(double)); if (!s.ptr && n != 0) { fputs("panic: out of memory\n", stderr); exit(101); } s.len = n; return s; }
static kd_slice_uint8_t kd_read_file(kd_allocator a, kd_slice_uint8_t path) { (void)a; kd_slice_uint8_t r; r.ptr = 0; r.len = 0; char* p = (char*)malloc(path.len + 1); if (!p) return r; for (uintptr_t i = 0; i < path.len; i++) p[i] = (char)path.ptr[i]; p[path.len] = 0; FILE* f = fopen(p, "rb"); free(p); if (!f) return r; if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return r; } long sz = ftell(f); if (sz < 0) { fclose(f); return r; } fseek(f, 0, SEEK_SET); uint8_t* buf = (uint8_t*)malloc((uintptr_t)sz + 1); if (!buf) { fclose(f); return r; } size_t got = fread(buf, 1, (size_t)sz, f); fclose(f); r.ptr = buf; r.len = (uintptr_t)got; return r; }
static kd_slice_uint8_t kd_read_line(kd_allocator a) { (void)a; uintptr_t cap = 64, len = 0; uint8_t* buf = (uint8_t*)malloc(cap); kd_slice_uint8_t r; r.ptr = buf; r.len = 0; if (!buf) return r; int c; while ((c = getchar()) != EOF && c != 10) { if (len + 1 > cap) { cap *= 2; uint8_t* nb = (uint8_t*)realloc(buf, cap); if (!nb) { r.ptr = buf; r.len = len; return r; } buf = nb; } buf[len++] = (uint8_t)c; } r.ptr = buf; r.len = len; return r; }
static int kd_write_file(kd_slice_uint8_t path, kd_slice_uint8_t data, int append) { char* p = (char*)malloc(path.len + 1); if (!p) return 0; for (uintptr_t i = 0; i < path.len; i++) p[i] = (char)path.ptr[i]; p[path.len] = 0; FILE* f = fopen(p, append ? "ab" : "wb"); free(p); if (!f) return 0; size_t put = data.len ? fwrite(data.ptr, 1, data.len, f) : 0; int ok = (put == data.len); if (fclose(f) != 0) ok = 0; return ok; }
static kd_slice_uint8_t kd_arg(kd_allocator a, int64_t i) { (void)a; kd_slice_uint8_t r; r.ptr = 0; r.len = 0; if (i < 0 || i >= (int64_t)kd_argc_v || !kd_argv_v) return r; const char* s = kd_argv_v[i]; size_t n = strlen(s); uint8_t* buf = (uint8_t*)malloc(n + 1); if (!buf) return r; for (size_t j = 0; j < n; j++) buf[j] = (uint8_t)s[j]; r.ptr = buf; r.len = (uintptr_t)n; return r; }

static const int32_t kd_SLOT_EMPTY = 0;
static const int32_t kd_SLOT_FULL = 1;
static const int32_t kd_SLOT_TOMB = 2;
static const uint8_t kd_JSON_NULL = 0;
static const uint8_t kd_JSON_FALSE = 1;
static const uint8_t kd_JSON_TRUE = 2;
static const uint8_t kd_JSON_NUM = 3;
static const uint8_t kd_JSON_STR = 4;
static const uint8_t kd_JSON_ARR = 5;
static const uint8_t kd_JSON_OBJ = 6;
static const uint8_t kd_JSON_BAD = 255;
static const int32_t kd_JSON_MAX_DEPTH = 64;
static const uintptr_t kd_SHA256_DIGEST_LEN = 32;
static const uintptr_t kd_SHA256_BLOCK_LEN = 64;
static const uintptr_t kd_SHA256_HEX_LEN = 64;
static const int64_t kd_BIGINT_BASE = 1000000000;
static const uintptr_t kd_BIGINT_LIMB_DIGITS = 9;
static const int64_t kd_BIGINT_MAX_SMALL = 9223372036;
static const uint8_t kd_TK_ERROR = 0;
static const uint8_t kd_TK_EOF = 1;
static const uint8_t kd_TK_IDENT = 2;
static const uint8_t kd_TK_INT = 3;
static const uint8_t kd_TK_FLOAT = 4;
static const uint8_t kd_TK_STR = 5;
static const uint8_t kd_TK_KW_PUB = 6;
static const uint8_t kd_TK_KW_FN = 7;
static const uint8_t kd_TK_KW_CONST = 8;
static const uint8_t kd_TK_KW_VAR = 9;
static const uint8_t kd_TK_KW_RETURN = 10;
static const uint8_t kd_TK_KW_IF = 11;
static const uint8_t kd_TK_KW_ELSE = 12;
static const uint8_t kd_TK_KW_WHILE = 13;
static const uint8_t kd_TK_KW_BREAK = 14;
static const uint8_t kd_TK_KW_CONTINUE = 15;
static const uint8_t kd_TK_KW_DEFER = 16;
static const uint8_t kd_TK_KW_COMPTIME = 17;
static const uint8_t kd_TK_KW_TEST = 18;
static const uint8_t kd_TK_KW_TRUE = 19;
static const uint8_t kd_TK_KW_FALSE = 20;
static const uint8_t kd_TK_KW_AND = 21;
static const uint8_t kd_TK_KW_OR = 22;
static const uint8_t kd_TK_KW_STRUCT = 23;
static const uint8_t kd_TK_KW_ORELSE = 24;
static const uint8_t kd_TK_KW_NULL = 25;
static const uint8_t kd_TK_KW_TRY = 26;
static const uint8_t kd_TK_KW_CATCH = 27;
static const uint8_t kd_TK_KW_ERROR = 28;
static const uint8_t kd_TK_KW_ENUM = 29;
static const uint8_t kd_TK_KW_SWITCH = 30;
static const uint8_t kd_TK_KW_UNION = 31;
static const uint8_t kd_TK_KW_ERRDEFER = 32;
static const uint8_t kd_TK_KW_FOR = 33;
static const uint8_t kd_TK_KW_UNREACHABLE = 34;
static const uint8_t kd_TK_LPAREN = 35;
static const uint8_t kd_TK_RPAREN = 36;
static const uint8_t kd_TK_LBRACE = 37;
static const uint8_t kd_TK_RBRACE = 38;
static const uint8_t kd_TK_LBRACKET = 39;
static const uint8_t kd_TK_RBRACKET = 40;
static const uint8_t kd_TK_COMMA = 41;
static const uint8_t kd_TK_SEMICOLON = 42;
static const uint8_t kd_TK_COLON = 43;
static const uint8_t kd_TK_DOT = 44;
static const uint8_t kd_TK_EQ = 45;
static const uint8_t kd_TK_PLUSEQ = 46;
static const uint8_t kd_TK_MINUSEQ = 47;
static const uint8_t kd_TK_STAREQ = 48;
static const uint8_t kd_TK_SLASHEQ = 49;
static const uint8_t kd_TK_PERCENTEQ = 50;
static const uint8_t kd_TK_EQEQ = 51;
static const uint8_t kd_TK_BANGEQ = 52;
static const uint8_t kd_TK_LT = 53;
static const uint8_t kd_TK_LE = 54;
static const uint8_t kd_TK_GT = 55;
static const uint8_t kd_TK_GE = 56;
static const uint8_t kd_TK_PLUS = 57;
static const uint8_t kd_TK_MINUS = 58;
static const uint8_t kd_TK_STAR = 59;
static const uint8_t kd_TK_SLASH = 60;
static const uint8_t kd_TK_PERCENT = 61;
static const uint8_t kd_TK_BANG = 62;
static const uint8_t kd_TK_QUESTION = 63;
static const uint8_t kd_TK_FATARROW = 64;
static const uint8_t kd_TK_AMP = 65;
static const uint8_t kd_TK_DOTDOT = 66;
static const uint8_t kd_TK_PIPE = 67;
static const uint8_t kd_TK_AT = 68;
static const uint8_t kd_TK_CARET = 69;
static const uint8_t kd_TK_TILDE = 70;
static const uint8_t kd_TK_SHL = 71;
static const uint8_t kd_TK_SHR = 72;
static const uint8_t kd_ND_FN = 1;
static const uint8_t kd_ND_PARAM = 2;
static const uint8_t kd_ND_CONST = 3;
static const uint8_t kd_ND_TEST = 4;
static const uint8_t kd_ND_STRUCT = 5;
static const uint8_t kd_ND_SFIELD = 6;
static const uint8_t kd_ND_ENUM = 7;
static const uint8_t kd_ND_VARIANT = 8;
static const uint8_t kd_ND_UNION = 9;
static const uint8_t kd_ND_UVAR = 10;
static const uint8_t kd_ND_IMPORT = 11;
static const uint8_t kd_ND_ERRSET = 12;
static const uint8_t kd_ND_MEMBER = 13;
static const uint8_t kd_ND_TYPE = 14;
static const uint8_t kd_ND_BLOCK = 15;
static const uint8_t kd_ND_LET = 16;
static const uint8_t kd_ND_ASSIGN = 17;
static const uint8_t kd_ND_PASSIGN = 18;
static const uint8_t kd_ND_RETURN = 19;
static const uint8_t kd_ND_IF = 20;
static const uint8_t kd_ND_WHILE = 21;
static const uint8_t kd_ND_FOR = 22;
static const uint8_t kd_ND_BREAK = 23;
static const uint8_t kd_ND_CONTINUE = 24;
static const uint8_t kd_ND_DEFER = 25;
static const uint8_t kd_ND_ERRDEFER = 26;
static const uint8_t kd_ND_SWITCH = 27;
static const uint8_t kd_ND_ARM = 28;
static const uint8_t kd_ND_RANGE = 29;
static const uint8_t kd_ND_INT = 30;
static const uint8_t kd_ND_FLOAT = 31;
static const uint8_t kd_ND_BOOL = 32;
static const uint8_t kd_ND_IDENT = 33;
static const uint8_t kd_ND_UNARY = 34;
static const uint8_t kd_ND_BIN = 35;
static const uint8_t kd_ND_CALL = 36;
static const uint8_t kd_ND_COMPTIME = 37;
static const uint8_t kd_ND_SLIT = 38;
static const uint8_t kd_ND_FINIT = 39;
static const uint8_t kd_ND_FIELD = 40;
static const uint8_t kd_ND_STR = 41;
static const uint8_t kd_ND_UNREACHABLE = 42;
static const uint8_t kd_ND_BUILTIN = 43;
static const uint8_t kd_ND_STRUCTTYPE = 44;
static const uint8_t kd_ND_MCALL = 45;
static const uint8_t kd_ND_NULL = 46;
static const uint8_t kd_ND_ORELSE = 47;
static const uint8_t kd_ND_UNWRAP = 48;
static const uint8_t kd_ND_ERRLIT = 49;
static const uint8_t kd_ND_ENUMLIT = 50;
static const uint8_t kd_ND_ALIT = 51;
static const uint8_t kd_ND_INDEX = 52;
static const uint8_t kd_ND_ADDROF = 53;
static const uint8_t kd_ND_DEREF = 54;
static const uint8_t kd_ND_SLICEX = 55;
static const uint8_t kd_ND_TRY = 56;
static const uint8_t kd_ND_CATCH = 57;
static const int64_t kd_F_PUB = 1;
static const int64_t kd_F_CONST = 2;
static const int64_t kd_F_COMPTIME = 4;
static const int64_t kd_F_OPT = 8;
static const int64_t kd_F_ERR = 16;
static const int64_t kd_F_PTR = 32;
static const int64_t kd_F_SLICE = 64;
static const int64_t kd_F_ARRLIT = 128;
static const int64_t kd_F_ARRPARAM = 256;
static const int64_t kd_F_ERRSET = 512;
static const int64_t kd_F_APP = 1024;
static const int64_t kd_F_THIS = 2048;
static const int64_t kd_F_CAP = 4096;
static const int64_t kd_F_LABEL = 8192;
static const int64_t kd_F_IDX = 16384;
static const int64_t kd_F_VAL = 32768;
static const int64_t kd_F_ESETTHIS = 65536;
static const int64_t kd_OPC_ADD = 0;
static const int64_t kd_OPC_SUB = 1;
static const int64_t kd_OPC_MUL = 2;
static const int64_t kd_OPC_DIV = 3;
static const int64_t kd_OPC_REM = 4;
static const int64_t kd_OPC_EQ = 5;
static const int64_t kd_OPC_NE = 6;
static const int64_t kd_OPC_LT = 7;
static const int64_t kd_OPC_LE = 8;
static const int64_t kd_OPC_GT = 9;
static const int64_t kd_OPC_GE = 10;
static const int64_t kd_OPC_AND = 11;
static const int64_t kd_OPC_OR = 12;
static const int64_t kd_OPC_BAND = 13;
static const int64_t kd_OPC_BOR = 14;
static const int64_t kd_OPC_BXOR = 15;
static const int64_t kd_OPC_SHL = 16;
static const int64_t kd_OPC_SHR = 17;
static const int64_t kd_UOP_NEG = 0;
static const int64_t kd_UOP_NOT = 1;
static const int64_t kd_UOP_BNOT = 2;
static const int64_t kd_PS_BIN_LEVELS = 10;
static const int64_t kd_MR_OK = 0;
static const int64_t kd_MR_ERROR = 1;
static const int64_t kd_MR_SKIP_STD = 2;
static const int64_t kd_SY_NONE = -1;
static const int64_t kd_SY_I32 = 0;
static const int64_t kd_SY_I64 = 1;
static const int64_t kd_SY_BOOL = 2;
static const int64_t kd_SY_VOID = 3;
static const int64_t kd_SY_U8 = 4;
static const int64_t kd_SY_USIZE = 5;
static const int64_t kd_SY_I8 = 6;
static const int64_t kd_SY_I16 = 7;
static const int64_t kd_SY_U16 = 8;
static const int64_t kd_SY_U32 = 9;
static const int64_t kd_SY_U64 = 10;
static const int64_t kd_SY_ALLOC = 11;
static const int64_t kd_SY_STRUCT_BASE = 1000000;
static const int64_t kd_SY_SLICE_BASE = 2000000;
static const int64_t kd_SY_ARR_BASE = 3000000;
static const int64_t kd_SY_PTR_BASE = 4000000;
static const int64_t kd_M_VAR = 0;
static const int64_t kd_M_PARAM = 1;
static const int64_t kd_M_CONST = 2;
static const int64_t kd_ET_VOID = 0;
static const int64_t kd_ET_I32 = 1;
static const int64_t kd_ET_I64 = 2;
static const int64_t kd_ET_BOOL = 3;
static const int64_t kd_ET_NONE = 4;
static const int64_t kd_ET_U8 = 5;
static const int64_t kd_ET_USIZE = 6;
static const int64_t kd_ET_F64 = 7;
static const int64_t kd_ET_ALLOC = 8;
static const int64_t kd_ET_I8 = 9;
static const int64_t kd_ET_I16 = 10;
static const int64_t kd_ET_U16 = 11;
static const int64_t kd_ET_U32 = 12;
static const int64_t kd_ET_U64 = 13;
static const int64_t kd_ET_SLICE_BASE = 100;
static const int64_t kd_ET_SLICE_U8 = 105;
static const int64_t kd_ET_ARR_BASE = 10000;
static const int64_t kd_ET_STRUCT_BASE = 1000000000;
static const int64_t kd_ET_SLICE_STRUCT_BASE = 2000000000;
static const int64_t kd_ET_ENUM_BASE = 3000000000;
static const int64_t kd_ET_SLICE_ENUM_BASE = 4000000000;
static const int64_t kd_ET_OPT_BASE = 5000000000;
static const int64_t kd_ET_ERRU_BASE = 6000000000;
static const int64_t kd_ET_PTR_BASE = 7000000000;
static const int64_t kd_ET_UNION_BASE = 8000000000;
static const int64_t kd_ET_SLICE_UNION_BASE = 9000000000;

bool kd_str_eq(kd_slice_uint8_t kd_a, kd_slice_uint8_t kd_b);
kd_slice_uint8_t kd_fmt_i64(kd_allocator kd_a, int64_t kd_v);
uintptr_t kd_bitset_words_for(uintptr_t kd_nbits);
uint64_t kd_bitset_mask(uintptr_t kd_i);
kd_slice_uint8_t kd_fmt_i64_pad(kd_allocator kd_a, int64_t kd_v, int64_t kd_width, bool kd_zero_pad);
int32_t kd_baseenc_hex_val(uint8_t kd_c);
bool kd_strops_match_at(kd_slice_uint8_t kd_s, kd_slice_uint8_t kd_needle, uintptr_t kd_at);
int64_t kd_strops_find_from(kd_slice_uint8_t kd_s, kd_slice_uint8_t kd_needle, uintptr_t kd_start);
void kd_heap_sift_up(kd_slice_int64_t kd_xs, uintptr_t kd_start);
kd_arr_uint8_t_64 kd_sha256_zero_block(void);
void kd_bigint_add_into(kd_slice_int64_t kd_x, uintptr_t kd_xn, kd_slice_int64_t kd_y, uintptr_t kd_yn, kd_slice_int64_t kd_out);
void kd_bigint_sub_into(kd_slice_int64_t kd_x, uintptr_t kd_xn, kd_slice_int64_t kd_y, uintptr_t kd_yn, kd_slice_int64_t kd_out);
int32_t kd_bigint_cmp_mag(kd_slice_int64_t kd_x, uintptr_t kd_xn, kd_slice_int64_t kd_y, uintptr_t kd_yn);
bool kd_lx_is_ident_start(uint8_t kd_b);
bool kd_lx_is_ident_continue(uint8_t kd_b);
bool kd_lx_is_digit(uint8_t kd_b);
uintptr_t kd_lx_utf8_len(uint8_t kd_b);
int64_t kd_lx_int_base(kd_slice_uint8_t kd_w);
int64_t kd_lx_int_value(kd_slice_uint8_t kd_w);
uint8_t kd_lx_kw_kind(kd_slice_uint8_t kd_w);
int64_t kd_ps_assign_op(uint8_t kd_k);
kd_slice_uint8_t kd_mr_dir_of(kd_allocator kd_a, kd_slice_uint8_t kd_p);
kd_slice_uint8_t kd_mr_basename(kd_slice_uint8_t kd_p);
kd_slice_uint8_t kd_mr_normalize(kd_allocator kd_a, kd_slice_uint8_t kd_p);
kd_slice_uint8_t kd_mr_join(kd_allocator kd_a, kd_slice_uint8_t kd_dir, kd_slice_uint8_t kd_rel);
int32_t kd_mr_load(kd_struct_Mr* kd_mr, kd_allocator kd_a, kd_slice_uint8_t kd_fsrc, bool kd_is_root);
void kd_mr_resolve_file(kd_struct_Mr* kd_mr, kd_allocator kd_a, kd_slice_uint8_t kd_norm, uintptr_t kd_import_pos, bool kd_is_root);
bool kd_mr_named(kd_slice_struct_Node kd_nodes, int32_t kd_n);
kd_struct_MrOut kd_mr_resolve(kd_allocator kd_a, kd_slice_uint8_t kd_root_path, kd_slice_uint8_t kd_std_path);
int64_t kd_sy_struct_of(int64_t kd_id);
bool kd_sy_is_struct(int64_t kd_t);
int64_t kd_sy_struct_id(int64_t kd_t);
bool kd_sy_is_slice(int64_t kd_t);
bool kd_sy_is_arr(int64_t kd_t);
bool kd_sy_is_aggregate(int64_t kd_t);
int64_t kd_sy_from_name(kd_slice_uint8_t kd_name);
bool kd_sy_is_int(int64_t kd_t);
bool kd_sy_is_numeric(int64_t kd_t);
bool kd_sy_is_signed(int64_t kd_t);
kd_struct_SsDet kd_ss_detect(kd_slice_uint8_t kd_src, kd_slice_struct_Node kd_nodes, int32_t kd_root);
bool kd_ss_is_builtin_name(kd_slice_uint8_t kd_name);
kd_struct_SsOut kd_ss_verdict(kd_allocator kd_a, kd_slice_uint8_t kd_src, kd_slice_struct_Node kd_nodes, int32_t kd_root);
int64_t kd_et_slice_of(int64_t kd_elem);
bool kd_et_is_slice(int64_t kd_t);
int64_t kd_et_slice_elem(int64_t kd_t);
bool kd_et_is_arr(int64_t kd_t);
bool kd_et_is_struct(int64_t kd_t);
bool kd_et_is_enum(int64_t kd_t);
bool kd_et_is_opt(int64_t kd_t);
bool kd_et_is_erru(int64_t kd_t);
bool kd_et_is_ptr(int64_t kd_t);
bool kd_et_is_union(int64_t kd_t);
kd_slice_uint8_t kd_et_slice_c_name(int64_t kd_t);
int64_t kd_et_from_name(kd_slice_uint8_t kd_name);
kd_slice_uint8_t kd_et_c_name(int64_t kd_t);
bool kd_et_is_int(int64_t kd_t);
bool kd_et_is_slice_elem(int64_t kd_t);
bool kd_et_promotes_in_c(int64_t kd_t);
double kd_fp_pow10(int64_t kd_e);
int64_t kd_fp_ipow10(int64_t kd_e);
double kd_fp_scale(double kd_m, int64_t kd_e);
void kd_fpb_zero(kd_slice_int64_t kd_bi);
bool kd_fpb_is_zero(kd_slice_int64_t kd_bi);
void kd_fpb_mul_add(kd_slice_int64_t kd_bi, int64_t kd_small, int64_t kd_add);
void kd_fpb_shl1(kd_slice_int64_t kd_bi);
int64_t kd_fpb_bits(kd_slice_int64_t kd_bi);
int64_t kd_fpb_cmp(kd_slice_int64_t kd_x, kd_slice_int64_t kd_y);
void kd_fpb_sub(kd_slice_int64_t kd_x, kd_slice_int64_t kd_y);
void kd_fpb_copy(kd_slice_int64_t kd_dst, kd_slice_int64_t kd_src2);
double kd_fp_exact(kd_allocator kd_a, int64_t kd_m, int64_t kd_e, bool kd_sticky);
double kd_fp_exact_core(kd_allocator kd_a, kd_slice_int64_t kd_nb, kd_slice_int64_t kd_db, bool kd_sticky);
double kd_fp_parse(kd_allocator kd_a, kd_slice_uint8_t kd_src, uintptr_t kd_off, uintptr_t kd_len);
bool kd_fp_nonfinite(double kd_v);
kd_slice_uint8_t kd_fp_fmt(kd_allocator kd_a, double kd_v0);
void kd_fpb_load_scaled(kd_slice_int64_t kd_bi, int64_t kd_x, int64_t kd_p10, int64_t kd_p2);
bool kd_fp_nearer(kd_allocator kd_a, int64_t kd_c1, int64_t kd_c0, int64_t kd_ee, double kd_v);
kd_slice_uint8_t kd_fp_render(kd_allocator kd_a, bool kd_neg, int64_t kd_c, int64_t kd_p, int64_t kd_k);
kd_slice_uint8_t kd_es_c_op(int64_t kd_op);
bool kd_es_is_bool_result(int64_t kd_op);
bool kd_es_chain_has_index(kd_slice_struct_Node kd_nodes, int32_t kd_n);
bool kd_es_ty_is_type_kw(kd_slice_uint8_t kd_src, kd_slice_struct_Node kd_nodes, int32_t kd_tn);
kd_struct_Det kd_es_detect_mode(kd_slice_uint8_t kd_src, kd_slice_struct_Node kd_nodes, int32_t kd_root, bool kd_program_mode);
kd_struct_EvRes kd_ev_err(void);
kd_struct_EvRes kd_ev_int(int64_t kd_v);
kd_struct_EvRes kd_ev_bool(int64_t kd_v);
int64_t kd_ev_i64_min(void);
kd_slice_uint8_t kd_es_decode_str(kd_allocator kd_a, kd_slice_uint8_t kd_src, uintptr_t kd_off, uintptr_t kd_len);
bool kd_es_is_hex_digit(uint8_t kd_b);
void kd_es_hex_digit(kd_allocator kd_a, kd_struct_StrBuilder* kd_sb, uint8_t kd_v);
kd_slice_uint8_t kd_es_c_escape(kd_allocator kd_a, kd_slice_uint8_t kd_bytes);
kd_slice_uint8_t kd_es_c_string_literal(kd_allocator kd_a, kd_slice_uint8_t kd_bytes);
kd_slice_uint8_t kd_es_emit_program(kd_allocator kd_a, kd_slice_uint8_t kd_src, kd_slice_struct_Node kd_nodes, int32_t kd_root);
kd_slice_uint8_t kd_es_emit_test(kd_allocator kd_a, kd_slice_uint8_t kd_src, kd_slice_struct_Node kd_nodes, int32_t kd_root);
int32_t kd_kc_usage(void);
kd_struct_StrBuilder kd_kc_location(kd_allocator kd_a, kd_slice_uint8_t kd_root, uintptr_t kd_pos);
int32_t kd_kc_error(kd_allocator kd_a, kd_slice_uint8_t kd_root, uintptr_t kd_pos, int64_t kd_code, kd_slice_uint8_t kd_message);
kd_slice_uint8_t kd_kc_resolve_message(int64_t kd_code);
int32_t kd_kc_unsupported(kd_allocator kd_a, kd_slice_uint8_t kd_root, uintptr_t kd_pos, kd_slice_uint8_t kd_word, bool kd_sema);
int32_t kd_main(void);
void kd_copy_into__int64_t(kd_slice_int64_t kd_dst, kd_slice_int64_t kd_src);
void kd_sort__int64_t(kd_slice_int64_t kd_xs);
void kd_slices_qsort__int64_t(kd_slice_int64_t kd_xs, int64_t kd_lo, int64_t kd_hi);
void kd_slices_insertion__int64_t(kd_slice_int64_t kd_xs, int64_t kd_lo, int64_t kd_hi);
void kd_copy_into__double(kd_slice_double kd_dst, kd_slice_double kd_src);
void kd_sort__double(kd_slice_double kd_xs);
void kd_slices_qsort__double(kd_slice_double kd_xs, int64_t kd_lo, int64_t kd_hi);
void kd_slices_insertion__double(kd_slice_double kd_xs, int64_t kd_lo, int64_t kd_hi);
kd_struct_StrBuilder kd_StrBuilder_init(kd_allocator kd_a);
void kd_StrBuilder_reserve(kd_struct_StrBuilder* kd_self, kd_allocator kd_a, uintptr_t kd_extra);
void kd_StrBuilder_append(kd_struct_StrBuilder* kd_self, kd_allocator kd_a, kd_slice_uint8_t kd_s);
void kd_StrBuilder_append_byte(kd_struct_StrBuilder* kd_self, kd_allocator kd_a, uint8_t kd_b);
void kd_StrBuilder_append_i64(kd_struct_StrBuilder* kd_self, kd_allocator kd_a, int64_t kd_v);
kd_slice_uint8_t kd_StrBuilder_build(kd_struct_StrBuilder kd_self, kd_allocator kd_a);
void kd_StrBuilder_deinit(kd_struct_StrBuilder kd_self, kd_allocator kd_a);
kd_struct_BitSet kd_BitSet_init(kd_allocator kd_a, uintptr_t kd_nbits);
void kd_BitSet_clear(kd_struct_BitSet* kd_self, uintptr_t kd_i);
void kd_BitSet_deinit(kd_struct_BitSet kd_self, kd_allocator kd_a);
kd_struct_Rng kd_Rng_init(uint64_t kd_seed);
uint64_t kd_Rng_next_u64(kd_struct_Rng* kd_self);
uint64_t kd_Rng_next_below(kd_struct_Rng* kd_self, uint64_t kd_n);
kd_struct_Crc32 kd_Crc32_init(void);
bool kd_Splitter_next(kd_struct_Splitter* kd_self);
bool kd_StrSplitter_next(kd_struct_StrSplitter* kd_self);
int32_t kd_Json_push_node(kd_struct_Json* kd_self, kd_allocator kd_a, uint8_t kd_kind);
void kd_Json_deinit(kd_struct_Json kd_self, kd_allocator kd_a);
kd_struct_Heap kd_Heap_init(kd_allocator kd_a);
void kd_Heap_grow(kd_struct_Heap* kd_self, kd_allocator kd_a);
void kd_Heap_push(kd_struct_Heap* kd_self, kd_allocator kd_a, int64_t kd_x);
void kd_Heap_clear(kd_struct_Heap* kd_self);
void kd_Heap_deinit(kd_struct_Heap kd_self, kd_allocator kd_a);
kd_struct_Sha256 kd_Sha256_init(void);
kd_struct_CsvRow kd_CsvRow_init(kd_allocator kd_a);
void kd_CsvRow_reserve_data(kd_struct_CsvRow* kd_self, kd_allocator kd_a, uintptr_t kd_extra);
void kd_CsvRow_push_byte(kd_struct_CsvRow* kd_self, kd_allocator kd_a, uint8_t kd_b);
void kd_CsvRow_end_field(kd_struct_CsvRow* kd_self, kd_allocator kd_a, uintptr_t kd_off);
void kd_CsvRow_push(kd_struct_CsvRow* kd_self, kd_allocator kd_a, kd_slice_uint8_t kd_f);
void kd_CsvRow_clear(kd_struct_CsvRow* kd_self);
void kd_CsvRow_deinit(kd_struct_CsvRow kd_self, kd_allocator kd_a);
uintptr_t kd_CsvRow_scan_from(kd_struct_CsvRow* kd_self, kd_allocator kd_a, kd_slice_uint8_t kd_src, uintptr_t kd_from);
kd_struct_CsvReader kd_CsvReader_init(kd_allocator kd_a, kd_slice_uint8_t kd_src);
bool kd_CsvReader_next(kd_struct_CsvReader* kd_self, kd_allocator kd_a);
void kd_CsvReader_deinit(kd_struct_CsvReader kd_self, kd_allocator kd_a);
kd_struct_BigInt kd_BigInt_wrap(kd_slice_int64_t kd_limbs, uintptr_t kd_n, bool kd_neg);
kd_struct_BigInt kd_BigInt_from_i64(kd_allocator kd_a, int64_t kd_v);
kd_struct_BigInt kd_BigInt_add_signed(kd_struct_BigInt kd_self, kd_allocator kd_a, kd_struct_BigInt kd_other, bool kd_other_neg);
kd_struct_BigInt kd_BigInt_add(kd_struct_BigInt kd_self, kd_allocator kd_a, kd_struct_BigInt kd_other);
void kd_BigInt_deinit(kd_struct_BigInt kd_self, kd_allocator kd_a);
kd_struct_Lexer kd_Lexer_init(kd_slice_uint8_t kd_src);
kd_struct_Token kd_Lexer_fail(kd_struct_Lexer* kd_self, uint8_t kd_code, uintptr_t kd_at);
kd_struct_Token kd_Lexer_make(kd_struct_Lexer* kd_self, uint8_t kd_kind, uintptr_t kd_w);
kd_struct_Token kd_Lexer_next(kd_struct_Lexer* kd_self);
kd_struct_Chain kd_Chain_init(void);
void kd_Chain_add(kd_struct_Chain* kd_self, kd_slice_struct_Node kd_nodes, int32_t kd_idx);
kd_struct_Parser kd_Parser_init(kd_allocator kd_a, kd_slice_uint8_t kd_src, kd_slice_struct_Token kd_toks);
int32_t kd_Parser_push_node(kd_struct_Parser* kd_self, kd_allocator kd_a, uint8_t kd_kind, uintptr_t kd_off, uintptr_t kd_end);
uintptr_t kd_Parser_nstart(kd_struct_Parser* kd_self, int32_t kd_n);
uintptr_t kd_Parser_nend(kd_struct_Parser* kd_self, int32_t kd_n);
void kd_Parser_set_abc(kd_struct_Parser* kd_self, int32_t kd_n, int32_t kd_av, int32_t kd_bv, int32_t kd_cv);
void kd_Parser_set_x(kd_struct_Parser* kd_self, int32_t kd_n, uintptr_t kd_off, uintptr_t kd_len);
void kd_Parser_set_y(kd_struct_Parser* kd_self, int32_t kd_n, uintptr_t kd_off, uintptr_t kd_len);
void kd_Parser_set_z(kd_struct_Parser* kd_self, int32_t kd_n, uintptr_t kd_off, uintptr_t kd_len);
void kd_Parser_add_flag(kd_struct_Parser* kd_self, int32_t kd_n, int64_t kd_f);
void kd_Parser_set_val(kd_struct_Parser* kd_self, int32_t kd_n, int64_t kd_v);
void kd_Parser_widen(kd_struct_Parser* kd_self, int32_t kd_n, uintptr_t kd_off, uintptr_t kd_end);
uint8_t kd_Parser_peek_kind(kd_struct_Parser* kd_self);
uintptr_t kd_Parser_peek_off(kd_struct_Parser* kd_self);
uintptr_t kd_Parser_peek_len(kd_struct_Parser* kd_self);
uint8_t kd_Parser_peek2_kind(kd_struct_Parser* kd_self);
uint8_t kd_Parser_peek3_kind(kd_struct_Parser* kd_self);
void kd_Parser_bump(kd_struct_Parser* kd_self);
bool kd_Parser_at_eof(kd_struct_Parser* kd_self);
bool kd_Parser_at(kd_struct_Parser* kd_self, uint8_t kd_k);
bool kd_Parser_eat(kd_struct_Parser* kd_self, uint8_t kd_k);
void kd_Parser_note(kd_struct_Parser* kd_self, int64_t kd_code, uintptr_t kd_p);
kd_err_void kd_Parser_expect(kd_struct_Parser* kd_self, uint8_t kd_k);
kd_err_void kd_Parser_expect_ident(kd_struct_Parser* kd_self);
kd_slice_uint8_t kd_Parser_peek_text(kd_struct_Parser* kd_self);
kd_err_int32_t kd_Parser_parse_module(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_item(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_import(kd_struct_Parser* kd_self, kd_allocator kd_a, uintptr_t kd_start);
kd_err_int32_t kd_Parser_parse_func_decl(kd_struct_Parser* kd_self, kd_allocator kd_a, bool kd_is_pub, uintptr_t kd_start);
kd_err_int32_t kd_Parser_parse_params(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_type_base(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_type(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_const(kd_struct_Parser* kd_self, kd_allocator kd_a, bool kd_is_pub, uintptr_t kd_start);
kd_err_void kd_Parser_parse_struct_body(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_struct_decl(kd_struct_Parser* kd_self, kd_allocator kd_a, bool kd_is_pub, uintptr_t kd_name_off, uintptr_t kd_name_len, uintptr_t kd_start);
kd_err_int32_t kd_Parser_parse_enum_decl(kd_struct_Parser* kd_self, kd_allocator kd_a, bool kd_is_pub, uintptr_t kd_name_off, uintptr_t kd_name_len, uintptr_t kd_start);
kd_err_int32_t kd_Parser_parse_union_decl(kd_struct_Parser* kd_self, kd_allocator kd_a, bool kd_is_pub, uintptr_t kd_name_off, uintptr_t kd_name_len, uintptr_t kd_start);
kd_err_int32_t kd_Parser_parse_error_set_decl(kd_struct_Parser* kd_self, kd_allocator kd_a, bool kd_is_pub, uintptr_t kd_name_off, uintptr_t kd_name_len, uintptr_t kd_start);
kd_err_int32_t kd_Parser_parse_test(kd_struct_Parser* kd_self, kd_allocator kd_a, uintptr_t kd_start);
kd_err_int32_t kd_Parser_parse_block(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_stmt(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_let(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_assign(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_return(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_if(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_while(kd_struct_Parser* kd_self, kd_allocator kd_a, bool kd_has_label, uintptr_t kd_l_off, uintptr_t kd_l_len);
kd_err_int32_t kd_Parser_parse_labeled_loop(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_loop_cont(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_for(kd_struct_Parser* kd_self, kd_allocator kd_a, bool kd_has_label, uintptr_t kd_l_off, uintptr_t kd_l_len);
kd_err_int32_t kd_Parser_parse_break_continue(kd_struct_Parser* kd_self, kd_allocator kd_a, uint8_t kd_kind);
kd_err_int32_t kd_Parser_parse_defer(kd_struct_Parser* kd_self, kd_allocator kd_a, uint8_t kd_kind);
kd_err_int32_t kd_Parser_parse_switch_label(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_switch(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_expr_stmt(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_expr(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_orelse(kd_struct_Parser* kd_self, kd_allocator kd_a);
int64_t kd_Parser_binop_at(kd_struct_Parser* kd_self, int64_t kd_level);
kd_err_int32_t kd_Parser_parse_binary(kd_struct_Parser* kd_self, kd_allocator kd_a, int64_t kd_level);
kd_err_int32_t kd_Parser_parse_unary(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_comptime(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_postfix(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_primary(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_array_elems(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_args(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_err_int32_t kd_Parser_parse_field_inits(kd_struct_Parser* kd_self, kd_allocator kd_a);
kd_struct_Mr kd_Mr_init(kd_allocator kd_a);
void kd_Mr_fail(kd_struct_Mr* kd_self, int64_t kd_code, uintptr_t kd_pos);
void kd_Mr_skip_std(kd_struct_Mr* kd_self, uintptr_t kd_pos);
void kd_Mr_put_src(kd_struct_Mr* kd_self, kd_allocator kd_a, kd_slice_uint8_t kd_s);
void kd_Mr_put_node(kd_struct_Mr* kd_self, kd_allocator kd_a, kd_struct_Node kd_n);
void kd_Mr_put_flat(kd_struct_Mr* kd_self, kd_allocator kd_a, int32_t kd_idx);
uintptr_t kd_Mr_put_path(kd_struct_Mr* kd_self, kd_allocator kd_a, kd_slice_uint8_t kd_p);
uintptr_t kd_Mr_add_file(kd_struct_Mr* kd_self, kd_allocator kd_a, kd_slice_uint8_t kd_norm, int64_t kd_state);
int64_t kd_Mr_find_file(kd_struct_Mr* kd_self, kd_slice_uint8_t kd_norm);
kd_struct_SsDet kd_SsDet_init(kd_slice_uint8_t kd_src, kd_slice_struct_Node kd_nodes, int32_t kd_root);
bool kd_SsDet_d_is_struct_name(kd_struct_SsDet* kd_self, kd_slice_uint8_t kd_name);
void kd_SsDet_hit(kd_struct_SsDet* kd_self, kd_slice_uint8_t kd_word, uintptr_t kd_pos);
kd_slice_uint8_t kd_SsDet_dname(kd_struct_SsDet* kd_self, int32_t kd_n);
void kd_SsDet_d_type(kd_struct_SsDet* kd_self, int32_t kd_n);
void kd_SsDet_d_targ(kd_struct_SsDet* kd_self, int32_t kd_n);
void kd_SsDet_d_args(kd_struct_SsDet* kd_self, int32_t kd_head);
int64_t kd_SsDet_d_count(kd_struct_SsDet* kd_self, int32_t kd_head);
void kd_SsDet_d_call(kd_struct_SsDet* kd_self, int32_t kd_n);
void kd_SsDet_d_expr(kd_struct_SsDet* kd_self, int32_t kd_n);
void kd_SsDet_d_place(kd_struct_SsDet* kd_self, int32_t kd_n);
void kd_SsDet_d_block(kd_struct_SsDet* kd_self, int32_t kd_n);
void kd_SsDet_d_stmt(kd_struct_SsDet* kd_self, int32_t kd_n);
kd_struct_Ck kd_Ck_init(kd_allocator kd_a, kd_slice_uint8_t kd_src, kd_slice_struct_Node kd_nodes);
void kd_Ck_deinit(kd_struct_Ck kd_self, kd_allocator kd_a);
bool kd_Ck_failed(kd_struct_Ck* kd_self);
void kd_Ck_fail(kd_struct_Ck* kd_self, int64_t kd_code, uintptr_t kd_pos);
kd_slice_uint8_t kd_Ck_cname(kd_struct_Ck* kd_self, int32_t kd_n);
int64_t kd_Ck_arr_intern(kd_struct_Ck* kd_self, int64_t kd_elem, int64_t kd_alen);
int64_t kd_Ck_arr_elem_of(kd_struct_Ck* kd_self, int64_t kd_t);
int64_t kd_Ck_arr_len_of(kd_struct_Ck* kd_self, int64_t kd_t);
int64_t kd_Ck_slice_of(kd_struct_Ck* kd_self, int64_t kd_elem);
int64_t kd_Ck_slice_elem_of(kd_struct_Ck* kd_self, int64_t kd_t);
int64_t kd_Ck_ptr_of(kd_struct_Ck* kd_self, int64_t kd_pointee);
bool kd_Ck_is_str(kd_struct_Ck* kd_self, int64_t kd_t);
int64_t kd_Ck_struct_id_of_name(kd_struct_Ck* kd_self, kd_slice_uint8_t kd_name);
int64_t kd_Ck_field_ty_of(kd_struct_Ck* kd_self, int64_t kd_sid, kd_slice_uint8_t kd_fname);
int64_t kd_Ck_resolve_field_ty(kd_struct_Ck* kd_self, int32_t kd_tnode, int64_t kd_owner_id);
int64_t kd_Ck_resolve_base(kd_struct_Ck* kd_self, kd_slice_uint8_t kd_name);
int64_t kd_Ck_resolve_ty(kd_struct_Ck* kd_self, int32_t kd_tnode);
void kd_Ck_push_scope(kd_struct_Ck* kd_self);
void kd_Ck_pop_scope(kd_struct_Ck* kd_self);
void kd_Ck_define(kd_struct_Ck* kd_self, uintptr_t kd_noff, uintptr_t kd_nlen, int64_t kd_ty, int64_t kd_m);
kd_struct_LkOut kd_Ck_lookup(kd_struct_Ck* kd_self, kd_slice_uint8_t kd_name);
int32_t kd_Ck_fn_of(kd_struct_Ck* kd_self, kd_slice_uint8_t kd_name);
kd_struct_EvOut kd_Ck_ev(kd_struct_Ck* kd_self, int32_t kd_n);
kd_struct_EvOut kd_Ck_ev_bin(kd_struct_Ck* kd_self, int64_t kd_op, kd_struct_EvOut kd_l, kd_struct_EvOut kd_r, uintptr_t kd_pos);
bool kd_Ck_is_flex(kd_struct_Ck* kd_self, int32_t kd_n);
int64_t kd_Ck_ck_expr(kd_struct_Ck* kd_self, int32_t kd_n, int64_t kd_expected);
int64_t kd_Ck_chain_len(kd_struct_Ck* kd_self, int32_t kd_head);
void kd_Ck_ck_int_at(kd_struct_Ck* kd_self, int32_t kd_n);
bool kd_Ck_ck_is_place(kd_struct_Ck* kd_self, int32_t kd_n);
int64_t kd_Ck_ck_alit(kd_struct_Ck* kd_self, int32_t kd_n);
int64_t kd_Ck_ck_index(kd_struct_Ck* kd_self, int32_t kd_n);
int64_t kd_Ck_ck_slicex(kd_struct_Ck* kd_self, int32_t kd_n);
int64_t kd_Ck_ck_field(kd_struct_Ck* kd_self, int32_t kd_n);
int64_t kd_Ck_field_type_of(kd_struct_Ck* kd_self, int64_t kd_base, kd_slice_uint8_t kd_fname, uintptr_t kd_pos);
int64_t kd_Ck_ck_slit(kd_struct_Ck* kd_self, int32_t kd_n);
int64_t kd_Ck_ck_as(kd_struct_Ck* kd_self, int32_t kd_n);
int64_t kd_Ck_ck_unary(kd_struct_Ck* kd_self, int32_t kd_n, int64_t kd_expected);
kd_struct_TyPair kd_Ck_ck_operands(kd_struct_Ck* kd_self, int32_t kd_l, int32_t kd_r, int64_t kd_expected);
int64_t kd_Ck_ck_binary(kd_struct_Ck* kd_self, int32_t kd_n, int64_t kd_expected);
int64_t kd_Ck_ck_call(kd_struct_Ck* kd_self, int32_t kd_n);
int64_t kd_Ck_arg_count(kd_struct_Ck* kd_self, int32_t kd_n);
void kd_Ck_ck_alloc_arg(kd_struct_Ck* kd_self, int32_t kd_n);
void kd_Ck_ck_cond(kd_struct_Ck* kd_self, int32_t kd_n);
void kd_Ck_ck_block(kd_struct_Ck* kd_self, int32_t kd_n);
void kd_Ck_ck_compound(kd_struct_Ck* kd_self, int64_t kd_place_ty, int32_t kd_rhs, uintptr_t kd_stmt_off);
kd_struct_RbOut kd_Ck_ck_index_base(kd_struct_Ck* kd_self, int32_t kd_n);
int64_t kd_Ck_ck_place(kd_struct_Ck* kd_self, int32_t kd_n);
void kd_Ck_ck_stmt(kd_struct_Ck* kd_self, int32_t kd_n);
void kd_Ck_ck_func(kd_struct_Ck* kd_self, int32_t kd_fnode);
void kd_Ck_ck_test(kd_struct_Ck* kd_self, int32_t kd_tnode);
kd_struct_Det kd_Det_init(kd_slice_uint8_t kd_src, kd_slice_struct_Node kd_nodes, int32_t kd_root);
kd_slice_uint8_t kd_Det_dt_name(kd_struct_Det* kd_self, int32_t kd_n);
bool kd_Det_is_type_param(kd_struct_Det* kd_self, kd_slice_uint8_t kd_name);
int32_t kd_Det_tc_node_of(kd_struct_Det* kd_self, kd_slice_uint8_t kd_name);
bool kd_Det_is_alias_name(kd_struct_Det* kd_self, kd_slice_uint8_t kd_name);
bool kd_Det_base_name_ok(kd_struct_Det* kd_self, kd_slice_uint8_t kd_name);
bool kd_Det_elem_name_ok(kd_struct_Det* kd_self, kd_slice_uint8_t kd_name);
void kd_Det_check_app(kd_struct_Det* kd_self, int32_t kd_n);
bool kd_Det_is_value_param(kd_struct_Det* kd_self, kd_slice_uint8_t kd_name);
int32_t kd_Det_gf_node_of(kd_struct_Det* kd_self, kd_slice_uint8_t kd_name);
bool kd_Det_is_struct_name(kd_struct_Det* kd_self, kd_slice_uint8_t kd_name);
void kd_Det_hit(kd_struct_Det* kd_self, kd_slice_uint8_t kd_word, uintptr_t kd_pos);
void kd_Det_check_type(kd_struct_Det* kd_self, int32_t kd_n);
bool kd_Det_place_rooted_in_name(kd_struct_Det* kd_self, int32_t kd_n);
void kd_Det_check_place(kd_struct_Det* kd_self, int32_t kd_n);
void kd_Det_check_expr_list(kd_struct_Det* kd_self, int32_t kd_head);
void kd_Det_check_expr(kd_struct_Det* kd_self, int32_t kd_n);
void kd_Det_check_block(kd_struct_Det* kd_self, int32_t kd_n);
void kd_Det_check_stmt(kd_struct_Det* kd_self, int32_t kd_n);
void kd_Det_check_fn(kd_struct_Det* kd_self, int32_t kd_n, bool kd_method);
void kd_Det_check_ctor(kd_struct_Det* kd_self, int32_t kd_n);
void kd_Det_check_fn_inner(kd_struct_Det* kd_self, int32_t kd_n, bool kd_method);
kd_struct_Em kd_Em_init(kd_allocator kd_a, kd_slice_uint8_t kd_src, kd_slice_struct_Node kd_nodes, int32_t kd_root);
int64_t kd_Em_arr_intern(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_elem, int64_t kd_alen);
int64_t kd_Em_arr_elem_of(kd_struct_Em* kd_self, int64_t kd_t);
int64_t kd_Em_arr_len_of(kd_struct_Em* kd_self, int64_t kd_t);
kd_slice_uint8_t kd_Em_arr_c_name(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t);
kd_slice_uint8_t kd_Em_cty_of(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t);
int64_t kd_Em_st_code_of(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name);
kd_slice_uint8_t kd_Em_st_c_name(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t);
int64_t kd_Em_st_field_ty(kd_struct_Em* kd_self, int64_t kd_t, kd_slice_uint8_t kd_fname);
kd_slice_uint8_t kd_Em_mangle_of(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t);
kd_slice_uint8_t kd_Em_sl_c_name(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t);
bool kd_Em_fn_has_comptime(kd_struct_Em* kd_self, int32_t kd_fnode);
int64_t kd_Em_gf_row_of(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name);
void kd_Em_push_gf(kd_struct_Em* kd_self, kd_allocator kd_a, uintptr_t kd_off, uintptr_t kd_len, int32_t kd_node);
void kd_Em_sb_push(kd_struct_Em* kd_self, kd_allocator kd_a, uintptr_t kd_noff, uintptr_t kd_nlen, bool kd_isty, int64_t kd_val);
int64_t kd_Em_sb_find(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name, bool kd_isty);
int64_t kd_Em_inst_find(kd_struct_Em* kd_self, int64_t kd_grow, uintptr_t kd_cand, uintptr_t kd_cend);
void kd_Em_inst_record(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_grow, uintptr_t kd_cand, uintptr_t kd_cend);
kd_struct_GcSub kd_Em_build_gcall_subst(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_grow, int32_t kd_calln);
int64_t kd_Em_gf_comptime_count(kd_struct_Em* kd_self, int32_t kd_gnode);
kd_slice_uint8_t kd_Em_inst_suffix(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_grow, uintptr_t kd_cand, uintptr_t kd_cend);
void kd_Em_sb_activate_inst(kd_struct_Em* kd_self, kd_allocator kd_a, uintptr_t kd_ii);
kd_slice_uint8_t kd_Em_tname(kd_struct_Em* kd_self, int32_t kd_n);
bool kd_Em_fn_is_ctor(kd_struct_Em* kd_self, int32_t kd_fnode);
kd_slice_uint8_t kd_Em_st_name_text(kd_struct_Em* kd_self, uintptr_t kd_i);
uintptr_t kd_Em_nm_add(kd_struct_Em* kd_self, kd_allocator kd_a, kd_slice_uint8_t kd_bytes);
int64_t kd_Em_tc_row_of(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name);
int64_t kd_Em_al_code_of(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name);
void kd_Em_tc_collect(kd_struct_Em* kd_self, kd_allocator kd_a);
int32_t kd_Em_tc_struct_node(kd_struct_Em* kd_self, int64_t kd_tcrow);
kd_slice_uint8_t kd_Em_app_name(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_tcrow, kd_slice_int64_t kd_args, uintptr_t kd_nargs);
void kd_Em_sb_activate_si(kd_struct_Em* kd_self, kd_allocator kd_a, uintptr_t kd_ii);
int64_t kd_Em_instantiate_ctor(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_tcrow, kd_slice_int64_t kd_args, uintptr_t kd_nargs);
int64_t kd_Em_mt_self_ty(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_pnode, int64_t kd_stcode, uintptr_t kd_strow);
int64_t kd_Em_app_ty(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n, bool kd_inst);
void kd_Em_alias_collect(kd_struct_Em* kd_self, kd_allocator kd_a);
int64_t kd_Em_app_expr_ty(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_tcrow, int32_t kd_calln);
int64_t kd_Em_app_expr_lookup(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_tcrow, int32_t kd_calln);
void kd_Em_drain_pending(kd_struct_Em* kd_self, kd_allocator kd_a);
void kd_Em_st_collect(kd_struct_Em* kd_self, kd_allocator kd_a);
int64_t kd_Em_st_resolve_field(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_tn);
int64_t kd_Em_base_code(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name);
int64_t kd_Em_en_code_of(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name);
kd_slice_uint8_t kd_Em_en_name_of(kd_struct_Em* kd_self, int64_t kd_ecode);
kd_slice_uint8_t kd_Em_en_c_name(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_ecode);
int64_t kd_Em_opt_intern(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_inner);
int64_t kd_Em_opt_inner_of(kd_struct_Em* kd_self, int64_t kd_t);
kd_slice_uint8_t kd_Em_opt_c_name(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t);
int64_t kd_Em_eu_intern(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_payload);
int64_t kd_Em_eu_payload_of(kd_struct_Em* kd_self, int64_t kd_t);
kd_slice_uint8_t kd_Em_eu_c_name(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t);
int64_t kd_Em_pt_intern(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_pointee, bool kd_local);
int64_t kd_Em_pt_pointee_of(kd_struct_Em* kd_self, int64_t kd_t);
int64_t kd_Em_pt_local_code(kd_struct_Em* kd_self, int64_t kd_pointee);
void kd_Em_pt_collect(kd_struct_Em* kd_self, kd_allocator kd_a);
void kd_Em_pt_note_fn(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_fnode);
void kd_Em_pt_note_block(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_block);
void kd_Em_pt_note_stmt(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n);
void kd_Em_pt_note_ty(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_tn);
int64_t kd_Em_er_intern(kd_struct_Em* kd_self, kd_allocator kd_a, uintptr_t kd_off, uintptr_t kd_len);
int64_t kd_Em_er_code_of(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name);
void kd_Em_er_collect(kd_struct_Em* kd_self, kd_allocator kd_a);
int64_t kd_Em_un_code_of(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name);
kd_slice_uint8_t kd_Em_un_name_of(kd_struct_Em* kd_self, int64_t kd_ucode);
kd_slice_uint8_t kd_Em_un_c_name(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_ucode);
int64_t kd_Em_un_var_index(kd_struct_Em* kd_self, int64_t kd_ucode, kd_slice_uint8_t kd_vname);
int64_t kd_Em_un_payload(kd_struct_Em* kd_self, int64_t kd_ucode, int64_t kd_idx);
kd_slice_uint8_t kd_Em_un_var_name(kd_struct_Em* kd_self, int64_t kd_ucode, int64_t kd_idx);
int64_t kd_Em_un_resolve_payload(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_tn);
void kd_Em_un_collect(kd_struct_Em* kd_self, kd_allocator kd_a);
void kd_Em_en_collect(kd_struct_Em* kd_self, kd_allocator kd_a);
void kd_Em_putc(kd_struct_Em* kd_self, kd_allocator kd_a, uint8_t kd_b);
void kd_Em_put(kd_struct_Em* kd_self, kd_allocator kd_a, kd_slice_uint8_t kd_s);
void kd_Em_line(kd_struct_Em* kd_self, kd_allocator kd_a, kd_slice_uint8_t kd_s);
void kd_Em_blank(kd_struct_Em* kd_self, kd_allocator kd_a);
kd_slice_uint8_t kd_Em_xname(kd_struct_Em* kd_self, int32_t kd_n);
int64_t kd_Em_set_pending_label(kd_struct_Em* kd_self, uintptr_t kd_off, uintptr_t kd_len);
void kd_Em_push_scope(kd_struct_Em* kd_self, kd_allocator kd_a, bool kd_is_loop, int32_t kd_cont, int64_t kd_raw_fi);
void kd_Em_pop_scope(kd_struct_Em* kd_self);
void kd_Em_push_defer(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n, bool kd_is_err);
void kd_Em_push_vt(kd_struct_Em* kd_self, kd_allocator kd_a, uintptr_t kd_off, uintptr_t kd_len, int64_t kd_ty);
void kd_Em_push_fn(kd_struct_Em* kd_self, kd_allocator kd_a, uintptr_t kd_off, uintptr_t kd_len, int64_t kd_ret, int32_t kd_node, int64_t kd_pstart, int64_t kd_pcount);
void kd_Em_push_fp(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t);
void kd_Em_push_const(kd_struct_Em* kd_self, kd_allocator kd_a, uintptr_t kd_off, uintptr_t kd_len, bool kd_isb, int64_t kd_val);
int64_t kd_Em_vt_lookup(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name);
int64_t kd_Em_fn_row_of(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name);
int64_t kd_Em_fn_ret_of(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name);
kd_struct_EvRes kd_Em_const_lookup(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name);
int64_t kd_Em_ty_base(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n);
int64_t kd_Em_ty_base_inst(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n);
int64_t kd_Em_arrparam_len(kd_struct_Em* kd_self, int32_t kd_n);
int64_t kd_Em_resolve_ty(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n);
kd_slice_uint8_t kd_Em_cty(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n);
kd_struct_EvRes kd_Em_eval(kd_struct_Em* kd_self, int32_t kd_n);
kd_struct_EvRes kd_Em_eval_binary(kd_struct_Em* kd_self, int64_t kd_op, kd_struct_EvRes kd_l, kd_struct_EvRes kd_r);
kd_slice_uint8_t kd_Em_trunc_back(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t, kd_slice_uint8_t kd_s);
kd_slice_uint8_t kd_Em_const_literal(kd_struct_Em* kd_self, kd_allocator kd_a, kd_struct_EvRes kd_v);
bool kd_Em_is_ptr_to_struct(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n);
int64_t kd_Em_type_of_expr(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n);
kd_slice_uint8_t kd_Em_emit_coerced(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n, int64_t kd_expected);
kd_slice_uint8_t kd_Em_coerce_str(kd_struct_Em* kd_self, kd_allocator kd_a, kd_slice_uint8_t kd_raw, int64_t kd_src, int64_t kd_expected);
kd_slice_uint8_t kd_Em_emit_binop_operand(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n, int32_t kd_sibling);
kd_slice_uint8_t kd_Em_emit_expr(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n);
bool kd_Em_any_defer_active(kd_struct_Em* kd_self, bool kd_inc_err);
int64_t kd_Em_defer_end(kd_struct_Em* kd_self, uintptr_t kd_idx);
void kd_Em_flush_scope(kd_struct_Em* kd_self, kd_allocator kd_a, uintptr_t kd_idx, bool kd_inc_err);
int64_t kd_Em_flush_to_labeled_loop(kd_struct_Em* kd_self, kd_allocator kd_a, kd_slice_uint8_t kd_name);
void kd_Em_flush_current(kd_struct_Em* kd_self, kd_allocator kd_a);
void kd_Em_flush_all(kd_struct_Em* kd_self, kd_allocator kd_a, bool kd_inc_err);
int64_t kd_Em_flush_to_loop(kd_struct_Em* kd_self, kd_allocator kd_a);
void kd_Em_emit_cont(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n);
void kd_Em_emit_loop_cont(kd_struct_Em* kd_self, kd_allocator kd_a, uintptr_t kd_idx);
void kd_Em_emit_assign(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n);
kd_slice_uint8_t kd_Em_emit_index_addr(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_basen, int32_t kd_idxn);
kd_slice_uint8_t kd_Em_emit_place(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n);
void kd_Em_emit_place_assign(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n);
void kd_Em_finish_return(kd_struct_Em* kd_self, kd_allocator kd_a, bool kd_has_val, kd_slice_uint8_t kd_es, bool kd_inc_err);
kd_slice_uint8_t kd_Em_emit_try(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_inner);
int64_t kd_Em_try_payload_type(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_inner);
kd_slice_uint8_t kd_Em_emit_catch_capture(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n);
kd_slice_uint8_t kd_Em_emit_catch_void(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n);
bool kd_Em_emit_if_capture(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n);
bool kd_Em_emit_if(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n);
kd_slice_uint8_t kd_Em_yname(kd_struct_Em* kd_self, int32_t kd_n);
bool kd_Em_emit_for(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n);
bool kd_Em_emit_stmt(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n);
bool kd_Em_emit_block(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_block, bool kd_is_loop, int32_t kd_cont);
bool kd_Em_emit_union_switch(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n, int64_t kd_ucode);
bool kd_Em_emit_switch(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n);
kd_slice_uint8_t kd_Em_emit_switch_label(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_label, int64_t kd_scrut_ty);
void kd_Em_put_params(kd_struct_Em* kd_self, kd_allocator kd_a, kd_struct_StrBuilder* kd_sb, int32_t kd_fnode);
void kd_Em_emit_func(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_fnode);
void kd_Em_emit_func_named(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_fnode, kd_slice_uint8_t kd_prefix, kd_slice_uint8_t kd_fname);
void kd_Em_collect_calls_expr(kd_struct_Em* kd_self, kd_allocator kd_a, kd_struct_PendList* kd_pend, kd_struct_PendList* kd_pendm, int32_t kd_n);
void kd_Em_collect_calls_block(kd_struct_Em* kd_self, kd_allocator kd_a, kd_struct_PendList* kd_pend, kd_struct_PendList* kd_pendm, int32_t kd_block);
void kd_Em_collect_calls_stmt(kd_struct_Em* kd_self, kd_allocator kd_a, kd_struct_PendList* kd_pend, kd_struct_PendList* kd_pendm, int32_t kd_n);
bool kd_Em_bu_name_hits(kd_struct_Em* kd_self, int32_t kd_n, int64_t kd_which);
bool kd_Em_bu_scan_expr(kd_struct_Em* kd_self, int32_t kd_n, int64_t kd_which);
bool kd_Em_bu_scan_block(kd_struct_Em* kd_self, int32_t kd_block, int64_t kd_which);
bool kd_Em_bu_scan_stmt(kd_struct_Em* kd_self, int32_t kd_n, int64_t kd_which);
bool kd_Em_bu_uses(kd_struct_Em* kd_self, int64_t kd_which);
kd_slice_uint8_t kd_Em_et_source_name(kd_struct_Em* kd_self, int64_t kd_t);
void kd_Em_compute_live(kd_struct_Em* kd_self, kd_allocator kd_a);
kd_slice_uint8_t kd_Em_pend_text(kd_struct_Em* kd_self, uintptr_t kd_off, uintptr_t kd_len);
void kd_Em_collect_signatures(kd_struct_Em* kd_self, kd_allocator kd_a);
int64_t kd_Em_st_index_of(kd_struct_Em* kd_self, uintptr_t kd_off, uintptr_t kd_len);
void kd_Em_push_mt(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_sid, uintptr_t kd_noff, uintptr_t kd_nlen, int64_t kd_ret, int32_t kd_node, int64_t kd_pstart, int64_t kd_pcount);
int64_t kd_Em_mt_row_of(kd_struct_Em* kd_self, int64_t kd_scode, kd_slice_uint8_t kd_name);
int64_t kd_Em_mt_ret_of(kd_struct_Em* kd_self, int64_t kd_scode, kd_slice_uint8_t kd_name);
void kd_Em_intern_elem(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_e);
void kd_Em_intern_ty(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n);
void kd_Em_intern_place(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n);
bool kd_Em_vt_has(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name);
void kd_Em_intern_expr(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n);
void kd_Em_intern_block(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_block);
void kd_Em_intern_stmt(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n);
void kd_Em_intern_scan_sigs(kd_struct_Em* kd_self, kd_allocator kd_a);
void kd_Em_intern_scan_bodies(kd_struct_Em* kd_self, kd_allocator kd_a);
void kd_Em_emit_one_slice(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_e);
void kd_Em_emit_one_array(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t);
void kd_Em_emit_type_defs(kd_struct_Em* kd_self, kd_allocator kd_a);
int64_t kd_Em_type_def_slot(kd_struct_Em* kd_self, int64_t kd_t);
void kd_Em_visit_type_def(kd_struct_Em* kd_self, kd_allocator kd_a, kd_slice_bool kd_seen, int64_t kd_t);
void kd_Em_emit_one_enum(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t);
void kd_Em_emit_one_union(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t);
void kd_Em_emit_one_optional(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t);
void kd_Em_emit_one_error_union(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t);
void kd_Em_emit_one_struct(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t);
void kd_Em_emit_prelude(kd_struct_Em* kd_self, kd_allocator kd_a);
void kd_Em_ct_collect(kd_struct_Em* kd_self, kd_allocator kd_a);
void kd_Em_emit_consts(kd_struct_Em* kd_self, kd_allocator kd_a);
void kd_Em_emit_forward_decls(kd_struct_Em* kd_self, kd_allocator kd_a);
kd_slice_uint8_t kd_Em_st_name_of(kd_struct_Em* kd_self, int64_t kd_scode);
void kd_Em_emit_func_defs(kd_struct_Em* kd_self, kd_allocator kd_a);
void kd_Em_emit_program_main(kd_struct_Em* kd_self, kd_allocator kd_a);
void kd_Em_emit_test_fn(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_idx, int32_t kd_tnode);
void kd_Em_emit_test_harness(kd_struct_Em* kd_self, kd_allocator kd_a);
void kd_Em_run(kd_struct_Em* kd_self, kd_allocator kd_a);
kd_struct_PendList kd_PendList_init(kd_allocator kd_a);
void kd_PendList_push(kd_struct_PendList* kd_self, kd_allocator kd_a, uintptr_t kd_off, uintptr_t kd_len);
bool kd_PendList_contains(kd_struct_PendList* kd_self, kd_slice_uint8_t kd_src, kd_slice_uint8_t kd_name);
void kd_PendList_deinit(kd_struct_PendList* kd_self, kd_allocator kd_a);
kd_struct_ArrayList__struct_SpanPair kd_ArrayList__struct_SpanPair_init(kd_allocator kd_a);
void kd_ArrayList__struct_SpanPair_push(kd_struct_ArrayList__struct_SpanPair* kd_self, kd_allocator kd_a, kd_struct_SpanPair kd_x);
kd_struct_SpanPair kd_ArrayList__struct_SpanPair_get(kd_struct_ArrayList__struct_SpanPair kd_self, uintptr_t kd_i);
void kd_ArrayList__struct_SpanPair_set(kd_struct_ArrayList__struct_SpanPair* kd_self, uintptr_t kd_i, kd_struct_SpanPair kd_x);
uintptr_t kd_ArrayList__struct_SpanPair_len(kd_struct_ArrayList__struct_SpanPair kd_self);
void kd_ArrayList__struct_SpanPair_deinit(kd_struct_ArrayList__struct_SpanPair kd_self, kd_allocator kd_a);
kd_struct_ArrayList__struct_Token kd_ArrayList__struct_Token_init(kd_allocator kd_a);
void kd_ArrayList__struct_Token_push(kd_struct_ArrayList__struct_Token* kd_self, kd_allocator kd_a, kd_struct_Token kd_x);
kd_struct_Token kd_ArrayList__struct_Token_get(kd_struct_ArrayList__struct_Token kd_self, uintptr_t kd_i);
void kd_ArrayList__struct_Token_set(kd_struct_ArrayList__struct_Token* kd_self, uintptr_t kd_i, kd_struct_Token kd_x);
uintptr_t kd_ArrayList__struct_Token_len(kd_struct_ArrayList__struct_Token kd_self);
void kd_ArrayList__struct_Token_deinit(kd_struct_ArrayList__struct_Token kd_self, kd_allocator kd_a);

bool kd_str_eq(kd_slice_uint8_t kd_a, kd_slice_uint8_t kd_b) {
    if (((kd_a).len != (kd_b).len)) {
        return (false);
    }
    uintptr_t kd_i = 0;
    while ((kd_i < (kd_a).len)) {
        if ((kd_slice_uint8_t_get(kd_a, kd_i) != kd_slice_uint8_t_get(kd_b, kd_i))) {
            return (false);
        }
        kd_i = kd_i + (1);
    }
    return (true);
}

kd_slice_uint8_t kd_fmt_i64(kd_allocator kd_a, int64_t kd_v) {
    int64_t kd_n = kd_v;
    if ((kd_v > 0)) {
        kd_n = (0 - kd_v);
    }
    uintptr_t kd_digits = 1;
    int64_t kd_t = kd_n;
    while ((kd_t <= (0 - 10))) {
        kd_t = (kd_t / 10);
        kd_digits = kd_digits + (1);
    }
    uintptr_t kd_total = kd_digits;
    if ((kd_v < 0)) {
        kd_total = kd_total + (1);
    }
    kd_slice_uint8_t kd_out = kd_slice_uint8_t_alloc((uintptr_t)(kd_total));
    if ((kd_v < 0)) {
        { int64_t __kd_idx0 = (0); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_out).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_out).ptr[__kd_idx0] = (45); }
    }
    int64_t kd_m = kd_n;
    uintptr_t kd_i = kd_total;
    uintptr_t kd_k = 0;
    while ((kd_k < kd_digits)) {
        kd_i = kd_i - (1);
        int64_t kd_d = (0 - (kd_m % 10));
        { int64_t __kd_idx1 = (kd_i); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_out).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_out).ptr[__kd_idx1] = (((uint8_t)((48 + kd_d)))); }
        kd_m = (kd_m / 10);
        kd_k = kd_k + (1);
    }
    return (kd_out);
}

uintptr_t kd_bitset_words_for(uintptr_t kd_nbits) {
    return (((kd_nbits + 63) / 64));
}

uint64_t kd_bitset_mask(uintptr_t kd_i) {
    return ((((uint64_t)(1)) << ((uint64_t)((kd_i % 64)))));
}

kd_slice_uint8_t kd_fmt_i64_pad(kd_allocator kd_a, int64_t kd_v, int64_t kd_width, bool kd_zero_pad) {
    kd_slice_uint8_t kd_body = kd_fmt_i64(kd_a, kd_v);
    if ((((int64_t)((kd_body).len)) >= kd_width)) {
        return (kd_body);
    }
    uintptr_t kd_total = ((uintptr_t)(kd_width));
    kd_slice_uint8_t kd_out = kd_slice_uint8_t_alloc((uintptr_t)(kd_total));
    uintptr_t kd_i = 0;
    uintptr_t kd_src = 0;
    if ((kd_zero_pad && (kd_v < 0))) {
        { int64_t __kd_idx0 = (0); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_out).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_out).ptr[__kd_idx0] = (45); }
        kd_i = 1;
        kd_src = 1;
    }
    uint8_t kd_pad = 32;
    if (kd_zero_pad) {
        kd_pad = 48;
    }
    uintptr_t kd_stop = (kd_total - ((kd_body).len - kd_src));
    while ((kd_i < kd_stop)) {
        { int64_t __kd_idx1 = (kd_i); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_out).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_out).ptr[__kd_idx1] = (kd_pad); }
        kd_i = kd_i + (1);
    }
    while ((kd_src < (kd_body).len)) {
        { int64_t __kd_idx2 = (kd_i); if (__kd_idx2 < 0 || (uint64_t)__kd_idx2 >= (kd_out).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_out).ptr[__kd_idx2] = (kd_slice_uint8_t_get(kd_body, kd_src)); }
        kd_i = kd_i + (1);
        kd_src = kd_src + (1);
    }
    free((kd_body).ptr);
    return (kd_out);
}

int32_t kd_baseenc_hex_val(uint8_t kd_c) {
    if (((kd_c >= 48) && (kd_c <= 57))) {
        return ((((int32_t)(kd_c)) - 48));
    }
    if (((kd_c >= 97) && (kd_c <= 102))) {
        return ((((int32_t)(kd_c)) - 87));
    }
    if (((kd_c >= 65) && (kd_c <= 70))) {
        return ((((int32_t)(kd_c)) - 55));
    }
    return ((0 - 1));
}

bool kd_strops_match_at(kd_slice_uint8_t kd_s, kd_slice_uint8_t kd_needle, uintptr_t kd_at) {
    if (((kd_at + (kd_needle).len) > (kd_s).len)) {
        return (false);
    }
    uintptr_t kd_k = 0;
    while ((kd_k < (kd_needle).len)) {
        if ((kd_slice_uint8_t_get(kd_s, (kd_at + kd_k)) != kd_slice_uint8_t_get(kd_needle, kd_k))) {
            return (false);
        }
        kd_k = kd_k + (1);
    }
    return (true);
}

int64_t kd_strops_find_from(kd_slice_uint8_t kd_s, kd_slice_uint8_t kd_needle, uintptr_t kd_start) {
    if (((kd_needle).len > (kd_s).len)) {
        return ((0 - 1));
    }
    uintptr_t kd_i = kd_start;
    uintptr_t kd_last = ((kd_s).len - (kd_needle).len);
    while ((kd_i <= kd_last)) {
        if (kd_strops_match_at(kd_s, kd_needle, kd_i)) {
            return (((int64_t)(kd_i)));
        }
        kd_i = kd_i + (1);
    }
    return ((0 - 1));
}

void kd_heap_sift_up(kd_slice_int64_t kd_xs, uintptr_t kd_start) {
    uintptr_t kd_i = kd_start;
    while ((kd_i > 0)) {
        uintptr_t kd_parent = ((kd_i - 1) / 2);
        if ((kd_slice_int64_t_get(kd_xs, kd_parent) >= kd_slice_int64_t_get(kd_xs, kd_i))) {
            break;
        }
        int64_t kd_t = kd_slice_int64_t_get(kd_xs, kd_parent);
        { int64_t __kd_idx0 = (kd_parent); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_xs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_xs).ptr[__kd_idx0] = (kd_slice_int64_t_get(kd_xs, kd_i)); }
        { int64_t __kd_idx1 = (kd_i); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_xs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_xs).ptr[__kd_idx1] = (kd_t); }
        kd_i = kd_parent;
    }
}

kd_arr_uint8_t_64 kd_sha256_zero_block(void) {
    return (((kd_arr_uint8_t_64){ .data = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }));
}

void kd_bigint_add_into(kd_slice_int64_t kd_x, uintptr_t kd_xn, kd_slice_int64_t kd_y, uintptr_t kd_yn, kd_slice_int64_t kd_out) {
    uintptr_t kd_n = kd_xn;
    if ((kd_yn > kd_n)) {
        kd_n = kd_yn;
    }
    int64_t kd_carry = 0;
    uintptr_t kd_i = 0;
    while ((kd_i < kd_n)) {
        int64_t kd_s = kd_carry;
        if ((kd_i < kd_xn)) {
            kd_s = kd_s + (kd_slice_int64_t_get(kd_x, kd_i));
        }
        if ((kd_i < kd_yn)) {
            kd_s = kd_s + (kd_slice_int64_t_get(kd_y, kd_i));
        }
        if ((kd_s >= kd_BIGINT_BASE)) {
            kd_s = kd_s - (kd_BIGINT_BASE);
            kd_carry = 1;
        } else {
            kd_carry = 0;
        }
        { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_out).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_out).ptr[__kd_idx0] = (kd_s); }
        kd_i = kd_i + (1);
    }
    { int64_t __kd_idx1 = (kd_n); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_out).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_out).ptr[__kd_idx1] = (kd_carry); }
}

void kd_bigint_sub_into(kd_slice_int64_t kd_x, uintptr_t kd_xn, kd_slice_int64_t kd_y, uintptr_t kd_yn, kd_slice_int64_t kd_out) {
    int64_t kd_borrow = 0;
    uintptr_t kd_i = 0;
    while ((kd_i < kd_xn)) {
        int64_t kd_d = (kd_slice_int64_t_get(kd_x, kd_i) - kd_borrow);
        if ((kd_i < kd_yn)) {
            kd_d = kd_d - (kd_slice_int64_t_get(kd_y, kd_i));
        }
        if ((kd_d < 0)) {
            kd_d = kd_d + (kd_BIGINT_BASE);
            kd_borrow = 1;
        } else {
            kd_borrow = 0;
        }
        { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_out).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_out).ptr[__kd_idx0] = (kd_d); }
        kd_i = kd_i + (1);
    }
}

int32_t kd_bigint_cmp_mag(kd_slice_int64_t kd_x, uintptr_t kd_xn, kd_slice_int64_t kd_y, uintptr_t kd_yn) {
    if ((kd_xn != kd_yn)) {
        if ((kd_xn < kd_yn)) {
            return ((0 - 1));
        }
        return (1);
    }
    uintptr_t kd_i = kd_xn;
    while ((kd_i > 0)) {
        kd_i = kd_i - (1);
        if ((kd_slice_int64_t_get(kd_x, kd_i) != kd_slice_int64_t_get(kd_y, kd_i))) {
            if ((kd_slice_int64_t_get(kd_x, kd_i) < kd_slice_int64_t_get(kd_y, kd_i))) {
                return ((0 - 1));
            }
            return (1);
        }
    }
    return (0);
}

bool kd_lx_is_ident_start(uint8_t kd_b) {
    if ((kd_b == 95)) {
        return (true);
    }
    if (((kd_b >= 97) && (kd_b <= 122))) {
        return (true);
    }
    if (((kd_b >= 65) && (kd_b <= 90))) {
        return (true);
    }
    return (false);
}

bool kd_lx_is_ident_continue(uint8_t kd_b) {
    if (kd_lx_is_ident_start(kd_b)) {
        return (true);
    }
    return (kd_lx_is_digit(kd_b));
}

bool kd_lx_is_digit(uint8_t kd_b) {
    if (((kd_b >= 48) && (kd_b <= 57))) {
        return (true);
    }
    return (false);
}

uintptr_t kd_lx_utf8_len(uint8_t kd_b) {
    if ((kd_b < 128)) {
        return (1);
    }
    if (((kd_b >> 5) == 6)) {
        return (2);
    }
    if (((kd_b >> 4) == 14)) {
        return (3);
    }
    if (((kd_b >> 3) == 30)) {
        return (4);
    }
    return (1);
}

int64_t kd_lx_int_base(kd_slice_uint8_t kd_w) {
    if ((((kd_w).len >= 2) && (kd_slice_uint8_t_get(kd_w, 0) == 48))) {
        uint8_t kd_p = kd_slice_uint8_t_get(kd_w, 1);
        if (((kd_p == 120) || (kd_p == 88))) {
            return (16);
        }
        if (((kd_p == 98) || (kd_p == 66))) {
            return (2);
        }
    }
    return (10);
}

int64_t kd_lx_int_value(kd_slice_uint8_t kd_w) {
    int64_t kd_base = kd_lx_int_base(kd_w);
    int64_t kd_acc = 0;
    uintptr_t kd_i = 0;
    if ((kd_base != 10)) {
        kd_i = 2;
    }
    if ((kd_i == (kd_w).len)) {
        return ((-1));
    }
    while ((kd_i < (kd_w).len)) {
        int64_t kd_d = ((int64_t)(kd_baseenc_hex_val(kd_slice_uint8_t_get(kd_w, kd_i))));
        if (((kd_d < 0) || (kd_d >= kd_base))) {
            return ((-1));
        }
        if ((kd_acc > ((9223372036854775807 - kd_d) / kd_base))) {
            return ((-1));
        }
        kd_acc = ((kd_acc * kd_base) + kd_d);
        kd_i = kd_i + (1);
    }
    return (kd_acc);
}

uint8_t kd_lx_kw_kind(kd_slice_uint8_t kd_w) {
    if (((kd_w).len == 2)) {
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"fn", .len = 2 }))) {
            return (kd_TK_KW_FN);
        }
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"if", .len = 2 }))) {
            return (kd_TK_KW_IF);
        }
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"or", .len = 2 }))) {
            return (kd_TK_KW_OR);
        }
    }
    if (((kd_w).len == 3)) {
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"pub", .len = 3 }))) {
            return (kd_TK_KW_PUB);
        }
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"var", .len = 3 }))) {
            return (kd_TK_KW_VAR);
        }
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"and", .len = 3 }))) {
            return (kd_TK_KW_AND);
        }
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"try", .len = 3 }))) {
            return (kd_TK_KW_TRY);
        }
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"for", .len = 3 }))) {
            return (kd_TK_KW_FOR);
        }
    }
    if (((kd_w).len == 4)) {
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"else", .len = 4 }))) {
            return (kd_TK_KW_ELSE);
        }
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"test", .len = 4 }))) {
            return (kd_TK_KW_TEST);
        }
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"true", .len = 4 }))) {
            return (kd_TK_KW_TRUE);
        }
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"null", .len = 4 }))) {
            return (kd_TK_KW_NULL);
        }
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"enum", .len = 4 }))) {
            return (kd_TK_KW_ENUM);
        }
    }
    if (((kd_w).len == 5)) {
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"const", .len = 5 }))) {
            return (kd_TK_KW_CONST);
        }
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"while", .len = 5 }))) {
            return (kd_TK_KW_WHILE);
        }
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"break", .len = 5 }))) {
            return (kd_TK_KW_BREAK);
        }
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"defer", .len = 5 }))) {
            return (kd_TK_KW_DEFER);
        }
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"false", .len = 5 }))) {
            return (kd_TK_KW_FALSE);
        }
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"catch", .len = 5 }))) {
            return (kd_TK_KW_CATCH);
        }
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"error", .len = 5 }))) {
            return (kd_TK_KW_ERROR);
        }
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"union", .len = 5 }))) {
            return (kd_TK_KW_UNION);
        }
    }
    if (((kd_w).len == 6)) {
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"return", .len = 6 }))) {
            return (kd_TK_KW_RETURN);
        }
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"struct", .len = 6 }))) {
            return (kd_TK_KW_STRUCT);
        }
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"orelse", .len = 6 }))) {
            return (kd_TK_KW_ORELSE);
        }
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"switch", .len = 6 }))) {
            return (kd_TK_KW_SWITCH);
        }
    }
    if (((kd_w).len == 8)) {
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"continue", .len = 8 }))) {
            return (kd_TK_KW_CONTINUE);
        }
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"comptime", .len = 8 }))) {
            return (kd_TK_KW_COMPTIME);
        }
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"errdefer", .len = 8 }))) {
            return (kd_TK_KW_ERRDEFER);
        }
    }
    if (((kd_w).len == 11)) {
        if (kd_str_eq(kd_w, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"unreachable", .len = 11 }))) {
            return (kd_TK_KW_UNREACHABLE);
        }
    }
    return (kd_TK_IDENT);
}

int64_t kd_ps_assign_op(uint8_t kd_k) {
    if ((kd_k == kd_TK_EQ)) {
        return ((0 - 1));
    }
    if ((kd_k == kd_TK_PLUSEQ)) {
        return (kd_OPC_ADD);
    }
    if ((kd_k == kd_TK_MINUSEQ)) {
        return (kd_OPC_SUB);
    }
    if ((kd_k == kd_TK_STAREQ)) {
        return (kd_OPC_MUL);
    }
    if ((kd_k == kd_TK_SLASHEQ)) {
        return (kd_OPC_DIV);
    }
    if ((kd_k == kd_TK_PERCENTEQ)) {
        return (kd_OPC_REM);
    }
    return ((0 - 2));
}

kd_slice_uint8_t kd_mr_dir_of(kd_allocator kd_a, kd_slice_uint8_t kd_p) {
    int64_t kd_last = (0 - 1);
    uintptr_t kd_i = 0;
    while ((kd_i < (kd_p).len)) {
        if ((kd_slice_uint8_t_get(kd_p, kd_i) == 47)) {
            kd_last = ((int64_t)(kd_i));
        }
        kd_i = kd_i + (1);
    }
    if ((kd_last < 0)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"", .len = 0 }));
    }
    return ((( (0) < 0 || ((((uintptr_t)(kd_last)) + 1)) < (0) || ((((uintptr_t)(kd_last)) + 1)) > ((kd_p).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = (kd_p).ptr + (0), .len = ((((uintptr_t)(kd_last)) + 1)) - (0) }));
}

kd_slice_uint8_t kd_mr_basename(kd_slice_uint8_t kd_p) {
    int64_t kd_last = (0 - 1);
    uintptr_t kd_i = 0;
    while ((kd_i < (kd_p).len)) {
        if ((kd_slice_uint8_t_get(kd_p, kd_i) == 47)) {
            kd_last = ((int64_t)(kd_i));
        }
        kd_i = kd_i + (1);
    }
    if ((kd_last < 0)) {
        return (kd_p);
    }
    return ((( ((((uintptr_t)(kd_last)) + 1)) < 0 || ((kd_p).len) < ((((uintptr_t)(kd_last)) + 1)) || ((kd_p).len) > ((kd_p).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = (kd_p).ptr + ((((uintptr_t)(kd_last)) + 1)), .len = ((kd_p).len) - ((((uintptr_t)(kd_last)) + 1)) }));
}

kd_slice_uint8_t kd_mr_normalize(kd_allocator kd_a, kd_slice_uint8_t kd_p) {
    uintptr_t kd_segs = 1;
    uintptr_t kd_i = 0;
    while ((kd_i < (kd_p).len)) {
        if ((kd_slice_uint8_t_get(kd_p, kd_i) == 47)) {
            kd_segs = kd_segs + (1);
        }
        kd_i = kd_i + (1);
    }
    kd_slice_uintptr_t kd_offs = kd_slice_uintptr_t_alloc((uintptr_t)(kd_segs));
    kd_slice_uintptr_t kd_lens = kd_slice_uintptr_t_alloc((uintptr_t)(kd_segs));
    uintptr_t kd_count = 0;
    uintptr_t kd_start = 0;
    kd_i = 0;
    while ((kd_i <= (kd_p).len)) {
        bool kd_at_end = (kd_i == (kd_p).len);
        bool kd_is_sep = false;
        if ((!kd_at_end)) {
            kd_is_sep = (kd_slice_uint8_t_get(kd_p, kd_i) == 47);
        }
        if ((kd_at_end || kd_is_sep)) {
            kd_slice_uint8_t kd_seg = (( (kd_start) < 0 || (kd_i) < (kd_start) || (kd_i) > ((kd_p).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = (kd_p).ptr + (kd_start), .len = (kd_i) - (kd_start) });
            if ((((kd_seg).len == 0) || kd_str_eq(kd_seg, ((kd_slice_uint8_t){ .ptr = (uint8_t *)".", .len = 1 })))) {
            } else if (kd_str_eq(kd_seg, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"..", .len = 2 }))) {
                bool kd_poppable = (kd_count > 0);
                if (kd_poppable) {
                    kd_slice_uint8_t kd_top = (( (kd_slice_uintptr_t_get(kd_offs, (kd_count - 1))) < 0 || ((kd_slice_uintptr_t_get(kd_offs, (kd_count - 1)) + kd_slice_uintptr_t_get(kd_lens, (kd_count - 1)))) < (kd_slice_uintptr_t_get(kd_offs, (kd_count - 1))) || ((kd_slice_uintptr_t_get(kd_offs, (kd_count - 1)) + kd_slice_uintptr_t_get(kd_lens, (kd_count - 1)))) > ((kd_p).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = (kd_p).ptr + (kd_slice_uintptr_t_get(kd_offs, (kd_count - 1))), .len = ((kd_slice_uintptr_t_get(kd_offs, (kd_count - 1)) + kd_slice_uintptr_t_get(kd_lens, (kd_count - 1)))) - (kd_slice_uintptr_t_get(kd_offs, (kd_count - 1))) });
                    if (kd_str_eq(kd_top, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"..", .len = 2 }))) {
                        kd_poppable = false;
                    }
                }
                if (kd_poppable) {
                    kd_count = kd_count - (1);
                } else {
                    { int64_t __kd_idx0 = (kd_count); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_offs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_offs).ptr[__kd_idx0] = (kd_start); }
                    { int64_t __kd_idx1 = (kd_count); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_lens).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_lens).ptr[__kd_idx1] = ((kd_seg).len); }
                    kd_count = kd_count + (1);
                }
            } else {
                { int64_t __kd_idx2 = (kd_count); if (__kd_idx2 < 0 || (uint64_t)__kd_idx2 >= (kd_offs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_offs).ptr[__kd_idx2] = (kd_start); }
                { int64_t __kd_idx3 = (kd_count); if (__kd_idx3 < 0 || (uint64_t)__kd_idx3 >= (kd_lens).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_lens).ptr[__kd_idx3] = ((kd_seg).len); }
                kd_count = kd_count + (1);
            }
            kd_start = (kd_i + 1);
        }
        kd_i = kd_i + (1);
    }
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    if ((((kd_p).len > 0) && (kd_slice_uint8_t_get(kd_p, 0) == 47))) {
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"/", .len = 1 }));
    }
    uintptr_t kd_k = 0;
    while ((kd_k < kd_count)) {
        if ((kd_k > 0)) {
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"/", .len = 1 }));
        }
        kd_StrBuilder_append((&(kd_sb)), kd_a, (( (kd_slice_uintptr_t_get(kd_offs, kd_k)) < 0 || ((kd_slice_uintptr_t_get(kd_offs, kd_k) + kd_slice_uintptr_t_get(kd_lens, kd_k))) < (kd_slice_uintptr_t_get(kd_offs, kd_k)) || ((kd_slice_uintptr_t_get(kd_offs, kd_k) + kd_slice_uintptr_t_get(kd_lens, kd_k))) > ((kd_p).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = (kd_p).ptr + (kd_slice_uintptr_t_get(kd_offs, kd_k)), .len = ((kd_slice_uintptr_t_get(kd_offs, kd_k) + kd_slice_uintptr_t_get(kd_lens, kd_k))) - (kd_slice_uintptr_t_get(kd_offs, kd_k)) }));
        kd_k = kd_k + (1);
    }
    kd_slice_uint8_t kd_out = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    free((kd_offs).ptr);
    free((kd_lens).ptr);
    return (kd_out);
}

kd_slice_uint8_t kd_mr_join(kd_allocator kd_a, kd_slice_uint8_t kd_dir, kd_slice_uint8_t kd_rel) {
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_dir);
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_rel);
    kd_slice_uint8_t kd_joined = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    kd_slice_uint8_t kd_norm = kd_mr_normalize(kd_a, kd_joined);
    free((kd_joined).ptr);
    return (kd_norm);
}

int32_t kd_mr_load(kd_struct_Mr* kd_mr, kd_allocator kd_a, kd_slice_uint8_t kd_fsrc, bool kd_is_root) {
    kd_struct_ArrayList__struct_Token kd_toks = kd_ArrayList__struct_Token_init(kd_a);
    kd_struct_Lexer kd_lx = kd_Lexer_init(kd_fsrc);
    while (true) {
        kd_struct_Token kd_t = kd_Lexer_next((&(kd_lx)));
        if (((kd_t).kd_kind == kd_TK_ERROR)) {
            if (kd_is_root) {
                kd_Mr_fail(kd_mr, ((int64_t)((kd_t).kd_len)), ((*(kd_mr)).kd_src_len + (kd_t).kd_off));
            } else {
                kd_Mr_fail(kd_mr, 294, 0);
            }
            return ((0 - 1));
        }
        kd_ArrayList__struct_Token_push((&(kd_toks)), kd_a, kd_t);
        if (((kd_t).kd_kind == kd_TK_EOF)) {
            break;
        }
    }
    kd_struct_Parser kd_p = kd_Parser_init(kd_a, kd_fsrc, (( (0) < 0 || ((kd_toks).kd_count) < (0) || ((kd_toks).kd_count) > (((kd_toks).kd_items).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_struct_Token){0}) : (kd_slice_struct_Token){ .ptr = ((kd_toks).kd_items).ptr + (0), .len = ((kd_toks).kd_count) - (0) }));
    int32_t kd_items = kd_err_int32_t_catch(kd_Parser_parse_module((&(kd_p)), kd_a), (0 - 1));
    if ((kd_p).kd_failed) {
        if (kd_is_root) {
            kd_Mr_fail(kd_mr, (kd_p).kd_ecode, ((*(kd_mr)).kd_src_len + (kd_p).kd_epos));
        } else {
            kd_Mr_fail(kd_mr, 294, 0);
        }
        return ((0 - 1));
    }
    uintptr_t kd_sbase = (*(kd_mr)).kd_src_len;
    int32_t kd_nbase = ((int32_t)((*(kd_mr)).kd_nd_len));
    kd_Mr_put_src(kd_mr, kd_a, kd_fsrc);
    uintptr_t kd_i = 0;
    while ((kd_i < (kd_p).kd_count)) {
        kd_struct_Node kd_n = kd_slice_struct_Node_get((kd_p).kd_nodes, kd_i);
        ((kd_n).kd_off) = (((kd_n).kd_off + kd_sbase));
        ((kd_n).kd_xoff) = (((kd_n).kd_xoff + kd_sbase));
        ((kd_n).kd_yoff) = (((kd_n).kd_yoff + kd_sbase));
        ((kd_n).kd_zoff) = (((kd_n).kd_zoff + kd_sbase));
        if (((kd_n).kd_a >= 0)) {
            ((kd_n).kd_a) = (((kd_n).kd_a + kd_nbase));
        }
        if (((kd_n).kd_b >= 0)) {
            ((kd_n).kd_b) = (((kd_n).kd_b + kd_nbase));
        }
        if (((kd_n).kd_c >= 0)) {
            ((kd_n).kd_c) = (((kd_n).kd_c + kd_nbase));
        }
        if (((kd_n).kd_next >= 0)) {
            ((kd_n).kd_next) = (((kd_n).kd_next + kd_nbase));
        }
        kd_Mr_put_node(kd_mr, kd_a, kd_n);
        kd_i = kd_i + (1);
    }
    if ((kd_items < 0)) {
        return ((0 - 1));
    }
    return ((kd_items + kd_nbase));
}

void kd_mr_resolve_file(kd_struct_Mr* kd_mr, kd_allocator kd_a, kd_slice_uint8_t kd_norm, uintptr_t kd_import_pos, bool kd_is_root) {
    if (((*(kd_mr)).kd_kind != kd_MR_OK)) {
        return;
    }
    kd_slice_uint8_t kd_base = kd_mr_basename(kd_norm);
    kd_slice_uint8_t kd_fsrc = kd_read_file((kd_a), (kd_norm));
    kd_slice_uint8_t kd_key = kd_norm;
    bool kd_is_std = false;
    if (((kd_str_eq(kd_base, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"std", .len = 3 })) || kd_str_eq(kd_base, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"std.ks", .len = 6 }))) && ((kd_fsrc).len == 0))) {
        kd_slice_uint8_t kd_stdsrc = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"", .len = 0 });
        if (((*(kd_mr)).kd_std_len > 0)) {
            kd_stdsrc = kd_read_file((kd_a), ((( ((*(kd_mr)).kd_std_off) < 0 || (((*(kd_mr)).kd_std_off + (*(kd_mr)).kd_std_len)) < ((*(kd_mr)).kd_std_off) || (((*(kd_mr)).kd_std_off + (*(kd_mr)).kd_std_len)) > (((*(kd_mr)).kd_pbuf).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_mr)).kd_pbuf).ptr + ((*(kd_mr)).kd_std_off), .len = (((*(kd_mr)).kd_std_off + (*(kd_mr)).kd_std_len)) - ((*(kd_mr)).kd_std_off) })));
        }
        if (((kd_stdsrc).len == 0)) {
            kd_Mr_skip_std(kd_mr, kd_import_pos);
            return;
        }
        kd_is_std = true;
        kd_key = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"<std>", .len = 5 });
        kd_fsrc = kd_stdsrc;
        if ((kd_Mr_find_file(kd_mr, kd_key) >= 0)) {
            return;
        }
    }
    if ((!kd_is_std)) {
        int64_t kd_slot = kd_Mr_find_file(kd_mr, kd_norm);
        if ((kd_slot >= 0)) {
            if (((kd_slice_struct_MrFile_get((*(kd_mr)).kd_files, ((uintptr_t)(kd_slot)))).kd_state == 1)) {
                kd_Mr_fail(kd_mr, 292, kd_import_pos);
            }
            return;
        }
        if ((((kd_fsrc).len == 0) && (!kd_is_root))) {
            kd_Mr_fail(kd_mr, 291, kd_import_pos);
            return;
        }
    }
    uintptr_t kd_me = kd_Mr_add_file(kd_mr, kd_a, kd_key, 1);
    int32_t kd_items = kd_mr_load(kd_mr, kd_a, kd_fsrc, kd_is_root);
    if (((*(kd_mr)).kd_kind != kd_MR_OK)) {
        (kd_slice_struct_MrFile_at((*(kd_mr)).kd_files, kd_me)->kd_state) = (2);
        return;
    }
    kd_slice_uint8_t kd_dir = kd_mr_dir_of(kd_a, kd_key);
    int32_t kd_cur = kd_items;
    while ((kd_cur >= 0)) {
        if (((*(kd_mr)).kd_kind != kd_MR_OK)) {
            break;
        }
        uintptr_t kd_u = ((uintptr_t)(kd_cur));
        if (((kd_slice_struct_Node_get((*(kd_mr)).kd_nodes, kd_u)).kd_kind == kd_ND_IMPORT)) {
            kd_slice_uint8_t kd_raw = kd_es_decode_str(kd_a, (*(kd_mr)).kd_src, (kd_slice_struct_Node_get((*(kd_mr)).kd_nodes, kd_u)).kd_xoff, (kd_slice_struct_Node_get((*(kd_mr)).kd_nodes, kd_u)).kd_xlen);
            kd_slice_uint8_t kd_target = kd_mr_join(kd_a, kd_dir, kd_raw);
            kd_mr_resolve_file(kd_mr, kd_a, kd_target, (kd_slice_struct_Node_get((*(kd_mr)).kd_nodes, kd_u)).kd_off, false);
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_mr)).kd_nodes, kd_u)).kd_next;
    }
    if (((*(kd_mr)).kd_kind != kd_MR_OK)) {
        (kd_slice_struct_MrFile_at((*(kd_mr)).kd_files, kd_me)->kd_state) = (2);
        return;
    }
    kd_cur = kd_items;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u2 = ((uintptr_t)(kd_cur));
        if (((kd_slice_struct_Node_get((*(kd_mr)).kd_nodes, kd_u2)).kd_kind != kd_ND_IMPORT)) {
            kd_Mr_put_flat(kd_mr, kd_a, kd_cur);
        } else {
            if (((*(kd_mr)).kd_first_import < 0)) {
                ((*(kd_mr)).kd_first_import) = (((int64_t)((kd_slice_struct_Node_get((*(kd_mr)).kd_nodes, kd_u2)).kd_off)));
            }
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_mr)).kd_nodes, kd_u2)).kd_next;
    }
    (kd_slice_struct_MrFile_at((*(kd_mr)).kd_files, kd_me)->kd_state) = (2);
}

bool kd_mr_named(kd_slice_struct_Node kd_nodes, int32_t kd_n) {
    uint8_t kd_k = (kd_slice_struct_Node_get(kd_nodes, ((uintptr_t)(kd_n)))).kd_kind;
    return (((((((kd_k == kd_ND_FN) || (kd_k == kd_ND_CONST)) || (kd_k == kd_ND_STRUCT)) || (kd_k == kd_ND_ENUM)) || (kd_k == kd_ND_UNION)) || (kd_k == kd_ND_ERRSET)));
}

kd_struct_MrOut kd_mr_resolve(kd_allocator kd_a, kd_slice_uint8_t kd_root_path, kd_slice_uint8_t kd_std_path) {
    kd_struct_Mr kd_mr = kd_Mr_init(kd_a);
    if (((kd_std_path).len > 0)) {
        ((kd_mr).kd_std_off) = (kd_Mr_put_path((&(kd_mr)), kd_a, kd_std_path));
        ((kd_mr).kd_std_len) = ((kd_std_path).len);
    }
    kd_slice_uint8_t kd_norm = kd_mr_normalize(kd_a, kd_root_path);
    kd_mr_resolve_file((&(kd_mr)), kd_a, kd_norm, 0, true);
    if (((kd_mr).kd_kind == kd_MR_OK)) {
        uintptr_t kd_i = 0;
        while (((kd_i < (kd_mr).kd_fl_len) && ((kd_mr).kd_kind == kd_MR_OK))) {
            if ((!kd_mr_named((kd_mr).kd_nodes, kd_slice_int32_t_get((kd_mr).kd_flat, kd_i)))) {
                kd_i = kd_i + (1);
                continue;
            }
            uintptr_t kd_iu = ((uintptr_t)(kd_slice_int32_t_get((kd_mr).kd_flat, kd_i)));
            kd_slice_uint8_t kd_iname = (( ((kd_slice_struct_Node_get((kd_mr).kd_nodes, kd_iu)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((kd_mr).kd_nodes, kd_iu)).kd_xoff + (kd_slice_struct_Node_get((kd_mr).kd_nodes, kd_iu)).kd_xlen)) < ((kd_slice_struct_Node_get((kd_mr).kd_nodes, kd_iu)).kd_xoff) || (((kd_slice_struct_Node_get((kd_mr).kd_nodes, kd_iu)).kd_xoff + (kd_slice_struct_Node_get((kd_mr).kd_nodes, kd_iu)).kd_xlen)) > (((kd_mr).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((kd_mr).kd_src).ptr + ((kd_slice_struct_Node_get((kd_mr).kd_nodes, kd_iu)).kd_xoff), .len = (((kd_slice_struct_Node_get((kd_mr).kd_nodes, kd_iu)).kd_xoff + (kd_slice_struct_Node_get((kd_mr).kd_nodes, kd_iu)).kd_xlen)) - ((kd_slice_struct_Node_get((kd_mr).kd_nodes, kd_iu)).kd_xoff) });
            uintptr_t kd_j = 0;
            while ((kd_j < kd_i)) {
                if ((!kd_mr_named((kd_mr).kd_nodes, kd_slice_int32_t_get((kd_mr).kd_flat, kd_j)))) {
                    kd_j = kd_j + (1);
                    continue;
                }
                uintptr_t kd_ju = ((uintptr_t)(kd_slice_int32_t_get((kd_mr).kd_flat, kd_j)));
                kd_slice_uint8_t kd_jname = (( ((kd_slice_struct_Node_get((kd_mr).kd_nodes, kd_ju)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((kd_mr).kd_nodes, kd_ju)).kd_xoff + (kd_slice_struct_Node_get((kd_mr).kd_nodes, kd_ju)).kd_xlen)) < ((kd_slice_struct_Node_get((kd_mr).kd_nodes, kd_ju)).kd_xoff) || (((kd_slice_struct_Node_get((kd_mr).kd_nodes, kd_ju)).kd_xoff + (kd_slice_struct_Node_get((kd_mr).kd_nodes, kd_ju)).kd_xlen)) > (((kd_mr).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((kd_mr).kd_src).ptr + ((kd_slice_struct_Node_get((kd_mr).kd_nodes, kd_ju)).kd_xoff), .len = (((kd_slice_struct_Node_get((kd_mr).kd_nodes, kd_ju)).kd_xoff + (kd_slice_struct_Node_get((kd_mr).kd_nodes, kd_ju)).kd_xlen)) - ((kd_slice_struct_Node_get((kd_mr).kd_nodes, kd_ju)).kd_xoff) });
                if (kd_str_eq(kd_iname, kd_jname)) {
                    kd_Mr_fail((&(kd_mr)), 293, (kd_slice_struct_Node_get((kd_mr).kd_nodes, kd_iu)).kd_off);
                    break;
                }
                kd_j = kd_j + (1);
            }
            kd_i = kd_i + (1);
        }
    }
    int32_t kd_head = (0 - 1);
    if (((kd_mr).kd_kind == kd_MR_OK)) {
        int32_t kd_prev = (0 - 1);
        uintptr_t kd_k = 0;
        while ((kd_k < (kd_mr).kd_fl_len)) {
            int32_t kd_it = kd_slice_int32_t_get((kd_mr).kd_flat, kd_k);
            if ((kd_prev < 0)) {
                kd_head = kd_it;
            } else {
                (kd_slice_struct_Node_at((kd_mr).kd_nodes, ((uintptr_t)(kd_prev)))->kd_next) = (kd_it);
            }
            kd_prev = kd_it;
            kd_k = kd_k + (1);
        }
        if ((kd_prev >= 0)) {
            (kd_slice_struct_Node_at((kd_mr).kd_nodes, ((uintptr_t)(kd_prev)))->kd_next) = ((0 - 1));
        }
    }
    return (((kd_struct_MrOut){ .kd_kind = (kd_mr).kd_kind, .kd_code = (kd_mr).kd_code, .kd_pos = (kd_mr).kd_pos, .kd_src = (( (0) < 0 || ((kd_mr).kd_src_len) < (0) || ((kd_mr).kd_src_len) > (((kd_mr).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((kd_mr).kd_src).ptr + (0), .len = ((kd_mr).kd_src_len) - (0) }), .kd_nodes = (kd_mr).kd_nodes, .kd_root = kd_head, .kd_first_import = (kd_mr).kd_first_import }));
}

int64_t kd_sy_struct_of(int64_t kd_id) {
    return ((kd_SY_STRUCT_BASE + kd_id));
}

bool kd_sy_is_struct(int64_t kd_t) {
    return (((kd_t >= kd_SY_STRUCT_BASE) && (kd_t < kd_SY_SLICE_BASE)));
}

int64_t kd_sy_struct_id(int64_t kd_t) {
    return ((kd_t - kd_SY_STRUCT_BASE));
}

bool kd_sy_is_slice(int64_t kd_t) {
    return (((kd_t >= kd_SY_SLICE_BASE) && (kd_t < kd_SY_ARR_BASE)));
}

bool kd_sy_is_arr(int64_t kd_t) {
    return (((kd_t >= kd_SY_ARR_BASE) && (kd_t < kd_SY_PTR_BASE)));
}

bool kd_sy_is_aggregate(int64_t kd_t) {
    return ((kd_sy_is_slice(kd_t) || kd_sy_is_arr(kd_t)));
}

int64_t kd_sy_from_name(kd_slice_uint8_t kd_name) {
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"i32", .len = 3 }))) {
        return (kd_SY_I32);
    }
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"i64", .len = 3 }))) {
        return (kd_SY_I64);
    }
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"bool", .len = 4 }))) {
        return (kd_SY_BOOL);
    }
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"void", .len = 4 }))) {
        return (kd_SY_VOID);
    }
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"u8", .len = 2 }))) {
        return (kd_SY_U8);
    }
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"usize", .len = 5 }))) {
        return (kd_SY_USIZE);
    }
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"i8", .len = 2 }))) {
        return (kd_SY_I8);
    }
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"i16", .len = 3 }))) {
        return (kd_SY_I16);
    }
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"u16", .len = 3 }))) {
        return (kd_SY_U16);
    }
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"u32", .len = 3 }))) {
        return (kd_SY_U32);
    }
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"u64", .len = 3 }))) {
        return (kd_SY_U64);
    }
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"Allocator", .len = 9 }))) {
        return (kd_SY_ALLOC);
    }
    return (kd_SY_NONE);
}

bool kd_sy_is_int(int64_t kd_t) {
    return ((((((((((kd_t == kd_SY_I8) || (kd_t == kd_SY_I16)) || (kd_t == kd_SY_I32)) || (kd_t == kd_SY_I64)) || (kd_t == kd_SY_U8)) || (kd_t == kd_SY_U16)) || (kd_t == kd_SY_U32)) || (kd_t == kd_SY_U64)) || (kd_t == kd_SY_USIZE)));
}

bool kd_sy_is_numeric(int64_t kd_t) {
    return (kd_sy_is_int(kd_t));
}

bool kd_sy_is_signed(int64_t kd_t) {
    return (((((kd_t == kd_SY_I8) || (kd_t == kd_SY_I16)) || (kd_t == kd_SY_I32)) || (kd_t == kd_SY_I64)));
}

kd_struct_SsDet kd_ss_detect(kd_slice_uint8_t kd_src, kd_slice_struct_Node kd_nodes, int32_t kd_root) {
    kd_struct_SsDet kd_d = kd_SsDet_init(kd_src, kd_nodes, kd_root);
    int32_t kd_cur = kd_root;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u = ((uintptr_t)(kd_cur));
        uint8_t kd_k = (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_kind;
        if ((kd_k == kd_ND_IMPORT)) {
            kd_SsDet_hit((&(kd_d)), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"import", .len = 6 }), (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_off);
            return (kd_d);
        }
        if ((kd_k == kd_ND_STRUCT)) {
            if (((kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_b >= 0)) {
                kd_SsDet_hit((&(kd_d)), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"method", .len = 6 }), (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_off);
                return (kd_d);
            }
            int32_t kd_f = (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_a;
            while ((kd_f >= 0)) {
                uintptr_t kd_fu = ((uintptr_t)(kd_f));
                kd_SsDet_d_type((&(kd_d)), (kd_slice_struct_Node_get(kd_nodes, kd_fu)).kd_a);
                if ((kd_d).kd_found) {
                    return (kd_d);
                }
                kd_f = (kd_slice_struct_Node_get(kd_nodes, kd_fu)).kd_next;
            }
        }
        if ((((kd_k == kd_ND_ENUM) || (kd_k == kd_ND_UNION)) || (kd_k == kd_ND_ERRSET))) {
            kd_SsDet_hit((&(kd_d)), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"item", .len = 4 }), (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_off);
            return (kd_d);
        }
        if ((kd_k == kd_ND_FN)) {
            int32_t kd_p = (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_a;
            while ((kd_p >= 0)) {
                uintptr_t kd_pu = ((uintptr_t)(kd_p));
                if ((((kd_slice_struct_Node_get(kd_nodes, kd_pu)).kd_flags & kd_F_COMPTIME) != 0)) {
                    kd_SsDet_hit((&(kd_d)), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"generic-param", .len = 13 }), (kd_slice_struct_Node_get(kd_nodes, kd_pu)).kd_off);
                    return (kd_d);
                }
                kd_SsDet_d_type((&(kd_d)), (kd_slice_struct_Node_get(kd_nodes, kd_pu)).kd_a);
                if ((kd_d).kd_found) {
                    return (kd_d);
                }
                kd_p = (kd_slice_struct_Node_get(kd_nodes, kd_pu)).kd_next;
            }
            kd_SsDet_d_type((&(kd_d)), (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_b);
            if ((kd_d).kd_found) {
                return (kd_d);
            }
            kd_SsDet_d_block((&(kd_d)), (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_c);
            if ((kd_d).kd_found) {
                return (kd_d);
            }
        }
        if ((kd_k == kd_ND_CONST)) {
            if (((kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_a >= 0)) {
                kd_SsDet_d_type((&(kd_d)), (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_a);
                if ((kd_d).kd_found) {
                    return (kd_d);
                }
            }
            kd_SsDet_d_expr((&(kd_d)), (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_b);
            if ((kd_d).kd_found) {
                return (kd_d);
            }
        }
        if ((kd_k == kd_ND_TEST)) {
            kd_SsDet_d_block((&(kd_d)), (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_a);
            if ((kd_d).kd_found) {
                return (kd_d);
            }
        }
        kd_cur = (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_next;
    }
    return (kd_d);
}

bool kd_ss_is_builtin_name(kd_slice_uint8_t kd_name) {
    return (((((kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"print", .len = 5 })) || kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"expect", .len = 6 }))) || kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"c_allocator", .len = 11 }))) || kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"alloc", .len = 5 }))) || kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"free", .len = 4 }))));
}

kd_struct_SsOut kd_ss_verdict(kd_allocator kd_a, kd_slice_uint8_t kd_src, kd_slice_struct_Node kd_nodes, int32_t kd_root) {
    kd_struct_Ck kd_ck = kd_Ck_init(kd_a, kd_src, kd_nodes);
    int32_t kd_c0 = kd_root;
    while ((kd_c0 >= 0)) {
        uintptr_t kd_z = ((uintptr_t)(kd_c0));
        if (((kd_slice_struct_Node_get(kd_nodes, kd_z)).kd_kind == kd_ND_STRUCT)) {
            if ((kd_Ck_struct_id_of_name((&(kd_ck)), (( ((kd_slice_struct_Node_get(kd_nodes, kd_z)).kd_xoff) < 0 || (((kd_slice_struct_Node_get(kd_nodes, kd_z)).kd_xoff + (kd_slice_struct_Node_get(kd_nodes, kd_z)).kd_xlen)) < ((kd_slice_struct_Node_get(kd_nodes, kd_z)).kd_xoff) || (((kd_slice_struct_Node_get(kd_nodes, kd_z)).kd_xoff + (kd_slice_struct_Node_get(kd_nodes, kd_z)).kd_xlen)) > ((kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = (kd_src).ptr + ((kd_slice_struct_Node_get(kd_nodes, kd_z)).kd_xoff), .len = (((kd_slice_struct_Node_get(kd_nodes, kd_z)).kd_xoff + (kd_slice_struct_Node_get(kd_nodes, kd_z)).kd_xlen)) - ((kd_slice_struct_Node_get(kd_nodes, kd_z)).kd_xoff) })) < 0)) {
                { int64_t __kd_idx0 = ((kd_ck).kd_st_count); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= ((kd_ck).kd_st_noff).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((kd_ck).kd_st_noff).ptr[__kd_idx0] = ((kd_slice_struct_Node_get(kd_nodes, kd_z)).kd_xoff); }
                { int64_t __kd_idx1 = ((kd_ck).kd_st_count); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= ((kd_ck).kd_st_nlen).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((kd_ck).kd_st_nlen).ptr[__kd_idx1] = ((kd_slice_struct_Node_get(kd_nodes, kd_z)).kd_xlen); }
                { int64_t __kd_idx2 = ((kd_ck).kd_st_count); if (__kd_idx2 < 0 || (uint64_t)__kd_idx2 >= ((kd_ck).kd_st_fstart).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((kd_ck).kd_st_fstart).ptr[__kd_idx2] = (0); }
                { int64_t __kd_idx3 = ((kd_ck).kd_st_count); if (__kd_idx3 < 0 || (uint64_t)__kd_idx3 >= ((kd_ck).kd_st_fcount).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((kd_ck).kd_st_fcount).ptr[__kd_idx3] = (0); }
                {
                    uintptr_t *__kd_pl4 = (&((kd_ck).kd_st_count));
                    *__kd_pl4 = *__kd_pl4 + (1);
                }
            }
        }
        kd_c0 = (kd_slice_struct_Node_get(kd_nodes, kd_z)).kd_next;
    }
    int32_t kd_c1 = kd_root;
    while ((kd_c1 >= 0)) {
        uintptr_t kd_y = ((uintptr_t)(kd_c1));
        if (((kd_slice_struct_Node_get(kd_nodes, kd_y)).kd_kind == kd_ND_STRUCT)) {
            int64_t kd_owner = kd_Ck_struct_id_of_name((&(kd_ck)), (( ((kd_slice_struct_Node_get(kd_nodes, kd_y)).kd_xoff) < 0 || (((kd_slice_struct_Node_get(kd_nodes, kd_y)).kd_xoff + (kd_slice_struct_Node_get(kd_nodes, kd_y)).kd_xlen)) < ((kd_slice_struct_Node_get(kd_nodes, kd_y)).kd_xoff) || (((kd_slice_struct_Node_get(kd_nodes, kd_y)).kd_xoff + (kd_slice_struct_Node_get(kd_nodes, kd_y)).kd_xlen)) > ((kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = (kd_src).ptr + ((kd_slice_struct_Node_get(kd_nodes, kd_y)).kd_xoff), .len = (((kd_slice_struct_Node_get(kd_nodes, kd_y)).kd_xoff + (kd_slice_struct_Node_get(kd_nodes, kd_y)).kd_xlen)) - ((kd_slice_struct_Node_get(kd_nodes, kd_y)).kd_xoff) }));
            uintptr_t kd_os = ((uintptr_t)(kd_owner));
            { int64_t __kd_idx5 = (kd_os); if (__kd_idx5 < 0 || (uint64_t)__kd_idx5 >= ((kd_ck).kd_st_fstart).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((kd_ck).kd_st_fstart).ptr[__kd_idx5] = ((kd_ck).kd_fd_count); }
            int32_t kd_f = (kd_slice_struct_Node_get(kd_nodes, kd_y)).kd_a;
            while ((kd_f >= 0)) {
                uintptr_t kd_fu = ((uintptr_t)(kd_f));
                kd_slice_uint8_t kd_fname = (( ((kd_slice_struct_Node_get(kd_nodes, kd_fu)).kd_xoff) < 0 || (((kd_slice_struct_Node_get(kd_nodes, kd_fu)).kd_xoff + (kd_slice_struct_Node_get(kd_nodes, kd_fu)).kd_xlen)) < ((kd_slice_struct_Node_get(kd_nodes, kd_fu)).kd_xoff) || (((kd_slice_struct_Node_get(kd_nodes, kd_fu)).kd_xoff + (kd_slice_struct_Node_get(kd_nodes, kd_fu)).kd_xlen)) > ((kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = (kd_src).ptr + ((kd_slice_struct_Node_get(kd_nodes, kd_fu)).kd_xoff), .len = (((kd_slice_struct_Node_get(kd_nodes, kd_fu)).kd_xoff + (kd_slice_struct_Node_get(kd_nodes, kd_fu)).kd_xlen)) - ((kd_slice_struct_Node_get(kd_nodes, kd_fu)).kd_xoff) });
                bool kd_dup = false;
                uintptr_t kd_q = kd_slice_uintptr_t_get((kd_ck).kd_st_fstart, kd_os);
                while ((kd_q < (kd_ck).kd_fd_count)) {
                    if (kd_str_eq((( (kd_slice_uintptr_t_get((kd_ck).kd_fd_noff, kd_q)) < 0 || ((kd_slice_uintptr_t_get((kd_ck).kd_fd_noff, kd_q) + kd_slice_uintptr_t_get((kd_ck).kd_fd_nlen, kd_q))) < (kd_slice_uintptr_t_get((kd_ck).kd_fd_noff, kd_q)) || ((kd_slice_uintptr_t_get((kd_ck).kd_fd_noff, kd_q) + kd_slice_uintptr_t_get((kd_ck).kd_fd_nlen, kd_q))) > ((kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = (kd_src).ptr + (kd_slice_uintptr_t_get((kd_ck).kd_fd_noff, kd_q)), .len = ((kd_slice_uintptr_t_get((kd_ck).kd_fd_noff, kd_q) + kd_slice_uintptr_t_get((kd_ck).kd_fd_nlen, kd_q))) - (kd_slice_uintptr_t_get((kd_ck).kd_fd_noff, kd_q)) }), kd_fname)) {
                        kd_dup = true;
                    }
                    kd_q = kd_q + (1);
                }
                if (kd_dup) {
                    kd_Ck_fail((&(kd_ck)), 162, (kd_slice_struct_Node_get(kd_nodes, kd_fu)).kd_off);
                } else {
                    int64_t kd_fty = kd_Ck_resolve_field_ty((&(kd_ck)), (kd_slice_struct_Node_get(kd_nodes, kd_fu)).kd_a, kd_owner);
                    if ((kd_fty == kd_SY_NONE)) {
                        kd_fty = kd_SY_I64;
                    }
                    { int64_t __kd_idx6 = ((kd_ck).kd_fd_count); if (__kd_idx6 < 0 || (uint64_t)__kd_idx6 >= ((kd_ck).kd_fd_noff).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((kd_ck).kd_fd_noff).ptr[__kd_idx6] = ((kd_slice_struct_Node_get(kd_nodes, kd_fu)).kd_xoff); }
                    { int64_t __kd_idx7 = ((kd_ck).kd_fd_count); if (__kd_idx7 < 0 || (uint64_t)__kd_idx7 >= ((kd_ck).kd_fd_nlen).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((kd_ck).kd_fd_nlen).ptr[__kd_idx7] = ((kd_slice_struct_Node_get(kd_nodes, kd_fu)).kd_xlen); }
                    { int64_t __kd_idx8 = ((kd_ck).kd_fd_count); if (__kd_idx8 < 0 || (uint64_t)__kd_idx8 >= ((kd_ck).kd_fd_ty).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((kd_ck).kd_fd_ty).ptr[__kd_idx8] = (kd_fty); }
                    {
                        uintptr_t *__kd_pl9 = (&((kd_ck).kd_fd_count));
                        *__kd_pl9 = *__kd_pl9 + (1);
                    }
                }
                if (kd_Ck_failed((&(kd_ck)))) {
                    kd_struct_SsOut kd_out0 = ((kd_struct_SsOut){ .kd_code = (kd_ck).kd_dcode, .kd_pos = (kd_ck).kd_dpos });
                    kd_Ck_deinit(kd_ck, kd_a);
                    return (kd_out0);
                }
                kd_f = (kd_slice_struct_Node_get(kd_nodes, kd_fu)).kd_next;
            }
            { int64_t __kd_idx10 = (kd_os); if (__kd_idx10 < 0 || (uint64_t)__kd_idx10 >= ((kd_ck).kd_st_fcount).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((kd_ck).kd_st_fcount).ptr[__kd_idx10] = (((kd_ck).kd_fd_count - kd_slice_uintptr_t_get((kd_ck).kd_st_fstart, kd_os))); }
        }
        kd_c1 = (kd_slice_struct_Node_get(kd_nodes, kd_y)).kd_next;
    }
    int32_t kd_cur = kd_root;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u = ((uintptr_t)(kd_cur));
        if (((kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_kind == kd_ND_FN)) {
            if (kd_ss_is_builtin_name((( ((kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_xoff) < 0 || (((kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_xlen)) < ((kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_xoff) || (((kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_xlen)) > ((kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = (kd_src).ptr + ((kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_xoff), .len = (((kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_xlen)) - ((kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_xoff) }))) {
                kd_Ck_fail((&(kd_ck)), 101, (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_off);
                kd_struct_SsOut kd_out1 = ((kd_struct_SsOut){ .kd_code = (kd_ck).kd_dcode, .kd_pos = (kd_ck).kd_dpos });
                kd_Ck_deinit(kd_ck, kd_a);
                return (kd_out1);
            }
            { int64_t __kd_idx11 = ((kd_ck).kd_fn_count); if (__kd_idx11 < 0 || (uint64_t)__kd_idx11 >= ((kd_ck).kd_fn_noff).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((kd_ck).kd_fn_noff).ptr[__kd_idx11] = ((kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_xoff); }
            { int64_t __kd_idx12 = ((kd_ck).kd_fn_count); if (__kd_idx12 < 0 || (uint64_t)__kd_idx12 >= ((kd_ck).kd_fn_nlen).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((kd_ck).kd_fn_nlen).ptr[__kd_idx12] = ((kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_xlen); }
            { int64_t __kd_idx13 = ((kd_ck).kd_fn_count); if (__kd_idx13 < 0 || (uint64_t)__kd_idx13 >= ((kd_ck).kd_fn_node).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((kd_ck).kd_fn_node).ptr[__kd_idx13] = (kd_cur); }
            {
                uintptr_t *__kd_pl14 = (&((kd_ck).kd_fn_count));
                *__kd_pl14 = *__kd_pl14 + (1);
            }
        }
        kd_cur = (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_next;
    }
    kd_cur = kd_root;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u2 = ((uintptr_t)(kd_cur));
        if (((kd_slice_struct_Node_get(kd_nodes, kd_u2)).kd_kind == kd_ND_CONST)) {
            int32_t kd_v = (kd_slice_struct_Node_get(kd_nodes, kd_u2)).kd_b;
            uintptr_t kd_vu = ((uintptr_t)(kd_v));
            if (((kd_slice_struct_Node_get(kd_nodes, kd_vu)).kd_kind == kd_ND_CALL)) {
                if ((kd_Ck_fn_of((&(kd_ck)), kd_Ck_cname((&(kd_ck)), kd_v)) >= 0)) {
                    kd_Ck_fail((&(kd_ck)), 311, (kd_slice_struct_Node_get(kd_nodes, kd_vu)).kd_off);
                }
            }
            if ((!kd_Ck_failed((&(kd_ck))))) {
                bool kd_have_dt = ((kd_slice_struct_Node_get(kd_nodes, kd_u2)).kd_a >= 0);
                int64_t kd_dt = kd_SY_NONE;
                if (kd_have_dt) {
                    kd_dt = kd_Ck_resolve_ty((&(kd_ck)), (kd_slice_struct_Node_get(kd_nodes, kd_u2)).kd_a);
                }
                kd_struct_EvOut kd_evd = kd_Ck_ev((&(kd_ck)), kd_v);
                if (((kd_evd).kd_kind != 0)) {
                    if (kd_have_dt) {
                        bool kd_ok = false;
                        if (((kd_evd).kd_kind == 1)) {
                            kd_ok = kd_sy_is_int(kd_dt);
                        }
                        if (((kd_evd).kd_kind == 2)) {
                            kd_ok = (kd_dt == kd_SY_BOOL);
                        }
                        if ((!kd_ok)) {
                            kd_Ck_fail((&(kd_ck)), 110, (kd_slice_struct_Node_get(kd_nodes, kd_vu)).kd_off);
                        }
                    }
                    if ((!kd_Ck_failed((&(kd_ck))))) {
                        int64_t kd_ty = kd_dt;
                        if ((!kd_have_dt)) {
                            kd_ty = kd_SY_I64;
                            if (((kd_evd).kd_kind == 2)) {
                                kd_ty = kd_SY_BOOL;
                            }
                        }
                        { int64_t __kd_idx15 = ((kd_ck).kd_co_count); if (__kd_idx15 < 0 || (uint64_t)__kd_idx15 >= ((kd_ck).kd_co_noff).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((kd_ck).kd_co_noff).ptr[__kd_idx15] = ((kd_slice_struct_Node_get(kd_nodes, kd_u2)).kd_xoff); }
                        { int64_t __kd_idx16 = ((kd_ck).kd_co_count); if (__kd_idx16 < 0 || (uint64_t)__kd_idx16 >= ((kd_ck).kd_co_nlen).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((kd_ck).kd_co_nlen).ptr[__kd_idx16] = ((kd_slice_struct_Node_get(kd_nodes, kd_u2)).kd_xlen); }
                        { int64_t __kd_idx17 = ((kd_ck).kd_co_count); if (__kd_idx17 < 0 || (uint64_t)__kd_idx17 >= ((kd_ck).kd_co_kind).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((kd_ck).kd_co_kind).ptr[__kd_idx17] = ((kd_evd).kd_kind); }
                        { int64_t __kd_idx18 = ((kd_ck).kd_co_count); if (__kd_idx18 < 0 || (uint64_t)__kd_idx18 >= ((kd_ck).kd_co_val).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((kd_ck).kd_co_val).ptr[__kd_idx18] = ((kd_evd).kd_val); }
                        { int64_t __kd_idx19 = ((kd_ck).kd_co_count); if (__kd_idx19 < 0 || (uint64_t)__kd_idx19 >= ((kd_ck).kd_co_ty).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((kd_ck).kd_co_ty).ptr[__kd_idx19] = (kd_ty); }
                        {
                            uintptr_t *__kd_pl20 = (&((kd_ck).kd_co_count));
                            *__kd_pl20 = *__kd_pl20 + (1);
                        }
                    }
                }
            }
            if (kd_Ck_failed((&(kd_ck)))) {
                kd_struct_SsOut kd_out2 = ((kd_struct_SsOut){ .kd_code = (kd_ck).kd_dcode, .kd_pos = (kd_ck).kd_dpos });
                kd_Ck_deinit(kd_ck, kd_a);
                return (kd_out2);
            }
        }
        kd_cur = (kd_slice_struct_Node_get(kd_nodes, kd_u2)).kd_next;
    }
    kd_cur = kd_root;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u3 = ((uintptr_t)(kd_cur));
        if (((kd_slice_struct_Node_get(kd_nodes, kd_u3)).kd_kind == kd_ND_FN)) {
            kd_Ck_ck_func((&(kd_ck)), kd_cur);
        }
        if (((kd_slice_struct_Node_get(kd_nodes, kd_u3)).kd_kind == kd_ND_TEST)) {
            kd_Ck_ck_test((&(kd_ck)), kd_cur);
        }
        if (kd_Ck_failed((&(kd_ck)))) {
            kd_struct_SsOut kd_out3 = ((kd_struct_SsOut){ .kd_code = (kd_ck).kd_dcode, .kd_pos = (kd_ck).kd_dpos });
            kd_Ck_deinit(kd_ck, kd_a);
            return (kd_out3);
        }
        kd_cur = (kd_slice_struct_Node_get(kd_nodes, kd_u3)).kd_next;
    }
    kd_struct_SsOut kd_out = ((kd_struct_SsOut){ .kd_code = 0, .kd_pos = 0 });
    kd_Ck_deinit(kd_ck, kd_a);
    return (kd_out);
}

int64_t kd_et_slice_of(int64_t kd_elem) {
    if ((kd_elem >= kd_ET_UNION_BASE)) {
        return ((kd_ET_SLICE_UNION_BASE + (kd_elem - kd_ET_UNION_BASE)));
    }
    if ((kd_elem >= kd_ET_ENUM_BASE)) {
        return ((kd_ET_SLICE_ENUM_BASE + (kd_elem - kd_ET_ENUM_BASE)));
    }
    if ((kd_elem >= kd_ET_STRUCT_BASE)) {
        return ((kd_ET_SLICE_STRUCT_BASE + (kd_elem - kd_ET_STRUCT_BASE)));
    }
    return ((kd_ET_SLICE_BASE + kd_elem));
}

bool kd_et_is_slice(int64_t kd_t) {
    return ((((((kd_t >= kd_ET_SLICE_BASE) && (kd_t < kd_ET_ARR_BASE)) || ((kd_t >= kd_ET_SLICE_STRUCT_BASE) && (kd_t < kd_ET_ENUM_BASE))) || ((kd_t >= kd_ET_SLICE_ENUM_BASE) && (kd_t < kd_ET_OPT_BASE))) || (kd_t >= kd_ET_SLICE_UNION_BASE)));
}

int64_t kd_et_slice_elem(int64_t kd_t) {
    if ((kd_t >= kd_ET_SLICE_UNION_BASE)) {
        return ((kd_ET_UNION_BASE + (kd_t - kd_ET_SLICE_UNION_BASE)));
    }
    if ((kd_t >= kd_ET_SLICE_ENUM_BASE)) {
        return ((kd_ET_ENUM_BASE + (kd_t - kd_ET_SLICE_ENUM_BASE)));
    }
    if ((kd_t >= kd_ET_SLICE_STRUCT_BASE)) {
        return ((kd_ET_STRUCT_BASE + (kd_t - kd_ET_SLICE_STRUCT_BASE)));
    }
    return ((kd_t - kd_ET_SLICE_BASE));
}

bool kd_et_is_arr(int64_t kd_t) {
    return (((kd_t >= kd_ET_ARR_BASE) && (kd_t < kd_ET_STRUCT_BASE)));
}

bool kd_et_is_struct(int64_t kd_t) {
    return (((kd_t >= kd_ET_STRUCT_BASE) && (kd_t < kd_ET_SLICE_STRUCT_BASE)));
}

bool kd_et_is_enum(int64_t kd_t) {
    return (((kd_t >= kd_ET_ENUM_BASE) && (kd_t < kd_ET_SLICE_ENUM_BASE)));
}

bool kd_et_is_opt(int64_t kd_t) {
    return (((kd_t >= kd_ET_OPT_BASE) && (kd_t < kd_ET_ERRU_BASE)));
}

bool kd_et_is_erru(int64_t kd_t) {
    return (((kd_t >= kd_ET_ERRU_BASE) && (kd_t < kd_ET_PTR_BASE)));
}

bool kd_et_is_ptr(int64_t kd_t) {
    return (((kd_t >= kd_ET_PTR_BASE) && (kd_t < kd_ET_UNION_BASE)));
}

bool kd_et_is_union(int64_t kd_t) {
    return (((kd_t >= kd_ET_UNION_BASE) && (kd_t < kd_ET_SLICE_UNION_BASE)));
}

kd_slice_uint8_t kd_et_slice_c_name(int64_t kd_t) {
    int64_t kd_e = kd_et_slice_elem(kd_t);
    if ((kd_e == kd_ET_I32)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_slice_int32_t", .len = 16 }));
    }
    if ((kd_e == kd_ET_I64)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_slice_int64_t", .len = 16 }));
    }
    if ((kd_e == kd_ET_BOOL)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_slice_bool", .len = 13 }));
    }
    if ((kd_e == kd_ET_U8)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_slice_uint8_t", .len = 16 }));
    }
    if ((kd_e == kd_ET_USIZE)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_slice_uintptr_t", .len = 18 }));
    }
    if ((kd_e == kd_ET_F64)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_slice_double", .len = 15 }));
    }
    if ((kd_e == kd_ET_ALLOC)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_slice_kd_allocator", .len = 21 }));
    }
    if ((kd_e == kd_ET_I8)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_slice_int8_t", .len = 15 }));
    }
    if ((kd_e == kd_ET_I16)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_slice_int16_t", .len = 16 }));
    }
    if ((kd_e == kd_ET_U16)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_slice_uint16_t", .len = 17 }));
    }
    if ((kd_e == kd_ET_U32)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_slice_uint32_t", .len = 17 }));
    }
    if ((kd_e == kd_ET_U64)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_slice_uint64_t", .len = 17 }));
    }
    return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_slice_void", .len = 13 }));
}

int64_t kd_et_from_name(kd_slice_uint8_t kd_name) {
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"i32", .len = 3 }))) {
        return (kd_ET_I32);
    }
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"i64", .len = 3 }))) {
        return (kd_ET_I64);
    }
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"bool", .len = 4 }))) {
        return (kd_ET_BOOL);
    }
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"void", .len = 4 }))) {
        return (kd_ET_VOID);
    }
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"u8", .len = 2 }))) {
        return (kd_ET_U8);
    }
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"usize", .len = 5 }))) {
        return (kd_ET_USIZE);
    }
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"f64", .len = 3 }))) {
        return (kd_ET_F64);
    }
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"Allocator", .len = 9 }))) {
        return (kd_ET_ALLOC);
    }
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"i8", .len = 2 }))) {
        return (kd_ET_I8);
    }
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"i16", .len = 3 }))) {
        return (kd_ET_I16);
    }
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"u16", .len = 3 }))) {
        return (kd_ET_U16);
    }
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"u32", .len = 3 }))) {
        return (kd_ET_U32);
    }
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"u64", .len = 3 }))) {
        return (kd_ET_U64);
    }
    return (kd_ET_NONE);
}

kd_slice_uint8_t kd_et_c_name(int64_t kd_t) {
    if (kd_et_is_slice(kd_t)) {
        return (kd_et_slice_c_name(kd_t));
    }
    if ((kd_t == kd_ET_I32)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"int32_t", .len = 7 }));
    }
    if ((kd_t == kd_ET_I64)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"int64_t", .len = 7 }));
    }
    if ((kd_t == kd_ET_BOOL)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"bool", .len = 4 }));
    }
    if ((kd_t == kd_ET_VOID)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"void", .len = 4 }));
    }
    if ((kd_t == kd_ET_U8)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"uint8_t", .len = 7 }));
    }
    if ((kd_t == kd_ET_USIZE)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"uintptr_t", .len = 9 }));
    }
    if ((kd_t == kd_ET_F64)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"double", .len = 6 }));
    }
    if ((kd_t == kd_ET_ALLOC)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_allocator", .len = 12 }));
    }
    if ((kd_t == kd_ET_I8)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"int8_t", .len = 6 }));
    }
    if ((kd_t == kd_ET_I16)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"int16_t", .len = 7 }));
    }
    if ((kd_t == kd_ET_U16)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"uint16_t", .len = 8 }));
    }
    if ((kd_t == kd_ET_U32)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"uint32_t", .len = 8 }));
    }
    if ((kd_t == kd_ET_U64)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"uint64_t", .len = 8 }));
    }
    return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"int64_t", .len = 7 }));
}

bool kd_et_is_int(int64_t kd_t) {
    return ((((((((((kd_t == kd_ET_I32) || (kd_t == kd_ET_I64)) || (kd_t == kd_ET_U8)) || (kd_t == kd_ET_USIZE)) || (kd_t == kd_ET_I8)) || (kd_t == kd_ET_I16)) || (kd_t == kd_ET_U16)) || (kd_t == kd_ET_U32)) || (kd_t == kd_ET_U64)));
}

bool kd_et_is_slice_elem(int64_t kd_t) {
    return ((((((((((((kd_t == kd_ET_I32) || (kd_t == kd_ET_I64)) || (kd_t == kd_ET_BOOL)) || (kd_t == kd_ET_U8)) || (kd_t == kd_ET_USIZE)) || (kd_t == kd_ET_F64)) || (kd_t == kd_ET_I8)) || (kd_t == kd_ET_I16)) || (kd_t == kd_ET_U16)) || (kd_t == kd_ET_U32)) || (kd_t == kd_ET_U64)));
}

bool kd_et_promotes_in_c(int64_t kd_t) {
    return (((((kd_t == kd_ET_U8) || (kd_t == kd_ET_I8)) || (kd_t == kd_ET_I16)) || (kd_t == kd_ET_U16)));
}

double kd_fp_pow10(int64_t kd_e) {
    if ((kd_e <= 0)) {
        return (1.0);
    }
    if ((kd_e == 1)) {
        return (10.0);
    }
    if ((kd_e == 2)) {
        return (100.0);
    }
    if ((kd_e == 3)) {
        return (1000.0);
    }
    if ((kd_e == 4)) {
        return (10000.0);
    }
    if ((kd_e == 5)) {
        return (100000.0);
    }
    if ((kd_e == 6)) {
        return (1000000.0);
    }
    if ((kd_e == 7)) {
        return (10000000.0);
    }
    if ((kd_e == 8)) {
        return (100000000.0);
    }
    if ((kd_e == 9)) {
        return (1000000000.0);
    }
    if ((kd_e == 10)) {
        return (10000000000.0);
    }
    if ((kd_e == 11)) {
        return (100000000000.0);
    }
    if ((kd_e == 12)) {
        return (1000000000000.0);
    }
    if ((kd_e == 13)) {
        return (10000000000000.0);
    }
    if ((kd_e == 14)) {
        return (100000000000000.0);
    }
    if ((kd_e == 15)) {
        return (1000000000000000.0);
    }
    if ((kd_e == 16)) {
        return (1e16);
    }
    if ((kd_e == 17)) {
        return (1e17);
    }
    if ((kd_e == 18)) {
        return (1e18);
    }
    if ((kd_e == 19)) {
        return (1e19);
    }
    if ((kd_e == 20)) {
        return (1e20);
    }
    if ((kd_e == 21)) {
        return (1e21);
    }
    return (1e22);
}

int64_t kd_fp_ipow10(int64_t kd_e) {
    int64_t kd_r = 1;
    int64_t kd_i = 0;
    while ((kd_i < kd_e)) {
        kd_r = kd_r * (10);
        kd_i = kd_i + (1);
    }
    return (kd_r);
}

double kd_fp_scale(double kd_m, int64_t kd_e) {
    double kd_v = kd_m;
    int64_t kd_k = kd_e;
    while ((kd_k > 22)) {
        kd_v = (kd_v * kd_fp_pow10(22));
        kd_k = kd_k - (22);
    }
    while ((kd_k < (0 - 22))) {
        kd_v = (kd_v / kd_fp_pow10(22));
        kd_k = kd_k + (22);
    }
    if ((kd_k >= 0)) {
        return ((kd_v * kd_fp_pow10(kd_k)));
    }
    return ((kd_v / kd_fp_pow10((0 - kd_k))));
}

void kd_fpb_zero(kd_slice_int64_t kd_bi) {
    uintptr_t kd_i = 0;
    while ((kd_i < (kd_bi).len)) {
        { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_bi).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_bi).ptr[__kd_idx0] = (0); }
        kd_i = kd_i + (1);
    }
}

bool kd_fpb_is_zero(kd_slice_int64_t kd_bi) {
    uintptr_t kd_i = 0;
    while ((kd_i < (kd_bi).len)) {
        if ((kd_slice_int64_t_get(kd_bi, kd_i) != 0)) {
            return (false);
        }
        kd_i = kd_i + (1);
    }
    return (true);
}

void kd_fpb_mul_add(kd_slice_int64_t kd_bi, int64_t kd_small, int64_t kd_add) {
    int64_t kd_carry = kd_add;
    uintptr_t kd_i = 0;
    while ((kd_i < (kd_bi).len)) {
        int64_t kd_cur = ((kd_slice_int64_t_get(kd_bi, kd_i) * kd_small) + kd_carry);
        { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_bi).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_bi).ptr[__kd_idx0] = ((kd_cur & 4294967295)); }
        kd_carry = (kd_cur >> 32);
        kd_i = kd_i + (1);
    }
}

void kd_fpb_shl1(kd_slice_int64_t kd_bi) {
    int64_t kd_carry = 0;
    uintptr_t kd_i = 0;
    while ((kd_i < (kd_bi).len)) {
        int64_t kd_cur = ((kd_slice_int64_t_get(kd_bi, kd_i) << 1) | kd_carry);
        { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_bi).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_bi).ptr[__kd_idx0] = ((kd_cur & 4294967295)); }
        kd_carry = (kd_cur >> 32);
        kd_i = kd_i + (1);
    }
}

int64_t kd_fpb_bits(kd_slice_int64_t kd_bi) {
    int64_t kd_i = (((int64_t)((kd_bi).len)) - 1);
    while ((kd_i >= 0)) {
        int64_t kd_w = kd_slice_int64_t_get(kd_bi, ((uintptr_t)(kd_i)));
        if ((kd_w != 0)) {
            int64_t kd_b = 0;
            while ((kd_w > 0)) {
                kd_b = kd_b + (1);
                kd_w = (kd_w >> 1);
            }
            return (((kd_i * 32) + kd_b));
        }
        kd_i = kd_i - (1);
    }
    return (0);
}

int64_t kd_fpb_cmp(kd_slice_int64_t kd_x, kd_slice_int64_t kd_y) {
    int64_t kd_i = (((int64_t)((kd_x).len)) - 1);
    while ((kd_i >= 0)) {
        uintptr_t kd_u = ((uintptr_t)(kd_i));
        if ((kd_slice_int64_t_get(kd_x, kd_u) < kd_slice_int64_t_get(kd_y, kd_u))) {
            return ((0 - 1));
        }
        if ((kd_slice_int64_t_get(kd_x, kd_u) > kd_slice_int64_t_get(kd_y, kd_u))) {
            return (1);
        }
        kd_i = kd_i - (1);
    }
    return (0);
}

void kd_fpb_sub(kd_slice_int64_t kd_x, kd_slice_int64_t kd_y) {
    int64_t kd_borrow = 0;
    uintptr_t kd_i = 0;
    while ((kd_i < (kd_x).len)) {
        int64_t kd_cur = ((kd_slice_int64_t_get(kd_x, kd_i) - kd_slice_int64_t_get(kd_y, kd_i)) - kd_borrow);
        if ((kd_cur < 0)) {
            kd_cur = kd_cur + (4294967296);
            kd_borrow = 1;
        } else {
            kd_borrow = 0;
        }
        { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_x).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_x).ptr[__kd_idx0] = (kd_cur); }
        kd_i = kd_i + (1);
    }
}

void kd_fpb_copy(kd_slice_int64_t kd_dst, kd_slice_int64_t kd_src2) {
    uintptr_t kd_i = 0;
    while ((kd_i < (kd_dst).len)) {
        { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_dst).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_dst).ptr[__kd_idx0] = (kd_slice_int64_t_get(kd_src2, kd_i)); }
        kd_i = kd_i + (1);
    }
}

double kd_fp_exact(kd_allocator kd_a, int64_t kd_m, int64_t kd_e, bool kd_sticky) {
    if ((kd_m == 0)) {
        return (0.0);
    }
    kd_slice_int64_t kd_nb = kd_slice_int64_t_alloc((uintptr_t)(96));
    kd_slice_int64_t kd_db = kd_slice_int64_t_alloc((uintptr_t)(96));
    kd_fpb_zero(kd_nb);
    kd_fpb_zero(kd_db);
    int64_t kd_hi = (kd_m >> 31);
    int64_t kd_lo = (kd_m & 2147483647);
    if ((kd_hi > 0)) {
        { int64_t __kd_idx0 = (0); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_nb).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_nb).ptr[__kd_idx0] = (kd_hi); }
        int64_t kd_sh = 0;
        while ((kd_sh < 31)) {
            kd_fpb_shl1(kd_nb);
            kd_sh = kd_sh + (1);
        }
        kd_fpb_mul_add(kd_nb, 1, kd_lo);
    } else {
        { int64_t __kd_idx1 = (0); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_nb).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_nb).ptr[__kd_idx1] = (kd_lo); }
    }
    { int64_t __kd_idx2 = (0); if (__kd_idx2 < 0 || (uint64_t)__kd_idx2 >= (kd_db).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_db).ptr[__kd_idx2] = (1); }
    int64_t kd_k = kd_e;
    while ((kd_k > 0)) {
        kd_fpb_mul_add(kd_nb, 10, 0);
        kd_k = kd_k - (1);
    }
    while ((kd_k < 0)) {
        kd_fpb_mul_add(kd_db, 10, 0);
        kd_k = kd_k + (1);
    }
    double kd_out = kd_fp_exact_core(kd_a, kd_nb, kd_db, kd_sticky);
    free((kd_nb).ptr);
    free((kd_db).ptr);
    return (kd_out);
}

double kd_fp_exact_core(kd_allocator kd_a, kd_slice_int64_t kd_nb, kd_slice_int64_t kd_db, bool kd_sticky) {
    if (kd_fpb_is_zero(kd_nb)) {
        return (0.0);
    }
    kd_slice_int64_t kd_tb = kd_slice_int64_t_alloc((uintptr_t)(96));
    int64_t kd_shift = 0;
    int64_t kd_pre = (52 - (kd_fpb_bits(kd_nb) - kd_fpb_bits(kd_db)));
    while ((kd_pre > 0)) {
        kd_fpb_shl1(kd_nb);
        kd_shift = kd_shift + (1);
        kd_pre = kd_pre - (1);
    }
    while ((kd_pre < 0)) {
        kd_fpb_shl1(kd_db);
        kd_shift = kd_shift - (1);
        kd_pre = kd_pre + (1);
    }
    bool kd_fixing = true;
    while (kd_fixing) {
        kd_fpb_copy(kd_tb, kd_db);
        int64_t kd_s3 = 0;
        while ((kd_s3 < 53)) {
            kd_fpb_shl1(kd_tb);
            kd_s3 = kd_s3 + (1);
        }
        if ((kd_fpb_cmp(kd_nb, kd_tb) >= 0)) {
            kd_fpb_shl1(kd_db);
            kd_shift = kd_shift - (1);
        } else {
            kd_fixing = false;
        }
    }
    kd_fixing = true;
    while (kd_fixing) {
        kd_fpb_copy(kd_tb, kd_db);
        int64_t kd_s4 = 0;
        while ((kd_s4 < 52)) {
            kd_fpb_shl1(kd_tb);
            kd_s4 = kd_s4 + (1);
        }
        if ((kd_fpb_cmp(kd_nb, kd_tb) < 0)) {
            kd_fpb_shl1(kd_nb);
            kd_shift = kd_shift + (1);
        } else {
            kd_fixing = false;
        }
    }
    int64_t kd_q = 0;
    int64_t kd_bit = 52;
    while ((kd_bit >= 0)) {
        kd_fpb_copy(kd_tb, kd_db);
        int64_t kd_s2 = 0;
        while ((kd_s2 < kd_bit)) {
            kd_fpb_shl1(kd_tb);
            kd_s2 = kd_s2 + (1);
        }
        if ((kd_fpb_cmp(kd_nb, kd_tb) >= 0)) {
            kd_fpb_sub(kd_nb, kd_tb);
            kd_q = (kd_q | (((int64_t)(1)) << ((int64_t)(kd_bit))));
        }
        kd_bit = kd_bit - (1);
    }
    kd_fpb_shl1(kd_nb);
    int64_t kd_cmp = kd_fpb_cmp(kd_nb, kd_db);
    bool kd_up = false;
    if ((kd_cmp > 0)) {
        kd_up = true;
    }
    if ((kd_cmp == 0)) {
        if (kd_sticky) {
            kd_up = true;
        } else if (((kd_q & 1) != 0)) {
            kd_up = true;
        }
    }
    if (kd_up) {
        kd_q = kd_q + (1);
        if ((kd_q >= 9007199254740992)) {
            kd_q = (kd_q >> 1);
            kd_shift = kd_shift - (1);
        }
    }
    free((kd_tb).ptr);
    double kd_v = ((double)(kd_q));
    int64_t kd_sh2 = kd_shift;
    while ((kd_sh2 > 0)) {
        kd_v = (kd_v * 0.5);
        kd_sh2 = kd_sh2 - (1);
    }
    while ((kd_sh2 < 0)) {
        kd_v = (kd_v * 2.0);
        kd_sh2 = kd_sh2 + (1);
    }
    return (kd_v);
}

double kd_fp_parse(kd_allocator kd_a, kd_slice_uint8_t kd_src, uintptr_t kd_off, uintptr_t kd_len) {
    kd_slice_int64_t kd_nb = kd_slice_int64_t_alloc((uintptr_t)(96));
    kd_slice_int64_t kd_db = kd_slice_int64_t_alloc((uintptr_t)(96));
    kd_fpb_zero(kd_nb);
    kd_fpb_zero(kd_db);
    { int64_t __kd_idx0 = (0); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_db).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_db).ptr[__kd_idx0] = (1); }
    int64_t kd_ndig = 0;
    int64_t kd_extra = 0;
    int64_t kd_frac = 0;
    bool kd_sticky = false;
    bool kd_seen_dot = false;
    bool kd_started = false;
    uintptr_t kd_i = kd_off;
    while ((kd_i < (kd_off + kd_len))) {
        uint8_t kd_b = kd_slice_uint8_t_get(kd_src, kd_i);
        if ((kd_b == 46)) {
            kd_seen_dot = true;
        } else {
            int64_t kd_d = ((int64_t)(((uint8_t)(kd_b - 48))));
            if (((!kd_started) && (kd_d == 0))) {
                if (kd_seen_dot) {
                    kd_frac = kd_frac + (1);
                }
            } else {
                kd_started = true;
                if ((kd_ndig < 800)) {
                    kd_fpb_mul_add(kd_nb, 10, kd_d);
                    kd_ndig = kd_ndig + (1);
                    if (kd_seen_dot) {
                        kd_frac = kd_frac + (1);
                    }
                } else {
                    if ((kd_d != 0)) {
                        kd_sticky = true;
                    }
                    if ((!kd_seen_dot)) {
                        kd_extra = kd_extra + (1);
                    }
                }
            }
        }
        kd_i = kd_i + (1);
    }
    int64_t kd_t = kd_extra;
    while ((kd_t > 0)) {
        kd_fpb_mul_add(kd_nb, 10, 0);
        kd_t = kd_t - (1);
    }
    kd_t = kd_frac;
    while ((kd_t > 0)) {
        kd_fpb_mul_add(kd_db, 10, 0);
        kd_t = kd_t - (1);
    }
    double kd_out = kd_fp_exact_core(kd_a, kd_nb, kd_db, kd_sticky);
    free((kd_nb).ptr);
    free((kd_db).ptr);
    return (kd_out);
}

bool kd_fp_nonfinite(double kd_v) {
    if ((!(kd_v == kd_v))) {
        return (true);
    }
    return (((kd_v != 0.0) && ((kd_v * 0.5) == kd_v)));
}

kd_slice_uint8_t kd_fp_fmt(kd_allocator kd_a, double kd_v0) {
    if (kd_fp_nonfinite(kd_v0)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"0.0", .len = 3 }));
    }
    if ((kd_v0 == 0.0)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"0.0", .len = 3 }));
    }
    bool kd_neg = (kd_v0 < 0.0);
    double kd_v = kd_v0;
    if (kd_neg) {
        kd_v = (0.0 - kd_v);
    }
    int64_t kd_k = 0;
    while ((kd_fp_scale(1.0, (kd_k + 1)) <= kd_v)) {
        kd_k = kd_k + (1);
    }
    while ((kd_fp_scale(1.0, kd_k) > kd_v)) {
        kd_k = kd_k - (1);
    }
    int64_t kd_ktry = 0;
    while ((kd_ktry < 3)) {
        int64_t kd_kk = kd_k;
        if ((kd_ktry == 1)) {
            kd_kk = (kd_k - 1);
        }
        if ((kd_ktry == 2)) {
            kd_kk = (kd_k + 1);
        }
        int64_t kd_p = 1;
        while ((kd_p <= 17)) {
            double kd_scaled = kd_fp_scale(kd_v, ((kd_p - 1) - kd_kk));
            int64_t kd_mid = ((int64_t)((kd_scaled + 0.5)));
            int64_t kd_best = (0 - 1);
            int64_t kd_c = (kd_mid - 24);
            while ((kd_c <= (kd_mid + 24))) {
                if (((kd_c >= kd_fp_ipow10((kd_p - 1))) && (kd_c < kd_fp_ipow10(kd_p)))) {
                    if ((kd_fp_exact(kd_a, kd_c, ((kd_kk - kd_p) + 1), false) == kd_v)) {
                        if ((kd_best < 0)) {
                            kd_best = kd_c;
                        } else if (kd_fp_nearer(kd_a, kd_c, kd_best, ((kd_kk - kd_p) + 1), kd_v)) {
                            kd_best = kd_c;
                        }
                    }
                }
                kd_c = kd_c + (1);
            }
            if ((kd_best >= 0)) {
                return (kd_fp_render(kd_a, kd_neg, kd_best, kd_p, kd_kk));
            }
            kd_p = kd_p + (1);
        }
        kd_ktry = kd_ktry + (1);
    }
    double kd_scaled2 = kd_fp_scale(kd_v, (16 - kd_k));
    return (kd_fp_render(kd_a, kd_neg, ((int64_t)((kd_scaled2 + 0.5))), 17, kd_k));
}

void kd_fpb_load_scaled(kd_slice_int64_t kd_bi, int64_t kd_x, int64_t kd_p10, int64_t kd_p2) {
    kd_fpb_zero(kd_bi);
    int64_t kd_hi = (kd_x >> 31);
    int64_t kd_lo = (kd_x & 2147483647);
    if ((kd_hi > 0)) {
        { int64_t __kd_idx0 = (0); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_bi).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_bi).ptr[__kd_idx0] = (kd_hi); }
        int64_t kd_sh = 0;
        while ((kd_sh < 31)) {
            kd_fpb_shl1(kd_bi);
            kd_sh = kd_sh + (1);
        }
        kd_fpb_mul_add(kd_bi, 1, kd_lo);
    } else {
        { int64_t __kd_idx1 = (0); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_bi).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_bi).ptr[__kd_idx1] = (kd_lo); }
    }
    int64_t kd_t = kd_p10;
    while ((kd_t > 0)) {
        kd_fpb_mul_add(kd_bi, 10, 0);
        kd_t = kd_t - (1);
    }
    int64_t kd_b = kd_p2;
    while ((kd_b > 0)) {
        kd_fpb_shl1(kd_bi);
        kd_b = kd_b - (1);
    }
}

bool kd_fp_nearer(kd_allocator kd_a, int64_t kd_c1, int64_t kd_c0, int64_t kd_ee, double kd_v) {
    double kd_qf = kd_v;
    int64_t kd_sv = 0;
    while ((kd_qf < 4503599627370496.0)) {
        kd_qf = (kd_qf * 2.0);
        kd_sv = kd_sv + (1);
    }
    while ((kd_qf >= 9007199254740992.0)) {
        kd_qf = (kd_qf * 0.5);
        kd_sv = kd_sv - (1);
    }
    int64_t kd_qv = ((int64_t)(kd_qf));
    int64_t kd_cp10 = kd_ee;
    if ((kd_cp10 < 0)) {
        kd_cp10 = 0;
    }
    int64_t kd_vp10 = (0 - kd_ee);
    if ((kd_vp10 < 0)) {
        kd_vp10 = 0;
    }
    int64_t kd_cp2 = kd_sv;
    if ((kd_cp2 < 0)) {
        kd_cp2 = 0;
    }
    int64_t kd_vp2 = (0 - kd_sv);
    if ((kd_vp2 < 0)) {
        kd_vp2 = 0;
    }
    kd_slice_int64_t kd_xb = kd_slice_int64_t_alloc((uintptr_t)(96));
    kd_slice_int64_t kd_yb = kd_slice_int64_t_alloc((uintptr_t)(96));
    kd_slice_int64_t kd_vb = kd_slice_int64_t_alloc((uintptr_t)(96));
    kd_fpb_load_scaled(kd_vb, kd_qv, kd_vp10, kd_vp2);
    kd_fpb_load_scaled(kd_xb, kd_c1, kd_cp10, kd_cp2);
    if ((kd_fpb_cmp(kd_xb, kd_vb) >= 0)) {
        kd_fpb_sub(kd_xb, kd_vb);
    } else {
        kd_fpb_copy(kd_yb, kd_vb);
        kd_fpb_sub(kd_yb, kd_xb);
        kd_fpb_copy(kd_xb, kd_yb);
    }
    kd_fpb_load_scaled(kd_yb, kd_c0, kd_cp10, kd_cp2);
    if ((kd_fpb_cmp(kd_yb, kd_vb) >= 0)) {
        kd_fpb_sub(kd_yb, kd_vb);
    } else {
        kd_slice_int64_t kd_zb = kd_slice_int64_t_alloc((uintptr_t)(96));
        kd_fpb_copy(kd_zb, kd_vb);
        kd_fpb_sub(kd_zb, kd_yb);
        kd_fpb_copy(kd_yb, kd_zb);
        free((kd_zb).ptr);
    }
    bool kd_nearer = (kd_fpb_cmp(kd_xb, kd_yb) <= 0);
    free((kd_xb).ptr);
    free((kd_yb).ptr);
    free((kd_vb).ptr);
    return (kd_nearer);
}

kd_slice_uint8_t kd_fp_render(kd_allocator kd_a, bool kd_neg, int64_t kd_c, int64_t kd_p, int64_t kd_k) {
    kd_struct_StrBuilder kd_dsb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append_i64((&(kd_dsb)), kd_a, kd_c);
    kd_slice_uint8_t kd_digits = kd_StrBuilder_build(kd_dsb, kd_a);
    kd_StrBuilder_deinit(kd_dsb, kd_a);
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    if (kd_neg) {
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"-", .len = 1 }));
    }
    if (((kd_k >= 16) || (kd_k <= (0 - 5)))) {
        kd_StrBuilder_append((&(kd_sb)), kd_a, (( (0) < 0 || (1) < (0) || (1) > ((kd_digits).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = (kd_digits).ptr + (0), .len = (1) - (0) }));
        if ((kd_p > 1)) {
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)".", .len = 1 }));
            kd_StrBuilder_append((&(kd_sb)), kd_a, (( (1) < 0 || ((kd_digits).len) < (1) || ((kd_digits).len) > ((kd_digits).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = (kd_digits).ptr + (1), .len = ((kd_digits).len) - (1) }));
        }
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"e", .len = 1 }));
        kd_StrBuilder_append_i64((&(kd_sb)), kd_a, kd_k);
    } else if ((kd_k >= (kd_p - 1))) {
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_digits);
        int64_t kd_z = ((kd_k - kd_p) + 1);
        while ((kd_z > 0)) {
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"0", .len = 1 }));
            kd_z = kd_z - (1);
        }
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)".0", .len = 2 }));
    } else if ((kd_k >= 0)) {
        kd_StrBuilder_append((&(kd_sb)), kd_a, (( (0) < 0 || (((uintptr_t)((kd_k + 1)))) < (0) || (((uintptr_t)((kd_k + 1)))) > ((kd_digits).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = (kd_digits).ptr + (0), .len = (((uintptr_t)((kd_k + 1)))) - (0) }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)".", .len = 1 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, (( (((uintptr_t)((kd_k + 1)))) < 0 || ((kd_digits).len) < (((uintptr_t)((kd_k + 1)))) || ((kd_digits).len) > ((kd_digits).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = (kd_digits).ptr + (((uintptr_t)((kd_k + 1)))), .len = ((kd_digits).len) - (((uintptr_t)((kd_k + 1)))) }));
    } else {
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"0.", .len = 2 }));
        int64_t kd_z2 = ((0 - kd_k) - 1);
        while ((kd_z2 > 0)) {
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"0", .len = 1 }));
            kd_z2 = kd_z2 - (1);
        }
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_digits);
    }
    kd_slice_uint8_t kd_out = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    return (kd_out);
}

kd_slice_uint8_t kd_es_c_op(int64_t kd_op) {
    if ((kd_op == kd_OPC_ADD)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"+", .len = 1 }));
    }
    if ((kd_op == kd_OPC_SUB)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"-", .len = 1 }));
    }
    if ((kd_op == kd_OPC_MUL)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"*", .len = 1 }));
    }
    if ((kd_op == kd_OPC_DIV)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"/", .len = 1 }));
    }
    if ((kd_op == kd_OPC_REM)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"%", .len = 1 }));
    }
    if ((kd_op == kd_OPC_EQ)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"==", .len = 2 }));
    }
    if ((kd_op == kd_OPC_NE)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"!=", .len = 2 }));
    }
    if ((kd_op == kd_OPC_LT)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"<", .len = 1 }));
    }
    if ((kd_op == kd_OPC_LE)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"<=", .len = 2 }));
    }
    if ((kd_op == kd_OPC_GT)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)">", .len = 1 }));
    }
    if ((kd_op == kd_OPC_GE)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)">=", .len = 2 }));
    }
    if ((kd_op == kd_OPC_AND)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"&&", .len = 2 }));
    }
    if ((kd_op == kd_OPC_OR)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"||", .len = 2 }));
    }
    if ((kd_op == kd_OPC_BAND)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"&", .len = 1 }));
    }
    if ((kd_op == kd_OPC_BOR)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"|", .len = 1 }));
    }
    if ((kd_op == kd_OPC_BXOR)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"^", .len = 1 }));
    }
    if ((kd_op == kd_OPC_SHL)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"<<", .len = 2 }));
    }
    return (((kd_slice_uint8_t){ .ptr = (uint8_t *)">>", .len = 2 }));
}

bool kd_es_is_bool_result(int64_t kd_op) {
    return (((((kd_op >= kd_OPC_EQ) && (kd_op <= kd_OPC_GE)) || (kd_op == kd_OPC_AND)) || (kd_op == kd_OPC_OR)));
}

bool kd_es_chain_has_index(kd_slice_struct_Node kd_nodes, int32_t kd_n) {
    if ((kd_n < 0)) {
        return (false);
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    if (((kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_kind == kd_ND_INDEX)) {
        return (true);
    }
    if (((kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_kind == kd_ND_FIELD)) {
        return (kd_es_chain_has_index(kd_nodes, (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_a));
    }
    return (false);
}

bool kd_es_ty_is_type_kw(kd_slice_uint8_t kd_src, kd_slice_struct_Node kd_nodes, int32_t kd_tn) {
    if ((kd_tn < 0)) {
        return (false);
    }
    uintptr_t kd_u = ((uintptr_t)(kd_tn));
    int64_t kd_comp = (((((kd_F_OPT | kd_F_ERR) | kd_F_PTR) | kd_F_SLICE) | kd_F_ARRLIT) | kd_F_ARRPARAM);
    if ((((kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_flags & kd_comp) != 0)) {
        return (false);
    }
    return (kd_str_eq((( ((kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_xoff) < 0 || (((kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_xlen)) < ((kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_xoff) || (((kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_xlen)) > ((kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = (kd_src).ptr + ((kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_xoff), .len = (((kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_xlen)) - ((kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_xoff) }), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"type", .len = 4 })));
}

kd_struct_Det kd_es_detect_mode(kd_slice_uint8_t kd_src, kd_slice_struct_Node kd_nodes, int32_t kd_root, bool kd_program_mode) {
    kd_struct_Det kd_d = kd_Det_init(kd_src, kd_nodes, kd_root);
    if (kd_program_mode) {
        bool kd_has_main = false;
        int32_t kd_cur0 = kd_root;
        while ((kd_cur0 >= 0)) {
            uintptr_t kd_u0 = ((uintptr_t)(kd_cur0));
            if (((kd_slice_struct_Node_get(kd_nodes, kd_u0)).kd_kind == kd_ND_FN)) {
                kd_slice_uint8_t kd_name = (( ((kd_slice_struct_Node_get(kd_nodes, kd_u0)).kd_xoff) < 0 || (((kd_slice_struct_Node_get(kd_nodes, kd_u0)).kd_xoff + (kd_slice_struct_Node_get(kd_nodes, kd_u0)).kd_xlen)) < ((kd_slice_struct_Node_get(kd_nodes, kd_u0)).kd_xoff) || (((kd_slice_struct_Node_get(kd_nodes, kd_u0)).kd_xoff + (kd_slice_struct_Node_get(kd_nodes, kd_u0)).kd_xlen)) > ((kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = (kd_src).ptr + ((kd_slice_struct_Node_get(kd_nodes, kd_u0)).kd_xoff), .len = (((kd_slice_struct_Node_get(kd_nodes, kd_u0)).kd_xoff + (kd_slice_struct_Node_get(kd_nodes, kd_u0)).kd_xlen)) - ((kd_slice_struct_Node_get(kd_nodes, kd_u0)).kd_xoff) });
                if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"main", .len = 4 }))) {
                    kd_has_main = true;
                }
            }
            kd_cur0 = (kd_slice_struct_Node_get(kd_nodes, kd_u0)).kd_next;
        }
        if ((!kd_has_main)) {
            kd_Det_hit((&(kd_d)), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"nomain", .len = 6 }), 0);
            return (kd_d);
        }
    }
    int32_t kd_cur = kd_root;
    while ((kd_cur >= 0)) {
        if ((kd_d).kd_found) {
            return (kd_d);
        }
        uintptr_t kd_u = ((uintptr_t)(kd_cur));
        uint8_t kd_k = (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_kind;
        if (((kd_k == kd_ND_FN) && kd_es_ty_is_type_kw(kd_src, kd_nodes, (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_b))) {
            kd_Det_check_ctor((&(kd_d)), kd_cur);
        } else if ((kd_k == kd_ND_FN)) {
            kd_Det_check_fn((&(kd_d)), kd_cur, false);
        } else if ((kd_k == kd_ND_CONST)) {
            kd_Det_check_type((&(kd_d)), (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_a);
            kd_Det_check_expr((&(kd_d)), (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_b);
        } else if ((kd_k == kd_ND_TEST)) {
            kd_Det_check_block((&(kd_d)), (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_a);
        } else if ((kd_k == kd_ND_STRUCT)) {
            int32_t kd_fcur = (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_a;
            while (((kd_fcur >= 0) && (!(kd_d).kd_found))) {
                kd_Det_check_type((&(kd_d)), (kd_slice_struct_Node_get(kd_nodes, ((uintptr_t)(kd_fcur)))).kd_a);
                kd_fcur = (kd_slice_struct_Node_get(kd_nodes, ((uintptr_t)(kd_fcur)))).kd_next;
            }
            int32_t kd_mcur = (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_b;
            while (((kd_mcur >= 0) && (!(kd_d).kd_found))) {
                kd_Det_check_fn((&(kd_d)), kd_mcur, true);
                kd_mcur = (kd_slice_struct_Node_get(kd_nodes, ((uintptr_t)(kd_mcur)))).kd_next;
            }
        } else if ((kd_k == kd_ND_ENUM)) {
        } else if ((kd_k == kd_ND_UNION)) {
            int32_t kd_uvc = (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_a;
            while (((kd_uvc >= 0) && (!(kd_d).kd_found))) {
                kd_Det_check_type((&(kd_d)), (kd_slice_struct_Node_get(kd_nodes, ((uintptr_t)(kd_uvc)))).kd_a);
                kd_uvc = (kd_slice_struct_Node_get(kd_nodes, ((uintptr_t)(kd_uvc)))).kd_next;
            }
        } else if ((kd_k == kd_ND_IMPORT)) {
            kd_Det_hit((&(kd_d)), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"import", .len = 6 }), (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_off);
        } else if ((kd_k == kd_ND_ERRSET)) {
        } else {
            kd_Det_hit((&(kd_d)), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"bad-item", .len = 8 }), (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_off);
        }
        kd_cur = (kd_slice_struct_Node_get(kd_nodes, kd_u)).kd_next;
    }
    return (kd_d);
}

kd_struct_EvRes kd_ev_err(void) {
    return (((kd_struct_EvRes){ .kd_ok = false, .kd_isb = false, .kd_val = 0 }));
}

kd_struct_EvRes kd_ev_int(int64_t kd_v) {
    return (((kd_struct_EvRes){ .kd_ok = true, .kd_isb = false, .kd_val = kd_v }));
}

kd_struct_EvRes kd_ev_bool(int64_t kd_v) {
    return (((kd_struct_EvRes){ .kd_ok = true, .kd_isb = true, .kd_val = kd_v }));
}

int64_t kd_ev_i64_min(void) {
    return (((0 - 9223372036854775807) - 1));
}

kd_slice_uint8_t kd_es_decode_str(kd_allocator kd_a, kd_slice_uint8_t kd_src, uintptr_t kd_off, uintptr_t kd_len) {
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    uintptr_t kd_i = (kd_off + 1);
    uintptr_t kd_end = ((kd_off + kd_len) - 1);
    while ((kd_i < kd_end)) {
        uint8_t kd_b = kd_slice_uint8_t_get(kd_src, kd_i);
        if (((kd_b == 92) && ((kd_i + 1) < kd_end))) {
            uint8_t kd_e = kd_slice_uint8_t_get(kd_src, (kd_i + 1));
            if ((kd_e == 110)) {
                kd_StrBuilder_append_byte((&(kd_sb)), kd_a, 10);
            }
            if ((kd_e == 116)) {
                kd_StrBuilder_append_byte((&(kd_sb)), kd_a, 9);
            }
            if ((kd_e == 92)) {
                kd_StrBuilder_append_byte((&(kd_sb)), kd_a, 92);
            }
            if ((kd_e == 34)) {
                kd_StrBuilder_append_byte((&(kd_sb)), kd_a, 34);
            }
            kd_i = kd_i + (2);
        } else {
            kd_StrBuilder_append_byte((&(kd_sb)), kd_a, kd_b);
            kd_i = kd_i + (1);
        }
    }
    kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    return (kd_s);
}

bool kd_es_is_hex_digit(uint8_t kd_b) {
    if (((kd_b >= 48) && (kd_b <= 57))) {
        return (true);
    }
    if (((kd_b >= 97) && (kd_b <= 102))) {
        return (true);
    }
    return (((kd_b >= 65) && (kd_b <= 70)));
}

void kd_es_hex_digit(kd_allocator kd_a, kd_struct_StrBuilder* kd_sb, uint8_t kd_v) {
    if ((kd_v < 10)) {
        kd_StrBuilder_append_byte(kd_sb, kd_a, (48 + kd_v));
    } else {
        kd_StrBuilder_append_byte(kd_sb, kd_a, (97 + ((uint8_t)(kd_v - 10))));
    }
}

kd_slice_uint8_t kd_es_c_escape(kd_allocator kd_a, kd_slice_uint8_t kd_bytes) {
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    uintptr_t kd_i = 0;
    while ((kd_i < (kd_bytes).len)) {
        uint8_t kd_b = kd_slice_uint8_t_get(kd_bytes, kd_i);
        if ((kd_b == 92)) {
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"\\\\", .len = 2 }));
        } else if ((kd_b == 34)) {
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"\\\"", .len = 2 }));
        } else if ((kd_b == 10)) {
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"\\n", .len = 2 }));
        } else if ((kd_b == 9)) {
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"\\t", .len = 2 }));
        } else if ((kd_b == 13)) {
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"\\r", .len = 2 }));
        } else {
            kd_StrBuilder_append_byte((&(kd_sb)), kd_a, kd_b);
        }
        kd_i = kd_i + (1);
    }
    kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    return (kd_s);
}

kd_slice_uint8_t kd_es_c_string_literal(kd_allocator kd_a, kd_slice_uint8_t kd_bytes) {
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append_byte((&(kd_sb)), kd_a, 34);
    bool kd_prev_hex = false;
    uintptr_t kd_i = 0;
    while ((kd_i < (kd_bytes).len)) {
        uint8_t kd_b = kd_slice_uint8_t_get(kd_bytes, kd_i);
        if ((kd_b == 92)) {
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"\\\\", .len = 2 }));
            kd_prev_hex = false;
        } else if ((kd_b == 34)) {
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"\\\"", .len = 2 }));
            kd_prev_hex = false;
        } else if ((kd_b == 10)) {
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"\\n", .len = 2 }));
            kd_prev_hex = false;
        } else if ((kd_b == 9)) {
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"\\t", .len = 2 }));
            kd_prev_hex = false;
        } else if ((kd_b == 13)) {
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"\\r", .len = 2 }));
            kd_prev_hex = false;
        } else if (((kd_b >= 32) && (kd_b <= 126))) {
            if ((kd_prev_hex && kd_es_is_hex_digit(kd_b))) {
                kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"\" \"", .len = 3 }));
            }
            kd_StrBuilder_append_byte((&(kd_sb)), kd_a, kd_b);
            kd_prev_hex = false;
        } else {
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"\\x", .len = 2 }));
            kd_es_hex_digit(kd_a, (&(kd_sb)), (kd_b >> 4));
            kd_es_hex_digit(kd_a, (&(kd_sb)), (kd_b & 15));
            kd_prev_hex = true;
        }
        kd_i = kd_i + (1);
    }
    kd_StrBuilder_append_byte((&(kd_sb)), kd_a, 34);
    kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    return (kd_s);
}

kd_slice_uint8_t kd_es_emit_program(kd_allocator kd_a, kd_slice_uint8_t kd_src, kd_slice_struct_Node kd_nodes, int32_t kd_root) {
    kd_struct_Em kd_em = kd_Em_init(kd_a, kd_src, kd_nodes, kd_root);
    kd_Em_run((&(kd_em)), kd_a);
    return ((( (0) < 0 || ((kd_em).kd_out_len) < (0) || ((kd_em).kd_out_len) > (((kd_em).kd_out).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((kd_em).kd_out).ptr + (0), .len = ((kd_em).kd_out_len) - (0) }));
}

kd_slice_uint8_t kd_es_emit_test(kd_allocator kd_a, kd_slice_uint8_t kd_src, kd_slice_struct_Node kd_nodes, int32_t kd_root) {
    kd_struct_Em kd_em = kd_Em_init(kd_a, kd_src, kd_nodes, kd_root);
    ((kd_em).kd_is_test) = (true);
    kd_Em_run((&(kd_em)), kd_a);
    return ((( (0) < 0 || ((kd_em).kd_out_len) < (0) || ((kd_em).kd_out_len) > (((kd_em).kd_out).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((kd_em).kd_out).ptr + (0), .len = ((kd_em).kd_out_len) - (0) }));
}

int32_t kd_kc_usage(void) {
    { kd_slice_uint8_t __kd_str0 = (((kd_slice_uint8_t){ .ptr = (uint8_t *)"usage: kardc program|test INPUT STD_PATH OUTPUT [--assume-checked]", .len = 66 })); fwrite(__kd_str0.ptr, 1, __kd_str0.len, stdout); fputc('\n', stdout); };
    return (2);
}

kd_struct_StrBuilder kd_kc_location(kd_allocator kd_a, kd_slice_uint8_t kd_root, uintptr_t kd_pos) {
    kd_struct_StrBuilder kd_line = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_line)), kd_a, kd_root);
    kd_StrBuilder_append((&(kd_line)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)": byte ", .len = 7 }));
    kd_StrBuilder_append_i64((&(kd_line)), kd_a, ((int64_t)(kd_pos)));
    kd_StrBuilder_append((&(kd_line)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)": ", .len = 2 }));
    return (kd_line);
}

int32_t kd_kc_error(kd_allocator kd_a, kd_slice_uint8_t kd_root, uintptr_t kd_pos, int64_t kd_code, kd_slice_uint8_t kd_message) {
    kd_struct_StrBuilder kd_line = kd_kc_location(kd_a, kd_root, kd_pos);
    kd_StrBuilder_append_byte((&(kd_line)), kd_a, 69);
    kd_slice_uint8_t kd_number = kd_fmt_i64_pad(kd_a, kd_code, 4, true);
    kd_StrBuilder_append((&(kd_line)), kd_a, kd_number);
    free((kd_number).ptr);
    kd_StrBuilder_append_byte((&(kd_line)), kd_a, 32);
    kd_StrBuilder_append((&(kd_line)), kd_a, kd_message);
    { kd_slice_uint8_t __kd_str0 = ((( (0) < 0 || ((kd_line).kd_count) < (0) || ((kd_line).kd_count) > (((kd_line).kd_buf).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((kd_line).kd_buf).ptr + (0), .len = ((kd_line).kd_count) - (0) })); fwrite(__kd_str0.ptr, 1, __kd_str0.len, stdout); fputc('\n', stdout); };
    kd_StrBuilder_deinit(kd_line, kd_a);
    return (1);
}

kd_slice_uint8_t kd_kc_resolve_message(int64_t kd_code) {
    if ((kd_code == 1)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"invalid character or string literal", .len = 35 }));
    }
    if ((kd_code == 2)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"invalid integer literal", .len = 23 }));
    }
    if ((kd_code == 200)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"invalid syntax", .len = 14 }));
    }
    if ((kd_code == 201)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"test blocks cannot be marked pub", .len = 32 }));
    }
    if ((kd_code == 291)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"could not read imported file", .len = 28 }));
    }
    if ((kd_code == 292)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"import cycle", .len = 12 }));
    }
    if ((kd_code == 293)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"duplicate top-level name", .len = 24 }));
    }
    return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"invalid imported source", .len = 23 }));
}

int32_t kd_kc_unsupported(kd_allocator kd_a, kd_slice_uint8_t kd_root, uintptr_t kd_pos, kd_slice_uint8_t kd_word, bool kd_sema) {
    kd_struct_StrBuilder kd_line = kd_kc_location(kd_a, kd_root, kd_pos);
    if (kd_sema) {
        kd_StrBuilder_append((&(kd_line)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"semantic checker does not support ", .len = 34 }));
    } else {
        kd_StrBuilder_append((&(kd_line)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"C emitter does not support ", .len = 27 }));
    }
    kd_StrBuilder_append((&(kd_line)), kd_a, kd_word);
    if (kd_sema) {
        kd_StrBuilder_append((&(kd_line)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)". Use --assume-checked for previously validated input.", .len = 54 }));
    }
    { kd_slice_uint8_t __kd_str0 = ((( (0) < 0 || ((kd_line).kd_count) < (0) || ((kd_line).kd_count) > (((kd_line).kd_buf).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((kd_line).kd_buf).ptr + (0), .len = ((kd_line).kd_count) - (0) })); fwrite(__kd_str0.ptr, 1, __kd_str0.len, stdout); fputc('\n', stdout); };
    kd_StrBuilder_deinit(kd_line, kd_a);
    return (3);
}

int32_t kd_main(void) {
    int64_t kd_argc = ((int64_t)kd_argc_v);
    if (((kd_argc != 5) && (kd_argc != 6))) {
        return (kd_kc_usage());
    }
    kd_allocator kd_a = ((kd_allocator){0});
    kd_slice_uint8_t kd_mode = kd_arg((kd_a), (1));
    bool kd_test_mode = kd_str_eq(kd_mode, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"test", .len = 4 }));
    if (((!kd_test_mode) && (!kd_str_eq(kd_mode, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"program", .len = 7 }))))) {
        return (kd_kc_usage());
    }
    bool kd_assume_checked = (kd_argc == 6);
    if ((kd_assume_checked && (!kd_str_eq(kd_arg((kd_a), (5)), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"--assume-checked", .len = 16 }))))) {
        return (kd_kc_usage());
    }
    kd_slice_uint8_t kd_input = kd_arg((kd_a), (2));
    kd_slice_uint8_t kd_std_path = kd_arg((kd_a), (3));
    kd_slice_uint8_t kd_output = kd_arg((kd_a), (4));
    kd_struct_MrOut kd_m = kd_mr_resolve(kd_a, kd_input, kd_std_path);
    if (((kd_m).kd_kind == kd_MR_ERROR)) {
        return (kd_kc_error(kd_a, kd_input, (kd_m).kd_pos, (kd_m).kd_code, kd_kc_resolve_message((kd_m).kd_code)));
    }
    if (((kd_m).kd_kind == kd_MR_SKIP_STD)) {
        return (kd_kc_error(kd_a, kd_input, (kd_m).kd_pos, 291, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"could not read the standard library", .len = 35 })));
    }
    kd_struct_SsDet kd_sd = kd_ss_detect((kd_m).kd_src, (kd_m).kd_nodes, (kd_m).kd_root);
    if ((!(kd_sd).kd_found)) {
        kd_struct_SsOut kd_v = kd_ss_verdict(kd_a, (kd_m).kd_src, (kd_m).kd_nodes, (kd_m).kd_root);
        if (((kd_v).kd_code != 0)) {
            return (kd_kc_error(kd_a, kd_input, (kd_v).kd_pos, (kd_v).kd_code, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"semantic check failed", .len = 21 })));
        }
    }
    kd_struct_Det kd_ed = kd_es_detect_mode((kd_m).kd_src, (kd_m).kd_nodes, (kd_m).kd_root, (!kd_test_mode));
    if (((kd_ed).kd_found && kd_str_eq((kd_ed).kd_word, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"nomain", .len = 6 })))) {
        return (kd_kc_error(kd_a, kd_input, (kd_ed).kd_pos, 150, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"program has no fn main", .len = 22 })));
    }
    if (((kd_sd).kd_found && (!kd_assume_checked))) {
        return (kd_kc_unsupported(kd_a, kd_input, (kd_sd).kd_pos, (kd_sd).kd_word, true));
    }
    if ((kd_ed).kd_found) {
        return (kd_kc_unsupported(kd_a, kd_input, (kd_ed).kd_pos, (kd_ed).kd_word, false));
    }
    kd_slice_uint8_t kd_c = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"", .len = 0 });
    if (kd_test_mode) {
        kd_c = kd_es_emit_test(kd_a, (kd_m).kd_src, (kd_m).kd_nodes, (kd_m).kd_root);
    } else {
        kd_c = kd_es_emit_program(kd_a, (kd_m).kd_src, (kd_m).kd_nodes, (kd_m).kd_root);
    }
    if ((!(kd_write_file((kd_output), (kd_c), 0) != 0))) {
        kd_struct_StrBuilder kd_line = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_line)), kd_a, kd_output);
        kd_StrBuilder_append((&(kd_line)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)": cannot write generated C", .len = 26 }));
        { kd_slice_uint8_t __kd_str0 = ((( (0) < 0 || ((kd_line).kd_count) < (0) || ((kd_line).kd_count) > (((kd_line).kd_buf).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((kd_line).kd_buf).ptr + (0), .len = ((kd_line).kd_count) - (0) })); fwrite(__kd_str0.ptr, 1, __kd_str0.len, stdout); fputc('\n', stdout); };
        kd_StrBuilder_deinit(kd_line, kd_a);
        return (1);
    }
    return (0);
}

kd_struct_StrBuilder kd_StrBuilder_init(kd_allocator kd_a) {
    return (((kd_struct_StrBuilder){ .kd_buf = kd_slice_uint8_t_alloc((uintptr_t)(8)), .kd_count = 0 }));
}

void kd_StrBuilder_reserve(kd_struct_StrBuilder* kd_self, kd_allocator kd_a, uintptr_t kd_extra) {
    if ((((*(kd_self)).kd_count + kd_extra) <= ((*(kd_self)).kd_buf).len)) {
        return;
    }
    uintptr_t kd_cap = (((*(kd_self)).kd_buf).len * 2);
    while ((kd_cap < ((*(kd_self)).kd_count + kd_extra))) {
        kd_cap = (kd_cap * 2);
    }
    kd_slice_uint8_t kd_grown = kd_slice_uint8_t_alloc((uintptr_t)(kd_cap));
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_count)) {
        { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_grown).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_grown).ptr[__kd_idx0] = (kd_slice_uint8_t_get((*(kd_self)).kd_buf, kd_i)); }
        kd_i = kd_i + (1);
    }
    free(((*(kd_self)).kd_buf).ptr);
    ((*(kd_self)).kd_buf) = (kd_grown);
}

void kd_StrBuilder_append(kd_struct_StrBuilder* kd_self, kd_allocator kd_a, kd_slice_uint8_t kd_s) {
    kd_StrBuilder_reserve(kd_self, kd_a, (kd_s).len);
    uintptr_t kd_i = 0;
    while ((kd_i < (kd_s).len)) {
        { int64_t __kd_idx0 = (((*(kd_self)).kd_count + kd_i)); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= ((*(kd_self)).kd_buf).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_buf).ptr[__kd_idx0] = (kd_slice_uint8_t_get(kd_s, kd_i)); }
        kd_i = kd_i + (1);
    }
    {
        uintptr_t *__kd_pl1 = (&((*(kd_self)).kd_count));
        *__kd_pl1 = *__kd_pl1 + ((kd_s).len);
    }
}

void kd_StrBuilder_append_byte(kd_struct_StrBuilder* kd_self, kd_allocator kd_a, uint8_t kd_b) {
    kd_StrBuilder_reserve(kd_self, kd_a, 1);
    { int64_t __kd_idx0 = ((*(kd_self)).kd_count); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= ((*(kd_self)).kd_buf).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_buf).ptr[__kd_idx0] = (kd_b); }
    {
        uintptr_t *__kd_pl1 = (&((*(kd_self)).kd_count));
        *__kd_pl1 = *__kd_pl1 + (1);
    }
}

void kd_StrBuilder_append_i64(kd_struct_StrBuilder* kd_self, kd_allocator kd_a, int64_t kd_v) {
    kd_slice_uint8_t kd_t = kd_fmt_i64(kd_a, kd_v);
    kd_StrBuilder_append(kd_self, kd_a, kd_t);
    free((kd_t).ptr);
}

kd_slice_uint8_t kd_StrBuilder_build(kd_struct_StrBuilder kd_self, kd_allocator kd_a) {
    kd_slice_uint8_t kd_out = kd_slice_uint8_t_alloc((uintptr_t)((kd_self).kd_count));
    uintptr_t kd_i = 0;
    while ((kd_i < (kd_self).kd_count)) {
        { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_out).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_out).ptr[__kd_idx0] = (kd_slice_uint8_t_get((kd_self).kd_buf, kd_i)); }
        kd_i = kd_i + (1);
    }
    return (kd_out);
}

void kd_StrBuilder_deinit(kd_struct_StrBuilder kd_self, kd_allocator kd_a) {
    free(((kd_self).kd_buf).ptr);
}

kd_struct_BitSet kd_BitSet_init(kd_allocator kd_a, uintptr_t kd_nbits) {
    kd_slice_uint64_t kd_w = kd_slice_uint64_t_alloc((uintptr_t)(kd_bitset_words_for(kd_nbits)));
    uintptr_t kd_i = 0;
    while ((kd_i < (kd_w).len)) {
        { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_w).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_w).ptr[__kd_idx0] = (0); }
        kd_i = kd_i + (1);
    }
    return (((kd_struct_BitSet){ .kd_words = kd_w, .kd_nbits = kd_nbits }));
}

void kd_BitSet_clear(kd_struct_BitSet* kd_self, uintptr_t kd_i) {
    if ((kd_i >= (*(kd_self)).kd_nbits)) {
        return;
    }
    { int64_t __kd_idx0 = ((kd_i / 64)); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= ((*(kd_self)).kd_words).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_words).ptr[__kd_idx0] = ((kd_slice_uint64_t_get((*(kd_self)).kd_words, (kd_i / 64)) & (~kd_bitset_mask(kd_i)))); }
}

void kd_BitSet_deinit(kd_struct_BitSet kd_self, kd_allocator kd_a) {
    free(((kd_self).kd_words).ptr);
}

kd_struct_Rng kd_Rng_init(uint64_t kd_seed) {
    uint64_t kd_s = kd_seed;
    if ((kd_s == 0)) {
        kd_s = 88172645463325252;
    }
    return (((kd_struct_Rng){ .kd_state = kd_s }));
}

uint64_t kd_Rng_next_u64(kd_struct_Rng* kd_self) {
    uint64_t kd_x = (*(kd_self)).kd_state;
    kd_x = (kd_x ^ (kd_x >> 12));
    kd_x = (kd_x ^ (kd_x << 25));
    kd_x = (kd_x ^ (kd_x >> 27));
    ((*(kd_self)).kd_state) = (kd_x);
    return ((kd_x * 2685821657736338717));
}

uint64_t kd_Rng_next_below(kd_struct_Rng* kd_self, uint64_t kd_n) {
    if ((kd_n == 0)) {
        return (0);
    }
    return ((kd_Rng_next_u64(kd_self) % kd_n));
}

kd_struct_Crc32 kd_Crc32_init(void) {
    return (((kd_struct_Crc32){ .kd_state = 4294967295 }));
}

bool kd_Splitter_next(kd_struct_Splitter* kd_self) {
    if ((*(kd_self)).kd_done) {
        return (false);
    }
    uintptr_t kd_start = (*(kd_self)).kd_pos;
    uintptr_t kd_i = kd_start;
    while ((kd_i < ((*(kd_self)).kd_src).len)) {
        if ((kd_slice_uint8_t_get((*(kd_self)).kd_src, kd_i) == (*(kd_self)).kd_sep)) {
            break;
        }
        kd_i = kd_i + (1);
    }
    ((*(kd_self)).kd_cur_off) = (kd_start);
    ((*(kd_self)).kd_cur_len) = ((kd_i - kd_start));
    if ((kd_i < ((*(kd_self)).kd_src).len)) {
        ((*(kd_self)).kd_pos) = ((kd_i + 1));
    } else {
        ((*(kd_self)).kd_done) = (true);
    }
    return (true);
}

bool kd_StrSplitter_next(kd_struct_StrSplitter* kd_self) {
    if ((*(kd_self)).kd_done) {
        return (false);
    }
    ((*(kd_self)).kd_cur_off) = ((*(kd_self)).kd_pos);
    if ((((*(kd_self)).kd_sep).len == 0)) {
        ((*(kd_self)).kd_cur_len) = ((((*(kd_self)).kd_src).len - (*(kd_self)).kd_pos));
        ((*(kd_self)).kd_done) = (true);
        return (true);
    }
    int64_t kd_m = kd_strops_find_from((*(kd_self)).kd_src, (*(kd_self)).kd_sep, (*(kd_self)).kd_pos);
    if ((kd_m < 0)) {
        ((*(kd_self)).kd_cur_len) = ((((*(kd_self)).kd_src).len - (*(kd_self)).kd_pos));
        ((*(kd_self)).kd_done) = (true);
    } else {
        ((*(kd_self)).kd_cur_len) = ((((uintptr_t)(kd_m)) - (*(kd_self)).kd_pos));
        ((*(kd_self)).kd_pos) = ((((uintptr_t)(kd_m)) + ((*(kd_self)).kd_sep).len));
    }
    return (true);
}

int32_t kd_Json_push_node(kd_struct_Json* kd_self, kd_allocator kd_a, uint8_t kd_kind) {
    if (((*(kd_self)).kd_count == ((*(kd_self)).kd_nodes).len)) {
        kd_slice_struct_JsonNode kd_grown = kd_slice_struct_JsonNode_alloc((uintptr_t)((((*(kd_self)).kd_nodes).len * 2)));
        uintptr_t kd_i = 0;
        while ((kd_i < (*(kd_self)).kd_count)) {
            { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_grown).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_grown).ptr[__kd_idx0] = (kd_slice_struct_JsonNode_get((*(kd_self)).kd_nodes, kd_i)); }
            kd_i = kd_i + (1);
        }
        free(((*(kd_self)).kd_nodes).ptr);
        ((*(kd_self)).kd_nodes) = (kd_grown);
    }
    { int64_t __kd_idx1 = ((*(kd_self)).kd_count); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= ((*(kd_self)).kd_nodes).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_nodes).ptr[__kd_idx1] = (((kd_struct_JsonNode){ .kd_kind = kd_kind, .kd_num = 0.0, .kd_str_off = 0, .kd_str_len = 0, .kd_key_off = 0, .kd_key_len = 0, .kd_first_child = (0 - 1), .kd_last_child = (0 - 1), .kd_next_sibling = (0 - 1), .kd_child_count = 0 })); }
    {
        uintptr_t *__kd_pl2 = (&((*(kd_self)).kd_count));
        *__kd_pl2 = *__kd_pl2 + (1);
    }
    return (((int32_t)(((*(kd_self)).kd_count - 1))));
}

void kd_Json_deinit(kd_struct_Json kd_self, kd_allocator kd_a) {
    free(((kd_self).kd_nodes).ptr);
}

kd_struct_Heap kd_Heap_init(kd_allocator kd_a) {
    return (((kd_struct_Heap){ .kd_items = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_count = 0 }));
}

void kd_Heap_grow(kd_struct_Heap* kd_self, kd_allocator kd_a) {
    kd_slice_int64_t kd_grown = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_items).len * 2)));
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_count)) {
        { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_grown).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_grown).ptr[__kd_idx0] = (kd_slice_int64_t_get((*(kd_self)).kd_items, kd_i)); }
        kd_i = kd_i + (1);
    }
    free(((*(kd_self)).kd_items).ptr);
    ((*(kd_self)).kd_items) = (kd_grown);
}

void kd_Heap_push(kd_struct_Heap* kd_self, kd_allocator kd_a, int64_t kd_x) {
    if (((*(kd_self)).kd_count == ((*(kd_self)).kd_items).len)) {
        kd_Heap_grow(kd_self, kd_a);
    }
    { int64_t __kd_idx0 = ((*(kd_self)).kd_count); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= ((*(kd_self)).kd_items).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_items).ptr[__kd_idx0] = (kd_x); }
    {
        uintptr_t *__kd_pl1 = (&((*(kd_self)).kd_count));
        *__kd_pl1 = *__kd_pl1 + (1);
    }
    kd_heap_sift_up((*(kd_self)).kd_items, ((*(kd_self)).kd_count - 1));
}

void kd_Heap_clear(kd_struct_Heap* kd_self) {
    ((*(kd_self)).kd_count) = (0);
}

void kd_Heap_deinit(kd_struct_Heap kd_self, kd_allocator kd_a) {
    free(((kd_self).kd_items).ptr);
}

kd_struct_Sha256 kd_Sha256_init(void) {
    return (((kd_struct_Sha256){ .kd_h = ((kd_arr_uint32_t_8){ .data = { 1779033703, 3144134277, 1013904242, 2773480762, 1359893119, 2600822924, 528734635, 1541459225 } }), .kd_buf = kd_sha256_zero_block(), .kd_buf_len = 0, .kd_total = 0 }));
}

kd_struct_CsvRow kd_CsvRow_init(kd_allocator kd_a) {
    return (((kd_struct_CsvRow){ .kd_data = kd_slice_uint8_t_alloc((uintptr_t)(16)), .kd_dlen = 0, .kd_spans = kd_slice_struct_SpanPair_alloc((uintptr_t)(4)), .kd_count = 0 }));
}

void kd_CsvRow_reserve_data(kd_struct_CsvRow* kd_self, kd_allocator kd_a, uintptr_t kd_extra) {
    if ((((*(kd_self)).kd_dlen + kd_extra) <= ((*(kd_self)).kd_data).len)) {
        return;
    }
    uintptr_t kd_cap = (((*(kd_self)).kd_data).len * 2);
    while ((kd_cap < ((*(kd_self)).kd_dlen + kd_extra))) {
        kd_cap = (kd_cap * 2);
    }
    kd_slice_uint8_t kd_grown = kd_slice_uint8_t_alloc((uintptr_t)(kd_cap));
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_dlen)) {
        { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_grown).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_grown).ptr[__kd_idx0] = (kd_slice_uint8_t_get((*(kd_self)).kd_data, kd_i)); }
        kd_i = kd_i + (1);
    }
    free(((*(kd_self)).kd_data).ptr);
    ((*(kd_self)).kd_data) = (kd_grown);
}

void kd_CsvRow_push_byte(kd_struct_CsvRow* kd_self, kd_allocator kd_a, uint8_t kd_b) {
    kd_CsvRow_reserve_data(kd_self, kd_a, 1);
    { int64_t __kd_idx0 = ((*(kd_self)).kd_dlen); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= ((*(kd_self)).kd_data).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_data).ptr[__kd_idx0] = (kd_b); }
    {
        uintptr_t *__kd_pl1 = (&((*(kd_self)).kd_dlen));
        *__kd_pl1 = *__kd_pl1 + (1);
    }
}

void kd_CsvRow_end_field(kd_struct_CsvRow* kd_self, kd_allocator kd_a, uintptr_t kd_off) {
    if (((*(kd_self)).kd_count == ((*(kd_self)).kd_spans).len)) {
        kd_slice_struct_SpanPair kd_grown = kd_slice_struct_SpanPair_alloc((uintptr_t)((((*(kd_self)).kd_spans).len * 2)));
        uintptr_t kd_i = 0;
        while ((kd_i < (*(kd_self)).kd_count)) {
            { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_grown).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_grown).ptr[__kd_idx0] = (kd_slice_struct_SpanPair_get((*(kd_self)).kd_spans, kd_i)); }
            kd_i = kd_i + (1);
        }
        free(((*(kd_self)).kd_spans).ptr);
        ((*(kd_self)).kd_spans) = (kd_grown);
    }
    { int64_t __kd_idx1 = ((*(kd_self)).kd_count); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= ((*(kd_self)).kd_spans).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_spans).ptr[__kd_idx1] = (((kd_struct_SpanPair){ .kd_off = kd_off, .kd_len = ((*(kd_self)).kd_dlen - kd_off) })); }
    {
        uintptr_t *__kd_pl2 = (&((*(kd_self)).kd_count));
        *__kd_pl2 = *__kd_pl2 + (1);
    }
}

void kd_CsvRow_push(kd_struct_CsvRow* kd_self, kd_allocator kd_a, kd_slice_uint8_t kd_f) {
    uintptr_t kd_off = (*(kd_self)).kd_dlen;
    kd_CsvRow_reserve_data(kd_self, kd_a, (kd_f).len);
    uintptr_t kd_i = 0;
    while ((kd_i < (kd_f).len)) {
        { int64_t __kd_idx0 = ((kd_off + kd_i)); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= ((*(kd_self)).kd_data).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_data).ptr[__kd_idx0] = (kd_slice_uint8_t_get(kd_f, kd_i)); }
        kd_i = kd_i + (1);
    }
    {
        uintptr_t *__kd_pl1 = (&((*(kd_self)).kd_dlen));
        *__kd_pl1 = *__kd_pl1 + ((kd_f).len);
    }
    kd_CsvRow_end_field(kd_self, kd_a, kd_off);
}

void kd_CsvRow_clear(kd_struct_CsvRow* kd_self) {
    ((*(kd_self)).kd_dlen) = (0);
    ((*(kd_self)).kd_count) = (0);
}

void kd_CsvRow_deinit(kd_struct_CsvRow kd_self, kd_allocator kd_a) {
    free(((kd_self).kd_data).ptr);
    free(((kd_self).kd_spans).ptr);
}

uintptr_t kd_CsvRow_scan_from(kd_struct_CsvRow* kd_self, kd_allocator kd_a, kd_slice_uint8_t kd_src, uintptr_t kd_from) {
    uintptr_t kd_p = kd_from;
    while (true) {
        uintptr_t kd_start = (*(kd_self)).kd_dlen;
        if (((kd_p < (kd_src).len) && (kd_slice_uint8_t_get(kd_src, kd_p) == 34))) {
            kd_p = kd_p + (1);
            bool kd_closed = false;
            while (((kd_p < (kd_src).len) && (!kd_closed))) {
                uint8_t kd_c = kd_slice_uint8_t_get(kd_src, kd_p);
                if ((kd_c == 34)) {
                    if ((((kd_p + 1) < (kd_src).len) && (kd_slice_uint8_t_get(kd_src, (kd_p + 1)) == 34))) {
                        kd_CsvRow_push_byte(kd_self, kd_a, 34);
                        kd_p = kd_p + (2);
                    } else {
                        kd_p = kd_p + (1);
                        kd_closed = true;
                    }
                } else {
                    kd_CsvRow_push_byte(kd_self, kd_a, kd_c);
                    kd_p = kd_p + (1);
                }
            }
        }
        while (((((kd_p < (kd_src).len) && (kd_slice_uint8_t_get(kd_src, kd_p) != 44)) && (kd_slice_uint8_t_get(kd_src, kd_p) != 13)) && (kd_slice_uint8_t_get(kd_src, kd_p) != 10))) {
            kd_CsvRow_push_byte(kd_self, kd_a, kd_slice_uint8_t_get(kd_src, kd_p));
            kd_p = kd_p + (1);
        }
        kd_CsvRow_end_field(kd_self, kd_a, kd_start);
        if ((kd_p >= (kd_src).len)) {
            return (kd_p);
        }
        if ((kd_slice_uint8_t_get(kd_src, kd_p) == 44)) {
            kd_p = kd_p + (1);
        } else {
            if ((kd_slice_uint8_t_get(kd_src, kd_p) == 13)) {
                kd_p = kd_p + (1);
                if (((kd_p < (kd_src).len) && (kd_slice_uint8_t_get(kd_src, kd_p) == 10))) {
                    kd_p = kd_p + (1);
                }
            } else {
                kd_p = kd_p + (1);
            }
            return (kd_p);
        }
    }
    return (kd_p);
}

kd_struct_CsvReader kd_CsvReader_init(kd_allocator kd_a, kd_slice_uint8_t kd_src) {
    return (((kd_struct_CsvReader){ .kd_src = kd_src, .kd_pos = 0, .kd_row = kd_CsvRow_init(kd_a), .kd_rec = 0 }));
}

bool kd_CsvReader_next(kd_struct_CsvReader* kd_self, kd_allocator kd_a) {
    if (((*(kd_self)).kd_pos >= ((*(kd_self)).kd_src).len)) {
        return (false);
    }
    kd_CsvRow_clear((&((*(kd_self)).kd_row)));
    ((*(kd_self)).kd_pos) = (kd_CsvRow_scan_from((&((*(kd_self)).kd_row)), kd_a, (*(kd_self)).kd_src, (*(kd_self)).kd_pos));
    {
        uintptr_t *__kd_pl0 = (&((*(kd_self)).kd_rec));
        *__kd_pl0 = *__kd_pl0 + (1);
    }
    return (true);
}

void kd_CsvReader_deinit(kd_struct_CsvReader kd_self, kd_allocator kd_a) {
    kd_CsvRow_deinit((kd_self).kd_row, kd_a);
}

kd_struct_BigInt kd_BigInt_wrap(kd_slice_int64_t kd_limbs, uintptr_t kd_n, bool kd_neg) {
    uintptr_t kd_m = kd_n;
    while (((kd_m > 1) && (kd_slice_int64_t_get(kd_limbs, (kd_m - 1)) == 0))) {
        kd_m = kd_m - (1);
    }
    bool kd_s = kd_neg;
    if (((kd_m == 1) && (kd_slice_int64_t_get(kd_limbs, 0) == 0))) {
        kd_s = false;
    }
    return (((kd_struct_BigInt){ .kd_limbs = kd_limbs, .kd_n = kd_m, .kd_neg = kd_s }));
}

kd_struct_BigInt kd_BigInt_from_i64(kd_allocator kd_a, int64_t kd_v) {
    kd_slice_int64_t kd_limbs = kd_slice_int64_t_alloc((uintptr_t)(3));
    int64_t kd_m = kd_v;
    if ((kd_v > 0)) {
        kd_m = (0 - kd_v);
    }
    uintptr_t kd_i = 0;
    while (true) {
        { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_limbs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_limbs).ptr[__kd_idx0] = ((0 - (kd_m % kd_BIGINT_BASE))); }
        kd_m = (kd_m / kd_BIGINT_BASE);
        kd_i = kd_i + (1);
        if ((kd_m == 0)) {
            break;
        }
    }
    return (kd_BigInt_wrap(kd_limbs, kd_i, (kd_v < 0)));
}

kd_struct_BigInt kd_BigInt_add_signed(kd_struct_BigInt kd_self, kd_allocator kd_a, kd_struct_BigInt kd_other, bool kd_other_neg) {
    if (((kd_self).kd_neg == kd_other_neg)) {
        uintptr_t kd_cap = (kd_self).kd_n;
        if (((kd_other).kd_n > kd_cap)) {
            kd_cap = (kd_other).kd_n;
        }
        kd_slice_int64_t kd_out = kd_slice_int64_t_alloc((uintptr_t)((kd_cap + 1)));
        kd_bigint_add_into((kd_self).kd_limbs, (kd_self).kd_n, (kd_other).kd_limbs, (kd_other).kd_n, kd_out);
        return (kd_BigInt_wrap(kd_out, (kd_cap + 1), (kd_self).kd_neg));
    }
    int32_t kd_c = kd_bigint_cmp_mag((kd_self).kd_limbs, (kd_self).kd_n, (kd_other).kd_limbs, (kd_other).kd_n);
    if ((kd_c == 0)) {
        return (kd_BigInt_from_i64(kd_a, 0));
    }
    if ((kd_c > 0)) {
        kd_slice_int64_t kd_big = kd_slice_int64_t_alloc((uintptr_t)((kd_self).kd_n));
        kd_bigint_sub_into((kd_self).kd_limbs, (kd_self).kd_n, (kd_other).kd_limbs, (kd_other).kd_n, kd_big);
        return (kd_BigInt_wrap(kd_big, (kd_self).kd_n, (kd_self).kd_neg));
    }
    kd_slice_int64_t kd_small = kd_slice_int64_t_alloc((uintptr_t)((kd_other).kd_n));
    kd_bigint_sub_into((kd_other).kd_limbs, (kd_other).kd_n, (kd_self).kd_limbs, (kd_self).kd_n, kd_small);
    return (kd_BigInt_wrap(kd_small, (kd_other).kd_n, kd_other_neg));
}

kd_struct_BigInt kd_BigInt_add(kd_struct_BigInt kd_self, kd_allocator kd_a, kd_struct_BigInt kd_other) {
    return (kd_BigInt_add_signed(kd_self, kd_a, kd_other, (kd_other).kd_neg));
}

void kd_BigInt_deinit(kd_struct_BigInt kd_self, kd_allocator kd_a) {
    free(((kd_self).kd_limbs).ptr);
}

kd_struct_Lexer kd_Lexer_init(kd_slice_uint8_t kd_src) {
    return (((kd_struct_Lexer){ .kd_src = kd_src, .kd_pos = 0, .kd_failed = false, .kd_err_code = 0, .kd_err_pos = 0 }));
}

kd_struct_Token kd_Lexer_fail(kd_struct_Lexer* kd_self, uint8_t kd_code, uintptr_t kd_at) {
    ((*(kd_self)).kd_failed) = (true);
    ((*(kd_self)).kd_err_code) = (kd_code);
    ((*(kd_self)).kd_err_pos) = (kd_at);
    return (((kd_struct_Token){ .kd_kind = kd_TK_ERROR, .kd_off = kd_at, .kd_len = ((uintptr_t)(kd_code)) }));
}

kd_struct_Token kd_Lexer_make(kd_struct_Lexer* kd_self, uint8_t kd_kind, uintptr_t kd_w) {
    kd_struct_Token kd_t = ((kd_struct_Token){ .kd_kind = kd_kind, .kd_off = (*(kd_self)).kd_pos, .kd_len = kd_w });
    {
        uintptr_t *__kd_pl0 = (&((*(kd_self)).kd_pos));
        *__kd_pl0 = *__kd_pl0 + (kd_w);
    }
    return (kd_t);
}

kd_struct_Token kd_Lexer_next(kd_struct_Lexer* kd_self) {
    if ((*(kd_self)).kd_failed) {
        return (((kd_struct_Token){ .kd_kind = kd_TK_ERROR, .kd_off = (*(kd_self)).kd_err_pos, .kd_len = ((uintptr_t)((*(kd_self)).kd_err_code)) }));
    }
    kd_slice_uint8_t kd_src = (*(kd_self)).kd_src;
    uintptr_t kd_n = (kd_src).len;
    while (((*(kd_self)).kd_pos < kd_n)) {
        uint8_t kd_b = kd_slice_uint8_t_get(kd_src, (*(kd_self)).kd_pos);
        if (((((kd_b == 32) || (kd_b == 9)) || (kd_b == 13)) || (kd_b == 10))) {
            {
                uintptr_t *__kd_pl0 = (&((*(kd_self)).kd_pos));
                *__kd_pl0 = *__kd_pl0 + (1);
            }
            continue;
        }
        if (((kd_b == 47) && (((*(kd_self)).kd_pos + 1) < kd_n))) {
            if ((kd_slice_uint8_t_get(kd_src, ((*(kd_self)).kd_pos + 1)) == 47)) {
                {
                    uintptr_t *__kd_pl1 = (&((*(kd_self)).kd_pos));
                    *__kd_pl1 = *__kd_pl1 + (2);
                }
                while ((((*(kd_self)).kd_pos < kd_n) && (kd_slice_uint8_t_get(kd_src, (*(kd_self)).kd_pos) != 10))) {
                    {
                        uintptr_t *__kd_pl2 = (&((*(kd_self)).kd_pos));
                        *__kd_pl2 = *__kd_pl2 + (1);
                    }
                }
                continue;
            }
        }
        if (kd_lx_is_ident_start(kd_b)) {
            uintptr_t kd_start = (*(kd_self)).kd_pos;
            {
                uintptr_t *__kd_pl3 = (&((*(kd_self)).kd_pos));
                *__kd_pl3 = *__kd_pl3 + (1);
            }
            while ((((*(kd_self)).kd_pos < kd_n) && kd_lx_is_ident_continue(kd_slice_uint8_t_get(kd_src, (*(kd_self)).kd_pos)))) {
                {
                    uintptr_t *__kd_pl4 = (&((*(kd_self)).kd_pos));
                    *__kd_pl4 = *__kd_pl4 + (1);
                }
            }
            kd_slice_uint8_t kd_w = (( (kd_start) < 0 || ((*(kd_self)).kd_pos) < (kd_start) || ((*(kd_self)).kd_pos) > ((kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = (kd_src).ptr + (kd_start), .len = ((*(kd_self)).kd_pos) - (kd_start) });
            return (((kd_struct_Token){ .kd_kind = kd_lx_kw_kind(kd_w), .kd_off = kd_start, .kd_len = ((*(kd_self)).kd_pos - kd_start) }));
        }
        if (kd_lx_is_digit(kd_b)) {
            uintptr_t kd_start = (*(kd_self)).kd_pos;
            if ((kd_lx_int_base((( (kd_start) < 0 || (kd_n) < (kd_start) || (kd_n) > ((kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = (kd_src).ptr + (kd_start), .len = (kd_n) - (kd_start) })) != 10)) {
                {
                    uintptr_t *__kd_pl5 = (&((*(kd_self)).kd_pos));
                    *__kd_pl5 = *__kd_pl5 + (2);
                }
                while ((((*(kd_self)).kd_pos < kd_n) && kd_lx_is_ident_continue(kd_slice_uint8_t_get(kd_src, (*(kd_self)).kd_pos)))) {
                    {
                        uintptr_t *__kd_pl6 = (&((*(kd_self)).kd_pos));
                        *__kd_pl6 = *__kd_pl6 + (1);
                    }
                }
            } else {
                {
                    uintptr_t *__kd_pl7 = (&((*(kd_self)).kd_pos));
                    *__kd_pl7 = *__kd_pl7 + (1);
                }
                while ((((*(kd_self)).kd_pos < kd_n) && kd_lx_is_digit(kd_slice_uint8_t_get(kd_src, (*(kd_self)).kd_pos)))) {
                    {
                        uintptr_t *__kd_pl8 = (&((*(kd_self)).kd_pos));
                        *__kd_pl8 = *__kd_pl8 + (1);
                    }
                }
                if ((((((*(kd_self)).kd_pos + 1) < kd_n) && (kd_slice_uint8_t_get(kd_src, (*(kd_self)).kd_pos) == 46)) && kd_lx_is_digit(kd_slice_uint8_t_get(kd_src, ((*(kd_self)).kd_pos + 1))))) {
                    {
                        uintptr_t *__kd_pl9 = (&((*(kd_self)).kd_pos));
                        *__kd_pl9 = *__kd_pl9 + (1);
                    }
                    while ((((*(kd_self)).kd_pos < kd_n) && kd_lx_is_digit(kd_slice_uint8_t_get(kd_src, (*(kd_self)).kd_pos)))) {
                        {
                            uintptr_t *__kd_pl10 = (&((*(kd_self)).kd_pos));
                            *__kd_pl10 = *__kd_pl10 + (1);
                        }
                    }
                    return (((kd_struct_Token){ .kd_kind = kd_TK_FLOAT, .kd_off = kd_start, .kd_len = ((*(kd_self)).kd_pos - kd_start) }));
                }
            }
            if ((kd_lx_int_value((( (kd_start) < 0 || ((*(kd_self)).kd_pos) < (kd_start) || ((*(kd_self)).kd_pos) > ((kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = (kd_src).ptr + (kd_start), .len = ((*(kd_self)).kd_pos) - (kd_start) })) >= 0)) {
                return (((kd_struct_Token){ .kd_kind = kd_TK_INT, .kd_off = kd_start, .kd_len = ((*(kd_self)).kd_pos - kd_start) }));
            }
            return (kd_Lexer_fail(kd_self, 2, kd_start));
        }
        if ((kd_b == 34)) {
            uintptr_t kd_start = (*(kd_self)).kd_pos;
            {
                uintptr_t *__kd_pl11 = (&((*(kd_self)).kd_pos));
                *__kd_pl11 = *__kd_pl11 + (1);
            }
            bool kd_terminated = false;
            while (((*(kd_self)).kd_pos < kd_n)) {
                uint8_t kd_c = kd_slice_uint8_t_get(kd_src, (*(kd_self)).kd_pos);
                if ((kd_c == 34)) {
                    {
                        uintptr_t *__kd_pl12 = (&((*(kd_self)).kd_pos));
                        *__kd_pl12 = *__kd_pl12 + (1);
                    }
                    kd_terminated = true;
                    break;
                }
                if ((kd_c == 92)) {
                    if ((((*(kd_self)).kd_pos + 1) < kd_n)) {
                        uint8_t kd_e = kd_slice_uint8_t_get(kd_src, ((*(kd_self)).kd_pos + 1));
                        if (((((kd_e != 110) && (kd_e != 116)) && (kd_e != 92)) && (kd_e != 34))) {
                            return (kd_Lexer_fail(kd_self, 1, (*(kd_self)).kd_pos));
                        }
                        {
                            uintptr_t *__kd_pl13 = (&((*(kd_self)).kd_pos));
                            *__kd_pl13 = *__kd_pl13 + (2);
                        }
                        continue;
                    }
                    {
                        uintptr_t *__kd_pl14 = (&((*(kd_self)).kd_pos));
                        *__kd_pl14 = *__kd_pl14 + (1);
                    }
                    break;
                }
                {
                    uintptr_t *__kd_pl15 = (&((*(kd_self)).kd_pos));
                    *__kd_pl15 = *__kd_pl15 + (kd_lx_utf8_len(kd_c));
                }
                if (((*(kd_self)).kd_pos > kd_n)) {
                    ((*(kd_self)).kd_pos) = (kd_n);
                }
            }
            if ((!kd_terminated)) {
                return (kd_Lexer_fail(kd_self, 1, kd_start));
            }
            return (((kd_struct_Token){ .kd_kind = kd_TK_STR, .kd_off = kd_start, .kd_len = ((*(kd_self)).kd_pos - kd_start) }));
        }
        uint8_t kd_two = 0;
        if ((((*(kd_self)).kd_pos + 1) < kd_n)) {
            kd_two = kd_slice_uint8_t_get(kd_src, ((*(kd_self)).kd_pos + 1));
        }
        if ((kd_b == 40)) {
            return (kd_Lexer_make(kd_self, kd_TK_LPAREN, 1));
        }
        if ((kd_b == 41)) {
            return (kd_Lexer_make(kd_self, kd_TK_RPAREN, 1));
        }
        if ((kd_b == 123)) {
            return (kd_Lexer_make(kd_self, kd_TK_LBRACE, 1));
        }
        if ((kd_b == 125)) {
            return (kd_Lexer_make(kd_self, kd_TK_RBRACE, 1));
        }
        if ((kd_b == 91)) {
            return (kd_Lexer_make(kd_self, kd_TK_LBRACKET, 1));
        }
        if ((kd_b == 93)) {
            return (kd_Lexer_make(kd_self, kd_TK_RBRACKET, 1));
        }
        if ((kd_b == 44)) {
            return (kd_Lexer_make(kd_self, kd_TK_COMMA, 1));
        }
        if ((kd_b == 59)) {
            return (kd_Lexer_make(kd_self, kd_TK_SEMICOLON, 1));
        }
        if ((kd_b == 58)) {
            return (kd_Lexer_make(kd_self, kd_TK_COLON, 1));
        }
        if ((kd_b == 46)) {
            if ((kd_two == 46)) {
                return (kd_Lexer_make(kd_self, kd_TK_DOTDOT, 2));
            }
            return (kd_Lexer_make(kd_self, kd_TK_DOT, 1));
        }
        if ((kd_b == 38)) {
            return (kd_Lexer_make(kd_self, kd_TK_AMP, 1));
        }
        if ((kd_b == 124)) {
            return (kd_Lexer_make(kd_self, kd_TK_PIPE, 1));
        }
        if ((kd_b == 64)) {
            return (kd_Lexer_make(kd_self, kd_TK_AT, 1));
        }
        if ((kd_b == 43)) {
            if ((kd_two == 61)) {
                return (kd_Lexer_make(kd_self, kd_TK_PLUSEQ, 2));
            }
            return (kd_Lexer_make(kd_self, kd_TK_PLUS, 1));
        }
        if ((kd_b == 45)) {
            if ((kd_two == 61)) {
                return (kd_Lexer_make(kd_self, kd_TK_MINUSEQ, 2));
            }
            return (kd_Lexer_make(kd_self, kd_TK_MINUS, 1));
        }
        if ((kd_b == 42)) {
            if ((kd_two == 61)) {
                return (kd_Lexer_make(kd_self, kd_TK_STAREQ, 2));
            }
            return (kd_Lexer_make(kd_self, kd_TK_STAR, 1));
        }
        if ((kd_b == 47)) {
            if ((kd_two == 61)) {
                return (kd_Lexer_make(kd_self, kd_TK_SLASHEQ, 2));
            }
            return (kd_Lexer_make(kd_self, kd_TK_SLASH, 1));
        }
        if ((kd_b == 37)) {
            if ((kd_two == 61)) {
                return (kd_Lexer_make(kd_self, kd_TK_PERCENTEQ, 2));
            }
            return (kd_Lexer_make(kd_self, kd_TK_PERCENT, 1));
        }
        if ((kd_b == 63)) {
            return (kd_Lexer_make(kd_self, kd_TK_QUESTION, 1));
        }
        if ((kd_b == 61)) {
            if ((kd_two == 61)) {
                return (kd_Lexer_make(kd_self, kd_TK_EQEQ, 2));
            }
            if ((kd_two == 62)) {
                return (kd_Lexer_make(kd_self, kd_TK_FATARROW, 2));
            }
            return (kd_Lexer_make(kd_self, kd_TK_EQ, 1));
        }
        if ((kd_b == 33)) {
            if ((kd_two == 61)) {
                return (kd_Lexer_make(kd_self, kd_TK_BANGEQ, 2));
            }
            return (kd_Lexer_make(kd_self, kd_TK_BANG, 1));
        }
        if ((kd_b == 60)) {
            if ((kd_two == 60)) {
                return (kd_Lexer_make(kd_self, kd_TK_SHL, 2));
            }
            if ((kd_two == 61)) {
                return (kd_Lexer_make(kd_self, kd_TK_LE, 2));
            }
            return (kd_Lexer_make(kd_self, kd_TK_LT, 1));
        }
        if ((kd_b == 62)) {
            if ((kd_two == 62)) {
                return (kd_Lexer_make(kd_self, kd_TK_SHR, 2));
            }
            if ((kd_two == 61)) {
                return (kd_Lexer_make(kd_self, kd_TK_GE, 2));
            }
            return (kd_Lexer_make(kd_self, kd_TK_GT, 1));
        }
        if ((kd_b == 94)) {
            return (kd_Lexer_make(kd_self, kd_TK_CARET, 1));
        }
        if ((kd_b == 126)) {
            return (kd_Lexer_make(kd_self, kd_TK_TILDE, 1));
        }
        return (kd_Lexer_fail(kd_self, 1, (*(kd_self)).kd_pos));
    }
    return (((kd_struct_Token){ .kd_kind = kd_TK_EOF, .kd_off = kd_n, .kd_len = 0 }));
}

kd_struct_Chain kd_Chain_init(void) {
    return (((kd_struct_Chain){ .kd_head = (0 - 1), .kd_tail = (0 - 1) }));
}

void kd_Chain_add(kd_struct_Chain* kd_self, kd_slice_struct_Node kd_nodes, int32_t kd_idx) {
    if (((*(kd_self)).kd_tail >= 0)) {
        (kd_slice_struct_Node_at(kd_nodes, ((uintptr_t)((*(kd_self)).kd_tail)))->kd_next) = (kd_idx);
    } else {
        ((*(kd_self)).kd_head) = (kd_idx);
    }
    ((*(kd_self)).kd_tail) = (kd_idx);
}

kd_struct_Parser kd_Parser_init(kd_allocator kd_a, kd_slice_uint8_t kd_src, kd_slice_struct_Token kd_toks) {
    return (((kd_struct_Parser){ .kd_src = kd_src, .kd_toks = kd_toks, .kd_pos = 0, .kd_nodes = kd_slice_struct_Node_alloc((uintptr_t)(256)), .kd_count = 0, .kd_failed = false, .kd_ecode = 0, .kd_epos = 0, .kd_last_off = 0, .kd_last_len = 0, .kd_sb_fields = (0 - 1), .kd_sb_methods = (0 - 1), .kd_root = (0 - 1) }));
}

int32_t kd_Parser_push_node(kd_struct_Parser* kd_self, kd_allocator kd_a, uint8_t kd_kind, uintptr_t kd_off, uintptr_t kd_end) {
    if (((*(kd_self)).kd_count == ((*(kd_self)).kd_nodes).len)) {
        kd_slice_struct_Node kd_grown = kd_slice_struct_Node_alloc((uintptr_t)((((*(kd_self)).kd_nodes).len * 2)));
        uintptr_t kd_i = 0;
        while ((kd_i < (*(kd_self)).kd_count)) {
            { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_grown).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_grown).ptr[__kd_idx0] = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_i)); }
            kd_i = kd_i + (1);
        }
        free(((*(kd_self)).kd_nodes).ptr);
        ((*(kd_self)).kd_nodes) = (kd_grown);
    }
    { int64_t __kd_idx1 = ((*(kd_self)).kd_count); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= ((*(kd_self)).kd_nodes).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_nodes).ptr[__kd_idx1] = (((kd_struct_Node){ .kd_kind = kd_kind, .kd_a = (0 - 1), .kd_b = (0 - 1), .kd_c = (0 - 1), .kd_next = (0 - 1), .kd_off = kd_off, .kd_len = (kd_end - kd_off), .kd_xoff = 0, .kd_xlen = 0, .kd_yoff = 0, .kd_ylen = 0, .kd_zoff = 0, .kd_zlen = 0, .kd_val = 0, .kd_val2 = 0, .kd_flags = 0 })); }
    {
        uintptr_t *__kd_pl2 = (&((*(kd_self)).kd_count));
        *__kd_pl2 = *__kd_pl2 + (1);
    }
    return (((int32_t)(((*(kd_self)).kd_count - 1))));
}

uintptr_t kd_Parser_nstart(kd_struct_Parser* kd_self, int32_t kd_n) {
    return ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_n)))).kd_off);
}

uintptr_t kd_Parser_nend(kd_struct_Parser* kd_self, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    return (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_len));
}

void kd_Parser_set_abc(kd_struct_Parser* kd_self, int32_t kd_n, int32_t kd_av, int32_t kd_bv, int32_t kd_cv) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    (kd_slice_struct_Node_at((*(kd_self)).kd_nodes, kd_u)->kd_a) = (kd_av);
    (kd_slice_struct_Node_at((*(kd_self)).kd_nodes, kd_u)->kd_b) = (kd_bv);
    (kd_slice_struct_Node_at((*(kd_self)).kd_nodes, kd_u)->kd_c) = (kd_cv);
}

void kd_Parser_set_x(kd_struct_Parser* kd_self, int32_t kd_n, uintptr_t kd_off, uintptr_t kd_len) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    (kd_slice_struct_Node_at((*(kd_self)).kd_nodes, kd_u)->kd_xoff) = (kd_off);
    (kd_slice_struct_Node_at((*(kd_self)).kd_nodes, kd_u)->kd_xlen) = (kd_len);
}

void kd_Parser_set_y(kd_struct_Parser* kd_self, int32_t kd_n, uintptr_t kd_off, uintptr_t kd_len) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    (kd_slice_struct_Node_at((*(kd_self)).kd_nodes, kd_u)->kd_yoff) = (kd_off);
    (kd_slice_struct_Node_at((*(kd_self)).kd_nodes, kd_u)->kd_ylen) = (kd_len);
}

void kd_Parser_set_z(kd_struct_Parser* kd_self, int32_t kd_n, uintptr_t kd_off, uintptr_t kd_len) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    (kd_slice_struct_Node_at((*(kd_self)).kd_nodes, kd_u)->kd_zoff) = (kd_off);
    (kd_slice_struct_Node_at((*(kd_self)).kd_nodes, kd_u)->kd_zlen) = (kd_len);
}

void kd_Parser_add_flag(kd_struct_Parser* kd_self, int32_t kd_n, int64_t kd_f) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    (kd_slice_struct_Node_at((*(kd_self)).kd_nodes, kd_u)->kd_flags) = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags | kd_f));
}

void kd_Parser_set_val(kd_struct_Parser* kd_self, int32_t kd_n, int64_t kd_v) {
    (kd_slice_struct_Node_at((*(kd_self)).kd_nodes, ((uintptr_t)(kd_n)))->kd_val) = (kd_v);
}

void kd_Parser_widen(kd_struct_Parser* kd_self, int32_t kd_n, uintptr_t kd_off, uintptr_t kd_end) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uintptr_t kd_s = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off;
    uintptr_t kd_e = (kd_s + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_len);
    if ((kd_off < kd_s)) {
        kd_s = kd_off;
    }
    if ((kd_end > kd_e)) {
        kd_e = kd_end;
    }
    (kd_slice_struct_Node_at((*(kd_self)).kd_nodes, kd_u)->kd_off) = (kd_s);
    (kd_slice_struct_Node_at((*(kd_self)).kd_nodes, kd_u)->kd_len) = ((kd_e - kd_s));
}

uint8_t kd_Parser_peek_kind(kd_struct_Parser* kd_self) {
    return ((kd_slice_struct_Token_get((*(kd_self)).kd_toks, (*(kd_self)).kd_pos)).kd_kind);
}

uintptr_t kd_Parser_peek_off(kd_struct_Parser* kd_self) {
    return ((kd_slice_struct_Token_get((*(kd_self)).kd_toks, (*(kd_self)).kd_pos)).kd_off);
}

uintptr_t kd_Parser_peek_len(kd_struct_Parser* kd_self) {
    return ((kd_slice_struct_Token_get((*(kd_self)).kd_toks, (*(kd_self)).kd_pos)).kd_len);
}

uint8_t kd_Parser_peek2_kind(kd_struct_Parser* kd_self) {
    uintptr_t kd_i = ((*(kd_self)).kd_pos + 1);
    if ((kd_i >= ((*(kd_self)).kd_toks).len)) {
        kd_i = (((*(kd_self)).kd_toks).len - 1);
    }
    return ((kd_slice_struct_Token_get((*(kd_self)).kd_toks, kd_i)).kd_kind);
}

uint8_t kd_Parser_peek3_kind(kd_struct_Parser* kd_self) {
    uintptr_t kd_i = ((*(kd_self)).kd_pos + 2);
    if ((kd_i >= ((*(kd_self)).kd_toks).len)) {
        kd_i = (((*(kd_self)).kd_toks).len - 1);
    }
    return ((kd_slice_struct_Token_get((*(kd_self)).kd_toks, kd_i)).kd_kind);
}

void kd_Parser_bump(kd_struct_Parser* kd_self) {
    if ((((*(kd_self)).kd_pos + 1) < ((*(kd_self)).kd_toks).len)) {
        {
            uintptr_t *__kd_pl0 = (&((*(kd_self)).kd_pos));
            *__kd_pl0 = *__kd_pl0 + (1);
        }
    }
}

bool kd_Parser_at_eof(kd_struct_Parser* kd_self) {
    return ((kd_Parser_peek_kind(kd_self) == kd_TK_EOF));
}

bool kd_Parser_at(kd_struct_Parser* kd_self, uint8_t kd_k) {
    return ((kd_Parser_peek_kind(kd_self) == kd_k));
}

bool kd_Parser_eat(kd_struct_Parser* kd_self, uint8_t kd_k) {
    if (kd_Parser_at(kd_self, kd_k)) {
        kd_Parser_bump(kd_self);
        return (true);
    }
    return (false);
}

void kd_Parser_note(kd_struct_Parser* kd_self, int64_t kd_code, uintptr_t kd_p) {
    if ((!(*(kd_self)).kd_failed)) {
        ((*(kd_self)).kd_failed) = (true);
        ((*(kd_self)).kd_ecode) = (kd_code);
        ((*(kd_self)).kd_epos) = (kd_p);
    }
}

kd_err_void kd_Parser_expect(kd_struct_Parser* kd_self, uint8_t kd_k) {
    if ((!kd_Parser_at(kd_self, kd_k))) {
        kd_Parser_note(kd_self, 200, kd_Parser_peek_off(kd_self));
        return (((kd_err_void){ .err = 1 }));
    }
    ((*(kd_self)).kd_last_off) = (kd_Parser_peek_off(kd_self));
    ((*(kd_self)).kd_last_len) = (kd_Parser_peek_len(kd_self));
    kd_Parser_bump(kd_self);
return ((kd_err_void){ .err = 0 });
}

kd_err_void kd_Parser_expect_ident(kd_struct_Parser* kd_self) {
    if ((!kd_Parser_at(kd_self, kd_TK_IDENT))) {
        kd_Parser_note(kd_self, 200, kd_Parser_peek_off(kd_self));
        return (((kd_err_void){ .err = 1 }));
    }
    ((*(kd_self)).kd_last_off) = (kd_Parser_peek_off(kd_self));
    ((*(kd_self)).kd_last_len) = (kd_Parser_peek_len(kd_self));
    kd_Parser_bump(kd_self);
return ((kd_err_void){ .err = 0 });
}

kd_slice_uint8_t kd_Parser_peek_text(kd_struct_Parser* kd_self) {
    uintptr_t kd_o = kd_Parser_peek_off(kd_self);
    return ((( (kd_o) < 0 || ((kd_o + kd_Parser_peek_len(kd_self))) < (kd_o) || ((kd_o + kd_Parser_peek_len(kd_self))) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_o), .len = ((kd_o + kd_Parser_peek_len(kd_self))) - (kd_o) }));
}

kd_err_int32_t kd_Parser_parse_module(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    kd_struct_Chain kd_ch = kd_Chain_init();
    while ((!kd_Parser_at_eof(kd_self))) {
        kd_err_int32_t __kd_try0 = kd_Parser_parse_item(kd_self, kd_a);
        if (__kd_try0.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try0.err };
        }
        int32_t kd_it = __kd_try0.val;
        kd_Chain_add((&(kd_ch)), (*(kd_self)).kd_nodes, kd_it);
    }
    ((*(kd_self)).kd_root) = ((kd_ch).kd_head);
    return (((kd_err_int32_t){ .err = 0, .val = (kd_ch).kd_head }));
}

kd_err_int32_t kd_Parser_parse_item(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    uintptr_t kd_start = kd_Parser_peek_off(kd_self);
    if (kd_Parser_at(kd_self, kd_TK_AT)) {
        kd_err_int32_t __kd_try0 = kd_Parser_parse_import(kd_self, kd_a, kd_start);
        if (__kd_try0.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try0.err };
        }
        return (((kd_err_int32_t){ .err = 0, .val = __kd_try0.val }));
    }
    bool kd_is_pub = kd_Parser_eat(kd_self, kd_TK_KW_PUB);
    uint8_t kd_k = kd_Parser_peek_kind(kd_self);
    if ((kd_k == kd_TK_KW_FN)) {
        kd_err_int32_t __kd_try1 = kd_Parser_parse_func_decl(kd_self, kd_a, kd_is_pub, kd_start);
        if (__kd_try1.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try1.err };
        }
        return (((kd_err_int32_t){ .err = 0, .val = __kd_try1.val }));
    }
    if ((kd_k == kd_TK_KW_CONST)) {
        kd_err_int32_t __kd_try2 = kd_Parser_parse_const(kd_self, kd_a, kd_is_pub, kd_start);
        if (__kd_try2.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try2.err };
        }
        return (((kd_err_int32_t){ .err = 0, .val = __kd_try2.val }));
    }
    if ((kd_k == kd_TK_KW_TEST)) {
        if (kd_is_pub) {
            kd_Parser_note(kd_self, 201, kd_Parser_peek_off(kd_self));
        }
        kd_err_int32_t __kd_try3 = kd_Parser_parse_test(kd_self, kd_a, kd_start);
        if (__kd_try3.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try3.err };
        }
        return (((kd_err_int32_t){ .err = 0, .val = __kd_try3.val }));
    }
    kd_Parser_note(kd_self, 200, kd_Parser_peek_off(kd_self));
    return (((kd_err_int32_t){ .err = 1 }));
}

kd_err_int32_t kd_Parser_parse_import(kd_struct_Parser* kd_self, kd_allocator kd_a, uintptr_t kd_start) {
    kd_Parser_bump(kd_self);
    bool kd_is_import = false;
    if (kd_Parser_at(kd_self, kd_TK_IDENT)) {
        if (kd_str_eq(kd_Parser_peek_text(kd_self), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"import", .len = 6 }))) {
            kd_is_import = true;
        }
    }
    if ((!kd_is_import)) {
        kd_Parser_note(kd_self, 200, kd_Parser_peek_off(kd_self));
        return (((kd_err_int32_t){ .err = 1 }));
    }
    kd_Parser_bump(kd_self);
    kd_err_void __kd_try0 = kd_Parser_expect(kd_self, kd_TK_LPAREN);
    if (__kd_try0.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try0.err };
    }
    (void)(((void)0));
    kd_err_void __kd_try1 = kd_Parser_expect(kd_self, kd_TK_STR);
    if (__kd_try1.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try1.err };
    }
    (void)(((void)0));
    uintptr_t kd_path_off = (*(kd_self)).kd_last_off;
    uintptr_t kd_path_len = (*(kd_self)).kd_last_len;
    kd_err_void __kd_try2 = kd_Parser_expect(kd_self, kd_TK_RPAREN);
    if (__kd_try2.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try2.err };
    }
    (void)(((void)0));
    kd_err_void __kd_try3 = kd_Parser_expect(kd_self, kd_TK_SEMICOLON);
    if (__kd_try3.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try3.err };
    }
    (void)(((void)0));
    int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_ND_IMPORT, kd_start, ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
    kd_Parser_set_x(kd_self, kd_n, kd_path_off, kd_path_len);
    return (((kd_err_int32_t){ .err = 0, .val = kd_n }));
}

kd_err_int32_t kd_Parser_parse_func_decl(kd_struct_Parser* kd_self, kd_allocator kd_a, bool kd_is_pub, uintptr_t kd_start) {
    kd_Parser_bump(kd_self);
    kd_err_void __kd_try0 = kd_Parser_expect_ident(kd_self);
    if (__kd_try0.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try0.err };
    }
    (void)(((void)0));
    uintptr_t kd_name_off = (*(kd_self)).kd_last_off;
    uintptr_t kd_name_len = (*(kd_self)).kd_last_len;
    kd_err_void __kd_try1 = kd_Parser_expect(kd_self, kd_TK_LPAREN);
    if (__kd_try1.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try1.err };
    }
    (void)(((void)0));
    kd_err_int32_t __kd_try2 = kd_Parser_parse_params(kd_self, kd_a);
    if (__kd_try2.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try2.err };
    }
    int32_t kd_params = __kd_try2.val;
    kd_err_void __kd_try3 = kd_Parser_expect(kd_self, kd_TK_RPAREN);
    if (__kd_try3.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try3.err };
    }
    (void)(((void)0));
    kd_err_int32_t __kd_try4 = kd_Parser_parse_type(kd_self, kd_a);
    if (__kd_try4.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try4.err };
    }
    int32_t kd_ret = __kd_try4.val;
    kd_err_int32_t __kd_try5 = kd_Parser_parse_block(kd_self, kd_a);
    if (__kd_try5.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try5.err };
    }
    int32_t kd_body = __kd_try5.val;
    int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_ND_FN, kd_start, kd_Parser_nend(kd_self, kd_body));
    kd_Parser_set_abc(kd_self, kd_n, kd_params, kd_ret, kd_body);
    kd_Parser_set_x(kd_self, kd_n, kd_name_off, kd_name_len);
    if (kd_is_pub) {
        kd_Parser_add_flag(kd_self, kd_n, kd_F_PUB);
    }
    return (((kd_err_int32_t){ .err = 0, .val = kd_n }));
}

kd_err_int32_t kd_Parser_parse_params(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    kd_struct_Chain kd_ch = kd_Chain_init();
    if (kd_Parser_at(kd_self, kd_TK_RPAREN)) {
        return (((kd_err_int32_t){ .err = 0, .val = (kd_ch).kd_head }));
    }
    while (true) {
        bool kd_is_ct = false;
        uintptr_t kd_start = 0;
        if (kd_Parser_at(kd_self, kd_TK_KW_COMPTIME)) {
            kd_is_ct = true;
            kd_start = kd_Parser_peek_off(kd_self);
            kd_Parser_bump(kd_self);
        }
        kd_err_void __kd_try0 = kd_Parser_expect_ident(kd_self);
        if (__kd_try0.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try0.err };
        }
        (void)(((void)0));
        uintptr_t kd_name_off = (*(kd_self)).kd_last_off;
        uintptr_t kd_name_len = (*(kd_self)).kd_last_len;
        if ((!kd_is_ct)) {
            kd_start = kd_name_off;
        }
        kd_err_void __kd_try1 = kd_Parser_expect(kd_self, kd_TK_COLON);
        if (__kd_try1.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try1.err };
        }
        (void)(((void)0));
        kd_err_int32_t __kd_try2 = kd_Parser_parse_type(kd_self, kd_a);
        if (__kd_try2.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try2.err };
        }
        int32_t kd_ty = __kd_try2.val;
        int32_t kd_p = kd_Parser_push_node(kd_self, kd_a, kd_ND_PARAM, kd_start, kd_Parser_nend(kd_self, kd_ty));
        kd_Parser_set_abc(kd_self, kd_p, kd_ty, (0 - 1), (0 - 1));
        kd_Parser_set_x(kd_self, kd_p, kd_name_off, kd_name_len);
        if (kd_is_ct) {
            kd_Parser_add_flag(kd_self, kd_p, kd_F_COMPTIME);
        }
        kd_Chain_add((&(kd_ch)), (*(kd_self)).kd_nodes, kd_p);
        if (kd_Parser_eat(kd_self, kd_TK_COMMA)) {
            if (kd_Parser_at(kd_self, kd_TK_RPAREN)) {
                break;
            }
        } else {
            break;
        }
    }
    return (((kd_err_int32_t){ .err = 0, .val = (kd_ch).kd_head }));
}

kd_err_int32_t kd_Parser_parse_type_base(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    bool kd_is_this = kd_Parser_at(kd_self, kd_TK_AT);
    uintptr_t kd_name_off = 0;
    uintptr_t kd_name_len = 0;
    uintptr_t kd_start = 0;
    uintptr_t kd_end = 0;
    if (kd_is_this) {
        kd_start = kd_Parser_peek_off(kd_self);
        kd_Parser_bump(kd_self);
        bool kd_ok_this = false;
        if (kd_Parser_at(kd_self, kd_TK_IDENT)) {
            if (kd_str_eq(kd_Parser_peek_text(kd_self), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"This", .len = 4 }))) {
                kd_ok_this = true;
            }
        }
        if ((!kd_ok_this)) {
            kd_Parser_note(kd_self, 200, kd_Parser_peek_off(kd_self));
            return (((kd_err_int32_t){ .err = 1 }));
        }
        kd_Parser_bump(kd_self);
        kd_err_void __kd_try0 = kd_Parser_expect(kd_self, kd_TK_LPAREN);
        if (__kd_try0.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try0.err };
        }
        (void)(((void)0));
        kd_err_void __kd_try1 = kd_Parser_expect(kd_self, kd_TK_RPAREN);
        if (__kd_try1.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try1.err };
        }
        (void)(((void)0));
        kd_end = ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len);
    } else {
        kd_err_void __kd_try2 = kd_Parser_expect_ident(kd_self);
        if (__kd_try2.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try2.err };
        }
        (void)(((void)0));
        kd_name_off = (*(kd_self)).kd_last_off;
        kd_name_len = (*(kd_self)).kd_last_len;
        kd_start = kd_name_off;
        kd_end = (kd_name_off + kd_name_len);
    }
    bool kd_has_args = false;
    int32_t kd_args = (0 - 1);
    if (((!kd_is_this) && kd_Parser_at(kd_self, kd_TK_LPAREN))) {
        kd_has_args = true;
        kd_Parser_bump(kd_self);
        kd_struct_Chain kd_ch = kd_Chain_init();
        if ((!kd_Parser_at(kd_self, kd_TK_RPAREN))) {
            while (true) {
                kd_err_int32_t __kd_try3 = kd_Parser_parse_type_base(kd_self, kd_a);
                if (__kd_try3.err != 0) {
                    return (kd_err_int32_t){ .err = __kd_try3.err };
                }
                int32_t kd_arg = __kd_try3.val;
                kd_Chain_add((&(kd_ch)), (*(kd_self)).kd_nodes, kd_arg);
                if ((!kd_Parser_eat(kd_self, kd_TK_COMMA))) {
                    break;
                }
            }
        }
        kd_args = (kd_ch).kd_head;
        kd_err_void __kd_try4 = kd_Parser_expect(kd_self, kd_TK_RPAREN);
        if (__kd_try4.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try4.err };
        }
        (void)(((void)0));
        kd_end = ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len);
    }
    int32_t kd_t = kd_Parser_push_node(kd_self, kd_a, kd_ND_TYPE, kd_start, kd_end);
    kd_Parser_set_x(kd_self, kd_t, kd_name_off, kd_name_len);
    if (kd_is_this) {
        kd_Parser_add_flag(kd_self, kd_t, kd_F_THIS);
    }
    if (kd_has_args) {
        kd_Parser_add_flag(kd_self, kd_t, kd_F_APP);
        (kd_slice_struct_Node_at((*(kd_self)).kd_nodes, ((uintptr_t)(kd_t)))->kd_a) = (kd_args);
    }
    return (((kd_err_int32_t){ .err = 0, .val = kd_t }));
}

kd_err_int32_t kd_Parser_parse_type(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    if (kd_Parser_at(kd_self, kd_TK_STAR)) {
        uintptr_t kd_star_off = kd_Parser_peek_off(kd_self);
        kd_Parser_bump(kd_self);
        kd_err_int32_t __kd_try0 = kd_Parser_parse_type_base(kd_self, kd_a);
        if (__kd_try0.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try0.err };
        }
        int32_t kd_t = __kd_try0.val;
        kd_Parser_add_flag(kd_self, kd_t, kd_F_PTR);
        kd_Parser_widen(kd_self, kd_t, kd_star_off, kd_star_off);
        return (((kd_err_int32_t){ .err = 0, .val = kd_t }));
    }
    if (kd_Parser_at(kd_self, kd_TK_LBRACKET)) {
        uintptr_t kd_lb_off = kd_Parser_peek_off(kd_self);
        kd_Parser_bump(kd_self);
        if (kd_Parser_at(kd_self, kd_TK_RBRACKET)) {
            kd_Parser_bump(kd_self);
            kd_err_int32_t __kd_try1 = kd_Parser_parse_type_base(kd_self, kd_a);
            if (__kd_try1.err != 0) {
                return (kd_err_int32_t){ .err = __kd_try1.err };
            }
            int32_t kd_t = __kd_try1.val;
            kd_Parser_add_flag(kd_self, kd_t, kd_F_SLICE);
            kd_Parser_widen(kd_self, kd_t, kd_lb_off, kd_lb_off);
            return (((kd_err_int32_t){ .err = 0, .val = kd_t }));
        }
        bool kd_is_lit = false;
        int64_t kd_lit = 0;
        uintptr_t kd_p_off = 0;
        uintptr_t kd_p_len = 0;
        if (kd_Parser_at(kd_self, kd_TK_INT)) {
            kd_is_lit = true;
            kd_lit = kd_lx_int_value(kd_Parser_peek_text(kd_self));
            kd_Parser_bump(kd_self);
        } else if (kd_Parser_at(kd_self, kd_TK_IDENT)) {
            kd_p_off = kd_Parser_peek_off(kd_self);
            kd_p_len = kd_Parser_peek_len(kd_self);
            kd_Parser_bump(kd_self);
        } else {
            kd_Parser_note(kd_self, 200, kd_Parser_peek_off(kd_self));
            return (((kd_err_int32_t){ .err = 1 }));
        }
        kd_err_void __kd_try2 = kd_Parser_expect(kd_self, kd_TK_RBRACKET);
        if (__kd_try2.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try2.err };
        }
        (void)(((void)0));
        kd_err_int32_t __kd_try3 = kd_Parser_parse_type_base(kd_self, kd_a);
        if (__kd_try3.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try3.err };
        }
        int32_t kd_t2 = __kd_try3.val;
        if (kd_is_lit) {
            kd_Parser_add_flag(kd_self, kd_t2, kd_F_ARRLIT);
            kd_Parser_set_val(kd_self, kd_t2, kd_lit);
        } else {
            kd_Parser_add_flag(kd_self, kd_t2, kd_F_ARRPARAM);
            kd_Parser_set_y(kd_self, kd_t2, kd_p_off, kd_p_len);
        }
        kd_Parser_widen(kd_self, kd_t2, kd_lb_off, kd_lb_off);
        return (((kd_err_int32_t){ .err = 0, .val = kd_t2 }));
    }
    bool kd_has_opt = false;
    uintptr_t kd_opt_off = 0;
    if (kd_Parser_at(kd_self, kd_TK_QUESTION)) {
        kd_has_opt = true;
        kd_opt_off = kd_Parser_peek_off(kd_self);
        kd_Parser_bump(kd_self);
    }
    bool kd_has_err = false;
    uintptr_t kd_err_off = 0;
    if (((!kd_has_opt) && kd_Parser_at(kd_self, kd_TK_BANG))) {
        kd_has_err = true;
        kd_err_off = kd_Parser_peek_off(kd_self);
        kd_Parser_bump(kd_self);
    }
    kd_err_int32_t __kd_try4 = kd_Parser_parse_type_base(kd_self, kd_a);
    if (__kd_try4.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try4.err };
    }
    int32_t kd_base = __kd_try4.val;
    if (((!kd_has_opt) && (!kd_has_err))) {
        if (((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_base)))).kd_flags & kd_F_APP) == 0) && kd_Parser_at(kd_self, kd_TK_BANG))) {
            kd_Parser_bump(kd_self);
            uintptr_t kd_set_off = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_base)))).kd_xoff;
            uintptr_t kd_set_len = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_base)))).kd_xlen;
            bool kd_set_this = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_base)))).kd_flags & kd_F_THIS) != 0);
            uintptr_t kd_set_start = kd_Parser_nstart(kd_self, kd_base);
            kd_err_int32_t __kd_try5 = kd_Parser_parse_type_base(kd_self, kd_a);
            if (__kd_try5.err != 0) {
                return (kd_err_int32_t){ .err = __kd_try5.err };
            }
            int32_t kd_pay = __kd_try5.val;
            kd_Parser_add_flag(kd_self, kd_pay, kd_F_ERR);
            kd_Parser_add_flag(kd_self, kd_pay, kd_F_ERRSET);
            kd_Parser_set_y(kd_self, kd_pay, kd_set_off, kd_set_len);
            if (kd_set_this) {
                kd_Parser_add_flag(kd_self, kd_pay, kd_F_ESETTHIS);
            }
            kd_Parser_widen(kd_self, kd_pay, kd_set_start, kd_set_start);
            return (((kd_err_int32_t){ .err = 0, .val = kd_pay }));
        }
    }
    if (kd_has_opt) {
        kd_Parser_add_flag(kd_self, kd_base, kd_F_OPT);
        kd_Parser_widen(kd_self, kd_base, kd_opt_off, kd_opt_off);
    }
    if (kd_has_err) {
        kd_Parser_add_flag(kd_self, kd_base, kd_F_ERR);
        kd_Parser_widen(kd_self, kd_base, kd_err_off, kd_err_off);
    }
    return (((kd_err_int32_t){ .err = 0, .val = kd_base }));
}

kd_err_int32_t kd_Parser_parse_const(kd_struct_Parser* kd_self, kd_allocator kd_a, bool kd_is_pub, uintptr_t kd_start) {
    kd_Parser_bump(kd_self);
    kd_err_void __kd_try0 = kd_Parser_expect_ident(kd_self);
    if (__kd_try0.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try0.err };
    }
    (void)(((void)0));
    uintptr_t kd_name_off = (*(kd_self)).kd_last_off;
    uintptr_t kd_name_len = (*(kd_self)).kd_last_len;
    if (kd_Parser_at(kd_self, kd_TK_EQ)) {
        uint8_t kd_k2 = kd_Parser_peek2_kind(kd_self);
        if ((kd_k2 == kd_TK_KW_STRUCT)) {
            kd_err_int32_t __kd_try1 = kd_Parser_parse_struct_decl(kd_self, kd_a, kd_is_pub, kd_name_off, kd_name_len, kd_start);
            if (__kd_try1.err != 0) {
                return (kd_err_int32_t){ .err = __kd_try1.err };
            }
            return (((kd_err_int32_t){ .err = 0, .val = __kd_try1.val }));
        }
        if ((kd_k2 == kd_TK_KW_ENUM)) {
            kd_err_int32_t __kd_try2 = kd_Parser_parse_enum_decl(kd_self, kd_a, kd_is_pub, kd_name_off, kd_name_len, kd_start);
            if (__kd_try2.err != 0) {
                return (kd_err_int32_t){ .err = __kd_try2.err };
            }
            return (((kd_err_int32_t){ .err = 0, .val = __kd_try2.val }));
        }
        if ((kd_k2 == kd_TK_KW_UNION)) {
            kd_err_int32_t __kd_try3 = kd_Parser_parse_union_decl(kd_self, kd_a, kd_is_pub, kd_name_off, kd_name_len, kd_start);
            if (__kd_try3.err != 0) {
                return (kd_err_int32_t){ .err = __kd_try3.err };
            }
            return (((kd_err_int32_t){ .err = 0, .val = __kd_try3.val }));
        }
        if (((kd_k2 == kd_TK_KW_ERROR) && (kd_Parser_peek3_kind(kd_self) == kd_TK_LBRACE))) {
            kd_err_int32_t __kd_try4 = kd_Parser_parse_error_set_decl(kd_self, kd_a, kd_is_pub, kd_name_off, kd_name_len, kd_start);
            if (__kd_try4.err != 0) {
                return (kd_err_int32_t){ .err = __kd_try4.err };
            }
            return (((kd_err_int32_t){ .err = 0, .val = __kd_try4.val }));
        }
        kd_Parser_bump(kd_self);
        kd_err_int32_t __kd_try5 = kd_Parser_parse_expr(kd_self, kd_a);
        if (__kd_try5.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try5.err };
        }
        int32_t kd_v = __kd_try5.val;
        kd_err_void __kd_try6 = kd_Parser_expect(kd_self, kd_TK_SEMICOLON);
        if (__kd_try6.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try6.err };
        }
        (void)(((void)0));
        int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_ND_CONST, kd_start, ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
        kd_Parser_set_abc(kd_self, kd_n, (0 - 1), kd_v, (0 - 1));
        kd_Parser_set_x(kd_self, kd_n, kd_name_off, kd_name_len);
        if (kd_is_pub) {
            kd_Parser_add_flag(kd_self, kd_n, kd_F_PUB);
        }
        return (((kd_err_int32_t){ .err = 0, .val = kd_n }));
    }
    kd_err_void __kd_try7 = kd_Parser_expect(kd_self, kd_TK_COLON);
    if (__kd_try7.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try7.err };
    }
    (void)(((void)0));
    kd_err_int32_t __kd_try8 = kd_Parser_parse_type(kd_self, kd_a);
    if (__kd_try8.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try8.err };
    }
    int32_t kd_ty = __kd_try8.val;
    kd_err_void __kd_try9 = kd_Parser_expect(kd_self, kd_TK_EQ);
    if (__kd_try9.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try9.err };
    }
    (void)(((void)0));
    kd_err_int32_t __kd_try10 = kd_Parser_parse_expr(kd_self, kd_a);
    if (__kd_try10.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try10.err };
    }
    int32_t kd_v2 = __kd_try10.val;
    kd_err_void __kd_try11 = kd_Parser_expect(kd_self, kd_TK_SEMICOLON);
    if (__kd_try11.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try11.err };
    }
    (void)(((void)0));
    int32_t kd_n2 = kd_Parser_push_node(kd_self, kd_a, kd_ND_CONST, kd_start, ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
    kd_Parser_set_abc(kd_self, kd_n2, kd_ty, kd_v2, (0 - 1));
    kd_Parser_set_x(kd_self, kd_n2, kd_name_off, kd_name_len);
    if (kd_is_pub) {
        kd_Parser_add_flag(kd_self, kd_n2, kd_F_PUB);
    }
    return (((kd_err_int32_t){ .err = 0, .val = kd_n2 }));
}

kd_err_void kd_Parser_parse_struct_body(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    kd_struct_Chain kd_fields = kd_Chain_init();
    while ((((!kd_Parser_at(kd_self, kd_TK_RBRACE)) && (!kd_Parser_at(kd_self, kd_TK_KW_FN))) && (!kd_Parser_at(kd_self, kd_TK_KW_PUB)))) {
        kd_err_void __kd_try0 = kd_Parser_expect_ident(kd_self);
        if (__kd_try0.err != 0) {
            return (kd_err_void){ .err = __kd_try0.err };
        }
        (void)(((void)0));
        uintptr_t kd_f_off = (*(kd_self)).kd_last_off;
        uintptr_t kd_f_len = (*(kd_self)).kd_last_len;
        kd_err_void __kd_try1 = kd_Parser_expect(kd_self, kd_TK_COLON);
        if (__kd_try1.err != 0) {
            return (kd_err_void){ .err = __kd_try1.err };
        }
        (void)(((void)0));
        kd_err_int32_t __kd_try2 = kd_Parser_parse_type(kd_self, kd_a);
        if (__kd_try2.err != 0) {
            return (kd_err_void){ .err = __kd_try2.err };
        }
        int32_t kd_ty = __kd_try2.val;
        int32_t kd_f = kd_Parser_push_node(kd_self, kd_a, kd_ND_SFIELD, kd_f_off, kd_Parser_nend(kd_self, kd_ty));
        kd_Parser_set_abc(kd_self, kd_f, kd_ty, (0 - 1), (0 - 1));
        kd_Parser_set_x(kd_self, kd_f, kd_f_off, kd_f_len);
        kd_Chain_add((&(kd_fields)), (*(kd_self)).kd_nodes, kd_f);
        if ((!kd_Parser_eat(kd_self, kd_TK_COMMA))) {
            break;
        }
    }
    kd_struct_Chain kd_methods = kd_Chain_init();
    while ((!kd_Parser_at(kd_self, kd_TK_RBRACE))) {
        uintptr_t kd_m_start = kd_Parser_peek_off(kd_self);
        bool kd_m_pub = kd_Parser_eat(kd_self, kd_TK_KW_PUB);
        if ((!kd_Parser_at(kd_self, kd_TK_KW_FN))) {
            kd_Parser_note(kd_self, 200, kd_Parser_peek_off(kd_self));
            return (((kd_err_void){ .err = 1 }));
        }
        kd_err_int32_t __kd_try3 = kd_Parser_parse_func_decl(kd_self, kd_a, kd_m_pub, kd_m_start);
        if (__kd_try3.err != 0) {
            return (kd_err_void){ .err = __kd_try3.err };
        }
        int32_t kd_m = __kd_try3.val;
        kd_Chain_add((&(kd_methods)), (*(kd_self)).kd_nodes, kd_m);
    }
    ((*(kd_self)).kd_sb_fields) = ((kd_fields).kd_head);
    ((*(kd_self)).kd_sb_methods) = ((kd_methods).kd_head);
return ((kd_err_void){ .err = 0 });
}

kd_err_int32_t kd_Parser_parse_struct_decl(kd_struct_Parser* kd_self, kd_allocator kd_a, bool kd_is_pub, uintptr_t kd_name_off, uintptr_t kd_name_len, uintptr_t kd_start) {
    kd_Parser_bump(kd_self);
    kd_Parser_bump(kd_self);
    kd_err_void __kd_try0 = kd_Parser_expect(kd_self, kd_TK_LBRACE);
    if (__kd_try0.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try0.err };
    }
    (void)(((void)0));
    kd_err_void __kd_try1 = kd_Parser_parse_struct_body(kd_self, kd_a);
    if (__kd_try1.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try1.err };
    }
    (void)(((void)0));
    int32_t kd_fields = (*(kd_self)).kd_sb_fields;
    int32_t kd_methods = (*(kd_self)).kd_sb_methods;
    kd_err_void __kd_try2 = kd_Parser_expect(kd_self, kd_TK_RBRACE);
    if (__kd_try2.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try2.err };
    }
    (void)(((void)0));
    kd_err_void __kd_try3 = kd_Parser_expect(kd_self, kd_TK_SEMICOLON);
    if (__kd_try3.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try3.err };
    }
    (void)(((void)0));
    int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_ND_STRUCT, kd_start, ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
    kd_Parser_set_abc(kd_self, kd_n, kd_fields, kd_methods, (0 - 1));
    kd_Parser_set_x(kd_self, kd_n, kd_name_off, kd_name_len);
    if (kd_is_pub) {
        kd_Parser_add_flag(kd_self, kd_n, kd_F_PUB);
    }
    return (((kd_err_int32_t){ .err = 0, .val = kd_n }));
}

kd_err_int32_t kd_Parser_parse_enum_decl(kd_struct_Parser* kd_self, kd_allocator kd_a, bool kd_is_pub, uintptr_t kd_name_off, uintptr_t kd_name_len, uintptr_t kd_start) {
    kd_Parser_bump(kd_self);
    kd_Parser_bump(kd_self);
    kd_err_void __kd_try0 = kd_Parser_expect(kd_self, kd_TK_LBRACE);
    if (__kd_try0.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try0.err };
    }
    (void)(((void)0));
    kd_struct_Chain kd_ch = kd_Chain_init();
    while ((!kd_Parser_at(kd_self, kd_TK_RBRACE))) {
        kd_err_void __kd_try1 = kd_Parser_expect_ident(kd_self);
        if (__kd_try1.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try1.err };
        }
        (void)(((void)0));
        uintptr_t kd_v_off = (*(kd_self)).kd_last_off;
        uintptr_t kd_v_len = (*(kd_self)).kd_last_len;
        uintptr_t kd_v_end = (kd_v_off + kd_v_len);
        int32_t kd_v = (0 - 1);
        if (kd_Parser_eat(kd_self, kd_TK_EQ)) {
            if ((!kd_Parser_at(kd_self, kd_TK_INT))) {
                kd_Parser_note(kd_self, 200, kd_Parser_peek_off(kd_self));
                return (((kd_err_int32_t){ .err = 1 }));
            }
            int64_t kd_value = kd_lx_int_value(kd_Parser_peek_text(kd_self));
            kd_v_end = (kd_Parser_peek_off(kd_self) + kd_Parser_peek_len(kd_self));
            kd_Parser_bump(kd_self);
            kd_v = kd_Parser_push_node(kd_self, kd_a, kd_ND_VARIANT, kd_v_off, kd_v_end);
            kd_Parser_add_flag(kd_self, kd_v, kd_F_VAL);
            kd_Parser_set_val(kd_self, kd_v, kd_value);
        } else {
            kd_v = kd_Parser_push_node(kd_self, kd_a, kd_ND_VARIANT, kd_v_off, kd_v_end);
        }
        kd_Parser_set_x(kd_self, kd_v, kd_v_off, kd_v_len);
        kd_Chain_add((&(kd_ch)), (*(kd_self)).kd_nodes, kd_v);
        if ((!kd_Parser_eat(kd_self, kd_TK_COMMA))) {
            break;
        }
    }
    kd_err_void __kd_try2 = kd_Parser_expect(kd_self, kd_TK_RBRACE);
    if (__kd_try2.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try2.err };
    }
    (void)(((void)0));
    kd_err_void __kd_try3 = kd_Parser_expect(kd_self, kd_TK_SEMICOLON);
    if (__kd_try3.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try3.err };
    }
    (void)(((void)0));
    int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_ND_ENUM, kd_start, ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
    kd_Parser_set_abc(kd_self, kd_n, (kd_ch).kd_head, (0 - 1), (0 - 1));
    kd_Parser_set_x(kd_self, kd_n, kd_name_off, kd_name_len);
    if (kd_is_pub) {
        kd_Parser_add_flag(kd_self, kd_n, kd_F_PUB);
    }
    return (((kd_err_int32_t){ .err = 0, .val = kd_n }));
}

kd_err_int32_t kd_Parser_parse_union_decl(kd_struct_Parser* kd_self, kd_allocator kd_a, bool kd_is_pub, uintptr_t kd_name_off, uintptr_t kd_name_len, uintptr_t kd_start) {
    kd_Parser_bump(kd_self);
    kd_Parser_bump(kd_self);
    kd_err_void __kd_try0 = kd_Parser_expect(kd_self, kd_TK_LPAREN);
    if (__kd_try0.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try0.err };
    }
    (void)(((void)0));
    if ((!kd_Parser_eat(kd_self, kd_TK_KW_ENUM))) {
        kd_Parser_note(kd_self, 200, kd_Parser_peek_off(kd_self));
        return (((kd_err_int32_t){ .err = 1 }));
    }
    kd_err_void __kd_try1 = kd_Parser_expect(kd_self, kd_TK_RPAREN);
    if (__kd_try1.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try1.err };
    }
    (void)(((void)0));
    kd_err_void __kd_try2 = kd_Parser_expect(kd_self, kd_TK_LBRACE);
    if (__kd_try2.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try2.err };
    }
    (void)(((void)0));
    kd_struct_Chain kd_ch = kd_Chain_init();
    while ((!kd_Parser_at(kd_self, kd_TK_RBRACE))) {
        kd_err_void __kd_try3 = kd_Parser_expect_ident(kd_self);
        if (__kd_try3.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try3.err };
        }
        (void)(((void)0));
        uintptr_t kd_v_off = (*(kd_self)).kd_last_off;
        uintptr_t kd_v_len = (*(kd_self)).kd_last_len;
        kd_err_void __kd_try4 = kd_Parser_expect(kd_self, kd_TK_COLON);
        if (__kd_try4.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try4.err };
        }
        (void)(((void)0));
        kd_err_int32_t __kd_try5 = kd_Parser_parse_type(kd_self, kd_a);
        if (__kd_try5.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try5.err };
        }
        int32_t kd_payload = __kd_try5.val;
        int32_t kd_v = kd_Parser_push_node(kd_self, kd_a, kd_ND_UVAR, kd_v_off, kd_Parser_nend(kd_self, kd_payload));
        kd_Parser_set_abc(kd_self, kd_v, kd_payload, (0 - 1), (0 - 1));
        kd_Parser_set_x(kd_self, kd_v, kd_v_off, kd_v_len);
        kd_Chain_add((&(kd_ch)), (*(kd_self)).kd_nodes, kd_v);
        if ((!kd_Parser_eat(kd_self, kd_TK_COMMA))) {
            break;
        }
    }
    kd_err_void __kd_try6 = kd_Parser_expect(kd_self, kd_TK_RBRACE);
    if (__kd_try6.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try6.err };
    }
    (void)(((void)0));
    kd_err_void __kd_try7 = kd_Parser_expect(kd_self, kd_TK_SEMICOLON);
    if (__kd_try7.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try7.err };
    }
    (void)(((void)0));
    int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_ND_UNION, kd_start, ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
    kd_Parser_set_abc(kd_self, kd_n, (kd_ch).kd_head, (0 - 1), (0 - 1));
    kd_Parser_set_x(kd_self, kd_n, kd_name_off, kd_name_len);
    if (kd_is_pub) {
        kd_Parser_add_flag(kd_self, kd_n, kd_F_PUB);
    }
    return (((kd_err_int32_t){ .err = 0, .val = kd_n }));
}

kd_err_int32_t kd_Parser_parse_error_set_decl(kd_struct_Parser* kd_self, kd_allocator kd_a, bool kd_is_pub, uintptr_t kd_name_off, uintptr_t kd_name_len, uintptr_t kd_start) {
    kd_Parser_bump(kd_self);
    kd_Parser_bump(kd_self);
    kd_err_void __kd_try0 = kd_Parser_expect(kd_self, kd_TK_LBRACE);
    if (__kd_try0.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try0.err };
    }
    (void)(((void)0));
    kd_struct_Chain kd_ch = kd_Chain_init();
    while ((!kd_Parser_at(kd_self, kd_TK_RBRACE))) {
        kd_err_void __kd_try1 = kd_Parser_expect_ident(kd_self);
        if (__kd_try1.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try1.err };
        }
        (void)(((void)0));
        int32_t kd_m = kd_Parser_push_node(kd_self, kd_a, kd_ND_MEMBER, (*(kd_self)).kd_last_off, ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
        kd_Parser_set_x(kd_self, kd_m, (*(kd_self)).kd_last_off, (*(kd_self)).kd_last_len);
        kd_Chain_add((&(kd_ch)), (*(kd_self)).kd_nodes, kd_m);
        if ((!kd_Parser_eat(kd_self, kd_TK_COMMA))) {
            break;
        }
    }
    kd_err_void __kd_try2 = kd_Parser_expect(kd_self, kd_TK_RBRACE);
    if (__kd_try2.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try2.err };
    }
    (void)(((void)0));
    kd_err_void __kd_try3 = kd_Parser_expect(kd_self, kd_TK_SEMICOLON);
    if (__kd_try3.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try3.err };
    }
    (void)(((void)0));
    int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_ND_ERRSET, kd_start, ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
    kd_Parser_set_abc(kd_self, kd_n, (kd_ch).kd_head, (0 - 1), (0 - 1));
    kd_Parser_set_x(kd_self, kd_n, kd_name_off, kd_name_len);
    if (kd_is_pub) {
        kd_Parser_add_flag(kd_self, kd_n, kd_F_PUB);
    }
    return (((kd_err_int32_t){ .err = 0, .val = kd_n }));
}

kd_err_int32_t kd_Parser_parse_test(kd_struct_Parser* kd_self, kd_allocator kd_a, uintptr_t kd_start) {
    kd_Parser_bump(kd_self);
    kd_err_void __kd_try0 = kd_Parser_expect(kd_self, kd_TK_STR);
    if (__kd_try0.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try0.err };
    }
    (void)(((void)0));
    uintptr_t kd_s_off = (*(kd_self)).kd_last_off;
    uintptr_t kd_s_len = (*(kd_self)).kd_last_len;
    kd_err_int32_t __kd_try1 = kd_Parser_parse_block(kd_self, kd_a);
    if (__kd_try1.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try1.err };
    }
    int32_t kd_body = __kd_try1.val;
    int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_ND_TEST, kd_start, kd_Parser_nend(kd_self, kd_body));
    kd_Parser_set_abc(kd_self, kd_n, kd_body, (0 - 1), (0 - 1));
    kd_Parser_set_x(kd_self, kd_n, kd_s_off, kd_s_len);
    return (((kd_err_int32_t){ .err = 0, .val = kd_n }));
}

kd_err_int32_t kd_Parser_parse_block(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    kd_err_void __kd_try0 = kd_Parser_expect(kd_self, kd_TK_LBRACE);
    if (__kd_try0.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try0.err };
    }
    (void)(((void)0));
    uintptr_t kd_lb = (*(kd_self)).kd_last_off;
    kd_struct_Chain kd_ch = kd_Chain_init();
    while (((!kd_Parser_at_eof(kd_self)) && (!kd_Parser_at(kd_self, kd_TK_RBRACE)))) {
        kd_err_int32_t __kd_try1 = kd_Parser_parse_stmt(kd_self, kd_a);
        if (__kd_try1.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try1.err };
        }
        int32_t kd_s = __kd_try1.val;
        kd_Chain_add((&(kd_ch)), (*(kd_self)).kd_nodes, kd_s);
    }
    kd_err_void __kd_try2 = kd_Parser_expect(kd_self, kd_TK_RBRACE);
    if (__kd_try2.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try2.err };
    }
    (void)(((void)0));
    int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_ND_BLOCK, kd_lb, ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
    kd_Parser_set_abc(kd_self, kd_n, (kd_ch).kd_head, (0 - 1), (0 - 1));
    return (((kd_err_int32_t){ .err = 0, .val = kd_n }));
}

kd_err_int32_t kd_Parser_parse_stmt(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    uint8_t kd_k = kd_Parser_peek_kind(kd_self);
    if (((kd_k == kd_TK_KW_VAR) || (kd_k == kd_TK_KW_CONST))) {
        kd_err_int32_t __kd_try0 = kd_Parser_parse_let(kd_self, kd_a);
        if (__kd_try0.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try0.err };
        }
        return (((kd_err_int32_t){ .err = 0, .val = __kd_try0.val }));
    }
    if ((kd_k == kd_TK_KW_RETURN)) {
        kd_err_int32_t __kd_try1 = kd_Parser_parse_return(kd_self, kd_a);
        if (__kd_try1.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try1.err };
        }
        return (((kd_err_int32_t){ .err = 0, .val = __kd_try1.val }));
    }
    if ((kd_k == kd_TK_KW_IF)) {
        kd_err_int32_t __kd_try2 = kd_Parser_parse_if(kd_self, kd_a);
        if (__kd_try2.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try2.err };
        }
        return (((kd_err_int32_t){ .err = 0, .val = __kd_try2.val }));
    }
    if ((kd_k == kd_TK_KW_WHILE)) {
        kd_err_int32_t __kd_try3 = kd_Parser_parse_while(kd_self, kd_a, false, 0, 0);
        if (__kd_try3.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try3.err };
        }
        return (((kd_err_int32_t){ .err = 0, .val = __kd_try3.val }));
    }
    if ((kd_k == kd_TK_KW_FOR)) {
        kd_err_int32_t __kd_try4 = kd_Parser_parse_for(kd_self, kd_a, false, 0, 0);
        if (__kd_try4.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try4.err };
        }
        return (((kd_err_int32_t){ .err = 0, .val = __kd_try4.val }));
    }
    if ((kd_k == kd_TK_KW_BREAK)) {
        kd_err_int32_t __kd_try5 = kd_Parser_parse_break_continue(kd_self, kd_a, kd_ND_BREAK);
        if (__kd_try5.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try5.err };
        }
        return (((kd_err_int32_t){ .err = 0, .val = __kd_try5.val }));
    }
    if ((kd_k == kd_TK_KW_CONTINUE)) {
        kd_err_int32_t __kd_try6 = kd_Parser_parse_break_continue(kd_self, kd_a, kd_ND_CONTINUE);
        if (__kd_try6.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try6.err };
        }
        return (((kd_err_int32_t){ .err = 0, .val = __kd_try6.val }));
    }
    if ((kd_k == kd_TK_KW_DEFER)) {
        kd_err_int32_t __kd_try7 = kd_Parser_parse_defer(kd_self, kd_a, kd_ND_DEFER);
        if (__kd_try7.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try7.err };
        }
        return (((kd_err_int32_t){ .err = 0, .val = __kd_try7.val }));
    }
    if ((kd_k == kd_TK_KW_ERRDEFER)) {
        kd_err_int32_t __kd_try8 = kd_Parser_parse_defer(kd_self, kd_a, kd_ND_ERRDEFER);
        if (__kd_try8.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try8.err };
        }
        return (((kd_err_int32_t){ .err = 0, .val = __kd_try8.val }));
    }
    if ((kd_k == kd_TK_KW_SWITCH)) {
        kd_err_int32_t __kd_try9 = kd_Parser_parse_switch(kd_self, kd_a);
        if (__kd_try9.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try9.err };
        }
        return (((kd_err_int32_t){ .err = 0, .val = __kd_try9.val }));
    }
    if ((kd_k == kd_TK_LBRACE)) {
        kd_err_int32_t __kd_try10 = kd_Parser_parse_block(kd_self, kd_a);
        if (__kd_try10.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try10.err };
        }
        return (((kd_err_int32_t){ .err = 0, .val = __kd_try10.val }));
    }
    if ((kd_k == kd_TK_IDENT)) {
        if ((kd_Parser_peek2_kind(kd_self) == kd_TK_COLON)) {
            uint8_t kd_k3 = kd_Parser_peek3_kind(kd_self);
            if (((kd_k3 == kd_TK_KW_WHILE) || (kd_k3 == kd_TK_KW_FOR))) {
                kd_err_int32_t __kd_try11 = kd_Parser_parse_labeled_loop(kd_self, kd_a);
                if (__kd_try11.err != 0) {
                    return (kd_err_int32_t){ .err = __kd_try11.err };
                }
                return (((kd_err_int32_t){ .err = 0, .val = __kd_try11.val }));
            }
        }
        if ((kd_ps_assign_op(kd_Parser_peek2_kind(kd_self)) != (0 - 2))) {
            kd_err_int32_t __kd_try12 = kd_Parser_parse_assign(kd_self, kd_a);
            if (__kd_try12.err != 0) {
                return (kd_err_int32_t){ .err = __kd_try12.err };
            }
            return (((kd_err_int32_t){ .err = 0, .val = __kd_try12.val }));
        }
    }
    kd_err_int32_t __kd_try13 = kd_Parser_parse_expr_stmt(kd_self, kd_a);
    if (__kd_try13.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try13.err };
    }
    return (((kd_err_int32_t){ .err = 0, .val = __kd_try13.val }));
}

kd_err_int32_t kd_Parser_parse_let(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    uintptr_t kd_start = kd_Parser_peek_off(kd_self);
    bool kd_is_const = kd_Parser_at(kd_self, kd_TK_KW_CONST);
    kd_Parser_bump(kd_self);
    kd_err_void __kd_try0 = kd_Parser_expect_ident(kd_self);
    if (__kd_try0.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try0.err };
    }
    (void)(((void)0));
    uintptr_t kd_name_off = (*(kd_self)).kd_last_off;
    uintptr_t kd_name_len = (*(kd_self)).kd_last_len;
    int32_t kd_ty = (0 - 1);
    if (kd_Parser_eat(kd_self, kd_TK_COLON)) {
        kd_err_int32_t __kd_try1 = kd_Parser_parse_type(kd_self, kd_a);
        if (__kd_try1.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try1.err };
        }
        int32_t kd_t = __kd_try1.val;
        kd_ty = kd_t;
    }
    kd_err_void __kd_try2 = kd_Parser_expect(kd_self, kd_TK_EQ);
    if (__kd_try2.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try2.err };
    }
    (void)(((void)0));
    kd_err_int32_t __kd_try3 = kd_Parser_parse_expr(kd_self, kd_a);
    if (__kd_try3.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try3.err };
    }
    int32_t kd_v = __kd_try3.val;
    kd_err_void __kd_try4 = kd_Parser_expect(kd_self, kd_TK_SEMICOLON);
    if (__kd_try4.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try4.err };
    }
    (void)(((void)0));
    int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_ND_LET, kd_start, ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
    kd_Parser_set_abc(kd_self, kd_n, kd_ty, kd_v, (0 - 1));
    kd_Parser_set_x(kd_self, kd_n, kd_name_off, kd_name_len);
    if (kd_is_const) {
        kd_Parser_add_flag(kd_self, kd_n, kd_F_CONST);
    }
    return (((kd_err_int32_t){ .err = 0, .val = kd_n }));
}

kd_err_int32_t kd_Parser_parse_assign(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    kd_err_void __kd_try0 = kd_Parser_expect_ident(kd_self);
    if (__kd_try0.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try0.err };
    }
    (void)(((void)0));
    uintptr_t kd_name_off = (*(kd_self)).kd_last_off;
    uintptr_t kd_name_len = (*(kd_self)).kd_last_len;
    int64_t kd_op = kd_ps_assign_op(kd_Parser_peek_kind(kd_self));
    if ((kd_op == (0 - 2))) {
        kd_Parser_note(kd_self, 200, kd_Parser_peek_off(kd_self));
        return (((kd_err_int32_t){ .err = 1 }));
    }
    kd_Parser_bump(kd_self);
    kd_err_int32_t __kd_try1 = kd_Parser_parse_expr(kd_self, kd_a);
    if (__kd_try1.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try1.err };
    }
    int32_t kd_v = __kd_try1.val;
    kd_err_void __kd_try2 = kd_Parser_expect(kd_self, kd_TK_SEMICOLON);
    if (__kd_try2.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try2.err };
    }
    (void)(((void)0));
    int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_ND_ASSIGN, kd_name_off, ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
    kd_Parser_set_abc(kd_self, kd_n, kd_v, (0 - 1), (0 - 1));
    kd_Parser_set_x(kd_self, kd_n, kd_name_off, kd_name_len);
    kd_Parser_set_val(kd_self, kd_n, kd_op);
    return (((kd_err_int32_t){ .err = 0, .val = kd_n }));
}

kd_err_int32_t kd_Parser_parse_return(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    uintptr_t kd_start = kd_Parser_peek_off(kd_self);
    kd_Parser_bump(kd_self);
    if (kd_Parser_at(kd_self, kd_TK_SEMICOLON)) {
        uintptr_t kd_semi_end = (kd_Parser_peek_off(kd_self) + kd_Parser_peek_len(kd_self));
        kd_Parser_bump(kd_self);
        return (((kd_err_int32_t){ .err = 0, .val = kd_Parser_push_node(kd_self, kd_a, kd_ND_RETURN, kd_start, kd_semi_end) }));
    }
    kd_err_int32_t __kd_try0 = kd_Parser_parse_expr(kd_self, kd_a);
    if (__kd_try0.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try0.err };
    }
    int32_t kd_v = __kd_try0.val;
    kd_err_void __kd_try1 = kd_Parser_expect(kd_self, kd_TK_SEMICOLON);
    if (__kd_try1.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try1.err };
    }
    (void)(((void)0));
    int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_ND_RETURN, kd_start, ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
    kd_Parser_set_abc(kd_self, kd_n, kd_v, (0 - 1), (0 - 1));
    return (((kd_err_int32_t){ .err = 0, .val = kd_n }));
}

kd_err_int32_t kd_Parser_parse_if(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    uintptr_t kd_start = kd_Parser_peek_off(kd_self);
    kd_Parser_bump(kd_self);
    kd_err_void __kd_try0 = kd_Parser_expect(kd_self, kd_TK_LPAREN);
    if (__kd_try0.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try0.err };
    }
    (void)(((void)0));
    kd_err_int32_t __kd_try1 = kd_Parser_parse_expr(kd_self, kd_a);
    if (__kd_try1.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try1.err };
    }
    int32_t kd_cond = __kd_try1.val;
    kd_err_void __kd_try2 = kd_Parser_expect(kd_self, kd_TK_RPAREN);
    if (__kd_try2.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try2.err };
    }
    (void)(((void)0));
    bool kd_has_cap = false;
    uintptr_t kd_cap_off = 0;
    uintptr_t kd_cap_len = 0;
    if (kd_Parser_at(kd_self, kd_TK_PIPE)) {
        kd_Parser_bump(kd_self);
        kd_err_void __kd_try3 = kd_Parser_expect_ident(kd_self);
        if (__kd_try3.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try3.err };
        }
        (void)(((void)0));
        kd_cap_off = (*(kd_self)).kd_last_off;
        kd_cap_len = (*(kd_self)).kd_last_len;
        kd_err_void __kd_try4 = kd_Parser_expect(kd_self, kd_TK_PIPE);
        if (__kd_try4.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try4.err };
        }
        (void)(((void)0));
        kd_has_cap = true;
    }
    kd_err_int32_t __kd_try5 = kd_Parser_parse_block(kd_self, kd_a);
    if (__kd_try5.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try5.err };
    }
    int32_t kd_then = __kd_try5.val;
    uintptr_t kd_end = kd_Parser_nend(kd_self, kd_then);
    int32_t kd_els = (0 - 1);
    if (kd_Parser_eat(kd_self, kd_TK_KW_ELSE)) {
        if (kd_Parser_at(kd_self, kd_TK_KW_IF)) {
            kd_err_int32_t __kd_try6 = kd_Parser_parse_if(kd_self, kd_a);
            if (__kd_try6.err != 0) {
                return (kd_err_int32_t){ .err = __kd_try6.err };
            }
            int32_t kd_e1 = __kd_try6.val;
            kd_els = kd_e1;
        } else {
            kd_err_int32_t __kd_try7 = kd_Parser_parse_block(kd_self, kd_a);
            if (__kd_try7.err != 0) {
                return (kd_err_int32_t){ .err = __kd_try7.err };
            }
            int32_t kd_e2 = __kd_try7.val;
            kd_els = kd_e2;
        }
        kd_end = kd_Parser_nend(kd_self, kd_els);
    }
    int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_ND_IF, kd_start, kd_end);
    kd_Parser_set_abc(kd_self, kd_n, kd_cond, kd_then, kd_els);
    if (kd_has_cap) {
        kd_Parser_add_flag(kd_self, kd_n, kd_F_CAP);
        kd_Parser_set_x(kd_self, kd_n, kd_cap_off, kd_cap_len);
    }
    return (((kd_err_int32_t){ .err = 0, .val = kd_n }));
}

kd_err_int32_t kd_Parser_parse_while(kd_struct_Parser* kd_self, kd_allocator kd_a, bool kd_has_label, uintptr_t kd_l_off, uintptr_t kd_l_len) {
    uintptr_t kd_start = kd_Parser_peek_off(kd_self);
    if (kd_has_label) {
        kd_start = kd_l_off;
    }
    kd_Parser_bump(kd_self);
    kd_err_void __kd_try0 = kd_Parser_expect(kd_self, kd_TK_LPAREN);
    if (__kd_try0.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try0.err };
    }
    (void)(((void)0));
    kd_err_int32_t __kd_try1 = kd_Parser_parse_expr(kd_self, kd_a);
    if (__kd_try1.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try1.err };
    }
    int32_t kd_cond = __kd_try1.val;
    kd_err_void __kd_try2 = kd_Parser_expect(kd_self, kd_TK_RPAREN);
    if (__kd_try2.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try2.err };
    }
    (void)(((void)0));
    int32_t kd_cont = (0 - 1);
    if (kd_Parser_at(kd_self, kd_TK_COLON)) {
        kd_Parser_bump(kd_self);
        kd_err_void __kd_try3 = kd_Parser_expect(kd_self, kd_TK_LPAREN);
        if (__kd_try3.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try3.err };
        }
        (void)(((void)0));
        kd_err_int32_t __kd_try4 = kd_Parser_parse_loop_cont(kd_self, kd_a);
        if (__kd_try4.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try4.err };
        }
        int32_t kd_c = __kd_try4.val;
        kd_cont = kd_c;
        kd_err_void __kd_try5 = kd_Parser_expect(kd_self, kd_TK_RPAREN);
        if (__kd_try5.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try5.err };
        }
        (void)(((void)0));
    }
    kd_err_int32_t __kd_try6 = kd_Parser_parse_block(kd_self, kd_a);
    if (__kd_try6.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try6.err };
    }
    int32_t kd_body = __kd_try6.val;
    int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_ND_WHILE, kd_start, kd_Parser_nend(kd_self, kd_body));
    kd_Parser_set_abc(kd_self, kd_n, kd_cond, kd_cont, kd_body);
    if (kd_has_label) {
        kd_Parser_add_flag(kd_self, kd_n, kd_F_LABEL);
        kd_Parser_set_x(kd_self, kd_n, kd_l_off, kd_l_len);
    }
    return (((kd_err_int32_t){ .err = 0, .val = kd_n }));
}

kd_err_int32_t kd_Parser_parse_labeled_loop(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    kd_err_void __kd_try0 = kd_Parser_expect_ident(kd_self);
    if (__kd_try0.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try0.err };
    }
    (void)(((void)0));
    uintptr_t kd_l_off = (*(kd_self)).kd_last_off;
    uintptr_t kd_l_len = (*(kd_self)).kd_last_len;
    kd_err_void __kd_try1 = kd_Parser_expect(kd_self, kd_TK_COLON);
    if (__kd_try1.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try1.err };
    }
    (void)(((void)0));
    if (kd_Parser_at(kd_self, kd_TK_KW_WHILE)) {
        kd_err_int32_t __kd_try2 = kd_Parser_parse_while(kd_self, kd_a, true, kd_l_off, kd_l_len);
        if (__kd_try2.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try2.err };
        }
        return (((kd_err_int32_t){ .err = 0, .val = __kd_try2.val }));
    }
    if (kd_Parser_at(kd_self, kd_TK_KW_FOR)) {
        kd_err_int32_t __kd_try3 = kd_Parser_parse_for(kd_self, kd_a, true, kd_l_off, kd_l_len);
        if (__kd_try3.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try3.err };
        }
        return (((kd_err_int32_t){ .err = 0, .val = __kd_try3.val }));
    }
    kd_Parser_note(kd_self, 200, kd_Parser_peek_off(kd_self));
    return (((kd_err_int32_t){ .err = 1 }));
}

kd_err_int32_t kd_Parser_parse_loop_cont(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    if ((kd_Parser_at(kd_self, kd_TK_IDENT) && (kd_ps_assign_op(kd_Parser_peek2_kind(kd_self)) != (0 - 2)))) {
        kd_err_void __kd_try0 = kd_Parser_expect_ident(kd_self);
        if (__kd_try0.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try0.err };
        }
        (void)(((void)0));
        uintptr_t kd_name_off = (*(kd_self)).kd_last_off;
        uintptr_t kd_name_len = (*(kd_self)).kd_last_len;
        int64_t kd_op = kd_ps_assign_op(kd_Parser_peek_kind(kd_self));
        kd_Parser_bump(kd_self);
        kd_err_int32_t __kd_try1 = kd_Parser_parse_expr(kd_self, kd_a);
        if (__kd_try1.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try1.err };
        }
        int32_t kd_v = __kd_try1.val;
        int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_ND_ASSIGN, kd_name_off, kd_Parser_nend(kd_self, kd_v));
        kd_Parser_set_abc(kd_self, kd_n, kd_v, (0 - 1), (0 - 1));
        kd_Parser_set_x(kd_self, kd_n, kd_name_off, kd_name_len);
        kd_Parser_set_val(kd_self, kd_n, kd_op);
        return (((kd_err_int32_t){ .err = 0, .val = kd_n }));
    }
    kd_err_int32_t __kd_try2 = kd_Parser_parse_expr(kd_self, kd_a);
    if (__kd_try2.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try2.err };
    }
    return (((kd_err_int32_t){ .err = 0, .val = __kd_try2.val }));
}

kd_err_int32_t kd_Parser_parse_for(kd_struct_Parser* kd_self, kd_allocator kd_a, bool kd_has_label, uintptr_t kd_l_off, uintptr_t kd_l_len) {
    uintptr_t kd_start = kd_Parser_peek_off(kd_self);
    if (kd_has_label) {
        kd_start = kd_l_off;
    }
    kd_Parser_bump(kd_self);
    kd_err_void __kd_try0 = kd_Parser_expect(kd_self, kd_TK_LPAREN);
    if (__kd_try0.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try0.err };
    }
    (void)(((void)0));
    kd_err_int32_t __kd_try1 = kd_Parser_parse_expr(kd_self, kd_a);
    if (__kd_try1.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try1.err };
    }
    int32_t kd_iter = __kd_try1.val;
    bool kd_index_form = false;
    if (kd_Parser_eat(kd_self, kd_TK_COMMA)) {
        if ((!kd_Parser_at(kd_self, kd_TK_INT))) {
            kd_Parser_note(kd_self, 200, kd_Parser_peek_off(kd_self));
            return (((kd_err_int32_t){ .err = 1 }));
        }
        int64_t kd_lo = kd_lx_int_value(kd_Parser_peek_text(kd_self));
        if ((kd_lo != 0)) {
            kd_Parser_note(kd_self, 200, kd_Parser_peek_off(kd_self));
            return (((kd_err_int32_t){ .err = 1 }));
        }
        kd_Parser_bump(kd_self);
        kd_err_void __kd_try2 = kd_Parser_expect(kd_self, kd_TK_DOTDOT);
        if (__kd_try2.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try2.err };
        }
        (void)(((void)0));
        kd_index_form = true;
    }
    kd_err_void __kd_try3 = kd_Parser_expect(kd_self, kd_TK_RPAREN);
    if (__kd_try3.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try3.err };
    }
    (void)(((void)0));
    kd_err_void __kd_try4 = kd_Parser_expect(kd_self, kd_TK_PIPE);
    if (__kd_try4.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try4.err };
    }
    (void)(((void)0));
    uintptr_t kd_pipe_off = (*(kd_self)).kd_last_off;
    kd_err_void __kd_try5 = kd_Parser_expect_ident(kd_self);
    if (__kd_try5.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try5.err };
    }
    (void)(((void)0));
    uintptr_t kd_elem_off = (*(kd_self)).kd_last_off;
    uintptr_t kd_elem_len = (*(kd_self)).kd_last_len;
    bool kd_has_second = false;
    uintptr_t kd_idx_off = 0;
    uintptr_t kd_idx_len = 0;
    if (kd_Parser_eat(kd_self, kd_TK_COMMA)) {
        kd_err_void __kd_try6 = kd_Parser_expect_ident(kd_self);
        if (__kd_try6.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try6.err };
        }
        (void)(((void)0));
        kd_idx_off = (*(kd_self)).kd_last_off;
        kd_idx_len = (*(kd_self)).kd_last_len;
        kd_has_second = true;
    }
    kd_err_void __kd_try7 = kd_Parser_expect(kd_self, kd_TK_PIPE);
    if (__kd_try7.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try7.err };
    }
    (void)(((void)0));
    if ((kd_index_form && (!kd_has_second))) {
        kd_Parser_note(kd_self, 200, kd_pipe_off);
        return (((kd_err_int32_t){ .err = 1 }));
    }
    if (((!kd_index_form) && kd_has_second)) {
        kd_Parser_note(kd_self, 200, kd_pipe_off);
        return (((kd_err_int32_t){ .err = 1 }));
    }
    kd_err_int32_t __kd_try8 = kd_Parser_parse_block(kd_self, kd_a);
    if (__kd_try8.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try8.err };
    }
    int32_t kd_body = __kd_try8.val;
    int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_ND_FOR, kd_start, kd_Parser_nend(kd_self, kd_body));
    kd_Parser_set_abc(kd_self, kd_n, kd_iter, kd_body, (0 - 1));
    kd_Parser_set_x(kd_self, kd_n, kd_elem_off, kd_elem_len);
    if (kd_index_form) {
        kd_Parser_add_flag(kd_self, kd_n, kd_F_IDX);
        kd_Parser_set_y(kd_self, kd_n, kd_idx_off, kd_idx_len);
    }
    if (kd_has_label) {
        kd_Parser_add_flag(kd_self, kd_n, kd_F_LABEL);
        kd_Parser_set_z(kd_self, kd_n, kd_l_off, kd_l_len);
    }
    return (((kd_err_int32_t){ .err = 0, .val = kd_n }));
}

kd_err_int32_t kd_Parser_parse_break_continue(kd_struct_Parser* kd_self, kd_allocator kd_a, uint8_t kd_kind) {
    uintptr_t kd_start = kd_Parser_peek_off(kd_self);
    kd_Parser_bump(kd_self);
    bool kd_has_target = false;
    uintptr_t kd_t_off = 0;
    uintptr_t kd_t_len = 0;
    if (kd_Parser_eat(kd_self, kd_TK_COLON)) {
        kd_err_void __kd_try0 = kd_Parser_expect_ident(kd_self);
        if (__kd_try0.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try0.err };
        }
        (void)(((void)0));
        kd_t_off = (*(kd_self)).kd_last_off;
        kd_t_len = (*(kd_self)).kd_last_len;
        kd_has_target = true;
    }
    kd_err_void __kd_try1 = kd_Parser_expect(kd_self, kd_TK_SEMICOLON);
    if (__kd_try1.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try1.err };
    }
    (void)(((void)0));
    int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_kind, kd_start, ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
    if (kd_has_target) {
        kd_Parser_add_flag(kd_self, kd_n, kd_F_LABEL);
        kd_Parser_set_x(kd_self, kd_n, kd_t_off, kd_t_len);
    }
    return (((kd_err_int32_t){ .err = 0, .val = kd_n }));
}

kd_err_int32_t kd_Parser_parse_defer(kd_struct_Parser* kd_self, kd_allocator kd_a, uint8_t kd_kind) {
    uintptr_t kd_start = kd_Parser_peek_off(kd_self);
    kd_Parser_bump(kd_self);
    kd_err_int32_t __kd_try0 = kd_Parser_parse_stmt(kd_self, kd_a);
    if (__kd_try0.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try0.err };
    }
    int32_t kd_inner = __kd_try0.val;
    int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_kind, kd_start, kd_Parser_nend(kd_self, kd_inner));
    kd_Parser_set_abc(kd_self, kd_n, kd_inner, (0 - 1), (0 - 1));
    return (((kd_err_int32_t){ .err = 0, .val = kd_n }));
}

kd_err_int32_t kd_Parser_parse_switch_label(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    kd_err_int32_t __kd_try0 = kd_Parser_parse_expr(kd_self, kd_a);
    if (__kd_try0.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try0.err };
    }
    int32_t kd_e = __kd_try0.val;
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_e)))).kd_kind == kd_ND_INT) && kd_Parser_at(kd_self, kd_TK_DOTDOT))) {
        kd_Parser_bump(kd_self);
        if ((!kd_Parser_at(kd_self, kd_TK_INT))) {
            kd_Parser_note(kd_self, 200, kd_Parser_peek_off(kd_self));
            return (((kd_err_int32_t){ .err = 1 }));
        }
        int64_t kd_hi = kd_lx_int_value(kd_Parser_peek_text(kd_self));
        kd_Parser_bump(kd_self);
        int32_t kd_r = kd_Parser_push_node(kd_self, kd_a, kd_ND_RANGE, 0, 0);
        kd_Parser_set_val(kd_self, kd_r, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_e)))).kd_val);
        (kd_slice_struct_Node_at((*(kd_self)).kd_nodes, ((uintptr_t)(kd_r)))->kd_val2) = (kd_hi);
        return (((kd_err_int32_t){ .err = 0, .val = kd_r }));
    }
    return (((kd_err_int32_t){ .err = 0, .val = kd_e }));
}

kd_err_int32_t kd_Parser_parse_switch(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    uintptr_t kd_start = kd_Parser_peek_off(kd_self);
    kd_Parser_bump(kd_self);
    kd_err_void __kd_try0 = kd_Parser_expect(kd_self, kd_TK_LPAREN);
    if (__kd_try0.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try0.err };
    }
    (void)(((void)0));
    kd_err_int32_t __kd_try1 = kd_Parser_parse_expr(kd_self, kd_a);
    if (__kd_try1.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try1.err };
    }
    int32_t kd_scrutinee = __kd_try1.val;
    kd_err_void __kd_try2 = kd_Parser_expect(kd_self, kd_TK_RPAREN);
    if (__kd_try2.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try2.err };
    }
    (void)(((void)0));
    kd_err_void __kd_try3 = kd_Parser_expect(kd_self, kd_TK_LBRACE);
    if (__kd_try3.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try3.err };
    }
    (void)(((void)0));
    kd_struct_Chain kd_arms = kd_Chain_init();
    int32_t kd_default = (0 - 1);
    while (((!kd_Parser_at_eof(kd_self)) && (!kd_Parser_at(kd_self, kd_TK_RBRACE)))) {
        if (kd_Parser_at(kd_self, kd_TK_KW_ELSE)) {
            kd_Parser_bump(kd_self);
            kd_err_void __kd_try4 = kd_Parser_expect(kd_self, kd_TK_FATARROW);
            if (__kd_try4.err != 0) {
                return (kd_err_int32_t){ .err = __kd_try4.err };
            }
            (void)(((void)0));
            kd_err_int32_t __kd_try5 = kd_Parser_parse_block(kd_self, kd_a);
            if (__kd_try5.err != 0) {
                return (kd_err_int32_t){ .err = __kd_try5.err };
            }
            int32_t kd_dfl = __kd_try5.val;
            kd_default = kd_dfl;
        } else {
            uintptr_t kd_arm_start = kd_Parser_peek_off(kd_self);
            kd_struct_Chain kd_labels = kd_Chain_init();
            kd_struct_Chain kd_ranges = kd_Chain_init();
            kd_err_int32_t __kd_try6 = kd_Parser_parse_switch_label(kd_self, kd_a);
            if (__kd_try6.err != 0) {
                return (kd_err_int32_t){ .err = __kd_try6.err };
            }
            int32_t kd_first = __kd_try6.val;
            if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_first)))).kd_kind == kd_ND_RANGE)) {
                kd_Chain_add((&(kd_ranges)), (*(kd_self)).kd_nodes, kd_first);
            } else {
                kd_Chain_add((&(kd_labels)), (*(kd_self)).kd_nodes, kd_first);
            }
            while (kd_Parser_eat(kd_self, kd_TK_COMMA)) {
                if (kd_Parser_at(kd_self, kd_TK_FATARROW)) {
                    break;
                }
                kd_err_int32_t __kd_try7 = kd_Parser_parse_switch_label(kd_self, kd_a);
                if (__kd_try7.err != 0) {
                    return (kd_err_int32_t){ .err = __kd_try7.err };
                }
                int32_t kd_l = __kd_try7.val;
                if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_l)))).kd_kind == kd_ND_RANGE)) {
                    kd_Chain_add((&(kd_ranges)), (*(kd_self)).kd_nodes, kd_l);
                } else {
                    kd_Chain_add((&(kd_labels)), (*(kd_self)).kd_nodes, kd_l);
                }
            }
            kd_err_void __kd_try8 = kd_Parser_expect(kd_self, kd_TK_FATARROW);
            if (__kd_try8.err != 0) {
                return (kd_err_int32_t){ .err = __kd_try8.err };
            }
            (void)(((void)0));
            bool kd_has_cap = false;
            uintptr_t kd_cap_off = 0;
            uintptr_t kd_cap_len = 0;
            if (kd_Parser_at(kd_self, kd_TK_PIPE)) {
                kd_Parser_bump(kd_self);
                kd_err_void __kd_try9 = kd_Parser_expect_ident(kd_self);
                if (__kd_try9.err != 0) {
                    return (kd_err_int32_t){ .err = __kd_try9.err };
                }
                (void)(((void)0));
                kd_cap_off = (*(kd_self)).kd_last_off;
                kd_cap_len = (*(kd_self)).kd_last_len;
                kd_err_void __kd_try10 = kd_Parser_expect(kd_self, kd_TK_PIPE);
                if (__kd_try10.err != 0) {
                    return (kd_err_int32_t){ .err = __kd_try10.err };
                }
                (void)(((void)0));
                kd_has_cap = true;
            }
            kd_err_int32_t __kd_try11 = kd_Parser_parse_block(kd_self, kd_a);
            if (__kd_try11.err != 0) {
                return (kd_err_int32_t){ .err = __kd_try11.err };
            }
            int32_t kd_body = __kd_try11.val;
            int32_t kd_arm = kd_Parser_push_node(kd_self, kd_a, kd_ND_ARM, kd_arm_start, kd_Parser_nend(kd_self, kd_body));
            kd_Parser_set_abc(kd_self, kd_arm, (kd_labels).kd_head, (kd_ranges).kd_head, kd_body);
            if (kd_has_cap) {
                kd_Parser_add_flag(kd_self, kd_arm, kd_F_CAP);
                kd_Parser_set_x(kd_self, kd_arm, kd_cap_off, kd_cap_len);
            }
            kd_Chain_add((&(kd_arms)), (*(kd_self)).kd_nodes, kd_arm);
        }
        if (kd_Parser_at(kd_self, kd_TK_COMMA)) {
            kd_Parser_bump(kd_self);
        }
    }
    kd_err_void __kd_try12 = kd_Parser_expect(kd_self, kd_TK_RBRACE);
    if (__kd_try12.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try12.err };
    }
    (void)(((void)0));
    int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_ND_SWITCH, kd_start, ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
    kd_Parser_set_abc(kd_self, kd_n, kd_scrutinee, (kd_arms).kd_head, kd_default);
    return (((kd_err_int32_t){ .err = 0, .val = kd_n }));
}

kd_err_int32_t kd_Parser_parse_expr_stmt(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    kd_err_int32_t __kd_try0 = kd_Parser_parse_expr(kd_self, kd_a);
    if (__kd_try0.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try0.err };
    }
    int32_t kd_e = __kd_try0.val;
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_e)))).kd_kind;
    int64_t kd_op = (0 - 2);
    if ((((kd_k == kd_ND_FIELD) || (kd_k == kd_ND_INDEX)) || (kd_k == kd_ND_DEREF))) {
        kd_op = kd_ps_assign_op(kd_Parser_peek_kind(kd_self));
    }
    if ((kd_op != (0 - 2))) {
        kd_Parser_bump(kd_self);
        kd_err_int32_t __kd_try1 = kd_Parser_parse_expr(kd_self, kd_a);
        if (__kd_try1.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try1.err };
        }
        int32_t kd_v = __kd_try1.val;
        kd_err_void __kd_try2 = kd_Parser_expect(kd_self, kd_TK_SEMICOLON);
        if (__kd_try2.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try2.err };
        }
        (void)(((void)0));
        int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_ND_PASSIGN, kd_Parser_nstart(kd_self, kd_e), ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
        kd_Parser_set_abc(kd_self, kd_n, kd_e, kd_v, (0 - 1));
        kd_Parser_set_val(kd_self, kd_n, kd_op);
        return (((kd_err_int32_t){ .err = 0, .val = kd_n }));
    }
    kd_err_void __kd_try3 = kd_Parser_expect(kd_self, kd_TK_SEMICOLON);
    if (__kd_try3.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try3.err };
    }
    (void)(((void)0));
    return (((kd_err_int32_t){ .err = 0, .val = kd_e }));
}

kd_err_int32_t kd_Parser_parse_expr(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    kd_err_int32_t __kd_try0 = kd_Parser_parse_orelse(kd_self, kd_a);
    if (__kd_try0.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try0.err };
    }
    return (((kd_err_int32_t){ .err = 0, .val = __kd_try0.val }));
}

kd_err_int32_t kd_Parser_parse_orelse(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    kd_err_int32_t __kd_try0 = kd_Parser_parse_binary(kd_self, kd_a, 0);
    if (__kd_try0.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try0.err };
    }
    int32_t kd_lhs = __kd_try0.val;
    while (true) {
        if (kd_Parser_at(kd_self, kd_TK_KW_ORELSE)) {
            kd_Parser_bump(kd_self);
            kd_err_int32_t __kd_try1 = kd_Parser_parse_binary(kd_self, kd_a, 0);
            if (__kd_try1.err != 0) {
                return (kd_err_int32_t){ .err = __kd_try1.err };
            }
            int32_t kd_rhs = __kd_try1.val;
            int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_ND_ORELSE, kd_Parser_nstart(kd_self, kd_lhs), kd_Parser_nend(kd_self, kd_rhs));
            kd_Parser_set_abc(kd_self, kd_n, kd_lhs, kd_rhs, (0 - 1));
            kd_lhs = kd_n;
        } else if (kd_Parser_at(kd_self, kd_TK_KW_CATCH)) {
            kd_Parser_bump(kd_self);
            bool kd_has_cap = false;
            uintptr_t kd_cap_off = 0;
            uintptr_t kd_cap_len = 0;
            if (kd_Parser_at(kd_self, kd_TK_PIPE)) {
                kd_Parser_bump(kd_self);
                kd_err_void __kd_try2 = kd_Parser_expect_ident(kd_self);
                if (__kd_try2.err != 0) {
                    return (kd_err_int32_t){ .err = __kd_try2.err };
                }
                (void)(((void)0));
                kd_cap_off = (*(kd_self)).kd_last_off;
                kd_cap_len = (*(kd_self)).kd_last_len;
                kd_err_void __kd_try3 = kd_Parser_expect(kd_self, kd_TK_PIPE);
                if (__kd_try3.err != 0) {
                    return (kd_err_int32_t){ .err = __kd_try3.err };
                }
                (void)(((void)0));
                kd_has_cap = true;
            }
            kd_err_int32_t __kd_try4 = kd_Parser_parse_binary(kd_self, kd_a, 0);
            if (__kd_try4.err != 0) {
                return (kd_err_int32_t){ .err = __kd_try4.err };
            }
            int32_t kd_dflt = __kd_try4.val;
            int32_t kd_n2 = kd_Parser_push_node(kd_self, kd_a, kd_ND_CATCH, kd_Parser_nstart(kd_self, kd_lhs), kd_Parser_nend(kd_self, kd_dflt));
            kd_Parser_set_abc(kd_self, kd_n2, kd_lhs, kd_dflt, (0 - 1));
            if (kd_has_cap) {
                kd_Parser_add_flag(kd_self, kd_n2, kd_F_CAP);
                kd_Parser_set_x(kd_self, kd_n2, kd_cap_off, kd_cap_len);
            }
            kd_lhs = kd_n2;
        } else {
            break;
        }
    }
    return (((kd_err_int32_t){ .err = 0, .val = kd_lhs }));
}

int64_t kd_Parser_binop_at(kd_struct_Parser* kd_self, int64_t kd_level) {
    uint8_t kd_k = kd_Parser_peek_kind(kd_self);
    if ((kd_level == 0)) {
        if ((kd_k == kd_TK_KW_OR)) {
            return (kd_OPC_OR);
        }
        return ((0 - 1));
    }
    if ((kd_level == 1)) {
        if ((kd_k == kd_TK_KW_AND)) {
            return (kd_OPC_AND);
        }
        return ((0 - 1));
    }
    if ((kd_level == 2)) {
        if ((kd_k == kd_TK_PIPE)) {
            return (kd_OPC_BOR);
        }
        return ((0 - 1));
    }
    if ((kd_level == 3)) {
        if ((kd_k == kd_TK_CARET)) {
            return (kd_OPC_BXOR);
        }
        return ((0 - 1));
    }
    if ((kd_level == 4)) {
        if ((kd_k == kd_TK_AMP)) {
            return (kd_OPC_BAND);
        }
        return ((0 - 1));
    }
    if ((kd_level == 5)) {
        if ((kd_k == kd_TK_EQEQ)) {
            return (kd_OPC_EQ);
        }
        if ((kd_k == kd_TK_BANGEQ)) {
            return (kd_OPC_NE);
        }
        return ((0 - 1));
    }
    if ((kd_level == 6)) {
        if ((kd_k == kd_TK_LT)) {
            return (kd_OPC_LT);
        }
        if ((kd_k == kd_TK_LE)) {
            return (kd_OPC_LE);
        }
        if ((kd_k == kd_TK_GT)) {
            return (kd_OPC_GT);
        }
        if ((kd_k == kd_TK_GE)) {
            return (kd_OPC_GE);
        }
        return ((0 - 1));
    }
    if ((kd_level == 7)) {
        if ((kd_k == kd_TK_SHL)) {
            return (kd_OPC_SHL);
        }
        if ((kd_k == kd_TK_SHR)) {
            return (kd_OPC_SHR);
        }
        return ((0 - 1));
    }
    if ((kd_level == 8)) {
        if ((kd_k == kd_TK_PLUS)) {
            return (kd_OPC_ADD);
        }
        if ((kd_k == kd_TK_MINUS)) {
            return (kd_OPC_SUB);
        }
        return ((0 - 1));
    }
    if ((kd_level == 9)) {
        if ((kd_k == kd_TK_STAR)) {
            return (kd_OPC_MUL);
        }
        if ((kd_k == kd_TK_SLASH)) {
            return (kd_OPC_DIV);
        }
        if ((kd_k == kd_TK_PERCENT)) {
            return (kd_OPC_REM);
        }
        return ((0 - 1));
    }
    return ((0 - 1));
}

kd_err_int32_t kd_Parser_parse_binary(kd_struct_Parser* kd_self, kd_allocator kd_a, int64_t kd_level) {
    int32_t kd_lhs = (0 - 1);
    if (((kd_level + 1) == kd_PS_BIN_LEVELS)) {
        kd_err_int32_t __kd_try0 = kd_Parser_parse_unary(kd_self, kd_a);
        if (__kd_try0.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try0.err };
        }
        int32_t kd_l0 = __kd_try0.val;
        kd_lhs = kd_l0;
    } else {
        kd_err_int32_t __kd_try1 = kd_Parser_parse_binary(kd_self, kd_a, (kd_level + 1));
        if (__kd_try1.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try1.err };
        }
        int32_t kd_l1 = __kd_try1.val;
        kd_lhs = kd_l1;
    }
    while (true) {
        int64_t kd_op = kd_Parser_binop_at(kd_self, kd_level);
        if ((kd_op < 0)) {
            break;
        }
        kd_Parser_bump(kd_self);
        int32_t kd_rhs = (0 - 1);
        if (((kd_level + 1) == kd_PS_BIN_LEVELS)) {
            kd_err_int32_t __kd_try2 = kd_Parser_parse_unary(kd_self, kd_a);
            if (__kd_try2.err != 0) {
                return (kd_err_int32_t){ .err = __kd_try2.err };
            }
            int32_t kd_r0 = __kd_try2.val;
            kd_rhs = kd_r0;
        } else {
            kd_err_int32_t __kd_try3 = kd_Parser_parse_binary(kd_self, kd_a, (kd_level + 1));
            if (__kd_try3.err != 0) {
                return (kd_err_int32_t){ .err = __kd_try3.err };
            }
            int32_t kd_r1 = __kd_try3.val;
            kd_rhs = kd_r1;
        }
        int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_ND_BIN, kd_Parser_nstart(kd_self, kd_lhs), kd_Parser_nend(kd_self, kd_rhs));
        kd_Parser_set_abc(kd_self, kd_n, kd_lhs, kd_rhs, (0 - 1));
        kd_Parser_set_val(kd_self, kd_n, kd_op);
        kd_lhs = kd_n;
    }
    return (((kd_err_int32_t){ .err = 0, .val = kd_lhs }));
}

kd_err_int32_t kd_Parser_parse_unary(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    if (kd_Parser_at(kd_self, kd_TK_KW_TRY)) {
        uintptr_t kd_start = kd_Parser_peek_off(kd_self);
        kd_Parser_bump(kd_self);
        kd_err_int32_t __kd_try0 = kd_Parser_parse_unary(kd_self, kd_a);
        if (__kd_try0.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try0.err };
        }
        int32_t kd_inner = __kd_try0.val;
        int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_ND_TRY, kd_start, kd_Parser_nend(kd_self, kd_inner));
        kd_Parser_set_abc(kd_self, kd_n, kd_inner, (0 - 1), (0 - 1));
        return (((kd_err_int32_t){ .err = 0, .val = kd_n }));
    }
    if (kd_Parser_at(kd_self, kd_TK_AMP)) {
        uintptr_t kd_start2 = kd_Parser_peek_off(kd_self);
        kd_Parser_bump(kd_self);
        kd_err_int32_t __kd_try1 = kd_Parser_parse_unary(kd_self, kd_a);
        if (__kd_try1.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try1.err };
        }
        int32_t kd_inner2 = __kd_try1.val;
        int32_t kd_n2 = kd_Parser_push_node(kd_self, kd_a, kd_ND_ADDROF, kd_start2, kd_Parser_nend(kd_self, kd_inner2));
        kd_Parser_set_abc(kd_self, kd_n2, kd_inner2, (0 - 1), (0 - 1));
        return (((kd_err_int32_t){ .err = 0, .val = kd_n2 }));
    }
    uint8_t kd_k = kd_Parser_peek_kind(kd_self);
    int64_t kd_op = (0 - 1);
    if ((kd_k == kd_TK_MINUS)) {
        kd_op = kd_UOP_NEG;
    }
    if ((kd_k == kd_TK_BANG)) {
        kd_op = kd_UOP_NOT;
    }
    if ((kd_k == kd_TK_TILDE)) {
        kd_op = kd_UOP_BNOT;
    }
    if ((kd_op >= 0)) {
        uintptr_t kd_start3 = kd_Parser_peek_off(kd_self);
        kd_Parser_bump(kd_self);
        kd_err_int32_t __kd_try2 = kd_Parser_parse_unary(kd_self, kd_a);
        if (__kd_try2.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try2.err };
        }
        int32_t kd_inner3 = __kd_try2.val;
        int32_t kd_n3 = kd_Parser_push_node(kd_self, kd_a, kd_ND_UNARY, kd_start3, kd_Parser_nend(kd_self, kd_inner3));
        kd_Parser_set_abc(kd_self, kd_n3, kd_inner3, (0 - 1), (0 - 1));
        kd_Parser_set_val(kd_self, kd_n3, kd_op);
        return (((kd_err_int32_t){ .err = 0, .val = kd_n3 }));
    }
    kd_err_int32_t __kd_try3 = kd_Parser_parse_comptime(kd_self, kd_a);
    if (__kd_try3.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try3.err };
    }
    return (((kd_err_int32_t){ .err = 0, .val = __kd_try3.val }));
}

kd_err_int32_t kd_Parser_parse_comptime(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    if (kd_Parser_at(kd_self, kd_TK_KW_COMPTIME)) {
        uintptr_t kd_start = kd_Parser_peek_off(kd_self);
        kd_Parser_bump(kd_self);
        kd_err_int32_t __kd_try0 = kd_Parser_parse_postfix(kd_self, kd_a);
        if (__kd_try0.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try0.err };
        }
        int32_t kd_inner = __kd_try0.val;
        int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_ND_COMPTIME, kd_start, kd_Parser_nend(kd_self, kd_inner));
        kd_Parser_set_abc(kd_self, kd_n, kd_inner, (0 - 1), (0 - 1));
        return (((kd_err_int32_t){ .err = 0, .val = kd_n }));
    }
    kd_err_int32_t __kd_try1 = kd_Parser_parse_postfix(kd_self, kd_a);
    if (__kd_try1.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try1.err };
    }
    return (((kd_err_int32_t){ .err = 0, .val = __kd_try1.val }));
}

kd_err_int32_t kd_Parser_parse_postfix(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    kd_err_int32_t __kd_try0 = kd_Parser_parse_primary(kd_self, kd_a);
    if (__kd_try0.err != 0) {
        return (kd_err_int32_t){ .err = __kd_try0.err };
    }
    int32_t kd_e = __kd_try0.val;
    while (true) {
        if (kd_Parser_at(kd_self, kd_TK_DOT)) {
            kd_Parser_bump(kd_self);
            if (kd_Parser_at(kd_self, kd_TK_STAR)) {
                uintptr_t kd_star_end = (kd_Parser_peek_off(kd_self) + kd_Parser_peek_len(kd_self));
                kd_Parser_bump(kd_self);
                int32_t kd_d = kd_Parser_push_node(kd_self, kd_a, kd_ND_DEREF, kd_Parser_nstart(kd_self, kd_e), kd_star_end);
                kd_Parser_set_abc(kd_self, kd_d, kd_e, (0 - 1), (0 - 1));
                kd_e = kd_d;
            } else if (kd_Parser_at(kd_self, kd_TK_QUESTION)) {
                uintptr_t kd_q_end = (kd_Parser_peek_off(kd_self) + kd_Parser_peek_len(kd_self));
                kd_Parser_bump(kd_self);
                int32_t kd_uq = kd_Parser_push_node(kd_self, kd_a, kd_ND_UNWRAP, kd_Parser_nstart(kd_self, kd_e), kd_q_end);
                kd_Parser_set_abc(kd_self, kd_uq, kd_e, (0 - 1), (0 - 1));
                kd_e = kd_uq;
            } else {
                kd_err_void __kd_try1 = kd_Parser_expect_ident(kd_self);
                if (__kd_try1.err != 0) {
                    return (kd_err_int32_t){ .err = __kd_try1.err };
                }
                (void)(((void)0));
                uintptr_t kd_name_off = (*(kd_self)).kd_last_off;
                uintptr_t kd_name_len = (*(kd_self)).kd_last_len;
                if (kd_Parser_at(kd_self, kd_TK_LPAREN)) {
                    kd_Parser_bump(kd_self);
                    kd_err_int32_t __kd_try2 = kd_Parser_parse_args(kd_self, kd_a);
                    if (__kd_try2.err != 0) {
                        return (kd_err_int32_t){ .err = __kd_try2.err };
                    }
                    int32_t kd_args = __kd_try2.val;
                    kd_err_void __kd_try3 = kd_Parser_expect(kd_self, kd_TK_RPAREN);
                    if (__kd_try3.err != 0) {
                        return (kd_err_int32_t){ .err = __kd_try3.err };
                    }
                    (void)(((void)0));
                    int32_t kd_mc = kd_Parser_push_node(kd_self, kd_a, kd_ND_MCALL, kd_Parser_nstart(kd_self, kd_e), ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
                    kd_Parser_set_abc(kd_self, kd_mc, kd_e, kd_args, (0 - 1));
                    kd_Parser_set_x(kd_self, kd_mc, kd_name_off, kd_name_len);
                    kd_e = kd_mc;
                } else {
                    int32_t kd_fl = kd_Parser_push_node(kd_self, kd_a, kd_ND_FIELD, kd_Parser_nstart(kd_self, kd_e), (kd_name_off + kd_name_len));
                    kd_Parser_set_abc(kd_self, kd_fl, kd_e, (0 - 1), (0 - 1));
                    kd_Parser_set_x(kd_self, kd_fl, kd_name_off, kd_name_len);
                    kd_e = kd_fl;
                }
            }
        } else if (kd_Parser_at(kd_self, kd_TK_LBRACKET)) {
            kd_Parser_bump(kd_self);
            kd_err_int32_t __kd_try4 = kd_Parser_parse_expr(kd_self, kd_a);
            if (__kd_try4.err != 0) {
                return (kd_err_int32_t){ .err = __kd_try4.err };
            }
            int32_t kd_lo = __kd_try4.val;
            if (kd_Parser_at(kd_self, kd_TK_DOTDOT)) {
                kd_Parser_bump(kd_self);
                kd_err_int32_t __kd_try5 = kd_Parser_parse_expr(kd_self, kd_a);
                if (__kd_try5.err != 0) {
                    return (kd_err_int32_t){ .err = __kd_try5.err };
                }
                int32_t kd_hi = __kd_try5.val;
                kd_err_void __kd_try6 = kd_Parser_expect(kd_self, kd_TK_RBRACKET);
                if (__kd_try6.err != 0) {
                    return (kd_err_int32_t){ .err = __kd_try6.err };
                }
                (void)(((void)0));
                int32_t kd_sl = kd_Parser_push_node(kd_self, kd_a, kd_ND_SLICEX, kd_Parser_nstart(kd_self, kd_e), ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
                kd_Parser_set_abc(kd_self, kd_sl, kd_e, kd_lo, kd_hi);
                kd_e = kd_sl;
            } else {
                kd_err_void __kd_try7 = kd_Parser_expect(kd_self, kd_TK_RBRACKET);
                if (__kd_try7.err != 0) {
                    return (kd_err_int32_t){ .err = __kd_try7.err };
                }
                (void)(((void)0));
                int32_t kd_ix = kd_Parser_push_node(kd_self, kd_a, kd_ND_INDEX, kd_Parser_nstart(kd_self, kd_e), ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
                kd_Parser_set_abc(kd_self, kd_ix, kd_e, kd_lo, (0 - 1));
                kd_e = kd_ix;
            }
        } else {
            break;
        }
    }
    return (((kd_err_int32_t){ .err = 0, .val = kd_e }));
}

kd_err_int32_t kd_Parser_parse_primary(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    uint8_t kd_k = kd_Parser_peek_kind(kd_self);
    uintptr_t kd_t_off = kd_Parser_peek_off(kd_self);
    uintptr_t kd_t_len = kd_Parser_peek_len(kd_self);
    uintptr_t kd_t_end = (kd_t_off + kd_t_len);
    if ((kd_k == kd_TK_INT)) {
        int64_t kd_v = kd_lx_int_value(kd_Parser_peek_text(kd_self));
        kd_Parser_bump(kd_self);
        int32_t kd_n = kd_Parser_push_node(kd_self, kd_a, kd_ND_INT, kd_t_off, kd_t_end);
        kd_Parser_set_val(kd_self, kd_n, kd_v);
        return (((kd_err_int32_t){ .err = 0, .val = kd_n }));
    }
    if ((kd_k == kd_TK_FLOAT)) {
        kd_Parser_bump(kd_self);
        return (((kd_err_int32_t){ .err = 0, .val = kd_Parser_push_node(kd_self, kd_a, kd_ND_FLOAT, kd_t_off, kd_t_end) }));
    }
    if ((kd_k == kd_TK_STR)) {
        kd_Parser_bump(kd_self);
        return (((kd_err_int32_t){ .err = 0, .val = kd_Parser_push_node(kd_self, kd_a, kd_ND_STR, kd_t_off, kd_t_end) }));
    }
    if (((kd_k == kd_TK_KW_TRUE) || (kd_k == kd_TK_KW_FALSE))) {
        kd_Parser_bump(kd_self);
        int32_t kd_b = kd_Parser_push_node(kd_self, kd_a, kd_ND_BOOL, kd_t_off, kd_t_end);
        if ((kd_k == kd_TK_KW_TRUE)) {
            kd_Parser_set_val(kd_self, kd_b, 1);
        }
        return (((kd_err_int32_t){ .err = 0, .val = kd_b }));
    }
    if ((kd_k == kd_TK_KW_NULL)) {
        kd_Parser_bump(kd_self);
        return (((kd_err_int32_t){ .err = 0, .val = kd_Parser_push_node(kd_self, kd_a, kd_ND_NULL, kd_t_off, kd_t_end) }));
    }
    if ((kd_k == kd_TK_KW_ERROR)) {
        kd_Parser_bump(kd_self);
        kd_err_void __kd_try0 = kd_Parser_expect(kd_self, kd_TK_DOT);
        if (__kd_try0.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try0.err };
        }
        (void)(((void)0));
        kd_err_void __kd_try1 = kd_Parser_expect_ident(kd_self);
        if (__kd_try1.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try1.err };
        }
        (void)(((void)0));
        int32_t kd_n2 = kd_Parser_push_node(kd_self, kd_a, kd_ND_ERRLIT, kd_t_off, ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
        kd_Parser_set_x(kd_self, kd_n2, (*(kd_self)).kd_last_off, (*(kd_self)).kd_last_len);
        return (((kd_err_int32_t){ .err = 0, .val = kd_n2 }));
    }
    if ((kd_k == kd_TK_KW_STRUCT)) {
        kd_Parser_bump(kd_self);
        kd_err_void __kd_try2 = kd_Parser_expect(kd_self, kd_TK_LBRACE);
        if (__kd_try2.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try2.err };
        }
        (void)(((void)0));
        kd_err_void __kd_try3 = kd_Parser_parse_struct_body(kd_self, kd_a);
        if (__kd_try3.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try3.err };
        }
        (void)(((void)0));
        int32_t kd_fields = (*(kd_self)).kd_sb_fields;
        int32_t kd_methods = (*(kd_self)).kd_sb_methods;
        kd_err_void __kd_try4 = kd_Parser_expect(kd_self, kd_TK_RBRACE);
        if (__kd_try4.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try4.err };
        }
        (void)(((void)0));
        int32_t kd_st = kd_Parser_push_node(kd_self, kd_a, kd_ND_STRUCTTYPE, kd_t_off, ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
        kd_Parser_set_abc(kd_self, kd_st, kd_fields, kd_methods, (0 - 1));
        return (((kd_err_int32_t){ .err = 0, .val = kd_st }));
    }
    if ((kd_k == kd_TK_KW_UNREACHABLE)) {
        kd_Parser_bump(kd_self);
        return (((kd_err_int32_t){ .err = 0, .val = kd_Parser_push_node(kd_self, kd_a, kd_ND_UNREACHABLE, kd_t_off, kd_t_end) }));
    }
    if ((kd_k == kd_TK_DOT)) {
        kd_Parser_bump(kd_self);
        kd_err_void __kd_try5 = kd_Parser_expect_ident(kd_self);
        if (__kd_try5.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try5.err };
        }
        (void)(((void)0));
        int32_t kd_el = kd_Parser_push_node(kd_self, kd_a, kd_ND_ENUMLIT, kd_t_off, ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
        kd_Parser_set_x(kd_self, kd_el, (*(kd_self)).kd_last_off, (*(kd_self)).kd_last_len);
        return (((kd_err_int32_t){ .err = 0, .val = kd_el }));
    }
    if ((kd_k == kd_TK_IDENT)) {
        kd_Parser_bump(kd_self);
        if (kd_Parser_at(kd_self, kd_TK_LPAREN)) {
            kd_Parser_bump(kd_self);
            kd_err_int32_t __kd_try6 = kd_Parser_parse_args(kd_self, kd_a);
            if (__kd_try6.err != 0) {
                return (kd_err_int32_t){ .err = __kd_try6.err };
            }
            int32_t kd_args = __kd_try6.val;
            kd_err_void __kd_try7 = kd_Parser_expect(kd_self, kd_TK_RPAREN);
            if (__kd_try7.err != 0) {
                return (kd_err_int32_t){ .err = __kd_try7.err };
            }
            (void)(((void)0));
            int32_t kd_c = kd_Parser_push_node(kd_self, kd_a, kd_ND_CALL, kd_t_off, ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
            kd_Parser_set_abc(kd_self, kd_c, kd_args, (0 - 1), (0 - 1));
            kd_Parser_set_x(kd_self, kd_c, kd_t_off, kd_t_len);
            return (((kd_err_int32_t){ .err = 0, .val = kd_c }));
        }
        if (kd_Parser_at(kd_self, kd_TK_LBRACE)) {
            kd_Parser_bump(kd_self);
            kd_err_int32_t __kd_try8 = kd_Parser_parse_field_inits(kd_self, kd_a);
            if (__kd_try8.err != 0) {
                return (kd_err_int32_t){ .err = __kd_try8.err };
            }
            int32_t kd_inits = __kd_try8.val;
            kd_err_void __kd_try9 = kd_Parser_expect(kd_self, kd_TK_RBRACE);
            if (__kd_try9.err != 0) {
                return (kd_err_int32_t){ .err = __kd_try9.err };
            }
            (void)(((void)0));
            int32_t kd_sl = kd_Parser_push_node(kd_self, kd_a, kd_ND_SLIT, kd_t_off, ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
            kd_Parser_set_abc(kd_self, kd_sl, kd_inits, (0 - 1), (0 - 1));
            kd_Parser_set_x(kd_self, kd_sl, kd_t_off, kd_t_len);
            return (((kd_err_int32_t){ .err = 0, .val = kd_sl }));
        }
        int32_t kd_id = kd_Parser_push_node(kd_self, kd_a, kd_ND_IDENT, kd_t_off, kd_t_end);
        kd_Parser_set_x(kd_self, kd_id, kd_t_off, kd_t_len);
        return (((kd_err_int32_t){ .err = 0, .val = kd_id }));
    }
    if ((kd_k == kd_TK_LPAREN)) {
        kd_Parser_bump(kd_self);
        kd_err_int32_t __kd_try10 = kd_Parser_parse_expr(kd_self, kd_a);
        if (__kd_try10.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try10.err };
        }
        int32_t kd_inner = __kd_try10.val;
        kd_err_void __kd_try11 = kd_Parser_expect(kd_self, kd_TK_RPAREN);
        if (__kd_try11.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try11.err };
        }
        (void)(((void)0));
        return (((kd_err_int32_t){ .err = 0, .val = kd_inner }));
    }
    if ((kd_k == kd_TK_LBRACKET)) {
        kd_err_int32_t __kd_try12 = kd_Parser_parse_type(kd_self, kd_a);
        if (__kd_try12.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try12.err };
        }
        int32_t kd_elem = __kd_try12.val;
        kd_err_void __kd_try13 = kd_Parser_expect(kd_self, kd_TK_LBRACE);
        if (__kd_try13.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try13.err };
        }
        (void)(((void)0));
        kd_err_int32_t __kd_try14 = kd_Parser_parse_array_elems(kd_self, kd_a);
        if (__kd_try14.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try14.err };
        }
        int32_t kd_elems = __kd_try14.val;
        kd_err_void __kd_try15 = kd_Parser_expect(kd_self, kd_TK_RBRACE);
        if (__kd_try15.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try15.err };
        }
        (void)(((void)0));
        int32_t kd_al = kd_Parser_push_node(kd_self, kd_a, kd_ND_ALIT, kd_t_off, ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
        kd_Parser_set_abc(kd_self, kd_al, kd_elem, kd_elems, (0 - 1));
        return (((kd_err_int32_t){ .err = 0, .val = kd_al }));
    }
    if ((kd_k == kd_TK_AT)) {
        kd_Parser_bump(kd_self);
        kd_err_void __kd_try16 = kd_Parser_expect_ident(kd_self);
        if (__kd_try16.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try16.err };
        }
        (void)(((void)0));
        uintptr_t kd_b_off = (*(kd_self)).kd_last_off;
        uintptr_t kd_b_len = (*(kd_self)).kd_last_len;
        kd_err_void __kd_try17 = kd_Parser_expect(kd_self, kd_TK_LPAREN);
        if (__kd_try17.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try17.err };
        }
        (void)(((void)0));
        kd_err_int32_t __kd_try18 = kd_Parser_parse_args(kd_self, kd_a);
        if (__kd_try18.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try18.err };
        }
        int32_t kd_args2 = __kd_try18.val;
        kd_err_void __kd_try19 = kd_Parser_expect(kd_self, kd_TK_RPAREN);
        if (__kd_try19.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try19.err };
        }
        (void)(((void)0));
        int32_t kd_bn = kd_Parser_push_node(kd_self, kd_a, kd_ND_BUILTIN, kd_t_off, ((*(kd_self)).kd_last_off + (*(kd_self)).kd_last_len));
        kd_Parser_set_abc(kd_self, kd_bn, kd_args2, (0 - 1), (0 - 1));
        kd_Parser_set_x(kd_self, kd_bn, kd_b_off, kd_b_len);
        return (((kd_err_int32_t){ .err = 0, .val = kd_bn }));
    }
    kd_Parser_note(kd_self, 200, kd_Parser_peek_off(kd_self));
    return (((kd_err_int32_t){ .err = 1 }));
}

kd_err_int32_t kd_Parser_parse_array_elems(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    kd_struct_Chain kd_ch = kd_Chain_init();
    if (kd_Parser_at(kd_self, kd_TK_RBRACE)) {
        return (((kd_err_int32_t){ .err = 0, .val = (kd_ch).kd_head }));
    }
    while (true) {
        kd_err_int32_t __kd_try0 = kd_Parser_parse_expr(kd_self, kd_a);
        if (__kd_try0.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try0.err };
        }
        int32_t kd_e = __kd_try0.val;
        kd_Chain_add((&(kd_ch)), (*(kd_self)).kd_nodes, kd_e);
        if (kd_Parser_eat(kd_self, kd_TK_COMMA)) {
            if (kd_Parser_at(kd_self, kd_TK_RBRACE)) {
                break;
            }
        } else {
            break;
        }
    }
    return (((kd_err_int32_t){ .err = 0, .val = (kd_ch).kd_head }));
}

kd_err_int32_t kd_Parser_parse_args(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    kd_struct_Chain kd_ch = kd_Chain_init();
    if (kd_Parser_at(kd_self, kd_TK_RPAREN)) {
        return (((kd_err_int32_t){ .err = 0, .val = (kd_ch).kd_head }));
    }
    while (true) {
        kd_err_int32_t __kd_try0 = kd_Parser_parse_expr(kd_self, kd_a);
        if (__kd_try0.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try0.err };
        }
        int32_t kd_e = __kd_try0.val;
        kd_Chain_add((&(kd_ch)), (*(kd_self)).kd_nodes, kd_e);
        if (kd_Parser_eat(kd_self, kd_TK_COMMA)) {
            if (kd_Parser_at(kd_self, kd_TK_RPAREN)) {
                break;
            }
        } else {
            break;
        }
    }
    return (((kd_err_int32_t){ .err = 0, .val = (kd_ch).kd_head }));
}

kd_err_int32_t kd_Parser_parse_field_inits(kd_struct_Parser* kd_self, kd_allocator kd_a) {
    kd_struct_Chain kd_ch = kd_Chain_init();
    if (kd_Parser_at(kd_self, kd_TK_RBRACE)) {
        return (((kd_err_int32_t){ .err = 0, .val = (kd_ch).kd_head }));
    }
    while (true) {
        kd_err_void __kd_try0 = kd_Parser_expect(kd_self, kd_TK_DOT);
        if (__kd_try0.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try0.err };
        }
        (void)(((void)0));
        uintptr_t kd_dot_off = (*(kd_self)).kd_last_off;
        kd_err_void __kd_try1 = kd_Parser_expect_ident(kd_self);
        if (__kd_try1.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try1.err };
        }
        (void)(((void)0));
        uintptr_t kd_name_off = (*(kd_self)).kd_last_off;
        uintptr_t kd_name_len = (*(kd_self)).kd_last_len;
        kd_err_void __kd_try2 = kd_Parser_expect(kd_self, kd_TK_EQ);
        if (__kd_try2.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try2.err };
        }
        (void)(((void)0));
        kd_err_int32_t __kd_try3 = kd_Parser_parse_expr(kd_self, kd_a);
        if (__kd_try3.err != 0) {
            return (kd_err_int32_t){ .err = __kd_try3.err };
        }
        int32_t kd_v = __kd_try3.val;
        int32_t kd_f = kd_Parser_push_node(kd_self, kd_a, kd_ND_FINIT, kd_dot_off, kd_Parser_nend(kd_self, kd_v));
        kd_Parser_set_abc(kd_self, kd_f, kd_v, (0 - 1), (0 - 1));
        kd_Parser_set_x(kd_self, kd_f, kd_name_off, kd_name_len);
        kd_Chain_add((&(kd_ch)), (*(kd_self)).kd_nodes, kd_f);
        if (kd_Parser_eat(kd_self, kd_TK_COMMA)) {
            if (kd_Parser_at(kd_self, kd_TK_RBRACE)) {
                break;
            }
        } else {
            break;
        }
    }
    return (((kd_err_int32_t){ .err = 0, .val = (kd_ch).kd_head }));
}

kd_struct_Mr kd_Mr_init(kd_allocator kd_a) {
    return (((kd_struct_Mr){ .kd_src = kd_slice_uint8_t_alloc((uintptr_t)(4096)), .kd_src_len = 0, .kd_nodes = kd_slice_struct_Node_alloc((uintptr_t)(256)), .kd_nd_len = 0, .kd_flat = kd_slice_int32_t_alloc((uintptr_t)(32)), .kd_fl_len = 0, .kd_pbuf = kd_slice_uint8_t_alloc((uintptr_t)(256)), .kd_pb_len = 0, .kd_files = kd_slice_struct_MrFile_alloc((uintptr_t)(8)), .kd_f_len = 0, .kd_kind = kd_MR_OK, .kd_code = 0, .kd_pos = 0, .kd_std_off = 0, .kd_std_len = 0, .kd_first_import = (0 - 1) }));
}

void kd_Mr_fail(kd_struct_Mr* kd_self, int64_t kd_code, uintptr_t kd_pos) {
    if (((*(kd_self)).kd_kind != kd_MR_OK)) {
        return;
    }
    ((*(kd_self)).kd_kind) = (kd_MR_ERROR);
    ((*(kd_self)).kd_code) = (kd_code);
    ((*(kd_self)).kd_pos) = (kd_pos);
}

void kd_Mr_skip_std(kd_struct_Mr* kd_self, uintptr_t kd_pos) {
    if (((*(kd_self)).kd_kind != kd_MR_OK)) {
        return;
    }
    ((*(kd_self)).kd_kind) = (kd_MR_SKIP_STD);
    ((*(kd_self)).kd_pos) = (kd_pos);
}

void kd_Mr_put_src(kd_struct_Mr* kd_self, kd_allocator kd_a, kd_slice_uint8_t kd_s) {
    uintptr_t kd_i = 0;
    while ((kd_i < (kd_s).len)) {
        if (((*(kd_self)).kd_src_len == ((*(kd_self)).kd_src).len)) {
            kd_slice_uint8_t kd_grown = kd_slice_uint8_t_alloc((uintptr_t)((((*(kd_self)).kd_src).len * 2)));
            uintptr_t kd_j = 0;
            while ((kd_j < (*(kd_self)).kd_src_len)) {
                { int64_t __kd_idx0 = (kd_j); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_grown).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_grown).ptr[__kd_idx0] = (kd_slice_uint8_t_get((*(kd_self)).kd_src, kd_j)); }
                kd_j = kd_j + (1);
            }
            free(((*(kd_self)).kd_src).ptr);
            ((*(kd_self)).kd_src) = (kd_grown);
        }
        { int64_t __kd_idx1 = ((*(kd_self)).kd_src_len); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= ((*(kd_self)).kd_src).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_src).ptr[__kd_idx1] = (kd_slice_uint8_t_get(kd_s, kd_i)); }
        {
            uintptr_t *__kd_pl2 = (&((*(kd_self)).kd_src_len));
            *__kd_pl2 = *__kd_pl2 + (1);
        }
        kd_i = kd_i + (1);
    }
}

void kd_Mr_put_node(kd_struct_Mr* kd_self, kd_allocator kd_a, kd_struct_Node kd_n) {
    if (((*(kd_self)).kd_nd_len == ((*(kd_self)).kd_nodes).len)) {
        kd_slice_struct_Node kd_grown = kd_slice_struct_Node_alloc((uintptr_t)((((*(kd_self)).kd_nodes).len * 2)));
        uintptr_t kd_j = 0;
        while ((kd_j < (*(kd_self)).kd_nd_len)) {
            { int64_t __kd_idx0 = (kd_j); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_grown).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_grown).ptr[__kd_idx0] = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_j)); }
            kd_j = kd_j + (1);
        }
        free(((*(kd_self)).kd_nodes).ptr);
        ((*(kd_self)).kd_nodes) = (kd_grown);
    }
    { int64_t __kd_idx1 = ((*(kd_self)).kd_nd_len); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= ((*(kd_self)).kd_nodes).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_nodes).ptr[__kd_idx1] = (kd_n); }
    {
        uintptr_t *__kd_pl2 = (&((*(kd_self)).kd_nd_len));
        *__kd_pl2 = *__kd_pl2 + (1);
    }
}

void kd_Mr_put_flat(kd_struct_Mr* kd_self, kd_allocator kd_a, int32_t kd_idx) {
    if (((*(kd_self)).kd_fl_len == ((*(kd_self)).kd_flat).len)) {
        kd_slice_int32_t kd_grown = kd_slice_int32_t_alloc((uintptr_t)((((*(kd_self)).kd_flat).len * 2)));
        uintptr_t kd_j = 0;
        while ((kd_j < (*(kd_self)).kd_fl_len)) {
            { int64_t __kd_idx0 = (kd_j); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_grown).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_grown).ptr[__kd_idx0] = (kd_slice_int32_t_get((*(kd_self)).kd_flat, kd_j)); }
            kd_j = kd_j + (1);
        }
        free(((*(kd_self)).kd_flat).ptr);
        ((*(kd_self)).kd_flat) = (kd_grown);
    }
    { int64_t __kd_idx1 = ((*(kd_self)).kd_fl_len); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= ((*(kd_self)).kd_flat).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_flat).ptr[__kd_idx1] = (kd_idx); }
    {
        uintptr_t *__kd_pl2 = (&((*(kd_self)).kd_fl_len));
        *__kd_pl2 = *__kd_pl2 + (1);
    }
}

uintptr_t kd_Mr_put_path(kd_struct_Mr* kd_self, kd_allocator kd_a, kd_slice_uint8_t kd_p) {
    uintptr_t kd_start = (*(kd_self)).kd_pb_len;
    uintptr_t kd_i = 0;
    while ((kd_i < (kd_p).len)) {
        if (((*(kd_self)).kd_pb_len == ((*(kd_self)).kd_pbuf).len)) {
            kd_slice_uint8_t kd_grown = kd_slice_uint8_t_alloc((uintptr_t)((((*(kd_self)).kd_pbuf).len * 2)));
            uintptr_t kd_j = 0;
            while ((kd_j < (*(kd_self)).kd_pb_len)) {
                { int64_t __kd_idx0 = (kd_j); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_grown).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_grown).ptr[__kd_idx0] = (kd_slice_uint8_t_get((*(kd_self)).kd_pbuf, kd_j)); }
                kd_j = kd_j + (1);
            }
            free(((*(kd_self)).kd_pbuf).ptr);
            ((*(kd_self)).kd_pbuf) = (kd_grown);
        }
        { int64_t __kd_idx1 = ((*(kd_self)).kd_pb_len); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= ((*(kd_self)).kd_pbuf).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_pbuf).ptr[__kd_idx1] = (kd_slice_uint8_t_get(kd_p, kd_i)); }
        {
            uintptr_t *__kd_pl2 = (&((*(kd_self)).kd_pb_len));
            *__kd_pl2 = *__kd_pl2 + (1);
        }
        kd_i = kd_i + (1);
    }
    return (kd_start);
}

uintptr_t kd_Mr_add_file(kd_struct_Mr* kd_self, kd_allocator kd_a, kd_slice_uint8_t kd_norm, int64_t kd_state) {
    uintptr_t kd_off = kd_Mr_put_path(kd_self, kd_a, kd_norm);
    if (((*(kd_self)).kd_f_len == ((*(kd_self)).kd_files).len)) {
        kd_slice_struct_MrFile kd_grown = kd_slice_struct_MrFile_alloc((uintptr_t)((((*(kd_self)).kd_files).len * 2)));
        uintptr_t kd_j = 0;
        while ((kd_j < (*(kd_self)).kd_f_len)) {
            { int64_t __kd_idx0 = (kd_j); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_grown).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_grown).ptr[__kd_idx0] = (kd_slice_struct_MrFile_get((*(kd_self)).kd_files, kd_j)); }
            kd_j = kd_j + (1);
        }
        free(((*(kd_self)).kd_files).ptr);
        ((*(kd_self)).kd_files) = (kd_grown);
    }
    { int64_t __kd_idx1 = ((*(kd_self)).kd_f_len); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= ((*(kd_self)).kd_files).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_files).ptr[__kd_idx1] = (((kd_struct_MrFile){ .kd_poff = kd_off, .kd_plen = (kd_norm).len, .kd_state = kd_state })); }
    {
        uintptr_t *__kd_pl2 = (&((*(kd_self)).kd_f_len));
        *__kd_pl2 = *__kd_pl2 + (1);
    }
    return (((*(kd_self)).kd_f_len - 1));
}

int64_t kd_Mr_find_file(kd_struct_Mr* kd_self, kd_slice_uint8_t kd_norm) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_f_len)) {
        kd_slice_uint8_t kd_ent = (( ((kd_slice_struct_MrFile_get((*(kd_self)).kd_files, kd_i)).kd_poff) < 0 || (((kd_slice_struct_MrFile_get((*(kd_self)).kd_files, kd_i)).kd_poff + (kd_slice_struct_MrFile_get((*(kd_self)).kd_files, kd_i)).kd_plen)) < ((kd_slice_struct_MrFile_get((*(kd_self)).kd_files, kd_i)).kd_poff) || (((kd_slice_struct_MrFile_get((*(kd_self)).kd_files, kd_i)).kd_poff + (kd_slice_struct_MrFile_get((*(kd_self)).kd_files, kd_i)).kd_plen)) > (((*(kd_self)).kd_pbuf).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_pbuf).ptr + ((kd_slice_struct_MrFile_get((*(kd_self)).kd_files, kd_i)).kd_poff), .len = (((kd_slice_struct_MrFile_get((*(kd_self)).kd_files, kd_i)).kd_poff + (kd_slice_struct_MrFile_get((*(kd_self)).kd_files, kd_i)).kd_plen)) - ((kd_slice_struct_MrFile_get((*(kd_self)).kd_files, kd_i)).kd_poff) });
        if (kd_str_eq(kd_ent, kd_norm)) {
            return (((int64_t)(kd_i)));
        }
        kd_i = kd_i + (1);
    }
    return ((0 - 1));
}

kd_struct_SsDet kd_SsDet_init(kd_slice_uint8_t kd_src, kd_slice_struct_Node kd_nodes, int32_t kd_root) {
    return (((kd_struct_SsDet){ .kd_src = kd_src, .kd_nodes = kd_nodes, .kd_found = false, .kd_word = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"", .len = 0 }), .kd_pos = 0, .kd_root = kd_root }));
}

bool kd_SsDet_d_is_struct_name(kd_struct_SsDet* kd_self, kd_slice_uint8_t kd_name) {
    int32_t kd_cur = (*(kd_self)).kd_root;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u = ((uintptr_t)(kd_cur));
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_STRUCT)) {
            if (kd_str_eq(kd_SsDet_dname(kd_self, kd_cur), kd_name)) {
                return (true);
            }
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_next;
    }
    return (false);
}

void kd_SsDet_hit(kd_struct_SsDet* kd_self, kd_slice_uint8_t kd_word, uintptr_t kd_pos) {
    if ((*(kd_self)).kd_found) {
        return;
    }
    ((*(kd_self)).kd_found) = (true);
    ((*(kd_self)).kd_word) = (kd_word);
    ((*(kd_self)).kd_pos) = (kd_pos);
}

kd_slice_uint8_t kd_SsDet_dname(kd_struct_SsDet* kd_self, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    return ((( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) }));
}

void kd_SsDet_d_type(kd_struct_SsDet* kd_self, int32_t kd_n) {
    if (((*(kd_self)).kd_found || (kd_n < 0))) {
        return;
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    int64_t kd_composite = (((((kd_F_OPT | kd_F_ERR) | kd_F_PTR) | kd_F_ARRPARAM) | kd_F_ERRSET) | kd_F_APP);
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_composite) != 0)) {
        kd_SsDet_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"type-form", .len = 9 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        return;
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_THIS) != 0)) {
        kd_SsDet_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"type-name", .len = 9 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        return;
    }
    kd_slice_uint8_t kd_name = kd_SsDet_dname(kd_self, kd_n);
    if (((kd_sy_from_name(kd_name) == kd_SY_NONE) && (!kd_SsDet_d_is_struct_name(kd_self, kd_name)))) {
        kd_SsDet_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"type-name", .len = 9 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
    }
}

void kd_SsDet_d_targ(kd_struct_SsDet* kd_self, int32_t kd_n) {
    if (((*(kd_self)).kd_found || (kd_n < 0))) {
        return;
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind != kd_ND_IDENT)) {
        kd_SsDet_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"type-name", .len = 9 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        return;
    }
    kd_slice_uint8_t kd_name = kd_SsDet_dname(kd_self, kd_n);
    if (((kd_sy_from_name(kd_name) == kd_SY_NONE) && (!kd_SsDet_d_is_struct_name(kd_self, kd_name)))) {
        kd_SsDet_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"type-name", .len = 9 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
    }
}

void kd_SsDet_d_args(kd_struct_SsDet* kd_self, int32_t kd_head) {
    int32_t kd_arg = kd_head;
    while ((kd_arg >= 0)) {
        kd_SsDet_d_expr(kd_self, kd_arg);
        if ((*(kd_self)).kd_found) {
            return;
        }
        kd_arg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_arg)))).kd_next;
    }
}

int64_t kd_SsDet_d_count(kd_struct_SsDet* kd_self, int32_t kd_head) {
    int64_t kd_cnt = 0;
    int32_t kd_arg = kd_head;
    while ((kd_arg >= 0)) {
        kd_cnt = kd_cnt + (1);
        kd_arg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_arg)))).kd_next;
    }
    return (kd_cnt);
}

void kd_SsDet_d_call(kd_struct_SsDet* kd_self, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    int32_t kd_a0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
    if ((!kd_str_eq(kd_SsDet_dname(kd_self, kd_n), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"alloc", .len = 5 })))) {
        kd_SsDet_d_args(kd_self, kd_a0);
        return;
    }
    if ((kd_SsDet_d_count(kd_self, kd_a0) != 3)) {
        kd_SsDet_d_expr(kd_self, kd_a0);
        if (((*(kd_self)).kd_found || (kd_a0 < 0))) {
            return;
        }
        int32_t kd_a1r = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_a0)))).kd_next;
        if ((kd_a1r < 0)) {
            return;
        }
        kd_SsDet_d_args(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_a1r)))).kd_next);
        return;
    }
    int32_t kd_a1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_a0)))).kd_next;
    int32_t kd_a2 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_a1)))).kd_next;
    kd_SsDet_d_expr(kd_self, kd_a0);
    if ((*(kd_self)).kd_found) {
        return;
    }
    kd_SsDet_d_expr(kd_self, kd_a2);
    if ((*(kd_self)).kd_found) {
        return;
    }
    kd_SsDet_d_targ(kd_self, kd_a1);
}

void kd_SsDet_d_expr(kd_struct_SsDet* kd_self, int32_t kd_n) {
    if (((*(kd_self)).kd_found || (kd_n < 0))) {
        return;
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    if (((((kd_k == kd_ND_INT) || (kd_k == kd_ND_BOOL)) || (kd_k == kd_ND_IDENT)) || (kd_k == kd_ND_STR))) {
        return;
    }
    if ((((kd_k == kd_ND_UNARY) || (kd_k == kd_ND_COMPTIME)) || (kd_k == kd_ND_FIELD))) {
        kd_SsDet_d_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if (((kd_k == kd_ND_BIN) || (kd_k == kd_ND_INDEX))) {
        kd_SsDet_d_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_SsDet_d_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        return;
    }
    if ((kd_k == kd_ND_SLICEX)) {
        kd_SsDet_d_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if ((*(kd_self)).kd_found) {
            return;
        }
        kd_SsDet_d_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        if ((*(kd_self)).kd_found) {
            return;
        }
        kd_SsDet_d_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
        return;
    }
    if ((kd_k == kd_ND_ALIT)) {
        kd_SsDet_d_type(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if ((*(kd_self)).kd_found) {
            return;
        }
        kd_SsDet_d_args(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        return;
    }
    if ((kd_k == kd_ND_SLIT)) {
        int32_t kd_fi = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        while ((kd_fi >= 0)) {
            kd_SsDet_d_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_fi)))).kd_a);
            if ((*(kd_self)).kd_found) {
                return;
            }
            kd_fi = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_fi)))).kd_next;
        }
        return;
    }
    if ((kd_k == kd_ND_BUILTIN)) {
        if ((!kd_str_eq(kd_SsDet_dname(kd_self, kd_n), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"as", .len = 2 })))) {
            kd_SsDet_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"expr", .len = 4 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return;
        }
        int32_t kd_head = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        if ((kd_SsDet_d_count(kd_self, kd_head) != 2)) {
            return;
        }
        kd_SsDet_d_targ(kd_self, kd_head);
        if ((*(kd_self)).kd_found) {
            return;
        }
        kd_SsDet_d_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_head)))).kd_next);
        return;
    }
    if ((kd_k == kd_ND_CALL)) {
        kd_SsDet_d_call(kd_self, kd_n);
        return;
    }
    kd_SsDet_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"expr", .len = 4 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
}

void kd_SsDet_d_place(kd_struct_SsDet* kd_self, int32_t kd_n) {
    if (((*(kd_self)).kd_found || (kd_n < 0))) {
        return;
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_IDENT)) {
        return;
    }
    if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_FIELD)) {
        kd_SsDet_d_place(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_INDEX)) {
        kd_SsDet_d_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        if ((*(kd_self)).kd_found) {
            return;
        }
        kd_SsDet_d_place(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    kd_SsDet_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"place", .len = 5 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
}

void kd_SsDet_d_block(kd_struct_SsDet* kd_self, int32_t kd_n) {
    if (((*(kd_self)).kd_found || (kd_n < 0))) {
        return;
    }
    int32_t kd_s = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_n)))).kd_a;
    while ((kd_s >= 0)) {
        kd_SsDet_d_stmt(kd_self, kd_s);
        if ((*(kd_self)).kd_found) {
            return;
        }
        kd_s = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_s)))).kd_next;
    }
}

void kd_SsDet_d_stmt(kd_struct_SsDet* kd_self, int32_t kd_n) {
    if (((*(kd_self)).kd_found || (kd_n < 0))) {
        return;
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    if ((kd_k == kd_ND_LET)) {
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a >= 0)) {
            kd_SsDet_d_type(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        }
        if ((*(kd_self)).kd_found) {
            return;
        }
        kd_SsDet_d_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        return;
    }
    if ((kd_k == kd_ND_ASSIGN)) {
        kd_SsDet_d_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_RETURN)) {
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a >= 0)) {
            kd_SsDet_d_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        }
        return;
    }
    if ((kd_k == kd_ND_IF)) {
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_CAP) != 0)) {
            kd_SsDet_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"capture", .len = 7 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return;
        }
        kd_SsDet_d_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if ((*(kd_self)).kd_found) {
            return;
        }
        kd_SsDet_d_block(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        if ((*(kd_self)).kd_found) {
            return;
        }
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c >= 0)) {
            kd_SsDet_d_stmt(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
        }
        return;
    }
    if ((kd_k == kd_ND_WHILE)) {
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_LABEL) != 0)) {
            kd_SsDet_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"label", .len = 5 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return;
        }
        kd_SsDet_d_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if ((*(kd_self)).kd_found) {
            return;
        }
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b >= 0)) {
            kd_SsDet_d_stmt(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
            if ((*(kd_self)).kd_found) {
                return;
            }
        }
        kd_SsDet_d_block(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
        return;
    }
    if (((kd_k == kd_ND_BREAK) || (kd_k == kd_ND_CONTINUE))) {
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_LABEL) != 0)) {
            kd_SsDet_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"label", .len = 5 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        }
        return;
    }
    if ((kd_k == kd_ND_DEFER)) {
        kd_SsDet_d_stmt(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_BLOCK)) {
        kd_SsDet_d_block(kd_self, kd_n);
        return;
    }
    if ((kd_k == kd_ND_PASSIGN)) {
        uint8_t kd_pk = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a)))).kd_kind;
        if (((kd_pk != kd_ND_INDEX) && (kd_pk != kd_ND_FIELD))) {
            kd_SsDet_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"stmt", .len = 4 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return;
        }
        kd_SsDet_d_place(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if ((*(kd_self)).kd_found) {
            return;
        }
        kd_SsDet_d_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        return;
    }
    if ((((kd_k == kd_ND_FOR) || (kd_k == kd_ND_SWITCH)) || (kd_k == kd_ND_ERRDEFER))) {
        kd_SsDet_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"stmt", .len = 4 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        return;
    }
    kd_SsDet_d_expr(kd_self, kd_n);
}

kd_struct_Ck kd_Ck_init(kd_allocator kd_a, kd_slice_uint8_t kd_src, kd_slice_struct_Node kd_nodes) {
    return (((kd_struct_Ck){ .kd_src = kd_src, .kd_nodes = kd_nodes, .kd_dcode = 0, .kd_dpos = 0, .kd_fn_noff = kd_slice_uintptr_t_alloc((uintptr_t)((kd_nodes).len)), .kd_fn_nlen = kd_slice_uintptr_t_alloc((uintptr_t)((kd_nodes).len)), .kd_fn_node = kd_slice_int32_t_alloc((uintptr_t)((kd_nodes).len)), .kd_fn_count = 0, .kd_co_noff = kd_slice_uintptr_t_alloc((uintptr_t)((kd_nodes).len)), .kd_co_nlen = kd_slice_uintptr_t_alloc((uintptr_t)((kd_nodes).len)), .kd_co_kind = kd_slice_int64_t_alloc((uintptr_t)((kd_nodes).len)), .kd_co_val = kd_slice_int64_t_alloc((uintptr_t)((kd_nodes).len)), .kd_co_ty = kd_slice_int64_t_alloc((uintptr_t)((kd_nodes).len)), .kd_co_count = 0, .kd_sb_noff = kd_slice_uintptr_t_alloc((uintptr_t)((kd_nodes).len)), .kd_sb_nlen = kd_slice_uintptr_t_alloc((uintptr_t)((kd_nodes).len)), .kd_sb_ty = kd_slice_int64_t_alloc((uintptr_t)((kd_nodes).len)), .kd_sb_mut = kd_slice_int64_t_alloc((uintptr_t)((kd_nodes).len)), .kd_sb_count = 0, .kd_sc_start = kd_slice_uintptr_t_alloc((uintptr_t)(((kd_nodes).len + 1))), .kd_sc_count = 0, .kd_ar_elem = kd_slice_int64_t_alloc((uintptr_t)(((kd_nodes).len + 8))), .kd_ar_alen = kd_slice_int64_t_alloc((uintptr_t)(((kd_nodes).len + 8))), .kd_ar_count = 0, .kd_sl_elem = kd_slice_int64_t_alloc((uintptr_t)(((kd_nodes).len + 8))), .kd_sl_count = 0, .kd_pp_pointee = kd_slice_int64_t_alloc((uintptr_t)(((kd_nodes).len + 8))), .kd_pp_count = 0, .kd_st_noff = kd_slice_uintptr_t_alloc((uintptr_t)(((kd_nodes).len + 8))), .kd_st_nlen = kd_slice_uintptr_t_alloc((uintptr_t)(((kd_nodes).len + 8))), .kd_st_fstart = kd_slice_uintptr_t_alloc((uintptr_t)(((kd_nodes).len + 8))), .kd_st_fcount = kd_slice_uintptr_t_alloc((uintptr_t)(((kd_nodes).len + 8))), .kd_st_count = 0, .kd_fd_noff = kd_slice_uintptr_t_alloc((uintptr_t)(((kd_nodes).len + 8))), .kd_fd_nlen = kd_slice_uintptr_t_alloc((uintptr_t)(((kd_nodes).len + 8))), .kd_fd_ty = kd_slice_int64_t_alloc((uintptr_t)(((kd_nodes).len + 8))), .kd_fd_count = 0, .kd_mt_owner = kd_slice_int64_t_alloc((uintptr_t)(((kd_nodes).len + 8))), .kd_mt_noff = kd_slice_uintptr_t_alloc((uintptr_t)(((kd_nodes).len + 8))), .kd_mt_nlen = kd_slice_uintptr_t_alloc((uintptr_t)(((kd_nodes).len + 8))), .kd_mt_node = kd_slice_int32_t_alloc((uintptr_t)(((kd_nodes).len + 8))), .kd_mt_ismethod = kd_slice_bool_alloc((uintptr_t)(((kd_nodes).len + 8))), .kd_mt_isptr = kd_slice_bool_alloc((uintptr_t)(((kd_nodes).len + 8))), .kd_mt_count = 0, .kd_self_ty = kd_SY_NONE, .kd_in_test = false, .kd_loop_depth = 0, .kd_ret_ty = kd_SY_VOID }));
}

void kd_Ck_deinit(kd_struct_Ck kd_self, kd_allocator kd_a) {
    free(((kd_self).kd_fn_noff).ptr);
    free(((kd_self).kd_fn_nlen).ptr);
    free(((kd_self).kd_fn_node).ptr);
    free(((kd_self).kd_co_noff).ptr);
    free(((kd_self).kd_co_nlen).ptr);
    free(((kd_self).kd_co_kind).ptr);
    free(((kd_self).kd_co_val).ptr);
    free(((kd_self).kd_co_ty).ptr);
    free(((kd_self).kd_sb_noff).ptr);
    free(((kd_self).kd_sb_nlen).ptr);
    free(((kd_self).kd_sb_ty).ptr);
    free(((kd_self).kd_sb_mut).ptr);
    free(((kd_self).kd_sc_start).ptr);
    free(((kd_self).kd_ar_elem).ptr);
    free(((kd_self).kd_ar_alen).ptr);
    free(((kd_self).kd_sl_elem).ptr);
    free(((kd_self).kd_pp_pointee).ptr);
    free(((kd_self).kd_st_noff).ptr);
    free(((kd_self).kd_st_nlen).ptr);
    free(((kd_self).kd_st_fstart).ptr);
    free(((kd_self).kd_st_fcount).ptr);
    free(((kd_self).kd_fd_noff).ptr);
    free(((kd_self).kd_fd_nlen).ptr);
    free(((kd_self).kd_fd_ty).ptr);
    free(((kd_self).kd_mt_owner).ptr);
    free(((kd_self).kd_mt_noff).ptr);
    free(((kd_self).kd_mt_nlen).ptr);
    free(((kd_self).kd_mt_node).ptr);
    free(((kd_self).kd_mt_ismethod).ptr);
    free(((kd_self).kd_mt_isptr).ptr);
}

bool kd_Ck_failed(kd_struct_Ck* kd_self) {
    return (((*(kd_self)).kd_dcode != 0));
}

void kd_Ck_fail(kd_struct_Ck* kd_self, int64_t kd_code, uintptr_t kd_pos) {
    if (((*(kd_self)).kd_dcode != 0)) {
        return;
    }
    ((*(kd_self)).kd_dcode) = (kd_code);
    ((*(kd_self)).kd_dpos) = (kd_pos);
}

kd_slice_uint8_t kd_Ck_cname(kd_struct_Ck* kd_self, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    return ((( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) }));
}

int64_t kd_Ck_arr_intern(kd_struct_Ck* kd_self, int64_t kd_elem, int64_t kd_alen) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_ar_count)) {
        if (((kd_slice_int64_t_get((*(kd_self)).kd_ar_elem, kd_i) == kd_elem) && (kd_slice_int64_t_get((*(kd_self)).kd_ar_alen, kd_i) == kd_alen))) {
            return ((kd_SY_ARR_BASE + ((int64_t)(kd_i))));
        }
        kd_i = kd_i + (1);
    }
    { int64_t __kd_idx0 = ((*(kd_self)).kd_ar_count); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= ((*(kd_self)).kd_ar_elem).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_ar_elem).ptr[__kd_idx0] = (kd_elem); }
    { int64_t __kd_idx1 = ((*(kd_self)).kd_ar_count); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= ((*(kd_self)).kd_ar_alen).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_ar_alen).ptr[__kd_idx1] = (kd_alen); }
    {
        uintptr_t *__kd_pl2 = (&((*(kd_self)).kd_ar_count));
        *__kd_pl2 = *__kd_pl2 + (1);
    }
    return (((kd_SY_ARR_BASE + ((int64_t)((*(kd_self)).kd_ar_count))) - 1));
}

int64_t kd_Ck_arr_elem_of(kd_struct_Ck* kd_self, int64_t kd_t) {
    return (kd_slice_int64_t_get((*(kd_self)).kd_ar_elem, ((uintptr_t)((kd_t - kd_SY_ARR_BASE)))));
}

int64_t kd_Ck_arr_len_of(kd_struct_Ck* kd_self, int64_t kd_t) {
    return (kd_slice_int64_t_get((*(kd_self)).kd_ar_alen, ((uintptr_t)((kd_t - kd_SY_ARR_BASE)))));
}

int64_t kd_Ck_slice_of(kd_struct_Ck* kd_self, int64_t kd_elem) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_sl_count)) {
        if ((kd_slice_int64_t_get((*(kd_self)).kd_sl_elem, kd_i) == kd_elem)) {
            return ((kd_SY_SLICE_BASE + ((int64_t)(kd_i))));
        }
        kd_i = kd_i + (1);
    }
    { int64_t __kd_idx0 = ((*(kd_self)).kd_sl_count); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= ((*(kd_self)).kd_sl_elem).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_sl_elem).ptr[__kd_idx0] = (kd_elem); }
    {
        uintptr_t *__kd_pl1 = (&((*(kd_self)).kd_sl_count));
        *__kd_pl1 = *__kd_pl1 + (1);
    }
    return (((kd_SY_SLICE_BASE + ((int64_t)((*(kd_self)).kd_sl_count))) - 1));
}

int64_t kd_Ck_slice_elem_of(kd_struct_Ck* kd_self, int64_t kd_t) {
    return (kd_slice_int64_t_get((*(kd_self)).kd_sl_elem, ((uintptr_t)((kd_t - kd_SY_SLICE_BASE)))));
}

int64_t kd_Ck_ptr_of(kd_struct_Ck* kd_self, int64_t kd_pointee) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_pp_count)) {
        if ((kd_slice_int64_t_get((*(kd_self)).kd_pp_pointee, kd_i) == kd_pointee)) {
            return ((kd_SY_PTR_BASE + ((int64_t)(kd_i))));
        }
        kd_i = kd_i + (1);
    }
    { int64_t __kd_idx0 = ((*(kd_self)).kd_pp_count); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= ((*(kd_self)).kd_pp_pointee).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_pp_pointee).ptr[__kd_idx0] = (kd_pointee); }
    {
        uintptr_t *__kd_pl1 = (&((*(kd_self)).kd_pp_count));
        *__kd_pl1 = *__kd_pl1 + (1);
    }
    return (((kd_SY_PTR_BASE + ((int64_t)((*(kd_self)).kd_pp_count))) - 1));
}

bool kd_Ck_is_str(kd_struct_Ck* kd_self, int64_t kd_t) {
    return ((kd_sy_is_slice(kd_t) && (kd_Ck_slice_elem_of(kd_self, kd_t) == kd_SY_U8)));
}

int64_t kd_Ck_struct_id_of_name(kd_struct_Ck* kd_self, kd_slice_uint8_t kd_name) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_st_count)) {
        if (kd_str_eq((( (kd_slice_uintptr_t_get((*(kd_self)).kd_st_noff, kd_i)) < 0 || ((kd_slice_uintptr_t_get((*(kd_self)).kd_st_noff, kd_i) + kd_slice_uintptr_t_get((*(kd_self)).kd_st_nlen, kd_i))) < (kd_slice_uintptr_t_get((*(kd_self)).kd_st_noff, kd_i)) || ((kd_slice_uintptr_t_get((*(kd_self)).kd_st_noff, kd_i) + kd_slice_uintptr_t_get((*(kd_self)).kd_st_nlen, kd_i))) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_slice_uintptr_t_get((*(kd_self)).kd_st_noff, kd_i)), .len = ((kd_slice_uintptr_t_get((*(kd_self)).kd_st_noff, kd_i) + kd_slice_uintptr_t_get((*(kd_self)).kd_st_nlen, kd_i))) - (kd_slice_uintptr_t_get((*(kd_self)).kd_st_noff, kd_i)) }), kd_name)) {
            return (((int64_t)(kd_i)));
        }
        kd_i = kd_i + (1);
    }
    return ((0 - 1));
}

int64_t kd_Ck_field_ty_of(kd_struct_Ck* kd_self, int64_t kd_sid, kd_slice_uint8_t kd_fname) {
    uintptr_t kd_s = ((uintptr_t)(kd_sid));
    uintptr_t kd_i = kd_slice_uintptr_t_get((*(kd_self)).kd_st_fstart, kd_s);
    uintptr_t kd_end = (kd_i + kd_slice_uintptr_t_get((*(kd_self)).kd_st_fcount, kd_s));
    while ((kd_i < kd_end)) {
        if (kd_str_eq((( (kd_slice_uintptr_t_get((*(kd_self)).kd_fd_noff, kd_i)) < 0 || ((kd_slice_uintptr_t_get((*(kd_self)).kd_fd_noff, kd_i) + kd_slice_uintptr_t_get((*(kd_self)).kd_fd_nlen, kd_i))) < (kd_slice_uintptr_t_get((*(kd_self)).kd_fd_noff, kd_i)) || ((kd_slice_uintptr_t_get((*(kd_self)).kd_fd_noff, kd_i) + kd_slice_uintptr_t_get((*(kd_self)).kd_fd_nlen, kd_i))) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_slice_uintptr_t_get((*(kd_self)).kd_fd_noff, kd_i)), .len = ((kd_slice_uintptr_t_get((*(kd_self)).kd_fd_noff, kd_i) + kd_slice_uintptr_t_get((*(kd_self)).kd_fd_nlen, kd_i))) - (kd_slice_uintptr_t_get((*(kd_self)).kd_fd_noff, kd_i)) }), kd_fname)) {
            return (kd_slice_int64_t_get((*(kd_self)).kd_fd_ty, kd_i));
        }
        kd_i = kd_i + (1);
    }
    return (kd_SY_NONE);
}

int64_t kd_Ck_resolve_field_ty(kd_struct_Ck* kd_self, int32_t kd_tnode, int64_t kd_owner_id) {
    uintptr_t kd_u = ((uintptr_t)(kd_tnode));
    kd_slice_uint8_t kd_name = kd_Ck_cname(kd_self, kd_tnode);
    int64_t kd_inner = kd_sy_from_name(kd_name);
    if ((kd_inner == kd_SY_NONE)) {
        int64_t kd_sid = kd_Ck_struct_id_of_name(kd_self, kd_name);
        if ((kd_sid < 0)) {
            kd_Ck_fail(kd_self, 161, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return (kd_SY_NONE);
        }
        if ((kd_sid >= kd_owner_id)) {
            kd_Ck_fail(kd_self, 160, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return (kd_SY_NONE);
        }
        kd_inner = kd_sy_struct_of(kd_sid);
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_PTR) != 0)) {
        return (kd_Ck_ptr_of(kd_self, kd_inner));
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_SLICE) != 0)) {
        return (kd_Ck_slice_of(kd_self, kd_inner));
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_ARRLIT) != 0)) {
        return (kd_Ck_arr_intern(kd_self, kd_inner, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val));
    }
    return (kd_inner);
}

int64_t kd_Ck_resolve_base(kd_struct_Ck* kd_self, kd_slice_uint8_t kd_name) {
    if (kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"Self", .len = 4 }))) {
        return ((*(kd_self)).kd_self_ty);
    }
    int64_t kd_t = kd_sy_from_name(kd_name);
    if ((kd_t != kd_SY_NONE)) {
        return (kd_t);
    }
    int64_t kd_sid = kd_Ck_struct_id_of_name(kd_self, kd_name);
    if ((kd_sid >= 0)) {
        return (kd_sy_struct_of(kd_sid));
    }
    return (kd_SY_NONE);
}

int64_t kd_Ck_resolve_ty(kd_struct_Ck* kd_self, int32_t kd_tnode) {
    uintptr_t kd_u = ((uintptr_t)(kd_tnode));
    int64_t kd_base = kd_SY_NONE;
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_THIS) != 0)) {
        kd_base = (*(kd_self)).kd_self_ty;
    } else {
        kd_base = kd_Ck_resolve_base(kd_self, kd_Ck_cname(kd_self, kd_tnode));
    }
    if ((kd_base == kd_SY_NONE)) {
        kd_base = kd_SY_I64;
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_PTR) != 0)) {
        return (kd_Ck_ptr_of(kd_self, kd_base));
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_SLICE) != 0)) {
        return (kd_Ck_slice_of(kd_self, kd_base));
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_ARRLIT) != 0)) {
        return (kd_Ck_arr_intern(kd_self, kd_base, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val));
    }
    return (kd_base);
}

void kd_Ck_push_scope(kd_struct_Ck* kd_self) {
    { int64_t __kd_idx0 = ((*(kd_self)).kd_sc_count); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= ((*(kd_self)).kd_sc_start).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_sc_start).ptr[__kd_idx0] = ((*(kd_self)).kd_sb_count); }
    {
        uintptr_t *__kd_pl1 = (&((*(kd_self)).kd_sc_count));
        *__kd_pl1 = *__kd_pl1 + (1);
    }
}

void kd_Ck_pop_scope(kd_struct_Ck* kd_self) {
    {
        uintptr_t *__kd_pl0 = (&((*(kd_self)).kd_sc_count));
        *__kd_pl0 = *__kd_pl0 - (1);
    }
    ((*(kd_self)).kd_sb_count) = (kd_slice_uintptr_t_get((*(kd_self)).kd_sc_start, (*(kd_self)).kd_sc_count));
}

void kd_Ck_define(kd_struct_Ck* kd_self, uintptr_t kd_noff, uintptr_t kd_nlen, int64_t kd_ty, int64_t kd_m) {
    { int64_t __kd_idx0 = ((*(kd_self)).kd_sb_count); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= ((*(kd_self)).kd_sb_noff).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_sb_noff).ptr[__kd_idx0] = (kd_noff); }
    { int64_t __kd_idx1 = ((*(kd_self)).kd_sb_count); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= ((*(kd_self)).kd_sb_nlen).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_sb_nlen).ptr[__kd_idx1] = (kd_nlen); }
    { int64_t __kd_idx2 = ((*(kd_self)).kd_sb_count); if (__kd_idx2 < 0 || (uint64_t)__kd_idx2 >= ((*(kd_self)).kd_sb_ty).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_sb_ty).ptr[__kd_idx2] = (kd_ty); }
    { int64_t __kd_idx3 = ((*(kd_self)).kd_sb_count); if (__kd_idx3 < 0 || (uint64_t)__kd_idx3 >= ((*(kd_self)).kd_sb_mut).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_sb_mut).ptr[__kd_idx3] = (kd_m); }
    {
        uintptr_t *__kd_pl4 = (&((*(kd_self)).kd_sb_count));
        *__kd_pl4 = *__kd_pl4 + (1);
    }
}

kd_struct_LkOut kd_Ck_lookup(kd_struct_Ck* kd_self, kd_slice_uint8_t kd_name) {
    uintptr_t kd_i = (*(kd_self)).kd_sb_count;
    while ((kd_i > 0)) {
        uintptr_t kd_j = (kd_i - 1);
        if (kd_str_eq((( (kd_slice_uintptr_t_get((*(kd_self)).kd_sb_noff, kd_j)) < 0 || ((kd_slice_uintptr_t_get((*(kd_self)).kd_sb_noff, kd_j) + kd_slice_uintptr_t_get((*(kd_self)).kd_sb_nlen, kd_j))) < (kd_slice_uintptr_t_get((*(kd_self)).kd_sb_noff, kd_j)) || ((kd_slice_uintptr_t_get((*(kd_self)).kd_sb_noff, kd_j) + kd_slice_uintptr_t_get((*(kd_self)).kd_sb_nlen, kd_j))) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_slice_uintptr_t_get((*(kd_self)).kd_sb_noff, kd_j)), .len = ((kd_slice_uintptr_t_get((*(kd_self)).kd_sb_noff, kd_j) + kd_slice_uintptr_t_get((*(kd_self)).kd_sb_nlen, kd_j))) - (kd_slice_uintptr_t_get((*(kd_self)).kd_sb_noff, kd_j)) }), kd_name)) {
            return (((kd_struct_LkOut){ .kd_found = true, .kd_ty = kd_slice_int64_t_get((*(kd_self)).kd_sb_ty, kd_j), .kd_m = kd_slice_int64_t_get((*(kd_self)).kd_sb_mut, kd_j) }));
        }
        kd_i = kd_i - (1);
    }
    uintptr_t kd_k = 0;
    while ((kd_k < (*(kd_self)).kd_co_count)) {
        if (kd_str_eq((( (kd_slice_uintptr_t_get((*(kd_self)).kd_co_noff, kd_k)) < 0 || ((kd_slice_uintptr_t_get((*(kd_self)).kd_co_noff, kd_k) + kd_slice_uintptr_t_get((*(kd_self)).kd_co_nlen, kd_k))) < (kd_slice_uintptr_t_get((*(kd_self)).kd_co_noff, kd_k)) || ((kd_slice_uintptr_t_get((*(kd_self)).kd_co_noff, kd_k) + kd_slice_uintptr_t_get((*(kd_self)).kd_co_nlen, kd_k))) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_slice_uintptr_t_get((*(kd_self)).kd_co_noff, kd_k)), .len = ((kd_slice_uintptr_t_get((*(kd_self)).kd_co_noff, kd_k) + kd_slice_uintptr_t_get((*(kd_self)).kd_co_nlen, kd_k))) - (kd_slice_uintptr_t_get((*(kd_self)).kd_co_noff, kd_k)) }), kd_name)) {
            return (((kd_struct_LkOut){ .kd_found = true, .kd_ty = kd_slice_int64_t_get((*(kd_self)).kd_co_ty, kd_k), .kd_m = kd_M_CONST }));
        }
        kd_k = kd_k + (1);
    }
    return (((kd_struct_LkOut){ .kd_found = false, .kd_ty = kd_SY_NONE, .kd_m = kd_M_CONST }));
}

int32_t kd_Ck_fn_of(kd_struct_Ck* kd_self, kd_slice_uint8_t kd_name) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_fn_count)) {
        if (kd_str_eq((( (kd_slice_uintptr_t_get((*(kd_self)).kd_fn_noff, kd_i)) < 0 || ((kd_slice_uintptr_t_get((*(kd_self)).kd_fn_noff, kd_i) + kd_slice_uintptr_t_get((*(kd_self)).kd_fn_nlen, kd_i))) < (kd_slice_uintptr_t_get((*(kd_self)).kd_fn_noff, kd_i)) || ((kd_slice_uintptr_t_get((*(kd_self)).kd_fn_noff, kd_i) + kd_slice_uintptr_t_get((*(kd_self)).kd_fn_nlen, kd_i))) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_slice_uintptr_t_get((*(kd_self)).kd_fn_noff, kd_i)), .len = ((kd_slice_uintptr_t_get((*(kd_self)).kd_fn_noff, kd_i) + kd_slice_uintptr_t_get((*(kd_self)).kd_fn_nlen, kd_i))) - (kd_slice_uintptr_t_get((*(kd_self)).kd_fn_noff, kd_i)) }), kd_name)) {
            return (kd_slice_int32_t_get((*(kd_self)).kd_fn_node, kd_i));
        }
        kd_i = kd_i + (1);
    }
    return ((0 - 1));
}

kd_struct_EvOut kd_Ck_ev(kd_struct_Ck* kd_self, int32_t kd_n) {
    kd_struct_EvOut kd_none = ((kd_struct_EvOut){ .kd_kind = 0, .kd_val = 0 });
    if ((kd_Ck_failed(kd_self) || (kd_n < 0))) {
        return (kd_none);
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    if ((kd_k == kd_ND_INT)) {
        return (((kd_struct_EvOut){ .kd_kind = 1, .kd_val = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val }));
    }
    if ((kd_k == kd_ND_BOOL)) {
        return (((kd_struct_EvOut){ .kd_kind = 2, .kd_val = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val }));
    }
    if ((kd_k == kd_ND_IDENT)) {
        kd_slice_uint8_t kd_name = kd_Ck_cname(kd_self, kd_n);
        uintptr_t kd_i = 0;
        while ((kd_i < (*(kd_self)).kd_co_count)) {
            if (kd_str_eq((( (kd_slice_uintptr_t_get((*(kd_self)).kd_co_noff, kd_i)) < 0 || ((kd_slice_uintptr_t_get((*(kd_self)).kd_co_noff, kd_i) + kd_slice_uintptr_t_get((*(kd_self)).kd_co_nlen, kd_i))) < (kd_slice_uintptr_t_get((*(kd_self)).kd_co_noff, kd_i)) || ((kd_slice_uintptr_t_get((*(kd_self)).kd_co_noff, kd_i) + kd_slice_uintptr_t_get((*(kd_self)).kd_co_nlen, kd_i))) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_slice_uintptr_t_get((*(kd_self)).kd_co_noff, kd_i)), .len = ((kd_slice_uintptr_t_get((*(kd_self)).kd_co_noff, kd_i) + kd_slice_uintptr_t_get((*(kd_self)).kd_co_nlen, kd_i))) - (kd_slice_uintptr_t_get((*(kd_self)).kd_co_noff, kd_i)) }), kd_name)) {
                if ((kd_slice_int64_t_get((*(kd_self)).kd_co_kind, kd_i) != 0)) {
                    return (((kd_struct_EvOut){ .kd_kind = kd_slice_int64_t_get((*(kd_self)).kd_co_kind, kd_i), .kd_val = kd_slice_int64_t_get((*(kd_self)).kd_co_val, kd_i) }));
                }
            }
            kd_i = kd_i + (1);
        }
        kd_Ck_fail(kd_self, 131, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        return (kd_none);
    }
    if ((kd_k == kd_ND_COMPTIME)) {
        return (kd_Ck_ev(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a));
    }
    if ((kd_k == kd_ND_UNARY)) {
        kd_struct_EvOut kd_v = kd_Ck_ev(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if (((kd_v).kd_kind == 0)) {
            return (kd_none);
        }
        int64_t kd_op = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val;
        if ((kd_op == kd_UOP_NEG)) {
            if (((kd_v).kd_kind == 1)) {
                return (((kd_struct_EvOut){ .kd_kind = 1, .kd_val = (0 - (kd_v).kd_val) }));
            }
            kd_Ck_fail(kd_self, 132, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return (kd_none);
        }
        if ((kd_op == kd_UOP_NOT)) {
            if (((kd_v).kd_kind == 2)) {
                if (((kd_v).kd_val == 0)) {
                    return (((kd_struct_EvOut){ .kd_kind = 2, .kd_val = 1 }));
                }
                return (((kd_struct_EvOut){ .kd_kind = 2, .kd_val = 0 }));
            }
            kd_Ck_fail(kd_self, 132, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return (kd_none);
        }
        if (((kd_v).kd_kind == 1)) {
            return (((kd_struct_EvOut){ .kd_kind = 1, .kd_val = (~(kd_v).kd_val) }));
        }
        kd_Ck_fail(kd_self, 132, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        return (kd_none);
    }
    if ((kd_k == kd_ND_BIN)) {
        kd_struct_EvOut kd_l = kd_Ck_ev(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if (((kd_l).kd_kind == 0)) {
            return (kd_none);
        }
        kd_struct_EvOut kd_r = kd_Ck_ev(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        if (((kd_r).kd_kind == 0)) {
            return (kd_none);
        }
        return (kd_Ck_ev_bin(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val, kd_l, kd_r, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off));
    }
    kd_Ck_fail(kd_self, 130, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
    return (kd_none);
}

kd_struct_EvOut kd_Ck_ev_bin(kd_struct_Ck* kd_self, int64_t kd_op, kd_struct_EvOut kd_l, kd_struct_EvOut kd_r, uintptr_t kd_pos) {
    kd_struct_EvOut kd_none = ((kd_struct_EvOut){ .kd_kind = 0, .kd_val = 0 });
    if ((((((kd_op == kd_OPC_ADD) || (kd_op == kd_OPC_SUB)) || (kd_op == kd_OPC_MUL)) || (kd_op == kd_OPC_DIV)) || (kd_op == kd_OPC_REM))) {
        if ((((kd_l).kd_kind != 1) || ((kd_r).kd_kind != 1))) {
            kd_Ck_fail(kd_self, 132, kd_pos);
            return (kd_none);
        }
        if ((kd_op == kd_OPC_ADD)) {
            return (((kd_struct_EvOut){ .kd_kind = 1, .kd_val = ((kd_l).kd_val + (kd_r).kd_val) }));
        }
        if ((kd_op == kd_OPC_SUB)) {
            return (((kd_struct_EvOut){ .kd_kind = 1, .kd_val = ((kd_l).kd_val - (kd_r).kd_val) }));
        }
        if ((kd_op == kd_OPC_MUL)) {
            return (((kd_struct_EvOut){ .kd_kind = 1, .kd_val = ((kd_l).kd_val * (kd_r).kd_val) }));
        }
        if (((kd_r).kd_val == 0)) {
            kd_Ck_fail(kd_self, 132, kd_pos);
            return (kd_none);
        }
        if ((kd_op == kd_OPC_DIV)) {
            return (((kd_struct_EvOut){ .kd_kind = 1, .kd_val = ((kd_l).kd_val / (kd_r).kd_val) }));
        }
        return (((kd_struct_EvOut){ .kd_kind = 1, .kd_val = ((kd_l).kd_val % (kd_r).kd_val) }));
    }
    if (((kd_op == kd_OPC_EQ) || (kd_op == kd_OPC_NE))) {
        if (((kd_l).kd_kind != (kd_r).kd_kind)) {
            kd_Ck_fail(kd_self, 132, kd_pos);
            return (kd_none);
        }
        bool kd_eq = ((kd_l).kd_val == (kd_r).kd_val);
        if ((kd_op == kd_OPC_NE)) {
            kd_eq = (!kd_eq);
        }
        if (kd_eq) {
            return (((kd_struct_EvOut){ .kd_kind = 2, .kd_val = 1 }));
        }
        return (((kd_struct_EvOut){ .kd_kind = 2, .kd_val = 0 }));
    }
    if (((((kd_op == kd_OPC_LT) || (kd_op == kd_OPC_LE)) || (kd_op == kd_OPC_GT)) || (kd_op == kd_OPC_GE))) {
        if (((kd_l).kd_kind != (kd_r).kd_kind)) {
            kd_Ck_fail(kd_self, 132, kd_pos);
            return (kd_none);
        }
        bool kd_res = false;
        if ((kd_op == kd_OPC_LT)) {
            kd_res = ((kd_l).kd_val < (kd_r).kd_val);
        }
        if ((kd_op == kd_OPC_LE)) {
            kd_res = ((kd_l).kd_val <= (kd_r).kd_val);
        }
        if ((kd_op == kd_OPC_GT)) {
            kd_res = ((kd_l).kd_val > (kd_r).kd_val);
        }
        if ((kd_op == kd_OPC_GE)) {
            kd_res = ((kd_l).kd_val >= (kd_r).kd_val);
        }
        if (kd_res) {
            return (((kd_struct_EvOut){ .kd_kind = 2, .kd_val = 1 }));
        }
        return (((kd_struct_EvOut){ .kd_kind = 2, .kd_val = 0 }));
    }
    if (((kd_op == kd_OPC_AND) || (kd_op == kd_OPC_OR))) {
        if ((((kd_l).kd_kind != 2) || ((kd_r).kd_kind != 2))) {
            kd_Ck_fail(kd_self, 132, kd_pos);
            return (kd_none);
        }
        bool kd_out = false;
        if ((kd_op == kd_OPC_AND)) {
            kd_out = (((kd_l).kd_val != 0) && ((kd_r).kd_val != 0));
        }
        if ((kd_op == kd_OPC_OR)) {
            kd_out = (((kd_l).kd_val != 0) || ((kd_r).kd_val != 0));
        }
        if (kd_out) {
            return (((kd_struct_EvOut){ .kd_kind = 2, .kd_val = 1 }));
        }
        return (((kd_struct_EvOut){ .kd_kind = 2, .kd_val = 0 }));
    }
    if ((((kd_l).kd_kind != 1) || ((kd_r).kd_kind != 1))) {
        kd_Ck_fail(kd_self, 132, kd_pos);
        return (kd_none);
    }
    if ((kd_op == kd_OPC_BAND)) {
        return (((kd_struct_EvOut){ .kd_kind = 1, .kd_val = ((kd_l).kd_val & (kd_r).kd_val) }));
    }
    if ((kd_op == kd_OPC_BOR)) {
        return (((kd_struct_EvOut){ .kd_kind = 1, .kd_val = ((kd_l).kd_val | (kd_r).kd_val) }));
    }
    if ((kd_op == kd_OPC_BXOR)) {
        return (((kd_struct_EvOut){ .kd_kind = 1, .kd_val = ((kd_l).kd_val ^ (kd_r).kd_val) }));
    }
    int64_t kd_amt = ((kd_r).kd_val & 63);
    if ((kd_op == kd_OPC_SHL)) {
        return (((kd_struct_EvOut){ .kd_kind = 1, .kd_val = ((kd_l).kd_val << kd_amt) }));
    }
    return (((kd_struct_EvOut){ .kd_kind = 1, .kd_val = ((kd_l).kd_val >> kd_amt) }));
}

bool kd_Ck_is_flex(kd_struct_Ck* kd_self, int32_t kd_n) {
    if ((kd_n < 0)) {
        return (false);
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_INT)) {
        return (true);
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_UNARY) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val == kd_UOP_NEG))) {
        return (kd_Ck_is_flex(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a));
    }
    return (false);
}

int64_t kd_Ck_ck_expr(kd_struct_Ck* kd_self, int32_t kd_n, int64_t kd_expected) {
    if ((kd_Ck_failed(kd_self) || (kd_n < 0))) {
        return (kd_SY_NONE);
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    if ((kd_k == kd_ND_INT)) {
        if (((kd_expected != kd_SY_NONE) && kd_sy_is_int(kd_expected))) {
            return (kd_expected);
        }
        return (kd_SY_I64);
    }
    if ((kd_k == kd_ND_BOOL)) {
        return (kd_SY_BOOL);
    }
    if ((kd_k == kd_ND_STR)) {
        return (kd_Ck_slice_of(kd_self, kd_SY_U8));
    }
    if ((kd_k == kd_ND_IDENT)) {
        kd_struct_LkOut kd_lk = kd_Ck_lookup(kd_self, kd_Ck_cname(kd_self, kd_n));
        if ((kd_lk).kd_found) {
            return ((kd_lk).kd_ty);
        }
        kd_Ck_fail(kd_self, 100, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        return (kd_SY_NONE);
    }
    if ((kd_k == kd_ND_UNARY)) {
        return (kd_Ck_ck_unary(kd_self, kd_n, kd_expected));
    }
    if ((kd_k == kd_ND_BIN)) {
        return (kd_Ck_ck_binary(kd_self, kd_n, kd_expected));
    }
    if ((kd_k == kd_ND_CALL)) {
        return (kd_Ck_ck_call(kd_self, kd_n));
    }
    if ((kd_k == kd_ND_ALIT)) {
        return (kd_Ck_ck_alit(kd_self, kd_n));
    }
    if ((kd_k == kd_ND_SLIT)) {
        return (kd_Ck_ck_slit(kd_self, kd_n));
    }
    if ((kd_k == kd_ND_INDEX)) {
        return (kd_Ck_ck_index(kd_self, kd_n));
    }
    if ((kd_k == kd_ND_SLICEX)) {
        return (kd_Ck_ck_slicex(kd_self, kd_n));
    }
    if ((kd_k == kd_ND_FIELD)) {
        return (kd_Ck_ck_field(kd_self, kd_n));
    }
    if ((kd_k == kd_ND_BUILTIN)) {
        return (kd_Ck_ck_as(kd_self, kd_n));
    }
    if ((kd_k == kd_ND_COMPTIME)) {
        kd_struct_EvOut kd_v = kd_Ck_ev(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if (((kd_v).kd_kind == 0)) {
            return (kd_SY_NONE);
        }
        if (((kd_v).kd_kind == 1)) {
            if (((kd_expected != kd_SY_NONE) && kd_sy_is_int(kd_expected))) {
                return (kd_expected);
            }
            return (kd_SY_I64);
        }
        return (kd_SY_BOOL);
    }
    return (kd_SY_NONE);
}

int64_t kd_Ck_chain_len(kd_struct_Ck* kd_self, int32_t kd_head) {
    int64_t kd_cnt = 0;
    int32_t kd_e = kd_head;
    while ((kd_e >= 0)) {
        kd_cnt = kd_cnt + (1);
        kd_e = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_e)))).kd_next;
    }
    return (kd_cnt);
}

void kd_Ck_ck_int_at(kd_struct_Ck* kd_self, int32_t kd_n) {
    int64_t kd_t = kd_Ck_ck_expr(kd_self, kd_n, kd_SY_NONE);
    if (((kd_t != kd_SY_NONE) && (!kd_sy_is_int(kd_t)))) {
        kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_n)))).kd_off);
    }
}

bool kd_Ck_ck_is_place(kd_struct_Ck* kd_self, int32_t kd_n) {
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_n)))).kd_kind;
    return (((((kd_k == kd_ND_IDENT) || (kd_k == kd_ND_FIELD)) || (kd_k == kd_ND_INDEX)) || (kd_k == kd_ND_DEREF)));
}

int64_t kd_Ck_ck_alit(kd_struct_Ck* kd_self, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    int64_t kd_at = kd_Ck_resolve_ty(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
    int32_t kd_e = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
    if ((!kd_sy_is_arr(kd_at))) {
        while ((kd_e >= 0)) {
            kd_Ck_ck_expr(kd_self, kd_e, kd_SY_NONE);
            if (kd_Ck_failed(kd_self)) {
                return (kd_SY_NONE);
            }
            kd_e = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_e)))).kd_next;
        }
        return (kd_SY_NONE);
    }
    if ((kd_Ck_chain_len(kd_self, kd_e) != kd_Ck_arr_len_of(kd_self, kd_at))) {
        kd_Ck_fail(kd_self, 221, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        return (kd_SY_NONE);
    }
    int64_t kd_et = kd_Ck_arr_elem_of(kd_self, kd_at);
    while ((kd_e >= 0)) {
        int64_t kd_vt = kd_Ck_ck_expr(kd_self, kd_e, kd_et);
        if (((kd_vt != kd_SY_NONE) && (kd_vt != kd_et))) {
            kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_e)))).kd_off);
        }
        if (kd_Ck_failed(kd_self)) {
            return (kd_SY_NONE);
        }
        kd_e = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_e)))).kd_next;
    }
    return (kd_at);
}

int64_t kd_Ck_ck_index(kd_struct_Ck* kd_self, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    int64_t kd_bt = kd_Ck_ck_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, kd_SY_NONE);
    kd_Ck_ck_int_at(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
    if (kd_sy_is_arr(kd_bt)) {
        return (kd_Ck_arr_elem_of(kd_self, kd_bt));
    }
    if (kd_sy_is_slice(kd_bt)) {
        return (kd_Ck_slice_elem_of(kd_self, kd_bt));
    }
    if ((kd_bt == kd_SY_NONE)) {
        return (kd_SY_NONE);
    }
    kd_Ck_fail(kd_self, 220, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
    return (kd_SY_NONE);
}

int64_t kd_Ck_ck_slicex(kd_struct_Ck* kd_self, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    int64_t kd_bt = kd_Ck_ck_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, kd_SY_NONE);
    kd_Ck_ck_int_at(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
    kd_Ck_ck_int_at(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
    if (kd_sy_is_arr(kd_bt)) {
        if ((!kd_Ck_ck_is_place(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a))) {
            kd_Ck_fail(kd_self, 232, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        }
        return (kd_Ck_slice_of(kd_self, kd_Ck_arr_elem_of(kd_self, kd_bt)));
    }
    if (kd_sy_is_slice(kd_bt)) {
        return (kd_bt);
    }
    if ((kd_bt == kd_SY_NONE)) {
        return (kd_SY_NONE);
    }
    kd_Ck_fail(kd_self, 232, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
    return (kd_SY_NONE);
}

int64_t kd_Ck_ck_field(kd_struct_Ck* kd_self, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    int64_t kd_bt = kd_Ck_ck_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, kd_SY_NONE);
    if ((kd_bt == kd_SY_NONE)) {
        return (kd_SY_NONE);
    }
    if ((kd_str_eq(kd_Ck_cname(kd_self, kd_n), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"len", .len = 3 })) && (kd_sy_is_arr(kd_bt) || kd_sy_is_slice(kd_bt)))) {
        return (kd_SY_USIZE);
    }
    return (kd_Ck_field_type_of(kd_self, kd_bt, kd_Ck_cname(kd_self, kd_n), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off));
}

int64_t kd_Ck_field_type_of(kd_struct_Ck* kd_self, int64_t kd_base, kd_slice_uint8_t kd_fname, uintptr_t kd_pos) {
    if (kd_sy_is_struct(kd_base)) {
        int64_t kd_ft = kd_Ck_field_ty_of(kd_self, kd_sy_struct_id(kd_base), kd_fname);
        if ((kd_ft != kd_SY_NONE)) {
            return (kd_ft);
        }
        kd_Ck_fail(kd_self, 166, kd_pos);
        return (kd_SY_NONE);
    }
    kd_Ck_fail(kd_self, 165, kd_pos);
    return (kd_SY_NONE);
}

int64_t kd_Ck_ck_slit(kd_struct_Ck* kd_self, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    int64_t kd_sid = kd_Ck_struct_id_of_name(kd_self, kd_Ck_cname(kd_self, kd_n));
    if ((kd_sid < 0)) {
        kd_Ck_fail(kd_self, 163, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        return (kd_SY_NONE);
    }
    int32_t kd_fi = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
    while ((kd_fi >= 0)) {
        uintptr_t kd_fu = ((uintptr_t)(kd_fi));
        kd_slice_uint8_t kd_fname = kd_Ck_cname(kd_self, kd_fi);
        int64_t kd_ft = kd_Ck_field_ty_of(kd_self, kd_sid, kd_fname);
        if ((kd_ft == kd_SY_NONE)) {
            kd_Ck_fail(kd_self, 164, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_off);
            return (kd_sy_struct_of(kd_sid));
        }
        int32_t kd_prev = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        while (((kd_prev >= 0) && (kd_prev != kd_fi))) {
            if (kd_str_eq(kd_Ck_cname(kd_self, kd_prev), kd_fname)) {
                kd_Ck_fail(kd_self, 164, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_off);
                return (kd_sy_struct_of(kd_sid));
            }
            kd_prev = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_prev)))).kd_next;
        }
        int64_t kd_vt = kd_Ck_ck_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_a, kd_ft);
        if (((kd_vt != kd_SY_NONE) && (kd_vt != kd_ft))) {
            kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_a)))).kd_off);
        }
        if (kd_Ck_failed(kd_self)) {
            return (kd_sy_struct_of(kd_sid));
        }
        kd_fi = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_next;
    }
    uintptr_t kd_s = ((uintptr_t)(kd_sid));
    uintptr_t kd_f = kd_slice_uintptr_t_get((*(kd_self)).kd_st_fstart, kd_s);
    uintptr_t kd_end = (kd_f + kd_slice_uintptr_t_get((*(kd_self)).kd_st_fcount, kd_s));
    while ((kd_f < kd_end)) {
        kd_slice_uint8_t kd_dname = (( (kd_slice_uintptr_t_get((*(kd_self)).kd_fd_noff, kd_f)) < 0 || ((kd_slice_uintptr_t_get((*(kd_self)).kd_fd_noff, kd_f) + kd_slice_uintptr_t_get((*(kd_self)).kd_fd_nlen, kd_f))) < (kd_slice_uintptr_t_get((*(kd_self)).kd_fd_noff, kd_f)) || ((kd_slice_uintptr_t_get((*(kd_self)).kd_fd_noff, kd_f) + kd_slice_uintptr_t_get((*(kd_self)).kd_fd_nlen, kd_f))) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_slice_uintptr_t_get((*(kd_self)).kd_fd_noff, kd_f)), .len = ((kd_slice_uintptr_t_get((*(kd_self)).kd_fd_noff, kd_f) + kd_slice_uintptr_t_get((*(kd_self)).kd_fd_nlen, kd_f))) - (kd_slice_uintptr_t_get((*(kd_self)).kd_fd_noff, kd_f)) });
        bool kd_seen = false;
        int32_t kd_q = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        while ((kd_q >= 0)) {
            if (kd_str_eq(kd_Ck_cname(kd_self, kd_q), kd_dname)) {
                kd_seen = true;
            }
            kd_q = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_q)))).kd_next;
        }
        if ((!kd_seen)) {
            kd_Ck_fail(kd_self, 164, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return (kd_sy_struct_of(kd_sid));
        }
        kd_f = kd_f + (1);
    }
    return (kd_sy_struct_of(kd_sid));
}

int64_t kd_Ck_ck_as(kd_struct_Ck* kd_self, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    int32_t kd_a0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
    if ((kd_Ck_chain_len(kd_self, kd_a0) != 2)) {
        kd_Ck_fail(kd_self, 320, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        return (kd_SY_NONE);
    }
    int32_t kd_a1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_a0)))).kd_next;
    int64_t kd_target = kd_sy_from_name(kd_Ck_cname(kd_self, kd_a0));
    if ((!kd_sy_is_numeric(kd_target))) {
        kd_Ck_fail(kd_self, 321, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_a0)))).kd_off);
    }
    int64_t kd_vt = kd_Ck_ck_expr(kd_self, kd_a1, kd_SY_NONE);
    if (((kd_vt != kd_SY_NONE) && (!kd_sy_is_numeric(kd_vt)))) {
        kd_Ck_fail(kd_self, 321, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_a1)))).kd_off);
    }
    return (kd_target);
}

int64_t kd_Ck_ck_unary(kd_struct_Ck* kd_self, int32_t kd_n, int64_t kd_expected) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    int64_t kd_op = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val;
    if ((kd_op == kd_UOP_NEG)) {
        int64_t kd_t = kd_Ck_ck_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, kd_expected);
        if ((kd_t == kd_SY_NONE)) {
            return (kd_SY_NONE);
        }
        if ((kd_sy_is_int(kd_t) && kd_sy_is_signed(kd_t))) {
            return (kd_t);
        }
        kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        return (kd_SY_NONE);
    }
    if ((kd_op == kd_UOP_NOT)) {
        int64_t kd_t2 = kd_Ck_ck_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, kd_SY_BOOL);
        if ((kd_t2 == kd_SY_NONE)) {
            return (kd_SY_NONE);
        }
        if ((kd_t2 == kd_SY_BOOL)) {
            return (kd_SY_BOOL);
        }
        kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        return (kd_SY_NONE);
    }
    int64_t kd_exp3 = kd_SY_NONE;
    if (((kd_expected != kd_SY_NONE) && kd_sy_is_int(kd_expected))) {
        kd_exp3 = kd_expected;
    }
    int64_t kd_t3 = kd_Ck_ck_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, kd_exp3);
    if ((kd_t3 == kd_SY_NONE)) {
        return (kd_SY_NONE);
    }
    if (kd_sy_is_int(kd_t3)) {
        return (kd_t3);
    }
    kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
    return (kd_SY_NONE);
}

kd_struct_TyPair kd_Ck_ck_operands(kd_struct_Ck* kd_self, int32_t kd_l, int32_t kd_r, int64_t kd_expected) {
    if ((kd_expected != kd_SY_NONE)) {
        int64_t kd_lt0 = kd_Ck_ck_expr(kd_self, kd_l, kd_expected);
        int64_t kd_rt0 = kd_Ck_ck_expr(kd_self, kd_r, kd_expected);
        return (((kd_struct_TyPair){ .kd_lt = kd_lt0, .kd_rt = kd_rt0 }));
    }
    if ((!kd_Ck_is_flex(kd_self, kd_l))) {
        int64_t kd_lt1 = kd_Ck_ck_expr(kd_self, kd_l, kd_SY_NONE);
        int64_t kd_anchor1 = kd_SY_NONE;
        if (((kd_lt1 != kd_SY_NONE) && kd_sy_is_int(kd_lt1))) {
            kd_anchor1 = kd_lt1;
        }
        int64_t kd_rt1 = kd_Ck_ck_expr(kd_self, kd_r, kd_anchor1);
        return (((kd_struct_TyPair){ .kd_lt = kd_lt1, .kd_rt = kd_rt1 }));
    }
    if ((!kd_Ck_is_flex(kd_self, kd_r))) {
        int64_t kd_rt2 = kd_Ck_ck_expr(kd_self, kd_r, kd_SY_NONE);
        int64_t kd_anchor2 = kd_SY_NONE;
        if (((kd_rt2 != kd_SY_NONE) && kd_sy_is_int(kd_rt2))) {
            kd_anchor2 = kd_rt2;
        }
        int64_t kd_lt2 = kd_Ck_ck_expr(kd_self, kd_l, kd_anchor2);
        return (((kd_struct_TyPair){ .kd_lt = kd_lt2, .kd_rt = kd_rt2 }));
    }
    int64_t kd_lt3 = kd_Ck_ck_expr(kd_self, kd_l, kd_SY_I64);
    int64_t kd_rt3 = kd_Ck_ck_expr(kd_self, kd_r, kd_SY_I64);
    return (((kd_struct_TyPair){ .kd_lt = kd_lt3, .kd_rt = kd_rt3 }));
}

int64_t kd_Ck_ck_binary(kd_struct_Ck* kd_self, int32_t kd_n, int64_t kd_expected) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    int64_t kd_op = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val;
    int32_t kd_l = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
    int32_t kd_r = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
    uintptr_t kd_lu = ((uintptr_t)(kd_l));
    uintptr_t kd_ru = ((uintptr_t)(kd_r));
    if ((((((kd_op == kd_OPC_ADD) || (kd_op == kd_OPC_SUB)) || (kd_op == kd_OPC_MUL)) || (kd_op == kd_OPC_DIV)) || (kd_op == kd_OPC_REM))) {
        int64_t kd_exp = kd_SY_NONE;
        if (((kd_expected != kd_SY_NONE) && kd_sy_is_int(kd_expected))) {
            kd_exp = kd_expected;
        }
        kd_struct_TyPair kd_p = kd_Ck_ck_operands(kd_self, kd_l, kd_r, kd_exp);
        if ((((kd_p).kd_lt == kd_SY_NONE) || ((kd_p).kd_rt == kd_SY_NONE))) {
            return (kd_SY_NONE);
        }
        if ((!kd_sy_is_int((kd_p).kd_lt))) {
            kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_lu)).kd_off);
            return (kd_SY_NONE);
        }
        if ((!kd_sy_is_int((kd_p).kd_rt))) {
            kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ru)).kd_off);
            return (kd_SY_NONE);
        }
        if (((kd_p).kd_lt != (kd_p).kd_rt)) {
            kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return (kd_SY_NONE);
        }
        return ((kd_p).kd_lt);
    }
    if (((((((kd_op == kd_OPC_EQ) || (kd_op == kd_OPC_NE)) || (kd_op == kd_OPC_LT)) || (kd_op == kd_OPC_LE)) || (kd_op == kd_OPC_GT)) || (kd_op == kd_OPC_GE))) {
        kd_struct_TyPair kd_p2 = kd_Ck_ck_operands(kd_self, kd_l, kd_r, kd_SY_NONE);
        if ((((kd_p2).kd_lt == kd_SY_NONE) || ((kd_p2).kd_rt == kd_SY_NONE))) {
            return (kd_SY_NONE);
        }
        if ((kd_sy_is_struct((kd_p2).kd_lt) || kd_sy_is_struct((kd_p2).kd_rt))) {
            if (((kd_op == kd_OPC_EQ) || (kd_op == kd_OPC_NE))) {
                kd_Ck_fail(kd_self, 168, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            } else {
                kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            }
            return (kd_SY_NONE);
        }
        if ((((kd_p2).kd_lt == kd_SY_ALLOC) || ((kd_p2).kd_rt == kd_SY_ALLOC))) {
            kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return (kd_SY_NONE);
        }
        if ((kd_sy_is_aggregate((kd_p2).kd_lt) || kd_sy_is_aggregate((kd_p2).kd_rt))) {
            kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return (kd_SY_NONE);
        }
        if (((kd_p2).kd_lt != (kd_p2).kd_rt)) {
            kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return (kd_SY_NONE);
        }
        return (kd_SY_BOOL);
    }
    if (((kd_op == kd_OPC_AND) || (kd_op == kd_OPC_OR))) {
        int64_t kd_lt = kd_Ck_ck_expr(kd_self, kd_l, kd_SY_BOOL);
        int64_t kd_rt = kd_Ck_ck_expr(kd_self, kd_r, kd_SY_BOOL);
        if (((kd_lt == kd_SY_NONE) || (kd_rt == kd_SY_NONE))) {
            return (kd_SY_NONE);
        }
        bool kd_ok = true;
        if ((kd_lt != kd_SY_BOOL)) {
            kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_lu)).kd_off);
            kd_ok = false;
        }
        if ((kd_rt != kd_SY_BOOL)) {
            kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ru)).kd_off);
            kd_ok = false;
        }
        if (kd_ok) {
            return (kd_SY_BOOL);
        }
        return (kd_SY_NONE);
    }
    int64_t kd_exp4 = kd_SY_NONE;
    if (((kd_expected != kd_SY_NONE) && kd_sy_is_int(kd_expected))) {
        kd_exp4 = kd_expected;
    }
    kd_struct_TyPair kd_p3 = kd_Ck_ck_operands(kd_self, kd_l, kd_r, kd_exp4);
    if ((((kd_p3).kd_lt == kd_SY_NONE) || ((kd_p3).kd_rt == kd_SY_NONE))) {
        return (kd_SY_NONE);
    }
    if ((!kd_sy_is_int((kd_p3).kd_lt))) {
        kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_lu)).kd_off);
        return (kd_SY_NONE);
    }
    if ((!kd_sy_is_int((kd_p3).kd_rt))) {
        kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ru)).kd_off);
        return (kd_SY_NONE);
    }
    if (((kd_p3).kd_lt != (kd_p3).kd_rt)) {
        kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        return (kd_SY_NONE);
    }
    return ((kd_p3).kd_lt);
}

int64_t kd_Ck_ck_call(kd_struct_Ck* kd_self, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    kd_slice_uint8_t kd_callee = kd_Ck_cname(kd_self, kd_n);
    if (kd_str_eq(kd_callee, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"print", .len = 5 }))) {
        int64_t kd_cnt = kd_Ck_arg_count(kd_self, kd_n);
        if ((kd_cnt != 1)) {
            kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return (kd_SY_VOID);
        }
        int64_t kd_t = kd_Ck_ck_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, kd_SY_NONE);
        if ((kd_t != kd_SY_NONE)) {
            if (((!kd_sy_is_int(kd_t)) && (!kd_Ck_is_str(kd_self, kd_t)))) {
                kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a)))).kd_off);
            }
        }
        return (kd_SY_VOID);
    }
    if (kd_str_eq(kd_callee, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"expect", .len = 6 }))) {
        if ((!(*(kd_self)).kd_in_test)) {
            kd_Ck_fail(kd_self, 140, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return (kd_SY_VOID);
        }
        int64_t kd_cnt2 = kd_Ck_arg_count(kd_self, kd_n);
        if ((kd_cnt2 != 1)) {
            kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return (kd_SY_VOID);
        }
        int64_t kd_t2 = kd_Ck_ck_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, kd_SY_BOOL);
        if ((kd_t2 != kd_SY_NONE)) {
            if ((kd_t2 != kd_SY_BOOL)) {
                kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a)))).kd_off);
            }
        }
        return (kd_SY_VOID);
    }
    if (kd_str_eq(kd_callee, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"c_allocator", .len = 11 }))) {
        if ((kd_Ck_arg_count(kd_self, kd_n) != 0)) {
            kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        }
        return (kd_SY_ALLOC);
    }
    if (kd_str_eq(kd_callee, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"alloc", .len = 5 }))) {
        int32_t kd_a0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        if ((kd_Ck_arg_count(kd_self, kd_n) != 3)) {
            kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return (kd_SY_NONE);
        }
        int32_t kd_a1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_a0)))).kd_next;
        int32_t kd_a2 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_a1)))).kd_next;
        kd_Ck_ck_alloc_arg(kd_self, kd_a0);
        int64_t kd_nt = kd_Ck_ck_expr(kd_self, kd_a2, kd_SY_USIZE);
        if (((kd_nt != kd_SY_NONE) && (!kd_sy_is_int(kd_nt)))) {
            kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_a2)))).kd_off);
        }
        return (kd_Ck_slice_of(kd_self, kd_Ck_resolve_base(kd_self, kd_Ck_cname(kd_self, kd_a1))));
    }
    if (kd_str_eq(kd_callee, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"free", .len = 4 }))) {
        int32_t kd_f0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        if ((kd_Ck_arg_count(kd_self, kd_n) != 2)) {
            kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return (kd_SY_VOID);
        }
        int32_t kd_f1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_f0)))).kd_next;
        kd_Ck_ck_alloc_arg(kd_self, kd_f0);
        int64_t kd_st = kd_Ck_ck_expr(kd_self, kd_f1, kd_SY_NONE);
        if (((kd_st != kd_SY_NONE) && (!kd_sy_is_slice(kd_st)))) {
            kd_Ck_fail(kd_self, 242, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_f1)))).kd_off);
        }
        return (kd_SY_VOID);
    }
    int32_t kd_fnode = kd_Ck_fn_of(kd_self, kd_callee);
    if ((kd_fnode < 0)) {
        kd_Ck_fail(kd_self, 100, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        return (kd_SY_NONE);
    }
    uintptr_t kd_fu = ((uintptr_t)(kd_fnode));
    int64_t kd_pcount = 0;
    int32_t kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_a;
    while ((kd_p >= 0)) {
        kd_pcount = kd_pcount + (1);
        kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_p)))).kd_next;
    }
    int64_t kd_acount = kd_Ck_arg_count(kd_self, kd_n);
    int64_t kd_rett = kd_Ck_resolve_ty(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_b);
    if ((kd_acount != kd_pcount)) {
        kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        return (kd_rett);
    }
    int32_t kd_arg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
    int32_t kd_pp = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_a;
    while (((kd_arg >= 0) && (kd_pp >= 0))) {
        int64_t kd_pt = kd_Ck_resolve_ty(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_pp)))).kd_a);
        int64_t kd_at = kd_Ck_ck_expr(kd_self, kd_arg, kd_pt);
        if (((kd_at != kd_SY_NONE) && (kd_at != kd_pt))) {
            kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_arg)))).kd_off);
        }
        if (kd_Ck_failed(kd_self)) {
            return (kd_rett);
        }
        kd_arg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_arg)))).kd_next;
        kd_pp = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_pp)))).kd_next;
    }
    return (kd_rett);
}

int64_t kd_Ck_arg_count(kd_struct_Ck* kd_self, int32_t kd_n) {
    return (kd_Ck_chain_len(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_n)))).kd_a));
}

void kd_Ck_ck_alloc_arg(kd_struct_Ck* kd_self, int32_t kd_n) {
    int64_t kd_t = kd_Ck_ck_expr(kd_self, kd_n, kd_SY_ALLOC);
    if (((kd_t != kd_SY_NONE) && (kd_t != kd_SY_ALLOC))) {
        kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_n)))).kd_off);
    }
}

void kd_Ck_ck_cond(kd_struct_Ck* kd_self, int32_t kd_n) {
    int64_t kd_t = kd_Ck_ck_expr(kd_self, kd_n, kd_SY_BOOL);
    if (((kd_t != kd_SY_NONE) && (kd_t != kd_SY_BOOL))) {
        kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_n)))).kd_off);
    }
}

void kd_Ck_ck_block(kd_struct_Ck* kd_self, int32_t kd_n) {
    if ((kd_Ck_failed(kd_self) || (kd_n < 0))) {
        return;
    }
    kd_Ck_push_scope(kd_self);
    int32_t kd_s = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_n)))).kd_a;
    while ((kd_s >= 0)) {
        kd_Ck_ck_stmt(kd_self, kd_s);
        if (kd_Ck_failed(kd_self)) {
            break;
        }
        kd_s = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_s)))).kd_next;
    }
    kd_Ck_pop_scope(kd_self);
}

void kd_Ck_ck_compound(kd_struct_Ck* kd_self, int64_t kd_place_ty, int32_t kd_rhs, uintptr_t kd_stmt_off) {
    int64_t kd_exp = kd_SY_NONE;
    if (kd_sy_is_int(kd_place_ty)) {
        kd_exp = kd_place_ty;
    }
    int64_t kd_rt = kd_Ck_ck_expr(kd_self, kd_rhs, kd_exp);
    if (kd_Ck_failed(kd_self)) {
        return;
    }
    if ((!kd_sy_is_int(kd_place_ty))) {
        kd_Ck_fail(kd_self, 110, kd_stmt_off);
        return;
    }
    if ((kd_rt == kd_SY_NONE)) {
        return;
    }
    if ((!kd_sy_is_int(kd_rt))) {
        kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_rhs)))).kd_off);
        return;
    }
    if ((kd_rt != kd_place_ty)) {
        kd_Ck_fail(kd_self, 110, kd_stmt_off);
    }
}

kd_struct_RbOut kd_Ck_ck_index_base(kd_struct_Ck* kd_self, int32_t kd_n) {
    kd_struct_RbOut kd_none = ((kd_struct_RbOut){ .kd_ok = false, .kd_ty = kd_SY_NONE, .kd_mutable = false });
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_IDENT)) {
        kd_struct_LkOut kd_lk = kd_Ck_lookup(kd_self, kd_Ck_cname(kd_self, kd_n));
        if ((!(kd_lk).kd_found)) {
            kd_Ck_fail(kd_self, 100, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return (kd_none);
        }
        return (((kd_struct_RbOut){ .kd_ok = true, .kd_ty = (kd_lk).kd_ty, .kd_mutable = ((kd_lk).kd_m == kd_M_VAR) }));
    }
    if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_FIELD)) {
        kd_struct_RbOut kd_fb = kd_Ck_ck_index_base(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if ((!(kd_fb).kd_ok)) {
            return (kd_none);
        }
        int64_t kd_ft = kd_Ck_field_type_of(kd_self, (kd_fb).kd_ty, kd_Ck_cname(kd_self, kd_n), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        if ((kd_ft == kd_SY_NONE)) {
            return (kd_none);
        }
        return (((kd_struct_RbOut){ .kd_ok = true, .kd_ty = kd_ft, .kd_mutable = (kd_fb).kd_mutable }));
    }
    if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind != kd_ND_INDEX)) {
        return (kd_none);
    }
    kd_Ck_ck_int_at(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
    kd_struct_RbOut kd_inner = kd_Ck_ck_index_base(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
    if ((!(kd_inner).kd_ok)) {
        return (kd_none);
    }
    if (kd_sy_is_arr((kd_inner).kd_ty)) {
        return (((kd_struct_RbOut){ .kd_ok = true, .kd_ty = kd_Ck_arr_elem_of(kd_self, (kd_inner).kd_ty), .kd_mutable = (kd_inner).kd_mutable }));
    }
    if (kd_sy_is_slice((kd_inner).kd_ty)) {
        return (((kd_struct_RbOut){ .kd_ok = true, .kd_ty = kd_Ck_slice_elem_of(kd_self, (kd_inner).kd_ty), .kd_mutable = (kd_inner).kd_mutable }));
    }
    kd_Ck_fail(kd_self, 223, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
    return (kd_none);
}

int64_t kd_Ck_ck_place(kd_struct_Ck* kd_self, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    if ((kd_k == kd_ND_IDENT)) {
        kd_struct_LkOut kd_lk = kd_Ck_lookup(kd_self, kd_Ck_cname(kd_self, kd_n));
        if ((!(kd_lk).kd_found)) {
            kd_Ck_fail(kd_self, 100, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return (kd_SY_NONE);
        }
        if (((kd_lk).kd_m != kd_M_VAR)) {
            kd_Ck_fail(kd_self, 167, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        }
        return ((kd_lk).kd_ty);
    }
    if ((kd_k == kd_ND_FIELD)) {
        int64_t kd_bt = kd_Ck_ck_place(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if ((kd_bt == kd_SY_NONE)) {
            return (kd_SY_NONE);
        }
        return (kd_Ck_field_type_of(kd_self, kd_bt, kd_Ck_cname(kd_self, kd_n), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off));
    }
    kd_Ck_ck_int_at(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
    kd_struct_RbOut kd_b = kd_Ck_ck_index_base(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
    if ((!(kd_b).kd_ok)) {
        return (kd_SY_NONE);
    }
    if (kd_sy_is_arr((kd_b).kd_ty)) {
        if ((!(kd_b).kd_mutable)) {
            kd_Ck_fail(kd_self, 223, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        }
        return (kd_Ck_arr_elem_of(kd_self, (kd_b).kd_ty));
    }
    if (kd_sy_is_slice((kd_b).kd_ty)) {
        return (kd_Ck_slice_elem_of(kd_self, (kd_b).kd_ty));
    }
    kd_Ck_fail(kd_self, 223, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
    return (kd_SY_NONE);
}

void kd_Ck_ck_stmt(kd_struct_Ck* kd_self, int32_t kd_n) {
    if ((kd_Ck_failed(kd_self) || (kd_n < 0))) {
        return;
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    if ((kd_k == kd_ND_LET)) {
        int64_t kd_bind_ty = kd_SY_I64;
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a >= 0)) {
            int64_t kd_dt = kd_Ck_resolve_ty(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
            int64_t kd_vt = kd_Ck_ck_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b, kd_dt);
            if (((kd_vt != kd_SY_NONE) && (kd_dt != kd_vt))) {
                kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b)))).kd_off);
            }
            kd_bind_ty = kd_dt;
        } else {
            int64_t kd_vt2 = kd_Ck_ck_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b, kd_SY_NONE);
            if ((kd_vt2 != kd_SY_NONE)) {
                kd_bind_ty = kd_vt2;
            }
        }
        if (kd_Ck_failed(kd_self)) {
            return;
        }
        int64_t kd_m = kd_M_VAR;
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_CONST) != 0)) {
            kd_m = kd_M_CONST;
        }
        kd_Ck_define(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen, kd_bind_ty, kd_m);
        return;
    }
    if ((kd_k == kd_ND_ASSIGN)) {
        kd_struct_LkOut kd_lk = kd_Ck_lookup(kd_self, kd_Ck_cname(kd_self, kd_n));
        if ((!(kd_lk).kd_found)) {
            kd_Ck_fail(kd_self, 100, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return;
        }
        if (((kd_lk).kd_m != kd_M_VAR)) {
            kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return;
        }
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val >= 0)) {
            kd_Ck_ck_compound(kd_self, (kd_lk).kd_ty, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return;
        }
        int64_t kd_vt3 = kd_Ck_ck_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, (kd_lk).kd_ty);
        if (((kd_vt3 != kd_SY_NONE) && (kd_vt3 != (kd_lk).kd_ty))) {
            kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a)))).kd_off);
        }
        return;
    }
    if ((kd_k == kd_ND_PASSIGN)) {
        int32_t kd_pl = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        int64_t kd_pt = kd_Ck_ck_place(kd_self, kd_pl);
        if (kd_Ck_failed(kd_self)) {
            return;
        }
        if ((kd_pt == kd_SY_NONE)) {
            kd_Ck_ck_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b, kd_SY_NONE);
            return;
        }
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val >= 0)) {
            kd_Ck_ck_compound(kd_self, kd_pt, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_pl)))).kd_off);
            return;
        }
        int64_t kd_pv = kd_Ck_ck_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b, kd_pt);
        if (((kd_pv != kd_SY_NONE) && (kd_pv != kd_pt))) {
            kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b)))).kd_off);
        }
        return;
    }
    if ((kd_k == kd_ND_RETURN)) {
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a >= 0)) {
            if (((*(kd_self)).kd_ret_ty == kd_SY_VOID)) {
                kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
                return;
            }
            int64_t kd_vt4 = kd_Ck_ck_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, (*(kd_self)).kd_ret_ty);
            if (((kd_vt4 != kd_SY_NONE) && (kd_vt4 != (*(kd_self)).kd_ret_ty))) {
                kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a)))).kd_off);
            }
        } else {
            if (((*(kd_self)).kd_ret_ty != kd_SY_VOID)) {
                kd_Ck_fail(kd_self, 110, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            }
        }
        return;
    }
    if ((kd_k == kd_ND_IF)) {
        kd_Ck_ck_cond(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if (kd_Ck_failed(kd_self)) {
            return;
        }
        kd_Ck_ck_block(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        if (kd_Ck_failed(kd_self)) {
            return;
        }
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c >= 0)) {
            kd_Ck_ck_stmt(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
        }
        return;
    }
    if ((kd_k == kd_ND_WHILE)) {
        kd_Ck_ck_cond(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if (kd_Ck_failed(kd_self)) {
            return;
        }
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b >= 0)) {
            kd_Ck_ck_stmt(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
            if (kd_Ck_failed(kd_self)) {
                return;
            }
        }
        {
            int64_t *__kd_pl0 = (&((*(kd_self)).kd_loop_depth));
            *__kd_pl0 = *__kd_pl0 + (1);
        }
        kd_Ck_ck_block(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
        {
            int64_t *__kd_pl1 = (&((*(kd_self)).kd_loop_depth));
            *__kd_pl1 = *__kd_pl1 - (1);
        }
        return;
    }
    if (((kd_k == kd_ND_BREAK) || (kd_k == kd_ND_CONTINUE))) {
        if (((*(kd_self)).kd_loop_depth == 0)) {
            kd_Ck_fail(kd_self, 120, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        }
        return;
    }
    if ((kd_k == kd_ND_DEFER)) {
        kd_Ck_ck_stmt(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_BLOCK)) {
        kd_Ck_ck_block(kd_self, kd_n);
        return;
    }
    kd_Ck_ck_expr(kd_self, kd_n, kd_SY_NONE);
}

void kd_Ck_ck_func(kd_struct_Ck* kd_self, int32_t kd_fnode) {
    uintptr_t kd_u = ((uintptr_t)(kd_fnode));
    ((*(kd_self)).kd_ret_ty) = (kd_Ck_resolve_ty(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b));
    ((*(kd_self)).kd_in_test) = (false);
    ((*(kd_self)).kd_loop_depth) = (0);
    kd_Ck_push_scope(kd_self);
    int32_t kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
    while ((kd_p >= 0)) {
        uintptr_t kd_pu = ((uintptr_t)(kd_p));
        int64_t kd_pt = kd_Ck_resolve_ty(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_a);
        kd_Ck_define(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xlen, kd_pt, kd_M_PARAM);
        kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_next;
    }
    kd_Ck_ck_block(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
    kd_Ck_pop_scope(kd_self);
}

void kd_Ck_ck_test(kd_struct_Ck* kd_self, int32_t kd_tnode) {
    uintptr_t kd_u = ((uintptr_t)(kd_tnode));
    ((*(kd_self)).kd_ret_ty) = (kd_SY_VOID);
    ((*(kd_self)).kd_in_test) = (true);
    ((*(kd_self)).kd_loop_depth) = (0);
    kd_Ck_ck_block(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
    ((*(kd_self)).kd_in_test) = (false);
}

kd_struct_Det kd_Det_init(kd_slice_uint8_t kd_src, kd_slice_struct_Node kd_nodes, int32_t kd_root) {
    return (((kd_struct_Det){ .kd_src = kd_src, .kd_nodes = kd_nodes, .kd_found = false, .kd_word = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"", .len = 0 }), .kd_pos = 0, .kd_droot = kd_root, .kd_dfn = (0 - 1), .kd_dmeth = false, .kd_dctor = (0 - 1), .kd_dself = false }));
}

kd_slice_uint8_t kd_Det_dt_name(kd_struct_Det* kd_self, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_THIS) != 0)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"Self", .len = 4 }));
    }
    return ((( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) }));
}

bool kd_Det_is_type_param(kd_struct_Det* kd_self, kd_slice_uint8_t kd_name) {
    if ((((*(kd_self)).kd_dfn >= 0) && (!(*(kd_self)).kd_dmeth))) {
        int32_t kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)((*(kd_self)).kd_dfn)))).kd_a;
        while ((kd_p >= 0)) {
            uintptr_t kd_pu = ((uintptr_t)(kd_p));
            if (((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_flags & kd_F_COMPTIME) != 0) && kd_es_ty_is_type_kw((*(kd_self)).kd_src, (*(kd_self)).kd_nodes, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_a))) {
                if (kd_str_eq((( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff) }), kd_name)) {
                    return (true);
                }
            }
            kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_next;
        }
    }
    if (((*(kd_self)).kd_dctor >= 0)) {
        int32_t kd_cp = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)((*(kd_self)).kd_dctor)))).kd_a;
        while ((kd_cp >= 0)) {
            uintptr_t kd_cpu = ((uintptr_t)(kd_cp));
            if (((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_cpu)).kd_flags & kd_F_COMPTIME) != 0) && kd_es_ty_is_type_kw((*(kd_self)).kd_src, (*(kd_self)).kd_nodes, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_cpu)).kd_a))) {
                if (kd_str_eq((( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_cpu)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_cpu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_cpu)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_cpu)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_cpu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_cpu)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_cpu)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_cpu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_cpu)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_cpu)).kd_xoff) }), kd_name)) {
                    return (true);
                }
            }
            kd_cp = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_cpu)).kd_next;
        }
    }
    return (false);
}

int32_t kd_Det_tc_node_of(kd_struct_Det* kd_self, kd_slice_uint8_t kd_name) {
    int32_t kd_cur = (*(kd_self)).kd_droot;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u = ((uintptr_t)(kd_cur));
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_FN) && kd_es_ty_is_type_kw((*(kd_self)).kd_src, (*(kd_self)).kd_nodes, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b))) {
            if (kd_str_eq((( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) }), kd_name)) {
                return (kd_cur);
            }
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_next;
    }
    return ((0 - 1));
}

bool kd_Det_is_alias_name(kd_struct_Det* kd_self, kd_slice_uint8_t kd_name) {
    int32_t kd_cur = (*(kd_self)).kd_droot;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u = ((uintptr_t)(kd_cur));
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_CONST) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b >= 0))) {
            uintptr_t kd_bu = ((uintptr_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b));
            if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bu)).kd_kind == kd_ND_CALL)) {
                if ((kd_Det_tc_node_of(kd_self, (( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bu)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bu)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bu)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bu)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bu)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bu)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bu)).kd_xoff) })) >= 0)) {
                    if (kd_str_eq((( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) }), kd_name)) {
                        return (true);
                    }
                }
            }
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_next;
    }
    return (false);
}

bool kd_Det_base_name_ok(kd_struct_Det* kd_self, kd_slice_uint8_t kd_name) {
    if ((kd_et_from_name(kd_name) != kd_ET_NONE)) {
        return (true);
    }
    if (kd_Det_is_struct_name(kd_self, kd_name)) {
        return (true);
    }
    if (kd_Det_is_type_param(kd_self, kd_name)) {
        return (true);
    }
    if (kd_Det_is_alias_name(kd_self, kd_name)) {
        return (true);
    }
    if (((*(kd_self)).kd_dself && kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"Self", .len = 4 })))) {
        return (true);
    }
    return (false);
}

bool kd_Det_elem_name_ok(kd_struct_Det* kd_self, kd_slice_uint8_t kd_name) {
    int64_t kd_e = kd_et_from_name(kd_name);
    if ((kd_e != kd_ET_NONE)) {
        return (kd_et_is_slice_elem(kd_e));
    }
    if (kd_Det_is_struct_name(kd_self, kd_name)) {
        return (true);
    }
    if (kd_Det_is_type_param(kd_self, kd_name)) {
        return (true);
    }
    if (kd_Det_is_alias_name(kd_self, kd_name)) {
        return (true);
    }
    if (((*(kd_self)).kd_dself && kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"Self", .len = 4 })))) {
        return (true);
    }
    return (false);
}

void kd_Det_check_app(kd_struct_Det* kd_self, int32_t kd_n) {
    if ((*(kd_self)).kd_found) {
        return;
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    if ((kd_Det_tc_node_of(kd_self, kd_Det_dt_name(kd_self, kd_n)) < 0)) {
        kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"type-form", .len = 9 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        return;
    }
    int32_t kd_arg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
    while ((kd_arg >= 0)) {
        if ((*(kd_self)).kd_found) {
            return;
        }
        uintptr_t kd_au = ((uintptr_t)(kd_arg));
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_flags & kd_F_APP) != 0)) {
            kd_Det_check_app(kd_self, kd_arg);
        } else if ((!kd_Det_base_name_ok(kd_self, kd_Det_dt_name(kd_self, kd_arg)))) {
            kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"type-name", .len = 9 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_off);
            return;
        }
        kd_arg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_next;
    }
}

bool kd_Det_is_value_param(kd_struct_Det* kd_self, kd_slice_uint8_t kd_name) {
    if ((((*(kd_self)).kd_dfn < 0) || (*(kd_self)).kd_dmeth)) {
        return (false);
    }
    int32_t kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)((*(kd_self)).kd_dfn)))).kd_a;
    while ((kd_p >= 0)) {
        uintptr_t kd_pu = ((uintptr_t)(kd_p));
        if (((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_flags & kd_F_COMPTIME) != 0) && (!kd_es_ty_is_type_kw((*(kd_self)).kd_src, (*(kd_self)).kd_nodes, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_a)))) {
            if (kd_str_eq((( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff) }), kd_name)) {
                return (true);
            }
        }
        kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_next;
    }
    return (false);
}

int32_t kd_Det_gf_node_of(kd_struct_Det* kd_self, kd_slice_uint8_t kd_name) {
    int32_t kd_cur = (*(kd_self)).kd_droot;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u = ((uintptr_t)(kd_cur));
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_FN) && (!kd_es_ty_is_type_kw((*(kd_self)).kd_src, (*(kd_self)).kd_nodes, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b)))) {
            bool kd_has_ct = false;
            int32_t kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            while ((kd_p >= 0)) {
                if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_p)))).kd_flags & kd_F_COMPTIME) != 0)) {
                    kd_has_ct = true;
                }
                kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_p)))).kd_next;
            }
            if ((kd_has_ct && kd_str_eq((( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) }), kd_name))) {
                return (kd_cur);
            }
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_next;
    }
    return ((0 - 1));
}

bool kd_Det_is_struct_name(kd_struct_Det* kd_self, kd_slice_uint8_t kd_name) {
    int32_t kd_cur = (*(kd_self)).kd_droot;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u = ((uintptr_t)(kd_cur));
        if (((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_STRUCT) || ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_ENUM)) || ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_UNION))) {
            if (kd_str_eq((( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) }), kd_name)) {
                return (true);
            }
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_next;
    }
    return (false);
}

void kd_Det_hit(kd_struct_Det* kd_self, kd_slice_uint8_t kd_word, uintptr_t kd_pos) {
    if ((*(kd_self)).kd_found) {
        return;
    }
    ((*(kd_self)).kd_found) = (true);
    ((*(kd_self)).kd_word) = (kd_word);
    ((*(kd_self)).kd_pos) = (kd_pos);
}

void kd_Det_check_type(kd_struct_Det* kd_self, int32_t kd_n) {
    if (((*(kd_self)).kd_found || (kd_n < 0))) {
        return;
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    int64_t kd_fl = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags;
    if (((kd_fl & kd_F_ARRPARAM) != 0)) {
        if ((!kd_Det_is_value_param(kd_self, (( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_yoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_yoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_ylen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_yoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_yoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_ylen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_yoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_yoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_ylen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_yoff) })))) {
            kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"type-form", .len = 9 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
            return;
        }
        if (((kd_fl & kd_F_APP) != 0)) {
            kd_Det_check_app(kd_self, kd_n);
            return;
        }
        if ((!kd_Det_elem_name_ok(kd_self, kd_Det_dt_name(kd_self, kd_n)))) {
            kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"type-name", .len = 9 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        }
        return;
    }
    if (((kd_fl & kd_F_ESETTHIS) != 0)) {
        kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"type-form", .len = 9 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        return;
    }
    if (((kd_fl & kd_F_APP) != 0)) {
        kd_Det_check_app(kd_self, kd_n);
        return;
    }
    if (((kd_fl & kd_F_OPT) != 0)) {
        if ((!kd_Det_base_name_ok(kd_self, kd_Det_dt_name(kd_self, kd_n)))) {
            kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"type-name", .len = 9 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        }
        return;
    }
    if (((kd_fl & kd_F_ERR) != 0)) {
        if ((!kd_Det_base_name_ok(kd_self, kd_Det_dt_name(kd_self, kd_n)))) {
            kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"type-name", .len = 9 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        }
        return;
    }
    if (((kd_fl & kd_F_PTR) != 0)) {
        if ((!kd_Det_base_name_ok(kd_self, kd_Det_dt_name(kd_self, kd_n)))) {
            kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"type-name", .len = 9 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        }
        return;
    }
    if ((((kd_fl & kd_F_ARRLIT) != 0) || ((kd_fl & kd_F_SLICE) != 0))) {
        if ((!kd_Det_elem_name_ok(kd_self, kd_Det_dt_name(kd_self, kd_n)))) {
            kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"type-name", .len = 9 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
        }
        return;
    }
    if ((!kd_Det_base_name_ok(kd_self, kd_Det_dt_name(kd_self, kd_n)))) {
        kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"type-name", .len = 9 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off);
    }
}

bool kd_Det_place_rooted_in_name(kd_struct_Det* kd_self, int32_t kd_n) {
    if ((kd_n < 0)) {
        return (false);
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    if ((kd_k == kd_ND_IDENT)) {
        return (true);
    }
    if ((kd_k == kd_ND_DEREF)) {
        return (true);
    }
    if (((kd_k == kd_ND_FIELD) || (kd_k == kd_ND_INDEX))) {
        return (kd_Det_place_rooted_in_name(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a));
    }
    return (false);
}

void kd_Det_check_place(kd_struct_Det* kd_self, int32_t kd_n) {
    if (((*(kd_self)).kd_found || (kd_n < 0))) {
        return;
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    if ((kd_k == kd_ND_INDEX)) {
        kd_Det_check_place(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        return;
    }
    if ((kd_k == kd_ND_FIELD)) {
        kd_Det_check_place(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_DEREF)) {
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
}

void kd_Det_check_expr_list(kd_struct_Det* kd_self, int32_t kd_head) {
    int32_t kd_cur = kd_head;
    while ((kd_cur >= 0)) {
        if ((*(kd_self)).kd_found) {
            return;
        }
        kd_Det_check_expr(kd_self, kd_cur);
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_cur)))).kd_next;
    }
}

void kd_Det_check_expr(kd_struct_Det* kd_self, int32_t kd_n) {
    if (((*(kd_self)).kd_found || (kd_n < 0))) {
        return;
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    uintptr_t kd_off = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off;
    if ((((kd_k == kd_ND_INT) || (kd_k == kd_ND_BOOL)) || (kd_k == kd_ND_IDENT))) {
        return;
    }
    if ((kd_k == kd_ND_UNARY)) {
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_BIN)) {
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        return;
    }
    if ((kd_k == kd_ND_CALL)) {
        kd_slice_uint8_t kd_callee = (( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) });
        if (kd_str_eq(kd_callee, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"alloc", .len = 5 }))) {
            int32_t kd_a0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            int32_t kd_a1 = (0 - 1);
            int32_t kd_a2 = (0 - 1);
            int32_t kd_a3 = (0 - 1);
            if ((kd_a0 >= 0)) {
                kd_a1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_a0)))).kd_next;
            }
            if ((kd_a1 >= 0)) {
                kd_a2 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_a1)))).kd_next;
            }
            if ((kd_a2 >= 0)) {
                kd_a3 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_a2)))).kd_next;
            }
            bool kd_shaped = ((kd_a2 >= 0) && (kd_a3 < 0));
            if (kd_shaped) {
                uintptr_t kd_eu = ((uintptr_t)(kd_a1));
                if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_eu)).kd_kind != kd_ND_IDENT)) {
                    kd_shaped = false;
                }
                if (kd_shaped) {
                    kd_slice_uint8_t kd_ename = (( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_eu)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_eu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_eu)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_eu)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_eu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_eu)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_eu)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_eu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_eu)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_eu)).kd_xoff) });
                    if ((!kd_Det_elem_name_ok(kd_self, kd_ename))) {
                        kd_shaped = false;
                    }
                }
            }
            if ((!kd_shaped)) {
                kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"builtin-call", .len = 12 }), kd_off);
                return;
            }
            kd_Det_check_expr_list(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
            return;
        }
        int32_t kd_tcn = kd_Det_tc_node_of(kd_self, kd_callee);
        if ((kd_tcn >= 0)) {
            int32_t kd_targ = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            while ((kd_targ >= 0)) {
                if ((*(kd_self)).kd_found) {
                    return;
                }
                uintptr_t kd_tau = ((uintptr_t)(kd_targ));
                if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_tau)).kd_kind == kd_ND_IDENT)) {
                    kd_slice_uint8_t kd_tn4 = (( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_tau)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_tau)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_tau)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_tau)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_tau)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_tau)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_tau)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_tau)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_tau)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_tau)).kd_xoff) });
                    if ((!kd_Det_base_name_ok(kd_self, kd_tn4))) {
                        kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"type-name", .len = 9 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_tau)).kd_off);
                        return;
                    }
                } else {
                    kd_Det_check_expr(kd_self, kd_targ);
                }
                kd_targ = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_tau)).kd_next;
            }
            return;
        }
        int32_t kd_gfn = kd_Det_gf_node_of(kd_self, kd_callee);
        if ((kd_gfn >= 0)) {
            int32_t kd_gp = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_gfn)))).kd_a;
            int32_t kd_garg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            while ((kd_gp >= 0)) {
                if ((*(kd_self)).kd_found) {
                    return;
                }
                uintptr_t kd_gpu = ((uintptr_t)(kd_gp));
                if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_gpu)).kd_flags & kd_F_COMPTIME) != 0)) {
                    if ((kd_garg < 0)) {
                        break;
                    }
                    if (kd_es_ty_is_type_kw((*(kd_self)).kd_src, (*(kd_self)).kd_nodes, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_gpu)).kd_a)) {
                        uintptr_t kd_gau = ((uintptr_t)(kd_garg));
                        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_gau)).kd_kind == kd_ND_IDENT)) {
                            kd_slice_uint8_t kd_tn2 = (( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_gau)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_gau)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_gau)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_gau)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_gau)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_gau)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_gau)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_gau)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_gau)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_gau)).kd_xoff) });
                            if ((!kd_Det_base_name_ok(kd_self, kd_tn2))) {
                                kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"type-name", .len = 9 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_gau)).kd_off);
                                return;
                            }
                        } else {
                            kd_Det_check_expr(kd_self, kd_garg);
                        }
                    } else {
                        kd_Det_check_expr(kd_self, kd_garg);
                    }
                    kd_garg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_garg)))).kd_next;
                }
                kd_gp = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_gpu)).kd_next;
            }
            while ((kd_garg >= 0)) {
                if ((*(kd_self)).kd_found) {
                    return;
                }
                kd_Det_check_expr(kd_self, kd_garg);
                kd_garg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_garg)))).kd_next;
            }
            return;
        }
        kd_Det_check_expr_list(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_COMPTIME)) {
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_STR)) {
        return;
    }
    if ((kd_k == kd_ND_FIELD)) {
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_INDEX)) {
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        return;
    }
    if ((kd_k == kd_ND_BUILTIN)) {
        kd_slice_uint8_t kd_bname = (( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) });
        if (kd_str_eq(kd_bname, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"intFromEnum", .len = 11 }))) {
            int32_t kd_i0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            if (((kd_i0 >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_i0)))).kd_next < 0))) {
                kd_Det_check_expr(kd_self, kd_i0);
                return;
            }
        }
        if (kd_str_eq(kd_bname, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"enumFromInt", .len = 11 }))) {
            int32_t kd_e0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            int32_t kd_e1 = (0 - 1);
            int32_t kd_e2 = (0 - 1);
            if ((kd_e0 >= 0)) {
                kd_e1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_e0)))).kd_next;
            }
            if ((kd_e1 >= 0)) {
                kd_e2 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_e1)))).kd_next;
            }
            if (((((kd_e0 >= 0) && (kd_e1 >= 0)) && (kd_e2 < 0)) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_e0)))).kd_kind == kd_ND_IDENT))) {
                kd_Det_check_expr(kd_self, kd_e1);
                return;
            }
        }
        if (kd_str_eq(kd_bname, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"as", .len = 2 }))) {
            int32_t kd_b0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            int32_t kd_b1 = (0 - 1);
            int32_t kd_b2 = (0 - 1);
            if ((kd_b0 >= 0)) {
                kd_b1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_b0)))).kd_next;
            }
            if ((kd_b1 >= 0)) {
                kd_b2 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_b1)))).kd_next;
            }
            bool kd_shaped2 = ((kd_b1 >= 0) && (kd_b2 < 0));
            if ((kd_shaped2 && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_b0)))).kd_kind != kd_ND_IDENT))) {
                kd_shaped2 = false;
            }
            if (kd_shaped2) {
                kd_slice_uint8_t kd_tname = (( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_b0)))).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_b0)))).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_b0)))).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_b0)))).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_b0)))).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_b0)))).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_b0)))).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_b0)))).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_b0)))).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_b0)))).kd_xoff) });
                if (((kd_et_from_name(kd_tname) == kd_ET_NONE) && (!kd_Det_is_type_param(kd_self, kd_tname)))) {
                    kd_shaped2 = false;
                }
            }
            if (kd_shaped2) {
                kd_Det_check_expr(kd_self, kd_b1);
                return;
            }
        }
        if ((kd_str_eq(kd_bname, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"sizeOf", .len = 6 })) || kd_str_eq(kd_bname, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"typeName", .len = 8 })))) {
            int32_t kd_s0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            if ((((kd_s0 >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_s0)))).kd_next < 0)) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_s0)))).kd_kind == kd_ND_IDENT))) {
                if (kd_Det_base_name_ok(kd_self, kd_Det_dt_name(kd_self, kd_s0))) {
                    return;
                }
            }
            kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"builtin", .len = 7 }), kd_off);
            return;
        }
        if ((kd_str_eq(kd_bname, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"panic", .len = 5 })) || kd_str_eq(kd_bname, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"readLine", .len = 8 })))) {
            int32_t kd_p0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            if (((kd_p0 >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_p0)))).kd_next < 0))) {
                kd_Det_check_expr(kd_self, kd_p0);
                return;
            }
            kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"builtin", .len = 7 }), kd_off);
            return;
        }
        if ((((kd_str_eq(kd_bname, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"readFile", .len = 8 })) || kd_str_eq(kd_bname, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"writeFile", .len = 9 }))) || kd_str_eq(kd_bname, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"appendFile", .len = 10 }))) || kd_str_eq(kd_bname, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"arg", .len = 3 })))) {
            int32_t kd_q0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            int32_t kd_q1 = (0 - 1);
            int32_t kd_q2 = (0 - 1);
            if ((kd_q0 >= 0)) {
                kd_q1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_q0)))).kd_next;
            }
            if ((kd_q1 >= 0)) {
                kd_q2 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_q1)))).kd_next;
            }
            if ((((kd_q0 >= 0) && (kd_q1 >= 0)) && (kd_q2 < 0))) {
                kd_Det_check_expr(kd_self, kd_q0);
                kd_Det_check_expr(kd_self, kd_q1);
                return;
            }
            kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"builtin", .len = 7 }), kd_off);
            return;
        }
        if (kd_str_eq(kd_bname, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"argc", .len = 4 }))) {
            if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a < 0)) {
                return;
            }
            kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"builtin", .len = 7 }), kd_off);
            return;
        }
        kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"builtin", .len = 7 }), kd_off);
        return;
    }
    if ((kd_k == kd_ND_FLOAT)) {
        return;
    }
    if ((kd_k == kd_ND_SLIT)) {
        int32_t kd_fcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        while ((kd_fcur >= 0)) {
            if ((*(kd_self)).kd_found) {
                return;
            }
            kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_fcur)))).kd_a);
            kd_fcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_fcur)))).kd_next;
        }
        return;
    }
    if ((kd_k == kd_ND_STRUCTTYPE)) {
        kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"struct-type", .len = 11 }), kd_off);
        return;
    }
    if ((kd_k == kd_ND_MCALL)) {
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Det_check_expr_list(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        return;
    }
    if ((kd_k == kd_ND_NULL)) {
        return;
    }
    if ((kd_k == kd_ND_ORELSE)) {
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        return;
    }
    if ((kd_k == kd_ND_UNWRAP)) {
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_ERRLIT)) {
        return;
    }
    if ((kd_k == kd_ND_ENUMLIT)) {
        return;
    }
    if ((kd_k == kd_ND_ALIT)) {
        kd_Det_check_type(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Det_check_expr_list(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        return;
    }
    if ((kd_k == kd_ND_SLICEX)) {
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
        return;
    }
    if ((kd_k == kd_ND_ADDROF)) {
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_DEREF)) {
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_TRY)) {
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_CATCH)) {
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        return;
    }
    if ((kd_k == kd_ND_UNREACHABLE)) {
        return;
    }
    kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"bad-expr", .len = 8 }), kd_off);
}

void kd_Det_check_block(kd_struct_Det* kd_self, int32_t kd_n) {
    if (((*(kd_self)).kd_found || (kd_n < 0))) {
        return;
    }
    int32_t kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_n)))).kd_a;
    while ((kd_cur >= 0)) {
        if ((*(kd_self)).kd_found) {
            return;
        }
        kd_Det_check_stmt(kd_self, kd_cur);
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_cur)))).kd_next;
    }
}

void kd_Det_check_stmt(kd_struct_Det* kd_self, int32_t kd_n) {
    if (((*(kd_self)).kd_found || (kd_n < 0))) {
        return;
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    int64_t kd_fl = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags;
    uintptr_t kd_off = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off;
    if ((kd_k == kd_ND_LET)) {
        kd_Det_check_type(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        return;
    }
    if ((kd_k == kd_ND_ASSIGN)) {
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_PASSIGN)) {
        if ((!kd_Det_place_rooted_in_name(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a))) {
            kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"place-assign", .len = 12 }), kd_off);
            return;
        }
        kd_Det_check_place(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        return;
    }
    if ((kd_k == kd_ND_RETURN)) {
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_IF)) {
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Det_check_block(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        kd_Det_check_stmt(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
        return;
    }
    if ((kd_k == kd_ND_WHILE)) {
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Det_check_stmt(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        kd_Det_check_block(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
        return;
    }
    if ((kd_k == kd_ND_FOR)) {
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Det_check_block(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        return;
    }
    if (((kd_k == kd_ND_BREAK) || (kd_k == kd_ND_CONTINUE))) {
        return;
    }
    if ((kd_k == kd_ND_DEFER)) {
        kd_Det_check_stmt(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_ERRDEFER)) {
        kd_Det_check_stmt(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_BLOCK)) {
        kd_Det_check_block(kd_self, kd_n);
        return;
    }
    if ((kd_k == kd_ND_SWITCH)) {
        kd_Det_check_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        int32_t kd_swa = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
        while ((kd_swa >= 0)) {
            if ((*(kd_self)).kd_found) {
                return;
            }
            uintptr_t kd_swu = ((uintptr_t)(kd_swa));
            int32_t kd_swl = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_swu)).kd_a;
            while ((kd_swl >= 0)) {
                if ((*(kd_self)).kd_found) {
                    return;
                }
                kd_Det_check_expr(kd_self, kd_swl);
                kd_swl = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_swl)))).kd_next;
            }
            kd_Det_check_block(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_swu)).kd_c);
            kd_swa = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_swu)).kd_next;
        }
        kd_Det_check_block(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
        return;
    }
    kd_Det_check_expr(kd_self, kd_n);
}

void kd_Det_check_fn(kd_struct_Det* kd_self, int32_t kd_n, bool kd_method) {
    if ((*(kd_self)).kd_found) {
        return;
    }
    ((*(kd_self)).kd_dfn) = (kd_n);
    ((*(kd_self)).kd_dmeth) = (kd_method);
    ((*(kd_self)).kd_dself) = (kd_method);
    kd_Det_check_fn_inner(kd_self, kd_n, kd_method);
    ((*(kd_self)).kd_dfn) = ((0 - 1));
    ((*(kd_self)).kd_dmeth) = (false);
    ((*(kd_self)).kd_dself) = (false);
}

void kd_Det_check_ctor(kd_struct_Det* kd_self, int32_t kd_n) {
    if ((*(kd_self)).kd_found) {
        return;
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    int32_t kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
    while ((kd_p >= 0)) {
        if ((*(kd_self)).kd_found) {
            return;
        }
        uintptr_t kd_pu = ((uintptr_t)(kd_p));
        if (((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_flags & kd_F_COMPTIME) == 0) || (!kd_es_ty_is_type_kw((*(kd_self)).kd_src, (*(kd_self)).kd_nodes, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_a)))) {
            kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"generic-param", .len = 13 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_off);
            return;
        }
        kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_next;
    }
    ((*(kd_self)).kd_dctor) = (kd_n);
    int32_t kd_body = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c;
    int32_t kd_s0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_body)))).kd_a;
    int32_t kd_stn = (0 - 1);
    if ((((kd_s0 >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_s0)))).kd_next < 0)) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_s0)))).kd_kind == kd_ND_RETURN))) {
        kd_stn = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_s0)))).kd_a;
    }
    if (((kd_stn >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_stn)))).kd_kind == kd_ND_STRUCTTYPE))) {
        int32_t kd_fcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_stn)))).kd_a;
        while (((kd_fcur >= 0) && (!(*(kd_self)).kd_found))) {
            kd_Det_check_type(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_fcur)))).kd_a);
            kd_fcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_fcur)))).kd_next;
        }
        int32_t kd_mcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_stn)))).kd_b;
        while (((kd_mcur >= 0) && (!(*(kd_self)).kd_found))) {
            kd_Det_check_fn(kd_self, kd_mcur, true);
            kd_mcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_mcur)))).kd_next;
        }
    } else {
        kd_Det_check_block(kd_self, kd_body);
    }
    ((*(kd_self)).kd_dctor) = ((0 - 1));
}

void kd_Det_check_fn_inner(kd_struct_Det* kd_self, int32_t kd_n, bool kd_method) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    int32_t kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
    while ((kd_p >= 0)) {
        if ((*(kd_self)).kd_found) {
            return;
        }
        uintptr_t kd_pu = ((uintptr_t)(kd_p));
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_flags & kd_F_COMPTIME) != 0)) {
            if (kd_method) {
                kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"generic-param", .len = 13 }), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_off);
                return;
            }
            if ((!kd_es_ty_is_type_kw((*(kd_self)).kd_src, (*(kd_self)).kd_nodes, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_a))) {
                int32_t kd_an = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_a;
                bool kd_bad = (kd_an < 0);
                if ((!kd_bad)) {
                    uintptr_t kd_au = ((uintptr_t)(kd_an));
                    int64_t kd_comp = (((((((kd_F_OPT | kd_F_ERR) | kd_F_PTR) | kd_F_SLICE) | kd_F_ARRLIT) | kd_F_ARRPARAM) | kd_F_APP) | kd_F_THIS);
                    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_flags & kd_comp) != 0)) {
                        kd_bad = true;
                    }
                    if (((!kd_bad) && (!kd_et_is_int(kd_et_from_name((( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_xoff) })))))) {
                        kd_bad = true;
                    }
                }
                if (kd_bad) {
                    uintptr_t kd_bpos = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_off;
                    if ((kd_an >= 0)) {
                        kd_bpos = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_an)))).kd_off;
                    }
                    kd_Det_hit(kd_self, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"type-name", .len = 9 }), kd_bpos);
                    return;
                }
            }
            kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_next;
            continue;
        }
        kd_Det_check_type(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_a);
        kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_next;
    }
    kd_Det_check_type(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
    kd_Det_check_block(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
}

kd_struct_Em kd_Em_init(kd_allocator kd_a, kd_slice_uint8_t kd_src, kd_slice_struct_Node kd_nodes, int32_t kd_root) {
    return (((kd_struct_Em){ .kd_src = kd_src, .kd_nodes = kd_nodes, .kd_root = kd_root, .kd_out = kd_slice_uint8_t_alloc((uintptr_t)(4096)), .kd_out_len = 0, .kd_indent = 0, .kd_scopes = kd_slice_struct_EmScope_alloc((uintptr_t)(16)), .kd_sc_len = 0, .kd_defers = kd_slice_int32_t_alloc((uintptr_t)(16)), .kd_derr = kd_slice_bool_alloc((uintptr_t)(16)), .kd_df_len = 0, .kd_vts = kd_slice_struct_VtEnt_alloc((uintptr_t)(32)), .kd_vt_len = 0, .kd_fns = kd_slice_struct_FnSig_alloc((uintptr_t)(16)), .kd_fn_len = 0, .kd_consts = kd_slice_struct_CEnt_alloc((uintptr_t)(16)), .kd_ct_len = 0, .kd_cur_ret = kd_ET_VOID, .kd_str_count = 0, .kd_idx_count = 0, .kd_slices = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_sl_len = 0, .kd_ar_elem = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_ar_len_ = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_ar_count = 0, .kd_for_count = 0, .kd_st_name_off = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_st_name_len = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_st_f_start = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_st_f_count = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_st_count = 0, .kd_sf_name_off = kd_slice_int64_t_alloc((uintptr_t)(16)), .kd_sf_name_len = kd_slice_int64_t_alloc((uintptr_t)(16)), .kd_sf_ty = kd_slice_int64_t_alloc((uintptr_t)(16)), .kd_sf_count = 0, .kd_mt_sid = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_mt_noff = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_mt_nlen = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_mt_ret = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_mt_node = kd_slice_int32_t_alloc((uintptr_t)(8)), .kd_mt_live = kd_slice_bool_alloc((uintptr_t)(8)), .kd_mt_count = 0, .kd_fp_ty = kd_slice_int64_t_alloc((uintptr_t)(16)), .kd_fp_count = 0, .kd_mt_p_start = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_mt_p_count = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_opt_inners = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_opt_count = 0, .kd_eu_payloads = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_eu_count = 0, .kd_pt_pointees = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_pt_local = kd_slice_bool_alloc((uintptr_t)(4)), .kd_pt_count = 0, .kd_pend_loff = 0, .kd_pend_lblid = 0, .kd_label_seq = 0, .kd_pend_llen = 0, .kd_er_off = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_er_len = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_er_count = 0, .kd_try_count = 0, .kd_catch_count = 0, .kd_if_count = 0, .kd_en_name_off = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_en_name_len = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_en_v_start = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_en_v_count = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_en_count = 0, .kd_un_name_off = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_un_name_len = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_un_v_start = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_un_v_count = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_un_count = 0, .kd_uv_name_off = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_uv_name_len = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_uv_ty = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_uv_count = 0, .kd_ev_name_off = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_ev_name_len = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_ev_val = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_ev_count = 0, .kd_gf_noff = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_gf_nlen = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_gf_node = kd_slice_int32_t_alloc((uintptr_t)(4)), .kd_gf_count = 0, .kd_in_gf = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_in_astart = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_in_acount = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_in_count = 0, .kd_ia_isty = kd_slice_bool_alloc((uintptr_t)(8)), .kd_ia_val = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_ia_count = 0, .kd_sb_noff = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_sb_nlen = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_sb_isty = kd_slice_bool_alloc((uintptr_t)(8)), .kd_sb_val = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_sb_len = 0, .kd_sb_start = 0, .kd_sb_end = 0, .kd_ev_vsubst = false, .kd_tc_noff = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_tc_nlen = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_tc_node = kd_slice_int32_t_alloc((uintptr_t)(4)), .kd_tc_count = 0, .kd_nm_buf = kd_slice_uint8_t_alloc((uintptr_t)(64)), .kd_nm_len = 0, .kd_si_st = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_si_tc = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_si_astart = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_si_acount = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_si_count = 0, .kd_sa_code = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_sa_count = 0, .kd_pq_si = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_pq_count = 0, .kd_pq_next = 0, .kd_al_noff = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_al_nlen = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_al_code = kd_slice_int64_t_alloc((uintptr_t)(4)), .kd_al_count = 0, .kd_self_code = kd_ET_NONE, .kd_mt_si = kd_slice_int64_t_alloc((uintptr_t)(8)), .kd_uses_panic = false, .kd_uses_io = false, .kd_uses_fileout = false, .kd_uses_argv = false, .kd_uses_arg = false, .kd_is_test = false }));
}

int64_t kd_Em_arr_intern(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_elem, int64_t kd_alen) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_ar_count)) {
        if (((kd_slice_int64_t_get((*(kd_self)).kd_ar_elem, kd_i) == kd_elem) && (kd_slice_int64_t_get((*(kd_self)).kd_ar_len_, kd_i) == kd_alen))) {
            return ((kd_ET_ARR_BASE + ((int64_t)(kd_i))));
        }
        kd_i = kd_i + (1);
    }
    if (((*(kd_self)).kd_ar_count == ((*(kd_self)).kd_ar_elem).len)) {
        kd_slice_int64_t kd_ge = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_ar_elem).len * 2)));
        kd_slice_int64_t kd_gl = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_ar_len_).len * 2)));
        uintptr_t kd_j = 0;
        while ((kd_j < (*(kd_self)).kd_ar_count)) {
            { int64_t __kd_idx0 = (kd_j); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_ge).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_ge).ptr[__kd_idx0] = (kd_slice_int64_t_get((*(kd_self)).kd_ar_elem, kd_j)); }
            { int64_t __kd_idx1 = (kd_j); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_gl).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_gl).ptr[__kd_idx1] = (kd_slice_int64_t_get((*(kd_self)).kd_ar_len_, kd_j)); }
            kd_j = kd_j + (1);
        }
        free(((*(kd_self)).kd_ar_elem).ptr);
        free(((*(kd_self)).kd_ar_len_).ptr);
        ((*(kd_self)).kd_ar_elem) = (kd_ge);
        ((*(kd_self)).kd_ar_len_) = (kd_gl);
    }
    { int64_t __kd_idx2 = ((*(kd_self)).kd_ar_count); if (__kd_idx2 < 0 || (uint64_t)__kd_idx2 >= ((*(kd_self)).kd_ar_elem).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_ar_elem).ptr[__kd_idx2] = (kd_elem); }
    { int64_t __kd_idx3 = ((*(kd_self)).kd_ar_count); if (__kd_idx3 < 0 || (uint64_t)__kd_idx3 >= ((*(kd_self)).kd_ar_len_).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_ar_len_).ptr[__kd_idx3] = (kd_alen); }
    {
        uintptr_t *__kd_pl4 = (&((*(kd_self)).kd_ar_count));
        *__kd_pl4 = *__kd_pl4 + (1);
    }
    return (((kd_ET_ARR_BASE + ((int64_t)((*(kd_self)).kd_ar_count))) - 1));
}

int64_t kd_Em_arr_elem_of(kd_struct_Em* kd_self, int64_t kd_t) {
    return (kd_slice_int64_t_get((*(kd_self)).kd_ar_elem, ((uintptr_t)((kd_t - kd_ET_ARR_BASE)))));
}

int64_t kd_Em_arr_len_of(kd_struct_Em* kd_self, int64_t kd_t) {
    return (kd_slice_int64_t_get((*(kd_self)).kd_ar_len_, ((uintptr_t)((kd_t - kd_ET_ARR_BASE)))));
}

kd_slice_uint8_t kd_Em_arr_c_name(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t) {
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_arr_", .len = 7 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_mangle_of(kd_self, kd_a, kd_Em_arr_elem_of(kd_self, kd_t)));
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_", .len = 1 }));
    kd_StrBuilder_append_i64((&(kd_sb)), kd_a, kd_Em_arr_len_of(kd_self, kd_t));
    kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    return (kd_s);
}

kd_slice_uint8_t kd_Em_cty_of(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t) {
    if (kd_et_is_arr(kd_t)) {
        return (kd_Em_arr_c_name(kd_self, kd_a, kd_t));
    }
    if (kd_et_is_struct(kd_t)) {
        return (kd_Em_st_c_name(kd_self, kd_a, kd_t));
    }
    if (kd_et_is_enum(kd_t)) {
        return (kd_Em_en_c_name(kd_self, kd_a, kd_t));
    }
    if (kd_et_is_union(kd_t)) {
        return (kd_Em_un_c_name(kd_self, kd_a, kd_t));
    }
    if (kd_et_is_opt(kd_t)) {
        return (kd_Em_opt_c_name(kd_self, kd_a, kd_t));
    }
    if (kd_et_is_erru(kd_t)) {
        return (kd_Em_eu_c_name(kd_self, kd_a, kd_t));
    }
    if (kd_et_is_ptr(kd_t)) {
        kd_struct_StrBuilder kd_sbp = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sbp)), kd_a, kd_Em_cty_of(kd_self, kd_a, kd_Em_pt_pointee_of(kd_self, kd_t)));
        kd_StrBuilder_append((&(kd_sbp)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"*", .len = 1 }));
        kd_slice_uint8_t kd_sp = kd_StrBuilder_build(kd_sbp, kd_a);
        kd_StrBuilder_deinit(kd_sbp, kd_a);
        return (kd_sp);
    }
    if (kd_et_is_slice(kd_t)) {
        return (kd_Em_sl_c_name(kd_self, kd_a, kd_t));
    }
    return (kd_et_c_name(kd_t));
}

int64_t kd_Em_st_code_of(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_st_count)) {
        if (kd_str_eq(kd_Em_st_name_text(kd_self, kd_i), kd_name)) {
            return ((kd_ET_STRUCT_BASE + ((int64_t)(kd_i))));
        }
        kd_i = kd_i + (1);
    }
    return (kd_ET_NONE);
}

kd_slice_uint8_t kd_Em_st_c_name(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t) {
    uintptr_t kd_i = ((uintptr_t)((kd_t - kd_ET_STRUCT_BASE)));
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_struct_", .len = 10 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_st_name_text(kd_self, kd_i));
    kd_slice_uint8_t kd_out = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    return (kd_out);
}

int64_t kd_Em_st_field_ty(kd_struct_Em* kd_self, int64_t kd_t, kd_slice_uint8_t kd_fname) {
    uintptr_t kd_i = ((uintptr_t)((kd_t - kd_ET_STRUCT_BASE)));
    uintptr_t kd_start = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_st_f_start, kd_i)));
    uintptr_t kd_n = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_st_f_count, kd_i)));
    uintptr_t kd_j = 0;
    while ((kd_j < kd_n)) {
        uintptr_t kd_off = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_sf_name_off, (kd_start + kd_j))));
        uintptr_t kd_len = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_sf_name_len, (kd_start + kd_j))));
        if (kd_str_eq((( (kd_off) < 0 || ((kd_off + kd_len)) < (kd_off) || ((kd_off + kd_len)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_off), .len = ((kd_off + kd_len)) - (kd_off) }), kd_fname)) {
            return (kd_slice_int64_t_get((*(kd_self)).kd_sf_ty, (kd_start + kd_j)));
        }
        kd_j = kd_j + (1);
    }
    return (kd_ET_NONE);
}

kd_slice_uint8_t kd_Em_mangle_of(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t) {
    if (kd_et_is_union(kd_t)) {
        kd_struct_StrBuilder kd_sbu = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sbu)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"union_", .len = 6 }));
        kd_StrBuilder_append((&(kd_sbu)), kd_a, kd_Em_un_name_of(kd_self, kd_t));
        kd_slice_uint8_t kd_ou = kd_StrBuilder_build(kd_sbu, kd_a);
        kd_StrBuilder_deinit(kd_sbu, kd_a);
        return (kd_ou);
    }
    if (kd_et_is_enum(kd_t)) {
        kd_struct_StrBuilder kd_sbz = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sbz)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"enum_", .len = 5 }));
        kd_StrBuilder_append((&(kd_sbz)), kd_a, kd_Em_en_name_of(kd_self, kd_t));
        kd_slice_uint8_t kd_oz = kd_StrBuilder_build(kd_sbz, kd_a);
        kd_StrBuilder_deinit(kd_sbz, kd_a);
        return (kd_oz);
    }
    if (kd_et_is_struct(kd_t)) {
        uintptr_t kd_i = ((uintptr_t)((kd_t - kd_ET_STRUCT_BASE)));
        kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"struct_", .len = 7 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_st_name_text(kd_self, kd_i));
        kd_slice_uint8_t kd_out = kd_StrBuilder_build(kd_sb, kd_a);
        kd_StrBuilder_deinit(kd_sb, kd_a);
        return (kd_out);
    }
    return (kd_et_c_name(kd_t));
}

kd_slice_uint8_t kd_Em_sl_c_name(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t) {
    int64_t kd_e = kd_et_slice_elem(kd_t);
    if ((((!kd_et_is_struct(kd_e)) && (!kd_et_is_enum(kd_e))) && (!kd_et_is_union(kd_e)))) {
        return (kd_et_slice_c_name(kd_t));
    }
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_slice_", .len = 9 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_mangle_of(kd_self, kd_a, kd_e));
    kd_slice_uint8_t kd_out = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    return (kd_out);
}

bool kd_Em_fn_has_comptime(kd_struct_Em* kd_self, int32_t kd_fnode) {
    int32_t kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_fnode)))).kd_a;
    while ((kd_p >= 0)) {
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_p)))).kd_flags & kd_F_COMPTIME) != 0)) {
            return (true);
        }
        kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_p)))).kd_next;
    }
    return (false);
}

int64_t kd_Em_gf_row_of(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_gf_count)) {
        uintptr_t kd_off = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_gf_noff, kd_i)));
        uintptr_t kd_len = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_gf_nlen, kd_i)));
        if (kd_str_eq((( (kd_off) < 0 || ((kd_off + kd_len)) < (kd_off) || ((kd_off + kd_len)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_off), .len = ((kd_off + kd_len)) - (kd_off) }), kd_name)) {
            return (((int64_t)(kd_i)));
        }
        kd_i = kd_i + (1);
    }
    return ((0 - 1));
}

void kd_Em_push_gf(kd_struct_Em* kd_self, kd_allocator kd_a, uintptr_t kd_off, uintptr_t kd_len, int32_t kd_node) {
    if (((*(kd_self)).kd_gf_count == ((*(kd_self)).kd_gf_node).len)) {
        kd_slice_int64_t kd_g1 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_gf_noff).len * 2)));
        kd_slice_int64_t kd_g2 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_gf_nlen).len * 2)));
        kd_slice_int32_t kd_g3 = kd_slice_int32_t_alloc((uintptr_t)((((*(kd_self)).kd_gf_node).len * 2)));
        uintptr_t kd_i = 0;
        while ((kd_i < (*(kd_self)).kd_gf_count)) {
            { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_g1).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g1).ptr[__kd_idx0] = (kd_slice_int64_t_get((*(kd_self)).kd_gf_noff, kd_i)); }
            { int64_t __kd_idx1 = (kd_i); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_g2).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g2).ptr[__kd_idx1] = (kd_slice_int64_t_get((*(kd_self)).kd_gf_nlen, kd_i)); }
            { int64_t __kd_idx2 = (kd_i); if (__kd_idx2 < 0 || (uint64_t)__kd_idx2 >= (kd_g3).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g3).ptr[__kd_idx2] = (kd_slice_int32_t_get((*(kd_self)).kd_gf_node, kd_i)); }
            kd_i = kd_i + (1);
        }
        free(((*(kd_self)).kd_gf_noff).ptr);
        free(((*(kd_self)).kd_gf_nlen).ptr);
        free(((*(kd_self)).kd_gf_node).ptr);
        ((*(kd_self)).kd_gf_noff) = (kd_g1);
        ((*(kd_self)).kd_gf_nlen) = (kd_g2);
        ((*(kd_self)).kd_gf_node) = (kd_g3);
    }
    { int64_t __kd_idx3 = ((*(kd_self)).kd_gf_count); if (__kd_idx3 < 0 || (uint64_t)__kd_idx3 >= ((*(kd_self)).kd_gf_noff).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_gf_noff).ptr[__kd_idx3] = (((int64_t)(kd_off))); }
    { int64_t __kd_idx4 = ((*(kd_self)).kd_gf_count); if (__kd_idx4 < 0 || (uint64_t)__kd_idx4 >= ((*(kd_self)).kd_gf_nlen).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_gf_nlen).ptr[__kd_idx4] = (((int64_t)(kd_len))); }
    { int64_t __kd_idx5 = ((*(kd_self)).kd_gf_count); if (__kd_idx5 < 0 || (uint64_t)__kd_idx5 >= ((*(kd_self)).kd_gf_node).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_gf_node).ptr[__kd_idx5] = (kd_node); }
    {
        uintptr_t *__kd_pl6 = (&((*(kd_self)).kd_gf_count));
        *__kd_pl6 = *__kd_pl6 + (1);
    }
}

void kd_Em_sb_push(kd_struct_Em* kd_self, kd_allocator kd_a, uintptr_t kd_noff, uintptr_t kd_nlen, bool kd_isty, int64_t kd_val) {
    if (((*(kd_self)).kd_sb_len == ((*(kd_self)).kd_sb_noff).len)) {
        kd_slice_int64_t kd_s1 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_sb_noff).len * 2)));
        kd_slice_int64_t kd_s2 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_sb_nlen).len * 2)));
        kd_slice_bool kd_s3 = kd_slice_bool_alloc((uintptr_t)((((*(kd_self)).kd_sb_isty).len * 2)));
        kd_slice_int64_t kd_s4 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_sb_val).len * 2)));
        uintptr_t kd_i = 0;
        while ((kd_i < (*(kd_self)).kd_sb_len)) {
            { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_s1).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_s1).ptr[__kd_idx0] = (kd_slice_int64_t_get((*(kd_self)).kd_sb_noff, kd_i)); }
            { int64_t __kd_idx1 = (kd_i); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_s2).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_s2).ptr[__kd_idx1] = (kd_slice_int64_t_get((*(kd_self)).kd_sb_nlen, kd_i)); }
            { int64_t __kd_idx2 = (kd_i); if (__kd_idx2 < 0 || (uint64_t)__kd_idx2 >= (kd_s3).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_s3).ptr[__kd_idx2] = (kd_slice_bool_get((*(kd_self)).kd_sb_isty, kd_i)); }
            { int64_t __kd_idx3 = (kd_i); if (__kd_idx3 < 0 || (uint64_t)__kd_idx3 >= (kd_s4).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_s4).ptr[__kd_idx3] = (kd_slice_int64_t_get((*(kd_self)).kd_sb_val, kd_i)); }
            kd_i = kd_i + (1);
        }
        free(((*(kd_self)).kd_sb_noff).ptr);
        free(((*(kd_self)).kd_sb_nlen).ptr);
        free(((*(kd_self)).kd_sb_isty).ptr);
        free(((*(kd_self)).kd_sb_val).ptr);
        ((*(kd_self)).kd_sb_noff) = (kd_s1);
        ((*(kd_self)).kd_sb_nlen) = (kd_s2);
        ((*(kd_self)).kd_sb_isty) = (kd_s3);
        ((*(kd_self)).kd_sb_val) = (kd_s4);
    }
    { int64_t __kd_idx4 = ((*(kd_self)).kd_sb_len); if (__kd_idx4 < 0 || (uint64_t)__kd_idx4 >= ((*(kd_self)).kd_sb_noff).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_sb_noff).ptr[__kd_idx4] = (((int64_t)(kd_noff))); }
    { int64_t __kd_idx5 = ((*(kd_self)).kd_sb_len); if (__kd_idx5 < 0 || (uint64_t)__kd_idx5 >= ((*(kd_self)).kd_sb_nlen).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_sb_nlen).ptr[__kd_idx5] = (((int64_t)(kd_nlen))); }
    { int64_t __kd_idx6 = ((*(kd_self)).kd_sb_len); if (__kd_idx6 < 0 || (uint64_t)__kd_idx6 >= ((*(kd_self)).kd_sb_isty).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_sb_isty).ptr[__kd_idx6] = (kd_isty); }
    { int64_t __kd_idx7 = ((*(kd_self)).kd_sb_len); if (__kd_idx7 < 0 || (uint64_t)__kd_idx7 >= ((*(kd_self)).kd_sb_val).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_sb_val).ptr[__kd_idx7] = (kd_val); }
    {
        uintptr_t *__kd_pl8 = (&((*(kd_self)).kd_sb_len));
        *__kd_pl8 = *__kd_pl8 + (1);
    }
}

int64_t kd_Em_sb_find(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name, bool kd_isty) {
    uintptr_t kd_i = (*(kd_self)).kd_sb_start;
    while ((kd_i < (*(kd_self)).kd_sb_end)) {
        if ((kd_slice_bool_get((*(kd_self)).kd_sb_isty, kd_i) != kd_isty)) {
            kd_i = kd_i + (1);
            continue;
        }
        uintptr_t kd_off = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_sb_noff, kd_i)));
        uintptr_t kd_len = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_sb_nlen, kd_i)));
        if (kd_str_eq((( (kd_off) < 0 || ((kd_off + kd_len)) < (kd_off) || ((kd_off + kd_len)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_off), .len = ((kd_off + kd_len)) - (kd_off) }), kd_name)) {
            return (((int64_t)(kd_i)));
        }
        kd_i = kd_i + (1);
    }
    return ((0 - 1));
}

int64_t kd_Em_inst_find(kd_struct_Em* kd_self, int64_t kd_grow, uintptr_t kd_cand, uintptr_t kd_cend) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_in_count)) {
        if ((kd_slice_int64_t_get((*(kd_self)).kd_in_gf, kd_i) != kd_grow)) {
            kd_i = kd_i + (1);
            continue;
        }
        uintptr_t kd_n2 = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_in_acount, kd_i)));
        if ((kd_n2 != (kd_cend - kd_cand))) {
            kd_i = kd_i + (1);
            continue;
        }
        uintptr_t kd_s2 = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_in_astart, kd_i)));
        uintptr_t kd_j = 0;
        bool kd_same = true;
        while ((kd_j < kd_n2)) {
            if (((kd_slice_bool_get((*(kd_self)).kd_ia_isty, (kd_s2 + kd_j)) != kd_slice_bool_get((*(kd_self)).kd_sb_isty, (kd_cand + kd_j))) || (kd_slice_int64_t_get((*(kd_self)).kd_ia_val, (kd_s2 + kd_j)) != kd_slice_int64_t_get((*(kd_self)).kd_sb_val, (kd_cand + kd_j))))) {
                kd_same = false;
                break;
            }
            kd_j = kd_j + (1);
        }
        if (kd_same) {
            return (((int64_t)(kd_i)));
        }
        kd_i = kd_i + (1);
    }
    return ((0 - 1));
}

void kd_Em_inst_record(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_grow, uintptr_t kd_cand, uintptr_t kd_cend) {
    uintptr_t kd_j = kd_cand;
    uintptr_t kd_astart = (*(kd_self)).kd_ia_count;
    while ((kd_j < kd_cend)) {
        if (((*(kd_self)).kd_ia_count == ((*(kd_self)).kd_ia_isty).len)) {
            kd_slice_bool kd_t1 = kd_slice_bool_alloc((uintptr_t)((((*(kd_self)).kd_ia_isty).len * 2)));
            kd_slice_int64_t kd_t2 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_ia_val).len * 2)));
            uintptr_t kd_i2 = 0;
            while ((kd_i2 < (*(kd_self)).kd_ia_count)) {
                { int64_t __kd_idx0 = (kd_i2); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_t1).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_t1).ptr[__kd_idx0] = (kd_slice_bool_get((*(kd_self)).kd_ia_isty, kd_i2)); }
                { int64_t __kd_idx1 = (kd_i2); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_t2).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_t2).ptr[__kd_idx1] = (kd_slice_int64_t_get((*(kd_self)).kd_ia_val, kd_i2)); }
                kd_i2 = kd_i2 + (1);
            }
            free(((*(kd_self)).kd_ia_isty).ptr);
            free(((*(kd_self)).kd_ia_val).ptr);
            ((*(kd_self)).kd_ia_isty) = (kd_t1);
            ((*(kd_self)).kd_ia_val) = (kd_t2);
        }
        { int64_t __kd_idx2 = ((*(kd_self)).kd_ia_count); if (__kd_idx2 < 0 || (uint64_t)__kd_idx2 >= ((*(kd_self)).kd_ia_isty).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_ia_isty).ptr[__kd_idx2] = (kd_slice_bool_get((*(kd_self)).kd_sb_isty, kd_j)); }
        { int64_t __kd_idx3 = ((*(kd_self)).kd_ia_count); if (__kd_idx3 < 0 || (uint64_t)__kd_idx3 >= ((*(kd_self)).kd_ia_val).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_ia_val).ptr[__kd_idx3] = (kd_slice_int64_t_get((*(kd_self)).kd_sb_val, kd_j)); }
        {
            uintptr_t *__kd_pl4 = (&((*(kd_self)).kd_ia_count));
            *__kd_pl4 = *__kd_pl4 + (1);
        }
        kd_j = kd_j + (1);
    }
    if (((*(kd_self)).kd_in_count == ((*(kd_self)).kd_in_gf).len)) {
        kd_slice_int64_t kd_v1 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_in_gf).len * 2)));
        kd_slice_int64_t kd_v2 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_in_astart).len * 2)));
        kd_slice_int64_t kd_v3 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_in_acount).len * 2)));
        uintptr_t kd_i3 = 0;
        while ((kd_i3 < (*(kd_self)).kd_in_count)) {
            { int64_t __kd_idx5 = (kd_i3); if (__kd_idx5 < 0 || (uint64_t)__kd_idx5 >= (kd_v1).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_v1).ptr[__kd_idx5] = (kd_slice_int64_t_get((*(kd_self)).kd_in_gf, kd_i3)); }
            { int64_t __kd_idx6 = (kd_i3); if (__kd_idx6 < 0 || (uint64_t)__kd_idx6 >= (kd_v2).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_v2).ptr[__kd_idx6] = (kd_slice_int64_t_get((*(kd_self)).kd_in_astart, kd_i3)); }
            { int64_t __kd_idx7 = (kd_i3); if (__kd_idx7 < 0 || (uint64_t)__kd_idx7 >= (kd_v3).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_v3).ptr[__kd_idx7] = (kd_slice_int64_t_get((*(kd_self)).kd_in_acount, kd_i3)); }
            kd_i3 = kd_i3 + (1);
        }
        free(((*(kd_self)).kd_in_gf).ptr);
        free(((*(kd_self)).kd_in_astart).ptr);
        free(((*(kd_self)).kd_in_acount).ptr);
        ((*(kd_self)).kd_in_gf) = (kd_v1);
        ((*(kd_self)).kd_in_astart) = (kd_v2);
        ((*(kd_self)).kd_in_acount) = (kd_v3);
    }
    { int64_t __kd_idx8 = ((*(kd_self)).kd_in_count); if (__kd_idx8 < 0 || (uint64_t)__kd_idx8 >= ((*(kd_self)).kd_in_gf).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_in_gf).ptr[__kd_idx8] = (kd_grow); }
    { int64_t __kd_idx9 = ((*(kd_self)).kd_in_count); if (__kd_idx9 < 0 || (uint64_t)__kd_idx9 >= ((*(kd_self)).kd_in_astart).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_in_astart).ptr[__kd_idx9] = (((int64_t)(kd_astart))); }
    { int64_t __kd_idx10 = ((*(kd_self)).kd_in_count); if (__kd_idx10 < 0 || (uint64_t)__kd_idx10 >= ((*(kd_self)).kd_in_acount).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_in_acount).ptr[__kd_idx10] = (((int64_t)((kd_cend - kd_cand)))); }
    {
        uintptr_t *__kd_pl11 = (&((*(kd_self)).kd_in_count));
        *__kd_pl11 = *__kd_pl11 + (1);
    }
}

kd_struct_GcSub kd_Em_build_gcall_subst(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_grow, int32_t kd_calln) {
    int32_t kd_gnode = kd_slice_int32_t_get((*(kd_self)).kd_gf_node, ((uintptr_t)(kd_grow)));
    int32_t kd_argn = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_calln)))).kd_a;
    bool kd_ok = true;
    int32_t kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_gnode)))).kd_a;
    while ((kd_p >= 0)) {
        uintptr_t kd_pu = ((uintptr_t)(kd_p));
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_flags & kd_F_COMPTIME) != 0)) {
            if (kd_es_ty_is_type_kw((*(kd_self)).kd_src, (*(kd_self)).kd_nodes, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_a)) {
                int64_t kd_code = kd_ET_VOID;
                bool kd_good = false;
                if (((kd_argn >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_argn)))).kd_kind == kd_ND_IDENT))) {
                    int64_t kd_c2 = kd_Em_base_code(kd_self, kd_Em_xname(kd_self, kd_argn));
                    if ((kd_c2 != kd_ET_NONE)) {
                        kd_code = kd_c2;
                        kd_good = true;
                    }
                }
                if ((!kd_good)) {
                    kd_ok = false;
                }
                kd_Em_sb_push(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xlen, true, kd_code);
            } else {
                int64_t kd_v = 0;
                bool kd_saved = (*(kd_self)).kd_ev_vsubst;
                ((*(kd_self)).kd_ev_vsubst) = (true);
                kd_struct_EvRes kd_r = kd_Em_eval(kd_self, kd_argn);
                ((*(kd_self)).kd_ev_vsubst) = (kd_saved);
                if (((kd_r).kd_ok && (!(kd_r).kd_isb))) {
                    kd_v = (kd_r).kd_val;
                } else {
                    kd_ok = false;
                }
                kd_Em_sb_push(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xlen, false, kd_v);
            }
            if ((kd_argn >= 0)) {
                kd_argn = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_argn)))).kd_next;
            } else {
                kd_ok = false;
            }
        }
        kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_next;
    }
    return (((kd_struct_GcSub){ .kd_rt0 = kd_argn, .kd_ok = kd_ok }));
}

int64_t kd_Em_gf_comptime_count(kd_struct_Em* kd_self, int32_t kd_gnode) {
    int64_t kd_k = 0;
    int32_t kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_gnode)))).kd_a;
    while ((kd_p >= 0)) {
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_p)))).kd_flags & kd_F_COMPTIME) != 0)) {
            kd_k = kd_k + (1);
        }
        kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_p)))).kd_next;
    }
    return (kd_k);
}

kd_slice_uint8_t kd_Em_inst_suffix(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_grow, uintptr_t kd_cand, uintptr_t kd_cend) {
    uintptr_t kd_goff = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_gf_noff, ((uintptr_t)(kd_grow)))));
    uintptr_t kd_glen = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_gf_nlen, ((uintptr_t)(kd_grow)))));
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, (( (kd_goff) < 0 || ((kd_goff + kd_glen)) < (kd_goff) || ((kd_goff + kd_glen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_goff), .len = ((kd_goff + kd_glen)) - (kd_goff) }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"__", .len = 2 }));
    uintptr_t kd_i = kd_cand;
    while ((kd_i < kd_cend)) {
        if ((kd_i > kd_cand)) {
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_", .len = 1 }));
        }
        if (kd_slice_bool_get((*(kd_self)).kd_sb_isty, kd_i)) {
            kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_mangle_of(kd_self, kd_a, kd_slice_int64_t_get((*(kd_self)).kd_sb_val, kd_i)));
        } else {
            int64_t kd_v = kd_slice_int64_t_get((*(kd_self)).kd_sb_val, kd_i);
            if ((kd_v < 0)) {
                kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"m", .len = 1 }));
                if ((kd_v == kd_ev_i64_min())) {
                    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"9223372036854775808", .len = 19 }));
                } else {
                    kd_StrBuilder_append_i64((&(kd_sb)), kd_a, (0 - kd_v));
                }
            } else {
                kd_StrBuilder_append_i64((&(kd_sb)), kd_a, kd_v);
            }
        }
        kd_i = kd_i + (1);
    }
    kd_slice_uint8_t kd_out = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    return (kd_out);
}

void kd_Em_sb_activate_inst(kd_struct_Em* kd_self, kd_allocator kd_a, uintptr_t kd_ii) {
    uintptr_t kd_start = (*(kd_self)).kd_sb_len;
    uintptr_t kd_grow = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_in_gf, kd_ii)));
    int32_t kd_gnode = kd_slice_int32_t_get((*(kd_self)).kd_gf_node, kd_grow);
    int64_t kd_ai = kd_slice_int64_t_get((*(kd_self)).kd_in_astart, kd_ii);
    int64_t kd_aend = (kd_slice_int64_t_get((*(kd_self)).kd_in_astart, kd_ii) + kd_slice_int64_t_get((*(kd_self)).kd_in_acount, kd_ii));
    int32_t kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_gnode)))).kd_a;
    while ((kd_p >= 0)) {
        uintptr_t kd_pu = ((uintptr_t)(kd_p));
        if (((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_flags & kd_F_COMPTIME) != 0) && (kd_ai < kd_aend))) {
            kd_Em_sb_push(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xlen, kd_slice_bool_get((*(kd_self)).kd_ia_isty, ((uintptr_t)(kd_ai))), kd_slice_int64_t_get((*(kd_self)).kd_ia_val, ((uintptr_t)(kd_ai))));
            kd_ai = kd_ai + (1);
        }
        kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_next;
    }
    ((*(kd_self)).kd_sb_start) = (kd_start);
    ((*(kd_self)).kd_sb_end) = ((*(kd_self)).kd_sb_len);
}

kd_slice_uint8_t kd_Em_tname(kd_struct_Em* kd_self, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_THIS) != 0)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"Self", .len = 4 }));
    }
    return (kd_Em_xname(kd_self, kd_n));
}

bool kd_Em_fn_is_ctor(kd_struct_Em* kd_self, int32_t kd_fnode) {
    return (kd_es_ty_is_type_kw((*(kd_self)).kd_src, (*(kd_self)).kd_nodes, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_fnode)))).kd_b));
}

kd_slice_uint8_t kd_Em_st_name_text(kd_struct_Em* kd_self, uintptr_t kd_i) {
    uintptr_t kd_off = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_st_name_off, kd_i)));
    uintptr_t kd_len = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_st_name_len, kd_i)));
    if ((kd_off >= ((*(kd_self)).kd_src).len)) {
        uintptr_t kd_p = (kd_off - ((*(kd_self)).kd_src).len);
        return ((( (kd_p) < 0 || ((kd_p + kd_len)) < (kd_p) || ((kd_p + kd_len)) > (((*(kd_self)).kd_nm_buf).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_nm_buf).ptr + (kd_p), .len = ((kd_p + kd_len)) - (kd_p) }));
    }
    return ((( (kd_off) < 0 || ((kd_off + kd_len)) < (kd_off) || ((kd_off + kd_len)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_off), .len = ((kd_off + kd_len)) - (kd_off) }));
}

uintptr_t kd_Em_nm_add(kd_struct_Em* kd_self, kd_allocator kd_a, kd_slice_uint8_t kd_bytes) {
    while ((((*(kd_self)).kd_nm_len + (kd_bytes).len) > ((*(kd_self)).kd_nm_buf).len)) {
        kd_slice_uint8_t kd_g = kd_slice_uint8_t_alloc((uintptr_t)((((*(kd_self)).kd_nm_buf).len * 2)));
        uintptr_t kd_i = 0;
        while ((kd_i < (*(kd_self)).kd_nm_len)) {
            { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_g).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g).ptr[__kd_idx0] = (kd_slice_uint8_t_get((*(kd_self)).kd_nm_buf, kd_i)); }
            kd_i = kd_i + (1);
        }
        free(((*(kd_self)).kd_nm_buf).ptr);
        ((*(kd_self)).kd_nm_buf) = (kd_g);
    }
    uintptr_t kd_j = 0;
    while ((kd_j < (kd_bytes).len)) {
        { int64_t __kd_idx1 = (((*(kd_self)).kd_nm_len + kd_j)); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= ((*(kd_self)).kd_nm_buf).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_nm_buf).ptr[__kd_idx1] = (kd_slice_uint8_t_get(kd_bytes, kd_j)); }
        kd_j = kd_j + (1);
    }
    uintptr_t kd_enc = (((*(kd_self)).kd_src).len + (*(kd_self)).kd_nm_len);
    {
        uintptr_t *__kd_pl2 = (&((*(kd_self)).kd_nm_len));
        *__kd_pl2 = *__kd_pl2 + ((kd_bytes).len);
    }
    return (kd_enc);
}

int64_t kd_Em_tc_row_of(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_tc_count)) {
        uintptr_t kd_off = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_tc_noff, kd_i)));
        uintptr_t kd_len = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_tc_nlen, kd_i)));
        if (kd_str_eq((( (kd_off) < 0 || ((kd_off + kd_len)) < (kd_off) || ((kd_off + kd_len)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_off), .len = ((kd_off + kd_len)) - (kd_off) }), kd_name)) {
            return (((int64_t)(kd_i)));
        }
        kd_i = kd_i + (1);
    }
    return ((0 - 1));
}

int64_t kd_Em_al_code_of(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_al_count)) {
        uintptr_t kd_off = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_al_noff, kd_i)));
        uintptr_t kd_len = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_al_nlen, kd_i)));
        if (kd_str_eq((( (kd_off) < 0 || ((kd_off + kd_len)) < (kd_off) || ((kd_off + kd_len)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_off), .len = ((kd_off + kd_len)) - (kd_off) }), kd_name)) {
            return (kd_slice_int64_t_get((*(kd_self)).kd_al_code, kd_i));
        }
        kd_i = kd_i + (1);
    }
    return (kd_ET_NONE);
}

void kd_Em_tc_collect(kd_struct_Em* kd_self, kd_allocator kd_a) {
    int32_t kd_cur = (*(kd_self)).kd_root;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u = ((uintptr_t)(kd_cur));
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_FN) && kd_Em_fn_is_ctor(kd_self, kd_cur))) {
            if (((*(kd_self)).kd_tc_count == ((*(kd_self)).kd_tc_node).len)) {
                kd_slice_int64_t kd_g1 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_tc_noff).len * 2)));
                kd_slice_int64_t kd_g2 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_tc_nlen).len * 2)));
                kd_slice_int32_t kd_g3 = kd_slice_int32_t_alloc((uintptr_t)((((*(kd_self)).kd_tc_node).len * 2)));
                uintptr_t kd_i = 0;
                while ((kd_i < (*(kd_self)).kd_tc_count)) {
                    { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_g1).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g1).ptr[__kd_idx0] = (kd_slice_int64_t_get((*(kd_self)).kd_tc_noff, kd_i)); }
                    { int64_t __kd_idx1 = (kd_i); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_g2).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g2).ptr[__kd_idx1] = (kd_slice_int64_t_get((*(kd_self)).kd_tc_nlen, kd_i)); }
                    { int64_t __kd_idx2 = (kd_i); if (__kd_idx2 < 0 || (uint64_t)__kd_idx2 >= (kd_g3).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g3).ptr[__kd_idx2] = (kd_slice_int32_t_get((*(kd_self)).kd_tc_node, kd_i)); }
                    kd_i = kd_i + (1);
                }
                free(((*(kd_self)).kd_tc_noff).ptr);
                free(((*(kd_self)).kd_tc_nlen).ptr);
                free(((*(kd_self)).kd_tc_node).ptr);
                ((*(kd_self)).kd_tc_noff) = (kd_g1);
                ((*(kd_self)).kd_tc_nlen) = (kd_g2);
                ((*(kd_self)).kd_tc_node) = (kd_g3);
            }
            { int64_t __kd_idx3 = ((*(kd_self)).kd_tc_count); if (__kd_idx3 < 0 || (uint64_t)__kd_idx3 >= ((*(kd_self)).kd_tc_noff).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_tc_noff).ptr[__kd_idx3] = (((int64_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff))); }
            { int64_t __kd_idx4 = ((*(kd_self)).kd_tc_count); if (__kd_idx4 < 0 || (uint64_t)__kd_idx4 >= ((*(kd_self)).kd_tc_nlen).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_tc_nlen).ptr[__kd_idx4] = (((int64_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen))); }
            { int64_t __kd_idx5 = ((*(kd_self)).kd_tc_count); if (__kd_idx5 < 0 || (uint64_t)__kd_idx5 >= ((*(kd_self)).kd_tc_node).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_tc_node).ptr[__kd_idx5] = (kd_cur); }
            {
                uintptr_t *__kd_pl6 = (&((*(kd_self)).kd_tc_count));
                *__kd_pl6 = *__kd_pl6 + (1);
            }
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_next;
    }
}

int32_t kd_Em_tc_struct_node(kd_struct_Em* kd_self, int64_t kd_tcrow) {
    int32_t kd_gnode = kd_slice_int32_t_get((*(kd_self)).kd_tc_node, ((uintptr_t)(kd_tcrow)));
    int32_t kd_body = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_gnode)))).kd_c;
    int32_t kd_s0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_body)))).kd_a;
    if (((kd_s0 < 0) || ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_s0)))).kd_next >= 0))) {
        return ((0 - 1));
    }
    if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_s0)))).kd_kind != kd_ND_RETURN)) {
        return ((0 - 1));
    }
    int32_t kd_stn = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_s0)))).kd_a;
    if (((kd_stn < 0) || ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_stn)))).kd_kind != kd_ND_STRUCTTYPE))) {
        return ((0 - 1));
    }
    return (kd_stn);
}

kd_slice_uint8_t kd_Em_app_name(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_tcrow, kd_slice_int64_t kd_args, uintptr_t kd_nargs) {
    uintptr_t kd_off = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_tc_noff, ((uintptr_t)(kd_tcrow)))));
    uintptr_t kd_len = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_tc_nlen, ((uintptr_t)(kd_tcrow)))));
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, (( (kd_off) < 0 || ((kd_off + kd_len)) < (kd_off) || ((kd_off + kd_len)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_off), .len = ((kd_off + kd_len)) - (kd_off) }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"__", .len = 2 }));
    uintptr_t kd_i = 0;
    while ((kd_i < kd_nargs)) {
        if ((kd_i > 0)) {
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_", .len = 1 }));
        }
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_mangle_of(kd_self, kd_a, kd_slice_int64_t_get(kd_args, kd_i)));
        kd_i = kd_i + (1);
    }
    kd_slice_uint8_t kd_out = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    return (kd_out);
}

void kd_Em_sb_activate_si(kd_struct_Em* kd_self, kd_allocator kd_a, uintptr_t kd_ii) {
    uintptr_t kd_start = (*(kd_self)).kd_sb_len;
    int32_t kd_gnode = kd_slice_int32_t_get((*(kd_self)).kd_tc_node, ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_si_tc, kd_ii))));
    int64_t kd_ai = kd_slice_int64_t_get((*(kd_self)).kd_si_astart, kd_ii);
    int64_t kd_aend = (kd_slice_int64_t_get((*(kd_self)).kd_si_astart, kd_ii) + kd_slice_int64_t_get((*(kd_self)).kd_si_acount, kd_ii));
    int32_t kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_gnode)))).kd_a;
    while ((kd_p >= 0)) {
        uintptr_t kd_pu = ((uintptr_t)(kd_p));
        if (((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_flags & kd_F_COMPTIME) != 0) && (kd_ai < kd_aend))) {
            kd_Em_sb_push(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xlen, true, kd_slice_int64_t_get((*(kd_self)).kd_sa_code, ((uintptr_t)(kd_ai))));
            kd_ai = kd_ai + (1);
        }
        kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_next;
    }
    ((*(kd_self)).kd_sb_start) = (kd_start);
    ((*(kd_self)).kd_sb_end) = ((*(kd_self)).kd_sb_len);
    ((*(kd_self)).kd_self_code) = (kd_slice_int64_t_get((*(kd_self)).kd_si_st, kd_ii));
}

int64_t kd_Em_instantiate_ctor(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_tcrow, kd_slice_int64_t kd_args, uintptr_t kd_nargs) {
    kd_slice_uint8_t kd_mangled = kd_Em_app_name(kd_self, kd_a, kd_tcrow, kd_args, kd_nargs);
    int64_t kd_existing = kd_Em_st_code_of(kd_self, kd_mangled);
    if ((kd_existing != kd_ET_NONE)) {
        free((kd_mangled).ptr);
        return (kd_existing);
    }
    uintptr_t kd_noff = kd_Em_nm_add(kd_self, kd_a, kd_mangled);
    uintptr_t kd_nlen = (kd_mangled).len;
    free((kd_mangled).ptr);
    if (((*(kd_self)).kd_st_count == ((*(kd_self)).kd_st_name_off).len)) {
        kd_slice_int64_t kd_g0 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_st_name_off).len * 2)));
        kd_slice_int64_t kd_g1 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_st_name_len).len * 2)));
        kd_slice_int64_t kd_g2 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_st_f_start).len * 2)));
        kd_slice_int64_t kd_g3 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_st_f_count).len * 2)));
        uintptr_t kd_i0 = 0;
        while ((kd_i0 < (*(kd_self)).kd_st_count)) {
            { int64_t __kd_idx0 = (kd_i0); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_g0).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g0).ptr[__kd_idx0] = (kd_slice_int64_t_get((*(kd_self)).kd_st_name_off, kd_i0)); }
            { int64_t __kd_idx1 = (kd_i0); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_g1).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g1).ptr[__kd_idx1] = (kd_slice_int64_t_get((*(kd_self)).kd_st_name_len, kd_i0)); }
            { int64_t __kd_idx2 = (kd_i0); if (__kd_idx2 < 0 || (uint64_t)__kd_idx2 >= (kd_g2).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g2).ptr[__kd_idx2] = (kd_slice_int64_t_get((*(kd_self)).kd_st_f_start, kd_i0)); }
            { int64_t __kd_idx3 = (kd_i0); if (__kd_idx3 < 0 || (uint64_t)__kd_idx3 >= (kd_g3).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g3).ptr[__kd_idx3] = (kd_slice_int64_t_get((*(kd_self)).kd_st_f_count, kd_i0)); }
            kd_i0 = kd_i0 + (1);
        }
        free(((*(kd_self)).kd_st_name_off).ptr);
        free(((*(kd_self)).kd_st_name_len).ptr);
        free(((*(kd_self)).kd_st_f_start).ptr);
        free(((*(kd_self)).kd_st_f_count).ptr);
        ((*(kd_self)).kd_st_name_off) = (kd_g0);
        ((*(kd_self)).kd_st_name_len) = (kd_g1);
        ((*(kd_self)).kd_st_f_start) = (kd_g2);
        ((*(kd_self)).kd_st_f_count) = (kd_g3);
    }
    { int64_t __kd_idx4 = ((*(kd_self)).kd_st_count); if (__kd_idx4 < 0 || (uint64_t)__kd_idx4 >= ((*(kd_self)).kd_st_name_off).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_st_name_off).ptr[__kd_idx4] = (((int64_t)(kd_noff))); }
    { int64_t __kd_idx5 = ((*(kd_self)).kd_st_count); if (__kd_idx5 < 0 || (uint64_t)__kd_idx5 >= ((*(kd_self)).kd_st_name_len).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_st_name_len).ptr[__kd_idx5] = (((int64_t)(kd_nlen))); }
    { int64_t __kd_idx6 = ((*(kd_self)).kd_st_count); if (__kd_idx6 < 0 || (uint64_t)__kd_idx6 >= ((*(kd_self)).kd_st_f_start).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_st_f_start).ptr[__kd_idx6] = (0); }
    { int64_t __kd_idx7 = ((*(kd_self)).kd_st_count); if (__kd_idx7 < 0 || (uint64_t)__kd_idx7 >= ((*(kd_self)).kd_st_f_count).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_st_f_count).ptr[__kd_idx7] = (0); }
    uintptr_t kd_strow = (*(kd_self)).kd_st_count;
    {
        uintptr_t *__kd_pl8 = (&((*(kd_self)).kd_st_count));
        *__kd_pl8 = *__kd_pl8 + (1);
    }
    int64_t kd_stcode = (kd_ET_STRUCT_BASE + ((int64_t)(kd_strow)));
    int32_t kd_stn = kd_Em_tc_struct_node(kd_self, kd_tcrow);
    uintptr_t kd_s0 = (*(kd_self)).kd_sb_start;
    uintptr_t kd_s1 = (*(kd_self)).kd_sb_end;
    uintptr_t kd_cand = (*(kd_self)).kd_sb_len;
    int32_t kd_gnode = kd_slice_int32_t_get((*(kd_self)).kd_tc_node, ((uintptr_t)(kd_tcrow)));
    int32_t kd_pp = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_gnode)))).kd_a;
    uintptr_t kd_pi = 0;
    while ((kd_pp >= 0)) {
        uintptr_t kd_ppu = ((uintptr_t)(kd_pp));
        if (((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ppu)).kd_flags & kd_F_COMPTIME) != 0) && (kd_pi < kd_nargs))) {
            kd_Em_sb_push(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ppu)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ppu)).kd_xlen, true, kd_slice_int64_t_get(kd_args, kd_pi));
            kd_pi = kd_pi + (1);
        }
        kd_pp = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ppu)).kd_next;
    }
    uintptr_t kd_cend = (*(kd_self)).kd_sb_len;
    ((*(kd_self)).kd_sb_start) = (kd_cand);
    ((*(kd_self)).kd_sb_end) = (kd_cend);
    int64_t kd_sv_self0 = (*(kd_self)).kd_self_code;
    ((*(kd_self)).kd_self_code) = (kd_ET_NONE);
    int64_t kd_nf = 0;
    if ((kd_stn >= 0)) {
        int32_t kd_fc0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_stn)))).kd_a;
        while ((kd_fc0 >= 0)) {
            kd_nf = kd_nf + (1);
            kd_fc0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_fc0)))).kd_next;
        }
    }
    uintptr_t kd_fcap = ((uintptr_t)(kd_nf));
    if ((kd_fcap == 0)) {
        kd_fcap = 1;
    }
    kd_slice_int64_t kd_ftys = kd_slice_int64_t_alloc((uintptr_t)(kd_fcap));
    uintptr_t kd_fidx = 0;
    if ((kd_stn >= 0)) {
        int32_t kd_fcur0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_stn)))).kd_a;
        while ((kd_fcur0 >= 0)) {
            { int64_t __kd_idx9 = (kd_fidx); if (__kd_idx9 < 0 || (uint64_t)__kd_idx9 >= (kd_ftys).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_ftys).ptr[__kd_idx9] = (kd_Em_st_resolve_field(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_fcur0)))).kd_a)); }
            kd_fidx = kd_fidx + (1);
            kd_fcur0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_fcur0)))).kd_next;
        }
    }
    { int64_t __kd_idx10 = (kd_strow); if (__kd_idx10 < 0 || (uint64_t)__kd_idx10 >= ((*(kd_self)).kd_st_f_start).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_st_f_start).ptr[__kd_idx10] = (((int64_t)((*(kd_self)).kd_sf_count))); }
    if ((kd_stn >= 0)) {
        int32_t kd_fcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_stn)))).kd_a;
        kd_fidx = 0;
        while ((kd_fcur >= 0)) {
            uintptr_t kd_fu = ((uintptr_t)(kd_fcur));
            if (((*(kd_self)).kd_sf_count == ((*(kd_self)).kd_sf_name_off).len)) {
                kd_slice_int64_t kd_h0 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_sf_name_off).len * 2)));
                kd_slice_int64_t kd_h1 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_sf_name_len).len * 2)));
                kd_slice_int64_t kd_h2 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_sf_ty).len * 2)));
                uintptr_t kd_j0 = 0;
                while ((kd_j0 < (*(kd_self)).kd_sf_count)) {
                    { int64_t __kd_idx11 = (kd_j0); if (__kd_idx11 < 0 || (uint64_t)__kd_idx11 >= (kd_h0).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_h0).ptr[__kd_idx11] = (kd_slice_int64_t_get((*(kd_self)).kd_sf_name_off, kd_j0)); }
                    { int64_t __kd_idx12 = (kd_j0); if (__kd_idx12 < 0 || (uint64_t)__kd_idx12 >= (kd_h1).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_h1).ptr[__kd_idx12] = (kd_slice_int64_t_get((*(kd_self)).kd_sf_name_len, kd_j0)); }
                    { int64_t __kd_idx13 = (kd_j0); if (__kd_idx13 < 0 || (uint64_t)__kd_idx13 >= (kd_h2).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_h2).ptr[__kd_idx13] = (kd_slice_int64_t_get((*(kd_self)).kd_sf_ty, kd_j0)); }
                    kd_j0 = kd_j0 + (1);
                }
                free(((*(kd_self)).kd_sf_name_off).ptr);
                free(((*(kd_self)).kd_sf_name_len).ptr);
                free(((*(kd_self)).kd_sf_ty).ptr);
                ((*(kd_self)).kd_sf_name_off) = (kd_h0);
                ((*(kd_self)).kd_sf_name_len) = (kd_h1);
                ((*(kd_self)).kd_sf_ty) = (kd_h2);
            }
            { int64_t __kd_idx14 = ((*(kd_self)).kd_sf_count); if (__kd_idx14 < 0 || (uint64_t)__kd_idx14 >= ((*(kd_self)).kd_sf_name_off).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_sf_name_off).ptr[__kd_idx14] = (((int64_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xoff))); }
            { int64_t __kd_idx15 = ((*(kd_self)).kd_sf_count); if (__kd_idx15 < 0 || (uint64_t)__kd_idx15 >= ((*(kd_self)).kd_sf_name_len).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_sf_name_len).ptr[__kd_idx15] = (((int64_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xlen))); }
            { int64_t __kd_idx16 = ((*(kd_self)).kd_sf_count); if (__kd_idx16 < 0 || (uint64_t)__kd_idx16 >= ((*(kd_self)).kd_sf_ty).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_sf_ty).ptr[__kd_idx16] = (kd_slice_int64_t_get(kd_ftys, kd_fidx)); }
            {
                uintptr_t *__kd_pl17 = (&((*(kd_self)).kd_sf_count));
                *__kd_pl17 = *__kd_pl17 + (1);
            }
            kd_fidx = kd_fidx + (1);
            kd_fcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_next;
        }
    }
    free((kd_ftys).ptr);
    { int64_t __kd_idx18 = (kd_strow); if (__kd_idx18 < 0 || (uint64_t)__kd_idx18 >= ((*(kd_self)).kd_st_f_count).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_st_f_count).ptr[__kd_idx18] = (kd_nf); }
    int32_t kd_m0 = (0 - 1);
    if ((kd_stn >= 0)) {
        kd_m0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_stn)))).kd_b;
    }
    if ((kd_m0 >= 0)) {
        int64_t kd_sv_self = (*(kd_self)).kd_self_code;
        ((*(kd_self)).kd_self_code) = (kd_stcode);
        int32_t kd_mp = kd_m0;
        while ((kd_mp >= 0)) {
            kd_Em_pt_note_fn(kd_self, kd_a, kd_mp);
            kd_mp = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_mp)))).kd_next;
        }
        int32_t kd_m = kd_m0;
        while ((kd_m >= 0)) {
            uintptr_t kd_mu = ((uintptr_t)(kd_m));
            int64_t kd_mps = ((int64_t)((*(kd_self)).kd_fp_count));
            int64_t kd_mpc = 0;
            int32_t kd_p1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu)).kd_a;
            int64_t kd_pidx = 0;
            while ((kd_p1 >= 0)) {
                uintptr_t kd_pu1 = ((uintptr_t)(kd_p1));
                bool kd_is_self = ((kd_pidx == 0) && kd_str_eq((( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xoff) }), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"self", .len = 4 })));
                if (kd_is_self) {
                    kd_Em_push_fp(kd_self, kd_a, kd_Em_mt_self_ty(kd_self, kd_a, kd_p1, kd_stcode, kd_strow));
                } else {
                    kd_Em_intern_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_a);
                    kd_Em_push_fp(kd_self, kd_a, kd_Em_resolve_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_a));
                }
                kd_mpc = kd_mpc + (1);
                kd_pidx = kd_pidx + (1);
                kd_p1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_next;
            }
            kd_Em_intern_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu)).kd_b);
            kd_Em_push_mt(kd_self, kd_a, kd_stcode, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu)).kd_xlen, kd_Em_resolve_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu)).kd_b), kd_m, kd_mps, kd_mpc);
            { int64_t __kd_idx19 = (((*(kd_self)).kd_mt_count - 1)); if (__kd_idx19 < 0 || (uint64_t)__kd_idx19 >= ((*(kd_self)).kd_mt_si).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_mt_si).ptr[__kd_idx19] = (kd_stcode); }
            kd_m = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu)).kd_next;
        }
        uintptr_t kd_sarow = (*(kd_self)).kd_sa_count;
        uintptr_t kd_k = 0;
        while ((kd_k < kd_nargs)) {
            if (((*(kd_self)).kd_sa_count == ((*(kd_self)).kd_sa_code).len)) {
                kd_slice_int64_t kd_sg = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_sa_code).len * 2)));
                uintptr_t kd_sk = 0;
                while ((kd_sk < (*(kd_self)).kd_sa_count)) {
                    { int64_t __kd_idx20 = (kd_sk); if (__kd_idx20 < 0 || (uint64_t)__kd_idx20 >= (kd_sg).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_sg).ptr[__kd_idx20] = (kd_slice_int64_t_get((*(kd_self)).kd_sa_code, kd_sk)); }
                    kd_sk = kd_sk + (1);
                }
                free(((*(kd_self)).kd_sa_code).ptr);
                ((*(kd_self)).kd_sa_code) = (kd_sg);
            }
            { int64_t __kd_idx21 = ((*(kd_self)).kd_sa_count); if (__kd_idx21 < 0 || (uint64_t)__kd_idx21 >= ((*(kd_self)).kd_sa_code).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_sa_code).ptr[__kd_idx21] = (kd_slice_int64_t_get(kd_args, kd_k)); }
            {
                uintptr_t *__kd_pl22 = (&((*(kd_self)).kd_sa_count));
                *__kd_pl22 = *__kd_pl22 + (1);
            }
            kd_k = kd_k + (1);
        }
        if (((*(kd_self)).kd_si_count == ((*(kd_self)).kd_si_st).len)) {
            kd_slice_int64_t kd_v1 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_si_st).len * 2)));
            kd_slice_int64_t kd_v2 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_si_tc).len * 2)));
            kd_slice_int64_t kd_v3 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_si_astart).len * 2)));
            kd_slice_int64_t kd_v4 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_si_acount).len * 2)));
            uintptr_t kd_iv = 0;
            while ((kd_iv < (*(kd_self)).kd_si_count)) {
                { int64_t __kd_idx23 = (kd_iv); if (__kd_idx23 < 0 || (uint64_t)__kd_idx23 >= (kd_v1).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_v1).ptr[__kd_idx23] = (kd_slice_int64_t_get((*(kd_self)).kd_si_st, kd_iv)); }
                { int64_t __kd_idx24 = (kd_iv); if (__kd_idx24 < 0 || (uint64_t)__kd_idx24 >= (kd_v2).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_v2).ptr[__kd_idx24] = (kd_slice_int64_t_get((*(kd_self)).kd_si_tc, kd_iv)); }
                { int64_t __kd_idx25 = (kd_iv); if (__kd_idx25 < 0 || (uint64_t)__kd_idx25 >= (kd_v3).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_v3).ptr[__kd_idx25] = (kd_slice_int64_t_get((*(kd_self)).kd_si_astart, kd_iv)); }
                { int64_t __kd_idx26 = (kd_iv); if (__kd_idx26 < 0 || (uint64_t)__kd_idx26 >= (kd_v4).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_v4).ptr[__kd_idx26] = (kd_slice_int64_t_get((*(kd_self)).kd_si_acount, kd_iv)); }
                kd_iv = kd_iv + (1);
            }
            free(((*(kd_self)).kd_si_st).ptr);
            free(((*(kd_self)).kd_si_tc).ptr);
            free(((*(kd_self)).kd_si_astart).ptr);
            free(((*(kd_self)).kd_si_acount).ptr);
            ((*(kd_self)).kd_si_st) = (kd_v1);
            ((*(kd_self)).kd_si_tc) = (kd_v2);
            ((*(kd_self)).kd_si_astart) = (kd_v3);
            ((*(kd_self)).kd_si_acount) = (kd_v4);
        }
        { int64_t __kd_idx27 = ((*(kd_self)).kd_si_count); if (__kd_idx27 < 0 || (uint64_t)__kd_idx27 >= ((*(kd_self)).kd_si_st).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_si_st).ptr[__kd_idx27] = (kd_stcode); }
        { int64_t __kd_idx28 = ((*(kd_self)).kd_si_count); if (__kd_idx28 < 0 || (uint64_t)__kd_idx28 >= ((*(kd_self)).kd_si_tc).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_si_tc).ptr[__kd_idx28] = (kd_tcrow); }
        { int64_t __kd_idx29 = ((*(kd_self)).kd_si_count); if (__kd_idx29 < 0 || (uint64_t)__kd_idx29 >= ((*(kd_self)).kd_si_astart).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_si_astart).ptr[__kd_idx29] = (((int64_t)(kd_sarow))); }
        { int64_t __kd_idx30 = ((*(kd_self)).kd_si_count); if (__kd_idx30 < 0 || (uint64_t)__kd_idx30 >= ((*(kd_self)).kd_si_acount).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_si_acount).ptr[__kd_idx30] = (((int64_t)(kd_nargs))); }
        int64_t kd_sirow = ((int64_t)((*(kd_self)).kd_si_count));
        {
            uintptr_t *__kd_pl31 = (&((*(kd_self)).kd_si_count));
            *__kd_pl31 = *__kd_pl31 + (1);
        }
        if (((*(kd_self)).kd_pq_count == ((*(kd_self)).kd_pq_si).len)) {
            kd_slice_int64_t kd_qg = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_pq_si).len * 2)));
            uintptr_t kd_qi = 0;
            while ((kd_qi < (*(kd_self)).kd_pq_count)) {
                { int64_t __kd_idx32 = (kd_qi); if (__kd_idx32 < 0 || (uint64_t)__kd_idx32 >= (kd_qg).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_qg).ptr[__kd_idx32] = (kd_slice_int64_t_get((*(kd_self)).kd_pq_si, kd_qi)); }
                kd_qi = kd_qi + (1);
            }
            free(((*(kd_self)).kd_pq_si).ptr);
            ((*(kd_self)).kd_pq_si) = (kd_qg);
        }
        { int64_t __kd_idx33 = ((*(kd_self)).kd_pq_count); if (__kd_idx33 < 0 || (uint64_t)__kd_idx33 >= ((*(kd_self)).kd_pq_si).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_pq_si).ptr[__kd_idx33] = (kd_sirow); }
        {
            uintptr_t *__kd_pl34 = (&((*(kd_self)).kd_pq_count));
            *__kd_pl34 = *__kd_pl34 + (1);
        }
        ((*(kd_self)).kd_self_code) = (kd_sv_self);
    }
    ((*(kd_self)).kd_self_code) = (kd_sv_self0);
    ((*(kd_self)).kd_sb_start) = (kd_s0);
    ((*(kd_self)).kd_sb_end) = (kd_s1);
    ((*(kd_self)).kd_sb_len) = (kd_cand);
    return (kd_stcode);
}

int64_t kd_Em_mt_self_ty(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_pnode, int64_t kd_stcode, uintptr_t kd_strow) {
    uintptr_t kd_pu = ((uintptr_t)(kd_pnode));
    int32_t kd_tn = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_a;
    if ((kd_tn >= 0)) {
        uintptr_t kd_tu = ((uintptr_t)(kd_tn));
        int64_t kd_comp = ((((kd_F_OPT | kd_F_ERR) | kd_F_SLICE) | kd_F_ARRLIT) | kd_F_ARRPARAM);
        if (((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_tu)).kd_flags & kd_F_PTR) != 0) && (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_tu)).kd_flags & kd_comp) == 0))) {
            kd_slice_uint8_t kd_pn = kd_Em_tname(kd_self, kd_tn);
            if ((kd_str_eq(kd_pn, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"Self", .len = 4 })) || kd_str_eq(kd_pn, kd_Em_st_name_text(kd_self, kd_strow)))) {
                return (kd_Em_pt_intern(kd_self, kd_a, kd_stcode, true));
            }
        }
    }
    return (kd_stcode);
}

int64_t kd_Em_app_ty(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n, bool kd_inst) {
    int64_t kd_tcrow = kd_Em_tc_row_of(kd_self, kd_Em_tname(kd_self, kd_n));
    if ((kd_tcrow < 0)) {
        return (kd_ET_NONE);
    }
    uintptr_t kd_nargs = 0;
    int32_t kd_arg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_n)))).kd_a;
    while ((kd_arg >= 0)) {
        kd_nargs = kd_nargs + (1);
        kd_arg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_arg)))).kd_next;
    }
    uintptr_t kd_cap = kd_nargs;
    if ((kd_cap == 0)) {
        kd_cap = 1;
    }
    kd_slice_int64_t kd_codes = kd_slice_int64_t_alloc((uintptr_t)(kd_cap));
    bool kd_ok = true;
    uintptr_t kd_i = 0;
    kd_arg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_n)))).kd_a;
    while ((kd_arg >= 0)) {
        uintptr_t kd_au = ((uintptr_t)(kd_arg));
        int64_t kd_c = kd_ET_NONE;
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_flags & kd_F_APP) != 0)) {
            kd_c = kd_Em_app_ty(kd_self, kd_a, kd_arg, kd_inst);
        } else {
            kd_c = kd_Em_base_code(kd_self, kd_Em_tname(kd_self, kd_arg));
        }
        if ((kd_c == kd_ET_NONE)) {
            kd_ok = false;
        }
        { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_codes).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_codes).ptr[__kd_idx0] = (kd_c); }
        kd_i = kd_i + (1);
        kd_arg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_next;
    }
    int64_t kd_out = kd_ET_NONE;
    if (kd_ok) {
        if (kd_inst) {
            kd_out = kd_Em_instantiate_ctor(kd_self, kd_a, kd_tcrow, kd_codes, kd_nargs);
        } else {
            kd_slice_uint8_t kd_mangled = kd_Em_app_name(kd_self, kd_a, kd_tcrow, kd_codes, kd_nargs);
            kd_out = kd_Em_st_code_of(kd_self, kd_mangled);
            free((kd_mangled).ptr);
        }
    }
    free((kd_codes).ptr);
    return (kd_out);
}

void kd_Em_alias_collect(kd_struct_Em* kd_self, kd_allocator kd_a) {
    int32_t kd_cur = (*(kd_self)).kd_root;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u = ((uintptr_t)(kd_cur));
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_CONST) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b >= 0))) {
            uintptr_t kd_bu = ((uintptr_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b));
            if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bu)).kd_kind == kd_ND_CALL)) {
                int64_t kd_tcrow = kd_Em_tc_row_of(kd_self, kd_Em_xname(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b));
                if ((kd_tcrow >= 0)) {
                    int64_t kd_code = kd_Em_app_expr_ty(kd_self, kd_a, kd_tcrow, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
                    if ((kd_code != kd_ET_NONE)) {
                        if (((*(kd_self)).kd_al_count == ((*(kd_self)).kd_al_noff).len)) {
                            kd_slice_int64_t kd_g1 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_al_noff).len * 2)));
                            kd_slice_int64_t kd_g2 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_al_nlen).len * 2)));
                            kd_slice_int64_t kd_g3 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_al_code).len * 2)));
                            uintptr_t kd_i = 0;
                            while ((kd_i < (*(kd_self)).kd_al_count)) {
                                { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_g1).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g1).ptr[__kd_idx0] = (kd_slice_int64_t_get((*(kd_self)).kd_al_noff, kd_i)); }
                                { int64_t __kd_idx1 = (kd_i); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_g2).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g2).ptr[__kd_idx1] = (kd_slice_int64_t_get((*(kd_self)).kd_al_nlen, kd_i)); }
                                { int64_t __kd_idx2 = (kd_i); if (__kd_idx2 < 0 || (uint64_t)__kd_idx2 >= (kd_g3).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g3).ptr[__kd_idx2] = (kd_slice_int64_t_get((*(kd_self)).kd_al_code, kd_i)); }
                                kd_i = kd_i + (1);
                            }
                            free(((*(kd_self)).kd_al_noff).ptr);
                            free(((*(kd_self)).kd_al_nlen).ptr);
                            free(((*(kd_self)).kd_al_code).ptr);
                            ((*(kd_self)).kd_al_noff) = (kd_g1);
                            ((*(kd_self)).kd_al_nlen) = (kd_g2);
                            ((*(kd_self)).kd_al_code) = (kd_g3);
                        }
                        { int64_t __kd_idx3 = ((*(kd_self)).kd_al_count); if (__kd_idx3 < 0 || (uint64_t)__kd_idx3 >= ((*(kd_self)).kd_al_noff).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_al_noff).ptr[__kd_idx3] = (((int64_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff))); }
                        { int64_t __kd_idx4 = ((*(kd_self)).kd_al_count); if (__kd_idx4 < 0 || (uint64_t)__kd_idx4 >= ((*(kd_self)).kd_al_nlen).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_al_nlen).ptr[__kd_idx4] = (((int64_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen))); }
                        { int64_t __kd_idx5 = ((*(kd_self)).kd_al_count); if (__kd_idx5 < 0 || (uint64_t)__kd_idx5 >= ((*(kd_self)).kd_al_code).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_al_code).ptr[__kd_idx5] = (kd_code); }
                        {
                            uintptr_t *__kd_pl6 = (&((*(kd_self)).kd_al_count));
                            *__kd_pl6 = *__kd_pl6 + (1);
                        }
                    }
                }
            }
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_next;
    }
}

int64_t kd_Em_app_expr_ty(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_tcrow, int32_t kd_calln) {
    int32_t kd_gnode = kd_slice_int32_t_get((*(kd_self)).kd_tc_node, ((uintptr_t)(kd_tcrow)));
    int64_t kd_nparams = 0;
    int32_t kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_gnode)))).kd_a;
    while ((kd_p >= 0)) {
        kd_nparams = kd_nparams + (1);
        kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_p)))).kd_next;
    }
    int64_t kd_nargs = 0;
    int32_t kd_arg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_calln)))).kd_a;
    while ((kd_arg >= 0)) {
        kd_nargs = kd_nargs + (1);
        kd_arg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_arg)))).kd_next;
    }
    if ((kd_nargs != kd_nparams)) {
        return (kd_ET_NONE);
    }
    uintptr_t kd_cap = ((uintptr_t)(kd_nargs));
    if ((kd_cap == 0)) {
        kd_cap = 1;
    }
    kd_slice_int64_t kd_codes = kd_slice_int64_t_alloc((uintptr_t)(kd_cap));
    bool kd_ok = true;
    uintptr_t kd_i = 0;
    kd_arg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_calln)))).kd_a;
    while ((kd_arg >= 0)) {
        uintptr_t kd_au = ((uintptr_t)(kd_arg));
        int64_t kd_c = kd_ET_NONE;
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_kind == kd_ND_IDENT)) {
            kd_c = kd_Em_base_code(kd_self, kd_Em_xname(kd_self, kd_arg));
        } else if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_kind == kd_ND_CALL)) {
            int64_t kd_ntc = kd_Em_tc_row_of(kd_self, kd_Em_xname(kd_self, kd_arg));
            if ((kd_ntc >= 0)) {
                kd_c = kd_Em_app_expr_ty(kd_self, kd_a, kd_ntc, kd_arg);
            }
        }
        if ((kd_c == kd_ET_NONE)) {
            kd_ok = false;
        }
        { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_codes).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_codes).ptr[__kd_idx0] = (kd_c); }
        kd_i = kd_i + (1);
        kd_arg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_next;
    }
    int64_t kd_out = kd_ET_NONE;
    if (kd_ok) {
        kd_out = kd_Em_instantiate_ctor(kd_self, kd_a, kd_tcrow, kd_codes, ((uintptr_t)(kd_nargs)));
    }
    free((kd_codes).ptr);
    return (kd_out);
}

int64_t kd_Em_app_expr_lookup(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_tcrow, int32_t kd_calln) {
    uintptr_t kd_nargs = 0;
    int32_t kd_arg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_calln)))).kd_a;
    while ((kd_arg >= 0)) {
        kd_nargs = kd_nargs + (1);
        kd_arg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_arg)))).kd_next;
    }
    uintptr_t kd_cap = kd_nargs;
    if ((kd_cap == 0)) {
        kd_cap = 1;
    }
    kd_slice_int64_t kd_codes = kd_slice_int64_t_alloc((uintptr_t)(kd_cap));
    bool kd_ok = true;
    uintptr_t kd_i = 0;
    kd_arg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_calln)))).kd_a;
    while ((kd_arg >= 0)) {
        uintptr_t kd_au = ((uintptr_t)(kd_arg));
        int64_t kd_c = kd_ET_NONE;
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_kind == kd_ND_IDENT)) {
            kd_c = kd_Em_base_code(kd_self, kd_Em_xname(kd_self, kd_arg));
        } else if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_kind == kd_ND_CALL)) {
            int64_t kd_ntc = kd_Em_tc_row_of(kd_self, kd_Em_xname(kd_self, kd_arg));
            if ((kd_ntc >= 0)) {
                kd_c = kd_Em_app_expr_lookup(kd_self, kd_a, kd_ntc, kd_arg);
            }
        }
        if ((kd_c == kd_ET_NONE)) {
            kd_ok = false;
        }
        { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_codes).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_codes).ptr[__kd_idx0] = (kd_c); }
        kd_i = kd_i + (1);
        kd_arg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_next;
    }
    int64_t kd_out = kd_ET_NONE;
    if (kd_ok) {
        kd_slice_uint8_t kd_mangled = kd_Em_app_name(kd_self, kd_a, kd_tcrow, kd_codes, kd_nargs);
        kd_out = kd_Em_st_code_of(kd_self, kd_mangled);
        free((kd_mangled).ptr);
    }
    free((kd_codes).ptr);
    return (kd_out);
}

void kd_Em_drain_pending(kd_struct_Em* kd_self, kd_allocator kd_a) {
    while (((*(kd_self)).kd_pq_next < (*(kd_self)).kd_pq_count)) {
        uintptr_t kd_ii = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_pq_si, (*(kd_self)).kd_pq_next)));
        {
            uintptr_t *__kd_pl0 = (&((*(kd_self)).kd_pq_next));
            *__kd_pl0 = *__kd_pl0 + (1);
        }
        uintptr_t kd_s0 = (*(kd_self)).kd_sb_start;
        uintptr_t kd_s1 = (*(kd_self)).kd_sb_end;
        uintptr_t kd_cand = (*(kd_self)).kd_sb_len;
        int64_t kd_sv_self = (*(kd_self)).kd_self_code;
        kd_Em_sb_activate_si(kd_self, kd_a, kd_ii);
        uintptr_t kd_strow = ((uintptr_t)((kd_slice_int64_t_get((*(kd_self)).kd_si_st, kd_ii) - kd_ET_STRUCT_BASE)));
        int32_t kd_stn = kd_Em_tc_struct_node(kd_self, kd_slice_int64_t_get((*(kd_self)).kd_si_tc, kd_ii));
        int32_t kd_m = (0 - 1);
        if ((kd_stn >= 0)) {
            kd_m = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_stn)))).kd_b;
        }
        while ((kd_m >= 0)) {
            uintptr_t kd_mu = ((uintptr_t)(kd_m));
            kd_Em_push_scope(kd_self, kd_a, false, (0 - 1), (0 - 1));
            int32_t kd_p1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu)).kd_a;
            int64_t kd_pidx = 0;
            while ((kd_p1 >= 0)) {
                uintptr_t kd_pu1 = ((uintptr_t)(kd_p1));
                bool kd_is_self = ((kd_pidx == 0) && kd_str_eq((( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xoff) }), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"self", .len = 4 })));
                if (kd_is_self) {
                    kd_Em_push_vt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xlen, kd_Em_mt_self_ty(kd_self, kd_a, kd_p1, kd_slice_int64_t_get((*(kd_self)).kd_si_st, kd_ii), kd_strow));
                } else {
                    kd_Em_push_vt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xlen, kd_Em_resolve_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_a));
                }
                kd_pidx = kd_pidx + (1);
                kd_p1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_next;
            }
            int32_t kd_bs = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu)).kd_c)))).kd_a;
            while ((kd_bs >= 0)) {
                kd_Em_intern_stmt(kd_self, kd_a, kd_bs);
                kd_bs = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_bs)))).kd_next;
            }
            kd_Em_pop_scope(kd_self);
            kd_m = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu)).kd_next;
        }
        ((*(kd_self)).kd_sb_start) = (kd_s0);
        ((*(kd_self)).kd_sb_end) = (kd_s1);
        ((*(kd_self)).kd_sb_len) = (kd_cand);
        ((*(kd_self)).kd_self_code) = (kd_sv_self);
    }
}

void kd_Em_st_collect(kd_struct_Em* kd_self, kd_allocator kd_a) {
    int32_t kd_cur = (*(kd_self)).kd_root;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u = ((uintptr_t)(kd_cur));
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_STRUCT)) {
            if (((*(kd_self)).kd_st_count == ((*(kd_self)).kd_st_name_off).len)) {
                kd_slice_int64_t kd_g0 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_st_name_off).len * 2)));
                kd_slice_int64_t kd_g1 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_st_name_len).len * 2)));
                kd_slice_int64_t kd_g2 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_st_f_start).len * 2)));
                kd_slice_int64_t kd_g3 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_st_f_count).len * 2)));
                uintptr_t kd_i0 = 0;
                while ((kd_i0 < (*(kd_self)).kd_st_count)) {
                    { int64_t __kd_idx0 = (kd_i0); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_g0).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g0).ptr[__kd_idx0] = (kd_slice_int64_t_get((*(kd_self)).kd_st_name_off, kd_i0)); }
                    { int64_t __kd_idx1 = (kd_i0); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_g1).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g1).ptr[__kd_idx1] = (kd_slice_int64_t_get((*(kd_self)).kd_st_name_len, kd_i0)); }
                    { int64_t __kd_idx2 = (kd_i0); if (__kd_idx2 < 0 || (uint64_t)__kd_idx2 >= (kd_g2).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g2).ptr[__kd_idx2] = (kd_slice_int64_t_get((*(kd_self)).kd_st_f_start, kd_i0)); }
                    { int64_t __kd_idx3 = (kd_i0); if (__kd_idx3 < 0 || (uint64_t)__kd_idx3 >= (kd_g3).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g3).ptr[__kd_idx3] = (kd_slice_int64_t_get((*(kd_self)).kd_st_f_count, kd_i0)); }
                    kd_i0 = kd_i0 + (1);
                }
                free(((*(kd_self)).kd_st_name_off).ptr);
                free(((*(kd_self)).kd_st_name_len).ptr);
                free(((*(kd_self)).kd_st_f_start).ptr);
                free(((*(kd_self)).kd_st_f_count).ptr);
                ((*(kd_self)).kd_st_name_off) = (kd_g0);
                ((*(kd_self)).kd_st_name_len) = (kd_g1);
                ((*(kd_self)).kd_st_f_start) = (kd_g2);
                ((*(kd_self)).kd_st_f_count) = (kd_g3);
            }
            { int64_t __kd_idx4 = ((*(kd_self)).kd_st_count); if (__kd_idx4 < 0 || (uint64_t)__kd_idx4 >= ((*(kd_self)).kd_st_name_off).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_st_name_off).ptr[__kd_idx4] = (((int64_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff))); }
            { int64_t __kd_idx5 = ((*(kd_self)).kd_st_count); if (__kd_idx5 < 0 || (uint64_t)__kd_idx5 >= ((*(kd_self)).kd_st_name_len).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_st_name_len).ptr[__kd_idx5] = (((int64_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen))); }
            { int64_t __kd_idx6 = ((*(kd_self)).kd_st_count); if (__kd_idx6 < 0 || (uint64_t)__kd_idx6 >= ((*(kd_self)).kd_st_f_start).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_st_f_start).ptr[__kd_idx6] = (0); }
            { int64_t __kd_idx7 = ((*(kd_self)).kd_st_count); if (__kd_idx7 < 0 || (uint64_t)__kd_idx7 >= ((*(kd_self)).kd_st_f_count).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_st_f_count).ptr[__kd_idx7] = (0); }
            {
                uintptr_t *__kd_pl8 = (&((*(kd_self)).kd_st_count));
                *__kd_pl8 = *__kd_pl8 + (1);
            }
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_next;
    }
    uintptr_t kd_sid = 0;
    kd_cur = (*(kd_self)).kd_root;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u2 = ((uintptr_t)(kd_cur));
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u2)).kd_kind == kd_ND_STRUCT)) {
            { int64_t __kd_idx9 = (kd_sid); if (__kd_idx9 < 0 || (uint64_t)__kd_idx9 >= ((*(kd_self)).kd_st_f_start).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_st_f_start).ptr[__kd_idx9] = (((int64_t)((*(kd_self)).kd_sf_count))); }
            int64_t kd_nf = 0;
            int32_t kd_fcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u2)).kd_a;
            while ((kd_fcur >= 0)) {
                uintptr_t kd_fu = ((uintptr_t)(kd_fcur));
                int64_t kd_fty = kd_Em_st_resolve_field(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_a);
                if (((*(kd_self)).kd_sf_count == ((*(kd_self)).kd_sf_name_off).len)) {
                    kd_slice_int64_t kd_h0 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_sf_name_off).len * 2)));
                    kd_slice_int64_t kd_h1 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_sf_name_len).len * 2)));
                    kd_slice_int64_t kd_h2 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_sf_ty).len * 2)));
                    uintptr_t kd_j0 = 0;
                    while ((kd_j0 < (*(kd_self)).kd_sf_count)) {
                        { int64_t __kd_idx10 = (kd_j0); if (__kd_idx10 < 0 || (uint64_t)__kd_idx10 >= (kd_h0).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_h0).ptr[__kd_idx10] = (kd_slice_int64_t_get((*(kd_self)).kd_sf_name_off, kd_j0)); }
                        { int64_t __kd_idx11 = (kd_j0); if (__kd_idx11 < 0 || (uint64_t)__kd_idx11 >= (kd_h1).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_h1).ptr[__kd_idx11] = (kd_slice_int64_t_get((*(kd_self)).kd_sf_name_len, kd_j0)); }
                        { int64_t __kd_idx12 = (kd_j0); if (__kd_idx12 < 0 || (uint64_t)__kd_idx12 >= (kd_h2).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_h2).ptr[__kd_idx12] = (kd_slice_int64_t_get((*(kd_self)).kd_sf_ty, kd_j0)); }
                        kd_j0 = kd_j0 + (1);
                    }
                    free(((*(kd_self)).kd_sf_name_off).ptr);
                    free(((*(kd_self)).kd_sf_name_len).ptr);
                    free(((*(kd_self)).kd_sf_ty).ptr);
                    ((*(kd_self)).kd_sf_name_off) = (kd_h0);
                    ((*(kd_self)).kd_sf_name_len) = (kd_h1);
                    ((*(kd_self)).kd_sf_ty) = (kd_h2);
                }
                { int64_t __kd_idx13 = ((*(kd_self)).kd_sf_count); if (__kd_idx13 < 0 || (uint64_t)__kd_idx13 >= ((*(kd_self)).kd_sf_name_off).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_sf_name_off).ptr[__kd_idx13] = (((int64_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xoff))); }
                { int64_t __kd_idx14 = ((*(kd_self)).kd_sf_count); if (__kd_idx14 < 0 || (uint64_t)__kd_idx14 >= ((*(kd_self)).kd_sf_name_len).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_sf_name_len).ptr[__kd_idx14] = (((int64_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xlen))); }
                { int64_t __kd_idx15 = ((*(kd_self)).kd_sf_count); if (__kd_idx15 < 0 || (uint64_t)__kd_idx15 >= ((*(kd_self)).kd_sf_ty).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_sf_ty).ptr[__kd_idx15] = (kd_fty); }
                {
                    uintptr_t *__kd_pl16 = (&((*(kd_self)).kd_sf_count));
                    *__kd_pl16 = *__kd_pl16 + (1);
                }
                kd_nf = kd_nf + (1);
                kd_fcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_next;
            }
            { int64_t __kd_idx17 = (kd_sid); if (__kd_idx17 < 0 || (uint64_t)__kd_idx17 >= ((*(kd_self)).kd_st_f_count).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_st_f_count).ptr[__kd_idx17] = (kd_nf); }
            kd_sid = kd_sid + (1);
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u2)).kd_next;
    }
}

int64_t kd_Em_st_resolve_field(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_tn) {
    uintptr_t kd_u = ((uintptr_t)(kd_tn));
    int64_t kd_base = kd_ET_NONE;
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_APP) != 0)) {
        kd_base = kd_Em_app_ty(kd_self, kd_a, kd_tn, true);
    } else {
        kd_slice_uint8_t kd_fbn = kd_Em_tname(kd_self, kd_tn);
        int64_t kd_fbi = kd_Em_sb_find(kd_self, kd_fbn, true);
        if ((kd_fbi >= 0)) {
            kd_base = kd_slice_int64_t_get((*(kd_self)).kd_sb_val, ((uintptr_t)(kd_fbi)));
        } else {
            kd_base = kd_et_from_name(kd_fbn);
            if ((kd_base == kd_ET_NONE)) {
                kd_base = kd_Em_st_code_of(kd_self, kd_fbn);
            }
            if ((kd_base == kd_ET_NONE)) {
                kd_base = kd_Em_al_code_of(kd_self, kd_fbn);
            }
        }
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_PTR) != 0)) {
        if ((kd_base == kd_ET_NONE)) {
            return (kd_ET_I64);
        }
        return (kd_Em_pt_intern(kd_self, kd_a, kd_base, false));
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_SLICE) != 0)) {
        if ((kd_base == kd_ET_NONE)) {
            return (kd_ET_I64);
        }
        kd_Em_intern_elem(kd_self, kd_a, kd_base);
        return (kd_et_slice_of(kd_base));
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_ARRLIT) != 0)) {
        if ((kd_base == kd_ET_NONE)) {
            return (kd_ET_I64);
        }
        return (kd_Em_arr_intern(kd_self, kd_a, kd_base, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val));
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_OPT) != 0)) {
        if ((kd_base == kd_ET_NONE)) {
            return (kd_ET_I64);
        }
        return (kd_Em_opt_intern(kd_self, kd_a, kd_base));
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_ERR) != 0)) {
        if ((kd_base == kd_ET_NONE)) {
            return (kd_ET_I64);
        }
        return (kd_Em_eu_intern(kd_self, kd_a, kd_base));
    }
    if ((kd_base == kd_ET_NONE)) {
        return (kd_ET_I64);
    }
    return (kd_base);
}

int64_t kd_Em_base_code(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name) {
    int64_t kd_bi = kd_Em_sb_find(kd_self, kd_name, true);
    if ((kd_bi >= 0)) {
        return (kd_slice_int64_t_get((*(kd_self)).kd_sb_val, ((uintptr_t)(kd_bi))));
    }
    if ((((*(kd_self)).kd_self_code != kd_ET_NONE) && kd_str_eq(kd_name, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"Self", .len = 4 })))) {
        return ((*(kd_self)).kd_self_code);
    }
    int64_t kd_t = kd_et_from_name(kd_name);
    if ((kd_t != kd_ET_NONE)) {
        return (kd_t);
    }
    int64_t kd_st = kd_Em_st_code_of(kd_self, kd_name);
    if ((kd_st != kd_ET_NONE)) {
        return (kd_st);
    }
    int64_t kd_en = kd_Em_en_code_of(kd_self, kd_name);
    if ((kd_en != kd_ET_NONE)) {
        return (kd_en);
    }
    int64_t kd_un = kd_Em_un_code_of(kd_self, kd_name);
    if ((kd_un != kd_ET_NONE)) {
        return (kd_un);
    }
    return (kd_Em_al_code_of(kd_self, kd_name));
}

int64_t kd_Em_en_code_of(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_en_count)) {
        uintptr_t kd_off = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_en_name_off, kd_i)));
        uintptr_t kd_len = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_en_name_len, kd_i)));
        if (kd_str_eq((( (kd_off) < 0 || ((kd_off + kd_len)) < (kd_off) || ((kd_off + kd_len)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_off), .len = ((kd_off + kd_len)) - (kd_off) }), kd_name)) {
            return ((kd_ET_ENUM_BASE + ((int64_t)(kd_i))));
        }
        kd_i = kd_i + (1);
    }
    return (kd_ET_NONE);
}

kd_slice_uint8_t kd_Em_en_name_of(kd_struct_Em* kd_self, int64_t kd_ecode) {
    uintptr_t kd_i = ((uintptr_t)((kd_ecode - kd_ET_ENUM_BASE)));
    uintptr_t kd_off = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_en_name_off, kd_i)));
    uintptr_t kd_len = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_en_name_len, kd_i)));
    return ((( (kd_off) < 0 || ((kd_off + kd_len)) < (kd_off) || ((kd_off + kd_len)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_off), .len = ((kd_off + kd_len)) - (kd_off) }));
}

kd_slice_uint8_t kd_Em_en_c_name(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_ecode) {
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_enum_", .len = 8 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_en_name_of(kd_self, kd_ecode));
    kd_slice_uint8_t kd_out = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    return (kd_out);
}

int64_t kd_Em_opt_intern(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_inner) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_opt_count)) {
        if ((kd_slice_int64_t_get((*(kd_self)).kd_opt_inners, kd_i) == kd_inner)) {
            return ((kd_ET_OPT_BASE + ((int64_t)(kd_i))));
        }
        kd_i = kd_i + (1);
    }
    if (((*(kd_self)).kd_opt_count == ((*(kd_self)).kd_opt_inners).len)) {
        kd_slice_int64_t kd_g = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_opt_inners).len * 2)));
        uintptr_t kd_j = 0;
        while ((kd_j < (*(kd_self)).kd_opt_count)) {
            { int64_t __kd_idx0 = (kd_j); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_g).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g).ptr[__kd_idx0] = (kd_slice_int64_t_get((*(kd_self)).kd_opt_inners, kd_j)); }
            kd_j = kd_j + (1);
        }
        free(((*(kd_self)).kd_opt_inners).ptr);
        ((*(kd_self)).kd_opt_inners) = (kd_g);
    }
    { int64_t __kd_idx1 = ((*(kd_self)).kd_opt_count); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= ((*(kd_self)).kd_opt_inners).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_opt_inners).ptr[__kd_idx1] = (kd_inner); }
    {
        uintptr_t *__kd_pl2 = (&((*(kd_self)).kd_opt_count));
        *__kd_pl2 = *__kd_pl2 + (1);
    }
    return (((kd_ET_OPT_BASE + ((int64_t)((*(kd_self)).kd_opt_count))) - 1));
}

int64_t kd_Em_opt_inner_of(kd_struct_Em* kd_self, int64_t kd_t) {
    return (kd_slice_int64_t_get((*(kd_self)).kd_opt_inners, ((uintptr_t)((kd_t - kd_ET_OPT_BASE)))));
}

kd_slice_uint8_t kd_Em_opt_c_name(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t) {
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_opt_", .len = 7 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_mangle_of(kd_self, kd_a, kd_Em_opt_inner_of(kd_self, kd_t)));
    kd_slice_uint8_t kd_out = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    return (kd_out);
}

int64_t kd_Em_eu_intern(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_payload) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_eu_count)) {
        if ((kd_slice_int64_t_get((*(kd_self)).kd_eu_payloads, kd_i) == kd_payload)) {
            return ((kd_ET_ERRU_BASE + ((int64_t)(kd_i))));
        }
        kd_i = kd_i + (1);
    }
    if (((*(kd_self)).kd_eu_count == ((*(kd_self)).kd_eu_payloads).len)) {
        kd_slice_int64_t kd_g = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_eu_payloads).len * 2)));
        uintptr_t kd_j = 0;
        while ((kd_j < (*(kd_self)).kd_eu_count)) {
            { int64_t __kd_idx0 = (kd_j); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_g).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g).ptr[__kd_idx0] = (kd_slice_int64_t_get((*(kd_self)).kd_eu_payloads, kd_j)); }
            kd_j = kd_j + (1);
        }
        free(((*(kd_self)).kd_eu_payloads).ptr);
        ((*(kd_self)).kd_eu_payloads) = (kd_g);
    }
    { int64_t __kd_idx1 = ((*(kd_self)).kd_eu_count); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= ((*(kd_self)).kd_eu_payloads).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_eu_payloads).ptr[__kd_idx1] = (kd_payload); }
    {
        uintptr_t *__kd_pl2 = (&((*(kd_self)).kd_eu_count));
        *__kd_pl2 = *__kd_pl2 + (1);
    }
    return (((kd_ET_ERRU_BASE + ((int64_t)((*(kd_self)).kd_eu_count))) - 1));
}

int64_t kd_Em_eu_payload_of(kd_struct_Em* kd_self, int64_t kd_t) {
    return (kd_slice_int64_t_get((*(kd_self)).kd_eu_payloads, ((uintptr_t)((kd_t - kd_ET_ERRU_BASE)))));
}

kd_slice_uint8_t kd_Em_eu_c_name(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t) {
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_err_", .len = 7 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_mangle_of(kd_self, kd_a, kd_Em_eu_payload_of(kd_self, kd_t)));
    kd_slice_uint8_t kd_out = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    return (kd_out);
}

int64_t kd_Em_pt_intern(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_pointee, bool kd_local) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_pt_count)) {
        if ((kd_slice_int64_t_get((*(kd_self)).kd_pt_pointees, kd_i) == kd_pointee)) {
            if ((kd_local && (!kd_slice_bool_get((*(kd_self)).kd_pt_local, kd_i)))) {
                { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= ((*(kd_self)).kd_pt_local).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_pt_local).ptr[__kd_idx0] = (true); }
            }
            return ((kd_ET_PTR_BASE + ((int64_t)(kd_i))));
        }
        kd_i = kd_i + (1);
    }
    if (((*(kd_self)).kd_pt_count == ((*(kd_self)).kd_pt_pointees).len)) {
        kd_slice_int64_t kd_g = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_pt_pointees).len * 2)));
        kd_slice_bool kd_g2 = kd_slice_bool_alloc((uintptr_t)((((*(kd_self)).kd_pt_local).len * 2)));
        uintptr_t kd_j = 0;
        while ((kd_j < (*(kd_self)).kd_pt_count)) {
            { int64_t __kd_idx1 = (kd_j); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_g).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g).ptr[__kd_idx1] = (kd_slice_int64_t_get((*(kd_self)).kd_pt_pointees, kd_j)); }
            { int64_t __kd_idx2 = (kd_j); if (__kd_idx2 < 0 || (uint64_t)__kd_idx2 >= (kd_g2).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g2).ptr[__kd_idx2] = (kd_slice_bool_get((*(kd_self)).kd_pt_local, kd_j)); }
            kd_j = kd_j + (1);
        }
        free(((*(kd_self)).kd_pt_pointees).ptr);
        free(((*(kd_self)).kd_pt_local).ptr);
        ((*(kd_self)).kd_pt_pointees) = (kd_g);
        ((*(kd_self)).kd_pt_local) = (kd_g2);
    }
    { int64_t __kd_idx3 = ((*(kd_self)).kd_pt_count); if (__kd_idx3 < 0 || (uint64_t)__kd_idx3 >= ((*(kd_self)).kd_pt_pointees).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_pt_pointees).ptr[__kd_idx3] = (kd_pointee); }
    { int64_t __kd_idx4 = ((*(kd_self)).kd_pt_count); if (__kd_idx4 < 0 || (uint64_t)__kd_idx4 >= ((*(kd_self)).kd_pt_local).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_pt_local).ptr[__kd_idx4] = (kd_local); }
    {
        uintptr_t *__kd_pl5 = (&((*(kd_self)).kd_pt_count));
        *__kd_pl5 = *__kd_pl5 + (1);
    }
    return (((kd_ET_PTR_BASE + ((int64_t)((*(kd_self)).kd_pt_count))) - 1));
}

int64_t kd_Em_pt_pointee_of(kd_struct_Em* kd_self, int64_t kd_t) {
    return (kd_slice_int64_t_get((*(kd_self)).kd_pt_pointees, ((uintptr_t)((kd_t - kd_ET_PTR_BASE)))));
}

int64_t kd_Em_pt_local_code(kd_struct_Em* kd_self, int64_t kd_pointee) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_pt_count)) {
        if (((kd_slice_int64_t_get((*(kd_self)).kd_pt_pointees, kd_i) == kd_pointee) && kd_slice_bool_get((*(kd_self)).kd_pt_local, kd_i))) {
            return ((kd_ET_PTR_BASE + ((int64_t)(kd_i))));
        }
        kd_i = kd_i + (1);
    }
    return (kd_ET_NONE);
}

void kd_Em_pt_collect(kd_struct_Em* kd_self, kd_allocator kd_a) {
    int32_t kd_cur = (*(kd_self)).kd_root;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u = ((uintptr_t)(kd_cur));
        uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
        if ((kd_k == kd_ND_FN)) {
            if (((!kd_Em_fn_has_comptime(kd_self, kd_cur)) && (!kd_Em_fn_is_ctor(kd_self, kd_cur)))) {
                kd_Em_pt_note_fn(kd_self, kd_a, kd_cur);
            }
        } else if ((kd_k == kd_ND_STRUCT)) {
            int64_t kd_svsp = (*(kd_self)).kd_self_code;
            ((*(kd_self)).kd_self_code) = ((kd_ET_STRUCT_BASE + ((int64_t)(kd_Em_st_index_of(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)))));
            int32_t kd_m = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
            while ((kd_m >= 0)) {
                kd_Em_pt_note_fn(kd_self, kd_a, kd_m);
                kd_m = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_m)))).kd_next;
            }
            ((*(kd_self)).kd_self_code) = (kd_svsp);
        } else if ((kd_k == kd_ND_CONST)) {
            kd_Em_pt_note_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        } else if ((kd_k == kd_ND_TEST)) {
            kd_Em_pt_note_block(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_next;
    }
}

void kd_Em_pt_note_fn(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_fnode) {
    uintptr_t kd_u = ((uintptr_t)(kd_fnode));
    kd_Em_pt_note_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
    int32_t kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
    while ((kd_p >= 0)) {
        kd_Em_pt_note_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_p)))).kd_a);
        kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_p)))).kd_next;
    }
    kd_Em_pt_note_block(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
}

void kd_Em_pt_note_block(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_block) {
    if ((kd_block < 0)) {
        return;
    }
    int32_t kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_block)))).kd_a;
    while ((kd_cur >= 0)) {
        kd_Em_pt_note_stmt(kd_self, kd_a, kd_cur);
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_cur)))).kd_next;
    }
}

void kd_Em_pt_note_stmt(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n) {
    if ((kd_n < 0)) {
        return;
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    if ((kd_k == kd_ND_LET)) {
        kd_Em_pt_note_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_IF)) {
        kd_Em_pt_note_block(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        kd_Em_pt_note_stmt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
        return;
    }
    if ((kd_k == kd_ND_WHILE)) {
        kd_Em_pt_note_block(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
        return;
    }
    if ((kd_k == kd_ND_FOR)) {
        kd_Em_pt_note_block(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        return;
    }
    if ((kd_k == kd_ND_BLOCK)) {
        kd_Em_pt_note_block(kd_self, kd_a, kd_n);
        return;
    }
    if (((kd_k == kd_ND_DEFER) || (kd_k == kd_ND_ERRDEFER))) {
        kd_Em_pt_note_stmt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_SWITCH)) {
        int32_t kd_arm = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
        while ((kd_arm >= 0)) {
            kd_Em_pt_note_block(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_arm)))).kd_c);
            kd_arm = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_arm)))).kd_next;
        }
        kd_Em_pt_note_block(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
        return;
    }
}

void kd_Em_pt_note_ty(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_tn) {
    if ((kd_tn < 0)) {
        return;
    }
    uintptr_t kd_u = ((uintptr_t)(kd_tn));
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_PTR) == 0)) {
        return;
    }
    int64_t kd_base = kd_Em_ty_base(kd_self, kd_a, kd_tn);
    if ((kd_base == kd_ET_NONE)) {
        kd_base = kd_ET_VOID;
    }
    int64_t kd_unused = kd_Em_pt_intern(kd_self, kd_a, kd_base, true);
    if ((kd_unused == 0)) {
    }
}

int64_t kd_Em_er_intern(kd_struct_Em* kd_self, kd_allocator kd_a, uintptr_t kd_off, uintptr_t kd_len) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_er_count)) {
        uintptr_t kd_eo = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_er_off, kd_i)));
        uintptr_t kd_el = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_er_len, kd_i)));
        if (kd_str_eq((( (kd_eo) < 0 || ((kd_eo + kd_el)) < (kd_eo) || ((kd_eo + kd_el)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_eo), .len = ((kd_eo + kd_el)) - (kd_eo) }), (( (kd_off) < 0 || ((kd_off + kd_len)) < (kd_off) || ((kd_off + kd_len)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_off), .len = ((kd_off + kd_len)) - (kd_off) }))) {
            return ((((int64_t)(kd_i)) + 1));
        }
        kd_i = kd_i + (1);
    }
    if (((*(kd_self)).kd_er_count == ((*(kd_self)).kd_er_off).len)) {
        kd_slice_int64_t kd_g0 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_er_off).len * 2)));
        kd_slice_int64_t kd_g1 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_er_len).len * 2)));
        uintptr_t kd_j = 0;
        while ((kd_j < (*(kd_self)).kd_er_count)) {
            { int64_t __kd_idx0 = (kd_j); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_g0).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g0).ptr[__kd_idx0] = (kd_slice_int64_t_get((*(kd_self)).kd_er_off, kd_j)); }
            { int64_t __kd_idx1 = (kd_j); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_g1).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g1).ptr[__kd_idx1] = (kd_slice_int64_t_get((*(kd_self)).kd_er_len, kd_j)); }
            kd_j = kd_j + (1);
        }
        free(((*(kd_self)).kd_er_off).ptr);
        free(((*(kd_self)).kd_er_len).ptr);
        ((*(kd_self)).kd_er_off) = (kd_g0);
        ((*(kd_self)).kd_er_len) = (kd_g1);
    }
    { int64_t __kd_idx2 = ((*(kd_self)).kd_er_count); if (__kd_idx2 < 0 || (uint64_t)__kd_idx2 >= ((*(kd_self)).kd_er_off).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_er_off).ptr[__kd_idx2] = (((int64_t)(kd_off))); }
    { int64_t __kd_idx3 = ((*(kd_self)).kd_er_count); if (__kd_idx3 < 0 || (uint64_t)__kd_idx3 >= ((*(kd_self)).kd_er_len).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_er_len).ptr[__kd_idx3] = (((int64_t)(kd_len))); }
    {
        uintptr_t *__kd_pl4 = (&((*(kd_self)).kd_er_count));
        *__kd_pl4 = *__kd_pl4 + (1);
    }
    return (((int64_t)((*(kd_self)).kd_er_count)));
}

int64_t kd_Em_er_code_of(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_er_count)) {
        uintptr_t kd_eo = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_er_off, kd_i)));
        uintptr_t kd_el = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_er_len, kd_i)));
        if (kd_str_eq((( (kd_eo) < 0 || ((kd_eo + kd_el)) < (kd_eo) || ((kd_eo + kd_el)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_eo), .len = ((kd_eo + kd_el)) - (kd_eo) }), kd_name)) {
            return ((((int64_t)(kd_i)) + 1));
        }
        kd_i = kd_i + (1);
    }
    return (0);
}

void kd_Em_er_collect(kd_struct_Em* kd_self, kd_allocator kd_a) {
    int32_t kd_cur = (*(kd_self)).kd_root;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u = ((uintptr_t)(kd_cur));
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_ERRSET)) {
            int32_t kd_m = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            while ((kd_m >= 0)) {
                uintptr_t kd_mu = ((uintptr_t)(kd_m));
                int64_t kd_unused = kd_Em_er_intern(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu)).kd_xlen);
                if ((kd_unused == 0)) {
                }
                kd_m = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu)).kd_next;
            }
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_next;
    }
}

int64_t kd_Em_un_code_of(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_un_count)) {
        uintptr_t kd_off = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_un_name_off, kd_i)));
        uintptr_t kd_len = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_un_name_len, kd_i)));
        if (kd_str_eq((( (kd_off) < 0 || ((kd_off + kd_len)) < (kd_off) || ((kd_off + kd_len)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_off), .len = ((kd_off + kd_len)) - (kd_off) }), kd_name)) {
            return ((kd_ET_UNION_BASE + ((int64_t)(kd_i))));
        }
        kd_i = kd_i + (1);
    }
    return (kd_ET_NONE);
}

kd_slice_uint8_t kd_Em_un_name_of(kd_struct_Em* kd_self, int64_t kd_ucode) {
    uintptr_t kd_i = ((uintptr_t)((kd_ucode - kd_ET_UNION_BASE)));
    uintptr_t kd_off = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_un_name_off, kd_i)));
    uintptr_t kd_len = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_un_name_len, kd_i)));
    return ((( (kd_off) < 0 || ((kd_off + kd_len)) < (kd_off) || ((kd_off + kd_len)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_off), .len = ((kd_off + kd_len)) - (kd_off) }));
}

kd_slice_uint8_t kd_Em_un_c_name(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_ucode) {
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_union_", .len = 9 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_un_name_of(kd_self, kd_ucode));
    kd_slice_uint8_t kd_out = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    return (kd_out);
}

int64_t kd_Em_un_var_index(kd_struct_Em* kd_self, int64_t kd_ucode, kd_slice_uint8_t kd_vname) {
    uintptr_t kd_i = ((uintptr_t)((kd_ucode - kd_ET_UNION_BASE)));
    uintptr_t kd_start = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_un_v_start, kd_i)));
    uintptr_t kd_n = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_un_v_count, kd_i)));
    uintptr_t kd_j = 0;
    while ((kd_j < kd_n)) {
        uintptr_t kd_off = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_uv_name_off, (kd_start + kd_j))));
        uintptr_t kd_len = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_uv_name_len, (kd_start + kd_j))));
        if (kd_str_eq((( (kd_off) < 0 || ((kd_off + kd_len)) < (kd_off) || ((kd_off + kd_len)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_off), .len = ((kd_off + kd_len)) - (kd_off) }), kd_vname)) {
            return (((int64_t)(kd_j)));
        }
        kd_j = kd_j + (1);
    }
    return ((0 - 1));
}

int64_t kd_Em_un_payload(kd_struct_Em* kd_self, int64_t kd_ucode, int64_t kd_idx) {
    uintptr_t kd_i = ((uintptr_t)((kd_ucode - kd_ET_UNION_BASE)));
    return (kd_slice_int64_t_get((*(kd_self)).kd_uv_ty, ((uintptr_t)((kd_slice_int64_t_get((*(kd_self)).kd_un_v_start, kd_i) + kd_idx)))));
}

kd_slice_uint8_t kd_Em_un_var_name(kd_struct_Em* kd_self, int64_t kd_ucode, int64_t kd_idx) {
    uintptr_t kd_i = ((uintptr_t)((kd_ucode - kd_ET_UNION_BASE)));
    uintptr_t kd_off = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_uv_name_off, ((uintptr_t)((kd_slice_int64_t_get((*(kd_self)).kd_un_v_start, kd_i) + kd_idx))))));
    uintptr_t kd_len = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_uv_name_len, ((uintptr_t)((kd_slice_int64_t_get((*(kd_self)).kd_un_v_start, kd_i) + kd_idx))))));
    return ((( (kd_off) < 0 || ((kd_off + kd_len)) < (kd_off) || ((kd_off + kd_len)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_off), .len = ((kd_off + kd_len)) - (kd_off) }));
}

int64_t kd_Em_un_resolve_payload(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_tn) {
    uintptr_t kd_u = ((uintptr_t)(kd_tn));
    int64_t kd_base = kd_Em_base_code(kd_self, kd_Em_tname(kd_self, kd_tn));
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_PTR) != 0)) {
        if ((kd_base == kd_ET_NONE)) {
            return (kd_ET_I64);
        }
        return (kd_Em_pt_intern(kd_self, kd_a, kd_base, false));
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_SLICE) != 0)) {
        if ((kd_base == kd_ET_NONE)) {
            return (kd_ET_I64);
        }
        kd_Em_intern_elem(kd_self, kd_a, kd_base);
        return (kd_et_slice_of(kd_base));
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_ARRLIT) != 0)) {
        if ((kd_base == kd_ET_NONE)) {
            return (kd_ET_I64);
        }
        return (kd_Em_arr_intern(kd_self, kd_a, kd_base, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val));
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_OPT) != 0)) {
        if ((kd_base == kd_ET_NONE)) {
            return (kd_ET_I64);
        }
        return (kd_Em_opt_intern(kd_self, kd_a, kd_base));
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_ERR) != 0)) {
        if ((kd_base == kd_ET_NONE)) {
            return (kd_ET_I64);
        }
        return (kd_Em_eu_intern(kd_self, kd_a, kd_base));
    }
    if ((kd_base == kd_ET_NONE)) {
        return (kd_ET_I64);
    }
    return (kd_base);
}

void kd_Em_un_collect(kd_struct_Em* kd_self, kd_allocator kd_a) {
    int32_t kd_cur = (*(kd_self)).kd_root;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u = ((uintptr_t)(kd_cur));
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_UNION)) {
            if (((*(kd_self)).kd_un_count == ((*(kd_self)).kd_un_name_off).len)) {
                kd_slice_int64_t kd_g0 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_un_name_off).len * 2)));
                kd_slice_int64_t kd_g1 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_un_name_len).len * 2)));
                kd_slice_int64_t kd_g2 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_un_v_start).len * 2)));
                kd_slice_int64_t kd_g3 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_un_v_count).len * 2)));
                uintptr_t kd_i0 = 0;
                while ((kd_i0 < (*(kd_self)).kd_un_count)) {
                    { int64_t __kd_idx0 = (kd_i0); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_g0).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g0).ptr[__kd_idx0] = (kd_slice_int64_t_get((*(kd_self)).kd_un_name_off, kd_i0)); }
                    { int64_t __kd_idx1 = (kd_i0); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_g1).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g1).ptr[__kd_idx1] = (kd_slice_int64_t_get((*(kd_self)).kd_un_name_len, kd_i0)); }
                    { int64_t __kd_idx2 = (kd_i0); if (__kd_idx2 < 0 || (uint64_t)__kd_idx2 >= (kd_g2).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g2).ptr[__kd_idx2] = (kd_slice_int64_t_get((*(kd_self)).kd_un_v_start, kd_i0)); }
                    { int64_t __kd_idx3 = (kd_i0); if (__kd_idx3 < 0 || (uint64_t)__kd_idx3 >= (kd_g3).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g3).ptr[__kd_idx3] = (kd_slice_int64_t_get((*(kd_self)).kd_un_v_count, kd_i0)); }
                    kd_i0 = kd_i0 + (1);
                }
                free(((*(kd_self)).kd_un_name_off).ptr);
                free(((*(kd_self)).kd_un_name_len).ptr);
                free(((*(kd_self)).kd_un_v_start).ptr);
                free(((*(kd_self)).kd_un_v_count).ptr);
                ((*(kd_self)).kd_un_name_off) = (kd_g0);
                ((*(kd_self)).kd_un_name_len) = (kd_g1);
                ((*(kd_self)).kd_un_v_start) = (kd_g2);
                ((*(kd_self)).kd_un_v_count) = (kd_g3);
            }
            { int64_t __kd_idx4 = ((*(kd_self)).kd_un_count); if (__kd_idx4 < 0 || (uint64_t)__kd_idx4 >= ((*(kd_self)).kd_un_name_off).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_un_name_off).ptr[__kd_idx4] = (((int64_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff))); }
            { int64_t __kd_idx5 = ((*(kd_self)).kd_un_count); if (__kd_idx5 < 0 || (uint64_t)__kd_idx5 >= ((*(kd_self)).kd_un_name_len).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_un_name_len).ptr[__kd_idx5] = (((int64_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen))); }
            { int64_t __kd_idx6 = ((*(kd_self)).kd_un_count); if (__kd_idx6 < 0 || (uint64_t)__kd_idx6 >= ((*(kd_self)).kd_un_v_start).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_un_v_start).ptr[__kd_idx6] = (0); }
            { int64_t __kd_idx7 = ((*(kd_self)).kd_un_count); if (__kd_idx7 < 0 || (uint64_t)__kd_idx7 >= ((*(kd_self)).kd_un_v_count).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_un_v_count).ptr[__kd_idx7] = (0); }
            {
                uintptr_t *__kd_pl8 = (&((*(kd_self)).kd_un_count));
                *__kd_pl8 = *__kd_pl8 + (1);
            }
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_next;
    }
    uintptr_t kd_uid = 0;
    kd_cur = (*(kd_self)).kd_root;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u2 = ((uintptr_t)(kd_cur));
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u2)).kd_kind == kd_ND_UNION)) {
            { int64_t __kd_idx9 = (kd_uid); if (__kd_idx9 < 0 || (uint64_t)__kd_idx9 >= ((*(kd_self)).kd_un_v_start).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_un_v_start).ptr[__kd_idx9] = (((int64_t)((*(kd_self)).kd_uv_count))); }
            int64_t kd_nv = 0;
            int32_t kd_vcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u2)).kd_a;
            while ((kd_vcur >= 0)) {
                uintptr_t kd_vu = ((uintptr_t)(kd_vcur));
                int64_t kd_pty = kd_Em_un_resolve_payload(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_vu)).kd_a);
                if (((*(kd_self)).kd_uv_count == ((*(kd_self)).kd_uv_name_off).len)) {
                    kd_slice_int64_t kd_h0 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_uv_name_off).len * 2)));
                    kd_slice_int64_t kd_h1 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_uv_name_len).len * 2)));
                    kd_slice_int64_t kd_h2 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_uv_ty).len * 2)));
                    uintptr_t kd_j0 = 0;
                    while ((kd_j0 < (*(kd_self)).kd_uv_count)) {
                        { int64_t __kd_idx10 = (kd_j0); if (__kd_idx10 < 0 || (uint64_t)__kd_idx10 >= (kd_h0).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_h0).ptr[__kd_idx10] = (kd_slice_int64_t_get((*(kd_self)).kd_uv_name_off, kd_j0)); }
                        { int64_t __kd_idx11 = (kd_j0); if (__kd_idx11 < 0 || (uint64_t)__kd_idx11 >= (kd_h1).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_h1).ptr[__kd_idx11] = (kd_slice_int64_t_get((*(kd_self)).kd_uv_name_len, kd_j0)); }
                        { int64_t __kd_idx12 = (kd_j0); if (__kd_idx12 < 0 || (uint64_t)__kd_idx12 >= (kd_h2).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_h2).ptr[__kd_idx12] = (kd_slice_int64_t_get((*(kd_self)).kd_uv_ty, kd_j0)); }
                        kd_j0 = kd_j0 + (1);
                    }
                    free(((*(kd_self)).kd_uv_name_off).ptr);
                    free(((*(kd_self)).kd_uv_name_len).ptr);
                    free(((*(kd_self)).kd_uv_ty).ptr);
                    ((*(kd_self)).kd_uv_name_off) = (kd_h0);
                    ((*(kd_self)).kd_uv_name_len) = (kd_h1);
                    ((*(kd_self)).kd_uv_ty) = (kd_h2);
                }
                { int64_t __kd_idx13 = ((*(kd_self)).kd_uv_count); if (__kd_idx13 < 0 || (uint64_t)__kd_idx13 >= ((*(kd_self)).kd_uv_name_off).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_uv_name_off).ptr[__kd_idx13] = (((int64_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_vu)).kd_xoff))); }
                { int64_t __kd_idx14 = ((*(kd_self)).kd_uv_count); if (__kd_idx14 < 0 || (uint64_t)__kd_idx14 >= ((*(kd_self)).kd_uv_name_len).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_uv_name_len).ptr[__kd_idx14] = (((int64_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_vu)).kd_xlen))); }
                { int64_t __kd_idx15 = ((*(kd_self)).kd_uv_count); if (__kd_idx15 < 0 || (uint64_t)__kd_idx15 >= ((*(kd_self)).kd_uv_ty).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_uv_ty).ptr[__kd_idx15] = (kd_pty); }
                {
                    uintptr_t *__kd_pl16 = (&((*(kd_self)).kd_uv_count));
                    *__kd_pl16 = *__kd_pl16 + (1);
                }
                kd_nv = kd_nv + (1);
                kd_vcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_vu)).kd_next;
            }
            { int64_t __kd_idx17 = (kd_uid); if (__kd_idx17 < 0 || (uint64_t)__kd_idx17 >= ((*(kd_self)).kd_un_v_count).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_un_v_count).ptr[__kd_idx17] = (kd_nv); }
            kd_uid = kd_uid + (1);
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u2)).kd_next;
    }
}

void kd_Em_en_collect(kd_struct_Em* kd_self, kd_allocator kd_a) {
    int32_t kd_cur = (*(kd_self)).kd_root;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u = ((uintptr_t)(kd_cur));
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_ENUM)) {
            if (((*(kd_self)).kd_en_count == ((*(kd_self)).kd_en_name_off).len)) {
                kd_slice_int64_t kd_g0 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_en_name_off).len * 2)));
                kd_slice_int64_t kd_g1 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_en_name_len).len * 2)));
                kd_slice_int64_t kd_g2 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_en_v_start).len * 2)));
                kd_slice_int64_t kd_g3 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_en_v_count).len * 2)));
                uintptr_t kd_i0 = 0;
                while ((kd_i0 < (*(kd_self)).kd_en_count)) {
                    { int64_t __kd_idx0 = (kd_i0); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_g0).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g0).ptr[__kd_idx0] = (kd_slice_int64_t_get((*(kd_self)).kd_en_name_off, kd_i0)); }
                    { int64_t __kd_idx1 = (kd_i0); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_g1).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g1).ptr[__kd_idx1] = (kd_slice_int64_t_get((*(kd_self)).kd_en_name_len, kd_i0)); }
                    { int64_t __kd_idx2 = (kd_i0); if (__kd_idx2 < 0 || (uint64_t)__kd_idx2 >= (kd_g2).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g2).ptr[__kd_idx2] = (kd_slice_int64_t_get((*(kd_self)).kd_en_v_start, kd_i0)); }
                    { int64_t __kd_idx3 = (kd_i0); if (__kd_idx3 < 0 || (uint64_t)__kd_idx3 >= (kd_g3).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g3).ptr[__kd_idx3] = (kd_slice_int64_t_get((*(kd_self)).kd_en_v_count, kd_i0)); }
                    kd_i0 = kd_i0 + (1);
                }
                free(((*(kd_self)).kd_en_name_off).ptr);
                free(((*(kd_self)).kd_en_name_len).ptr);
                free(((*(kd_self)).kd_en_v_start).ptr);
                free(((*(kd_self)).kd_en_v_count).ptr);
                ((*(kd_self)).kd_en_name_off) = (kd_g0);
                ((*(kd_self)).kd_en_name_len) = (kd_g1);
                ((*(kd_self)).kd_en_v_start) = (kd_g2);
                ((*(kd_self)).kd_en_v_count) = (kd_g3);
            }
            { int64_t __kd_idx4 = ((*(kd_self)).kd_en_count); if (__kd_idx4 < 0 || (uint64_t)__kd_idx4 >= ((*(kd_self)).kd_en_name_off).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_en_name_off).ptr[__kd_idx4] = (((int64_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff))); }
            { int64_t __kd_idx5 = ((*(kd_self)).kd_en_count); if (__kd_idx5 < 0 || (uint64_t)__kd_idx5 >= ((*(kd_self)).kd_en_name_len).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_en_name_len).ptr[__kd_idx5] = (((int64_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen))); }
            { int64_t __kd_idx6 = ((*(kd_self)).kd_en_count); if (__kd_idx6 < 0 || (uint64_t)__kd_idx6 >= ((*(kd_self)).kd_en_v_start).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_en_v_start).ptr[__kd_idx6] = (((int64_t)((*(kd_self)).kd_ev_count))); }
            int64_t kd_nvar = 0;
            int64_t kd_counter = 0;
            int32_t kd_vcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            while ((kd_vcur >= 0)) {
                uintptr_t kd_vu = ((uintptr_t)(kd_vcur));
                int64_t kd_used = kd_counter;
                if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_vu)).kd_flags & kd_F_VAL) != 0)) {
                    kd_used = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_vu)).kd_val;
                }
                kd_counter = (kd_used + 1);
                uintptr_t kd_vstart = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_en_v_start, (*(kd_self)).kd_en_count)));
                bool kd_dup = false;
                uintptr_t kd_dj = kd_vstart;
                while ((kd_dj < (*(kd_self)).kd_ev_count)) {
                    uintptr_t kd_doff = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_ev_name_off, kd_dj)));
                    uintptr_t kd_dlen = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_ev_name_len, kd_dj)));
                    if (kd_str_eq((( (kd_doff) < 0 || ((kd_doff + kd_dlen)) < (kd_doff) || ((kd_doff + kd_dlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_doff), .len = ((kd_doff + kd_dlen)) - (kd_doff) }), (( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_vu)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_vu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_vu)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_vu)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_vu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_vu)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_vu)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_vu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_vu)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_vu)).kd_xoff) }))) {
                        kd_dup = true;
                    }
                    kd_dj = kd_dj + (1);
                }
                if ((!kd_dup)) {
                    if (((*(kd_self)).kd_ev_count == ((*(kd_self)).kd_ev_name_off).len)) {
                        kd_slice_int64_t kd_h0 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_ev_name_off).len * 2)));
                        kd_slice_int64_t kd_h1 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_ev_name_len).len * 2)));
                        kd_slice_int64_t kd_h2 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_ev_val).len * 2)));
                        uintptr_t kd_j0 = 0;
                        while ((kd_j0 < (*(kd_self)).kd_ev_count)) {
                            { int64_t __kd_idx7 = (kd_j0); if (__kd_idx7 < 0 || (uint64_t)__kd_idx7 >= (kd_h0).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_h0).ptr[__kd_idx7] = (kd_slice_int64_t_get((*(kd_self)).kd_ev_name_off, kd_j0)); }
                            { int64_t __kd_idx8 = (kd_j0); if (__kd_idx8 < 0 || (uint64_t)__kd_idx8 >= (kd_h1).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_h1).ptr[__kd_idx8] = (kd_slice_int64_t_get((*(kd_self)).kd_ev_name_len, kd_j0)); }
                            { int64_t __kd_idx9 = (kd_j0); if (__kd_idx9 < 0 || (uint64_t)__kd_idx9 >= (kd_h2).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_h2).ptr[__kd_idx9] = (kd_slice_int64_t_get((*(kd_self)).kd_ev_val, kd_j0)); }
                            kd_j0 = kd_j0 + (1);
                        }
                        free(((*(kd_self)).kd_ev_name_off).ptr);
                        free(((*(kd_self)).kd_ev_name_len).ptr);
                        free(((*(kd_self)).kd_ev_val).ptr);
                        ((*(kd_self)).kd_ev_name_off) = (kd_h0);
                        ((*(kd_self)).kd_ev_name_len) = (kd_h1);
                        ((*(kd_self)).kd_ev_val) = (kd_h2);
                    }
                    { int64_t __kd_idx10 = ((*(kd_self)).kd_ev_count); if (__kd_idx10 < 0 || (uint64_t)__kd_idx10 >= ((*(kd_self)).kd_ev_name_off).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_ev_name_off).ptr[__kd_idx10] = (((int64_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_vu)).kd_xoff))); }
                    { int64_t __kd_idx11 = ((*(kd_self)).kd_ev_count); if (__kd_idx11 < 0 || (uint64_t)__kd_idx11 >= ((*(kd_self)).kd_ev_name_len).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_ev_name_len).ptr[__kd_idx11] = (((int64_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_vu)).kd_xlen))); }
                    { int64_t __kd_idx12 = ((*(kd_self)).kd_ev_count); if (__kd_idx12 < 0 || (uint64_t)__kd_idx12 >= ((*(kd_self)).kd_ev_val).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_ev_val).ptr[__kd_idx12] = (kd_used); }
                    {
                        uintptr_t *__kd_pl13 = (&((*(kd_self)).kd_ev_count));
                        *__kd_pl13 = *__kd_pl13 + (1);
                    }
                    kd_nvar = kd_nvar + (1);
                }
                kd_vcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_vu)).kd_next;
            }
            { int64_t __kd_idx14 = ((*(kd_self)).kd_en_count); if (__kd_idx14 < 0 || (uint64_t)__kd_idx14 >= ((*(kd_self)).kd_en_v_count).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_en_v_count).ptr[__kd_idx14] = (kd_nvar); }
            {
                uintptr_t *__kd_pl15 = (&((*(kd_self)).kd_en_count));
                *__kd_pl15 = *__kd_pl15 + (1);
            }
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_next;
    }
}

void kd_Em_putc(kd_struct_Em* kd_self, kd_allocator kd_a, uint8_t kd_b) {
    if (((*(kd_self)).kd_out_len == ((*(kd_self)).kd_out).len)) {
        kd_slice_uint8_t kd_grown = kd_slice_uint8_t_alloc((uintptr_t)((((*(kd_self)).kd_out).len * 2)));
        uintptr_t kd_i = 0;
        while ((kd_i < (*(kd_self)).kd_out_len)) {
            { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_grown).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_grown).ptr[__kd_idx0] = (kd_slice_uint8_t_get((*(kd_self)).kd_out, kd_i)); }
            kd_i = kd_i + (1);
        }
        free(((*(kd_self)).kd_out).ptr);
        ((*(kd_self)).kd_out) = (kd_grown);
    }
    { int64_t __kd_idx1 = ((*(kd_self)).kd_out_len); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= ((*(kd_self)).kd_out).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_out).ptr[__kd_idx1] = (kd_b); }
    {
        uintptr_t *__kd_pl2 = (&((*(kd_self)).kd_out_len));
        *__kd_pl2 = *__kd_pl2 + (1);
    }
}

void kd_Em_put(kd_struct_Em* kd_self, kd_allocator kd_a, kd_slice_uint8_t kd_s) {
    uintptr_t kd_i = 0;
    while ((kd_i < (kd_s).len)) {
        kd_Em_putc(kd_self, kd_a, kd_slice_uint8_t_get(kd_s, kd_i));
        kd_i = kd_i + (1);
    }
}

void kd_Em_line(kd_struct_Em* kd_self, kd_allocator kd_a, kd_slice_uint8_t kd_s) {
    int64_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_indent)) {
        kd_Em_put(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"    ", .len = 4 }));
        kd_i = kd_i + (1);
    }
    kd_Em_put(kd_self, kd_a, kd_s);
    kd_Em_putc(kd_self, kd_a, 10);
}

void kd_Em_blank(kd_struct_Em* kd_self, kd_allocator kd_a) {
    kd_Em_putc(kd_self, kd_a, 10);
}

kd_slice_uint8_t kd_Em_xname(kd_struct_Em* kd_self, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    return ((( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) }));
}

int64_t kd_Em_set_pending_label(kd_struct_Em* kd_self, uintptr_t kd_off, uintptr_t kd_len) {
    ((*(kd_self)).kd_pend_loff) = (kd_off);
    ((*(kd_self)).kd_pend_llen) = (kd_len);
    ((*(kd_self)).kd_pend_lblid) = ((*(kd_self)).kd_label_seq);
    {
        int64_t *__kd_pl0 = (&((*(kd_self)).kd_label_seq));
        *__kd_pl0 = *__kd_pl0 + (1);
    }
    return ((*(kd_self)).kd_pend_lblid);
}

void kd_Em_push_scope(kd_struct_Em* kd_self, kd_allocator kd_a, bool kd_is_loop, int32_t kd_cont, int64_t kd_raw_fi) {
    if (((*(kd_self)).kd_sc_len == ((*(kd_self)).kd_scopes).len)) {
        kd_slice_struct_EmScope kd_grown = kd_slice_struct_EmScope_alloc((uintptr_t)((((*(kd_self)).kd_scopes).len * 2)));
        uintptr_t kd_i = 0;
        while ((kd_i < (*(kd_self)).kd_sc_len)) {
            { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_grown).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_grown).ptr[__kd_idx0] = (kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_i)); }
            kd_i = kd_i + (1);
        }
        free(((*(kd_self)).kd_scopes).ptr);
        ((*(kd_self)).kd_scopes) = (kd_grown);
    }
    { int64_t __kd_idx1 = ((*(kd_self)).kd_sc_len); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= ((*(kd_self)).kd_scopes).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_scopes).ptr[__kd_idx1] = (((kd_struct_EmScope){ .kd_is_loop = kd_is_loop, .kd_cont = kd_cont, .kd_raw_fi = kd_raw_fi, .kd_loff = (*(kd_self)).kd_pend_loff, .kd_llen = (*(kd_self)).kd_pend_llen, .kd_lblid = (*(kd_self)).kd_pend_lblid, .kd_dstart = ((int64_t)((*(kd_self)).kd_df_len)), .kd_vstart = ((int64_t)((*(kd_self)).kd_vt_len)) })); }
    ((*(kd_self)).kd_pend_loff) = (0);
    ((*(kd_self)).kd_pend_llen) = (0);
    ((*(kd_self)).kd_pend_lblid) = (0);
    {
        uintptr_t *__kd_pl2 = (&((*(kd_self)).kd_sc_len));
        *__kd_pl2 = *__kd_pl2 + (1);
    }
}

void kd_Em_pop_scope(kd_struct_Em* kd_self) {
    uintptr_t kd_top = ((*(kd_self)).kd_sc_len - 1);
    ((*(kd_self)).kd_df_len) = (((uintptr_t)((kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_top)).kd_dstart)));
    ((*(kd_self)).kd_vt_len) = (((uintptr_t)((kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_top)).kd_vstart)));
    {
        uintptr_t *__kd_pl0 = (&((*(kd_self)).kd_sc_len));
        *__kd_pl0 = *__kd_pl0 - (1);
    }
}

void kd_Em_push_defer(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n, bool kd_is_err) {
    if (((*(kd_self)).kd_df_len == ((*(kd_self)).kd_defers).len)) {
        kd_slice_int32_t kd_grown = kd_slice_int32_t_alloc((uintptr_t)((((*(kd_self)).kd_defers).len * 2)));
        kd_slice_bool kd_ge = kd_slice_bool_alloc((uintptr_t)((((*(kd_self)).kd_derr).len * 2)));
        uintptr_t kd_i = 0;
        while ((kd_i < (*(kd_self)).kd_df_len)) {
            { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_grown).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_grown).ptr[__kd_idx0] = (kd_slice_int32_t_get((*(kd_self)).kd_defers, kd_i)); }
            { int64_t __kd_idx1 = (kd_i); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_ge).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_ge).ptr[__kd_idx1] = (kd_slice_bool_get((*(kd_self)).kd_derr, kd_i)); }
            kd_i = kd_i + (1);
        }
        free(((*(kd_self)).kd_defers).ptr);
        free(((*(kd_self)).kd_derr).ptr);
        ((*(kd_self)).kd_defers) = (kd_grown);
        ((*(kd_self)).kd_derr) = (kd_ge);
    }
    { int64_t __kd_idx2 = ((*(kd_self)).kd_df_len); if (__kd_idx2 < 0 || (uint64_t)__kd_idx2 >= ((*(kd_self)).kd_defers).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_defers).ptr[__kd_idx2] = (kd_n); }
    { int64_t __kd_idx3 = ((*(kd_self)).kd_df_len); if (__kd_idx3 < 0 || (uint64_t)__kd_idx3 >= ((*(kd_self)).kd_derr).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_derr).ptr[__kd_idx3] = (kd_is_err); }
    {
        uintptr_t *__kd_pl4 = (&((*(kd_self)).kd_df_len));
        *__kd_pl4 = *__kd_pl4 + (1);
    }
}

void kd_Em_push_vt(kd_struct_Em* kd_self, kd_allocator kd_a, uintptr_t kd_off, uintptr_t kd_len, int64_t kd_ty) {
    if (((*(kd_self)).kd_vt_len == ((*(kd_self)).kd_vts).len)) {
        kd_slice_struct_VtEnt kd_grown = kd_slice_struct_VtEnt_alloc((uintptr_t)((((*(kd_self)).kd_vts).len * 2)));
        uintptr_t kd_i = 0;
        while ((kd_i < (*(kd_self)).kd_vt_len)) {
            { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_grown).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_grown).ptr[__kd_idx0] = (kd_slice_struct_VtEnt_get((*(kd_self)).kd_vts, kd_i)); }
            kd_i = kd_i + (1);
        }
        free(((*(kd_self)).kd_vts).ptr);
        ((*(kd_self)).kd_vts) = (kd_grown);
    }
    { int64_t __kd_idx1 = ((*(kd_self)).kd_vt_len); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= ((*(kd_self)).kd_vts).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_vts).ptr[__kd_idx1] = (((kd_struct_VtEnt){ .kd_off = kd_off, .kd_len = kd_len, .kd_ty = kd_ty })); }
    {
        uintptr_t *__kd_pl2 = (&((*(kd_self)).kd_vt_len));
        *__kd_pl2 = *__kd_pl2 + (1);
    }
}

void kd_Em_push_fn(kd_struct_Em* kd_self, kd_allocator kd_a, uintptr_t kd_off, uintptr_t kd_len, int64_t kd_ret, int32_t kd_node, int64_t kd_pstart, int64_t kd_pcount) {
    if (((*(kd_self)).kd_fn_len == ((*(kd_self)).kd_fns).len)) {
        kd_slice_struct_FnSig kd_grown = kd_slice_struct_FnSig_alloc((uintptr_t)((((*(kd_self)).kd_fns).len * 2)));
        uintptr_t kd_i = 0;
        while ((kd_i < (*(kd_self)).kd_fn_len)) {
            { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_grown).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_grown).ptr[__kd_idx0] = (kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)); }
            kd_i = kd_i + (1);
        }
        free(((*(kd_self)).kd_fns).ptr);
        ((*(kd_self)).kd_fns) = (kd_grown);
    }
    { int64_t __kd_idx1 = ((*(kd_self)).kd_fn_len); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= ((*(kd_self)).kd_fns).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_fns).ptr[__kd_idx1] = (((kd_struct_FnSig){ .kd_off = kd_off, .kd_len = kd_len, .kd_ret = kd_ret, .kd_node = kd_node, .kd_live = false, .kd_pstart = kd_pstart, .kd_pcount = kd_pcount })); }
    {
        uintptr_t *__kd_pl2 = (&((*(kd_self)).kd_fn_len));
        *__kd_pl2 = *__kd_pl2 + (1);
    }
}

void kd_Em_push_fp(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t) {
    if (((*(kd_self)).kd_fp_count == ((*(kd_self)).kd_fp_ty).len)) {
        kd_slice_int64_t kd_grown = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_fp_ty).len * 2)));
        uintptr_t kd_i = 0;
        while ((kd_i < (*(kd_self)).kd_fp_count)) {
            { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_grown).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_grown).ptr[__kd_idx0] = (kd_slice_int64_t_get((*(kd_self)).kd_fp_ty, kd_i)); }
            kd_i = kd_i + (1);
        }
        free(((*(kd_self)).kd_fp_ty).ptr);
        ((*(kd_self)).kd_fp_ty) = (kd_grown);
    }
    { int64_t __kd_idx1 = ((*(kd_self)).kd_fp_count); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= ((*(kd_self)).kd_fp_ty).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_fp_ty).ptr[__kd_idx1] = (kd_t); }
    {
        uintptr_t *__kd_pl2 = (&((*(kd_self)).kd_fp_count));
        *__kd_pl2 = *__kd_pl2 + (1);
    }
}

void kd_Em_push_const(kd_struct_Em* kd_self, kd_allocator kd_a, uintptr_t kd_off, uintptr_t kd_len, bool kd_isb, int64_t kd_val) {
    if (((*(kd_self)).kd_ct_len == ((*(kd_self)).kd_consts).len)) {
        kd_slice_struct_CEnt kd_grown = kd_slice_struct_CEnt_alloc((uintptr_t)((((*(kd_self)).kd_consts).len * 2)));
        uintptr_t kd_i = 0;
        while ((kd_i < (*(kd_self)).kd_ct_len)) {
            { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_grown).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_grown).ptr[__kd_idx0] = (kd_slice_struct_CEnt_get((*(kd_self)).kd_consts, kd_i)); }
            kd_i = kd_i + (1);
        }
        free(((*(kd_self)).kd_consts).ptr);
        ((*(kd_self)).kd_consts) = (kd_grown);
    }
    { int64_t __kd_idx1 = ((*(kd_self)).kd_ct_len); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= ((*(kd_self)).kd_consts).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_consts).ptr[__kd_idx1] = (((kd_struct_CEnt){ .kd_off = kd_off, .kd_len = kd_len, .kd_isb = kd_isb, .kd_val = kd_val })); }
    {
        uintptr_t *__kd_pl2 = (&((*(kd_self)).kd_ct_len));
        *__kd_pl2 = *__kd_pl2 + (1);
    }
}

int64_t kd_Em_vt_lookup(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name) {
    int64_t kd_i = (((int64_t)((*(kd_self)).kd_vt_len)) - 1);
    while ((kd_i >= 0)) {
        uintptr_t kd_u = ((uintptr_t)(kd_i));
        kd_slice_uint8_t kd_ent = (( ((kd_slice_struct_VtEnt_get((*(kd_self)).kd_vts, kd_u)).kd_off) < 0 || (((kd_slice_struct_VtEnt_get((*(kd_self)).kd_vts, kd_u)).kd_off + (kd_slice_struct_VtEnt_get((*(kd_self)).kd_vts, kd_u)).kd_len)) < ((kd_slice_struct_VtEnt_get((*(kd_self)).kd_vts, kd_u)).kd_off) || (((kd_slice_struct_VtEnt_get((*(kd_self)).kd_vts, kd_u)).kd_off + (kd_slice_struct_VtEnt_get((*(kd_self)).kd_vts, kd_u)).kd_len)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_VtEnt_get((*(kd_self)).kd_vts, kd_u)).kd_off), .len = (((kd_slice_struct_VtEnt_get((*(kd_self)).kd_vts, kd_u)).kd_off + (kd_slice_struct_VtEnt_get((*(kd_self)).kd_vts, kd_u)).kd_len)) - ((kd_slice_struct_VtEnt_get((*(kd_self)).kd_vts, kd_u)).kd_off) });
        if (kd_str_eq(kd_ent, kd_name)) {
            return ((kd_slice_struct_VtEnt_get((*(kd_self)).kd_vts, kd_u)).kd_ty);
        }
        kd_i = kd_i - (1);
    }
    return (kd_ET_NONE);
}

int64_t kd_Em_fn_row_of(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_fn_len)) {
        kd_slice_uint8_t kd_ent = (( ((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_off) < 0 || (((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_off + (kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_len)) < ((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_off) || (((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_off + (kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_len)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_off), .len = (((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_off + (kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_len)) - ((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_off) });
        if (kd_str_eq(kd_ent, kd_name)) {
            return (((int64_t)(kd_i)));
        }
        kd_i = kd_i + (1);
    }
    return ((0 - 1));
}

int64_t kd_Em_fn_ret_of(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_fn_len)) {
        kd_slice_uint8_t kd_ent = (( ((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_off) < 0 || (((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_off + (kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_len)) < ((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_off) || (((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_off + (kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_len)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_off), .len = (((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_off + (kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_len)) - ((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_off) });
        if (kd_str_eq(kd_ent, kd_name)) {
            return ((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_ret);
        }
        kd_i = kd_i + (1);
    }
    return (kd_ET_NONE);
}

kd_struct_EvRes kd_Em_const_lookup(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_ct_len)) {
        kd_slice_uint8_t kd_ent = (( ((kd_slice_struct_CEnt_get((*(kd_self)).kd_consts, kd_i)).kd_off) < 0 || (((kd_slice_struct_CEnt_get((*(kd_self)).kd_consts, kd_i)).kd_off + (kd_slice_struct_CEnt_get((*(kd_self)).kd_consts, kd_i)).kd_len)) < ((kd_slice_struct_CEnt_get((*(kd_self)).kd_consts, kd_i)).kd_off) || (((kd_slice_struct_CEnt_get((*(kd_self)).kd_consts, kd_i)).kd_off + (kd_slice_struct_CEnt_get((*(kd_self)).kd_consts, kd_i)).kd_len)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_CEnt_get((*(kd_self)).kd_consts, kd_i)).kd_off), .len = (((kd_slice_struct_CEnt_get((*(kd_self)).kd_consts, kd_i)).kd_off + (kd_slice_struct_CEnt_get((*(kd_self)).kd_consts, kd_i)).kd_len)) - ((kd_slice_struct_CEnt_get((*(kd_self)).kd_consts, kd_i)).kd_off) });
        if (kd_str_eq(kd_ent, kd_name)) {
            return (((kd_struct_EvRes){ .kd_ok = true, .kd_isb = (kd_slice_struct_CEnt_get((*(kd_self)).kd_consts, kd_i)).kd_isb, .kd_val = (kd_slice_struct_CEnt_get((*(kd_self)).kd_consts, kd_i)).kd_val }));
        }
        kd_i = kd_i + (1);
    }
    return (kd_ev_err());
}

int64_t kd_Em_ty_base(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n) {
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_n)))).kd_flags & kd_F_APP) != 0)) {
        return (kd_Em_app_ty(kd_self, kd_a, kd_n, false));
    }
    return (kd_Em_base_code(kd_self, kd_Em_tname(kd_self, kd_n)));
}

int64_t kd_Em_ty_base_inst(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n) {
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_n)))).kd_flags & kd_F_APP) != 0)) {
        return (kd_Em_app_ty(kd_self, kd_a, kd_n, true));
    }
    return (kd_Em_base_code(kd_self, kd_Em_tname(kd_self, kd_n)));
}

int64_t kd_Em_arrparam_len(kd_struct_Em* kd_self, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    int64_t kd_bi = kd_Em_sb_find(kd_self, (( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_yoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_yoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_ylen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_yoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_yoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_ylen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_yoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_yoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_ylen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_yoff) }), false);
    if ((kd_bi >= 0)) {
        return (kd_slice_int64_t_get((*(kd_self)).kd_sb_val, ((uintptr_t)(kd_bi))));
    }
    return (0);
}

int64_t kd_Em_resolve_ty(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_ARRPARAM) != 0)) {
        int64_t kd_pe0 = kd_Em_ty_base(kd_self, kd_a, kd_n);
        if ((kd_pe0 == kd_ET_NONE)) {
            return (kd_ET_VOID);
        }
        int64_t kd_plen = kd_Em_arrparam_len(kd_self, kd_n);
        uintptr_t kd_pi0 = 0;
        while ((kd_pi0 < (*(kd_self)).kd_ar_count)) {
            if (((kd_slice_int64_t_get((*(kd_self)).kd_ar_elem, kd_pi0) == kd_pe0) && (kd_slice_int64_t_get((*(kd_self)).kd_ar_len_, kd_pi0) == kd_plen))) {
                return ((kd_ET_ARR_BASE + ((int64_t)(kd_pi0))));
            }
            kd_pi0 = kd_pi0 + (1);
        }
        return (kd_pe0);
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_ARRLIT) != 0)) {
        int64_t kd_ae = kd_Em_ty_base(kd_self, kd_a, kd_n);
        if ((kd_ae == kd_ET_NONE)) {
            return (kd_ET_VOID);
        }
        int64_t kd_alen = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val;
        uintptr_t kd_i = 0;
        while ((kd_i < (*(kd_self)).kd_ar_count)) {
            if (((kd_slice_int64_t_get((*(kd_self)).kd_ar_elem, kd_i) == kd_ae) && (kd_slice_int64_t_get((*(kd_self)).kd_ar_len_, kd_i) == kd_alen))) {
                return ((kd_ET_ARR_BASE + ((int64_t)(kd_i))));
            }
            kd_i = kd_i + (1);
        }
        return (kd_ae);
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_SLICE) != 0)) {
        int64_t kd_e = kd_Em_ty_base(kd_self, kd_a, kd_n);
        if ((kd_e == kd_ET_NONE)) {
            return (kd_ET_VOID);
        }
        return (kd_et_slice_of(kd_e));
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_OPT) != 0)) {
        int64_t kd_oe = kd_Em_ty_base(kd_self, kd_a, kd_n);
        if ((kd_oe == kd_ET_NONE)) {
            return (kd_ET_VOID);
        }
        uintptr_t kd_oi = 0;
        while ((kd_oi < (*(kd_self)).kd_opt_count)) {
            if ((kd_slice_int64_t_get((*(kd_self)).kd_opt_inners, kd_oi) == kd_oe)) {
                return ((kd_ET_OPT_BASE + ((int64_t)(kd_oi))));
            }
            kd_oi = kd_oi + (1);
        }
        return (kd_oe);
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_ERR) != 0)) {
        int64_t kd_ee = kd_Em_ty_base(kd_self, kd_a, kd_n);
        if ((kd_ee == kd_ET_NONE)) {
            return (kd_ET_VOID);
        }
        uintptr_t kd_ei = 0;
        while ((kd_ei < (*(kd_self)).kd_eu_count)) {
            if ((kd_slice_int64_t_get((*(kd_self)).kd_eu_payloads, kd_ei) == kd_ee)) {
                return ((kd_ET_ERRU_BASE + ((int64_t)(kd_ei))));
            }
            kd_ei = kd_ei + (1);
        }
        return (kd_ee);
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_PTR) != 0)) {
        int64_t kd_pe = kd_Em_ty_base(kd_self, kd_a, kd_n);
        if ((kd_pe == kd_ET_NONE)) {
            kd_pe = kd_ET_VOID;
        }
        uintptr_t kd_pi = 0;
        while ((kd_pi < (*(kd_self)).kd_pt_count)) {
            if (((kd_slice_int64_t_get((*(kd_self)).kd_pt_pointees, kd_pi) == kd_pe) && kd_slice_bool_get((*(kd_self)).kd_pt_local, kd_pi))) {
                return ((kd_ET_PTR_BASE + ((int64_t)(kd_pi))));
            }
            kd_pi = kd_pi + (1);
        }
        return (kd_ET_PTR_BASE);
    }
    int64_t kd_t = kd_Em_ty_base(kd_self, kd_a, kd_n);
    if ((kd_t == kd_ET_NONE)) {
        return (kd_ET_VOID);
    }
    return (kd_t);
}

kd_slice_uint8_t kd_Em_cty(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_ARRPARAM) != 0)) {
        int64_t kd_pae = kd_Em_ty_base(kd_self, kd_a, kd_n);
        kd_slice_uint8_t kd_ptag = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"int64_t", .len = 7 });
        if ((kd_pae != kd_ET_NONE)) {
            kd_ptag = kd_Em_mangle_of(kd_self, kd_a, kd_pae);
        }
        kd_struct_StrBuilder kd_sbp0 = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sbp0)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_arr_", .len = 7 }));
        kd_StrBuilder_append((&(kd_sbp0)), kd_a, kd_ptag);
        kd_StrBuilder_append((&(kd_sbp0)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_", .len = 1 }));
        kd_StrBuilder_append_i64((&(kd_sbp0)), kd_a, kd_Em_arrparam_len(kd_self, kd_n));
        kd_slice_uint8_t kd_sp0 = kd_StrBuilder_build(kd_sbp0, kd_a);
        kd_StrBuilder_deinit(kd_sbp0, kd_a);
        return (kd_sp0);
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_ARRLIT) != 0)) {
        int64_t kd_ae = kd_Em_ty_base(kd_self, kd_a, kd_n);
        kd_slice_uint8_t kd_tag = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"int64_t", .len = 7 });
        if ((kd_ae != kd_ET_NONE)) {
            kd_tag = kd_Em_mangle_of(kd_self, kd_a, kd_ae);
        }
        kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_arr_", .len = 7 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_tag);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_", .len = 1 }));
        kd_StrBuilder_append_i64((&(kd_sb)), kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val);
        kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
        kd_StrBuilder_deinit(kd_sb, kd_a);
        return (kd_s);
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_SLICE) != 0)) {
        int64_t kd_e = kd_Em_ty_base(kd_self, kd_a, kd_n);
        if ((kd_e == kd_ET_NONE)) {
            return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_slice_int64_t", .len = 16 }));
        }
        return (kd_Em_sl_c_name(kd_self, kd_a, kd_et_slice_of(kd_e)));
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_OPT) != 0)) {
        int64_t kd_oe = kd_Em_ty_base(kd_self, kd_a, kd_n);
        if ((kd_oe == kd_ET_NONE)) {
            return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_opt_int64_t", .len = 14 }));
        }
        kd_struct_StrBuilder kd_sbo = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sbo)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_opt_", .len = 7 }));
        kd_StrBuilder_append((&(kd_sbo)), kd_a, kd_Em_mangle_of(kd_self, kd_a, kd_oe));
        kd_slice_uint8_t kd_so = kd_StrBuilder_build(kd_sbo, kd_a);
        kd_StrBuilder_deinit(kd_sbo, kd_a);
        return (kd_so);
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_ERR) != 0)) {
        int64_t kd_ee = kd_Em_ty_base(kd_self, kd_a, kd_n);
        if ((kd_ee == kd_ET_NONE)) {
            return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_err_int64_t", .len = 14 }));
        }
        kd_struct_StrBuilder kd_sbe = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sbe)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_err_", .len = 7 }));
        kd_StrBuilder_append((&(kd_sbe)), kd_a, kd_Em_mangle_of(kd_self, kd_a, kd_ee));
        kd_slice_uint8_t kd_se = kd_StrBuilder_build(kd_sbe, kd_a);
        kd_StrBuilder_deinit(kd_sbe, kd_a);
        return (kd_se);
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_PTR) != 0)) {
        int64_t kd_pe2 = kd_Em_ty_base(kd_self, kd_a, kd_n);
        kd_slice_uint8_t kd_ptag = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"int64_t", .len = 7 });
        if ((kd_pe2 != kd_ET_NONE)) {
            kd_ptag = kd_Em_cty_of(kd_self, kd_a, kd_pe2);
        }
        kd_struct_StrBuilder kd_sbp2 = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sbp2)), kd_a, kd_ptag);
        kd_StrBuilder_append((&(kd_sbp2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"*", .len = 1 }));
        kd_slice_uint8_t kd_sp2 = kd_StrBuilder_build(kd_sbp2, kd_a);
        kd_StrBuilder_deinit(kd_sbp2, kd_a);
        return (kd_sp2);
    }
    int64_t kd_t = kd_Em_ty_base(kd_self, kd_a, kd_n);
    if ((kd_t == kd_ET_NONE)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"int64_t", .len = 7 }));
    }
    return (kd_Em_cty_of(kd_self, kd_a, kd_t));
}

kd_struct_EvRes kd_Em_eval(kd_struct_Em* kd_self, int32_t kd_n) {
    if ((kd_n < 0)) {
        return (kd_ev_err());
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    if ((kd_k == kd_ND_INT)) {
        return (kd_ev_int((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val));
    }
    if ((kd_k == kd_ND_BOOL)) {
        return (kd_ev_bool((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val));
    }
    if ((kd_k == kd_ND_IDENT)) {
        if ((*(kd_self)).kd_ev_vsubst) {
            int64_t kd_vbi = kd_Em_sb_find(kd_self, kd_Em_xname(kd_self, kd_n), false);
            if ((kd_vbi >= 0)) {
                return (kd_ev_int(kd_slice_int64_t_get((*(kd_self)).kd_sb_val, ((uintptr_t)(kd_vbi)))));
            }
        }
        return (kd_Em_const_lookup(kd_self, kd_Em_xname(kd_self, kd_n)));
    }
    if ((kd_k == kd_ND_COMPTIME)) {
        return (kd_Em_eval(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a));
    }
    if ((kd_k == kd_ND_UNARY)) {
        kd_struct_EvRes kd_v = kd_Em_eval(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if ((!(kd_v).kd_ok)) {
            return (kd_v);
        }
        int64_t kd_op = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val;
        if ((kd_op == kd_UOP_NEG)) {
            if ((kd_v).kd_isb) {
                return (kd_ev_err());
            }
            if (((kd_v).kd_val == kd_ev_i64_min())) {
                return (kd_ev_int((kd_v).kd_val));
            }
            return (kd_ev_int((0 - (kd_v).kd_val)));
        }
        if ((kd_op == kd_UOP_NOT)) {
            if ((!(kd_v).kd_isb)) {
                return (kd_ev_err());
            }
            if (((kd_v).kd_val == 0)) {
                return (kd_ev_bool(1));
            }
            return (kd_ev_bool(0));
        }
        if ((kd_v).kd_isb) {
            return (kd_ev_err());
        }
        return (kd_ev_int((~(kd_v).kd_val)));
    }
    if ((kd_k == kd_ND_BIN)) {
        kd_struct_EvRes kd_l = kd_Em_eval(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if ((!(kd_l).kd_ok)) {
            return (kd_l);
        }
        kd_struct_EvRes kd_r = kd_Em_eval(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        if ((!(kd_r).kd_ok)) {
            return (kd_r);
        }
        return (kd_Em_eval_binary(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val, kd_l, kd_r));
    }
    return (kd_ev_err());
}

kd_struct_EvRes kd_Em_eval_binary(kd_struct_Em* kd_self, int64_t kd_op, kd_struct_EvRes kd_l, kd_struct_EvRes kd_r) {
    if ((((((kd_op == kd_OPC_ADD) || (kd_op == kd_OPC_SUB)) || (kd_op == kd_OPC_MUL)) || (kd_op == kd_OPC_DIV)) || (kd_op == kd_OPC_REM))) {
        if (((kd_l).kd_isb || (kd_r).kd_isb)) {
            return (kd_ev_err());
        }
        if ((kd_op == kd_OPC_ADD)) {
            return (kd_ev_int(((kd_l).kd_val + (kd_r).kd_val)));
        }
        if ((kd_op == kd_OPC_SUB)) {
            return (kd_ev_int(((kd_l).kd_val - (kd_r).kd_val)));
        }
        if ((kd_op == kd_OPC_MUL)) {
            return (kd_ev_int(((kd_l).kd_val * (kd_r).kd_val)));
        }
        if (((kd_r).kd_val == 0)) {
            return (kd_ev_err());
        }
        if ((((kd_l).kd_val == kd_ev_i64_min()) && ((kd_r).kd_val == (0 - 1)))) {
            if ((kd_op == kd_OPC_DIV)) {
                return (kd_ev_int((kd_l).kd_val));
            }
            return (kd_ev_int(0));
        }
        if ((kd_op == kd_OPC_DIV)) {
            return (kd_ev_int(((kd_l).kd_val / (kd_r).kd_val)));
        }
        return (kd_ev_int(((kd_l).kd_val % (kd_r).kd_val)));
    }
    if (((kd_op == kd_OPC_EQ) || (kd_op == kd_OPC_NE))) {
        if (((kd_l).kd_isb != (kd_r).kd_isb)) {
            return (kd_ev_err());
        }
        bool kd_eq = ((kd_l).kd_val == (kd_r).kd_val);
        if ((kd_op == kd_OPC_NE)) {
            kd_eq = (!kd_eq);
        }
        if (kd_eq) {
            return (kd_ev_bool(1));
        }
        return (kd_ev_bool(0));
    }
    if (((((kd_op == kd_OPC_LT) || (kd_op == kd_OPC_LE)) || (kd_op == kd_OPC_GT)) || (kd_op == kd_OPC_GE))) {
        if (((kd_l).kd_isb != (kd_r).kd_isb)) {
            return (kd_ev_err());
        }
        bool kd_v = false;
        if ((kd_op == kd_OPC_LT)) {
            kd_v = ((kd_l).kd_val < (kd_r).kd_val);
        }
        if ((kd_op == kd_OPC_LE)) {
            kd_v = ((kd_l).kd_val <= (kd_r).kd_val);
        }
        if ((kd_op == kd_OPC_GT)) {
            kd_v = ((kd_l).kd_val > (kd_r).kd_val);
        }
        if ((kd_op == kd_OPC_GE)) {
            kd_v = ((kd_l).kd_val >= (kd_r).kd_val);
        }
        if (kd_v) {
            return (kd_ev_bool(1));
        }
        return (kd_ev_bool(0));
    }
    if (((kd_op == kd_OPC_AND) || (kd_op == kd_OPC_OR))) {
        if (((!(kd_l).kd_isb) || (!(kd_r).kd_isb))) {
            return (kd_ev_err());
        }
        bool kd_b = false;
        if ((kd_op == kd_OPC_AND)) {
            kd_b = (((kd_l).kd_val != 0) && ((kd_r).kd_val != 0));
        }
        if ((kd_op == kd_OPC_OR)) {
            kd_b = (((kd_l).kd_val != 0) || ((kd_r).kd_val != 0));
        }
        if (kd_b) {
            return (kd_ev_bool(1));
        }
        return (kd_ev_bool(0));
    }
    if (((kd_l).kd_isb || (kd_r).kd_isb)) {
        return (kd_ev_err());
    }
    if ((kd_op == kd_OPC_BAND)) {
        return (kd_ev_int(((kd_l).kd_val & (kd_r).kd_val)));
    }
    if ((kd_op == kd_OPC_BOR)) {
        return (kd_ev_int(((kd_l).kd_val | (kd_r).kd_val)));
    }
    if ((kd_op == kd_OPC_BXOR)) {
        return (kd_ev_int(((kd_l).kd_val ^ (kd_r).kd_val)));
    }
    if ((kd_op == kd_OPC_SHL)) {
        return (kd_ev_int(((kd_l).kd_val << ((kd_r).kd_val & 63))));
    }
    return (kd_ev_int(((kd_l).kd_val >> ((kd_r).kd_val & 63))));
}

kd_slice_uint8_t kd_Em_trunc_back(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t, kd_slice_uint8_t kd_s) {
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((", .len = 2 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_et_c_name(kd_t));
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")", .len = 1 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_s);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")", .len = 1 }));
    kd_slice_uint8_t kd_r = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    return (kd_r);
}

kd_slice_uint8_t kd_Em_const_literal(kd_struct_Em* kd_self, kd_allocator kd_a, kd_struct_EvRes kd_v) {
    if ((kd_v).kd_isb) {
        if (((kd_v).kd_val != 0)) {
            return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"true", .len = 4 }));
        }
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"false", .len = 5 }));
    }
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append_i64((&(kd_sb)), kd_a, (kd_v).kd_val);
    kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    return (kd_s);
}

bool kd_Em_is_ptr_to_struct(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n) {
    int64_t kd_t = kd_Em_type_of_expr(kd_self, kd_a, kd_n);
    if ((!kd_et_is_ptr(kd_t))) {
        return (false);
    }
    return (kd_et_is_struct(kd_Em_pt_pointee_of(kd_self, kd_t)));
}

int64_t kd_Em_type_of_expr(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n) {
    if ((kd_n < 0)) {
        return (kd_ET_NONE);
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    if ((kd_k == kd_ND_INT)) {
        return (kd_ET_I64);
    }
    if ((kd_k == kd_ND_FLOAT)) {
        return (kd_ET_F64);
    }
    if ((kd_k == kd_ND_BOOL)) {
        return (kd_ET_BOOL);
    }
    if ((kd_k == kd_ND_STR)) {
        return (kd_ET_SLICE_U8);
    }
    if ((kd_k == kd_ND_IDENT)) {
        return (kd_Em_vt_lookup(kd_self, kd_Em_xname(kd_self, kd_n)));
    }
    if ((kd_k == kd_ND_UNARY)) {
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val == kd_UOP_NOT)) {
            return (kd_ET_BOOL);
        }
        return (kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a));
    }
    if ((kd_k == kd_ND_BIN)) {
        if (kd_es_is_bool_result((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val)) {
            return (kd_ET_BOOL);
        }
        return (kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a));
    }
    if ((kd_k == kd_ND_CALL)) {
        kd_slice_uint8_t kd_callee = kd_Em_xname(kd_self, kd_n);
        if (kd_str_eq(kd_callee, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"c_allocator", .len = 11 }))) {
            return (kd_ET_ALLOC);
        }
        if (kd_str_eq(kd_callee, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"alloc", .len = 5 }))) {
            int32_t kd_a0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            int32_t kd_a1 = (0 - 1);
            if ((kd_a0 >= 0)) {
                kd_a1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_a0)))).kd_next;
            }
            if (((kd_a1 >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_a1)))).kd_kind == kd_ND_IDENT))) {
                int64_t kd_e = kd_Em_base_code(kd_self, kd_Em_xname(kd_self, kd_a1));
                if ((kd_e != kd_ET_NONE)) {
                    return (kd_et_slice_of(kd_e));
                }
            }
            return (kd_ET_NONE);
        }
        int64_t kd_tgrow = kd_Em_gf_row_of(kd_self, kd_callee);
        if ((kd_tgrow >= 0)) {
            int32_t kd_tgn = kd_slice_int32_t_get((*(kd_self)).kd_gf_node, ((uintptr_t)(kd_tgrow)));
            uintptr_t kd_ts0 = (*(kd_self)).kd_sb_start;
            uintptr_t kd_ts1 = (*(kd_self)).kd_sb_end;
            uintptr_t kd_tcand = (*(kd_self)).kd_sb_len;
            kd_struct_GcSub kd_tgs = kd_Em_build_gcall_subst(kd_self, kd_a, kd_tgrow, kd_n);
            if ((kd_tgs).kd_ok) {
            }
            ((*(kd_self)).kd_sb_start) = (kd_tcand);
            ((*(kd_self)).kd_sb_end) = ((*(kd_self)).kd_sb_len);
            int64_t kd_trt = kd_Em_resolve_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_tgn)))).kd_b);
            ((*(kd_self)).kd_sb_start) = (kd_ts0);
            ((*(kd_self)).kd_sb_end) = (kd_ts1);
            ((*(kd_self)).kd_sb_len) = (kd_tcand);
            return (kd_trt);
        }
        return (kd_Em_fn_ret_of(kd_self, kd_callee));
    }
    if ((kd_k == kd_ND_COMPTIME)) {
        return (kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a));
    }
    if ((kd_k == kd_ND_BUILTIN)) {
        if (kd_str_eq(kd_Em_xname(kd_self, kd_n), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"as", .len = 2 }))) {
            int32_t kd_b0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            if (((kd_b0 >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_b0)))).kd_kind == kd_ND_IDENT))) {
                int64_t kd_t2 = kd_Em_base_code(kd_self, kd_Em_xname(kd_self, kd_b0));
                if ((kd_t2 == kd_ET_NONE)) {
                    return (kd_ET_VOID);
                }
                return (kd_t2);
            }
        }
        if (kd_str_eq(kd_Em_xname(kd_self, kd_n), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"intFromEnum", .len = 11 }))) {
            return (kd_ET_I64);
        }
        if (kd_str_eq(kd_Em_xname(kd_self, kd_n), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"sizeOf", .len = 6 }))) {
            return (kd_ET_USIZE);
        }
        if (kd_str_eq(kd_Em_xname(kd_self, kd_n), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"typeName", .len = 8 }))) {
            return (kd_ET_SLICE_U8);
        }
        if (kd_str_eq(kd_Em_xname(kd_self, kd_n), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"readFile", .len = 8 }))) {
            return (kd_ET_SLICE_U8);
        }
        if (kd_str_eq(kd_Em_xname(kd_self, kd_n), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"readLine", .len = 8 }))) {
            return (kd_ET_SLICE_U8);
        }
        if (kd_str_eq(kd_Em_xname(kd_self, kd_n), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"arg", .len = 3 }))) {
            return (kd_ET_SLICE_U8);
        }
        if (kd_str_eq(kd_Em_xname(kd_self, kd_n), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"writeFile", .len = 9 }))) {
            return (kd_ET_BOOL);
        }
        if (kd_str_eq(kd_Em_xname(kd_self, kd_n), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"appendFile", .len = 10 }))) {
            return (kd_ET_BOOL);
        }
        if (kd_str_eq(kd_Em_xname(kd_self, kd_n), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"argc", .len = 4 }))) {
            return (kd_ET_I64);
        }
        if (kd_str_eq(kd_Em_xname(kd_self, kd_n), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"enumFromInt", .len = 11 }))) {
            int32_t kd_eb0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            if (((kd_eb0 >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_eb0)))).kd_kind == kd_ND_IDENT))) {
                return (kd_Em_base_code(kd_self, kd_Em_xname(kd_self, kd_eb0)));
            }
            return (kd_ET_NONE);
        }
        return (kd_ET_NONE);
    }
    if ((kd_k == kd_ND_FIELD)) {
        int32_t kd_fb0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        if (((kd_fb0 >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_fb0)))).kd_kind == kd_ND_IDENT))) {
            int64_t kd_fec0 = kd_Em_en_code_of(kd_self, kd_Em_xname(kd_self, kd_fb0));
            if ((kd_fec0 != kd_ET_NONE)) {
                return (kd_fec0);
            }
        }
        int64_t kd_bt = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if (kd_et_is_struct(kd_bt)) {
            int64_t kd_ft = kd_Em_st_field_ty(kd_self, kd_bt, kd_Em_xname(kd_self, kd_n));
            if ((kd_ft == kd_ET_NONE)) {
                return (kd_ET_NONE);
            }
            return (kd_ft);
        }
        if ((kd_et_is_ptr(kd_bt) && kd_et_is_struct(kd_Em_pt_pointee_of(kd_self, kd_bt)))) {
            int64_t kd_ft2 = kd_Em_st_field_ty(kd_self, kd_Em_pt_pointee_of(kd_self, kd_bt), kd_Em_xname(kd_self, kd_n));
            if ((kd_ft2 == kd_ET_NONE)) {
                return (kd_ET_NONE);
            }
            return (kd_ft2);
        }
        if (kd_str_eq(kd_Em_xname(kd_self, kd_n), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"len", .len = 3 }))) {
            if ((kd_et_is_arr(kd_bt) || kd_et_is_slice(kd_bt))) {
                return (kd_ET_USIZE);
            }
        }
        return (kd_ET_NONE);
    }
    if ((kd_k == kd_ND_SLIT)) {
        int64_t kd_slu = kd_Em_un_code_of(kd_self, kd_Em_xname(kd_self, kd_n));
        if ((kd_slu != kd_ET_NONE)) {
            return (kd_slu);
        }
        int64_t kd_slt = kd_Em_st_code_of(kd_self, kd_Em_xname(kd_self, kd_n));
        if ((kd_slt != kd_ET_NONE)) {
            return (kd_slt);
        }
        int64_t kd_slb2 = kd_Em_base_code(kd_self, kd_Em_xname(kd_self, kd_n));
        if (kd_et_is_struct(kd_slb2)) {
            return (kd_slb2);
        }
        return (kd_ET_NONE);
    }
    if ((kd_k == kd_ND_NULL)) {
        return (kd_ET_NONE);
    }
    if ((kd_k == kd_ND_ERRLIT)) {
        return (kd_ET_NONE);
    }
    if ((kd_k == kd_ND_ADDROF)) {
        int64_t kd_apt = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if ((kd_apt == kd_ET_NONE)) {
            return (kd_ET_NONE);
        }
        return (kd_Em_pt_local_code(kd_self, kd_apt));
    }
    if ((kd_k == kd_ND_DEREF)) {
        int64_t kd_dpt = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if (kd_et_is_ptr(kd_dpt)) {
            return (kd_Em_pt_pointee_of(kd_self, kd_dpt));
        }
        return (kd_dpt);
    }
    if ((kd_k == kd_ND_TRY)) {
        int64_t kd_tt = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if (kd_et_is_erru(kd_tt)) {
            return (kd_Em_eu_payload_of(kd_self, kd_tt));
        }
        return (kd_tt);
    }
    if ((kd_k == kd_ND_CATCH)) {
        int64_t kd_ct = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if (kd_et_is_erru(kd_ct)) {
            return (kd_Em_eu_payload_of(kd_self, kd_ct));
        }
        return (kd_ct);
    }
    if ((kd_k == kd_ND_ORELSE)) {
        int64_t kd_olt = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if (kd_et_is_opt(kd_olt)) {
            return (kd_Em_opt_inner_of(kd_self, kd_olt));
        }
        return (kd_ET_NONE);
    }
    if ((kd_k == kd_ND_UNWRAP)) {
        int64_t kd_ut = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if (kd_et_is_opt(kd_ut)) {
            return (kd_Em_opt_inner_of(kd_self, kd_ut));
        }
        return (kd_ET_NONE);
    }
    if ((kd_k == kd_ND_MCALL)) {
        int32_t kd_rn = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        int64_t kd_rsid = kd_ET_NONE;
        if (((kd_rn >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_rn)))).kd_kind == kd_ND_IDENT))) {
            int64_t kd_rb = kd_Em_base_code(kd_self, kd_Em_xname(kd_self, kd_rn));
            if (kd_et_is_struct(kd_rb)) {
                kd_rsid = kd_rb;
            }
        }
        if ((((kd_rsid == kd_ET_NONE) && (kd_rn >= 0)) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_rn)))).kd_kind == kd_ND_CALL))) {
            int64_t kd_rtc2 = kd_Em_tc_row_of(kd_self, kd_Em_xname(kd_self, kd_rn));
            if ((kd_rtc2 >= 0)) {
                int64_t kd_rapp = kd_Em_app_expr_lookup(kd_self, kd_a, kd_rtc2, kd_rn);
                if (kd_et_is_struct(kd_rapp)) {
                    kd_rsid = kd_rapp;
                }
            }
        }
        if ((kd_rsid == kd_ET_NONE)) {
            int64_t kd_rt = kd_Em_type_of_expr(kd_self, kd_a, kd_rn);
            if (kd_et_is_struct(kd_rt)) {
                kd_rsid = kd_rt;
            }
            if ((kd_et_is_ptr(kd_rt) && kd_et_is_struct(kd_Em_pt_pointee_of(kd_self, kd_rt)))) {
                kd_rsid = kd_Em_pt_pointee_of(kd_self, kd_rt);
            }
        }
        if ((kd_rsid == kd_ET_NONE)) {
            return (kd_ET_NONE);
        }
        return (kd_Em_mt_ret_of(kd_self, kd_rsid, kd_Em_xname(kd_self, kd_n)));
    }
    if ((kd_k == kd_ND_INDEX)) {
        int64_t kd_bt2 = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if (kd_et_is_arr(kd_bt2)) {
            return (kd_Em_arr_elem_of(kd_self, kd_bt2));
        }
        if (kd_et_is_slice(kd_bt2)) {
            return (kd_et_slice_elem(kd_bt2));
        }
        return (kd_ET_NONE);
    }
    if ((kd_k == kd_ND_SLICEX)) {
        int64_t kd_bt3 = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if (kd_et_is_arr(kd_bt3)) {
            return (kd_et_slice_of(kd_Em_arr_elem_of(kd_self, kd_bt3)));
        }
        if (kd_et_is_slice(kd_bt3)) {
            return (kd_bt3);
        }
        return (kd_ET_NONE);
    }
    if ((kd_k == kd_ND_ALIT)) {
        int64_t kd_at = kd_Em_resolve_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if (kd_et_is_arr(kd_at)) {
            return (kd_at);
        }
        return (kd_ET_NONE);
    }
    return (kd_ET_NONE);
}

kd_slice_uint8_t kd_Em_emit_coerced(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n, int64_t kd_expected) {
    if ((((kd_n >= 0) && kd_et_is_enum(kd_expected)) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_n)))).kd_kind == kd_ND_ENUMLIT))) {
        kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_en_c_name(kd_self, kd_a, kd_expected));
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_", .len = 1 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_xname(kd_self, kd_n));
        kd_slice_uint8_t kd_out = kd_StrBuilder_build(kd_sb, kd_a);
        kd_StrBuilder_deinit(kd_sb, kd_a);
        return (kd_out);
    }
    if (((kd_n >= 0) && kd_et_is_opt(kd_expected))) {
        kd_slice_uint8_t kd_oname = kd_Em_opt_c_name(kd_self, kd_a, kd_expected);
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_n)))).kd_kind == kd_ND_NULL)) {
            kd_struct_StrBuilder kd_sb1 = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sb1)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((", .len = 2 }));
            kd_StrBuilder_append((&(kd_sb1)), kd_a, kd_oname);
            kd_StrBuilder_append((&(kd_sb1)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"){ .has = false })", .len = 18 }));
            kd_slice_uint8_t kd_o1 = kd_StrBuilder_build(kd_sb1, kd_a);
            kd_StrBuilder_deinit(kd_sb1, kd_a);
            return (kd_o1);
        }
        if (kd_et_is_opt(kd_Em_type_of_expr(kd_self, kd_a, kd_n))) {
            return (kd_Em_emit_expr(kd_self, kd_a, kd_n));
        }
        kd_slice_uint8_t kd_inner = kd_Em_emit_coerced(kd_self, kd_a, kd_n, kd_Em_opt_inner_of(kd_self, kd_expected));
        kd_struct_StrBuilder kd_sb2 = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((", .len = 2 }));
        kd_StrBuilder_append((&(kd_sb2)), kd_a, kd_oname);
        kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"){ .has = true, .val = ", .len = 23 }));
        kd_StrBuilder_append((&(kd_sb2)), kd_a, kd_inner);
        kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" })", .len = 3 }));
        kd_slice_uint8_t kd_o2 = kd_StrBuilder_build(kd_sb2, kd_a);
        kd_StrBuilder_deinit(kd_sb2, kd_a);
        return (kd_o2);
    }
    if (((kd_n >= 0) && kd_et_is_erru(kd_expected))) {
        kd_slice_uint8_t kd_ename = kd_Em_eu_c_name(kd_self, kd_a, kd_expected);
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_n)))).kd_kind == kd_ND_ERRLIT)) {
            kd_struct_StrBuilder kd_sb3 = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((", .len = 2 }));
            kd_StrBuilder_append((&(kd_sb3)), kd_a, kd_ename);
            kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"){ .err = ", .len = 10 }));
            kd_StrBuilder_append_i64((&(kd_sb3)), kd_a, kd_Em_er_code_of(kd_self, kd_Em_xname(kd_self, kd_n)));
            kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" })", .len = 3 }));
            kd_slice_uint8_t kd_o3 = kd_StrBuilder_build(kd_sb3, kd_a);
            kd_StrBuilder_deinit(kd_sb3, kd_a);
            return (kd_o3);
        }
        if (kd_et_is_erru(kd_Em_type_of_expr(kd_self, kd_a, kd_n))) {
            return (kd_Em_emit_expr(kd_self, kd_a, kd_n));
        }
        if ((kd_Em_eu_payload_of(kd_self, kd_expected) == kd_ET_VOID)) {
            kd_slice_uint8_t kd_vsrc = kd_Em_emit_expr(kd_self, kd_a, kd_n);
            kd_struct_StrBuilder kd_sb4 = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((", .len = 2 }));
            kd_StrBuilder_append((&(kd_sb4)), kd_a, kd_vsrc);
            kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"), ((", .len = 5 }));
            kd_StrBuilder_append((&(kd_sb4)), kd_a, kd_ename);
            kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"){ .err = 0 }))", .len = 15 }));
            kd_slice_uint8_t kd_o4 = kd_StrBuilder_build(kd_sb4, kd_a);
            kd_StrBuilder_deinit(kd_sb4, kd_a);
            return (kd_o4);
        }
        kd_slice_uint8_t kd_succ = kd_Em_emit_coerced(kd_self, kd_a, kd_n, kd_Em_eu_payload_of(kd_self, kd_expected));
        kd_struct_StrBuilder kd_sb5 = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb5)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((", .len = 2 }));
        kd_StrBuilder_append((&(kd_sb5)), kd_a, kd_ename);
        kd_StrBuilder_append((&(kd_sb5)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"){ .err = 0, .val = ", .len = 20 }));
        kd_StrBuilder_append((&(kd_sb5)), kd_a, kd_succ);
        kd_StrBuilder_append((&(kd_sb5)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" })", .len = 3 }));
        kd_slice_uint8_t kd_o5 = kd_StrBuilder_build(kd_sb5, kd_a);
        kd_StrBuilder_deinit(kd_sb5, kd_a);
        return (kd_o5);
    }
    return (kd_Em_emit_expr(kd_self, kd_a, kd_n));
}

kd_slice_uint8_t kd_Em_coerce_str(kd_struct_Em* kd_self, kd_allocator kd_a, kd_slice_uint8_t kd_raw, int64_t kd_src, int64_t kd_expected) {
    if (kd_et_is_opt(kd_expected)) {
        if (kd_et_is_opt(kd_src)) {
            return (kd_raw);
        }
        kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((", .len = 2 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_opt_c_name(kd_self, kd_a, kd_expected));
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"){ .has = true, .val = ", .len = 23 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_raw);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" })", .len = 3 }));
        kd_slice_uint8_t kd_o = kd_StrBuilder_build(kd_sb, kd_a);
        kd_StrBuilder_deinit(kd_sb, kd_a);
        return (kd_o);
    }
    if (kd_et_is_erru(kd_expected)) {
        if (kd_et_is_erru(kd_src)) {
            return (kd_raw);
        }
        kd_slice_uint8_t kd_ename = kd_Em_eu_c_name(kd_self, kd_a, kd_expected);
        if ((kd_Em_eu_payload_of(kd_self, kd_expected) == kd_ET_VOID)) {
            kd_struct_StrBuilder kd_sb2 = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((", .len = 2 }));
            kd_StrBuilder_append((&(kd_sb2)), kd_a, kd_raw);
            kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"), ((", .len = 5 }));
            kd_StrBuilder_append((&(kd_sb2)), kd_a, kd_ename);
            kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"){ .err = 0 }))", .len = 15 }));
            kd_slice_uint8_t kd_o2 = kd_StrBuilder_build(kd_sb2, kd_a);
            kd_StrBuilder_deinit(kd_sb2, kd_a);
            return (kd_o2);
        }
        kd_struct_StrBuilder kd_sb3 = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((", .len = 2 }));
        kd_StrBuilder_append((&(kd_sb3)), kd_a, kd_ename);
        kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"){ .err = 0, .val = ", .len = 20 }));
        kd_StrBuilder_append((&(kd_sb3)), kd_a, kd_raw);
        kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" })", .len = 3 }));
        kd_slice_uint8_t kd_o3 = kd_StrBuilder_build(kd_sb3, kd_a);
        kd_StrBuilder_deinit(kd_sb3, kd_a);
        return (kd_o3);
    }
    return (kd_raw);
}

kd_slice_uint8_t kd_Em_emit_binop_operand(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n, int32_t kd_sibling) {
    if (((kd_n >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_n)))).kd_kind == kd_ND_ENUMLIT))) {
        int64_t kd_st = kd_Em_type_of_expr(kd_self, kd_a, kd_sibling);
        if (kd_et_is_enum(kd_st)) {
            return (kd_Em_emit_coerced(kd_self, kd_a, kd_n, kd_st));
        }
    }
    return (kd_Em_emit_expr(kd_self, kd_a, kd_n));
}

kd_slice_uint8_t kd_Em_emit_expr(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    if ((kd_k == kd_ND_INT)) {
        kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append_i64((&(kd_sb)), kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val);
        kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
        kd_StrBuilder_deinit(kd_sb, kd_a);
        return (kd_s);
    }
    if ((kd_k == kd_ND_FLOAT)) {
        return (kd_fp_fmt(kd_a, kd_fp_parse(kd_a, (*(kd_self)).kd_src, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_len)));
    }
    if ((kd_k == kd_ND_BOOL)) {
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val != 0)) {
            return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"true", .len = 4 }));
        }
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"false", .len = 5 }));
    }
    if ((kd_k == kd_ND_STR)) {
        kd_slice_uint8_t kd_bytes = kd_es_decode_str(kd_a, (*(kd_self)).kd_src, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_off, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_len);
        kd_slice_uint8_t kd_lit = kd_es_c_string_literal(kd_a, kd_bytes);
        kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((kd_slice_uint8_t){ .ptr = (uint8_t *)", .len = 39 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_lit);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)", .len = ", .len = 9 }));
        kd_StrBuilder_append_i64((&(kd_sb)), kd_a, ((int64_t)((kd_bytes).len)));
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" })", .len = 3 }));
        kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
        kd_StrBuilder_deinit(kd_sb, kd_a);
        return (kd_s);
    }
    if ((kd_k == kd_ND_ENUMLIT)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"0", .len = 1 }));
    }
    if ((kd_k == kd_ND_NULL)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"0", .len = 1 }));
    }
    if ((kd_k == kd_ND_ERRLIT)) {
        kd_struct_StrBuilder kd_sbel = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append_i64((&(kd_sbel)), kd_a, kd_Em_er_code_of(kd_self, kd_Em_xname(kd_self, kd_n)));
        kd_slice_uint8_t kd_sel = kd_StrBuilder_build(kd_sbel, kd_a);
        kd_StrBuilder_deinit(kd_sbel, kd_a);
        return (kd_sel);
    }
    if ((kd_k == kd_ND_TRY)) {
        return (kd_Em_emit_try(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a));
    }
    if ((kd_k == kd_ND_CATCH)) {
        int64_t kd_cxt = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if ((kd_et_is_erru(kd_cxt) && (kd_Em_eu_payload_of(kd_self, kd_cxt) == kd_ET_VOID))) {
            return (kd_Em_emit_catch_void(kd_self, kd_a, kd_n));
        }
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_CAP) != 0)) {
            return (kd_Em_emit_catch_capture(kd_self, kd_a, kd_n));
        }
        kd_slice_uint8_t kd_cl = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if (kd_et_is_erru(kd_cxt)) {
            kd_slice_uint8_t kd_cr = kd_Em_emit_coerced(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b, kd_Em_eu_payload_of(kd_self, kd_cxt));
            kd_struct_StrBuilder kd_sbc = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sbc)), kd_a, kd_Em_eu_c_name(kd_self, kd_a, kd_cxt));
            kd_StrBuilder_append((&(kd_sbc)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_catch(", .len = 7 }));
            kd_StrBuilder_append((&(kd_sbc)), kd_a, kd_cl);
            kd_StrBuilder_append((&(kd_sbc)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)", ", .len = 2 }));
            kd_StrBuilder_append((&(kd_sbc)), kd_a, kd_cr);
            kd_StrBuilder_append((&(kd_sbc)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")", .len = 1 }));
            kd_slice_uint8_t kd_sc = kd_StrBuilder_build(kd_sbc, kd_a);
            kd_StrBuilder_deinit(kd_sbc, kd_a);
            return (kd_sc);
        }
        kd_struct_StrBuilder kd_sbc2 = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sbc2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(", .len = 1 }));
        kd_StrBuilder_append((&(kd_sbc2)), kd_a, kd_cl);
        kd_StrBuilder_append((&(kd_sbc2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")", .len = 1 }));
        kd_slice_uint8_t kd_sc2 = kd_StrBuilder_build(kd_sbc2, kd_a);
        kd_StrBuilder_deinit(kd_sbc2, kd_a);
        return (kd_sc2);
    }
    if ((kd_k == kd_ND_ORELSE)) {
        kd_slice_uint8_t kd_ol = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        int64_t kd_olt = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_struct_StrBuilder kd_sbo = kd_StrBuilder_init(kd_a);
        if (kd_et_is_opt(kd_olt)) {
            kd_slice_uint8_t kd_orr = kd_Em_emit_coerced(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b, kd_Em_opt_inner_of(kd_self, kd_olt));
            kd_StrBuilder_append((&(kd_sbo)), kd_a, kd_Em_opt_c_name(kd_self, kd_a, kd_olt));
            kd_StrBuilder_append((&(kd_sbo)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_orelse(", .len = 8 }));
            kd_StrBuilder_append((&(kd_sbo)), kd_a, kd_ol);
            kd_StrBuilder_append((&(kd_sbo)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)", ", .len = 2 }));
            kd_StrBuilder_append((&(kd_sbo)), kd_a, kd_orr);
            kd_StrBuilder_append((&(kd_sbo)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")", .len = 1 }));
        } else {
            kd_StrBuilder_append((&(kd_sbo)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(", .len = 1 }));
            kd_StrBuilder_append((&(kd_sbo)), kd_a, kd_ol);
            kd_StrBuilder_append((&(kd_sbo)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")", .len = 1 }));
        }
        kd_slice_uint8_t kd_so = kd_StrBuilder_build(kd_sbo, kd_a);
        kd_StrBuilder_deinit(kd_sbo, kd_a);
        return (kd_so);
    }
    if ((kd_k == kd_ND_UNWRAP)) {
        kd_slice_uint8_t kd_ui2 = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        int64_t kd_ut = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_struct_StrBuilder kd_sbu = kd_StrBuilder_init(kd_a);
        if (kd_et_is_opt(kd_ut)) {
            kd_StrBuilder_append((&(kd_sbu)), kd_a, kd_Em_opt_c_name(kd_self, kd_a, kd_ut));
            kd_StrBuilder_append((&(kd_sbu)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_unwrap(", .len = 8 }));
            kd_StrBuilder_append((&(kd_sbu)), kd_a, kd_ui2);
            kd_StrBuilder_append((&(kd_sbu)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")", .len = 1 }));
        } else {
            kd_StrBuilder_append((&(kd_sbu)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(", .len = 1 }));
            kd_StrBuilder_append((&(kd_sbu)), kd_a, kd_ui2);
            kd_StrBuilder_append((&(kd_sbu)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")", .len = 1 }));
        }
        kd_slice_uint8_t kd_su = kd_StrBuilder_build(kd_sbu, kd_a);
        kd_StrBuilder_deinit(kd_sbu, kd_a);
        return (kd_su);
    }
    if ((kd_k == kd_ND_IDENT)) {
        int64_t kd_vbi = kd_Em_sb_find(kd_self, kd_Em_xname(kd_self, kd_n), false);
        if ((kd_vbi >= 0)) {
            kd_struct_StrBuilder kd_sbv0 = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append_i64((&(kd_sbv0)), kd_a, kd_slice_int64_t_get((*(kd_self)).kd_sb_val, ((uintptr_t)(kd_vbi))));
            kd_slice_uint8_t kd_sv0 = kd_StrBuilder_build(kd_sbv0, kd_a);
            kd_StrBuilder_deinit(kd_sbv0, kd_a);
            return (kd_sv0);
        }
        kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_", .len = 3 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_xname(kd_self, kd_n));
        kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
        kd_StrBuilder_deinit(kd_sb, kd_a);
        return (kd_s);
    }
    if ((kd_k == kd_ND_UNARY)) {
        kd_slice_uint8_t kd_inner = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(", .len = 1 }));
        int64_t kd_op = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val;
        if ((kd_op == kd_UOP_NEG)) {
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"-", .len = 1 }));
        }
        if ((kd_op == kd_UOP_NOT)) {
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"!", .len = 1 }));
        }
        if ((kd_op == kd_UOP_BNOT)) {
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"~", .len = 1 }));
        }
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_inner);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")", .len = 1 }));
        kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
        kd_StrBuilder_deinit(kd_sb, kd_a);
        if (((kd_op == kd_UOP_BNOT) || (kd_op == kd_UOP_NEG))) {
            int64_t kd_t = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
            if (kd_et_promotes_in_c(kd_t)) {
                return (kd_Em_trunc_back(kd_self, kd_a, kd_t, kd_s));
            }
        }
        return (kd_s);
    }
    if ((kd_k == kd_ND_BIN)) {
        kd_slice_uint8_t kd_l = kd_Em_emit_binop_operand(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        kd_slice_uint8_t kd_r = kd_Em_emit_binop_operand(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(", .len = 1 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_l);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" ", .len = 1 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_es_c_op((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val));
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" ", .len = 1 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_r);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")", .len = 1 }));
        kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
        kd_StrBuilder_deinit(kd_sb, kd_a);
        int64_t kd_bop = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val;
        if ((((((kd_bop == kd_OPC_SHL) || (kd_bop == kd_OPC_ADD)) || (kd_bop == kd_OPC_SUB)) || (kd_bop == kd_OPC_MUL)) || (kd_bop == kd_OPC_DIV))) {
            int64_t kd_t = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
            if (kd_et_promotes_in_c(kd_t)) {
                return (kd_Em_trunc_back(kd_self, kd_a, kd_t, kd_s));
            }
        }
        return (kd_s);
    }
    if ((kd_k == kd_ND_FIELD)) {
        kd_slice_uint8_t kd_fname = kd_Em_xname(kd_self, kd_n);
        int32_t kd_fb = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        if (((kd_fb >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_fb)))).kd_kind == kd_ND_IDENT))) {
            int64_t kd_fec = kd_Em_en_code_of(kd_self, kd_Em_xname(kd_self, kd_fb));
            if ((kd_fec != kd_ET_NONE)) {
                kd_struct_StrBuilder kd_sbe = kd_StrBuilder_init(kd_a);
                kd_StrBuilder_append((&(kd_sbe)), kd_a, kd_Em_en_c_name(kd_self, kd_a, kd_fec));
                kd_StrBuilder_append((&(kd_sbe)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_", .len = 1 }));
                kd_StrBuilder_append((&(kd_sbe)), kd_a, kd_fname);
                kd_slice_uint8_t kd_se = kd_StrBuilder_build(kd_sbe, kd_a);
                kd_StrBuilder_deinit(kd_sbe, kd_a);
                return (kd_se);
            }
        }
        if (kd_str_eq(kd_fname, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"len", .len = 3 }))) {
            int64_t kd_bta = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
            if (kd_et_is_arr(kd_bta)) {
                kd_struct_StrBuilder kd_sba = kd_StrBuilder_init(kd_a);
                kd_StrBuilder_append((&(kd_sba)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((uintptr_t)", .len = 12 }));
                kd_StrBuilder_append_i64((&(kd_sba)), kd_a, kd_Em_arr_len_of(kd_self, kd_bta));
                kd_StrBuilder_append((&(kd_sba)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")", .len = 1 }));
                kd_slice_uint8_t kd_saa = kd_StrBuilder_build(kd_sba, kd_a);
                kd_StrBuilder_deinit(kd_sba, kd_a);
                return (kd_saa);
            }
            int64_t kd_bt = kd_bta;
            if (kd_et_is_slice(kd_bt)) {
                kd_slice_uint8_t kd_b = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
                kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
                kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(", .len = 1 }));
                kd_StrBuilder_append((&(kd_sb)), kd_a, kd_b);
                kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)").len", .len = 5 }));
                kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
                kd_StrBuilder_deinit(kd_sb, kd_a);
                return (kd_s);
            }
        }
        kd_slice_uint8_t kd_b2 = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_struct_StrBuilder kd_sb2 = kd_StrBuilder_init(kd_a);
        if (kd_Em_is_ptr_to_struct(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a)) {
            kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(*(", .len = 3 }));
            kd_StrBuilder_append((&(kd_sb2)), kd_a, kd_b2);
            kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")).kd_", .len = 6 }));
        } else {
            kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(", .len = 1 }));
            kd_StrBuilder_append((&(kd_sb2)), kd_a, kd_b2);
            kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)").kd_", .len = 5 }));
        }
        kd_StrBuilder_append((&(kd_sb2)), kd_a, kd_fname);
        kd_slice_uint8_t kd_s2 = kd_StrBuilder_build(kd_sb2, kd_a);
        kd_StrBuilder_deinit(kd_sb2, kd_a);
        return (kd_s2);
    }
    if ((kd_k == kd_ND_INDEX)) {
        kd_slice_uint8_t kd_b3 = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_slice_uint8_t kd_i3 = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        int64_t kd_bt3 = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_struct_StrBuilder kd_sb3 = kd_StrBuilder_init(kd_a);
        if (kd_et_is_arr(kd_bt3)) {
            kd_StrBuilder_append((&(kd_sb3)), kd_a, kd_Em_arr_c_name(kd_self, kd_a, kd_bt3));
            kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_get(", .len = 5 }));
            kd_StrBuilder_append((&(kd_sb3)), kd_a, kd_b3);
            kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)", ", .len = 2 }));
            kd_StrBuilder_append((&(kd_sb3)), kd_a, kd_i3);
            kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")", .len = 1 }));
        } else if (kd_et_is_slice(kd_bt3)) {
            kd_StrBuilder_append((&(kd_sb3)), kd_a, kd_Em_sl_c_name(kd_self, kd_a, kd_bt3));
            kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_get(", .len = 5 }));
            kd_StrBuilder_append((&(kd_sb3)), kd_a, kd_b3);
            kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)", ", .len = 2 }));
            kd_StrBuilder_append((&(kd_sb3)), kd_a, kd_i3);
            kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")", .len = 1 }));
        } else {
            kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(", .len = 1 }));
            kd_StrBuilder_append((&(kd_sb3)), kd_a, kd_b3);
            kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")[", .len = 2 }));
            kd_StrBuilder_append((&(kd_sb3)), kd_a, kd_i3);
            kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"]", .len = 1 }));
        }
        kd_slice_uint8_t kd_s3 = kd_StrBuilder_build(kd_sb3, kd_a);
        kd_StrBuilder_deinit(kd_sb3, kd_a);
        return (kd_s3);
    }
    if ((kd_k == kd_ND_MCALL)) {
        int32_t kd_mrecv = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        int64_t kd_msid = kd_ET_NONE;
        bool kd_is_assoc = false;
        if (((kd_mrecv >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_mrecv)))).kd_kind == kd_ND_IDENT))) {
            int64_t kd_mrb = kd_Em_base_code(kd_self, kd_Em_xname(kd_self, kd_mrecv));
            if (kd_et_is_struct(kd_mrb)) {
                kd_msid = kd_mrb;
                kd_is_assoc = true;
            }
        }
        if ((((!kd_is_assoc) && (kd_mrecv >= 0)) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_mrecv)))).kd_kind == kd_ND_CALL))) {
            int64_t kd_mtc = kd_Em_tc_row_of(kd_self, kd_Em_xname(kd_self, kd_mrecv));
            if ((kd_mtc >= 0)) {
                int64_t kd_mapp = kd_Em_app_expr_lookup(kd_self, kd_a, kd_mtc, kd_mrecv);
                if (kd_et_is_struct(kd_mapp)) {
                    kd_msid = kd_mapp;
                    kd_is_assoc = true;
                }
            }
        }
        if ((!kd_is_assoc)) {
            int64_t kd_mrt = kd_Em_type_of_expr(kd_self, kd_a, kd_mrecv);
            if (kd_et_is_struct(kd_mrt)) {
                kd_msid = kd_mrt;
            }
            if ((kd_et_is_ptr(kd_mrt) && kd_et_is_struct(kd_Em_pt_pointee_of(kd_self, kd_mrt)))) {
                kd_msid = kd_Em_pt_pointee_of(kd_self, kd_mrt);
            }
        }
        int64_t kd_mrow = kd_Em_mt_row_of(kd_self, kd_msid, kd_Em_xname(kd_self, kd_n));
        int64_t kd_moffset = 0;
        if ((!kd_is_assoc)) {
            kd_moffset = 1;
        }
        kd_struct_StrBuilder kd_msb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_msb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_", .len = 3 }));
        if ((kd_msid != kd_ET_NONE)) {
            kd_StrBuilder_append((&(kd_msb)), kd_a, kd_Em_st_name_of(kd_self, kd_msid));
        }
        kd_StrBuilder_append((&(kd_msb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_", .len = 1 }));
        kd_StrBuilder_append((&(kd_msb)), kd_a, kd_Em_xname(kd_self, kd_n));
        kd_StrBuilder_append((&(kd_msb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(", .len = 1 }));
        bool kd_first = true;
        if ((!kd_is_assoc)) {
            bool kd_ptr_recv = false;
            if (((kd_mrow >= 0) && (kd_slice_int64_t_get((*(kd_self)).kd_mt_p_count, ((uintptr_t)(kd_mrow))) > 0))) {
                kd_ptr_recv = kd_et_is_ptr(kd_slice_int64_t_get((*(kd_self)).kd_fp_ty, ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_mt_p_start, ((uintptr_t)(kd_mrow)))))));
            }
            bool kd_recv_is_ptr = kd_Em_is_ptr_to_struct(kd_self, kd_a, kd_mrecv);
            if ((kd_ptr_recv && (!kd_recv_is_ptr))) {
                uintptr_t kd_ru = ((uintptr_t)(kd_mrecv));
                if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ru)).kd_kind == kd_ND_INDEX)) {
                    kd_struct_StrBuilder kd_sbr = kd_StrBuilder_init(kd_a);
                    kd_StrBuilder_append((&(kd_sbr)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(", .len = 1 }));
                    kd_StrBuilder_append((&(kd_sbr)), kd_a, kd_Em_emit_index_addr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ru)).kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ru)).kd_b));
                    kd_StrBuilder_append((&(kd_sbr)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")", .len = 1 }));
                    kd_StrBuilder_append((&(kd_msb)), kd_a, kd_StrBuilder_build(kd_sbr, kd_a));
                    kd_StrBuilder_deinit(kd_sbr, kd_a);
                } else if (kd_es_chain_has_index((*(kd_self)).kd_nodes, kd_mrecv)) {
                    kd_struct_StrBuilder kd_sbr2 = kd_StrBuilder_init(kd_a);
                    kd_StrBuilder_append((&(kd_sbr2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(&(", .len = 3 }));
                    kd_StrBuilder_append((&(kd_sbr2)), kd_a, kd_Em_emit_place(kd_self, kd_a, kd_mrecv));
                    kd_StrBuilder_append((&(kd_sbr2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"))", .len = 2 }));
                    kd_StrBuilder_append((&(kd_msb)), kd_a, kd_StrBuilder_build(kd_sbr2, kd_a));
                    kd_StrBuilder_deinit(kd_sbr2, kd_a);
                } else {
                    kd_struct_StrBuilder kd_sbr3 = kd_StrBuilder_init(kd_a);
                    kd_StrBuilder_append((&(kd_sbr3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(&(", .len = 3 }));
                    kd_StrBuilder_append((&(kd_sbr3)), kd_a, kd_Em_emit_expr(kd_self, kd_a, kd_mrecv));
                    kd_StrBuilder_append((&(kd_sbr3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"))", .len = 2 }));
                    kd_StrBuilder_append((&(kd_msb)), kd_a, kd_StrBuilder_build(kd_sbr3, kd_a));
                    kd_StrBuilder_deinit(kd_sbr3, kd_a);
                }
            } else if (((!kd_ptr_recv) && kd_recv_is_ptr)) {
                kd_struct_StrBuilder kd_sbr4 = kd_StrBuilder_init(kd_a);
                kd_StrBuilder_append((&(kd_sbr4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(*(", .len = 3 }));
                kd_StrBuilder_append((&(kd_sbr4)), kd_a, kd_Em_emit_expr(kd_self, kd_a, kd_mrecv));
                kd_StrBuilder_append((&(kd_sbr4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"))", .len = 2 }));
                kd_StrBuilder_append((&(kd_msb)), kd_a, kd_StrBuilder_build(kd_sbr4, kd_a));
                kd_StrBuilder_deinit(kd_sbr4, kd_a);
            } else {
                kd_StrBuilder_append((&(kd_msb)), kd_a, kd_Em_emit_expr(kd_self, kd_a, kd_mrecv));
            }
            kd_first = false;
        }
        int32_t kd_marg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
        int64_t kd_margi = 0;
        while ((kd_marg >= 0)) {
            if ((!kd_first)) {
                kd_StrBuilder_append((&(kd_msb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)", ", .len = 2 }));
            }
            kd_first = false;
            int64_t kd_mex = kd_ET_NONE;
            if (((kd_mrow >= 0) && ((kd_margi + kd_moffset) < kd_slice_int64_t_get((*(kd_self)).kd_mt_p_count, ((uintptr_t)(kd_mrow)))))) {
                kd_mex = kd_slice_int64_t_get((*(kd_self)).kd_fp_ty, ((uintptr_t)(((kd_slice_int64_t_get((*(kd_self)).kd_mt_p_start, ((uintptr_t)(kd_mrow))) + kd_margi) + kd_moffset))));
            }
            kd_StrBuilder_append((&(kd_msb)), kd_a, kd_Em_emit_coerced(kd_self, kd_a, kd_marg, kd_mex));
            kd_margi = kd_margi + (1);
            kd_marg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_marg)))).kd_next;
        }
        kd_StrBuilder_append((&(kd_msb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")", .len = 1 }));
        kd_slice_uint8_t kd_ms = kd_StrBuilder_build(kd_msb, kd_a);
        kd_StrBuilder_deinit(kd_msb, kd_a);
        return (kd_ms);
    }
    if ((kd_k == kd_ND_SLIT)) {
        int64_t kd_ulc = kd_Em_un_code_of(kd_self, kd_Em_xname(kd_self, kd_n));
        if ((kd_ulc != kd_ET_NONE)) {
            int32_t kd_ufin = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            if ((kd_ufin < 0)) {
                kd_struct_StrBuilder kd_sbu0 = kd_StrBuilder_init(kd_a);
                kd_StrBuilder_append((&(kd_sbu0)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((", .len = 2 }));
                kd_StrBuilder_append((&(kd_sbu0)), kd_a, kd_Em_un_c_name(kd_self, kd_a, kd_ulc));
                kd_StrBuilder_append((&(kd_sbu0)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"){0})", .len = 5 }));
                kd_slice_uint8_t kd_su0 = kd_StrBuilder_build(kd_sbu0, kd_a);
                kd_StrBuilder_deinit(kd_sbu0, kd_a);
                return (kd_su0);
            }
            kd_slice_uint8_t kd_uvn = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"", .len = 0 });
            int64_t kd_uidx = 0;
            kd_slice_uint8_t kd_uval = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"0", .len = 1 });
            if ((kd_ufin >= 0)) {
                uintptr_t kd_ufu = ((uintptr_t)(kd_ufin));
                kd_uvn = (( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ufu)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ufu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ufu)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ufu)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ufu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ufu)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ufu)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ufu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ufu)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ufu)).kd_xoff) });
                int64_t kd_uix = kd_Em_un_var_index(kd_self, kd_ulc, kd_uvn);
                if ((kd_uix >= 0)) {
                    kd_uidx = kd_uix;
                }
                int64_t kd_upt = kd_ET_NONE;
                if ((kd_uix >= 0)) {
                    kd_upt = kd_Em_un_payload(kd_self, kd_ulc, kd_uix);
                }
                kd_uval = kd_Em_emit_coerced(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ufu)).kd_a, kd_upt);
            }
            kd_struct_StrBuilder kd_sbul = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sbul)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((", .len = 2 }));
            kd_StrBuilder_append((&(kd_sbul)), kd_a, kd_Em_un_c_name(kd_self, kd_a, kd_ulc));
            kd_StrBuilder_append((&(kd_sbul)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"){ .tag = ", .len = 10 }));
            kd_StrBuilder_append_i64((&(kd_sbul)), kd_a, kd_uidx);
            kd_StrBuilder_append((&(kd_sbul)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)", .data = { .kd_", .len = 16 }));
            kd_StrBuilder_append((&(kd_sbul)), kd_a, kd_uvn);
            kd_StrBuilder_append((&(kd_sbul)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = ", .len = 3 }));
            kd_StrBuilder_append((&(kd_sbul)), kd_a, kd_uval);
            kd_StrBuilder_append((&(kd_sbul)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" } })", .len = 5 }));
            kd_slice_uint8_t kd_sul = kd_StrBuilder_build(kd_sbul, kd_a);
            kd_StrBuilder_deinit(kd_sbul, kd_a);
            return (kd_sul);
        }
        kd_slice_uint8_t kd_scn = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"", .len = 0 });
        int64_t kd_slc = kd_Em_st_code_of(kd_self, kd_Em_xname(kd_self, kd_n));
        if ((kd_slc == kd_ET_NONE)) {
            int64_t kd_slb = kd_Em_base_code(kd_self, kd_Em_xname(kd_self, kd_n));
            if (kd_et_is_struct(kd_slb)) {
                kd_slc = kd_slb;
            }
        }
        if ((kd_slc != kd_ET_NONE)) {
            kd_scn = kd_Em_st_c_name(kd_self, kd_a, kd_slc);
        } else {
            kd_struct_StrBuilder kd_sbn = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sbn)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_struct_", .len = 10 }));
            kd_StrBuilder_append((&(kd_sbn)), kd_a, kd_Em_xname(kd_self, kd_n));
            kd_scn = kd_StrBuilder_build(kd_sbn, kd_a);
            kd_StrBuilder_deinit(kd_sbn, kd_a);
        }
        int32_t kd_fin = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        if ((kd_fin < 0)) {
            kd_struct_StrBuilder kd_sbe = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sbe)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((", .len = 2 }));
            kd_StrBuilder_append((&(kd_sbe)), kd_a, kd_scn);
            kd_StrBuilder_append((&(kd_sbe)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"){0})", .len = 5 }));
            kd_slice_uint8_t kd_se = kd_StrBuilder_build(kd_sbe, kd_a);
            kd_StrBuilder_deinit(kd_sbe, kd_a);
            return (kd_se);
        }
        kd_struct_StrBuilder kd_sbl = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sbl)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((", .len = 2 }));
        kd_StrBuilder_append((&(kd_sbl)), kd_a, kd_scn);
        kd_StrBuilder_append((&(kd_sbl)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"){ ", .len = 3 }));
        bool kd_lfirst = true;
        while ((kd_fin >= 0)) {
            uintptr_t kd_fu = ((uintptr_t)(kd_fin));
            if ((!kd_lfirst)) {
                kd_StrBuilder_append((&(kd_sbl)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)", ", .len = 2 }));
            }
            kd_lfirst = false;
            kd_StrBuilder_append((&(kd_sbl)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)".kd_", .len = 4 }));
            kd_StrBuilder_append((&(kd_sbl)), kd_a, (( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xoff) }));
            kd_StrBuilder_append((&(kd_sbl)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = ", .len = 3 }));
            int64_t kd_fexp = kd_ET_NONE;
            if ((kd_slc != kd_ET_NONE)) {
                kd_fexp = kd_Em_st_field_ty(kd_self, kd_slc, (( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_xoff) }));
            }
            kd_StrBuilder_append((&(kd_sbl)), kd_a, kd_Em_emit_coerced(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_a, kd_fexp));
            kd_fin = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_next;
        }
        kd_StrBuilder_append((&(kd_sbl)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" })", .len = 3 }));
        kd_slice_uint8_t kd_sl = kd_StrBuilder_build(kd_sbl, kd_a);
        kd_StrBuilder_deinit(kd_sbl, kd_a);
        return (kd_sl);
    }
    if ((kd_k == kd_ND_ALIT)) {
        int64_t kd_alt = kd_Em_resolve_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if (kd_et_is_arr(kd_alt)) {
            kd_slice_uint8_t kd_acn = kd_Em_arr_c_name(kd_self, kd_a, kd_alt);
            int32_t kd_e0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
            if ((kd_e0 < 0)) {
                kd_struct_StrBuilder kd_sbz = kd_StrBuilder_init(kd_a);
                kd_StrBuilder_append((&(kd_sbz)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((", .len = 2 }));
                kd_StrBuilder_append((&(kd_sbz)), kd_a, kd_acn);
                kd_StrBuilder_append((&(kd_sbz)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"){0})", .len = 5 }));
                kd_slice_uint8_t kd_sz = kd_StrBuilder_build(kd_sbz, kd_a);
                kd_StrBuilder_deinit(kd_sbz, kd_a);
                return (kd_sz);
            }
            int64_t kd_aelem = kd_Em_arr_elem_of(kd_self, kd_alt);
            kd_struct_StrBuilder kd_sbal = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sbal)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((", .len = 2 }));
            kd_StrBuilder_append((&(kd_sbal)), kd_a, kd_acn);
            kd_StrBuilder_append((&(kd_sbal)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"){ .data = { ", .len = 13 }));
            int32_t kd_acur = kd_e0;
            bool kd_afirst = true;
            while ((kd_acur >= 0)) {
                if ((!kd_afirst)) {
                    kd_StrBuilder_append((&(kd_sbal)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)", ", .len = 2 }));
                }
                kd_afirst = false;
                kd_StrBuilder_append((&(kd_sbal)), kd_a, kd_Em_emit_coerced(kd_self, kd_a, kd_acur, kd_aelem));
                kd_acur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_acur)))).kd_next;
            }
            kd_StrBuilder_append((&(kd_sbal)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" } })", .len = 5 }));
            kd_slice_uint8_t kd_sal = kd_StrBuilder_build(kd_sbal, kd_a);
            kd_StrBuilder_deinit(kd_sbal, kd_a);
            return (kd_sal);
        }
        kd_struct_StrBuilder kd_sbf = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sbf)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"{ ", .len = 2 }));
        int32_t kd_fcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
        bool kd_ffirst = true;
        while ((kd_fcur >= 0)) {
            if ((!kd_ffirst)) {
                kd_StrBuilder_append((&(kd_sbf)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)", ", .len = 2 }));
            }
            kd_ffirst = false;
            kd_StrBuilder_append((&(kd_sbf)), kd_a, kd_Em_emit_expr(kd_self, kd_a, kd_fcur));
            kd_fcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_fcur)))).kd_next;
        }
        kd_StrBuilder_append((&(kd_sbf)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" }", .len = 2 }));
        kd_slice_uint8_t kd_sf = kd_StrBuilder_build(kd_sbf, kd_a);
        kd_StrBuilder_deinit(kd_sbf, kd_a);
        return (kd_sf);
    }
    if ((kd_k == kd_ND_ADDROF)) {
        int32_t kd_apl = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        if (((kd_apl >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_apl)))).kd_kind == kd_ND_INDEX))) {
            kd_struct_StrBuilder kd_sba = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sba)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(", .len = 1 }));
            kd_StrBuilder_append((&(kd_sba)), kd_a, kd_Em_emit_index_addr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_apl)))).kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_apl)))).kd_b));
            kd_StrBuilder_append((&(kd_sba)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")", .len = 1 }));
            kd_slice_uint8_t kd_sa = kd_StrBuilder_build(kd_sba, kd_a);
            kd_StrBuilder_deinit(kd_sba, kd_a);
            return (kd_sa);
        }
        kd_slice_uint8_t kd_alv = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"", .len = 0 });
        if (((kd_apl >= 0) && kd_es_chain_has_index((*(kd_self)).kd_nodes, kd_apl))) {
            kd_alv = kd_Em_emit_place(kd_self, kd_a, kd_apl);
        } else {
            kd_alv = kd_Em_emit_expr(kd_self, kd_a, kd_apl);
        }
        kd_struct_StrBuilder kd_sba2 = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sba2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(&(", .len = 3 }));
        kd_StrBuilder_append((&(kd_sba2)), kd_a, kd_alv);
        kd_StrBuilder_append((&(kd_sba2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"))", .len = 2 }));
        kd_slice_uint8_t kd_sa2 = kd_StrBuilder_build(kd_sba2, kd_a);
        kd_StrBuilder_deinit(kd_sba2, kd_a);
        return (kd_sa2);
    }
    if ((kd_k == kd_ND_DEREF)) {
        kd_slice_uint8_t kd_din = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_struct_StrBuilder kd_sbd = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sbd)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(*(", .len = 3 }));
        kd_StrBuilder_append((&(kd_sbd)), kd_a, kd_din);
        kd_StrBuilder_append((&(kd_sbd)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"))", .len = 2 }));
        kd_slice_uint8_t kd_sd = kd_StrBuilder_build(kd_sbd, kd_a);
        kd_StrBuilder_deinit(kd_sbd, kd_a);
        return (kd_sd);
    }
    if ((kd_k == kd_ND_SLICEX)) {
        int32_t kd_bn4 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        kd_slice_uint8_t kd_bs4 = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"", .len = 0 });
        if ((kd_et_is_arr(kd_Em_type_of_expr(kd_self, kd_a, kd_bn4)) && kd_es_chain_has_index((*(kd_self)).kd_nodes, kd_bn4))) {
            kd_bs4 = kd_Em_emit_place(kd_self, kd_a, kd_bn4);
        } else {
            kd_bs4 = kd_Em_emit_expr(kd_self, kd_a, kd_bn4);
        }
        kd_slice_uint8_t kd_lo4 = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        kd_slice_uint8_t kd_hi4 = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
        int64_t kd_bt4 = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_slice_uint8_t kd_sn4 = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_slice_void", .len = 13 });
        if (kd_et_is_arr(kd_bt4)) {
            kd_sn4 = kd_Em_sl_c_name(kd_self, kd_a, kd_et_slice_of(kd_Em_arr_elem_of(kd_self, kd_bt4)));
        } else if (kd_et_is_slice(kd_bt4)) {
            kd_sn4 = kd_Em_sl_c_name(kd_self, kd_a, kd_bt4);
        }
        kd_struct_StrBuilder kd_sb4 = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(( (", .len = 4 }));
        kd_StrBuilder_append((&(kd_sb4)), kd_a, kd_lo4);
        kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)") < 0 || (", .len = 10 }));
        kd_StrBuilder_append((&(kd_sb4)), kd_a, kd_hi4);
        kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)") < (", .len = 5 }));
        kd_StrBuilder_append((&(kd_sb4)), kd_a, kd_lo4);
        kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)") || (", .len = 6 }));
        kd_StrBuilder_append((&(kd_sb4)), kd_a, kd_hi4);
        kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)") > (", .len = 5 }));
        if (kd_et_is_arr(kd_bt4)) {
            kd_StrBuilder_append_i64((&(kd_sb4)), kd_a, kd_Em_arr_len_of(kd_self, kd_bt4));
        } else if (kd_et_is_slice(kd_bt4)) {
            kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(", .len = 1 }));
            kd_StrBuilder_append((&(kd_sb4)), kd_a, kd_bs4);
            kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)").len", .len = 5 }));
        } else {
            kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"0", .len = 1 }));
        }
        kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)") ) ? (fputs(\"panic: slice bounds out of range\\n\", stderr), exit(101), (", .len = 72 }));
        kd_StrBuilder_append((&(kd_sb4)), kd_a, kd_sn4);
        kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"){0}) : (", .len = 9 }));
        kd_StrBuilder_append((&(kd_sb4)), kd_a, kd_sn4);
        kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"){ .ptr = (", .len = 11 }));
        kd_StrBuilder_append((&(kd_sb4)), kd_a, kd_bs4);
        if (kd_et_is_arr(kd_bt4)) {
            kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)").data + (", .len = 10 }));
        } else if (kd_et_is_slice(kd_bt4)) {
            kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)").ptr + (", .len = 9 }));
        } else {
            kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)") + (", .len = 5 }));
        }
        kd_StrBuilder_append((&(kd_sb4)), kd_a, kd_lo4);
        kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"), .len = (", .len = 11 }));
        kd_StrBuilder_append((&(kd_sb4)), kd_a, kd_hi4);
        kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)") - (", .len = 5 }));
        kd_StrBuilder_append((&(kd_sb4)), kd_a, kd_lo4);
        kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)") })", .len = 4 }));
        kd_slice_uint8_t kd_s4 = kd_StrBuilder_build(kd_sb4, kd_a);
        kd_StrBuilder_deinit(kd_sb4, kd_a);
        return (kd_s4);
    }
    if ((kd_k == kd_ND_CALL)) {
        kd_slice_uint8_t kd_callee = kd_Em_xname(kd_self, kd_n);
        if (kd_str_eq(kd_callee, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"print", .len = 5 }))) {
            int32_t kd_arg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            if (((kd_arg >= 0) && (kd_Em_type_of_expr(kd_self, kd_a, kd_arg) == kd_ET_SLICE_U8))) {
                kd_slice_uint8_t kd_sstr = kd_Em_emit_expr(kd_self, kd_a, kd_arg);
                int64_t kd_nn = (*(kd_self)).kd_str_count;
                {
                    int64_t *__kd_pl0 = (&((*(kd_self)).kd_str_count));
                    *__kd_pl0 = *__kd_pl0 + (1);
                }
                kd_struct_StrBuilder kd_sbs = kd_StrBuilder_init(kd_a);
                kd_StrBuilder_append((&(kd_sbs)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"{ kd_slice_uint8_t __kd_str", .len = 27 }));
                kd_StrBuilder_append_i64((&(kd_sbs)), kd_a, kd_nn);
                kd_StrBuilder_append((&(kd_sbs)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = (", .len = 4 }));
                kd_StrBuilder_append((&(kd_sbs)), kd_a, kd_sstr);
                kd_StrBuilder_append((&(kd_sbs)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"); fwrite(__kd_str", .len = 18 }));
                kd_StrBuilder_append_i64((&(kd_sbs)), kd_a, kd_nn);
                kd_StrBuilder_append((&(kd_sbs)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)".ptr, 1, __kd_str", .len = 17 }));
                kd_StrBuilder_append_i64((&(kd_sbs)), kd_a, kd_nn);
                kd_StrBuilder_append((&(kd_sbs)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)".len, stdout); fputc('\\n', stdout); }", .len = 37 }));
                kd_slice_uint8_t kd_ss = kd_StrBuilder_build(kd_sbs, kd_a);
                kd_StrBuilder_deinit(kd_sbs, kd_a);
                return (kd_ss);
            }
            if (((kd_arg >= 0) && (kd_Em_type_of_expr(kd_self, kd_a, kd_arg) == kd_ET_F64))) {
                kd_slice_uint8_t kd_fstr2 = kd_Em_emit_expr(kd_self, kd_a, kd_arg);
                kd_struct_StrBuilder kd_sbf2 = kd_StrBuilder_init(kd_a);
                kd_StrBuilder_append((&(kd_sbf2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_print_f64(", .len = 13 }));
                kd_StrBuilder_append((&(kd_sbf2)), kd_a, kd_fstr2);
                kd_StrBuilder_append((&(kd_sbf2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")", .len = 1 }));
                kd_slice_uint8_t kd_sf2 = kd_StrBuilder_build(kd_sbf2, kd_a);
                kd_StrBuilder_deinit(kd_sbf2, kd_a);
                return (kd_sf2);
            }
            kd_slice_uint8_t kd_astr = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"0", .len = 1 });
            if ((kd_arg >= 0)) {
                kd_astr = kd_Em_emit_expr(kd_self, kd_a, kd_arg);
            }
            kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_print((long long)(", .len = 21 }));
            kd_StrBuilder_append((&(kd_sb)), kd_a, kd_astr);
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"))", .len = 2 }));
            kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
            kd_StrBuilder_deinit(kd_sb, kd_a);
            return (kd_s);
        }
        if (kd_str_eq(kd_callee, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"expect", .len = 6 }))) {
            return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"((void)0)", .len = 9 }));
        }
        if (kd_str_eq(kd_callee, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"c_allocator", .len = 11 }))) {
            return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"((kd_allocator){0})", .len = 19 }));
        }
        if (kd_str_eq(kd_callee, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"alloc", .len = 5 }))) {
            int32_t kd_a0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            int32_t kd_a1 = (0 - 1);
            int32_t kd_a2 = (0 - 1);
            if ((kd_a0 >= 0)) {
                kd_a1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_a0)))).kd_next;
            }
            if ((kd_a1 >= 0)) {
                kd_a2 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_a1)))).kd_next;
            }
            kd_slice_uint8_t kd_tag = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"void", .len = 4 });
            if (((kd_a1 >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_a1)))).kd_kind == kd_ND_IDENT))) {
                int64_t kd_et = kd_Em_base_code(kd_self, kd_Em_xname(kd_self, kd_a1));
                if ((kd_et != kd_ET_NONE)) {
                    kd_tag = kd_Em_mangle_of(kd_self, kd_a, kd_et);
                }
            }
            kd_slice_uint8_t kd_nstr = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"0", .len = 1 });
            if ((kd_a2 >= 0)) {
                kd_nstr = kd_Em_emit_expr(kd_self, kd_a, kd_a2);
            }
            kd_struct_StrBuilder kd_sba = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sba)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_slice_", .len = 9 }));
            kd_StrBuilder_append((&(kd_sba)), kd_a, kd_tag);
            kd_StrBuilder_append((&(kd_sba)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_alloc((uintptr_t)(", .len = 19 }));
            kd_StrBuilder_append((&(kd_sba)), kd_a, kd_nstr);
            kd_StrBuilder_append((&(kd_sba)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"))", .len = 2 }));
            kd_slice_uint8_t kd_sa = kd_StrBuilder_build(kd_sba, kd_a);
            kd_StrBuilder_deinit(kd_sba, kd_a);
            return (kd_sa);
        }
        if (kd_str_eq(kd_callee, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"free", .len = 4 }))) {
            int32_t kd_f0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            int32_t kd_f1 = (0 - 1);
            if ((kd_f0 >= 0)) {
                kd_f1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_f0)))).kd_next;
            }
            kd_slice_uint8_t kd_fstr = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"0", .len = 1 });
            if ((kd_f1 >= 0)) {
                kd_fstr = kd_Em_emit_expr(kd_self, kd_a, kd_f1);
            }
            kd_struct_StrBuilder kd_sbf = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sbf)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"free((", .len = 6 }));
            kd_StrBuilder_append((&(kd_sbf)), kd_a, kd_fstr);
            kd_StrBuilder_append((&(kd_sbf)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)").ptr)", .len = 6 }));
            kd_slice_uint8_t kd_sf = kd_StrBuilder_build(kd_sbf, kd_a);
            kd_StrBuilder_deinit(kd_sbf, kd_a);
            return (kd_sf);
        }
        int64_t kd_egrow = kd_Em_gf_row_of(kd_self, kd_callee);
        if ((kd_egrow >= 0)) {
            int32_t kd_egn = kd_slice_int32_t_get((*(kd_self)).kd_gf_node, ((uintptr_t)(kd_egrow)));
            uintptr_t kd_es0 = (*(kd_self)).kd_sb_start;
            uintptr_t kd_es1 = (*(kd_self)).kd_sb_end;
            uintptr_t kd_ecand = (*(kd_self)).kd_sb_len;
            kd_struct_GcSub kd_egs = kd_Em_build_gcall_subst(kd_self, kd_a, kd_egrow, kd_n);
            uintptr_t kd_ecend = (*(kd_self)).kd_sb_len;
            kd_slice_uint8_t kd_esuf = kd_Em_inst_suffix(kd_self, kd_a, kd_egrow, kd_ecand, kd_ecend);
            ((*(kd_self)).kd_sb_start) = (kd_ecand);
            ((*(kd_self)).kd_sb_end) = (kd_ecend);
            uintptr_t kd_nrt = 0;
            int32_t kd_ep = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_egn)))).kd_a;
            while ((kd_ep >= 0)) {
                if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_ep)))).kd_flags & kd_F_COMPTIME) == 0)) {
                    kd_nrt = kd_nrt + (1);
                }
                kd_ep = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_ep)))).kd_next;
            }
            uintptr_t kd_ecap = kd_nrt;
            if ((kd_ecap == 0)) {
                kd_ecap = 1;
            }
            kd_slice_int64_t kd_exp = kd_slice_int64_t_alloc((uintptr_t)(kd_ecap));
            uintptr_t kd_ei = 0;
            kd_ep = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_egn)))).kd_a;
            while ((kd_ep >= 0)) {
                uintptr_t kd_epu = ((uintptr_t)(kd_ep));
                if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_epu)).kd_flags & kd_F_COMPTIME) == 0)) {
                    { int64_t __kd_idx1 = (kd_ei); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_exp).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_exp).ptr[__kd_idx1] = (kd_Em_resolve_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_epu)).kd_a)); }
                    kd_ei = kd_ei + (1);
                }
                kd_ep = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_epu)).kd_next;
            }
            ((*(kd_self)).kd_sb_start) = (kd_es0);
            ((*(kd_self)).kd_sb_end) = (kd_es1);
            kd_struct_StrBuilder kd_esb = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_esb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_", .len = 3 }));
            kd_StrBuilder_append((&(kd_esb)), kd_a, kd_esuf);
            kd_StrBuilder_append((&(kd_esb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(", .len = 1 }));
            int32_t kd_era = (kd_egs).kd_rt0;
            uintptr_t kd_eai = 0;
            bool kd_efirst = true;
            while ((kd_era >= 0)) {
                if ((!kd_efirst)) {
                    kd_StrBuilder_append((&(kd_esb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)", ", .len = 2 }));
                }
                kd_efirst = false;
                int64_t kd_eexp = kd_ET_NONE;
                if ((kd_eai < kd_nrt)) {
                    kd_eexp = kd_slice_int64_t_get(kd_exp, kd_eai);
                }
                kd_StrBuilder_append((&(kd_esb)), kd_a, kd_Em_emit_coerced(kd_self, kd_a, kd_era, kd_eexp));
                kd_eai = kd_eai + (1);
                kd_era = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_era)))).kd_next;
            }
            kd_StrBuilder_append((&(kd_esb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")", .len = 1 }));
            kd_slice_uint8_t kd_ecall = kd_StrBuilder_build(kd_esb, kd_a);
            kd_StrBuilder_deinit(kd_esb, kd_a);
            free((kd_exp).ptr);
            ((*(kd_self)).kd_sb_len) = (kd_ecand);
            return (kd_ecall);
        }
        int64_t kd_frow = kd_Em_fn_row_of(kd_self, kd_callee);
        kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_", .len = 3 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_callee);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(", .len = 1 }));
        int32_t kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        bool kd_first = true;
        int64_t kd_argi = 0;
        while ((kd_cur >= 0)) {
            if ((!kd_first)) {
                kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)", ", .len = 2 }));
            }
            kd_first = false;
            int64_t kd_expct = kd_ET_NONE;
            if (((kd_frow >= 0) && (kd_argi < (kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, ((uintptr_t)(kd_frow)))).kd_pcount))) {
                kd_expct = kd_slice_int64_t_get((*(kd_self)).kd_fp_ty, ((uintptr_t)(((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, ((uintptr_t)(kd_frow)))).kd_pstart + kd_argi))));
            }
            kd_slice_uint8_t kd_e = kd_Em_emit_coerced(kd_self, kd_a, kd_cur, kd_expct);
            kd_StrBuilder_append((&(kd_sb)), kd_a, kd_e);
            kd_argi = kd_argi + (1);
            kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_cur)))).kd_next;
        }
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")", .len = 1 }));
        kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
        kd_StrBuilder_deinit(kd_sb, kd_a);
        return (kd_s);
    }
    if ((kd_k == kd_ND_COMPTIME)) {
        kd_struct_EvRes kd_v = kd_Em_eval(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if ((kd_v).kd_ok) {
            return (kd_Em_const_literal(kd_self, kd_a, kd_v));
        }
        return (kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a));
    }
    if ((kd_k == kd_ND_BUILTIN)) {
        kd_slice_uint8_t kd_bname0 = kd_Em_xname(kd_self, kd_n);
        if (kd_str_eq(kd_bname0, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"intFromEnum", .len = 11 }))) {
            int32_t kd_ia = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            kd_slice_uint8_t kd_iv = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"0", .len = 1 });
            if ((kd_ia >= 0)) {
                kd_iv = kd_Em_emit_expr(kd_self, kd_a, kd_ia);
            }
            kd_struct_StrBuilder kd_sbi = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sbi)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((int64_t)(", .len = 11 }));
            kd_StrBuilder_append((&(kd_sbi)), kd_a, kd_iv);
            kd_StrBuilder_append((&(kd_sbi)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"))", .len = 2 }));
            kd_slice_uint8_t kd_si2 = kd_StrBuilder_build(kd_sbi, kd_a);
            kd_StrBuilder_deinit(kd_sbi, kd_a);
            return (kd_si2);
        }
        if (kd_str_eq(kd_bname0, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"enumFromInt", .len = 11 }))) {
            int32_t kd_ea = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            kd_slice_uint8_t kd_ecty = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"void", .len = 4 });
            kd_slice_uint8_t kd_ev = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"0", .len = 1 });
            if ((kd_ea >= 0)) {
                if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_ea)))).kd_kind == kd_ND_IDENT)) {
                    int64_t kd_ec2 = kd_Em_base_code(kd_self, kd_Em_xname(kd_self, kd_ea));
                    if ((kd_ec2 != kd_ET_NONE)) {
                        kd_ecty = kd_Em_cty_of(kd_self, kd_a, kd_ec2);
                    }
                }
                int32_t kd_eb = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_ea)))).kd_next;
                if ((kd_eb >= 0)) {
                    kd_ev = kd_Em_emit_expr(kd_self, kd_a, kd_eb);
                }
            }
            kd_struct_StrBuilder kd_sbe2 = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sbe2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((", .len = 2 }));
            kd_StrBuilder_append((&(kd_sbe2)), kd_a, kd_ecty);
            kd_StrBuilder_append((&(kd_sbe2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")(", .len = 2 }));
            kd_StrBuilder_append((&(kd_sbe2)), kd_a, kd_ev);
            kd_StrBuilder_append((&(kd_sbe2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"))", .len = 2 }));
            kd_slice_uint8_t kd_se2 = kd_StrBuilder_build(kd_sbe2, kd_a);
            kd_StrBuilder_deinit(kd_sbe2, kd_a);
            return (kd_se2);
        }
        if (kd_str_eq(kd_bname0, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"as", .len = 2 }))) {
            int32_t kd_b0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            int32_t kd_b1 = (0 - 1);
            if ((kd_b0 >= 0)) {
                kd_b1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_b0)))).kd_next;
            }
            int64_t kd_ty = kd_ET_VOID;
            if (((kd_b0 >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_b0)))).kd_kind == kd_ND_IDENT))) {
                int64_t kd_t3 = kd_Em_base_code(kd_self, kd_Em_xname(kd_self, kd_b0));
                if ((kd_t3 != kd_ET_NONE)) {
                    kd_ty = kd_t3;
                }
            }
            kd_slice_uint8_t kd_val = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"0", .len = 1 });
            if ((kd_b1 >= 0)) {
                kd_val = kd_Em_emit_expr(kd_self, kd_a, kd_b1);
            }
            kd_struct_StrBuilder kd_sbb = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sbb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((", .len = 2 }));
            kd_StrBuilder_append((&(kd_sbb)), kd_a, kd_Em_cty_of(kd_self, kd_a, kd_ty));
            kd_StrBuilder_append((&(kd_sbb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")(", .len = 2 }));
            kd_StrBuilder_append((&(kd_sbb)), kd_a, kd_val);
            kd_StrBuilder_append((&(kd_sbb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"))", .len = 2 }));
            kd_slice_uint8_t kd_sv = kd_StrBuilder_build(kd_sbb, kd_a);
            kd_StrBuilder_deinit(kd_sbb, kd_a);
            return (kd_sv);
        }
        if (kd_str_eq(kd_bname0, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"sizeOf", .len = 6 }))) {
            int32_t kd_z0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            int64_t kd_zt = kd_ET_VOID;
            if (((kd_z0 >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_z0)))).kd_kind == kd_ND_IDENT))) {
                int64_t kd_z1 = kd_Em_base_code(kd_self, kd_Em_xname(kd_self, kd_z0));
                if ((kd_z1 != kd_ET_NONE)) {
                    kd_zt = kd_z1;
                }
            }
            kd_struct_StrBuilder kd_sbz = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sbz)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"sizeof(", .len = 7 }));
            kd_StrBuilder_append((&(kd_sbz)), kd_a, kd_Em_cty_of(kd_self, kd_a, kd_zt));
            kd_StrBuilder_append((&(kd_sbz)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")", .len = 1 }));
            kd_slice_uint8_t kd_sz = kd_StrBuilder_build(kd_sbz, kd_a);
            kd_StrBuilder_deinit(kd_sbz, kd_a);
            return (kd_sz);
        }
        if (kd_str_eq(kd_bname0, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"typeName", .len = 8 }))) {
            int32_t kd_y0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            kd_slice_uint8_t kd_disp = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"", .len = 0 });
            if (((kd_y0 >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_y0)))).kd_kind == kd_ND_IDENT))) {
                kd_slice_uint8_t kd_yn = kd_Em_xname(kd_self, kd_y0);
                bool kd_bound = (kd_Em_sb_find(kd_self, kd_yn, true) >= 0);
                if ((((!kd_bound) && ((*(kd_self)).kd_self_code != kd_ET_NONE)) && kd_str_eq(kd_yn, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"Self", .len = 4 })))) {
                    kd_bound = true;
                }
                if (kd_bound) {
                    kd_disp = kd_Em_et_source_name(kd_self, kd_Em_base_code(kd_self, kd_yn));
                } else {
                    kd_disp = kd_yn;
                }
            }
            kd_slice_uint8_t kd_lit = kd_es_c_string_literal(kd_a, kd_disp);
            kd_struct_StrBuilder kd_sby = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sby)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((kd_slice_uint8_t){ .ptr = (uint8_t *)", .len = 39 }));
            kd_StrBuilder_append((&(kd_sby)), kd_a, kd_lit);
            kd_StrBuilder_append((&(kd_sby)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)", .len = ", .len = 9 }));
            kd_StrBuilder_append_i64((&(kd_sby)), kd_a, ((int64_t)((kd_disp).len)));
            kd_StrBuilder_append((&(kd_sby)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" })", .len = 3 }));
            kd_slice_uint8_t kd_sy = kd_StrBuilder_build(kd_sby, kd_a);
            kd_StrBuilder_deinit(kd_sby, kd_a);
            return (kd_sy);
        }
        if (kd_str_eq(kd_bname0, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"panic", .len = 5 }))) {
            kd_slice_uint8_t kd_pmsg = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((kd_slice_uint8_t){0})", .len = 23 });
            if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a >= 0)) {
                kd_pmsg = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
            }
            kd_struct_StrBuilder kd_sbp = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sbp)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(kd_panic(", .len = 10 }));
            kd_StrBuilder_append((&(kd_sbp)), kd_a, kd_pmsg);
            kd_StrBuilder_append((&(kd_sbp)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"), 0)", .len = 5 }));
            kd_slice_uint8_t kd_sp = kd_StrBuilder_build(kd_sbp, kd_a);
            kd_StrBuilder_deinit(kd_sbp, kd_a);
            return (kd_sp);
        }
        if (kd_str_eq(kd_bname0, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"readFile", .len = 8 }))) {
            int32_t kd_r0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            int32_t kd_r1 = (0 - 1);
            if ((kd_r0 >= 0)) {
                kd_r1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_r0)))).kd_next;
            }
            kd_slice_uint8_t kd_ra = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((kd_allocator){0})", .len = 19 });
            kd_slice_uint8_t kd_rp = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((kd_slice_uint8_t){0})", .len = 23 });
            if ((kd_r0 >= 0)) {
                kd_ra = kd_Em_emit_expr(kd_self, kd_a, kd_r0);
            }
            if ((kd_r1 >= 0)) {
                kd_rp = kd_Em_emit_expr(kd_self, kd_a, kd_r1);
            }
            kd_struct_StrBuilder kd_sbr = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sbr)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_read_file((", .len = 14 }));
            kd_StrBuilder_append((&(kd_sbr)), kd_a, kd_ra);
            kd_StrBuilder_append((&(kd_sbr)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"), (", .len = 4 }));
            kd_StrBuilder_append((&(kd_sbr)), kd_a, kd_rp);
            kd_StrBuilder_append((&(kd_sbr)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"))", .len = 2 }));
            kd_slice_uint8_t kd_sr = kd_StrBuilder_build(kd_sbr, kd_a);
            kd_StrBuilder_deinit(kd_sbr, kd_a);
            return (kd_sr);
        }
        if (kd_str_eq(kd_bname0, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"readLine", .len = 8 }))) {
            int32_t kd_l0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            kd_slice_uint8_t kd_la = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((kd_allocator){0})", .len = 19 });
            if ((kd_l0 >= 0)) {
                kd_la = kd_Em_emit_expr(kd_self, kd_a, kd_l0);
            }
            kd_struct_StrBuilder kd_sbl = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sbl)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_read_line((", .len = 14 }));
            kd_StrBuilder_append((&(kd_sbl)), kd_a, kd_la);
            kd_StrBuilder_append((&(kd_sbl)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"))", .len = 2 }));
            kd_slice_uint8_t kd_sl = kd_StrBuilder_build(kd_sbl, kd_a);
            kd_StrBuilder_deinit(kd_sbl, kd_a);
            return (kd_sl);
        }
        if ((kd_str_eq(kd_bname0, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"writeFile", .len = 9 })) || kd_str_eq(kd_bname0, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"appendFile", .len = 10 })))) {
            int32_t kd_w0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            int32_t kd_w1 = (0 - 1);
            if ((kd_w0 >= 0)) {
                kd_w1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_w0)))).kd_next;
            }
            kd_slice_uint8_t kd_wp = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((kd_slice_uint8_t){0})", .len = 23 });
            kd_slice_uint8_t kd_wd = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((kd_slice_uint8_t){0})", .len = 23 });
            if ((kd_w0 >= 0)) {
                kd_wp = kd_Em_emit_expr(kd_self, kd_a, kd_w0);
            }
            if ((kd_w1 >= 0)) {
                kd_wd = kd_Em_emit_expr(kd_self, kd_a, kd_w1);
            }
            kd_slice_uint8_t kd_apf = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"0", .len = 1 });
            if (kd_str_eq(kd_bname0, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"appendFile", .len = 10 }))) {
                kd_apf = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"1", .len = 1 });
            }
            kd_struct_StrBuilder kd_sbw = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sbw)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(kd_write_file((", .len = 16 }));
            kd_StrBuilder_append((&(kd_sbw)), kd_a, kd_wp);
            kd_StrBuilder_append((&(kd_sbw)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"), (", .len = 4 }));
            kd_StrBuilder_append((&(kd_sbw)), kd_a, kd_wd);
            kd_StrBuilder_append((&(kd_sbw)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"), ", .len = 3 }));
            kd_StrBuilder_append((&(kd_sbw)), kd_a, kd_apf);
            kd_StrBuilder_append((&(kd_sbw)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)") != 0)", .len = 7 }));
            kd_slice_uint8_t kd_sw = kd_StrBuilder_build(kd_sbw, kd_a);
            kd_StrBuilder_deinit(kd_sbw, kd_a);
            return (kd_sw);
        }
        if (kd_str_eq(kd_bname0, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"argc", .len = 4 }))) {
            return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"((int64_t)kd_argc_v)", .len = 20 }));
        }
        if (kd_str_eq(kd_bname0, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"arg", .len = 3 }))) {
            int32_t kd_g0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            int32_t kd_g1 = (0 - 1);
            if ((kd_g0 >= 0)) {
                kd_g1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_g0)))).kd_next;
            }
            kd_slice_uint8_t kd_ga = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((kd_allocator){0})", .len = 19 });
            kd_slice_uint8_t kd_gi = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"0", .len = 1 });
            if ((kd_g0 >= 0)) {
                kd_ga = kd_Em_emit_expr(kd_self, kd_a, kd_g0);
            }
            if ((kd_g1 >= 0)) {
                kd_gi = kd_Em_emit_expr(kd_self, kd_a, kd_g1);
            }
            kd_struct_StrBuilder kd_sbg = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sbg)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_arg((", .len = 8 }));
            kd_StrBuilder_append((&(kd_sbg)), kd_a, kd_ga);
            kd_StrBuilder_append((&(kd_sbg)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"), (", .len = 4 }));
            kd_StrBuilder_append((&(kd_sbg)), kd_a, kd_gi);
            kd_StrBuilder_append((&(kd_sbg)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"))", .len = 2 }));
            kd_slice_uint8_t kd_sg = kd_StrBuilder_build(kd_sbg, kd_a);
            kd_StrBuilder_deinit(kd_sbg, kd_a);
            return (kd_sg);
        }
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"0", .len = 1 }));
    }
    if ((kd_k == kd_ND_UNREACHABLE)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"(kd_unreachable(), 0)", .len = 21 }));
    }
    return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"0", .len = 1 }));
}

bool kd_Em_any_defer_active(kd_struct_Em* kd_self, bool kd_inc_err) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_df_len)) {
        if ((kd_inc_err || (!kd_slice_bool_get((*(kd_self)).kd_derr, kd_i)))) {
            return (true);
        }
        kd_i = kd_i + (1);
    }
    return (false);
}

int64_t kd_Em_defer_end(kd_struct_Em* kd_self, uintptr_t kd_idx) {
    if (((kd_idx + 1) < (*(kd_self)).kd_sc_len)) {
        return ((kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, (kd_idx + 1))).kd_dstart);
    }
    return (((int64_t)((*(kd_self)).kd_df_len)));
}

void kd_Em_flush_scope(kd_struct_Em* kd_self, kd_allocator kd_a, uintptr_t kd_idx, bool kd_inc_err) {
    int64_t kd_lo = (kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_idx)).kd_dstart;
    int64_t kd_hi = kd_Em_defer_end(kd_self, kd_idx);
    int64_t kd_i = (kd_hi - 1);
    while ((kd_i >= kd_lo)) {
        if (((!kd_inc_err) && kd_slice_bool_get((*(kd_self)).kd_derr, ((uintptr_t)(kd_i))))) {
            kd_i = kd_i - (1);
            continue;
        }
        int32_t kd_st = kd_slice_int32_t_get((*(kd_self)).kd_defers, ((uintptr_t)(kd_i)));
        bool kd_d = kd_Em_emit_stmt(kd_self, kd_a, kd_st);
        if (kd_d) {
        }
        kd_i = kd_i - (1);
    }
}

int64_t kd_Em_flush_to_labeled_loop(kd_struct_Em* kd_self, kd_allocator kd_a, kd_slice_uint8_t kd_name) {
    int64_t kd_loop_idx = (0 - 1);
    int64_t kd_i = (((int64_t)((*(kd_self)).kd_sc_len)) - 1);
    while ((kd_i >= 0)) {
        uintptr_t kd_sc = ((uintptr_t)(kd_i));
        if (((kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_sc)).kd_is_loop && ((kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_sc)).kd_llen > 0))) {
            if (kd_str_eq((( ((kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_sc)).kd_loff) < 0 || (((kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_sc)).kd_loff + (kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_sc)).kd_llen)) < ((kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_sc)).kd_loff) || (((kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_sc)).kd_loff + (kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_sc)).kd_llen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_sc)).kd_loff), .len = (((kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_sc)).kd_loff + (kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_sc)).kd_llen)) - ((kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_sc)).kd_loff) }), kd_name)) {
                kd_loop_idx = kd_i;
                break;
            }
        }
        kd_i = kd_i - (1);
    }
    if ((kd_loop_idx < 0)) {
        return (kd_loop_idx);
    }
    kd_i = (((int64_t)((*(kd_self)).kd_sc_len)) - 1);
    while ((kd_i >= kd_loop_idx)) {
        kd_Em_flush_scope(kd_self, kd_a, ((uintptr_t)(kd_i)), false);
        kd_i = kd_i - (1);
    }
    return (kd_loop_idx);
}

void kd_Em_flush_current(kd_struct_Em* kd_self, kd_allocator kd_a) {
    if (((*(kd_self)).kd_sc_len > 0)) {
        kd_Em_flush_scope(kd_self, kd_a, ((*(kd_self)).kd_sc_len - 1), false);
    }
}

void kd_Em_flush_all(kd_struct_Em* kd_self, kd_allocator kd_a, bool kd_inc_err) {
    int64_t kd_i = (((int64_t)((*(kd_self)).kd_sc_len)) - 1);
    while ((kd_i >= 0)) {
        kd_Em_flush_scope(kd_self, kd_a, ((uintptr_t)(kd_i)), kd_inc_err);
        kd_i = kd_i - (1);
    }
}

int64_t kd_Em_flush_to_loop(kd_struct_Em* kd_self, kd_allocator kd_a) {
    int64_t kd_loop_idx = (0 - 1);
    int64_t kd_i = (((int64_t)((*(kd_self)).kd_sc_len)) - 1);
    while ((kd_i >= 0)) {
        if ((kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, ((uintptr_t)(kd_i)))).kd_is_loop) {
            kd_loop_idx = kd_i;
            break;
        }
        kd_i = kd_i - (1);
    }
    if ((kd_loop_idx < 0)) {
        return (kd_loop_idx);
    }
    kd_i = (((int64_t)((*(kd_self)).kd_sc_len)) - 1);
    while ((kd_i >= kd_loop_idx)) {
        kd_Em_flush_scope(kd_self, kd_a, ((uintptr_t)(kd_i)), false);
        kd_i = kd_i - (1);
    }
    return (kd_loop_idx);
}

void kd_Em_emit_cont(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    if ((kd_k == kd_ND_ASSIGN)) {
        kd_Em_emit_assign(kd_self, kd_a, kd_n);
        return;
    }
    kd_slice_uint8_t kd_es = kd_Em_emit_expr(kd_self, kd_a, kd_n);
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_es);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
    kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s);
}

void kd_Em_emit_loop_cont(kd_struct_Em* kd_self, kd_allocator kd_a, uintptr_t kd_idx) {
    int32_t kd_c = (kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_idx)).kd_cont;
    if ((kd_c >= 0)) {
        kd_Em_emit_cont(kd_self, kd_a, kd_c);
    }
    int64_t kd_rf = (kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_idx)).kd_raw_fi;
    if ((kd_rf >= 0)) {
        kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"__kd_fi", .len = 7 }));
        kd_StrBuilder_append_i64((&(kd_sb)), kd_a, kd_rf);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" += 1;", .len = 6 }));
        kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
        kd_StrBuilder_deinit(kd_sb, kd_a);
        kd_Em_line(kd_self, kd_a, kd_s);
    }
}

void kd_Em_emit_assign(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    kd_slice_uint8_t kd_name = kd_Em_xname(kd_self, kd_n);
    kd_slice_uint8_t kd_es = kd_Em_emit_coerced(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, kd_Em_vt_lookup(kd_self, kd_name));
    int64_t kd_op = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val;
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_", .len = 3 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_name);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = ", .len = 3 }));
    if ((kd_op >= 0)) {
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_", .len = 3 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_name);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" ", .len = 1 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_es_c_op(kd_op));
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" (", .len = 2 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_es);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)");", .len = 2 }));
    } else {
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_es);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
    }
    kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s);
}

kd_slice_uint8_t kd_Em_emit_index_addr(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_basen, int32_t kd_idxn) {
    kd_slice_uint8_t kd_i = kd_Em_emit_expr(kd_self, kd_a, kd_idxn);
    int64_t kd_bt = kd_Em_type_of_expr(kd_self, kd_a, kd_basen);
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    if (kd_et_is_arr(kd_bt)) {
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_arr_c_name(kd_self, kd_a, kd_bt));
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_at(&(", .len = 6 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_emit_place(kd_self, kd_a, kd_basen));
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"), ", .len = 3 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_i);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")", .len = 1 }));
    } else if (kd_et_is_slice(kd_bt)) {
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_sl_c_name(kd_self, kd_a, kd_bt));
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_at(", .len = 4 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_emit_expr(kd_self, kd_a, kd_basen));
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)", ", .len = 2 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_i);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")", .len = 1 }));
    } else {
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(&((", .len = 4 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_emit_expr(kd_self, kd_a, kd_basen));
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")[", .len = 2 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_i);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"]))", .len = 3 }));
    }
    kd_slice_uint8_t kd_out = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    return (kd_out);
}

kd_slice_uint8_t kd_Em_emit_place(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n) {
    if ((!kd_es_chain_has_index((*(kd_self)).kd_nodes, kd_n))) {
        return (kd_Em_emit_expr(kd_self, kd_a, kd_n));
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    if ((kd_k == kd_ND_INDEX)) {
        kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(*", .len = 2 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_emit_index_addr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b));
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")", .len = 1 }));
        kd_slice_uint8_t kd_out = kd_StrBuilder_build(kd_sb, kd_a);
        kd_StrBuilder_deinit(kd_sb, kd_a);
        return (kd_out);
    }
    if ((kd_k == kd_ND_FIELD)) {
        int32_t kd_basen = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        uintptr_t kd_bu = ((uintptr_t)(kd_basen));
        kd_struct_StrBuilder kd_sb2 = kd_StrBuilder_init(kd_a);
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bu)).kd_kind == kd_ND_INDEX)) {
            kd_StrBuilder_append((&(kd_sb2)), kd_a, kd_Em_emit_index_addr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bu)).kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bu)).kd_b));
            kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"->kd_", .len = 5 }));
            kd_StrBuilder_append((&(kd_sb2)), kd_a, kd_Em_xname(kd_self, kd_n));
        } else {
            kd_slice_uint8_t kd_pb = kd_Em_emit_place(kd_self, kd_a, kd_basen);
            if (kd_Em_is_ptr_to_struct(kd_self, kd_a, kd_basen)) {
                kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(*(", .len = 3 }));
                kd_StrBuilder_append((&(kd_sb2)), kd_a, kd_pb);
                kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")).kd_", .len = 6 }));
            } else {
                kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(", .len = 1 }));
                kd_StrBuilder_append((&(kd_sb2)), kd_a, kd_pb);
                kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)").kd_", .len = 5 }));
            }
            kd_StrBuilder_append((&(kd_sb2)), kd_a, kd_Em_xname(kd_self, kd_n));
        }
        kd_slice_uint8_t kd_out2 = kd_StrBuilder_build(kd_sb2, kd_a);
        kd_StrBuilder_deinit(kd_sb2, kd_a);
        return (kd_out2);
    }
    return (kd_Em_emit_expr(kd_self, kd_a, kd_n));
}

void kd_Em_emit_place_assign(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    int32_t kd_place = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
    int32_t kd_value = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
    int64_t kd_op = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val;
    if ((kd_op >= 0)) {
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"{", .len = 1 }));
        {
            int64_t *__kd_pl0 = (&((*(kd_self)).kd_indent));
            *__kd_pl0 = *__kd_pl0 + (1);
        }
        kd_slice_uint8_t kd_lv = kd_Em_emit_place(kd_self, kd_a, kd_place);
        int64_t kd_pt = kd_Em_type_of_expr(kd_self, kd_a, kd_place);
        int64_t kd_k = (*(kd_self)).kd_idx_count;
        {
            int64_t *__kd_pl1 = (&((*(kd_self)).kd_idx_count));
            *__kd_pl1 = *__kd_pl1 + (1);
        }
        kd_slice_uint8_t kd_cty = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"int64_t", .len = 7 });
        if ((kd_pt != kd_ET_NONE)) {
            kd_cty = kd_Em_cty_of(kd_self, kd_a, kd_pt);
        }
        kd_struct_StrBuilder kd_decl = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_decl)), kd_a, kd_cty);
        kd_StrBuilder_append((&(kd_decl)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" *__kd_pl", .len = 9 }));
        kd_StrBuilder_append_i64((&(kd_decl)), kd_a, kd_k);
        kd_StrBuilder_append((&(kd_decl)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = (&(", .len = 6 }));
        kd_StrBuilder_append((&(kd_decl)), kd_a, kd_lv);
        kd_StrBuilder_append((&(kd_decl)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"));", .len = 3 }));
        kd_Em_line(kd_self, kd_a, kd_StrBuilder_build(kd_decl, kd_a));
        kd_StrBuilder_deinit(kd_decl, kd_a);
        kd_slice_uint8_t kd_rhs = kd_Em_emit_coerced(kd_self, kd_a, kd_value, kd_pt);
        kd_struct_StrBuilder kd_store = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_store)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"*__kd_pl", .len = 8 }));
        kd_StrBuilder_append_i64((&(kd_store)), kd_a, kd_k);
        kd_StrBuilder_append((&(kd_store)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = *__kd_pl", .len = 11 }));
        kd_StrBuilder_append_i64((&(kd_store)), kd_a, kd_k);
        kd_StrBuilder_append((&(kd_store)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" ", .len = 1 }));
        kd_StrBuilder_append((&(kd_store)), kd_a, kd_es_c_op(kd_op));
        kd_StrBuilder_append((&(kd_store)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" (", .len = 2 }));
        kd_StrBuilder_append((&(kd_store)), kd_a, kd_rhs);
        kd_StrBuilder_append((&(kd_store)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)");", .len = 2 }));
        kd_Em_line(kd_self, kd_a, kd_StrBuilder_build(kd_store, kd_a));
        kd_StrBuilder_deinit(kd_store, kd_a);
        {
            int64_t *__kd_pl2 = (&((*(kd_self)).kd_indent));
            *__kd_pl2 = *__kd_pl2 - (1);
        }
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"}", .len = 1 }));
        return;
    }
    uintptr_t kd_pu = ((uintptr_t)(kd_place));
    if ((((kd_place >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_kind == kd_ND_INDEX)) && (!kd_es_chain_has_index((*(kd_self)).kd_nodes, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_a)))) {
        int64_t kd_kctr = (*(kd_self)).kd_idx_count;
        {
            int64_t *__kd_pl3 = (&((*(kd_self)).kd_idx_count));
            *__kd_pl3 = *__kd_pl3 + (1);
        }
        kd_slice_uint8_t kd_idx = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_b);
        kd_slice_uint8_t kd_base_str = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_a);
        int64_t kd_bt = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_a);
        int64_t kd_pelem = kd_ET_NONE;
        if (kd_et_is_slice(kd_bt)) {
            kd_pelem = kd_et_slice_elem(kd_bt);
        }
        if (kd_et_is_arr(kd_bt)) {
            kd_pelem = kd_Em_arr_elem_of(kd_self, kd_bt);
        }
        kd_slice_uint8_t kd_val = kd_Em_emit_coerced(kd_self, kd_a, kd_value, kd_pelem);
        kd_struct_StrBuilder kd_tsb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_tsb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(", .len = 1 }));
        kd_StrBuilder_append((&(kd_tsb)), kd_a, kd_base_str);
        if (kd_et_is_slice(kd_bt)) {
            kd_StrBuilder_append((&(kd_tsb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)").ptr[__kd_idx", .len = 14 }));
        } else {
            kd_StrBuilder_append((&(kd_tsb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)").data[__kd_idx", .len = 15 }));
        }
        kd_StrBuilder_append_i64((&(kd_tsb)), kd_a, kd_kctr);
        kd_StrBuilder_append((&(kd_tsb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"]", .len = 1 }));
        kd_slice_uint8_t kd_target = kd_StrBuilder_build(kd_tsb, kd_a);
        kd_StrBuilder_deinit(kd_tsb, kd_a);
        kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"{ int64_t __kd_idx", .len = 18 }));
        kd_StrBuilder_append_i64((&(kd_sb)), kd_a, kd_kctr);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = (", .len = 4 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_idx);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"); if (__kd_idx", .len = 15 }));
        kd_StrBuilder_append_i64((&(kd_sb)), kd_a, kd_kctr);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" < 0 || (uint64_t)__kd_idx", .len = 26 }));
        kd_StrBuilder_append_i64((&(kd_sb)), kd_a, kd_kctr);
        if (kd_et_is_slice(kd_bt)) {
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" >= (", .len = 5 }));
            kd_StrBuilder_append((&(kd_sb)), kd_a, kd_base_str);
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)").len) { fputs(\"panic: slice index out of bounds\\n\", stderr); exit(101); } ", .len = 75 }));
        } else {
            int64_t kd_pal = 0;
            if (kd_et_is_arr(kd_bt)) {
                kd_pal = kd_Em_arr_len_of(kd_self, kd_bt);
            }
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" >= ", .len = 4 }));
            kd_StrBuilder_append_i64((&(kd_sb)), kd_a, kd_pal);
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)") { fputs(\"panic: array index out of bounds\\n\", stderr); exit(101); } ", .len = 70 }));
        }
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_target);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = (", .len = 4 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_val);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"); }", .len = 4 }));
        kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
        kd_StrBuilder_deinit(kd_sb, kd_a);
        kd_Em_line(kd_self, kd_a, kd_s);
        return;
    }
    kd_struct_StrBuilder kd_target = kd_StrBuilder_init(kd_a);
    if (((kd_place >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_place)))).kd_kind == kd_ND_DEREF))) {
        kd_StrBuilder_append((&(kd_target)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"*(", .len = 2 }));
        kd_StrBuilder_append((&(kd_target)), kd_a, kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_place)))).kd_a));
    } else {
        kd_StrBuilder_append((&(kd_target)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(", .len = 1 }));
        if ((kd_place >= 0)) {
            kd_StrBuilder_append((&(kd_target)), kd_a, kd_Em_emit_place(kd_self, kd_a, kd_place));
        } else {
            kd_StrBuilder_append((&(kd_target)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"0", .len = 1 }));
        }
    }
    kd_slice_uint8_t kd_rhs = kd_Em_emit_coerced(kd_self, kd_a, kd_value, kd_Em_type_of_expr(kd_self, kd_a, kd_place));
    kd_StrBuilder_append((&(kd_target)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)") = (", .len = 5 }));
    kd_StrBuilder_append((&(kd_target)), kd_a, kd_rhs);
    kd_StrBuilder_append((&(kd_target)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)");", .len = 2 }));
    kd_Em_line(kd_self, kd_a, kd_StrBuilder_build(kd_target, kd_a));
    kd_StrBuilder_deinit(kd_target, kd_a);
}

void kd_Em_finish_return(kd_struct_Em* kd_self, kd_allocator kd_a, bool kd_has_val, kd_slice_uint8_t kd_es, bool kd_inc_err) {
    bool kd_non_void = ((*(kd_self)).kd_cur_ret != kd_ET_VOID);
    bool kd_active = kd_Em_any_defer_active(kd_self, kd_inc_err);
    if ((kd_active && kd_non_void)) {
        kd_slice_uint8_t kd_v = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"0", .len = 1 });
        if (kd_has_val) {
            kd_v = kd_es;
        }
        kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_cty_of(kd_self, kd_a, (*(kd_self)).kd_cur_ret));
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" __kd_ret = (", .len = 13 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_v);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)");", .len = 2 }));
        kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
        kd_StrBuilder_deinit(kd_sb, kd_a);
        kd_Em_line(kd_self, kd_a, kd_s);
        kd_Em_flush_all(kd_self, kd_a, kd_inc_err);
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"return __kd_ret;", .len = 16 }));
        return;
    }
    if (kd_active) {
        kd_Em_flush_all(kd_self, kd_a, kd_inc_err);
    }
    if (kd_has_val) {
        kd_struct_StrBuilder kd_sb2 = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"return (", .len = 8 }));
        kd_StrBuilder_append((&(kd_sb2)), kd_a, kd_es);
        kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)");", .len = 2 }));
        kd_slice_uint8_t kd_s2 = kd_StrBuilder_build(kd_sb2, kd_a);
        kd_StrBuilder_deinit(kd_sb2, kd_a);
        kd_Em_line(kd_self, kd_a, kd_s2);
        return;
    }
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"return;", .len = 7 }));
}

kd_slice_uint8_t kd_Em_emit_try(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_inner) {
    int64_t kd_nctr = (*(kd_self)).kd_try_count;
    {
        int64_t *__kd_pl0 = (&((*(kd_self)).kd_try_count));
        *__kd_pl0 = *__kd_pl0 + (1);
    }
    int64_t kd_it = kd_Em_type_of_expr(kd_self, kd_a, kd_inner);
    kd_slice_uint8_t kd_err_cty = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"", .len = 0 });
    if (kd_et_is_erru(kd_it)) {
        kd_err_cty = kd_Em_cty_of(kd_self, kd_a, kd_it);
    } else {
        kd_err_cty = kd_Em_cty_of(kd_self, kd_a, (*(kd_self)).kd_cur_ret);
    }
    kd_slice_uint8_t kd_es = kd_Em_emit_expr(kd_self, kd_a, kd_inner);
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_err_cty);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" __kd_try", .len = 9 }));
    kd_StrBuilder_append_i64((&(kd_sb)), kd_a, kd_nctr);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = ", .len = 3 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_es);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
    kd_slice_uint8_t kd_s1 = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s1);
    kd_struct_StrBuilder kd_sb2 = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"if (__kd_try", .len = 12 }));
    kd_StrBuilder_append_i64((&(kd_sb2)), kd_a, kd_nctr);
    kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)".err != 0) {", .len = 12 }));
    kd_slice_uint8_t kd_s2 = kd_StrBuilder_build(kd_sb2, kd_a);
    kd_StrBuilder_deinit(kd_sb2, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s2);
    {
        int64_t *__kd_pl1 = (&((*(kd_self)).kd_indent));
        *__kd_pl1 = *__kd_pl1 + (1);
    }
    kd_Em_flush_all(kd_self, kd_a, true);
    kd_struct_StrBuilder kd_sb3 = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"return (", .len = 8 }));
    kd_StrBuilder_append((&(kd_sb3)), kd_a, kd_Em_cty_of(kd_self, kd_a, (*(kd_self)).kd_cur_ret));
    kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"){ .err = __kd_try", .len = 18 }));
    kd_StrBuilder_append_i64((&(kd_sb3)), kd_a, kd_nctr);
    kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)".err };", .len = 7 }));
    kd_slice_uint8_t kd_s3 = kd_StrBuilder_build(kd_sb3, kd_a);
    kd_StrBuilder_deinit(kd_sb3, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s3);
    {
        int64_t *__kd_pl2 = (&((*(kd_self)).kd_indent));
        *__kd_pl2 = *__kd_pl2 - (1);
    }
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"}", .len = 1 }));
    if ((kd_et_is_erru(kd_it) && (kd_Em_eu_payload_of(kd_self, kd_it) == kd_ET_VOID))) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"((void)0)", .len = 9 }));
    }
    kd_struct_StrBuilder kd_sb4 = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"__kd_try", .len = 8 }));
    kd_StrBuilder_append_i64((&(kd_sb4)), kd_a, kd_nctr);
    kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)".val", .len = 4 }));
    kd_slice_uint8_t kd_s4 = kd_StrBuilder_build(kd_sb4, kd_a);
    kd_StrBuilder_deinit(kd_sb4, kd_a);
    return (kd_s4);
}

int64_t kd_Em_try_payload_type(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_inner) {
    int64_t kd_it = kd_Em_type_of_expr(kd_self, kd_a, kd_inner);
    if (kd_et_is_erru(kd_it)) {
        return (kd_Em_eu_payload_of(kd_self, kd_it));
    }
    if (kd_et_is_erru((*(kd_self)).kd_cur_ret)) {
        return (kd_Em_eu_payload_of(kd_self, (*(kd_self)).kd_cur_ret));
    }
    return ((*(kd_self)).kd_cur_ret);
}

kd_slice_uint8_t kd_Em_emit_catch_capture(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    int64_t kd_nctr = (*(kd_self)).kd_catch_count;
    {
        int64_t *__kd_pl0 = (&((*(kd_self)).kd_catch_count));
        *__kd_pl0 = *__kd_pl0 + (1);
    }
    int64_t kd_xt = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
    kd_slice_uint8_t kd_err_cty = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"", .len = 0 });
    int64_t kd_payload = kd_ET_NONE;
    if (kd_et_is_erru(kd_xt)) {
        kd_err_cty = kd_Em_eu_c_name(kd_self, kd_a, kd_xt);
        kd_payload = kd_Em_eu_payload_of(kd_self, kd_xt);
    } else if (kd_et_is_erru((*(kd_self)).kd_cur_ret)) {
        kd_err_cty = kd_Em_eu_c_name(kd_self, kd_a, (*(kd_self)).kd_cur_ret);
        kd_payload = kd_Em_eu_payload_of(kd_self, (*(kd_self)).kd_cur_ret);
    } else {
        kd_err_cty = kd_Em_cty_of(kd_self, kd_a, (*(kd_self)).kd_cur_ret);
        kd_payload = (*(kd_self)).kd_cur_ret;
    }
    kd_slice_uint8_t kd_es = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_err_cty);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" __kd_eu", .len = 8 }));
    kd_StrBuilder_append_i64((&(kd_sb)), kd_a, kd_nctr);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = ", .len = 3 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_es);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
    kd_slice_uint8_t kd_s1 = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s1);
    kd_struct_StrBuilder kd_sb2 = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb2)), kd_a, kd_Em_cty_of(kd_self, kd_a, kd_payload));
    kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" __kd_catch", .len = 11 }));
    kd_StrBuilder_append_i64((&(kd_sb2)), kd_a, kd_nctr);
    kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
    kd_slice_uint8_t kd_s2 = kd_StrBuilder_build(kd_sb2, kd_a);
    kd_StrBuilder_deinit(kd_sb2, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s2);
    kd_struct_StrBuilder kd_sb3 = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"if (__kd_eu", .len = 11 }));
    kd_StrBuilder_append_i64((&(kd_sb3)), kd_a, kd_nctr);
    kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)".err != 0) {", .len = 12 }));
    kd_slice_uint8_t kd_s3 = kd_StrBuilder_build(kd_sb3, kd_a);
    kd_StrBuilder_deinit(kd_sb3, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s3);
    {
        int64_t *__kd_pl1 = (&((*(kd_self)).kd_indent));
        *__kd_pl1 = *__kd_pl1 + (1);
    }
    kd_struct_StrBuilder kd_sb4 = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"int32_t kd_", .len = 11 }));
    kd_StrBuilder_append((&(kd_sb4)), kd_a, kd_Em_xname(kd_self, kd_n));
    kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = __kd_eu", .len = 10 }));
    kd_StrBuilder_append_i64((&(kd_sb4)), kd_a, kd_nctr);
    kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)".err;", .len = 5 }));
    kd_slice_uint8_t kd_s4 = kd_StrBuilder_build(kd_sb4, kd_a);
    kd_StrBuilder_deinit(kd_sb4, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s4);
    kd_Em_push_scope(kd_self, kd_a, false, (0 - 1), (0 - 1));
    kd_Em_push_vt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen, kd_ET_I32);
    kd_slice_uint8_t kd_d = kd_Em_emit_coerced(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b, kd_payload);
    kd_struct_StrBuilder kd_sb5 = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb5)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"__kd_catch", .len = 10 }));
    kd_StrBuilder_append_i64((&(kd_sb5)), kd_a, kd_nctr);
    kd_StrBuilder_append((&(kd_sb5)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = ", .len = 3 }));
    kd_StrBuilder_append((&(kd_sb5)), kd_a, kd_d);
    kd_StrBuilder_append((&(kd_sb5)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
    kd_slice_uint8_t kd_s5 = kd_StrBuilder_build(kd_sb5, kd_a);
    kd_StrBuilder_deinit(kd_sb5, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s5);
    kd_Em_pop_scope(kd_self);
    {
        int64_t *__kd_pl2 = (&((*(kd_self)).kd_indent));
        *__kd_pl2 = *__kd_pl2 - (1);
    }
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"} else {", .len = 8 }));
    {
        int64_t *__kd_pl3 = (&((*(kd_self)).kd_indent));
        *__kd_pl3 = *__kd_pl3 + (1);
    }
    kd_struct_StrBuilder kd_sb6 = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb6)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"__kd_catch", .len = 10 }));
    kd_StrBuilder_append_i64((&(kd_sb6)), kd_a, kd_nctr);
    kd_StrBuilder_append((&(kd_sb6)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = __kd_eu", .len = 10 }));
    kd_StrBuilder_append_i64((&(kd_sb6)), kd_a, kd_nctr);
    kd_StrBuilder_append((&(kd_sb6)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)".val;", .len = 5 }));
    kd_slice_uint8_t kd_s6 = kd_StrBuilder_build(kd_sb6, kd_a);
    kd_StrBuilder_deinit(kd_sb6, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s6);
    {
        int64_t *__kd_pl4 = (&((*(kd_self)).kd_indent));
        *__kd_pl4 = *__kd_pl4 - (1);
    }
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"}", .len = 1 }));
    kd_struct_StrBuilder kd_sb7 = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb7)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"__kd_catch", .len = 10 }));
    kd_StrBuilder_append_i64((&(kd_sb7)), kd_a, kd_nctr);
    kd_slice_uint8_t kd_s7 = kd_StrBuilder_build(kd_sb7, kd_a);
    kd_StrBuilder_deinit(kd_sb7, kd_a);
    return (kd_s7);
}

kd_slice_uint8_t kd_Em_emit_catch_void(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    int64_t kd_nctr = (*(kd_self)).kd_catch_count;
    {
        int64_t *__kd_pl0 = (&((*(kd_self)).kd_catch_count));
        *__kd_pl0 = *__kd_pl0 + (1);
    }
    int64_t kd_xt = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
    kd_slice_uint8_t kd_err_cty = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"", .len = 0 });
    if (kd_et_is_erru(kd_xt)) {
        kd_err_cty = kd_Em_cty_of(kd_self, kd_a, kd_xt);
    } else {
        kd_err_cty = kd_Em_cty_of(kd_self, kd_a, (*(kd_self)).kd_cur_ret);
    }
    kd_slice_uint8_t kd_es = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_err_cty);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" __kd_eu", .len = 8 }));
    kd_StrBuilder_append_i64((&(kd_sb)), kd_a, kd_nctr);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = ", .len = 3 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_es);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
    kd_slice_uint8_t kd_s1 = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s1);
    kd_struct_StrBuilder kd_sb2 = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"if (__kd_eu", .len = 11 }));
    kd_StrBuilder_append_i64((&(kd_sb2)), kd_a, kd_nctr);
    kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)".err != 0) {", .len = 12 }));
    kd_slice_uint8_t kd_s2 = kd_StrBuilder_build(kd_sb2, kd_a);
    kd_StrBuilder_deinit(kd_sb2, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s2);
    {
        int64_t *__kd_pl1 = (&((*(kd_self)).kd_indent));
        *__kd_pl1 = *__kd_pl1 + (1);
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_CAP) != 0)) {
        kd_struct_StrBuilder kd_sb3 = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"int32_t kd_", .len = 11 }));
        kd_StrBuilder_append((&(kd_sb3)), kd_a, kd_Em_xname(kd_self, kd_n));
        kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = __kd_eu", .len = 10 }));
        kd_StrBuilder_append_i64((&(kd_sb3)), kd_a, kd_nctr);
        kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)".err;", .len = 5 }));
        kd_slice_uint8_t kd_s3 = kd_StrBuilder_build(kd_sb3, kd_a);
        kd_StrBuilder_deinit(kd_sb3, kd_a);
        kd_Em_line(kd_self, kd_a, kd_s3);
        kd_Em_push_scope(kd_self, kd_a, false, (0 - 1), (0 - 1));
        kd_Em_push_vt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen, kd_ET_I32);
        kd_slice_uint8_t kd_d = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        kd_struct_StrBuilder kd_sb4 = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb4)), kd_a, kd_d);
        kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
        kd_slice_uint8_t kd_s4 = kd_StrBuilder_build(kd_sb4, kd_a);
        kd_StrBuilder_deinit(kd_sb4, kd_a);
        kd_Em_line(kd_self, kd_a, kd_s4);
        kd_Em_pop_scope(kd_self);
    } else {
        kd_slice_uint8_t kd_d2 = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        kd_struct_StrBuilder kd_sb5 = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb5)), kd_a, kd_d2);
        kd_StrBuilder_append((&(kd_sb5)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
        kd_slice_uint8_t kd_s5 = kd_StrBuilder_build(kd_sb5, kd_a);
        kd_StrBuilder_deinit(kd_sb5, kd_a);
        kd_Em_line(kd_self, kd_a, kd_s5);
    }
    {
        int64_t *__kd_pl2 = (&((*(kd_self)).kd_indent));
        *__kd_pl2 = *__kd_pl2 - (1);
    }
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"}", .len = 1 }));
    return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"((void)0)", .len = 9 }));
}

bool kd_Em_emit_if_capture(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    int64_t kd_ct = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
    if ((!kd_et_is_opt(kd_ct))) {
        return (kd_Em_emit_if(kd_self, kd_a, kd_n));
    }
    int64_t kd_inner_ty = kd_Em_opt_inner_of(kd_self, kd_ct);
    int64_t kd_nctr = (*(kd_self)).kd_if_count;
    {
        int64_t *__kd_pl0 = (&((*(kd_self)).kd_if_count));
        *__kd_pl0 = *__kd_pl0 + (1);
    }
    kd_slice_uint8_t kd_cs = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"{", .len = 1 }));
    {
        int64_t *__kd_pl1 = (&((*(kd_self)).kd_indent));
        *__kd_pl1 = *__kd_pl1 + (1);
    }
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_opt_c_name(kd_self, kd_a, kd_ct));
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" __kd_if", .len = 8 }));
    kd_StrBuilder_append_i64((&(kd_sb)), kd_a, kd_nctr);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = ", .len = 3 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_cs);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
    kd_slice_uint8_t kd_s1 = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s1);
    kd_struct_StrBuilder kd_sb2 = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"if (__kd_if", .len = 11 }));
    kd_StrBuilder_append_i64((&(kd_sb2)), kd_a, kd_nctr);
    kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)".has) {", .len = 7 }));
    kd_slice_uint8_t kd_s2 = kd_StrBuilder_build(kd_sb2, kd_a);
    kd_StrBuilder_deinit(kd_sb2, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s2);
    {
        int64_t *__kd_pl2 = (&((*(kd_self)).kd_indent));
        *__kd_pl2 = *__kd_pl2 + (1);
    }
    kd_Em_push_scope(kd_self, kd_a, false, (0 - 1), (0 - 1));
    kd_Em_push_vt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen, kd_inner_ty);
    kd_struct_StrBuilder kd_sb3 = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb3)), kd_a, kd_Em_cty_of(kd_self, kd_a, kd_inner_ty));
    kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" kd_", .len = 4 }));
    kd_StrBuilder_append((&(kd_sb3)), kd_a, kd_Em_xname(kd_self, kd_n));
    kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = __kd_if", .len = 10 }));
    kd_StrBuilder_append_i64((&(kd_sb3)), kd_a, kd_nctr);
    kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)".val;", .len = 5 }));
    kd_slice_uint8_t kd_s3 = kd_StrBuilder_build(kd_sb3, kd_a);
    kd_StrBuilder_deinit(kd_sb3, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s3);
    bool kd_diverged = false;
    int32_t kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b)))).kd_a;
    while ((kd_cur >= 0)) {
        kd_diverged = kd_Em_emit_stmt(kd_self, kd_a, kd_cur);
        if (kd_diverged) {
            break;
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_cur)))).kd_next;
    }
    if ((!kd_diverged)) {
        kd_Em_flush_current(kd_self, kd_a);
    }
    kd_Em_pop_scope(kd_self);
    {
        int64_t *__kd_pl3 = (&((*(kd_self)).kd_indent));
        *__kd_pl3 = *__kd_pl3 - (1);
    }
    int32_t kd_els = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c;
    if ((kd_els >= 0)) {
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"} else {", .len = 8 }));
        {
            int64_t *__kd_pl4 = (&((*(kd_self)).kd_indent));
            *__kd_pl4 = *__kd_pl4 + (1);
        }
        bool kd_du = kd_Em_emit_stmt(kd_self, kd_a, kd_els);
        if (kd_du) {
        }
        {
            int64_t *__kd_pl5 = (&((*(kd_self)).kd_indent));
            *__kd_pl5 = *__kd_pl5 - (1);
        }
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"}", .len = 1 }));
    } else {
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"}", .len = 1 }));
    }
    {
        int64_t *__kd_pl6 = (&((*(kd_self)).kd_indent));
        *__kd_pl6 = *__kd_pl6 - (1);
    }
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"}", .len = 1 }));
    return (false);
}

bool kd_Em_emit_if(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    kd_slice_uint8_t kd_cs = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"if (", .len = 4 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_cs);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)") {", .len = 3 }));
    kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s);
    bool kd_all = true;
    bool kd_d = kd_Em_emit_block(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b, false, (0 - 1));
    if ((!kd_d)) {
        kd_all = false;
    }
    int32_t kd_els = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c;
    while ((kd_els >= 0)) {
        uintptr_t kd_eu = ((uintptr_t)(kd_els));
        uint8_t kd_ek = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_eu)).kd_kind;
        if (((kd_ek == kd_ND_IF) && (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_eu)).kd_flags & kd_F_CAP) == 0))) {
            kd_slice_uint8_t kd_cs2 = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_eu)).kd_a);
            kd_struct_StrBuilder kd_sb2 = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"} else if (", .len = 11 }));
            kd_StrBuilder_append((&(kd_sb2)), kd_a, kd_cs2);
            kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)") {", .len = 3 }));
            kd_slice_uint8_t kd_s2 = kd_StrBuilder_build(kd_sb2, kd_a);
            kd_StrBuilder_deinit(kd_sb2, kd_a);
            kd_Em_line(kd_self, kd_a, kd_s2);
            bool kd_d2 = kd_Em_emit_block(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_eu)).kd_b, false, (0 - 1));
            if ((!kd_d2)) {
                kd_all = false;
            }
            kd_els = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_eu)).kd_c;
        } else if ((kd_ek == kd_ND_BLOCK)) {
            kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"} else {", .len = 8 }));
            bool kd_d3 = kd_Em_emit_block(kd_self, kd_a, kd_els, false, (0 - 1));
            kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"}", .len = 1 }));
            return ((kd_all && kd_d3));
        } else {
            kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"} else {", .len = 8 }));
            {
                int64_t *__kd_pl0 = (&((*(kd_self)).kd_indent));
                *__kd_pl0 = *__kd_pl0 + (1);
            }
            bool kd_d4 = kd_Em_emit_stmt(kd_self, kd_a, kd_els);
            {
                int64_t *__kd_pl1 = (&((*(kd_self)).kd_indent));
                *__kd_pl1 = *__kd_pl1 - (1);
            }
            kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"}", .len = 1 }));
            return ((kd_all && kd_d4));
        }
    }
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"}", .len = 1 }));
    return (false);
}

kd_slice_uint8_t kd_Em_yname(kd_struct_Em* kd_self, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    return ((( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_yoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_yoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_ylen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_yoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_yoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_ylen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_yoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_yoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_ylen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_yoff) }));
}

bool kd_Em_emit_for(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    int32_t kd_itn = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
    int64_t kd_it_t = kd_Em_type_of_expr(kd_self, kd_a, kd_itn);
    if (((!kd_et_is_arr(kd_it_t)) && (!kd_et_is_slice(kd_it_t)))) {
        return (false);
    }
    kd_slice_uint8_t kd_iter_cty = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"", .len = 0 });
    int64_t kd_elem_ty = kd_ET_NONE;
    if (kd_et_is_arr(kd_it_t)) {
        kd_iter_cty = kd_Em_arr_c_name(kd_self, kd_a, kd_it_t);
        kd_elem_ty = kd_Em_arr_elem_of(kd_self, kd_it_t);
    } else {
        kd_iter_cty = kd_Em_sl_c_name(kd_self, kd_a, kd_it_t);
        kd_elem_ty = kd_et_slice_elem(kd_it_t);
    }
    int64_t kd_nctr = (*(kd_self)).kd_for_count;
    {
        int64_t *__kd_pl0 = (&((*(kd_self)).kd_for_count));
        *__kd_pl0 = *__kd_pl0 + (1);
    }
    kd_slice_uint8_t kd_iter_str = kd_Em_emit_expr(kd_self, kd_a, kd_itn);
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"{", .len = 1 }));
    {
        int64_t *__kd_pl1 = (&((*(kd_self)).kd_indent));
        *__kd_pl1 = *__kd_pl1 + (1);
    }
    kd_struct_StrBuilder kd_sb1 = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb1)), kd_a, kd_iter_cty);
    kd_StrBuilder_append((&(kd_sb1)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" __kd_for", .len = 9 }));
    kd_StrBuilder_append_i64((&(kd_sb1)), kd_a, kd_nctr);
    kd_StrBuilder_append((&(kd_sb1)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = ", .len = 3 }));
    kd_StrBuilder_append((&(kd_sb1)), kd_a, kd_iter_str);
    kd_StrBuilder_append((&(kd_sb1)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
    kd_slice_uint8_t kd_s1 = kd_StrBuilder_build(kd_sb1, kd_a);
    kd_StrBuilder_deinit(kd_sb1, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s1);
    kd_struct_StrBuilder kd_sb2 = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"uintptr_t __kd_fi", .len = 17 }));
    kd_StrBuilder_append_i64((&(kd_sb2)), kd_a, kd_nctr);
    kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = 0;", .len = 5 }));
    kd_slice_uint8_t kd_s2 = kd_StrBuilder_build(kd_sb2, kd_a);
    kd_StrBuilder_deinit(kd_sb2, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s2);
    kd_struct_StrBuilder kd_sb3 = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"while (__kd_fi", .len = 14 }));
    kd_StrBuilder_append_i64((&(kd_sb3)), kd_a, kd_nctr);
    kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" < ", .len = 3 }));
    if (kd_et_is_arr(kd_it_t)) {
        kd_StrBuilder_append_i64((&(kd_sb3)), kd_a, kd_Em_arr_len_of(kd_self, kd_it_t));
    } else {
        kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"__kd_for", .len = 8 }));
        kd_StrBuilder_append_i64((&(kd_sb3)), kd_a, kd_nctr);
        kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)".len", .len = 4 }));
    }
    kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)") {", .len = 3 }));
    kd_slice_uint8_t kd_s3 = kd_StrBuilder_build(kd_sb3, kd_a);
    kd_StrBuilder_deinit(kd_sb3, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s3);
    int64_t kd_forlid = 0;
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_LABEL) != 0)) {
        kd_forlid = kd_Em_set_pending_label(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_zoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_zlen);
    }
    kd_Em_push_scope(kd_self, kd_a, true, (0 - 1), kd_nctr);
    kd_Em_push_vt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen, kd_elem_ty);
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_IDX) != 0)) {
        kd_Em_push_vt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_yoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_ylen, kd_ET_USIZE);
    }
    {
        int64_t *__kd_pl2 = (&((*(kd_self)).kd_indent));
        *__kd_pl2 = *__kd_pl2 + (1);
    }
    kd_struct_StrBuilder kd_sb4 = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb4)), kd_a, kd_Em_cty_of(kd_self, kd_a, kd_elem_ty));
    kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" kd_", .len = 4 }));
    kd_StrBuilder_append((&(kd_sb4)), kd_a, kd_Em_xname(kd_self, kd_n));
    kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = __kd_for", .len = 11 }));
    kd_StrBuilder_append_i64((&(kd_sb4)), kd_a, kd_nctr);
    if (kd_et_is_arr(kd_it_t)) {
        kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)".data[__kd_fi", .len = 13 }));
    } else {
        kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)".ptr[__kd_fi", .len = 12 }));
    }
    kd_StrBuilder_append_i64((&(kd_sb4)), kd_a, kd_nctr);
    kd_StrBuilder_append((&(kd_sb4)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"];", .len = 2 }));
    kd_slice_uint8_t kd_s4 = kd_StrBuilder_build(kd_sb4, kd_a);
    kd_StrBuilder_deinit(kd_sb4, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s4);
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_IDX) != 0)) {
        kd_struct_StrBuilder kd_sb5 = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb5)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"uintptr_t kd_", .len = 13 }));
        kd_StrBuilder_append((&(kd_sb5)), kd_a, kd_Em_yname(kd_self, kd_n));
        kd_StrBuilder_append((&(kd_sb5)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = __kd_fi", .len = 10 }));
        kd_StrBuilder_append_i64((&(kd_sb5)), kd_a, kd_nctr);
        kd_StrBuilder_append((&(kd_sb5)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
        kd_slice_uint8_t kd_s5 = kd_StrBuilder_build(kd_sb5, kd_a);
        kd_StrBuilder_deinit(kd_sb5, kd_a);
        kd_Em_line(kd_self, kd_a, kd_s5);
    }
    bool kd_diverged = false;
    int32_t kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b)))).kd_a;
    while ((kd_cur >= 0)) {
        kd_diverged = kd_Em_emit_stmt(kd_self, kd_a, kd_cur);
        if (kd_diverged) {
            break;
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_cur)))).kd_next;
    }
    if ((!kd_diverged)) {
        kd_Em_flush_current(kd_self, kd_a);
    }
    uintptr_t kd_top = ((*(kd_self)).kd_sc_len - 1);
    bool kd_fhas_lbl = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_LABEL) != 0);
    if (kd_fhas_lbl) {
        kd_struct_StrBuilder kd_sbfl = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sbfl)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"__kd_cont_", .len = 10 }));
        kd_StrBuilder_append((&(kd_sbfl)), kd_a, (( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_zoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_zoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_zlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_zoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_zoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_zlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_zoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_zoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_zlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_zoff) }));
        kd_StrBuilder_append_byte((&(kd_sbfl)), kd_a, 95);
        kd_StrBuilder_append_i64((&(kd_sbfl)), kd_a, kd_forlid);
        kd_StrBuilder_append((&(kd_sbfl)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)":;", .len = 2 }));
        kd_slice_uint8_t kd_sfl = kd_StrBuilder_build(kd_sbfl, kd_a);
        kd_StrBuilder_deinit(kd_sbfl, kd_a);
        kd_Em_line(kd_self, kd_a, kd_sfl);
    }
    if (((!kd_diverged) || kd_fhas_lbl)) {
        kd_Em_emit_loop_cont(kd_self, kd_a, kd_top);
    }
    kd_Em_pop_scope(kd_self);
    {
        int64_t *__kd_pl3 = (&((*(kd_self)).kd_indent));
        *__kd_pl3 = *__kd_pl3 - (1);
    }
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"}", .len = 1 }));
    {
        int64_t *__kd_pl4 = (&((*(kd_self)).kd_indent));
        *__kd_pl4 = *__kd_pl4 - (1);
    }
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"}", .len = 1 }));
    if (kd_fhas_lbl) {
        kd_struct_StrBuilder kd_sbfb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sbfb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"__kd_brk_", .len = 9 }));
        kd_StrBuilder_append((&(kd_sbfb)), kd_a, (( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_zoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_zoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_zlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_zoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_zoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_zlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_zoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_zoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_zlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_zoff) }));
        kd_StrBuilder_append_byte((&(kd_sbfb)), kd_a, 95);
        kd_StrBuilder_append_i64((&(kd_sbfb)), kd_a, kd_forlid);
        kd_StrBuilder_append((&(kd_sbfb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)":;", .len = 2 }));
        kd_slice_uint8_t kd_sfb = kd_StrBuilder_build(kd_sbfb, kd_a);
        kd_StrBuilder_deinit(kd_sbfb, kd_a);
        kd_Em_line(kd_self, kd_a, kd_sfb);
    }
    return (false);
}

bool kd_Em_emit_stmt(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    if ((kd_k == kd_ND_LET)) {
        int32_t kd_ann = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        int64_t kd_lty = kd_ET_NONE;
        kd_slice_uint8_t kd_ct = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"", .len = 0 });
        if ((kd_ann >= 0)) {
            kd_lty = kd_Em_resolve_ty(kd_self, kd_a, kd_ann);
            kd_ct = kd_Em_cty(kd_self, kd_a, kd_ann);
        } else {
            kd_lty = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
            if ((kd_lty == kd_ET_NONE)) {
                kd_lty = kd_ET_I64;
            }
            kd_ct = kd_Em_cty_of(kd_self, kd_a, kd_lty);
        }
        kd_slice_uint8_t kd_es = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"", .len = 0 });
        int32_t kd_ini = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
        if (((kd_ini >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_ini)))).kd_kind == kd_ND_TRY))) {
            kd_slice_uint8_t kd_pay = kd_Em_emit_try(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_ini)))).kd_a);
            kd_es = kd_Em_coerce_str(kd_self, kd_a, kd_pay, kd_Em_try_payload_type(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_ini)))).kd_a), kd_lty);
        } else {
            kd_es = kd_Em_emit_coerced(kd_self, kd_a, kd_ini, kd_lty);
        }
        kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_CONST) != 0)) {
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"const ", .len = 6 }));
        }
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_ct);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" kd_", .len = 4 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_xname(kd_self, kd_n));
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = ", .len = 3 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_es);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
        kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
        kd_StrBuilder_deinit(kd_sb, kd_a);
        kd_Em_line(kd_self, kd_a, kd_s);
        kd_Em_push_vt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen, kd_lty);
        return (false);
    }
    if ((kd_k == kd_ND_ASSIGN)) {
        kd_Em_emit_assign(kd_self, kd_a, kd_n);
        return (false);
    }
    if ((kd_k == kd_ND_PASSIGN)) {
        kd_Em_emit_place_assign(kd_self, kd_a, kd_n);
        return (false);
    }
    if ((kd_k == kd_ND_TRY)) {
        kd_slice_uint8_t kd_tval = kd_Em_emit_try(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_struct_StrBuilder kd_sbt = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sbt)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(void)(", .len = 7 }));
        kd_StrBuilder_append((&(kd_sbt)), kd_a, kd_tval);
        kd_StrBuilder_append((&(kd_sbt)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)");", .len = 2 }));
        kd_slice_uint8_t kd_st = kd_StrBuilder_build(kd_sbt, kd_a);
        kd_StrBuilder_deinit(kd_sbt, kd_a);
        kd_Em_line(kd_self, kd_a, kd_st);
        return (false);
    }
    if ((kd_k == kd_ND_RETURN)) {
        int32_t kd_v = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        bool kd_has = false;
        kd_slice_uint8_t kd_es = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"", .len = 0 });
        bool kd_inc_err = false;
        if ((kd_v >= 0)) {
            if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_v)))).kd_kind == kd_ND_TRY)) {
                kd_slice_uint8_t kd_pay = kd_Em_emit_try(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_v)))).kd_a);
                kd_es = kd_Em_coerce_str(kd_self, kd_a, kd_pay, kd_Em_try_payload_type(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_v)))).kd_a), (*(kd_self)).kd_cur_ret);
                kd_has = true;
            } else {
                kd_es = kd_Em_emit_coerced(kd_self, kd_a, kd_v, (*(kd_self)).kd_cur_ret);
                kd_has = true;
                if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_v)))).kd_kind == kd_ND_ERRLIT)) {
                    kd_inc_err = true;
                }
            }
        } else {
            if ((kd_et_is_erru((*(kd_self)).kd_cur_ret) && (kd_Em_eu_payload_of(kd_self, (*(kd_self)).kd_cur_ret) == kd_ET_VOID))) {
                kd_struct_StrBuilder kd_sbv = kd_StrBuilder_init(kd_a);
                kd_StrBuilder_append((&(kd_sbv)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((", .len = 2 }));
                kd_StrBuilder_append((&(kd_sbv)), kd_a, kd_Em_eu_c_name(kd_self, kd_a, (*(kd_self)).kd_cur_ret));
                kd_StrBuilder_append((&(kd_sbv)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"){ .err = 0 })", .len = 14 }));
                kd_es = kd_StrBuilder_build(kd_sbv, kd_a);
                kd_StrBuilder_deinit(kd_sbv, kd_a);
                kd_has = true;
            }
        }
        kd_Em_finish_return(kd_self, kd_a, kd_has, kd_es, kd_inc_err);
        return (true);
    }
    if ((kd_k == kd_ND_IF)) {
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_CAP) != 0)) {
            return (kd_Em_emit_if_capture(kd_self, kd_a, kd_n));
        }
        return (kd_Em_emit_if(kd_self, kd_a, kd_n));
    }
    if ((kd_k == kd_ND_WHILE)) {
        kd_slice_uint8_t kd_cs = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"while (", .len = 7 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_cs);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)") {", .len = 3 }));
        kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
        kd_StrBuilder_deinit(kd_sb, kd_a);
        kd_Em_line(kd_self, kd_a, kd_s);
        int64_t kd_whlid = 0;
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_LABEL) != 0)) {
            kd_whlid = kd_Em_set_pending_label(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen);
        }
        bool kd_d = kd_Em_emit_block(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c, true, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        if (kd_d) {
        }
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"}", .len = 1 }));
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_LABEL) != 0)) {
            kd_struct_StrBuilder kd_sbb = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sbb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"__kd_brk_", .len = 9 }));
            kd_StrBuilder_append((&(kd_sbb)), kd_a, kd_Em_xname(kd_self, kd_n));
            kd_StrBuilder_append_byte((&(kd_sbb)), kd_a, 95);
            kd_StrBuilder_append_i64((&(kd_sbb)), kd_a, kd_whlid);
            kd_StrBuilder_append((&(kd_sbb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)":;", .len = 2 }));
            kd_slice_uint8_t kd_sb2 = kd_StrBuilder_build(kd_sbb, kd_a);
            kd_StrBuilder_deinit(kd_sbb, kd_a);
            kd_Em_line(kd_self, kd_a, kd_sb2);
        }
        return (false);
    }
    if ((kd_k == kd_ND_FOR)) {
        return (kd_Em_emit_for(kd_self, kd_a, kd_n));
    }
    if ((kd_k == kd_ND_BREAK)) {
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_LABEL) != 0)) {
            int64_t kd_bl = kd_Em_flush_to_labeled_loop(kd_self, kd_a, kd_Em_xname(kd_self, kd_n));
            int64_t kd_blid = 0;
            if ((kd_bl >= 0)) {
                kd_blid = (kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, ((uintptr_t)(kd_bl)))).kd_lblid;
            }
            kd_struct_StrBuilder kd_sbg = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sbg)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"goto __kd_brk_", .len = 14 }));
            kd_StrBuilder_append((&(kd_sbg)), kd_a, kd_Em_xname(kd_self, kd_n));
            kd_StrBuilder_append_byte((&(kd_sbg)), kd_a, 95);
            kd_StrBuilder_append_i64((&(kd_sbg)), kd_a, kd_blid);
            kd_StrBuilder_append((&(kd_sbg)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
            kd_slice_uint8_t kd_sg = kd_StrBuilder_build(kd_sbg, kd_a);
            kd_StrBuilder_deinit(kd_sbg, kd_a);
            kd_Em_line(kd_self, kd_a, kd_sg);
            return (true);
        }
        int64_t kd_i = kd_Em_flush_to_loop(kd_self, kd_a);
        if ((kd_i >= 0)) {
        }
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"break;", .len = 6 }));
        return (true);
    }
    if ((kd_k == kd_ND_CONTINUE)) {
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_LABEL) != 0)) {
            int64_t kd_cl = kd_Em_flush_to_labeled_loop(kd_self, kd_a, kd_Em_xname(kd_self, kd_n));
            int64_t kd_clid = 0;
            if ((kd_cl >= 0)) {
                kd_clid = (kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, ((uintptr_t)(kd_cl)))).kd_lblid;
            }
            kd_struct_StrBuilder kd_sbg2 = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sbg2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"goto __kd_cont_", .len = 15 }));
            kd_StrBuilder_append((&(kd_sbg2)), kd_a, kd_Em_xname(kd_self, kd_n));
            kd_StrBuilder_append_byte((&(kd_sbg2)), kd_a, 95);
            kd_StrBuilder_append_i64((&(kd_sbg2)), kd_a, kd_clid);
            kd_StrBuilder_append((&(kd_sbg2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
            kd_slice_uint8_t kd_sg2 = kd_StrBuilder_build(kd_sbg2, kd_a);
            kd_StrBuilder_deinit(kd_sbg2, kd_a);
            kd_Em_line(kd_self, kd_a, kd_sg2);
            return (true);
        }
        int64_t kd_j = kd_Em_flush_to_loop(kd_self, kd_a);
        if ((kd_j >= 0)) {
            kd_Em_emit_loop_cont(kd_self, kd_a, ((uintptr_t)(kd_j)));
        }
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"continue;", .len = 9 }));
        return (true);
    }
    if ((kd_k == kd_ND_DEFER)) {
        kd_Em_push_defer(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, false);
        return (false);
    }
    if ((kd_k == kd_ND_ERRDEFER)) {
        kd_Em_push_defer(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, true);
        return (false);
    }
    if ((kd_k == kd_ND_BLOCK)) {
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"{", .len = 1 }));
        bool kd_d = kd_Em_emit_block(kd_self, kd_a, kd_n, false, (0 - 1));
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"}", .len = 1 }));
        return (kd_d);
    }
    if ((kd_k == kd_ND_SWITCH)) {
        return (kd_Em_emit_switch(kd_self, kd_a, kd_n));
    }
    if ((kd_k == kd_ND_UNREACHABLE)) {
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_unreachable();", .len = 17 }));
        return (true);
    }
    if (((kd_k == kd_ND_BUILTIN) && kd_str_eq(kd_Em_xname(kd_self, kd_n), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"panic", .len = 5 })))) {
        kd_slice_uint8_t kd_pm = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"((kd_slice_uint8_t){0})", .len = 23 });
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a >= 0)) {
            kd_pm = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        }
        kd_struct_StrBuilder kd_sbpn = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sbpn)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_panic(", .len = 9 }));
        kd_StrBuilder_append((&(kd_sbpn)), kd_a, kd_pm);
        kd_StrBuilder_append((&(kd_sbpn)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)");", .len = 2 }));
        kd_slice_uint8_t kd_spn = kd_StrBuilder_build(kd_sbpn, kd_a);
        kd_StrBuilder_deinit(kd_sbpn, kd_a);
        kd_Em_line(kd_self, kd_a, kd_spn);
        return (true);
    }
    if ((((*(kd_self)).kd_is_test && (kd_k == kd_ND_CALL)) && kd_str_eq(kd_Em_xname(kd_self, kd_n), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"expect", .len = 6 })))) {
        int32_t kd_earg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        kd_slice_uint8_t kd_ecs = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"0", .len = 1 });
        if ((kd_earg >= 0)) {
            kd_ecs = kd_Em_emit_expr(kd_self, kd_a, kd_earg);
        }
        kd_struct_StrBuilder kd_esb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_esb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"if (!(", .len = 6 }));
        kd_StrBuilder_append((&(kd_esb)), kd_a, kd_ecs);
        kd_StrBuilder_append((&(kd_esb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")) {", .len = 4 }));
        kd_slice_uint8_t kd_esl = kd_StrBuilder_build(kd_esb, kd_a);
        kd_StrBuilder_deinit(kd_esb, kd_a);
        kd_Em_line(kd_self, kd_a, kd_esl);
        {
            int64_t *__kd_pl0 = (&((*(kd_self)).kd_indent));
            *__kd_pl0 = *__kd_pl0 + (1);
        }
        kd_Em_flush_all(kd_self, kd_a, false);
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"return 1;", .len = 9 }));
        {
            int64_t *__kd_pl1 = (&((*(kd_self)).kd_indent));
            *__kd_pl1 = *__kd_pl1 - (1);
        }
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"}", .len = 1 }));
        return (false);
    }
    kd_slice_uint8_t kd_es2 = kd_Em_emit_expr(kd_self, kd_a, kd_n);
    kd_struct_StrBuilder kd_sb2 = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb2)), kd_a, kd_es2);
    kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
    kd_slice_uint8_t kd_s2 = kd_StrBuilder_build(kd_sb2, kd_a);
    kd_StrBuilder_deinit(kd_sb2, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s2);
    return (false);
}

bool kd_Em_emit_block(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_block, bool kd_is_loop, int32_t kd_cont) {
    {
        int64_t *__kd_pl0 = (&((*(kd_self)).kd_indent));
        *__kd_pl0 = *__kd_pl0 + (1);
    }
    kd_Em_push_scope(kd_self, kd_a, kd_is_loop, kd_cont, (0 - 1));
    bool kd_diverged = false;
    int32_t kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_block)))).kd_a;
    while ((kd_cur >= 0)) {
        kd_diverged = kd_Em_emit_stmt(kd_self, kd_a, kd_cur);
        if (kd_diverged) {
            break;
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_cur)))).kd_next;
    }
    if ((!kd_diverged)) {
        kd_Em_flush_current(kd_self, kd_a);
    }
    uintptr_t kd_top = ((*(kd_self)).kd_sc_len - 1);
    if ((kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_top)).kd_is_loop) {
        bool kd_has_lbl = ((kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_top)).kd_llen > 0);
        if (kd_has_lbl) {
            kd_struct_StrBuilder kd_sbl = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sbl)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"__kd_cont_", .len = 10 }));
            kd_StrBuilder_append((&(kd_sbl)), kd_a, (( ((kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_top)).kd_loff) < 0 || (((kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_top)).kd_loff + (kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_top)).kd_llen)) < ((kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_top)).kd_loff) || (((kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_top)).kd_loff + (kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_top)).kd_llen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_top)).kd_loff), .len = (((kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_top)).kd_loff + (kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_top)).kd_llen)) - ((kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_top)).kd_loff) }));
            kd_StrBuilder_append_byte((&(kd_sbl)), kd_a, 95);
            kd_StrBuilder_append_i64((&(kd_sbl)), kd_a, (kd_slice_struct_EmScope_get((*(kd_self)).kd_scopes, kd_top)).kd_lblid);
            kd_StrBuilder_append((&(kd_sbl)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)":;", .len = 2 }));
            kd_slice_uint8_t kd_sl = kd_StrBuilder_build(kd_sbl, kd_a);
            kd_StrBuilder_deinit(kd_sbl, kd_a);
            kd_Em_line(kd_self, kd_a, kd_sl);
        }
        if (((!kd_diverged) || kd_has_lbl)) {
            kd_Em_emit_loop_cont(kd_self, kd_a, kd_top);
        }
    }
    kd_Em_pop_scope(kd_self);
    {
        int64_t *__kd_pl1 = (&((*(kd_self)).kd_indent));
        *__kd_pl1 = *__kd_pl1 - (1);
    }
    return (kd_diverged);
}

bool kd_Em_emit_union_switch(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n, int64_t kd_ucode) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    kd_slice_uint8_t kd_scrut = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"switch ((", .len = 9 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_scrut);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)").tag) {", .len = 8 }));
    kd_slice_uint8_t kd_hl = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    kd_Em_line(kd_self, kd_a, kd_hl);
    {
        int64_t *__kd_pl0 = (&((*(kd_self)).kd_indent));
        *__kd_pl0 = *__kd_pl0 + (1);
    }
    bool kd_all_diverge = true;
    int32_t kd_arm = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
    while ((kd_arm >= 0)) {
        uintptr_t kd_au = ((uintptr_t)(kd_arm));
        int64_t kd_total = 0;
        int32_t kd_lc0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_a;
        while ((kd_lc0 >= 0)) {
            kd_total = kd_total + (1);
            kd_lc0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_lc0)))).kd_next;
        }
        int64_t kd_vidx = (0 - 1);
        int64_t kd_li = 0;
        int32_t kd_lc = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_a;
        while ((kd_lc >= 0)) {
            uintptr_t kd_lu = ((uintptr_t)(kd_lc));
            kd_slice_uint8_t kd_cidx = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"0", .len = 1 });
            if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_lu)).kd_kind == kd_ND_ENUMLIT)) {
                int64_t kd_lvi = kd_Em_un_var_index(kd_self, kd_ucode, kd_Em_xname(kd_self, kd_lc));
                if ((kd_lvi >= 0)) {
                    if ((kd_vidx < 0)) {
                        kd_vidx = kd_lvi;
                    }
                    kd_struct_StrBuilder kd_sbi = kd_StrBuilder_init(kd_a);
                    kd_StrBuilder_append_i64((&(kd_sbi)), kd_a, kd_lvi);
                    kd_cidx = kd_StrBuilder_build(kd_sbi, kd_a);
                    kd_StrBuilder_deinit(kd_sbi, kd_a);
                } else {
                    kd_cidx = kd_Em_emit_expr(kd_self, kd_a, kd_lc);
                }
            } else {
                kd_cidx = kd_Em_emit_expr(kd_self, kd_a, kd_lc);
            }
            kd_struct_StrBuilder kd_sbc = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sbc)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"case ", .len = 5 }));
            kd_StrBuilder_append((&(kd_sbc)), kd_a, kd_cidx);
            kd_StrBuilder_append((&(kd_sbc)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)":", .len = 1 }));
            if (((kd_li + 1) == kd_total)) {
                kd_StrBuilder_append((&(kd_sbc)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" {", .len = 2 }));
            }
            kd_slice_uint8_t kd_slc2 = kd_StrBuilder_build(kd_sbc, kd_a);
            kd_StrBuilder_deinit(kd_sbc, kd_a);
            kd_Em_line(kd_self, kd_a, kd_slc2);
            kd_li = kd_li + (1);
            kd_lc = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_lu)).kd_next;
        }
        if ((kd_total == 0)) {
            kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"{", .len = 1 }));
        }
        int64_t kd_capty = kd_ET_NONE;
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_flags & kd_F_CAP) != 0)) {
            int64_t kd_pt2 = kd_ET_VOID;
            if ((kd_vidx >= 0)) {
                kd_pt2 = kd_Em_un_payload(kd_self, kd_ucode, kd_vidx);
            }
            kd_capty = kd_pt2;
            kd_slice_uint8_t kd_vn2 = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"", .len = 0 });
            if ((kd_vidx >= 0)) {
                kd_vn2 = kd_Em_un_var_name(kd_self, kd_ucode, kd_vidx);
            }
            {
                int64_t *__kd_pl1 = (&((*(kd_self)).kd_indent));
                *__kd_pl1 = *__kd_pl1 + (1);
            }
            kd_struct_StrBuilder kd_sbcap = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sbcap)), kd_a, kd_Em_cty_of(kd_self, kd_a, kd_pt2));
            kd_StrBuilder_append((&(kd_sbcap)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" kd_", .len = 4 }));
            kd_StrBuilder_append((&(kd_sbcap)), kd_a, (( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_xoff) }));
            kd_StrBuilder_append((&(kd_sbcap)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = (", .len = 4 }));
            kd_StrBuilder_append((&(kd_sbcap)), kd_a, kd_scrut);
            kd_StrBuilder_append((&(kd_sbcap)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)").data.kd_", .len = 10 }));
            kd_StrBuilder_append((&(kd_sbcap)), kd_a, kd_vn2);
            kd_StrBuilder_append((&(kd_sbcap)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
            kd_slice_uint8_t kd_scap = kd_StrBuilder_build(kd_sbcap, kd_a);
            kd_StrBuilder_deinit(kd_sbcap, kd_a);
            kd_Em_line(kd_self, kd_a, kd_scap);
            {
                int64_t *__kd_pl2 = (&((*(kd_self)).kd_indent));
                *__kd_pl2 = *__kd_pl2 - (1);
            }
        }
        kd_Em_push_scope(kd_self, kd_a, false, (0 - 1), (0 - 1));
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_flags & kd_F_CAP) != 0)) {
            kd_Em_push_vt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_xlen, kd_capty);
        }
        bool kd_d = kd_Em_emit_block(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_c, false, (0 - 1));
        kd_Em_pop_scope(kd_self);
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"} break;", .len = 8 }));
        if ((!kd_d)) {
            kd_all_diverge = false;
        }
        kd_arm = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_next;
    }
    if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c >= 0)) {
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"default: {", .len = 10 }));
        bool kd_d2 = kd_Em_emit_block(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c, false, (0 - 1));
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"} break;", .len = 8 }));
        if ((!kd_d2)) {
            kd_all_diverge = false;
        }
    }
    {
        int64_t *__kd_pl3 = (&((*(kd_self)).kd_indent));
        *__kd_pl3 = *__kd_pl3 - (1);
    }
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"}", .len = 1 }));
    return (kd_all_diverge);
}

bool kd_Em_emit_switch(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n) {
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    int64_t kd_scrut_ty = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
    if (kd_et_is_union(kd_scrut_ty)) {
        return (kd_Em_emit_union_switch(kd_self, kd_a, kd_n, kd_scrut_ty));
    }
    kd_slice_uint8_t kd_scrut = kd_Em_emit_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"switch (", .len = 8 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_scrut);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)") {", .len = 3 }));
    kd_slice_uint8_t kd_hl = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    kd_Em_line(kd_self, kd_a, kd_hl);
    {
        int64_t *__kd_pl0 = (&((*(kd_self)).kd_indent));
        *__kd_pl0 = *__kd_pl0 + (1);
    }
    bool kd_all_diverge = true;
    int32_t kd_arm = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
    while ((kd_arm >= 0)) {
        uintptr_t kd_au = ((uintptr_t)(kd_arm));
        int64_t kd_total = 0;
        int32_t kd_lc0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_a;
        while ((kd_lc0 >= 0)) {
            kd_total = kd_total + (1);
            kd_lc0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_lc0)))).kd_next;
        }
        int32_t kd_rc0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_b;
        while ((kd_rc0 >= 0)) {
            kd_total = kd_total + (1);
            kd_rc0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_rc0)))).kd_next;
        }
        int64_t kd_i = 0;
        int32_t kd_lcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_a;
        while ((kd_lcur >= 0)) {
            kd_slice_uint8_t kd_lc = kd_Em_emit_switch_label(kd_self, kd_a, kd_lcur, kd_scrut_ty);
            kd_struct_StrBuilder kd_lsb = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_lsb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"case ", .len = 5 }));
            kd_StrBuilder_append((&(kd_lsb)), kd_a, kd_lc);
            kd_StrBuilder_append((&(kd_lsb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)":", .len = 1 }));
            if (((kd_i + 1) >= kd_total)) {
                kd_StrBuilder_append((&(kd_lsb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" {", .len = 2 }));
            }
            kd_slice_uint8_t kd_ll = kd_StrBuilder_build(kd_lsb, kd_a);
            kd_StrBuilder_deinit(kd_lsb, kd_a);
            kd_Em_line(kd_self, kd_a, kd_ll);
            kd_i = kd_i + (1);
            kd_lcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_lcur)))).kd_next;
        }
        int32_t kd_rcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_b;
        while ((kd_rcur >= 0)) {
            uintptr_t kd_ru = ((uintptr_t)(kd_rcur));
            kd_struct_StrBuilder kd_rsb = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_rsb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"case ", .len = 5 }));
            kd_StrBuilder_append_i64((&(kd_rsb)), kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ru)).kd_val);
            kd_StrBuilder_append((&(kd_rsb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" ... ", .len = 5 }));
            kd_StrBuilder_append_i64((&(kd_rsb)), kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ru)).kd_val2);
            kd_StrBuilder_append((&(kd_rsb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)":", .len = 1 }));
            if (((kd_i + 1) >= kd_total)) {
                kd_StrBuilder_append((&(kd_rsb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" {", .len = 2 }));
            }
            kd_slice_uint8_t kd_rl = kd_StrBuilder_build(kd_rsb, kd_a);
            kd_StrBuilder_deinit(kd_rsb, kd_a);
            kd_Em_line(kd_self, kd_a, kd_rl);
            kd_i = kd_i + (1);
            kd_rcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_ru)).kd_next;
        }
        if ((kd_total == 0)) {
            kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"{", .len = 1 }));
        }
        bool kd_d = kd_Em_emit_block(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_c, false, (0 - 1));
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"} break;", .len = 8 }));
        kd_all_diverge = (kd_all_diverge && kd_d);
        kd_arm = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_next;
    }
    if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c >= 0)) {
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"default: {", .len = 10 }));
        bool kd_d2 = kd_Em_emit_block(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c, false, (0 - 1));
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"} break;", .len = 8 }));
        kd_all_diverge = (kd_all_diverge && kd_d2);
    }
    {
        int64_t *__kd_pl1 = (&((*(kd_self)).kd_indent));
        *__kd_pl1 = *__kd_pl1 - (1);
    }
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"}", .len = 1 }));
    bool kd_total_sw = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c >= 0) || kd_et_is_enum(kd_scrut_ty));
    return ((kd_total_sw && kd_all_diverge));
}

kd_slice_uint8_t kd_Em_emit_switch_label(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_label, int64_t kd_scrut_ty) {
    uintptr_t kd_lu = ((uintptr_t)(kd_label));
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_lu)).kd_kind == kd_ND_ENUMLIT) && kd_et_is_enum(kd_scrut_ty))) {
        kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_en_c_name(kd_self, kd_a, kd_scrut_ty));
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_", .len = 1 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_xname(kd_self, kd_label));
        kd_slice_uint8_t kd_out = kd_StrBuilder_build(kd_sb, kd_a);
        kd_StrBuilder_deinit(kd_sb, kd_a);
        return (kd_out);
    }
    return (kd_Em_emit_expr(kd_self, kd_a, kd_label));
}

void kd_Em_put_params(kd_struct_Em* kd_self, kd_allocator kd_a, kd_struct_StrBuilder* kd_sb, int32_t kd_fnode) {
    int32_t kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_fnode)))).kd_a;
    bool kd_printed = false;
    while ((kd_p >= 0)) {
        uintptr_t kd_pu = ((uintptr_t)(kd_p));
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_flags & kd_F_COMPTIME) != 0)) {
            kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_next;
            continue;
        }
        if (kd_printed) {
            kd_StrBuilder_append(kd_sb, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)", ", .len = 2 }));
        }
        kd_printed = true;
        kd_StrBuilder_append(kd_sb, kd_a, kd_Em_cty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_a));
        kd_StrBuilder_append(kd_sb, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" kd_", .len = 4 }));
        kd_StrBuilder_append(kd_sb, kd_a, (( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff) }));
        kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_next;
    }
    if ((!kd_printed)) {
        kd_StrBuilder_append(kd_sb, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"void", .len = 4 }));
    }
}

void kd_Em_emit_func(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_fnode) {
    kd_Em_emit_func_named(kd_self, kd_a, kd_fnode, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"", .len = 0 }), kd_Em_xname(kd_self, kd_fnode));
}

void kd_Em_emit_func_named(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_fnode, kd_slice_uint8_t kd_prefix, kd_slice_uint8_t kd_fname) {
    uintptr_t kd_u = ((uintptr_t)(kd_fnode));
    ((*(kd_self)).kd_sc_len) = (0);
    ((*(kd_self)).kd_df_len) = (0);
    ((*(kd_self)).kd_vt_len) = (0);
    ((*(kd_self)).kd_str_count) = (0);
    ((*(kd_self)).kd_idx_count) = (0);
    ((*(kd_self)).kd_for_count) = (0);
    ((*(kd_self)).kd_if_count) = (0);
    ((*(kd_self)).kd_try_count) = (0);
    ((*(kd_self)).kd_catch_count) = (0);
    ((*(kd_self)).kd_cur_ret) = (kd_Em_resolve_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b));
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_cty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b));
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" kd_", .len = 4 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_prefix);
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_fname);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(", .len = 1 }));
    kd_Em_put_params(kd_self, kd_a, (&(kd_sb)), kd_fnode);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)") {", .len = 3 }));
    kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s);
    kd_Em_push_scope(kd_self, kd_a, false, (0 - 1), (0 - 1));
    int32_t kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
    while ((kd_p >= 0)) {
        uintptr_t kd_pu = ((uintptr_t)(kd_p));
        if (((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_flags & kd_F_COMPTIME) != 0) && kd_es_ty_is_type_kw((*(kd_self)).kd_src, (*(kd_self)).kd_nodes, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_a))) {
            kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_next;
            continue;
        }
        kd_Em_push_vt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_xlen, kd_Em_resolve_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_a));
        kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu)).kd_next;
    }
    {
        int64_t *__kd_pl0 = (&((*(kd_self)).kd_indent));
        *__kd_pl0 = *__kd_pl0 + (1);
    }
    bool kd_diverged = false;
    int32_t kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c)))).kd_a;
    while ((kd_cur >= 0)) {
        kd_diverged = kd_Em_emit_stmt(kd_self, kd_a, kd_cur);
        if (kd_diverged) {
            break;
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_cur)))).kd_next;
    }
    if ((!kd_diverged)) {
        kd_Em_flush_current(kd_self, kd_a);
    }
    kd_Em_pop_scope(kd_self);
    {
        int64_t *__kd_pl1 = (&((*(kd_self)).kd_indent));
        *__kd_pl1 = *__kd_pl1 - (1);
    }
    if ((((!kd_diverged) && kd_et_is_erru((*(kd_self)).kd_cur_ret)) && (kd_Em_eu_payload_of(kd_self, (*(kd_self)).kd_cur_ret) == kd_ET_VOID))) {
        kd_struct_StrBuilder kd_sbv2 = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sbv2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"return ((", .len = 9 }));
        kd_StrBuilder_append((&(kd_sbv2)), kd_a, kd_Em_eu_c_name(kd_self, kd_a, (*(kd_self)).kd_cur_ret));
        kd_StrBuilder_append((&(kd_sbv2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"){ .err = 0 });", .len = 15 }));
        kd_slice_uint8_t kd_sv2 = kd_StrBuilder_build(kd_sbv2, kd_a);
        kd_StrBuilder_deinit(kd_sbv2, kd_a);
        kd_Em_line(kd_self, kd_a, kd_sv2);
    }
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"}", .len = 1 }));
}

void kd_Em_collect_calls_expr(kd_struct_Em* kd_self, kd_allocator kd_a, kd_struct_PendList* kd_pend, kd_struct_PendList* kd_pendm, int32_t kd_n) {
    if ((kd_n < 0)) {
        return;
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    if ((kd_k == kd_ND_CALL)) {
        kd_PendList_push(kd_pend, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen);
        int32_t kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        while ((kd_cur >= 0)) {
            kd_Em_collect_calls_expr(kd_self, kd_a, kd_pend, kd_pendm, kd_cur);
            kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_cur)))).kd_next;
        }
        return;
    }
    if ((((((((kd_k == kd_ND_UNARY) || (kd_k == kd_ND_COMPTIME)) || (kd_k == kd_ND_FIELD)) || (kd_k == kd_ND_UNWRAP)) || (kd_k == kd_ND_TRY)) || (kd_k == kd_ND_ADDROF)) || (kd_k == kd_ND_DEREF))) {
        kd_Em_collect_calls_expr(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if (((((kd_k == kd_ND_BIN) || (kd_k == kd_ND_INDEX)) || (kd_k == kd_ND_ORELSE)) || (kd_k == kd_ND_CATCH))) {
        kd_Em_collect_calls_expr(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Em_collect_calls_expr(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        return;
    }
    if ((kd_k == kd_ND_SLICEX)) {
        kd_Em_collect_calls_expr(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Em_collect_calls_expr(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        kd_Em_collect_calls_expr(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
        return;
    }
    if ((kd_k == kd_ND_ALIT)) {
        int32_t kd_alc = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
        while ((kd_alc >= 0)) {
            kd_Em_collect_calls_expr(kd_self, kd_a, kd_pend, kd_pendm, kd_alc);
            kd_alc = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_alc)))).kd_next;
        }
        return;
    }
    if ((kd_k == kd_ND_SLIT)) {
        int32_t kd_fcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        while ((kd_fcur >= 0)) {
            kd_Em_collect_calls_expr(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_fcur)))).kd_a);
            kd_fcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_fcur)))).kd_next;
        }
        return;
    }
    if ((kd_k == kd_ND_MCALL)) {
        kd_PendList_push(kd_pendm, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen);
        kd_Em_collect_calls_expr(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        int32_t kd_mcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
        while ((kd_mcur >= 0)) {
            kd_Em_collect_calls_expr(kd_self, kd_a, kd_pend, kd_pendm, kd_mcur);
            kd_mcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_mcur)))).kd_next;
        }
        return;
    }
    if ((kd_k == kd_ND_BUILTIN)) {
        int32_t kd_bcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        while ((kd_bcur >= 0)) {
            kd_Em_collect_calls_expr(kd_self, kd_a, kd_pend, kd_pendm, kd_bcur);
            kd_bcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_bcur)))).kd_next;
        }
        return;
    }
    if ((kd_k == kd_ND_STRUCTTYPE)) {
        int32_t kd_stm = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
        while ((kd_stm >= 0)) {
            kd_Em_collect_calls_block(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_stm)))).kd_c);
            kd_stm = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_stm)))).kd_next;
        }
        return;
    }
}

void kd_Em_collect_calls_block(kd_struct_Em* kd_self, kd_allocator kd_a, kd_struct_PendList* kd_pend, kd_struct_PendList* kd_pendm, int32_t kd_block) {
    if ((kd_block < 0)) {
        return;
    }
    int32_t kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_block)))).kd_a;
    while ((kd_cur >= 0)) {
        kd_Em_collect_calls_stmt(kd_self, kd_a, kd_pend, kd_pendm, kd_cur);
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_cur)))).kd_next;
    }
}

void kd_Em_collect_calls_stmt(kd_struct_Em* kd_self, kd_allocator kd_a, kd_struct_PendList* kd_pend, kd_struct_PendList* kd_pendm, int32_t kd_n) {
    if ((kd_n < 0)) {
        return;
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    if (((kd_k == kd_ND_LET) || (kd_k == kd_ND_ASSIGN))) {
        int32_t kd_v = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
        if ((kd_k == kd_ND_ASSIGN)) {
            kd_v = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        }
        kd_Em_collect_calls_expr(kd_self, kd_a, kd_pend, kd_pendm, kd_v);
        return;
    }
    if ((kd_k == kd_ND_PASSIGN)) {
        kd_Em_collect_calls_expr(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Em_collect_calls_expr(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        return;
    }
    if ((kd_k == kd_ND_RETURN)) {
        kd_Em_collect_calls_expr(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_IF)) {
        kd_Em_collect_calls_expr(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Em_collect_calls_block(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        kd_Em_collect_calls_stmt(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
        return;
    }
    if ((kd_k == kd_ND_WHILE)) {
        kd_Em_collect_calls_expr(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Em_collect_calls_stmt(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        kd_Em_collect_calls_block(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
        return;
    }
    if ((kd_k == kd_ND_FOR)) {
        kd_Em_collect_calls_expr(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Em_collect_calls_block(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        return;
    }
    if (((kd_k == kd_ND_DEFER) || (kd_k == kd_ND_ERRDEFER))) {
        kd_Em_collect_calls_stmt(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_BLOCK)) {
        kd_Em_collect_calls_block(kd_self, kd_a, kd_pend, kd_pendm, kd_n);
        return;
    }
    if ((kd_k == kd_ND_SWITCH)) {
        kd_Em_collect_calls_expr(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        int32_t kd_sw = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
        while ((kd_sw >= 0)) {
            uintptr_t kd_swu = ((uintptr_t)(kd_sw));
            int32_t kd_swl = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_swu)).kd_a;
            while ((kd_swl >= 0)) {
                kd_Em_collect_calls_expr(kd_self, kd_a, kd_pend, kd_pendm, kd_swl);
                kd_swl = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_swl)))).kd_next;
            }
            kd_Em_collect_calls_block(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_swu)).kd_c);
            kd_sw = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_swu)).kd_next;
        }
        kd_Em_collect_calls_block(kd_self, kd_a, kd_pend, kd_pendm, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
        return;
    }
    if (((kd_k == kd_ND_BREAK) || (kd_k == kd_ND_CONTINUE))) {
        return;
    }
    kd_Em_collect_calls_expr(kd_self, kd_a, kd_pend, kd_pendm, kd_n);
}

bool kd_Em_bu_name_hits(kd_struct_Em* kd_self, int32_t kd_n, int64_t kd_which) {
    kd_slice_uint8_t kd_bn = kd_Em_xname(kd_self, kd_n);
    if ((kd_which == 1)) {
        return (kd_str_eq(kd_bn, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"panic", .len = 5 })));
    }
    if ((kd_which == 2)) {
        return ((kd_str_eq(kd_bn, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"readFile", .len = 8 })) || kd_str_eq(kd_bn, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"readLine", .len = 8 }))));
    }
    if ((kd_which == 3)) {
        return ((kd_str_eq(kd_bn, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"writeFile", .len = 9 })) || kd_str_eq(kd_bn, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"appendFile", .len = 10 }))));
    }
    if ((kd_which == 4)) {
        return ((kd_str_eq(kd_bn, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"argc", .len = 4 })) || kd_str_eq(kd_bn, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"arg", .len = 3 }))));
    }
    return (kd_str_eq(kd_bn, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"arg", .len = 3 })));
}

bool kd_Em_bu_scan_expr(kd_struct_Em* kd_self, int32_t kd_n, int64_t kd_which) {
    if ((kd_n < 0)) {
        return (false);
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    if (((kd_k == kd_ND_BUILTIN) && kd_Em_bu_name_hits(kd_self, kd_n, kd_which))) {
        return (true);
    }
    if ((((((kd_k == kd_ND_CALL) || (kd_k == kd_ND_BUILTIN)) || (kd_k == kd_ND_ALIT)) || (kd_k == kd_ND_MCALL)) || (kd_k == kd_ND_SLIT))) {
        int32_t kd_c0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        if (((kd_k == kd_ND_ALIT) || (kd_k == kd_ND_MCALL))) {
            kd_c0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
        }
        if ((kd_k == kd_ND_MCALL)) {
            if (kd_Em_bu_scan_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, kd_which)) {
                return (true);
            }
        }
        if ((kd_k == kd_ND_SLIT)) {
            int32_t kd_fcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            while ((kd_fcur >= 0)) {
                if (kd_Em_bu_scan_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_fcur)))).kd_a, kd_which)) {
                    return (true);
                }
                kd_fcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_fcur)))).kd_next;
            }
            return (false);
        }
        int32_t kd_cc = kd_c0;
        while ((kd_cc >= 0)) {
            if (kd_Em_bu_scan_expr(kd_self, kd_cc, kd_which)) {
                return (true);
            }
            kd_cc = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_cc)))).kd_next;
        }
        return (false);
    }
    if ((((((((kd_k == kd_ND_UNARY) || (kd_k == kd_ND_COMPTIME)) || (kd_k == kd_ND_FIELD)) || (kd_k == kd_ND_UNWRAP)) || (kd_k == kd_ND_TRY)) || (kd_k == kd_ND_ADDROF)) || (kd_k == kd_ND_DEREF))) {
        return (kd_Em_bu_scan_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, kd_which));
    }
    if (((((kd_k == kd_ND_BIN) || (kd_k == kd_ND_INDEX)) || (kd_k == kd_ND_ORELSE)) || (kd_k == kd_ND_CATCH))) {
        if (kd_Em_bu_scan_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, kd_which)) {
            return (true);
        }
        return (kd_Em_bu_scan_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b, kd_which));
    }
    if ((kd_k == kd_ND_SLICEX)) {
        if (kd_Em_bu_scan_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, kd_which)) {
            return (true);
        }
        if (kd_Em_bu_scan_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b, kd_which)) {
            return (true);
        }
        return (kd_Em_bu_scan_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c, kd_which));
    }
    if ((kd_k == kd_ND_STRUCTTYPE)) {
        int32_t kd_stm = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
        while ((kd_stm >= 0)) {
            if (kd_Em_bu_scan_block(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_stm)))).kd_c, kd_which)) {
                return (true);
            }
            kd_stm = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_stm)))).kd_next;
        }
        return (false);
    }
    return (false);
}

bool kd_Em_bu_scan_block(kd_struct_Em* kd_self, int32_t kd_block, int64_t kd_which) {
    if ((kd_block < 0)) {
        return (false);
    }
    int32_t kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_block)))).kd_a;
    while ((kd_cur >= 0)) {
        if (kd_Em_bu_scan_stmt(kd_self, kd_cur, kd_which)) {
            return (true);
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_cur)))).kd_next;
    }
    return (false);
}

bool kd_Em_bu_scan_stmt(kd_struct_Em* kd_self, int32_t kd_n, int64_t kd_which) {
    if ((kd_n < 0)) {
        return (false);
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    if ((kd_k == kd_ND_LET)) {
        return (kd_Em_bu_scan_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b, kd_which));
    }
    if ((kd_k == kd_ND_ASSIGN)) {
        return (kd_Em_bu_scan_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, kd_which));
    }
    if ((kd_k == kd_ND_PASSIGN)) {
        if (kd_Em_bu_scan_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, kd_which)) {
            return (true);
        }
        return (kd_Em_bu_scan_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b, kd_which));
    }
    if ((kd_k == kd_ND_RETURN)) {
        return (kd_Em_bu_scan_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, kd_which));
    }
    if ((kd_k == kd_ND_IF)) {
        if (kd_Em_bu_scan_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, kd_which)) {
            return (true);
        }
        if (kd_Em_bu_scan_block(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b, kd_which)) {
            return (true);
        }
        return (kd_Em_bu_scan_stmt(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c, kd_which));
    }
    if ((kd_k == kd_ND_WHILE)) {
        if (kd_Em_bu_scan_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, kd_which)) {
            return (true);
        }
        if (kd_Em_bu_scan_stmt(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b, kd_which)) {
            return (true);
        }
        return (kd_Em_bu_scan_block(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c, kd_which));
    }
    if ((kd_k == kd_ND_FOR)) {
        if (kd_Em_bu_scan_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, kd_which)) {
            return (true);
        }
        return (kd_Em_bu_scan_block(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b, kd_which));
    }
    if (((kd_k == kd_ND_DEFER) || (kd_k == kd_ND_ERRDEFER))) {
        return (kd_Em_bu_scan_stmt(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, kd_which));
    }
    if ((kd_k == kd_ND_BLOCK)) {
        return (kd_Em_bu_scan_block(kd_self, kd_n, kd_which));
    }
    if ((kd_k == kd_ND_SWITCH)) {
        if (kd_Em_bu_scan_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, kd_which)) {
            return (true);
        }
        int32_t kd_arm = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
        while ((kd_arm >= 0)) {
            uintptr_t kd_au = ((uintptr_t)(kd_arm));
            int32_t kd_lab = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_a;
            while ((kd_lab >= 0)) {
                if (kd_Em_bu_scan_expr(kd_self, kd_lab, kd_which)) {
                    return (true);
                }
                kd_lab = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_lab)))).kd_next;
            }
            if (kd_Em_bu_scan_block(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_c, kd_which)) {
                return (true);
            }
            kd_arm = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_au)).kd_next;
        }
        return (kd_Em_bu_scan_block(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c, kd_which));
    }
    if (((kd_k == kd_ND_BREAK) || (kd_k == kd_ND_CONTINUE))) {
        return (false);
    }
    return (kd_Em_bu_scan_expr(kd_self, kd_n, kd_which));
}

bool kd_Em_bu_uses(kd_struct_Em* kd_self, int64_t kd_which) {
    int32_t kd_cur = (*(kd_self)).kd_root;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u = ((uintptr_t)(kd_cur));
        uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
        bool kd_hit = false;
        if ((kd_k == kd_ND_FN)) {
            kd_hit = kd_Em_bu_scan_block(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c, kd_which);
        } else if ((kd_k == kd_ND_CONST)) {
            kd_hit = kd_Em_bu_scan_expr(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b, kd_which);
        } else if ((kd_k == kd_ND_TEST)) {
            kd_hit = kd_Em_bu_scan_block(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a, kd_which);
        } else if ((kd_k == kd_ND_STRUCT)) {
            int32_t kd_m = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
            while (((kd_m >= 0) && (!kd_hit))) {
                kd_hit = kd_Em_bu_scan_block(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_m)))).kd_c, kd_which);
                kd_m = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_m)))).kd_next;
            }
        }
        if (kd_hit) {
            return (true);
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_next;
    }
    return (false);
}

kd_slice_uint8_t kd_Em_et_source_name(kd_struct_Em* kd_self, int64_t kd_t) {
    if ((kd_t == kd_ET_I8)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"i8", .len = 2 }));
    }
    if ((kd_t == kd_ET_I16)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"i16", .len = 3 }));
    }
    if ((kd_t == kd_ET_I32)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"i32", .len = 3 }));
    }
    if ((kd_t == kd_ET_I64)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"i64", .len = 3 }));
    }
    if ((kd_t == kd_ET_U8)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"u8", .len = 2 }));
    }
    if ((kd_t == kd_ET_U16)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"u16", .len = 3 }));
    }
    if ((kd_t == kd_ET_U32)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"u32", .len = 3 }));
    }
    if ((kd_t == kd_ET_U64)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"u64", .len = 3 }));
    }
    if ((kd_t == kd_ET_USIZE)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"usize", .len = 5 }));
    }
    if ((kd_t == kd_ET_F64)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"f64", .len = 3 }));
    }
    if ((kd_t == kd_ET_BOOL)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"bool", .len = 4 }));
    }
    if ((kd_t == kd_ET_VOID)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"void", .len = 4 }));
    }
    if ((kd_t == kd_ET_ALLOC)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"Allocator", .len = 9 }));
    }
    if (kd_et_is_struct(kd_t)) {
        return (kd_Em_st_name_of(kd_self, kd_t));
    }
    if (kd_et_is_enum(kd_t)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"enum", .len = 4 }));
    }
    if (kd_et_is_union(kd_t)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"union", .len = 5 }));
    }
    if (kd_et_is_slice(kd_t)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"slice", .len = 5 }));
    }
    if (kd_et_is_arr(kd_t)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"array", .len = 5 }));
    }
    if (kd_et_is_opt(kd_t)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"optional", .len = 8 }));
    }
    if (kd_et_is_erru(kd_t)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"error union", .len = 11 }));
    }
    if (kd_et_is_ptr(kd_t)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"pointer", .len = 7 }));
    }
    return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"void", .len = 4 }));
}

void kd_Em_compute_live(kd_struct_Em* kd_self, kd_allocator kd_a) {
    kd_struct_PendList kd_pend = kd_PendList_init(kd_a);
    kd_struct_PendList kd_pendm = kd_PendList_init(kd_a);
    kd_struct_PendList kd_done = kd_PendList_init(kd_a);
    kd_struct_PendList kd_donem = kd_PendList_init(kd_a);
    if ((*(kd_self)).kd_is_test) {
        bool kd_any_test = false;
        int32_t kd_tcur = (*(kd_self)).kd_root;
        while ((kd_tcur >= 0)) {
            uintptr_t kd_tu = ((uintptr_t)(kd_tcur));
            if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_tu)).kd_kind == kd_ND_TEST)) {
                kd_any_test = true;
                kd_Em_collect_calls_block(kd_self, kd_a, (&(kd_pend)), (&(kd_pendm)), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_tu)).kd_a);
            }
            kd_tcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_tu)).kd_next;
        }
        if ((!kd_any_test)) {
            uintptr_t kd_fi = 0;
            while ((kd_fi < (*(kd_self)).kd_fn_len)) {
                (kd_slice_struct_FnSig_at((*(kd_self)).kd_fns, kd_fi)->kd_live) = (true);
                kd_fi = kd_fi + (1);
            }
            uintptr_t kd_mj = 0;
            while ((kd_mj < (*(kd_self)).kd_mt_count)) {
                { int64_t __kd_idx0 = (kd_mj); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= ((*(kd_self)).kd_mt_live).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_mt_live).ptr[__kd_idx0] = (true); }
                kd_mj = kd_mj + (1);
            }
            kd_PendList_deinit((&(kd_pend)), kd_a);
            kd_PendList_deinit((&(kd_pendm)), kd_a);
            kd_PendList_deinit((&(kd_done)), kd_a);
            kd_PendList_deinit((&(kd_donem)), kd_a);
            return;
        }
    } else {
        kd_PendList_push((&(kd_pend)), kd_a, 0, 0);
    }
    uintptr_t kd_gseed = 0;
    while ((kd_gseed < (*(kd_self)).kd_gf_count)) {
        uintptr_t kd_gnu = ((uintptr_t)(kd_slice_int32_t_get((*(kd_self)).kd_gf_node, kd_gseed)));
        kd_Em_collect_calls_block(kd_self, kd_a, (&(kd_pend)), (&(kd_pendm)), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_gnu)).kd_c);
        kd_gseed = kd_gseed + (1);
    }
    uintptr_t kd_tseed = 0;
    while ((kd_tseed < (*(kd_self)).kd_tc_count)) {
        bool kd_any_inst = false;
        uintptr_t kd_sic = 0;
        while ((kd_sic < (*(kd_self)).kd_si_count)) {
            if ((kd_slice_int64_t_get((*(kd_self)).kd_si_tc, kd_sic) == ((int64_t)(kd_tseed)))) {
                kd_any_inst = true;
            }
            kd_sic = kd_sic + (1);
        }
        if (kd_any_inst) {
            uintptr_t kd_tnu = ((uintptr_t)(kd_slice_int32_t_get((*(kd_self)).kd_tc_node, kd_tseed)));
            kd_Em_collect_calls_block(kd_self, kd_a, (&(kd_pend)), (&(kd_pendm)), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_tnu)).kd_c);
        }
        kd_tseed = kd_tseed + (1);
    }
    while ((((kd_pend).kd_len > 0) || ((kd_pendm).kd_len > 0))) {
        if (((kd_pend).kd_len > 0)) {
            {
                uintptr_t *__kd_pl1 = (&((kd_pend).kd_len));
                *__kd_pl1 = *__kd_pl1 - (1);
            }
            uintptr_t kd_noff = kd_slice_uintptr_t_get((kd_pend).kd_offs, (kd_pend).kd_len);
            uintptr_t kd_nlen = kd_slice_uintptr_t_get((kd_pend).kd_lens, (kd_pend).kd_len);
            kd_slice_uint8_t kd_name = kd_Em_pend_text(kd_self, kd_noff, kd_nlen);
            if (kd_PendList_contains((&(kd_done)), (*(kd_self)).kd_src, kd_name)) {
                continue;
            }
            kd_PendList_push((&(kd_done)), kd_a, kd_noff, kd_nlen);
            uintptr_t kd_i = 0;
            while ((kd_i < (*(kd_self)).kd_fn_len)) {
                kd_slice_uint8_t kd_fname = (( ((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_off) < 0 || (((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_off + (kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_len)) < ((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_off) || (((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_off + (kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_len)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_off), .len = (((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_off + (kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_len)) - ((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_off) });
                if (kd_str_eq(kd_fname, kd_name)) {
                    (kd_slice_struct_FnSig_at((*(kd_self)).kd_fns, kd_i)->kd_live) = (true);
                    uintptr_t kd_fu = ((uintptr_t)((kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_node));
                    kd_Em_collect_calls_block(kd_self, kd_a, (&(kd_pend)), (&(kd_pendm)), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fu)).kd_c);
                }
                kd_i = kd_i + (1);
            }
        } else {
            {
                uintptr_t *__kd_pl2 = (&((kd_pendm).kd_len));
                *__kd_pl2 = *__kd_pl2 - (1);
            }
            uintptr_t kd_moff = kd_slice_uintptr_t_get((kd_pendm).kd_offs, (kd_pendm).kd_len);
            uintptr_t kd_mlen = kd_slice_uintptr_t_get((kd_pendm).kd_lens, (kd_pendm).kd_len);
            kd_slice_uint8_t kd_mname = (( (kd_moff) < 0 || ((kd_moff + kd_mlen)) < (kd_moff) || ((kd_moff + kd_mlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_moff), .len = ((kd_moff + kd_mlen)) - (kd_moff) });
            if (kd_PendList_contains((&(kd_donem)), (*(kd_self)).kd_src, kd_mname)) {
                continue;
            }
            kd_PendList_push((&(kd_donem)), kd_a, kd_moff, kd_mlen);
            uintptr_t kd_mi = 0;
            while ((kd_mi < (*(kd_self)).kd_mt_count)) {
                if ((kd_slice_int64_t_get((*(kd_self)).kd_mt_si, kd_mi) >= 0)) {
                    kd_mi = kd_mi + (1);
                    continue;
                }
                uintptr_t kd_off2 = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_mt_noff, kd_mi)));
                uintptr_t kd_len2 = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_mt_nlen, kd_mi)));
                if (kd_str_eq((( (kd_off2) < 0 || ((kd_off2 + kd_len2)) < (kd_off2) || ((kd_off2 + kd_len2)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_off2), .len = ((kd_off2 + kd_len2)) - (kd_off2) }), kd_mname)) {
                    { int64_t __kd_idx3 = (kd_mi); if (__kd_idx3 < 0 || (uint64_t)__kd_idx3 >= ((*(kd_self)).kd_mt_live).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_mt_live).ptr[__kd_idx3] = (true); }
                    uintptr_t kd_mnu = ((uintptr_t)(kd_slice_int32_t_get((*(kd_self)).kd_mt_node, kd_mi)));
                    kd_Em_collect_calls_block(kd_self, kd_a, (&(kd_pend)), (&(kd_pendm)), (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mnu)).kd_c);
                }
                kd_mi = kd_mi + (1);
            }
        }
    }
    kd_PendList_deinit((&(kd_pend)), kd_a);
    kd_PendList_deinit((&(kd_pendm)), kd_a);
    kd_PendList_deinit((&(kd_done)), kd_a);
    kd_PendList_deinit((&(kd_donem)), kd_a);
}

kd_slice_uint8_t kd_Em_pend_text(kd_struct_Em* kd_self, uintptr_t kd_off, uintptr_t kd_len) {
    if ((kd_len == 0)) {
        return (((kd_slice_uint8_t){ .ptr = (uint8_t *)"main", .len = 4 }));
    }
    return ((( (kd_off) < 0 || ((kd_off + kd_len)) < (kd_off) || ((kd_off + kd_len)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_off), .len = ((kd_off + kd_len)) - (kd_off) }));
}

void kd_Em_collect_signatures(kd_struct_Em* kd_self, kd_allocator kd_a) {
    kd_Em_pt_collect(kd_self, kd_a);
    int32_t kd_cur = (*(kd_self)).kd_root;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u = ((uintptr_t)(kd_cur));
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_FN)) {
            if (kd_Em_fn_is_ctor(kd_self, kd_cur)) {
                kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_next;
                continue;
            }
            if (kd_Em_fn_has_comptime(kd_self, kd_cur)) {
                kd_Em_push_gf(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen, kd_cur);
                kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_next;
                continue;
            }
            int64_t kd_ps = ((int64_t)((*(kd_self)).kd_fp_count));
            int64_t kd_pc = 0;
            int32_t kd_pp = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            while ((kd_pp >= 0)) {
                kd_Em_push_fp(kd_self, kd_a, kd_Em_resolve_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_pp)))).kd_a));
                kd_pc = kd_pc + (1);
                kd_pp = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_pp)))).kd_next;
            }
            kd_Em_push_fn(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen, kd_Em_resolve_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b), kd_cur, kd_ps, kd_pc);
        }
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_STRUCT)) {
            int64_t kd_scode = (kd_ET_STRUCT_BASE + ((int64_t)(kd_Em_st_index_of(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen))));
            int64_t kd_svsc = (*(kd_self)).kd_self_code;
            ((*(kd_self)).kd_self_code) = (kd_scode);
            int32_t kd_m = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
            while ((kd_m >= 0)) {
                uintptr_t kd_mu = ((uintptr_t)(kd_m));
                int64_t kd_mps = ((int64_t)((*(kd_self)).kd_fp_count));
                int64_t kd_mpc = 0;
                int32_t kd_mp = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu)).kd_a;
                while ((kd_mp >= 0)) {
                    kd_Em_push_fp(kd_self, kd_a, kd_Em_resolve_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_mp)))).kd_a));
                    kd_mpc = kd_mpc + (1);
                    kd_mp = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_mp)))).kd_next;
                }
                kd_Em_push_mt(kd_self, kd_a, kd_scode, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu)).kd_xlen, kd_Em_resolve_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu)).kd_b), kd_m, kd_mps, kd_mpc);
                kd_m = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu)).kd_next;
            }
            ((*(kd_self)).kd_self_code) = (kd_svsc);
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_next;
    }
}

int64_t kd_Em_st_index_of(kd_struct_Em* kd_self, uintptr_t kd_off, uintptr_t kd_len) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_st_count)) {
        if (((kd_slice_int64_t_get((*(kd_self)).kd_st_name_off, kd_i) == ((int64_t)(kd_off))) && (kd_slice_int64_t_get((*(kd_self)).kd_st_name_len, kd_i) == ((int64_t)(kd_len))))) {
            return (((int64_t)(kd_i)));
        }
        kd_i = kd_i + (1);
    }
    return (0);
}

void kd_Em_push_mt(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_sid, uintptr_t kd_noff, uintptr_t kd_nlen, int64_t kd_ret, int32_t kd_node, int64_t kd_pstart, int64_t kd_pcount) {
    if (((*(kd_self)).kd_mt_count == ((*(kd_self)).kd_mt_sid).len)) {
        kd_slice_int64_t kd_g0 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_mt_sid).len * 2)));
        kd_slice_int64_t kd_g1 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_mt_noff).len * 2)));
        kd_slice_int64_t kd_g2 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_mt_nlen).len * 2)));
        kd_slice_int64_t kd_g3 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_mt_ret).len * 2)));
        kd_slice_int32_t kd_g4 = kd_slice_int32_t_alloc((uintptr_t)((((*(kd_self)).kd_mt_node).len * 2)));
        kd_slice_bool kd_g5 = kd_slice_bool_alloc((uintptr_t)((((*(kd_self)).kd_mt_live).len * 2)));
        kd_slice_int64_t kd_g6 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_mt_p_start).len * 2)));
        kd_slice_int64_t kd_g7 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_mt_p_count).len * 2)));
        kd_slice_int64_t kd_g8 = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_mt_si).len * 2)));
        uintptr_t kd_i = 0;
        while ((kd_i < (*(kd_self)).kd_mt_count)) {
            { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_g0).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g0).ptr[__kd_idx0] = (kd_slice_int64_t_get((*(kd_self)).kd_mt_sid, kd_i)); }
            { int64_t __kd_idx1 = (kd_i); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_g1).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g1).ptr[__kd_idx1] = (kd_slice_int64_t_get((*(kd_self)).kd_mt_noff, kd_i)); }
            { int64_t __kd_idx2 = (kd_i); if (__kd_idx2 < 0 || (uint64_t)__kd_idx2 >= (kd_g2).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g2).ptr[__kd_idx2] = (kd_slice_int64_t_get((*(kd_self)).kd_mt_nlen, kd_i)); }
            { int64_t __kd_idx3 = (kd_i); if (__kd_idx3 < 0 || (uint64_t)__kd_idx3 >= (kd_g3).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g3).ptr[__kd_idx3] = (kd_slice_int64_t_get((*(kd_self)).kd_mt_ret, kd_i)); }
            { int64_t __kd_idx4 = (kd_i); if (__kd_idx4 < 0 || (uint64_t)__kd_idx4 >= (kd_g4).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g4).ptr[__kd_idx4] = (kd_slice_int32_t_get((*(kd_self)).kd_mt_node, kd_i)); }
            { int64_t __kd_idx5 = (kd_i); if (__kd_idx5 < 0 || (uint64_t)__kd_idx5 >= (kd_g5).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g5).ptr[__kd_idx5] = (kd_slice_bool_get((*(kd_self)).kd_mt_live, kd_i)); }
            { int64_t __kd_idx6 = (kd_i); if (__kd_idx6 < 0 || (uint64_t)__kd_idx6 >= (kd_g6).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g6).ptr[__kd_idx6] = (kd_slice_int64_t_get((*(kd_self)).kd_mt_p_start, kd_i)); }
            { int64_t __kd_idx7 = (kd_i); if (__kd_idx7 < 0 || (uint64_t)__kd_idx7 >= (kd_g7).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g7).ptr[__kd_idx7] = (kd_slice_int64_t_get((*(kd_self)).kd_mt_p_count, kd_i)); }
            { int64_t __kd_idx8 = (kd_i); if (__kd_idx8 < 0 || (uint64_t)__kd_idx8 >= (kd_g8).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_g8).ptr[__kd_idx8] = (kd_slice_int64_t_get((*(kd_self)).kd_mt_si, kd_i)); }
            kd_i = kd_i + (1);
        }
        free(((*(kd_self)).kd_mt_sid).ptr);
        free(((*(kd_self)).kd_mt_noff).ptr);
        free(((*(kd_self)).kd_mt_nlen).ptr);
        free(((*(kd_self)).kd_mt_ret).ptr);
        free(((*(kd_self)).kd_mt_node).ptr);
        free(((*(kd_self)).kd_mt_live).ptr);
        free(((*(kd_self)).kd_mt_p_start).ptr);
        free(((*(kd_self)).kd_mt_p_count).ptr);
        free(((*(kd_self)).kd_mt_si).ptr);
        ((*(kd_self)).kd_mt_sid) = (kd_g0);
        ((*(kd_self)).kd_mt_noff) = (kd_g1);
        ((*(kd_self)).kd_mt_nlen) = (kd_g2);
        ((*(kd_self)).kd_mt_ret) = (kd_g3);
        ((*(kd_self)).kd_mt_node) = (kd_g4);
        ((*(kd_self)).kd_mt_live) = (kd_g5);
        ((*(kd_self)).kd_mt_p_start) = (kd_g6);
        ((*(kd_self)).kd_mt_p_count) = (kd_g7);
        ((*(kd_self)).kd_mt_si) = (kd_g8);
    }
    { int64_t __kd_idx9 = ((*(kd_self)).kd_mt_count); if (__kd_idx9 < 0 || (uint64_t)__kd_idx9 >= ((*(kd_self)).kd_mt_sid).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_mt_sid).ptr[__kd_idx9] = (kd_sid); }
    { int64_t __kd_idx10 = ((*(kd_self)).kd_mt_count); if (__kd_idx10 < 0 || (uint64_t)__kd_idx10 >= ((*(kd_self)).kd_mt_noff).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_mt_noff).ptr[__kd_idx10] = (((int64_t)(kd_noff))); }
    { int64_t __kd_idx11 = ((*(kd_self)).kd_mt_count); if (__kd_idx11 < 0 || (uint64_t)__kd_idx11 >= ((*(kd_self)).kd_mt_nlen).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_mt_nlen).ptr[__kd_idx11] = (((int64_t)(kd_nlen))); }
    { int64_t __kd_idx12 = ((*(kd_self)).kd_mt_count); if (__kd_idx12 < 0 || (uint64_t)__kd_idx12 >= ((*(kd_self)).kd_mt_ret).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_mt_ret).ptr[__kd_idx12] = (kd_ret); }
    { int64_t __kd_idx13 = ((*(kd_self)).kd_mt_count); if (__kd_idx13 < 0 || (uint64_t)__kd_idx13 >= ((*(kd_self)).kd_mt_node).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_mt_node).ptr[__kd_idx13] = (kd_node); }
    { int64_t __kd_idx14 = ((*(kd_self)).kd_mt_count); if (__kd_idx14 < 0 || (uint64_t)__kd_idx14 >= ((*(kd_self)).kd_mt_live).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_mt_live).ptr[__kd_idx14] = (false); }
    { int64_t __kd_idx15 = ((*(kd_self)).kd_mt_count); if (__kd_idx15 < 0 || (uint64_t)__kd_idx15 >= ((*(kd_self)).kd_mt_p_start).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_mt_p_start).ptr[__kd_idx15] = (kd_pstart); }
    { int64_t __kd_idx16 = ((*(kd_self)).kd_mt_count); if (__kd_idx16 < 0 || (uint64_t)__kd_idx16 >= ((*(kd_self)).kd_mt_p_count).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_mt_p_count).ptr[__kd_idx16] = (kd_pcount); }
    { int64_t __kd_idx17 = ((*(kd_self)).kd_mt_count); if (__kd_idx17 < 0 || (uint64_t)__kd_idx17 >= ((*(kd_self)).kd_mt_si).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_mt_si).ptr[__kd_idx17] = ((0 - 1)); }
    {
        uintptr_t *__kd_pl18 = (&((*(kd_self)).kd_mt_count));
        *__kd_pl18 = *__kd_pl18 + (1);
    }
}

int64_t kd_Em_mt_row_of(kd_struct_Em* kd_self, int64_t kd_scode, kd_slice_uint8_t kd_name) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_mt_count)) {
        if ((kd_slice_int64_t_get((*(kd_self)).kd_mt_sid, kd_i) == kd_scode)) {
            uintptr_t kd_off = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_mt_noff, kd_i)));
            uintptr_t kd_len = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_mt_nlen, kd_i)));
            if (kd_str_eq((( (kd_off) < 0 || ((kd_off + kd_len)) < (kd_off) || ((kd_off + kd_len)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_off), .len = ((kd_off + kd_len)) - (kd_off) }), kd_name)) {
                return (((int64_t)(kd_i)));
            }
        }
        kd_i = kd_i + (1);
    }
    return ((0 - 1));
}

int64_t kd_Em_mt_ret_of(kd_struct_Em* kd_self, int64_t kd_scode, kd_slice_uint8_t kd_name) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_mt_count)) {
        if ((kd_slice_int64_t_get((*(kd_self)).kd_mt_sid, kd_i) == kd_scode)) {
            uintptr_t kd_off = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_mt_noff, kd_i)));
            uintptr_t kd_len = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_mt_nlen, kd_i)));
            if (kd_str_eq((( (kd_off) < 0 || ((kd_off + kd_len)) < (kd_off) || ((kd_off + kd_len)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_off), .len = ((kd_off + kd_len)) - (kd_off) }), kd_name)) {
                return (kd_slice_int64_t_get((*(kd_self)).kd_mt_ret, kd_i));
            }
        }
        kd_i = kd_i + (1);
    }
    return (kd_ET_NONE);
}

void kd_Em_intern_elem(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_e) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_sl_len)) {
        if ((kd_slice_int64_t_get((*(kd_self)).kd_slices, kd_i) == kd_e)) {
            return;
        }
        kd_i = kd_i + (1);
    }
    if (((*(kd_self)).kd_sl_len == ((*(kd_self)).kd_slices).len)) {
        kd_slice_int64_t kd_grown = kd_slice_int64_t_alloc((uintptr_t)((((*(kd_self)).kd_slices).len * 2)));
        uintptr_t kd_j = 0;
        while ((kd_j < (*(kd_self)).kd_sl_len)) {
            { int64_t __kd_idx0 = (kd_j); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_grown).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_grown).ptr[__kd_idx0] = (kd_slice_int64_t_get((*(kd_self)).kd_slices, kd_j)); }
            kd_j = kd_j + (1);
        }
        free(((*(kd_self)).kd_slices).ptr);
        ((*(kd_self)).kd_slices) = (kd_grown);
    }
    { int64_t __kd_idx1 = ((*(kd_self)).kd_sl_len); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= ((*(kd_self)).kd_slices).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_slices).ptr[__kd_idx1] = (kd_e); }
    {
        uintptr_t *__kd_pl2 = (&((*(kd_self)).kd_sl_len));
        *__kd_pl2 = *__kd_pl2 + (1);
    }
}

void kd_Em_intern_ty(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n) {
    if ((kd_n < 0)) {
        return;
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_ARRPARAM) != 0)) {
        int64_t kd_pae = kd_Em_ty_base_inst(kd_self, kd_a, kd_n);
        if ((kd_pae != kd_ET_NONE)) {
            int64_t kd_unused0 = kd_Em_arr_intern(kd_self, kd_a, kd_pae, kd_Em_arrparam_len(kd_self, kd_n));
            if ((kd_unused0 == 0)) {
            }
        }
        return;
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_ARRLIT) != 0)) {
        int64_t kd_ae = kd_Em_ty_base_inst(kd_self, kd_a, kd_n);
        if ((kd_ae != kd_ET_NONE)) {
            int64_t kd_unused = kd_Em_arr_intern(kd_self, kd_a, kd_ae, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_val);
            if ((kd_unused == 0)) {
            }
        }
        return;
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_OPT) != 0)) {
        int64_t kd_oe = kd_Em_ty_base_inst(kd_self, kd_a, kd_n);
        if ((kd_oe != kd_ET_NONE)) {
            int64_t kd_unused2 = kd_Em_opt_intern(kd_self, kd_a, kd_oe);
            if ((kd_unused2 == 0)) {
            }
        }
        return;
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_ERR) != 0)) {
        int64_t kd_ee = kd_Em_ty_base_inst(kd_self, kd_a, kd_n);
        if ((kd_ee != kd_ET_NONE)) {
            int64_t kd_unused3 = kd_Em_eu_intern(kd_self, kd_a, kd_ee);
            if ((kd_unused3 == 0)) {
            }
        }
        return;
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_PTR) != 0)) {
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_APP) != 0)) {
            int64_t kd_unusedp = kd_Em_app_ty(kd_self, kd_a, kd_n, true);
            if ((kd_unusedp == 0)) {
            }
        }
        return;
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_SLICE) != 0)) {
        int64_t kd_e = kd_Em_ty_base_inst(kd_self, kd_a, kd_n);
        if ((kd_e != kd_ET_NONE)) {
            kd_Em_intern_elem(kd_self, kd_a, kd_e);
        }
        return;
    }
    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_APP) != 0)) {
        int64_t kd_unusedb = kd_Em_app_ty(kd_self, kd_a, kd_n, true);
        if ((kd_unusedb == 0)) {
        }
    }
}

void kd_Em_intern_place(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n) {
    if ((kd_n < 0)) {
        return;
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    if ((kd_k == kd_ND_INDEX)) {
        kd_Em_intern_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        kd_Em_intern_place(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_FIELD)) {
        kd_Em_intern_place(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_DEREF)) {
        kd_Em_intern_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    kd_Em_intern_expr(kd_self, kd_a, kd_n);
}

bool kd_Em_vt_has(kd_struct_Em* kd_self, kd_slice_uint8_t kd_name) {
    uintptr_t kd_i = (*(kd_self)).kd_vt_len;
    while ((kd_i > 0)) {
        kd_i = kd_i - (1);
        uintptr_t kd_off = (kd_slice_struct_VtEnt_get((*(kd_self)).kd_vts, kd_i)).kd_off;
        uintptr_t kd_len = (kd_slice_struct_VtEnt_get((*(kd_self)).kd_vts, kd_i)).kd_len;
        if (kd_str_eq((( (kd_off) < 0 || ((kd_off + kd_len)) < (kd_off) || ((kd_off + kd_len)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_off), .len = ((kd_off + kd_len)) - (kd_off) }), kd_name)) {
            return (true);
        }
    }
    return (false);
}

void kd_Em_intern_expr(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n) {
    if ((kd_n < 0)) {
        return;
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    if ((kd_k == kd_ND_STR)) {
        kd_Em_intern_elem(kd_self, kd_a, kd_ET_U8);
        return;
    }
    if ((kd_k == kd_ND_MCALL)) {
        int32_t kd_mrecv = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        bool kd_massoc = false;
        if (((kd_mrecv >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_mrecv)))).kd_kind == kd_ND_IDENT))) {
            if (((!kd_Em_vt_has(kd_self, kd_Em_xname(kd_self, kd_mrecv))) && kd_et_is_struct(kd_Em_base_code(kd_self, kd_Em_xname(kd_self, kd_mrecv))))) {
                kd_massoc = true;
            }
        }
        if ((((!kd_massoc) && (kd_mrecv >= 0)) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_mrecv)))).kd_kind == kd_ND_CALL))) {
            int64_t kd_rtc = kd_Em_tc_row_of(kd_self, kd_Em_xname(kd_self, kd_mrecv));
            if ((kd_rtc >= 0)) {
                int64_t kd_unusedi = kd_Em_app_expr_ty(kd_self, kd_a, kd_rtc, kd_mrecv);
                if ((kd_unusedi == 0)) {
                }
                kd_massoc = true;
            }
        }
        if ((!kd_massoc)) {
            kd_Em_intern_expr(kd_self, kd_a, kd_mrecv);
        }
        int32_t kd_marg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
        while ((kd_marg >= 0)) {
            kd_Em_intern_expr(kd_self, kd_a, kd_marg);
            kd_marg = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_marg)))).kd_next;
        }
        return;
    }
    if ((kd_k == kd_ND_SLIT)) {
        int32_t kd_fcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        while ((kd_fcur >= 0)) {
            kd_Em_intern_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_fcur)))).kd_a);
            kd_fcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_fcur)))).kd_next;
        }
        return;
    }
    if ((kd_k == kd_ND_ERRLIT)) {
        int64_t kd_unused = kd_Em_er_intern(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen);
        if ((kd_unused == 0)) {
        }
        return;
    }
    if ((kd_k == kd_ND_TRY)) {
        kd_Em_intern_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_CATCH)) {
        kd_Em_intern_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_CAP) != 0)) {
            kd_Em_push_scope(kd_self, kd_a, false, (0 - 1), (0 - 1));
            kd_Em_push_vt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen, kd_ET_I32);
            kd_Em_intern_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
            kd_Em_pop_scope(kd_self);
        } else {
            kd_Em_intern_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        }
        return;
    }
    if (((((kd_k == kd_ND_UNARY) || (kd_k == kd_ND_FIELD)) || (kd_k == kd_ND_UNWRAP)) || (kd_k == kd_ND_DEREF))) {
        kd_Em_intern_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_ADDROF)) {
        kd_Em_intern_place(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((((kd_k == kd_ND_BIN) || (kd_k == kd_ND_INDEX)) || (kd_k == kd_ND_ORELSE))) {
        kd_Em_intern_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Em_intern_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        return;
    }
    if ((kd_k == kd_ND_SLICEX)) {
        kd_Em_intern_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Em_intern_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        kd_Em_intern_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
        int64_t kd_sxt = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if (kd_et_is_arr(kd_sxt)) {
            kd_Em_intern_elem(kd_self, kd_a, kd_Em_arr_elem_of(kd_self, kd_sxt));
        }
        return;
    }
    if ((kd_k == kd_ND_ALIT)) {
        kd_Em_intern_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        int32_t kd_alc = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
        while ((kd_alc >= 0)) {
            kd_Em_intern_expr(kd_self, kd_a, kd_alc);
            kd_alc = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_alc)))).kd_next;
        }
        return;
    }
    if ((kd_k == kd_ND_CALL)) {
        kd_slice_uint8_t kd_callee = kd_Em_xname(kd_self, kd_n);
        if (kd_str_eq(kd_callee, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"alloc", .len = 5 }))) {
            int32_t kd_a0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            int32_t kd_a1 = (0 - 1);
            int32_t kd_a2 = (0 - 1);
            int32_t kd_a3 = (0 - 1);
            if ((kd_a0 >= 0)) {
                kd_a1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_a0)))).kd_next;
            }
            if ((kd_a1 >= 0)) {
                kd_a2 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_a1)))).kd_next;
            }
            if ((kd_a2 >= 0)) {
                kd_a3 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_a2)))).kd_next;
            }
            if (((kd_a2 >= 0) && (kd_a3 < 0))) {
                kd_Em_intern_expr(kd_self, kd_a, kd_a0);
                kd_Em_intern_expr(kd_self, kd_a, kd_a2);
                if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_a1)))).kd_kind == kd_ND_IDENT)) {
                    int64_t kd_e = kd_Em_base_code(kd_self, kd_Em_xname(kd_self, kd_a1));
                    if ((kd_e != kd_ET_NONE)) {
                        kd_Em_intern_elem(kd_self, kd_a, kd_e);
                    }
                }
                return;
            }
            kd_Em_intern_expr(kd_self, kd_a, kd_a0);
            if ((kd_a2 >= 0)) {
                kd_Em_intern_expr(kd_self, kd_a, kd_a2);
            }
            return;
        }
        if ((kd_Em_tc_row_of(kd_self, kd_callee) >= 0)) {
            return;
        }
        int64_t kd_grow = kd_Em_gf_row_of(kd_self, kd_callee);
        if ((kd_grow >= 0)) {
            int32_t kd_gnode = kd_slice_int32_t_get((*(kd_self)).kd_gf_node, ((uintptr_t)(kd_grow)));
            int64_t kd_gk = kd_Em_gf_comptime_count(kd_self, kd_gnode);
            int64_t kd_gna = 0;
            int32_t kd_cnt = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            while ((kd_cnt >= 0)) {
                kd_gna = kd_gna + (1);
                kd_cnt = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_cnt)))).kd_next;
            }
            if ((kd_gna < kd_gk)) {
                return;
            }
            uintptr_t kd_s0 = (*(kd_self)).kd_sb_start;
            uintptr_t kd_s1 = (*(kd_self)).kd_sb_end;
            uintptr_t kd_cand = (*(kd_self)).kd_sb_len;
            kd_struct_GcSub kd_gs = kd_Em_build_gcall_subst(kd_self, kd_a, kd_grow, kd_n);
            uintptr_t kd_cend = (*(kd_self)).kd_sb_len;
            if ((!(kd_gs).kd_ok)) {
                int32_t kd_rab = (kd_gs).kd_rt0;
                while ((kd_rab >= 0)) {
                    kd_Em_intern_expr(kd_self, kd_a, kd_rab);
                    kd_rab = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_rab)))).kd_next;
                }
                ((*(kd_self)).kd_sb_len) = (kd_cand);
                return;
            }
            ((*(kd_self)).kd_sb_start) = (kd_cand);
            ((*(kd_self)).kd_sb_end) = (kd_cend);
            int32_t kd_gp = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_gnode)))).kd_a;
            while ((kd_gp >= 0)) {
                uintptr_t kd_gpu = ((uintptr_t)(kd_gp));
                if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_gpu)).kd_flags & kd_F_COMPTIME) == 0)) {
                    kd_Em_intern_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_gpu)).kd_a);
                }
                kd_gp = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_gpu)).kd_next;
            }
            kd_Em_intern_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_gnode)))).kd_b);
            ((*(kd_self)).kd_sb_start) = (kd_s0);
            ((*(kd_self)).kd_sb_end) = (kd_s1);
            int32_t kd_ra = (kd_gs).kd_rt0;
            while ((kd_ra >= 0)) {
                kd_Em_intern_expr(kd_self, kd_a, kd_ra);
                kd_ra = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_ra)))).kd_next;
            }
            if ((kd_Em_inst_find(kd_self, kd_grow, kd_cand, kd_cend) < 0)) {
                kd_Em_inst_record(kd_self, kd_a, kd_grow, kd_cand, kd_cend);
                ((*(kd_self)).kd_sb_start) = (kd_cand);
                ((*(kd_self)).kd_sb_end) = (kd_cend);
                kd_Em_pt_note_fn(kd_self, kd_a, kd_gnode);
                kd_Em_push_scope(kd_self, kd_a, false, (0 - 1), (0 - 1));
                int32_t kd_bp = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_gnode)))).kd_a;
                while ((kd_bp >= 0)) {
                    uintptr_t kd_bpu = ((uintptr_t)(kd_bp));
                    if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bpu)).kd_flags & kd_F_COMPTIME) != 0)) {
                        if ((!kd_es_ty_is_type_kw((*(kd_self)).kd_src, (*(kd_self)).kd_nodes, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bpu)).kd_a))) {
                            kd_Em_push_vt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bpu)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bpu)).kd_xlen, kd_Em_resolve_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bpu)).kd_a));
                        }
                    } else {
                        kd_Em_push_vt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bpu)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bpu)).kd_xlen, kd_Em_resolve_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bpu)).kd_a));
                    }
                    kd_bp = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_bpu)).kd_next;
                }
                int32_t kd_bs = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_gnode)))).kd_c)))).kd_a;
                while ((kd_bs >= 0)) {
                    kd_Em_intern_stmt(kd_self, kd_a, kd_bs);
                    kd_bs = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_bs)))).kd_next;
                }
                kd_Em_pop_scope(kd_self);
                ((*(kd_self)).kd_sb_start) = (kd_s0);
                ((*(kd_self)).kd_sb_end) = (kd_s1);
            }
            ((*(kd_self)).kd_sb_len) = (kd_cand);
            return;
        }
        int32_t kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
        while ((kd_cur >= 0)) {
            kd_Em_intern_expr(kd_self, kd_a, kd_cur);
            kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_cur)))).kd_next;
        }
        return;
    }
    if ((kd_k == kd_ND_BUILTIN)) {
        kd_slice_uint8_t kd_bnm = kd_Em_xname(kd_self, kd_n);
        if ((kd_str_eq(kd_bnm, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"as", .len = 2 })) || kd_str_eq(kd_bnm, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"enumFromInt", .len = 11 })))) {
            int32_t kd_b0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            int32_t kd_b1 = (0 - 1);
            if ((kd_b0 >= 0)) {
                kd_b1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_b0)))).kd_next;
            }
            kd_Em_intern_expr(kd_self, kd_a, kd_b1);
            return;
        }
        if (kd_str_eq(kd_bnm, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"intFromEnum", .len = 11 }))) {
            kd_Em_intern_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
            return;
        }
        if (kd_str_eq(kd_bnm, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"typeName", .len = 8 }))) {
            kd_Em_intern_elem(kd_self, kd_a, kd_ET_U8);
            return;
        }
        if ((kd_str_eq(kd_bnm, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"panic", .len = 5 })) || kd_str_eq(kd_bnm, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"readLine", .len = 8 })))) {
            kd_Em_intern_elem(kd_self, kd_a, kd_ET_U8);
            kd_Em_intern_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
            return;
        }
        if ((((kd_str_eq(kd_bnm, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"readFile", .len = 8 })) || kd_str_eq(kd_bnm, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"writeFile", .len = 9 }))) || kd_str_eq(kd_bnm, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"appendFile", .len = 10 }))) || kd_str_eq(kd_bnm, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"arg", .len = 3 })))) {
            kd_Em_intern_elem(kd_self, kd_a, kd_ET_U8);
            int32_t kd_f0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            while ((kd_f0 >= 0)) {
                kd_Em_intern_expr(kd_self, kd_a, kd_f0);
                kd_f0 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_f0)))).kd_next;
            }
            return;
        }
        return;
    }
}

void kd_Em_intern_block(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_block) {
    if ((kd_block < 0)) {
        return;
    }
    kd_Em_push_scope(kd_self, kd_a, false, (0 - 1), (0 - 1));
    int32_t kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_block)))).kd_a;
    while ((kd_cur >= 0)) {
        kd_Em_intern_stmt(kd_self, kd_a, kd_cur);
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_cur)))).kd_next;
    }
    kd_Em_pop_scope(kd_self);
}

void kd_Em_intern_stmt(kd_struct_Em* kd_self, kd_allocator kd_a, int32_t kd_n) {
    if ((kd_n < 0)) {
        return;
    }
    uintptr_t kd_u = ((uintptr_t)(kd_n));
    uint8_t kd_k = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind;
    if ((kd_k == kd_ND_LET)) {
        kd_Em_intern_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Em_intern_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        int64_t kd_slty = kd_ET_NONE;
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a >= 0)) {
            kd_slty = kd_Em_resolve_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        } else {
            kd_slty = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
            if ((kd_slty == kd_ET_NONE)) {
                kd_slty = kd_ET_I64;
            }
        }
        kd_Em_push_vt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen, kd_slty);
        return;
    }
    if ((kd_k == kd_ND_ASSIGN)) {
        kd_Em_intern_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_FOR)) {
        kd_Em_intern_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        int64_t kd_fit = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        int64_t kd_felem = kd_ET_NONE;
        if (kd_et_is_arr(kd_fit)) {
            kd_felem = kd_Em_arr_elem_of(kd_self, kd_fit);
        }
        if (kd_et_is_slice(kd_fit)) {
            kd_felem = kd_et_slice_elem(kd_fit);
        }
        kd_Em_push_scope(kd_self, kd_a, false, (0 - 1), (0 - 1));
        kd_Em_push_vt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen, kd_felem);
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_IDX) != 0)) {
            kd_Em_push_vt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_yoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_ylen, kd_ET_USIZE);
        }
        int32_t kd_fcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b)))).kd_a;
        while ((kd_fcur >= 0)) {
            kd_Em_intern_stmt(kd_self, kd_a, kd_fcur);
            kd_fcur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_fcur)))).kd_next;
        }
        kd_Em_pop_scope(kd_self);
        return;
    }
    if ((kd_k == kd_ND_PASSIGN)) {
        kd_Em_intern_place(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Em_intern_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        return;
    }
    if ((kd_k == kd_ND_RETURN)) {
        kd_Em_intern_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_IF)) {
        kd_Em_intern_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_flags & kd_F_CAP) != 0)) {
            int64_t kd_ict = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
            int64_t kd_iinner = kd_ET_I64;
            if (kd_et_is_opt(kd_ict)) {
                kd_iinner = kd_Em_opt_inner_of(kd_self, kd_ict);
            }
            kd_Em_push_scope(kd_self, kd_a, false, (0 - 1), (0 - 1));
            kd_Em_push_vt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen, kd_iinner);
            kd_Em_intern_block(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
            kd_Em_pop_scope(kd_self);
        } else {
            kd_Em_intern_block(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        }
        kd_Em_intern_stmt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
        return;
    }
    if ((kd_k == kd_ND_WHILE)) {
        kd_Em_intern_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        kd_Em_intern_stmt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        kd_Em_intern_block(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
        return;
    }
    if (((kd_k == kd_ND_DEFER) || (kd_k == kd_ND_ERRDEFER))) {
        kd_Em_intern_stmt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        return;
    }
    if ((kd_k == kd_ND_BLOCK)) {
        kd_Em_intern_block(kd_self, kd_a, kd_n);
        return;
    }
    if ((kd_k == kd_ND_SWITCH)) {
        kd_Em_intern_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        int64_t kd_swt = kd_Em_type_of_expr(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
        int32_t kd_sarm = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b;
        while ((kd_sarm >= 0)) {
            uintptr_t kd_sau = ((uintptr_t)(kd_sarm));
            if ((kd_et_is_enum(kd_swt) || kd_et_is_int(kd_swt))) {
                int32_t kd_slab = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_sau)).kd_a;
                while ((kd_slab >= 0)) {
                    uintptr_t kd_slu = ((uintptr_t)(kd_slab));
                    bool kd_skip_label = false;
                    if (kd_et_is_enum(kd_swt)) {
                        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_slu)).kd_kind == kd_ND_ENUMLIT)) {
                            kd_skip_label = true;
                        }
                        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_slu)).kd_kind == kd_ND_FIELD)) {
                            int32_t kd_sfb = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_slu)).kd_a;
                            if (((kd_sfb >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_sfb)))).kd_kind == kd_ND_IDENT))) {
                                if ((kd_Em_en_code_of(kd_self, kd_Em_xname(kd_self, kd_sfb)) == kd_swt)) {
                                    kd_skip_label = true;
                                }
                            }
                        }
                    }
                    if ((!kd_skip_label)) {
                        kd_Em_intern_expr(kd_self, kd_a, kd_slab);
                    }
                    kd_slab = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_slu)).kd_next;
                }
            }
            if ((kd_et_is_union(kd_swt) && (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_sau)).kd_flags & kd_F_CAP) != 0))) {
                int64_t kd_upt3 = kd_ET_I64;
                int32_t kd_slab2 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_sau)).kd_a;
                if (((kd_slab2 >= 0) && ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_slab2)))).kd_kind == kd_ND_ENUMLIT))) {
                    int64_t kd_uvi3 = kd_Em_un_var_index(kd_self, kd_swt, kd_Em_xname(kd_self, kd_slab2));
                    if ((kd_uvi3 >= 0)) {
                        kd_upt3 = kd_Em_un_payload(kd_self, kd_swt, kd_uvi3);
                    }
                }
                kd_Em_push_scope(kd_self, kd_a, false, (0 - 1), (0 - 1));
                kd_Em_push_vt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_sau)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_sau)).kd_xlen, kd_upt3);
                kd_Em_intern_block(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_sau)).kd_c);
                kd_Em_pop_scope(kd_self);
            } else {
                kd_Em_intern_block(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_sau)).kd_c);
            }
            kd_sarm = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_sau)).kd_next;
        }
        kd_Em_intern_block(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_c);
        return;
    }
    if (((kd_k == kd_ND_BREAK) || (kd_k == kd_ND_CONTINUE))) {
        return;
    }
    kd_Em_intern_expr(kd_self, kd_a, kd_n);
}

void kd_Em_intern_scan_sigs(kd_struct_Em* kd_self, kd_allocator kd_a) {
    int32_t kd_cur = (*(kd_self)).kd_root;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u = ((uintptr_t)(kd_cur));
        if (((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_FN) && (!kd_Em_fn_has_comptime(kd_self, kd_cur))) && (!kd_Em_fn_is_ctor(kd_self, kd_cur)))) {
            int32_t kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a;
            while ((kd_p >= 0)) {
                kd_Em_intern_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_p)))).kd_a);
                kd_p = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_p)))).kd_next;
            }
            kd_Em_intern_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_next;
    }
    kd_cur = (*(kd_self)).kd_root;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u1 = ((uintptr_t)(kd_cur));
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u1)).kd_kind == kd_ND_STRUCT)) {
            int64_t kd_svs1 = (*(kd_self)).kd_self_code;
            ((*(kd_self)).kd_self_code) = ((kd_ET_STRUCT_BASE + ((int64_t)(kd_Em_st_index_of(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u1)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u1)).kd_xlen)))));
            int32_t kd_m1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u1)).kd_b;
            while ((kd_m1 >= 0)) {
                uintptr_t kd_mu1 = ((uintptr_t)(kd_m1));
                int32_t kd_p1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu1)).kd_a;
                int64_t kd_pi = 0;
                while ((kd_p1 >= 0)) {
                    uintptr_t kd_pu1 = ((uintptr_t)(kd_p1));
                    bool kd_skip_self = ((kd_pi == 0) && kd_str_eq((( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_xoff) }), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"self", .len = 4 })));
                    if ((!kd_skip_self)) {
                        kd_Em_intern_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_a);
                    }
                    kd_pi = kd_pi + (1);
                    kd_p1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu1)).kd_next;
                }
                kd_Em_intern_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu1)).kd_b);
                kd_m1 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu1)).kd_next;
            }
            ((*(kd_self)).kd_self_code) = (kd_svs1);
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u1)).kd_next;
    }
    kd_cur = (*(kd_self)).kd_root;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u2 = ((uintptr_t)(kd_cur));
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u2)).kd_kind == kd_ND_CONST)) {
            kd_Em_intern_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u2)).kd_a);
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u2)).kd_next;
    }
}

void kd_Em_intern_scan_bodies(kd_struct_Em* kd_self, kd_allocator kd_a) {
    int32_t kd_cur = (0 - 1);
    if ((kd_cur < 0)) {
        kd_cur = (*(kd_self)).kd_root;
    }
    while ((kd_cur >= 0)) {
        uintptr_t kd_u3 = ((uintptr_t)(kd_cur));
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u3)).kd_kind == kd_ND_FN) && (kd_Em_fn_has_comptime(kd_self, kd_cur) || kd_Em_fn_is_ctor(kd_self, kd_cur)))) {
        } else if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u3)).kd_kind == kd_ND_FN)) {
            kd_Em_push_scope(kd_self, kd_a, false, (0 - 1), (0 - 1));
            int32_t kd_p3 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u3)).kd_a;
            while ((kd_p3 >= 0)) {
                uintptr_t kd_pu3 = ((uintptr_t)(kd_p3));
                kd_Em_push_vt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu3)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu3)).kd_xlen, kd_Em_resolve_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu3)).kd_a));
                kd_p3 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_pu3)).kd_next;
            }
            int32_t kd_bc3 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u3)).kd_c)))).kd_a;
            while ((kd_bc3 >= 0)) {
                kd_Em_intern_stmt(kd_self, kd_a, kd_bc3);
                kd_bc3 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_bc3)))).kd_next;
            }
            kd_Em_pop_scope(kd_self);
        } else if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u3)).kd_kind == kd_ND_TEST)) {
            kd_Em_intern_block(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u3)).kd_a);
        } else if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u3)).kd_kind == kd_ND_STRUCT)) {
            int64_t kd_scode3 = (kd_ET_STRUCT_BASE + ((int64_t)(kd_Em_st_index_of(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u3)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u3)).kd_xlen))));
            int64_t kd_svs3 = (*(kd_self)).kd_self_code;
            ((*(kd_self)).kd_self_code) = (kd_scode3);
            int32_t kd_m3 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u3)).kd_b;
            while ((kd_m3 >= 0)) {
                uintptr_t kd_mu3 = ((uintptr_t)(kd_m3));
                kd_Em_push_scope(kd_self, kd_a, false, (0 - 1), (0 - 1));
                int32_t kd_mp3 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu3)).kd_a;
                int64_t kd_mpi = 0;
                while ((kd_mp3 >= 0)) {
                    uintptr_t kd_mpu3 = ((uintptr_t)(kd_mp3));
                    bool kd_is_self = ((kd_mpi == 0) && kd_str_eq((( ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mpu3)).kd_xoff) < 0 || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mpu3)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mpu3)).kd_xlen)) < ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mpu3)).kd_xoff) || (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mpu3)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mpu3)).kd_xlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mpu3)).kd_xoff), .len = (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mpu3)).kd_xoff + (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mpu3)).kd_xlen)) - ((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mpu3)).kd_xoff) }), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"self", .len = 4 })));
                    if (kd_is_self) {
                        kd_Em_push_vt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mpu3)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mpu3)).kd_xlen, kd_scode3);
                    } else {
                        kd_Em_push_vt(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mpu3)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mpu3)).kd_xlen, kd_Em_resolve_ty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mpu3)).kd_a));
                    }
                    kd_mpi = kd_mpi + (1);
                    kd_mp3 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mpu3)).kd_next;
                }
                int32_t kd_mb3 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu3)).kd_c)))).kd_a;
                while ((kd_mb3 >= 0)) {
                    kd_Em_intern_stmt(kd_self, kd_a, kd_mb3);
                    kd_mb3 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_mb3)))).kd_next;
                }
                kd_Em_pop_scope(kd_self);
                kd_m3 = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu3)).kd_next;
            }
            ((*(kd_self)).kd_self_code) = (kd_svs3);
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u3)).kd_next;
    }
    ((*(kd_self)).kd_sc_len) = (0);
    ((*(kd_self)).kd_vt_len) = (0);
    ((*(kd_self)).kd_df_len) = (0);
}

void kd_Em_emit_one_slice(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_e) {
    kd_slice_uint8_t kd_ec = kd_Em_cty_of(kd_self, kd_a, kd_e);
    kd_slice_uint8_t kd_sn = kd_Em_sl_c_name(kd_self, kd_a, kd_et_slice_of(kd_e));
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"typedef struct { ", .len = 17 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_ec);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" *ptr; uintptr_t len; } ", .len = 24 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_sn);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
    kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s);
    kd_struct_StrBuilder kd_g = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_g)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"static inline ", .len = 14 }));
    kd_StrBuilder_append((&(kd_g)), kd_a, kd_ec);
    kd_StrBuilder_append((&(kd_g)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" ", .len = 1 }));
    kd_StrBuilder_append((&(kd_g)), kd_a, kd_sn);
    kd_StrBuilder_append((&(kd_g)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_get(", .len = 5 }));
    kd_StrBuilder_append((&(kd_g)), kd_a, kd_sn);
    kd_StrBuilder_append((&(kd_g)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs(\"panic: slice index out of bounds\\n\", stderr); exit(101); } return s.ptr[i]; }", .len = 138 }));
    kd_slice_uint8_t kd_gs = kd_StrBuilder_build(kd_g, kd_a);
    kd_StrBuilder_deinit(kd_g, kd_a);
    kd_Em_line(kd_self, kd_a, kd_gs);
    kd_struct_StrBuilder kd_t = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_t)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"static inline ", .len = 14 }));
    kd_StrBuilder_append((&(kd_t)), kd_a, kd_ec);
    kd_StrBuilder_append((&(kd_t)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" *", .len = 2 }));
    kd_StrBuilder_append((&(kd_t)), kd_a, kd_sn);
    kd_StrBuilder_append((&(kd_t)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_at(", .len = 4 }));
    kd_StrBuilder_append((&(kd_t)), kd_a, kd_sn);
    kd_StrBuilder_append((&(kd_t)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" s, int64_t i) { if (i < 0 || (uint64_t)i >= s.len) { fputs(\"panic: slice index out of bounds\\n\", stderr); exit(101); } return s.ptr + i; }", .len = 139 }));
    kd_slice_uint8_t kd_ts = kd_StrBuilder_build(kd_t, kd_a);
    kd_StrBuilder_deinit(kd_t, kd_a);
    kd_Em_line(kd_self, kd_a, kd_ts);
    kd_struct_StrBuilder kd_w = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_w)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"static inline ", .len = 14 }));
    kd_StrBuilder_append((&(kd_w)), kd_a, kd_sn);
    kd_StrBuilder_append((&(kd_w)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" ", .len = 1 }));
    kd_StrBuilder_append((&(kd_w)), kd_a, kd_sn);
    kd_StrBuilder_append((&(kd_w)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_alloc(uintptr_t n) { ", .len = 22 }));
    kd_StrBuilder_append((&(kd_w)), kd_a, kd_sn);
    kd_StrBuilder_append((&(kd_w)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" s; s.ptr = malloc(n * sizeof(", .len = 30 }));
    kd_StrBuilder_append((&(kd_w)), kd_a, kd_ec);
    kd_StrBuilder_append((&(kd_w)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)")); if (!s.ptr && n != 0) { fputs(\"panic: out of memory\\n\", stderr); exit(101); } s.len = n; return s; }", .len = 104 }));
    kd_slice_uint8_t kd_ws = kd_StrBuilder_build(kd_w, kd_a);
    kd_StrBuilder_deinit(kd_w, kd_a);
    kd_Em_line(kd_self, kd_a, kd_ws);
}

void kd_Em_emit_one_array(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t) {
    kd_slice_uint8_t kd_ec = kd_Em_cty_of(kd_self, kd_a, kd_Em_arr_elem_of(kd_self, kd_t));
    int64_t kd_alen = kd_Em_arr_len_of(kd_self, kd_t);
    int64_t kd_storage = kd_alen;
    if ((kd_storage < 1)) {
        kd_storage = 1;
    }
    kd_slice_uint8_t kd_cn = kd_Em_arr_c_name(kd_self, kd_a, kd_t);
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"typedef struct { ", .len = 17 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_ec);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" data[", .len = 6 }));
    kd_StrBuilder_append_i64((&(kd_sb)), kd_a, kd_storage);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"]; } ", .len = 5 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_cn);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
    kd_slice_uint8_t kd_s1 = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s1);
    kd_struct_StrBuilder kd_g = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_g)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"static inline ", .len = 14 }));
    kd_StrBuilder_append((&(kd_g)), kd_a, kd_ec);
    kd_StrBuilder_append((&(kd_g)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" ", .len = 1 }));
    kd_StrBuilder_append((&(kd_g)), kd_a, kd_cn);
    kd_StrBuilder_append((&(kd_g)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_get(", .len = 5 }));
    kd_StrBuilder_append((&(kd_g)), kd_a, kd_cn);
    kd_StrBuilder_append((&(kd_g)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" a, int64_t i) { if (i < 0 || (uint64_t)i >= ", .len = 45 }));
    kd_StrBuilder_append_i64((&(kd_g)), kd_a, kd_alen);
    kd_StrBuilder_append((&(kd_g)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)") { fputs(\"panic: array index out of bounds\\n\", stderr); exit(101); } return a.data[i]; }", .len = 89 }));
    kd_slice_uint8_t kd_s2 = kd_StrBuilder_build(kd_g, kd_a);
    kd_StrBuilder_deinit(kd_g, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s2);
    kd_struct_StrBuilder kd_t2 = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_t2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"static inline ", .len = 14 }));
    kd_StrBuilder_append((&(kd_t2)), kd_a, kd_ec);
    kd_StrBuilder_append((&(kd_t2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" *", .len = 2 }));
    kd_StrBuilder_append((&(kd_t2)), kd_a, kd_cn);
    kd_StrBuilder_append((&(kd_t2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_at(const ", .len = 10 }));
    kd_StrBuilder_append((&(kd_t2)), kd_a, kd_cn);
    kd_StrBuilder_append((&(kd_t2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" *a, int64_t i) { if (i < 0 || (uint64_t)i >= ", .len = 46 }));
    kd_StrBuilder_append_i64((&(kd_t2)), kd_a, kd_alen);
    kd_StrBuilder_append((&(kd_t2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)") { fputs(\"panic: array index out of bounds\\n\", stderr); exit(101); } return (", .len = 78 }));
    kd_StrBuilder_append((&(kd_t2)), kd_a, kd_ec);
    kd_StrBuilder_append((&(kd_t2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" *)a->data + i; }", .len = 17 }));
    kd_slice_uint8_t kd_s3 = kd_StrBuilder_build(kd_t2, kd_a);
    kd_StrBuilder_deinit(kd_t2, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s3);
}

void kd_Em_emit_type_defs(kd_struct_Em* kd_self, kd_allocator kd_a) {
    if (((((((((*(kd_self)).kd_sl_len == 0) && ((*(kd_self)).kd_ar_count == 0)) && ((*(kd_self)).kd_st_count == 0)) && ((*(kd_self)).kd_en_count == 0)) && ((*(kd_self)).kd_opt_count == 0)) && ((*(kd_self)).kd_eu_count == 0)) && ((*(kd_self)).kd_un_count == 0))) {
        return;
    }
    uintptr_t kd_total = (((((((*(kd_self)).kd_en_count + (*(kd_self)).kd_st_count) + (*(kd_self)).kd_opt_count) + (*(kd_self)).kd_eu_count) + (*(kd_self)).kd_un_count) + (*(kd_self)).kd_ar_count) + (*(kd_self)).kd_sl_len);
    kd_slice_bool kd_seen = kd_slice_bool_alloc((uintptr_t)(kd_total));
    uintptr_t kd_si = 0;
    while ((kd_si < kd_total)) {
        { int64_t __kd_idx0 = (kd_si); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_seen).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_seen).ptr[__kd_idx0] = (false); }
        kd_si = kd_si + (1);
    }
    uintptr_t kd_en_i = 0;
    while ((kd_en_i < (*(kd_self)).kd_en_count)) {
        kd_Em_visit_type_def(kd_self, kd_a, kd_seen, (kd_ET_ENUM_BASE + ((int64_t)(kd_en_i))));
        kd_en_i = kd_en_i + (1);
    }
    uintptr_t kd_st_i = 0;
    while ((kd_st_i < (*(kd_self)).kd_st_count)) {
        kd_Em_visit_type_def(kd_self, kd_a, kd_seen, (kd_ET_STRUCT_BASE + ((int64_t)(kd_st_i))));
        kd_st_i = kd_st_i + (1);
    }
    uintptr_t kd_op_i = 0;
    while ((kd_op_i < (*(kd_self)).kd_opt_count)) {
        kd_Em_visit_type_def(kd_self, kd_a, kd_seen, (kd_ET_OPT_BASE + ((int64_t)(kd_op_i))));
        kd_op_i = kd_op_i + (1);
    }
    uintptr_t kd_eu_i = 0;
    while ((kd_eu_i < (*(kd_self)).kd_eu_count)) {
        kd_Em_visit_type_def(kd_self, kd_a, kd_seen, (kd_ET_ERRU_BASE + ((int64_t)(kd_eu_i))));
        kd_eu_i = kd_eu_i + (1);
    }
    uintptr_t kd_un_i = 0;
    while ((kd_un_i < (*(kd_self)).kd_un_count)) {
        kd_Em_visit_type_def(kd_self, kd_a, kd_seen, (kd_ET_UNION_BASE + ((int64_t)(kd_un_i))));
        kd_un_i = kd_un_i + (1);
    }
    uintptr_t kd_ai = 0;
    while ((kd_ai < (*(kd_self)).kd_ar_count)) {
        kd_Em_visit_type_def(kd_self, kd_a, kd_seen, (kd_ET_ARR_BASE + ((int64_t)(kd_ai))));
        kd_ai = kd_ai + (1);
    }
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_sl_len)) {
        kd_Em_visit_type_def(kd_self, kd_a, kd_seen, kd_et_slice_of(kd_slice_int64_t_get((*(kd_self)).kd_slices, kd_i)));
        kd_i = kd_i + (1);
    }
    free((kd_seen).ptr);
    bool kd_has_u8 = false;
    uintptr_t kd_hi = 0;
    while ((kd_hi < (*(kd_self)).kd_sl_len)) {
        if ((kd_slice_int64_t_get((*(kd_self)).kd_slices, kd_hi) == kd_ET_U8)) {
            kd_has_u8 = true;
        }
        kd_hi = kd_hi + (1);
    }
    if (((*(kd_self)).kd_uses_panic && kd_has_u8)) {
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_Noreturn void kd_panic(kd_slice_uint8_t m) { fwrite(m.ptr, 1, m.len, stderr); fputc(0x0a, stderr); exit(101); }", .len = 112 }));
    }
    if (((*(kd_self)).kd_uses_io && kd_has_u8)) {
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"static kd_slice_uint8_t kd_read_file(kd_allocator a, kd_slice_uint8_t path) { (void)a; kd_slice_uint8_t r; r.ptr = 0; r.len = 0; char* p = (char*)malloc(path.len + 1); if (!p) return r; for (uintptr_t i = 0; i < path.len; i++) p[i] = (char)path.ptr[i]; p[path.len] = 0; FILE* f = fopen(p, \"rb\"); free(p); if (!f) return r; if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return r; } long sz = ftell(f); if (sz < 0) { fclose(f); return r; } fseek(f, 0, SEEK_SET); uint8_t* buf = (uint8_t*)malloc((uintptr_t)sz + 1); if (!buf) { fclose(f); return r; } size_t got = fread(buf, 1, (size_t)sz, f); fclose(f); r.ptr = buf; r.len = (uintptr_t)got; return r; }", .len = 649 }));
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"static kd_slice_uint8_t kd_read_line(kd_allocator a) { (void)a; uintptr_t cap = 64, len = 0; uint8_t* buf = (uint8_t*)malloc(cap); kd_slice_uint8_t r; r.ptr = buf; r.len = 0; if (!buf) return r; int c; while ((c = getchar()) != EOF && c != 10) { if (len + 1 > cap) { cap *= 2; uint8_t* nb = (uint8_t*)realloc(buf, cap); if (!nb) { r.ptr = buf; r.len = len; return r; } buf = nb; } buf[len++] = (uint8_t)c; } r.ptr = buf; r.len = len; return r; }", .len = 445 }));
    }
    if (((*(kd_self)).kd_uses_fileout && kd_has_u8)) {
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"static int kd_write_file(kd_slice_uint8_t path, kd_slice_uint8_t data, int append) { char* p = (char*)malloc(path.len + 1); if (!p) return 0; for (uintptr_t i = 0; i < path.len; i++) p[i] = (char)path.ptr[i]; p[path.len] = 0; FILE* f = fopen(p, append ? \"ab\" : \"wb\"); free(p); if (!f) return 0; size_t put = data.len ? fwrite(data.ptr, 1, data.len, f) : 0; int ok = (put == data.len); if (fclose(f) != 0) ok = 0; return ok; }", .len = 425 }));
    }
    if (((*(kd_self)).kd_uses_arg && kd_has_u8)) {
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"static kd_slice_uint8_t kd_arg(kd_allocator a, int64_t i) { (void)a; kd_slice_uint8_t r; r.ptr = 0; r.len = 0; if (i < 0 || i >= (int64_t)kd_argc_v || !kd_argv_v) return r; const char* s = kd_argv_v[i]; size_t n = strlen(s); uint8_t* buf = (uint8_t*)malloc(n + 1); if (!buf) return r; for (size_t j = 0; j < n; j++) buf[j] = (uint8_t)s[j]; r.ptr = buf; r.len = (uintptr_t)n; return r; }", .len = 386 }));
    }
    kd_Em_blank(kd_self, kd_a);
}

int64_t kd_Em_type_def_slot(kd_struct_Em* kd_self, int64_t kd_t) {
    if (kd_et_is_enum(kd_t)) {
        return ((kd_t - kd_ET_ENUM_BASE));
    }
    if (kd_et_is_struct(kd_t)) {
        return ((((int64_t)((*(kd_self)).kd_en_count)) + (kd_t - kd_ET_STRUCT_BASE)));
    }
    if (kd_et_is_opt(kd_t)) {
        return ((((int64_t)(((*(kd_self)).kd_en_count + (*(kd_self)).kd_st_count))) + (kd_t - kd_ET_OPT_BASE)));
    }
    if (kd_et_is_erru(kd_t)) {
        return ((((int64_t)((((*(kd_self)).kd_en_count + (*(kd_self)).kd_st_count) + (*(kd_self)).kd_opt_count))) + (kd_t - kd_ET_ERRU_BASE)));
    }
    if (kd_et_is_union(kd_t)) {
        return ((((int64_t)(((((*(kd_self)).kd_en_count + (*(kd_self)).kd_st_count) + (*(kd_self)).kd_opt_count) + (*(kd_self)).kd_eu_count))) + (kd_t - kd_ET_UNION_BASE)));
    }
    if (kd_et_is_arr(kd_t)) {
        return ((((int64_t)((((((*(kd_self)).kd_en_count + (*(kd_self)).kd_st_count) + (*(kd_self)).kd_opt_count) + (*(kd_self)).kd_eu_count) + (*(kd_self)).kd_un_count))) + (kd_t - kd_ET_ARR_BASE)));
    }
    int64_t kd_e = kd_et_slice_elem(kd_t);
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_sl_len)) {
        if ((kd_slice_int64_t_get((*(kd_self)).kd_slices, kd_i) == kd_e)) {
            return (((int64_t)((((((((*(kd_self)).kd_en_count + (*(kd_self)).kd_st_count) + (*(kd_self)).kd_opt_count) + (*(kd_self)).kd_eu_count) + (*(kd_self)).kd_un_count) + (*(kd_self)).kd_ar_count) + kd_i))));
        }
        kd_i = kd_i + (1);
    }
    return ((0 - 1));
}

void kd_Em_visit_type_def(kd_struct_Em* kd_self, kd_allocator kd_a, kd_slice_bool kd_seen, int64_t kd_t) {
    int64_t kd_slot = kd_Em_type_def_slot(kd_self, kd_t);
    if ((kd_slot < 0)) {
        return;
    }
    if (kd_slice_bool_get(kd_seen, ((uintptr_t)(kd_slot)))) {
        return;
    }
    { int64_t __kd_idx0 = (((uintptr_t)(kd_slot))); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_seen).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_seen).ptr[__kd_idx0] = (true); }
    if (kd_et_is_enum(kd_t)) {
        kd_Em_emit_one_enum(kd_self, kd_a, kd_t);
        return;
    }
    if (kd_et_is_opt(kd_t)) {
        int64_t kd_oin = kd_Em_opt_inner_of(kd_self, kd_t);
        if (((((((kd_et_is_struct(kd_oin) || kd_et_is_arr(kd_oin)) || kd_et_is_slice(kd_oin)) || kd_et_is_enum(kd_oin)) || kd_et_is_opt(kd_oin)) || kd_et_is_erru(kd_oin)) || kd_et_is_union(kd_oin))) {
            kd_Em_visit_type_def(kd_self, kd_a, kd_seen, kd_oin);
        }
        kd_Em_emit_one_optional(kd_self, kd_a, kd_t);
        return;
    }
    if (kd_et_is_erru(kd_t)) {
        int64_t kd_epl = kd_Em_eu_payload_of(kd_self, kd_t);
        if (((((((kd_et_is_struct(kd_epl) || kd_et_is_arr(kd_epl)) || kd_et_is_slice(kd_epl)) || kd_et_is_enum(kd_epl)) || kd_et_is_opt(kd_epl)) || kd_et_is_erru(kd_epl)) || kd_et_is_union(kd_epl))) {
            kd_Em_visit_type_def(kd_self, kd_a, kd_seen, kd_epl);
        }
        kd_Em_emit_one_error_union(kd_self, kd_a, kd_t);
        return;
    }
    if (kd_et_is_union(kd_t)) {
        uintptr_t kd_ui = ((uintptr_t)((kd_t - kd_ET_UNION_BASE)));
        uintptr_t kd_ustart = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_un_v_start, kd_ui)));
        uintptr_t kd_un = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_un_v_count, kd_ui)));
        uintptr_t kd_uj = 0;
        while ((kd_uj < kd_un)) {
            int64_t kd_upt = kd_slice_int64_t_get((*(kd_self)).kd_uv_ty, (kd_ustart + kd_uj));
            if (((((((kd_et_is_struct(kd_upt) || kd_et_is_arr(kd_upt)) || kd_et_is_slice(kd_upt)) || kd_et_is_enum(kd_upt)) || kd_et_is_opt(kd_upt)) || kd_et_is_erru(kd_upt)) || kd_et_is_union(kd_upt))) {
                kd_Em_visit_type_def(kd_self, kd_a, kd_seen, kd_upt);
            }
            kd_uj = kd_uj + (1);
        }
        kd_Em_emit_one_union(kd_self, kd_a, kd_t);
        return;
    }
    if (kd_et_is_struct(kd_t)) {
        uintptr_t kd_i = ((uintptr_t)((kd_t - kd_ET_STRUCT_BASE)));
        uintptr_t kd_start = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_st_f_start, kd_i)));
        uintptr_t kd_n = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_st_f_count, kd_i)));
        uintptr_t kd_j = 0;
        while ((kd_j < kd_n)) {
            int64_t kd_ft = kd_slice_int64_t_get((*(kd_self)).kd_sf_ty, (kd_start + kd_j));
            if (((((((kd_et_is_struct(kd_ft) || kd_et_is_arr(kd_ft)) || kd_et_is_slice(kd_ft)) || kd_et_is_enum(kd_ft)) || kd_et_is_opt(kd_ft)) || kd_et_is_erru(kd_ft)) || kd_et_is_union(kd_ft))) {
                kd_Em_visit_type_def(kd_self, kd_a, kd_seen, kd_ft);
            }
            kd_j = kd_j + (1);
        }
        kd_Em_emit_one_struct(kd_self, kd_a, kd_t);
        return;
    }
    if (kd_et_is_arr(kd_t)) {
        int64_t kd_ae = kd_Em_arr_elem_of(kd_self, kd_t);
        if (((((kd_et_is_struct(kd_ae) || kd_et_is_arr(kd_ae)) || kd_et_is_slice(kd_ae)) || kd_et_is_enum(kd_ae)) || kd_et_is_union(kd_ae))) {
            kd_Em_visit_type_def(kd_self, kd_a, kd_seen, kd_ae);
        }
        kd_Em_emit_one_array(kd_self, kd_a, kd_t);
        return;
    }
    int64_t kd_se = kd_et_slice_elem(kd_t);
    if (((((kd_et_is_struct(kd_se) || kd_et_is_arr(kd_se)) || kd_et_is_slice(kd_se)) || kd_et_is_enum(kd_se)) || kd_et_is_union(kd_se))) {
        kd_Em_visit_type_def(kd_self, kd_a, kd_seen, kd_se);
    }
    kd_Em_emit_one_slice(kd_self, kd_a, kd_se);
}

void kd_Em_emit_one_enum(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t) {
    uintptr_t kd_i = ((uintptr_t)((kd_t - kd_ET_ENUM_BASE)));
    uintptr_t kd_start = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_en_v_start, kd_i)));
    uintptr_t kd_n = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_en_v_count, kd_i)));
    kd_slice_uint8_t kd_cn = kd_Em_en_c_name(kd_self, kd_a, kd_t);
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"typedef enum { ", .len = 15 }));
    if ((kd_n == 0)) {
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_cn);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"__empty = 0", .len = 11 }));
    } else {
        uintptr_t kd_j = 0;
        while ((kd_j < kd_n)) {
            if ((kd_j > 0)) {
                kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)", ", .len = 2 }));
            }
            kd_StrBuilder_append((&(kd_sb)), kd_a, kd_cn);
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_", .len = 1 }));
            uintptr_t kd_voff = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_ev_name_off, (kd_start + kd_j))));
            uintptr_t kd_vlen = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_ev_name_len, (kd_start + kd_j))));
            kd_StrBuilder_append((&(kd_sb)), kd_a, (( (kd_voff) < 0 || ((kd_voff + kd_vlen)) < (kd_voff) || ((kd_voff + kd_vlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_voff), .len = ((kd_voff + kd_vlen)) - (kd_voff) }));
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = ", .len = 3 }));
            kd_StrBuilder_append_i64((&(kd_sb)), kd_a, kd_slice_int64_t_get((*(kd_self)).kd_ev_val, (kd_start + kd_j)));
            kd_j = kd_j + (1);
        }
    }
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" } ", .len = 3 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_cn);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
    kd_slice_uint8_t kd_out = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    kd_Em_line(kd_self, kd_a, kd_out);
}

void kd_Em_emit_one_union(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t) {
    uintptr_t kd_i = ((uintptr_t)((kd_t - kd_ET_UNION_BASE)));
    uintptr_t kd_start = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_un_v_start, kd_i)));
    uintptr_t kd_n = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_un_v_count, kd_i)));
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"typedef struct { int32_t tag; union { ", .len = 38 }));
    if ((kd_n == 0)) {
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"char _unused;", .len = 13 }));
    } else {
        uintptr_t kd_j = 0;
        while ((kd_j < kd_n)) {
            if ((kd_j > 0)) {
                kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" ", .len = 1 }));
            }
            kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_cty_of(kd_self, kd_a, kd_slice_int64_t_get((*(kd_self)).kd_uv_ty, (kd_start + kd_j))));
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" kd_", .len = 4 }));
            uintptr_t kd_noff = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_uv_name_off, (kd_start + kd_j))));
            uintptr_t kd_nlen = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_uv_name_len, (kd_start + kd_j))));
            kd_StrBuilder_append((&(kd_sb)), kd_a, (( (kd_noff) < 0 || ((kd_noff + kd_nlen)) < (kd_noff) || ((kd_noff + kd_nlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_noff), .len = ((kd_noff + kd_nlen)) - (kd_noff) }));
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
            kd_j = kd_j + (1);
        }
    }
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" } data; } ", .len = 11 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_un_c_name(kd_self, kd_a, kd_t));
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
    kd_slice_uint8_t kd_out = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    kd_Em_line(kd_self, kd_a, kd_out);
}

void kd_Em_emit_one_optional(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t) {
    kd_slice_uint8_t kd_oname = kd_Em_opt_c_name(kd_self, kd_a, kd_t);
    kd_slice_uint8_t kd_icty = kd_Em_cty_of(kd_self, kd_a, kd_Em_opt_inner_of(kd_self, kd_t));
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"typedef struct { bool has; ", .len = 27 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_icty);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" val; } ", .len = 8 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_oname);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
    kd_slice_uint8_t kd_s1 = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s1);
    kd_struct_StrBuilder kd_g = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_g)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"static inline ", .len = 14 }));
    kd_StrBuilder_append((&(kd_g)), kd_a, kd_icty);
    kd_StrBuilder_append((&(kd_g)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" ", .len = 1 }));
    kd_StrBuilder_append((&(kd_g)), kd_a, kd_oname);
    kd_StrBuilder_append((&(kd_g)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_orelse(", .len = 8 }));
    kd_StrBuilder_append((&(kd_g)), kd_a, kd_oname);
    kd_StrBuilder_append((&(kd_g)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" o, ", .len = 4 }));
    kd_StrBuilder_append((&(kd_g)), kd_a, kd_icty);
    kd_StrBuilder_append((&(kd_g)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" d) { return o.has ? o.val : d; }", .len = 33 }));
    kd_slice_uint8_t kd_s2 = kd_StrBuilder_build(kd_g, kd_a);
    kd_StrBuilder_deinit(kd_g, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s2);
    kd_struct_StrBuilder kd_h = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_h)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"static inline ", .len = 14 }));
    kd_StrBuilder_append((&(kd_h)), kd_a, kd_icty);
    kd_StrBuilder_append((&(kd_h)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" ", .len = 1 }));
    kd_StrBuilder_append((&(kd_h)), kd_a, kd_oname);
    kd_StrBuilder_append((&(kd_h)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_unwrap(", .len = 8 }));
    kd_StrBuilder_append((&(kd_h)), kd_a, kd_oname);
    kd_StrBuilder_append((&(kd_h)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" o) { if (!o.has) { fputs(\"panic: unwrapped a null optional\\n\", stderr); exit(101); } return o.val; }", .len = 101 }));
    kd_slice_uint8_t kd_s3 = kd_StrBuilder_build(kd_h, kd_a);
    kd_StrBuilder_deinit(kd_h, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s3);
}

void kd_Em_emit_one_error_union(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t) {
    kd_slice_uint8_t kd_ename = kd_Em_eu_c_name(kd_self, kd_a, kd_t);
    int64_t kd_pl = kd_Em_eu_payload_of(kd_self, kd_t);
    if ((kd_pl == kd_ET_VOID)) {
        kd_struct_StrBuilder kd_sbv = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sbv)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"typedef struct { int32_t err; } ", .len = 32 }));
        kd_StrBuilder_append((&(kd_sbv)), kd_a, kd_ename);
        kd_StrBuilder_append((&(kd_sbv)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
        kd_slice_uint8_t kd_sv = kd_StrBuilder_build(kd_sbv, kd_a);
        kd_StrBuilder_deinit(kd_sbv, kd_a);
        kd_Em_line(kd_self, kd_a, kd_sv);
        return;
    }
    kd_slice_uint8_t kd_pcty = kd_Em_cty_of(kd_self, kd_a, kd_pl);
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"typedef struct { int32_t err; ", .len = 30 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_pcty);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" val; } ", .len = 8 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_ename);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
    kd_slice_uint8_t kd_s1 = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s1);
    kd_struct_StrBuilder kd_g = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_g)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"static inline ", .len = 14 }));
    kd_StrBuilder_append((&(kd_g)), kd_a, kd_pcty);
    kd_StrBuilder_append((&(kd_g)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" ", .len = 1 }));
    kd_StrBuilder_append((&(kd_g)), kd_a, kd_ename);
    kd_StrBuilder_append((&(kd_g)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_catch(", .len = 7 }));
    kd_StrBuilder_append((&(kd_g)), kd_a, kd_ename);
    kd_StrBuilder_append((&(kd_g)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" e, ", .len = 4 }));
    kd_StrBuilder_append((&(kd_g)), kd_a, kd_pcty);
    kd_StrBuilder_append((&(kd_g)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" d) { return e.err == 0 ? e.val : d; }", .len = 38 }));
    kd_slice_uint8_t kd_s2 = kd_StrBuilder_build(kd_g, kd_a);
    kd_StrBuilder_deinit(kd_g, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s2);
}

void kd_Em_emit_one_struct(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_t) {
    uintptr_t kd_i = ((uintptr_t)((kd_t - kd_ET_STRUCT_BASE)));
    uintptr_t kd_start = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_st_f_start, kd_i)));
    uintptr_t kd_n = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_st_f_count, kd_i)));
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"typedef struct { ", .len = 17 }));
    if ((kd_n == 0)) {
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"char _unused;", .len = 13 }));
    } else {
        uintptr_t kd_j = 0;
        while ((kd_j < kd_n)) {
            if ((kd_j > 0)) {
                kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" ", .len = 1 }));
            }
            kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_cty_of(kd_self, kd_a, kd_slice_int64_t_get((*(kd_self)).kd_sf_ty, (kd_start + kd_j))));
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" kd_", .len = 4 }));
            uintptr_t kd_noff = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_sf_name_off, (kd_start + kd_j))));
            uintptr_t kd_nlen = ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_sf_name_len, (kd_start + kd_j))));
            kd_StrBuilder_append((&(kd_sb)), kd_a, (( (kd_noff) < 0 || ((kd_noff + kd_nlen)) < (kd_noff) || ((kd_noff + kd_nlen)) > (((*(kd_self)).kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = ((*(kd_self)).kd_src).ptr + (kd_noff), .len = ((kd_noff + kd_nlen)) - (kd_noff) }));
            kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
            kd_j = kd_j + (1);
        }
    }
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" } ", .len = 3 }));
    kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_st_c_name(kd_self, kd_a, kd_t));
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
    kd_slice_uint8_t kd_out = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    kd_Em_line(kd_self, kd_a, kd_out);
}

void kd_Em_emit_prelude(kd_struct_Em* kd_self, kd_allocator kd_a) {
    kd_Em_put(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"#include <stdint.h>\n", .len = 20 }));
    kd_Em_put(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"#include <stdbool.h>\n", .len = 21 }));
    kd_Em_put(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"#include <stdio.h>\n", .len = 19 }));
    kd_Em_put(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"#include <stdlib.h>\n", .len = 20 }));
    kd_Em_put(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"#include <string.h>\n", .len = 20 }));
    kd_Em_put(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"#include <time.h>\n", .len = 18 }));
    kd_Em_put(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"typedef struct { int _unused; } kd_allocator;\n", .len = 46 }));
    kd_Em_put(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"static void kd_print(long long v) { printf(\"%lld\\n\", v); }\n", .len = 59 }));
    kd_Em_put(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"static void kd_print_f64(double x) { printf(\"%g\\n\", x); }\n", .len = 58 }));
    kd_Em_put(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_Noreturn void kd_unreachable(void) { fputs(\"reached unreachable code\\n\", stderr); exit(101); }\n", .len = 96 }));
    if ((*(kd_self)).kd_uses_argv) {
        kd_Em_put(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"static int kd_argc_v = 0;\nstatic char **kd_argv_v = 0;\n", .len = 55 }));
    }
    kd_Em_blank(kd_self, kd_a);
}

void kd_Em_ct_collect(kd_struct_Em* kd_self, kd_allocator kd_a) {
    int32_t kd_cur = (*(kd_self)).kd_root;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u = ((uintptr_t)(kd_cur));
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_CONST)) {
            kd_struct_EvRes kd_v = kd_Em_eval(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b);
            if ((kd_v).kd_ok) {
                kd_Em_push_const(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen, (kd_v).kd_isb, (kd_v).kd_val);
            }
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_next;
    }
}

void kd_Em_emit_consts(kd_struct_Em* kd_self, kd_allocator kd_a) {
    bool kd_any = false;
    int32_t kd_cur = (*(kd_self)).kd_root;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u = ((uintptr_t)(kd_cur));
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_CONST)) {
            uintptr_t kd_ci = 0;
            bool kd_found = false;
            kd_struct_EvRes kd_v = kd_ev_err();
            while ((kd_ci < (*(kd_self)).kd_ct_len)) {
                if ((((kd_slice_struct_CEnt_get((*(kd_self)).kd_consts, kd_ci)).kd_off == (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xoff) && ((kd_slice_struct_CEnt_get((*(kd_self)).kd_consts, kd_ci)).kd_len == (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_xlen))) {
                    kd_v = ((kd_struct_EvRes){ .kd_ok = true, .kd_isb = (kd_slice_struct_CEnt_get((*(kd_self)).kd_consts, kd_ci)).kd_isb, .kd_val = (kd_slice_struct_CEnt_get((*(kd_self)).kd_consts, kd_ci)).kd_val });
                    kd_found = true;
                    break;
                }
                kd_ci = kd_ci + (1);
            }
            if (kd_found) {
                kd_slice_uint8_t kd_ct = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"", .len = 0 });
                if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a >= 0)) {
                    kd_ct = kd_Em_cty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a);
                } else if ((kd_v).kd_isb) {
                    kd_ct = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"bool", .len = 4 });
                } else {
                    kd_ct = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"int64_t", .len = 7 });
                }
                kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
                kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"static const ", .len = 13 }));
                kd_StrBuilder_append((&(kd_sb)), kd_a, kd_ct);
                kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" kd_", .len = 4 }));
                kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_xname(kd_self, kd_cur));
                kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" = ", .len = 3 }));
                kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_const_literal(kd_self, kd_a, kd_v));
                kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
                kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
                kd_StrBuilder_deinit(kd_sb, kd_a);
                kd_Em_line(kd_self, kd_a, kd_s);
                kd_any = true;
            }
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_next;
    }
    if (kd_any) {
        kd_Em_blank(kd_self, kd_a);
    }
}

void kd_Em_emit_forward_decls(kd_struct_Em* kd_self, kd_allocator kd_a) {
    bool kd_any = false;
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_fn_len)) {
        if ((!(kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_live)) {
            kd_i = kd_i + (1);
            continue;
        }
        int32_t kd_fnode = (kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_node;
        uintptr_t kd_u = ((uintptr_t)(kd_fnode));
        kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_cty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b));
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" kd_", .len = 4 }));
        kd_StrBuilder_append((&(kd_sb)), kd_a, kd_Em_xname(kd_self, kd_fnode));
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(", .len = 1 }));
        kd_Em_put_params(kd_self, kd_a, (&(kd_sb)), kd_fnode);
        kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)");", .len = 2 }));
        kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
        kd_StrBuilder_deinit(kd_sb, kd_a);
        kd_Em_line(kd_self, kd_a, kd_s);
        kd_any = true;
        kd_i = kd_i + (1);
    }
    uintptr_t kd_ii = 0;
    while ((kd_ii < (*(kd_self)).kd_in_count)) {
        uintptr_t kd_is0 = (*(kd_self)).kd_sb_start;
        uintptr_t kd_is1 = (*(kd_self)).kd_sb_end;
        uintptr_t kd_icand = (*(kd_self)).kd_sb_len;
        kd_Em_sb_activate_inst(kd_self, kd_a, kd_ii);
        int32_t kd_ign = kd_slice_int32_t_get((*(kd_self)).kd_gf_node, ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_in_gf, kd_ii))));
        kd_struct_StrBuilder kd_isb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_isb)), kd_a, kd_Em_cty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_ign)))).kd_b));
        kd_StrBuilder_append((&(kd_isb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" kd_", .len = 4 }));
        kd_StrBuilder_append((&(kd_isb)), kd_a, kd_Em_inst_suffix(kd_self, kd_a, kd_slice_int64_t_get((*(kd_self)).kd_in_gf, kd_ii), (*(kd_self)).kd_sb_start, (*(kd_self)).kd_sb_end));
        kd_StrBuilder_append((&(kd_isb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(", .len = 1 }));
        kd_Em_put_params(kd_self, kd_a, (&(kd_isb)), kd_ign);
        kd_StrBuilder_append((&(kd_isb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)");", .len = 2 }));
        kd_slice_uint8_t kd_is2 = kd_StrBuilder_build(kd_isb, kd_a);
        kd_StrBuilder_deinit(kd_isb, kd_a);
        kd_Em_line(kd_self, kd_a, kd_is2);
        ((*(kd_self)).kd_sb_start) = (kd_is0);
        ((*(kd_self)).kd_sb_end) = (kd_is1);
        ((*(kd_self)).kd_sb_len) = (kd_icand);
        kd_any = true;
        kd_ii = kd_ii + (1);
    }
    uintptr_t kd_mi = 0;
    while ((kd_mi < (*(kd_self)).kd_mt_count)) {
        if ((kd_slice_int64_t_get((*(kd_self)).kd_mt_si, kd_mi) >= 0)) {
            kd_mi = kd_mi + (1);
            continue;
        }
        if ((!kd_slice_bool_get((*(kd_self)).kd_mt_live, kd_mi))) {
            kd_mi = kd_mi + (1);
            continue;
        }
        int64_t kd_svsd = (*(kd_self)).kd_self_code;
        ((*(kd_self)).kd_self_code) = (kd_slice_int64_t_get((*(kd_self)).kd_mt_sid, kd_mi));
        int32_t kd_mnode = kd_slice_int32_t_get((*(kd_self)).kd_mt_node, kd_mi);
        uintptr_t kd_mu = ((uintptr_t)(kd_mnode));
        kd_struct_StrBuilder kd_sb2 = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_sb2)), kd_a, kd_Em_cty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_mu)).kd_b));
        kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" kd_", .len = 4 }));
        kd_StrBuilder_append((&(kd_sb2)), kd_a, kd_Em_st_name_of(kd_self, kd_slice_int64_t_get((*(kd_self)).kd_mt_sid, kd_mi)));
        kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_", .len = 1 }));
        kd_StrBuilder_append((&(kd_sb2)), kd_a, kd_Em_xname(kd_self, kd_mnode));
        kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(", .len = 1 }));
        kd_Em_put_params(kd_self, kd_a, (&(kd_sb2)), kd_mnode);
        kd_StrBuilder_append((&(kd_sb2)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)");", .len = 2 }));
        kd_slice_uint8_t kd_s2 = kd_StrBuilder_build(kd_sb2, kd_a);
        kd_StrBuilder_deinit(kd_sb2, kd_a);
        kd_Em_line(kd_self, kd_a, kd_s2);
        ((*(kd_self)).kd_self_code) = (kd_svsd);
        kd_any = true;
        kd_mi = kd_mi + (1);
    }
    uintptr_t kd_di = 0;
    while ((kd_di < (*(kd_self)).kd_si_count)) {
        uintptr_t kd_ds0 = (*(kd_self)).kd_sb_start;
        uintptr_t kd_ds1 = (*(kd_self)).kd_sb_end;
        uintptr_t kd_dcand = (*(kd_self)).kd_sb_len;
        int64_t kd_dself = (*(kd_self)).kd_self_code;
        kd_Em_sb_activate_si(kd_self, kd_a, kd_di);
        int32_t kd_dstn = kd_Em_tc_struct_node(kd_self, kd_slice_int64_t_get((*(kd_self)).kd_si_tc, kd_di));
        int32_t kd_dm = (0 - 1);
        if ((kd_dstn >= 0)) {
            kd_dm = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_dstn)))).kd_b;
        }
        while ((kd_dm >= 0)) {
            uintptr_t kd_dmu = ((uintptr_t)(kd_dm));
            kd_struct_StrBuilder kd_sb3 = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_sb3)), kd_a, kd_Em_cty(kd_self, kd_a, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_dmu)).kd_b));
            kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" kd_", .len = 4 }));
            kd_StrBuilder_append((&(kd_sb3)), kd_a, kd_Em_st_name_of(kd_self, kd_slice_int64_t_get((*(kd_self)).kd_si_st, kd_di)));
            kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_", .len = 1 }));
            kd_StrBuilder_append((&(kd_sb3)), kd_a, kd_Em_xname(kd_self, kd_dm));
            kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(", .len = 1 }));
            kd_Em_put_params(kd_self, kd_a, (&(kd_sb3)), kd_dm);
            kd_StrBuilder_append((&(kd_sb3)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)");", .len = 2 }));
            kd_slice_uint8_t kd_s3 = kd_StrBuilder_build(kd_sb3, kd_a);
            kd_StrBuilder_deinit(kd_sb3, kd_a);
            kd_Em_line(kd_self, kd_a, kd_s3);
            kd_any = true;
            kd_dm = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_dmu)).kd_next;
        }
        ((*(kd_self)).kd_sb_start) = (kd_ds0);
        ((*(kd_self)).kd_sb_end) = (kd_ds1);
        ((*(kd_self)).kd_sb_len) = (kd_dcand);
        ((*(kd_self)).kd_self_code) = (kd_dself);
        kd_di = kd_di + (1);
    }
    if (kd_any) {
        kd_Em_blank(kd_self, kd_a);
    }
}

kd_slice_uint8_t kd_Em_st_name_of(kd_struct_Em* kd_self, int64_t kd_scode) {
    return (kd_Em_st_name_text(kd_self, ((uintptr_t)((kd_scode - kd_ET_STRUCT_BASE)))));
}

void kd_Em_emit_func_defs(kd_struct_Em* kd_self, kd_allocator kd_a) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_fn_len)) {
        if ((!(kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_live)) {
            kd_i = kd_i + (1);
            continue;
        }
        kd_Em_emit_func(kd_self, kd_a, (kd_slice_struct_FnSig_get((*(kd_self)).kd_fns, kd_i)).kd_node);
        kd_Em_blank(kd_self, kd_a);
        kd_i = kd_i + (1);
    }
    uintptr_t kd_mi = 0;
    while ((kd_mi < (*(kd_self)).kd_mt_count)) {
        if ((kd_slice_int64_t_get((*(kd_self)).kd_mt_si, kd_mi) >= 0)) {
            kd_mi = kd_mi + (1);
            continue;
        }
        if ((!kd_slice_bool_get((*(kd_self)).kd_mt_live, kd_mi))) {
            kd_mi = kd_mi + (1);
            continue;
        }
        int64_t kd_svse = (*(kd_self)).kd_self_code;
        ((*(kd_self)).kd_self_code) = (kd_slice_int64_t_get((*(kd_self)).kd_mt_sid, kd_mi));
        kd_struct_StrBuilder kd_pfx = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_pfx)), kd_a, kd_Em_st_name_of(kd_self, kd_slice_int64_t_get((*(kd_self)).kd_mt_sid, kd_mi)));
        kd_StrBuilder_append((&(kd_pfx)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_", .len = 1 }));
        kd_slice_uint8_t kd_pl = kd_StrBuilder_build(kd_pfx, kd_a);
        kd_StrBuilder_deinit(kd_pfx, kd_a);
        kd_Em_emit_func_named(kd_self, kd_a, kd_slice_int32_t_get((*(kd_self)).kd_mt_node, kd_mi), kd_pl, kd_Em_xname(kd_self, kd_slice_int32_t_get((*(kd_self)).kd_mt_node, kd_mi)));
        kd_Em_blank(kd_self, kd_a);
        free((kd_pl).ptr);
        ((*(kd_self)).kd_self_code) = (kd_svse);
        kd_mi = kd_mi + (1);
    }
    uintptr_t kd_ii = 0;
    while ((kd_ii < (*(kd_self)).kd_in_count)) {
        uintptr_t kd_is0 = (*(kd_self)).kd_sb_start;
        uintptr_t kd_is1 = (*(kd_self)).kd_sb_end;
        uintptr_t kd_icand = (*(kd_self)).kd_sb_len;
        kd_Em_sb_activate_inst(kd_self, kd_a, kd_ii);
        int32_t kd_ign = kd_slice_int32_t_get((*(kd_self)).kd_gf_node, ((uintptr_t)(kd_slice_int64_t_get((*(kd_self)).kd_in_gf, kd_ii))));
        kd_slice_uint8_t kd_isuf = kd_Em_inst_suffix(kd_self, kd_a, kd_slice_int64_t_get((*(kd_self)).kd_in_gf, kd_ii), (*(kd_self)).kd_sb_start, (*(kd_self)).kd_sb_end);
        kd_Em_emit_func_named(kd_self, kd_a, kd_ign, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"", .len = 0 }), kd_isuf);
        kd_Em_blank(kd_self, kd_a);
        ((*(kd_self)).kd_sb_start) = (kd_is0);
        ((*(kd_self)).kd_sb_end) = (kd_is1);
        ((*(kd_self)).kd_sb_len) = (kd_icand);
        kd_ii = kd_ii + (1);
    }
    uintptr_t kd_fi = 0;
    while ((kd_fi < (*(kd_self)).kd_si_count)) {
        uintptr_t kd_fs0 = (*(kd_self)).kd_sb_start;
        uintptr_t kd_fs1 = (*(kd_self)).kd_sb_end;
        uintptr_t kd_fcand = (*(kd_self)).kd_sb_len;
        int64_t kd_fself = (*(kd_self)).kd_self_code;
        kd_Em_sb_activate_si(kd_self, kd_a, kd_fi);
        int32_t kd_fstn = kd_Em_tc_struct_node(kd_self, kd_slice_int64_t_get((*(kd_self)).kd_si_tc, kd_fi));
        int32_t kd_fm = (0 - 1);
        if ((kd_fstn >= 0)) {
            kd_fm = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_fstn)))).kd_b;
        }
        while ((kd_fm >= 0)) {
            uintptr_t kd_fmu = ((uintptr_t)(kd_fm));
            kd_struct_StrBuilder kd_fpfx = kd_StrBuilder_init(kd_a);
            kd_StrBuilder_append((&(kd_fpfx)), kd_a, kd_Em_st_name_of(kd_self, kd_slice_int64_t_get((*(kd_self)).kd_si_st, kd_fi)));
            kd_StrBuilder_append((&(kd_fpfx)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"_", .len = 1 }));
            kd_slice_uint8_t kd_fpl = kd_StrBuilder_build(kd_fpfx, kd_a);
            kd_StrBuilder_deinit(kd_fpfx, kd_a);
            kd_Em_emit_func_named(kd_self, kd_a, kd_fm, kd_fpl, kd_Em_xname(kd_self, kd_fm));
            kd_Em_blank(kd_self, kd_a);
            free((kd_fpl).ptr);
            kd_fm = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_fmu)).kd_next;
        }
        ((*(kd_self)).kd_sb_start) = (kd_fs0);
        ((*(kd_self)).kd_sb_end) = (kd_fs1);
        ((*(kd_self)).kd_sb_len) = (kd_fcand);
        ((*(kd_self)).kd_self_code) = (kd_fself);
        kd_fi = kd_fi + (1);
    }
}

void kd_Em_emit_program_main(kd_struct_Em* kd_self, kd_allocator kd_a) {
    bool kd_is_int = false;
    int32_t kd_cur = (*(kd_self)).kd_root;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u = ((uintptr_t)(kd_cur));
        if ((((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_FN) && kd_str_eq(kd_Em_xname(kd_self, kd_cur), ((kd_slice_uint8_t){ .ptr = (uint8_t *)"main", .len = 4 })))) {
            int64_t kd_rt = kd_et_from_name(kd_Em_xname(kd_self, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_b));
            kd_is_int = kd_et_is_int(kd_rt);
            break;
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_next;
    }
    kd_slice_uint8_t kd_store = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(void)argc;(void)argv;", .len = 22 });
    if ((*(kd_self)).kd_uses_argv) {
        kd_store = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_argc_v = argc; kd_argv_v = argv;", .len = 35 });
    }
    if (kd_is_int) {
        kd_Em_put(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"int main(int argc, char **argv){ ", .len = 33 }));
        kd_Em_put(kd_self, kd_a, kd_store);
        kd_Em_put(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" return (int) kd_main(); }\n", .len = 27 }));
    } else {
        kd_Em_put(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"int main(int argc, char **argv){ ", .len = 33 }));
        kd_Em_put(kd_self, kd_a, kd_store);
        kd_Em_put(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" kd_main(); return 0; }\n", .len = 24 }));
    }
}

void kd_Em_emit_test_fn(kd_struct_Em* kd_self, kd_allocator kd_a, int64_t kd_idx, int32_t kd_tnode) {
    uintptr_t kd_u = ((uintptr_t)(kd_tnode));
    ((*(kd_self)).kd_sc_len) = (0);
    ((*(kd_self)).kd_df_len) = (0);
    ((*(kd_self)).kd_vt_len) = (0);
    ((*(kd_self)).kd_idx_count) = (0);
    ((*(kd_self)).kd_for_count) = (0);
    ((*(kd_self)).kd_if_count) = (0);
    ((*(kd_self)).kd_try_count) = (0);
    ((*(kd_self)).kd_catch_count) = (0);
    ((*(kd_self)).kd_cur_ret) = (kd_ET_I32);
    kd_struct_StrBuilder kd_sb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"static int kd_test_", .len = 19 }));
    kd_StrBuilder_append_i64((&(kd_sb)), kd_a, kd_idx);
    kd_StrBuilder_append((&(kd_sb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"(void) {", .len = 8 }));
    kd_slice_uint8_t kd_s = kd_StrBuilder_build(kd_sb, kd_a);
    kd_StrBuilder_deinit(kd_sb, kd_a);
    kd_Em_line(kd_self, kd_a, kd_s);
    {
        int64_t *__kd_pl0 = (&((*(kd_self)).kd_indent));
        *__kd_pl0 = *__kd_pl0 + (1);
    }
    kd_Em_push_scope(kd_self, kd_a, false, (0 - 1), (0 - 1));
    bool kd_diverged = false;
    int32_t kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_a)))).kd_a;
    while ((kd_cur >= 0)) {
        kd_diverged = kd_Em_emit_stmt(kd_self, kd_a, kd_cur);
        if (kd_diverged) {
            break;
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, ((uintptr_t)(kd_cur)))).kd_next;
    }
    if ((!kd_diverged)) {
        kd_Em_flush_current(kd_self, kd_a);
    }
    kd_Em_pop_scope(kd_self);
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"return 0;", .len = 9 }));
    {
        int64_t *__kd_pl1 = (&((*(kd_self)).kd_indent));
        *__kd_pl1 = *__kd_pl1 - (1);
    }
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"}", .len = 1 }));
}

void kd_Em_emit_test_harness(kd_struct_Em* kd_self, kd_allocator kd_a) {
    int64_t kd_total = 0;
    int32_t kd_cur = (*(kd_self)).kd_root;
    while ((kd_cur >= 0)) {
        uintptr_t kd_u = ((uintptr_t)(kd_cur));
        if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_kind == kd_ND_TEST)) {
            kd_Em_emit_test_fn(kd_self, kd_a, kd_total, kd_cur);
            kd_Em_blank(kd_self, kd_a);
            kd_total = kd_total + (1);
        }
        kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u)).kd_next;
    }
    if ((kd_total > 0)) {
        kd_struct_StrBuilder kd_nsb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_nsb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"static const char *kd_test_names[] = { ", .len = 39 }));
        bool kd_first = true;
        kd_cur = (*(kd_self)).kd_root;
        while ((kd_cur >= 0)) {
            uintptr_t kd_u2 = ((uintptr_t)(kd_cur));
            if (((kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u2)).kd_kind == kd_ND_TEST)) {
                if ((!kd_first)) {
                    kd_StrBuilder_append((&(kd_nsb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)", ", .len = 2 }));
                }
                kd_first = false;
                kd_slice_uint8_t kd_raw = kd_es_decode_str(kd_a, (*(kd_self)).kd_src, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u2)).kd_xoff, (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u2)).kd_xlen);
                kd_StrBuilder_append_byte((&(kd_nsb)), kd_a, 34);
                kd_StrBuilder_append((&(kd_nsb)), kd_a, kd_es_c_escape(kd_a, kd_raw));
                kd_StrBuilder_append_byte((&(kd_nsb)), kd_a, 34);
            }
            kd_cur = (kd_slice_struct_Node_get((*(kd_self)).kd_nodes, kd_u2)).kd_next;
        }
        kd_StrBuilder_append((&(kd_nsb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" };", .len = 3 }));
        kd_slice_uint8_t kd_ns = kd_StrBuilder_build(kd_nsb, kd_a);
        kd_StrBuilder_deinit(kd_nsb, kd_a);
        kd_Em_line(kd_self, kd_a, kd_ns);
        kd_struct_StrBuilder kd_fsb = kd_StrBuilder_init(kd_a);
        kd_StrBuilder_append((&(kd_fsb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"static int (*kd_test_fns[])(void) = { ", .len = 38 }));
        int64_t kd_i = 0;
        while ((kd_i < kd_total)) {
            if ((kd_i > 0)) {
                kd_StrBuilder_append((&(kd_fsb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)", ", .len = 2 }));
            }
            kd_StrBuilder_append((&(kd_fsb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_test_", .len = 8 }));
            kd_StrBuilder_append_i64((&(kd_fsb)), kd_a, kd_i);
            kd_i = kd_i + (1);
        }
        kd_StrBuilder_append((&(kd_fsb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)" };", .len = 3 }));
        kd_slice_uint8_t kd_fs = kd_StrBuilder_build(kd_fsb, kd_a);
        kd_StrBuilder_deinit(kd_fsb, kd_a);
        kd_Em_line(kd_self, kd_a, kd_fs);
    }
    kd_Em_blank(kd_self, kd_a);
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"int main(int argc, char **argv) {", .len = 33 }));
    {
        int64_t *__kd_pl0 = (&((*(kd_self)).kd_indent));
        *__kd_pl0 = *__kd_pl0 + (1);
    }
    if ((*(kd_self)).kd_uses_argv) {
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"kd_argc_v = argc; kd_argv_v = argv;", .len = 35 }));
    }
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"const char *filter = 0; int bench = 0;", .len = 38 }));
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"for (int ai = 1; ai < argc; ai++) {", .len = 35 }));
    {
        int64_t *__kd_pl1 = (&((*(kd_self)).kd_indent));
        *__kd_pl1 = *__kd_pl1 + (1);
    }
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"if (strcmp(argv[ai], \"--bench\") == 0) { bench = 1; }", .len = 52 }));
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"else if (strcmp(argv[ai], \"--filter\") == 0) { if (ai + 1 < argc) { filter = argv[++ai]; } }", .len = 91 }));
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"else { filter = argv[ai]; }", .len = 27 }));
    {
        int64_t *__kd_pl2 = (&((*(kd_self)).kd_indent));
        *__kd_pl2 = *__kd_pl2 - (1);
    }
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"}", .len = 1 }));
    kd_struct_StrBuilder kd_tsb = kd_StrBuilder_init(kd_a);
    kd_StrBuilder_append((&(kd_tsb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"int total = ", .len = 12 }));
    kd_StrBuilder_append_i64((&(kd_tsb)), kd_a, kd_total);
    kd_StrBuilder_append((&(kd_tsb)), kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)";", .len = 1 }));
    kd_slice_uint8_t kd_ts = kd_StrBuilder_build(kd_tsb, kd_a);
    kd_StrBuilder_deinit(kd_tsb, kd_a);
    kd_Em_line(kd_self, kd_a, kd_ts);
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"int failures = 0; int ran = 0;", .len = 30 }));
    if ((kd_total > 0)) {
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"for (int ti = 0; ti < total; ti++) {", .len = 36 }));
        {
            int64_t *__kd_pl3 = (&((*(kd_self)).kd_indent));
            *__kd_pl3 = *__kd_pl3 + (1);
        }
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"if (filter && !strstr(kd_test_names[ti], filter)) { continue; }", .len = 63 }));
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"ran++;", .len = 6 }));
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"int rc; clock_t t0 = clock();", .len = 29 }));
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"rc = kd_test_fns[ti]();", .len = 23 }));
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"if (bench) {", .len = 12 }));
        {
            int64_t *__kd_pl4 = (&((*(kd_self)).kd_indent));
            *__kd_pl4 = *__kd_pl4 + (1);
        }
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"double ms = (double)(clock() - t0) * 1000.0 / (double)CLOCKS_PER_SEC;", .len = 69 }));
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"fprintf(stderr, \"%s: %.3f ms%s\\n\", kd_test_names[ti], ms, rc == 0 ? \"\" : \" (FAIL)\");", .len = 84 }));
        {
            int64_t *__kd_pl5 = (&((*(kd_self)).kd_indent));
            *__kd_pl5 = *__kd_pl5 - (1);
        }
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"} else {", .len = 8 }));
        {
            int64_t *__kd_pl6 = (&((*(kd_self)).kd_indent));
            *__kd_pl6 = *__kd_pl6 + (1);
        }
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"fprintf(stderr, \"%s: %s\\n\", rc == 0 ? \"ok\" : \"FAIL\", kd_test_names[ti]);", .len = 72 }));
        {
            int64_t *__kd_pl7 = (&((*(kd_self)).kd_indent));
            *__kd_pl7 = *__kd_pl7 - (1);
        }
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"}", .len = 1 }));
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"if (rc != 0) { failures++; }", .len = 28 }));
        {
            int64_t *__kd_pl8 = (&((*(kd_self)).kd_indent));
            *__kd_pl8 = *__kd_pl8 - (1);
        }
        kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"}", .len = 1 }));
    }
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"fprintf(stderr, \"%d/%d tests passed%s\\n\", ran - failures, ran, filter ? \" (filtered)\" : \"\");", .len = 92 }));
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"return failures;", .len = 16 }));
    {
        int64_t *__kd_pl9 = (&((*(kd_self)).kd_indent));
        *__kd_pl9 = *__kd_pl9 - (1);
    }
    kd_Em_line(kd_self, kd_a, ((kd_slice_uint8_t){ .ptr = (uint8_t *)"}", .len = 1 }));
}

void kd_Em_run(kd_struct_Em* kd_self, kd_allocator kd_a) {
    kd_Em_en_collect(kd_self, kd_a);
    kd_Em_er_collect(kd_self, kd_a);
    kd_Em_st_collect(kd_self, kd_a);
    kd_Em_un_collect(kd_self, kd_a);
    kd_Em_tc_collect(kd_self, kd_a);
    kd_Em_alias_collect(kd_self, kd_a);
    kd_Em_intern_scan_sigs(kd_self, kd_a);
    kd_Em_collect_signatures(kd_self, kd_a);
    kd_Em_ct_collect(kd_self, kd_a);
    kd_Em_drain_pending(kd_self, kd_a);
    kd_Em_intern_scan_bodies(kd_self, kd_a);
    kd_Em_drain_pending(kd_self, kd_a);
    kd_Em_compute_live(kd_self, kd_a);
    ((*(kd_self)).kd_uses_panic) = (kd_Em_bu_uses(kd_self, 1));
    ((*(kd_self)).kd_uses_io) = (kd_Em_bu_uses(kd_self, 2));
    ((*(kd_self)).kd_uses_fileout) = (kd_Em_bu_uses(kd_self, 3));
    ((*(kd_self)).kd_uses_argv) = (kd_Em_bu_uses(kd_self, 4));
    ((*(kd_self)).kd_uses_arg) = (kd_Em_bu_uses(kd_self, 5));
    kd_Em_emit_prelude(kd_self, kd_a);
    kd_Em_emit_type_defs(kd_self, kd_a);
    kd_Em_emit_consts(kd_self, kd_a);
    kd_Em_emit_forward_decls(kd_self, kd_a);
    kd_Em_emit_func_defs(kd_self, kd_a);
    if ((*(kd_self)).kd_is_test) {
        kd_Em_emit_test_harness(kd_self, kd_a);
    } else {
        kd_Em_emit_program_main(kd_self, kd_a);
    }
}

kd_struct_PendList kd_PendList_init(kd_allocator kd_a) {
    return (((kd_struct_PendList){ .kd_offs = kd_slice_uintptr_t_alloc((uintptr_t)(16)), .kd_lens = kd_slice_uintptr_t_alloc((uintptr_t)(16)), .kd_len = 0 }));
}

void kd_PendList_push(kd_struct_PendList* kd_self, kd_allocator kd_a, uintptr_t kd_off, uintptr_t kd_len) {
    if (((*(kd_self)).kd_len == ((*(kd_self)).kd_offs).len)) {
        kd_slice_uintptr_t kd_goffs = kd_slice_uintptr_t_alloc((uintptr_t)((((*(kd_self)).kd_offs).len * 2)));
        kd_slice_uintptr_t kd_glens = kd_slice_uintptr_t_alloc((uintptr_t)((((*(kd_self)).kd_lens).len * 2)));
        uintptr_t kd_i = 0;
        while ((kd_i < (*(kd_self)).kd_len)) {
            { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_goffs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_goffs).ptr[__kd_idx0] = (kd_slice_uintptr_t_get((*(kd_self)).kd_offs, kd_i)); }
            { int64_t __kd_idx1 = (kd_i); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_glens).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_glens).ptr[__kd_idx1] = (kd_slice_uintptr_t_get((*(kd_self)).kd_lens, kd_i)); }
            kd_i = kd_i + (1);
        }
        free(((*(kd_self)).kd_offs).ptr);
        free(((*(kd_self)).kd_lens).ptr);
        ((*(kd_self)).kd_offs) = (kd_goffs);
        ((*(kd_self)).kd_lens) = (kd_glens);
    }
    { int64_t __kd_idx2 = ((*(kd_self)).kd_len); if (__kd_idx2 < 0 || (uint64_t)__kd_idx2 >= ((*(kd_self)).kd_offs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_offs).ptr[__kd_idx2] = (kd_off); }
    { int64_t __kd_idx3 = ((*(kd_self)).kd_len); if (__kd_idx3 < 0 || (uint64_t)__kd_idx3 >= ((*(kd_self)).kd_lens).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_lens).ptr[__kd_idx3] = (kd_len); }
    {
        uintptr_t *__kd_pl4 = (&((*(kd_self)).kd_len));
        *__kd_pl4 = *__kd_pl4 + (1);
    }
}

bool kd_PendList_contains(kd_struct_PendList* kd_self, kd_slice_uint8_t kd_src, kd_slice_uint8_t kd_name) {
    uintptr_t kd_i = 0;
    while ((kd_i < (*(kd_self)).kd_len)) {
        kd_slice_uint8_t kd_ent = ((kd_slice_uint8_t){ .ptr = (uint8_t *)"main", .len = 4 });
        if ((kd_slice_uintptr_t_get((*(kd_self)).kd_lens, kd_i) != 0)) {
            kd_ent = (( (kd_slice_uintptr_t_get((*(kd_self)).kd_offs, kd_i)) < 0 || ((kd_slice_uintptr_t_get((*(kd_self)).kd_offs, kd_i) + kd_slice_uintptr_t_get((*(kd_self)).kd_lens, kd_i))) < (kd_slice_uintptr_t_get((*(kd_self)).kd_offs, kd_i)) || ((kd_slice_uintptr_t_get((*(kd_self)).kd_offs, kd_i) + kd_slice_uintptr_t_get((*(kd_self)).kd_lens, kd_i))) > ((kd_src).len) ) ? (fputs("panic: slice bounds out of range\n", stderr), exit(101), (kd_slice_uint8_t){0}) : (kd_slice_uint8_t){ .ptr = (kd_src).ptr + (kd_slice_uintptr_t_get((*(kd_self)).kd_offs, kd_i)), .len = ((kd_slice_uintptr_t_get((*(kd_self)).kd_offs, kd_i) + kd_slice_uintptr_t_get((*(kd_self)).kd_lens, kd_i))) - (kd_slice_uintptr_t_get((*(kd_self)).kd_offs, kd_i)) });
        }
        if (kd_str_eq(kd_ent, kd_name)) {
            return (true);
        }
        kd_i = kd_i + (1);
    }
    return (false);
}

void kd_PendList_deinit(kd_struct_PendList* kd_self, kd_allocator kd_a) {
    free(((*(kd_self)).kd_offs).ptr);
    free(((*(kd_self)).kd_lens).ptr);
}

void kd_copy_into__int64_t(kd_slice_int64_t kd_dst, kd_slice_int64_t kd_src) {
    uintptr_t kd_n = (kd_src).len;
    if (((kd_dst).len < kd_n)) {
        kd_n = (kd_dst).len;
    }
    uintptr_t kd_i = 0;
    while ((kd_i < kd_n)) {
        { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_dst).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_dst).ptr[__kd_idx0] = (kd_slice_int64_t_get(kd_src, kd_i)); }
        kd_i = kd_i + (1);
    }
}

void kd_sort__int64_t(kd_slice_int64_t kd_xs) {
    if (((kd_xs).len < 2)) {
        return;
    }
    kd_slices_qsort__int64_t(kd_xs, 0, (((int64_t)((kd_xs).len)) - 1));
}

void kd_slices_qsort__int64_t(kd_slice_int64_t kd_xs, int64_t kd_lo, int64_t kd_hi) {
    if (((kd_hi - kd_lo) < 16)) {
        if ((kd_lo < kd_hi)) {
            kd_slices_insertion__int64_t(kd_xs, kd_lo, kd_hi);
        }
        return;
    }
    int64_t kd_mid = (kd_lo + ((kd_hi - kd_lo) / 2));
    if ((kd_slice_int64_t_get(kd_xs, ((uintptr_t)(kd_mid))) < kd_slice_int64_t_get(kd_xs, ((uintptr_t)(kd_lo))))) {
        int64_t kd_t0 = kd_slice_int64_t_get(kd_xs, ((uintptr_t)(kd_lo)));
        { int64_t __kd_idx0 = (((uintptr_t)(kd_lo))); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_xs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_xs).ptr[__kd_idx0] = (kd_slice_int64_t_get(kd_xs, ((uintptr_t)(kd_mid)))); }
        { int64_t __kd_idx1 = (((uintptr_t)(kd_mid))); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_xs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_xs).ptr[__kd_idx1] = (kd_t0); }
    }
    if ((kd_slice_int64_t_get(kd_xs, ((uintptr_t)(kd_hi))) < kd_slice_int64_t_get(kd_xs, ((uintptr_t)(kd_lo))))) {
        int64_t kd_t1 = kd_slice_int64_t_get(kd_xs, ((uintptr_t)(kd_lo)));
        { int64_t __kd_idx2 = (((uintptr_t)(kd_lo))); if (__kd_idx2 < 0 || (uint64_t)__kd_idx2 >= (kd_xs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_xs).ptr[__kd_idx2] = (kd_slice_int64_t_get(kd_xs, ((uintptr_t)(kd_hi)))); }
        { int64_t __kd_idx3 = (((uintptr_t)(kd_hi))); if (__kd_idx3 < 0 || (uint64_t)__kd_idx3 >= (kd_xs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_xs).ptr[__kd_idx3] = (kd_t1); }
    }
    if ((kd_slice_int64_t_get(kd_xs, ((uintptr_t)(kd_hi))) < kd_slice_int64_t_get(kd_xs, ((uintptr_t)(kd_mid))))) {
        int64_t kd_t2 = kd_slice_int64_t_get(kd_xs, ((uintptr_t)(kd_mid)));
        { int64_t __kd_idx4 = (((uintptr_t)(kd_mid))); if (__kd_idx4 < 0 || (uint64_t)__kd_idx4 >= (kd_xs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_xs).ptr[__kd_idx4] = (kd_slice_int64_t_get(kd_xs, ((uintptr_t)(kd_hi)))); }
        { int64_t __kd_idx5 = (((uintptr_t)(kd_hi))); if (__kd_idx5 < 0 || (uint64_t)__kd_idx5 >= (kd_xs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_xs).ptr[__kd_idx5] = (kd_t2); }
    }
    int64_t kd_pivot = kd_slice_int64_t_get(kd_xs, ((uintptr_t)(kd_mid)));
    int64_t kd_i = kd_lo;
    int64_t kd_j = kd_hi;
    while ((kd_i <= kd_j)) {
        while ((kd_slice_int64_t_get(kd_xs, ((uintptr_t)(kd_i))) < kd_pivot)) {
            kd_i = kd_i + (1);
        }
        while ((kd_slice_int64_t_get(kd_xs, ((uintptr_t)(kd_j))) > kd_pivot)) {
            kd_j = kd_j - (1);
        }
        if ((kd_i <= kd_j)) {
            int64_t kd_t = kd_slice_int64_t_get(kd_xs, ((uintptr_t)(kd_i)));
            { int64_t __kd_idx6 = (((uintptr_t)(kd_i))); if (__kd_idx6 < 0 || (uint64_t)__kd_idx6 >= (kd_xs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_xs).ptr[__kd_idx6] = (kd_slice_int64_t_get(kd_xs, ((uintptr_t)(kd_j)))); }
            { int64_t __kd_idx7 = (((uintptr_t)(kd_j))); if (__kd_idx7 < 0 || (uint64_t)__kd_idx7 >= (kd_xs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_xs).ptr[__kd_idx7] = (kd_t); }
            kd_i = kd_i + (1);
            kd_j = kd_j - (1);
        }
    }
    kd_slices_qsort__int64_t(kd_xs, kd_lo, kd_j);
    kd_slices_qsort__int64_t(kd_xs, kd_i, kd_hi);
}

void kd_slices_insertion__int64_t(kd_slice_int64_t kd_xs, int64_t kd_lo, int64_t kd_hi) {
    int64_t kd_i = (kd_lo + 1);
    while ((kd_i <= kd_hi)) {
        int64_t kd_x = kd_slice_int64_t_get(kd_xs, ((uintptr_t)(kd_i)));
        int64_t kd_j = (kd_i - 1);
        while ((kd_j >= kd_lo)) {
            if ((kd_slice_int64_t_get(kd_xs, ((uintptr_t)(kd_j))) > kd_x)) {
                { int64_t __kd_idx0 = (((uintptr_t)((kd_j + 1)))); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_xs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_xs).ptr[__kd_idx0] = (kd_slice_int64_t_get(kd_xs, ((uintptr_t)(kd_j)))); }
                kd_j = kd_j - (1);
            } else {
                break;
            }
        }
        { int64_t __kd_idx1 = (((uintptr_t)((kd_j + 1)))); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_xs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_xs).ptr[__kd_idx1] = (kd_x); }
        kd_i = kd_i + (1);
    }
}

void kd_copy_into__double(kd_slice_double kd_dst, kd_slice_double kd_src) {
    uintptr_t kd_n = (kd_src).len;
    if (((kd_dst).len < kd_n)) {
        kd_n = (kd_dst).len;
    }
    uintptr_t kd_i = 0;
    while ((kd_i < kd_n)) {
        { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_dst).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_dst).ptr[__kd_idx0] = (kd_slice_double_get(kd_src, kd_i)); }
        kd_i = kd_i + (1);
    }
}

void kd_sort__double(kd_slice_double kd_xs) {
    if (((kd_xs).len < 2)) {
        return;
    }
    kd_slices_qsort__double(kd_xs, 0, (((int64_t)((kd_xs).len)) - 1));
}

void kd_slices_qsort__double(kd_slice_double kd_xs, int64_t kd_lo, int64_t kd_hi) {
    if (((kd_hi - kd_lo) < 16)) {
        if ((kd_lo < kd_hi)) {
            kd_slices_insertion__double(kd_xs, kd_lo, kd_hi);
        }
        return;
    }
    int64_t kd_mid = (kd_lo + ((kd_hi - kd_lo) / 2));
    if ((kd_slice_double_get(kd_xs, ((uintptr_t)(kd_mid))) < kd_slice_double_get(kd_xs, ((uintptr_t)(kd_lo))))) {
        double kd_t0 = kd_slice_double_get(kd_xs, ((uintptr_t)(kd_lo)));
        { int64_t __kd_idx0 = (((uintptr_t)(kd_lo))); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_xs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_xs).ptr[__kd_idx0] = (kd_slice_double_get(kd_xs, ((uintptr_t)(kd_mid)))); }
        { int64_t __kd_idx1 = (((uintptr_t)(kd_mid))); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_xs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_xs).ptr[__kd_idx1] = (kd_t0); }
    }
    if ((kd_slice_double_get(kd_xs, ((uintptr_t)(kd_hi))) < kd_slice_double_get(kd_xs, ((uintptr_t)(kd_lo))))) {
        double kd_t1 = kd_slice_double_get(kd_xs, ((uintptr_t)(kd_lo)));
        { int64_t __kd_idx2 = (((uintptr_t)(kd_lo))); if (__kd_idx2 < 0 || (uint64_t)__kd_idx2 >= (kd_xs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_xs).ptr[__kd_idx2] = (kd_slice_double_get(kd_xs, ((uintptr_t)(kd_hi)))); }
        { int64_t __kd_idx3 = (((uintptr_t)(kd_hi))); if (__kd_idx3 < 0 || (uint64_t)__kd_idx3 >= (kd_xs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_xs).ptr[__kd_idx3] = (kd_t1); }
    }
    if ((kd_slice_double_get(kd_xs, ((uintptr_t)(kd_hi))) < kd_slice_double_get(kd_xs, ((uintptr_t)(kd_mid))))) {
        double kd_t2 = kd_slice_double_get(kd_xs, ((uintptr_t)(kd_mid)));
        { int64_t __kd_idx4 = (((uintptr_t)(kd_mid))); if (__kd_idx4 < 0 || (uint64_t)__kd_idx4 >= (kd_xs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_xs).ptr[__kd_idx4] = (kd_slice_double_get(kd_xs, ((uintptr_t)(kd_hi)))); }
        { int64_t __kd_idx5 = (((uintptr_t)(kd_hi))); if (__kd_idx5 < 0 || (uint64_t)__kd_idx5 >= (kd_xs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_xs).ptr[__kd_idx5] = (kd_t2); }
    }
    double kd_pivot = kd_slice_double_get(kd_xs, ((uintptr_t)(kd_mid)));
    int64_t kd_i = kd_lo;
    int64_t kd_j = kd_hi;
    while ((kd_i <= kd_j)) {
        while ((kd_slice_double_get(kd_xs, ((uintptr_t)(kd_i))) < kd_pivot)) {
            kd_i = kd_i + (1);
        }
        while ((kd_slice_double_get(kd_xs, ((uintptr_t)(kd_j))) > kd_pivot)) {
            kd_j = kd_j - (1);
        }
        if ((kd_i <= kd_j)) {
            double kd_t = kd_slice_double_get(kd_xs, ((uintptr_t)(kd_i)));
            { int64_t __kd_idx6 = (((uintptr_t)(kd_i))); if (__kd_idx6 < 0 || (uint64_t)__kd_idx6 >= (kd_xs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_xs).ptr[__kd_idx6] = (kd_slice_double_get(kd_xs, ((uintptr_t)(kd_j)))); }
            { int64_t __kd_idx7 = (((uintptr_t)(kd_j))); if (__kd_idx7 < 0 || (uint64_t)__kd_idx7 >= (kd_xs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_xs).ptr[__kd_idx7] = (kd_t); }
            kd_i = kd_i + (1);
            kd_j = kd_j - (1);
        }
    }
    kd_slices_qsort__double(kd_xs, kd_lo, kd_j);
    kd_slices_qsort__double(kd_xs, kd_i, kd_hi);
}

void kd_slices_insertion__double(kd_slice_double kd_xs, int64_t kd_lo, int64_t kd_hi) {
    int64_t kd_i = (kd_lo + 1);
    while ((kd_i <= kd_hi)) {
        double kd_x = kd_slice_double_get(kd_xs, ((uintptr_t)(kd_i)));
        int64_t kd_j = (kd_i - 1);
        while ((kd_j >= kd_lo)) {
            if ((kd_slice_double_get(kd_xs, ((uintptr_t)(kd_j))) > kd_x)) {
                { int64_t __kd_idx0 = (((uintptr_t)((kd_j + 1)))); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_xs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_xs).ptr[__kd_idx0] = (kd_slice_double_get(kd_xs, ((uintptr_t)(kd_j)))); }
                kd_j = kd_j - (1);
            } else {
                break;
            }
        }
        { int64_t __kd_idx1 = (((uintptr_t)((kd_j + 1)))); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= (kd_xs).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_xs).ptr[__kd_idx1] = (kd_x); }
        kd_i = kd_i + (1);
    }
}

kd_struct_ArrayList__struct_SpanPair kd_ArrayList__struct_SpanPair_init(kd_allocator kd_a) {
    return (((kd_struct_ArrayList__struct_SpanPair){ .kd_items = kd_slice_struct_SpanPair_alloc((uintptr_t)(4)), .kd_count = 0 }));
}

void kd_ArrayList__struct_SpanPair_push(kd_struct_ArrayList__struct_SpanPair* kd_self, kd_allocator kd_a, kd_struct_SpanPair kd_x) {
    if (((*(kd_self)).kd_count == ((*(kd_self)).kd_items).len)) {
        kd_slice_struct_SpanPair kd_grown = kd_slice_struct_SpanPair_alloc((uintptr_t)((((*(kd_self)).kd_items).len * 2)));
        uintptr_t kd_i = 0;
        while ((kd_i < (*(kd_self)).kd_count)) {
            { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_grown).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_grown).ptr[__kd_idx0] = (kd_slice_struct_SpanPair_get((*(kd_self)).kd_items, kd_i)); }
            kd_i = kd_i + (1);
        }
        free(((*(kd_self)).kd_items).ptr);
        ((*(kd_self)).kd_items) = (kd_grown);
    }
    { int64_t __kd_idx1 = ((*(kd_self)).kd_count); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= ((*(kd_self)).kd_items).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_items).ptr[__kd_idx1] = (kd_x); }
    {
        uintptr_t *__kd_pl2 = (&((*(kd_self)).kd_count));
        *__kd_pl2 = *__kd_pl2 + (1);
    }
}

kd_struct_SpanPair kd_ArrayList__struct_SpanPair_get(kd_struct_ArrayList__struct_SpanPair kd_self, uintptr_t kd_i) {
    return (kd_slice_struct_SpanPair_get((kd_self).kd_items, kd_i));
}

void kd_ArrayList__struct_SpanPair_set(kd_struct_ArrayList__struct_SpanPair* kd_self, uintptr_t kd_i, kd_struct_SpanPair kd_x) {
    { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= ((*(kd_self)).kd_items).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_items).ptr[__kd_idx0] = (kd_x); }
}

uintptr_t kd_ArrayList__struct_SpanPair_len(kd_struct_ArrayList__struct_SpanPair kd_self) {
    return ((kd_self).kd_count);
}

void kd_ArrayList__struct_SpanPair_deinit(kd_struct_ArrayList__struct_SpanPair kd_self, kd_allocator kd_a) {
    free(((kd_self).kd_items).ptr);
}

kd_struct_ArrayList__struct_Token kd_ArrayList__struct_Token_init(kd_allocator kd_a) {
    return (((kd_struct_ArrayList__struct_Token){ .kd_items = kd_slice_struct_Token_alloc((uintptr_t)(4)), .kd_count = 0 }));
}

void kd_ArrayList__struct_Token_push(kd_struct_ArrayList__struct_Token* kd_self, kd_allocator kd_a, kd_struct_Token kd_x) {
    if (((*(kd_self)).kd_count == ((*(kd_self)).kd_items).len)) {
        kd_slice_struct_Token kd_grown = kd_slice_struct_Token_alloc((uintptr_t)((((*(kd_self)).kd_items).len * 2)));
        uintptr_t kd_i = 0;
        while ((kd_i < (*(kd_self)).kd_count)) {
            { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= (kd_grown).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } (kd_grown).ptr[__kd_idx0] = (kd_slice_struct_Token_get((*(kd_self)).kd_items, kd_i)); }
            kd_i = kd_i + (1);
        }
        free(((*(kd_self)).kd_items).ptr);
        ((*(kd_self)).kd_items) = (kd_grown);
    }
    { int64_t __kd_idx1 = ((*(kd_self)).kd_count); if (__kd_idx1 < 0 || (uint64_t)__kd_idx1 >= ((*(kd_self)).kd_items).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_items).ptr[__kd_idx1] = (kd_x); }
    {
        uintptr_t *__kd_pl2 = (&((*(kd_self)).kd_count));
        *__kd_pl2 = *__kd_pl2 + (1);
    }
}

kd_struct_Token kd_ArrayList__struct_Token_get(kd_struct_ArrayList__struct_Token kd_self, uintptr_t kd_i) {
    return (kd_slice_struct_Token_get((kd_self).kd_items, kd_i));
}

void kd_ArrayList__struct_Token_set(kd_struct_ArrayList__struct_Token* kd_self, uintptr_t kd_i, kd_struct_Token kd_x) {
    { int64_t __kd_idx0 = (kd_i); if (__kd_idx0 < 0 || (uint64_t)__kd_idx0 >= ((*(kd_self)).kd_items).len) { fputs("panic: slice index out of bounds\n", stderr); exit(101); } ((*(kd_self)).kd_items).ptr[__kd_idx0] = (kd_x); }
}

uintptr_t kd_ArrayList__struct_Token_len(kd_struct_ArrayList__struct_Token kd_self) {
    return ((kd_self).kd_count);
}

void kd_ArrayList__struct_Token_deinit(kd_struct_ArrayList__struct_Token kd_self, kd_allocator kd_a) {
    free(((kd_self).kd_items).ptr);
}

int main(int argc, char **argv){ kd_argc_v = argc; kd_argv_v = argv; return (int) kd_main(); }
