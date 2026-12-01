/* zlib.h -- interface of the 'zlib' general purpose compression library
  version 1.2.8, April 28th, 2013

  Copyright (C) 1995-2013 Jean-loup Gailly and Mark Adler

  The parts of the interface Storm's copy of zlib uses: the stream and gzip header records and the allocator
  types. Storm builds zlib with __fastcall (see the function definitions). */

#ifndef ZLIB_H
#define ZLIB_H

typedef void* (__fastcall* alloc_func)(void* opaque, unsigned int items, unsigned int size);
typedef void (__fastcall* free_func)(void* opaque, void* address);

struct internal_state;

typedef struct z_stream_s
{
    unsigned char* next_in;   /* next input byte */
    unsigned int avail_in;    /* number of bytes available at next_in */
    unsigned long total_in;   /* total number of input bytes read so far */

    unsigned char* next_out;  /* next output byte should be put there */
    unsigned int avail_out;   /* remaining free space at next_out */
    unsigned long total_out;  /* total number of bytes output so far */

    char* msg;                    /* last error message, NULL if no error */
    struct internal_state* state; /* not visible by applications */

    alloc_func zalloc;  /* used to allocate the internal state */
    free_func zfree;    /* used to free the internal state */
    void* opaque;       /* private data object passed to zalloc and zfree */

    int data_type;          /* best guess about the data type: binary or text */
    unsigned long adler;    /* adler32 value of the uncompressed data */
    unsigned long reserved; /* reserved for future use */
} z_stream;

typedef struct gz_header_s
{
    int text;                /* true if compressed data believed to be text */
    unsigned long time;      /* modification time */
    int xflags;              /* extra flags (not used when writing a gzip file) */
    int os;                  /* operating system */
    unsigned char* extra;    /* pointer to extra field or Z_NULL if none */
    unsigned int extra_len;  /* extra field length (valid if extra != Z_NULL) */
    unsigned int extra_max;  /* space at extra (only when reading header) */
    unsigned char* name;     /* pointer to zero-terminated file name or Z_NULL */
    unsigned int name_max;   /* space at name (only when reading header) */
    unsigned char* comment;  /* pointer to zero-terminated comment or Z_NULL */
    unsigned int comm_max;   /* space at comment (only when reading header) */
    int hcrc;                /* true if there was or will be a header crc */
    int done;                /* true when done reading gzip header (not used when writing a gzip file) */
} gz_header;

#endif /* ZLIB_H */
