#pragma once

#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/uiTagProcessor.h"

namespace sead {
class Heap;
}

namespace ksys::ui {

class ScreenBase : public eui::Screen {
    SEAD_RTTI_OVERRIDE(ScreenBase, eui::Screen)

public:
    ScreenBase();

    const char* replacePartsLayoutName(const char* name, eui::PartsEx* parts,
                                       eui::LayoutEx* layout) override;

    void doInitialize_(sead::Heap* heap) override;
    void registerController_() override;
    eui::MultiArcResourceAccessor* doCreateResourceAccessor_(sead::Heap* heap) override;
    TagProcessor* doCreateTagProcessor_(sead::Heap* heap) override;
    f32 getAnimationStep_() const override;
    const sead::PtrArray<xlink2::UserInstanceSLink>*
    getSlink2ResourceList_(xlink2::UserInstanceSLink* instance) const override;
    const char* getArchiveName_() const override;
    void createSoundLink2User_(sead::Heap* heap) override;
};

}  // namespace ksys::ui
