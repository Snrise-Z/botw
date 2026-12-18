#include "Game/AutoPlacement/AutoPlacementFlowMgr.h"
#include <container/seadBuffer.h>
#include <evfl/ResActor.h>
#include <heap/seadExpHeap.h>
#include <math/seadMathCalcCommon.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/AutoPlacement/AutoPlacement.h"
#include "Game/AutoPlacement/AutoPlacementMgr.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/System/UIGlue.h"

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

/// Ground material names reported by the raycast, in the order the flow scripts expect.
static const char* const sGroundMatNameTable[] = {
    "Soil",  "Stone", "Rock", "Sand", "Metal",     "Grass", "Ivy",       "Wood",
    "Water", "Snow",  "Ice",  "Lava", "HeavySand", "Bog",   "HeavySnow",
};

int apQueryGroundMat(const evfl::QueryArg& arg) {
    auto* flow = static_cast<AutoPlacementFlowRes*>(arg.actor_user_data);
    sead::SafeString mat = flow->placement->getActiveThing()->getCurrentGroundMat();

    for (s32 i = 0; i < 15; ++i) {
        if (mat == sGroundMatNameTable[i])
            return i;
    }
    return -1;
}

// NON_MATCHING: the manager singleton is loaded before the placement dereference
// instead of after it; the queried values and control flow are identical.
int apQueryTreeRate(const evfl::QueryArg& arg) {
    f32 rate;
    if (!arg.param_accessor.FindFloat(&rate, "Rate"))
        return -1;

    auto* flow = static_cast<AutoPlacementFlowRes*>(arg.actor_user_data);
    return rate <= queryStatisticsRateAtPos(flow->placement->getActiveThing()->getQueryVec(),
                                            AutoPlacementMgr::instance()->getForestDensityStats());
}

int apQueryPosHeight(const evfl::QueryArg& arg) {
    f32 height;
    if (!arg.param_accessor.FindFloat(&height, "Height"))
        return -1;

    auto* flow = static_cast<AutoPlacementFlowRes*>(arg.actor_user_data);
    return height <= flow->placement->getActiveThing()->getQueryVec().y;
}

// NON_MATCHING: the two depth comparisons are combined with a fused compare and a
// different conditional select; the returned values are identical.
int apQueryWaterDepth(const evfl::QueryArg& arg) {
    f32 depth;
    if (!arg.param_accessor.FindFloat(&depth, "Depth"))
        return -1;

    auto* flow = static_cast<AutoPlacementFlowRes*>(arg.actor_user_data);
    PlacementThing* thing = flow->placement->getActiveThing();
    const s32 under_water =
        depth < AutoPlacementMgr::instance()->queryWaterDepth(thing->getQueryVec());
    const s32 under_water2 = depth < thing->getWaterQuery();
    if (under_water & under_water2)
        return 1;
    if (under_water | under_water2)
        return -1;
    return 0;
}

// NON_MATCHING: the manager singleton is loaded before the placement dereference
// instead of after it; the queried values and control flow are identical.
int apQueryRouteDistance(const evfl::QueryArg& arg) {
    f32 distance;
    if (!arg.param_accessor.FindFloat(&distance, "Distance"))
        return -1;

    auto* flow = static_cast<AutoPlacementFlowRes*>(arg.actor_user_data);
    return distance <=
           queryStatisticsRateAtPos(flow->placement->getActiveThing()->getQueryVec(),
                                    AutoPlacementMgr::instance()->getRouteDistanceStats());
}

// NON_MATCHING: the comparison result is recomputed on the branch target instead of
// being kept across the conditional store; the returned value is identical.
int apQueryWaterSurface(const evfl::QueryArg& arg) {
    auto* flow = static_cast<AutoPlacementFlowRes*>(arg.actor_user_data);
    PlacementThing* thing = flow->placement->getActiveThing();

    const bool under_water = thing->getWaterQuery() > 0.0f;
    if (under_water)
        thing->setUnderwater(true);
    return under_water;
}

// NON_MATCHING: the state flag bit is read with a 32-bit load instead of a byte load
// because the original models it as a bitfield; the tested bit is the same.
int apQueryPlayerRideHorse(const evfl::QueryArg&) {
    auto* info = act::PlayerInfo::instance();
    if (info == nullptr)
        return -1;

    auto* player = info->getPlayer();
    if (player == nullptr)
        return -1;

    if (player->isRidingHorse())
        return 1;
    return (player->mStateFlags >> 17) & 1;
}

