#include "Game/Actor/AI/aiSwitchTorch.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::ai {

namespace {

/// Material attribute bit of torches that use the second element state (state 1).
constexpr u32 cSecondElementStateAttr = 1u << 21;
/// mFlags bit that setElementState sets when the element was turned on in the second element
/// state. Those elements only count as burning once this bit is also set.
constexpr u32 cSecondElementStateFlag = 1u << 20;
/// mFlags bit that selects which gimmick success signal is emitted.
constexpr u32 cGimmickSuccessFlag = 1u << 22;

/// Returns the element state that turns the torch's element on: the second element state is
/// used when the material has the corresponding attribute bit set.
s32 getElementState(const ksys::act::Chemical& chemical) {
    return (chemical.mMaterial->attribute.ref() & cSecondElementStateAttr) ? 1 : 0;
}

}  // namespace

SwitchTorch::SwitchTorch(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SwitchTorch::~SwitchTorch() = default;

bool SwitchTorch::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SwitchTorch::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    auto* chemical = actor->getChemicalStuff();

    if (*mSwitchTorchSpType_m == 1) {
        // This torch type starts out with its element extinguished.
        if (chemical)
            chemical->resetElementState();
        changeChild("オフ");
        return;
    }

    if (actor->checkLinkBasicSig() || actor->isWaitRevivalForUsed()) {
        if (chemical)
            chemical->setElementState(getElementState(*chemical), 2, false, true, false);
        changeChild("オン");
    } else {
        changeChild("オフ");
    }
}

// NON_MATCHING: pure codegen differences. The original combines the "element state is 2" and
// "switch type is 2" comparisons into a single conditional comparison rather than branching on
// the first one, narrows two of the bit reads out of the element flags to different widths than
// our build does, and materialises the address of mSwitchTorchSpType_m once instead of using
// the offset from this. The logic and the stored values are identical.
void SwitchTorch::calc_() {
    auto* actor = mActor;
    auto* child = getCurrentChild();
    auto* chemical = actor->getChemicalStuff();

    bool is_on = false;
    if (chemical) {
        // The element counts as burning when it is ignited; torches that use the second element
        // state also require the corresponding flag to be set.
        if (chemical->mMaterial->attribute.ref() & cSecondElementStateAttr) {
            is_on = chemical->mElementState == ksys::act::ElementState::Burning &&
                    (chemical->mFlags & cSecondElementStateFlag) != 0;
            // Switch type 2 is kept burning: the element is turned back on when it is not lit.
            if (!is_on && *mSwitchTorchSpType_m == 2)
                chemical->setElementState(1, 2, false, true, false);
        } else {
            is_on = chemical->mElementState == ksys::act::ElementState::Burning;
            if (!is_on && *mSwitchTorchSpType_m == 2)
                chemical->setElementState(0, 2, false, true, false);
        }

        if (*mSwitchTorchSpType_m == 3) {
            const bool success_signal = actor->checkLinkGimmickSuccessSignal();
            if (chemical->mFlags & cGimmickSuccessFlag) {
                if (!success_signal)
                    actor->emitGimmickSuccessSignal_1();
            } else if (success_signal) {
                actor->emitGimmickSuccessSignal_0();
            }
        }
    }

    if (isCurrentChild("オフ待機") && child->isChangeable() && is_on) {
        changeChild("オン");
        return;
    }
    if (isCurrentChild("オン待機") && child->isChangeable() && !is_on) {
        changeChild("オフ");
        return;
    }
    if (isCurrentChild("オフ") && child->isFinished()) {
        changeChild("オフ待機");
        return;
    }
    if (isCurrentChild("オン") && child->isFinished())
        changeChild("オン待機");
}

void SwitchTorch::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SwitchTorch::loadParams_() {
    getMapUnitParam(&mSwitchTorchSpType_m, "SwitchTorchSpType");
}

}  // namespace uking::ai
