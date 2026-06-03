//
// ********************************************************************
// * License and Disclaimer                                           *
// *                                                                  *
// * The  Geant4 software  is  copyright of the Copyright Holders  of *
// * the Geant4 Collaboration.  It is provided  under  the terms  and *
// * conditions of the Geant4 Software License,  included in the file *
// * LICENSE and available at  http://cern.ch/geant4/license .  These *
// * include a list of copyright holders.                             *
// *                                                                  *
// * Neither the authors of this software system, nor their employing *
// * institutes,nor the agencies providing financial support for this *
// * work  make  any representation or  warranty, express or implied, *
// * regarding  this  software system or assume any liability for its *
// * use.  Please see the license in the file  LICENSE  and URL above *
// * for the full disclaimer and the limitation of liability.         *
// *                                                                  *
// * This  code  implementation is the result of  the  scientific and *
// * technical work of the GEANT4 collaboration.                      *
// * By using,  copying,  modifying or  distributing the software (or *
// * any work based  on the software)  you  agree  to acknowledge its *
// * use  in  resulting  scientific  publications,  and indicate your *
// * acceptance of all terms of the Geant4 Software license.          *
// ********************************************************************
//
//
/// \file B4/B4a/src/DetectorConstruction.cc
/// \brief Implementation of the B4::DetectorConstruction class
// Adapted from B4a example - Andre Nepomuceno

#include "DetectorConstruction.hh"
#include "G4Material.hh"
#include "G4NistManager.hh"
#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4PVReplica.hh"
#include "G4GlobalMagFieldMessenger.hh"
#include "G4AutoDelete.hh"
#include "G4GeometryManager.hh"
#include "G4PhysicalVolumeStore.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4SolidStore.hh"
#include "G4VisAttributes.hh"
#include "G4Colour.hh"
#include "G4PhysicalConstants.hh"
#include "G4SystemOfUnits.hh"

