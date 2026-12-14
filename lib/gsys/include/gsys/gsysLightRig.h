#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>
#include <gfx/seadColor.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <utility/aglParameter.h>

#include "gsys/gsysLightRigObj.h"
#include "gsys/gsysModelRig.h"

namespace sead {
class Heap;
}

namespace gsys {

class Model;
class MaterialAccessKey;

/// Binds a set of environment light objects (of type T) to the bones and materials of a model.
template <typename T>
class LightRig : public ModelRig {
public:
    LightRig();
    ~LightRig() override;

    void initialize(int x, sead::Heap* heap) override;
    void bindBone_(Model* model, const BoneAccessKey& key, const sead::SafeString& name) override;
    void bindMaterial_(Model* model, const MaterialAccessKey& key,
                       const sead::SafeString& name) override;
    void release_(Model* model, int index) override;

    /// Allocates a light object and binds it to the given model. Implemented by the concrete rig.
    virtual LightRigObj<T>* alloc_(Model* model) = 0;
    /// Writes the computed light parameters to the light object.
    virtual void updateObj_(T* obj, const sead::Matrix34f& mtx, const sead::Color4f& diffuse,
                            const sead::Color4f& specular, const sead::Vector3f& dir, f32 param1,
                            f32 param2) const;

private:
    sead::OffsetList<LightRigObj<T>> mInstances;        // 0x260
    agl::utl::Parameter<s32> mAnmType;                  // 0x278
    agl::utl::Parameter<f32> mIntensity;                // 0x298
    agl::utl::Parameter<bool> mSpecular;                // 0x2b8
    agl::utl::Parameter<bool> mIndvSpecCol;             // 0x2d8
    agl::utl::Parameter<sead::Color4f> mColor;          // 0x2f8
    agl::utl::Parameter<sead::Color4f> mColorOffset;    // 0x320
    agl::utl::Parameter<sead::Color4f> mSpecularColor;  // 0x348
    agl::utl::Parameter<f32> mRadius;                   // 0x370
    agl::utl::Parameter<f32> mRadiusOffset;             // 0x390
    agl::utl::Parameter<f32> mCycleA;                   // 0x3b0
    agl::utl::Parameter<f32> mCycleB;                   // 0x3d0
    agl::utl::Parameter<f32> mCycleAR;                  // 0x3f0
    agl::utl::Parameter<f32> mCycleBR;                  // 0x410
    agl::utl::Parameter<f32> mDampParam;                // 0x430
    agl::utl::Parameter<sead::Vector3f> mOffset;        // 0x450
    agl::utl::Parameter<bool> mIsOffsetWorld;           // 0x478
    const sead::Vector3f* mPointLightColor;             // 0x498
    s32 _4a0;                                           // 0x4a0
};

}  // namespace gsys
