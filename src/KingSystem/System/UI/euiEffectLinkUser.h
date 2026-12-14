#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>
#include <xlink2/xlink2IUser.h>

#include "KingSystem/System/UI/euiEffectUser.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace nn::ui2d {
class Pane;
}

namespace xlink2 {
class ToolConnectionContext;
}

namespace eui {

/// An XLink ELink user whose bones and actions are backed by UI panes and animators.
///
/// The bones are the panes that carry the "EffectLinkOn" user data and the actions are the
/// animators bound to those panes, so that ELink effects follow the UI layout.
class EffectLinkUser : public xlink2::IUser, public EffectUser {
public:
    /// Collects the panes and the names of their parent panes while walking a layout.
    struct BoneCollector {
        LayoutEx* mLayout;      // 0x00
        LayoutEx* mLayouts[5];  // 0x08
        s32 mIndex;             // 0x30
        sead::Heap* mHeap;      // 0x38
        BoneList* mBones;       // 0x40
    };

    void initialize(sead::Heap* heap, s32 count, LayoutEx* layout, const char* name);

    sead::Matrix34f* getBoneWorldMtxPtr(const char* bone_name) const override;
    const char* getActionSlotName(s32 action_slot_idx) const override;
    void getReservedAssetName(xlink2::ToolConnectionContext* ctx) const override;
    u32 getNumBone() const override;
    const char* getBoneName(s32 bone_idx) const override;
    u32 getNumAction(s32 action_slot_idx) const override;
    char* getActionName(s32 action_slot_idx, s32 action_idx) const override;
    void captureScreen(const char* name) override;
    f32 getSortKey(const sead::Vector3f& pos) const override;

    void updateActionsFromAnimators() override;

    virtual void destroy();
    virtual void calc();
    virtual void activate();
    virtual void setIsActive(bool is_active);

private:
    static void initializeBoneCollector(BoneCollector* collector, LayoutEx* layout,
                                        sead::Heap* heap, BoneList* bones);
    static s32 collectBones(nn::ui2d::Pane* pane, s32 index, BoneCollector* collector);
    static u16 buildActionSlots(ActionSlotList* slots, BoneList* bones, sead::Heap* heap);
    static s32 getEffectLinkType(LayoutEx* layout);
};

KSYS_CHECK_SIZE_NX150(EffectLinkUser, 0x40);

}  // namespace eui
