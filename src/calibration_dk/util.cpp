#include <calibration_dk/util.h>

#ifdef HAVE_OPENCV_CCALIB
// cv::omnidir::distortPoints is provided by opencv_ccalib — no stub needed.
#else

// Stub: omnidir.hpp was not found at build time.
// Prints an error and leaves the output array unchanged.
void cv::omnidir::distortPoints(InputArray /*undistorted*/, OutputArray /*distorted*/,
                                InputArray /*K*/, InputArray /*D*/, InputArray /*xi*/)
{
    std::cerr << "[calibration_dk] cv::omnidir::distortPoints is not supported: "
              << "OpenCV was built without the ccalib module (omnidir.hpp not found).\n";
}

#endif
