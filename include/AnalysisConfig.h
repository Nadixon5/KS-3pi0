#pragma once

namespace Config {

    constexpr const char* treeName = "KS_3PI0/h1";

    constexpr const char* mcFiles =
        "/home/nadusia/Documents/KLOE-2_analysis/mc/*.root";

    constexpr const char* dataFiles =
        "/home/nadusia/Documents/KLOE-2_analysis/data/*.root";

    constexpr double maxRawCrashEnergy = 650.0;

    constexpr unsigned int filfoMask = (1u << 20);

    constexpr int maxPromptClusters = 10;
}