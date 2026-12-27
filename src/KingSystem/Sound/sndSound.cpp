#include "KingSystem/Sound/sndSound.h"

#include <aal/GroupFolder.h>
#include <aal/GroupMgr.h>
#include <aal/Settings.h>
#include <aal/SoundSource.h>
#include <aal/SystemAccessor.h>
#include <heap/seadDisposer.h>
#include <heap/seadExpHeap.h>
#include <heap/seadFrameHeap.h>
#include <xlink2/xlink2AssetExecutorSLink.h>
#include <xlink2/xlink2EventSLink.h>

#include "KingSystem/ActorSystem/Reaction/actContactReactionUnit.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Sound/sndExpressionSoundCtrl.h"
#include "KingSystem/Sound/sndUiSoundMgr.h"
#include "KingSystem/System/StageInfo.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace ksys::snd {

SEAD_SINGLETON_DISPOSER_IMPL(SoundResource)
SEAD_SINGLETON_DISPOSER_IMPL(SoundMgr)

SoundResource::~SoundResource() {
    mSoundResourceHeap->destroy();
    // Created outside init(); the destructor always frees it, so it is never null.
    mSoundResourceListHeap->destroy();
    if (mSoundDebugHeap)
        mSoundDebugHeap->destroy();
}

void SoundResource::init(sead::Heap* heap, sead::Heap* debug_heap, bool extra_large) {
    mSoundResourceHeap =
        sead::FrameHeap::create(extra_large ? 0x9583000 : 0x6383000, "SoundResource", heap, 0x1000,
                                sead::FrameHeap::cHeapDirection_Forward, false);
    if (debug_heap)
        mSoundDebugHeap = sead::ExpHeap::create(0x1E00000u, "SoundDebug", debug_heap, 0x1000,
                                                sead::ExpHeap::cHeapDirection_Forward, false);
}

void SoundMgr::finalizeEnvSeAndUiSound() {
    if (mEnvSePointMgr)
        mEnvSePointMgr->finalize();
    if (mUiSoundMgr)
        mUiSoundMgr->finalize();
}

f32 getSoundFrameDelta() {
    if (const auto* settings = aal::SystemAccessor::getSettings())
        return settings->getFrameDelta();
    return 1.0f / 30.0f;
}

xlink2::HandleSLink playExpressionSound(const sead::SafeString& name) {
    return SoundMgr::instance()->mExpressionSoundCtrl->playSound(name);
}

static xlink2::EventSLink* getSLinkEvent(xlink2::HandleSLink& handle) {
    auto* event = handle.getEvent();
    if (!event || event->getCreateId() != u32(handle.getCreateId()))
        return nullptr;
    return static_cast<xlink2::EventSLink*>(event);
}

f32 getSLinkPlayingTime(xlink2::HandleSLink& handle) {
    if (auto* event = getSLinkEvent(handle)) {
        if (auto* executor = event->getAliveAssetExecutor()) {
            if (auto* source = executor->getHandle()->getSoundSource())
                return source->getPlayingTime();
        }
    }
    return -1.0f;
}

void setSLinkPosition(xlink2::HandleSLink* handle, const sead::Matrix34f& matrix) {
    if (!handle)
        return;
    if (auto* event = getSLinkEvent(*handle))
        event->setPos(matrix.getTranslation());
}

static u32 getSLinkSounds(sead::PtrArray<aal::Handle>* sounds, xlink2::HandleSLink& handle) {
    if (auto* event = getSLinkEvent(handle))
        return event->getSoundHandle(sounds);
    return 0;
}

static inline void setSpatialMode(const sead::PtrArray<aal::Handle>& sounds, u32 count, u64 mode) {
    for (u32 i = 0; i < count; ++i) {
        auto* source = sounds[i]->getSoundSource();
        if (!source)
            return;
        auto& setting = source->getSpatialSetting();
        const u64 param = setting.getSpatialCalculatorSetting().getUserParam();
        setting.setUserParam((param & ~u64(7)) | mode);
    }
}

