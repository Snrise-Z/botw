#include "Game/Actor/Action/actionLookAtObjectSeachAwareness.h"

#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

LookAtObjectSeachAwareness::LookAtObjectSeachAwareness(const InitArg& arg) : LookAtObject(arg) {}

LookAtObjectSeachAwareness::~LookAtObjectSeachAwareness() = default;

bool LookAtObjectSeachAwareness::init_(sead::Heap* heap) {
    return LookAtObject::init_(heap);
}

bool LookAtObjectSeachAwareness::oneShot_() {
    return LookAtObject::oneShot_();
}

void LookAtObjectSeachAwareness::loadParams_() {
    LookAtObject::loadParams_();
    getDynamicParam(&mIsRetrySearchBaseProc_d, "IsRetrySearchBaseProc");
}

// NON_MATCHING: register allocation and basic block ordering differ throughout; the original also
// keeps a redundant hoisted copy of the loop bound next to the reloaded one. The evaluated
// expressions, control flow and results are identical.
bool LookAtObjectSeachAwareness::findLookAtTarget(ksys::act::BaseProcLink* link,
                                                  sead::Vector3f* pos,
                                                  const sead::SafeString& actor_name,
                                                  const sead::SafeString& unique_name) {
    if (actor_name.isEmpty())
        return false;

    auto* awareness = getActor()->getAwareness();
    if (awareness) {
        auto& pool = awareness->getSourcePool();
        if (pool.getNumSources() > 0) {
            f32 best_score = 100000.0f;
            const sead::Vector3f forward = getActor()->getMtx().getBase(2);
            sead::Vector3f eye = getActor()->getMtx().getTranslation();
            eye.y += 1.0f;

            for (s32 i = 0; i < pool.getNumSources(); ++i) {
                auto* source = pool.getSource(i);
                if (source) {
                    ksys::act::ActorLinkConstDataAccess accessor;
                    if (ksys::act::acquireActor(&source->getTargetLink(), &accessor)) {
                        if (actor_name == accessor.getName()) {
                            if (unique_name.isEmpty() ||
                                unique_name == sead::SafeString(accessor.getUniqueName())) {
                                const sead::Vector3f target_pos =
                                    accessor.getActorMtx().getTranslation();
                                sead::Vector3f dir = target_pos - eye;
                                const f32 dist = dir.normalize();

                                if (dist <= sead::Mathf::epsilon()) {
                                    *link = source->getTargetLink();
                                    *pos = target_pos;
                                    return true;
                                }

                                const f32 score = dist + (1.0f - forward.dot(dir)) * 5.0f;
                                if (score < best_score) {
                                    best_score = score;
                                    *link = source->getTargetLink();
                                    *pos = target_pos;
                                }
                            }
                        }
                    }
                }

                if (link->hasProc() && i > 10)
                    return true;
            }
        }

        if (link->hasProc())
            return true;
    }

    if (*mIsRetrySearchBaseProc_d)
        return TurnAndLookToObjBase::findLookAtTarget(link, pos, actor_name, unique_name);

    return false;
}

}  // namespace uking::action
