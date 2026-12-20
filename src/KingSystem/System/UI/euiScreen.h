#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>
#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <math/seadBoundBox.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiBoxCursorNode.h"
#include "KingSystem/System/UI/euiButtonBase.h"
#include "KingSystem/System/UI/euiControlBase.h"
#include "KingSystem/System/UI/euiDrawInfoEx.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
template <typename T>
class SafeStringBase;
}  // namespace sead

namespace agl::utl {
class MultiFilter;
}  // namespace agl::utl

namespace nn::ui2d {
class DrawInfo;
class Layout;
class Pane;
class ResourceAccessor;
struct BuildArgSet;
}  // namespace nn::ui2d

namespace xlink2 {
class UserInstanceSLink;
}  // namespace xlink2

namespace eui {

class Animator;
class AnimButton;
class BoxCursorNode;
class ButtonGroup;
class ConstantBuffer;
class EffectUser;
class ElinkSystem;
class FontMgr;
class LayoutEx;
class MessageMgr;
class MultiArcResourceAccessor;
class PartsEx;
class ScreenMgr;
class SoundUser;
class TagProcessor;
class UIController;

/// A multi filter that a screen created for one of its panes. Panes that name the same filter
/// file share the entry so that the filter and its parameters are built only once.
struct ScreenMultiFilterEntry {
    sead::ListNode mListNode;             // 0x00
    agl::utl::MultiFilter* mMultiFilter;  // 0x10
    sead::SafeStringBase<char> mName;     // 0x18
};

/// Base class of every UI screen.
class Screen : public sead::IDisposer, public sead::hostio::Node {
public:
    using ControlList = nn::util::IntrusiveList<
        ControlBase,
        nn::util::IntrusiveListMemberNodeTraits<ControlBase, &ControlBase::m_Link, ControlBase>>;
    using AnimatorList = nn::util::IntrusiveList<
        Animator,
        nn::util::IntrusiveListMemberNodeTraits<Animator, &Animator::mActiveListNode, Animator>>;

    enum class OpenOption : s32;
    enum class CloseOption : s32;

    /// What the screen does once its close animation has finished.
    enum class CloseResult : u8 {
        /// Return to the closed state.
        Closed = 0,
        /// Hide the screen instead of returning to the closed state.
        Hide = 1,
        /// The screen is hidden; it is no longer drawn.
        Hidden = 2,
    };

    /// Per-screen flags. Bit 0 is the only one whose exact meaning is known; bit 2 makes
    /// ScreenMgr::updateScreenAll postpone the screen's update until the other screens are done.
    enum Flags : u8 {
        Flag_OwnInitializeHeap = 1 << 0,
        Flag_DeferredUpdate = 1 << 2,
        /// Set when the screen's layout contains a capture pane.
        Flag_CaptureEnabled = 1 << 4,
    };

    Screen();
    virtual ~Screen();

    SEAD_RTTI_BASE(Screen)

