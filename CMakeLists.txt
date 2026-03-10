cmake_minimum_required(VERSION 3.6)
project(calibration_dk)

find_package(OpenCV REQUIRED)

add_library(calibration_dk SHARED
    src/calibration_dk/parseBin.cpp
    src/calibration_dk/util.cpp
)

target_include_directories(calibration_dk PUBLIC
    include
)

target_link_libraries(calibration_dk ${OpenCV_LIBS})

# 라이브러리 출력 경로: 소스 트리 내 lib/ (아키텍처 변경 시 재빌드 필요)
set_target_properties(calibration_dk PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/lib
)

# ── omnidir (opencv ccalib) 선택적 지원 ──────────────────────────────────────
find_file(OMNIDIR_HEADER "opencv2/ccalib/omnidir.hpp"
    PATHS ${OpenCV_INCLUDE_DIRS}
    NO_DEFAULT_PATH
)
if(OMNIDIR_HEADER)
    message(STATUS "calibration_dk: omnidir.hpp found — cv::omnidir::distortPoints enabled")
    target_compile_definitions(calibration_dk PUBLIC HAVE_OPENCV_CCALIB)
else()
    message(STATUS "calibration_dk: omnidir.hpp not found — cv::omnidir::distortPoints disabled (stub only)")
endif()
