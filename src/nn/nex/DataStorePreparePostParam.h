#pragma once

#include <nn/nex/_DDL_DataStorePreparePostParam.h>
#include <nn/types.h>

namespace nn::nex {

/// Parameters that describe the object to post to a data store.
class DataStorePreparePostParam : public _DDL_DataStorePreparePostParam {
public:
    ~DataStorePreparePostParam() override;

    /// Resets the parameters to their default values.
    void Reset();
};

}  // namespace nn::nex
