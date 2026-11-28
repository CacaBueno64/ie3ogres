#include "CMotion.hpp"

#include <nitro.h>
#include <nnsys.h>

#include "CModel.hpp"
#include "CAllocator.hpp"
#include "CNsbResourceMan.hpp"

#include "init/arm9_init.hpp"

void *CMotion::getData(void)
{
    if (this->anmRes == NULL) return NULL;
    return this->anmRes->data;
}

void CMotion::clear(void)
{
    MI_CpuClearFast(&this->anmRes, sizeof(this->anmRes) * 4);
}

bool CMotion::destroy(void)
{
    return this->release();
}

bool CMotion::set(CMotion *other)
{
    SNsbResource **res = &other->anmRes;
    if (!res) return false;

    return this->set(*res);
}

bool CMotion::set(SNsbResource *src)
{
    if (!src) return false;

    SNsbResource *res = gNsbResourceMan->aquire(src);
    if (!res) return false;
    this->release();
    this->anmRes = res;

    return true;
}

bool CMotion::set(void *data, size_t size)
{
    SNsbResource *res = gNsbResourceMan->allocate(data, size, 6);
    if (!res) return false;
    this->release();
    this->anmRes = res;

    return true;
}

bool CMotion::release(void)
{
    this->releaseAnm();
    if (this->anmRes) gNsbResourceMan->release(this->anmRes);
    this->anmRes = NULL;
    
    return true;
}

bool CMotion::load(CModel *model, u32 anmIdx)
{
    if (this->tryFinalise() != 0) return false;
    if (this->anmObj) return true;
    if (!this->anmRes) return false;
    if (this->model == model && this->anmIdx == anmIdx && this->anmObj) return true;

    this->releaseAnm();

    NNSG3dResMdl *resMdl = model->getResMdl();
    if (!resMdl) return false;
    void *data = this->getData();
    if (!data) return false;

    NNS_G3dGetAnmByIdx(data, anmIdx);

    this->anmObj = static_cast<NNSG3dAnmObj *>(gAllocator.allocate(ANMOBJ_SIZE));
    if (!this->anmObj) {
        this->releaseAnm();
        return false;
    }

    MI_CpuClear8(this->anmObj, ANMOBJ_SIZE);

    this->model = model;
    this->anmIdx = anmIdx;

    return true;
}

void CMotion::releaseAnm(void)
{
    this->detach();
    if (this->anmObj) gAllocator.deallocate(this->anmObj);
    this->anmObj = NULL;
    this->model = NULL;
}

void CMotion::setFrame(fx32 frame)
{
    if (!this->anmObj || !this->isAttached) return;

    fx32 count = this->getFrameCount();
    if (count == 0) frame = 0;
    if (frame >= count) frame = count - 1;

    NNS_G3dAnmObjSetFrame(this->anmObj, frame);
}

fx32 CMotion::getFrameCount(void)
{
    if (!this->isAttached) return 0;
    if (this->anmObj == NULL) return 0;

    return NNS_G3dAnmObjGetNumFrame(this->anmObj);
}

bool CMotion::attach(NNSG3dResTex *resTex)
{
    if (this->tryFinalise() != 0 || !this->anmObj || !this->model) return false;
    if (!anmRes) return false;

    this->detach();

    if (!this->model->renderObj) return false;

    void *data = this->getData();
    if (!data) return false;

    void *resAnm = NNS_G3dGetAnmByIdx(data, this->anmIdx);
    
    if (!resTex) resTex = this->model->getResTex();

    if (this->anmRes->type == 9 && !resTex) return false;

    NNSG3dResMdl *resMdl = this->model->getResMdl();
    NNS_G3dAnmObjInit(this->anmObj, resAnm, resMdl, resTex);
    NNS_G3dRenderObjAddAnmObj(this->model->renderObj, this->anmObj);

    this->isAttached = true;
    return true;
}

void CMotion::detach(void)
{
    if (this->anmObj && this->model && this->isAttached) {
        NNS_G3dRenderObjRemoveAnmObj(this->model->renderObj, this->anmObj);
    }
    this->isAttached = false;
}

int CMotion::tryFinalise(void)
{
    return gNsbResourceMan->tryFinalize(this->anmRes);
}
