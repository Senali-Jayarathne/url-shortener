#include "shortener.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <functional>

std::string generateCode(const std::string& url) {
    // Use std::hash to get a numeric hash of the URL
    std::hash<std::string> hasher;
    size_t hashValue = hasher(url);

    // Character set for the short code
    const std::string chars = "abcdefghijklmnopqrstuvwxyz0123456789";
    std::string code = "";

    // Pick 6 characters from the character set using the hash
    for (int i = 0; i < 6; i++) {
        code += chars[hashValue % chars.size()];
        hashValue /= chars.size();
    }

    return code;
}

void listUrls(const std::vector<UrlEntry>& entries) {
    if (entries.empty()) {
        std::cout << "No URLs saved yet.\n";
        return;
    }

    std::cout << "\n--- Shortened URLs ---\n";
    std::cout << std::left
              << std::setw(5)  << "ID"
              << std::setw(12) << "Short Code"
              << "Original URL\n";
    std::cout << std::string(70, '-') << "\n";

    for (const UrlEntry& e : entries) {
        std::cout << std::left
                  << std::setw(5)  << e.id
                  << std::setw(12) << e.shortCode
                  << e.originalUrl << "\n";
    }
    std::cout << std::string(70, '-') << "\n\n";
}

void addUrl(std::vector<UrlEntry>& entries) {
    UrlEntry e;
    e.id = entries.empty() ? 1 : entries.back().id + 1;

    std::cout << "Enter URL to shorten: ";
    std::cin.ignore();
    std::getline(std::cin, e.originalUrl);

    if (e.originalUrl.empty()) {
        std::cout << "URL cannot be empty.\n";
        return;
    }

    // Check if URL already exists
    for (const UrlEntry& existing : entries) {
        if (existing.originalUrl == e.originalUrl) {
            std::cout << "URL already shortened! Code: " << existing.shortCode << "\n";
            return;
        }
    }

    e.shortCode = generateCode(e.originalUrl);
    entries.push_back(e);

    std::cout << "Shortened! Code: " << e.shortCode << "\n";
    std::cout << "Use this to look up: " << e.originalUrl << "\n";
}

void lookupCode(const std::vector<UrlEntry>& entries) {
    if (entries.empty()) {
        std::cout << "No URLs saved yet.\n";
        return;
    }

    std::string code;
    std::cout << "Enter short code: ";
    std::cin.ignore();
    std::getline(std::cin, code);

    for (const UrlEntry& e : entries) {
        if (e.shortCode == code) {
            std::cout << "\nFound!\n";
            std::cout << "Original URL: " << e.originalUrl << "\n\n";
            return;
        }
    }

    std::cout << "No URL found for code: " << code << "\n";
}

void deleteUrl(std::vector<UrlEntry>& entries) {
    if (entries.empty()) {
        std::cout << "No URLs to delete.\n";
        return;
    }

    listUrls(entries);

    int id;
    std::cout << "Enter ID to delete: ";
    std::cin >> id;

    for (int i = 0; i < (int)entries.size(); i++) {
        if (entries[i].id == id) {
            entries.erase(entries.begin() + i);
            std::cout << "Entry [" << id << "] deleted.\n";
            return;
        }
    }

    std::cout << "ID " << id << " not found.\n";
}

void saveUrls(const std::vector<UrlEntry>& entries) {
    std::ofstream file("urls.txt");

    if (!file.is_open()) {
        std::cout << "Error: could not save.\n";
        return;
    }

    for (const UrlEntry& e : entries) {
        file << e.id          << "|"
             << e.shortCode   << "|"
             << e.originalUrl << "\n";
    }

    file.close();
}

void loadUrls(std::vector<UrlEntry>& entries) {
    std::ifstream file("urls.txt");
    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string token;
        UrlEntry e;

        std::getline(ss, token, '|'); e.id          = std::stoi(token);
        std::getline(ss, token, '|'); e.shortCode   = token;
        std::getline(ss, token, '|'); e.originalUrl = token;

        entries.push_back(e);
    }

    file.close();
}