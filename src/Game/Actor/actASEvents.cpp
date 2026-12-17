#include "Game/Actor/actASEvents.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::act {

ASEvents::ASEvents(ksys::act::Actor* actor) : mActor(actor) {
    mNames.setBuffer(2, mNameStorage);
}

ASEvents::~ASEvents() = default;

void initAttack(ASEvents* events) {
    events->mAttackPower =
        events->mActor->getParam()->getRes().mGParamList->getAttack()->mImpulse.ref();
    events->mAttackAttr = 0;
}

}  // namespace uking::act
