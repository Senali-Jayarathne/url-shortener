#ifndef SHORTENER_H
#define SHORTENER_H

#include <string>
#include <vector>

struct UrlEntry {
    int id;
    std::string shortCode;
    std::string originalUrl;
};

std::string generateCode(const std::string& url);
void addUrl(std::vector<UrlEntry>& entries);
void listUrls(const std::vector<UrlEntry>& entries);
void lookupCode(const std::vector<UrlEntry>& entries);
void deleteUrl(std::vector<UrlEntry>& entries);
void saveUrls(const std::vector<UrlEntry>& entries);
void loadUrls(std::vector<UrlEntry>& entries);

#endif