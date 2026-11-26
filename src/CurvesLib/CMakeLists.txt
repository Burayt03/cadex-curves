add_library(CurvesLib
    include/Curves/Curve.h
    include/Curves/CurvesApi.h
    include/Curves/Circle.h
    include/Curves/Ellipse.h
    include/Curves/Helix.h
    include/Curves/RandomCurves.h
    include/Curves/SvgRenderer.h
    include/Curves/Html3DViewer.h
    private/Validation.h
    src/Circle.cpp
    src/Ellipse.cpp
    src/Helix.cpp
    src/RandomCurves.cpp
    src/SvgRenderer.cpp
    src/Html3DViewer.cpp)

target_include_directories(CurvesLib
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/private)

if(BUILD_SHARED_LIBS)
    target_compile_definitions(CurvesLib
        PUBLIC CURVES_SHARED
        PRIVATE CURVES_BUILDING_LIBRARY)
endif()

set_target_properties(CurvesLib PROPERTIES
    OUTPUT_NAME curves
    POSITION_INDEPENDENT_CODE ON)
