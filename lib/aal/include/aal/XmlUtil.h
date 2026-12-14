#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace sead {
class Heap;
class XmlDocument;
class XmlElement;
}  // namespace sead

namespace aal {

/// Helpers for building sead XML documents.
class XmlUtil {
public:
    /// Create a child element of the specified element with an empty content.
    static sead::XmlElement* addChild(sead::XmlElement* element, const sead::SafeString& name,
                                      sead::Heap* heap);

    /// Create a child element of the specified element with the given string content.
    static void addString(sead::XmlElement* element, const sead::SafeString& name,
                          const sead::SafeString& value, sead::Heap* heap);

    /// Create a child element of the specified element with the given float content.
    static void addF32(sead::XmlElement* element, const sead::SafeString& name, f32 value,
                       sead::Heap* heap);

    /// Create a child element of the specified element with the given boolean content.
    static void addBool(sead::XmlElement* element, const sead::SafeString& name, bool value,
                        sead::Heap* heap);

    /// Parse the given text buffer as an XML document.
    static sead::XmlDocument* createTextDocument(void* data, u32 size, sead::Heap* heap);

    /// Return the content of the element at the given absolute path, or an empty string.
    static sead::SafeString getElementContentString(sead::XmlElement* element,
                                                    const sead::SafeString& path);
};

}  // namespace aal
