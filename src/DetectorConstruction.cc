#include "DetectorConstruction.hh"

DetectorConstruction::DetectorConstruction()
{

};

DetectorConstruction::~DetectorConstruction()
{

};

G4VPhysicalVolume* DetectorConstruction::Construct()
{
    G4bool checkOverlaps = true;
    G4NistManager* nist  = G4NistManager::Instance();

    /***************************************************************************
    *                               W O R L D
    ***************************************************************************/

    G4Material* worldMat = nist->FindOrBuildMaterial("G4_AIR");

    G4double xWorld = 1. * m;
    G4double yWorld = 1. * m;
    G4double zWorld = 1. * m;

    G4Box* solidWorld = new G4Box(
        "solidWorld",
        0.5 * xWorld,
        0.5 * yWorld,
        0.5 * zWorld
    );

    G4LogicalVolume* logicWorld = new G4LogicalVolume(
        solidWorld,
        worldMat,
        "logicWorld"
    );

    G4VPhysicalVolume* physWorld = new G4PVPlacement(
        0,
        G4ThreeVector(0., 0., 0.),
        logicWorld,
        "physWorld",
        0,
        false,
        0,
        checkOverlaps
    );

    /***************************************************************************
    *                         S C I N T I L L A T O R
    ***************************************************************************/

    G4Material* leadMat = nist->FindOrBuildMaterial("G4_POLYSTYRENE");
    G4MaterialPropertiesTable* mptPolystyrene = new G4MaterialPropertiesTable();
    
    G4double energy[2] = {1.239841939 * eV / 0.9, 1.239841939 * eV / 0.2};
    // G4double energy[2] = {1.5 * eV, 6.2 * eV};
    G4double rindex[2] = {1.60, 1.60};
    G4double fraction[2] = {1.0, 1.0};
    // G4double abslength[2] = {3.0 * m, 3.0 * m};

    G4double eRIndex[2] = {0.000002, 0.000008};
    G4double rIndex[2] = {1.6, 1.6};
    G4double eAbslength[3] = {0.00248, 0.00276, 0.00295};
    G4double abslength[3] = {20000, 10000, 5000};

    G4double eScintComp1[3] = {0.000002, 0.000005, 0.000008};
    G4double eScintComp2[7] = {0.000002, 0.000003, 0.000004, 0.000005, 0.000006, 0.000007, 0.000008};
    G4double eScintComp3[3] = {0.000002, 0.000005, 0.000008};

    G4double scintComp1[3] = {1.0, 1.1};
    G4double scintComp2[7] = {0.1, 0.2, 0.4, 0.6, 0.8, 0.9, 1.0};
    G4double scintComp3[3] = {0.2, 0.1, 0.05};

    mptPolystyrene->AddProperty("RINDEX", eRIndex, rIndex, 2, true);
    mptPolystyrene->AddProperty("FASTCOMPONENT", energy, fraction, 2, true);

    mptPolystyrene->AddProperty("SCINTILLATIONCOMPONENT1", energy, scintComp1, 2, true);
    // mptPolystyrene->AddProperty("SCINTILLATIONCOMPONENT2", eScintComp2, scintComp2, 7, true);
    // mptPolystyrene->AddProperty("SCINTILLATIONCOMPONENT3", eScintComp3, scintComp3, 3, true);

    mptPolystyrene->AddConstProperty("SCINTILLATIONYIELD", 8000. / MeV, true);
    mptPolystyrene->AddConstProperty("SCINTILLATIONTIMECONSTANT1", 20. * ns);
    mptPolystyrene->AddConstProperty("SCINTILLATIONTIMECONSTANT2", 100. * ns);
    mptPolystyrene->AddConstProperty("SCINTILLATIONTIMECONSTANT3", 200. * ns);

    mptPolystyrene->AddConstProperty("SCINTILLATIONRISETIME1", 3. * ns);
    mptPolystyrene->AddConstProperty("SCINTILLATIONRISETIME2", 10. * ns);
    mptPolystyrene->AddConstProperty("SCINTILLATIONRISETIME3", 20. * ns);

    mptPolystyrene->AddConstProperty("RESOLUTIONSCALE", 1.0, true);
    mptPolystyrene->AddConstProperty("FASTTIMECONSTANT", 2.7 * ns, true);
    mptPolystyrene->AddConstProperty("YIELDRATIO", 1., true);
    mptPolystyrene->AddProperty("ABSLENGTH", eAbslength, abslength, 3, true);
    leadMat->GetIonisation()->SetBirksConstant(0.126 * mm / MeV);
    leadMat->SetMaterialPropertiesTable(mptPolystyrene);

    G4OpticalSurface* mirrorSurface = new G4OpticalSurface("mirrorSurface");

    mirrorSurface->SetType(dielectric_metal);
    mirrorSurface->SetFinish(ground);
    mirrorSurface->SetModel(unified);

    G4MaterialPropertiesTable* mptMirror = new G4MaterialPropertiesTable();
    G4double reflectivity[2] = {1.0, 1.0};
    mptMirror->AddProperty("REFLECTIVITY", energy, reflectivity, 2);
    mirrorSurface->SetMaterialPropertiesTable(mptMirror);

    G4double leadThickness = 1. * cm;
    G4double leadSize = 20. * cm;
    G4Box* solidLead = new G4Box(
        "solidLead",
        0.5 * leadSize,
        0.5 * leadSize,
        0.5 * leadThickness
    );

    G4LogicalVolume* logicLead = new G4LogicalVolume(
        solidLead,
        leadMat,
        "logicLead"
    );

    G4LogicalSkinSurface* logicSkin = new G4LogicalSkinSurface(
        "skin",
        logicWorld,
        mirrorSurface
    );

    G4VPhysicalVolume* physLead = new G4PVPlacement(
        0,
        G4ThreeVector(0., 0., 0.),
        logicLead,
        "physLead",
        logicWorld,
        false,
        checkOverlaps
    );

    G4VisAttributes* leadVisAtt = new G4VisAttributes(G4Color(1.0, 0.0, 0.0, 0.5));
    leadVisAtt->SetForceSolid(true);
    logicLead->SetVisAttributes(leadVisAtt);

    /***************************************************************************
    *                             D E T E C T O R S
    ***************************************************************************/

    G4Material* detMat = nist->FindOrBuildMaterial("G4_SODIUM_IODIDE");

    G4double detectorSize = 1. * cm;
    G4double detectorThickness = 2. * mm;

    G4Box* solidDetector = new G4Box(
        "solidDetector",
        0.5 * detectorSize,
        0.5 * detectorSize,
        0.5 * detectorThickness
    );

    logicDetector = new G4LogicalVolume(
        solidDetector,
        detMat,
        "logicDetector"
    );

    int gridSize = 2;
    G4int count = 0; 

    for (int i = -1; i < gridSize; i+=2)
    {
        for (int j = -1; j < gridSize; j+=2)
        {
            G4VPhysicalVolume* physDetector = new G4PVPlacement(
                0,
                G4ThreeVector(
                    leadSize * 0.25 * i,
                    leadSize * 0.25 * j,
                    0.5 * detectorThickness + 0.5 * leadThickness
                ),
                logicDetector,
                "physDetector",
                logicWorld,
                false,
                count,
                checkOverlaps
            );
            count++;
        }
    }

    G4VisAttributes* detVisAtt = new G4VisAttributes(G4Color(1.0, 1.0, 0.0, 1.0));
    detVisAtt->SetForceSolid(true);
    logicDetector->SetVisAttributes(detVisAtt);

    return physWorld;
};

void DetectorConstruction::ConstructSDandField()
{
    SensitiveDetector* sensDet = new SensitiveDetector("SensitiveDetector");
    logicDetector->SetSensitiveDetector(sensDet);

    G4SDManager::GetSDMpointer()->AddNewDetector(sensDet);
}
