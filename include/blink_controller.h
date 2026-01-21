#ifndef BLINK_CONTROLLER_H
#define BLINK_CONTROLLER_H

#include <string>
#include <memory>
#include <vector>

/**
 * Controller for Blink rendering engine
 * Manages page rendering, JavaScript execution, and web content
 */
class BlinkController {
public:
    BlinkController();
    ~BlinkController();

    // Initialization
    void Initialize();
    void Shutdown();

    // Page loading and navigation
    void LoadURL(const std::string& url);
    void LoadHTML(const std::string& html, const std::string& base_url = "about:blank");
    void Reload();
    void Stop();
    bool IsLoading() const;

    // JavaScript execution
    std::string ExecuteJavaScript(const std::string& script);
    void InjectScript(const std::string& script);

    // Rendering
    void Render(void* buffer, int width, int height);
    void OnWindowResized(int width, int height);

    // Page information
    std::string GetPageTitle() const;
    std::string GetPageURL() const;
    std::vector<std::string> GetPageLinks() const;

    // Performance metrics
    float GetFrameTime() const;
    int GetMemoryUsage() const;

    // DevTools / Debugging
    void EnableDevTools();
    void DisableDevTools();
    bool DevToolsEnabled() const;

private:
    bool initialized_;
    bool loading_;
    bool dev_tools_enabled_;

    // Blink-specific members
    void* blink_web_view_;
    void* blink_runtime_features_;

    // Performance tracking
    float frame_time_;
    int memory_usage_;

    // Helper methods
    void InitializeBlinkRuntime();
    void ConfigureRenderingOptions();
};

#endif // BLINK_CONTROLLER_H
