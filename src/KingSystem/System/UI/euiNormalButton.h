#pragma once

#include "KingSystem/System/UI/euiAnimButton.h"
#include "KingSystem/Utils/Types.h"

namespace eui {

class LayoutEx;

/// A plain animated button.
class NormalButton : public AnimButton {
public:
    NormalButton() = default;
    NormalButton(const NormalButton& other, LayoutEx* layout, sead::Heap* heap);
    ~NormalButton() override;

    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(AnimButton)
};
KSYS_CHECK_SIZE_NX150(NormalButton, 0x68);

}  // namespace eui
