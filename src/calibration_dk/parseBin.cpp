#include <calibration_dk/parseBin.h>

// ─── IntrinsicData ────────────────────────────────────────────────────────────

std::ostream& operator<<(std::ostream& os, const IntrinsicData& d) {
    os << "<Intrinsic Data>\n"
       << "Bin Type: " << d.binTypes << " | 1: Intrinsic, 2: Extrinsic, 3: LUT\n"
       << "FoV: " << d.fov << "\n"
       << "Lens Model Type: " << d.lensModelTypes
       << " | 1: Perspective, 2: Equidistance, 3: Catadioptric\n"
       << "Double Value Counts: " << d.doubleValueCounts << "\n"
       << "fx: " << d.fx << "\n"
       << "fy: " << d.fy << "\n"
       << "cx: " << d.cx << "\n"
       << "cy: " << d.cy << "\n"
       << "k1: " << d.k1 << "\n"
       << "k2: " << d.k2 << "\n";
    if (d.lensModelTypes == 1) {
        os << "p1: " << d.p1 << "\np2: " << d.p2 << "\nk3: " << d.k3 << "\n";
    } else if (d.lensModelTypes == 2) {
        os << "k3: " << d.k3 << "\nk4: " << d.k4 << "\n";
    } else if (d.lensModelTypes == 3) {
        os << "p1: " << d.p1 << "\np2: " << d.p2 << "\nxi: " << d.xi << "\n";
    } else {
        os << "[unknown lensModelTypes: " << d.lensModelTypes << "]\n";
    }
    os << "--------------------------------------------------\n";
    return os;
}

int loadIntrinsic(const std::string& binName, IntrinsicData& intrinsicData,
                  int width, int height, bool verbose)
{
    std::ifstream inBin(binName, std::ios::binary);
    if (!inBin.is_open()) {
        std::cerr << "[calibration_dk] Failed to open intrinsic file: " << binName << "\n";
        return -1;
    }

    inBin.read(reinterpret_cast<char*>(&intrinsicData.binTypes),          sizeof(int));
    inBin.read(reinterpret_cast<char*>(&intrinsicData.fov),               sizeof(int));
    inBin.read(reinterpret_cast<char*>(&intrinsicData.lensModelTypes),    sizeof(int));
    inBin.read(reinterpret_cast<char*>(&intrinsicData.doubleValueCounts), sizeof(int));
    inBin.read(reinterpret_cast<char*>(&intrinsicData.fx),                sizeof(double));
    intrinsicData.fx *= static_cast<double>(width);
    inBin.read(reinterpret_cast<char*>(&intrinsicData.fy),                sizeof(double));
    intrinsicData.fy *= static_cast<double>(height);
    inBin.read(reinterpret_cast<char*>(&intrinsicData.cx),                sizeof(double));
    intrinsicData.cx *= static_cast<double>(width);
    inBin.read(reinterpret_cast<char*>(&intrinsicData.cy),                sizeof(double));
    intrinsicData.cy *= static_cast<double>(height);
    inBin.read(reinterpret_cast<char*>(&intrinsicData.k1),                sizeof(double));
    inBin.read(reinterpret_cast<char*>(&intrinsicData.k2),                sizeof(double));

    if (intrinsicData.lensModelTypes == 1) {
        inBin.read(reinterpret_cast<char*>(&intrinsicData.p1), sizeof(double));
        inBin.read(reinterpret_cast<char*>(&intrinsicData.p2), sizeof(double));
        inBin.read(reinterpret_cast<char*>(&intrinsicData.k3), sizeof(double));
    } else if (intrinsicData.lensModelTypes == 2) {
        inBin.read(reinterpret_cast<char*>(&intrinsicData.k3), sizeof(double));
        inBin.read(reinterpret_cast<char*>(&intrinsicData.k4), sizeof(double));
    } else if (intrinsicData.lensModelTypes == 3) {
        inBin.read(reinterpret_cast<char*>(&intrinsicData.p1), sizeof(double));
        inBin.read(reinterpret_cast<char*>(&intrinsicData.p2), sizeof(double));
        inBin.read(reinterpret_cast<char*>(&intrinsicData.xi), sizeof(double));
    } else {
        std::cerr << "[calibration_dk] Unknown lensModelTypes (" << intrinsicData.lensModelTypes
                  << ") in: " << binName << "\n";
        return -1;
    }

    if (verbose) {
        std::cout << "<Intrinsic Data>\n"
                  << "Bin Type: " << intrinsicData.binTypes
                  << " | 1: Intrinsic, 2: Extrinsic, 3: LUT\n"
                  << "FoV: " << intrinsicData.fov << "\n"
                  << "Lens Model Type: " << intrinsicData.lensModelTypes
                  << " | 1: Perspective, 2: Equidistance, 3: Catadioptric\n"
                  << "Double Value Counts: " << intrinsicData.doubleValueCounts << "\n"
                  << "fx: " << intrinsicData.fx << " with width(" << width << ")\n"
                  << "fy: " << intrinsicData.fy << " with height(" << height << ")\n"
                  << "cx: " << intrinsicData.cx << " with width(" << width << ")\n"
                  << "cy: " << intrinsicData.cy << " with height(" << height << ")\n"
                  << "k1: " << intrinsicData.k1 << "\n"
                  << "k2: " << intrinsicData.k2 << "\n";
        if (intrinsicData.lensModelTypes == 1) {
            std::cout << "p1: " << intrinsicData.p1 << "\n"
                      << "p2: " << intrinsicData.p2 << "\n"
                      << "k3: " << intrinsicData.k3 << "\n";
        } else if (intrinsicData.lensModelTypes == 2) {
            std::cout << "k3: " << intrinsicData.k3 << "\n"
                      << "k4: " << intrinsicData.k4 << "\n";
        } else if (intrinsicData.lensModelTypes == 3) {
            std::cout << "p1: " << intrinsicData.p1 << "\n"
                      << "p2: " << intrinsicData.p2 << "\n"
                      << "xi: " << intrinsicData.xi << "\n";
        }
        std::cout << "--------------------------------------------------\n\n";
    }

    return 0;
}

