#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <utility/aglParameter.h>
#include "gsys/gsysModelRig.h"

namespace gsys {

class Model;
class ModelUnit;

/// A model rig that binds occluded effects (Ofx) to a model unit.
template <typename Impl>
class OfxRig : public ModelRig {
public:
    class OfxHook;

    /// One occluded effect instance and the hook it is currently attached to.
    class OfxObj {
    public:
        OfxObj() : mIndex(-1), mOfx(nullptr), mPresetIndex(-1), mHook(nullptr) {}
        virtual ~OfxObj() {}

        int mIndex;        // 0x08
        Impl* mOfx;        // 0x10
        int mPresetIndex;  // 0x18
        OfxHook* mHook;    // 0x20
    };

    /// The object that attaches an Ofx to a bone of a model unit.
    class OfxHook {
    public:
        OfxHook()
            : mListNode(), mObj(nullptr), mModel(nullptr), mModelUnitIndex(-1), mBindNode(),
              mRig(nullptr), mState(-1), mPrevState(0) {}
        virtual ~OfxHook() {}
        virtual void updateFromModel(ModelUnit* unit, u32 flags, f32);

        sead::ListNode mListNode;  // 0x08
        OfxObj* mObj;              // 0x18
        Model* mModel;             // 0x20
        int mModelUnitIndex;       // 0x28
        sead::ListNode mBindNode;  // 0x30
        OfxRig* mRig;              // 0x40
        s16 mState;                // 0x48
        s16 mPrevState;            // 0x4a
    };

    /// The preset index selected by the rig's "PresetIdx" parameter.
    int getPresetIndex() const { return mPresetIndex.ref(); }

private:
    // The list of hooks bound to this rig; not used by OfxResMgr yet.
    u8 _260[0x18];                                   // 0x260
    agl::utl::Parameter<int> mPresetIndex;           // 0x278
    agl::utl::Parameter<sead::Vector3f> mOffset;     // 0x298
    agl::utl::Parameter<sead::Vector3f> mDirection;  // 0x2c0
    u8 _2e8[0x2f0 - 0x2e8];                          // 0x2e8
};

}  // namespace gsys
