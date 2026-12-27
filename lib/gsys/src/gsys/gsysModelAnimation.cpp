#include "gsys/gsysModelAnimation.h"

#include <cstring>

#include <nn/g3d/g3d_ResBoneVisibilityAnimData.h>
#include <nn/g3d/g3d_ResMaterialAnimData.h>
#include <prim/seadMemUtil.h>
#include <prim/seadRuntimeTypeInfo.h>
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
        data.mUnitIndices.freeBuffer();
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
        data.mSlotCount = 0;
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
        slot.mModelUnitIndex = -1;
        slot.mFlags = 0;
        scratch += stride;
    }

    for (u32 i = 0; i < mMaterialAnmSlots.size(); ++i) {
        mMaterialAnmSlots[i].mBinds.setBuffer(slot_num, binds);
        binds += slot_num * sizeof(void*);
        mMaterialAnmSlots[i].mBinds.clear();
    }
}

void ModelAnimation::clearSkeletalAnm(s32 index) {
    AnimationAccessKey<SkeletalAnmType> key;
    key.reset();
    setSkeletalAnmByKey(index, key, nullptr);
}

void ModelAnimation::forceRebindSkeletalAnm() {
    for (auto& slot : mSkeletalAnmSlots)
        slot.mFlags |= SkeletalAnmSlot::NeedsBind;
}

void ModelAnimation::forceRebindMaterialAnm() {
    for (auto& slot : mMaterialAnmSlots)
        slot.mFlags |= MaterialAnmSlot::NeedsBind;
}

// NON_MATCHING: the packed key check tests the index before the type and compares the low
// half to 0xffff instead of testing its complement. The resource walk is identical.
const nn::g3d::ResFile*
ModelAnimation::searchResFile(AnimationAccessKey<SkeletalAnmType> key) const {
    if (!key.isValid())
        return nullptr;

    int end = 0;
    for (const auto& resource : mResources) {
        const auto* file = resource.getResFile();
        end += file->mSkeleAnimCount;
        if (key.getIndex() < end)
            return file;
    }
    return nullptr;
}

AnimationAccessKey<SkeletalAnmType>
ModelAnimation::searchSkeletalKey(const sead::SafeString& name) const {
    int start = 0;
    for (auto it = mResources.begin(), end = mResources.end(); it != end; ++it) {
        const int index = it->searchG3dResSkeletalAnmExIndex(name);
        if (index >= 0)
            return {SkeletalAnmType::Default, s16(start + index)};
        start += it->getResFile()->mSkeleAnimCount;
    }
    AnimationAccessKey<SkeletalAnmType> key;
    key.reset();
    return key;
}

void ModelAnimation::applySkeletalAnm(Model* model) {
    if (mSkeletalAnms.size() <= 0)
        return;
    for (int i = 0; i < mSkeletalAnmData.size(); ++i) {
        if (mSkeletalAnmData[i].mSlotCount == 0)
            continue;
        if (auto* unit = sead::DynamicCast<ModelNW>(model->getUnits().unsafeAt(i)->mModelUnit)) {
            unit->mFlags |= ModelNW::Flag_SkeletalAnimation;
            applySkeletalAnmImpl_(i, unit);
        }
    }
}

void ModelAnimation::applySkeletalAnm(s32 index, ModelNW* unit, bool) {
    if (mSkeletalAnmData[index].mSlotCount != 0) {
        unit->mFlags |= ModelNW::Flag_SkeletalAnimation;
        applySkeletalAnmImpl_(index, unit);
    }
}

void ModelAnimation::enableBlendBoneWeightCallback(bool enable) {
    mSkeletalAnimBlender.SetCalculateBlendWeightCallback(enable ? this : nullptr);
}

void ModelAnimation::finalize() {
    for (auto it = mResources.begin(), end = mResources.end(); it != end; ++it) {
        if (ModelResourceMgr::instance()->isExist(&*it))
            it->countDownAnimationReferenceCounter();
    }
}

s32 ModelAnimation::getMaterialAnmNum(MaterialAnmType type) const {
    int count = mMaterialAnmTypeEndIndex[int(type)];
    if (type != MaterialAnmType::Fsp)
        count -= mMaterialAnmTypeEndIndex[int(type) - 1];
    return count;
}

// NON_MATCHING: the two invalid-key tests are reversed, and the type is compared directly
// to 0xffff rather than checking the complemented low half for zero.
sead::SafeString ModelAnimation::getMaterialAnmName(AnimationAccessKey<MaterialAnmType> key) const {
    if (!key.isValid())
        return sead::SafeString::cEmptyString;
    return getMaterialAnmData_(key.getType(), key.getIndex()).mAnimation->getName();
}

