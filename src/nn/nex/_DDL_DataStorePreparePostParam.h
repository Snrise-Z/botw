#pragma once

#include <nn/nex/RootObject.h>
#include <nn/types.h>

namespace nn::nex {

/// Data holder generated from the DataStorePreparePostParam DDL description.
class _DDL_DataStorePreparePostParam : public RootObject {
public:
    ~_DDL_DataStorePreparePostParam() override;

private:
    // The DDL fields (the meta binary, the permissions, the rating parameters and the
    // persistence parameters) are not modelled yet. The size is the one of the original holder.
    u8 _08[0x128];
};

}  // namespace nn::nex
