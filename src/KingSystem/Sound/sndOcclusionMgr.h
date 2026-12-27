#pragma once

#include <basis/seadTypes.h>

namespace aal {
class Group;
class SimpleTimedFader;
}  // namespace aal

namespace sead {
class Heap;
}

namespace ksys::act {
class ActorCreator;
}

namespace ksys::phys {
union SensorCollisionMask;
class SphereRigidBody;
}  // namespace ksys::phys

namespace ksys::snd {

/// Borrowed from SoundMgr. Only the prefix used by the stage and tag controls is modeled;
/// the trailing fields and the lifetime of the manager belong to the sound system.
class OcclusionMgr {
    OcclusionMgr();
    virtual ~OcclusionMgr();
    OcclusionMgr(const OcclusionMgr&) = delete;
    OcclusionMgr& operator=(const OcclusionMgr&) = delete;

public:
    void initBeforeStageGen(sead::Heap* heap, act::ActorCreator* creator);
    void finalizeStage();

    /// 0x7101056868: starts the occlusion update timer and marks the level as active.
    void requestUpdate();

private:
    bool mInitialized;
    bool mInIndoorArea;
    bool mIndoorOcclusion;
    f32 mIndoorAreaBlend;
    f32 mIndoorOcclusionBlend;
    f32 mOccludedVolume;
    f32 mOccludedLpf;
    f32 mAuxAVolume;
    f32 mMainFieldDungeonAuxAVolume;
    s32 mEnvType;
    phys::SphereRigidBody* mQuerySphere;
    phys::SensorCollisionMask* mReceiverMask;
    aal::Group* mEnvIndoorDefault;
    aal::Group* mEnvIndoorOnly;
    aal::Group* mEnvOutdoor;
    aal::Group* mChemicalFireIndoor;
    aal::Group* mChemicalFireOutdoor;
    aal::Group* mObjIndoor;
    aal::Group* mObjOutdoor;

public:
    // 0x70
    f32 mOcclusionLevel{};

private:
    bool mTagActive{};
    f32 mTagBlend{};
    s32 mTagHoldFrames{};
    aal::SimpleTimedFader* mTagVolumeFade;
    bool mUseCameraPosition;
};

}  // namespace ksys::snd
