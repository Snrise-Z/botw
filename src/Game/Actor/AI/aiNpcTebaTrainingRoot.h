#pragma once

#include "Game/Actor/AI/aiNPCRoot.h"
#include "Game/Actor/actMessage3DText.h"

namespace uking::ai {

class NpcTebaTrainingRoot : public NPCRoot {
    SEAD_RTTI_OVERRIDE(NpcTebaTrainingRoot, NPCRoot)
public:
    explicit NpcTebaTrainingRoot(const InitArg& arg);
    ~NpcTebaTrainingRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    /* 0x238 */ act::Message3DText mMessage;
};
KSYS_CHECK_SIZE_NX150(NpcTebaTrainingRoot, 0x310);

}  // namespace uking::ai
