#include "Game/Actor/AI/behaviorYunBoIconInfo.h"
#include "Game/UI/uiYunBoIconInfo.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

YunBoIconInfo::YunBoIconInfo(const InitArg& arg) : Behavior(arg) {}

YunBoIconInfo::~YunBoIconInfo() = default;

bool YunBoIconInfo::init_(sead::Heap*) {
    return true;
}

void YunBoIconInfo::enter() {}

void YunBoIconInfo::calc() {
    const auto& mtx = mActor->getMtx();
    ui::YunBoIconInfo info;
    mtx.getTranslation(info.mPosition);
    switch (*mType_s) {
    case 0:
        info.mIndex = 1;
        break;
    case 1:
        info.mIndex = 0;
        break;
    }
    ui::setYunboIconInfo(info);
    ui::setYunboIconVisible(*mVisible_s);
}

void YunBoIconInfo::leave() {}

void YunBoIconInfo::loadParams() {
    getS32(&mType_s, "Type");
    getBool(&mVisible_s, "Visible");
}

}  // namespace uking::behavior
