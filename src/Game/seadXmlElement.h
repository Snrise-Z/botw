#pragma once

#include <container/seadTreeNode.h>
#include <prim/seadSafeString.h>

namespace sead {

class Heap;

/// Minimal definition of sead::XmlElement.
///
/// The full class is not part of the decompiled sead sources yet; only the parts used by
/// agl::utl are modelled here.
class XmlElement {
public:
    XmlElement();
    virtual ~XmlElement();

    void setName(const SafeString& name) { mName.copy(name); }

    void addAttribute(const SafeString& name, const SafeString& value, Heap* heap);
    void expandAttributeList(s32 count, Heap* heap);

    XmlElement* findElementByAbsolutePath_(const SafeString& path) const;
    SafeString getContentString() const;

private:
    TreeNode mNode;             // 0x8
    FixedSafeString<64> mName;  // 0x28
};

}  // namespace sead
