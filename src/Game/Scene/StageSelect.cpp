#include "Game/Scene/StageSelect.h"

#include <devenv/seadEnvUtil.h>
#include <math/seadBoundBox.h>
#include <prim/seadSafeString.h>

#include <gsys/gsysSystemTask.h>

#include "Game/Scene/gameScene.h"

#include "Game/DebugLayer.h"
#include "KingSystem/System/Revision.h"
#include "KingSystem/Volante/vltLayerMgrTask.h"

namespace uking {

// NON_MATCHING: the same operations are performed in the same order, but the compiler holds the
// heap argument in a different place and schedules the allocations, the string temporaries and
// the state-machine stores differently, so a few instructions are ordered differently.
bool StageSelect::init(const InitArg& arg) {
    sead::FixedSafeString<32> stage_name("STAGESELECT");
    genStageUpdateMapTypeFlags(stage_name, sead::SafeStringBase<char>::cEmptyString,
                               sead::SafeStringBase<char>::cEmptyString);

    mStateMachine = new (arg.heap) ksys::frm::StateMachine<StageSelect>(this);

    auto* renderer = agl::lyr::Renderer::instance();
    mMenu.init(&renderer->getLayer(23)->mViewport,
               renderer->getRenderLayer(1)->mScreenArea->getMax(), sScreenBounds.getMax());
    mSkin.setFontScale(1.5f);
    mMenu.setSkin(&mSkin);

    auto* data = StageSelectDataMgr::instance()->getData();
    const s32 num_entries = data->getNumNodes();
    if (num_entries > 0)
        mPageTree.allocBuffer(num_entries, arg.heap);

    auto* page =
        addDebugMenuPage(&mMenu.getDebugMenu(), 1, data->mNumNodes, "Stage_select", arg.heap);
    if (!mPages.isFull())
        mPages.pushBack(page);

    s32 index = 4;
    addPagesRecursively(&index, page, data, arg.heap, "");
    mMenu.getDebugMenu().changePage(page, true);

    auto* top_page = addDebugMenuPage(&mMenu.getDebugMenu(), 0, 5, "top_page", arg.heap);
    top_page->addItem(0, 1, "stage_select", 0);
    if (!mPages.isFull())
        mPages.pushBack(top_page);

    if (!arg.name.isEmpty()) {
        sead::FixedSafeString<256> page_name;
        const s32 separator = arg.name.rfindIndex("/");
        if (separator < 0)
            page_name.copy(arg.name);
        else
            page_name.copy(arg.name, separator);

        if (auto* node = mPageTree.find(page_name)) {
            if (auto* found_page =
                    static_cast<sead::DebugMenuPage<sead::DebugMenuItem>*>(node->value())) {
                mMenu.getDebugMenu().changePage(found_page, true);

                sead::FixedSafeString<256> item_name;
                const s32 separator2 = arg.name.rfindIndex("/");
                if (separator2 < 0)
                    item_name.copy(arg.name);
                else
                    item_name.copy(arg.name.getPart(separator2 + 1));

                sead::DebugMenuItem* item = nullptr;
                for (auto* list_node = found_page->getItems().first();
                     list_node != found_page->getItems().end(); list_node = list_node->next()) {
                    auto* candidate = static_cast<sead::DebugMenuItem*>(list_node);
                    if (candidate->mName == item_name)
                        item = candidate;
                }

                if (item != nullptr)
                    found_page->setCurrentItemIndex(
                        found_page->getItems().indexOf(static_cast<sead::ListNode*>(item)));
            }
        }
    }

    auto* method = mDrawMethods.getDrawMethods()[0];
    method->mName = "uking::StageSelect::drawObj";
    method->mType = 2;
    new (&method->mCallback) DrawMethodFunction(this, &StageSelect::drawObj);

    gsys::SystemTask::instance()->mFlags |= 0x40000;
    mStateMachine->replaceState();

    GameScene::sb::x(&mDrawMethods, 0, renderer->getLayer(22), 0);

    // The original assigns these three names to a local that is never read again.
    sead::SafeString unused;
    unused = "RomType";
    unused = "SDCardValid";
    unused = "Revision";

    auto* revision = ksys::Revision::instance();
    mProgramVerInfo.format("Program: %d", revision->getProgramVer());
    mResourceVerInfo.format("Resource: %d", revision->getResourceVer());

    const sead::SafeString* builder = revision->getBuilderName();
    mBuildInfo.format("build from %s",
                      (builder ? *builder : sead::SafeStringBase<char>::cEmptyString).cstr());
    sead::FormatFixedSafeString<32> language(
        sead::RegionLanguageID::text(revision->getRegionLanguageID()));
    mLanguageText = language;

    const sead::SafeString* stage_select_name = revision->getStageSelectName();
    mStageSelectName.copy(stage_select_name ? *stage_select_name :
                                              sead::SafeStringBase<char>::cEmptyString);

    if (ksys::vlt::LayerMgrTask::instance() != nullptr) {
        if (auto* layer = renderer->getLayer(22)) {
            if (sead::IsDerivedFrom<DebugLayer>(layer))
                layer->mRenderStep = 3;
        }
        if (auto* layer = renderer->getLayer(23)) {
            if (sead::IsDerivedFrom<DebugLayer>(layer))
                layer->mRenderStep = 3;
        }
    }

    return true;
}

}  // namespace uking
