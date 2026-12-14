#pragma once

#include <basis/seadTypes.h>
#include <environment/aglEnvObj.h>
#include <math/seadVector.h>
#include <utility/aglParameter.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelRig.h"

namespace gsys {

class ModelUnit;

/// Base class of the rigs that drive occluded effects such as lens flares.
// TODO: this class has not been decompiled yet. Its interface and the layout of its nested
// resource classes are declared here so that OfxResMgr has the correct layout.
template <typename Impl>
class OfxRig : public ModelRig {
public:
    class OfxObj;
    class OfxHook;

    OfxRig();
    ~OfxRig() override;

    virtual void updateObj_(OfxObj* obj, const sead::Matrix34f& mtx, const sead::Vector3f& position,
                            const sead::Vector3f& direction) const = 0;

private:
    // TODO: the list of objects and the transform parameters are not modelled in detail yet.
    u8 _260[0x278 - 0x260];  // 0x260

public:
    /// Index of the preset that drives this rig's effect.
    agl::utl::Parameter<int> mPresetIndex;  // 0x278

private:
    u8 _298[0x2f0 - 0x298];  // 0x298
};

/// A single occluded effect instance owned by an OfxResMgr.
template <typename Impl>
class OfxRig<Impl>::OfxObj {
public:
    OfxObj() : mIndex(-1), mOfx(nullptr), mPresetIndex(-1), mHook(nullptr) {}
    virtual ~OfxObj() {}

    s32 mIndex;        // 0x08
    Impl* mOfx;        // 0x10
    s32 mPresetIndex;  // 0x18
    OfxHook* mHook;    // 0x20
};

/// A hook that links a model unit to one of an OfxResMgr's effect instances.
template <typename Impl>
class OfxRig<Impl>::OfxHook {
public:
    OfxHook()
        : _8(0), _10(0), mObj(nullptr), _20(0), _28(-1), _30(0), _38(0), mRig(nullptr),
          mVisibilityRequest(0xffff), mPrevVisibilityRequest(0xffff) {}
    virtual void updateFromModel(ModelUnit* unit, u32 mask, f32);
    virtual ~OfxHook() {}

    u64 _8;                      // 0x08
    u64 _10;                     // 0x10
    OfxObj* mObj;                // 0x18
    u64 _20;                     // 0x20
    s32 _28;                     // 0x28
    u64 _30;                     // 0x30
    u64 _38;                     // 0x38
    OfxRig<Impl>* mRig;          // 0x40
    u16 mVisibilityRequest;      // 0x48
    u16 mPrevVisibilityRequest;  // 0x4a
};

}  // namespace gsys
