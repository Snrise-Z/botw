#pragma once

#include <math/seadBoundBox.h>
#include <nn/ui2d/ui2d_Layout.h>
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiBoxCursorNode.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/ui2dTexMap.h"
#include "KingSystem/System/UI/ui2dTextureInfo.h"

namespace nn::ui2d {
class BuildResultInformation;
class Group;
class Pane;
class ResExtUserData;
struct ResExtUserDataList;
class ResTextBox;
struct BuildArgSet;
}  // namespace nn::ui2d

namespace sead {
class Heap;
}

namespace agl::utl {
class MultiFilter;
}

namespace eui {

class AnimatorSet;
class Screen;

/// Extended layout, with animation and message helpers.
class LayoutEx : public nn::ui2d::Layout {
public:
    NN_RUNTIME_TYPEINFO(nn::ui2d::Layout)

    enum class OpenAnim : s32;

    LayoutEx(Screen* screen);
    /// Clones @a other into a parts layout with the given @a name; the clone is registered with
    /// @a parent_layout when it is not null.
    LayoutEx(const LayoutEx& other, const char* name, LayoutEx* parent_layout);

    virtual ~LayoutEx();

    // Pane and parts building overrides.
    bool BuildImpl(nn::ui2d::BuildResultInformation* info, nn::gfx::Device* device, const void* res,
                   nn::ui2d::ResourceAccessor* accessor, const nn::ui2d::BuildArgSet& args,
                   const nn::ui2d::Layout::PartsBuildDataSet* data_set) override;
    nn::ui2d::Pane* BuildPaneObj(nn::ui2d::BuildResultInformation* info, nn::gfx::Device* device,
                                 u32 type, const void* res, const void* res2,
                                 const nn::ui2d::BuildArgSet& args) override;
    LayoutEx* BuildPartsLayout(nn::ui2d::BuildResultInformation* info, nn::gfx::Device* device,
                               const char* name,
                               const nn::ui2d::Layout::PartsBuildDataSet& data_set,
                               const nn::ui2d::BuildArgSet& args) override;
    void CalculateImpl(nn::ui2d::DrawInfo& draw_info, bool arg) override;

    Animator* createAnimatorAuto(const char* name, bool make_active);
    Animator* tryCreateAnimatorAuto(const char* name, bool make_active);
    Animator* tryCreateAnimatorAutoWithWarning(const char* name, bool make_active);
    Animator* createUnbindedAnimator(const char* name, bool make_active);
    Animator* createUnbindedAnimatorWithAnimNumMultiple(const char* name, s32 anim_num,
                                                        bool make_active);
    AnimatorSet* createAnimatorSet(const char* const* names, u32 count, bool make_active);
    nn::ui2d::AnimResource* GetAnimResourceData(const char* name);
    LayoutEx* findPartsLayout(const char* name);
    void startAnimOpenImpl_(bool child_also, OpenAnim anim, bool force);
    void startAnimCloseImpl_(bool child_also, bool force);
    bool isAnimOpenEnd(bool child_also) const;
    bool isAnimCloseEnd(bool child_also) const;
    void setDrawTargetAnim(DrawTarget draw_target);
    bool setMessageStringForEachId(const char* id, const MessageString& message, bool recurse,
                                   void* ctx);

    /// Flags stored in mFlags.
    enum Flag {
        Flag_PaneSizeAdjusted = 1 << 0,
        Flag_LoopRandom = 1 << 1,
    };

    /// The library model of nn::ui2d::Layout stops at 0x58, but the original layout has one more
    /// unmodelled word there. Declaring it here keeps the derived members at their real offsets.
    u64 _58;                   // 0x58
    Animator* mAnimatorIn;     // 0x60
    Animator* mAnimatorOut;    // 0x68
    Animator* mAnimatorLoop;   // 0x70
    Animator* mAnimatorTvDrc;  // 0x78
    Screen* mScreen;           // 0x80
    /// Layout that contains this one as a parts layout, if any.
    LayoutEx* mParentLayout;  // 0x88
    u8 mFlags;                // 0x90
    s8 mAnimState;            // 0x91

