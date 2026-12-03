#include "CDNPCComponentTable.h"
#include "eReplicaComponentType.h"

void CDNPCComponentTable::LoadValuesFromDatabase() {
	// Now get the data
	auto tableData = CDClientDatabase::ExecuteQuery("SELECT * FROM NPCComponent");
	auto& entries = GetEntriesMutable();
	while (!tableData.eof()) {
		CDNPCComponent entry;
		entry.id = tableData.getIntField("id", -1);
		entry.chatTextId = tableData.getIntField("chatTextId", -1);
		entry.isOnMinimap = tableData.getIntField("isOnMinimap", -1) == 1 ? true : false;

		entries.insert_or_assign(entry.id, entry);

		tableData.nextRow();
	}

	tableData.finalize();
}

CDNPCComponent CDNPCComponentTable::GetByID(uint32_t id) {
    auto& entries = GetEntriesMutable();

    auto iter = entries.find(id);
    if (iter != entries.end()) {
        return iter->second;
    }

    auto query = CDClientDatabase::CreatePreppedStmt("SELECT * FROM NPCComponent WHERE id = ?;");
    query.bind(1, static_cast<int32_t>(id));

    auto tableData = query.execQuery();

    if (!tableData.eof()) {
        CDNPCComponent entry;

        entry.id = tableData.getIntField("id", -1);
        entry.chatTextId = tableData.getIntField("chatTextId", -1);
        entry.isOnMinimap = tableData.getIntField("isOnMinimap", 0) == 1;

        entries.insert_or_assign(entry.id, entry);

        tableData.finalize();
        return entry;
    }

    tableData.finalize();
    return defaultValue;
}
