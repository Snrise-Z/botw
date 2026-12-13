#include "Game/UI/uiScreenPauseMenuRecipe.h"

#include <gfx/seadGraphics.h>

#include "Game/UI/uiPickUpWinIconResource.h"
#include "Game/UI/uiPickUpWinMaterial.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Resource/resResource.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/euiUIController.h"

namespace uking::ui {

static const sead::SafeString sLayoutName("PauseMenuRecipe_00");

// NON_MATCHING: this build schedules the stores that clear the icon handles before the memset of
// the other members, whereas the original performs the memset first. The stores and their values
// are identical; only their order differs.
ScreenPauseMenuRecipe::ScreenPauseMenuRecipe() {
    for (s32 i = 0; i < NumIngredients; ++i)
        mIconHandles[i] = nullptr;
}

ScreenPauseMenuRecipe::~ScreenPauseMenuRecipe() {
    for (s32 i = 0; i < NumIngredients; ++i) {
        if (mIconHandles[i]) {
            delete mIconHandles[i];
            mIconHandles[i] = nullptr;
        }
    }
}

bool ScreenPauseMenuRecipe::isEnableControl() const {
    return true;
}

const char* ScreenPauseMenuRecipe::getLayoutName_() const {
    return sLayoutName.cstr();
}

// NON_MATCHING: the remaining ingredient count is compared with an equivalent but differently
// encoded branch (the original branches when the value is greater than 4, this build branches when
// it is not less than 5). The rest of the function only differs in register allocation.
void ScreenPauseMenuRecipe::openWithRecipeIngredients(PouchItem* item) {
    if (item != nullptr) {
        s32 numRemaining = NumIngredients;
        for (s32 i = 0; i < NumIngredients; ++i) {
            const sead::SafeString& name = item->getIngredient(i);
            if (name.isEmpty())
                continue;

            sead::FixedSafeString<128> iconPath;
            makeItemIconPath(name, &iconPath, -1);

            ksys::res::LoadRequest request;
            request.mRequester = "PauseMenuRecipe_00Screen";
            mIconHandles[i]->requestLoad(iconPath, &request, nullptr);
            mIconRequested[i] = true;

            eui::MessageString message;
            getItemNameMessage(name, message);
            setWidgetString_0(mNameLayouts[i], "T_Name_00", message);

            --numRemaining;
        }

        if (numRemaining < NumIngredients)
            mNumAnimator->Stop(static_cast<f32>(numRemaining));
    }

    open(static_cast<eui::Screen::OpenOption>(1));
}

// NON_MATCHING: the addresses of the format strings and the layout names are kept in registers
// across the loop instead of being materialized on every iteration. The logic is identical.
void ScreenPauseMenuRecipe::initializeImpl(sead::Heap* heap) {
    mNumAnimator = mLayout->createAnimatorAuto("Num", false);

    sead::FixedSafeString<64> name;
    for (s32 i = 0; i < NumIngredients; ++i) {
        name.format("Pa_Name_%02d", i);
        mNameLayouts[i] = findPartsLayout_(name.cstr());

        name.format("Pa_RecipeIcon_%02d", i);
        mIconLayouts[i] = findPartsLayout_(name.cstr());
        if (mIconLayouts[i]) {
            eui::LayoutEx* parts = mIconLayouts[i]->findPartsLayout("Pa_Icon_00");
            if (parts) {
                nn::ui2d::Pane* pane = parts->GetPane()->FindPaneByName("P_Icon_00", true);
                if (pane)
                    mMaterials[i] = pane->GetMaterial();
            }

            eui::Animator* animator = mIconLayouts[i]->createAnimatorAuto("NumOff", true);
            if (animator)
                animator->StopAtMin();
        }

        mIconHandles[i] = new (heap) ksys::res::Handle;
    }
}

void ScreenPauseMenuRecipe::onUpdate() {
    if (isOpened() && (mFlags & 0x40) && getBoxCursorNode_() && mUIController &&
        mUIController->isBoxCursorActive_()) {
        close(static_cast<eui::Screen::CloseOption>(-1));
        return;
    }

    for (s32 i = 0; i < NumIngredients; ++i) {
        if (!mIconRequested[i] || !mIconHandles[i]->requestedLoad() ||
            !mIconHandles[i]->isSuccess() || !mIconHandles[i]->getResource()) {
            if (mIconHandles[i]->checkLoadStatus() &&
                mIconHandles[i]->getStatus() == ksys::res::Handle::Status::LoadFailed) {
                mIconHandles[i]->requestUnload2();

                ksys::res::LoadRequest request;
                request.mRequester = "PauseMenuRecipe_00Screen";
                mIconHandles[i]->requestLoad("UI/StockItem/NoImage.bitemico", &request, nullptr);
            }
            continue;
        }

        mIconHandles[i]->parseResource(nullptr);

        sead::Graphics::instance()->lockDrawContext();
        nn::ui2d::Material* material = mMaterials[i];
        sead::DirectResource* resource = mIconHandles[i]->getResource();
        ksys::res::Resource* casted = sead::DynamicCast<ksys::res::Resource>(resource);
        materialTexMap(material)->mTexture =
            &reinterpret_cast<PickUpWinIconResource*>(casted)->mTextureInfo;
        sead::Graphics::instance()->unlockDrawContext();

        mIconRequested[i] = false;
    }
}

void ScreenPauseMenuRecipe::onCloseEnd() {
    for (s32 i = 0; i < NumIngredients; ++i) {
        if (mIconHandles[i]->requestedLoad())
            mIconHandles[i]->requestUnload2();
    }

    mFlags |= 0x20;
}

}  // namespace uking::ui
