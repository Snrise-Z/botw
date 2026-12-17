#pragma once

#include <nn/nex/DataStoreClient.h>
#include <nn/types.h>

namespace nn::nex {

class DataStoreLogicServerClient;
class DataStorePreparePostParam;
class ProtocolCallContext;

/// Data store client for one data store protocol, on top of the common data store client.
template <typename T>
class DataStoreClientTemplate : public DataStoreClient {
public:
    DataStoreClientTemplate();
    ~DataStoreClientTemplate() override;

    /// Posts the object described by `param`, uploading the data in `pBuffer`. When `isPrefer` is
    /// set the object is posted even when it already exists. On success the identifier of the
    /// posted object is written to `pDataId`.
    virtual bool PostObject(ProtocolCallContext* pContext, const DataStorePreparePostParam& param,
                            unsigned long* pDataId, const void* pBuffer, bool isPrefer);

protected:
    // The protocol specific members (the notification handler and the server URLs) are not
    // modelled yet. The size is the one of the original
    // DataStoreClientTemplate<DataStoreLogicServerClient>.
    u8 _18[0xa8];  // 0x18

public:
    // The counts and the four sizes configure the transfer buffers of the post object job.
    u32 mNumBuffers;           // 0xc0
    bool mDoubleBuffered;      // 0xc4
    u32 mMaxNumObjects;        // 0xc8
    u32 mTimeoutMilliSeconds;  // 0xcc
    u64 mDownloadBufferSize;   // 0xd0
    u64 mUploadBufferSize;     // 0xd8
    u64 mReceiveBufferSize;    // 0xe0
    u64 mSendBufferSize;       // 0xe8
};

}  // namespace nn::nex