void setActorSLinkSpatialMode(xlink2::HandleSLink* handle, act::Actor* actor) {
    if (!handle)
        return;

    sead::FixedPtrArray<aal::Handle, 8> sounds;
    const u32 count = getSLinkSounds(&sounds, *handle);
    if (!count)
        return;

    const auto* chemical = actor->getChemicalStuff();
    if (!chemical)
        return;
    const auto* reaction = actor->getContactReactionUnit();
    if (reaction && reaction->getCalcCount() < 2)
        return;

    setSpatialMode(sounds, count, (chemical->mStateFlags & (1 << 8)) ? 3 : 1);
}

void setSLinkSpatialMode(xlink2::HandleSLink* handle, bool use_mode_3) {
    if (!handle)
        return;

    sead::FixedPtrArray<aal::Handle, 8> sounds;
    const u32 count = getSLinkSounds(&sounds, *handle);
    if (count)
        setSpatialMode(sounds, count, use_mode_3 ? 3 : 1);
}

void setMapEffectSpatialMode(xlink2::HandleSLink* handle) {
    if (!handle)
        return;

    sead::FixedPtrArray<aal::Handle, 8> sounds;
    const u32 count = getSLinkSounds(&sounds, *handle);
    setSpatialMode(sounds, count, 4);
}

static void collectSubtrees(sead::PtrArray<aal::Group>* out,
                            const sead::PtrArray<aal::Group>& excluded, aal::Group* group) {
    bool has_excluded_descendant = false;
    for (const auto& other : excluded) {
        if (&other == group)
            return;
        has_excluded_descendant |= aal::GroupMgr::isUnderAncestorOrSelf(&other, group);
    }

    if (has_excluded_descendant) {
        for (auto* node = group->child(); node; node = node->next())
            collectSubtrees(out, excluded, node->value());
    } else {
        out->pushBack(group);
    }
}

void collectGroupsExcept(sead::PtrArray<aal::Group>* out, aal::Group* excluded, aal::Group* root) {
    sead::FixedPtrArray<aal::Group, 1> groups;
    if (excluded)
        groups.pushBack(excluded);
    collectGroupsExcept(out, groups, root);
}

void collectGroupsExcept(sead::PtrArray<aal::Group>* out,
                         const sead::PtrArray<aal::Group>& excluded, aal::Group* root) {
    if (!root) {
        auto* mgr = aal::SystemAccessor::getGroupMgr();
        if (!mgr)
            return;
        root = mgr->getDefaultGroupFolder();
    }
    out->clear();
    collectSubtrees(out, excluded, root);
}

void emitActorGetDemoSound(const sead::SafeString& name) {
    SoundMgr::instance()->mUiSoundMgr->emitGetItemSound(name);
}

s64 getEnvTypeForXlink() {
    const sead::SafeString& map_type = StageInfo::getCurrentMapType();
    if (map_type == "MainField" || map_type == "GameTestField" || map_type == "AocField")
        return 1;

    if (map_type == "CDungeon")
        return 2;

    if (map_type == "MainFieldDungeon") {
        if (StageInfo::getCurrentMapName() == "EnduranceDungeon")
            return 1;
        return 3;
    }

    return 0;
}

void onTimeOfDayChanged() {}

}  // namespace ksys::snd

namespace ksys::ui {

void playSound(const sead::SafeString& name, xlink2::HandleSLink* out) {
    snd::SoundMgr::instance()->mUiSoundMgr->playSound(name, out);
}

}  // namespace ksys::ui

namespace ksys::act {

void Actor::setXLinkActionName(const char* name, bool apply_speaker_balance, bool scale_priority) {
    if (mXLink)
        mXLink->setActionName(name, apply_speaker_balance, false, scale_priority);
}

bool Actor::setXLinkPropertyValue(u32 idx, f32 value) {
    if (!mXLink || !mXLink->mSLinkUserInstance)
        return false;
    mXLink->mSLinkUserInstance->setPropertyValue(idx, value);
    return true;
}

bool Actor::setXLinkPropertyValue(u32 idx, s32 value) {
    if (!mXLink || !mXLink->mSLinkUserInstance)
        return false;
    mXLink->mSLinkUserInstance->setPropertyValue(idx, value);
    return true;
}

}  // namespace ksys::act