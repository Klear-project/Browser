#include "browser_window.h"
#include "tab_manager.h"
#include "ui_manager.h"
#include "blink_controller.h"
#include <iostream>
#include <thread>
#include <chrono>

BrowserWindow::BrowserWindow(const std::string& title, int width, int height)
    : title_(title), width_(width), height_(height), running_(false), 
      visible_(false), native_window_(nullptr) {
}

BrowserWindow::~BrowserWindow() {
    if (running_) {
        Close();
    }
}

void BrowserWindow::Create() {
    if (running_) return;

    std::cout << "Creating browser window: " << title_ << " (" << width_ << "x" << height_ << ")" << std::endl;

    // Initialize components
    blink_controller_ = std::make_unique<BlinkController>();
    tab_manager_ = std::make_unique<TabManager>();
    ui_manager_ = std::make_unique<UIManager>(width_, height_);

    // Initialize Blink
    blink_controller_->Initialize();
    ui_manager_->Initialize();

    // Create initial tab
    NewTab("https://www.google.com");

    // Platform-specific window creation
    InitializePlatformWindow();

    running_ = true;
}

void BrowserWindow::Show() {
    if (!running_) {
        Create();
    }
    visible_ = true;
    std::cout << "Browser window shown" << std::endl;
}

void BrowserWindow::Hide() {
    visible_ = false;
}

void BrowserWindow::Close() {
    if (!running_) return;

    std::cout << "Closing browser window..." << std::endl;
    running_ = false;
    visible_ = false;

    ui_manager_->Shutdown();
    blink_controller_->Shutdown();

    DestroyPlatformWindow();

    std::cout << "Browser window closed" << std::endl;
}

bool BrowserWindow::IsRunning() const {
    return running_;
}

void BrowserWindow::Navigate(const std::string& url) {
    if (auto* tab = tab_manager_->GetActiveTab()) {
        tab_manager_->NavigateTab(tab->id, url);
    }
}

void BrowserWindow::GoBack() {
    if (auto* tab = tab_manager_->GetActiveTab()) {
        tab_manager_->GoBack(tab->id);
    }
}

void BrowserWindow::GoForward() {
    if (auto* tab = tab_manager_->GetActiveTab()) {
        tab_manager_->GoForward(tab->id);
    }
}

void BrowserWindow::Reload() {
    if (auto* tab = tab_manager_->GetActiveTab()) {
        tab_manager_->ReloadTab(tab->id);
    }
}

void BrowserWindow::Stop() {
    if (auto* tab = tab_manager_->GetActiveTab()) {
        tab_manager_->StopTab(tab->id);
    }
}

void BrowserWindow::NewTab(const std::string& url) {
    int tab_id = tab_manager_->CreateTab(url);
    std::cout << "New tab created: " << tab_id << std::endl;
}

void BrowserWindow::CloseTab(int tab_id) {
    tab_manager_->CloseTab(tab_id);
}

void BrowserWindow::SwitchTab(int tab_id) {
    tab_manager_->SwitchTab(tab_id);
}

void BrowserWindow::HandleResize(int width, int height) {
    width_ = width;
    height_ = height;
    ui_manager_->OnResize(width, height);
    blink_controller_->OnWindowResized(width, height);
}

void BrowserWindow::HandleKeyDown(int key, int modifiers) {
    ui_manager_->HandleKeyPress(key, modifiers);
}

void BrowserWindow::HandleMouseMove(int x, int y) {
    ui_manager_->HandleMouseMove(x, y);
}

void BrowserWindow::HandleMouseClick(int x, int y, int button) {
    ui_manager_->HandleMouseClick(x, y, button);
}

void BrowserWindow::HandleScroll(int x, int y, int delta) {
    ui_manager_->HandleScroll(x, y, delta);
}

void BrowserWindow::InitializePlatformWindow() {
    // Platform-specific window initialization
    // This would use X11 on Linux, Win32 on Windows, Cocoa on macOS
    std::cout << "Platform window initialized" << std::endl;
}

void BrowserWindow::DestroyPlatformWindow() {
    // Platform-specific cleanup
    std::cout << "Platform window destroyed" << std::endl;
}

void BrowserWindow::PumpEvents() {
    // Process platform-specific events
}

void BrowserWindow::Run() {
    Show();

    std::cout << "Browser event loop started" << std::endl;

    // Simple event loop
    while (running_) {
        PumpEvents();

        // Render frame
        if (visible_) {
            // Allocate buffer for rendering
            void* buffer = malloc(width_ * height_ * 4);
            
            if (buffer) {
                ui_manager_->Render(buffer);
                // In a real implementation, this would be displayed on screen
                free(buffer);
            }
        }

        // Sleep to avoid CPU spinning
        std::this_thread::sleep_for(std::chrono::milliseconds(16)); // ~60 FPS
    }

    Close();
}
