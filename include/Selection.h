#pragma once

#include "EventData.h"

bool passCommonSelection(const EventData& event);

enum class MCCategory {
    Fakes = 0,
    TwoA,
    OneAOneS,
    TwoS,
    SixA,
    Others
};

struct MCClassification {
    MCCategory category;
    int nAccidentals = 0;
    int nSplittingPairs = 0;
    int nPromptTrue = 0;
};

bool classifyMCEvent(
    const EventData& event,
    MCClassification& result
);