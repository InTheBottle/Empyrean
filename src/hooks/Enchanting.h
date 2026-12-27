#pragma once

namespace Hooks
{
	class Enchanting final
	{
		public:
			static bool InstallHooks();

	private:
		static bool HasKeyword(const RE::BGSKeywordForm* a_this, const RE::BGSKeyword* keyword);
		static inline REL::Relocation<decltype(&HasKeyword)> _hasKeyword;
		static inline RE::BGSKeyword* staffEnchantKeyword;
	};
}