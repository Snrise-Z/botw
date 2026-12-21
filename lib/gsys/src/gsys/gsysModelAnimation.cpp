#include "gsys/gsysModelAnimation.h"

#include <cstring>

#include <prim/seadMemUtil.h>
#include <prim/seadSafeString.h>

#include "gsys/gsysModel.h"
#include "gsys/gsysModelNW.h"
#include "gsys/gsysModelResource.h"
#include "gsys/gsysORUtil.h"

namespace nn::g3d {

// The pure virtual destructor of the callback interface has no definition in the SDK headers; the
// empty definition here keeps the derived destructor free of an external call.
ICalculateBlendWeightCallback::~ICalculateBlendWeightCallback() = default;

}  // namespace nn::g3d

namespace gsys {

ModelAnimation::CreateArg::CreateArg()
    : mSkeletalAnimNum(4), mMaterialAnimNum(4), mSkeletons(nullptr) {}

ModelAnimation* ModelAnimation::create(ModelResource** resource, const nn::g3d::ResModel** resModel,
                                       s32 num, const CreateArg& arg, Model* model,
                                       CreateResult* result, sead::Heap* heap, sead::Heap* heap2) {
    ModelAnimation* animation = new (heap, 8) ModelAnimation;
    animation->initialize_(resource, resModel, num, arg, model, result, heap, heap2);
    return animation;
}

ModelAnimation::~ModelAnimation() {
    if (mSkeletalAnmSlots.size() > 0) {
        if (mSkeletalAnmSlots[0].mAnimObj.mBuffer)
            operator delete(mSkeletalAnmSlots[0].mAnimObj.mBuffer);
        mSkeletalAnmSlots.freeBuffer();
    }
    if (mMaterialAnmSlots.size() > 0) {
        if (mMaterialAnmSlots[0].mBuffer)
            operator delete(mMaterialAnmSlots[0].mBuffer);
        mMaterialAnmSlots.freeBuffer();
    }
    mResources.freeBuffer();
    for (SkeletalAnmData& data : mSkeletalAnmData)
        data.mSlotIndices.freeBuffer();
    mSkeletalAnmData.freeBuffer();
    for (SkeletalAnm& anm : mSkeletalAnms) {
        if (!(anm.mFlags & 1))
            anm.mData.freeBuffer();
    }
    mSkeletalAnms.freeBuffer();
    for (MaterialAnmData& data : mMaterialAnmData)
        data.mData.freeBuffer();
    mMaterialAnmData.freeBuffer();
}

void ModelAnimation::destroy(ModelAnimation* animation) {
    delete animation;
}

// NON_MATCHING: the compiler spills the create result to the stack and keeps the resource,
// resModel and model pointers in different registers because the skeletal animation initializer is
// only declared here, and it assigns the loop temporaries differently; the calls, conditions and
// stored values are identical.
void ModelAnimation::initialize_(ModelResource** resource, const nn::g3d::ResModel** resModel,
                                 s32 num, const CreateArg& arg, Model* model, CreateResult* result,
                                 sead::Heap* heap, sead::Heap* heap2) {
    mResources.allocBuffer(num, heap);
    for (s32 i = 0; i < num; ++i) {
        mResources.pushBack(resource[i]);
        resource[i]->countUpAnimationReferenceCounter();
    }

    const s32 unit_num = model->getUnits().size();
    mSkeletalAnmData.tryAllocBuffer(unit_num, heap);
    for (SkeletalAnmData& data : mSkeletalAnmData) {
        data.mSlotIndices.tryAllocBuffer(arg.mSkeletalAnimNum, heap);
        if (data.mSlotIndices.size() > 0)
            sead::MemUtil::fillZero(data.mSlotIndices.getBufferPtr(),
                                    data.mSlotIndices.size() * sizeof(u16));
        data.mState = 0;
    }

    mBoneMaxNum = model->countBoneMax();
    mMaterialMaxNum = model->countMaterialMax();

    initializeSkeletalAnm_(resModel, arg, model, result, heap);
    initializeMaterialAnm_(arg, model, result, heap);

    sead::FormatFixedSafeString<1024> name("アニメーション(%s)",
                                           sead::SafeString::cEmptyString.getStringTop());
    ORUtil::setNodeMeta(this, ORUtil::Category::Model, ORUtil::Attribute::Folder, heap2);
}

// NON_MATCHING: the compiler keeps the animation accumulators and the resource, model and result
// pointers in different registers and orders the independent stores of the newly allocated
// animation slots differently; the calls, conditions and stored values are identical.
void ModelAnimation::initializeMaterialAnm_(const CreateArg& arg, Model* model,
                                            CreateResult* result, sead::Heap* heap) {
    if (arg.mMaterialAnimNum == 0)
        return;

    u32 counts[6] = {};
    for (ModelResource& resource : mResources) {
        counts[0] += resource.getMaterialAnmNum(MaterialAnmType::Fsp);
        counts[1] += resource.getMaterialAnmNum(MaterialAnmType::Fcl);
        counts[2] += resource.getMaterialAnmNum(MaterialAnmType::Fts);
        counts[3] += resource.getMaterialAnmNum(MaterialAnmType::Ftp);
        counts[4] += resource.getMaterialAnmNum(MaterialAnmType::Fvb);
        counts[5] += resource.getMaterialAnmNum(MaterialAnmType::Fvm);
    }

    counts[1] += counts[0];
    counts[2] += counts[1];
    counts[3] += counts[2];
    counts[4] += counts[3];
    counts[5] += counts[4];
    if (counts[5] == 0)
        return;

    mMaterialAnmTypeEndIndex[0] = counts[0];
    mMaterialAnmTypeEndIndex[1] = counts[1];
    mMaterialAnmTypeEndIndex[2] = counts[2];
    mMaterialAnmTypeEndIndex[3] = counts[3];
    mMaterialAnmTypeEndIndex[4] = counts[4];
    mMaterialAnmTypeEndIndex[5] = counts[5];

    mMaterialAnmData.tryAllocBuffer(counts[5], heap);

    u32 size = 0;
    u32 alignment = 0;
    u32 num = 0;
    num += initMaterialAnmData_<MaterialAnmType::Fsp>(model, heap, &size, &alignment);
    num += initMaterialAnmData_<MaterialAnmType::Fcl>(model, heap, &size, &alignment);
    num += initMaterialAnmData_<MaterialAnmType::Fts>(model, heap, &size, &alignment);
    num += initMaterialAnmData_<MaterialAnmType::Ftp>(model, heap, &size, &alignment);
    num += initMaterialAnmData_<MaterialAnmType::Fvb>(model, heap, &size, &alignment);
    num += initMaterialAnmData_<MaterialAnmType::Fvm>(model, heap, &size, &alignment);
    mMaterialAnmNum = static_cast<u16>(num);

    const u32 slot_num = arg.mMaterialAnimNum + mMaterialAnmNum;
    mMaterialAnmSlots.tryAllocBuffer(slot_num, heap);

    const u32 stride = (size + mMaterialAnimObjMemorySize + alignment - 1) & -alignment;
    u8* scratch = new (heap, 8) u8[(stride + slot_num * sizeof(void*)) * slot_num];
    u8* binds = scratch + stride * slot_num;
    for (u32 i = 0; i < mMaterialAnmSlots.size(); ++i) {
        MaterialAnmSlot& slot = mMaterialAnmSlots[i];
        slot.mKey.reset();
        slot.mBuffer = scratch;
        u8* obj = scratch + mMaterialAnimObjMemorySize;
        sead::MemUtil::fillZero(obj, sizeof(nn::g3d::AnimObj));
        slot.mAnimObj = new (obj) nn::g3d::AnimObj();
        slot.mState = 0xffff;
        scratch += stride;
    }

    for (u32 i = 0; i < mMaterialAnmSlots.size(); ++i) {
        mMaterialAnmSlots[i].mBinds.setBuffer(slot_num, binds);
        binds += slot_num * sizeof(void*);
        mMaterialAnmSlots[i].mBinds.clear();
    }
}

}  // namespace gsys
