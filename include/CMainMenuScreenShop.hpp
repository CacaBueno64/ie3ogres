#pragma once

#include <nitro.h>
#include <string>

#include "CScreenManager.hpp"
#include "CommonScreen.hpp"
#include "archive.hpp"
#include "C3DSprFile.hpp"

class CMainMenuScreenShop : public CommonMainScreen
{
    public:
        /* 0x02119f00 */ void openArchives(void);
        /* 0x02119f3c */ void readFiles(void);
        void FUN_ov62_0211a078(void);
        void freeFile(int fileIdx);
        void FUN_ov62_0211a184(void);
        void FUN_ov62_0211a520(void);
        void FUN_ov62_02120ae8(std::string *, void *);
        void FUN_ov62_02120aa8(std::string *, int, int);
        void FUN_ov62_02120b64(std::string *, char *, u32, int);
        int FUN_ov62_02120bec(std::string *, char, int);

    u8 unk4[4];
    int scene;
    u32 unkC;
    int state;
    u32 unk14;
    int unk18;
    u8 unk1C;
    u8 pad1D[0x3];
    u32 unk20;
    u8 pad24[0x10];
    u32 unk34;
    SFileData files[3];
    sfkey_t sprKeys[26];
    int planeKeys[10];
    int sprKey; // not sure
};
