#ifndef TAB_MANAGER_H
#define TAB_MANAGER_H

#include <string>
#include <vector>
#include <memory>
#include <unordered_map>

class BlinkController;

/**
 * Represents a single browser tab
 */
struct BrowserTab {
    int id;
    std::string title;
    std::string url;
    std::shared_ptr<BlinkController> content;
    bool is_active;
    int index;
};

/**
 * Manages multiple browser tabs
 * Handles tab creation, switching, and lifecycle
 */
class TabManager {
public:
    TabManager();
    ~TabManager();

    // Tab operations
    int CreateTab(const std::string& url = "about:blank");
    void CloseTab(int tab_id);
    void SwitchTab(int tab_id);
    void InsertTab(int index, const std::string& url);
    void MoveTab(int from_index, int to_index);

    // Tab information
    int GetActiveTabId() const;
    const BrowserTab* GetTab(int tab_id) const;
    const BrowserTab* GetActiveTab() const;
    const std::vector<std::shared_ptr<BrowserTab>>& GetAllTabs() const;
    int GetTabCount() const;

    // Navigation
    void NavigateTab(int tab_id, const std::string& url);
    void ReloadTab(int tab_id);
    void StopTab(int tab_id);

    // History
    void GoBack(int tab_id);
    void GoForward(int tab_id);
    bool CanGoBack(int tab_id) const;
    bool CanGoForward(int tab_id) const;

    // Tab properties
    void SetTabTitle(int tab_id, const std::string& title);
    void SetTabFavicon(int tab_id, const std::string& favicon_url);

    // Searching across tabs
    int FindTabByURL(const std::string& url) const;
    std::vector<int> SearchTabs(const std::string& query) const;

private:
    std::vector<std::shared_ptr<BrowserTab>> tabs_;
    int active_tab_id_;
    int next_tab_id_;

    BrowserTab* GetTabPtr(int tab_id);
    const BrowserTab* GetTabPtr(int tab_id) const;
};

#endif // TAB_MANAGER_H