void ModelAnimation::resetMaterialAnmBind(s32 index) {
    auto& slot = mMaterialAnmSlots[index];
    if (!(slot.mFlags & MaterialAnmSlot::MultipleBindings)) {
        for (auto& bound : slot.mBinds)
            bound.mKey.reset();
    }
}

// NON_MATCHING: the compiler uses range tests instead of a jump table for the callbacks and
// preserves the unused upper half of the key argument register. It also retains the explicit
// five-bit shift count mask for the material dirty bits.
void ModelAnimation::applyMaterialAnm(Model* model) {
    int index = 0;
    for (auto& slot : mMaterialAnmSlots) {
        if (slot.isBound() && slot.mModelUnitIndex != -1) {
            auto* anim = slot.mAnimObj;
            auto* unit = sead::DynamicCast<ModelNW>(
                model->getUnits().unsafeAt(slot.mModelUnitIndex)->mModelUnit);
            if (slot.mFlags & MaterialAnmSlot::NeedsBind) {
                anim->Bind(unit->getModelObj()->GetResource());
                slot.mFlags &= ~MaterialAnmSlot::NeedsBind;
                if (mCallback) {
                    const auto key = slot.mKey;
                    switch (key.getType()) {
                    case MaterialAnmType::Fsp:
                    case MaterialAnmType::Fcl:
                    case MaterialAnmType::Fts:
                    case MaterialAnmType::Ftp:
                    case MaterialAnmType::Fvm:
                        mCallback->onMaterialAnmApplied(this, key, index, anim);
                        break;
                    case MaterialAnmType::Fvb:
                        mCallback->onFvbAnmApplied(this, key, index, anim);
                        break;
                    }
                }
            }
            anim->Calculate();
            anim->ApplyTo(unit->getModelObj());
            const u32 dirty_buffers = (1u << (unit->mBufferNum & 31)) - 1u;
            unit->mDisplayListDirtyMask =
                u8((dirty_buffers << 4) | (unit->mDisplayListDirtyMask & 0xf));
        }
        ++index;
    }
}

// NON_MATCHING: after the slot checks the compiler masks the key type only once, using it
// for the 0xffff comparison and again for the prefix lookup instead of complementing it.
sead::SafeString ModelAnimation::getMaterialAnmSlotName(s32 index) const {
    const auto& slot = mMaterialAnmSlots[index];
    if (!slot.isBound())
        return sead::SafeString::cEmptyString;
    return getMaterialAnmName(slot.mKey);
}

// NON_MATCHING: passing the key to each additional binding preserves the unused upper half of
// the argument register, costing an extra saved register. The reverse slot search is unchanged.
void ModelAnimation::setMaterialAnmByKey(s32 index, AnimationAccessKey<MaterialAnmType> key,
                                         f32 frame) {
    auto& slot = mMaterialAnmSlots[index];
    if (slot.mKey != key) {
        slot.mFlags &= ~MaterialAnmSlot::MultipleBindings;
        resetMaterialAnmBind(index);
        slot.mBinds.clear();
        int next = setMaterialAnmByKey_(index, key, frame, 0);
        slot.mBinds.pushBack(&mMaterialAnmSlots[index]);

        // One key can animate several model units. The extra slots are taken from the end.
        while (next != -1) {
            int extra = -1;
            for (auto it = mMaterialAnmSlots.rbegin(); it != mMaterialAnmSlots.rend(); ++it) {
                if (!it->isBound()) {
                    extra = it.getIndex();
                    break;
                }
            }
            next = setMaterialAnmByKey_(extra, key, frame, next);
            slot.mBinds.pushBack(&mMaterialAnmSlots[extra]);
            slot.mFlags |= MaterialAnmSlot::MultipleBindings;
        }
    }
    setMaterialAnmFrame(index, frame);
}

s32 ModelAnimation::setMaterialAnmByKey_(s32 index, AnimationAccessKey<MaterialAnmType> key, f32,
                                         s32 binding) {
    mMaterialAnmSlots[index].mKey = key;
    switch (key.getType()) {
    case MaterialAnmType::Fsp:
        return setMaterialAnm_<MaterialAnmType::Fsp>(key, index, binding);
    case MaterialAnmType::Fcl:
        return setMaterialAnm_<MaterialAnmType::Fcl>(key, index, binding);
    case MaterialAnmType::Fts:
        return setMaterialAnm_<MaterialAnmType::Fts>(key, index, binding);
    case MaterialAnmType::Ftp:
        return setMaterialAnm_<MaterialAnmType::Ftp>(key, index, binding);
    case MaterialAnmType::Fvb:
        return setMaterialAnm_<MaterialAnmType::Fvb>(key, index, binding);
    case MaterialAnmType::Fvm:
        return setMaterialAnm_<MaterialAnmType::Fvm>(key, index, binding);
    }
    return -1;
}

