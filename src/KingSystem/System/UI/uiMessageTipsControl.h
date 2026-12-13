#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

// Declaration for the (not yet decompiled) animated controller-guide widget that the message
// tips screens build from layout parts. Only its constructor and destructor are defined here;
// the rest of its methods have not been decompiled yet.

namespace ksys::ui {

class MessageTipsControl {
public:
    MessageTipsControl();
    virtual ~MessageTipsControl();

private:
    u8 _8[0x88];  // 0x08
};
KSYS_CHECK_SIZE_NX150(MessageTipsControl, 0x90);

}  // namespace ksys::ui
