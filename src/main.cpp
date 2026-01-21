#include "browser_window.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    std::cout << "===========================================" << std::endl;
    std::cout << "    Klear Browser - High Performance     " << std::endl;
    std::cout << "         Powered by Blink Engine         " << std::endl;
    std::cout << "===========================================" << std::endl;
    std::cout << std::endl;

    // Parse command line arguments
    std::string initial_url = "https://www.google.com";
    
    if (argc > 1) {
        initial_url = argv[1];
        std::cout << "Initial URL: " << initial_url << std::endl;
    }

    // Create and run browser
    try {
        BrowserWindow browser("Klear Browser", 1280, 800);
        
        // Create browser window and start main loop
        browser.Show();
        browser.NewTab(initial_url);
        
        // This is where the main event loop runs
        browser.Run();

        std::cout << std::endl << "Browser closed successfully." << std::endl;
        return 0;
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}
