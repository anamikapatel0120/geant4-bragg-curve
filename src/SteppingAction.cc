#include "SteppingAction.hh"
#include "DetectorConstruction.hh"

#include "G4Step.hh"
#include "G4SystemOfUnits.hh"
#include "G4TouchableHandle.hh"

#include <fstream>

SteppingAction::SteppingAction(DetectorConstruction* det)
: fDetector(det)
{
    int nSlices = fDetector->GetNumberOfSlices();
    fEdep.resize(nSlices, 0.0);
}

SteppingAction::~SteppingAction()
{
    WriteResults();
}

void SteppingAction::UserSteppingAction(const G4Step* step)
{
    double edep = step->GetTotalEnergyDeposit();
    if (edep <= 0) return;

    auto prePoint = step->GetPreStepPoint();

    //  Only consider energy deposition inside Slice volumes
    auto volume = prePoint->GetTouchableHandle()->GetVolume()->GetName();

    if (volume != "Slice") return;

    int copyNo = prePoint->GetTouchableHandle()->GetCopyNumber();

    if (copyNo >= 0 && copyNo < (int)fEdep.size())
    {
        fEdep[copyNo] += edep;
    }
}

void SteppingAction::WriteResults()
{
    std::ofstream file("bragg_correct.txt");

    int nSlices = fEdep.size();
    double totalLength = 50 * micrometer;
    double dz = totalLength / nSlices;

    file << "Depth(um)\tStoppingPower(MeV/um)\n";

    for (int i = 0; i < nSlices; i++)
    {
        double z = (i + 0.5) * dz / micrometer;

        // Convert to MeV/µm
        double dEdx = (fEdep[i] / MeV) / (dz / micrometer);

        file << z << "\t" << dEdx << "\n";
    }

    file.close();
}