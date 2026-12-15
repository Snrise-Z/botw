#pragma once

#include <nn/nex/RootObject.h>
#include <nn/types.h>

namespace nn::nex {

/// Data holder generated from the DataStorePersistenceInitParam DDL description.
class _DDL_DataStorePersistenceInitParam : public RootObject {
public:
    _DDL_DataStorePersistenceInitParam& operator=(const _DDL_DataStorePersistenceInitParam& other);

private:
    // The meaning of the individual DDL fields is not modelled yet.
    bool _08;  // 0x08
    u16 _0a;   // 0x0a
    bool _0c;  // 0x0c
};

}  // namespace nn::nex
