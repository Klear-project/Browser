#include "tab_manager.h"
#include "blink_controller.h"
#include <iostream>
#include <algorithm>

TabManager::TabManager()
    : active_tab_id_(-1), next_tab_id_(0) {
}

TabManager::~TabManager() {
    tabs_.clear();
}

int TabManager::CreateTab(const std::string& url) {
    auto tab = std::make_shared<BrowserTab>();
    tab->id = next_tab_id_++;
    tab->title = "New Tab";
    tab->url = url;
    tab->content = std::make_shared<BlinkController>();
    tab->is_active = tabs_.empty();
    tab->index = tabs_.size();

    if (tab->is_active) {
        active_tab_id_ = tab->id;
        tab->content->Initialize();
        tab->content->LoadURL(url);
    }

    tabs_.push_back(tab);
    std::cout << "Tab created: " << tab->id << " - " << url << std::endl;

    return tab->id;
}

void TabManager::CloseTab(int tab_id) {
    auto it = std::find_if(tabs_.begin(), tabs_.end(),
        [tab_id](const auto& tab) { return tab->id == tab_id; });

    if (it != tabs_.end()) {
        bool was_active = (*it)->is_active;
        tabs_.erase(it);

        // Update indices
        for (size_t i = 0; i < tabs_.size(); ++i) {
            tabs_[i]->index = i;
        }

        if (was_active && !tabs_.empty()) {
            SwitchTab(tabs_[0]->id);
        } else if (tabs_.empty()) {
            active_tab_id_ = -1;
        }

        std::cout << "Tab closed: " << tab_id << std::endl;
    }
}

void TabManager::SwitchTab(int tab_id) {
    auto* tab = GetTabPtr(tab_id);
    if (!tab) return;

    // Deactivate current tab
    if (active_tab_id_ != -1) {
        auto* current = GetTabPtr(active_tab_id_);
        if (current) {
            current->is_active = false;
        }
    }

    // Activate new tab
    tab->is_active = true;
    active_tab_id_ = tab_id;

    if (!tab->content) {
        tab->content = std::make_shared<BlinkController>();
        tab->content->Initialize();
        tab->content->LoadURL(tab->url);
    }

    std::cout << "Tab switched: " << tab_id << std::endl;
}

void TabManager::InsertTab(int index, const std::string& url) {
    if (index < 0 || index > static_cast<int>(tabs_.size())) return;

    auto tab = std::make_shared<BrowserTab>();
    tab->id = next_tab_id_++;
    tab->title = "New Tab";
    tab->url = url;
    tab->content = std::make_shared<BlinkController>();
    tab->is_active = false;
    tab->index = index;

    tabs_.insert(tabs_.begin() + index, tab);

    // Update indices
    for (size_t i = index; i < tabs_.size(); ++i) {
        tabs_[i]->index = i;
    }

    std::cout << "Tab inserted at " << index << ": " << url << std::endl;
}

void TabManager::MoveTab(int from_index, int to_index) {
    if (from_index < 0 || from_index >= static_cast<int>(tabs_.size()) ||
        to_index < 0 || to_index >= static_cast<int>(tabs_.size())) {
        return;
    }

    auto tab = tabs_[from_index];
    tabs_.erase(tabs_.begin() + from_index);
    tabs_.insert(tabs_.begin() + to_index, tab);

    // Update indices
    for (size_t i = 0; i < tabs_.size(); ++i) {
        tabs_[i]->index = i;
    }

    std::cout << "Tab moved from " << from_index << " to " << to_index << std::endl;
}

int TabManager::GetActiveTabId() const {
    return active_tab_id_;
}

const BrowserTab* TabManager::GetTab(int tab_id) const {
    return GetTabPtr(tab_id);
}

const BrowserTab* TabManager::GetActiveTab() const {
    return GetTabPtr(active_tab_id_);
}

const std::vector<std::shared_ptr<BrowserTab>>& TabManager::GetAllTabs() const {
    return tabs_;
}

int TabManager::GetTabCount() const {
    return tabs_.size();
}

void TabManager::NavigateTab(int tab_id, const std::string& url) {
    auto* tab = GetTabPtr(tab_id);
    if (!tab || !tab->content) return;

    tab->url = url;
    tab->content->LoadURL(url);
}

void TabManager::ReloadTab(int tab_id) {
    auto* tab = GetTabPtr(tab_id);
    if (!tab || !tab->content) return;

    tab->content->Reload();
}

void TabManager::StopTab(int tab_id) {
    auto* tab = GetTabPtr(tab_id);
    if (!tab || !tab->content) return;

    tab->content->Stop();
}

void TabManager::GoBack(int tab_id) {
    // Placeholder for back navigation
    std::cout << "Go back in tab: " << tab_id << std::endl;
}

void TabManager::GoForward(int tab_id) {
    // Placeholder for forward navigation
    std::cout << "Go forward in tab: " << tab_id << std::endl;
}

bool TabManager::CanGoBack(int tab_id) const {
    // Placeholder
    return false;
}

bool TabManager::CanGoForward(int tab_id) const {
    // Placeholder
    return false;
}

void TabManager::SetTabTitle(int tab_id, const std::string& title) {
    auto* tab = GetTabPtr(tab_id);
    if (tab) {
        tab->title = title;
    }
}

void TabManager::SetTabFavicon(int tab_id, const std::string& favicon_url) {
    // Placeholder for favicon handling
    std::cout << "Set favicon for tab " << tab_id << ": " << favicon_url << std::endl;
}

int TabManager::FindTabByURL(const std::string& url) const {
    for (const auto& tab : tabs_) {
        if (tab->url == url) {
            return tab->id;
        }
    }
    return -1;
}

std::vector<int> TabManager::SearchTabs(const std::string& query) const {
    std::vector<int> results;
    for (const auto& tab : tabs_) {
        if (tab->title.find(query) != std::string::npos ||
            tab->url.find(query) != std::string::npos) {
            results.push_back(tab->id);
        }
    }
    return results;
}

BrowserTab* TabManager::GetTabPtr(int tab_id) {
    for (auto& tab : tabs_) {
        if (tab->id == tab_id) {
            return tab.get();
        }
    }
    return nullptr;
}

const BrowserTab* TabManager::GetTabPtr(int tab_id) const {
    for (const auto& tab : tabs_) {
        if (tab->id == tab_id) {
            return tab.get();
        }
    }
    return nullptr;
}
