#pragma once

#include "Game/Actor/actNpcShopData.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class NPCMakeArtifact : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(NPCMakeArtifact, ksys::act::ai::Action)
public:
    explicit NPCMakeArtifact(const InitArg& arg);
    ~NPCMakeArtifact() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    act::NpcShopData mShopData;  // 0x20
    /// Whether the make-item list of the shop table was loaded successfully.
    bool mHasMakeItemList{};  // 0x40
    /// Set once the make-artifact screen has been opened.
    bool mShopScreenOpen{};  // 0x41
};
KSYS_CHECK_SIZE_NX150(NPCMakeArtifact, 0x48);

}  // namespace uking::action
