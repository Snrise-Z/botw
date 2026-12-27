#include "KingSystem/Sound/sndInsectSoundUserPool.h"

#include <prim/seadScopedLock.h>
#include "KingSystem/Sound/sndSoundXLinkUserPool.h"
#include "KingSystem/XLink/XLink.h"
#include "xlink2/xlink2EventSLink.h"

namespace ksys::snd {

namespace {
const char* sUserNames[] = {
    "EnvGrassInsect_Normal_01",      "EnvGrassInsect_Normal_02",
    "EnvGrassInsect_Normal_03",      "EnvGrassInsect_Normal_04",
    "EnvGrassInsect_Normal_05",      "EnvGrassInsect_Normal_06",
    "EnvGrassInsect_Normal_07",      "EnvGrassInsect_Subarctic_01",
    "EnvGrassInsect_Subarctic_02",   "EnvGrassInsect_Subarctic_03",
    "EnvGrassInsect_Subarctic_04",   "EnvGrassInsect_Subtropical_01",
    "EnvGrassInsect_Subtropical_02", "EnvGrassInsect_Subtropical_03",
    "EnvGrassInsect_Subtropical_04", "EnvGrassInsect_Subtropical_05",
    "EnvGrassInsect_Subtropical_06", "EnvGrassInsect_Subtropical_07",
    "EnvGrassInsect_Tropical_01",    "EnvGrassInsect_Tropical_02",
    "EnvGrassInsect_Tropical_03",    "EnvGrassInsect_Tropical_04",
    "EnvGrassInsect_Wetlant_01",
};
}  // namespace

// NON_MATCHING: the EnvSeEmitPoint table index is folded into the load instead of being
// spilled and reloaded. The name buffer and the temporary asset key trade stack slots.
void InsectSoundUserPool::init(sead::Heap* heap) {
    sead::Buffer<const char*> names(sUserNames);
    constexpr s32 env_se_emit_point = 24;
    auto* properties = XLink::sInstance->mPropertyTables[env_se_emit_point];
    if (!properties)
        return;

    mUserPool = new (heap) SoundXLinkUserPool;
    if (!mUserPool)
        return;
    mUserPool->init(names, properties, heap);
    for (auto& slot : mSlots) {
        slot.init(mUserPool, "Insect");
        slot.mPlaybackId = 0;
    }
}

void InsectSoundUserPool::finalize() {
    for (auto& slot : mSlots)
        slot.finalize();
    if (mUserPool) {
        mUserPool->finalize();
        delete mUserPool;
        mUserPool = nullptr;
    }
}

void InsectSoundUserPool::calc() {
    sead::ScopedLock<sead::CriticalSection> lock(&mLock);
    if (mUserPool)
        mUserPool->calc();
    for (auto& slot : mSlots)
        slot.calc();
}

s32 InsectSoundUserPool::play(const sead::SafeString& user_name, const sead::Vector3f& position,
                              s32 point_index) {
    sead::ScopedLock<sead::CriticalSection> lock(&mLock);
    auto* slot = findSlot(user_name);
    if (!slot)
        return -1;

    slot->mPosition = position;
    slot->play(user_name);
    const s32 id = s32(mNextPlaybackId);
    slot->mPlaybackId = id;
    ++mNextPlaybackId;
    slot->mPointIndex = point_index;
    return id;
}

inline const char* InsectSoundUserPool::Slot::getLoadedUserName() const {
    // Match the currently loaded user, not a pending request for a different user.
    auto* user = getUserInstance();
    return user ? user->getUserName() : nullptr;
}

InsectSoundUserPool::Slot* InsectSoundUserPool::findSlot(const sead::SafeString& user_name) {
    for (s32 i = 0; i < NumSlots; ++i) {
        auto& slot = mSlots[i];
        const char* name = slot.getLoadedUserName();
        if (!name || user_name != name)
            continue;
        if (slot.isReady() && !slot.isPlaying())
            return &slot;
    }
    for (s32 i = 0; i < NumSlots; ++i) {
        auto& slot = mSlots[i];
        if (slot.isFree())
            return &slot;
    }
    for (s32 i = 0; i < NumSlots; ++i) {
        auto& slot = mSlots[i];
        if (!slot.isPlaying())
            return &slot;
    }

    // Only take a playing slot if its event is already fading out.
    for (s32 i = 0; i < NumSlots; ++i) {
        auto& slot = mSlots[i];
        const char* name = slot.getLoadedUserName();
        if (!name || user_name != name)
            continue;
        if (slot.isReady() && slot.isFading())
            return &slot;
    }
    for (s32 i = 0; i < NumSlots; ++i) {
        auto& slot = mSlots[i];
        if (slot.isFading())
            return &slot;
    }
    return nullptr;
}

void InsectSoundUserPool::stop(s32 playback_id, s32 fade_time) {
    if (playback_id < 0)
        return;
    sead::ScopedLock<sead::CriticalSection> lock(&mLock);
    // The first request and every unused slot start with ID zero.
    for (auto& slot : mSlots) {
        if (slot.mPlaybackId == playback_id) {
            slot.stop(fade_time);
            slot.mPlaybackId = -1;
        }
    }
}

bool InsectSoundUserPool::isPlaying(s32 playback_id) {
    if (playback_id < 0)
        return false;
    for (s32 i = 0; i < NumSlots; ++i) {
        auto& slot = mSlots[i];
        if (slot.mPlaybackId == playback_id)
            return slot.isPlaying();
    }
    return false;
}

InsectSoundUserPool::Slot::~Slot() = default;

void InsectSoundUserPool::Slot::onPreEmit(xlink2::UserInstanceSLink* user) {}

void InsectSoundUserPool::Slot::onPostEmit(xlink2::UserInstanceSLink* user,
                                           xlink2::HandleSLink* handle) {
    if (!handle)
        return;
    auto* event = static_cast<xlink2::EventSLink*>(handle->getEvent());
    if (event && event->getCreateId() == u32(handle->getCreateId()))
        event->setPos(mPosition);
}

}  // namespace ksys::snd
