/******************************************************************************
 *   Copyright (C) 2019 GSI Helmholtzzentrum für Schwerionenforschung GmbH    *
 *   Copyright (C) 2019-2025 Members of R3B Collaboration                     *
 *                                                                            *
 *             This software is distributed under the terms of the            *
 *                 GNU General Public Licence (GPL) version 3,                *
 *                    copied verbatim in the file "LICENSE".                  *
 *                                                                            *
 * In applying this license GSI does not waive the privileges and immunities  *
 * granted to it by virtue of its status as an Intergovernmental Organization *
 * or submit itself to any jurisdiction.                                      *
 ******************************************************************************/

// Simulation of CALIFA p2p with the G-249 vacuum chamber + FOOTs geometry.

void run_sim(int nEvents = 100000) {

  TString transport = "TGeant4";
  TString outFile = "results/simu.root";
  TString parFile = "results/para.root";

  Int_t randomSeed = 0; // 0 for time-dependent random numbers

  // ------------------------------------------------------------------------
  TString dir = gSystem->Getenv("VMCWORKDIR");
  TString pardir = dir + "/../params/";
  pardir.ReplaceAll("//", "/");

  TString r3b_geomdir = dir + "/geometry/";
  gSystem->Setenv("GEOMPATH", r3b_geomdir.Data());
  r3b_geomdir.ReplaceAll("//", "/");

  TString r3b_pardir = pardir + "/geometry/";
  r3b_pardir.ReplaceAll("//", "/");

  TString r3b_confdir = dir + "/gconfig/";
  gSystem->Setenv("CONFIG_DIR", r3b_confdir.Data());
  r3b_confdir.ReplaceAll("//", "/");

  // -----   Timer   --------------------------------------------------------
  TStopwatch timer;
  timer.Start();

  // -----   Create simulation run   ----------------------------------------
  FairRunSim *run = new FairRunSim();
  run->SetName(transport);            // Transport engine
  run->SetOutputFile(outFile.Data()); // Output file
  FairRuntimeDb *rtdb = run->GetRuntimeDb();

  UInt_t runId = 1;
  rtdb->initContainers(runId);

  // -----   Create media   -------------------------------------------------
  run->SetMaterials("media_r3b.geo"); // Materials

  // -----   Create R3B geometry --------------------------------------------
  // R3B Cave definition
  FairModule *cave = new R3BCave("CAVE");
  cave->SetGeometryFileName("r3b_cave.geo");
  run->AddModule(cave);

  //////////////////// DETECTORS //////////////////////////////

  // --------------- CALIFA ------------------------------------
  auto *calsim = new R3BCalifa("/nucl_lustre/pablogrusell/outro/"
                               "g4_gamma_detector/geo/detector_geo.root");
  run->AddModule(calsim);

  // -----   Create PrimaryGenerator   --------------------------------------
  auto gammaGen = new R3BGammaGenerator("Co60", "Co60 gamma cascade");

  gammaGen->SetEnergyLevel(0, 0.0);
  gammaGen->SetEnergyLevel(1, 1.3325e-3);
  gammaGen->SetEnergyLevel(2, 2.5057e-3);
  gammaGen->SetBranchingRatio(2, 1, 0.9985, true);
  gammaGen->SetBranchingRatio(2, 0, 0.0015, true);
  gammaGen->SetBranchingRatio(1, 0, 1.0, true);
  gammaGen->SetInitialLevel(2);

  auto primGen = new FairPrimaryGenerator();
  primGen->AddGenerator(gammaGen);

  run->SetGenerator(primGen);
  run->SetStoreTraj(true);

  auto califaDig = new R3BCalifaDigitizer();
  califaDig->SetNonUniformity(1.);
  califaDig->SetExpGammaEnergyRes(6.);
  califaDig->SetComponentRes(6.);             // MeV
  califaDig->SetDetectionThreshold(0.000010); // GeV
  run->AddTask(califaDig);

  // -----   Initialize simulation run   ------------------------------------
  run->Init();
  TVirtualMC::GetMC()->SetRandom(new TRandom3(randomSeed));

  // ------  Increase nb of step for CALO
  Int_t nSteps = -15000;
  TVirtualMC::GetMC()->SetMaxNStep(nSteps);

  // -----   Runtime database   ---------------------------------------------
  Bool_t kParameterMerged = kTRUE;
  FairParRootFileIo *parOut = new FairParRootFileIo(kParameterMerged);
  parOut->open(parFile.Data());
  rtdb->setOutput(parOut);
  rtdb->saveOutput();
  rtdb->print();

  // -----   Start run   ----------------------------------------------------
  if (nEvents > 0) {
    run->Run(nEvents);
  }

  // -----   Finish   -------------------------------------------------------
  timer.Stop();
  Double_t rtime = timer.RealTime();
  Double_t ctime = timer.CpuTime();
  cout << endl << endl;
  cout << "Macro finished succesfully." << endl;
  cout << "Output file is " << outFile << endl;
  cout << "Parameter file is " << parFile << endl;
  cout << "Real time " << rtime << " s, CPU time " << ctime << "s" << endl
       << endl;

  cout << " Test passed" << endl;
  cout << " All ok " << endl;
}
