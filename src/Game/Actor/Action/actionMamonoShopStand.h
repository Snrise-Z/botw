#pragma once

#include <math/seadSphere.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class MamonoShopStand : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(MamonoShopStand, ksys::act::ai::Action)
public:
    explicit MamonoShopStand(const InitArg& arg);
    ~MamonoShopStand() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    /* 0x1c */ sead::Sphere<sead::Vector3f> mBoundSphere{sead::Vector3f::zero, 0.0f};
};
KSYS_CHECK_SIZE_NX150(MamonoShopStand, 0x30);

}  // namespace uking::action
