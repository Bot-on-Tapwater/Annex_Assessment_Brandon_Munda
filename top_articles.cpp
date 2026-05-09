#include <iostream>
#include <vector>
#include <nlohmann/json.hpp> // Allows us to work with json data in cpp
#include <curl/curl.h> // Allows us to make calls to third party apis
#include <algorithm> // Allus us to use find to check for a string in a vector !!! No longer needed

using namespace std;
using json = nlohmann::json;

// curl usage obtained from: https://gist.github.com/alghanmi/c5d7b761b2c9ab199157/raw/curl_example.cpp
static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp)
{
    ((std::string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}

json makeApiCall(string url) {
    CURL *curl;
    CURLcode res;
    std::string readBuffer;

    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
        res = curl_easy_perform(curl);
        curl_easy_cleanup(curl);

        json articleResponse = json::parse(readBuffer);

        return articleResponse;
    }

    exit(EXIT_FAILURE);
}

vector<string> topArticles(int limit) {
    string articleApiUrl = "https://jsonmock.hackerrank.com/api/articles";
    vector<string> articleNames; // Vector (dynamic array) to store our article names
    std::vector<json> articleApiData; // Vector to store data values from the json responses
    int totalNoPages = 0;

    json response = makeApiCall(articleApiUrl);

    std::string totalPages = response["total_pages"].dump();

    totalNoPages = std::stoi(totalPages); // stoi converts the string to an integer

    for (int i = 1; i <= totalNoPages; i++) {
        std::string articleApiUrlWithPageCount = articleApiUrl + "?page=" + to_string(i);

        json pageResponse = makeApiCall(articleApiUrlWithPageCount);

        std::vector<json> pageData = pageResponse["data"];

        for (int j = 0; j < pageData.size(); j++) {
            json articleObject = pageData[j];
            json articleData;
            string articleName;


            // Check if both title and story_title are null
            // If both are null skip that article
            if (articleObject["title"].is_null() && articleObject["story_title"].is_null()) {
                ;
            } else {
                if (articleObject["title"].is_null()) {
                    articleName = articleObject["story_title"];
                } else {
                    articleName = articleObject["title"];
                }
                articleData["num_comments"] = articleObject["num_comments"];
                articleData["article_name"] = articleName;
                articleApiData.push_back(articleData);
            };
            
        };
    };


    // Sorts our array of json data numerically using num_comments value
    // If there is a tie in the number of comments sort by article name alphabetically
    // Article name is derived from title or story_title from the response objects in ["data"]
    std::sort(articleApiData.begin(), articleApiData.end(), [](const json& a, const json& b) {
        if (a["num_comments"] != b["num_comments"]) {
            return a["num_comments"] > b["num_comments"];
        }
        return a["article_name"] < b["article_name"];
    });

    // Create a list of article names from our list of article objects
    std::transform(articleApiData.begin(), articleApiData.end(),
                    std::back_inserter(articleNames),
                    [](const json& article) {
                        return article["article_name"].get<std::string>();
                    });
    
    // Slice our array (using limit)
    // If limit is greater than the articles present or a negative integer exit the function
    if (limit <= articleNames.size() && limit >= 0) {
        std::vector<string> articleNamesWithLimit;
    
        articleNamesWithLimit.assign(articleNames.begin(), articleNames.begin() + limit);

        for (const auto& item : articleNamesWithLimit) {
            std::cout << item << "\n\n";
        }

        return articleNamesWithLimit;

    } else {
        exit(EXIT_FAILURE);
    }

}