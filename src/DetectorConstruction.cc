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
/// \file B1/src/DetectorConstruction.cc
/// \brief Implementation of the B1::DetectorConstruction class

#include "DetectorConstruction.hh"

#include "G4RunManager.hh"
#include "G4NistManager.hh"
#include "G4Box.hh"
#include "G4Cons.hh"
#include "G4Tubs.hh"
#include "G4Orb.hh"
#include "G4Sphere.hh"
#include "G4Trd.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4SystemOfUnits.hh"
#include "G4VisAttributes.hh"

namespace B1
{

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4VPhysicalVolume* DetectorConstruction::Construct()
{
	// Get nist material manager
	G4NistManager* nist = G4NistManager::Instance();

	G4bool checkOverlaps = true;

	G4VisAttributes* VisAttdarkgreen= new G4VisAttributes(G4Colour(0.12,0.42,0.12,0.5));     // 墨绿 陶瓷 
    VisAttdarkgreen->SetForceWireframe(true);
    VisAttdarkgreen->SetForceSolid(true);

    G4VisAttributes* VisAttdarkgrey= new G4VisAttributes(G4Colour(0.54,0.54,0.54,0.4));     // 深灰 
    VisAttdarkgrey->SetForceSolid(true);

    G4VisAttributes* VisAttpurple= new G4VisAttributes(G4Colour(1.0,0.0,1.0,0.3));      // 紫色 阴极壁
    VisAttpurple->SetForceSolid(true);

    G4VisAttributes*  VisAttacidblue= new G4VisAttributes(G4Colour(0.5, 1, 1,0.6));  // 湖蓝色粉　                          
    VisAttacidblue->SetForceSolid(true);

	//
	// World
	//
	G4double world_sizeXY = 10.*m;
	G4double world_sizeZ  = 10.*m;
	G4Material* world_mat = nist->FindOrBuildMaterial("G4_AIR");

  	auto solidWorld = new G4Box("World", 0.5 * world_sizeXY, 0.5 * world_sizeXY, 0.5 * world_sizeZ);  // its size
  	auto logicWorld = new G4LogicalVolume(solidWorld, world_mat, "World");                            // its name
  	auto physWorld = new G4PVPlacement(nullptr,  // no rotation
		G4ThreeVector(),                           // at (0,0,0)
		logicWorld,                                // its logical volume
		"World",                                   // its name
		nullptr,                                   // its mother  volume
		false,                                     // no boolean operation
		0,                                         // copy number
		checkOverlaps);                            // overlaps checking



	// 1. 钨靶 (厚度 0.8 mm，即半高 Half-Z = 0.4 mm)
    G4Material* targetMat = nist->FindOrBuildMaterial("G4_W");
	G4double target_height = 0.8*mm;
    G4Tubs* solidTarget = new G4Tubs("Target", 0., 1.*cm, target_height/2, 0., 360.*deg);
    G4LogicalVolume* logicTarget = new G4LogicalVolume(solidTarget, targetMat, "Target");
    new G4PVPlacement(0, G4ThreeVector(0,0,0), logicTarget, "Target", logicWorld, false, 0, checkOverlaps);

	// 2. 真空记录面 (厚度 0.1 mm，紧贴钨靶后方，中心点在 Z = 0.45 mm)
	G4double Scorer_height = 2*mm;
    G4Tubs* solidScorer = new G4Tubs("Scorer", 0., 1.*cm, Scorer_height/2, 0., 360.*deg);
    G4LogicalVolume* logicScorer = new G4LogicalVolume(solidScorer, world_mat, "Scorer");
    new G4PVPlacement(0, G4ThreeVector(0, 0, target_height/2 + Scorer_height/2), logicScorer, "Scorer", logicWorld, false, 0);

	logicTarget->SetVisAttributes(VisAttpurple);
    logicScorer->SetVisAttributes(VisAttacidblue);

	return physWorld;	
}



}
