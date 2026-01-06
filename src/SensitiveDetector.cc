#include "SensitiveDetector.hh"

SensitiveDetector::SensitiveDetector(G4String name): G4VSensitiveDetector(name)
{
    fTotalEnergyDeposited = 0;
};

SensitiveDetector::~SensitiveDetector()
{

};

void SensitiveDetector::Initialize(G4HCofThisEvent* event)
{
    fTotalEnergyDeposited = 0.;
};

void SensitiveDetector::EndOfEvent(G4HCofThisEvent* event)
{
    G4cout << "Deposited energy: " << fTotalEnergyDeposited << G4endl;

    G4cout << "Bot left photons: " << photonCounts[0] << G4endl;
    G4cout << "Top left photons: " << photonCounts[1] << G4endl;
    G4cout << "Bot right photons: " << photonCounts[2] << G4endl;
    G4cout << "Top right photons: " << photonCounts[3] << G4endl;
};

G4bool SensitiveDetector::ProcessHits(G4Step* aStep, G4TouchableHistory* touchHist)
{
    // Terminate the photon track because it has hit the detector
    G4Track* track = aStep->GetTrack();
    track->SetTrackStatus(fStopAndKill);

    // Determine which detector has been hit
    const G4VTouchable *touchable = aStep->GetPreStepPoint()->GetTouchable();
    G4int copyNo = touchable->GetCopyNumber();

    // increment photon count of that detector
    photonCounts[copyNo] += 1;

    G4double fEnergyDeposited = aStep->GetTotalEnergyDeposit();

    if (fEnergyDeposited > 0.)
    {
        fTotalEnergyDeposited += fEnergyDeposited;
    }

    return true;
};