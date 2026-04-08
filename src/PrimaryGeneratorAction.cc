#include "PrimaryGeneratorAction.hh"

#include "G4ParticleGun.hh"
#include "G4ParticleTable.hh"
#include "G4SystemOfUnits.hh"

PrimaryGeneratorAction::PrimaryGeneratorAction()
{
    fParticleGun = new G4ParticleGun(1);

    auto particle = G4ParticleTable::GetParticleTable()->FindParticle("alpha");
    fParticleGun->SetParticleDefinition(particle);

    fParticleGun->SetParticlePosition(G4ThreeVector(0,0,-1*cm));
    fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0,0,1));

    fParticleGun->SetParticleEnergy(5.49 * MeV);
    // fParticleGun->SetParticleEnergy(10.0 * MeV);
}

PrimaryGeneratorAction::~PrimaryGeneratorAction()
{
    delete fParticleGun;
}

void PrimaryGeneratorAction::GeneratePrimaries(G4Event* event)
{
    fParticleGun->GeneratePrimaryVertex(event);
}