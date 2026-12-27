#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SandwormTeraShapeChanger : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SandwormTeraShapeChanger, ksys::act::ai::Behavior)
public:
    explicit SandwormTeraShapeChanger(const InitArg& arg);
    ~SandwormTeraShapeChanger() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    void changeShape(bool entering);

    const s32* mEnterShapeIdx{};
    const s32* mLeaveShapeIdx{};
    const bool* mIsSetCurrentShape{};
    s32 mSavedShape = 4;
};
KSYS_CHECK_SIZE_NX150(SandwormTeraShapeChanger, 0x48);

}  // namespace uking::behavior