int saveIntrinsic(const std::string& binName, const IntrinsicData& intrinsicData,
                  int width, int height)
{
    if (binName.empty()) {
        std::cerr << "[calibration_dk] saveIntrinsic: binName is empty.\n";
        return -1;
    }

    std::ofstream outBin(binName, std::ios::out | std::ios::binary);
    if (!outBin.is_open()) {
        std::cerr << "[calibration_dk] Failed to open file for writing: " << binName << "\n";
        return -1;
    }

    int binTypes          = intrinsicData.binTypes;
    int fov               = intrinsicData.fov;
    int lensModelTypes    = intrinsicData.lensModelTypes;
    int doubleValueCounts = intrinsicData.doubleValueCounts;
    double fxPerPixel     = intrinsicData.fx / static_cast<double>(width);
    double fyPerPixel     = intrinsicData.fy / static_cast<double>(height);
    double cxPerPixel     = intrinsicData.cx / static_cast<double>(width);
    double cyPerPixel     = intrinsicData.cy / static_cast<double>(height);
    double k1             = intrinsicData.k1;
    double k2             = intrinsicData.k2;

    outBin.write(reinterpret_cast<const char*>(&binTypes),          sizeof(int));
    outBin.write(reinterpret_cast<const char*>(&fov),               sizeof(int));
    outBin.write(reinterpret_cast<const char*>(&lensModelTypes),    sizeof(int));
    outBin.write(reinterpret_cast<const char*>(&doubleValueCounts), sizeof(int));
    outBin.write(reinterpret_cast<const char*>(&fxPerPixel),        sizeof(double));
    outBin.write(reinterpret_cast<const char*>(&fyPerPixel),        sizeof(double));
    outBin.write(reinterpret_cast<const char*>(&cxPerPixel),        sizeof(double));
    outBin.write(reinterpret_cast<const char*>(&cyPerPixel),        sizeof(double));
    outBin.write(reinterpret_cast<const char*>(&k1),                sizeof(double));
    outBin.write(reinterpret_cast<const char*>(&k2),                sizeof(double));

    if (intrinsicData.lensModelTypes == 1) {
        double p1 = intrinsicData.p1, p2 = intrinsicData.p2, k3 = intrinsicData.k3;
        outBin.write(reinterpret_cast<const char*>(&p1), sizeof(double));
        outBin.write(reinterpret_cast<const char*>(&p2), sizeof(double));
        outBin.write(reinterpret_cast<const char*>(&k3), sizeof(double));
    } else if (intrinsicData.lensModelTypes == 2) {
        double k3 = intrinsicData.k3, k4 = intrinsicData.k4;
        outBin.write(reinterpret_cast<const char*>(&k3), sizeof(double));
        outBin.write(reinterpret_cast<const char*>(&k4), sizeof(double));
    } else if (intrinsicData.lensModelTypes == 3) {
        double p1 = intrinsicData.p1, p2 = intrinsicData.p2, xi = intrinsicData.xi;
        outBin.write(reinterpret_cast<const char*>(&p1), sizeof(double));
        outBin.write(reinterpret_cast<const char*>(&p2), sizeof(double));
        outBin.write(reinterpret_cast<const char*>(&xi), sizeof(double));
    } else {
        std::cerr << "[calibration_dk] Unknown lensModelTypes (" << intrinsicData.lensModelTypes
                  << ") — file may be incomplete: " << binName << "\n";
        return -1;
    }

    return 0;
}

