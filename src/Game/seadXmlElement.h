#pragma once

#include <container/seadTreeNode.h>
#include <prim/seadSafeString.h>

namespace sead {

class Heap;

/// Minimal definition of sead::XmlElement.
///
/// The full class is not part of the decompiled sead sources yet; only the parts used by
/// agl::utl are modelled here.
class XmlElement : public TreeNode {
public:
    XmlElement();
    virtual ~XmlElement();

    void setName(const SafeString& name) { mName.copy(name); }

    XmlElement* getChild() const { return static_cast<XmlElement*>(mChild); }
    XmlElement* getNext() const { return static_cast<XmlElement*>(mNext); }

    void addAttribute(const SafeString& name, const SafeString& value, Heap* heap);
    void updateAttribute(const SafeString& name, const SafeString& value, Heap* heap);
    void expandAttributeList(s32 count, Heap* heap);

    XmlElement* findElementByAbsolutePath_(const SafeString& path) const;
    SafeString findAttributeValue(const SafeString& name) const;

    SafeString getContentString() const;
    void setContentString(const SafeString& content, Heap* heap);

private:
    FixedSafeString<64> mName;  // 0x28
    const char* mContent;       // 0x80
};

}  // namespace sead
