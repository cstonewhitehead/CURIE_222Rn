#include "FullEnergyDepositProcess.hh"
#include "G4Step.hh"
#include "G4Track.hh"
#include "G4ParticleChange.hh"
#include "G4SystemOfUnits.hh"
#include "G4LogicalVolume.hh"

FullEnergyDepositProcess::FullEnergyDepositProcess(G4String name)
    : G4VDiscreteProcess(name) {
   // aParticleChange = &fParticleChange;
}

G4bool FullEnergyDepositProcess::IsApplicable(const G4ParticleDefinition& particle) {
    return true; // Apply only to charged particles
    // Is it 20-Na?
}

G4double FullEnergyDepositProcess::PostStepGetPhysicalInteractionLength(
    const G4Track& track, G4double, G4ForceCondition* condition) {
    // if track is in H cell, what should the interaction length be?
    *condition = StronglyForced;
    
    // Ensure step is minimal inside target volume
    if (track.GetVolume()->GetLogicalVolume()->GetName() == "Target") {
        return DBL_MIN;  // Force an interaction immediately
    }
    
    return DBL_MAX;  // Do nothing outside the target volume
}

G4VParticleChange* FullEnergyDepositProcess::PostStepDoIt(
    const G4Track& track, const G4Step& step) {
    
    aParticleChange.Initialize(track);
    // make sure we're in the H cell
    // If inside the target volume, deposit all energy
    if (track.GetVolume()->GetLogicalVolume()->GetName() == "Target") {
       
        aParticleChange.ProposeLocalEnergyDeposit(track.GetKineticEnergy());
        //aParticleChange.ProposeEnergy(0.0);
        aParticleChange.ProposeTrackStatus(fStopAndKill);
        //kill 20Na
        //intialize 21Na
        //propose new momentum 
        //create random direction for the gamma
        //calculate final momentum for recoil
        // propose final momentum and emit gamma
    }

    return &aParticleChange;
}
G4double FullEnergyDepositProcess::GetMeanFreePath(const G4Track& track, G4double, G4ForceCondition* condition) {
    // Set infinite mean free path unless inside the target volume
    if (track.GetVolume()->GetLogicalVolume()->GetName() == "Target") {
        *condition = StronglyForced;
        return DBL_MIN; // Forces interaction
    }
    return DBL_MAX; // No interaction elsewhere
}
