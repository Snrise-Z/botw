#include "Game/Actor/Action/actionPlayASForDemoPreMove.h"

#include <math/seadMatrix.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

PlayASForDemoPreMove::PlayASForDemoPreMove(const InitArg& arg) : PlayASForDemo(arg) {}

PlayASForDemoPreMove::~PlayASForDemoPreMove() = default;

bool PlayASForDemoPreMove::init_(sead::Heap* heap) {
    return PlayASForDemo::init_(heap);
}

bool PlayASForDemoPreMove::reenter_(ksys::act::ai::ActionBase* other, bool x) {
    return true;
}

// NON_MATCHING: codegen only. The home matrix translation components are held in different
// floating-point temporaries (the x and z components are loaded into the opposite registers), so
// the subtractions use the swapped operands; every value computed and stored is identical.
void PlayASForDemoPreMove::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayASForDemo::enter_(params);

    auto* actor = mActor;
    auto* as_list = actor->getASList();
    auto* model = actor->getModel();
    auto* body = actor->getMainBody();

    sead::Matrix34f home_mtx;
    actor->getHomeMtx(&home_mtx);

    if (as_list && model) {
        sead::Vector3f translation = home_mtx.getTranslation();

        sead::Matrix34f anim_mtx;
        as_list->getAnimDrivenMtx(&anim_mtx, true, 0.0f);
        const sead::Vector3f old_translation = anim_mtx.getTranslation();

        // Advance the animation-driven pose to the end of the demo clip.
        const f32 frame = as_list->getSequenceValue(getTargetIndex(), getSeqBank(),
                                                    &ksys::as::getSlotEndFrame, 0);
        as_list->getAnimDrivenMtx(&anim_mtx, true, frame);
        as_list->setSequenceValue(0, 0, 0.0f);

        translation -= anim_mtx.getTranslation() - old_translation;
        home_mtx.setTranslation(translation);
    }

    if (body) {
        if (body->isAddedToWorld()) {
            actor->setMtx(home_mtx, false, true);
        } else {
            actor->setMtx(home_mtx, true, true);
            actor->onMtxUpdated();
            body->setTransform(home_mtx, ksys::phys::PropagateToLinkedMotions{true});
        }
    }

    setFinished();
}

void PlayASForDemoPreMove::leave_() {
    PlayASForDemo::leave_();
}

void PlayASForDemoPreMove::loadParams_() {
    PlayASForDemo::loadParams_();
}

void PlayASForDemoPreMove::calc_() {}

}  // namespace uking::action
