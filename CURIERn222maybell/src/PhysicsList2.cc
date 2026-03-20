

#include "PhysicsList2.hh"
//#include "PhysicsList.cc"
#include "G4MicroElecElastic.hh"
#include "G4MicroElecElasticModel.hh"
#include "G4MicroElecInelastic.hh"
#include "G4MicroElecInelasticModel.hh"
#include "G4LossTableManager.hh"
#include "G4EmDNAPhysics.hh"

#include "G4EmStandardPhysics.hh"
#include "G4EmStandardPhysics_option1.hh"
#include "G4EmStandardPhysics_option2.hh"
#include "G4EmStandardPhysics_option3.hh"
#include "G4EmStandardPhysics_option4.hh"
#include "MicroElecPhysics.hh"
#include "MicroElecSiPhysics.hh"
#include "G4UnitsTable.hh"
#include "G4ParticleTypes.hh"
#include "G4IonConstructor.hh"
#include "G4PhysicsListHelper.hh"
#include "G4Radioactivation.hh"
#include "G4SystemOfUnits.hh"
#include "G4NuclideTable.hh"
#include "G4LossTableManager.hh"
#include "G4UAtomicDeexcitation.hh"
#include "G4NuclideTable.hh"
#include "G4NuclearLevelData.hh"
#include "G4DeexPrecoParameters.hh"
#include "G4PhysListUtil.hh"
#include "G4EmBuilder.hh"
#include "globals.hh"

#include "G4EmLivermorePhysics.hh"
#include "G4EmPenelopePhysics.hh"
#include "G4DecayPhysics.hh"
#include "G4HadronElasticPhysics.hh"
#include "G4HadronInelasticQBBC.hh"
#include "G4IonBinaryCascadePhysics.hh"
#include "G4EmExtraPhysics.hh"
#include "G4StoppingPhysics.hh"
#include "G4RadioactiveDecayPhysics.hh"
#include "G4HadronPhysicsFTFP_BERT.hh"
#include "G4UnitsTable.hh"
#include "G4LossTableManager.hh"

#include "G4PhysicalConstants.hh"
#include "G4SystemOfUnits.hh"
#include "PhysicsList.hh"
#include "G4EmLowEPPhysics.hh"
#include "G4EmStandardPhysicsSS.hh"
#include "G4EmLivermorePolarizedPhysics.hh"
#include "G4EmStandardPhysicsGS.hh"
#include "G4EmStandardPhysicsWVI.hh"
//#include "RadioactiveDecay.hh"

PhysicsList2::PhysicsList2(): G4VModularPhysicsList() {
//  SetVerboseLevel(verbose);
//  if (verbose) G4cout << "G4CMPPhysicsList::constructor" << G4endl;
//    RegisterPhysics(new G4CMPPhysics);
//    RegisterPhysics(new PhysicsList());
//    RegisterPhysics(new G4HadronPhysicsFTFP_BERT());
//    RegisterPhysics(new G4DecayPhysics());
//    RegisterPhysics(new G4EmLivermorePolarizedPhysics());
   // RegisterPhysics(new G4CMPPhysics());
  //  RegisterPhysics(new G4CMPPhysics);        
//    RegisterPhysics(new G4EmStandardPhysicsGS());
//    RegisterPhysics(new G4EmStandardPhysicsWVI());
    RegisterPhysics(new G4EmStandardPhysics());
// HEP    RegisterPhysics(new G4EmStandardPhysics_option1());
// HEP    RegisterPhysics(new G4EmStandardPhysics_option2());
//    RegisterPhysics(new G4EmStandardPhysics_option3());
//    RegisterPhysics(new G4EmStandardPhysics_option4());
//    RegisterPhysics(new G4EmLivermorePhysics());
  //  RegisterPhysics(new G4EmPenelopePhysics());
//    RegisterPhysics(new G4HadronElasticPhysics());
//    RegisterPhysics(new G4HadronInelasticQBBC());
//    RegisterPhysics(new G4IonBinaryCascadePhysics());
//    RegisterPhysics(new G4EmExtraPhysics());
//    RegisterPhysics(new G4StoppingPhysics());
    RegisterPhysics(new G4RadioactiveDecayPhysics());
    G4DeexPrecoParameters* deex = G4NuclearLevelData::GetInstance()->GetParameters();
    deex->SetCorrelatedGamma(true);
    deex->SetStoreAllLevels(true);
    deex->SetInternalConversionFlag(true);
    deex->SetIsomerProduction(true);
//    deex->SetMaxLifeTime(1.0 * second);

//    deex->SetMaxLifeTime(meanLife);
}

PhysicsList2::~PhysicsList2(){

}

void PhysicsList2::ConstructParticle(){
    G4VModularPhysicsList::ConstructParticle();
}
void PhysicsList2::ConstructProcess(){
    G4VModularPhysicsList::ConstructProcess();
}

void PhysicsList2::SetCuts(){
    SetCutValue(1*nm, "gamma");
    SetCutValue(1*nm, "e-");
    SetCutValue(1*nm, "Li7");
    SetCutValue(1*nm, "mu-");
    SetCutValue(1*nm, "mu+");
    SetCutValue(1*nm, "pi-");
    SetCutValue(1*nm, "pi+");
    SetCutValue(1*nm, "e+");
}
