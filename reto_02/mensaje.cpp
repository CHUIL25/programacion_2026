#include "mensaje.h"
#include <regex>
#include <algorithm>
#include <cctype>

namespace Mensaje {
    std::string trim(const std::string& value) {
        const std::string whitespace = " \t\r\n";
        const size_t start = value.find_first_not_of(whitespace);
        if (start == std::string::npos) return "";
        const size_t end = value.find_last_not_of(whitespace);
        return value.substr(start, end - start + 1);
    }

    std::string escape_json(const std::string& input) {
        std::string escaped;
        escaped.reserve(input.size() + 8);
        for (const char ch : input) {
            switch (ch) {
                case '"': escaped += "\\\""; break;
                case '\\': escaped += "\\\\"; break;
                case '\b': escaped += "\\b"; break;
                case '\f': escaped += "\\f"; break;
                case '\n': escaped += "\\n"; break;
                case '\r': escaped += "\\r"; break;
                case '\t': escaped += "\\t"; break;
                default: escaped += ch; break;
            }
        }
        return escaped;
    }

    std::string unescape_json_string(const std::string& input) {
        std::string output;
        output.reserve(input.size());
        for (size_t index = 0; index < input.size(); ++index) {
            if (input[index] != '\\') { output += input[index]; continue; }
            if (index + 1 >= input.size()) break;
            const char next = input[++index];
            switch (next) {
                case '"': output += '"'; break;
                case '\\': output += '\\'; break;
                case '/': output += '/'; break;
                case 'b': output += '\b'; break;
                case 'f': output += '\f'; break;
                case 'n': output += '\n'; break;
                case 'r': output += '\r'; break;
                case 't': output += '\t'; break;
                default: output += next; break;
            }
        }
        return output;
    }

    std::string extract_content_field(const std::string& json_response) {
        const std::regex content_regex("\"content\"\\s*:\\s*\"((?:\\\\.|[^\\\"])*)\"");
        std::smatch match;
        if (std::regex_search(json_response, match, content_regex) && match.size() > 1) {
            return unescape_json_string(match[1].str());
        }
        return "";
    }

    std::string to_lower(std::string value) {
        std::transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) {
            return static_cast<char>(std::tolower(ch));
        });
        return value;
    }

    bool starts_with(const std::string& value, const std::string& prefix) {
        return value.size() >= prefix.size() && value.compare(0, prefix.size(), prefix) == 0;
    }
}