// NON_MATCHING: the key SafeString is reproduced as a standalone symbol instead of as a
// member of the shared query table, so it is addressed without the table base offset; the
// compared strings and the returned values are identical.
// The flow parameter that holds the eco area actor name.
static sead::SafeString sEcoAreaActorNameParam{"ActorName"};

int apQueryEcoAreaActorName(const evfl::QueryArg& arg) {
    ore::StringView actor_name;
    if (!arg.param_accessor.FindString(&actor_name, sEcoAreaActorNameParam.cstr()))
        return -1;

    sead::SafeString name;
    name = actor_name.data();
    auto* flow = static_cast<AutoPlacementFlowRes*>(arg.actor_user_data);
    return name == flow->unit_name;
}

// NON_MATCHING: the compiler merges the two null-character paths that return the same
// material index and reorders the string termination-assurance calls; the results are
// identical.
int apQueryWaterSubMat(const evfl::QueryArg& arg) {
    auto* flow = static_cast<AutoPlacementFlowRes*>(arg.actor_user_data);
    sead::SafeString mat = flow->placement->getActiveThing()->getCurrentWaterSubMat();

    if (mat == "Water")
        return 0;
    if (mat == "Water_Ice")
        return 1;
    if (mat == "Water_Hot")
        return 2;
    if (mat == "Water_Poison")
        return 3;
    return -1;
}

// NON_MATCHING: the temporary TStringViews and the SafeString argument are laid out at
// different stack offsets, changing the frame size; the queried values are identical.
int apQueryCheckGameData(const evfl::QueryArg& arg) {
    auto* mgr = ksys::gdt::Manager::instance();
    if (mgr == nullptr)
        return -1;

    ore::StringView label;
    if (!arg.param_accessor.FindString(&label, "Label"))
        return -1;

    bool value = false;
    mgr->getParam().get().getBool(&value, label.data());
    return value;
}

// NON_MATCHING: the pouch counter is read with a register-offset load and the operands
// of the comparison are swapped; the returned values are identical.
int apQueryCheckPouchItemCount(const evfl::QueryArg& arg) {
    s32 type;
    if (!arg.param_accessor.FindInt(&type, "Type"))
        return -1;

    s32 count;
    if (!arg.param_accessor.FindInt(&count, "Count"))
        return -1;

    switch (type) {
    case 0:
        return ui::PauseMenuDataMgr::instance()->getNumSmallSwords() >= count;
    case 1:
        return ui::PauseMenuDataMgr::instance()->getNumLargeSwords() >= count;
    case 2:
        return ui::PauseMenuDataMgr::instance()->getNumSpears() >= count;
    case 3:
        return ui::PauseMenuDataMgr::instance()->getNumBows() >= count;
    case 4:
        return ui::PauseMenuDataMgr::instance()->getNumShields() >= count;
    default:
        return -1;
    }
}

// NON_MATCHING: the stack frame and saved registers are laid out differently; the
// queried values and control flow are identical.
int apQueryCheckPouchItemCountFromActor(const evfl::QueryArg& arg) {
    ore::StringView actor;
    if (!arg.param_accessor.FindString(&actor, "Actor"))
        return -1;

    s32 count;
    if (!arg.param_accessor.FindInt(&count, "Count"))
        return -1;

    sead::SafeString name;
    name = actor.data();
    return ksys::ui::getItemValue(name) >= count;
}

// NON_MATCHING: the manager singleton is loaded before the placement dereference
// instead of after it; the queried values and control flow are identical.
int apQueryWaterDistance(const evfl::QueryArg& arg) {
    f32 distance;
    if (!arg.param_accessor.FindFloat(&distance, "Distance"))
        return -1;

    auto* flow = static_cast<AutoPlacementFlowRes*>(arg.actor_user_data);
    return distance <= AutoPlacementMgr::instance()->queryWaterDistance(
                           flow->placement->getActiveThing()->getQueryVec());
}

int apQueryUnknown(const evfl::QueryArg&) {
    return 0;
}

void getFieldGridIndexFromPos(s32* out_x, s32* out_y, const sead::Vector3f* pos) {
    *out_x = sead::Mathi::clamp(static_cast<s32>((pos->x + 5000.0f) / 200.0f), 0, 49);
    *out_y = sead::Mathi::clamp(static_cast<s32>((pos->z + 4000.0f) / 200.0f), 0, 39);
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
