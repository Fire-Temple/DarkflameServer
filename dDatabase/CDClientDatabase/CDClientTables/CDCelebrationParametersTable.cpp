#include "CDCelebrationParametersTable.h"

void CDCelebrationParametersTable::LoadValuesFromDatabase() {
    auto tableData = CDClientDatabase::ExecuteQuery("SELECT * FROM CelebrationParameters");
    auto& entries = GetEntriesMutable();

    while (!tableData.eof()) {
        CDCelebrationParameters entry;

        entry.id = tableData.getIntField("id", 0);
        entry.animation = tableData.getStringField("animation", "");
        entry.backgroundObject = tableData.getIntField("backgroundObject", 0);
        entry.duration = tableData.getFloatField("duration", 0.0f);
        entry.subText = tableData.getStringField("subText", "");
        entry.mainText = tableData.getStringField("mainText", "");
        entry.iconID = tableData.getIntField("iconID", 0);
        entry.celeLeadIn = tableData.getFloatField("celeLeadIn", 0.0f);
        entry.celeLeadOut = tableData.getFloatField("celeLeadOut", 0.0f);
        entry.cameraPathLOT = tableData.getIntField("cameraPathLOT", 0);
        entry.pathNodeName = tableData.getStringField("pathNodeName", "camera1");
        entry.musicCue = tableData.getStringField("musicCue", "");
        entry.soundGUID = tableData.getStringField("soundGUID", "");
        entry.mixerProgram = tableData.getStringField("mixerProgram", "");

        entries.insert_or_assign(entry.id, entry);

        tableData.nextRow();
    }

    tableData.finalize();
}

CDCelebrationParameters CDCelebrationParametersTable::GetByID(uint32_t id) {
    auto& entries = GetEntriesMutable();

    // Check cached entries first
    auto iter = entries.find(id);
    if (iter != entries.end()) {
        return iter->second;
    }

    // Query the database if the entry isn't cached
    auto query = CDClientDatabase::CreatePreppedStmt(
        "SELECT * FROM CelebrationParameters WHERE id = ?;"
    );

    query.bind(1, static_cast<int32_t>(id));

    auto tableData = query.execQuery();

    if (!tableData.eof()) {
        CDCelebrationParameters entry;

        entry.id = tableData.getIntField("id", 0);
        entry.animation = tableData.getStringField("animation", "");
        entry.backgroundObject = tableData.getIntField("backgroundObject", 0);
        entry.duration = tableData.getFloatField("duration", 0.0f);
        entry.subText = tableData.getStringField("subText", "");
        entry.mainText = tableData.getStringField("mainText", "");
        entry.iconID = tableData.getIntField("iconID", 0);
        entry.celeLeadIn = tableData.getFloatField("celeLeadIn", 0.0f);
        entry.celeLeadOut = tableData.getFloatField("celeLeadOut", 0.0f);
        entry.cameraPathLOT = tableData.getIntField("cameraPathLOT", 0);
        entry.pathNodeName = tableData.getStringField("pathNodeName", "camera1");
        entry.musicCue = tableData.getStringField("musicCue", "");
        entry.soundGUID = tableData.getStringField("soundGUID", "");
        entry.mixerProgram = tableData.getStringField("mixerProgram", "");

        entries.insert_or_assign(entry.id, entry);

        tableData.finalize();
        return entry;
    }

    tableData.finalize();
    return defaultValue;
}
