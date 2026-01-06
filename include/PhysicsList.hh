#ifndef PHYSICSLIST
#define PHYSICSLIST

#include "G4VModularPhysicsList.hh"
#include "G4EmStandardPhysics_option4.hh"
#include "FTFP_BERT.hh"
#include "G4OpticalPhysics.hh"


// class PhysicsList : public G4VModularPhysicsList
class PhysicsList : public FTFP_BERT
{
public:
    PhysicsList();
    ~PhysicsList();
};

#endif