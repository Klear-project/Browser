#include "ui_manager.h"
#include <iostream>
#include <cstring>

UIManager::UIManager(int width, int height)
    : width_(width), height_(height), zoom_scale_(1.0f), dark_mode_(false),
      address_bar_focused_(false), loading_progress_(0.0f) {
}

UIManager::~UIManager() {
    Shutdown();
}

void UIManager::Initialize() {
    std::cout << "Initializing UI manager..." << std::endl;
    std::cout << "  Resolution: " << width_ << "x" << height_ << std::endl;
}

void UIManager::Shutdown() {
    std::cout << "Shutting down UI manager" << std::endl;
}

void UIManager::Render(void* buffer) {
    if (!buffer) return;

    // Clear buffer with background color
    uint32_t bg_color = dark_mode_ ? 0xFF1E1E1E : 0xFFFFFFFF;
    uint32_t* pixels = static_cast<uint32_t*>(buffer);
    
    for (int i = 0; i < width_ * height_; ++i) {
        pixels[i] = bg_color;
    }

    // Render UI components
    RenderMenuBar(buffer);
    RenderAddressBar(buffer);
    RenderTabs(buffer);
    RenderStatusBar(buffer);
}

void UIManager::OnResize(int width, int height) {
    width_ = width;
    height_ = height;
    std::cout << "UI resized to: " << width_ << "x" << height_ << std::endl;
}

void UIManager::SetAddressBarText(const std::string& text) {
    address_bar_input_ = text;
}

std::string UIManager::GetAddressBarInput() const {
    return address_bar_input_;
}

void UIManager::FocusAddressBar() {
    address_bar_focused_ = true;
    std::cout << "Address bar focused" << std::endl;
}

void UIManager::UnfocusAddressBar() {
    address_bar_focused_ = false;
}

void UIManager::AddTabUI(int tab_id, const std::string& title) {
    std::cout << "Tab UI added: " << tab_id << " - " << title << std::endl;
}

void UIManager::RemoveTabUI(int tab_id) {
    std::cout << "Tab UI removed: " << tab_id << std::endl;
}

void UIManager::SelectTabUI(int tab_id) {
    std::cout << "Tab UI selected: " << tab_id << std::endl;
}

void UIManager::SetTabTitle(int tab_id, const std::string& title) {
    std::cout << "Tab title updated: " << tab_id << " - " << title << std::endl;
}

void UIManager::ShowContextMenu(int x, int y) {
    std::cout << "Context menu shown at: " << x << ", " << y << std::endl;
}

void UIManager::ShowBookmarks() {
    std::cout << "Bookmarks panel opened" << std::endl;
}

void UIManager::ShowSettings() {
    std::cout << "Settings panel opened" << std::endl;
}

void UIManager::ShowDownloads() {
    std::cout << "Downloads panel opened" << std::endl;
}

void UIManager::SetStatusMessage(const std::string& message) {
    std::cout << "[Status] " << message << std::endl;
}

void UIManager::SetLoadingProgress(float progress) {
    loading_progress_ = progress;
    if (progress >= 1.0f) {
        std::cout << "Page loading complete" << std::endl;
    }
}

void UIManager::HandleMouseMove(int x, int y) {
    // Handle mouse move events
}

void UIManager::HandleMouseClick(int x, int y, int button) {
    int tab = HitTestTabs(x, y);
    if (tab >= 0) {
        SelectTabUI(tab);
        return;
    }

    if (HitTestAddressBar(x, y)) {
        FocusAddressBar();
        return;
    }
}

void UIManager::HandleKeyPress(int key, int modifiers) {
    // Handle keyboard shortcuts
    if (modifiers & 0x04) { // Ctrl key
        switch (key) {
            case 'w': std::cout << "Close tab shortcut (Ctrl+W)" << std::endl; break;
            case 't': std::cout << "New tab shortcut (Ctrl+T)" << std::endl; break;
            case 'l': FocusAddressBar(); break;
            case 'd': std::cout << "Add bookmark shortcut (Ctrl+D)" << std::endl; break;
            default: break;
        }
    }
}

void UIManager::HandleScroll(int x, int y, int delta) {
    // Handle scroll events
}

void UIManager::SetDarkMode(bool enabled) {
    dark_mode_ = enabled;
    std::cout << "Dark mode: " << (enabled ? "ON" : "OFF") << std::endl;
}

void UIManager::SetZoom(float scale) {
    if (scale >= 0.5f && scale <= 3.0f) {
        zoom_scale_ = scale;
        std::cout << "Zoom level: " << (scale * 100.0f) << "%" << std::endl;
    }
}

void UIManager::RenderAddressBar(void* buffer) {
    // Render address bar UI
    // In a real implementation, this would draw the address bar with proper graphics
}

void UIManager::RenderTabs(void* buffer) {
    // Render tab bar UI
    // In a real implementation, this would draw tab headers
}

void UIManager::RenderMenuBar(void* buffer) {
    // Render menu bar UI
    // In a real implementation, this would draw menu items
}

void UIManager::RenderStatusBar(void* buffer) {
    // Render status bar at bottom
    // In a real implementation, this would draw status messages and progress
}

int UIManager::HitTestTabs(int x, int y) {
    // Determine which tab was clicked
    return -1;
}

bool UIManager::HitTestAddressBar(int x, int y) {
    // Check if address bar was clicked
    return y < 40; // Simple heuristic: top 40 pixels
}

bool UIManager::HitTestButton(int x, int y, const std::string& button_id) {
    // Check if a specific button was clicked
    return false;
}
