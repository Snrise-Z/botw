#include "Game/Actor/AI/aiChmVolRateCheckBlankOk.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"

namespace uking::ai {

ChmVolRateCheckBlankOk::ChmVolRateCheckBlankOk(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ChmVolRateCheckBlankOk::~ChmVolRateCheckBlankOk() = default;

bool ChmVolRateCheckBlankOk::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The compiler clears the corner array and copies the
// bounding box and its corners in a different instruction order, spills a different set of
// callee-saved registers across the matrix calls and therefore needs a smaller stack frame; the
// operations performed are identical.
void ChmVolRateCheckBlankOk::enter_(ksys::act::ai::InlineParamPack* params) {
    mCorners[0] = sead::Vector3f::zero;
    mCorners[1] = sead::Vector3f::zero;
    mCorners[2] = sead::Vector3f::zero;
    mCorners[3] = sead::Vector3f::zero;
    mCorners[4] = sead::Vector3f::zero;
    mCorners[5] = sead::Vector3f::zero;
    mCorners[6] = sead::Vector3f::zero;
    mCorners[7] = sead::Vector3f::zero;
    mIsValid = (*mFreezeTarget_m == 2);

    const sead::BoundBox3f& self_aabb = mActor->getAabb();
    mMin = self_aabb.getMin();
    mMax = self_aabb.getMax();
    mVolume = (mMax.x - mMin.x) * (mMax.y - mMin.y) * (mMax.z - mMin.z);

    auto* map_object = mActor->getMapObject();
    if (map_object) {
        auto* link_data = map_object->getLinkData();
        if (link_data != nullptr && link_data->mObjects.size() >= 1) {
            ksys::act::ActorLinkConstDataAccess accessor;
            auto* object = link_data->mObjects[0];
            if (object) {
                object->getActorWithAccessor(accessor);

                sead::Vector3f ref_min;
                sead::Vector3f ref_max;
                if (accessor.hasProc() && ksys::act::acc::getAabb(accessor, &ref_min, &ref_max)) {
                    mIsValid = true;

                    mCorners[0].set(ref_min.x, ref_min.y, ref_min.z);
                    mCorners[1].set(ref_max.x, ref_min.y, ref_min.z);
                    mCorners[2].set(ref_max.x, ref_min.y, ref_max.z);
                    mCorners[3].set(ref_min.x, ref_min.y, ref_max.z);
                    mCorners[4].set(ref_min.x, ref_max.y, ref_min.z);
                    mCorners[5].set(ref_max.x, ref_max.y, ref_min.z);
                    mCorners[6].set(ref_max.x, ref_max.y, ref_max.z);
                    mCorners[7].set(ref_min.x, ref_max.y, ref_max.z);

                    mRefVolume =
                        (ref_max.x - ref_min.x) * (ref_max.y - ref_min.y) * (ref_max.z - ref_min.z);

                    sead::Matrix34f inv;
                    inv.setInverse(mActor->getMtx());
                    const sead::Vector3f trans = accessor.getActorMtx().getTranslation();
                    const sead::Matrix34f& ref_mtx = accessor.getActorMtx();
                    for (s32 i = 0; i < 8; ++i)
                        mCorners[i] = inv * (ref_mtx * mCorners[i]);

                    mOnTimer = 1;
                    mRefAabb.set(ref_min + trans, ref_max + trans);
                }
            }
        }
    }

    changeChild("オフ");
    mFlags.set(Flag::Changeable);
}

// NON_MATCHING: pure codegen difference. The compiler keeps the actor scale in a different
// callee-saved register and reloads the box volume after the power call instead of reusing the
// value already held in a register; the operations performed are identical.
void ChmVolRateCheckBlankOk::calc_() {
    if (!mIsValid)
        return;

    auto* actor = mActor;
    if (*mIsInvalidBreakJudge_s) {
        if (*mFreezeTarget_m == 2) {
            const f32 scale = *mDebugScale_s;
            actor->getScale() = sead::Vector3f(scale, scale, scale);
        }
        return;
    }

    const f32 scale = actor->getScale().x;
    if (isCurrentChild("オン"))
        return;

    const f32 scaled_min_x = scale * mMin.x;
    const f32 scaled_max_x = scale * mMax.x;
    const f32 scaled_max_y = scale * mMax.y;
    const f32 scaled_min_z = scale * mMin.z;
    const f32 scaled_max_z = scale * mMax.z;

    switch (*mFreezeTarget_m) {
    case 0: {
        // The original only scales every bound except the minimum y of the box.
        sead::BoundBox3f box;
        box.setMin(sead::Vector3f(scaled_min_x, mMin.y, scaled_min_z));
        box.setMax(sead::Vector3f(scaled_max_x, scaled_max_y, scaled_max_z));

        bool inside = true;
        for (s32 i = 0; i < 8; ++i) {
            if (!box.isInside(mCorners[i])) {
                inside = false;
                break;
            }
        }
        if (inside)
            return;
        break;
    }
    case 1: {
        if (actor->getChemicalStuff() == nullptr)
            return;

        const f32 scale_cubed = sead::Mathf::pow(scale, 3.0f);
        // The original compares in the unordered-inclusive form, hence the negations.
        if (!(mRefVolume > 0.0f))
            return;

        if (!(mVolume * scale_cubed / mRefVolume <= *mVolTh_s))
            return;
        break;
    }
    case 2:
        if (scale <= *mIceBreakScale_m)
            break;
        return;
    default:
        return;
    }

    mOnTimer = 300;
    changeChild("オン");
}

void ChmVolRateCheckBlankOk::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ChmVolRateCheckBlankOk::loadParams_() {
    getStaticParam(&mVolTh_s, "VolTh");
    getStaticParam(&mDebugScale_s, "DebugScale");
    getStaticParam(&mDebugDraw_s, "DebugDraw");
    getStaticParam(&mIsInvalidBreakJudge_s, "IsInvalidBreakJudge");
    getMapUnitParam(&mFreezeTarget_m, "FreezeTarget");
    getMapUnitParam(&mIceBreakScale_m, "IceBreakScale");
}

}  // namespace uking::ai
