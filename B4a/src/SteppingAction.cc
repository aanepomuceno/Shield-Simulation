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
/// \file B4/B4a/src/SteppingAction.cc
/// \brief Implementation of the B4a::SteppingAction class
// Based on B4a example - Andre Nepomuceno

#include "SteppingAction.hh"
#include "EventAction.hh"
#include "DetectorConstruction.hh"
#include "RunAction.hh"
#include "G4Step.hh"
#include "G4Track.hh"
#include "G4VProcess.hh"
#include "G4RunManager.hh"
#include "G4AnalysisManager.hh"
#include "G4EventManager.hh"
#include "G4Event.hh"
#include "G4TrackingManager.hh"
#include <iostream>  
#include <fstream>

//Addapted from B4a example
//Based on B4a example - Andre Nepomuceno

using namespace B4;

namespace B4a
{

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

SteppingAction::SteppingAction(const DetectorConstruction* detConstruction,
                               EventAction* eventAction)
  : fDetConstruction(detConstruction),
    fEventAction(eventAction)
{}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void SteppingAction::UserSteppingAction(const G4Step* step)
{

//Track information
//This is used to check the type of particles that reaches the scintillator
//---------------------------------------------------------
  G4int eventNumber = G4RunManager::GetRunManager()->GetCurrentEvent()->GetEventID();
  G4Track* track = step->GetTrack();
  G4String name = track->GetParticleDefinition()->GetParticleName();
  G4int parentID = track->GetParentID();
  G4int ID = track->GetTrackID();
  G4ThreeVector Pos = track->GetPosition();
  G4int pID = track->GetParticleDefinition()->GetPDGEncoding();
  //auto creatorProcess = track->GetCreatorProcess();

//------------------------------------------------------------------
// Collect energy and track length step by step

  // get volume of the current step
  auto volume = step->GetPreStepPoint()->GetTouchableHandle()->GetVolume();
  G4StepPoint* preStepPoint = step ->GetPreStepPoint();
  G4StepPoint* postStepPoint = step ->GetPostStepPoint();

  // energy deposit and Kinetic energy
  auto edep = step->GetTotalEnergyDeposit();
  auto KE = track->GetKineticEnergy();

  //----------------------------------------------------------------
  
  // step length
  G4double stepLength = 0.;
  if ( step->GetTrack()->GetDefinition()->GetPDGCharge() != 0. ) {
    stepLength = step->GetStepLength();
  }

 
 //----Get KE of particles leaving the lead block---------------------------------------
  if ( volume == fDetConstruction->GetAbsorberPV() ) {
     fEventAction->AddAbs(edep,stepLength);
     
     //   if(abs(pID) == 211)  G4cout << "PProcess: " << step->GetPostStepPoint()->GetProcessDefinedStep()->GetProcessName() << G4endl;
            
     //Get kinetic energy of particles leaving the lead block with z > 0.
    if (pID == 2112 && postStepPoint->GetStepStatus() == fGeomBoundary)  {
         if (Pos.z() > 0.) fEventAction->AddKE_Neutron(KE);
      }
     if(abs(pID) == 211 && postStepPoint->GetStepStatus() == fGeomBoundary)  {
        if (Pos.z() > 0.) fEventAction->AddKE_Pion(KE);
    }
    
    if(abs(pID) == 2212 && postStepPoint->GetStepStatus() == fGeomBoundary)  {
        if (Pos.z() > 0.) fEventAction->AddKE_Proton(KE);
    }
 
    if(abs(pID) == 11 && postStepPoint->GetStepStatus() == fGeomBoundary)  {
        if (Pos.z() > 0.) fEventAction->AddKE_Electron(KE);
    }
    
   if(abs(pID) == 13 && postStepPoint->GetStepStatus() == fGeomBoundary)  {
      if (Pos.z() > 0.) fEventAction->AddKE_Muon(KE);
    }
    
   if(abs(pID) > 3000 && postStepPoint->GetStepStatus() == fGeomBoundary)  {
        if (Pos.z() > 0.) fEventAction->AddKE_Frag(KE);
   } 
  }
  
  //----Get deposited energy in the scintilator---------------------------------------
   
  if ( volume == fDetConstruction->GetScintPV() ) {
     fEventAction->AddGap(edep,stepLength);
     
     //Get PDGs of particles hiting the scintillator
      if( preStepPoint->GetStepStatus() == fGeomBoundary ) fEventAction->Add_PID(pID);
       
     //if (pID == 2112 && preStepPoint->GetStepStatus() == fGeomBoundary)
      //{
        //fEventAction->AddEdep_Neutron(edep);
        //track->SetTrackStatus(fKillTrackAndSecondaries);//this line checks that all protons were produce by neutrons
      //}
     
  //Add deposited energy for each single particle and for total edep for all particles of a given type
     if (abs(pID) == 211  && preStepPoint->GetStepStatus() == fGeomBoundary) {
         fEventAction->AddEdep_Pion(edep, parentID);
         fEventAction->AddPion(edep);
      }
     
     if (abs(pID) == 2212) {
         fEventAction->AddEdep_Proton(edep);
         fEventAction->AddProton(edep);
      }
       
      if (abs(pID) == 11 && preStepPoint->GetStepStatus() == fGeomBoundary) {
          fEventAction->AddEdep_Electron(edep);
          fEventAction->AddElectron(edep);
       }
        
      if (abs(pID) == 13 && preStepPoint->GetStepStatus() == fGeomBoundary) {
          fEventAction->AddEdep_Muon(edep);
          fEventAction->AddMuon(edep);
       }
      
     
      if (abs(pID) > 3000 && preStepPoint->GetStepStatus() == fGeomBoundary) {
          fEventAction->AddEdep_Frag(edep);
          fEventAction->AddFragments(edep);
       }
           
    }
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

}
