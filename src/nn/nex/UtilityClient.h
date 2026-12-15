#pragma once

#include <cstdint>

#include <nn/nex/ProtocolCallContext.h>
#include <nn/nex/qMap.h>

namespace nn::nex {

class Credentials;

/// Client used to talk to the NEX utility service.
class UtilityClient {
public:
    UtilityClient();
    ~UtilityClient();

    bool Bind(Credentials* credentials);
    void Unbind();
    /// Requests the NEX unique ID of the bound account.
    bool AcquireNexUniqueId(ProtocolCallContext* context, unsigned long* nexUniqueId);
    bool GetIntegerSettings(ProtocolCallContext* context, std::uint32_t settingId,
                            qMap<unsigned short, int>* settings);

private:
    std::uint8_t _00[0xb0];
};

}  // namespace nn::nex
