#ifndef CHATBOT_H
#define CHATBOT_H

#include <string>

enum class Provider { OpenAI, Gemini };

struct CliOptions {
    std::string model = "gpt-4o-mini";
    std::string prompt;
    std::string provider = "auto";
};

namespace Chatbot {
    void load_dotenv_file(const std::string& path);
    CliOptions parse_args(int argc, char* argv[]);
    Provider resolve_provider(const CliOptions& options);
    std::string resolve_api_key(Provider provider);
    std::string resolve_base_url(Provider provider);
    std::string resolve_chat_path(Provider provider);
    
    std::string request_chat_completion(
        const std::string& api_key,
        const std::string& base_url,
        const std::string& chat_path,
        const std::string& model,
        const std::string& prompt
    );
}

#endif
