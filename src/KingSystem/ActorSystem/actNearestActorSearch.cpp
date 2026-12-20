#define NEAREST_ACTOR_SEARCH_EMIT_OUT_OF_LINE_DTOR
#include "KingSystem/ActorSystem/actNearestActorSearch.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectSystem.h"

namespace ksys::act {

NearestActorSearch::NearestActorSearch(const char* name, Actor* self, BaseProc** result,
                                       const sead::Vector3f& pos)
    : mPosition(pos), mSameGroupActorName(), mName(name), mSelf(self), mResult(result) {
    mSameGroupActorName = sead::SafeString::cEmptyString;
    if (mSelf) {
        mSameGroupActorName = mSelf->getName();

        const auto* gparam = mSelf->getParam()->getRes().mGParamList;
        if (gparam) {
            const auto* system_param = gparam->getSystem();
            if (system_param && !system_param->mSameGroupActorName.ref().isEmpty())
                mSameGroupActorName = system_param->mSameGroupActorName.ref();
        }

        mSelf->getMtx().getTranslation(mPosition);
    }

    mDistance = sead::Mathf::maxNumber();
}

NearestActorSearch::~NearestActorSearch() = default;

NearestActorByUniqueNameSearch::NearestActorByUniqueNameSearch(const sead::Vector3f& pos,
                                                               const sead::SafeString& name)
    : mPosition(pos), mName(name), mDistance(-1.0f) {}

}  // namespace ksys::act
