#include <environment/aglLight.h>
#include <gsys/gsysPointLight.h>
#include <gsys/gsysSpotLight.h>

namespace agl::env {

const TypeInfo* DirectionalLight::sTypeInfo = nullptr;
const TypeInfo* PointLight::sTypeInfo = nullptr;
const TypeInfo* SpotLight::sTypeInfo = nullptr;

// NON_MATCHING: Only the INamedObj thunks differ; they keep a register for the adjusted pointer.
DirectionalLight::~DirectionalLight() {
    mBacksideDirections.freeBuffer();
    mViewDirections.freeBuffer();
}

void DirectionalLight::drawDebug(DrawContext* context, const sead::Matrix34f& view,
                                 const sead::Matrix44f&, s32 index) const {
    sead::Vector3f direction = getDirection();
    const f32 intensity = getIntensity();
    const sead::Color4f diffuse = getDiffuseColor() * intensity;
    const sead::Color4f specular = getSpecularColor() * intensity;
    const sead::Color4f backside = getBacksideColor() * intensity;
    if (mViewCoordinate.ref()) {
        sead::Matrix34f inverse;
        inverse.setInverse(view);
        direction.rotate(inverse);
    }
    drawDirectionalLight(context, index, direction, diffuse, specular, backside);
}

s32 DirectionalLight::getTypeID() const {
    return sTypeInfo->id;
}

PointLight::PointLight()
    : mDiffuseColor(sead::Color4f::cWhite, "DiffuseColor", "ディフューズカラー", this),
      mSpecularColor(sead::Color4f::cWhite, "SpecularColor", "スペキュラカラー", this),
      mPosition(sead::Vector3f::zero, "Position", "位置", this),
      mRadius(1.0f, "Radius", "半径", this),
      mIntensity(1.0f, "Intensity", "インテンシティ", "Min=0,Max=8", this),
      mDampParam(1.0f, "DampParam", "減衰", this) {}

PointLight::~PointLight() {
    mViewPositions.freeBuffer();
}

void PointLight::initialize(s32 num_views, sead::Heap* heap) {
    mViewPositions.tryAllocBuffer(num_views, heap, 8);
}

void PointLight::updateView(const ViewData& view, s32 index) {
    mViewPositions[index].setMul(view.mViewMtx, mPosition.ref());
}

void PointLight::drawDebug(DrawContext* context, const sead::Matrix34f&, const sead::Matrix44f&,
                           s32 index) const {
    drawPointLight(context, index, mPosition.ref(), mRadius.ref(), mDiffuseColor.ref(),
                   mSpecularColor.ref());
}

s32 PointLight::getTypeID() const {
    return sTypeInfo->id;
}

SpotLight::~SpotLight() {
    mViewPositions.freeBuffer();
    mViewDirections.freeBuffer();
}

void SpotLight::initialize(s32 num_views, sead::Heap* heap) {
    mViewPositions.tryAllocBuffer(num_views, heap, 8);
    mViewDirections.tryAllocBuffer(num_views, heap, 8);
}

void SpotLight::updateView(const ViewData& view, s32 index) {
    mViewPositions[index].setMul(view.mViewMtx, mPosition.ref());
    mViewDirections[index].setRotated(view.mViewMtx, mDirection.ref());
    mViewDirections[index].normalize();
}

void SpotLight::drawDebug(DrawContext*, const sead::Matrix34f&, const sead::Matrix44f&, s32) const {
}

s32 SpotLight::getTypeID() const {
    return sTypeInfo->id;
}

}  // namespace agl::env
