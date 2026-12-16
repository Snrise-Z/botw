#include "KingSystem/Resource/resEntryFactory.h"
#include "Game/UI/uiJpegTextureResource.h"
#include "Game/UI/uiMapTileTextureResource.h"
#include "Game/UI/uiPictureResource.h"
#include "Game/UI/uiPictureTextureResourceMaybe.h"

namespace ksys::res {

static EntryFactory<Resource> sDefaultEntryFactory;

// The picture resources are registered by the UI module; instantiate their factories here so the
// virtual functions are emitted.
template class EntryFactory<uking::ui::JpegTextureResource>;
template class EntryFactory<uking::ui::MapTileTextureResource>;
template class EntryFactory<uking::ui::PictureResource>;
template class EntryFactory<uking::ui::PictureTextureResourceMaybe>;

u32 EntryFactoryBase::getResourceSize() const {
    KSYS_CHECK_SIZE_NX150(sead::DirectResource, 0x20);
    return sizeof(sead::DirectResource);
}

u32 EntryFactoryBase::getLoadDataAlignment() const {
    return sizeof(void*);
}

EntryFactory<Resource>& getDefaultResourceFactory() {
    return sDefaultEntryFactory;
}

}  // namespace ksys::res
