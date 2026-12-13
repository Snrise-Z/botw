#pragma once

namespace sead {

class Heap;
class WriteStream;
class XmlElement;

/// Minimal definition of sead::XmlDocument.
///
/// The full class is not part of the decompiled sead sources yet; only its polymorphic
/// destructor is needed by the replay writer and its save() by agl::detail::FileIOMgr.
class XmlDocument {
public:
    virtual ~XmlDocument();

    void save(WriteStream* stream, Heap* heap, bool flag, XmlElement* element) const;
};

}  // namespace sead
