#pragma once

#include <basis/seadTypes.h>

namespace sead {

class Heap;
class ReadStream;
class WriteStream;
class XmlElement;

/// Minimal definition of sead::XmlDocument.
///
/// The full class is not part of the decompiled sead sources yet; only the parts needed by the
/// replay writer and agl::utl are modelled here.
class XmlDocument {
public:
    virtual ~XmlDocument();

    static XmlDocument* create(ReadStream* stream, Heap* heap, bool flag, u32 version);

    void save(WriteStream* stream, Heap* heap, bool flag, XmlElement* element) const;

    XmlElement* getRootElement() const { return mRootElement; }

private:
    XmlElement* mRootElement;  // 0x8
};

}  // namespace sead
