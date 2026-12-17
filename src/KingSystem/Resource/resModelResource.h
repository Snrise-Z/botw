#pragma once

#include <container/seadListImpl.h>
#include <container/seadOffsetList.h>
#include <container/seadPtrArray.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Resource/resResource.h"
#include "KingSystem/Resource/resTextureHandleListener.h"
#include "gsys/gsysIModelShaderCallback.h"

namespace gsys {
class ModelResource;
}  // namespace gsys

namespace ksys::res {

class TextureHandleListEntry;

/// Copies the source model texture name to dst, dropping a trailing "-NN" level suffix if there is
/// one.
void copyModelTexName(sead::BufferedSafeString& dst, const sead::SafeString& src);

/// Selects between the two texture archive layouts. Clearing the caches is required because the
/// archives have already been loaded.
void setUseTex2(bool use);

/// A resource that holds a model (.bfres) and its texture bindings.
class ModelResource : public Resource, public gsys::IModelShaderCallback {
    SEAD_RTTI_OVERRIDE(ModelResource, Resource)
public:
    /// Listens for the release of the texture handles bound to the model.
    class TextureListener : public TextureHandleListener {
    public:
        explicit TextureListener(ModelResource* owner) : mOwner(owner) {}
        ~TextureListener() override;

        // XXX: Not decompiled yet; declared so that the vtable layout matches the original.
        virtual void m2_();
        virtual void m3_();
        virtual void m4_();

    private:
        ModelResource* mOwner;  // 0x18
        /// Links the owning resource into ResourceMgrTask's tex unit list; registerTexUnit
        /// inserts this node.
        sead::ListNode mTexUnitNode;  // 0x20
        /// Pointers collected from FUN_7100fe83ec and consumed when the texture binding handles
        /// are cleared.
        sead::PtrArrayImpl mTexUnits;  // 0x30
    };
    KSYS_CHECK_SIZE_NX150(TextureListener, 0x40);

    ModelResource();
    ~ModelResource() override;

    // Overrides of gsys::IModelShaderCallback slots 2 and 3; the original bodies are not decompiled
    // yet.
    void setShaderVariationKey() override;
    void m3_() override;

    gsys::ModelResource* getGsysModelResource() const { return mGsysModelResource; }

    /// Removes the texture handle with the given key from the texture handle list.
    void removeTextureHandle(u32 key);

private:
    /// Texture state of the resource, stored in a 3-bit field. The undecompiled functions assign
    /// exactly one of these values (clearing the other two bits) and test the individual bits.
    enum class State : u8 {
        Invalid = 0,
        Released = 1,
        Idle = 2,
        InUse = 4,
    };

    State mState : 3;             // 0x40
    u8 mReserved : 5;             // 0x40 (initialised to zero and never touched)
    bool mTexturesInUse = false;  // 0x41
    u8 _42[6];                    // 0x42
    sead::Heap* mHeap = nullptr;  // 0x48
    gsys::ModelResource* mGsysModelResource = nullptr;  // 0x50
    /// Shader callback the model resource forwards its IModelShaderCallback overrides to.
    gsys::IModelShaderCallback* mShaderCallback = nullptr;  // 0x58
    /// Intrusive list of texture binding nodes; guarded by mTextureBindingsCS.
    sead::ListImpl mTextureBindings;  // 0x60
    sead::CriticalSection mTextureHandlesCS{
        nullptr, sead::IDisposer::HeapNullOption::DoNotAppendDisposerIfNoHeapSpecified};  // 0x78
    sead::CriticalSection mTextureBindingsCS{
        nullptr, sead::IDisposer::HeapNullOption::DoNotAppendDisposerIfNoHeapSpecified};  // 0xb8
    sead::CriticalSection mTextureHandleRefsCS{
        nullptr, sead::IDisposer::HeapNullOption::DoNotAppendDisposerIfNoHeapSpecified};  // 0xf8
    /// Texture handles created for the model's material texture names, keyed by name hash.
    sead::OffsetList<TextureHandleListEntry> mTextureHandles;  // 0x138
    /// Reference-counted texture handles used by texture bindings.
    sead::OffsetList<TextureHandleListEntry> mTextureHandleRefs;  // 0x150
    TextureListener mTextureListener{this};                       // 0x168
};
KSYS_CHECK_SIZE_NX150(ModelResource, 0x1a8);

}  // namespace ksys::res
