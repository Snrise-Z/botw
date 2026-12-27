#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Sound/sndEnvSePointMgr.h"
#include "KingSystem/Utils/Types.h"
#include "xlink2/xlink2HandleSLink.h"

namespace aal {
class Group;
class IAssetInfoReadable;
class Listener;
}  // namespace aal

namespace xlink2 {
class IUser;
class SystemSLink;
class UserInstanceSLink;
}  // namespace xlink2

namespace ksys::xlink {
class PropertyTable;
}

namespace ksys {
namespace act {
class Actor;
}  // namespace act
}  // namespace ksys

namespace uking {
class BgmCtrl;
}

namespace ksys::snd {

class BgmGroup;
class BgmMgr;
class DuckingMgr;
class ExpressionSoundCtrl;
class FxMgr;
class OcclusionMgr;
class ResourceManager;
class SceneSoundCtrl;
class SoundAttenuationMgr;
class SoundDuckingGroupSet;
class SoundProxyMgr;
class SoundShieldingAreaMgr;
class UiSoundMgr;

class SoundResource {
    SEAD_SINGLETON_DISPOSER(SoundResource)
    SoundResource() = default;
    virtual ~SoundResource();

public:
    void init(sead::Heap* heap, sead::Heap* debug_heap, bool extra_large);
    sead::Heap* getSoundDebugHeap() const { return mSoundDebugHeap; }

private:
    sead::Heap* mSoundResourceHeap = nullptr;
    /// Secondary sound resource heap; freed unconditionally in the destructor.
    sead::Heap* mSoundResourceListHeap = nullptr;
    sead::Heap* mSoundDebugHeap = nullptr;
};
KSYS_CHECK_SIZE_NX150(SoundResource, 0x40);

enum class AudioChannelType {
    Mono = 1,
    Stereo = 2,
    _5_1ch = 6,
    Other = -1  // TODO: does Other have a definite value?
};

// FIXME: incomplete
struct SoundMgr {
    SEAD_SINGLETON_DISPOSER(SoundMgr)

    SoundMgr() = default;
    virtual ~SoundMgr();

public:
    void finalizeEnvSeAndUiSound();

    /// Returns false if sound is not initialized or another update is already running.
    bool calc();
    /// Updates the audio output mode and settings and recalculates the sound managers that depend
    /// on them. This is the sound work of the frame's invoker-4 job (ksys::frm::MCMgr::invoked4);
    /// calc() runs it as well when that job has not done so already.
    void updateAudioOutputSettings();

    /// Name inferred from the rear speaker gain applied by the surround balance suppliers.
    f32 getSurroundRearVolumeScale() const;

    /// Returns the sound effects manager, stored at offset 0x50.
    FxMgr* getFxMgr() const { return mFxMgr; }

    /// 0x71011fc2d0: returns the default listener from the game's listener poser.
    aal::Listener* getListener() const;

    /// Returns the sound resource manager, stored at offset 0x60.
    ResourceManager* getResourceManager() const { return mResourceManager; }

    /// Registers the sound source of @a handle with the sound manager so that it is updated for
    /// occlusion.
    /// The body (0x710104fa78) has not been decompiled yet; only its signature is known.
    void registerHandle(xlink2::HandleSLink* handle);

