#pragma once

#include <gfx/seadColor.h>
#include <heap/seadDisposer.h>
#include <heap/seadExpHeap.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/Resource/resResDerived.h"
#include "KingSystem/Utils/Thread/ManagedTask.h"
#include "KingSystem/Utils/Types.h"

namespace gsys {
class Model;
class ModelResource;
}  // namespace gsys

namespace uking {

/// Holds the colors and texture names that are read from a horse's model materials.
struct HorseColorInfo {
    sead::Color4f mConstColor1;  // 0x00
    sead::Color4f mConstColor0;  // 0x10
    sead::Color4f mConstColor2;  // 0x20
    sead::Color4f mManeColor;    // 0x30
    /// Name of the texture bound to the body material.
    sead::FixedSafeString<64> mBodyTextureName;  // 0x40
    /// Name of the texture bound to the mane material.
    sead::FixedSafeString<64> mManeTextureName;  // 0x98
};
KSYS_CHECK_SIZE_NX150(HorseColorInfo, 0xf0);

/// Manages the color and material information of horses.
class HorseColorInfoMgr {
    HorseColorInfoMgr() { mTaskDelegate.bind(this, &HorseColorInfoMgr::loadResources); }
    SEAD_SINGLETON_DISPOSER(HorseColorInfoMgr)

public:
    enum class State : s32 {
        Idle = 0,
        Loading = 1,
        Loaded = 2,
    };

    virtual ~HorseColorInfoMgr();

    /// Starts loading the horse model and animation resources on the low priority thread.
    void requestCreateModel();
    /// Requests that the loaded resources be released once the models are no longer needed.
    void requestDeleteModel();
    /// Updates the state of the resource loading task.
    void calc();
    /// Writes the horse's colors and texture names to `info`.
    void getHorseColorInfo(HorseColorInfo* info);
    /// Applies the collar material animation selected by `collarType`/`collarIndex` at `frame`.
    /// The body (0x710094cdcc) has not been decompiled yet; only its signature is known.
    void applyColorMaterialAnim(const s32& collarType, const s32& collarIndex, const s32& frame);
    /// Releases the models and resources. Always leaves the manager in the idle state.
    void unloadModels();

private:
    enum class Flag : u8 {
        /// The loaded resources should be released as soon as they are unused.
        DeleteRequested = 0x1,
        /// Loading failed or the retry limit was reached.
        LoadFailed = 0x2,
    };

    /// Loads the horse model resources on the low priority thread.
    bool loadResources(void* arg);
    /// Creates the body and mane models from the loaded resources.
    bool createModels();

    sead::TypedBitFlag<Flag> mFlags;                                 // 0x28
    u8 mLoadRetryCount = 0;                                          // 0x29
    State mState = State::Idle;                                      // 0x2c
    sead::ExpHeap* mModelHeap = nullptr;                             // 0x30
    gsys::Model* mBodyModel = nullptr;                               // 0x38
    gsys::Model* mManeModel = nullptr;                               // 0x40
    ksys::res::ResDerived mBodyRes;                                  // 0x48
    ksys::res::ResDerived mManeRes;                                  // 0x98
    ksys::res::ResDerived mManeAnimRes;                              // 0xe8
    sead::Delegate1R<HorseColorInfoMgr, void*, bool> mTaskDelegate;  // 0x138
    ksys::ManagedTask mTask{
        sead::IDisposer::HeapNullOption::DoNotAppendDisposerIfNoHeapSpecified};  // 0x158
};
KSYS_CHECK_SIZE_NX150(HorseColorInfoMgr, 0x218);

}  // namespace uking
