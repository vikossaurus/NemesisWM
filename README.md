# NEMESIS Desktop

**NEMESIS** is a lightweight experimental X11 window manager written in C using Xlib. The project aims to provide a simple, independent desktop environment for low-resource computers.

> **Project status:** early prototype. Features and configuration support are still limited. Memory targets are goals, not verified benchmarks.

## Features

- Minimal X11 window manager written in C.
- Right-click menu on the desktop.
- `Alt + Enter` keyboard shortcut to launch the terminal.
- `Alt + Shift + Q` keyboard shortcut to exit NEMESIS.
- Simple YAML-style configuration file.
- Designed with low-memory hardware in mind.

## Project files

| File | Purpose |
| --- | --- |
| `main.c` | Window manager source code. |
| `CMakeLists.txt` | Build configuration. |
| `nemesis.yml` | Desktop and menu configuration. |
| `run_xephyr.sh` | Helper script for testing in Xephyr. |
| `start_nemesis.sh` | Helper script for starting an X session with NEMESIS. |
| `ROADMAP.md` | Planned development work. |
| `LICENSE` | Apache License 2.0. |

## Requirements

On Debian or Ubuntu, install the build tools and X11 development files:

```sh
sudo apt update
sudo apt install build-essential cmake libx11-dev xorg xinit xterm xserver-xephyr
```

## Build

Clone the repository:

```sh
git clone https://github.com/YOUR_USERNAME/NEMESIS_Desktop.git
cd NEMESIS_Desktop
```

Compile:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=MinSizeRel
cmake --build build -j1
```

## Test safely with Xephyr

Xephyr opens a nested X server in a window, so you can test NEMESIS without replacing your current desktop session.

If the helper script is executable, run:

```sh
chmod +x run_xephyr.sh
./run_xephyr.sh
```

If you prefer to start Xephyr manually:

```sh
Xephyr :1 -screen 1024x768 -ac &
```

Then, in another terminal:

```sh
DISPLAY=:1 ./build/nemesis_wm ./nemesis.yml
```

Inside the Xephyr window:

- Right-click the background to open the menu.
- Press `Alt + Enter` to open the terminal.
- Press `Alt + Shift + Q` to quit NEMESIS.

## Start a standalone X session

When you are ready to test a separate X session, save your work first and switch to a TTY with `Ctrl + Alt + F3`. Log in, go to the project directory, and run:

```sh
chmod +x start_nemesis.sh
./start_nemesis.sh
```

This is an experimental startup helper. It does not automatically replace your display manager or change the system's default desktop. To return to the normal graphical session, exit NEMESIS and return to your usual login session.

## Configuration

Edit `nemesis.yml` to change the settings and menu entries supported by the current prototype.

Example:

```yaml
desktop:
  name: "NEMESIS"
  background: "#171717"
  foreground: "#eeeeee"
  accent: "#8bd5a1"

keys:
  terminal: "Alt+Enter"
  quit: "Alt+Shift+Q"

menu:
  title: "NEMESIS"
  items:
    - name: "Terminal"
      command: "xterm"
    - name: "Web browser"
      command: "firefox-esr"
```

The current configuration reader supports only a small subset of YAML-style syntax. It is **not** a full YAML parser, and not every setting shown in the example may be implemented yet. Menu commands must refer to applications installed on your system.

## Memory usage

NEMESIS is being designed for low-memory systems. The current goal is to keep the window manager process very small, with a target of no more than 30 MB RSS while idle.

This target has not yet been verified across systems. Total memory usage also includes the Linux system, X server, drivers, and any applications you run. A minimal Linux installation without a compositor is recommended for older computers.

## Roadmap

See [`ROADMAP.md`](ROADMAP.md) for planned improvements.

## Contributing

Issues, bug reports, ideas, and pull requests are welcome. Since NEMESIS is an early prototype, please include your distribution, CPU architecture, build output, and steps to reproduce any problem.

## License

NEMESIS is distributed under the Apache License 2.0. See [`LICENSE`](LICENSE) for details.
