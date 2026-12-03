#pragma once
// D2BNClient: the Battle.net file cache (bncache.dat, CACHE.CPP): its header and the block table entry of one
// cached file.

struct D2CacheHeaderStrc
{
    unsigned int dwMagic;
    unsigned int dwHeaderSize;
    unsigned int dwFileSize;
    unsigned int unused0x0C;
    unsigned int dwHashOffset;
    unsigned int dwBlockOffset;
    unsigned int nHashTableSize;
    unsigned int nBlockTableSize;
    unsigned int dwHeaderCrc;
    unsigned int dwHashCrc;
    unsigned int dwBlockCrc;
};

struct D2CacheBlockEntryStrc
{
    unsigned int dwOffset;
    unsigned int dwSize;
    unsigned int dwDataSize;
    unsigned int dwFlags;
};
