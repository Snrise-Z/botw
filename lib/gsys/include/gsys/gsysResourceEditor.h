#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class FrameBuffer;
class Viewport;
}  // namespace sead

namespace agl {
class DrawContext;
}  // namespace agl

namespace gsys {

class IResourceEditorCallback;
class Model;
class ModelResource;
class ModelScene;

/// Debug tool that allows editing the resources of the currently selected model.
class ResourceEditor : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(ResourceEditor)
public:
    /// Arguments used to create the editor's model.
    struct CreateArg {
        CreateArg();

        ModelScene* mScene = nullptr;             // 0x00
        ModelResource* mModelResource = nullptr;  // 0x08
        const char** mModelNames = nullptr;       // 0x10
        void* mUserData = nullptr;                // 0x18
        sead::SafeString mNumSkinningVtxDefine;   // 0x20
        sead::SafeString mRelationsFilePath;      // 0x30
    };
    static_assert(sizeof(CreateArg) == 0x40, "CreateArg size mismatch");

    ResourceEditor();
    virtual ~ResourceEditor();

    void cleanup();
    void setCurrentModelScene(ModelScene* scene, bool flag);
    void createEditor(const CreateArg& arg);
    void calc(bool flag);
    void draw(agl::DrawContext* context, const sead::FrameBuffer& frame_buffer,
              const sead::Viewport& viewport, bool flag1, bool flag2);
    void destroyEditor();
    void setCallback(IResourceEditorCallback* callback);

private:
    ModelScene* mCurrentModelScene = nullptr;      // 0x28
    u8 _30[0x20];                                  // 0x30
    sead::FixedSafeString<1024> mModelName;        // 0x50
    bool mModelNameValid = false;                  // 0x468
    u8 _469[0x1c58 - 0x469];                       // 0x469
    const char* mOffText;                          // 0x1c58
    const char* mOnText;                           // 0x1c60
    u8 _1c68[0x2450 - 0x1c68];                     // 0x1c68
    s32 mModelIndex = 0;                           // 0x2450
    IResourceEditorCallback* mCallback = nullptr;  // 0x2458
    void* mModelIter = nullptr;                    // 0x2460
    sead::CriticalSection mCS;                     // 0x2468
    ModelResource* mModelResource = nullptr;       // 0x24a8
    Model* mModel = nullptr;                       // 0x24b0
};
KSYS_CHECK_SIZE_NX150(ResourceEditor, 0x24b8);

}  // namespace gsys
