#pragma once

#include "RtypesCore.h"

struct EventData {

    Float_t coord[10][5]{};
    Float_t energ[10]{};

    Float_t Vp[3]{};
    Float_t pshortcr[4]{};

    Float_t beta{};
    Float_t poso[5]{};

    Char_t npronti{};

    Int_t vetocos{};
    Int_t Crflag{};

    UInt_t filfowd{};
    UShort_t Ecltag{};

    UChar_t nsel[4]{};

    // MC truth information
    UInt_t phiwordmc{};
    UInt_t Kswordmc{};
    UInt_t Klwordmc{};

    Int_t phidec{};
    Float_t lxy{};

    Int_t pnum1[100]{};
    Int_t speng[10]{};

    // chi2fit: add here after checking its ROOT type
};