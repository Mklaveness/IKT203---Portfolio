
option(BUILD_CATEGORY_4_OPTION_1 "Build Assignment-Category 4 Option 1 (Standard)" OFF)

add_executable(Category-4
    main.cpp
)


if(BUILD_CATEGORY_4_OPTION_1)
    target_sources(Category-4
      PRIVATE
        "Option-1/app.cpp"
        "Option-1/app.h"
    )
    target_compile_definitions(Category-4 PRIVATE "CATEGORY_4_OPTION=1")
else()
    target_sources(Category-4
      PRIVATE
        "Option-2/app.cpp"
        "Option-2/app.h"
        "Option-2/graph/GraphLoader.cpp"
        "Option-2/graph/GraphLoader.h"
        "Option-2/UI/RoutingUI.cpp"
        "Option-2/UI/RoutingUI.h"
    )
    target_compile_definitions(Category-4 PRIVATE "CATEGORY_4_OPTION=2")
endif()

target_link_libraries(Category-4 PRIVATE StructureReader)
target_include_directories(Category-4 PRIVATE ${CMAKE_SOURCE_DIR}/Common)
target_link_libraries(Category-4 PUBLIC DebugUtils)


add_custom_command(TARGET Category-4 POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E echo "Category-4 post-build step, add any additional commands here if needed..."
)
