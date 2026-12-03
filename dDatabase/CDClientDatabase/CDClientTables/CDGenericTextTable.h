#pragma once

// Custom Classes
#include "CDTable.h"

#include <unordered_map>

struct CDGenericText {
	uint32_t textID = 0; 			//!< The ID of the text group
	uint32_t id = 0; 				//!< The ID of the specific text entry
	std::string text = ""; 			//!< The not localized version of the text
	std::string preconditions = ""; //!< The preconditions required to show the text
	uint32_t locStatus = 0; 		//!< locStatus
	std::string gate_version = ""; 	//!< For feature gating
	std::string description = ""; 	//!< Internal entry description
	uint64_t createTime = 0; 		//!< Timestamp the entry was created
};


class CDGenericTextTable : public CDTable<CDGenericTextTable, std::unordered_map<uint64_t, CDGenericText>> {
public:
	void LoadValuesFromDatabase();
	CDGenericText GetByID(uint32_t id);
	std::vector<CDGenericText> GetByTextID(uint32_t textID);
	
private:
	CDGenericText defaultValue { };
};
