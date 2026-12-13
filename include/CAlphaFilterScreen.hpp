#pragma once

// clang-format off
#include <nitro/types.h>            // for BOOL, u8, u16, u32, s16, s32

#include "CSprButtonCtrl.hpp"       // for CSprButtonCtrl
#include "CommonScreen.hpp"         // for CommonSubScreen
// clang-format on

struct SAlphaListDeque
{
    u32 headOffset;
    u32 count;
    void **chunks;
    u32 firstChunk;
    u32 numChunks;
    u32 mapCapacity;
};

class CMenuWidget
{
public:
    virtual void v00(void);
    virtual void v04(void);
    virtual void v08(void);
    virtual void v0C(void);
    virtual void v10(void);
    virtual void v14(void);
    virtual void v18(void);
    virtual void v1C(void);
    virtual void v20(void);
    virtual void v24(void);
    virtual void v28(void);
    virtual void v2C(void);
    virtual void v30(void);
    virtual void v34(void);
    virtual void v38(void);
    virtual s32 getSelectedIndex(void); // +0x3C
    virtual s32 getSelectedGroup(void); // +0x40
};

struct SMode2Entry
{
    u16 unk0;
    s16 id;
    u8 pad4[0x1C];
};

struct SMode2Group
{
    SMode2Entry entries[12]; // 12 * 0x20 = 0x180
};

struct SMode3Entry
{
    u16 unk0;
    s16 id;
    u8 pad4[0x18]; // 0x1C total
};

class CFilterScreenManager
{
public:
    /* 0x0211AD74 */ SMode3Entry *getMode3Table(s32 idx);
    /* 0x0211AE04 */ void setMode3Group(s32 idx);
    /* 0x0211B13C */ void setMode2Group(s32 idx);
    /* 0x0211B674 */ void resetList(void);

    u8 pad0[0xA0C];
    SMode2Group mode2Groups[3];  // 0x0A0C .. 0x0E8C
    u8 padE8C[0x130];
    CMenuWidget mode3SubWidget;  // 0x0FBC
    u8 padFC0[0xF8];
    CMenuWidget mode3MainWidget; // 0x10B8
    u8 pad10BC[0x1E0];
    CMenuWidget alphaRowWidget;  // 0x129C
    u8 pad12A0[0xEC];
    CMenuWidget mode2Widget;     // 0x138C
};

extern void *unk_02099F44;

extern "C" s32 FUN_ov131_0213d864(void *ctx, s32 category, SAlphaListDeque *outList, BOOL forward);
extern "C" void FUN_ov16_0210efac(CSprButtonCtrl *btnMgr, s32 btnId);

class CAlphaFilterScreen : public CommonSubScreen
{
public:
    /* 0x0211B8A0 */ CFilterScreenManager *getManager(void);
    /* 0x0211B910 */ void setButtonGraphic(s32 btnId, s32 a2, s32 a3, s32 a4, void *a5, s32 a6);
    /* 0x0211BCA0 */ void setButtonAlpha(s32 btnId, s32 alpha);
    /* 0x0211C110 */ void registerButton(s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);

    /* 0x0211E7E4 */ void initFilterMode(void);
    /* 0x02120BE0 */ s32 buildAlphaList(s32 category);
    /* 0x02120CB4 */ void buildMode2List(s16 id);
    /* 0x02120E68 */ void buildMode1List(void);
    /* 0x02120ED8 */ void buildMode3List(s16 id);
    /* 0x02120F98 */ s32 getNextRowCategory(void);
    /* 0x02120FFC */ s32 getPrevRowCategory(void);
    /* 0x02121098 */ s32 getNextCategory(void);
    /* 0x021210AC */ s32 getPrevCategory(void);

    /* Partial excerpts from larger screen methods (original JP logic) */
    /* 0x0211ED00 (inside FUN_ov52_0211e9f4) */ void setupSubLetterToggleButton(void);
    /* 0x0211F2F8..0x0211F36C (inside FUN_ov52_0211ef84) */ void updateAlphaInput(s32 prevCategory);
    /* 0x0211F6BC..0x0211F7D8 (inside FUN_ov52_0211f5e4) */ void handleAlphaButtonClick(s32 btnId);

    u8 pad4[0xB0];
    s16 stateFlags;         // 0x0B4 (bit 2: redraw, bit 4: page next, bit 5: page prev)
    u8 unkB6;               // 0x0B6
    u8 padB7[0x31];
    u32 inputFlags;         // 0x0E8 (bit 11 / 0x800: toggle sub-letter mode)
    u32 holdFlags;          // 0x0EC
    SAlphaListDeque list;   // 0x0F0 (count at 0x0F4)
    u8 pad108[0x30];
    s32 filterMode;         // 0x138 (0: alpha, 1..3: other filter modes)
    u8 isAlphaMode;         // 0x13C
    u8 unk13D;              // 0x13D
    u8 pad13E[0x06];
    s32 curPage;            // 0x144
    s32 pageCount;          // 0x148
    s32 curCategory;        // 0x14C (1..46)
    u8 pad150[0x08];
    s32 subLetterMode;      // 0x158 (0: 10-row bar, 1: sub-letter bar)
};
