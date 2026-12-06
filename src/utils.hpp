/*
 *  Discord Bridge for open.mp
 *  Copyright (c) 2026 Neufox
 */

#pragma once

#include <string>
#include <cstdint>

namespace DiscordUtils
{
	std::string escapeJson(const std::string& str);
	std::string unescapeJson(const std::string& str);
	std::string urlEncode(const std::string& str);
	std::string base64Encode(const std::string& data);

	// Single-byte Windows code pages that SA-MP and open.mp scripts store text
	// in, depending on the server's language.  Discord requires UTF-8.
	enum class CodePage
	{
		Windows874,  // Thai
		Windows1250, // Central European
		Windows1251, // Cyrillic
		Windows1252, // Western European
		Windows1253, // Greek
		Windows1254, // Turkish
		Windows1255, // Hebrew
		Windows1256, // Arabic
		Windows1257, // Baltic
		Windows1258  // Vietnamese
	};

	bool isValidUtf8(const std::string& text);
	std::string codePageToUtf8(const std::string& text, CodePage codePage);
	// Characters without a byte in the code page (emojis, other scripts) become '?'.
	std::string utf8ToCodePage(const std::string& text, CodePage codePage);

	std::string extractJsonString(const std::string& json, const std::string& key);
	int64_t extractJsonInt(const std::string& json, const std::string& key);
	bool extractJsonBool(const std::string& json, const std::string& key);

	std::string buildJsonObject(const std::string& content);
	std::string buildJsonPair(const std::string& key, const std::string& value);
	std::string buildJsonPair(const std::string& key, int64_t value);
	std::string buildJsonPair(const std::string& key, bool value);

	std::string snowflakeToString(uint64_t snowflake);
	uint64_t stringToSnowflake(const std::string& str);

	uint64_t getCurrentTimestamp();
	uint64_t parseDiscordTimestamp(const std::string& timestamp);
}
