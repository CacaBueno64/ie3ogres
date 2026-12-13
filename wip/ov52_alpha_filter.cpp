// clang-format off
#include "CAlphaFilterScreen.hpp"

#include <nitro/types.h>            // for FALSE, TRUE, s16, s32

#include "CSprButtonCtrl.hpp"       // for gSprButtonCtrl
#include "audioplayer.hpp"          // for AudioPlayer, gAudioPlayer
// clang-format on

/* 0x0211E7E4 */
void CAlphaFilterScreen::initFilterMode(void)
{
    this->unkB6 = 0;
    this->subLetterMode = 0;

    switch (this->filterMode) {
    case 0: {
        // ov52_02123DAC
        s32 rowStarts[10] = {1, 6, 11, 16, 21, 26, 31, 36, 39, 44};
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
        s32 idx = this->getManager()->mode2Widget.getSelectedIndex();
        this->getManager()->setMode2Group(this->getManager()->mode2Widget.getSelectedGroup());
        this->buildMode2List(group->entries[idx].id);
        this->isAlphaMode = 0;
        this->unk13D = 0;
        break;
    }
    case 3: {
        s32 group = this->getManager()->mode3SubWidget.getSelectedIndex() - 1;
        s32 idx = this->getManager()->mode3MainWidget.getSelectedIndex();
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

/* 0x02120BE0 */
s32 CAlphaFilterScreen::buildAlphaList(s32 category)
{
    BOOL forward = TRUE;
    if (this->isAlphaMode != 0) {
        if ((this->stateFlags & 0x10) == 0 && (this->stateFlags & 0x20) != 0) {
            forward = FALSE;
        }
    }

    s32 matchedCategory = FUN_ov131_0213d864(unk_02099F44, category, &this->list, forward);

    u32 count = this->list.count;
    this->pageCount = count / 10;
    s32 rem;
    if (count % 10 == 0) {
        rem = 0;
    } else {
        rem = 1;
    }
    this->pageCount += rem;

    if (this->isAlphaMode != 0) {
        if ((this->stateFlags & 0x10) != 0) {
            this->curPage = 0;
        } else if ((this->stateFlags & 0x20) != 0) {
            this->curPage = this->pageCount - 1;
        } else {
            this->curPage = 0;
        }
    } else {
        this->curPage = 0;
    }

    this->stateFlags &= ~0x10;
    this->stateFlags &= ~0x20;
    return matchedCategory;
}

/* 0x02120F98 */
s32 CAlphaFilterScreen::getNextRowCategory(void)
{
    // ov52_02123E4C
    s32 rowStarts[10] = {1, 6, 11, 16, 21, 26, 31, 36, 39, 44};

    for (s32 i = 0; i < 10; i++) {
        if (this->curCategory < rowStarts[i]) {
            return rowStarts[i];
        }
    }
    return 1;
}

/* 0x02120FFC */
s32 CAlphaFilterScreen::getPrevRowCategory(void)
{
    // ov52_02123E74
    s32 rowStarts[10] = {1, 6, 11, 16, 21, 26, 31, 36, 39, 44};

    for (s32 i = 0; i < 10; i++) {
        if (this->curCategory > rowStarts[9 - i] || this->curCategory == rowStarts[9 - i]) {
            this->curCategory = rowStarts[9 - i];
            break;
        }
    }

    for (s32 i = 0; i < 10; i++) {
        if (this->curCategory > rowStarts[9 - i]) {
            return rowStarts[9 - i];
        }
    }
    return 44;
}

/* 0x02121098 */
s32 CAlphaFilterScreen::getNextCategory(void)
{
    s32 next = this->curCategory + 1;
    if (next > 44) {
        next = 1;
    }
    return next;
}

/* 0x021210AC */
s32 CAlphaFilterScreen::getPrevCategory(void)
{
    s32 prev = this->curCategory - 1;
    if (prev < 1) {
        prev = 44;
    }
    return prev;
}

/* 0x0211ED00 (inside FUN_ov52_0211e9f4) */
void CAlphaFilterScreen::setupSubLetterToggleButton(void)
{
    switch (this->filterMode) {
    case 0:
        this->setButtonGraphic(0x4B, 0x22, 0xD0, 0, reinterpret_cast<void *>(0x0211EF6C), 0);
        this->setButtonAlpha(0x4B, 31);
        this->registerButton(1, 0x4B, 0x4B, 0, 0);
        break;
    case 1:
    case 2:
    case 3:
        this->setButtonAlpha(0x4B, 0);
        break;
    default:
        break;
    }
}

/* 0x0211F2F8..0x0211F36C (inside FUN_ov52_0211ef84) */
void CAlphaFilterScreen::updateAlphaInput(s32 prevCategory)
{
    if ((this->inputFlags & 0x800) != 0) {
        this->stateFlags |= 4;
        this->subLetterMode = ~this->subLetterMode + 2; // toggles 0 <-> 1
        FUN_ov16_0210efac(gSprButtonCtrl, 0x4B);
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

/* 0x0211F6BC..0x0211F7D8 (inside FUN_ov52_0211f5e4) */
void CAlphaFilterScreen::handleAlphaButtonClick(s32 btnId)
{
    if (this->subLetterMode == 0) {
        if (btnId >= 0x31 && btnId <= 0x3B) {
            // ov52_02123DD4
            s32 rowStarts[10] = {1, 6, 11, 16, 21, 26, 31, 36, 39, 44};
            this->isAlphaMode = 1;
            this->curCategory = rowStarts[btnId - 0x31];
            this->curCategory = this->buildAlphaList(this->curCategory);
            gAudioPlayer.playEffect(AudioPlayer::SE_CURSOR);
            this->stateFlags |= 4;
        }
    } else {
        if (btnId >= 0x31 && btnId <= 0x3B) {
            // ov52_02123E9C
            s32 rowBounds[11] = {1, 6, 11, 16, 21, 26, 31, 36, 39, 44, 46};
            for (s32 i = 0; i < 11; i++) {
                if (this->curCategory < rowBounds[i]) {
                    this->curCategory = rowBounds[i - 1] + (btnId - 0x31);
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
