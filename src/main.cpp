#include "Version.h"

void MessageHandler(SKSE::MessagingInterface::Message* a_message)
{
	// TODO: Setup SKSE API with Open Papyrus to opt-in the vanilla natives
	switch (a_message->type) {
	case SKSE::MessagingInterface::kPreLoadGame:
	case SKSE::MessagingInterface::kNewGame:
	case SKSE::MessagingInterface::kPostLoad:
	case SKSE::MessagingInterface::kPostLoadGame:
	case SKSE::MessagingInterface::kPostPostLoad:
	default:
		break;
	}
}

SKSEPluginInfo(
	.Version = {Project::Version::MAJOR, Project::Version::MINOR, Project::Version::PATCH},
	.Name = Project::NAME,
	.Author = Project::AUTHOR,
	.SupportEmail = "N/A",
	.StructCompatibility = SKSE::StructCompatibility::Independent,
	)

extern "C" DLLEXPORT const char* APIENTRY GetPluginVersion()
{
	return Project::Version::NAME.data();
}

SKSEPluginLoad(const SKSE::LoadInterface* a_skse)
{
	auto logLevel = REX::ELogLevel::Info;
#ifdef _DEBUG
	logLevel = REX::ELogLevel::Debug;
#endif

	const auto initInfo = SKSE::InitInfo{
		.log = true,
		.logLevel = logLevel,
		.trampoline = false,
		.trampolineSize = 0x0
	};
	SKSE::Init(a_skse, initInfo);

	logger::info("DLL initialized");


	auto messaging = SKSE::GetMessagingInterface();
	messaging->RegisterListener(MessageHandler);

	return true;
}
