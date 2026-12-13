#include "KingSystem/System/UI/uiScreenBase.h"

#include <basis/seadNew.h>
#include <math/seadVector.h>

#include "KingSystem/Framework/frmSeadController.h"
#include "KingSystem/System/UI/euiButtonGroup.h"
#include "KingSystem/System/UI/euiConstantBuffer.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiPartsEx.h"
#include "KingSystem/System/UI/euiScreenMgr.h"
#include "KingSystem/System/UI/euiUIController.h"
#include "KingSystem/System/UI/uiTagProcessor.h"
#include "KingSystem/XLink/XLink.h"
#include "nn/ui2d/ui2d_DrawInfo.h"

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

// NON_MATCHING: the original keeps the layout rectangle in a stack temporary, so the stack frame
// and the instruction scheduling differ; the computed position and button flags are identical.
void ScreenBase::updateButton_() {
    if (!isEnableControl())
        return;

    if (mIsButtonUpdateEnabled) {
        if (mUIController->isPointerOn()) {
            if (isAllowedHit_()) {
                const nn::ui2d::Rect rect = mLayout->GetLayoutRect();
                const sead::Vector2f& pointer = mUIController->getPointer();

                sead::Vector2f position;
                position.x = 0.5f * (pointer.x * (rect.right - rect.left));
                position.y = -0.5f * (pointer.y * (rect.bottom - rect.top));

                mButtonGroup->Update(&position, (mUIController->getTrigMask() >> 15) & 1,
                                     (mUIController->getReleaseMask() >> 15) & 1,
                                     (mUIController->getRepeatMask() >> 15) & 1);
                return;
            }
        }

        mButtonGroup->Update(nullptr, false, (mUIController->getReleaseMask() >> 15) & 1, false);
        return;
    }

    mButtonGroup->Update(nullptr, false, false, false);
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
    const auto* data = reinterpret_cast<const u8*>(XLink::sInstance) + 0x60;
    return reinterpret_cast<const sead::PtrArray<xlink2::UserInstanceSLink>*>(
        *reinterpret_cast<const u8* const*>(data) + 0x28);
}

// NON_MATCHING: only the register allocation of the two loaded pointers differs.
void ScreenBase::doSetupDrawInfo_() {
    nn::ui2d::GraphicsResource* graphics_resource =
        reinterpret_cast<nn::ui2d::GraphicsResource*>(reinterpret_cast<u8*>(mScreenMgr) + 0x50);
    mDrawInfo->mGraphicsResource = graphics_resource;

    // 0.6981317 rad = 40 degrees.
    eui::SetupDrawInfoPerspective(mDrawInfo, mLayout->GetSize(), 0.6981317f);

    mScreenMgr->mConstantBuffer->setToDrawInfo(mDrawInfo);
}

const char* ScreenBase::getArchiveName_() const {
    return "Common";
}

void ScreenBase::createSoundLink2User_(sead::Heap* heap) {
    eui::Screen::createSoundLink2User_(heap);
}

}  // namespace ksys::ui
