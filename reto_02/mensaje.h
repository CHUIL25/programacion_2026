#ifndef MENSAJE_H
#define MENSAJE_H

#include <string>

namespace Mensaje {
    std::string trim(const std::string& value);
    std::string escape_json(const std::string& input);
    std::string unescape_json_string(const std::string& input);
    std::string extract_content_field(const std::string& json_response);
    std::string to_lower(std::string value);
    bool starts_with(const std::string& value, const std::string& prefix);
}

#endif
