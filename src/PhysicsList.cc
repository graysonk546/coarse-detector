#include "PhysicsList.hh"

PhysicsList::PhysicsList()
{
    // replacing default EM physics
    ReplacePhysics(new G4EmStandardPhysics_option4());

    // optical physics
    RegisterPhysics(new G4OpticalPhysics());
}

PhysicsList::~PhysicsList()
{

};