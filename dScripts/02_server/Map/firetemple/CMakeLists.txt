set(DSCRIPTS_SOURCES_02_SERVER_MAP_FIRETEMPLE
	"FtZoneControl.cpp"

	"FtGarmadonTornado.cpp"
	"FtBossManager.cpp"
	"FtBossActivators.cpp"

	"FtLeg.cpp"
	"FtMovingDoor.cpp"
	"FtMovingDoor4Statues.cpp"
	"FtLowBlades.cpp"
	"FtWavesManager.cpp"
    "ElevatorSpinner.cpp"
    "BladesKillcountEvent.cpp"
    "TiersKillcountEvent.cpp"
   	"SpinnerSeesaw.cpp"
    "SimpleOnceMover.cpp"
    "SpinnerHighBladeGen.cpp"
    "SpinnerHighBlade.cpp"
	"BaseInteractDropLootChest.cpp"
    "InstanceDragon.cpp"
    "DoorIndicatorServer.cpp"
    "SpawnerSpinner30.cpp"
    "FtFlameJetServer.cpp"
    "SpinnerLowBlade.cpp"
    "SpinnerDart.cpp"
    "MillstoneEvent.cpp"
    "Button70.cpp"
    "SpawnerSpinner71.cpp"
    "SpinnerWaves.cpp"
	)

add_library(dScriptsServerMapFireTemple OBJECT ${DSCRIPTS_SOURCES_02_SERVER_MAP_FIRETEMPLE})
target_include_directories(dScriptsServerMapFireTemple PUBLIC ".")
target_link_libraries(dScriptsServerMapFireTemple
	dScriptsServerMapGeneral
)
target_precompile_headers(dScriptsServerMapFireTemple REUSE_FROM dScriptsBase)