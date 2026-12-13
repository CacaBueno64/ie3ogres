#pragma once

// clang-format off
#include <deque>                    // for std::deque

#include <nitro/types.h>            // for BOOL, u8, u16, s32

#include "CLogicThink.hpp"          // for CLogicThink
#include "cnvdat.h"                 // for st_team_info_read
// clang-format on

struct SAlphaListEntry
{
    u16 unitNo;
    u8 unk2;
    u8 flags;
    u8 pad4[4];
    char name[16];
};

struct SUnk0209C220
{
    u8 pad0[0x6A];
    u16 unitCount;
};

struct STeamInfoReadEx
{
    st_team_info_read tir;
    u8 pad[0x16C - sizeof(st_team_info_read)];
};

extern void *unk_02099F44;
extern u8 unk_020A108A[];
extern u8 unk_020A0DB0[];
extern u8 unk_020A0EF8[];
extern SUnk0209C220 unk_0209C220;

extern "C" BOOL FUN_0207039c(CLogicThink *self, s32 teamIdx, STeamInfoReadEx *outInfo);
extern "C" s32 FUN_0204bc4c(CLogicThink *self, u16 unitNo);
extern "C" BOOL FUN_020509d8(void *list, s32 unitId);
extern "C" BOOL FUN_020508fc(void *list, s32 unitId);
extern "C" BOOL FUN_02050bdc(void *list, s32 unitId);

/* 0x0213C994 */ s32 FUN_ov131_0213c994(void *self, const char *name);
/* 0x0213D864 */ s32 FUN_ov131_0213d864(void *self, s32 category, std::deque<SAlphaListEntry> *outList, BOOL forward);
