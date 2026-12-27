#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {
class CurseGanonBgm;
}  // namespace ksys::snd

namespace uking::behavior {

class CurseGanonBGMApplyLPF : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(CurseGanonBGMApplyLPF, ksys::act::ai::Behavior)
public:
    explicit CurseGanonBGMApplyLPF(const InitArg& arg);
    ~CurseGanonBGMApplyLPF() override;

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ const f32* mLPF = nullptr;
    /* 0x30 */ ksys::snd::CurseGanonBgm* mBgm = nullptr;
};
KSYS_CHECK_SIZE_NX150(CurseGanonBGMApplyLPF, 0x38);

}  // namespace uking::behavior
