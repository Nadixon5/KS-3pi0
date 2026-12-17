#include "Selection.h"
#include "AnalysisConfig.h"

bool passCommonSelection(const EventData& event)
{
    if(event.npronti < 0 ||
       event.npronti > Config::maxPromptClusters)
        return false;

    if(event.Ecltag == 0)
        return false;

    if((event.filfowd & Config::filfoMask) == 0)
        return false;

    if(event.Crflag <= 0)
        return false;

    if(event.vetocos > 0)
        return false;

    if(event.nsel[0] > 0)
        return false;

    // Raw KL-crash energy cut: mandatory
    if(event.poso[4] > Config::maxRawCrashEnergy)
        return false;

    return true;
}

bool classifyMCEvent(
    const EventData& event,
    MCClassification& result
)
{
    const int n = static_cast<int>(event.npronti);

    if (n < 0 || n > Config::maxPromptClusters)
        return false;

    result = {};

    int clusterNumber[10]{};
    int parentPhoton[10]{};

    // Odpowiednik Accidental_Splitting z sh_nt_ana.f
    for (int i = 0; i < n; ++i) {

        const int cluster = event.speng[i];

        clusterNumber[i] = cluster;

        // W Fortranie klastry o indeksie <= 0 są pomijane.
        if (cluster <= 0)
            continue;

        if (cluster > 100)
            return false;

        // Fortran: pnum1(icl1)
        // C++: indeksowanie tablic zaczyna się od zera.
        const int parent = event.pnum1[cluster - 1];

        parentPhoton[i] = parent;

        if (parent == 0)
            ++result.nAccidentals;
    }

    // Liczenie par splittingowych.
    // Trzy klastry pochodzące od jednego fotonu dają 3 pary.
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {

            if (clusterNumber[i] <= 0 || clusterNumber[j] <= 0)
                continue;

            if (parentPhoton[i] > 0 &&
                parentPhoton[j] > 0 &&
                parentPhoton[i] == parentPhoton[j] &&
                clusterNumber[i] != clusterNumber[j]) {

                ++result.nSplittingPairs;
            }
        }
    }

    result.nPromptTrue =
        n - result.nAccidentals - result.nSplittingPairs;

    // Fakes — dokładnie warunek z sh_nt_ana.f.
    const bool isFake =
        (event.nsel[0] > 0 &&
         event.Klwordmc != 0 &&
         event.Klwordmc != 10)
        || event.phidec != 2
        || event.Kswordmc == 2312;

    // Kolejność kategorii zgodna z Fortranem.
    if (isFake) {
        result.category = MCCategory::Fakes;
    }
    else if (result.nAccidentals == 2) {
        result.category = MCCategory::TwoA;
    }
    else if (result.nAccidentals == 1 &&
             result.nSplittingPairs == 1) {
        result.category = MCCategory::OneAOneS;
    }
    else if (result.nSplittingPairs == 2) {
        result.category = MCCategory::TwoS;
    }
    else if (result.nAccidentals > 2) {
        result.category = MCCategory::SixA;
    }
    else {
        result.category = MCCategory::Others;
    }

    return true;
}