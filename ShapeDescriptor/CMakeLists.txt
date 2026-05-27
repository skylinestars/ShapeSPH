set(PROJECT_NAME ShapeDescriptor)
set(CMAKE_CXX_STANDARD 17) # 设置C++标准为C++17
set(CMAKE_CXX_STANDARD_REQUIRED ON) # 确保编译器遵循C++17标准
set(Source_Files
    "ShapeDescriptor.cpp"
)
source_group("Source Files" FILES ${Source_Files})
set(ALL_FILES
    ${Source_Files}
)
set (CMAKE_BUILD_TYPE Debug CACHE STRING "build type(Debug,Release)")
add_executable(${PROJECT_NAME} ${ALL_FILES})
target_include_directories(${PROJECT_NAME} PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../../Data/fbxsdk/include"
        "${CMAKE_CURRENT_SOURCE_DIR}/../Include;"
        "${CMAKE_CURRENT_SOURCE_DIR}/.."
        "D:/Soft/LuTool/include/Source"
)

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
add_dependencies(${PROJECT_NAME}
    Soft10
    Util)

if(CMAKE_BUILD_TYPE MATCHES Release)
	set(ADDITIONAL_LIBRARY_DEPENDENCIES
        "libfftw3-3;"
        "libfftw3f-3;"
        "libfftw3l-3;"
        "Soft10;"
        "Util;"
        "D:/Data/fbxsdk/lib/vs2017/x64/release/libfbxsdk-md.lib;"
        "D:/Data/fbxsdk/lib/vs2017/x64/release/libxml2-md.lib;"
        "D:/Data/fbxsdk/lib/vs2017/x64/release/zlib-md.lib"
        "D:/Soft/LuTool/lib/LuTool.lib"
    )
elseif(CMAKE_BUILD_TYPE MATCHES Debug)
	set(ADDITIONAL_LIBRARY_DEPENDENCIES
        "libfftw3-3;"
        "libfftw3f-3;"
        "libfftw3l-3;"
        "Soft10;"
        "Util;"
        "D:/Data/fbxsdk/lib/vs2017/x64/debug/libfbxsdk-md.lib;"
        "D:/Data/fbxsdk/lib/vs2017/x64/debug/libxml2-md.lib;"
        "D:/Data/fbxsdk/lib/vs2017/x64/debug/zlib-md.lib"
    )
endif()

target_link_libraries(${PROJECT_NAME} PRIVATE "${ADDITIONAL_LIBRARY_DEPENDENCIES}")

target_link_directories(${PROJECT_NAME} PRIVATE
       "D:/Project/mr/ShapeSPH-master/lib"
)