namespace B4
{

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4ThreadLocal
G4GlobalMagFieldMessenger* DetectorConstruction::fMagFieldMessenger = nullptr;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4VPhysicalVolume* DetectorConstruction::Construct()
{
  // Define materials
  DefineMaterials();

  // Define volumes
  return DefineVolumes();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::DefineMaterials()
{

  auto nistManager = G4NistManager::Instance();

//---------Materials----------------------------------------------
  G4double a;  // mass of a mole;
  G4double z;  // z=mean number of protons;
  G4double density;

// Vacuum
  new G4Material("Galactic", z=1., a=1.01*g/mole,density= universe_mean_density,
                  kStateGas, 2.73*kelvin, 3.e-18*pascal);

//Aluminium
  nistManager->FindOrBuildMaterial("G4_Al");
  
//Lead material defined using NIST Manager
  nistManager->FindOrBuildMaterial("G4_Pb");

//Scintillator  (NE110)
  G4String name, symbol;
  G4int ncomponents, natoms;
  a = 1.01*g/mole;
  G4Element* elH = new G4Element(name="Hydrogen",symbol="H" , z= 1., a);
  a = 12.01*g/mole;
  G4Element* elC = new G4Element(name="Carbon",symbol="C" , z= 6., a);
  density = 1.032*g/cm3;
  G4Material* Sci = new G4Material(name="Scintillator", density, ncomponents=2);
  Sci->AddElement(elC, natoms=9);
  Sci->AddElement(elH, natoms=10);

// Print materials
  G4cout << *(G4Material::GetMaterialTable()) << G4endl;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4VPhysicalVolume* DetectorConstruction::DefineVolumes()
{

//------Geometry parameters-----------------------------
  G4double  alumiThickness = 6.0*cm;
  G4double  absoThickness = 11.8*cm;
  G4double  scintThickness =  2.0*cm;
  G4double  calorSizeXY  = 100.*cm;

  auto calorThickness =  alumiThickness + absoThickness + scintThickness;
//  auto calorThickness =  absoThickness + scintThickness;
  auto worldSizeXY = 1.5 * calorSizeXY;
  auto worldSizeZ  = 20. * calorThickness;

// Get materials
  auto defaultMaterial = G4Material::GetMaterial("Galactic");
  auto alumiMaterial = G4Material::GetMaterial("G4_Al");
  auto absorberMaterial = G4Material::GetMaterial("G4_Pb");
  auto scintMaterial = G4Material::GetMaterial("Scintillator");

  if ( ! defaultMaterial || ! absorberMaterial || ! scintMaterial ) {
    G4ExceptionDescription msg;
    msg << "Cannot retrieve materials already defined.";
    G4Exception("DetectorConstruction::DefineVolumes()",
      "MyCode0001", FatalException, msg);
  }

//-- World Volume------------------------------------------------
  
  auto worldS
    = new G4Box("World",           // its name
                 worldSizeXY/2, worldSizeXY/2, worldSizeZ/2); // its size

  auto worldLV
    = new G4LogicalVolume(
                 worldS,           // its solid
                 defaultMaterial,  // its material
                 "World");         // its name

  auto worldPV = new G4PVPlacement(nullptr,  // no rotation
    G4ThreeVector(),                         // at (0,0,0)
    worldLV,                                 // its logical volume
    "World",                                 // its name
    nullptr,                                 // its mother  volume
    false,                                   // no boolean operation
    0,                                       // copy number
    fCheckOverlaps);                         // checking overlaps

//-----Calorimeter Volume-----------------------------------------------------
  
  auto calorimeterS
    = new G4Box("Calorimeter",    
                 calorSizeXY/2, calorSizeXY/2, calorThickness/2); // its size

  auto calorLV
    = new G4LogicalVolume(
                 calorimeterS,     // its solid
                 defaultMaterial,  // its material
                 "Calorimeter");   // its name

  new G4PVPlacement(nullptr,  // no rotation
    G4ThreeVector(),          // at (0,0,0)
    calorLV,                  // its logical volume
    "Calorimeter",            // its name
    worldLV,                  // its mother  volume
    false,                    // no boolean operation
    0,                        // copy number
    fCheckOverlaps);          // checking overlaps

//----Aluminium block--------------------------------------------------

  auto alumiS = new G4Box("Alumi",            
                 calorSizeXY/2, calorSizeXY/2, alumiThickness/2); 
  auto alumiLV = new G4LogicalVolume(alumiS, alumiMaterial, "AlumiLV");
  auto alumi_z = -calorThickness/2. + alumiThickness/2.;
  fAlumiPV = new G4PVPlacement(nullptr,  
	         G4ThreeVector(0., 0., alumi_z),
	         alumiLV,
	         "Alumi",
	         calorLV,                      
                 false,                                     
                 0,                                         
                 fCheckOverlaps);                             
               
//-----Absorber (lead block)-------------------------------------------
  //
  auto absorberS
    = new G4Box("Abso",            
                 calorSizeXY/2, calorSizeXY/2, absoThickness/2); // its size

  auto absorberLV
    = new G4LogicalVolume(
                 absorberS,        // its solid
                 absorberMaterial, // its material
                 "AbsoLV");          // its name

  auto absorb_z = -calorThickness/2. + alumiThickness + absoThickness/2.;
  fAbsorberPV = new G4PVPlacement(nullptr,       // no rotation
   G4ThreeVector(0., 0., absorb_z),  // its position
   absorberLV,                                  // its logical volume
   "Abso",                                      // its name
   calorLV,                                     // its mother  volume
   false,                                       // no boolean operation
   0,                                           // copy number
   fCheckOverlaps);                             // checking overlaps

//----------Scintillator---------------------------------------------------

  auto ScintS
    = new G4Box("Scint",             // its name
                 calorSizeXY/2, calorSizeXY/2, scintThickness/2); // its size

  auto ScintLV
    = new G4LogicalVolume(
                 ScintS,             // its solid
                 scintMaterial,      // its material
                 "ScintLV");         // its name

  auto scint_z = calorThickness/2. - scintThickness/2.;
  fScint = new G4PVPlacement(nullptr,          // no rotation
    G4ThreeVector(0., 0., scint_z),  // its position
    ScintLV,                                     // its logical volume
    "Scint",                                     // its name
    calorLV,                                   // its mother  volume
    false,                                     // no boolean operation
    0,                                         // copy number
    fCheckOverlaps);                           // checking overlaps

//--------------print parameters---------------------------------------------
  G4cout
    << G4endl
    << "------------------------------------------------------------" << G4endl
    << absoThickness/mm << "mm of " << absorberMaterial->GetName()
    << " + "
    << scintThickness/mm << "mm of " << scintMaterial->GetName() << " ] " << G4endl
    << "------------------------------------------------------------" << G4endl;

  //
  // Visualization attributes
  //
  worldLV->SetVisAttributes (G4VisAttributes::GetInvisible());

  auto simpleBoxVisAtt= new G4VisAttributes(G4Colour(1.0,1.0,1.0));
  simpleBoxVisAtt->SetVisibility(true);
  calorLV->SetVisAttributes(simpleBoxVisAtt);

  //
  // Always return the physical World
  //
  return worldPV;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::ConstructSDandField()
{
  // Create global magnetic field messenger.
  // Uniform magnetic field is then created automatically if
  // the field value is not zero.
  G4ThreeVector fieldValue;
  fMagFieldMessenger = new G4GlobalMagFieldMessenger(fieldValue);
  fMagFieldMessenger->SetVerboseLevel(1);

  // Register the field messenger for deleting
  G4AutoDelete::Register(fMagFieldMessenger);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

}

