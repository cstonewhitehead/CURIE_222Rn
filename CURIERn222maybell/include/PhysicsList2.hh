#ifndef PHYSICSLIST2_HH
#define PHYSICSLIST2_HH

#include "G4VModularPhysicsList.hh"
#include "G4VPhysicsConstructor.hh"
#include "G4ProductionCuts.hh"
#include "G4Scintillation.hh"

class PhysicsList2 : public G4VModularPhysicsList {
public:
    PhysicsList2();
    ~PhysicsList2();

    void ConstructParticle();

    void SetCuts();

    void ConstructProcess();

private:
    G4double fCutForGamma;
    G4double fCutForElectron;
    G4double fCutForPositron;

};

#endif
