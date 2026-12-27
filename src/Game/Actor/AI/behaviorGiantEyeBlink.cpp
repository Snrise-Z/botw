#include "Game/Actor/AI/behaviorGiantEyeBlink.h"

namespace uking::behavior {

GiantEyeBlink::GiantEyeBlink(const InitArg& arg) : EyeBlink(arg) {}

GiantEyeBlink::~GiantEyeBlink() = default;

void GiantEyeBlink::calc() {
    EyeBlink::calc();
}

void GiantEyeBlink::leave() {
    EyeBlink::leave();
}

void GiantEyeBlink::loadParams() {
    EyeBlink::loadParams();
}

}  // namespace uking::behavior
