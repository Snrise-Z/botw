#include "Game/Actor/AI/behaviorOctarockHideForm.h"

namespace uking::behavior {

OctarockHideForm::OctarockHideForm(const InitArg& arg) : Behavior(arg) {}

OctarockHideForm::~OctarockHideForm() = default;

void OctarockHideForm::loadParams() {
    getAITreeVariable(&mOctarockFormChangeUnit_a, "OctarockFormChangeUnit");
}

}  // namespace uking::behavior
