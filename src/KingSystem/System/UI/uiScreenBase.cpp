#include "KingSystem/System/UI/uiScreenBase.h"

#include <basis/seadNew.h>
#include <nn/gfx/gfx_ResTexture.h>
#include <nn/ui2d/ui2d_ResExtUserData.h>

#include "KingSystem/Framework/frmSeadController.h"
#include "KingSystem/System/UI/ArcResourceMgrEui.h"
#include "KingSystem/System/UI/euiMultiArcResourceAccessor.h"
#include "KingSystem/System/UI/euiPartsEx.h"
#include "KingSystem/System/UI/euiScreenMgr.h"
#include "KingSystem/System/UI/euiUIController.h"
#include "KingSystem/System/UI/uiTagProcessor.h"
#include "KingSystem/XLink/XLink.h"
#include "nn/font/nnFontUtil.h"

namespace ksys::ui {

ScreenBase::ScreenBase() = default;

const char* ScreenBase::replacePartsLayoutName(const char* name, eui::PartsEx* parts,
                                               eui::LayoutEx* layout) {
    if (const auto* data = parts->FindExtUserDataByName("ReplacePartsForNN")) {
        if (data->dataType == 0)
            return reinterpret_cast<const char*>(data) + data->dataOffset;
    }

    return name;
}

void ScreenBase::doInitialize_(sead::Heap* heap) {
    eui::Screen::doInitialize_(heap);
}

void ScreenBase::registerController_() {
    if (!isEnableControl())
        return;

    mUIController->registerWith(ksys::frm::SeadController::getInstance(), false);
}

TagProcessor* ScreenBase::doCreateTagProcessor_(sead::Heap* heap) {
    return new (heap) TagProcessor(mScreenMgr->mMessageMgr, mScreenMgr->mFontMgr);
}

f32 ScreenBase::getAnimationStep_() const {
    return eui::ScreenMgr::instance()->mAnimationStep;
}

const sead::PtrArray<xlink2::UserInstanceSLink>*
ScreenBase::getSlink2ResourceList_(xlink2::UserInstanceSLink* instance) const {
    // The SLink2 resource list inside XLink's SLink2 manager is not modelled yet.
    const auto* data = reinterpret_cast<const u8*>(XLink::sInstance->mSlink2);
    return reinterpret_cast<const sead::PtrArray<xlink2::UserInstanceSLink>*>(data + 0x28);
}

const char* ScreenBase::getArchiveName_() const {
    return "Common";
}

// NON_MATCHING: the logic is identical; only code generation differs. The repository's
// eui::ArcResourceMgr::findArcResource model carries an extra defaulted parameter (so that the
// ksys override with a different return type stays a distinct virtual), which makes the compiler
// set up one further argument register before each lookup and schedule the surrounding loads
// differently.
eui::MultiArcResourceAccessor* ScreenBase::doCreateResourceAccessor_(sead::Heap* heap) {
    auto* accessor = eui::Screen::doCreateResourceAccessor_(heap);
    if (!accessor)
        return nullptr;

    if (nn::font::IsDerivedFrom<eui::MultiArcResourceAccessor>(accessor)) {
        auto attach = [&](const sead::SafeString& name) {
            if (const auto* archive = accessor->mArcResourceMgr->findArcResource(name)) {
                accessor->attachArchive(archive->mData,
                                        reinterpret_cast<nn::gfx::ResTextureFile*>(archive->mFile));
            }
        };

        if (mScreenId == 1)
            attach("Title");
        if (mScreenId == 0x17)
            attach("Horse");
        if (mScreenId == 0x5a || mScreenId == 0x5b)
            attach("BootUp");
        if (mScreenId == 0x5d)
            attach("Test");

        attach(getLayoutName_());
    }

    return accessor;
}

void ScreenBase::createSoundLink2User_(sead::Heap* heap) {
    eui::Screen::createSoundLink2User_(heap);
}

}  // namespace ksys::ui
