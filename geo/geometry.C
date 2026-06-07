#include <TFile.h>
#include <TGeoManager.h>
#include <TGeoMatrix.h>
#include <TGeoVolume.h>

void geometry() {
  TString geoPath = gSystem->Getenv("VMCWORKDIR");

  auto geoLoad = new FairGeoLoader("TGeo", "FairGeoLoader");
  auto geoFace = geoLoad->getGeoInterface();
  TString medFile = geoPath + "/geometry/media_r3b.geo";
  medFile.ReplaceAll("//", "/");
  geoFace->setMediaFile(medFile.Data());
  geoFace->readMedia();

  auto gGeoMan = gGeoManager;
  auto geoMedia = geoFace->getMedia();
  auto geoBuild = geoLoad->getGeoBuilder();

  auto mVac = geoMedia->getMedium("vacuum");
  if (!mVac)
    Fatal("geometry", "Medium vacuum not found in media_r3b.geo");
  geoBuild->createMedium(mVac);

  auto mCsI = geoMedia->getMedium("CsI");
  if (!mCsI)
    Fatal("geometry", "Medium CsI not found in media_r3b.geo");
  geoBuild->createMedium(mCsI);

  auto mAir = geoMedia->getMedium("Air");
  if (!mAir)
    Fatal("geometry", "Medium Air not found in media_r3b.geo");
  geoBuild->createMedium(mAir);

  auto mTfl = geoMedia->getMedium("Tefflon");
  if (!mTfl)
    Fatal("geometry", "Medium Tefflon not found in media_r3b.geo");
  geoBuild->createMedium(mTfl);

  auto mCar = geoMedia->getMedium("CarbonFibre");
  if (!mCar)
    Fatal("geometry", "Medium CarbonFibre not found in media_r3b.geo");
  geoBuild->createMedium(mCar);

  gGeoMan = (TGeoManager *)gROOT->FindObject("FAIRGeom");
  gGeoMan->SetName("gammaDetector");

  auto pCsIMed = gGeoMan->GetMedium("CsI");
  auto pAirMed = gGeoMan->GetMedium("Air");
  auto pTflMed = gGeoMan->GetMedium("Tefflon");
  auto pCarMed = gGeoMan->GetMedium("CarbonFibre");

  auto top = new TGeoVolumeAssembly("TOP");
  gGeoMan->SetTopVolume(top);

  auto pWorld = new TGeoVolumeAssembly("CalifaWorld");
  top->AddNode(pWorld, 0);

  const double wrap = 0.0065;  // coating thickness  (65 μm)
  const double cfGap = 0.05;   // air gap between coating and detector
  const double cfThick = 0.05; // thickness of the carbon fiber
  const double gap = 5.0;      // gap between detectors

  // ///
  //  CRISTAL 1: 10×10×10 cm => crystalId = 1
  // ///
  {
    const double hx = 5.0, hy = 5.0, hz = 5.0;
    const double zPos = -(hz + gap / 2.);

    auto alv = gGeoMan->MakeBox(
        "Alveolus_01", pCarMed, hx + wrap + cfGap + cfThick,
        hy + wrap + cfGap + cfThick, hz + wrap + cfGap + cfThick);

    auto inner = gGeoMan->MakeBox("InnerAlv_01", pAirMed, hx + wrap + cfGap,
                                  hy + wrap + cfGap, hz + wrap + cfGap);

    auto wrapVol = gGeoMan->MakeBox("WrapCry_01_1", pTflMed, hx + wrap,
                                    hy + wrap, hz + wrap);

    auto crystal = gGeoMan->MakeBox("Crystal_01_1", pCsIMed, hx, hy, hz);
    crystal->SetLineColor(kBlue);

    wrapVol->AddNode(crystal, 0);
    inner->AddNode(wrapVol, 0);
    alv->AddNode(inner, 0);

    pWorld->AddNode(alv, 0, new TGeoTranslation(0., 0., zPos));
  }

  // =========================================================================
  //  CRISTAL 2: 2×2×10 cm  => crystalId = 33
  // =========================================================================
  {
    const double hx = 1.0, hy = 1.0, hz = 5.0;
    const double zPos = +(hz + gap / 2.);

    auto alv = gGeoMan->MakeBox(
        "Alveolus_02", pCarMed, hx + wrap + cfGap + cfThick,
        hy + wrap + cfGap + cfThick, hz + wrap + cfGap + cfThick);

    auto inner = gGeoMan->MakeBox("InnerAlv_02", pAirMed, hx + wrap + cfGap,
                                  hy + wrap + cfGap, hz + wrap + cfGap);

    auto wrapVol = gGeoMan->MakeBox("WrapCry_02_1", pTflMed, hx + wrap,
                                    hy + wrap, hz + wrap);

    auto crystal = gGeoMan->MakeBox("Crystal_02_1", pCsIMed, hx, hy, hz);
    crystal->SetLineColor(kRed);

    wrapVol->AddNode(crystal, 0);
    inner->AddNode(wrapVol, 0);
    alv->AddNode(inner, 0);

    pWorld->AddNode(alv, 0, new TGeoTranslation(0., 0., zPos));
  }

  // === Cerrar y guardar ===
  gGeoMan->CloseGeometry();
  gGeoMan->CheckOverlaps(0.001);
  gGeoMan->PrintOverlaps();

  TFile geoFile("detector_geo.root", "RECREATE");
  top->Write();
  geoFile.Close();
}