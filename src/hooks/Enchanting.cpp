#include "Enchanting.h"
#include "Data/Lookup.h"
#include "Data/ModObjectManager.h"

namespace Hooks
{
	bool Enchanting::InstallHooks()
	{
		logger::info("  Installing Enchanting Hooks..."sv);

        REL::Relocation<std::uintptr_t> vtable{ RE::EnchantmentItem::VTABLE[2] };
        _hasKeyword = vtable.write_vfunc(0x4, &HasKeyword);

		return true;
	}

    bool Enchanting::HasKeyword(const RE::BGSKeywordForm* a_this, const RE::BGSKeyword* keyword) {
        if (!staffEnchantKeyword)
        {
            staffEnchantKeyword = RE::TESForm::LookupByEditorID<RE::BGSKeyword>("MAG_MagicStaffEnchantment"sv);
        }
        
        if (!staffEnchantKeyword || staffEnchantKeyword != keyword) {
            return _hasKeyword(a_this, keyword);
        }
        const auto* enchantment = skyrim_cast<const RE::EnchantmentItem*>(a_this);
        return enchantment && enchantment->GetSpellType() == RE::MagicSystem::SpellType::kStaffEnchantment;
    } 
}