// ─── ExtrinsicData ────────────────────────────────────────────────────────────

std::ostream& operator<<(std::ostream& os, const ExtrinsicData& d) {
    os << "<Extrinsic Data>\n"
       << "Bin Type: " << d.binTypes << " | 1: Intrinsic, 2: Extrinsic, 3: LUT\n"
       << "Rotation Type: " << d.rotationTypes << " | 1: Roll/Pitch/Yaw, 2: Rotation Matrix\n";
    if (d.rotationTypes == 1) {
        os << "roll: " << d.roll << "\npitch: " << d.pitch << "\nyaw: " << d.yaw << "\n";
    } else if (d.rotationTypes == 2) {
        os << "r11: " << d.r11 << "\nr12: " << d.r12 << "\nr13: " << d.r13 << "\n"
           << "r21: " << d.r21 << "\nr22: " << d.r22 << "\nr23: " << d.r23 << "\n"
           << "r31: " << d.r31 << "\nr32: " << d.r32 << "\nr33: " << d.r33 << "\n";
    } else {
        os << "[unknown rotationTypes: " << d.rotationTypes << "]\n";
    }
    os << "t1: " << d.t1 << "\nt2: " << d.t2 << "\nt3: " << d.t3 << "\n"
       << "--------------------------------------------------\n";
    return os;
}

int loadExtrinsic(const std::string& binName, ExtrinsicData& extrinsicData, bool verbose) {
    std::ifstream inBin(binName, std::ios::binary);
    if (!inBin.is_open()) {
        std::cerr << "[calibration_dk] Failed to open extrinsic file: " << binName << "\n";
        return -1;
    }

    inBin.read(reinterpret_cast<char*>(&extrinsicData.binTypes),      sizeof(int));
    inBin.read(reinterpret_cast<char*>(&extrinsicData.rotationTypes), sizeof(int));

    if (extrinsicData.rotationTypes == 1) {
        inBin.read(reinterpret_cast<char*>(&extrinsicData.roll),  sizeof(double));
        inBin.read(reinterpret_cast<char*>(&extrinsicData.pitch), sizeof(double));
        inBin.read(reinterpret_cast<char*>(&extrinsicData.yaw),   sizeof(double));
    } else if (extrinsicData.rotationTypes == 2) {
        inBin.read(reinterpret_cast<char*>(&extrinsicData.r11), sizeof(double));
        inBin.read(reinterpret_cast<char*>(&extrinsicData.r12), sizeof(double));
        inBin.read(reinterpret_cast<char*>(&extrinsicData.r13), sizeof(double));
        inBin.read(reinterpret_cast<char*>(&extrinsicData.r21), sizeof(double));
        inBin.read(reinterpret_cast<char*>(&extrinsicData.r22), sizeof(double));
        inBin.read(reinterpret_cast<char*>(&extrinsicData.r23), sizeof(double));
        inBin.read(reinterpret_cast<char*>(&extrinsicData.r31), sizeof(double));
        inBin.read(reinterpret_cast<char*>(&extrinsicData.r32), sizeof(double));
        inBin.read(reinterpret_cast<char*>(&extrinsicData.r33), sizeof(double));
    } else {
        std::cerr << "[calibration_dk] Unknown rotationTypes (" << extrinsicData.rotationTypes
                  << ") in: " << binName << "\n";
        return -1;
    }

    inBin.read(reinterpret_cast<char*>(&extrinsicData.t1), sizeof(double));
    inBin.read(reinterpret_cast<char*>(&extrinsicData.t2), sizeof(double));
    inBin.read(reinterpret_cast<char*>(&extrinsicData.t3), sizeof(double));

    if (verbose) {
        std::cout << extrinsicData << "\n";
    }

    return 0;
}

