#pragma once

#include <nn/ui2d/ui2d_Picture.h>
#include "KingSystem/Utils/Types.h"

namespace eui {

/// Extended picture with the pane interface used by the dynamic-capture filters.
class PictureEx : public nn::ui2d::Picture {
public:
    PictureEx(const nn::ui2d::ResPicture* res, const nn::ui2d::ResPicture* res2,
              const nn::ui2d::BuildArgSet& args);
    PictureEx(const PictureEx& other);
    ~PictureEx() override;

    NN_RUNTIME_TYPEINFO(nn::ui2d::Picture)
};
KSYS_CHECK_SIZE_NX150(PictureEx, 0x108);

}  // namespace eui
