#pragma once

#include <aal/IAssetInfoReadable.h>
#include "KingSystem/Resource/resResource.h"
#include "KingSystem/Utils/Types.h"

namespace aal {
class AudioResource;
}

namespace ksys::snd {

/// A BARS resource managed by the game's resource system and read by AAL.
class AudioResource : public res::Resource, public aal::IAssetInfoReadable {
    SEAD_RTTI_OVERRIDE(AudioResource, res::Resource)

public:
    ~AudioResource() override;

    s32 getLoadDataAlignment() const override { return 0x80; }
    bool needsParse() const override { return true; }
    bool readAssetInfo(aal::AssetInfo* info, const sead::SafeString& name) override;

    /// AAL retains a pointer to the resource's copy of the filename.
    void setFilename(const sead::SafeString& filename);

protected:
    bool parse_(u8* data, size_t size, sead::Heap* heap) override;

private:
    aal::AudioResource* mResource = nullptr;
    sead::FixedSafeString<80> mFilename;
};
KSYS_CHECK_SIZE_NX150(AudioResource, 0xb0);

}  // namespace ksys::snd
