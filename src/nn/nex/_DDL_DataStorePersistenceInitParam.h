#pragma once

#include <nn/nex/RootObject.h>
#include <nn/types.h>

namespace nn::nex {

/// Data holder generated from the DataStorePersistenceInitParam DDL description.
class _DDL_DataStorePersistenceInitParam : public RootObject {
public:
    _DDL_DataStorePersistenceInitParam& operator=(const _DDL_DataStorePersistenceInitParam& other);

    bool mPersistenceFlag = false;           // 0x08
    u16 mDeleteLastObjectInterval = 0xffff;  // 0x0a
    bool mDeleteLastObject = true;           // 0x0c
};

}  // namespace nn::nex
