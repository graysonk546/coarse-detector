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
    // approx. scintillation photon energy spectrum bounds
    G4double energy[2] = {1.239841939 * eV / 0.9, 1.239841939 * eV / 0.2};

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
    *                   R E F L E C T I V E    S U R F A C E
    ***************************************************************************/

    // add reflective surface at the bounday of any volume and the world
    G4OpticalSurface* mirrorSurface = new G4OpticalSurface("mirrorSurface");
    G4MaterialPropertiesTable* mptMirror = new G4MaterialPropertiesTable();

    // building up material properties table
    G4double reflectivity[2] = {1.0, 1.0};
    mptMirror->AddProperty("REFLECTIVITY", energy, reflectivity, 2);

    // assigning material properties table and other parameters
    mirrorSurface->SetType(dielectric_metal);
    mirrorSurface->SetFinish(ground);
    mirrorSurface->SetModel(unified);
    mirrorSurface->SetMaterialPropertiesTable(mptMirror);

    // create surface and apply it to the world
    G4LogicalSkinSurface* logicSkin = new G4LogicalSkinSurface(
        "skin",
        logicWorld,
        mirrorSurface
    );

    /***************************************************************************
    *                         S C I N T I L L A T O R
    ***************************************************************************/

    // add block of plastic scintillating material
    G4Material* scintMat = nist->FindOrBuildMaterial("G4_POLYSTYRENE");
    G4MaterialPropertiesTable* mptScint = new G4MaterialPropertiesTable();

    // energy dependent properties
    G4double rindex[2] = {1.60, 1.60};
    G4double fraction[2] = {1.0, 1.0};
    G4double absLength[2] = {180. * cm, 180. * m};
    G4double scintComp[2] = {1.0, 1.0};

    // building up material properties table
    mptScint->AddProperty("RINDEX", energy, rindex, 2);
    mptScint->AddProperty("SCINTILLATIONCOMPONENT1", energy, scintComp, 2);
    mptScint->AddProperty("ABSLENGTH", energy, absLength, 2);
    mptScint->AddConstProperty("SCINTILLATIONTIMECONSTANT1", 2. * ns);
    mptScint->AddConstProperty("SCINTILLATIONYIELD", 8000. / MeV);
    mptScint->AddConstProperty("RESOLUTIONSCALE", 1.0);

    // adding properties to material definition
    scintMat->GetIonisation()->SetBirksConstant(0.126 * mm / MeV);
    scintMat->SetMaterialPropertiesTable(mptScint);

    G4double scintThickness = 1. * cm;
    G4double scintSize = 20. * cm;
    G4Box* solidScint = new G4Box(
        "solidScint",
        0.5 * scintSize,
        0.5 * scintSize,
        0.5 * scintThickness
    );

    G4LogicalVolume* logicScint = new G4LogicalVolume(
        solidScint,
        scintMat,
        "logicScint"
    );

    G4VPhysicalVolume* physScint = new G4PVPlacement(
        0,
        G4ThreeVector(0., 0., 0.),
        logicScint,
        "physScint",
        logicWorld,
        false,
        checkOverlaps
    );

    G4VisAttributes* scintVisAtt = new G4VisAttributes(
        G4Color(1.0, 0.0, 0.0, 0.5)
    );
    scintVisAtt->SetForceSolid(true);
    logicScint->SetVisAttributes(scintVisAtt);

    /***************************************************************************
    *                             D E T E C T O R S
    ***************************************************************************/

    G4Material* detMat = nist->FindOrBuildMaterial("G4_Si");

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
                    scintSize * 0.25 * i,
                    scintSize * 0.25 * j,
                    0.5 * detectorThickness + 0.5 * scintThickness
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

    G4VisAttributes* detVisAtt = new G4VisAttributes(
        G4Color(1.0, 1.0, 0.0, 1.0)
    );
    detVisAtt->SetForceSolid(true);
    logicDetector->SetVisAttributes(detVisAtt);

    return physWorld;
};

void DetectorConstruction::ConstructSDandField()
{
    // sensitive detector functionality to logical detector
    SensitiveDetector* sensDet = new SensitiveDetector("SensitiveDetector");
    logicDetector->SetSensitiveDetector(sensDet);

    // registering SD so that it's methods are called each step
    G4SDManager::GetSDMpointer()->AddNewDetector(sensDet);
}
