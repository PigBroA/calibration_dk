#pragma once

#include <iostream>
#include <opencv2/opencv.hpp>

#ifdef HAVE_OPENCV_CCALIB
// #include <opencv2/ccalib/omnidir.hpp>
#else
// cv::omnidir::distortPoints is declared here as a stub when
// OpenCV is built without the ccalib module.
// Calling it will print an error and return without processing.
namespace cv {
    namespace omnidir {
        void distortPoints(InputArray undistorted, OutputArray distorted,
                           InputArray K, InputArray D, InputArray xi);
    }
}
#endif
