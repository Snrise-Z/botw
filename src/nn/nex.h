#pragma once

// Minimal declarations for the NEX online library (NintendoSDK-NEX). Only the
// pieces used by the game are declared here; the real headers are not part of
// this repository.

#include <cstddef>
#include <cstdint>
#include <map>

#include <nn/account.h>

namespace nn::nex {

class Credentials;
class ProtocolCallContext;

class MemoryManager {
public:
    static void* Allocate(std::size_t size);
    static void Free(void* ptr);
};

template <typename T>
class NexAllocator {
public:
    using value_type = T;

    NexAllocator() = default;
    template <typename U>
    NexAllocator(const NexAllocator<U>&) {}

    T* allocate(std::size_t n) { return static_cast<T*>(MemoryManager::Allocate(n * sizeof(T))); }
    void deallocate(T* ptr, std::size_t) { MemoryManager::Free(ptr); }
};

template <typename K, typename V>
class qMap : public std::map<K, V, std::less<K>, NexAllocator<std::pair<const K, V>>> {};

// Game name used when logging in to the NEX servers.
extern const char* g_LoginServiceName;

class qResult {
public:
    qResult();
    qResult(const qResult& other) = default;
    qResult(const int& returnCode);
    qResult& operator=(const qResult& other);

    bool IsError() const;
    bool IsSuccess() const { return mReturnCode >= 0; }

private:
    int mReturnCode;  // 0x00
    int _4;           // 0x04
    void* _8;         // 0x08
    int _10;          // 0x10
    int _14;          // 0x14
};

class GlobalVariables {
public:
    static void AcquireInstance();
    static void ReleaseInstance();

    static void* (*s_Allocate)(std::size_t);
    static void (*s_Free)(void*);
    static std::int32_t s_IsInitialized;
};

class RootObject {
public:
    static void* operator new(std::size_t size);
    static void operator delete(void* ptr);

    virtual ~RootObject();
};

class NgsFacade : public RootObject {
public:
    NgsFacade();
    ~NgsFacade() override;

    qResult Login(ProtocolCallContext* context, std::uint32_t version, const char* serviceName,
                  const account::NetworkServiceAccountId& accountId, const char* token,
                  std::int32_t timeout);
    qResult Logout(ProtocolCallContext* context);
    bool GetLastLoginNnResult();

    Credentials* getCredentials() const { return mCredentials; }

private:
    std::uint8_t _08[0xb8];
    Credentials* mCredentials;  // 0xc0
    std::uint8_t _c8[0x1a0];
};

class CallContext : public RootObject {
public:
    ~CallContext() override;

    void Reset();

    qResult GetResult() const { return mResult; }

    std::uint8_t _08[0x0c];
    std::int32_t mState;  // 0x14
    std::uint8_t _18[0x40];
    qResult mResult;  // 0x58
    std::uint8_t _70[0x50];
};

class ProtocolCallContext : public CallContext {
public:
    explicit ProtocolCallContext(Credentials* credentials);
    ~ProtocolCallContext() override;
};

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

/// Client used to talk to the NEX utility service.
class UtilityClient {
public:
    UtilityClient();
    ~UtilityClient();

    bool Bind(Credentials* credentials);
    void Unbind();
    bool GetIntegerSettings(ProtocolCallContext* context, std::uint32_t settingId,
                            qMap<unsigned short, int>* settings);

private:
    std::uint8_t _00[0xb0];
};

}  // namespace nn::nex
