#pragma once

#include <container/seadSafeArray.h>
#include <evfl/Action.h>
#include <evfl/Flowchart.h>
#include <evfl/Query.h>
#include <evfl/ResActor.h>
#include <evfl/ResEventFlowFile.h>
#include <evfl/ResFlowchart.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SignalFlowchartRootAI : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SignalFlowchartRootAI, ksys::act::ai::Ai)
public:
    explicit SignalFlowchartRootAI(const InitArg& arg);
    ~SignalFlowchartRootAI() override;

private:
    struct ActionEntry {
        SignalFlowchartRootAI* mAI;         // 0x00
        const evfl::ResAction* mResAction;  // 0x08
    };

    struct QueryEntry {
        SignalFlowchartRootAI* mAI;       // 0x00
        const evfl::ResQuery* mResQuery;  // 0x08
    };

    static void loadResource(sead::Heap* heap);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

    static void onEventAction(const evfl::ActionArg& arg, evfl::ActionDoneHandler done);
    static s32 onEventQuery(const evfl::QueryArg& arg);
    void handleEventAction(const evfl::ActionArg& arg, evfl::ActionDoneHandler done);

    // The binder callbacks return a 64-bit packed (failure << 8) | success result.
    static long bindActions(evfl::ActBinder& binder, SignalFlowchartRootAI& self);
    static long bindQueries(evfl::ActBinder& binder, SignalFlowchartRootAI& self);

    // map_unit_param at offset 0x38
    sead::SafeString mEventFlowName_m{};
    // map_unit_param at offset 0x48
    sead::SafeString mEventFlowEntryName_m{};

    evfl::ResEventFlowFile* mResEventFlowFile;  // 0x58
    const evfl::ResFlowchart* mFlowchart;       // 0x60

    evfl::FlowchartContext mFlowchartContext;  // 0x68

    sead::SafeArray<ActionEntry, 8> mActionHandlers;  // 0xf8
    s32 mNumActionHandlers = 0;                       // 0x178

    sead::SafeArray<QueryEntry, 32> mQueryHandlers;  // 0x180
    s32 mNumQueryHandlers = 0;                       // 0x380

    evfl::ActionDoneHandler mDoneHandler;  // 0x388

    bool mStarted = false;  // 0x3b8
    // 0x3b9 (unused: the constructor and enter_ zero it, but nothing reads it)
    bool _3b9 = false;
    bool mIsResourceOwner = false;  // 0x3ba
    s32 mSignalType = 0;            // 0x3bc
};
KSYS_CHECK_SIZE_NX150(SignalFlowchartRootAI, 0x3c0);

}  // namespace uking::ai
