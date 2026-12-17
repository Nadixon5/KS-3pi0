
#include "BranchBinder.h"

#include <iostream>
#include <string>

namespace {

bool bindBranch(TChain& chain, const char* name, void* address)
{
    if (!chain.GetBranch(name)) {
        std::cerr << "ERROR: Missing branch: " << name << '\n';
        return false;
    }

    const int status = chain.SetBranchAddress(name, address);

    if (status < 0) {
        std::cerr << "ERROR: Cannot bind branch: " << name
                  << " (status = " << status << ")\n";
        return false;
    }

    return true;
}

}

bool bindCommonBranches(TChain& chain, EventData& event)
{
    bool ok = true;

    ok &= bindBranch(chain, "coord",    event.coord);
    ok &= bindBranch(chain, "energ",    event.energ);
    ok &= bindBranch(chain, "Vp",       event.Vp);
    ok &= bindBranch(chain, "pshortcr", event.pshortcr);

    ok &= bindBranch(chain, "beta",     &event.beta);
    ok &= bindBranch(chain, "poso",     event.poso);

    ok &= bindBranch(chain, "npronti",  &event.npronti);
    ok &= bindBranch(chain, "vetocos",  &event.vetocos);
    ok &= bindBranch(chain, "Crflag",   &event.Crflag);

    ok &= bindBranch(chain, "filfowd",  &event.filfowd);
    ok &= bindBranch(chain, "Ecltag",   &event.Ecltag);
    ok &= bindBranch(chain, "nsel",     event.nsel);

    return ok;
}

bool bindMCTruthBranches(TChain& chain, EventData& event)
{
    bool ok = true;

    ok &= bindBranch(chain, "phiwordmc", &event.phiwordmc);
    ok &= bindBranch(chain, "Kswordmc",  &event.Kswordmc);
    ok &= bindBranch(chain, "Klwordmc",  &event.Klwordmc);

    ok &= bindBranch(chain, "phidec",   &event.phidec);
    ok &= bindBranch(chain, "lxy",      &event.lxy);

    ok &= bindBranch(chain, "pnum1",    event.pnum1);
    ok &= bindBranch(chain, "speng",    event.speng);

    return ok;
}
