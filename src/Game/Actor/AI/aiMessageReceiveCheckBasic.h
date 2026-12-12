#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class MessageReceiveCheckBasic : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(MessageReceiveCheckBasic, ksys::act::ai::Ai)
public:
    explicit MessageReceiveCheckBasic(const InitArg& arg);
    ~MessageReceiveCheckBasic() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    virtual bool isMessageReceived() const;
    virtual bool shouldTurnOff() const;
    virtual void resetMessageReceived();

    void changeToOffChild();

protected:
    // 0x38
    bool mMessageReceived{};
};
KSYS_CHECK_SIZE_NX150(MessageReceiveCheckBasic, 0x40);

}  // namespace uking::ai
