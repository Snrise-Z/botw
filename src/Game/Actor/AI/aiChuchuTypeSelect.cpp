#include "Game/Actor/AI/aiChuchuTypeSelect.h"

#include "Game/Actor/actActorUtil.h"

namespace uking::ai {

ChuchuTypeSelect::ChuchuTypeSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ChuchuTypeSelect::~ChuchuTypeSelect() = default;

bool ChuchuTypeSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ChuchuTypeSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    switch (uking::act::getGParamChemicalType(mActor)) {
    case 1:
        changeChild("ファイア", params);
        break;
    case 2:
        changeChild("エレキ", params);
        break;
    case 3:
        changeChild("アイス", params);
        break;
    default:
        changeChild("ノーマル", params);
        break;
    }
}

// Selection happens only on entry. Ai::calc() still updates the current child.
void ChuchuTypeSelect::calc_() {}

bool ChuchuTypeSelect::isFailed() const {
    return ksys::act::ai::Ai::isFailed() || getCurrentChild()->isFailed();
}

bool ChuchuTypeSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

void ChuchuTypeSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ChuchuTypeSelect::loadParams_() {}

}  // namespace uking::ai
