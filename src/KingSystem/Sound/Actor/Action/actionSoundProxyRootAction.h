#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace sead {
class Heap;
}

namespace xlink2 {
class HandleSLink;
}

namespace ksys::snd {

class SoundProxy;

class SoundProxyRootAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(SoundProxyRootAction, ksys::act::ai::Action)
public:
    explicit SoundProxyRootAction(const InitArg& arg);
    ~SoundProxyRootAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    /// Updates the sound proxy's shape to match the area the actor is placed in.
    void update_();

    bool mActive = false;                    // 0x1c
    SoundProxy* mProxy = nullptr;            // 0x20
    sead::Heap* mHeap = nullptr;             // 0x28
    u32 _30 = 0;                             // 0x30
    xlink2::HandleSLink* mHandle = nullptr;  // 0x38
};
KSYS_CHECK_SIZE_NX150(SoundProxyRootAction, 0x40);

}  // namespace ksys::snd
