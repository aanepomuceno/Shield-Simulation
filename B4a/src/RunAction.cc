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
/// \file B4/B4a/src/RunAction.cc
/// \brief Implementation of the B4::RunAction class

#include "RunAction.hh"
#include "EventAction.hh"

#include "G4AnalysisManager.hh"
#include "G4Run.hh"
#include "G4RunManager.hh"
#include "G4UnitsTable.hh"
#include "G4SystemOfUnits.hh"

namespace B4
{

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

RunAction::RunAction()

{
  // set printing event number per each event
  G4RunManager::GetRunManager()->SetPrintProgress(1);

  // Create analysis manager
  // The choice of the output format is done via the specified
  // file extension.
  auto analysisManager = G4AnalysisManager::Instance();

  // Create directories
  //analysisManager->SetHistoDirectoryName("histograms");
  //analysisManager->SetNtupleDirectoryName("ntuple");
  analysisManager->SetVerboseLevel(1);
  analysisManager->SetNtupleMerging(true);
    // Note: merging ntuples is available only with Root output

  // Book histograms, ntuple
  //

  // Creating histograms
  analysisManager->CreateH1("Eabs","Edep in absorber", 100, 0., 800*MeV);
  analysisManager->CreateH1("Egap","Edep in gap", 100, 0., 100*MeV);
  analysisManager->CreateH1("Labs","trackL in absorber", 100, 0., 1*m);
  analysisManager->CreateH1("Lgap","trackL in gap", 100, 0., 50*cm);
  analysisManager->CreateH1("EPion","Epion", 100, 0., 100*MeV);//

  // Creating ntuple
  analysisManager->CreateNtuple("B4", "Edep and TrackL");
  analysisManager->CreateNtupleDColumn(0,"Eabs");
  analysisManager->CreateNtupleDColumn(0,"Escint");
//  analysisManager->CreateNtupleDColumn(0,"Labs");
//  analysisManager->CreateNtupleDColumn(0,"Lgap");
  analysisManager->CreateNtupleDColumn(0,"EPion");
  analysisManager->CreateNtupleDColumn(0,"ENeutron");
  analysisManager->CreateNtupleDColumn(0,"EProton");
  analysisManager->CreateNtupleDColumn(0,"EElectron");
  analysisManager->CreateNtupleDColumn(0,"EMuon");
  analysisManager->CreateNtupleDColumn(0,"EFrag");
  analysisManager->CreateNtupleIColumn(0,"NNeutrons");
  analysisManager->CreateNtupleIColumn(0,"NPions");
  analysisManager->CreateNtupleIColumn(0,"NProtons");
  analysisManager->CreateNtupleIColumn(0,"NElectrons");
  analysisManager->CreateNtupleIColumn(0,"NMuons");
  analysisManager->CreateNtupleIColumn(0,"NFrags");
  analysisManager->CreateNtupleIColumn(0,"NParticles");
  analysisManager->CreateNtupleIColumn(0,"EventID");
  analysisManager->FinishNtuple(0);

  analysisManager->CreateNtuple("Neutron", "T_Neutron");
  analysisManager->CreateNtupleDColumn(1,"KE_Neutron");//
  //analysisManager->CreateNtupleDColumn(1,"EDep_Neutron");//
  analysisManager->FinishNtuple(1);

  analysisManager->CreateNtuple("Pion", "T_Pion");
  analysisManager->CreateNtupleDColumn(2,"KE_Pion");//
  analysisManager->CreateNtupleDColumn(2,"EDep_Pion");//
  analysisManager->CreateNtupleIColumn(2, "Parent_ID_Pion");
  analysisManager->CreateNtupleIColumn(2, "Event_ID_Pion");
  analysisManager->FinishNtuple(2);
  
  analysisManager->CreateNtuple("ProtonLead", "T_ProtonLead");
  analysisManager->CreateNtupleDColumn(3,"KE_Proton");
  analysisManager->FinishNtuple(3);

  analysisManager->CreateNtuple("ProtonScint", "T_ProtonScint");
  analysisManager->CreateNtupleDColumn(4,"EDep_Proton");
  analysisManager->CreateNtupleIColumn(4,"Event_ID_Proton");
  analysisManager->FinishNtuple(4);

  analysisManager->CreateNtuple("Electron", "T_Electron");
  analysisManager->CreateNtupleDColumn(5,"KE_Electron");
  analysisManager->CreateNtupleDColumn(5,"EDep_Electron");
  analysisManager->CreateNtupleIColumn(5,"Event_ID_Electron");
  analysisManager->FinishNtuple(5);

  analysisManager->CreateNtuple("Muon", "T_Muon");
  analysisManager->CreateNtupleDColumn(6,"KE_Muon");
  analysisManager->CreateNtupleDColumn(6,"EDep_Muon");
  analysisManager->CreateNtupleIColumn(6,"Event_ID_Muon");
  analysisManager->FinishNtuple(6);

  analysisManager->CreateNtuple("Fragments", "T_Frag");
  analysisManager->CreateNtupleDColumn(7,"KE_Frag");
  analysisManager->CreateNtupleDColumn(7,"EDep_Frag");
  analysisManager->CreateNtupleIColumn(7,"Event_ID_Frag");
  
  analysisManager->FinishNtuple(7);

  analysisManager->CreateNtuple("PID", "T_PID");
  analysisManager->CreateNtupleIColumn(8,"PDG");
  analysisManager->FinishNtuple(8);

}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void RunAction::BeginOfRunAction(const G4Run* /*run*/)
{
  //inform the runManager to save random number seed
  //G4RunManager::GetRunManager()->SetRandomNumberStore(true);

  // Get analysis manager
  auto analysisManager = G4AnalysisManager::Instance();

  // Open an output file
  //
  G4String fileName = "B4.root";
  // Other supported output types:
  // G4String fileName = "B4.csv";
  // G4String fileName = "B4.hdf5";
  // G4String fileName = "B4.xml";
  analysisManager->OpenFile(fileName);
  G4cout << "Using " << analysisManager->GetType() << G4endl;


}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void RunAction::EndOfRunAction(const G4Run* /*run*/)
{
  // print histogram statistics
  //
  auto analysisManager = G4AnalysisManager::Instance();
  if ( analysisManager->GetH1(1) ) {
    G4cout << G4endl << " ----> print histograms statistic ";
    if(isMaster) {
      G4cout << "for the entire run " << G4endl << G4endl;
    }
    else {
      G4cout << "for the local thread " << G4endl << G4endl;
    }

    G4cout << " EAbs : mean = "
       << G4BestUnit(analysisManager->GetH1(0)->mean(), "Energy")
       << " rms = "
       << G4BestUnit(analysisManager->GetH1(0)->rms(),  "Energy") << G4endl;

    G4cout << " EGap : mean = "
       << G4BestUnit(analysisManager->GetH1(1)->mean(), "Energy")
       << " rms = "
       << G4BestUnit(analysisManager->GetH1(1)->rms(),  "Energy") << G4endl;

    G4cout << " LAbs : mean = "
      << G4BestUnit(analysisManager->GetH1(2)->mean(), "Length")
      << " rms = "
      << G4BestUnit(analysisManager->GetH1(2)->rms(),  "Length") << G4endl;

    G4cout << " LGap : mean = "
      << G4BestUnit(analysisManager->GetH1(3)->mean(), "Length")
      << " rms = "
      << G4BestUnit(analysisManager->GetH1(3)->rms(),  "Length") << G4endl;
  }

  // save histograms & ntuple
  //
  analysisManager->Write();
  analysisManager->CloseFile();

  
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

}
