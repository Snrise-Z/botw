#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiClassDef.h"
#include "KingSystem/Resource/Actor/resResourceAIProgram.h"
#include "KingSystem/Utils/InitTimeInfo.h"

namespace ksys::act::ai {

RootAi::RootAi(const InitArg& arg) : Ai(arg) {
    mBehaviorsByStopAndCalcTiming[0].fill({});
    mBehaviorsByStopAndCalcTiming[1].fill({});
}

RootAi::~RootAi() {
    mQueries.finalize();
    mBehaviors.finalize();
    mAis.finalize();
    mActions.finalize();
    if (mActionContextMgr)
        delete mActionContextMgr;
}

RootAi::ActionContextMgr::ActionContextMgr() = default;

RootAi::ActionContextMgr::~ActionContextMgr() = default;

bool RootAi::loadMapUnitParams(const AIDef& def, sead::Heap* heap) {
    return mMapUnitParams.load(*mActor, def, heap, AIDefInstParamKind::MapUnit);
}

bool RootAi::loadAITreeParams(const AIDef& def, sead::Heap* heap) {
    return mAiTreeParams.load(*mActor, def, heap, AIDefInstParamKind::AITree);
}

bool RootAi::isActorDeletedOrDeleting() const {
    return mActor->isDeletedOrDeleting();
}

bool RootAi::isChildIdx0() const {
    return mChildIdx == 0;
}

bool RootAi::getMapUnitParam(sead::SafeString* value, const sead::SafeString& key) const {
    sead::SafeString out;
    if (mMapUnitParams.getString(&out, key)) {
        *value = out.cstr();
        return true;
    }
    *value = sead::SafeString::cEmptyString;
    return false;
}

bool RootAi::getMapUnitParam(const s32** value, const sead::SafeString& key) const {
    auto* ptr =
        static_cast<int*>(mMapUnitParams.getAITreeVariablePointer(key, AIDefParamType::Int));
    static const s32 sDefault{};
    *value = ptr ? ptr : &sDefault;
    return ptr != nullptr;
}

bool RootAi::getMapUnitParam(const f32** value, const sead::SafeString& key) const {
    auto* ptr =
        static_cast<f32*>(mMapUnitParams.getAITreeVariablePointer(key, AIDefParamType::Float));
    static const f32 sDefault{};
    *value = ptr ? ptr : &sDefault;
    return ptr != nullptr;
}

bool RootAi::getMapUnitParam(const sead::Vector3f** value, const sead::SafeString& key) const {
    auto* ptr = static_cast<sead::Vector3f*>(
        mMapUnitParams.getAITreeVariablePointer(key, AIDefParamType::Vec3));
    *value = ptr ? ptr : &sead::Vector3f::zero;
    return ptr != nullptr;
}

bool RootAi::getMapUnitParam(const bool** value, const sead::SafeString& key) const {
    auto* ptr =
        static_cast<bool*>(mMapUnitParams.getAITreeVariablePointer(key, AIDefParamType::Bool));
    static const bool sDefault{};
    *value = ptr ? ptr : &sDefault;
    return ptr != nullptr;
}

namespace {
sead::FixedSafeString<64> sDefaultString;

struct Vec3Wrapper {
    util::InitTimeInfoEx init_time_info_ex;
    sead::Vector3f sDefaultVec3{0, 0, 0};
};
Vec3Wrapper sDefaultAITreeVariables;
}  // namespace

bool RootAi::getAITreeVariable(sead::SafeString** value, const sead::SafeString& key) const {
    auto* ptr = static_cast<sead::SafeString*>(
        mAiTreeParams.getAITreeVariablePointer(key, AIDefParamType::String));
    *value = ptr ? ptr : &sDefaultString;
    return ptr != nullptr;
}

bool RootAi::getAITreeVariable(s32** value, const sead::SafeString& key) const {
    auto* ptr = static_cast<s32*>(mAiTreeParams.getAITreeVariablePointer(key, AIDefParamType::Int));
    static s32 sDefault{};
    *value = ptr ? ptr : &sDefault;
    return ptr != nullptr;
}

bool RootAi::getAITreeVariable(f32** value, const sead::SafeString& key) const {
    auto* ptr =
        static_cast<f32*>(mAiTreeParams.getAITreeVariablePointer(key, AIDefParamType::Float));
    static f32 sDefault{};
    *value = ptr ? ptr : &sDefault;
    return ptr != nullptr;
}

bool RootAi::getAITreeVariable(sead::Vector3f** value, const sead::SafeString& key) const {
    auto* ptr = static_cast<sead::Vector3f*>(
        mAiTreeParams.getAITreeVariablePointer(key, AIDefParamType::Vec3));
    *value = ptr ? ptr : &sDefaultAITreeVariables.sDefaultVec3;
    return ptr != nullptr;
}

bool RootAi::getAITreeVariable(bool** value, const sead::SafeString& key) const {
    auto* ptr =
        static_cast<bool*>(mAiTreeParams.getAITreeVariablePointer(key, AIDefParamType::Bool));
    static bool sDefault{};
    *value = ptr ? ptr : &sDefault;
    return ptr != nullptr;
}

bool RootAi::getAITreeVariable(void** value, const sead::SafeString& key) const {
    auto* ptr = static_cast<void**>(
        mAiTreeParams.getAITreeVariablePointer(key, AIDefParamType::AITreeVariablePointer));
    static void* sDefault{};
    *value = ptr ? ptr : &sDefault;
    return ptr != nullptr;
}

bool RootAi::getAITreeVariable(u32** value, const sead::SafeString& key) const {
    auto* ptr =
        static_cast<u32*>(mAiTreeParams.getAITreeVariablePointer(key, AIDefParamType::UInt));
    static u32 sDefault{};
    *value = ptr ? ptr : &sDefault;
    return ptr != nullptr;
}

bool RootAi::getAITreeVariable2(sead::Vector3f** value, const sead::SafeString& key) const {
    return getAITreeVariable(value, key);
}

bool RootAi::getAITreeVariable2(bool** value, const sead::SafeString& key) const {
    return getAITreeVariable(value, key);
}

bool RootAi::init_(sead::Heap*) {
    return false;
}

void RootAi::enter_(InlineParamPack*) {
    mRootAiFlags.makeAllZero();
    mPrevRootAiFlags.makeAllZero();

    if (mI == 1) {
        if (isNPCProfile(mActor)) {
            changeChild(1, nullptr);
            mRootAiFlags.setDirect(mRootAiFlags.getDirect() | 0x40);
        } else {
            changeChild(0u, nullptr);
        }
    } else {
        changeChild(1, nullptr);
    }

    if (mActor->mChemical)
        initChemical();

    mI = 5;
}

void RootAi::leave_() {
    if (mDynamicParamBehaviors) {
        for (auto* behavior = mDynamicParamBehaviors; behavior;
             behavior = behavior->leaveIfPending()) {
        }

        for (auto* behavior = mDynamicParamBehaviors; behavior;) {
            auto* next = behavior->enterIfPending();
            behavior->mNextDynamicParams = nullptr;
            behavior = next;
        }
    }

    mDynamicParamBehaviors = nullptr;
    if (mI == 5)
        mI = 0;
}

void RootAi::setBehavior(Behavior* behavior) {
    behavior->set(&mBehaviorsByStopAndCalcTiming[behavior->isNoStop()][behavior->getCalcTiming()],
                  &mDynamicParamBehaviors);
}

void RootAi::resetBehavior(Behavior* behavior) {
    behavior->reset(&mBehaviorsByStopAndCalcTiming[behavior->isNoStop()][behavior->getCalcTiming()],
                    &mDynamicParamBehaviors);
}

void RootAi::onActorPreDelete1() {
    if (mPreDeleteDone)
        return;

    mActions.onPreDelete();
    mAis.onPreDelete();
    mBehaviors.onPreDelete();
    mQueries.onPreDelete();
    mPreDeleteDone = 1;
}

bool RootAi::cleanUp() {
    bool ok = mActions.updateForPreDelete();
    ok &= mAis.updateForPreDelete();
    ok &= mBehaviors.updateForPreDelete();
    ok &= mQueries.updateForPreDelete();
    return !ok;
}

bool RootAi::stubbedRet0() {
    return false;
}

static const char* sDefaultAiNames[] = {"DemoRootAI", "Root"};

const char* getDefaultAiName(s32 root_idx) {
    if (root_idx >= 2)
        return "";
    return sDefaultAiNames[root_idx];
}

const char* getDefaultActionName(s32) {
    return "";
}

// NON_MATCHING: only codegen differences: the original compiler coalesces the four adjacent AIDef
// flag fields into a single word store (we emit separate byte stores), keeps different temporaries
// for the child index search, and omits some redundant sign checks; the logic is identical.
bool RootAi::createAiClass(InstParamPack::Buffer* params, sead::Heap* heap) {
    mActionContextMgr = new (heap) ActionContextMgr();

    auto* actor = mActor;

    AIDef map_unit_def;
    map_unit_def.num_params = 0;
    map_unit_def.calc_timing = CalcTiming::AIAfter;
    map_unit_def.no_stop = false;
    map_unit_def.trigger_action = false;
    map_unit_def.dynamic_param_child = false;
    map_unit_def.from_creation_params = true;

    AIDef ai_tree_def;
    ai_tree_def.num_params = 0;
    ai_tree_def.calc_timing = CalcTiming::AIAfter;
    ai_tree_def.no_stop = false;
    ai_tree_def.trigger_action = false;
    ai_tree_def.dynamic_param_child = false;
    ai_tree_def.from_creation_params = true;

    s32 count = 0;
    loadActorParamsIntoClassDef(actor, &map_unit_def, &ai_tree_def, &count, &mI, params);
    mAt = static_cast<s16>(count);

    if (!mMapUnitParams.load(*actor, map_unit_def, heap, AIDefInstParamKind::MapUnit))
        return false;

    if (!mAiTreeParams.load(*actor, ai_tree_def, heap, AIDefInstParamKind::AITree))
        return false;

    auto* aiprog = actor->getParam()->getRes().mAIProgram;
    const s32 num_ais = aiprog->getAIs().size();

    u16 indices_data[2];
    indices_data[0] = static_cast<u16>(num_ais);

    const sead::SafeString default_name(getDefaultAiName(1));

    s32 root_idx = -1;
    for (s32 i = 0; i < num_ais; ++i) {
        if (default_name == aiprog->getAIs()[i].mName) {
            root_idx = i;
            break;
        }
    }

    if (root_idx < 0) {
        const s32 num_actions = aiprog->getActions().size();
        for (s32 i = 0; i < num_actions; ++i) {
            if (default_name == aiprog->getActions()[i].mName) {
                root_idx = num_ais + i + 1;
                break;
            }
        }
    }

    if (root_idx < 0)
        return false;

    indices_data[1] = static_cast<u16>(root_idx);
    sead::Buffer<u16> indices(2, indices_data);

    if (!mActions.init(actor, heap))
        return false;
    if (!mAis.init(actor, heap))
        return false;
    if (!mBehaviors.init(actor, heap))
        return false;
    if (!mQueries.init(actor, heap))
        return false;

    return initChildren_(2, sDefaultAiNames, indices, heap);
}

// NON_MATCHING: only codegen differences: the compiler uses a different stack frame layout (the
// temporary Entry object is placed 8 bytes higher) and a different register assignment for the two
// string literals; the logic is identical.
bool loadActorParamsIntoClassDef(Actor*, AIDef* map_unit_def, AIDef* ai_tree_def, s32* count,
                                 u32* i, InstParamPack::Buffer* params) {
    if (!params)
        return true;

    if (params->getNumParams() < 1)
        return true;

    s32 position = 0;
    bool is_tree = false;
    for (s32 n = 0; n < params->getNumParams(); ++n) {
        InstParamPack::Entry entry;
        if (!params->pop(&position, &entry))
            return false;

        if (entry.key[0] == '@') {
            if (sead::SafeString("@MA") == entry.key) {
                *count = entry.data.i;
                continue;
            }
            if (sead::SafeString("@I") == entry.key) {
                *i = entry.data.i;
            }
            continue;
        }

        if (ActorCreator::isAITreeParam(entry)) {
            is_tree = true;
            continue;
        }

        AIDef* def = is_tree ? ai_tree_def : map_unit_def;
        const s32 idx = def->num_params;
        def->param_names[idx] = entry.key;
        switch (entry.type) {
        case InstParamPack::EntryType::Int:
            def->param_types[idx] = AIDefParamType::Int;
            def->param_values[idx].i = entry.data.i;
            break;
        case InstParamPack::EntryType::UInt:
            def->param_types[idx] = AIDefParamType::UInt;
            def->param_values[idx].u = entry.data.type1;
            break;
        case InstParamPack::EntryType::Float:
            def->param_types[idx] = AIDefParamType::Float;
            def->param_values[idx].f = entry.data.f;
            break;
        case InstParamPack::EntryType::Bool:
            def->param_types[idx] = AIDefParamType::Bool;
            def->param_values[idx].b = entry.data.b;
            break;
        case InstParamPack::EntryType::Vec3:
            def->param_types[idx] = AIDefParamType::Vec3;
            def->param_values[idx].vec3 = entry.data.vec3;
            break;
        case InstParamPack::EntryType::String:
            def->param_types[idx] = AIDefParamType::String;
            def->param_values[idx].str = entry.data.str;
            break;
        default:
            return false;
        }
        is_tree = false;
        ++def->num_params;
    }

    return true;
}

// NON_MATCHING: only codegen differences: the compiler uses a different stack frame layout (the
// temporary Entry object is placed 8 bytes higher); the logic and the jump table are identical.
s32 getExtraHeapSizeForParams(InstParamPack::Buffer* params) {
    s32 size = 0;
    if (!params)
        return 0;

    if (params->getNumParams() < 1)
        return 0;

    s32 position = 0;
    for (s32 n = 0; n < params->getNumParams(); ++n) {
        InstParamPack::Entry entry;
        if (!params->pop(&position, &entry))
            return size;

        if (entry.key[0] != '@' && !ActorCreator::isAITreeParam(entry)) {
            switch (entry.type) {
            case InstParamPack::EntryType::Int:
                size += 0x2c;
                break;
            case InstParamPack::EntryType::UInt:
                size += 0x2c;
                break;
            case InstParamPack::EntryType::Float:
                size += 0x2c;
                break;
            case InstParamPack::EntryType::Bool:
                size += 0x2c;
                break;
            case InstParamPack::EntryType::Vec3:
                size += 0x34;
                break;
            case InstParamPack::EntryType::String:
                size += 0x90;
                break;
            default:
                break;
            }
        }
    }

    return size;
}

}  // namespace ksys::act::ai
