#include "Game/Actor/Action/actionMessageSenderPlayerAreaInOut.h"

// The out-of-line MessageData::set() used to be defined here. It now lives next to
// MessageReceiverAreaInOut::receive() (which inlines it) so that the generated code matches the
// original, which emitted both in the same translation unit.
