#pragma once

#include <iostream>
#include <opencv2/opencv.hpp>

// cv::omnidir::distortPoints is not part of upstream opencv_contrib ccalib
// (absent from 4.5.5 through 4.12 and 4.x); only a patched OpenCV can provide it,
// and some builds (e.g. Jetson) have no ccalib at all. CMake decides it by
// compiling and linking a call against the
// OpenCV actually in use and passes CALIBRATION_DK_OMNIDIR_DISTORT=0/1 to this
// library and to everything linking it. (The old switch reused OpenCV's own
// HAVE_OPENCV_CCALIB name from a cached header probe and misjudged both cases.)
#ifndef CALIBRATION_DK_OMNIDIR_DISTORT
#define CALIBRATION_DK_OMNIDIR_DISTORT 0  // not built through the CMake target
#endif

#if CALIBRATION_DK_OMNIDIR_DISTORT
#include <opencv2/ccalib/omnidir.hpp>
#else
// Stub: calling it prints an error and returns without processing.
namespace cv {
    namespace omnidir {
        void distortPoints(InputArray undistorted, OutputArray distorted,
                           InputArray K, InputArray D, InputArray xi);
    }
}
#endif
