#include "Game/Actor/AI/aiGiantRoamSelect.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapRail.h"

namespace uking::ai {

GiantRoamSelect::GiantRoamSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GiantRoamSelect::~GiantRoamSelect() = default;

bool GiantRoamSelect::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild() && getCurrentChild()->isFailed();
}

bool GiantRoamSelect::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return getCurrentChild() && getCurrentChild()->isFinished();
}

bool GiantRoamSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The two changeChild branches are laid out in the
// opposite block order and the conditional branch is therefore inverted, but every evaluated value
// and both target children are identical.
void GiantRoamSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* map_object = mActor->getMapObject();
    if (map_object != nullptr && map_object->getRails_0() != nullptr &&
        *static_cast<ksys::map::Rail**>(map_object->getRails_0()) != nullptr) {
        changeChild("レール移動", params);
    } else if (*mGiantRoamType_m == 1) {
        changeChild("徘徊", params);
    } else {
        changeChild("待機", params);
    }
}

void GiantRoamSelect::calc_() {}

void GiantRoamSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GiantRoamSelect::loadParams_() {
    getMapUnitParam(&mGiantRoamType_m, "GiantRoamType");
}

}  // namespace uking::ai
