#pragma once

#include <container/seadListImpl.h>
#include <container/seadOffsetList.h>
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
        explicit TextureListener(ModelResource* owner) : _18(owner) {}
        ~TextureListener() override;

        // XXX: Not decompiled yet; declared so that the vtable layout matches the original.
        virtual void m2_();
        virtual void m3_();
        virtual void m4_();

    private:
        ModelResource* _18;  // 0x18
        u64 _20 = 0;         // 0x20
        u64 _28 = 0;         // 0x28
        u64 _30 = 0;         // 0x30
        u64 _38 = 0;         // 0x38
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
    u8 mX40 = 1;                                        // 0x40
    u8 mX41 = 0;                                        // 0x41
    u8 _42[6];                                          // 0x42
    void* mX48 = nullptr;                               // 0x48
    gsys::ModelResource* mGsysModelResource = nullptr;  // 0x50
    void* mX58 = nullptr;                               // 0x58
    sead::ListImpl mX60;                                // 0x60
    sead::CriticalSection mX78{
        nullptr, sead::IDisposer::HeapNullOption::DoNotAppendDisposerIfNoHeapSpecified};  // 0x78
    sead::CriticalSection mXB8{
        nullptr, sead::IDisposer::HeapNullOption::DoNotAppendDisposerIfNoHeapSpecified};  // 0xb8
    sead::CriticalSection mXF8{
        nullptr, sead::IDisposer::HeapNullOption::DoNotAppendDisposerIfNoHeapSpecified};  // 0xf8
    sead::OffsetList<TextureHandleListEntry> mX138;                                       // 0x138
    sead::OffsetList<TextureHandleListEntry> mX150;                                       // 0x150
    TextureListener mTextureListener{this};                                               // 0x168
};
KSYS_CHECK_SIZE_NX150(ModelResource, 0x1a8);

}  // namespace ksys::res
