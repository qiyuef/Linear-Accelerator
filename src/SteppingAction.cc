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
/// \file B1/src/SteppingAction.cc
/// \brief Implementation of the B1::SteppingAction class

#include "SteppingAction.hh"
#include "EventAction.hh"
#include "DetectorConstruction.hh"

#include "G4Step.hh"
#include "G4Event.hh"
#include "G4RunManager.hh"
#include "G4LogicalVolume.hh"
#include "G4Gamma.hh"
#include "G4AnalysisManager.hh"

namespace B1
{

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

SteppingAction::SteppingAction(EventAction* eventAction)
: fEventAction(eventAction)
{}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void SteppingAction::UserSteppingAction(const G4Step* step)
{
	G4Track* track = step->GetTrack();

	if (track->GetDefinition() != G4Gamma::GammaDefinition()) return;
	G4StepPoint* postPoint = step->GetPostStepPoint();

	if (postPoint->GetStepStatus() == fGeomBoundary) 
	{
		G4VPhysicalVolume* volume = postPoint->GetPhysicalVolume();
		if (volume && volume->GetName() == "Scorer") 
		{
			G4double energy = track->GetKineticEnergy() /CLHEP::keV;

			// 存入 ROOT 直方图 (ID 为 0)
            auto analysisManager = G4AnalysisManager::Instance();
            analysisManager->FillNtupleDColumn(0, energy);
            
            // 极其关键的一步：一旦记录完毕，立刻杀掉这个光子！
            // 否则它会继续在真空里往前飞，浪费追踪算力
            track->SetTrackStatus(fStopAndKill);
		}
	}

}



}
