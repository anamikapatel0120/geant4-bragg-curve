#include "G4RunManagerFactory.hh"
#include "G4UImanager.hh"

#include "ActionInitialization.hh"
#include "DetectorConstruction.hh"
#include "FTFP_BERT.hh"

int main()
{
  // FORCE SERIAL MODE
  auto runManager = G4RunManagerFactory::CreateRunManager(G4RunManagerType::Serial);

  auto detector = new DetectorConstruction();

  runManager->SetUserInitialization(detector);
  runManager->SetUserInitialization(new FTFP_BERT());
  runManager->SetUserInitialization(new ActionInitialization(detector));

  runManager->Initialize();

  G4UImanager::GetUIpointer()->ApplyCommand("/run/beamOn 100000");

  delete runManager;
  return 0;
}