# Contributing to Klear Browser

Thank you for your interest in contributing to Klear Browser! This document provides guidelines for contributing.

## Getting Started

### Fork and Clone
```bash
git clone https://github.com/Klear-project/Browser.git
cd Browser
```

### Set Up Development Environment
```bash
# Install dependencies (see INSTALL.md)
# Build the project
./scripts/build.sh
```

### Familiarize Yourself with the Codebase
- Read README.md for architecture overview
- Check ROADMAP.md for current priorities
- Review existing code in src/ and include/

## Development Workflow

### 1. Create a Branch
```bash
# From main branch
git checkout main
git pull origin main

# Create feature branch
git checkout -b feature/my-feature
# or
git checkout -b bugfix/issue-description
```

### 2. Make Changes

#### Code Style Guidelines
- **Language**: C++17 standard
- **Indentation**: 4 spaces (no tabs)
- **Line Length**: 80-100 characters (soft limit)
- **Naming**:
  - Classes: `PascalCase` (e.g., `BrowserWindow`)
  - Methods: `camelCase` (e.g., `LoadURL()`)
  - Constants: `UPPER_SNAKE_CASE` (e.g., `MAX_TABS`)
  - Private members: `snake_case_` with trailing underscore (e.g., `active_tab_id_`)

#### Example Code Style
```cpp
// Headers
#ifndef CLASS_NAME_H
#define CLASS_NAME_H

#include <memory>
#include <string>

class MyClass {
public:
    MyClass();
    ~MyClass();

    // Public methods
    void PublicMethod();
    std::string GetValue() const;

private:
    // Private members
    std::string member_name_;
    int count_;

    // Private methods
    void PrivateHelper();
};

#endif // CLASS_NAME_H
```

#### Memory Management
- **Prefer smart pointers** over raw pointers:
  ```cpp
  std::unique_ptr<MyClass> owned_object;
  std::shared_ptr<MyClass> shared_object;
  ```
- **Use RAII** for resource management
- **Avoid naked `new` and `delete`**
- **Use move semantics** when appropriate

#### Documentation
- Add comments for complex logic
- Use clear variable names
- Document public APIs with brief descriptions
- Include examples for complex usage

```cpp
/**
 * Load a URL in the current tab
 * 
 * @param url The URL to load (will be normalized)
 * @throws std::invalid_argument if url is empty
 */
void Navigate(const std::string& url);
```

### 3. Build and Test
```bash
# Clean build
rm -rf build && ./scripts/build.sh

# Or incremental build
cd build && make -j$(nproc)

# Run tests (when available)
cd build && make test

# Test the application
timeout 5 ./build/klear-browser https://example.com || true
```

### 4. Commit Changes
```bash
# Stage your changes
git add src/my_file.cpp include/my_class.h

# Commit with clear message
git commit -m "feature: Add new navigation feature

- Implement back/forward history
- Add history persistence
- Include tests for navigation

Closes #123"
```

#### Commit Message Format
```
<type>: <subject>

<body>

<footer>
```

Types:
- `feature`: New feature
- `bugfix`: Bug fix
- `refactor`: Code refactoring
- `docs`: Documentation
- `style`: Code style (no logic changes)
- `test`: Tests
- `perf`: Performance improvements

### 5. Push and Create Pull Request
```bash
# Push to your fork
git push origin feature/my-feature

# Create pull request on GitHub
# - Reference any related issues
# - Describe changes clearly
# - Include screenshots if UI-related
```

## Pull Request Guidelines

### Before Submitting
- [ ] Code follows style guidelines
- [ ] Comments added for complex logic
- [ ] Documentation updated if needed
- [ ] Build succeeds (`./scripts/build.sh`)
- [ ] No compiler warnings
- [ ] Changes tested locally

### PR Description Template
```markdown
## Description
Clear description of changes made.

## Type of Change
- [ ] Bug fix
- [ ] New feature
- [ ] Breaking change
- [ ] Documentation update

## Related Issues
Closes #123

## How to Test
1. Build the project
2. Run ./build/klear-browser
3. Test the new feature

## Screenshots (if applicable)
[Add screenshots or GIFs]

## Checklist
- [ ] Code follows style guidelines
- [ ] Build succeeds
- [ ] No new warnings
- [ ] Changes tested
```

