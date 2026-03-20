#include "EventAction.hh"
#include "Analysis.hh"
#include "G4AnalysisManager.hh"
#include "G4Event.hh"
#include "G4RunManager.hh"
#include "G4SystemOfUnits.hh"

EventAction::EventAction()
: G4UserEventAction()
{}

void EventAction::BeginOfEventAction(const G4Event* event)
{
    G4cout << "***** Event ID " 
           << event->GetEventID()
           << G4endl; 

    SetEdepOfThisEvent(0.0);
    SetEEOfThisEvent(0.0);
    SetEtotOfThisEvent(0.0);
    SetEminusOfThisEvent(0.0);
    SetEplusOfThisEvent(0.0);
    SetEprotOfThisEvent(0.0);
    SetEneutOfThisEvent(0.0);
    SetEpiminusOfThisEvent(0.0);
    SetEpiplusOfThisEvent(0.0);
    SetEgammaOfThisEvent(0.0);


   
}

void EventAction::EndOfEventAction(const G4Event*)
{
    G4cout << "Total energy deposited in the Target in this event is: " 
           << GetEdepOfThisEvent() 
           << " keV" 
           << G4endl;
    G4cout << "Total energy entering the Target in this event is: "
           << GetEEOfThisEvent()
           << " keV"
           << G4endl;
    G4cout << "Total energy deposited in the World in this event is: "
           << GetEtotOfThisEvent()
           << " keV"
           << G4endl;


    
           G4RunManager* runMan = G4RunManager::GetRunManager();
           if (GetEtotOfThisEvent() > 0 || GetEEOfThisEvent()>0){
           	auto analysisManager = G4AnalysisManager::Instance();

//                analysisManager->FillNtupleIColumn(2, 10, runMan->GetCurrentEvent()->GetEventID());
           	analysisManager->FillNtupleDColumn(2, 0,  GetEdepOfThisEvent());
           	analysisManager->FillNtupleDColumn(2, 1,  GetEEOfThisEvent());
           	analysisManager->FillNtupleDColumn(2, 2,  GetEtotOfThisEvent());
                analysisManager->FillNtupleDColumn(2, 3,  GetEminusOfThisEvent());
                analysisManager->FillNtupleDColumn(2, 4,  GetEplusOfThisEvent());
                analysisManager->FillNtupleDColumn(2, 5,  GetEprotOfThisEvent());
                analysisManager->FillNtupleDColumn(2, 6,  GetEneutOfThisEvent());
                analysisManager->FillNtupleDColumn(2, 7,  GetEpiminusOfThisEvent());
                analysisManager->FillNtupleDColumn(2, 8,  GetEpiplusOfThisEvent());
                analysisManager->FillNtupleDColumn(2, 9,  GetEgammaOfThisEvent());


            
           	analysisManager->AddNtupleRow(2);}

}

