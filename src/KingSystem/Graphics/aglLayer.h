#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <gfx/seadCamera.h>
#include <gfx/seadColor.h>
#include <gfx/seadFrameBuffer.h>
#include <gfx/seadProjection.h>
#include <gfx/seadViewport.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <math/seadBoundBox.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Controller;
class Heap;
}  // namespace sead

namespace agl::lyr {

class DrawMethod;
class LayerJob;
class RenderInfo;
class RenderStep;
class Renderer;

/// A rendering layer.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the interface and layout the decompiled callers need.
class Layer : public sead::IDisposer, public sead::hostio::Node {
public:
    /// Flags of mFlags.
    enum Flag : u16 {
        /// The layer is visible; see setVisible().
        Flag_Visible = 1 << 0,
        /// The layer is enabled; see setEnable(). Disabled layers are not calculated.
        Flag_Enabled = 1 << 1,
        /// The debug information of the layer is refreshed during the next calc.
        Flag_UpdateDebugInfo = 1 << 3,
        /// The layer is skipped by isRenderingEnabled() while this flag is set.
        Flag_DisableRender = 1 << 4,
        /// The display that the layer belongs to has to be determined again.
        Flag_UpdateDisplay = 1 << 5,
        /// The meta string of the layer's hostio node has to be updated.
        Flag_UpdateNodeMeta = 1 << 6,
    };

    /// Flags of mFlags2.
    enum Flag2 : u16 {
        /// The debug camera of the renderer is active, so the layer's debug camera follows it.
        Flag2_DebugCameraActive = 1 << 0,
        /// The layer supports the debug camera.
        Flag2_HasDebugCamera = 1 << 1,
        /// The debug information of the layer describes the debug camera instead of the render
        /// camera.
        Flag2_DebugCameraInfo = 1 << 3,
        /// The debug camera is moved by DebugInfo::mCameraOffset and mRotate.
        Flag2_DebugCameraOffset = 1 << 4,
        /// The debug camera is placed at the render camera of the layer.
        Flag2_FollowRenderCamera = 1 << 5,
    };

    /// Flags of mFlags3.
    enum Flag3 : u16 {
        /// The description of the projection is refreshed periodically.
        Flag3_UpdateProjectionInfo = 1 << 0,
        /// The layer renders with DebugInfo::mProjection instead of mRenderProjection.
        Flag3_DebugProjection = 1 << 1,
        /// The parameters of the debug projection are copied to mRenderProjection.
        Flag3_OverrideRenderProjection = 1 << 2,
    };

    Layer();
    virtual ~Layer();

    SEAD_RTTI_BASE(Layer)

    virtual s32 getRenderStepNum() const = 0;
    virtual sead::SafeString getRenderStepName(s32 index) const = 0;

    virtual void initializeImpl(sead::Heap* heap) {}
    virtual void calcImpl() {}
    virtual void postCalcCommandImpl() {}
    virtual void preDrawImpl(const RenderInfo& info) const {}
    virtual void preDrawRenderStepImpl(const RenderInfo& info) const {}
    virtual void preDrawRenderStepMethodImpl(const RenderInfo& info,
                                             const DrawMethod& method) const {}
    virtual void postDrawRenderStepMethodImpl(const RenderInfo& info,
                                              const DrawMethod& method) const {}
    virtual void postDrawRenderStepImpl(const RenderInfo& info) const {}
    virtual void postDrawImpl(const RenderInfo& info) const {}
    virtual bool isRenderStepGPUCalc(s32 index) const { return false; }
    virtual bool isRenderStepNoDependency(s32 index) const { return false; }
    virtual bool isForceInvisible() const { return false; }
    virtual bool isForceDisableClear() const { return false; }
    virtual void calcJobWeight() {}

    DrawMethod* pushBackDrawMethod(u32 render_step, DrawMethod* method);
    DrawMethod* pushBackDrawMethod(DrawMethod* method);
    /// Removes every draw method that belongs to \a object and returns how many were removed.
    s32 removeDrawMethodByObject(const void* object);

    /// Enables or disables the calculation of the layer.
    void setEnable(bool enable);
    /// Shows or hides the layer.
    void setVisible(bool visible);

    /// Sets the position that the debug camera bound to this layer is placed at.
    void setBoundDebugCameraAt(const sead::Vector3f& pos);
    /// Sets the rotation of the debug camera around its bound position.
    void setDebugCameraTwist(f32 twist);

    /// Whether the layer is visible; see setVisible().
    bool isVisible() const { return (mFlags & Flag_Visible) != 0; }
    /// Whether the layer is enabled; see setEnable().
    bool isEnabled() const { return (mFlags & Flag_Enabled) != 0; }

    void calc_(const sead::Controller* controller, s32 debugCameraTimer, bool flag);
    void postCalcCommand_();
    bool isRenderingEnabled() const;

    /// Clears the frame buffer that this layer renders into, if it has one of its own.
    void clearColor_(const RenderInfo& info) const;
    /// Draws the render step that \a info describes.
    void drawRenderStep_(const RenderInfo& info) const;
    /// Draws the debug information that \a info describes.
    void drawDebugInfo_(const RenderInfo& info) const;
    /// Records the size of a display list of this layer; the largest size is kept.
    void setLastDisplayListSize(u64 size) const;

