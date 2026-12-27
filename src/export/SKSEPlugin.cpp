#include "Hooks/Pickpocket.h"
#include "hooks/Destruction.h"
#include "Data/ModObjectManager.h"
#include "Hooks/Hooks.h"
#include "Papyrus/Papyrus.h"
#include "Serialization/Serde.h"
#include "Settings/INI/INISettings.h"
#include "Settings/JSON/JSONSettings.h"
#include "Hooks/Enchanting.h"
#include "Hooks/Smithing.h"
#include "hooks/Block.h"
#include "Hooks/Lockpicking.h"
#include "Hooks/LocationalDamage.h"
#include "Hooks/Masterwork.h"
#include "Data/RecipeGenerator.h"
#include "Serialization/SerializationManager/SerializationManager.h"
#include "LeveledList/LeveledList.h"
#include "NPCTemplate/NPCTemplate.h"
#include "FormList/FormList.h"
#include "Weapon/Weapon.h"

static void MessageEventCallback(SKSE::MessagingInterface::Message* a_msg)
{
	switch (a_msg->type) {
	case SKSE::MessagingInterface::kDataLoaded:
		SECTION_SEPARATOR;
		if (!Data::PreloadModObjects()) {
			SKSE::stl::report_and_fail("Failed to preload mod objects. Check the log for more information."sv);
		}

		SECTION_SEPARATOR;
		Hooks::Pickpocket::InstallActivateHook();
		//Hooks::Destruction::LoadData();
		//Hooks::ProcessSpellsForPatching();
		Hooks::Smithing::LoadData();
		Hooks::Block::LoadData();
		Hooks::Lockpicking::LoadData();
		Hooks::LocationalDamage::LoadData();
		Hooks::Masterwork::LoadData();
		Hooks::Enchanting::InstallHooks();

		SECTION_SEPARATOR;
		Data::RecipeGenerator::Run();

		SECTION_SEPARATOR;
		LeveledList::Load();

		SECTION_SEPARATOR;
		NPCTemplate::Load();

		SECTION_SEPARATOR;
		FormList::Load();

		SECTION_SEPARATOR;
		Weapon::Load();

		SECTION_SEPARATOR;
		logger::info("Finished startup tasks, enjoy your game!"sv);
		break;

	case SKSE::MessagingInterface::kPostLoadGame:
		SECTION_SEPARATOR;
		logger::info("Post Load Game"sv);
		Hooks::Smithing::FixAutomatonPotionsInContainer(RE::PlayerCharacter::GetSingleton());
		Hooks::Masterwork::OnPostLoadGame();
		break;

	default:
		break;
	}
}

SKSEPluginInfo(
	.Version = Plugin::VERSION,
	.Name = Plugin::NAME,
	.Author = "Steelfeathers & SeaSparrow"sv,
	.RuntimeCompatibility = SKSE::VersionIndependence::AddressLibrary
)

SKSE_PLUGIN_LOAD(const SKSE::LoadInterface* a_skse)
{
	SKSE::Init(a_skse, { .trampoline = true, .trampolineSize = 453 });
	logger::info("Author: Steelfeathers, SeaSparrow, and Bottle"sv);
	logger::info("Runtime: {} ({})"sv, REL::Module::get().version().string(), REL::Module::IsVR() ? "VR"sv : REL::Module::IsAE() ? "AE"sv : "SE"sv);
	SECTION_SEPARATOR;

	logger::info("Performing startup tasks..."sv);

	if (!Settings::INI::Read()) {
		SKSE::stl::report_and_fail("Failed to load INI settings. Check the log for more information."sv);
	}
	SECTION_SEPARATOR;
	if (!Settings::JSON::Read()) {
		SKSE::stl::report_and_fail("Failed to read JSON settings. Check the log for more information."sv);
	}
	SECTION_SEPARATOR;
	if (!Hooks::Install()) {
		SKSE::stl::report_and_fail("Failed to install hooks. Check the log for more information."sv);
	}
	SECTION_SEPARATOR;

	SKSE::GetPapyrusInterface()->Register(Papyrus::RegisterFunctions);

	const auto messaging = SKSE::GetMessagingInterface();
	messaging->RegisterListener(&MessageEventCallback);

	logger::info("Setting up serialization system..."sv);
	const auto serialization = SKSE::GetSerializationInterface();
	serialization->SetUniqueID(Serialization::ID);
	serialization->SetSaveCallback(&Serialization::SaveCallback);
	serialization->SetLoadCallback(&Serialization::LoadCallback);
	serialization->SetRevertCallback(&Serialization::RevertCallback);
	Serialization::SerializationManager::ObjectManager::GetSingleton()->RegisterObject(Hooks::Masterwork::GetSingleton(), Hooks::Masterwork::RecordType);
	logger::info("  >Registered necessary functions."sv);
	SECTION_SEPARATOR;

	return true;
}