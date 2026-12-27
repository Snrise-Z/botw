#include "Game/Actor/Query/queryCheckSelectPicture.h"
#include <evfl/Query.h>
#include "Game/UI/uiUtils.h"

namespace uking::query {

CheckSelectPicture::CheckSelectPicture(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckSelectPicture::~CheckSelectPicture() = default;

int CheckSelectPicture::doQuery() {
    if (!mActor)
        return 0;

    return ui::isActorNameInPictureAlbum(mActorName);
}

void CheckSelectPicture::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "ActorName");
}

void CheckSelectPicture::loadParams() {
    getDynamicParam(&mActorName, "ActorName");
}

}  // namespace uking::query
