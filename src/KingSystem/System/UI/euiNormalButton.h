#pragma once

#include "KingSystem/System/UI/euiAnimButton.h"
#include "KingSystem/Utils/Types.h"

namespace eui {

/// A plain animated button.
class NormalButton : public AnimButton {
public:
    ~NormalButton() override;

    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(AnimButton)
};
KSYS_CHECK_SIZE_NX150(NormalButton, 0x68);

}  // namespace eui
