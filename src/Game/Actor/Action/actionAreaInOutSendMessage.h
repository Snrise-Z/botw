#pragma once

#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <prim/seadBitFlag.h>
#include "Game/Actor/Area/Action/actionAreaActionBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::action {

class AreaInOutSendMessage : public AreaActionBase {
    SEAD_RTTI_OVERRIDE(AreaInOutSendMessage, AreaActionBase)
public:
    explicit AreaInOutSendMessage(const InitArg& arg);
    ~AreaInOutSendMessage() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    virtual void onActorEnter(ksys::act::ActorLinkConstDataAccess* accessor);
    virtual void onActorLeave(ksys::act::ActorLinkConstDataAccess* accessor);
    virtual bool isIgnoredActor(ksys::act::ActorLinkConstDataAccess* accessor);
    void preObserve() override;
    bool observeActor(ksys::act::ActorLinkConstDataAccess* accessor) override;
    void postObserve() override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const int* mBufferNum_s{};
    // 0x40: double buffer of links to actors observed in the current/previous frame.
    sead::SafeArray<sead::Buffer<ksys::act::BaseProcLink>, 2> mBuffers;
    // 0x60: bit N is set if the actor in the previous buffer slot N is still observed.
    sead::BitFlag8 mMatchedFlags{};
    // 0x64
    s32 mBufferIndex{};
};
KSYS_CHECK_SIZE_NX150(AreaInOutSendMessage, 0x68);

}  // namespace uking::action
