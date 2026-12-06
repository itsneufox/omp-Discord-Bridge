#include "utils.hpp"

#include <iostream>
#include <string>

namespace
{
bool expect(bool condition, const char* message)
{
	if (!condition) std::cerr << "FAIL: " << message << '\n';
	return condition;
}
}

int main()
{
	bool ok = true;
	ok &= expect(DiscordUtils::escapeJson("quote\" slash\\ line\n") == "quote\\\" slash\\\\ line\\n", "JSON escaping");
	ok &= expect(DiscordUtils::unescapeJson("quote\\\" slash\\\\ line\\n") == "quote\" slash\\ line\n", "JSON unescaping");
	ok &= expect(DiscordUtils::urlEncode("a b/c?x=1") == "a%20b%2Fc%3Fx%3D1", "URL encoding");
	ok &= expect(DiscordUtils::base64Encode("M") == "TQ==" && DiscordUtils::base64Encode("Ma") == "TWE=" &&
		DiscordUtils::base64Encode("Man") == "TWFu", "base64 encoding");
	ok &= expect(DiscordUtils::buildJsonObject("hello\"world") == "{\"content\":\"hello\\\"world\"}", "JSON object construction");
	ok &= expect(DiscordUtils::extractJsonString("{\"name\":\"a\\\"b\"}", "name") == "a\"b", "JSON string extraction");
	ok &= expect(DiscordUtils::extractJsonInt("{\"position\": -7}", "position") == -7, "JSON integer extraction");
	ok &= expect(DiscordUtils::extractJsonBool("{\"enabled\": true}", "enabled"), "JSON boolean extraction");
	ok &= expect(DiscordUtils::stringToSnowflake("123456789") == 123456789ULL, "snowflake parsing");
	ok &= expect(DiscordUtils::stringToSnowflake("not-a-snowflake") == 0, "invalid snowflake rejection");
	ok &= expect(DiscordUtils::parseDiscordTimestamp("1970-01-01T00:00:01.000Z") == 1, "Discord timestamp parsing");

	using DiscordUtils::CodePage;
	ok &= expect(DiscordUtils::isValidUtf8("Ol\xC3\xA1") && !DiscordUtils::isValidUtf8("M\xF3" "dulo"), "UTF-8 validation");
	ok &= expect(DiscordUtils::codePageToUtf8("M\xF3" "dulo \x80", CodePage::Windows1252) == "M\xC3\xB3" "dulo \xE2\x82\xAC", "Windows-1252 to UTF-8");
	ok &= expect(DiscordUtils::utf8ToCodePage("A\xC3\xA7\xC3\xA3o \xE2\x82\xAC", CodePage::Windows1252) == "A\xE7\xE3o \x80", "UTF-8 to Windows-1252");
	ok &= expect(DiscordUtils::utf8ToCodePage("ok \xF0\x9F\x91\x8D", CodePage::Windows1252) == "ok ?", "emoji without Windows-1252 byte");
	ok &= expect(DiscordUtils::utf8ToCodePage("bad \xC3", CodePage::Windows1252) == "bad ?", "truncated UTF-8 sequence");
	// "Привет Ёё №" in Windows-1251 and UTF-8.
	ok &= expect(DiscordUtils::codePageToUtf8("\xCF\xF0\xE8\xE2\xE5\xF2 \xA8\xB8 \xB9", CodePage::Windows1251) ==
		"\xD0\x9F\xD1\x80\xD0\xB8\xD0\xB2\xD0\xB5\xD1\x82 \xD0\x81\xD1\x91 \xE2\x84\x96", "Windows-1251 to UTF-8");
	ok &= expect(DiscordUtils::utf8ToCodePage("\xD0\x9F\xD1\x80\xD0\xB8\xD0\xB2\xD0\xB5\xD1\x82 \xD0\x81\xD1\x91 \xE2\x84\x96", CodePage::Windows1251) ==
		"\xCF\xF0\xE8\xE2\xE5\xF2 \xA8\xB8 \xB9", "UTF-8 to Windows-1251");
	ok &= expect(DiscordUtils::utf8ToCodePage("\xC3\xA7 \xF0\x9F\x91\x8D", CodePage::Windows1251) == "? ?", "characters without Windows-1251 byte");
	ok &= expect(DiscordUtils::codePageToUtf8("\x98", CodePage::Windows1251) == "\xEF\xBF\xBD", "unassigned Windows-1251 byte");
	// "Łódź" (Windows-1250), "ğış" (Windows-1254), "Ωμέγα" (Windows-1253).
	ok &= expect(DiscordUtils::utf8ToCodePage("\xC5\x81\xC3\xB3" "d\xC5\xBA", CodePage::Windows1250) == "\xA3\xF3" "d\x9F", "UTF-8 to Windows-1250");
	ok &= expect(DiscordUtils::codePageToUtf8("\xF0\xFD\xFE", CodePage::Windows1254) == "\xC4\x9F\xC4\xB1\xC5\x9F", "Windows-1254 to UTF-8");
	ok &= expect(DiscordUtils::codePageToUtf8("\xD9\xEC\xDD\xE3\xE1", CodePage::Windows1253) == "\xCE\xA9\xCE\xBC\xCE\xAD\xCE\xB3\xCE\xB1", "Windows-1253 to UTF-8");
	return ok ? 0 : 1;
}
