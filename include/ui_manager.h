#ifndef UI_MANAGER_H
#define UI_MANAGER_H

#include <string>
#include <memory>
#include <vector>

/**
 * Manages browser UI elements and rendering
 * Handles address bar, tabs, menu, and other UI components
 */
class UIManager {
public:
    UIManager(int width, int height);
    ~UIManager();

    // UI initialization
    void Initialize();
    void Shutdown();

    // Rendering
    void Render(void* buffer);
    void OnResize(int width, int height);

    // Address bar
    void SetAddressBarText(const std::string& text);
    std::string GetAddressBarInput() const;
    void FocusAddressBar();
    void UnfocusAddressBar();

    // Tab UI
    void AddTabUI(int tab_id, const std::string& title);
    void RemoveTabUI(int tab_id);
    void SelectTabUI(int tab_id);
    void SetTabTitle(int tab_id, const std::string& title);

    // Menu and buttons
    void ShowContextMenu(int x, int y);
    void ShowBookmarks();
    void ShowSettings();
    void ShowDownloads();

    // Status bar
    void SetStatusMessage(const std::string& message);
    void SetLoadingProgress(float progress);

    // Input handling
    void HandleMouseMove(int x, int y);
    void HandleMouseClick(int x, int y, int button);
    void HandleKeyPress(int key, int modifiers);
    void HandleScroll(int x, int y, int delta);

    // Theme management
    void SetDarkMode(bool enabled);
    void SetZoom(float scale);
    float GetZoom() const { return zoom_scale_; }

private:
    int width_;
    int height_;
    float zoom_scale_;
    bool dark_mode_;

    // UI state
    bool address_bar_focused_;
    std::string address_bar_input_;
    float loading_progress_;

    // Rendering helpers
    void RenderAddressBar(void* buffer);
    void RenderTabs(void* buffer);
    void RenderMenuBar(void* buffer);
    void RenderStatusBar(void* buffer);

    // Hit testing for UI elements
    int HitTestTabs(int x, int y);
    bool HitTestAddressBar(int x, int y);
    bool HitTestButton(int x, int y, const std::string& button_id);
};

#endif // UI_MANAGER_H
