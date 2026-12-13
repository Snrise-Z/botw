#pragma once

namespace sead {

/// Minimal definition of sead::XmlDocument.
///
/// The full class is not part of the decompiled sead sources yet; only its polymorphic
/// destructor is needed by the replay writer.
class XmlDocument {
public:
    virtual ~XmlDocument();
};

class XmlElement;

}  // namespace sead
