#include "Game/Actor/AI/aiCreateCarryActor.h"

namespace uking::ai {

CreateCarryActor::CreateCarryActor(const InitArg& arg) : CreateActor(arg) {}

CreateCarryActor::~CreateCarryActor() {
    // Explicitly destroying the string member keeps this destructor non-trivial so that clang
    // emits the class vtable pointer store that the original destructor performs.
    mCarryActorName_m.~SafeStringBase();
}

bool CreateCarryActor::init_(sead::Heap* heap) {
    return CreateActor::init_(heap);
}

void CreateCarryActor::enter_(ksys::act::ai::InlineParamPack* params) {
    CreateActor::enter_(params);
}

void CreateCarryActor::leave_() {
    CreateActor::leave_();
}

void CreateCarryActor::calc_() {
    CreateActor::calc_();
}

sead::SafeString* CreateCarryActor::getActorName() {
    if (mCarryActorName_m.isEmpty())
        return &mActorName_s;
    return &mCarryActorName_m;
}

void CreateCarryActor::loadParams_() {
    CreateActor::loadParams_();
    getMapUnitParam(&mCarryActorName_m, "CarryActorName");
}

}  // namespace uking::ai
