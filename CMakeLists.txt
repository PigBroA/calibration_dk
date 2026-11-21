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
# cv::omnidir::distortPoints는 upstream opencv_contrib에 없다(4.5.5~4.12, 4.x 헤더
# 확인, 2026-11-20). 패치한 OpenCV에서만 생길 수 있다. ccalib가 있는 PC(4.5.4 apt,
# 4.5.5 소스 빌드)에서 예전 find_file 판정은 "있음"으로 오판해 이 함수를 부르는 쪽
# 컴파일을 깨뜨렸고, Jetson 4.8에는 ccalib 자체가 없다. 그래서 헤더 존재가 아니라
# "실제로 컴파일·링크되는가"로
# 판정한다. 결과 캐시 변수 이름에 OpenCV 경로·버전 해시를 넣어, 같은 빌드
# 디렉터리를 다른 OpenCV(다른 PC·docker 이미지)로 재사용하면 자동으로 다시 검사한다.
unset(OMNIDIR_HEADER CACHE)  # 예전 find_file 판정이 캐시에 남아 있으면 제거
include(CheckCXXSourceCompiles)
string(MD5 CALIBRATION_DK_OPENCV_KEY "${OpenCV_DIR};${OpenCV_VERSION};${OpenCV_INCLUDE_DIRS}")
set(CALIBRATION_DK_OMNIDIR_PROBE "CALIBRATION_DK_OMNIDIR_DISTORT_${CALIBRATION_DK_OPENCV_KEY}")
set(CMAKE_REQUIRED_INCLUDES ${OpenCV_INCLUDE_DIRS})
set(CMAKE_REQUIRED_LIBRARIES ${OpenCV_LIBS})
set(CMAKE_REQUIRED_QUIET ON)
check_cxx_source_compiles("
#include <opencv2/ccalib/omnidir.hpp>
int main() {
    cv::Mat undistorted, distorted, K, D, xi;
    cv::omnidir::distortPoints(undistorted, distorted, K, D, xi);
    return 0;
}" ${CALIBRATION_DK_OMNIDIR_PROBE})
unset(CMAKE_REQUIRED_INCLUDES)
unset(CMAKE_REQUIRED_LIBRARIES)
unset(CMAKE_REQUIRED_QUIET)
if(${CALIBRATION_DK_OMNIDIR_PROBE})
    target_compile_definitions(calibration_dk PUBLIC CALIBRATION_DK_OMNIDIR_DISTORT=1)
    message(STATUS "calibration_dk: OpenCV ${OpenCV_VERSION} provides cv::omnidir::distortPoints — using it")
else()
    target_compile_definitions(calibration_dk PUBLIC CALIBRATION_DK_OMNIDIR_DISTORT=0)
    message(STATUS "calibration_dk: OpenCV ${OpenCV_VERSION} lacks cv::omnidir::distortPoints — stub only")
endif()
