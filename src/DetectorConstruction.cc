#include "DetectorConstruction.hh"

#include "G4NistManager.hh"
#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4PVReplica.hh"
#include "G4SystemOfUnits.hh"

DetectorConstruction::DetectorConstruction()
{
    // Number of slices (resolution of Bragg curve)
    fNSlices = 1000;
}

DetectorConstruction::~DetectorConstruction() {}

G4VPhysicalVolume* DetectorConstruction::Construct()
{
    auto nist = G4NistManager::Instance();

    G4double world_size = 10*cm;
    auto worldMat = nist->FindOrBuildMaterial("G4_AIR");

    auto solidWorld = new G4Box("World", world_size, world_size, world_size);
    auto logicWorld = new G4LogicalVolume(solidWorld, worldMat, "World");

    auto physWorld = new G4PVPlacement(0, {}, logicWorld, "World", 0, false, 0);

    // =========================
    // MATERIAL SELECTION (Z study)
    // =========================
    // Uncomment ONE at a time:

    auto absorberMat = nist->FindOrBuildMaterial("G4_Al");   // Z=13
    // auto absorberMat = nist->FindOrBuildMaterial("G4_Ag"); // Z=47
    // auto absorberMat = nist->FindOrBuildMaterial("G4_Au"); // Z=79

    // =========================
    // DETECTOR GEOMETRY
    // =========================

    // Total length should cover full alpha range in metals (~10–50 µm)
    G4double totalLength = 100*micrometer;

    // Slice thickness
    G4double sliceThickness = totalLength / fNSlices;

    // Container volume (mother)
    auto solidDetector = new G4Box("Detector",
                                  5*cm,
                                  5*cm,
                                  totalLength/2);

    auto logicDetector = new G4LogicalVolume(solidDetector,
                                            absorberMat,
                                            "Detector");

    new G4PVPlacement(0,
                      G4ThreeVector(0,0,0),
                      logicDetector,
                      "Detector",
                      logicWorld,
                      false,
                      0);


    auto solidSlice = new G4Box("Slice",
                               5*cm,
                               5*cm,
                               sliceThickness/2);

    auto logicSlice = new G4LogicalVolume(solidSlice,
                                         absorberMat,
                                         "Slice");

    // Replica along Z-axis
    new G4PVReplica("Slice",
                    logicSlice,
                    logicDetector,
                    kZAxis,
                    fNSlices,
                    sliceThickness);

    return physWorld;
}