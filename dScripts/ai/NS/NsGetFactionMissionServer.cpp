#include "NsGetFactionMissionServer.h"
#include "GameMessages.h"
#include "eMissionState.h"
#include "MissionComponent.h"
#include "Character.h"
#include "eReplicaComponentType.h"
#include "ePlayerFlag.h"
#include "dConfig.h"
#include "InventoryComponent.h"

void NsGetFactionMissionServer::OnRespondToMission(Entity* self, int missionID, Entity* player, int reward) {
	if (missionID != 474) return;

	if (reward != LOT_NULL) {
		std::vector<int> factionMissions;
		int celebrationID = -1;
		int32_t flagID = -1;

		if (reward == 6978) {
			// Sentinel
			factionMissions = { 566, 567 };
			celebrationID = 17;
			flagID = 49;
		} else if (reward == 6979) {
			// Assembly
			factionMissions = { 544, 545 };
			celebrationID = 15;
			flagID = 47;
		} else if (reward == 6980) {
			// Venture League
			factionMissions = { 555, 556 };
			celebrationID = 14;
			flagID = 46;
		} else if (reward == 6981) {
			// Paradox
			factionMissions = { 577, 578 };
			celebrationID = 16;
			flagID = 48;
		}

		factionMissions.push_back(778);

		if (celebrationID != -1) {
			GameMessages::SendStartCelebrationEffect(player, player->GetSystemAddress(), celebrationID);
		}

		if (flagID != -1) {
			auto* const character = player->GetCharacter();
			if (character) {
				character->SetPlayerFlag(ePlayerFlag::JOINED_A_FACTION, true);
				character->SetPlayerFlag(flagID, true);
			}
		}

		MissionComponent* mis = static_cast<MissionComponent*>(player->GetComponent(eReplicaComponentType::MISSION));

		for (int mission : factionMissions) {
			mis->AcceptMission(mission);
			mis->CompleteMission(mission);
		}
	}
}

void NsGetFactionMissionServer::OnMissionDialogueOK(Entity* self, Entity* target, int missionID, eMissionState missionState) {
	bool giveMissionItems = Game::config->GetValue("solo_trading_mission") == "1";
	if (giveMissionItems && (missionState == eMissionState::AVAILABLE || missionState == eMissionState::COMPLETE_AVAILABLE)) {
		std::vector<LOT> taskItemLOTs = { 9623, 9624, 9625, 9626 };

		// Sentinel
		if (missionID == 2082) std::erase(taskItemLOTs, 9623);
		// Paradox
		else if (missionID == 2083) std::erase(taskItemLOTs, 9625);
		// Assembly
		else if (missionID == 2084) std::erase(taskItemLOTs, 9624);
		// Venture League
		else if (missionID == 2085) std::erase(taskItemLOTs, 9626);
		else return;

		auto* inventoryComponent = target->GetComponent<InventoryComponent>();

		for (LOT lot : taskItemLOTs) {
			inventoryComponent->AddItem(lot, 1, eLootSourceType::NONE);
		}	
		// TODO: Check against inventory size and mail as backup
		// This appears to be a recurring issue in other scripts also
	}
}