f32 ModelAnimation::setMaterialAnmFrame(s32 index, f32 frame) {
    for (auto& bound : mMaterialAnmSlots[index].mBinds)
        bound.mAnimObj->mFrameCtrl->setFrame(frame);
    return mMaterialAnmSlots[index].mAnimObj->mFrameCtrl->mFrame;
}

// NON_MATCHING: all six searches share a single packed-key return. The original combines
// the last type and the invalid key separately before joining the other five return paths.
AnimationAccessKey<MaterialAnmType>
ModelAnimation::searchMaterialAnmKey(MaterialAnmType type, const sead::SafeString& name) const {
    auto search = [&](MaterialAnmType kind) -> AnimationAccessKey<MaterialAnmType> {
        int start = 0;
        for (auto it = mResources.begin(), end = mResources.end(); it != end; ++it) {
            const int index = it->searchG3dResMaterialAnmExIndex(kind, name);
            if (index >= 0)
                return {kind, s16(start + index)};
            start += it->getMaterialAnmNum(kind);
        }
        AnimationAccessKey<MaterialAnmType> key;
        key.reset();
        return key;
    };
    switch (type) {
    case MaterialAnmType::Fsp:
        return search(MaterialAnmType::Fsp);
    case MaterialAnmType::Fcl:
        return search(MaterialAnmType::Fcl);
    case MaterialAnmType::Fts:
        return search(MaterialAnmType::Fts);
    case MaterialAnmType::Ftp:
        return search(MaterialAnmType::Ftp);
    case MaterialAnmType::Fvb:
        return search(MaterialAnmType::Fvb);
    case MaterialAnmType::Fvm:
        return search(MaterialAnmType::Fvm);
    }
    AnimationAccessKey<MaterialAnmType> key;
    key.reset();
    return key;
}

template <MaterialAnmType type>
bool ModelAnimation::isMaterialAnmLooped_(s32 index) const {
    const auto* animation = getMaterialAnmData_(type, index).mAnimation;
    if constexpr (type == MaterialAnmType::Fvb)
        return (animation->getBoneVisibilityAnimData()->mFlags & 4) != 0;
    else
        return (animation->getMaterialAnimData()->mFlags & 4) != 0;
}

bool ModelAnimation::isMaterialAnmLooped(AnimationAccessKey<MaterialAnmType> key) const {
    switch (key.getType()) {
    case MaterialAnmType::Fsp:
        return isMaterialAnmLooped_<MaterialAnmType::Fsp>(key.getIndex());
    case MaterialAnmType::Fcl:
        return isMaterialAnmLooped_<MaterialAnmType::Fcl>(key.getIndex());
    case MaterialAnmType::Fts:
        return isMaterialAnmLooped_<MaterialAnmType::Fts>(key.getIndex());
    case MaterialAnmType::Ftp:
        return isMaterialAnmLooped_<MaterialAnmType::Ftp>(key.getIndex());
    case MaterialAnmType::Fvb:
        return isMaterialAnmLooped_<MaterialAnmType::Fvb>(key.getIndex());
    case MaterialAnmType::Fvm:
        return isMaterialAnmLooped_<MaterialAnmType::Fvm>(key.getIndex());
    }
    return false;
}

// NON_MATCHING: after checking for Ftp, the compiler retains the redundant invalid-type test
// but drops the zero-type branch in the prefix lookup. Neither branch can be taken for Ftp.
s32 ModelAnimation::getMaterialAnmTextureList(Model*, AnimationAccessKey<MaterialAnmType> key,
                                              f32 frame, const char** out_names, s32 max_count) {
    if (key.getType() != MaterialAnmType::Ftp || !key.isValid())
        return 0;
    return getMaterialAnmData_(key.getType(), key.getIndex())
        .mAnimation->getTextureNameList(frame, out_names, max_count);
}

void ModelAnimation::Exec(nn::g3d::ICalculateBlendWeightCallback::CallbackArg& arg) {
    if (mCallback)
        mCallback->calculateBlendBoneWeight(this, mModelNW, mCurrentSkeletalAnmIndex, arg);
}

}  // namespace gsys
