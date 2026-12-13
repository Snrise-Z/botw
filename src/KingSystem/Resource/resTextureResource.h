#pragma once

#include "KingSystem/Resource/resResource.h"

namespace nn::g3d {
class ResFile;
}

namespace ksys::res {

/// A resource that holds a texture file (.bntx).
class TextureResource : public Resource {
    SEAD_RTTI_OVERRIDE(TextureResource, Resource)
public:
    TextureResource();
    ~TextureResource() override;

protected:
    bool parse_(u8* data, size_t size, sead::Heap* heap) override;

private:
    nn::g3d::ResFile* mResFile = nullptr;  // 0x38
};
KSYS_CHECK_SIZE_NX150(TextureResource, 0x40);

}  // namespace ksys::res
