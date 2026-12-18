#include "gsys/gsysPointLightRig.h"

#include <utility/aglDevTools.h>

#include "gsys/gsysModel.h"
#include "gsys/gsysModelScene.h"

// TODO: the agl DevTools stub declares this function as `drawPou32Light`; declare the original
// symbol here until the library stub is fixed.
namespace agl::utl::DevTools {
void drawPointLight(agl::DrawContext* context, const sead::Vector3f& position, f32 radius,
                    const sead::Color4f& color, const sead::Matrix34f& mtx,
                    const sead::Matrix44f& mtx2);
}  // namespace agl::utl::DevTools

namespace gsys {

PointLightRig::PointLightRig()
    : mSpecularSize(0.0, "SpecularSize", "ハイライトサイズ (ゼロで点光源)", this),
      mIsGlare(false, "IsGlare", "グレア有効", this),
      mGlareShape(0, "GlareShape", "グレア形状", this),
      mGlareSize(1.0, "GlareSize", "グレアサイズ", this),
      mGlareDirPower(0.0, "GlareDirPower", "グレア指向性 (ゼロで指向性なし)", this),
      mGlareDir(sead::Vector3f::zero, "GlareDir", "グレア指向", this),
      mGlareIntensity(1.0, "GlareIntensity",
                      "グレア強度 (ポイントライトのインテンシティからの比率)", this),
      mGlareDepthOfs(0.0, "GlareDepthOfs", "グレア深度オフセット", this) {}

PointLightRig::~PointLightRig() = default;

LightRigObj<PointLight>* PointLightRig::alloc_(Model* model) {
    return model->getScene()->getGI().alloc(this);
}

void PointLightRig::release_(Model* model, int index) {
    model->getScene()->getGI().free(this, model, index);
    mMaterialColor = nullptr;
}

void PointLightRig::updateObj_(PointLight* obj, const sead::Matrix34f& mtx,
                               const sead::Color4f& diffuse, const sead::Color4f& specular,
                               const sead::Vector3f& position, f32 radius,
                               f32 specular_scale) const {
    obj->mDiffuseColor.ref() = diffuse;
    obj->mSpecularColor.ref() = specular;
    obj->mPosition.ref() = position;
    obj->mRadius.ref() = radius;
    obj->mIntensity.ref() = mIntensity.ref();
    obj->mDampParam.ref() = mDampParam.ref();
    obj->mSpecularSize.ref() = mSpecularSize.ref() * specular_scale;

    sead::Vector3f glare_dir;
    glare_dir.setRotated(mtx, mGlareDir.ref());

    obj->mIsGlare.ref() = mIsGlare.ref();
    obj->mGlareShape.ref() = mGlareShape.ref();
    obj->mGlareSize.ref() = mGlareSize.ref();
    obj->mGlareDirPower.ref() = mGlareDirPower.ref();
    obj->mGlareDir.ref() = glare_dir;
    obj->mGlareIntensity.ref() = mGlareIntensity.ref();
    obj->mGlareDepthOfs.ref() = mGlareDepthOfs.ref();
}

// NON_MATCHING: this build interleaves the identity matrix's element stores with the loads and
// stores of the translation and orders the operands of the flag mask test the other way round; the
// values, size and control flow are identical.
void PointLightRig::drawDebug(agl::DrawContext* context, const sead::Matrix34f& mtx,
                              const sead::Matrix44f& mtx2, int index) const {
    const u16 mask = 1 << index;
    for (LightRigObj<PointLight>& obj : mInstances) {
        if (!obj.isEnable())
            continue;

        const s16 draw_flags = obj.mRigObj.mDrawFlags2;
        if (draw_flags == 0 || (draw_flags & mask) == 0)
            continue;

        agl::utl::DevTools::drawPointLight(context, obj.mPosition.ref(), obj.mRadius.ref(),
                                           obj.mDiffuseColor.ref(), mtx, mtx2);
        agl::utl::DevTools::drawPointLight(context, obj.mPosition.ref(), obj.mSpecularSize.ref(),
                                           obj.mSpecularColor.ref(), mtx, mtx2);

        agl::utl::DevTools::beginDrawImm(context, mtx, mtx2);

        sead::Matrix34f axis_mtx;
        axis_mtx.makeT(obj.mPosition.ref());
        agl::utl::DevTools::drawAxisImm(context, axis_mtx, obj.mRadius.ref(), 1.0f, 1.0f);
    }
}

s32 PointLightRig::getTypeID() const {
    return sTypeInfo->id;
}

}  // namespace gsys
