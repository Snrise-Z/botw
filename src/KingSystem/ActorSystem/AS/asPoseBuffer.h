#pragma once

#include <container/seadBuffer.h>
#include <math/seadMatrix.h>
#include <math/seadQuat.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::as {

/// Local bone poses saved by ASList for blending across animation changes.
class PoseBuffer {
public:
    PoseBuffer();
    virtual ~PoseBuffer();

    bool initialize(gsys::Model* model, sead::Buffer<ASList::SequenceSet>* sequence_sets,
                    sead::Heap* heap);
    /// Blends the saved bone transforms into the model for one of the two sequence ranges.
    void blendIntoModel(gsys::Model* model, bool second_range);
    void clearPose() { mHasPose = false; }

    /// The matrix only carries rotation and translation. Scale is stored separately.
    void getBoneLocalRTMatrix(sead::Matrix34f* matrix, const gsys::BoneAccessKey& key) const;
    void setBoneLocalRTMatrix(const sead::Matrix34f& matrix, const gsys::BoneAccessKey& key);

private:
    struct BonePose {
        sead::Vector3f mTranslation;
        sead::Quatf mRotation;
        sead::Vector3f mScale;
    };
    KSYS_CHECK_SIZE_NX150(BonePose, 0x28);

    sead::Buffer<sead::Buffer<BonePose>> mUnitPoses;
    /// Borrowed from the owning ASList.
    sead::Buffer<ASList::SequenceSet>* mSequenceSets = nullptr;
    bool mEnabled = true;
    bool mHasPose = false;
};
KSYS_CHECK_SIZE_NX150(PoseBuffer, 0x28);

}  // namespace ksys::as
