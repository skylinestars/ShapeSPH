set(PROJECT_NAME ShapeSymmetry)

################################################################################
# Source groups
################################################################################
set(Source_Files
    "ShapeSymmetry.cpp"
)
source_group("Source Files" FILES ${Source_Files})

set(ALL_FILES
    ${Source_Files}
)

################################################################################
# Target
################################################################################
add_executable(${PROJECT_NAME} ${ALL_FILES})



################################################################################
# Include directories
################################################################################
target_include_directories(${PROJECT_NAME} PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/..;"
        "${CMAKE_CURRENT_SOURCE_DIR}/../Include"
    )

################################################################################
# Dependencies
################################################################################
add_dependencies(${PROJECT_NAME}
    Soft10
    Util
)

set(ADDITIONAL_LIBRARY_DEPENDENCIES
        "Util;"
        "Soft10;"
        "libfftw3-3;"
        "libfftw3f-3;"
        "libfftw3l-3"
)
target_link_libraries(${PROJECT_NAME} PRIVATE "${ADDITIONAL_LIBRARY_DEPENDENCIES}")

 target_link_directories(${PROJECT_NAME} PRIVATE
       "D:/Project/mr/ShapeSPH-master/x64/Debug;"
       "D:/Project/mr/ShapeSPH-master/lib"
 )

