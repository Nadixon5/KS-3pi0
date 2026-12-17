
#include <iostream>
#include <filesystem>

#include "TChain.h"
#include "TFile.h"
#include "TH1D.h"
#include "TCanvas.h"
#include "TLorentzVector.h"

#include "AnalysisConfig.h"
#include "EventData.h"
#include "BranchBinder.h"
#include "Selection.h"

#include "TH1.h"
#include "TH2D.h"
#include "TROOT.h"
#include "TStyle.h"

#include <cmath>
#include <string>

#include <map>
#include <tuple>
#include <iomanip>

using namespace std;

// --------------------------------------------------
// Calculate invariant mass of six prompt photons
// --------------------------------------------------

bool calculateKS6Gamma(
    const EventData& event,
    TLorentzVector& KS
)
{
    if (event.npronti != 6) return false;

    KS.SetPxPyPzE(0.0, 0.0, 0.0, 0.0);

    for (int i = 0; i < 6; ++i) {

        const double x = event.coord[i][0] - event.Vp[0];
        const double y = event.coord[i][1] - event.Vp[1];
        const double z = event.coord[i][2] - event.Vp[2];

        const double E = event.energ[i];

        TVector3 r(x, y, z);

        if (r.Mag() <= 0.0) return false;

        TVector3 direction = r.Unit();

        TLorentzVector gamma;

        gamma.SetPxPyPzE(
            E * direction.X(),
            E * direction.Y(),
            E * direction.Z(),
            E
        );

        KS += gamma;
    }

    return true;
}

void SetMCStyle(TH1* h)
{
    if (!h) return;

    h->SetLineColor(kRed + 1);
    h->SetLineWidth(2);
    h->SetMarkerStyle(1);
    h->SetMarkerSize(0);
    h->SetStats(0);
}

void SetDataStyle(TH1* h)
{
    if (!h) return;

    h->SetMarkerStyle(20);
    h->SetMarkerSize(0.7);
    h->SetMarkerColor(kBlack);
    h->SetLineColor(kBlack);
    h->SetStats(0);
}

// Zabezpieczenie zakresu osi Y:
// maksimum uwzględnia MC, DATA i błędy punktów DATA.
void SetOverlayYMaximum(TH1* hMC, TH1* hData)
{
    if (!hMC || !hData) return;

    double yMax = 0.0;

    for (int bin = 1; bin <= hMC->GetNbinsX(); ++bin) {
        const double value =
            hMC->GetBinContent(bin) + hMC->GetBinError(bin);

        if (value > yMax) yMax = value;
    }

    for (int bin = 1; bin <= hData->GetNbinsX(); ++bin) {
        const double value =
            hData->GetBinContent(bin) + hData->GetBinError(bin);

        if (value > yMax) yMax = value;
    }

    if (yMax <= 0.0) yMax = 1.0;

    hMC->SetMinimum(0.0);
    hMC->SetMaximum(1.20 * yMax);
}

void DrawMCData(
    TH1* hMC,
    TH1* hData,
    TCanvas* canvas,
    const char* pdf
)
{
    if (!hMC || !hData || !canvas) return;

    SetMCStyle(hMC);
    SetDataStyle(hData);

    // Najpierw ustalamy skalę na podstawie OBU histogramów.
    SetOverlayYMaximum(hMC, hData);

    canvas->Clear();

    hMC->Draw("HIST");
    hData->Draw("E1 SAME");

    canvas->Modified();
    canvas->Update();
    canvas->Print(pdf);
}

// --------------------------------------------------
// Main analysis
// --------------------------------------------------

