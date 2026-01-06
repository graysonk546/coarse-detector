#ifndef SENSITIVEDETECTOR
#define SENSITIVEDETECTOR

#include "G4VSensitiveDetector.hh"
#include "G4SystemOfUnits.hh"
#include "G4UnitsTable.hh"

class SensitiveDetector: public G4VSensitiveDetector
{
public:
    SensitiveDetector(G4String name);
    ~SensitiveDetector();

private:
    G4double fTotalEnergyDeposited;
    G4int photonCounts[4] = {0, 0, 0 , 0};

    virtual void Initialize(G4HCofThisEvent* event) override;
    virtual void EndOfEvent(G4HCofThisEvent* event) override;

    virtual G4bool ProcessHits(G4Step* aStep, G4TouchableHistory* touchHist);
};

#endif