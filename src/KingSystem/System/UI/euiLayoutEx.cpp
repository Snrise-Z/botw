#include "KingSystem/System/UI/euiLayoutEx.h"

namespace eui {

Animator* LayoutEx::createAnimatorAuto(const char* name, bool make_active) {
    return tryCreateAnimatorAuto(name, make_active);
}

Animator* LayoutEx::tryCreateAnimatorAutoWithWarning(const char* name, bool make_active) {
    return tryCreateAnimatorAuto(name, make_active);
}

LayoutEx::~LayoutEx() {}

}  // namespace eui
