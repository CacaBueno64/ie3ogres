#pragma once

#include <nitro.h>
#include <nnsys.h>

#include "CNsbResourceMan.hpp"

#define ANMOBJ_SIZE (sizeof(NNSG3dAnmObj) + (sizeof(u16) * (115 - 1))) // TODO: find that 115

class CModel; // avoid cyclic dependency
class CMotion
{
public:
    /* 0x02052740 */ CMotion() { this->clear(); }
    /* 0x02052760 */ virtual ~CMotion() { this->destroy(); }

    /* ov16 0x020fc524 */ void *getData(void);
    /* ov16 0x020fc538 */ void clear(void);
    /* ov16 0x020fc550 */ bool destroy(void);
    /* ov16 0x020fc55c */ bool set(CMotion *src);
    /* ov16 0x020fc578 */ bool set(SNsbResource *res);
    /* ov16 0x020fc5bc */ bool set(void *data, size_t size);
    /* ov16 0x020fc5f8 */ bool release(void);
    /* ov16 0x020fc630 */ bool load(CModel *model, u32 anmIdx);
    /* ov16 0x020fc714 */ void releaseAnm(void);
    /* ov16 0x020fc748 */ void setFrame(fx32 frame);
    /* ov16 0x020fc788 */ fx32 getFrameCount(void);
    /* ov16 0x020fc7b4 */ bool attach(NNSG3dResTex *resTex);
    /* ov16 0x020fc898 */ void detach(void);
    /* ov16 0x020fc8d0 */ int tryFinalise(void);

    SNsbResource *anmRes;
    bool isAttached;
    u8 pad9;
    u16 anmIdx;
    NNSG3dAnmObj *anmObj;
    CModel *model;
};
