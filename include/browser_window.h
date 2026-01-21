#ifndef BROWSER_WINDOW_H
#define BROWSER_WINDOW_H

#include <string>
#include <memory>
#include <vector>

class TabManager;
class UIManager;
class BlinkController;

/**
 * Main browser window class
 * Handles window management, events, and overall browser lifecycle
 */
class BrowserWindow {
public:
    BrowserWindow(const std::string& title = "Klear Browser", int width = 1024, int height = 768);
    ~BrowserWindow();

    // Window lifecycle
    void Create();
    void Show();
    void Hide();
    void Close();
    bool IsRunning() const;

    // Event handling
    void HandleResize(int width, int height);
    void HandleKeyDown(int key, int modifiers);
    void HandleMouseMove(int x, int y);
    void HandleMouseClick(int x, int y, int button);
    void HandleScroll(int x, int y, int delta);

    // Navigation
    void Navigate(const std::string& url);
    void GoBack();
    void GoForward();
    void Reload();
    void Stop();

    // Tab management
    void NewTab(const std::string& url = "about:blank");
    void CloseTab(int tab_id);
    void SwitchTab(int tab_id);

    // Getters
    int GetWidth() const { return width_; }
    int GetHeight() const { return height_; }
    const std::string& GetTitle() const { return title_; }

    // Main event loop
    void Run();

private:
    std::string title_;
    int width_;
    int height_;
    bool running_;
    bool visible_;

    // Window handle (platform-specific)
    void* native_window_;

    // Components
    std::unique_ptr<TabManager> tab_manager_;
    std::unique_ptr<UIManager> ui_manager_;
    std::unique_ptr<BlinkController> blink_controller_;

    // Platform-specific initialization
    void InitializePlatformWindow();
    void DestroyPlatformWindow();
    void PumpEvents();
};

#endif // BROWSER_WINDOW_H