int saveExtrinsic(const std::string& binName, const ExtrinsicData& extrinsicData) {
    if (binName.empty()) {
        std::cerr << "[calibration_dk] saveExtrinsic: binName is empty.\n";
        return -1;
    }

    std::ofstream outBin(binName, std::ios::out | std::ios::binary);
    if (!outBin.is_open()) {
        std::cerr << "[calibration_dk] Failed to open file for writing: " << binName << "\n";
        return -1;
    }

    int binTypes      = extrinsicData.binTypes;
    int rotationTypes = extrinsicData.rotationTypes;
    outBin.write(reinterpret_cast<const char*>(&binTypes),      sizeof(int));
    outBin.write(reinterpret_cast<const char*>(&rotationTypes), sizeof(int));

    if (extrinsicData.rotationTypes == 1) {
        double roll = extrinsicData.roll, pitch = extrinsicData.pitch, yaw = extrinsicData.yaw;
        outBin.write(reinterpret_cast<const char*>(&roll),  sizeof(double));
        outBin.write(reinterpret_cast<const char*>(&pitch), sizeof(double));
        outBin.write(reinterpret_cast<const char*>(&yaw),   sizeof(double));
    } else if (extrinsicData.rotationTypes == 2) {
        double r11 = extrinsicData.r11, r12 = extrinsicData.r12, r13 = extrinsicData.r13;
        double r21 = extrinsicData.r21, r22 = extrinsicData.r22, r23 = extrinsicData.r23;
        double r31 = extrinsicData.r31, r32 = extrinsicData.r32, r33 = extrinsicData.r33;
        outBin.write(reinterpret_cast<const char*>(&r11), sizeof(double));
        outBin.write(reinterpret_cast<const char*>(&r12), sizeof(double));
        outBin.write(reinterpret_cast<const char*>(&r13), sizeof(double));
        outBin.write(reinterpret_cast<const char*>(&r21), sizeof(double));
        outBin.write(reinterpret_cast<const char*>(&r22), sizeof(double));
        outBin.write(reinterpret_cast<const char*>(&r23), sizeof(double));
        outBin.write(reinterpret_cast<const char*>(&r31), sizeof(double));
        outBin.write(reinterpret_cast<const char*>(&r32), sizeof(double));
        outBin.write(reinterpret_cast<const char*>(&r33), sizeof(double));
    } else {
        std::cerr << "[calibration_dk] Unknown rotationTypes (" << extrinsicData.rotationTypes
                  << ") — file may be incomplete: " << binName << "\n";
        return -1;
    }

    double t1 = extrinsicData.t1, t2 = extrinsicData.t2, t3 = extrinsicData.t3;
    outBin.write(reinterpret_cast<const char*>(&t1), sizeof(double));
    outBin.write(reinterpret_cast<const char*>(&t2), sizeof(double));
    outBin.write(reinterpret_cast<const char*>(&t3), sizeof(double));

    return 0;
}

// ─── distinguishBinType ───────────────────────────────────────────────────────

int distinguishBinType(const std::string& binName) {
    std::ifstream inBin(binName, std::ios::binary);
    if (!inBin.is_open()) {
        std::cerr << "[calibration_dk] Failed to open file: " << binName << "\n";
        return -1;
    }
    int binType = -1;
    inBin.read(reinterpret_cast<char*>(&binType), sizeof(int));
    return binType;
}
