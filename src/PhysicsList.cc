#include "PhysicsList.hh"
#include "PhysListEmStandard.hh"
#include "PhysicsListMessenger.hh"

#include "G4EmStandardPhysics.hh"
#include "G4LossTableManager.hh"

#include "G4EmLivermorePhysics.hh"
#include "G4EmPenelopePhysics.hh"

// Different options to test
#include "G4EmStandardPhysics_option1.hh"
#include "G4EmStandardPhysics_option2.hh"
#include "G4EmStandardPhysics_option3.hh"
#include "G4EmStandardPhysics_option4.hh"
#include "G4EmStandardPhysicsWVI.hh"
#include "G4EmStandardPhysicsSS.hh"
#include "G4EmStandardPhysicsGS.hh"


#include "G4DecayPhysics.hh"
#include "G4EmExtraPhysics.hh"
#include "G4StoppingPhysics.hh"
#include "G4HadronInelasticQBBC.hh"
#include "G4HadronElasticPhysics.hh"
#include "G4HadronElasticPhysicsXS.hh"
#include "G4HadronElasticPhysicsHP.hh"
#include "G4ChargeExchangePhysics.hh"
#include "G4IonPhysicsXS.hh"
#include "G4IonElasticPhysics.hh"
#include "G4NeutronTrackingCut.hh"
#include "G4EmLowEPPhysics.hh"


#include "G4UnitsTable.hh"
#include "G4SystemOfUnits.hh"
#include "G4EmLowEPPhysics.hh"



PhysicsList::PhysicsList() 
: G4VModularPhysicsList() 
{
	fMessenger = new PhysicsListMessenger(this); 

	fEmName = G4String("emstandard_opt4");
	fEmPhysics = new G4EmStandardPhysics_option4();
	RegisterPhysics(fEmPhysics);

	SetDefaultCutValue(10*nm);
}

PhysicsList::~PhysicsList()
{
//	delete fEmPhysics;
	delete fMessenger;
}

void PhysicsList::ConstructParticle()
{
	G4VModularPhysicsList::ConstructParticle();
}


void PhysicsList::ConstructProcess()
{
	G4VModularPhysicsList::ConstructProcess();
}



void PhysicsList::AddPhysicsList(const G4String& name)
{
	if (verboseLevel>-1) {
		G4cout << "PhysicsList::AddPhysicsList: <" << name << ">" << G4endl;
	}

	if (name == fEmName) return;

	if (name == "local") {

		fEmName = name;
		delete fEmPhysics;
		fEmPhysics = new PhysListEmStandard(name);

	} else if (name == "emstandard_opt0") {

		fEmName = name;
		delete fEmPhysics;
		fEmPhysics = new G4EmStandardPhysics();

	} else if (name == "emstandard_opt1") {

		fEmName = name;
		delete fEmPhysics;
		fEmPhysics = new G4EmStandardPhysics_option1();

	} else if (name == "emstandard_opt2") {

		fEmName = name;
		delete fEmPhysics;
		fEmPhysics = new G4EmStandardPhysics_option2();
		
	} else if (name == "emstandard_opt3") {

		fEmName = name;
		delete fEmPhysics;
		fEmPhysics = new G4EmStandardPhysics_option3();
		
	} else if (name == "emstandard_opt4") {

		fEmName = name;
		delete fEmPhysics;
		fEmPhysics = new G4EmStandardPhysics_option4();

	} else if (name == "emstandardSS") {

		fEmName = name;
		delete fEmPhysics;
		fEmPhysics = new G4EmStandardPhysicsSS();

	} else if (name == "emstandardWVI") {

		fEmName = name;
		delete fEmPhysics;
		fEmPhysics = new G4EmStandardPhysicsWVI();

	} else if (name == "emstandardGS") {

		fEmName = name;
		delete fEmPhysics;
		fEmPhysics = new G4EmStandardPhysicsGS();

	} else if (name == "empenelope") {
		fEmName = name;
		delete fEmPhysics;
		fEmPhysics = new G4EmPenelopePhysics();

	} else if (name == "emlowenergy") {
		fEmName = name;
		delete fEmPhysics;
		fEmPhysics = new G4EmLowEPPhysics();

	} else if (name == "emlivermore") {
		fEmName = name;
		delete fEmPhysics;
		fEmPhysics = new G4EmLivermorePhysics();
							
	}else {
		G4cout << "PhysicsList::AddPhysicsList: <" << name << ">"
			<< " is not defined"
			<< G4endl;
	}
}
