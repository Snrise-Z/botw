#pragma once

#include "KingSystem/Graphics/DrawMethodList.h"

namespace ksys {

/// A DrawMethodList whose storage can hold N draw methods; the storage follows the list.
template <int N>
class FixedDrawMethodList : public DrawMethodList {
public:
    ~FixedDrawMethodList() override = default;

    agl::lyr::DrawMethod* getStorage() { return reinterpret_cast<agl::lyr::DrawMethod*>(mStorage); }

private:
    u8 mStorage[N * sizeof(agl::lyr::DrawMethod)];  // 0x28
};

}  // namespace ksys
