# Numerical Integration Calculator - Dear ImGui Version

A simple cross-platform GUI application for numerical integration using Dear ImGui.

## Features

- **Three Integration Methods:**
  - Trapezoidal Rule
  - Simpson's 1/3rd Rule
  - Simpson's 3/8th Rule

- **Twenty Built-in Functions:**
  1. sin(x)
  2. 1/(1+x²)
  3. x/(1+x²)
  4. x²
  5. e^x
  6. cos(x)
  7. tanh(x)
  8. sinh(x)
  9. cosh(x)
  10. x³
  11. sqrt(1+x²)
  12. ln(1+x²)
  13. arctan(x)
  14. 1/sqrt(1+x²)
  15. e^{-x²}
  16. |x|
  17. sin(x)/x (limit value 1 at x = 0)
  18. 1/(1+e^{-x})
  19. x·sin(x)
  20. e^{-|x|}

- **Simple GUI** built with Dear ImGui
- **Automatic dependency download** - no manual installation needed!

## Requirements

- **CMake** (3.15 or higher)
- **C++ Compiler** with C++17 support
- **Git** (for downloading dependencies automatically)

### Installing Requirements

**macOS:**
```bash
# Install Xcode Command Line Tools (includes Git and compiler)
xcode-select --install

# Install CMake
brew install cmake
```

**Linux (Ubuntu/Debian):**
```bash
sudo apt-get update
sudo apt-get install build-essential cmake git
```

**Windows:**
- Install [Visual Studio](https://visualstudio.microsoft.com/) with C++ support
- Install [CMake](https://cmake.org/download/)
- Install [Git](https://git-scm.com/download/win)

## Building and Running

The CMakeLists.txt will **automatically download** Dear ImGui and GLFW for you - no manual installation needed!

1. **Create a build directory:**
   ```bash
   mkdir build
   cd build
   ```

2. **Configure the project:**
   ```bash
   cmake ..
   ```
   
   This will automatically download:
   - Dear ImGui (header-only GUI library)
   - GLFW (window management)

3. **Build the project:**
   ```bash
   cmake --build .
   ```
   
   Or on Linux/macOS:
   ```bash
   make
   ```

4. **Run the application:**
   ```bash
   ./NumericalIntegrationCalculator    # Linux/macOS
   # or
   NumericalIntegrationCalculator.exe  # Windows
   ```

## Usage

1. **Select Integration Method** from the dropdown
2. **Select Function** to integrate
3. **Enter Limits:**
   - Lower Limit (a)
   - Upper Limit (b)
4. **Enter Number of Intervals (n):**
   - Trapezoidal Rule: Any positive integer
   - Simpson's 1/3rd Rule: Must be even
   - Simpson's 3/8th Rule: Must be multiple of 3
5. **Click Calculate** to see results
6. **Click Clear** to reset inputs

## Project Structure

```
.
├── CMakeLists.txt              # Build configuration (auto-downloads dependencies)
├── main.cpp                    # Main GUI application with Dear ImGui
├── integration_calculator.h    # Calculation functions header
├── integration_calculator.cpp  # Calculation functions implementation
├── project.cpp                 # Original console version (preserved)
└── README.md                   # This file
```

## How It Works

- **Dear ImGui** is a header-only immediate-mode GUI library
- **GLFW** handles window creation and input
- **CMake FetchContent** automatically downloads both libraries during build
- **No manual downloads or installations needed!**

## Troubleshooting

**CMake not found:**
- Make sure CMake is installed and in your PATH
- Verify with: `cmake --version`

**Build errors:**
- Ensure your compiler supports C++17
- Make sure Git is installed (needed to download dependencies)
- Try deleting the `build` directory and rebuilding

**Runtime errors:**
- On Linux, you may need OpenGL libraries:
  ```bash
  sudo apt-get install libgl1-mesa-dev
  ```

**First build is slow:**
- This is normal! CMake downloads and compiles dependencies on first build
- Subsequent builds will be much faster

## Notes

- The original console version (`project.cpp`) is preserved for reference
- All calculations use double precision
- Results show 6 decimal places for X/Y values and 10 for the final result
- The GUI automatically resizes to fit content

## License

This project is provided as-is for educational purposes.

