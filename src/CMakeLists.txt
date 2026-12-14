add_subdirectory(Game)
add_subdirectory(KingSystem)

# The nn::ui2d Pane/Layout headers are required by the UI code.
target_link_libraries(uking PRIVATE nn_ui2d)

# The ArcExtractor/ui2d archive headers are only present in the legacy nnheaders repository. Link
# its include directory last so that it does not shadow the nnsdk/nnware headers.
add_library(nnheaders_compat INTERFACE)
target_include_directories(nnheaders_compat INTERFACE
    ${CMAKE_SOURCE_DIR}/lib/NintendoSDK/include)
target_link_libraries(uking PRIVATE nnheaders_compat)
