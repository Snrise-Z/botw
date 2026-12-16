#include "Game/Actor/AI/aiSiteBossBigFlameBall.h"

#include "Game/Actor/AI/aiBindParam.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Sent by the actor that picks up the flame ball; carries the bind information.
static constexpr u32 cPossessMessageType = 0x08000058;

SiteBossBigFlameBall::SiteBossBigFlameBall(const InitArg& arg) : SiteBossFlameBall(arg) {}

SiteBossBigFlameBall::~SiteBossBigFlameBall() = default;

bool SiteBossBigFlameBall::init_(sead::Heap* heap) {
    return SiteBossFlameBall::init_(heap);
}

void SiteBossBigFlameBall::enter_(ksys::act::ai::InlineParamPack* params) {
    SiteBossFlameBall::enter_(params);

    mTransOffset = getTransOffset();
    mDestOffset = *mDestOffset_s;
    mRotOffset = *mRotOffset_m;
    mSpeed = *mSpeed_m;
}

void SiteBossBigFlameBall::leave_() {
    SiteBossFlameBall::leave_();
}

void SiteBossBigFlameBall::calc_() {
    SiteBossFlameBall::calc_();
}

void SiteBossBigFlameBall::calcHold() {}

u32 SiteBossBigFlameBall::getAttackType() {
    return 8;
}

sead::Vector3f SiteBossBigFlameBall::getRotOffset() {
    return mRotOffset;
}

bool SiteBossBigFlameBall::handleMessage_(const ksys::Message& message) {
    const ksys::Message* msg = &message;
#ifdef MATCHING_HACK_NX_CLANG
    // The original null-checks the message even though it is passed by reference.
    asm("" : "+r"(msg));
#endif
    if (msg == nullptr || msg->getBrokerId() != u32(-1))
        return SiteBossFlameBall::handleMessage_(*msg);

    if (msg->getType().value != cPossessMessageType)
        return SiteBossFlameBall::handleMessage_(*msg);

    if (msg->getUserData() == nullptr)
        return SiteBossFlameBall::handleMessage_(*msg);

    auto* data = static_cast<BindParam*>(msg->getUserData());
    if (getCurrentChild() == nullptr)
        return SiteBossFlameBall::handleMessage_(*msg);

    mDestOffset = *mDestOffset1_s;

    ksys::act::ai::InlineParamPack pack;
    pack.addPointer(const_cast<char*>(data->mNodeName.cstr()), "NodeName",
                    ksys::AIDefParamType::String, -1);

    mRotOffset = data->mRotOffset;
    mSpeed = 0.1f;

    pack.addVec3(data->mRotOffset, "RotOffset", -1);
    pack.addVec3(mTransOffset, "TransOffset", -1);
    pack.addBool(true, "IsKeepParentActor", -1);
    pack.acquireActor(nullptr, "ParentActor", -1);
    changeChild("所持", &pack);
    return true;
}

void SiteBossBigFlameBall::loadParams_() {
    SiteBossFlameBall::loadParams_();
    getStaticParam(&mDestOffset_s, "DestOffset");
    getStaticParam(&mDestOffset1_s, "DestOffset1");
    getMapUnitParam(&mSpeed_m, "Speed");
    getMapUnitParam(&mRotOffset_m, "RotOffset");
}

}  // namespace uking::ai
