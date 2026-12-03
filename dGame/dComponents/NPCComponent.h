#ifndef __NPCCOMPONENT__H__
#define __NPCCOMPONENT__H__

#include "Component.h"
#include "eReplicaComponentType.h"

struct genericText {
	uint32_t id = 0;
	std::string text = "";
	std::string preconditions = "";
	uint32_t locStatus = 0;
	std::string gate_version = "";
};

class NPCComponent final : public Component {
public:
	static constexpr eReplicaComponentType ComponentType = eReplicaComponentType::CHEST;

	NPCComponent(Entity* parent, const int32_t componentID, int textID);	
	~NPCComponent() override;

	/**
	 * Currently unused
	 */
	void Serialize(RakNet::BitStream& outBitStream, bool isInitialUpdate);
	
	/**
	 * When a player is within the NPC proximity (based on interaction_distance)
	 */
	void OnProximityUpdate(Entity* entering, std::string name, std::string status);
	
	/**
	 * Sets & Gets
	 */
    void SetGenericTexts(const std::vector<genericText>& texts);

    const std::vector<genericText>& GetGenericTexts() const { return genericTexts; }

	genericText GetGenericText(std::size_t index) const;
	

private:

    std::vector<genericText> genericTexts { };

};

#endif  //!__NPCCOMPONENT__H__
