#include "Game/Actor/AI/aiChemicalStayObjectRoot.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::ai {

ChemicalStayObjectRoot::ChemicalStayObjectRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ChemicalStayObjectRoot::~ChemicalStayObjectRoot() = default;

bool ChemicalStayObjectRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ChemicalStayObjectRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("通常", nullptr);
}

// NON_MATCHING: The logic is identical; only instruction selection differs. The original tests
// attribute bit 15 through a byte-wide load and a branch, while our build keeps a word-wide load
// and selects between the two results, and it clears bit 0 with the byte-wide form of the mask
// instead of the word-wide form of the same mask.
void ChemicalStayObjectRoot::calc_() {
    if (!isCurrentChild("通常"))
        return;

    if (getCurrentChild()->isFinished())
        changeChild("自然消滅", nullptr);

    if (*mIsCheckDelete_s && shouldForceVanishMaybe())
        changeChild("強制消滅", nullptr);

    if (auto* chemical = mActor->getChemicalStuff()) {
        // Bit 0 records whether the element state is Burning.
        if (chemical->mElementState != ksys::act::ElementState::Burning)
            mElementStates &= ~1;
        else
            mElementStates |= 1;

        // Bit 1 records whether the element's material has attribute bit 15 set.
        if (!(chemical->mMaterial->attribute.ref() & 0x8000))
            mElementStates &= ~2;
        else
            mElementStates |= 2;
    }
}

bool ChemicalStayObjectRoot::shouldForceVanishMaybe() {
    auto* chemical = mActor->getChemicalStuff();
    if (!chemical)
        return false;

    if (mElementStates & 1)
        return (chemical->mVanishFlags >> 1) & 1;

    if (mElementStates & 2)
        return (chemical->mStatusFlags >> 2) & 1;

    return false;
}

void ChemicalStayObjectRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ChemicalStayObjectRoot::loadParams_() {
    getStaticParam(&mIsCheckDelete_s, "IsCheckDelete");
}

}  // namespace uking::ai
