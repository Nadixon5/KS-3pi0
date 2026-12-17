#pragma once

namespace Config {

    constexpr const char* treeName = "KS_3PI0/h1";

    constexpr const char* mcFiles =
        "/home/nadusia/UJ_Physics/master_KLOE2/KS-3pi0/DANE/mc/*.root";

    constexpr const char* dataFiles =
        "/home/nadusia/UJ_Physics/master_KLOE2/KS-3pi0/DANE/data/*.root";

    constexpr double maxRawCrashEnergy = 650.0;

    constexpr unsigned int filfoMask = (1u << 20);

    constexpr int maxPromptClusters = 10;
}