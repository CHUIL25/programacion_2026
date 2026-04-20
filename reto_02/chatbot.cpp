#include "chatbot.h"
#include "mensaje.h"
#include <iostream>
#include <fstream>
#include <curl/curl.h>
#include <stdexcept>

namespace Chatbot {
    void set_env_value(const std::string& key, const std::string& value) {
#ifdef _WIN32
        _putenv_s(key.c_str(), value.c_str());
#else
        setenv(key.c_str(), value.c_str(), 1);
#endif
    }

    void load_dotenv_file(const std::string& path) {
        std::ifstream dotenv_file(path);
        if (!dotenv_file.is_open()) return;
        std::string line;
        while (std::getline(dotenv_file, line)) {
            const std::string cleaned = Mensaje::trim(line);
            if (cleaned.empty() || cleaned[0] == '#') continue;
            const size_t separator = cleaned.find('=');
            if (separator == std::string::npos || separator == 0) continue;
            const std::string key = Mensaje::trim(cleaned.substr(0, separator));
            std::string value = Mensaje::trim(cleaned.substr(separator + 1));
            if (value.size() >= 2 && ((value.front() == '"' && value.back() == '"') || (value.front() == '\'' && value.back() == '\''))) {
                value = value.substr(1, value.size() - 2);
            }
            if (key.empty()) continue;
            const char* existing = std::getenv(key.c_str());
            if (existing == nullptr || std::string(existing).empty()) set_env_value(key, value);
        }
    }

    Provider resolve_provider(const CliOptions& options) {
        const std::string provider = Mensaje::to_lower(options.provider);
        if (provider.empty() || provider == "auto") {
            const std::string model = Mensaje::to_lower(options.model);
            if (Mensaje::starts_with(model, "gemini")) {
                return Provider::Gemini;
            }
            return Provider::OpenAI;
        }

        if (provider == "openai") {
            return Provider::OpenAI;
        }

        if (provider == "gemini" || provider == "google" || provider == "google-gemini") {
            return Provider::Gemini;
        }

        throw std::runtime_error("Unknown provider: " + options.provider + ". Use openai, gemini, or auto.");
    }

    std::string resolve_api_key(Provider provider) {
        if (provider == Provider::OpenAI) {
            const char* value = std::getenv("OPENAI_API_KEY");
            if (value != nullptr && !std::string(value).empty()) {
                return value;
            }
            throw std::runtime_error("Missing OPENAI_API_KEY environment variable.");
        }

        const char* gemini_value = std::getenv("GEMINI_API_KEY");
        if (gemini_value != nullptr && !std::string(gemini_value).empty()) {
            return gemini_value;
        }

        const char* google_value = std::getenv("GOOGLE_API_KEY");
        if (google_value != nullptr && !std::string(google_value).empty()) {
            return google_value;
        }

        throw std::runtime_error("Missing GEMINI_API_KEY (or GOOGLE_API_KEY) environment variable.");
    }

    std::string resolve_base_url(Provider provider) {
        if (provider == Provider::OpenAI) {
            const char* env_value = std::getenv("OPENAI_BASE_URL");
            if (env_value == nullptr || std::string(env_value).empty()) {
                return "https://api.openai.com";
            }
            return std::string(env_value);
        }

        const char* env_value = std::getenv("GEMINI_BASE_URL");
        if (env_value == nullptr || std::string(env_value).empty()) {
            return "https://generativelanguage.googleapis.com/v1beta/openai";
        }
        return std::string(env_value);
    }

    std::string resolve_chat_path(Provider provider) {
        if (provider == Provider::Gemini) {
            return "/chat/completions";
        }
        return "/v1/chat/completions";
    }

    CliOptions parse_args(int argc, char* argv[]) {
        CliOptions options;

        for (int index = 1; index < argc; ++index) {
            const std::string arg = argv[index];

            if (arg == "--model" && index + 1 < argc) {
                options.model = argv[++index];
                continue;
            }

            if (arg == "--prompt" && index + 1 < argc) {
                options.prompt = argv[++index];
                continue;
            }

            if (arg == "--provider" && index + 1 < argc) {
                options.provider = argv[++index];
                continue;
            }

            if (arg == "-h" || arg == "--help") {
                std::cout << "Usage: chatbot_terminal [--provider <openai|gemini|auto>] [--model <model>] [--prompt <text>]\n";
                std::cout << "If --prompt is omitted, the program reads a single line from stdin.\n";
                std::exit(0);
            }

            throw std::runtime_error("Unknown argument: " + arg);
        }

        return options;
    }

    size_t write_callback(void* contents, size_t size, size_t nmemb, void* userp) {
        const size_t total_size = size * nmemb;
        static_cast<std::string*>(userp)->append(static_cast<char*>(contents), total_size);
        return total_size;
    }

    std::string request_chat_completion(const std::string& api_key, const std::string& base_url, const std::string& chat_path, const std::string& model, const std::string& prompt) {
        CURL* curl = curl_easy_init();
        std::string response;
        if (!curl) return "";

        std::string payload = "{\"model\":\"" + Mensaje::escape_json(model) + "\",\"messages\":[{\"role\":\"user\",\"content\":\"" + Mensaje::escape_json(prompt) + "\"}]}";
        struct curl_slist* headers = nullptr;
        headers = curl_slist_append(headers, ("Authorization: Bearer " + api_key).c_str());
        headers = curl_slist_append(headers, "Content-Type: application/json");

        curl_easy_setopt(curl, CURLOPT_URL, (base_url + chat_path).c_str());
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, payload.c_str());
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

        curl_easy_perform(curl);
        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
        return response;
    }
}
