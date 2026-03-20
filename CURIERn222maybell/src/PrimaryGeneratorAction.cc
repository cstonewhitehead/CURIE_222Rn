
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

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo....
#include "Randomize.hh"
#include <CLHEP/Random/Randomize.h>
#include <CLHEP/Random/RandFlat.h>
#include <CLHEP/Random/RandBit.h>
#include <CLHEP/Random/RandGamma.h>
#include <CLHEP/Random/RandGaussQ.h>
#include <CLHEP/Random/RandPoissonQ.h>
#include <CLHEP/Random/RandExponential.h>
#include <CLHEP/Random/RandGeneral.h>
#include "G4Electron.hh"
#include "G4Gamma.hh"  
#include "PrimaryGeneratorAction.hh"
#include "G4SystemOfUnits.hh"
#include "G4IonTable.hh"
#include "Randomize.hh"   // for G4UniformRand
#include "G4RandomDirection.hh"
using namespace std;
G4ThreeVector GetRandomPointOutsideVacuumChamber()
{
    // World half-lengths
    const G4double hx_w = 5.3*m;
    const G4double hy_w = 5.3*m;
    const G4double hz_w = 5.3*m;

    // Vacuum chamber outer half-lengths (use your real values)
    const G4double hx_c = 68.29*cm / 2.;
    const G4double hy_c = 55.88*cm / 2.;
    const G4double hz_c = 164.95*cm / 2.;

    // Chamber center offset relative to world (your placement)
    const G4ThreeVector chamberPos(0, 0, -hz_w + hz_c);

    while (true)
    {
        // Generate random point in world
        G4double x = (2.*G4UniformRand() - 1.) * hx_w;
        G4double y = (2.*G4UniformRand() - 1.) * hy_w;
        G4double z = (2.*G4UniformRand() - 1.) * hz_w;

        G4ThreeVector p(x, y, z);

        // Position relative to chamber center
        G4ThreeVector local = p - chamberPos;

        // Check if the point is **inside** chamber outer bounds
        if ( std::abs(local.x()) <= hx_c &&
             std::abs(local.y()) <= hy_c &&
             local.z() <= -hz_w+2*hz_c )
        {
            // Point is inside chamber box --> reject and try again
            continue;
        }

        // Otherwise return it
        return p;
    }
}


G4ThreeVector GetRandomPointPlateOut()
{
    // ---------------- World ----------------
    const G4double hx_w = 2.4*m;
    const G4double hy_w = 6.05*m;
    const G4double hz_w = 4.5*m / 2.;   // 2.285 m

    const G4double z_floor = -hz_w + 1*mm;

    // ---------------- Chamber ----------------
    const G4double hx_c = 69*cm / 2.;
    const G4double hy_c = 56*cm / 2.;
    const G4double hz_c = 165*cm / 2.;

    const G4ThreeVector chamberPos(0, 0, -hz_w + hz_c);

    // ---------------- Areas ----------------
    const G4double A_floor =
        (2*hx_w)*(2*hy_w) - (2*hx_c)*(2*hy_c);

    const G4double A_top =
        (2*hx_c)*(2*hy_c);

    const G4double A_side_x =
        2. * (2*hy_c)*(2*hz_c);

    const G4double A_side_y =
        2. * (2*hx_c)*(2*hz_c);

    const G4double A_wall_x =
        2. * (2*hy_w)*(2*hz_w);

    const G4double A_wall_y =
        2. * (2*hx_w)*(2*hz_w);

    const G4double A_total =
        A_floor + A_top + A_side_x + A_side_y
      + A_wall_x + A_wall_y;

    G4double r = G4UniformRand() * A_total;

    // ---------------- Floor ----------------
    if (r < A_floor)
    {
        while (true)
        {
            G4double x = (2*G4UniformRand() - 1)*hx_w;
            G4double y = (2*G4UniformRand() - 1)*hy_w;

            // Reject chamber footprint
            if (std::abs(x) <= hx_c && std::abs(y) <= hy_c)
                continue;

            return G4ThreeVector(x, y, z_floor);
        }
    }
    r -= A_floor;

    // ---------------- Chamber top ----------------
    if (r < A_top)
    {
        G4double x = (2*G4UniformRand() - 1)*hx_c;
        G4double y = (2*G4UniformRand() - 1)*hy_c;

        return chamberPos + G4ThreeVector(x, y, hz_c);
    }
    r -= A_top;

    // ---------------- Chamber ±X ----------------
    if (r < A_side_x)
    {
        G4double sign = (G4UniformRand() < 0.5) ? -1. : 1.;
        G4double y = (2*G4UniformRand() - 1)*hy_c;
        G4double z = (2*G4UniformRand() - 1)*hz_c;

        return chamberPos + G4ThreeVector(sign*hx_c, y, z);
    }
    r -= A_side_x;

    // ---------------- Chamber ±Y ----------------
    if (r < A_side_y)
    {
        G4double sign = (G4UniformRand() < 0.5) ? -1. : 1.;
        G4double x = (2*G4UniformRand() - 1)*hx_c;
        G4double z = (2*G4UniformRand() - 1)*hz_c;

        return chamberPos + G4ThreeVector(x, sign*hy_c, z);
    }
    r -= A_side_y;

    // ---------------- World ±X walls ----------------
    if (r < A_wall_x)
    {
        G4double sign = (G4UniformRand() < 0.5) ? -1. : 1.;
        G4double y = (2*G4UniformRand() - 1)*hy_w;
        G4double z = (2*G4UniformRand() - 1)*hz_w;

        return G4ThreeVector(sign*hx_w, y, z);
    }
    r -= A_wall_x;

    // ---------------- World ±Y walls ----------------
    G4double sign = (G4UniformRand() < 0.5) ? -1. : 1.;
    G4double x = (2*G4UniformRand() - 1)*hx_w;
    G4double z = (2*G4UniformRand() - 1)*hz_w;

    return G4ThreeVector(x, sign*hy_w, z);
}



