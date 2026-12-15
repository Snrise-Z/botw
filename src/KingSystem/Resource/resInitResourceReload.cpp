#include "KingSystem/Resource/resInitResourceReload.h"

namespace ksys::res {

// NON_MATCHING: identical control flow and results; clang materialises one extra address
// computation for the _9cf0/_9cf8 stores instead of using a register-offset store, so the function
// is one instruction longer.
InitResourceReload::InitResourceReload() {
    _9cf0 = _9d00;

    for (u32 i = 0; i < 0xff; ++i)
        _9d00[i].mNext = &_9d00[i + 1];
    _9d00[0xff].mNext = nullptr;

    _9cf8 = _9d00;
    _9ce0.setBuffer(0x100, _13500);

    _13d04 = 0;
    _13d08 = 1;
    _13d00 = 0;
    mReloadFinished = 0;

    for (u32 i = 0; i < 4; ++i)
        _4c0[i] = nullptr;
}

}  // namespace ksys::res
