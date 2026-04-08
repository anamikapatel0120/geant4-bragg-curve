#ifndef SteppingAction_h
#define SteppingAction_h

#include "G4UserSteppingAction.hh"
#include <vector>

class DetectorConstruction;

class SteppingAction : public G4UserSteppingAction
{
public:
    SteppingAction(DetectorConstruction* det);
    virtual ~SteppingAction();

    virtual void UserSteppingAction(const G4Step*);
    void WriteResults();

private:
    std::vector<double> fEdep;
    DetectorConstruction* fDetector;
};

#endif