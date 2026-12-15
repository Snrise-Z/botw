#include "Game/Actor/AI/aiShutterFence.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

ShutterFence::ShutterFence(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ShutterFence::~ShutterFence() {
    // The empty statement is needed for the out-of-line destructor to be emitted like the
    // original instead of being folded into a thunk that skips the vtable update.
    ;
}

bool ShutterFence::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ShutterFence::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;

    if (!mASKeyName_Off_s.isEmpty())
        changeAS(mASKeyName_Off_s.cstr(), false, 0, 0);

    if (actor->checkBasicSig())
        changeChild("プリオープン", nullptr);
    else
        changeChild("クローズ待機", nullptr);
}

// NON_MATCHING: pure codegen difference. The compiler keeps the vtable address of the string
// temporaries live in an extra callee-saved register instead of recomputing it and assigns the
// current child and basic signal pointers to different registers; the state machine and all calls
// are identical.
void ShutterFence::calc_() {
    auto* actor = mActor;
    auto* child = getCurrentChild();

    // Waiting to close: open the fence once the basic signal is on.
    if (isCurrentChild("クローズ待機")) {
        if ((child->isChangeable() || child->isFinished()) && actor->checkBasicSig()) {
            if (!mASKeyName_On_s.isEmpty())
                changeAS(mASKeyName_On_s.cstr(), true, 0, 0);
            changeChild("オープン", nullptr);
            return;
        }
    }

    // Waiting to open: close the fence again once the basic signal is off.
    if (isCurrentChild("オープン待機")) {
        if (child->isChangeable() || child->isFinished()) {
            if (!actor->checkBasicSig()) {
                if (!mASKeyName_On_s.isEmpty())
                    changeAS(mASKeyName_On_s.cstr(), true, 0, 0);
                changeChild("クローズ", nullptr);
                return;
            }
        }
    }

    // The fence finished closing: notify the linked actors and wait.
    if (isCurrentChild("クローズ")) {
        if (child->isFinished()) {
            actor->emitBasicSigOffMessage();
            changeChild("クローズ待機", nullptr);
            return;
        }
    }

    // The fence finished pre-opening or opening: notify the linked actors and wait.
    if (isCurrentChild("プリオープン") || isCurrentChild("オープン")) {
        if (child->isFinished()) {
            actor->emitBasicSigOnMessage();
            changeChild("オープン待機", nullptr);
        }
    }
}

void ShutterFence::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ShutterFence::loadParams_() {
    getStaticParam(&mASKeyName_On_s, "ASKeyName_On");
    getStaticParam(&mASKeyName_Off_s, "ASKeyName_Off");
}

}  // namespace uking::ai
