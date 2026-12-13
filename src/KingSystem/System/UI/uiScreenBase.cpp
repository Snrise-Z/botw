#include "KingSystem/System/UI/uiScreenBase.h"

#include <basis/seadNew.h>

#include "KingSystem/Framework/frmSeadController.h"
#include "KingSystem/System/UI/euiPartsEx.h"
#include "KingSystem/System/UI/euiScreenMgr.h"
#include "KingSystem/System/UI/euiUIController.h"
#include "KingSystem/System/UI/uiTagProcessor.h"
#include "KingSystem/XLink/XLink.h"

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
    // XLink and the SLink2 system it holds have not been decompiled yet, so the sound resource
    // list is still reached through their raw offsets.
    const auto* data = reinterpret_cast<const u8*>(XLink::sInstance) + 0x60;
    return reinterpret_cast<const sead::PtrArray<xlink2::UserInstanceSLink>*>(
        *reinterpret_cast<const u8* const*>(data) + 0x28);
}

const char* ScreenBase::getArchiveName_() const {
    return "Common";
}

void ScreenBase::createSoundLink2User_(sead::Heap* heap) {
    eui::Screen::createSoundLink2User_(heap);
}

}  // namespace ksys::ui
