#ifndef URLSHORTENER_H
#define URLSHORTENER_H

#include <unordered_map>
#include <string>

class URLShortener {
private:
    std::unordered_map<std::string, std::string> shortToLong;
    std::unordered_map<std::string, std::string> longToShort;
    std::unordered_map<std::string, int> clickCount;

    std::string generateShortCode();

public:
    URLShortener();

    std::string shortenURL(const std::string& longURL);

    std::string getOriginalURL(const std::string& shortURL);

    void recordVisit(const std::string& shortURL);

    int getVisitCount(const std::string& shortURL);

    void saveToFile();

    void loadFromFile();
};

#endif