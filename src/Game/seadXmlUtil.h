#pragma once

#include <prim/seadSafeString.h>

namespace sead {

class Heap;
class XmlElement;

/// Minimal definition of sead::XmlUtil.
///
/// The full class is not part of the decompiled sead sources yet; only the parts used by
/// agl::utl are modelled here.
class XmlUtil {
public:
    static XmlElement* createBackChildAndSetupElement(XmlElement* parent, const SafeString& name,
                                                      const SafeString& content, Heap* heap);
};

}  // namespace sead
