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
// $Id: SteppingAction.cc,v 1.1 2012-09-21 mraine Exp $
// -------------------------------------------------------------------

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo....
#include "EventAction.hh"
#include "SteppingAction.hh"
#include "RunAction.hh"
#include "DetectorConstruction.hh"
#include "PrimaryGeneratorAction.hh"
#include "G4AnalysisManager.hh"
#include "G4RunManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4SteppingManager.hh"
#include "G4VTouchable.hh"
#include "G4VPhysicalVolume.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo....

SteppingAction::SteppingAction()
{}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo....

SteppingAction::~SteppingAction()
{}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo....

void SteppingAction::UserSteppingAction(const G4Step* step)
{ 
 G4double flagParticle=0.;
 G4double flagProcess=0.;
 G4bool parent=0;
 G4double shield=0;
 G4double edep=0;
 G4double eEnter=0;
 G4double particle=0;
 G4double initialE=0;
 G4double electron=0;
 G4double electronEntry=0;
 G4ThreeVector electronDIR;
 G4double positron=0;
 G4ThreeVector positronDIR;
 G4double positronEntry=0;
 G4double gamma=0;
 G4double gammaEntry=0;
 G4ThreeVector gammaDIR;
 G4double muon=0;
 G4double muonEntry=0;
 G4ThreeVector muonDIR;
 G4double neutron=0;
 G4double neutronEntry=0;
 G4ThreeVector neutronDIR;
 G4double proton=0;
 G4double protonEntry=0;
 G4ThreeVector protonDIR;
 G4double piplus=0;
 G4double piplusEntry=0;
 G4ThreeVector piplusDIR;
 G4double piminus=0;
 G4double piminusEntry=0;
 G4ThreeVector piminusDIR;
 G4double epiminus=0;
 G4double egamma=0; 
 G4double epiplus=0;
 G4double eplus=0;
 G4double eminus=0;
 G4double eprot=0;
 G4double eneut=0;


 G4double x,y,z,xp,yp,zp,xx,yx,zx,xxvii,yxvii,zxvii;
 G4RunManager* runMan = G4RunManager::GetRunManager(); 
 if (step->GetTrack()->GetDynamicParticle()->GetDefinition() ->GetParticleName() == "e-")      	  flagParticle = 1;    
 if (step->GetTrack()->GetDynamicParticle()->GetDefinition() ->GetParticleName() == "alpha")  	  flagParticle = 2;
 if (step->GetTrack()->GetDynamicParticle()->GetDefinition() ->GetParticleName() == "e+")    flagParticle = 3;
 if (step->GetTrack()->GetDynamicParticle()->GetDefinition() ->GetParticleName() == "pi-")         flagParticle = 4;
 if (step->GetTrack()->GetDynamicParticle()->GetDefinition() ->GetParticleName() == "neutron")     flagParticle = 5;
 if (step->GetTrack()->GetDynamicParticle()->GetDefinition() ->GetParticleName() == "pi+")    flagParticle = 6;
 if (step->GetTrack()->GetDynamicParticle()->GetDefinition() ->GetParticleName() == "gamma")    flagParticle = 7;
 if (step->GetTrack()->GetDynamicParticle()->GetDefinition() ->GetParticleName() == "mu+")    flagParticle = 8;
 if (step->GetTrack()->GetDynamicParticle()->GetDefinition() ->GetParticleName() == "mu-")    flagParticle = 9;


 if (step->GetPostStepPoint()->GetProcessDefinedStep()->GetProcessName()=="msc")				flagProcess =10;
 if (step->GetPostStepPoint()->GetProcessDefinedStep()->GetProcessName()=="e-_G4MicroElecElastic")		flagProcess =11;
 if (step->GetPostStepPoint()->GetProcessDefinedStep()->GetProcessName()=="e-_G4MicroElecInelastic")	flagProcess =12;
 if (step->GetPostStepPoint()->GetProcessDefinedStep()->GetProcessName()=="eCapture")			flagProcess =13;

 if (step->GetPostStepPoint()->GetProcessDefinedStep()->GetProcessName()=="p_G4MicroElecInelastic")	flagProcess =14;

 if (step->GetPostStepPoint()->GetProcessDefinedStep()->GetProcessName()=="ion_G4MicroElecInelastic")	flagProcess =15;

 if (step->GetPostStepPoint()->GetProcessDefinedStep()->GetProcessName()=="hIoni")				flagProcess =16;
 if (step->GetPostStepPoint()->GetProcessDefinedStep()->GetProcessName()=="eIoni")				flagProcess =17;

// if (step->GetPreStepPoint()->GetProcessDefinedStep()->GetProcessName()!="Transportation" && step->GetPreStepPoint()->GetPosition()== G4ThreeVector(0.,0.,-0.4*um))     flagProcess=18;
 if (step->GetTrack()->GetParentID() == 0){
   parent=true;} 
 G4VPhysicalVolume* pv = step->GetPostStepPoint()->GetPhysicalVolume();
 G4VPhysicalVolume*po = step->GetPreStepPoint()->GetPhysicalVolume();

 if (pv != nullptr && po != nullptr)
 {  
   x=step->GetPreStepPoint()->GetPosition().x()/nm;
   y=step->GetPreStepPoint()->GetPosition().y()/nm;
   z=step->GetPreStepPoint()->GetPosition().z()/nm;
   xp=step->GetPostStepPoint()->GetPosition().x()/nm;
   yp=step->GetPostStepPoint()->GetPosition().y()/nm;
   zp=step->GetPostStepPoint()->GetPosition().z()/nm;
 
 
 if (flagProcess == 10){
   xx=step->GetPreStepPoint()->GetPosition().x()/nm;
   yx=step->GetPreStepPoint()->GetPosition().y()/nm;
   zx=step->GetPreStepPoint()->GetPosition().z()/nm;
 }
 if (flagProcess == 17){
   xxvii=step->GetPreStepPoint()->GetPosition().x()/nm;
   yxvii=step->GetPreStepPoint()->GetPosition().y()/nm;
   zxvii=step->GetPreStepPoint()->GetPosition().z()/nm;
 }
 
 EventAction* eventAction = (EventAction*)runMan->GetUserEventAction();
 G4double etotal= step->GetTotalEnergyDeposit()/keV;
 G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();

 G4double etot = eventAction->GetEtotOfThisEvent();
 etot += etotal;
 eventAction->SetEtotOfThisEvent(etot);
// G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();
 analysisManager->FillNtupleDColumn(1, 0, particle);
 analysisManager->FillNtupleDColumn(1, 1, flagProcess);
 analysisManager->FillNtupleDColumn(1, 2, step->GetTotalEnergyDeposit()/keV);
 analysisManager->AddNtupleRow(1);
 
// G4VPhysicalVolume* pv = step->GetPostStepPoint()->GetPhysicalVolume();
// G4VPhysicalVolume*po = step->GetPreStepPoint()->GetPhysicalVolume();
// std::cout << po->GetName() << " " << pv->GetName() << std::endl;
 if (po->GetName()!="Target" && pv->GetName()=="Target"){
// if (step->GetPostStepPoint()->GetStepStatus() == fGeomBoundary){
//   std::cout << po->GetName() << " " << pv->GetName() << std::endl;
   shield = step->GetTotalEnergyDeposit()/keV;
   particle = flagParticle;
   initialE = step->GetPreStepPoint()->GetKineticEnergy()/keV;

//   EventAction* eventAction = (EventAction*)runMan->GetUserEventAction();
   G4double edep = eventAction->GetEdepOfThisEvent();
   edep += shield;
   eventAction->SetEdepOfThisEvent(edep);

   G4double eEnter = eventAction->GetEEOfThisEvent();
   eEnter += initialE;
   eventAction->SetEEOfThisEvent(eEnter);

   analysisManager->FillNtupleDColumn(3, 0,initialE);
   analysisManager->FillNtupleDColumn(3, 1, shield);
   analysisManager->AddNtupleRow(3);

   if (flagParticle==1){
     electron = step->GetTotalEnergyDeposit()/keV;
     electronDIR = step->GetPreStepPoint()->GetMomentumDirection();
     electronEntry = step->GetPreStepPoint()->GetKineticEnergy()/keV;
     G4double eminus = eventAction->GetEminusOfThisEvent();
     eminus += electron;
     eventAction->SetEminusOfThisEvent(eminus);
     x=step->GetPreStepPoint()->GetPosition().x()/meter;
     y=step->GetPreStepPoint()->GetPosition().y()/meter;
     z=step->GetPreStepPoint()->GetPosition().z()/meter;
     xp=step->GetPostStepPoint()->GetPosition().x()/meter;
     yp=step->GetPostStepPoint()->GetPosition().y()/meter;
     zp=step->GetPostStepPoint()->GetPosition().z()/meter;


     analysisManager->FillNtupleDColumn(5, 0,electron);
     analysisManager->FillNtupleDColumn(5, 1,electronDIR.x());
     analysisManager->FillNtupleDColumn(5, 2,electronDIR.y());
     analysisManager->FillNtupleDColumn(5, 3,electronDIR.z());
     analysisManager->FillNtupleDColumn(5, 4,electronEntry);
     analysisManager->FillNtupleDColumn(5, 5, runMan->GetCurrentEvent()->GetEventID());
     analysisManager->FillNtupleDColumn(5, 6,x);
     analysisManager->FillNtupleDColumn(5, 7,y);
     analysisManager->FillNtupleDColumn(5, 8,z);
     analysisManager->FillNtupleDColumn(5, 9,xp);
     analysisManager->FillNtupleDColumn(5, 10,yp);
     analysisManager->FillNtupleDColumn(5, 11,zp);


     analysisManager->AddNtupleRow(5);
     
   }
   if (flagParticle==3){
     positron = step->GetTotalEnergyDeposit()/keV;
     positronDIR = step->GetPreStepPoint()->GetMomentumDirection();
     positronEntry = step->GetPreStepPoint()->GetKineticEnergy()/keV;
     G4double eplus = eventAction->GetEplusOfThisEvent();
     eplus += positron;
     eventAction->SetEplusOfThisEvent(eplus);

     x=step->GetPreStepPoint()->GetPosition().x()/meter;
     y=step->GetPreStepPoint()->GetPosition().y()/meter;
     z=step->GetPreStepPoint()->GetPosition().z()/meter;
     xp=step->GetPostStepPoint()->GetPosition().x()/meter;
     yp=step->GetPostStepPoint()->GetPosition().y()/meter;
     zp=step->GetPostStepPoint()->GetPosition().z()/meter;

     analysisManager->FillNtupleDColumn(4, 0,positron);
     analysisManager->FillNtupleDColumn(4, 1,positronDIR.x());
     analysisManager->FillNtupleDColumn(4, 2,positronDIR.y());
     analysisManager->FillNtupleDColumn(4, 3,positronDIR.x());
     analysisManager->FillNtupleDColumn(4, 4,positronEntry);
     analysisManager->FillNtupleDColumn(4, 5, runMan->GetCurrentEvent()->GetEventID());
     analysisManager->FillNtupleDColumn(4, 6,x);
     analysisManager->FillNtupleDColumn(4, 7,y);
     analysisManager->FillNtupleDColumn(4, 8,z);
     analysisManager->FillNtupleDColumn(4, 9,xp);
     analysisManager->FillNtupleDColumn(4, 10,yp);
     analysisManager->FillNtupleDColumn(4, 11,zp);


     analysisManager->AddNtupleRow(4);

   }
   if (flagParticle==2){
     proton = step->GetTotalEnergyDeposit()/keV;
     protonDIR = step->GetPreStepPoint()->GetMomentumDirection();
     protonEntry = step->GetPreStepPoint()->GetKineticEnergy()/keV;
     G4double eprot = eventAction->GetEprotOfThisEvent();
     eprot += proton;
     eventAction->SetEprotOfThisEvent(eprot);

  //   analysisManager->FillNtupleDColumn(5, 0,proton);
//     analysisManager->FillNtupleDColumn(5, 1,protonDIR.x());
  //   analysisManager->FillNtupleDColumn(5, 2,protonDIR.y());
    // analysisManager->FillNtupleDColumn(5, 3,protonDIR.z());
 //    analysisManager->FillNtupleDColumn(5, 4,protonEntry);
   //  analysisManager->AddNtupleRow(5);

   }
   if (flagParticle==4){
     piminus = step->GetTotalEnergyDeposit()/keV;
     piminusDIR = step->GetPreStepPoint()->GetMomentumDirection();
     piminusEntry = step->GetPreStepPoint()->GetKineticEnergy()/keV;
     G4double epiminus = eventAction->GetEpiminusOfThisEvent();
     epiminus += piminus;
     eventAction->SetEpiminusOfThisEvent(epiminus);

  //   analysisManager->FillNtupleDColumn(7, 0,piminus);
  //   analysisManager->FillNtupleDColumn(7, 1,piminusDIR.x());
 //    analysisManager->FillNtupleDColumn(7, 2,piminusDIR.y());
 //    analysisManager->FillNtupleDColumn(7, 3,piminusDIR.z());
 //    analysisManager->FillNtupleDColumn(7, 4,piminusEntry);
 //    analysisManager->AddNtupleRow(7);

   }
   if (flagParticle==5){
     neutron = step->GetTotalEnergyDeposit()/keV;
     neutronDIR = step->GetPreStepPoint()->GetMomentumDirection();
     neutronEntry = step->GetPreStepPoint()->GetKineticEnergy()/keV;
     G4double eneut = eventAction->GetEneutOfThisEvent();
     eneut += neutron;
     eventAction->SetEneutOfThisEvent(eneut);

 //    analysisManager->FillNtupleDColumn(6, 0,neutron);
 //    analysisManager->FillNtupleDColumn(6, 1,neutronDIR.x());
 //    analysisManager->FillNtupleDColumn(6, 2,neutronDIR.y());
 //    analysisManager->FillNtupleDColumn(6, 3,neutronDIR.z());
 //    analysisManager->FillNtupleDColumn(6, 4,neutronEntry);
 //    analysisManager->AddNtupleRow(6);

   }
   if (flagParticle==6){
     piplus = step->GetTotalEnergyDeposit()/keV;
     piplusDIR = step->GetPreStepPoint()->GetMomentumDirection();
     piplusEntry = step->GetPreStepPoint()->GetKineticEnergy()/keV;
     G4double epiplus = eventAction->GetEpiplusOfThisEvent();
     epiplus += piplus;
     eventAction->SetEpiplusOfThisEvent(epiplus);


//     analysisManager->FillNtupleDColumn(8, 0,piplus);
//     analysisManager->FillNtupleDColumn(8, 1,piplusDIR.x());
//     analysisManager->FillNtupleDColumn(8, 2,piplusDIR.y());
//     analysisManager->FillNtupleDColumn(8, 3,piplusDIR.z());
//     analysisManager->FillNtupleDColumn(8, 4,piplusEntry);
//     analysisManager->AddNtupleRow(8);


   }
   if (flagParticle==7){
     gamma = step->GetTotalEnergyDeposit()/keV;
     gammaDIR = step->GetPreStepPoint()->GetMomentumDirection();
     gammaEntry = step->GetPreStepPoint()->GetKineticEnergy()/keV;
     G4double egamma = eventAction->GetEgammaOfThisEvent();
     egamma += gamma;
     eventAction->SetEgammaOfThisEvent(egamma);
     x=step->GetPreStepPoint()->GetPosition().x()/meter;
     y=step->GetPreStepPoint()->GetPosition().y()/meter;
     z=step->GetPreStepPoint()->GetPosition().z()/meter;
     xp=step->GetPostStepPoint()->GetPosition().x()/meter;
     yp=step->GetPostStepPoint()->GetPosition().y()/meter;
     zp=step->GetPostStepPoint()->GetPosition().z()/meter;

     analysisManager->FillNtupleDColumn(6, 0,gamma);
     analysisManager->FillNtupleDColumn(6, 1,gammaDIR.x());
     analysisManager->FillNtupleDColumn(6, 2,gammaDIR.y());
     analysisManager->FillNtupleDColumn(6, 3,gammaDIR.z());
     analysisManager->FillNtupleDColumn(6, 4,gammaEntry);
     analysisManager->FillNtupleDColumn(6, 5,runMan->GetCurrentEvent()->GetEventID());
     analysisManager->FillNtupleDColumn(6, 6,x);
     analysisManager->FillNtupleDColumn(6, 7,y);
     analysisManager->FillNtupleDColumn(6, 8,z);
     analysisManager->FillNtupleDColumn(6, 9,xp);
     analysisManager->FillNtupleDColumn(6, 10,yp);
     analysisManager->FillNtupleDColumn(6, 11,zp);


     analysisManager->AddNtupleRow(6);
   }
   if (flagParticle==8){
     muon = step->GetTotalEnergyDeposit()/keV;
     muonDIR = step->GetPreStepPoint()->GetMomentumDirection();
     muonEntry = step->GetPreStepPoint()->GetKineticEnergy()/keV;
   }}
 }
 /*  if  (eEnter >  0){
    	  
   G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();// get analysis manager
   	G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();

   // fill ntuple
        analysisManager->FillNtupleDColumn(1, 0, particle);
   	analysisManager->FillNtupleDColumn(1, 1, flagProcess);
   	analysisManager->FillNtupleDColumn(1, 2, step->GetTotalEnergyDeposit()/keV);
   	analysisManager->FillNtupleDColumn(1, 3,initialE);
        analysisManager->FillNtupleDColumn(1, 4, shield);
        analysisManager->AddNtupleRow(1);

        analysisManager->FillNtupleDColumn(3, 0,electron);
        analysisManager->FillNtupleDColumn(3, 1,electronDIR.x());
        analysisManager->FillNtupleDColumn(3, 2,electronDIR.y());
        analysisManager->FillNtupleDColumn(3, 3,electronDIR.z());
        analysisManager->FillNtupleDColumn(3, 4,electronEntry);
        analysisManager->AddNtupleRow(3);

   	analysisManager->FillNtupleDColumn(4, 0,positron);
        analysisManager->FillNtupleDColumn(4, 1,positronDIR.x());
        analysisManager->FillNtupleDColumn(4, 2,positronDIR.y());
        analysisManager->FillNtupleDColumn(4, 3,positronDIR.x());
        analysisManager->FillNtupleDColumn(4, 4,positronEntry);
        analysisManager->AddNtupleRow(4);

   	analysisManager->FillNtupleDColumn(5, 0,proton);
        analysisManager->FillNtupleDColumn(5, 1,protonDIR.x());
        analysisManager->FillNtupleDColumn(5, 2,protonDIR.y());
        analysisManager->FillNtupleDColumn(5, 3,protonDIR.z());
        analysisManager->FillNtupleDColumn(5, 4,protonEntry);
        analysisManager->AddNtupleRow(5);

   	analysisManager->FillNtupleDColumn(6, 0,neutron);
        analysisManager->FillNtupleDColumn(6, 1,neutronDIR.x());
        analysisManager->FillNtupleDColumn(6, 2,neutronDIR.y());
        analysisManager->FillNtupleDColumn(6, 3,neutronDIR.z());
        analysisManager->FillNtupleDColumn(6, 4,neutronEntry);
        analysisManager->AddNtupleRow(6);

   	analysisManager->FillNtupleDColumn(7, 0,piminus);
        analysisManager->FillNtupleDColumn(7, 1,piminusDIR.x());
        analysisManager->FillNtupleDColumn(7, 2,piminusDIR.y());
        analysisManager->FillNtupleDColumn(7, 3,piminusDIR.z());
        analysisManager->FillNtupleDColumn(7, 4,piminusEntry);
        analysisManager->AddNtupleRow(7);

   	analysisManager->FillNtupleDColumn(8, 0,piplus);
        analysisManager->FillNtupleDColumn(8, 1,piplusDIR.x());
        analysisManager->FillNtupleDColumn(8, 2,piplusDIR.y());
        analysisManager->FillNtupleDColumn(8, 3,piplusDIR.z());
        analysisManager->FillNtupleDColumn(8, 4,piplusEntry);
        analysisManager->AddNtupleRow(8);

        analysisManager->FillNtupleDColumn(9, 0,gamma);
        analysisManager->FillNtupleDColumn(9, 1,gammaDIR.x());
        analysisManager->FillNtupleDColumn(9, 2,gammaDIR.y());
        analysisManager->FillNtupleDColumn(9, 3,gammaDIR.z());
        analysisManager->FillNtupleDColumn(9, 4,gammaEntry);
        analysisManager->AddNtupleRow(9);*/      
 
}    
