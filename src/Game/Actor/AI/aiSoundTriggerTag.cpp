#include "Game/Actor/AI/aiSoundTriggerTag.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

SoundTriggerTag::SoundTriggerTag(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SoundTriggerTag::~SoundTriggerTag() = default;

bool SoundTriggerTag::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SoundTriggerTag::enter_(ksys::act::ai::InlineParamPack* params) {
    getStaticParam(&mAlways_s, "Always");

    if (*mAlways_s)
        changeToPlayState();
    else
        changeChild("待機", nullptr);
}

void SoundTriggerTag::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SoundTriggerTag::loadParams_() {
    getMapUnitParam(&mSoundDelay_m, "SoundDelay");
    getMapUnitParam(&mSound_m, "Sound");
    getMapUnitParam(&mSLinkInst_m, "SLinkInst");
}

// NON_MATCHING: pure codegen difference. This build sinks the setup of the two parameter key
// strings below the cstr() call of the corresponding member string, so the call is performed
// before the key's vtable pointer and string pointer are stored on the stack; the original keeps
// the key setup first. The calls, arguments and order of the parameter additions are identical.
void SoundTriggerTag::changeToPlayState() {
    ksys::act::ai::InlineParamPack params;
    params.addInt(*mSoundDelay_m, "SoundDelay", -1);
    params.addPointer(const_cast<char*>(mSound_m.cstr()), "Sound", ksys::AIDefParamType::String,
                      -1);
    params.addPointer(const_cast<char*>(mSLinkInst_m.cstr()), "SLinkInst",
                      ksys::AIDefParamType::String, -1);
    changeChild("再生", &params);
}

void SoundTriggerTag::calc_() {
    if (*mAlways_s)
        return;

    const bool is_basic_sig_on = getActor()->checkBasicSig();

    if (isCurrentChild("待機")) {
        // Only start playing on the frame the signal turns on.
        if (!mBasicSig && is_basic_sig_on)
            changeToPlayState();
    } else {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed())
            changeChild("待機", nullptr);
    }

    mBasicSig = is_basic_sig_on;
}

}  // namespace uking::ai
