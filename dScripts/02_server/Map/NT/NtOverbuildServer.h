#pragma once
#include "NtFactionSpyServer.h"
#include "NtBcSubmitServer.h"

class NtOverbuildServer : public NtFactionSpyServer, public NtBcSubmitServer {
	void SetVariables(Entity* self) override;
	void OnMissionDialogueOK(Entity* self, Entity* target, int missionID, eMissionState missionState) override;
	const std::u16string m_OtherEntitiesGroupVariable = u"SpyConvo2Group";
};
