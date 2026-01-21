#ifndef NAVIGATION_MANAGER_H
#define NAVIGATION_MANAGER_H

#include <string>
#include <vector>
#include <memory>

/**
 * Represents a history entry
 */
struct HistoryEntry {
    std::string url;
    std::string title;
    long long timestamp;
};

/**
 * Manages browser navigation history and URL processing
 */
class NavigationManager {
public:
    NavigationManager();
    ~NavigationManager();

    // Navigation
    void Navigate(const std::string& url);
    void GoBack();
    void GoForward();
    bool CanGoBack() const;
    bool CanGoForward() const;

    // History
    void AddToHistory(const std::string& url, const std::string& title);
    const std::vector<HistoryEntry>& GetHistory() const;
    const std::vector<HistoryEntry>& GetForwardHistory() const;
    void ClearHistory();

    // URL processing
    std::string NormalizeURL(const std::string& input);
    std::string GetCurrentURL() const;
    std::string GetCurrentTitle() const;

    // Search engine shortcuts
    std::string ProcessSearchQuery(const std::string& query) const;

    // Bookmark management
    void AddBookmark(const std::string& url, const std::string& title);
    void RemoveBookmark(const std::string& url);
    const std::vector<std::pair<std::string, std::string>>& GetBookmarks() const;

private:
    std::vector<HistoryEntry> back_history_;
    std::vector<HistoryEntry> forward_history_;
    std::string current_url_;
    std::string current_title_;

    std::vector<std::pair<std::string, std::string>> bookmarks_;

    std::string GetDefaultSearchEngine() const;
    bool IsValidURL(const std::string& url) const;
    std::string AddSchemeIfNeeded(const std::string& url) const;
};

#endif // NAVIGATION_MANAGER_H
