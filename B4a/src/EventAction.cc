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
/// Based on B4a example
//Andre Nepomuceno

#include "EventAction.hh"
#include "RunAction.hh"

#include "G4AnalysisManager.hh"
#include "G4RunManager.hh"
#include "G4Event.hh"
#include "G4UnitsTable.hh"

#include "Randomize.hh"
#include <iomanip>

namespace B4a
{

 //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void EventAction::BeginOfEventAction(const G4Event* /*event*/)
{
  // initialisation per event
  fEnergyAbs = 0.;
  fEnergyGap = 0.;
  fTrackLAbs = 0.;
  fTrackLGap = 0.;
  fEnergyPion = 0;
  fEnergyNeutron = 0;
  fEnergyProton = 0;
  fEnergyElectron = 0;
  fEnergyMuon = 0;
  fEnergyFrag = 0;
  fKE_Neutron.clear();
  fKE_Pion.clear();
  fEdep_Pion.clear();
  fKE_Proton.clear();
  fEdep_Proton.clear(); //protons in the scintillator (including secundary protons)
  fKE_Electron.clear();
  fEdep_Electron.clear();
  fKE_Muon.clear();
  fEdep_Muon.clear();
  fKE_Frag.clear();
  fEdep_Frag.clear();
  fParticle_parent.clear();
  fParticle_pid.clear();

}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void EventAction::EndOfEventAction(const G4Event* event)
{
  // Accumulate statistics
  //
  auto eventID = event->GetEventID();
  // get analysis manager
  auto analysisManager = G4AnalysisManager::Instance();
  
  // fill histograms
  analysisManager->FillH1(0, fEnergyAbs);
  analysisManager->FillH1(1, fEnergyGap);
  analysisManager->FillH1(2, fTrackLAbs);
  analysisManager->FillH1(3, fTrackLGap);
  analysisManager->FillH1(4, fEnergyPion);//

  // fill ntuple
  analysisManager->FillNtupleDColumn(0,0, fEnergyAbs);
  analysisManager->FillNtupleDColumn(0,1, fEnergyGap);
//  analysisManager->FillNtupleDColumn(0,2, fTrackLAbs);
//  analysisManager->FillNtupleDColumn(0,3, fTrackLGap);
  analysisManager->FillNtupleDColumn(0,2, fEnergyPion);
  analysisManager->FillNtupleDColumn(0,3, fEnergyNeutron);
  analysisManager->FillNtupleDColumn(0,4, fEnergyProton);
  analysisManager->FillNtupleDColumn(0,5, fEnergyElectron);
  analysisManager->FillNtupleDColumn(0,6, fEnergyMuon);
  analysisManager->FillNtupleDColumn(0,7, fEnergyFrag);
  analysisManager->FillNtupleIColumn(0,8, fKE_Neutron.size());
  analysisManager->FillNtupleIColumn(0,9, fKE_Pion.size());
  analysisManager->FillNtupleIColumn(0,10,fEdep_Proton.size());
  analysisManager->FillNtupleIColumn(0,11,fKE_Electron.size());
  analysisManager->FillNtupleIColumn(0,12,fKE_Muon.size());
  analysisManager->FillNtupleIColumn(0,13,fKE_Frag.size());
  analysisManager->FillNtupleIColumn(0,14,fParticle_pid.size());
  analysisManager->FillNtupleIColumn(0,15,eventID);
  analysisManager->AddNtupleRow(0);
  
  for (int k =0;k<fKE_Neutron.size();k++) {
  analysisManager->FillNtupleDColumn(1,0, fKE_Neutron[k]);
  analysisManager->AddNtupleRow(1);
  }

  for (int k =0;k<fKE_Pion.size();k++) {
  analysisManager->FillNtupleDColumn(2,0, fKE_Pion[k]);
  analysisManager->FillNtupleDColumn(2,1, fEdep_Pion[k]);
  analysisManager->FillNtupleIColumn(2,2, fParticle_parent[k]);
  analysisManager->FillNtupleIColumn(2,3, eventID);
  analysisManager->AddNtupleRow(2);
  }

  for (int k =0;k<fKE_Proton.size();k++) {
  analysisManager->FillNtupleDColumn(3,0, fKE_Proton[k]);
  analysisManager->AddNtupleRow(3);
  }

  for (int k =0;k<fEdep_Proton.size();k++) {
  analysisManager->FillNtupleDColumn(4,0, fEdep_Proton[k]);
  analysisManager->FillNtupleIColumn(4,1, eventID);
  analysisManager->AddNtupleRow(4);
  }

 for (int k =0;k<fKE_Electron.size();k++) {
  analysisManager->FillNtupleDColumn(5,0, fKE_Electron[k]);
  analysisManager->FillNtupleDColumn(5,1, fEdep_Electron[k]);
  analysisManager->FillNtupleIColumn(5,2, eventID);
  analysisManager->AddNtupleRow(5);
  }

 for (int k =0;k<fKE_Muon.size();k++) {
  analysisManager->FillNtupleDColumn(6,0, fKE_Muon[k]);
  analysisManager->FillNtupleDColumn(6,1, fEdep_Muon[k]);
  analysisManager->FillNtupleIColumn(6,2, eventID);
  analysisManager->AddNtupleRow(6);
  }
  
 for (int k=0; k < fKE_Frag.size(); k++) {
   analysisManager->FillNtupleDColumn(7,0,fKE_Frag[k]);
   analysisManager->FillNtupleDColumn(7,1,fEdep_Frag[k]);
   analysisManager->FillNtupleIColumn(7,2,eventID);
   analysisManager->AddNtupleRow(7);
  }
   
 for (int k =0;k<fParticle_pid.size();k++) {
   analysisManager->FillNtupleIColumn(8,0, fParticle_pid[k]);
   analysisManager->AddNtupleRow(8);
  }
 
  // Print per event (modulo n)
  //
  //auto eventID = event->GetEventID();
  auto printModulo = G4RunManager::GetRunManager()->GetPrintProgress();
  if ( ( printModulo > 0 ) && ( eventID % printModulo == 0 ) ) {
    G4cout << "---> End of event: " << eventID << G4endl;
/*
    G4cout
       << "   Absorber: total energy: " << std::setw(7)
                                        << G4BestUnit(fEnergyAbs,"Energy")
       << "       total track length: " << std::setw(7)
                                        << G4BestUnit(fTrackLAbs,"Length")
       << G4endl
       << "        Gap: total energy: " << std::setw(7)
                                        << G4BestUnit(fEnergyGap,"Energy")
       << "       total track length: " << std::setw(7)
                                        << G4BestUnit(fTrackLGap,"Length")
       << G4endl;
*/
  }
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

}
