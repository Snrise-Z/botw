#pragma once

#include <nn/nex/DataStoreClient.h>
#include <nn/types.h>

namespace nn::nex {

class DataStoreLogicServerClient;

/// Data store client for one data store protocol, on top of the common data store client.
template <typename T>
class DataStoreClientTemplate : public DataStoreClient {
public:
    DataStoreClientTemplate();
    ~DataStoreClientTemplate() override;

private:
    // The protocol specific members (the notification handler, the server URLs and the buffer
    // sizes) are not modelled yet. The size is the one of the original
    // DataStoreClientTemplate<DataStoreLogicServerClient>.
    u8 _18[0xd8];
};

}  // namespace nn::nex
