#pragma once

// Custom Classes
#include "CDTable.h"

#include <unordered_map>

struct CDNPCComponent {
	uint32_t id = 0; 			//!< The ID of the component
	uint32_t chatTextId = 0; 	//!< The textID from the genericText table
	bool isOnMinimap = false;	//!< Show the npc as an icon on the minimap, (was intended for enemy bosses)
};


class CDNPCComponentTable : public CDTable<CDNPCComponentTable, std::unordered_map<uint64_t, CDNPCComponent>> {
public:
	void LoadValuesFromDatabase();
	CDNPCComponent GetByID(uint32_t id);
	
private:
	CDNPCComponent defaultValue { };
};
