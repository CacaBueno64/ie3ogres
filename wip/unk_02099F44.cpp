// clang-format off
#include "unk_02099F44.hpp"

#include <cstddef>                  // for NULL
#include <deque>                    // for std::deque

#include <nitro/mi/memory.h>        // for MI_CpuFill, MIi_CpuCopy16
#include <nitro/std/string.h>       // for STD_GetStringLength
#include <nitro/types.h>            // for BOOL, FALSE, TRUE, u8, u16

#include "CLogicThink.hpp"          // for CLogicThink, SLogicThink_7EC, gLogicThink
#include "cnvdat.h"                 // for st_team_info, st_team_info_read
// clang-format on

struct SUnk0209C220
{
    u8 pad0[106];
    u16 unitCount;
};

struct STeamInfoReadEx
{
    st_team_info_read tir;
    u8 pad[364 - sizeof(st_team_info_read)];
};

extern u8 unk_020A108A[];
extern u8 unk_020A0DB0[];
extern u8 unk_020A0EF8[];
extern SUnk0209C220 unk_0209C220;

extern "C" BOOL FUN_0207039c(CLogicThink *self, int teamIdx, STeamInfoReadEx *outInfo);
extern "C" int FUN_0204bc4c(CLogicThink *self, u16 unitNo);
extern "C" BOOL FUN_020509d8(void *list, int unitId);
extern "C" BOOL FUN_020508fc(void *list, int unitId);
extern "C" BOOL FUN_02050bdc(void *list, int unitId);

int UnkClass_02099F44::FUN_ov131_0213c994(const char *name)
{
    if (name == NULL || STD_GetStringLength(name) < 2) {
        return 0;
    }

    u16 ch = static_cast<u16>((static_cast<u8>(name[1]) << 8) + static_cast<u8>(name[0]));
    if (ch == 0) {
        return -1;
    }

    switch (ch) {
    case 0x4183:
    case 0xA082:
        return 1;
    case 0x4383:
    case 0xA282:
        return 2;
    case 0x4583:
    case 0x9483:
    case 0xA482:
        return 3;
    case 0x4783:
    case 0xA682:
        return 4;
    case 0x4983:
    case 0xA882:
        return 5;
    case 0x4A83:
    case 0x4B83:
    case 0x9583:
    case 0xA982:
    case 0xAA82:
        return 6;
    case 0x4C83:
    case 0x4D83:
    case 0xAB82:
    case 0xAC82:
        return 7;
    case 0x4E83:
    case 0x4F83:
    case 0xAD82:
    case 0xAE82:
        return 8;
    case 0x5083:
    case 0x5183:
    case 0x9683:
    case 0xAF82:
    case 0xB082:
        return 9;
    case 0x5283:
    case 0x5383:
    case 0xB182:
    case 0xB282:
        return 10;
    case 0x5483:
    case 0x5583:
    case 0xB382:
    case 0xB482:
        return 11;
    case 0x5683:
    case 0x5783:
    case 0xB582:
    case 0xB682:
        return 12;
    case 0x5883:
    case 0x5983:
    case 0xB782:
    case 0xB882:
        return 13;
    case 0x5A83:
    case 0x5B83:
    case 0xB982:
    case 0xBA82:
        return 14;
    case 0x5C83:
    case 0x5D83:
    case 0xBB82:
    case 0xBC82:
        return 15;
    case 0x5E83:
    case 0x5F83:
    case 0xBD82:
    case 0xBE82:
        return 16;
    case 0x6083:
    case 0x6183:
    case 0xBF82:
    case 0xC082:
        return 17;
    case 0x6383:
    case 0x6483:
    case 0xC282:
    case 0xC382:
        return 18;
    case 0x6583:
    case 0x6683:
    case 0xC482:
    case 0xC582:
        return 19;
    case 0x6783:
    case 0x6883:
    case 0xC682:
    case 0xC782:
        return 20;
    case 0x6983:
    case 0xC882:
        return 21;
    case 0x6A83:
    case 0xC982:
        return 22;
    case 0x6B83:
    case 0xCA82:
        return 23;
    case 0x6C83:
    case 0xCB82:
        return 24;
    case 0x6D83:
    case 0xCC82:
        return 25;
    case 0x6E83:
    case 0x6F83:
    case 0x7083:
    case 0xCD82:
    case 0xCE82:
    case 0xCF82:
        return 26;
    case 0x7183:
    case 0x7283:
    case 0x7383:
    case 0xD082:
    case 0xD182:
    case 0xD282:
        return 27;
    case 0x7483:
    case 0x7583:
    case 0x7683:
    case 0xD382:
    case 0xD482:
    case 0xD582:
        return 28;
    case 0x7783:
    case 0x7883:
    case 0x7983:
    case 0xD682:
    case 0xD782:
    case 0xD882:
        return 29;
    case 0x7A83:
    case 0x7B83:
    case 0x7C83:
    case 0xD982:
    case 0xDA82:
    case 0xDB82:
        return 30;
    case 0x7D83:
    case 0xDC82:
        return 31;
    case 0x7E83:
    case 0xDD82:
        return 32;
    case 0x8083:
    case 0xDE82:
        return 33;
    case 0x8183:
    case 0xDF82:
        return 34;
    case 0x8283:
    case 0xE082:
        return 35;
    case 0x8483:
    case 0xE282:
        return 36;
    case 0x8683:
    case 0xE482:
        return 37;
    case 0x8883:
    case 0xE682:
        return 38;
    case 0x8983:
    case 0xE782:
        return 39;
    case 0x8A83:
    case 0xE882:
        return 40;
    case 0x8B83:
    case 0xE982:
        return 41;
    case 0x8C83:
    case 0xEA82:
        return 42;
    case 0x8D83:
    case 0xEB82:
        return 43;
    case 0x8F83:
    case 0xED82:
        return 44;
    case 0x9283:
    case 0xF082:
        return 45;
    case 0x9383:
    case 0xF182:
        return 46;
    default:
        return 0;
    }
}

