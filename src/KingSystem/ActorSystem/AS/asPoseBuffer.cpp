#include "KingSystem/ActorSystem/AS/asPoseBuffer.h"

#include "gsys/gsysModel.h"
#include "gsys/gsysModelUnit.h"

namespace ksys::as {

PoseBuffer::PoseBuffer() = default;

PoseBuffer::~PoseBuffer() {
    for (s32 i = 0; i < mUnitPoses.size(); ++i)
        mUnitPoses[i].freeBuffer();
    mUnitPoses.freeBuffer();
}

bool PoseBuffer::initialize(gsys::Model* model, sead::Buffer<ASList::SequenceSet>* sequence_sets,
                            sead::Heap* heap) {
    if (sequence_sets->size() == 0)
        return true;

    const s32 num_units = model->getUnits().size();
    if (num_units == 0)
        return true;

    if (!mUnitPoses.tryAllocBuffer(num_units, heap))
        return false;

    for (s32 i = 0; i < num_units; ++i) {
        const s32 num_bones = model->getUnits().unsafeAt(i)->mModelUnit->getBoneNum();
        if (!mUnitPoses[i].tryAllocBuffer(num_bones, heap))
            return false;

        for (auto& pose : mUnitPoses[i]) {
            pose.mTranslation.set(0.0f, 0.0f, 0.0f);
            pose.mRotation.set(1.0f, 0.0f, 0.0f, 0.0f);
            pose.mScale.set(1.0f, 1.0f, 1.0f);
        }
    }
    mSequenceSets = sequence_sets;
    return true;
}

void PoseBuffer::getBoneLocalRTMatrix(sead::Matrix34f* matrix,
                                      const gsys::BoneAccessKey& key) const {
    const auto& pose = mUnitPoses[key.model_unit_index][key.bone_index];
    matrix->fromQuat(pose.mRotation);
    matrix->setTranslation(pose.mTranslation);
}

void PoseBuffer::setBoneLocalRTMatrix(const sead::Matrix34f& matrix,
                                      const gsys::BoneAccessKey& key) {
    auto& pose = mUnitPoses[key.model_unit_index][key.bone_index];
    matrix.getTranslation(pose.mTranslation);
    matrix.toQuat(pose.mRotation);
}

}  // namespace ksys::as
