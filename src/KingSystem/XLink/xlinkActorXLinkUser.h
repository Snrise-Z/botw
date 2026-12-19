#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include <xlink2/xlink2IUser.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::xlink {
class ActorEffects;

class ActorXLinkUser : public xlink2::IUser {
public:
    explicit ActorXLinkUser(ActorEffects* effects);

    virtual ~ActorXLinkUser();

    /// Sets the reserved asset name table (and its entry count) reported to the XLink tool.
    void setReservedAssetNames(const char** names, s32 num);

    sead::Matrix34f* getBoneWorldMtxPtr(const char* bone_name) const override;
    char* getDebugUserName() const override;
    const char* getUserInformation() const override;
    void getReservedAssetName(xlink2::ToolConnectionContext* ctx) const override;
    u32 getNumBone() const override;
    const char* getBoneName(s32 bone_idx) const override;
    u32 getNumAction(s32 action_slot_idx) const override;
    char* getActionName(s32 action_slot_idx, s32 action_idx) const override;
    void captureScreen(const char* name) override;
    f32 getSortKey(const sead::Vector3f& pos) const override;
    sead::Matrix34f getAutoInputMtxSource() const override;

private:
    friend class ActorEffects;

    /* 0x08 */ ActorEffects* mEffects;
    /// Reserved asset names reported to the XLink tool through getReservedAssetName().
    /* 0x10 */ const char** mReservedAssetNames;
    /* 0x18 */ s32 mNumReservedAssetNames;
};

KSYS_CHECK_SIZE_NX150(ActorXLinkUser, 0x20);
}  // namespace ksys::xlink
