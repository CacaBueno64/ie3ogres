// clang-format off
#include "CMainMenuScreenBinder.hpp"

#include <nitro/pad/common/pad.h>   // for PAD_BUTTON_Y
#include <nitro/types.h>            // for BOOL, FALSE, TRUE, u32

#include "CSprButtonCtrl.hpp"       // for CSprButtonCtrl, gSprButtonCtrl
#include "audioplayer.hpp"          // for AudioPlayer, gAudioPlayer
#include "unk_02099F44.hpp"         // for UnkClass_02099F44, unk_02099F44
// clang-format on

extern "C" void FUN_ov16_0210efac(CSprButtonCtrl *btnMgr, int btnId);

void CMainMenuScreenBinder::initFilterMode(void)
{
    this->unkB6 = 0;
    this->subLetterMode = 0;

    switch (this->filterMode) {
    case 0: {
        // ov52_02123DAC
        int rowStarts[10] = {1, 6, 11, 16, 21, 26, 31, 36, 39, 44};
        this->curCategory = rowStarts[this->getManager()->alphaRowWidget.getSelectedIndex()];
        this->getManager()->resetList();
        this->curCategory = this->buildAlphaList(this->curCategory);
        this->stateFlags |= 4;
        this->isAlphaMode = 1;
        this->unk13D = 0;
        break;
    }
    case 1:
        this->getManager()->resetList();
        this->buildMode1List();
        this->isAlphaMode = 1;
        this->unk13D = 1;
        break;
    case 2: {
        SMode2Group *group = &this->getManager()->mode2Groups[this->getManager()->mode2Widget.getSelectedGroup()];
        int idx = this->getManager()->mode2Widget.getSelectedIndex();
        this->getManager()->setMode2Group(this->getManager()->mode2Widget.getSelectedGroup());
        this->buildMode2List(group->entries[idx].id);
        this->isAlphaMode = 0;
        this->unk13D = 0;
        break;
    }
    case 3: {
        int group = this->getManager()->mode3SubWidget.getSelectedIndex() - 1;
        int idx = this->getManager()->mode3MainWidget.getSelectedIndex();
        SMode3Entry *table = this->getManager()->getMode3Table(group);
        this->getManager()->setMode3Group(group);
        this->buildMode3List(table[idx].id);
        this->isAlphaMode = 0;
        this->unk13D = 0;
        break;
    }
    default:
        break;
    }
}

int CMainMenuScreenBinder::buildAlphaList(int category)
{
    BOOL forward = TRUE;
    if (this->isAlphaMode != 0) {
        if ((this->stateFlags & (1 << 4)) == 0 && (this->stateFlags & (1 << 5)) != 0) {
            forward = FALSE;
        }
    }

    int matchedCategory = unk_02099F44->FUN_ov131_0213d864(category, &this->list, forward);

    u32 count = this->list.size();
    this->pageCount = count / 10;
    int rem;
    if (count % 10 == 0) {
        rem = 0;
    } else {
        rem = 1;
    }
    this->pageCount += rem;

    if (this->isAlphaMode != 0) {
        if ((this->stateFlags & (1 << 4)) != 0) {
            this->curPage = 0;
        } else if ((this->stateFlags & (1 << 5)) != 0) {
            this->curPage = this->pageCount - 1;
        } else {
            this->curPage = 0;
        }
    } else {
        this->curPage = 0;
    }

    this->stateFlags &= ~(1 << 4);
    this->stateFlags &= ~(1 << 5);
    return matchedCategory;
}

int CMainMenuScreenBinder::getNextRowCategory(void)
{
    // ov52_02123E4C
    int rowStarts[10] = {1, 6, 11, 16, 21, 26, 31, 36, 39, 44};

    for (int i = 0; i < 10; i++) {
        if (this->curCategory < rowStarts[i]) {
            return rowStarts[i];
        }
    }
    return 1;
}

int CMainMenuScreenBinder::getPrevRowCategory(void)
{
    // ov52_02123E74
    int rowStarts[10] = {1, 6, 11, 16, 21, 26, 31, 36, 39, 44};

    for (int i = 0; i < 10; i++) {
        if (this->curCategory > rowStarts[9 - i] || this->curCategory == rowStarts[9 - i]) {
            this->curCategory = rowStarts[9 - i];
            break;
        }
    }

    for (int i = 0; i < 10; i++) {
        if (this->curCategory > rowStarts[9 - i]) {
            return rowStarts[9 - i];
        }
    }
    return 44;
}

int CMainMenuScreenBinder::getNextCategory(void)
{
    int next = this->curCategory + 1;
    if (next > 44) {
        next = 1;
    }
    return next;
}

int CMainMenuScreenBinder::getPrevCategory(void)
{
    int prev = this->curCategory - 1;
    if (prev < 1) {
        prev = 44;
    }
    return prev;
}

void CMainMenuScreenBinder::setupSubLetterToggleButton(void)
{
    switch (this->filterMode) {
    case 0:
        this->setButtonGraphic(75, 34, 208, 0, 410, 0);
        this->setButtonAlpha(75, 31);
        this->registerButton(1, 75, 75, 0, 0);
        break;
    case 1:
    case 2:
    case 3:
        this->setButtonAlpha(75, 0);
        break;
    default:
        break;
    }
}

void CMainMenuScreenBinder::updateAlphaInput(int prevCategory)
{
    if ((this->inputFlags & PAD_BUTTON_Y) != 0) {
        this->stateFlags |= 4;
        this->subLetterMode = ~this->subLetterMode + 2; // toggles 0 <-> 1
        FUN_ov16_0210efac(gSprButtonCtrl, 75);
        gAudioPlayer.playEffect(AudioPlayer::SE_SELECT);
    }

    if (prevCategory != this->curCategory) {
        if (this->curCategory < 1) {
            this->curCategory = 46;
        } else if (this->curCategory > 46) {
            this->curCategory = 1;
        }
        this->curCategory = this->buildAlphaList(this->curCategory);
    }
}

void CMainMenuScreenBinder::handleAlphaButtonClick(int btnId)
{
    if (this->subLetterMode == 0) {
        if (btnId >= 49 && btnId <= 59) {
            // ov52_02123DD4
            int rowStarts[10] = {1, 6, 11, 16, 21, 26, 31, 36, 39, 44};
            this->isAlphaMode = 1;
            this->curCategory = rowStarts[btnId - 49];
            this->curCategory = this->buildAlphaList(this->curCategory);
            gAudioPlayer.playEffect(AudioPlayer::SE_CURSOR);
            this->stateFlags |= 4;
        }
    } else {
        if (btnId >= 49 && btnId <= 59) {
            // ov52_02123E9C
            int rowBounds[11] = {1, 6, 11, 16, 21, 26, 31, 36, 39, 44, 46};
            for (int i = 0; i < 11; i++) {
                if (this->curCategory < rowBounds[i]) {
                    this->curCategory = rowBounds[i - 1] + (btnId - 49);
                    break;
                }
            }
            this->isAlphaMode = 1;
            this->curCategory = this->buildAlphaList(this->curCategory);
            this->stateFlags |= 4;
            gAudioPlayer.playEffect(AudioPlayer::SE_CURSOR);
        }
    }
}
