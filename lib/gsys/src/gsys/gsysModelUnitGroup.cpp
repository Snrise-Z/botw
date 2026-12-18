#include <gsys/gsysModelUnitGroup.h>

#include <heap/seadHeap.h>

#include <gsys/gsysModel.h>
#include <gsys/gsysModelAnimation.h>
#include <gsys/gsysORUtil.h>

namespace gsys {

ModelUnitGroup::CreateArg::CreateArg(const sead::SafeString& name, const sead::SafeString& name2)
    : mCount(0) {
    mNames[mCount++] = name;
    mNames[mCount++] = name2;
}

ModelUnitGroup::ModelUnitGroup(const CreateArg& arg, Model* model, sead::Heap* heap,
                               sead::Heap* debug_heap)
    : mModel(model), mCurrent(nullptr), mNext(nullptr) {
    mUnits.allocBuffer(arg.mCount, heap, 8);

    // Resolve the names of the model units that belong to the group.
    for (s32 i = 0; i < arg.mCount; ++i) {
        const s32 unit_index = model->searchModelUnitIndex_(arg.mNames[i]);
        mUnits.pushBack(&model->mUnitPool[unit_index]);
    }

    mCurrent = mUnits[0];

    ORUtil::setNodeMeta(this, ORUtil::Category::Model, ORUtil::Attribute::Debug, debug_heap);
}

ModelUnitGroup::~ModelUnitGroup() {
    mUnits.freeBuffer();
}

ModelUnit* ModelUnitGroup::setCurrent(int index) {
    ModelInfo* info = mUnits[index];
    mCurrent = info;

    const u32 access_index = info->mAccessIndex;
    if (mModel->getUnits().size() > access_index)
        mModel->getUnits().replace(access_index, info);

    mModel->updateModelAccesssHandle_();
    mModel->updateTree_();

    if (mModel->getAnimation()) {
        mModel->getAnimation()->forceRebindSkeletalAnm();
        mModel->getAnimation()->forceRebindMaterialAnm();
    }

    return mCurrent->mModelUnit;
}

}  // namespace gsys
