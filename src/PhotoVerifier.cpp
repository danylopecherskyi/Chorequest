#include "PhotoVerifier.h"
#include <algorithm>
#include <cctype>
#include <fstream>

namespace {
std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}

bool hasImageExt(const std::string& path) {
    const auto dot = path.find_last_of('.');
    if (dot == std::string::npos) return false;
    const std::string ext = toLower(path.substr(dot));
    return ext == ".jpg" || ext == ".jpeg" || ext == ".png";
}
}

bool PhotoVerifier::verify(const std::string& imagePath, const Quest& quest) const {
    if (imagePath.empty() || !hasImageExt(imagePath))
        return false;

    std::ifstream f(imagePath, std::ios::binary);
    if (!f.good())
        return false;

    // ------------------------------------------------------------------
    // TODO: реальна перевірка через ШІ (libcurl + HTTPS API)
    //
    // 1) CMake: find_package(CURL) і target_link_libraries(chorequest PRIVATE CURL::libcurl)
    // 2) POST multipart:
    //      - поле "image" = файл imagePath
    //      - поле "prompt" = "Чи видно на фото виконання квесту: "
    //                        + quest.title() + ". " + quest.description()
    // 3) Очікувана відповідь JSON, наприклад {"verified": true}
    // 4) Повертати verified == true.
    //
    // Приклад скелета (НЕ компілюється без libcurl — залиш закоментованим):
    //
    //   CURL* curl = curl_easy_init();
    //   curl_mime* mime = curl_mime_init(curl);
    //   curl_mimepart* part = curl_mime_addpart(mime);
    //   curl_mime_name(part, "image");
    //   curl_mime_filedata(part, imagePath.c_str());
    //   part = curl_mime_addpart(mime);
    //   curl_mime_name(part, "prompt");
    //   std::string prompt = quest.title() + " | " + quest.description();
    //   curl_mime_data(part, prompt.c_str(), CURL_ZERO_TERMINATED);
    //   curl_easy_setopt(curl, CURLOPT_URL, "https://your-ai-api.example/verify");
    //   curl_easy_setopt(curl, CURLOPT_MIMEPOST, mime);
    //   CURLcode res = curl_easy_perform(curl);
    //   curl_mime_free(mime);
    //   curl_easy_cleanup(curl);
    //   return res == CURLE_OK && bodyContainsVerifiedTrue;
    //
    (void)quest;
    return true;
}