## Areas for Contribution

### High Priority (Phase 2-3)
- [ ] Blink engine integration
- [ ] GPU rendering support
- [ ] Network stack
- [ ] Window rendering

### Medium Priority (Phase 4-5)
- [ ] UI improvements
- [ ] Web standards support
- [ ] JavaScript execution
- [ ] Media playback

### Low Priority (Phase 6-8)
- [ ] Extensions API
- [ ] Advanced features
- [ ] Performance profiling
- [ ] Security hardening

## Coding Standards

### Headers
```cpp
#pragma once
// OR
#ifndef FILENAME_H
#define FILENAME_H

#include <vector>
#include <memory>
#include <string>

class MyClass { /* ... */ };

#endif // FILENAME_H
```

### Error Handling
```cpp
// Use exceptions for exceptional situations
if (url.empty()) {
    throw std::invalid_argument("URL cannot be empty");
}

// Use return values for expected failures
bool success = LoadURL(url);
if (!success) {
    std::cerr << "Failed to load URL" << std::endl;
    return false;
}
```

### Logging
```cpp
// Use std::cout for informational messages
std::cout << "Starting browser..." << std::endl;

// Use std::cerr for errors
std::cerr << "Error: Could not find file" << std::endl;

// Consider future logging framework
// LOG_INFO("Starting browser...");
// LOG_ERROR("Could not find file");
```

## Testing

### Add Unit Tests
Create tests in `tests/` directory:
```bash
# Example test file: tests/test_navigation_manager.cpp
#include <cassert>
#include "../include/navigation_manager.h"

void test_url_normalization() {
    NavigationManager nav;
    std::string result = nav.NormalizeURL("google.com");
    assert(result == "https://google.com");
}

int main() {
    test_url_normalization();
    return 0;
}
```

Update CMakeLists.txt:
```cmake
enable_testing()
add_executable(test_navigation tests/test_navigation_manager.cpp)
add_test(NAME NavigationManager COMMAND test_navigation)
```

## Performance Considerations

- Profile before optimizing
- Use `-O3` optimizations in Release builds
- Avoid allocations in hot paths
- Use references for large objects
- Prefer stack allocation when possible

## Security

- Validate all user input
- Use safe string functions
- Sanitize URLs and HTML
- Handle errors gracefully
- Don't store sensitive data in plaintext

## Documentation

Update documentation when:
- Adding new features
- Changing APIs
- Modifying build process
- Adding significant code sections

Files to update:
- `README.md` - Architecture and features
- `QUICKSTART.md` - Quick reference
- `ROADMAP.md` - Development progress
- `INSTALL.md` - Installation instructions
- Code comments - Implementation details

## Review Process

1. **Automated Checks**
   - Build must succeed
   - No compiler warnings

2. **Code Review**
   - Maintainer reviews code
   - May request changes
   - Provides feedback

3. **Merge**
   - Changes merged to main
   - Issue closed if applicable

## Reporting Bugs

Use GitHub Issues with:
- Clear title
- Description of expected vs actual behavior
- Steps to reproduce
- System information
- Relevant logs/screenshots

```markdown
## Description
Bug description...

## Reproduction Steps
1. ...
2. ...
3. ...

## Expected Behavior
...

## Actual Behavior
...

## System Info
- OS: Ubuntu 22.04
- Compiler: GCC 11
- Browser version: latest main branch
```

## Asking Questions

- Check existing issues first
- Use GitHub Discussions
- Be specific about your question
- Include context and code samples

## Code Review Checklist for Maintainers

- [ ] Code follows style guidelines
- [ ] Comments are clear and helpful
- [ ] No duplicate logic
- [ ] Error handling is proper
- [ ] No memory leaks
- [ ] Build succeeds
- [ ] No compiler warnings
- [ ] Tests included/updated
- [ ] Documentation updated

## License

By contributing, you agree that your contributions will be licensed under the same license as the project (typically MIT/BSD).

## Recognition

Contributors will be recognized in:
- CONTRIBUTORS.md file
- Release notes
- Project README

## Questions?

- Check existing documentation
- Ask in GitHub Issues
- Review existing code for examples
- Open a discussion

---

Thank you for contributing to Klear Browser! 🚀
