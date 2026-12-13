#include "KingSystem/Framework/frmSeadController.h"
#include <controller/seadControllerMgr.h>
#include "KingSystem/Framework/frmController.h"

namespace ksys::frm {

SeadController* SeadController::sInstance = nullptr;

// NON_MATCHING: the port argument is copied with a narrower operand width, and two adjacent
// zero stores are not folded into a single wider store.
SeadController::SeadController(s32 port)
    : sead::Controller(sead::ControllerMgr::instance()), mPort(port) {
    mTreeNode.value() = this;
    mFlags |= 0x13;

    if (auto* controller = ksys::frm::Controller::instance())
        controller->addSeadController(this);
}

SeadController::~SeadController() {
    if (mTreeNode.parent())
        mTreeNode.detachSubTree();

    for (auto* node = mTreeNode.child(); node; node = node->next())
        node->detachSubTree();

    if (mListNode.isLinked() && ksys::frm::Controller::instance())
        ksys::frm::Controller::instance()->removeSeadController(this);
}

sead::SafeString SeadController::getName() const {
    return sead::SafeString::cEmptyString;
}

void SeadController::calcInput() {}

bool SeadController::isEnabled() const {
    return true;
}

void SeadController::resetFlag0() {
    mFlags &= ~1u;
}

SeadController* SeadController::getInstance() {
    return sInstance;
}

void SeadController::setInstance(SeadController* instance) {
    sInstance = instance;
}

}  // namespace ksys::frm
