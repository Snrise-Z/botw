#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <container/seadOffsetList.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <utility/aglParameter.h>
#include "gsys/gsysIModelRigObj.h"
#include "gsys/gsysModelRig.h"

namespace agl {
class DrawContext;
}

namespace sead {
class Heap;
}

namespace gsys {

class MaterialAccessKey;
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

        s32 mIndex;        // 0x08
        Impl* mOfx;        // 0x10
        s32 mPresetIndex;  // 0x18
        OfxHook* mHook;    // 0x20
    };

    /// The object that attaches an Ofx to a bone of a model unit.
    class OfxHook : public IModelRigObj {
    public:
        OfxHook() { clearBinding(); }
        virtual ~OfxHook() = default;
        void updateFromModel(ModelUnit* unit, u32 flags, f32 value) override;
        void bind(OfxRig* rig, Model* model, const BoneAccessKey& key);

        void unbind() {
            if (mObj)
                mObj->mHook = nullptr;
            if (mRig)
                mRig->mHooks.erase(this);
            clearBinding();
        }

        /// Reset a detached hook before returning it to the free list.
        void clearBinding() {
            mRig = nullptr;
            mObj = nullptr;
            mModel = nullptr;
            mState = -1;
            mPrevState = 0;
        }

        OfxObj* mObj;              // 0x18
        Model* mModel;             // 0x20
        BoneAccessKey mKey;        // 0x28
        sead::ListNode mBindNode;  // 0x30
        OfxRig* mRig;              // 0x40
        s16 mState;                // 0x48
        s16 mPrevState;            // 0x4a
    };

    OfxRig();
    ~OfxRig() override;

    void initialize(int x, sead::Heap* heap) override;
    void update() override;
    void drawDebug(agl::DrawContext* context, const sead::Matrix34f& mtx,
                   const sead::Matrix44f& mtx2, s32 index) const override;
    void bindBone_(Model* model, const BoneAccessKey& key, const sead::SafeString& name) override;
    void bindMaterial_(Model* model, const MaterialAccessKey& key,
                       const sead::SafeString& name) override;
    void release_(Model* model, int index) override;

    /// The preset index selected by the rig's "PresetIdx" parameter.
    s32 getPresetIndex() const { return mPresetIndex.ref(); }

protected:
    /// Applies the computed position and direction to one occluded effect. Implemented by the
    /// concrete rig class, which knows the effect type.
    virtual void updateObj_(OfxObj* obj, const sead::Matrix34f& mtx, const sead::Vector3f& position,
                            const sead::Vector3f& direction) const = 0;

private:
    /// The hooks currently bound to this rig.
    sead::OffsetList<OfxHook> mHooks;                // 0x260
    agl::utl::Parameter<s32> mPresetIndex;           // 0x278
    agl::utl::Parameter<sead::Vector3f> mOffset;     // 0x298
    agl::utl::Parameter<sead::Vector3f> mDirection;  // 0x2c0
    u8 _2e8[0x2f0 - 0x2e8] = {};                     // 0x2e8
};

}  // namespace gsys
