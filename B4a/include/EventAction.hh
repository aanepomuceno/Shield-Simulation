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
/// \file B4/B4a/include/EventAction.hh
/// \brief Definition of the B4a::EventAction class

#ifndef B4aEventAction_h
#define B4aEventAction_h 1

#include <vector>
#include "G4UserEventAction.hh"
#include "globals.hh"

namespace B4a
{

/// Event action class
/// Based on B4a example
/// Andre Nepomuceno
/// It defines data members to hold the energy deposit and track lengths

class EventAction : public G4UserEventAction
{
  public:
    EventAction() = default;
    ~EventAction() override = default;

    void  BeginOfEventAction(const G4Event* event) override;
    void    EndOfEventAction(const G4Event* event) override;

    void AddAbs(G4double de, G4double dl);
    void AddGap(G4double de, G4double dl);
    void AddPion(G4double dp);
    void AddNeutron(G4double dp);
    void AddProton(G4double dp);
    void AddElectron(G4double dp);
    void AddMuon(G4double dp);
    void AddFragments(G4double dp);
    //vectors
    void AddKE_Pion(G4double dk);
    void AddEdep_Pion(G4double dk, G4int dn);
    void AddKE_Neutron(G4double dk);
    void AddKE_Proton(G4double dk);
    void AddEdep_Proton(G4double dk);
    void AddKE_Electron(G4double dk);
    void AddEdep_Electron(G4double dk);
    void AddKE_Muon(G4double dk);
    void AddEdep_Muon(G4double dk);
    void AddKE_Frag(G4double dk);
    void AddEdep_Frag(G4double dk);
    void Add_PID(G4int dj);


  private:
    G4double  fEnergyAbs = 0.;
    G4double  fEnergyGap = 0.;
    G4double  fTrackLAbs = 0.;
    G4double  fTrackLGap = 0.;
    G4double  fEnergyPion = 0;
    G4double  fEnergyNeutron = 0;
    G4double  fEnergyProton = 0;
    G4double  fEnergyElectron = 0;
    G4double  fEnergyMuon = 0;
    G4double  fEnergyFrag = 0;
    G4int fNPions = 0;
    G4int fNProtons = 0;
    std::vector<G4double> fKE_Pion;
    std::vector<G4double> fEdep_Pion;
    std::vector<G4double> fKE_Neutron;
    std::vector<G4double> fKE_Proton;
    std::vector<G4double> fEdep_Proton;
    std::vector<G4double> fKE_Electron;
    std::vector<G4double> fEdep_Electron;
    std::vector<G4double> fKE_Muon;
    std::vector<G4double> fEdep_Muon;
    std::vector<G4double> fKE_Frag;
    std::vector<G4double> fEdep_Frag;
    std::vector<G4int>    fParticle_parent;
    std::vector<G4int>    fParticle_pid;

};

// inline functions
inline void EventAction::AddAbs(G4double de, G4double dl) {
  fEnergyAbs += de;
  fTrackLAbs += dl;
}

inline void EventAction::AddGap(G4double de, G4double dl) {
  fEnergyGap += de;
  fTrackLGap += dl;
}

inline void EventAction::AddPion(G4double dp) {
   fEnergyPion+=dp;
}

inline void EventAction::AddNeutron(G4double dp) {
    fEnergyNeutron+=dp;
}

inline void EventAction::AddProton(G4double dp) {
  fEnergyProton+=dp;
}

inline void EventAction::AddElectron(G4double dp) {
  fEnergyElectron+=dp;
}

inline void EventAction::AddMuon(G4double dp) {
  fEnergyMuon+=dp;
}

inline void EventAction::AddFragments(G4double dp) {
  fEnergyFrag+=dp;
}

inline void EventAction::AddKE_Pion(G4double dk) {
  fKE_Pion.push_back(dk);
}

inline void EventAction::AddEdep_Pion(G4double dk, G4int dn) {
  fEdep_Pion.push_back(dk);
  fParticle_parent.push_back(dn);
}

inline void EventAction::AddKE_Neutron(G4double dk) {
  fKE_Neutron.push_back(dk);
}

inline void EventAction::AddKE_Proton(G4double dk) {
  fKE_Proton.push_back(dk);
}

inline void EventAction::AddEdep_Proton(G4double dk) {
  fEdep_Proton.push_back(dk);
}

inline void EventAction::AddKE_Electron(G4double dk) {
  fKE_Electron.push_back(dk);
}

inline void EventAction::AddEdep_Electron(G4double dk) {
  fEdep_Electron.push_back(dk);
}

inline void EventAction::AddKE_Muon(G4double dk) {
  fKE_Muon.push_back(dk);
}

inline void EventAction::AddEdep_Muon(G4double dk) {
  fEdep_Muon.push_back(dk);
}

inline void EventAction::AddKE_Frag(G4double dk) {
  fKE_Frag.push_back(dk);
}

inline void EventAction::AddEdep_Frag(G4double dk) {
  fEdep_Frag.push_back(dk);
}

inline void EventAction::Add_PID(G4int dj) {
  fParticle_pid.push_back(dj);
}

}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#endif


