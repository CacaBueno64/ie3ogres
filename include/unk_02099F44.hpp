#pragma once

// clang-format off
#include <deque>                    // for std::deque

#include <nitro/types.h>            // for BOOL, u8, u16
// clang-format on

struct SAlphaListEntry
{
    u16 unitNo;
    u8 unk2;
    u8 flags;
    u8 pad4[4];
    char name[16];
};

class UnkClass_02099F44
{
public:
    int FUN_ov131_0213c994(const char *name);
    int FUN_ov131_0213d864(int category, std::deque<SAlphaListEntry> *outList, BOOL forward);
};

extern UnkClass_02099F44 *unk_02099F44;