int main()
{
    cout << "Starting KS -> 3pi0 analysis..." << endl;

    // Create output directory
    filesystem::create_directories("output");

    // --------------------------------------------------
    // Create MC and DATA chains
    // --------------------------------------------------

    TChain mc(Config::treeName);
    TChain data(Config::treeName);

    const int nFilesMC = mc.Add(Config::mcFiles);
    const int nFilesData = data.Add(Config::dataFiles);

    cout << "\nMC files added: " << nFilesMC << endl;
    cout << "DATA files added: " << nFilesData << endl;

    if (nFilesMC == 0 || nFilesData == 0) {
        cerr << "ERROR: No input files found." << endl;
        return 1;
    }

    const Long64_t nEntriesMC = mc.GetEntries();
    const Long64_t nEntriesData = data.GetEntries();

    cout << "\nMC entries: " << nEntriesMC << endl;
    cout << "DATA entries: " << nEntriesData << endl;


    // --------------------------------------------------
    // Create event structures and bind branches
    // --------------------------------------------------

    EventData mcEvent{};
    EventData dataEvent{};

    if (!bindCommonBranches(mc, mcEvent) ||
        !bindMCTruthBranches(mc, mcEvent)) {
        cerr << "ERROR: MC branch binding failed." << endl;
        return 1;
    }

    if (!bindCommonBranches(data, dataEvent)) {
        cerr << "ERROR: DATA branch binding failed." << endl;
        return 1;
    }

    cout << "\nBranches successfully connected." << endl;


    // --------------------------------------------------
    // Histograms
    // --------------------------------------------------

    TH1D hBetaMC(
        "hBetaMC",
        "KL beta;#beta;Events",
        110, 0.17, 0.28
    );

    TH1D hBetaData(
        "hBetaData",
        "KL beta;#beta;Events",
        110, 0.17, 0.28
    );

    TH1D hEcrashMC(
        "hEcrashMC",
        "KL crash energy;E_{crash} [MeV];Events",
        110, 70, 650
    );

    TH1D hEcrashData(
        "hEcrashData",
        "KL crash energy;E_{crash} [MeV];Events",
        110, 70, 650
    );

    TH1D hMass6GammaMC(
        "hMass6GammaMC",
        "Six-photon invariant mass;M_{6#gamma} [MeV];Events",
        150, 200, 1200
    );

    TH1D hMass6GammaData(
        "hMass6GammaData",
        "Six-photon invariant mass;M_{6#gamma} [MeV];Events",
        150, 200, 1200
    );

    TH1D* hDeltaEMC = new TH1D(
        "hDeltaEMC",
        "#Delta E_{K_{S}};#Delta E [MeV];Events",
        160, -550, 300
    );

    TH1D* hDeltaEData = new TH1D(
        "hDeltaEData",
        "#Delta E_{K_{S}};#Delta E [MeV];Events",
        160, -550, 300
    );

    TH1D* hDeltaPxMC = new TH1D(
        "hDeltaPxMC",
        "#Delta P_{x};#Delta P_{x} [MeV/c];Events",
        170, -350, 300
    );

    TH1D* hDeltaPxData = new TH1D(
        "hDeltaPxData",
        "#Delta P_{x};#Delta P_{x} [MeV/c];Events",
        170, -350, 300
    );

    TH1D* hDeltaPyMC = new TH1D(
        "hDeltaPyMC",
        "#Delta P_{y};#Delta P_{y} [MeV/c];Events",
        170, -300, 300
    );

    TH1D* hDeltaPyData = new TH1D(
        "hDeltaPyData",
        "#Delta P_{y};#Delta P_{y} [MeV/c];Events",
        170, -300, 300
    );

    TH1D* hDeltaPzMC = new TH1D(
        "hDeltaPzMC",
        "#Delta P_{z};#Delta P_{z} [MeV/c];Events",
        170, -380, 350
    );

    TH1D* hDeltaPzData = new TH1D(
        "hDeltaPzData",
        "#Delta P_{z};#Delta P_{z} [MeV/c];Events",
        170, -380, 350
    );

    TH2D* hBetaVsEcrashMC = new TH2D(
        "hBetaVsEcrashMC",
        "MC;#beta;E_{KL crash} [MeV]",
        100, 0.17, 0.28,
        100, 100, 700
    );

    TH2D* hBetaVsEcrashData = new TH2D(
        "hBetaVsEcrashData",
        "DATA;#beta;E_{KL crash} [MeV]",
        100, 0.17, 0.28,
        100, 100, 700
    );

    // --------------------------------------------------
    // MC categories
    // --------------------------------------------------

    const int nMCCategories = 6;

    const char* mcCategoryNames[nMCCategories] = {
        "Fakes", "2A", "1A1S", "2S", "6A", "Others"
    };

    TH1D* hMCCategoryCounts = new TH1D(
        "hMCCategoryCounts",
        "MC categories;Category;Events",
        nMCCategories, 0.5, nMCCategories + 0.5
    );

    TH1D* hMass6GammaMCByCategory[nMCCategories]{};

    for (int i = 0; i < nMCCategories; ++i) {

        hMCCategoryCounts->GetXaxis()->SetBinLabel(
            i + 1, mcCategoryNames[i]
        );

        const string histName =
            string("hMass6GammaMC_") + mcCategoryNames[i];

        // Kopia histogramu masy MC z identycznym binningiem.
        hMass6GammaMCByCategory[i] =
            static_cast<TH1D*>(hMass6GammaMC.Clone(histName.c_str()));

        hMass6GammaMCByCategory[i]->Reset();

        const string histTitle =
            string("K_{S} mass - ") + mcCategoryNames[i] +
            ";M_{6#gamma} [MeV];Events";

        hMass6GammaMCByCategory[i]->SetTitle(histTitle.c_str());
    }


    // --------------------------------------------------
    // MC loop
    // --------------------------------------------------

    Long64_t mcAfterCuts = 0;
    Long64_t mcExactly6 = 0;

    cout << "\nProcessing MC..." << endl;

    using MCKey = tuple<UInt_t, UInt_t, UInt_t, Int_t>;
    map<MCKey, Long64_t> mcTypes6AAfterCuts;

    Long64_t mc6AAfterCuts = 0;

    for (Long64_t i = 0; i < nEntriesMC; i++) {

        mc.GetEntry(i);

        if (!passCommonSelection(mcEvent))
            continue;

        mcAfterCuts++;

        // Klasyfikujemy dopiero zdarzenia po common cuts.
        MCClassification mcClassification{};
        const bool hasMCClassification =
            classifyMCEvent(mcEvent, mcClassification);

        // Wybieramy wyłącznie zdarzenia 6A z dokładnie 6 klastrami.
        if (mcEvent.npronti == 6 &&
            hasMCClassification &&
            static_cast<int>(mcClassification.category) == 4) {

            ++mc6AAfterCuts;

            MCKey key = {
                mcEvent.Kswordmc,
                mcEvent.phiwordmc,
                mcEvent.Klwordmc,
                mcEvent.phidec
            };

            mcTypes6AAfterCuts[key]++;
        }
        if (mcEvent.npronti == 6) {

        ++mcExactly6;

        // Klasyfikacja zdarzenia MC.
        int categoryIndex = -1;

        if (hasMCClassification) {

            categoryIndex =
                static_cast<int>(mcClassification.category);

            hMCCategoryCounts->Fill(categoryIndex + 1);
        }

        hBetaMC.Fill(mcEvent.beta);
        hEcrashMC.Fill(mcEvent.poso[4]);
        hBetaVsEcrashMC->Fill(mcEvent.beta, mcEvent.poso[4]);

        TLorentzVector KS6Gamma;

        if (calculateKS6Gamma(mcEvent, KS6Gamma)) {

            const double mass6 = KS6Gamma.M();

            hMass6GammaMC.Fill(mass6);

            if (categoryIndex >= 0) {
                hMass6GammaMCByCategory[categoryIndex]->Fill(mass6);
            }

            TLorentzVector KScr;

            KScr.SetPxPyPzE(
                mcEvent.pshortcr[0],
                mcEvent.pshortcr[1],
                mcEvent.pshortcr[2],
                mcEvent.pshortcr[3]
            );

            hDeltaEMC->Fill(KScr.E() - KS6Gamma.E());
            hDeltaPxMC->Fill(KScr.Px() - KS6Gamma.Px());
            hDeltaPyMC->Fill(KScr.Py() - KS6Gamma.Py());
            hDeltaPzMC->Fill(KScr.Pz() - KS6Gamma.Pz());
        }
    }

        if (i % 1000000 == 0)
            cout << "MC processed: " << i << " / "
                 << nEntriesMC << endl;
    }

    // --------------------------------------------------
    // Print MC truth codes
    // --------------------------------------------------

    auto printMCTypes = [](
        const char* title,
        const map<MCKey, Long64_t>& counts
    ) {
        cout << "\n============================================\n";
        cout << title << '\n';
        cout << "============================================\n";

        cout << left
            << setw(12) << "Kswordmc"
            << setw(12) << "phiwordmc"
            << setw(12) << "Klwordmc"
            << setw(12) << "phidec"
            << setw(12) << "Events"
            << '\n';

        for (const auto& item : counts) {

            const MCKey& key = item.first;
            const Long64_t n = item.second;

            cout << left
                << setw(12) << get<0>(key)
                << setw(12) << get<1>(key)
                << setw(12) << get<2>(key)
                << setw(12) << get<3>(key)
                << setw(12) << n
                << '\n';
        }
    };

    printMCTypes(
        "MC 6A events with exactly 6 prompt clusters AFTER common cuts",
        mcTypes6AAfterCuts
    );

    cout << "\nTotal 6A events after common cuts, npronti == 6: "
        << mc6AAfterCuts << '\n';

    std::cout << "\n===== MC CATEGORY COUNTS =====\n";

    double totalByCategory = 0.0;

    for (int i = 0; i < nMCCategories; ++i) {

        const double count = hMCCategoryCounts->GetBinContent(i + 1);

        std::cout << mcCategoryNames[i] << ": "
                << count << '\n';

        totalByCategory += count;
    }

    std::cout << "Total classified: "
            << totalByCategory << '\n';

    std::cout << "All MC 6gamma: "
            << hMass6GammaMC.GetEntries() << '\n';

    // --------------------------------------------------
    // DATA loop
    // --------------------------------------------------

    Long64_t dataAfterCuts = 0;
    Long64_t dataExactly6 = 0;

    cout << "\nProcessing DATA..." << endl;

    for (Long64_t i = 0; i < nEntriesData; i++) {

        data.GetEntry(i);


        if (!passCommonSelection(dataEvent))
            continue;

        dataAfterCuts++;

        if (dataEvent.npronti == 6) {
        ++dataExactly6;

        hBetaData.Fill(dataEvent.beta);
        hEcrashData.Fill(dataEvent.poso[4]);
        hBetaVsEcrashData->Fill(dataEvent.beta, dataEvent.poso[4]);

        TLorentzVector KS6Gamma;

        if (calculateKS6Gamma(dataEvent, KS6Gamma)) {

            hMass6GammaData.Fill(KS6Gamma.M());

            TLorentzVector KScr;

            KScr.SetPxPyPzE(
                dataEvent.pshortcr[0],
                dataEvent.pshortcr[1],
                dataEvent.pshortcr[2],
                dataEvent.pshortcr[3]
            );

            hDeltaEData->Fill(KScr.E() - KS6Gamma.E());
            hDeltaPxData->Fill(KScr.Px() - KS6Gamma.Px());
            hDeltaPyData->Fill(KScr.Py() - KS6Gamma.Py());
            hDeltaPzData->Fill(KScr.Pz() - KS6Gamma.Pz());
        }
    }

        if (i % 1000000 == 0)
            cout << "DATA processed: " << i << " / "
                 << nEntriesData << endl;
    }

    // --------------------------------------------------
    // Print cut-flow
    // --------------------------------------------------

    cout << "\n======================================" << endl;
    cout << "MC after common cuts: "
         << mcAfterCuts << endl;

    cout << "MC with exactly 6 prompt clusters: "
         << mcExactly6 << endl;

    cout << "DATA after common cuts: "
         << dataAfterCuts << endl;

    cout << "DATA with exactly 6 prompt clusters: "
         << dataExactly6 << endl;
    cout << "======================================" << endl;

    // --------------------------------------------------
    // Save histograms to ROOT file
    // --------------------------------------------------

    TFile outputFile(
        "output/KS3Pi0_preliminary.root",
        "RECREATE"
    );

    hBetaMC.Write();
    hBetaData.Write();

    hEcrashMC.Write();
    hEcrashData.Write();

    hMass6GammaMC.Write();
    hMass6GammaData.Write();

    hDeltaEMC->Write();
    hDeltaEData->Write();

    hDeltaPxMC->Write();
    hDeltaPxData->Write();

    hDeltaPyMC->Write();
    hDeltaPyData->Write();

    hDeltaPzMC->Write();
    hDeltaPzData->Write();

    hBetaVsEcrashMC->Write();
    hBetaVsEcrashData->Write();

    hMCCategoryCounts->Write();

    for (int i = 0; i < nMCCategories; ++i) {
        hMass6GammaMCByCategory[i]->Write();
    }

    outputFile.Close();

    // --------------------------------------------------
    // Save plots to one PDF
    // --------------------------------------------------

    gROOT->SetBatch(kTRUE);

    // gStyle->SetOptStat(111111);
    gStyle->SetCanvasDefW(800);
    gStyle->SetCanvasDefH(800);

    gStyle->SetPadLeftMargin(0.12);
    gStyle->SetPadRightMargin(0.05);
    gStyle->SetPadBottomMargin(0.12);
    gStyle->SetPadTopMargin(0.073);

    gStyle->SetTitleSize(0.041, "XY");
    gStyle->SetLabelSize(0.040, "XY");
    gStyle->SetTitleOffset(1.2, "X");
    gStyle->SetTitleOffset(1.3, "Y");
    
    const char* pdfName = "output/KS3Pi0_preliminary.pdf";

    TCanvas* canvas = new TCanvas(
        "canvas",
        "KS -> 3pi0 preliminary analysis",
        800,
        800
    );

    // Otwarcie wielostronicowego PDF.
    canvas->Print(Form("%s[", pdfName));

    // Beta
    DrawMCData(&hBetaMC, &hBetaData, canvas, pdfName);

    // Energia KL crash
    DrawMCData(&hEcrashMC, &hEcrashData, canvas, pdfName);

    // Masa sześciu fotonów
    DrawMCData(&hMass6GammaMC, &hMass6GammaData,canvas,pdfName);

    // Delta E
    DrawMCData(hDeltaEMC, hDeltaEData, canvas, pdfName);

    // Delta Px
    DrawMCData(hDeltaPxMC, hDeltaPxData, canvas, pdfName);

    // Delta Py
    DrawMCData(hDeltaPyMC, hDeltaPyData, canvas, pdfName);

    // Delta Pz
    DrawMCData(hDeltaPzMC, hDeltaPzData, canvas, pdfName);

    // Beta vs KL crash energy - MC
    canvas->Clear();
    hBetaVsEcrashMC->SetStats(0);
    hBetaVsEcrashMC->Draw("COLZ");
    canvas->Modified();
    canvas->Update();
    canvas->Print(pdfName);

    // Beta vs KL crash energy - DATA
    canvas->Clear();
    hBetaVsEcrashData->SetStats(0);
    hBetaVsEcrashData->Draw("COLZ");
    canvas->Modified();
    canvas->Update();
    canvas->Print(pdfName);

    // Zamknięcie wielostronicowego PDF.
    canvas->Print(Form("%s]", pdfName));

    delete canvas;

    cout << "\nAnalysis finished." << endl;
    cout << "Output saved in output/." << endl;

    return 0;
}
