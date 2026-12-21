#include "Game/UI/uiScreenPauseMenuInfo.h"

#include "Game/Actor/Player/actPlayer.h"
#include "Game/UI/uiArmorInfo.h"
#include "Game/UI/uiHeartGaugeState.h"
#include "Game/UI/uiMainScreenPlayerStatusUpPart.h"
#include "Game/UI/uiMainScreenTempMeterPart.h"
#include "Game/UI/uiManager.h"
#include "Game/UI/uiMessageGetGearPart.h"
#include "Game/UI/uiPaPauseSpIconNewPart.h"
#include "Game/UI/uiPartBase.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "Game/UI/uiScreenMainScreen.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiGrammar.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiScreenMgr.h"
#include "KingSystem/System/UI/ui2dDynamicCastMaybe.h"
#include "KingSystem/System/UI/uiControl.h"

namespace uking::ui {

namespace {

/// The armour pieces whose bonus levels are summed up by calcArmorEffectLevels.
static s32 sArmorItemTypesArray[] = {s32(PouchItemType::ArmorHead), s32(PouchItemType::ArmorUpper),
                                     s32(PouchItemType::ArmorLower)};
sead::Buffer<s32> sArmorItemTypes(sArmorItemTypesArray);

}  // namespace

// NON_MATCHING: the two sign tests compile to a different conditional-branch form.
void ScreenPauseMenuInfo::applyStaminaGaugeDelta(f32 delta) {
    StaminaGaugePart& gauge = mStaminaGauge;
    if (delta > 0.01f || delta < -0.01f) {
        gauge.setTargetValue(mExtraStaminaGauge.mPanePos.x + delta);
        gauge.playRecoverLoopAnim();
        if (mExtraStaminaGauge.mPlayerStateFlags & 1)
            gauge.setStateAnimAtMax(false);
    } else {
        gauge.snapTargetToTraceValue();
        gauge.stopRecoverLoopAnim(0.0f);
        if (mExtraStaminaGauge.mPlayerStateFlags & 1)
            gauge.setStateAnimAtMax(true);
    }
}

// NON_MATCHING: the extra stamina value is loaded before the sign tests instead of inside the
// large-delta branch, and the sign tests use a different conditional-branch form.
void ScreenPauseMenuInfo::applyExtraStaminaGaugeDelta(f32 delta) {
    StaminaGaugePart& gauge = mExtraStaminaGauge;
    if (delta > 0.01f || delta < -0.01f) {
        const f32 value = mExtraStaminaGauge.mFadeDistance + delta;
        gauge.setTargetValue(value);
        gauge.setMaxValueAndSizeAnim(value);
        gauge.show(false, false);

        if (mStaminaGauge.isRecoverLoopAnimPlaying() &&
            mStaminaGauge.getRecoverLoopAnimFrame() > 0.0f)
            mStaminaGauge.playRecoverLoopAnim();

        gauge.playRecoverLoopAnim();
    } else {
        gauge.setMaxValueAndSizeAnim(mExtraStaminaGauge.mFadeDistance);
        gauge.snapTargetToTraceValue();
        gauge.stopRecoverLoopAnim(0.0f);
        if (mExtraStaminaGauge.mFadeDistance <= 0.01f && mExtraStaminaGauge.mFadeDistance >= -0.01f)
            gauge.startCloseAnim(false);
    }

    requestCapture_();
}

void ScreenPauseMenuInfo::doDraw_(const eui::DrawInfoEx::RenderBufferInfo* info) {
    eui::Screen::doDraw_(info);
}

// NON_MATCHING: more locals stay live across the calls, so the frame is larger and the arguments
// are spilled differently.
void ScreenPauseMenuInfo::calcArmorEffectLevels(s32* heat_level, s32* cold_level,
                                                s32* bonus_level) {
    s32 cold_count = 0;
    s32 bonus_count = 0;
    s32 heat_count = 0;

    if (PauseMenuDataMgr* mgr = PauseMenuDataMgr::instance()) {
        PouchItemType set_type = PouchItemType::Invalid;
        if (!sAlbumOpenName.isEmpty() && sAlbumOpenName != "None")
            set_type = PauseMenuDataMgr::getType(sAlbumOpenName);

        for (s32 i = 0; i < sArmorItemTypes.size(); ++i) {
            const PouchItemType type = static_cast<PouchItemType>(sArmorItemTypes[i]);
            ArmorInfo info;
            if (type == set_type) {
                getArmorInfo(sAlbumOpenName, &info);
            } else {
                const sead::SafeString* name = mgr->getEquippedItemName(type);
                if (!name || name->isEmpty() || *name == "None")
                    continue;
                getArmorInfo(*name, &info);
            }

            if (info.bonus_id == 0x10)
                bonus_count += info.bonus_level;
            else if (info.bonus_id == 5)
                cold_count += info.bonus_level;
            else if (info.bonus_id == 4)
                heat_count += info.bonus_level;
        }
    }

    s32 flags = 0;
    getArmorSetBonusFlags(&flags, sAlbumOpenName);
    if (heat_count < 1 && (flags & 4))
        heat_count = 1;

    if (bonus_count >= 1 && !(flags & 0x10)) {
        const s32 level = getBonusLevel(0x10);
        if (level < bonus_count)
            bonus_count = level;
    }

    switch (mExtraStaminaGauge.mBonusId) {
    case 3:
        bonus_count += mExtraStaminaGauge.mBonusLevel;
        break;
    case 1:
        cold_count += mExtraStaminaGauge.mBonusLevel;
        break;
    case 0:
        heat_count += mExtraStaminaGauge.mBonusLevel;
        break;
    default:
        break;
    }

    *heat_level = heat_count;
    *cold_level = cold_count;
    *bonus_level = bonus_count;
}

// NON_MATCHING: more locals stay live across the calls, so the frame is larger.
void ScreenPauseMenuInfo::updateBonusEffectIcons() {
    PauseMenuDataMgr* mgr = PauseMenuDataMgr::instance();
    if (!mgr)
        return;

    const s32 num_entries = mNumBonusEntries;
    if (num_entries > 0) {
        for (s32 i = 0; i < num_entries; ++i) {
            mBonusEntries[i].mBonusId = -1;
            mBonusEntries[i].mLevel = 0;
            mBonusEntries[i].mGaugeLevel = 0;
        }
    }

    bool no_bonus_found = true;
    for (s32 i = 0; i < sArmorItemTypes.size(); ++i) {
        const PouchItemType type = static_cast<PouchItemType>(sArmorItemTypes[i]);
        const sead::SafeString* name = mgr->getEquippedItemName(type);
        if (!name || name->isEmpty() || *name == "None")
            continue;

        ArmorInfo info;
        getArmorInfo(*name, &info);
        if (info.bonus_id == -1)
            continue;

        if (num_entries > 0) {
            s32 index = -1;
            for (s32 j = 0; j < num_entries; ++j) {
                if (mBonusEntries[j].mBonusId == info.bonus_id) {
                    index = j;
                    break;
                }
                if (mBonusEntries[j].mBonusId == -1 && index == -1)
                    index = j;
            }

            if (index >= 0) {
                no_bonus_found = false;
                mBonusEntries[index].mBonusId = info.bonus_id;
                mBonusEntries[index].mLevel += info.bonus_level;
            }
        }

        no_bonus_found = false;
    }

    if (no_bonus_found) {
        s32 flags = 0;
        getArmorSetBonusFlags(&flags, sAlbumOpenName);
        if (flags != 0 && num_entries > 0) {
            s32 index = -1;
            for (s32 j = 0; j < num_entries; ++j) {
                if (mBonusEntries[j].mBonusId == 0x24) {
                    index = j;
                    break;
                }
                if (mBonusEntries[j].mBonusId == -1 && index == -1)
                    index = j;
            }

            if (index >= 0) {
                mBonusEntries[index].mBonusId = 0x24;
                mBonusEntries[index].mLevel = 1;
            }
        }
    }

    const s32 bonus_icon = getBonusEffectIconIndex(mExtraStaminaGauge.mBonusId);
    if (bonus_icon != -1 && num_entries > 0) {
        s32 index = -1;
        for (s32 j = 0; j < num_entries; ++j) {
            if (mBonusEntries[j].mBonusId == bonus_icon) {
                index = j;
                break;
            }
            if (mBonusEntries[j].mBonusId == -1 && index == -1)
                index = j;
        }

        if (index >= 0) {
            mBonusEntries[index].mBonusId = bonus_icon;
            mBonusEntries[index].mLevel += mExtraStaminaGauge.mBonusLevel;
            mBonusEntries[index].mGaugeLevel = mExtraStaminaGauge.mBonusLevel;
        }
    }

    if (num_entries <= 0)
        return;

    s32 icon_index = 0;
    s32 last_index = num_entries - 1;
    for (s32 i = 0; i < num_entries; ++i) {
        const BonusEntry& entry = mBonusEntries[i];
        if (entry.mBonusId == -1) {
            if (last_index < mIconParts.size() && mIconParts[last_index] != nullptr) {
                mIconParts[last_index]->clearBonusAndClose();
                --last_index;
            }
            continue;
        }

        if (icon_index >= mIconParts.size())
            continue;

        PaPauseSpIconNewPart* part = mIconParts[icon_index];
        if (!part)
            continue;

        setControlVisibleAndSyncAnimator(part, mExtraStaminaGauge.mSyncControl, true);

        if (eui::Animator* animator = part->getLayout()->mAnimatorLoop) {
            if (animator->mRate == 0.0f)
                animator->PlayFromCurrent(eui::Animator::PlayType(animator->mPlayType), 1.0f);
        }

        part->setBonus(entry.mBonusId);

        if (entry.mLevel >= 1) {
            const s32 remaining = entry.mGaugeLevel > 0 ? entry.mLevel - entry.mGaugeLevel : -1;
            if (remaining < 0) {
                for (s32 j = 0; j < entry.mLevel; ++j)
                    mIconParts[icon_index]->stepGaugeLevelAnim(false);
            } else {
                for (s32 j = 0; j < entry.mLevel; ++j)
                    mIconParts[icon_index]->stepGaugeLevelAnim(j >= remaining);
            }
        }

        ++icon_index;
    }
}

// NON_MATCHING: the bonus flag variable is placed in a different stack slot.
void ScreenPauseMenuInfo::updateSetBonusText() {
    if (!mSetPart)
        return;

    s32 flags = 0;
    getArmorSetBonusFlags(&flags, sAlbumOpenName);
    if (flags == 0) {
        mSetBonusTextShown = false;
    } else {
        mSetBonusTextShown = setArmorSetBonusNameText(mSetPart->getLayout(), "T_Bonus_00", &flags);
        if (mSetBonusTextShown && !mIsHoldingItem) {
            mSetPart->requestOpen(true);
            if (!mSetAnimator)
                return;
            if (isOpened())
                mSetAnimator->PlayAuto(1.0f);
            else
                mSetAnimator->StopAtMin();
            return;
        }
    }

    mSetPart->requestClose(true);
}

// NON_MATCHING: more locals stay live across the calls, so the stack frame is larger.
void ScreenPauseMenuInfo::onOpenStart() {
    act::Player* player = getPlayerActor(nullptr);

    if (mMessageGetGearPart)
        mMessageGetGearPart->setParamVisible(false);

    HeartGaugePart& heart = mHeartGauge;
    heart.open(true);
    heart.refresh(getAnimationStep_(), true);

    if (mHeartGaugeState && mPosAnimator) {
        if (mHeartGaugeState->mExtraHeartRows == 0) {
            if (mPosAnimator->mFrame != 0.0f)
                mPosAnimator->StopAtMin();
        } else if (mPosAnimator->mFrame != static_cast<f32>(mPosAnimator->GetFrameSize())) {
            mPosAnimator->StopAtMax();
        }
    }

    mExtraStaminaGauge.mPanePos.x = getUiStamina();
    mExtraStaminaGauge.mFadeDistance = getUiExtraStamina();
    mExtraStaminaGauge.mPanePos.y = 0;
    mExtraStaminaGauge.mFadeTimer = 0;

    if (player) {
        u8 flags = mExtraStaminaGauge.mPlayerStateFlags;
        if (player->isStaminaExhausted())
            flags |= 1;
        else
            flags &= ~1;

        if (player->mPlayerLink.isEnergyBelowTiredValue())
            flags |= 2;
        else
            flags &= ~2;

        mExtraStaminaGauge.mPlayerStateFlags = flags;
    }

    mStaminaGauge.resyncToCurrentValue();
    mExtraStaminaGauge.resyncToCurrentValue();
    mStaminaGauge.setTracing(false);
    mExtraStaminaGauge.setTracing(false);

    if (!mIsHoldingItem && ksys::gdt::getFlag_IsGet_PortableUnit()) {
        mStaminaGauge.show(true, true);
        if (mExtraStaminaGauge.mFadeDistance > 0.01f || mExtraStaminaGauge.mFadeDistance < -0.01f)
            mExtraStaminaGauge.show(true, true);
    } else {
        mStaminaGauge.startCloseAnim(true);
        mExtraStaminaGauge.startCloseAnim(true);
    }

    Manager* manager = Manager::instance();
    mExtraStaminaGauge.mBonusId = manager->mBonusEffectId;
    mExtraStaminaGauge.mBonusLevel = manager->mBonusEffectLevel;
    mExtraStaminaGauge.mBonusDuration = manager->mBonusEffectTimer;

    if (mExtraStaminaGauge.mSyncControl) {
        if (manager->mBonusEffectId == -1) {
            mExtraStaminaGauge.mSyncControl->requestClose(false);
        } else if (manager->mBonusEffectLevel < 1) {
            mExtraStaminaGauge.mBonusId = -1;
            manager->mBonusEffectId = -1;
            manager->mBonusEffectLevel = 0;
            manager->mBonusEffectTimer = 0;
            mExtraStaminaGauge.mSyncControl->requestClose(false);
        } else {
            mExtraStaminaGauge.mSyncControl->updateBonusEffectTimer(
                mExtraStaminaGauge.mBonusDuration, mExtraStaminaGauge.mBonusId,
                mExtraStaminaGauge.mBonusLevel);

            ScreenMainScreen* main_screen =
                sead::DynamicCast<ScreenMainScreen>(eui::ScreenMgr::instance()->getScreen(37));
            PartBase* sync_source = main_screen ? nn::ui2d::DynamicCastMaybe<PartBase*>(
                                                      main_screen->getControlByGroupIndex(5, 0)) :
                                                  nullptr;
            if (sync_source)
                setControlVisibleAndSyncAnimator(mExtraStaminaGauge.mSyncControl, sync_source,
                                                 false);
            else
                mExtraStaminaGauge.mSyncControl->requestOpen(false);
        }
    }

    if (mTempMeterPart) {
        if (!mIsHoldingItem && ksys::gdt::getFlag_IsGet_PortableUnit())
            mTempMeterPart->requestOpen(false);
        else
            mTempMeterPart->requestClose(false);

        mTemperature = getTempMgrTemperature();

        s32 heat_level = 0;
        s32 cold_level = 0;
        getArmorResistLevels(&heat_level, &cold_level);
        mMaxResistLevel = heat_level > cold_level ? heat_level : cold_level;
        if (cold_level > 0)
            mEnvGaugeFlags |= 2;
        else
            mEnvGaugeFlags &= ~2;

        calcArmorEffectLevels(&mHeatResistLevel, &mColdResistLevel, &mBonusResistLevel);
        mTempMeterPart->setHeatColdResistFromLevels(mHeatResistLevel, mColdResistLevel);

        if (player && act::isChemicalElementEffectActive(player))
            mEnvGaugeFlags |= 8;
        else
            mEnvGaugeFlags &= ~8;

        s32 player_state;
        if (mMaxResistLevel >= 1) {
            mResistType = 3;
            if (player && player->hasDamageStatusMaybe() && !(mEnvGaugeFlags & 8))
                mEnvGaugeFlags |= 1;
            else
                mEnvGaugeFlags &= ~1;
            player_state = 1;
        } else if (player && player->isDamageStatusBit3Or8Maybe()) {
            mResistType = 4;
            mEnvGaugeFlags |= 1;
            if (player->hasElementState(3))
                mEnvGaugeFlags |= 4;
            else
                mEnvGaugeFlags &= ~4;
            player_state = 2;
        } else {
            player_state = 0;
            if (mTemperature < getResistColdVal(0)) {
                mResistType = 2;
            } else if (mTemperature > getResistHotVal(0)) {
                mResistType = 1;
            }
        }

        s32 hot_cold = 2;
        if (PauseMenuDataMgr* mgr = PauseMenuDataMgr::instance()) {
            if (const PouchItem* item = mgr->getEquippedItem(PouchItemType::Sword)) {
                mTemperature = getTemperatureForItemPreviewMaybe(item->getName());
                if (mResistType == 1) {
                    if (mTemperature > getResistHotVal(mHeatResistLevel))
                        mEnvGaugeFlags |= 1;
                    else
                        mEnvGaugeFlags &= ~1;
                    hot_cold = (mEnvGaugeFlags & 1) ? 0 : 2;
                } else if (mResistType == 2) {
                    if (mTemperature < getResistColdVal(mColdResistLevel))
                        mEnvGaugeFlags |= 1;
                    else
                        mEnvGaugeFlags &= ~1;
                    hot_cold = 2 - (mEnvGaugeFlags & 1);
                }
            }
        }

        mTempMeterPart->setTemperature(mTemperature, player_state);
        envGaugeSetPlayerState(mTempMeterPart, (mEnvGaugeFlags & 1) ? player_state : 0);
        envGaugeSetHotColdIndicator(mTempMeterPart, hot_cold);
        envGaugeRequestAppear(mTempMeterPart);
    }

    updateBonusEffectIcons();
    updateSetBonusText();

    if (mIsHoldingItem) {
        for (s32 i = 0; i < mIconParts.size(); ++i) {
            if (mIconParts[i])
                mIconParts[i]->requestClose(false);
        }
    }

    if (mStateAnimator)
        mStateAnimator->StopAtMin();

    sead::FixedStringBuilder<32> text;
    eui::Grammar::formatNumberWithDelimiter(&text, ksys::gdt::getFlag_CurrentRupee());
    setWidgetString(mLayout, "T_Rupee_00", text);

    requestCapture_();
}

}  // namespace uking::ui
