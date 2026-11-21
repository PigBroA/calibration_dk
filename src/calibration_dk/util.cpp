#include <calibration_dk/util.h>

#if CALIBRATION_DK_OMNIDIR_DISTORT
// cv::omnidir::distortPoints is provided by opencv_ccalib — no stub needed.
#else

// Stub: this OpenCV has no cv::omnidir::distortPoints (see util.h).
// Prints an error and leaves the output array unchanged.
void cv::omnidir::distortPoints(InputArray /*undistorted*/, OutputArray /*distorted*/,
                                InputArray /*K*/, InputArray /*D*/, InputArray /*xi*/)
{
    std::cerr << "[calibration_dk] cv::omnidir::distortPoints is not supported: "
              << "this OpenCV build does not provide it (ccalib missing or older than the function).\n";
}

#endif