    virtual void animatorDisableCallback(Animator* animator);  // 0x14

protected:
    virtual LayoutEx* doCreatePartsLayout_(const char* name,
                                           const nn::ui2d::Layout::PartsBuildDataSet& data_set,
                                           const nn::ui2d::BuildArgSet& args);       // 0x15
    virtual bool attachPartsLayoutArchive_(const sead::SafeStringBase<char>& name);  // 0x16
    virtual void doInitializeDefalutAnimator_();                                     // 0x17
    /// Builds the pane for a text box resource, choosing the scalable font text box when the
    /// resource's font can be rasterised at runtime.
    bool isScalableFontTextBox_(const nn::ui2d::ResTextBox* res, const nn::ui2d::ResTextBox* res2,
                                const nn::ui2d::BuildArgSet& args);
    virtual nn::ui2d::Pane* buildPaneObjImpl_(nn::ui2d::BuildResultInformation* info, u32 type,
                                              const void* res, const void* res2,
                                              const nn::ui2d::BuildArgSet& args);  // 0x18
    virtual void afterBuildPane_(nn::ui2d::Pane* pane, const nn::ui2d::BuildArgSet& args) {
    }  // 0x19
};
KSYS_CHECK_SIZE_NX150(LayoutEx, 0x98);

/// Layout of the sead::FrameHeap members the layout code reads when it releases the allocation of
/// a replaced pane. sead keeps the heap's direction and allocation state protected, so they are
/// described here.
class FrameHeapMembers {
public:
    u8 _0[0x90];     // 0x00
    s32 mDirection;  // 0x90
    u8 _94[0x4c];    // 0x94
    void* mHeadPtr;  // 0xe0
    void* mTailPtr;  // 0xe8
};
KSYS_CHECK_SIZE_NX150(FrameHeapMembers, 0xf0);

/// Sets the texture of the given texture info from a material's texture map.
void SetTextureInfoFromTexMap(nn::ui2d::TextureInfo* info, const nn::ui2d::TexMap& tex_map);

/// Creates the multi filter that the given pane's "FrameBufferUse" data describes.
agl::utl::MultiFilter* InitializeMultiFilter(sead::Heap* heap, const nn::ui2d::Pane& pane,
                                             LayoutEx* layout);

/// Finds the extra user data with the given name in a layout resource's list.
const nn::ui2d::ResExtUserData* FindExtUserDataFromList(const nn::ui2d::ResExtUserDataList* list,
                                                        const char* name);

/// Computes the axis-aligned bounding box of the pane in layout coordinates.
void CalcPaneBoundBox(sead::BoundBox2<f32>* box, const nn::ui2d::Pane& pane);

/// Resizes the pane around its "AdjustToText" text box.
void AdjustPaneSizeToTextSize(nn::ui2d::Pane* pane, LayoutEx* layout);

/// Centers the two text boxes a pane's "CenteringPair" data names.
void CenteringPanePair(nn::ui2d::Pane* pane);

/// Applies the "CaptureUse" user data of a capture pane to the target pane's material.
void ApplyCaptureUse(nn::ui2d::Pane* pane, LayoutEx* layout);

/// Resolves a "/"-separated pane path, looking through parts layouts as it goes.
nn::ui2d::Pane* FindPaneByPath(const char* path, LayoutEx* layout, LayoutEx** out_layout);

/// Applies the "DynamicCaptureUse" user data of a capture pane to the target pane.
void ApplyDynamicCaptureUse(nn::ui2d::Pane* pane, LayoutEx* layout);

/// Marks every capture pane below the given pane as requesting a capture.
void IteratePaneForRequestCapture(nn::ui2d::Pane* pane);

/// Frees the texture data of every capture pane below the given pane.
void IteratePaneForFreeCaptureTextureData(nn::ui2d::Pane* pane, LayoutEx* layout);

/// Runs the post-build capture setup on every pane below the given one.
void SetupCapturePaneAfterBuild(nn::ui2d::Pane* pane, LayoutEx* layout);

/// Runs the post-build setup on the given pane and all of its children.
void IteratePaneForSetupPaneAfterBuild(nn::ui2d::Pane* pane, LayoutEx* layout);

/// Runs the post-build setup on the given pane.
void SetupPaneAfterBuild(nn::ui2d::Pane* pane, LayoutEx* layout);

/// Clones the given pane tree, building each pane as its eui type and copying the layout with its
/// groups when it is a parts pane.
nn::ui2d::Pane* ClonePaneTree(const nn::ui2d::Pane* pane, LayoutEx* layout, bool arg);

/// Clones a layout group, resolving the cloned panes by name below @a pane.
nn::ui2d::Group* CloneGroup(const nn::ui2d::Group& group, nn::ui2d::Pane* pane);

}  // namespace eui
