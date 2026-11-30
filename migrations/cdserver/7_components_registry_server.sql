DELETE FROM ComponentsRegistry
WHERE rowid NOT IN (
    SELECT MIN(rowid)
    FROM ComponentsRegistry
    GROUP BY id, component_type
);

CREATE UNIQUE INDEX IF NOT EXISTS uq_components_registry
ON ComponentsRegistry (id, component_type);

INSERT INTO ComponentsRegistry
    (id, component_type, component_id)
SELECT
    id,
    component_type,
    component_id
FROM ComponentsRegistryServer
WHERE 1
ON CONFLICT(id, component_type)
DO UPDATE SET
    component_id = excluded.component_id;
