#ifndef EventAction_h
#define EventAction_h 1

#include "G4UserEventAction.hh"
#include "globals.hh"

class EventAction : public G4UserEventAction
{
    public:
        EventAction();
        ~EventAction() {};

    public:
        virtual void BeginOfEventAction(const G4Event*);
        virtual void   EndOfEventAction(const G4Event*);

    public:
        double edep;
        void SetEdepOfThisEvent(double val) {edep = val;}
        double GetEdepOfThisEvent() {return edep;}

        double eEntry;
        void SetEEOfThisEvent(double val) {eEntry = val;}
        double GetEEOfThisEvent() {return eEntry;}

        double etot;
        void SetEtotOfThisEvent(double val) {etot = val;}
        double GetEtotOfThisEvent() {return etot;}

        double eminus;
        void SetEminusOfThisEvent(double val) {eminus = val;}
        double GetEminusOfThisEvent() {return eminus;}

        double eplus;
        void SetEplusOfThisEvent(double val) {eplus = val;}
        double GetEplusOfThisEvent() {return eplus;}

        double eprot;
        void SetEprotOfThisEvent(double val) {eprot = val;}
        double GetEprotOfThisEvent() {return eprot;}

        double eneut;
        void SetEneutOfThisEvent(double val) {eneut = val;}
        double GetEneutOfThisEvent() {return eneut;}

        double epiminus;
        void SetEpiminusOfThisEvent(double val) {epiminus = val;}
        double GetEpiminusOfThisEvent() {return epiminus;}

        double epiplus;
        void SetEpiplusOfThisEvent(double val) {epiplus = val;}
        double GetEpiplusOfThisEvent() {return epiplus;}

        double egamma;
        void SetEgammaOfThisEvent(double val) {egamma = val;}
        double GetEgammaOfThisEvent() {return egamma;}


};

#endif
