//
// ********************************************************************
// * License and Disclaimer                                           *
// *                                                                  *
// * The  Geant4 software  is  copyright of the Copyright Holders  of *
// * the Geant4 Collaboration.  It is provided  under  the terms  and *
// * conditions of the Geant4 Software License,  included in the file *
// * LICENSE and available at  http://cern.ch/geant4/license .  These *
// * include a list of copyright holders.                             *
// *                                                                  *
// * Neither the authors of this software system, nor their employing *
// * institutes,nor the agencies providing financial support for this *
// * work  make  any representation or  warranty, express or implied, *
// * regarding  this  software system or assume any liability for its *
// * use.  Please see the license in the file  LICENSE  and URL above *
// * for the full disclaimer and the limitation of liability.         *
// *                                                                  *
// * This  code  implementation is the result of  the  scientific and *
// * technical work of the GEANT4 collaboration.                      *
// * By using,  copying,  modifying or  distributing the software (or *
// * any work based  on the software)  you  agree  to acknowledge its *
// * use  in  resulting  scientific  publications,  and indicate your *
// * acceptance of all terms of the Geant4 Software license.          *
// ********************************************************************
//
// -------------------------------------------------------------------
// -------------------------------------------------------------------
//    
//   history :
//      21/10/2021 : DLa update in order to manage G4MicroElecSiPhysics (previous model) 
//                                 and G4MicroElecPhysics (new model)
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo....

#include "G4Types.hh"
#include "G4RunManagerFactory.hh"
#include "G4UImanager.hh"
#include "G4UIExecutive.hh"
#include "G4VisExecutive.hh"
#include "ActionInitialization.hh"
#include "DetectorConstruction.hh"
#include "G4RunManager.hh"
//#include "G4GenericPhysicsList.hh"
//#include "G4EmStandardPhysics.hh"
//#include "MicroElecSiPhysics.hh"
#include "PhysicsList2.hh"
#include "CLHEP/Random/RanluxEngine.h"
#include <random>
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo....

int main(int argc,char** argv)
{
  G4UIExecutive* session = nullptr;
  if (argc==1)   // Define UI session for interactive mode.
  {
      session = new G4UIExecutive(argc, argv);
  }
//  G4Random::setTheEngine(new CLHEP::RanecuEngine);
  // Construct the default run manager
//  G4Random::setTheEngine(new CLHEP::RanecuEngine());
//  CLHEP::HepRandom::setTheSeed((unsigned)clock());
//  CLHEP::HepRandom::setTheSeed(time(nullptr));
//  G4AutoSeed(true);
  unsigned seed = std::random_device{}();
  auto* engine = new CLHEP::RanluxEngine(seed);
  G4Random::setTheEngine(engine);
  std::cout << "Geant4 RNG seed set in main(): " << seed << std::endl;
//  G4RunManager::GetRunManager()->SetRandomNumberStore(false);

  auto* runManager = G4RunManagerFactory::CreateRunManager();
  G4int nThreads = 1;    // the new MicroElec works better with only one thread
  runManager->SetNumberOfThreads(nThreads);
//  G4RunManager* runManager = new G4RunManager;
  // Set mandatory user initialization classes
  DetectorConstruction* detector = new DetectorConstruction;
  runManager->SetUserInitialization(detector);
  runManager->SetRandomNumberStore(false);
  
  // Management of the MicroElec only Si 
  //              and the new MicroElec
  G4String fileName;
  fileName = "CURIE.mac";
  G4bool microElecSiPhysics;
  microElecSiPhysics=false;
  
  runManager->SetUserInitialization(new PhysicsList2);
  

  // User action initialization
  runManager->SetUserInitialization(new ActionInitialization(detector));

  // Initialize G4 kernel
  runManager->Initialize();

  G4VisManager* visManager = new G4VisExecutive;
  visManager->Initialize();

  // Get the pointer to the User Interface manager
  G4UImanager* UImanager = G4UImanager::GetUIpointer();

  if (argc==1)   // Define UI session for interactive mode.
  {
//    UImanager->ApplyCommand("/control/execute CURIE.mac");
    session->SessionStart();
    delete session;
  }
  else           // Batch mode
  {
    G4String command = "/control/execute ";
    UImanager->ApplyCommand(command+fileName);
  }

  delete visManager;

  delete runManager;

  return 0;
}

