project(aal CXX ASM)

add_library(aal OBJECT
  include/aal/AuxBusMgr.h
  include/aal/Fx.h
  include/aal/Handle.h
  include/aal/IAssetInfoReadable.h
  include/aal/TimedFader.h
  src/dummy.cpp
)

target_compile_options(aal PRIVATE -fno-exceptions)
target_compile_options(aal PRIVATE -fno-strict-aliasing)
target_compile_options(aal PRIVATE -Wno-invalid-offsetof)
target_include_directories(aal PUBLIC include/)

if(NOT TARGET sead)
  add_subdirectory(../sead)
endif()
target_link_libraries(aal PUBLIC sead)