    virtual bool isEnableControl() const;
    virtual void open(OpenOption option);
    virtual void close(CloseOption option);
    virtual void adjstBoxCursor(sead::BoundBox2f* box, const BoxCursorNode* node) const;
    virtual BoxCursorNode* createBoxCursorNode(sead::Heap* heap);
    virtual void initialize(ScreenMgr* mgr, sead::Heap* heap, const char* name, s32 screen_id,
                            s8 render_type, bool button_update_enabled);
    virtual void update();
    virtual void draw(const DrawInfoEx::RenderBufferInfo* info);
    virtual const char* replacePartsLayoutName(const char* name, PartsEx* parts, LayoutEx* layout);
    /// Hook invoked after a pane has been built; empty in the base class and not overridden by
    /// any other class in the original binary.
    virtual void onPaneBuilt_(nn::ui2d::Pane* pane, LayoutEx* layout,
                              const nn::ui2d::BuildArgSet& args);
    /// Rescales the font size of a eui::ScalableFontTextBoxEx pane to match the pane's size;
    /// overridden by ksys::ui::ScreenBase.
    virtual void adjustScalableFontTextBoxSize_(nn::ui2d::Pane* pane, LayoutEx* layout,
                                                const nn::ui2d::BuildArgSet& args);
    virtual const char* getLayoutName_() const;
    virtual const char* getMessageName_() const;
    virtual const char* getArchiveName_() const;
    virtual bool isPlayPartsInOut_() const;
    virtual bool isDisallowHitLowerScreenOnButtonHit_() const;
    virtual LayoutEx* doCreateLayout_(sead::Heap* heap);
    virtual DrawInfoEx* doCreateDrawInfoEx_(sead::Heap* heap);
    virtual ButtonGroup* doCreateButtonGroup_(sead::Heap* heap);
    virtual void doAfterBuildLayout_(sead::Heap* heap);
    virtual void doSetupDrawInfo_();
    virtual UIController* doCreateUIController_(sead::Heap* heap);
    virtual MultiArcResourceAccessor* doCreateResourceAccessor_(sead::Heap* heap);
    virtual TagProcessor* doCreateTagProcessor_(sead::Heap* heap);
    /// Builds the screen's layout from the resource of @a name. The implementations of this hook
    /// finish with a constructor-generated destructor call, so they do not return a value.
    virtual void doBuildLayout_(const sead::SafeStringBase<char>& name,
                                nn::ui2d::ResourceAccessor* accessor);
    virtual void doLoadResource_(sead::Heap* heap);
    virtual void doInitialize_(sead::Heap* heap);
    virtual void doUpdate_();
    virtual f32 getAnimationStep_() const;
    virtual void doDraw_(const DrawInfoEx::RenderBufferInfo* info);
    virtual void doOpenStart_();
    virtual void doOpenEnd_();
    virtual void doCloseStart_();
    virtual void doCloseEnd_();
    virtual void doButtonOnStart_(AnimButton* button);
    virtual void doButtonOnEnd_(AnimButton* button);
    virtual void doButtonOffStart_(AnimButton* button);
    virtual void doButtonOffEnd_(AnimButton* button);
    virtual void doButtonDownStart_(AnimButton* button);
    virtual void doButtonDownEnd_(AnimButton* button);
    virtual void doButtonCancelStart_(AnimButton* button);
    virtual void doButtonCancelEnd_(AnimButton* button);
    virtual ElinkSystem* getElinkSystem_() const;
    virtual const sead::PtrArray<xlink2::UserInstanceSLink>*
    getSlink2ResourceList_(xlink2::UserInstanceSLink* instance) const;
    virtual s32 getSlink2LocalPropertyNum_() const;
    virtual void setSlink2PropertyDefinition_(xlink2::UserInstanceSLink* instance);
    virtual void updateButton_();
    virtual void updateControl_();
    virtual void openStart_(OpenOption option);
    virtual bool isOpenEnd_();
    virtual void openEnd_();
    virtual void closeStart_(CloseOption option);
    virtual bool isCloseEnd_();
    virtual void closeEnd_();
    virtual bool isForceGlbMtxDirty_() const;
    virtual void updateAnimator_();
    virtual void registerController_();
    virtual void unregisterController_();
    virtual void setupPaneAfterBuild_(nn::ui2d::Pane* pane, LayoutEx* layout,
                                      u32* num_effect_link_panes);
    /// Frees the capture texture of every capture pane below @a pane.
    void iteratePaneForAdjustPaneSizeToTextSize_(nn::ui2d::Pane* pane, LayoutEx* layout);
    virtual void countEffectLinkPane_(nn::ui2d::Pane* pane, u32* num_effect_link_panes);
    virtual void createEffectLinkUser_(sead::Heap* heap, u32 num_effect_link_panes);
    virtual void createSoundLink2User_(sead::Heap* heap);
    virtual void invokeSoundLink2Event_(const char* name);
    virtual void invokeSoundLink2ButtonEvent_(AnimButton* button, const char* name);
    virtual void invokeSoundLink2AnimPlayEvent_(Animator* animator, const char* name);

public:
    bool isOpened() const;
    bool isClosed() const;
    bool isOpening() const;
    bool isClosing() const;
    bool isAllowedHit_() const;

    /// Which viewer the screen's layout is built for. 0 is the default one.
    s32 getViewerType() const;

    /// Whether the screen's buttons should process touches.
    bool isButtonUpdateEnabled() const { return mIsButtonUpdateEnabled != 0; }

    ScreenMgr* getScreenMgr() const { return mScreenMgr; }

    ButtonGroup* getButtonGroup() const { return mButtonGroup; }

    /// Adds a control to the list of controls that this screen updates.
    void addControl(ControlBase* control) { mControlList.push_back(*control); }

    /// The render target that the screen currently draws to.
    DrawTarget getDrawTarget() const;

    /// Adds the animator to the list of animators that the screen updates.
    void setAnimatorActive(Animator* animator);
    /// Removes the animator from the list of animators that the screen updates.
    void eraseAnimatorFromActiveList(Animator* animator);

    /// Marks the screen's panes for capture by the album.
    void requestCapture_();

