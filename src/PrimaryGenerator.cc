#include "PrimaryGenerator.hh"

PrimaryGenerator::PrimaryGenerator()
{
    fParticleGun = new G4ParticleGun(1);

    // Particle position
    G4double x = 0.02 * m;
    G4double y = 0.02 * m;
    G4double z = 0.5 * m;

    G4ThreeVector pos(x, y, z);

    G4double px = 0.;
    G4double py = 0.;
    G4double pz = -1.;

    G4ThreeVector mom(px, py, pz);

    // Particle type
    G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
    G4ParticleDefinition* particle = particleTable->FindParticle("mu-");

    fParticleGun->SetParticlePosition(pos);
    fParticleGun->SetParticleMomentumDirection(mom);
    fParticleGun->SetParticleEnergy(1. * GeV);
    fParticleGun->SetParticleDefinition(particle);
};

PrimaryGenerator::~PrimaryGenerator()
{
    delete fParticleGun;
};

void PrimaryGenerator::GeneratePrimaries(G4Event* anEvent)
{
    // Create vertex (shooting particle)
    fParticleGun->GeneratePrimaryVertex(anEvent);
};