#include "KingSystem/Physics/RigidBody/Shape/physCapsuleShape.h"
#include <Havok/Physics2012/Collide/Shape/Convex/Capsule/hkpCapsuleShape.h>
#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include "KingSystem/Physics/physConversions.h"
#include "KingSystem/Utils/HeapUtil.h"

namespace ksys::phys {

CapsuleShape::CapsuleShape(const CapsuleShapeParam& shape_, hkpShape* hkp_shape_)
    : mVertexA(shape_.vertex_a), mVertexB(shape_.vertex_b), mRadius(shape_.radius),
      mMaterialMask(shape_.common.getMaterialMask()), mHavokShape(hkp_shape_) {
    if (shape_.common.item_code_disable_stick)
        mMaterialMask.getData().setCustomFlag(MaterialMaskData::CustomFlag::ItemCodeDisableStick);
    setMaterialMask(mMaterialMask);
}

void CapsuleShape::setMaterialMask(const MaterialMask& mask) {
    mMaterialMask = mask;
    if (mHavokShape)
        mHavokShape->setUserData(mask.getRawData());
}

CapsuleShape* CapsuleShape::make(const CapsuleShapeParam& param, sead::Heap* heap) {
    void* ptr = util::allocStorage<hkpCapsuleShape>(heap);
    if (ptr == nullptr)
        return nullptr;

    auto* hk_shape =
        new (ptr) hkpCapsuleShape(toHkVec4(param.vertex_a), toHkVec4(param.vertex_b), param.radius);
    return new (heap) CapsuleShape(param, hk_shape);
}

CapsuleShape* CapsuleShape::clone(sead::Heap* heap) const {
    CapsuleShapeParam param_clone;
    param_clone.radius = mRadius;
    param_clone.vertex_a = mVertexA;
    param_clone.vertex_b = mVertexB;

    CapsuleShape* cloned = make(param_clone, heap);
    cloned->setMaterialMask(mMaterialMask);
    return cloned;
}

f32 CapsuleShape::getRadius() const {
    return mRadius;
}

void CapsuleShape::getVertices(sead::Vector3f* va, sead::Vector3f* vb) const {
    if (va != nullptr)
        *va = mVertexA;
    if (vb != nullptr)
        *vb = mVertexB;
}

CapsuleShape::~CapsuleShape() {
    if (mHavokShape != nullptr) {
        ::operator delete(mHavokShape);
        mHavokShape = nullptr;
    }
}

bool CapsuleShape::setRadius(f32 r) {
    if (r == mRadius || r <= 0.0f) {
        return false;
    }
    mRadius = r;
    mFlags.set(Flag::Modified);
    return true;
}

bool CapsuleShape::setVertices(const sead::Vector3f& va, const sead::Vector3f& vb) {
    if (mVertexA == va && mVertexB == vb) {
        return false;
    }
    mVertexA = va;
    mVertexB = vb;
    mFlags.set(Flag::Modified);
    return true;
}

f32 CapsuleShape::getVolume() const {
    f32 dist = (mVertexA - mVertexB).length();
    return sead::Mathf::pi() * mRadius * mRadius * (dist + mRadius * 4.0f / 3.0f);
}

hkpShape* CapsuleShape::getHavokShape() {
    return mHavokShape;
}

const hkpShape* CapsuleShape::getHavokShape() const {
    return mHavokShape;
}

hkpShape* CapsuleShape::updateHavokShape() {
    if (!mFlags.isOn(Flag::Modified))
        return nullptr;

    const auto ref_count = mHavokShape->getReferenceCount();
    mHavokShape =
        new (mHavokShape) hkpCapsuleShape(toHkVec4(mVertexA), toHkVec4(mVertexB), mRadius);
    mHavokShape->setReferenceCount(ref_count);

    setMaterialMask(mMaterialMask);

    mFlags.reset(Flag::Modified);
    return nullptr;
}

void CapsuleShape::setScale(float scale) {
    setRadius(mRadius * scale);

    sead::Vector3f va, vb;
    getVertices(&va, &vb);
    setVertices(va * scale, vb * scale);
}

void CapsuleShape::transformVertices(sead::Vector3f* veca, sead::Vector3f* vecb,
                                     const hkTransformf& rb_vec) {
    if (veca != nullptr) {
        hkVector4 tmp;
        tmp.setTransformedPos(rb_vec, toHkVec4(mVertexA));
        tmp.store<3>(veca->e.data());
    }
    if (vecb != nullptr) {
        hkVector4 tmp;
        tmp.setTransformedPos(rb_vec, toHkVec4(mVertexB));
        tmp.store<3>(vecb->e.data());
    }
}

}  // namespace ksys::phys