    void setDisplayType(s32 displayType);
    void initialize_(sead::Heap* heap);

    /// Refreshes the debug texts of the layer; \a flags selects what is updated.
    void updateDebugInfo_(u32 flags);
    void copyCurrentCameraToDebugCamera_();
    void copyCurrentProjectionToDebugProjection_();

    sead::Camera* getRenderCamera() const;
    sead::Projection* getRenderProjection() const;

    /// The camera substituted when a layer does not have a render camera of its own.
    static sead::LookAtCamera sDefaultCamera;
    /// The projection substituted when a layer does not have a render projection of its own.
    static sead::PerspectiveProjection sDefaultProjection;

    /// A debug camera and the parameters that it can be adjusted with.
    class DebugInfo {
        friend class Layer;

    public:
        DebugInfo();

    private:
        s32 mTimer;                        // 0x000
        sead::LookAtCamera mCamera;        // 0x008
        sead::LookAtCamera mCameraBackup;  // 0x068
        f32 mAtDistance;                   // 0x0c8
        f32 mRotate;                       // 0x0cc
        /// The offset that the debug camera position and target are moved by.
        sead::Vector3f mCameraOffset;  // 0x0d0
        u64 mField0e0;                 // 0x0e0 (left uninitialized)
        f32 mNear;                     // 0x0e8
        f32 mFar;                      // 0x0ec
        /// The vertical field of view of the debug projection, in degrees.
        f32 mFovy;                                 // 0x0f0
        sead::Vector2f mOffset;                    // 0x0f4
        f32 mAspect;                               // 0x0fc
        sead::Projection* mProjection;             // 0x100
        sead::PerspectiveProjection mPerspective;  // 0x108
        sead::DirectProjection mDirect;            // 0x1c8
        sead::OrthoProjection mOrtho;              // 0x2c0
        u64 mField370;                             // 0x370
        f32 mField378;                             // 0x378
        f32 mField37c;                             // 0x37c
        f32 mScale0380;                            // 0x380
        f32 mScale0384;                            // 0x384
        u32 mField388;                             // 0x388
        f32 mField38c[2];                          // 0x38c
        f32 mScale0394;                            // 0x394
        u64 mField398;                             // 0x398
        /// The debug texts of the camera and of the projection.
        sead::Buffer<sead::FixedSafeString<512>> mTexts;  // 0x3a0
        u32 mField3b0;                                    // 0x3b0
        f32 mField3b4[2];                                 // 0x3b4
        u32 mField3bc;                                    // 0x3bc
        f32 mScale03c0;                                   // 0x3c0
        u32 mField3c4;                                    // 0x3c4
        sead::FixedSafeString<256> mText;                 // 0x3c8
    };
    KSYS_CHECK_SIZE_NX150(DebugInfo, 0x4e0);

    /// The renderer that owns this layer.
    Renderer* mRenderer;  // 0x28

    /// The viewport that this layer is rendered into.
    sead::Viewport mViewport;  // 0x30

    /// The viewport that this layer's render steps are drawn into.
    sead::Viewport mRenderViewport;  // 0x58

    sead::Camera* mRenderCamera;          // 0x80
    sead::Projection* mRenderProjection;  // 0x88

    u16 mFlags;       // 0x90: see Flag
    u16 mFlags2;      // 0x92: see Flag2
    u16 mFlags3;      // 0x94: see Flag3
    u8 mField096;     // 0x96
    u8 mField097;     // 0x97
    u8 mDisplayType;  // 0x98
    /// Overrides the display type that this layer is assigned to; 0xff means unset.
    u8 mForcedDisplayType;  // 0x99
    /// The displays that this layer was pushed to during the last calc.
    u8 mDisplayMask;  // 0x9a

    /// Set to 3 for layers that show debug information.
    u8 mRenderStep = 0;  // 0x9b

    /// The display order of this layer.
    s32 mOrder;  // 0x9c

    /// The weight of this layer's rendering job.
    s32 mJobWeight;  // 0xa0

    /// The colour the render buffer of the layer is cleared with.
    sead::Color4f mClearColor;  // 0xa4
    /// The depth the render buffer of the layer is cleared with.
    f32 mClearDepth;  // 0xb4

    /// The render steps of the layer.
    sead::Buffer<RenderStep> mRenderSteps;  // 0xb8

    /// The largest display list size that was observed for this layer.
    mutable u32 mLastDisplayListSize;  // 0xc8
    u8 _cc[0xd0 - 0xcc];               // 0xcc

    /// The job that builds this layer's display list.
    LayerJob* mDrawJob;  // 0xd0
    /// The job that builds this layer's sub-display list.
    LayerJob* mSubDrawJob;  // 0xd8
    /// The job that calculates this layer's GPU work.
    LayerJob* mGpuCalcJob;  // 0xe0

    /// The name of this layer.
    sead::FixedSafeString<256> mName;  // 0xe8

    DebugInfo* mDebugInfo;  // 0x200
};
KSYS_CHECK_SIZE_NX150(Layer, 0x208);

}  // namespace agl::lyr
