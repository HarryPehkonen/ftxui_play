# FTXUI Proof of Concept

A simple C++20 application demonstrating how to build interactive terminal applications using [FTXUI](https://github.com/ArthurSonzogni/ftxui). This project serves as a practical example for getting started with FTXUI, showing keyboard input handling, rendering, and proper project setup with CMake.

## Features

- **Interactive Display**: Red `X` character displayed in a bordered window
- **Keyboard Controls**: Move the `X` with arrow keys (↑↓←→)  
- **Clean Exit**: Press `Q` or `q` to quit the application
- **Modern C++**: Uses C++20 features and best practices
- **CMake Integration**: Automatic dependency fetching for FTXUI and Google Test
- **Test Suite**: Basic Google Test setup for future expansion

## Project Structure

```
ftxui_play/
├── CMakeLists.txt          # CMake configuration
├── src/
│   └── main.cpp           # Main application source
├── test/
│   └── test_main.cpp      # Google Test suite
└── build/                 # Build directory (created during build)
```

## CMake Setup and Dependencies

The project uses CMake's `FetchContent` module to automatically download and build dependencies:

### CMakeLists.txt Key Features

```cmake
cmake_minimum_required(VERSION 3.20)
project(ftxui_play VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Fetch FTXUI v5.0.0
FetchContent_Declare(ftxui
  GIT_REPOSITORY https://github.com/ArthurSonzogni/ftxui
  GIT_TAG v5.0.0
)
FetchContent_MakeAvailable(ftxui)

# Fetch Google Test
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG release-1.12.1
)
FetchContent_MakeAvailable(googletest)
```

**Why This Works:**
- `FetchContent` handles dependency management automatically
- Specific version tags ensure reproducible builds
- No need to manually install FTXUI or Google Test
- Works across different platforms

## FTXUI Component Architecture

The application demonstrates core FTXUI concepts:

### 1. Renderer Component
```cpp
auto component = CatchEvent(Renderer([&] {
    // Create visual representation
    Elements rows;
    for (int row = 0; row < 10; ++row) {
        Elements line;
        for (int col = 0; col < 20; ++col) {
            if (row == y && col == x) {
                line.push_back(text("X") | color(Color::Red) | bold);
            } else {
                line.push_back(text(" "));
            }
        }
        rows.push_back(hbox(std::move(line)));
    }
    return vbox(std::move(rows)) | border | center;
}), [&](Event event) {
    // Handle keyboard events
    // ...
});
```

### 2. Event Handling
```cpp
if (event == Event::ArrowLeft && x > 0) {
    x--;
    return true;  // Event consumed
}
if (event == Event::Character('q') || event == Event::Character('Q')) {
    auto screen = ScreenInteractive::Active();
    screen->ExitLoopClosure()();
    return true;
}
return false;  // Event not handled
```

### 3. Screen Management
```cpp
auto screen = ScreenInteractive::Fullscreen();
screen.Loop(component);
```

**Key Concepts:**
- **Renderer**: Creates the visual layout using DOM elements
- **CatchEvent**: Wraps components to handle keyboard/mouse input
- **Elements**: Building blocks for UI (text, boxes, decorators)
- **Decorators**: Style elements with `|` operator (`color`, `bold`, `border`)
- **Event Loop**: `screen.Loop()` runs the interactive application

## Build and Run Instructions

### Prerequisites
- CMake 3.20 or higher
- C++20 compatible compiler (GCC 10+, Clang 10+, MSVC 2019+)
- Git (for dependency fetching)

### Build Steps

```bash
# Create and enter build directory
mkdir build && cd build

# Configure the project
cmake ..

# Build the project
make

# Alternative: Build with multiple cores
make -j$(nproc)
```

### Run the Application

```bash
# From the build directory
./ftxui_play
```

**Controls:**
- Use arrow keys (↑↓←→) to move the red `X`
- Press `Q` or `q` to quit

### Run Tests

```bash
# From the build directory
./tests
```

## Key Implementation Details

### 1. Boundary Checking
```cpp
if (event == Event::ArrowLeft && x > 0) {
    x--;  // Only move if not at left edge
    return true;
}
```

The movement logic includes boundary checking to keep the `X` within the 20x10 grid.

### 2. Proper Event Consumption
```cpp
return true;   // Event was handled, stop propagation
return false;  // Event not handled, continue to other handlers
```

Returning `true` from event handlers prevents event propagation, ensuring clean input handling.

### 3. Clean Application Exit
```cpp
auto screen = ScreenInteractive::Active();
screen->ExitLoopClosure()();
```

Using `ScreenInteractive::Active()` provides the correct screen instance for clean exit.

## Common Issues and Troubleshooting

### Build Issues

**Problem**: CMake can't find a C++20 compiler
```bash
# Solution: Ensure you have a modern compiler
g++ --version  # Should be 10.0 or higher
```

**Problem**: FetchContent fails to download dependencies
```bash
# Solution: Check internet connection and Git access
git --version
```

### Runtime Issues

**Problem**: Terminal doesn't display colors properly
- **Solution**: Use a modern terminal emulator (xterm, gnome-terminal, iTerm2)
- **Alternative**: Test in different terminals

**Problem**: Keyboard input not working
- **Solution**: Ensure terminal has focus and supports input events
- **Check**: Try running in a full terminal window (not embedded terminals)

### Development Tips

1. **Debugging**: Add logging to event handlers to see what events are received
2. **Layout**: Use FTXUI's built-in examples to understand layout patterns
3. **Performance**: FTXUI handles rendering efficiently; focus on logic, not optimization
4. **Testing**: The included Google Test setup provides a foundation for unit testing

## Next Steps

This project provides a foundation for more complex FTXUI applications. Consider exploring:

- **Multiple Components**: Container layouts with multiple interactive elements
- **Custom Widgets**: Input fields, menus, buttons
- **Advanced Layouts**: Flexbox-style positioning, resizable splits
- **Mouse Input**: Click handling and mouse events
- **File I/O Integration**: Loading/saving data with visual feedback
- **Real-time Data**: Integrating with external data sources

## Resources

- [FTXUI Official Documentation](https://github.com/ArthurSonzogni/ftxui)
- [FTXUI Examples](https://github.com/ArthurSonzogni/ftxui/tree/master/examples)
- [CMake FetchContent Documentation](https://cmake.org/cmake/help/latest/module/FetchContent.html)
- [Google Test Primer](http://google.github.io/googletest/primer.html)

## License

This project is provided as a learning example. Use it as a starting point for your own FTXUI applications.