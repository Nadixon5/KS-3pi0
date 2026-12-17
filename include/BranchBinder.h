#pragma once

#include "TChain.h"
#include "EventData.h"

bool bindCommonBranches(TChain& chain, EventData& event);

bool bindMCTruthBranches(TChain& chain, EventData& event);