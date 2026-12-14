#include "Game/Actor/AI/aiSignalSendingMagneStickAcceptor.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"

namespace uking::ai {

SignalSendingMagneStickAcceptor::SignalSendingMagneStickAcceptor(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

SignalSendingMagneStickAcceptor::~SignalSendingMagneStickAcceptor() = default;

bool SignalSendingMagneStickAcceptor::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SignalSendingMagneStickAcceptor::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("抜けた", nullptr);
}

void SignalSendingMagneStickAcceptor::calc_() {
    if (!mActor)
        return;

    ksys::act::ActorLinkConstDataAccess nearest;
    findNearestActorInRange(&nearest);
    if (!nearest.hasProc())
        return;

    bool is_linked = false;
    if (auto* map_object = nearest.getMapObject()) {
        if (auto* link_data = map_object->getLinkData()) {
            if (link_data->findLinkWithType(ksys::map::MapLinkDefType::BasicSig))
                is_linked =
                    link_data->mLinksOther.checkLink(ksys::map::MapLinkDefType::BasicSig, true);
        }
    }

    if (isCurrentChild("抜けた")) {
        if (is_linked)
            changeChild("刺さった", nullptr);
    } else if (!is_linked) {
        changeChild("抜けた", nullptr);
    }
}

// NON_MATCHING: pure codegen difference. The compiler assigns the search distance and the source
// position components to a different set of floating-point registers and keeps the actor pointer
// live in an extra callee-saved register, which also grows the stack frame; the iteration and the
// distance computation are identical.
void SignalSendingMagneStickAcceptor::findNearestActorInRange(
    ksys::act::ActorLinkConstDataAccess* out) {
    const f32 max_distance = *mMagneStickMaxSearchDistance_m;

    auto* actor = mActor;
    if (!actor)
        return;

    const sead::Vector3f self_pos = actor->getMtx().getTranslation();

    f32 nearest_distance = max_distance;
    s32 index = 0;
    s32 i = 0;
    while (auto* object = findNextLinkedPreActor(this, actor, &index, nullptr)) {
        ksys::act::ActorLinkConstDataAccess accessor;
        object->getActorWithAccessor(accessor);

        const sead::Vector3f pos = accessor.getActorMtx().getTranslation();
        const f32 distance = (pos - self_pos).length();
        if (distance < nearest_distance) {
            out->acquireActor(accessor);
            nearest_distance = distance;
        }

        ++i;
    }
}

void SignalSendingMagneStickAcceptor::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SignalSendingMagneStickAcceptor::loadParams_() {
    getMapUnitParam(&mMagneStickMaxSearchDistance_m, "MagneStickMaxSearchDistance");
}

}  // namespace uking::ai
