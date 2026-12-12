#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include <xlink2/xlink2IUser.h>

namespace ksys::xlink {
class DummyXLinkUser : public xlink2::IUser {
public:
    virtual ~DummyXLinkUser();

    sead::Matrix34f* getBoneWorldMtxPtr(const char* bone_name) const override;
    void getReservedAssetName(xlink2::ToolConnectionContext* ctx) const override;
    u32 getNumBone() const override;
    const char* getBoneName(s32 bone_idx) const override;
    u32 getNumAction(s32 action_slot_idx) const override;
    char* getActionName(s32 action_slot_idx, s32 action_idx) const override;
    void captureScreen(const char* name) override;
    f32 getSortKey(const sead::Vector3f& pos) const override;
    sead::Matrix34f* getAutoInputMtxSource() const override;
};
}  // namespace ksys::xlink
