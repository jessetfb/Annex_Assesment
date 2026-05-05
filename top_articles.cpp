#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <stdexcept>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

// ─── libcurl write callback ───────────────────────────────────────────────────
static size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* output) {
    size_t total = size * nmemb;
    output->append(static_cast<char*>(contents), total);
    return total;
}

// ─── Fetch a single page from the API ────────────────────────────────────────
std::string fetchPage(const std::string& url) {
    CURL* curl = curl_easy_init();
    if (!curl) throw std::runtime_error("Failed to init curl");

    std::string response;
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);

    CURLcode res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK)
        throw std::runtime_error(std::string("curl error: ") + curl_easy_strerror(res));

    return response;
}

// ─── Main function ────────────────────────────────────────────────────────────

std::vector<std::string> topArticles(int limit) {
    const std::string BASE_URL = "https://jsonmock.hackerrank.com/api/articles?page=";

    struct Article {
        std::string name;
        int         comments;
    };

    std::vector<Article> articles;

    // Fetch page 1 first to learn total_pages
    std::string firstResponse = fetchPage(BASE_URL + "1");
    json firstJson = json::parse(firstResponse);
    int totalPages = firstJson["total_pages"].get<int>();

    // Helper lambda: process one parsed page
    auto processPage = [&](const json& pageJson) {
        for (const auto& item : pageJson["data"]) {
            // Determine article name
            std::string name;
            if (!item["title"].is_null()) {
                name = item["title"].get<std::string>();
            } else if (!item["story_title"].is_null()) {
                name = item["story_title"].get<std::string>();
            } else {
                continue; // skip if both null
            }

           
            int comments = 0;
            if (!item["num_comments"].is_null()) {
                comments = item["num_comments"].get<int>();
            }

            articles.push_back({name, comments});
        }
    };

    processPage(firstJson); 

    // Fetch remaining pages
    for (int page = 2; page <= totalPages; page++) {
        std::string raw = fetchPage(BASE_URL + std::to_string(page));
        json pageJson = json::parse(raw);
        processPage(pageJson);
    }

    
    std::sort(articles.begin(), articles.end(), [](const Article& a, const Article& b) {
        if (a.comments != b.comments) return a.comments > b.comments;
        return a.name > b.name; // alphabetically decreasing
    });

   
    std::vector<std::string> result;
    for (int i = 0; i < limit && i < static_cast<int>(articles.size()); i++) {
        result.push_back(articles[i].name);
    }
    return result;
}

// ─── Entry point ─────────────────────────────────────────────────────────────
int main() {
    int limit;
    std::cout << "Enter limit: ";
    std::cin >> limit;

    curl_global_init(CURL_GLOBAL_DEFAULT);

    std::vector<std::string> top = topArticles(limit);

    for (const auto& name : top) {
        std::cout << name << "\n";
    }

    curl_global_cleanup();
    return 0;
}