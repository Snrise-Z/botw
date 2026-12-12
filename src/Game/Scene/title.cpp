#include "Game/Scene/title.h"

#include "KingSystem/Utils/Types.h"

namespace uking {

KSYS_CHECK_SIZE_NX150(ksys::frm::StateMachineBase<Title>, 0x58);
KSYS_CHECK_SIZE_NX150(ksys::frm::StateMachine<Title>, 0x58);
KSYS_CHECK_SIZE_NX150(Title::StateMachine, 0x60);

Title::StateMachine::~StateMachine() {}

}  // namespace uking
