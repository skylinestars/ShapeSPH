set(PROJECT_NAME Util)

################################################################################
# Source groups
################################################################################
set(Header_Files
    "Algebra.h"
    "CmdLineParser.h"
    "CmdLineParser.inl"
    "FbxFile.h"
    "Geometry.h"
    "Geometry.inl"
    "Ply.h"
    "Ply.inl"
    "PlyFile.h"
    "Signature.h"
    "Util.h"
)
source_group("Header Files" FILES ${Header_Files})

set(Source_Files
    "PlyFile.cpp"
    "Util.cpp"
)
source_group("Source Files" FILES ${Source_Files})

set(ALL_FILES
    ${Header_Files}
    ${Source_Files}
)

################################################################################
# Target
################################################################################

add_library(${PROJECT_NAME} STATIC ${ALL_FILES})

################################################################################
# Compile definitions
################################################################################
if("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
    target_compile_definitions(${PROJECT_NAME} PRIVATE
        "$<$<CONFIG:Debug>:"
            "_DEBUG"
        ">"
        "$<$<CONFIG:Release>:"
            "_CRT_SECURE_NO_WARNINGS;"
            "NDEBUG"
        ">"
        "WIN32;"
        "_LIB;"
        "UNICODE;"
        "_UNICODE"
    )
elseif("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x86")
    target_compile_definitions(${PROJECT_NAME} PRIVATE
        "$<$<CONFIG:Debug>:"
            "_DEBUG"
        ">"
        "$<$<CONFIG:Release>:"
            "NDEBUG"
        ">"
        "WIN32;"
        "_LIB;"
        "UNICODE;"
        "_UNICODE"
    )
endif()