    // 0x28
    bool mInitialized = false;
    // 0x30
    BgmMgr* mBgmMgr{};
    // 0x38
    EnvSePointMgr* mEnvSePointMgr{};
    // 0x40
    UiSoundMgr* mUiSoundMgr{};
    // 0x48
    u8 _48[0x8];
    // 0x50
    FxMgr* mFxMgr{};
    // 0x58
    u8 _58[0x8];
    // 0x60
    ResourceManager* mResourceManager{};
    // 0x68
    xlink2::SystemSLink* mSystemSLink{};
    // 0x70
    SoundAttenuationMgr* mSoundAttenuationMgr{};
    // 0x78
    OcclusionMgr* mOcclusionMgr{};
    // 0x80
    DuckingMgr* mDuckingMgr{};
    // 0x88
    SoundDuckingGroupSet* mSoundDuckingGroupSet{};
    // 0x90
    ExpressionSoundCtrl* mExpressionSoundCtrl{};
    // 0x98
    SceneSoundCtrl* mSceneSoundCtrl{};
    // 0xa0
    SoundProxyMgr* mSoundProxyMgr{};
    // 0xa8
    SoundShieldingAreaMgr* mSoundShieldingAreaMgr{};
    // 0xb0
    u8 _b0[0x18];
    // 0xc8
    uking::BgmCtrl* mBgmCtrl{};
    // 0xd0
    u8 _d0[0x1a0];
    // 0x270
    AudioChannelType mAudioChannelType;
};

/// Duration of one audio frame in seconds, even before the audio settings are available.
f32 getSoundFrameDelta();

/// Returns the BGM manager, or nullptr if the sound manager has not been created yet.
BgmMgr* getBgmMgr();

/// Returns the currently selected BGM group, or nullptr if there is none.
/// The body (0x7100ffd7cc) has not been decompiled yet; only its behaviour is known.
BgmGroup* getBgmGroup();

/// 0x710105e3d0: creates an SLink user and binds its property definitions and asset reader.
xlink2::UserInstanceSLink* createSLinkUserInstance(const char* name, sead::Heap* heap,
                                                   aal::IAssetInfoReadable* reader,
                                                   xlink2::IUser* user,
                                                   const xlink::PropertyTable* properties);

/// Emits the SLink asset `asset_key_name` for `actor`, or returns an empty handle.
/// 0x710105dd24
xlink2::HandleSLink searchAndEmitSLink(ksys::act::Actor* actor, const char* asset_key_name,
                                       bool skip_check);

/// Searches for and emits the SLink asset `asset_key_name` for `actor`, storing the resulting
/// event in `handle`.
/// 0x710105ddb8
void emitSLink(ksys::act::Actor* actor, const char* asset_key_name, xlink2::HandleSLink* handle);

xlink2::HandleSLink playExpressionSound(const sead::SafeString& name);

void setSLinkPosition(xlink2::HandleSLink* handle, const sead::Matrix34f& matrix);

/// Returns -1 if the event or its active sound source is no longer available.
f32 getSLinkPlayingTime(xlink2::HandleSLink& handle);

/// Selects the spatial mode from the actor's chemical state once contact reactions are ready.
void setActorSLinkSpatialMode(xlink2::HandleSLink* handle, act::Actor* actor);
/// Selects spatial user parameter mode 1 or 3 on the sounds belonging to the event.
void setSLinkSpatialMode(xlink2::HandleSLink* handle, bool use_mode_3);
/// Selects the spatial mode used by map effects.
void setMapEffectSpatialMode(xlink2::HandleSLink* handle);

/// Collects the largest subtrees under root that contain no excluded groups.
void collectGroupsExcept(sead::PtrArray<aal::Group>* out, aal::Group* excluded,
                         aal::Group* root = nullptr);
void collectGroupsExcept(sead::PtrArray<aal::Group>* out,
                         const sead::PtrArray<aal::Group>& excluded, aal::Group* root = nullptr);

/// Emits the demo sound for the given sound name using the UI sound manager.
/// 0x710105df50
void emitActorGetDemoSound(const sead::SafeString& name);

/// Returns the environment type used to select the xlink sound environment.
/// 0x710105da8c
s64 getEnvTypeForXlink();

/// Returns whether battle music is currently playing.
/// 0x7100ffed80 (unnamed in the function list).
bool isPlayingBattleBgm();

/// Hook called by uking::action::AdvanceTime::enter_ right before the action applies the new time
/// of day. It does nothing in release builds; the original name is unknown, so it is named after
/// its only call site.
/// 0x7100ffee10
void onTimeOfDayChanged();

}  // namespace ksys::snd

namespace ksys::ui {
/// Emits the UI sound `name` and stores the resulting event in `out`.
/// 0x710105df2c
void playSound(const sead::SafeString& name, xlink2::HandleSLink* out);
}  // namespace ksys::ui
