#include "Game/UI/uiPictureTextureResourceMaybe.h"

#include <common/aglTextureData.h>
#include <common/aglTextureFormatInfo.h>
#include <g3d/aglNW4FToNN.h>
#include <g3d/aglTextureDataInitializerG3D.h>
#include <nn/g3d/g3d_ResFile.h>

#include "Game/UI/uiManager.h"
#include "Game/UI/uiMapTileTextureResource.h"
#include "KingSystem/Graphics/aglTextureDataAccessor.h"
#include "KingSystem/System/UI/euiDynamicCapturePane.h"

namespace uking::ui {

// NON_MATCHING: the compiler picks a different temporary for the primary vtable pointer; the
// stores and member initialisations are identical.
PictureTextureResourceMaybe::PictureTextureResourceMaybe() {}

PictureTextureResourceMaybe::~PictureTextureResourceMaybe() {}

bool PictureTextureResourceMaybe::m2_() {
    return mCreated;
}

void PictureTextureResourceMaybe::doCreate_(u8* buffer, u32, sead::Heap*) {
    mResFile = nn::g3d::ResFile::ResCast(buffer);

    auto* texture_data = Manager::instance()->mPictureTextureData.getForCurrentCore();
    agl::g3d::TextureDataInitializerG3D::initialize(texture_data, buffer, 0);

    // The texture fields are protected in agl, so view the texture through an accessor.
    auto* texture = static_cast<agl::TextureDataAccessor*>(texture_data);

    const u8 component_count = agl::TextureFormatInfo::getComponentNum(
        static_cast<agl::TextureFormat>(texture->mTextureFormat));
    if (component_count == 1) {
        texture->setCompSel(
            agl::TextureCompSel::cTextureCompSel_One, agl::TextureCompSel::cTextureCompSel_One,
            agl::TextureCompSel::cTextureCompSel_One, agl::TextureCompSel::cTextureCompSel_R);
        texture->updateNVNtexture();
    }

    eui::SetupTextureInfoByAglTextureData(&mTextureInfo, *texture_data, nullptr);
    mCreated = true;
}

void PictureTextureResourceMaybe::onDestroy_() {
    if (!mResFile)
        return;

    mResFile->ReleaseTexture();
    agl::g3d::ResFile::Cleanup(mResFile);
    unrelocateResFile(mResFile);
    mResFile = nullptr;
}

}  // namespace uking::ui
