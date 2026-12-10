#include "TreasureChestDragonServer.h"
#include "ScriptedActivityComponent.h"
#include "TeamManager.h"
#include "EntityManager.h"
#include "Loot.h"

void TreasureChestDragonServer::OnStartup(Entity* self) {

}

void TreasureChestDragonServer::OnUse(Entity* self, Entity* user) {
	if (self->GetVar<bool>(u"used")) return;
	self->SetVar<bool>(u"used", true);
	
	// Tell the client
	self->SetNetworkVar<bool>(u"bUsed", true);

	auto* scriptedActivityComponent = self->GetComponent<ScriptedActivityComponent>();

	if (scriptedActivityComponent == nullptr) {
		return;
	}
	
	auto* team = TeamManager::Instance()->GetTeam(user->GetObjectID());
	
	Loot::DropActivityLoot(user, self->GetObjectID(), scriptedActivityComponent->GetActivityID(), team ? team->members.size() : 1);

	// Cleanup dead object
	self->AddTimer("killChestServer", 2.0f);
}

void TreasureChestDragonServer::OnTimerDone(Entity* self, std::string timerName) {
	if (timerName == "killChestServer") {
		self->Smash(self->GetObjectID());
	}
}
