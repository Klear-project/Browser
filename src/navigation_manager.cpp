#include "navigation_manager.h"
#include <iostream>
#include <algorithm>
#include <cctype>
#include <ctime>

NavigationManager::NavigationManager()
    : current_url_("about:blank"), current_title_("New Tab") {
}

NavigationManager::~NavigationManager() {
}

void NavigationManager::Navigate(const std::string& url) {
    std::string normalized_url = NormalizeURL(url);
    current_url_ = normalized_url;
    AddToHistory(normalized_url, current_title_);
    forward_history_.clear();
    std::cout << "Navigating to: " << normalized_url << std::endl;
}

void NavigationManager::GoBack() {
    if (!CanGoBack()) return;

    forward_history_.push_back({current_url_, current_title_});
    HistoryEntry entry = back_history_.back();
    back_history_.pop_back();

    current_url_ = entry.url;
    current_title_ = entry.title;

    std::cout << "Went back to: " << current_url_ << std::endl;
}

void NavigationManager::GoForward() {
    if (!CanGoForward()) return;

    back_history_.push_back({current_url_, current_title_});
    HistoryEntry entry = forward_history_.back();
    forward_history_.pop_back();

    current_url_ = entry.url;
    current_title_ = entry.title;

    std::cout << "Went forward to: " << current_url_ << std::endl;
}

bool NavigationManager::CanGoBack() const {
    return !back_history_.empty();
}

bool NavigationManager::CanGoForward() const {
    return !forward_history_.empty();
}

void NavigationManager::AddToHistory(const std::string& url, const std::string& title) {
    back_history_.push_back({url, title, std::time(nullptr)});

    // Limit history to last 100 entries
    if (back_history_.size() > 100) {
        back_history_.erase(back_history_.begin());
    }
}

const std::vector<HistoryEntry>& NavigationManager::GetHistory() const {
    return back_history_;
}

const std::vector<HistoryEntry>& NavigationManager::GetForwardHistory() const {
    return forward_history_;
}

void NavigationManager::ClearHistory() {
    back_history_.clear();
    forward_history_.clear();
    std::cout << "History cleared" << std::endl;
}

std::string NavigationManager::NormalizeURL(const std::string& input) {
    std::string url = input;

    // Trim whitespace
    url.erase(0, url.find_first_not_of(" \t\r\n"));
    url.erase(url.find_last_not_of(" \t\r\n") + 1);

    // Check if it looks like a search query
    if (url.find(' ') != std::string::npos && url.find('/') == std::string::npos) {
        return ProcessSearchQuery(url);
    }

    // Add scheme if missing
    if (url.find("://") == std::string::npos) {
        url = AddSchemeIfNeeded(url);
    }

    return url;
}

std::string NavigationManager::GetCurrentURL() const {
    return current_url_;
}

std::string NavigationManager::GetCurrentTitle() const {
    return current_title_;
}

std::string NavigationManager::ProcessSearchQuery(const std::string& query) const {
    std::string search_engine = GetDefaultSearchEngine();
    return search_engine + "?q=" + query;
}

void NavigationManager::AddBookmark(const std::string& url, const std::string& title) {
    bookmarks_.push_back({url, title});
    std::cout << "Bookmark added: " << title << " - " << url << std::endl;
}

void NavigationManager::RemoveBookmark(const std::string& url) {
    auto it = std::find_if(bookmarks_.begin(), bookmarks_.end(),
        [&url](const auto& bm) { return bm.first == url; });

    if (it != bookmarks_.end()) {
        bookmarks_.erase(it);
        std::cout << "Bookmark removed: " << url << std::endl;
    }
}

const std::vector<std::pair<std::string, std::string>>& NavigationManager::GetBookmarks() const {
    return bookmarks_;
}

std::string NavigationManager::GetDefaultSearchEngine() const {
    // Default to Google
    return "https://www.google.com/search";
}

bool NavigationManager::IsValidURL(const std::string& url) const {
    return !url.empty() && url.find("://") != std::string::npos;
}

std::string NavigationManager::AddSchemeIfNeeded(const std::string& url) const {
    if (url.find("://") != std::string::npos) {
        return url;
    }

    // Check for localhost or IP address
    if (url.find("localhost") != std::string::npos || 
        url.find("127.0.0.1") != std::string::npos ||
        url.find("0.0.0.0") != std::string::npos) {
        return "http://" + url;
    }

    // Check for domain with dots
    if (url.find('.') != std::string::npos) {
        return "https://" + url;
    }

    // Treat as search query
    return ProcessSearchQuery(url);
}
