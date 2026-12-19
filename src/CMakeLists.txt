add_subdirectory(Game)
add_subdirectory(KingSystem)

# The nn::ui2d Pane/Layout headers are required by the UI code. The library is linked whole-archive
# so that its decompiled functions are present in the elf even when nothing references them yet.
target_link_libraries(uking PRIVATE $<LINK_LIBRARY:whole_archive,nn_ui2d>)

# The nn::g3d resource models are decompiled as part of the nnware library. Link it whole-archive
# so that its decompiled functions are present in the elf even when nothing references them yet.
target_link_libraries(uking PRIVATE $<LINK_LIBRARY:whole_archive,nn_g3d>)

# The nn::atk sound system is decompiled as part of the nnware library. Link it whole-archive so
# that its decompiled functions are present in the elf even when nothing references them yet.
target_link_libraries(uking PRIVATE $<LINK_LIBRARY:whole_archive,nn_atk>)

# The nn::font resource fonts are decompiled as part of the nnware library. Link it whole-archive
# so that its decompiled functions are present in the elf even when nothing references them yet.
target_link_libraries(uking PRIVATE $<LINK_LIBRARY:whole_archive,nn_font>)

# The ArcExtractor/ui2d archive headers are only present in the legacy nnheaders repository. Link
# its include directory last so that it does not shadow the nnsdk/nnware headers.
add_library(nnheaders_compat INTERFACE)
target_include_directories(nnheaders_compat INTERFACE
    ${CMAKE_SOURCE_DIR}/lib/NintendoSDK/include)
target_link_libraries(uking PRIVATE nnheaders_compat)
