#include "../include/URLShortener.h"

#include <iostream>

using namespace std;

int main() {

    URLShortener shortener;

    int choice;

    while(true) {

        cout << "\n===== URL SHORTENER =====\n";
        cout << "1. Shorten URL\n";
        cout << "2. Open URL\n";
        cout << "3. View Click Count\n";
        cout << "4. Exit\n";

        cout << "\nChoice: ";
        cin >> choice;

        cin.ignore();

        if(choice == 1) {

            string longURL;

            cout << "Enter URL: ";
            getline(cin, longURL);

            string code =
                shortener.shortenURL(longURL);

            cout
                << "\nShort URL: tiny.ly/"
                << code
                << endl;
        }

        else if(choice == 2) {

            string code;

            cout << "Enter Short Code: ";
            getline(cin, code);

            string original =
                shortener.getOriginalURL(code);

            if(original != "URL Not Found")
                shortener.recordVisit(code);

            cout
                << "\nOriginal URL: "
                << original
                << endl;
        }

        else if(choice == 3) {

            string code;

            cout << "Enter Short Code(after tiny.ly/): ";
            getline(cin, code);

            cout
                << "Clicks: "
                << shortener.getVisitCount(code)
                << endl;
        }

        else if(choice == 4) {

            cout << "Goodbye\n";
            break;
        }

        else {

            cout << "Invalid Choice\n";
        }
    }

    return 0;
}