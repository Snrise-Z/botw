#pragma once

#include <prim/seadSafeString.h>

namespace ksys::xlink {

/// Returns whether the given string is not the "Dummy" placeholder.
bool isNotDummy(const sead::SafeString& name);

/// Looks up the ELink and SLink user names for the actor `actor_name` and writes them to
/// `elink_user` and `slink_user`.
///
/// If `xlink_setting_name` starts with the "xlink:" prefix, the part after it is treated as a
/// comma-separated pair of user names; those are used instead of the names from the actor info.
/// Empty names are filled in from the effect and sound info tables.
///
/// Returns whether either user name is not "Dummy".
bool getElinkAndSlinkUsersByActorName(sead::BufferedSafeString* elink_user,
                                      sead::SafeString* slink_user,
                                      const sead::SafeString& actor_name,
                                      const sead::SafeString& xlink_setting_name);

}  // namespace ksys::xlink
