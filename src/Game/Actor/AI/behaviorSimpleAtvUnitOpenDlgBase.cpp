#include "Game/Actor/AI/behaviorSimpleAtvUnitOpenDlgBase.h"

namespace uking::behavior {

SimpleAtvUnitOpenDlgBase::SimpleAtvUnitOpenDlgBase(const InitArg& arg)
    : SimpleAtvUnitOpenSimpleDialog(arg) {}

void SimpleAtvUnitOpenDlgBase::leave() {
    SimpleAtvUnitOpenSimpleDialog::leave();
}

void SimpleAtvUnitOpenDlgBase::loadParams() {
    SimpleAtvUnitOpenSimpleDialog::loadParams();
}

s32 SimpleAtvUnitOpenDlgBase::getMessageCount() {
    return 1;
}

s32 SimpleAtvUnitOpenDlgBase::getMessageMask() {
    return 1;
}

}  // namespace uking::behavior
