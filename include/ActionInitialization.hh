#ifndef ACTIONINITIALIZATION
#define ACTIONINITIALIZATION

#include "G4VUserActionInitialization.hh"
#include "PrimaryGenerator.hh"

class ActionInitialization: public G4VUserActionInitialization
{
public:
    ActionInitialization();
    ~ActionInitialization();

    virtual void BuildForMaster() const;
    virtual void Build() const;
};

#endif