#pragma once

#include <nn/nex/RootObject.h>
#include <nn/nex/qResult.h>
#include <nn/types.h>

namespace nn::nex {

/// Handles the connection to the NEX back-end.
class BackEndServices : public RootObject {
public:
    /// Returns a success result when the connection to the back-end is still up.
    qResult IsConnected() const;
};

}  // namespace nn::nex