#pragma opt_rotateloops off
int UnkClass_02099F44::FUN_ov131_0213d864(int category, std::deque<SAlphaListEntry> *outList, BOOL forward)
{
    STeamInfoReadEx teamRead;
    if (!FUN_0207039c(&gLogicThink, 1, &teamRead)) {
        return 0;
    }

    st_team_info *teamInfo = gLogicThink.getTeamInfo(1);
    teamInfo->tir.wearNo_ = (teamRead.tir.wearNoNext_ != 0) ? teamRead.tir.wearNoNext_ : teamRead.tir.wearNo_;
    teamInfo->tir.defaultShoes = teamRead.tir.defaultShoes;
    teamInfo->tir.defaultShoes_GK = teamRead.tir.defaultShoes_GK;
    teamInfo->tir.homeUniformFlg = teamRead.tir.homeUniformFlg;
    teamInfo->tir.defaultGlove = teamRead.tir.defaultGlove;

    outList->clear();

    while (outList->size() == 0) {
        SLogicThink_7EC *unit = gLogicThink.unk7EC;

        for (int i = 0; i < unk_0209C220.unitCount; i++, unit++) {
            if (unit->unitNo == 0) {
                continue;
            }
            BOOL hidden = (unit->unk2b & 2) == 0 ? TRUE : FALSE;
            if (hidden || unit->scoutType != 1) {
                continue;
            }
            if (unk_02099F44->FUN_ov131_0213c994(unit->unk0) != category) {
                continue;
            }

            SAlphaListEntry entry;
            MI_CpuFill(&entry, 0, sizeof(entry));
            entry.unitNo = unit->unitNo;
            entry.unk2 = unit->unk28;
            entry.flags = 0;

            int unitId = FUN_0204bc4c(&gLogicThink, unit->unitNo);
            if (FUN_020509d8(unk_020A108A, unitId)) {
                entry.flags |= 1;
            }
            if (FUN_020508fc(unk_020A0DB0, unitId)) {
                entry.flags |= 2;
            }
            if (FUN_02050bdc(unk_020A0EF8, unitId)) {
                entry.flags |= 4;
            }

            MIi_CpuCopy16(unit->unk0, entry.name, sizeof(entry.name));
            outList->push_back(entry);
        }

        if (outList->size() == 0) {
            if (forward) {
                category++;
            } else {
                category--;
            }

            if (category < 0) {
                category = 46;
            } else if (category > 46) {
                category = 1;
            }
        }
    }

    return category;
}
#pragma opt_rotateloops reset
