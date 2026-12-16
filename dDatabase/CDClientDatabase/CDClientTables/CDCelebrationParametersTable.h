#pragma once

// Custom Classes
#include "CDTable.h"

#include <unordered_map>

struct CDCelebrationParameters {
	uint32_t id = 0; 						//!< The ID of the specific text entry
	std::string animation = ""; 			//!< The animation name for the backgroundObject to play
	uint32_t backgroundObject = 0; 			//!< The background object containing the celebration environment
	float duration = 0.0f; 					//!< The duration of the Celebration
	std::string subText = ""; 				//!< Secondary text to use in the connected flash billboard
	std::string mainText = ""; 				//!< Primary text to use in the connected flash billboard
	int32_t iconID = 0;						//!< Icon to use in the connected flash billboard
	float celeLeadIn = 0.0f; 				//!< The lead in duration of the Celebration
	float celeLeadOut = 0.0f; 				//!< The lead out duration of the Celebration
	uint32_t cameraPathLOT = 0; 			//!< The LOT of the camera object
	std::string pathNodeName = "camera1"; 	//!< Name of the NiNode in the camera object to attach the player camera to

	// Many environmental settings in this section are only used by the client, implement if needed
	
	std::string musicCue = "";				//!< The music cue to play
	std::string soundGUID = ""; 			//!< The NDAudioEmitter GUID to play
	std::string mixerProgram = ""; 			//!< The mixerProgram to use
};


class CDCelebrationParametersTable : public CDTable<CDCelebrationParametersTable, std::unordered_map<uint32_t, CDCelebrationParameters>> {
public:
	void LoadValuesFromDatabase();
	CDCelebrationParameters GetByID(uint32_t id);
	
private:
	CDCelebrationParameters defaultValue { };
};
