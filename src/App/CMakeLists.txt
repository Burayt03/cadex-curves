add_executable(CurvesApp main.cpp)
set_target_properties(CurvesApp PROPERTIES OUTPUT_NAME curves_demo)

target_link_libraries(CurvesApp PRIVATE CurvesLib)

if(CURVES_USE_OPENMP)
    find_package(OpenMP QUIET)
    if(OpenMP_CXX_FOUND)
        target_link_libraries(CurvesApp PRIVATE OpenMP::OpenMP_CXX)
        target_compile_definitions(CurvesApp PRIVATE CURVES_USE_OPENMP=1)
    else()
        message(STATUS "OpenMP not found: radii will be summed sequentially")
    endif()
endif()
