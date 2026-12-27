#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SealNoticePlayerSound : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SealNoticePlayerSound, ksys::act::ai::Behavior)
public:
    explicit SealNoticePlayerSound(const InitArg& arg);
    ~SealNoticePlayerSound() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    s32* mPlayerSoundSealRefCount{};
};
KSYS_CHECK_SIZE_NX150(SealNoticePlayerSound, 0x30);

}  // namespace uking::behavior
