#pragma once

#include <cstdint>

#include <nn/account.h>
#include <nn/nex/BackEndServices.h>
#include <nn/nex/RootObject.h>
#include <nn/nex/qResult.h>

namespace nn::nex {

class Credentials;
class ProtocolCallContext;

class NgsFacade : public BackEndServices {
public:
    NgsFacade();
    ~NgsFacade() override;

    qResult Login(ProtocolCallContext* context, std::uint32_t version, const char* serviceName,
                  const account::NetworkServiceAccountId& accountId, const char* token,
                  std::int32_t timeout);
    qResult Logout(ProtocolCallContext* context);
    bool GetLastLoginNnResult() const;

    Credentials* getCredentials() const { return mCredentials; }

private:
    std::uint8_t _08[0xb8];
    Credentials* mCredentials;  // 0xc0
    std::uint8_t _c8[0x1a0];
};

}  // namespace nn::nex
