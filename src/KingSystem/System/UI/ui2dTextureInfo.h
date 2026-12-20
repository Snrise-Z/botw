#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

// Declaration for the nn::ui2d texture info type used by the UI code. It describes the GPU texture
// that a material samples and has the same virtual interface as the resource texture info.
//
// The header is kept free of NintendoWare includes because the sead module instantiates a
// StrTreeMap with a TextureInfo pointer; only forward declarations are needed for that. The type
// information object is therefore created by an out-of-line helper, while the accessor that caches
// it is defined inline so that its guarded initialisation is emitted at every call site.

namespace nn::font::detail {
class RuntimeTypeInfo;
}

namespace nn::gfx {
class ResTexture;
}

namespace nn::ui2d {

class ResourceTextureInfo;

/// Describes the texture that a UI material uses.
class TextureInfo {
public:
    // Defined inline so that the guarded initialisation of the type information cache is emitted at
    // every call site, as in the original. The object itself lives in the helper below because this
    // header does not include the font library.
    __attribute__((always_inline)) static const nn::font::detail::RuntimeTypeInfo*
    GetRuntimeTypeInfoStatic() {
        static const nn::font::detail::RuntimeTypeInfo* s_TypeInfo = GetTypeInfo();
        return s_TypeInfo;
    }
    virtual const nn::font::detail::RuntimeTypeInfo* GetRuntimeTypeInfo() const {
        return GetRuntimeTypeInfoStatic();
    }

    // The destructor is trivial in the original (no call and no vtable-pointer reset are emitted
    // when a TextureInfo member is destroyed), but the class still has a vtable pointer and
    // destructor slots that the constructor stores.
    virtual ~TextureInfo() = default;

    /// Releases the GPU texture the info holds.
    virtual void Finalize(void* device);
    /// @return the dimensions of the texture, which the original returns as two 16-bit values.
    virtual u32 GetSize() const;
    /// @return the image format of the texture.
    virtual u32 GetFormat() const;
    /// @return whether the info holds a usable texture.
    virtual bool IsValid() const;
    /// @return the resource texture the info was created from, or null when it has none.
    virtual nn::gfx::ResTexture* GetResTexture() const;

    // -1 is the "no texture" sentinel the original constructor stores.
    ResourceTextureInfo* mTexture;  // 0x08

    /// The size is stored as two 16-bit values for a dynamically created info, and the field holds
    /// the texture a resource-built info refers to instead. The union is named because an anonymous
    /// union would make the (otherwise trivial) destructor reset the class's vtable pointer.
    union Texture {
        struct {
            /// The size of the texture of a dynamically created info.
            u16 mWidth;   // 0x10
            u16 mHeight;  // 0x12
        };
        /// The texture a resource-built info refers to; it shares the size storage above.
        nn::gfx::ResTexture* mResTexture;  // 0x10
    };
    Texture mTextureInfoData;  // 0x10

    TextureInfo() : mTexture(reinterpret_cast<ResourceTextureInfo*>(-1)) {
        mTextureInfoData.mWidth = 0;
        mTextureInfoData.mHeight = 0;
    }

private:
    static const nn::font::detail::RuntimeTypeInfo* GetTypeInfo();
};
KSYS_CHECK_SIZE_NX150(TextureInfo, 0x18);

}  // namespace nn::ui2d
