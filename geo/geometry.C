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
  geoBuild->createMedium(mVac);

  auto mCsI = geoMedia->getMedium("CsI");
  geoBuild->createMedium(mCsI);

  auto mAir = geoMedia->getMedium("Air");
  geoBuild->createMedium(mAir);

  auto mTfl = geoMedia->getMedium("Tefflon");
  geoBuild->createMedium(mTfl);

  auto mCar = geoMedia->getMedium("CarbonFibre");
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

  const double halfSize = 5.0;
  const double gap = 5.0;
  const double zPos = halfSize + gap / 2.;
  const double wrap = 0.0065;

  for (int i = 0; i < 2; i++) {
    double z = (i == 0) ? -zPos : zPos;

    auto alv = gGeoMan->MakeBox("Alveolus_01", pCarMed, halfSize + wrap + 0.1,
                                halfSize + wrap + 0.1, halfSize + wrap + 0.1);

    auto inner =
        gGeoMan->MakeBox("InnerAlv_01", pAirMed, halfSize + wrap + 0.05,
                         halfSize + wrap + 0.05, halfSize + wrap + 0.05);

    auto wrapVol = gGeoMan->MakeBox("WrapCry_01_1", pTflMed, halfSize + wrap,
                                    halfSize + wrap, halfSize + wrap);

    auto crystal =
        gGeoMan->MakeBox("Crystal_01_1", pCsIMed, halfSize, halfSize, halfSize);
    crystal->SetLineColor(kBlue);

    wrapVol->AddNode(crystal, 0);
    inner->AddNode(wrapVol, 0);
    alv->AddNode(inner, 0);
    pWorld->AddNode(alv, i, new TGeoTranslation(0., 0., z));
  }

  gGeoMan->CloseGeometry();
  gGeoMan->CheckOverlaps(0.001);
  gGeoMan->PrintOverlaps();

  TFile geoFile("detector_geo.root", "RECREATE");
  top->Write();
  geoFile.Close();
}