    /// Looks up a pane by name in this screen's layout.
    nn::ui2d::Pane* findPane_(const char* name);
    /// Looks up a parts layout by name in this screen's layout.
    LayoutEx* findPartsLayout_(const char* name);
    /// Looks up a control by name whose parent parts layout has the given pane name.
    ControlBase* findControlWithParentParts_(const char* name, const char* parent_parts_name);
    /// Looks up a control by name whose parent layout is the given one.
    ControlBase* findControlWithParentLayout_(const char* name, const LayoutEx* layout);
    /// Makes the box cursor node with the given button tag the primary one.
    /// The body (0x7100beb520) has not been decompiled yet; only its signature is known.
    void setPrimaryBoxCursorNodeByTag_(s32 tag);
    /// @return the box cursor node that belongs to the button with the given tag, if any.
    /// The body (0x7100beb570) has not been decompiled yet; only its signature is known.
    BoxCursorNode* findBoxCursorNodeByTag_(s32 tag);
    /// Sets the box cursor node that another screen reserved for the next move.
    /// The body (0x7100beb518) has not been decompiled yet; only its signature is known.
    void setPrimaryBoxCursorNode_(BoxCursorNode* node);
    /// Handles a button of this screen changing its state.
    void buttonStateChangeCallback(AnimButton* button, ButtonBase::State state,
                                   ButtonBase::State next_state);
    /// Sets the render type (and with it the draw target) the screen is drawn with.
    void setDrawUnitId_(s8 render_type);
    /// Callback that xlink2 invokes to let the screen provide the SLink property definitions.
    static void setPropertyDefinitionCallbackStatic_(void* ctx,
                                                     xlink2::UserInstanceSLink* instance);

    /// Deactivates the button that the box cursor currently sits on, if the screen uses one.
    /// The body (0x71010aa894) has not been decompiled yet; only its signature is known.
    void inactivateBoxCursor_();
    /// @return the box cursor node that is currently active, if any.
    BoxCursorNode* getBoxCursorNode_() const;

    /// Removes the given node from every route node of this screen.
    void eraseBoxCursorNodeFromRouteNodes(const BoxCursorNode* node);
    /// Records whether this screen must destroy its own initialization heap when unloaded.
    void setOwnInitializeHeap(bool own);

    /// Moves the box cursor to the node that belongs to the given button.
    void moveBoxCursorByButton_(const AnimButton* button);

    friend class ScreenMgr;
    friend class CapturePane;
    friend class BoxCursorControl;
    friend class BoxCursorMgr;

public:
    ScreenMgr* mScreenMgr;         // 0x28
    LayoutEx* mLayout;             // 0x30
    ButtonGroup* mButtonGroup;     // 0x38
    ControlList mControlList;      // 0x40
    ControlList mAnimControlList;  // 0x50
    UIController* mUIController;   // 0x60
    DrawInfoEx* mDrawInfo;         // 0x68
    TagProcessor* mTagProcessor;   // 0x70
    /// The animators that this screen updates.
    AnimatorList mActiveAnimators;  // 0x78
    /// The box cursor nodes that belong to this screen.
    sead::OffsetList<BoxCursorNode> mBoxCursorNodes;  // 0x88
    /// The multi filters created for this screen's panes.
    sead::OffsetList<ScreenMultiFilterEntry> mMultiFilterList;  // 0xa0
    sead::Heap* mInitializeHeap;                                // 0xb8
    s32 mScreenId;                                              // 0xc0
    u8 _c4[0xd8 - 0xc4];                                        // 0xc4
    /// The box cursor node reserved by another screen, to be activated on a move.
    BoxCursorNode* mReservedBoxCursorNode;  // 0xd8
    /// The box cursor node that is currently active on this screen, if any.
    BoxCursorNode* mBoxCursorNode;  // 0xe0
    /// The screen's XLink ELink wrapper user, if any.
    EffectUser* mEffectLinkUser = nullptr;  // 0xe8
    /// The screen's SLink wrapper user, if any.
    SoundUser* mSoundLink2User = nullptr;  // 0xf0
    /// Maximum angle (in radians) a node may deviate from the requested direction.
    f32 mBoxCursorAngleThreshold;  // 0xf8
    s8 mRenderType;                // 0xfc
    /// The open/close option requested by open()/close(); the target of the transition.
    s8 mOpenOption;  // 0xfd
    /// The state of the open/close transition (0 = closed, 1 = opening, 2 = opened,
    /// 3 = closing).
    u8 mOpenState;  // 0xfe
    /// The result of the close transition that is in progress, if any.
    CloseResult mCloseResult;  // 0xff
    /// Set once the screen has been initialised.
    u8 mIsInitialized;  // 0x100
    u8 _101;            // 0x101
    /// Set while the screen must not be drawn.
    u8 mIsDrawDisabled;         // 0x102
    u8 _103;                    // 0x103
    u8 mIsButtonUpdateEnabled;  // 0x104
    /// Set when something asked for the screen's panes to be captured.
    u8 mIsCaptureRequested;  // 0x105
    /// Set when a button of this screen changed its state.
    u8 mButtonStateChanged;  // 0x106
    u8 mFlags;               // 0x107

public:
    void setButtonStateChanged() { mButtonStateChanged = 1; }
};

KSYS_CHECK_SIZE_NX150(Screen, 0x108);

}  // namespace eui
