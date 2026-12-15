#pragma once

#include <cstdint>

#include <nn/nex/RootObject.h>

namespace nn::nex {

class Credentials;

/// Base of the NEX data store clients. Only the parts used by the game are declared.
class DataStoreClient : public RootObject {
public:
    ~DataStoreClient() override;

    virtual bool IsConnected() const;
    virtual bool Bind(Credentials* credentials);
    virtual bool Unbind();

    std::uint8_t _08[0x8];
    Credentials* mCredentials;  // 0x10
};

}  // namespace nn::nex
