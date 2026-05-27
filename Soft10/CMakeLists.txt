set(PROJECT_NAME Soft10)

################################################################################
# Source groups
################################################################################
set(Header_Files
    "complex.h"
    "cospmls.h"
    "csecond.h"
    "fft_grids.h"
    "fft_grids_so3.h"
    "FFTcode.h"
    "FST_semi_memo.h"
    "FST_semi_memo_fftw.h"
    "indextables.h"
    "makeWigner.h"
    "naive_synthesis.h"
    "newFCT.h"
    "oddweights.h"
    "OURmods.h"
    "OURperms.h"
    "permroots.h"
    "primitive.h"
    "primitive_FST.h"
    "rotate_so3.h"
    "rotate_so3_mem.h"
    "seminaive.h"
    "seminaive_fftw.h"
    "so3_correlate_fftw.h"
    "so3_correlate_sym.h"
    "soft.h"
    "soft_fftw.h"
    "soft_fftw_pc.h"
    "soft_fftw_wo.h"
    "soft_sym.h"
    "utils_so3.h"
    "utils_vec_cx.h"
    "weights.h"
    "wignerTransforms.h"
    "wignerTransforms_fftw.h"
    "wignerTransforms_sym.h"
)
source_group("Header Files" FILES ${Header_Files})

set(Source_Files
    "cospmls.cpp"
    "csecond.cpp"
    "fft_grids.cpp"
    "fft_grids_so3.cpp"
    "FFTcode.cpp"
    "FST_semi_memo.cpp"
    "FST_semi_memo_fftw.cpp"
    "indextables.cpp"
    "makeWigner.cpp"
    "naive_synthesis.cpp"
    "newFCT.cpp"
    "oddweights.cpp"
    "OURmods.cpp"
    "OURperms.cpp"
    "permroots.cpp"
    "primitive.cpp"
    "primitive_FST.cpp"
    "rotate_so3.cpp"
    "rotate_so3_mem.cpp"
    "seminaive.cpp"
    "seminaive_fftw.cpp"
    "so3_correlate_fftw.cpp"
    "so3_correlate_sym.cpp"
    "soft.cpp"
    "soft_fftw.cpp"
    "soft_fftw_pc.cpp"
    "soft_fftw_wo.cpp"
    "soft_sym.cpp"
    "utils_so3.cpp"
    "utils_vec_cx.cpp"
    "weights.cpp"
    "wignerTransforms.cpp"
    "wignerTransforms_fftw.cpp"
    "wignerTransforms_sym.cpp"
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


target_include_directories(${PROJECT_NAME} PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/../Include"
)

################################################################################
# Compile definitions
################################################################################
if("${CMAKE_VS_PLATFORM_NAME}" STREQUAL "x64")
    target_compile_definitions(${PROJECT_NAME} PRIVATE
        "$<$<CONFIG:Debug>:"
            "_DEBUG"
        ">"
        "$<$<CONFIG:Release>:"
            "_CRT_SECURE_NO_DEPRECATE;"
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
            "_CRT_SECURE_NO_DEPRECATE;"
            "NDEBUG"
        ">"
        "WIN32;"
        "_LIB;"
        "UNICODE;"
        "_UNICODE"
    )
endif()
