#include "Game/Scene/StageSelect.h"

#include <common/aglDrawContext.h>
#include <devenv/seadEnvUtil.h>
#include <gfx/seadGraphicsContext.h>
#include <lyr/aglRenderDisplay.h>
#include <math/seadBoundBox.h>
#include <prim/seadSafeString.h>

#include <gsys/gsysSystemTask.h>

#include "Game/E3Mgr.h"
#include "Game/Scene/gameScene.h"

#include "Game/DebugLayer.h"
#include "KingSystem/Framework/frmState.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/System/Revision.h"
#include "KingSystem/Volante/vltLayerMgrTask.h"

namespace uking {

namespace {

/// Time limits (in seconds) that the demo modes get, indexed by the kind of playable demo that
/// the selected stage-select entry belongs to (1st or 2nd playable).
const s32 sDemoTimeLimits[] = {900, 1200};

}  // namespace

// NON_MATCHING: the same members are constructed and GameScene::sb::init is called with the same
// arguments, but the compiler schedules that sb::init call after the remaining members instead of
// right after mDrawMethods.
StageSelect::StageSelect()
    : mResourceVerInfo("Resource: ??????"), mProgramVerInfo("Program: ??????"),
      mBuildInfo("build from ???"), mStageSelectName("????"), mLanguageText(""),
      mToolFrontEnd("+:ToolFrontEnd") {
    GameScene::sb::init(&mDrawMethods, 1, mDrawMethods.getStorage());
}

// NON_MATCHING: the same members are destroyed and the same pages and page tree are released; the
// compiler restructures the inlined page tree release into a branch and uses a different stack
// layout.
StageSelect::~StageSelect() {
    GameScene::sb::remove(&mDrawMethods, 0);

    // The pages are owned by the stage-select screen; the page tree only borrows them.
    while (!mPages.isEmpty())
        delete mPages.popBack();

    // Unlike the other sead containers, StrTreeMap does not release its node pool when it is
    // destroyed, so the pool has to be freed explicitly.
    if (mPageTree.isBufferReady()) {
        mPageTree.clear();
        mPageTree.freeBuffer();
    }

    delete mStateMachine;
}

void StageSelect::activeEnter() {}

void StageSelect::activeLeave() {}

bool StageSelect::activeReenter() {
    return false;
}

void StageSelect::moveEnter() {}

void StageSelect::moveRun() {
    mCurrentStageName = mStageName;
}

void StageSelect::moveLeave() {}

bool StageSelect::moveReenter() {
    return false;
}

sead::SafeString StageSelect::getStageName() const {
    return mStageName;
}

// NON_MATCHING: the same entries are processed in the same order and the same page names and keys
// are built; the compiler allocates the node array, name, index and heap pointers to different
// registers and stack slots and schedules the inlined string operations differently.
void StageSelect::addPagesRecursively(s32* index, sead::DebugMenuPage<sead::DebugMenuItem>* page,
                                      StageSelectData* data, sead::Heap* heap,
                                      const sead::SafeString& name) {
    StageSelectNode** nodes = data->mNodes;
    const s32 num_nodes = data->mNumNodes;
    for (s32 i = 0; i < num_nodes; ++i) {
        StageSelectNode* node = nodes[i];

        if (node->isFolder()) {
            sead::FormatFixedSafeString<64> page_name("[-]%s", node->mName.cstr());
            auto* new_page =
                addDebugMenuPage(&mMenu.getDebugMenu(), *index, node->mNumNodes, page_name, heap);
            if (!mPages.isFull())
                mPages.pushBack(new_page);

            sead::FormatFixedSafeString<64> item_name("[+]%s", node->mName.cstr());
            page->addItem(i, *index, item_name, 0);
            ++*index;

            // The key of a folder is the path formed by its ancestors and its own name; an empty
            // ancestor name means this folder is at the top of the tree.
            sead::FixedSafeString<256> path;
            path.copy(name);
            if (!name.isEmpty())
                path.append("/");
            path.append(node->mName);

            mPageTree.insert(path, new_page);
            addPagesRecursively(index, new_page, node, heap, path);
        } else if (node->isItem()) {
            if (node->mName != "Viewer")
                page->addItem(i, -1, node->mName, 0);
        }
    }
}

void StageSelect::drawObj(const agl::lyr::RenderInfo& info) {
    sead::GraphicsContext context;
    context.apply(info.getDrawContext());
    mMenu.drawObj(info.getDrawContext(), info.getDisplayIndex());
}

// NON_MATCHING: the same operations are performed in the same order, but the compiler lowers the
// command dispatch as a chain of range tests instead of a jump table, and it allocates the page
// and item pointers to different registers and schedules the inlined string scans differently.
// Only instruction selection, register allocation and scheduling differ.
void StageSelect::activeRun() {
    mMenu.runStateMachine();

    const s32 command = mMenu.getDebugMenu().getCurrentItemIndex();

    switch (command) {
    case 1: {
        ksys::ui::playSound("TitleStartPressed", nullptr);

        auto* page = mMenu.getDebugMenu().getCurrentPage();
        auto* menu_page = static_cast<sead::DebugMenuPage<sead::DebugMenuItem>*>(page);

        if (menu_page->getPageType() == 2) {
            sead::IsDerivedFrom<sead::DebugMenuPage<sead::DebugMenuItem>>(page);
        } else if (menu_page->getPageType() != 0) {
            // Build the name of the stage that the selected entry belongs to by joining the names
            // of the pages that were navigated into and of the selected entry.
            mStageName.clear();

            const auto& page_stack = mMenu.getDebugMenu().getPageStack();
            for (auto it = page_stack.begin(); it != page_stack.end(); ++it) {
                auto* stacked_page = static_cast<sead::DebugMenuPage<sead::DebugMenuItem>*>(&*it);
                if (stacked_page->getName() == "top_page")
                    continue;
                if (stacked_page->getName() == "Stage_select")
                    continue;

                mStageName.append(stacked_page->getName().getPart(3));
                mStageName.append("/");
            }

            if (page != nullptr &&
                sead::IsDerivedFrom<sead::DebugMenuPage<sead::DebugMenuItem>>(page)) {
                if (menu_page->getName() != "Stage_select") {
                    mStageName.append(menu_page->getName().getPart(3));
                    mStageName.append("/");
                }

                if (sead::DebugMenuItemBase* item = menu_page->getCurrentItem())
                    mStageName.append(item->mName);
            }

            mStateMachine->changeState(&ksys::frm::sNullState);
        }
        break;
    }
    case 3:
    case 4:
        ksys::ui::playSound("TitleCursorDecide", nullptr);
        break;
    case 7:
    case 8:
    case 9:
    case 10:
        ksys::ui::playSound("TitleCursorMove", nullptr);
        break;
    default:
        break;
    }

    // The cursor-move and cursor-decide commands may show the "press a" hint.
    if (command != 1 && (mFrameCount & 0x10) == 0) {
        // The demo check below is only performed for its side effects; the resulting string is not
        // shown anywhere.
        E3Mgr::instance()->isDemoMode();

        sead::FixedSafeString<128> str;
        str.format("press a");
    }

    ++mFrameCount;

    // Select the demo time limit that matches the playable demo of the selected entry.
    s32 demo_type = 2;
    if (auto* page = mMenu.getDebugMenu().getCurrentPage()) {
        if (sead::IsDerivedFrom<sead::DebugMenuPage<sead::DebugMenuItem>>(page)) {
            auto* menu_page = static_cast<sead::DebugMenuPage<sead::DebugMenuItem>*>(page);
            if (sead::DebugMenuItemBase* item = menu_page->getCurrentItem()) {
                if (item->mName.endsWith("1st Playable"))
                    demo_type = 0;
                else if (item->mName.endsWith("2nd Playable"))
                    demo_type = 1;
            }
        }
    }

    if (demo_type != 2 && E3Mgr::instance() != nullptr && E3Mgr::instance()->isDemoMode())
        E3Mgr::instance()->setDemoTimeLimit(sDemoTimeLimits[demo_type]);
}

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
               renderer->getRenderDisplay(1)->getFrameBuffer()->getVirtualSize(),
               sScreenBounds.getMax());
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
