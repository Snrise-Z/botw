#include "KingSystem/System/UI/uiMessageTipsControl.h"

namespace ksys::ui {

// NON_MATCHING: the original keeps its stack frame and calls the memset helper before returning,
// while the compiler here tail-calls the helper from the constructor. The vtable store and the
// zero-initialised region are identical.
MessageTipsControl::MessageTipsControl() : _8{} {}

MessageTipsControl::~MessageTipsControl() = default;

}  // namespace ksys::ui
