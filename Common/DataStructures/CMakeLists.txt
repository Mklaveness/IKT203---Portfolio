#create the library target as interface

add_library(DataStructureLib INTERFACE)

#handle include directory
target_include_directories(DataStructureLib INTERFACE
	${CMAKE_CURRENT_SOURCE_DIR}/..
)

#compiler-secific flags
if(MSVC)
	target_compile_options(DataStructureLib INTERFACE /W4 /WX)

else()
	target_compile_options(DataStructureLib INTERFACE -Wall -Wextra -Werror)

endif()
