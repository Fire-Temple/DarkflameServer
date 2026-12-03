#include "CDGenericTextTable.h"
#include "eReplicaComponentType.h"

void CDGenericTextTable::LoadValuesFromDatabase() {
    auto tableData = CDClientDatabase::ExecuteQuery("SELECT * FROM genericText");
    auto& entries = GetEntriesMutable();

    while (!tableData.eof()) {
        CDGenericText entry;

        entry.textID = tableData.getIntField("textID", 0);
        entry.id = tableData.getIntField("id", 0);
        entry.text = tableData.getStringField("text", "");
        entry.preconditions = tableData.getStringField("preconditions", "");
        entry.locStatus = tableData.getIntField("locStatus", 0);
        entry.gate_version = tableData.getStringField("gate_version", "");
        entry.description = tableData.getStringField("description", "");
        entry.createTime = tableData.getInt64Field("createTime", 0);

        entries.insert_or_assign(entry.id, entry);

        tableData.nextRow();
    }

    tableData.finalize();
}

CDGenericText CDGenericTextTable::GetByID(uint32_t id) {
    auto& entries = GetEntriesMutable();

    // Check cached entries first
    auto iter = entries.find(id);
    if (iter != entries.end()) {
        return iter->second;
    }

    // Query the database if the entry isn't cached
    auto query = CDClientDatabase::CreatePreppedStmt(
        "SELECT * FROM genericText WHERE id = ?;"
    );

    query.bind(1, static_cast<int32_t>(id));

    auto tableData = query.execQuery();

    if (!tableData.eof()) {
        CDGenericText entry;

        entry.textID = tableData.getIntField("textID", 0);
        entry.id = tableData.getIntField("id", 0);
        entry.text = tableData.getStringField("text", "");
        entry.preconditions = tableData.getStringField("preconditions", "");
        entry.locStatus = tableData.getIntField("locStatus", 0);
        entry.gate_version = tableData.getStringField("gate_version", "");
        entry.description = tableData.getStringField("description", "");
        entry.createTime = tableData.getInt64Field("createTime", 0);

        entries.insert_or_assign(entry.id, entry);

        tableData.finalize();
        return entry;
    }

    tableData.finalize();
    return defaultValue;
}

std::vector<CDGenericText> CDGenericTextTable::GetByTextID(uint32_t textID) {
    std::vector<CDGenericText> results;

    auto& entries = GetEntriesMutable();

    // Try cached entries first
    for (const auto& [id, entry] : entries) {
        if (entry.textID == textID) results.push_back(entry);
    }
    if (!results.empty()) return results;

    // Query the database
    auto query = CDClientDatabase::CreatePreppedStmt("SELECT * FROM genericText WHERE textID = ?;");
    query.bind(1, static_cast<int32_t>(textID));

    auto tableData = query.execQuery();

    while (!tableData.eof()) {
        CDGenericText entry;

        entry.textID = tableData.getIntField("textID", 0);
        entry.id = tableData.getIntField("id", 0);
        entry.text = tableData.getStringField("text", "");
        entry.preconditions = tableData.getStringField("preconditions", "");
        entry.locStatus = tableData.getIntField("locStatus", 0);
        entry.gate_version = tableData.getStringField("gate_version", "");
        entry.description = tableData.getStringField("description", "");
        entry.createTime = tableData.getInt64Field("createTime", 0);

        entries.insert_or_assign(entry.id, entry);
        results.push_back(entry);

        tableData.nextRow();
    }

    tableData.finalize();

    return results;
}
