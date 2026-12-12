add_subdirectory(Game)
add_subdirectory(KingSystem)

# The nn::ui2d Pane/Layout headers are required by the UI code.
target_link_libraries(uking PRIVATE nn_ui2d)
