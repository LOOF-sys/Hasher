#include "hasher.hpp"

char Base64Chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
char Base96Chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 ~!?\\@#$%^&*()_+=-`[]{}|\"';:<>,.+/";

#define BaseChars Base96Chars
constexpr uint64_t BaseLimit = (sizeof(BaseChars) - 1);

std::string Hasher_CreateHashOf(uint64_t* data, uint64_t len, bool UseSalts, uint64_t salt, uint64_t salt2)
{
	std::string Hash = "";
	for (uint64_t i = 0; i < (len / sizeof(uint64_t)); i++)
	{	
		uint64_t DataSegment = data[i];
		if (UseSalts) DataSegment = (DataSegment ^ salt2) ^ salt;
		if (!DataSegment)
		{
			Hash = Hash + "A";
			continue;
		}
		while (DataSegment > 1)
		{
			Hash = Hash + BaseChars[(DataSegment % BaseLimit)];
			DataSegment = DataSegment / BaseLimit;
		}
	}
	sizeof(Base64Chars);
	std::string ReversedHash;
	for (int64_t i = Hash.size(); i >= 0; i--) ReversedHash = ReversedHash + Hash[i];
	return ReversedHash;
}