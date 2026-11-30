<div align="center">
	<img src="./images/LITWLogo.png" width="150" height="150" alt="LITW Logo">
	<h1>Lad In The Window (LITW)<h5>Version: 2.0.0</h5></h1>
	<p><strong>A TUI that looks like a GUI.</strong></p>
	<h2>Demo</h2>
	<img src="./images/LITWWindows.png" alt="Demo Image" width="45%">
	<img src="./images/LITWDemo.gif" alt="Demo Gif" width="45%">
</div>

LITW is designed to be completely dependency-free. You only need a standard C++ compiler and CMake to get started.

> Does need require pthreads on Linux/macOS

#### Prerequisites
*   **Windows:** MSVC (Visual Studio) or MinGW
*   **Linux/macOS:** GCC or Clang
*   **Build System:** CMake (3.10 or higher)
*   Terminal that supports 24-bit color, SGR mouse tracking and nerd fonts

> ie [Windows Terminal](https://github.com/microsoft/terminal), [Alacritty](https://github.com/alacritty/alacritty), [kitty](https://github.com/kovidgoyal/kitty), etc...

#### Build Instructions
```sh
git clone https://github.com/Ladsm/Lad-in-the-Window.git
cd Lad-in-the-Window
mkdir build
cd build
cmake ..
cmake --build . --config Release

#The demo is here:
# Linux/macOS:
./LITWDemo
# Windows:
.\Debug\LITWDemo.exe
```

<div align="center">

## Controls

| Category                          | Key(s)                         | Action                        |
| --------------------------------- | ------------------------------ | ----------------------------- |
| Windows                           | 1 - 9                          | Focus window by index         |
|                                   | Escape                         | Cycle window focus            |
| Window Operations                 | Q / X                          | Minimize / Close              |
|                                   | Z                              | Maximize / Restore window     |
|                                   | E / R                          | Move / Resize mode            |
| Navigation                        | Arrows                         | Move cursor / selection       |
| System                            | C                              | Open / Close Start Menu       |
|                                   | F12                            | Exit                          |
| Mouse                             | Left Click                     | Focus window                  |
| Mouse                             | Left Click On Widget           | Presses enter on widget       |
|                                   | Left Drag                      | Move window                   |
|                                   | Left Click on Title Bar        | Drag to move                  |
|                                   | Left Click on Window Corners   | Drag to resize                |
| Text Input Widgets                | Type while focused             | Add characters                |
|                                   | Backspace                      | Remove characters             |
|                                   | Enter/Click anywere            | Confirm input / finish typing |
| Large Text Input Widgets(command) | Enter/Click anywere            | Confirm input / finish typing |
|                                   | H                              | Move left                     |
|                                   | J                              | Move down                     |
|                                   | K                              | Move up                       |
|                                   | L                              | Move right                    |
| Large Text Input Widgets(input)   | Type while focused             | Add characters                |
|                                   | Enter                          | New line                      |
|                                   | Backspace                      | Remove characters             |
|                                   | Escape                         | Command mode                  |
| Large Text Input Widgets(command) | Click anywere                  | finish typing                 |
| Large Text Input Widgets          | Enter                          | Confirm input / finish typing |
| Scrollable Widgets                | Space                          | Scroll down                   |
|                                   | Tab                            | Scroll up                     |

</div>

### Example

##### Hello World

```cpp
#include <LITW/LITW.hpp>

int main() {
    litw::WindowManager wm;
    auto win = litw::makeSharedWindow<litw::Window>("Hello World", 30, 10);
    win->Add<litw::Label>(2, 2, "Hello World");
    wm.AddWindow(win);
    wm.Run();
    return 0;
}
```
<img src="./images/HelloWorld.png" alt="Hello World" width="25%" height="25%">


#### Projects That Use LITW

 - [Citaidel](https://github.com/Ladsm/Citaidel)

<div align="center">
	<h4>Links</h4>
	<p>
	<a href="https://ladsm.neocities.org/LITW/">Website</a>,
	<a href="https://github.com/Ladsm/Lad-in-the-Window">GitHub</a>
	</p>
</div>
