#ifndef G4_BREMS_PHYSICS_LIST_H
#define G4_BREMS_PHYSICS_LIST_H 1

#include "G4VModularPhysicsList.hh"

class G4VPhysicsConstructor;
class PhysicsListMessenger;

class PhysicsList : public G4VModularPhysicsList
{
	public:
		PhysicsList();
		virtual ~PhysicsList() override;

		// Mandatory methods to override;
		virtual void ConstructParticle() override;
		virtual void ConstructProcess() override;

		void AddPhysicsList(const G4String& name);

	private:
		G4String fEmName;
		G4VPhysicsConstructor* fEmPhysics;
		PhysicsListMessenger* fMessenger; 

};


#endif