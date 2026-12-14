#pragma once

// clang-format off
#include <deque>                    // for std::deque

#include <nitro/types.h>            // for u8, u16, u32, s16

#include "CommonScreen.hpp"         // for CommonSubScreen
#include "unk_02099F44.hpp"         // for SAlphaListEntry
// clang-format on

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
    virtual int getSelectedIndex(void);
    virtual int getSelectedGroup(void);
};

struct SMode2Entry
{
    u16 unk0;
    s16 id;
    u8 pad4[28];
};

struct SMode2Group
{
    SMode2Entry entries[12];
};

struct SMode3Entry
{
    u16 unk0;
    s16 id;
    u8 pad4[24];
};

class CFilterScreenManager
{
public:
    /* ov52 0x0211ad74 */ SMode3Entry *getMode3Table(int idx);
    /* ov52 0x0211ae04 */ void setMode3Group(int idx);
    /* ov52 0x0211b13c */ void setMode2Group(int idx);
    /* ov52 0x0211b674 */ void resetList(void);

    u8 pad0[2572];
    SMode2Group mode2Groups[3];
    u8 padE8C[304];
    CMenuWidget mode3SubWidget;
    u8 padFC0[248];
    CMenuWidget mode3MainWidget;
    u8 pad10BC[480];
    CMenuWidget alphaRowWidget;
    u8 pad12A0[236];
    CMenuWidget mode2Widget;
};

class CMainMenuScreenBinder : public CommonSubScreen
{
public:
    /* ov52 0x0211b8a0 */ CFilterScreenManager *getManager(void);
    /* ov52 0x0211b910 */ void setButtonGraphic(int btnId, int a2, int a3, int a4, int a5, int a6);
    /* ov52 0x0211bca0 */ void setButtonAlpha(int btnId, int alpha);
    /* ov52 0x0211c110 */ void registerButton(int a1, int a2, int a3, int a4, int a5);

    /* ov52 0x0211e7e4 */ void initFilterMode(void);
    /* ov52 0x02120be0 */ int buildAlphaList(int category);
    /* ov52 0x02120cb4 */ void buildMode2List(s16 id);
    /* ov52 0x02120e68 */ void buildMode1List(void);
    /* ov52 0x02120ed8 */ void buildMode3List(s16 id);
    /* ov52 0x02120f98 */ int getNextRowCategory(void);
    /* ov52 0x02120ffc */ int getPrevRowCategory(void);
    /* ov52 0x02121098 */ int getNextCategory(void);
    /* ov52 0x021210ac */ int getPrevCategory(void);

    /* Partial excerpts from larger screen methods */
    /* ov52 0x0211ed00 (inside FUN_ov52_0211e9f4) */ void setupSubLetterToggleButton(void);
    /* ov52 0x0211f2f8 (inside FUN_ov52_0211ef84) */ void updateAlphaInput(int prevCategory);
    /* ov52 0x0211f6bc (inside FUN_ov52_0211f5e4) */ void handleAlphaButtonClick(int btnId);

    u8 pad4[176];
    s16 stateFlags; // bit 2: redraw, bit 4: page next, bit 5: page prev
    u8 unkB6;
    u8 padB7[49];
    u32 inputFlags; // PAD_BUTTON_Y: toggle sub-letter mode
    u32 holdFlags;
    std::deque<SAlphaListEntry> list;
    u8 pad108[48];
    int filterMode; // 0: alpha, 1..3: other filter modes
    u8 isAlphaMode;
    u8 unk13D;
    u8 pad13E[6];
    int curPage;
    int pageCount;
    int curCategory; // 1..46
    u8 pad150[8];
    int subLetterMode; // 0: 10-row bar, 1: sub-letter bar
};
