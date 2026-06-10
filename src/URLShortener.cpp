#include "../include/URLShortener.h"

#include <fstream>
#include <random>
#include <sstream>

using namespace std;

URLShortener::URLShortener() {
    loadFromFile();
}

string URLShortener::generateShortCode() {

    static const string chars =
        "abcdefghijklmnopqrstuvwxyz"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "0123456789";

    random_device rd;
    mt19937 gen(rd());

    uniform_int_distribution<> dis(0, chars.size() - 1);

    string code;

    for(int i = 0; i < 6; i++) {
        code += chars[dis(gen)];
    }

    return code;
}

string URLShortener::shortenURL(const string& longURL) {

    if(longToShort.count(longURL))
        return longToShort[longURL];

    string shortCode;

    do {
        shortCode = generateShortCode();
    }
    while(shortToLong.count(shortCode));

    shortToLong[shortCode] = longURL;
    longToShort[longURL] = shortCode;
    clickCount[shortCode] = 0;

    saveToFile();

    return shortCode;
}

string URLShortener::getOriginalURL(const string& shortURL) {

    if(shortToLong.count(shortURL))
        return shortToLong[shortURL];

    return "URL Not Found";
}

void URLShortener::recordVisit(const string& shortURL) {

    if(clickCount.count(shortURL))
        clickCount[shortURL]++;
}

int URLShortener::getVisitCount(const string& shortURL) {

    if(clickCount.count(shortURL))
        return clickCount[shortURL];

    return 0;
}

void URLShortener::saveToFile() {

    ofstream file("data/urls.txt");

    for(auto& entry : shortToLong) {

        file
            << entry.first << "|"
            << entry.second << "|"
            << clickCount[entry.first]
            << endl;
    }

    file.close();
}

void URLShortener::loadFromFile() {

    ifstream file("data/urls.txt");

    if(!file.is_open())
        return;

    string line;

    while(getline(file, line)) {

        stringstream ss(line);

        string shortCode;
        string longURL;
        string clicks;

        getline(ss, shortCode, '|');
        getline(ss, longURL, '|');
        getline(ss, clicks, '|');

        shortToLong[shortCode] = longURL;
        longToShort[longURL] = shortCode;
        clickCount[shortCode] = stoi(clicks);
    }

    file.close();
}