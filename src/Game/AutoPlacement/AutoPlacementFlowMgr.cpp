#include "Game/AutoPlacement/AutoPlacementFlowMgr.h"
#include <container/seadBuffer.h>
#include <evfl/ResActor.h>
#include <heap/seadExpHeap.h>
#include <math/seadMathCalcCommon.h>
#include "Game/AutoPlacement/AutoPlacement.h"
#include "KingSystem/Resource/resLoadRequest.h"

namespace uking {

SEAD_SINGLETON_DISPOSER_IMPL(AutoPlacementFlowMgr)

void* autoPlacementBfevflAlloc(size_t size, size_t alignment, void* userdata) {
    return static_cast<sead::Heap*>(userdata)->alloc(size, alignment);
}

void autoPlacementBfevflFree(void* ptr, void* userdata) {
    static_cast<sead::Heap*>(userdata)->free(ptr);
}

/// Marks the flow node of @a done as finished, unless it is already being processed.
static void finishFlowNode(evfl::ActionDoneHandler& done) {
    if (done.IsFlowchart()) {
        if (done.GetFlowchartContext() && done.GetNodeIdx() >= 0 && done.GetFlowchartObj() &&
            !done.IsHandled()) {
            done.MarkHandled();
            done.InvokeFromFlowchartImpl();
        }
    } else {
        if (done.GetFlowchartObj() && !done.IsHandled()) {
            done.MarkHandled();
            done.InvokeFromTimelineImpl();
        }
    }
}

void apActionEquipCategory(const evfl::ActionArg& arg, evfl::ActionDoneHandler done) {
    auto* placement = static_cast<AutoPlacementFlowRes*>(arg.actor_user_data)->placement;

    s32 category = -1;
    if (arg.param_accessor.FindInt(&category, "Category"))
        placement->setItemUseCategory(category);

    finishFlowNode(done);
}

void apActionUnknown(const evfl::ActionArg& arg, evfl::ActionDoneHandler done) {
    finishFlowNode(done);
}

int apQueryGroundNorm(const evfl::QueryArg& arg) {
    f32 angle;
    if (!arg.param_accessor.FindFloat(&angle, "Angle"))
        return -1;

    auto* flow = static_cast<AutoPlacementFlowRes*>(arg.actor_user_data);
    const f32 normal_y = flow->placement->getActiveThing()->getHitNormal().y;
    return normal_y > sead::Mathf::cos(sead::Mathf::deg2rad(angle));
}

const char* sFlowResNamesData[] = {
    "AutoPlacement_Animal.bfevfl",
    "AutoPlacement_Bird.bfevfl",
    "AutoPlacement_Enemy_Golem_Little.bfevfl",
    "AutoPlacement_Enemy_Keese.bfevfl",
    "AutoPlacement_Enemy_Lizalfos.bfevfl",
    "AutoPlacement_Enemy_Octarock.bfevfl",
    "AutoPlacement_Enemy_Wizzrobe.bfevfl",
    "AutoPlacement_Enemy_Fish.bfevfl",
    "AutoPlacement_Enemy_Insect.bfevfl",
    "AutoPlacement_Enemy_Material.bfevfl",
};
sead::Buffer<const char*> sFlowResNames{sFlowResNamesData};

const char* sFlowNearResNamesData[] = {
    "AutoPlacementNear_Enemy_Assassin_Middle.bfevfl",
    "AutoPlacementNear_Enemy_Assassin_Shooter_Junior.bfevfl",
    "AutoPlacementNear_Enemy_Chuchu.bfevfl",
    "AutoPlacementNear_Enemy_Dragon.bfevfl",
    "AutoPlacementNear_Enemy_Lizalfos.bfevfl",
    "AutoPlacementNear_Enemy_Octarock.bfevfl",
    "AutoPlacementNear_Enemy_Stal.bfevfl",
};
sead::Buffer<const char*> sFlowNearResNames{sFlowNearResNamesData};

// NON_MATCHING: two redundant null stores for the name pool free list heads that the original
// keeps when it zero-initialises each flow resource before constructing it (16 bytes).
AutoPlacementFlowMgr::AutoPlacementFlowMgr() : mHeap(nullptr), mFlowArray{}, mFlowNearArray{} {}

AutoPlacementFlowMgr::~AutoPlacementFlowMgr() {}

void AutoPlacementFlowMgr::init(sead::Heap* heap) {
    mHeap = sead::ExpHeap::create(0xc000, "AutoPlacementFlowMgr", heap, 8,
                                  sead::Heap::cHeapDirection_Forward, false);
}

void AutoPlacementFlowMgr::loadEventFlows() {
    for (int i = 0; i < mFlowArray.size(); i++) {
        auto& flow = mFlowArray[i];
        flow.evfl_name = sFlowResNames[i];
        flow.idx = 0xFF;

        sead::FixedSafeString<128> path;
        path.format("EventFlow/%s", flow.evfl_name.cstr());
        ksys::res::LoadRequest req;
        req.mRequester = "AutoPlacementFlow";

        flow.handle.requestLoad(path, &req);
    }

    for (int i = 0; i < mFlowNearArray.size(); i++) {
        auto& flow = mFlowNearArray[i];
        flow.evfl_name = sFlowResNames[i];
        flow.idx = 0xFF;

        sead::FixedSafeString<128> path;
        path.format("EventFlow/%s", flow.evfl_name.cstr());
        ksys::res::LoadRequest req;
        req.mRequester = "AutoPlacementFlow";

        flow.handle.requestLoad(path, &req);
    }
}

bool AutoPlacementFlowMgr::resAreReady() {
    for (int i = 0; i < mFlowArray.size(); ++i) {
        if (!mFlowArray[i].load(i, mHeap))
            return false;
    }

    for (int i = 0; i < mFlowNearArray.size(); ++i) {
        if (!mFlowNearArray[i].load(i, mHeap))
            return false;
    }

    return true;
}

void AutoPlacementFlowMgr::nullsub_2157() {}

AutoPlacementFlowRes* AutoPlacementFlowMgr::getResource1(s32 idx) {
    if (idx <= 9)
        return &mFlowArray[idx];
    return nullptr;
}

AutoPlacementFlowRes* AutoPlacementFlowMgr::getResource2(s32 idx) {
    if (idx <= 6)
        return &mFlowNearArray[idx];
    return nullptr;
}

// NON_MATCHING: instruction scheduling and register allocation of the base pointer and element
// count selection; the loops and string comparison are otherwise identical.
AutoPlacementFlowRes* AutoPlacementFlowMgr::getFlow(const sead::SafeString& actor_name,
                                                    bool near_flow) {
    AutoPlacementFlowRes* flow =
        near_flow ? mFlowNearArray.getBufferPtr() : mFlowArray.getBufferPtr();
    s32 num = near_flow ? mFlowNearArray.size() : mFlowArray.size();

    for (s32 i = 0; i != num; ++i) {
        AutoPlacementFlowRes& res = flow[i];
        for (sead::SafeString& name : res.mNamePool.mNames) {
            if (name == actor_name)
                return &res;
        }
    }

    return nullptr;
}

}  // namespace uking
