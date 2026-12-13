#pragma once

#include "KingSystem/System/UI/euiLayoutEx.h"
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
    /// One of the "Pa_Image_XX" parts that shows a controller button icon. The icon is chosen
    /// through the TexPattern material animator and faded in with the GuideIn animator.
    struct Image {
        eui::LayoutEx* mLayout = nullptr;              // 0x00
        eui::Animator* mTexPatternAnimator = nullptr;  // 0x08
        eui::Animator* mGuideInAnimator = nullptr;     // 0x10
    };

    eui::LayoutEx* mLayout = nullptr;                    // 0x08
    eui::Animator* mSizeAnimator = nullptr;              // 0x10
    Image mImages[4];                                    // 0x18
    eui::LayoutEx* mAmiiboLayout = nullptr;              // 0x78
    eui::Animator* mAmiiboTypeAnimator = nullptr;        // 0x80
    eui::Animator* mAmiiboIllustTypeAnimator = nullptr;  // 0x88
};
KSYS_CHECK_SIZE_NX150(MessageTipsControl, 0x90);

}  // namespace ksys::ui
