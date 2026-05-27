cmake_minimum_required(VERSION 3.16.0 FATAL_ERROR)
project(ShapeSPH CXX)

################################################################################
# Sub-projects
################################################################################
add_subdirectory(ShapeAlign)
add_subdirectory(ShapeDescriptor)
add_subdirectory(ShapeSymmetry)
add_subdirectory(Soft10)
add_subdirectory(Util)
add_subdirectory(Compare)