//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo....

PrimaryGeneratorAction::PrimaryGeneratorAction()
{
  G4int n_particle = 1;
  fParticleGun  = new G4ParticleGun(n_particle);

  // default gun parameters
//  fParticleGun->SetParticleEnergy(10.*keV);
 // fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
//  fParticleGun->SetParticlePosition(G4ThreeVector(0.,0.,-0.4*um));
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo....

PrimaryGeneratorAction::~PrimaryGeneratorAction()
{
  delete fParticleGun;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo....

void PrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent)
{
  CLHEP::HepRandom::setTheSeed((unsigned)clock());
  G4IonTable::GetIonTable()->CreateAllIon();
  G4double prob = G4UniformRand();
  G4double prob0 = G4UniformRand();
  G4double prob1 = G4UniformRand();
  G4double prob2 = G4UniformRand();
  G4double prob3 = G4UniformRand();
  G4double prob4 = G4UniformRand();
  G4double prob5 = G4UniformRand();
  G4double prob6 = G4UniformRand();
  G4double prob7 = G4UniformRand();

  G4ThreeVector Rn222pos = GetRandomPointOutsideVacuumChamber();
  G4ThreeVector position = GetRandomPointPlateOut();
//  std::ofstream file1("Pi.csv", std::ios::app);  // open file in append mode
//  file1 << position << '\n';                            // WRITE the integer here

//  G4ThreeVector Rn222pos = G4ThreeVector(0,0,1*m);
//  G4ThreeVector position = G4ThreeVector(0,0,1*m);
  
  G4int tag = 0;

//222Rn Decay
//  if (prob<0.509883){ //Total probability (excited or ground state decay)
  if (prob<0.001996){   //Excited state decay probability
//  if (prob<1){   //Excited state decay probability
    tag = 1;
    G4ParticleDefinition* ion = G4IonTable::GetIonTable()->GetIon(2, 4, 0.);
    fParticleGun->SetParticleDefinition(ion);
//    fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0,0,-1));
    fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
    fParticleGun->SetParticlePosition(Rn222pos);
//Ground state
//    if (prob0<0.99920){      
//      fParticleGun->SetParticleEnergy(5489*keV);
//      fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
//      fParticleGun->GeneratePrimaryVertex(anEvent);
//Excited state
//    } else {
      if (prob1<0.993631){  
//      if (prob1<1){
        fParticleGun->SetParticleEnergy(4986*keV);
        fParticleGun->SetParticleMomentumDirection(G4RandomDirection());

        fParticleGun->GeneratePrimaryVertex(anEvent);
      } else {
        fParticleGun->SetParticleEnergy(4826*keV);
        fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
        fParticleGun->GeneratePrimaryVertex(anEvent);}
//Conversion e- K
      if (prob2<0.957823){
        fParticleGun->SetParticleDefinition(G4Electron::Definition());
        fParticleGun->SetParticleEnergy(416.9*keV);
        fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
        fParticleGun->GeneratePrimaryVertex(anEvent);
//Auger K
        if (prob3<0.0449438){
          fParticleGun->SetParticleDefinition(G4Electron::Definition());
          fParticleGun->SetParticleEnergy(59.7*keV);
          fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
          fParticleGun->GeneratePrimaryVertex(anEvent);
//K-alpha 2
        } else if (prob3<0.403692){
          fParticleGun->SetParticleDefinition(G4Gamma::Definition());
          fParticleGun->SetParticleEnergy(76.863*keV);
          fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
          fParticleGun->GeneratePrimaryVertex(anEvent);
//K-alpha 1
        } else {
          fParticleGun->SetParticleDefinition(G4Gamma::Definition());
          fParticleGun->SetParticleEnergy(79.29*keV);
          fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
          fParticleGun->GeneratePrimaryVertex(anEvent);
        }
//Conversion e- L
      } else if (prob2<0.965795) {
        fParticleGun->SetParticleDefinition(G4Electron::Definition());
        fParticleGun->SetParticleEnergy(493.1*keV);
        fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
        fParticleGun->GeneratePrimaryVertex(anEvent); 
//Auger L
        if (prob4<0.769937) {
          fParticleGun->SetParticleDefinition(G4Electron::Definition());
          fParticleGun->SetParticleEnergy(8.33*keV);
          fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
          fParticleGun->GeneratePrimaryVertex(anEvent);
//K-beta 1
        } else if (prob4<0.891432) {
          fParticleGun->SetParticleDefinition(G4Gamma::Definition());
          fParticleGun->SetParticleEnergy(89.807*keV);
          fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
          fParticleGun->GeneratePrimaryVertex(anEvent);
//K-beta 2
        } else if (prob4<0.936427) {
          fParticleGun->SetParticleDefinition(G4Gamma::Definition());
          fParticleGun->SetParticleEnergy(92.317*keV);
          fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
          fParticleGun->GeneratePrimaryVertex(anEvent);
//K-beta 3
        } else {
          fParticleGun->SetParticleDefinition(G4Gamma::Definition());
          fParticleGun->SetParticleEnergy(89.256*keV);
          fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
          fParticleGun->GeneratePrimaryVertex(anEvent);}
//Conversion e- M
      } else if (prob2<0.997505) {
        fParticleGun->SetParticleDefinition(G4Electron::Definition());
        fParticleGun->SetParticleEnergy(505.9*keV);
        fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
        fParticleGun->GeneratePrimaryVertex(anEvent);
//Conversion e- N, O or P
      } else {
        fParticleGun->SetParticleDefinition(G4Electron::Definition());
        fParticleGun->SetParticleEnergy(509.5*keV);
        fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
        fParticleGun->GeneratePrimaryVertex(anEvent);}//}
//218Po decay
//  } else if (prob<0.999651){ //Total decay probability (excited or ground)
  } else if (prob<0.251484){  //Excited state probability 
    tag = 2;
    G4ParticleDefinition* ion = G4IonTable::GetIonTable()->GetIon(2, 4, 0.);
    fParticleGun->SetParticleDefinition(ion);
    fParticleGun->SetParticlePosition(position);
//Ground state
    if (prob5<0.999789){ 
      fParticleGun->SetParticleEnergy(6002.55*keV);
      fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
      fParticleGun->GeneratePrimaryVertex(anEvent);
//Excited state
    } else {
      fParticleGun->SetParticleEnergy(5181*keV);
      fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
      fParticleGun->GeneratePrimaryVertex(anEvent);}
//214Po decay
//  } else if (prob<0.999762){  //Total decay probability (excited or ground)
  } else if (prob<0.500972){ //Excited state probability 
    tag = 3;
    G4ParticleDefinition* ion = G4IonTable::GetIonTable()->GetIon(2, 4, 0.);
    fParticleGun->SetParticleDefinition(ion);
    fParticleGun->SetParticlePosition(position);
//Ground state
    if (prob5<0.999895){
      fParticleGun->SetParticleEnergy(7686.82*keV);
      fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
      fParticleGun->GeneratePrimaryVertex(anEvent);
//Excited state
    } else {
      if (prob6<0.00573614){
        fParticleGun->SetParticleEnergy(6609.8*keV);
        fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
        fParticleGun->GeneratePrimaryVertex(anEvent);
      } else {
        fParticleGun->SetParticleEnergy(6902.2*keV);
        fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
        fParticleGun->GeneratePrimaryVertex(anEvent);}
      if (prob7<0.995025){
        fParticleGun->SetParticleEnergy(799.7*keV);
        fParticleGun->SetParticleDefinition(G4Gamma::Definition());
        fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
        fParticleGun->GeneratePrimaryVertex(anEvent);
      } else {
        fParticleGun->SetParticleEnergy(298*keV);
        fParticleGun->SetParticleDefinition(G4Gamma::Definition());
        fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
        fParticleGun->GeneratePrimaryVertex(anEvent);}}
//214Bi decay
  } else if (prob<0.75046){
    tag = 4;
    G4ParticleDefinition* ion = G4IonTable::GetIonTable()->GetIon(83, 214, 0.);
    fParticleGun->SetParticleDefinition(ion);
    fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
    fParticleGun->SetParticlePosition(position);
    fParticleGun->GeneratePrimaryVertex(anEvent);
//214Pb decay
  } else if (prob<0.999948){
    tag = 5;
    G4ParticleDefinition* ion = G4IonTable::GetIonTable()->GetIon(82, 214, 0.);
    fParticleGun->SetParticleDefinition(ion);
    fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
    fParticleGun->SetParticlePosition(position);
    fParticleGun->GeneratePrimaryVertex(anEvent);
//210Tl
  } else {
    tag = 6;
    G4ParticleDefinition* ion = G4IonTable::GetIonTable()->GetIon(81, 210, 0.);
    fParticleGun->SetParticleDefinition(ion);
    fParticleGun->SetParticleMomentumDirection(G4RandomDirection());
    fParticleGun->SetParticlePosition(position);
    fParticleGun->GeneratePrimaryVertex(anEvent);}

//  std::ofstream file("output.csv", std::ios::app);  // open file in append mode
//  file << tag << '\n';                            // WRITE the integer here
// file closes automatically when it goes out of scope


}
