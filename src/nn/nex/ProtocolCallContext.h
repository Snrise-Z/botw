#pragma once

#include <nn/nex/CallContext.h>

namespace nn::nex {

class Credentials;

class ProtocolCallContext : public CallContext {
public:
    explicit ProtocolCallContext(Credentials* credentials);
    ~ProtocolCallContext() override;
};

}  // namespace nn::nex
