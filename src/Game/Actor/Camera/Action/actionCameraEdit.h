#pragma once

#include "Game/Actor/Action/actionActionEx.h"
#include "Game/Actor/Camera/actEditCamera.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class CameraEdit : public ActionEx {
    SEAD_RTTI_OVERRIDE(CameraEdit, ActionEx)
public:
    explicit CameraEdit(const InitArg& arg);
    ~CameraEdit() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    // 0x20
    uking::act::CameraEditPackNames mPackNames{};
};
KSYS_CHECK_SIZE_NX150(CameraEdit, 0x58);

}  // namespace uking::action
