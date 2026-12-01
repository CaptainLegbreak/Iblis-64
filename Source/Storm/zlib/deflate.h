/* deflate.h -- internal compression state
 * Copyright (C) 1995-2012 Jean-loup Gailly
 * For conditions of distribution and use, see copyright notice in zlib.h
 */

#ifndef DEFLATE_H
#define DEFLATE_H

#include "zlib.h"

/* Data structure describing a single value and its code string. */
typedef struct ct_data_s
{
    union
    {
        unsigned short freq;  /* frequency count */
        unsigned short code;  /* bit string */
    } fc;
    union
    {
        unsigned short dad;   /* father node in Huffman tree */
        unsigned short len;   /* length of bit string */
    } dl;
} ct_data;

typedef struct static_tree_desc_s static_tree_desc;

typedef struct tree_desc_s
{
    ct_data* dyn_tree;            /* the dynamic tree */
    int max_code;                 /* largest code with non zero frequency */
    static_tree_desc* stat_desc;  /* the corresponding static tree */
} tree_desc;

typedef struct internal_state
{
    z_stream* strm;
    int status;
    unsigned char* pending_buf;
    unsigned long pending_buf_size;
    unsigned char* pending_out;
    unsigned int pending;
    int wrap;
    gz_header* gzhead;
    unsigned int gzindex;
    unsigned char method;
    int last_flush;
    unsigned int w_size;
    unsigned int w_bits;
    unsigned int w_mask;
    unsigned char* window;
    unsigned long window_size;
    unsigned short* prev;
    unsigned short* head;
    unsigned int ins_h;
    unsigned int hash_size;
    unsigned int hash_bits;
    unsigned int hash_mask;
    unsigned int hash_shift;
    long block_start;
    unsigned int match_length;
    unsigned int prev_match;
    int match_available;
    unsigned int strstart;
    unsigned int match_start;
    unsigned int lookahead;
    unsigned int prev_length;
    unsigned int max_chain_length;
    unsigned int max_lazy_match;
    int level;
    int strategy;
    unsigned int good_match;
    int nice_match;
    ct_data dyn_ltree[573];
    ct_data dyn_dtree[61];
    ct_data bl_tree[39];
    tree_desc l_desc;
    tree_desc d_desc;
    tree_desc bl_desc;
    unsigned short bl_count[16];
    int heap[573];
    int heap_len;
    int heap_max;
    unsigned char depth[573];
    unsigned char* l_buf;
    unsigned int lit_bufsize;
    unsigned int last_lit;
    unsigned short* d_buf;
    unsigned long opt_len;
    unsigned long static_len;
    unsigned int matches;
    unsigned int insert;
    unsigned short bi_buf;
    int bi_valid;
    unsigned long high_water;
} deflate_state;

#endif /* DEFLATE_H */
