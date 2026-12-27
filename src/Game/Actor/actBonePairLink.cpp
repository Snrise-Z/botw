#include "Game/Actor/actBonePairLink.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::act {

BonePairLink::~BonePairLink() = default;

bool BonePairLink::bindByNames(ksys::act::Actor* actor, const sead::SafeString& destination,
                               const sead::SafeString& source) {
    if (isRegistered())
        return false;

    mDestinationName = destination;
    mDestination.getKey().reset();
    mSourceName = source;
    mSource.getKey().reset();

    auto* model = actor->getModel();
    mDestination.search(model, mDestinationName);
    if (!mDestination.isValid())
        return false;
    mSource.search(model, mSourceName);
    return mSource.isValid();
}

// NON_MATCHING: The destination bone index is loaded relative to this rather than to the key.
void BonePairLink::calc(ksys::act::Actor* actor) {
    const auto& destination = mDestination.getKey();
    const auto& source = mSource.getKey();
    if (!destination.isValid() || !source.isValid())
        return;

    auto* model = actor->getModel();
    if (!model)
        return;

    auto mtx = sead::Matrix34f::ident;
    const auto* unit = model->getUnits().unsafeAt(source.model_unit_index)->mModelUnit;
    unit->getBoneWorldMatrix(&mtx, source.bone_index);
    model->setBoneWorldMatrix(destination, mtx);
}

}  // namespace uking::act
