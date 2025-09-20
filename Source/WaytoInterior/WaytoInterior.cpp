#include "WaytoInterior.h"
#include "Modules/ModuleManager.h"

DEFINE_LOG_CATEGORY(LogWaytoInterior);

void FWaytoInteriorModule::StartupModule()
{
	UE_LOG(LogWaytoInterior, Warning, TEXT("WaytoInterior module started"));
}

void FWaytoInteriorModule::ShutdownModule()
{
	UE_LOG(LogWaytoInterior, Warning, TEXT("WaytoInterior module shutdown"));
}

IMPLEMENT_PRIMARY_GAME_MODULE(FWaytoInteriorModule, WaytoInterior, "WaytoInterior");