# NEMESIS Desktop Lite

The first prototype of an independent graphical environment, written in C
with Xlib. It is a minimal window manager: it manages windows, opens a
right-click menu, and provides keyboard shortcuts. It does not depend on
XFCE, IceWM, GNOME, or KDE.

## Requirements

Debian/Ubuntu with Xorg:

```sh
sudo apt update
sudo apt install build-essential cmake libx11-dev xorg xinit xterm xserver-xephyr
```

To build:

```sh
unzip NEMESIS_Desktop_Lite.zip
cd NEMESIS_Desktop_Lite
cmake -S . -B build -DCMAKE_BUILD_TYPE=MinSizeRel
cmake --build build -j1
```

## Test without replacing your current desktop

```sh
./scripts/run_xephyr.sh
```

In the test window:

- Right-click the background to open the menu.
- Press `Alt + Enter` to open the terminal.
- Press `Alt + Shift + Q` to exit NEMESIS.

## Start in an independent X session

Save your work first. Log out of your current graphical session and switch
to a TTY console (`Ctrl+Alt+F3`). Log in with your user account and run:

```sh
cd ~/NEMESIS_Desktop_Lite
./scripts/start_nemesis.sh
```

To exit NEMESIS, press `Alt + Shift + Q`. The `startx` command will then end.

This does not automatically replace your display manager or change Debian's
startup configuration.

## Configuration

Edit `config/nemesis.yml`. The prototype reads `terminal`, `title`,
`background`, `foreground`, `accent`, and the menu's `- name` / `command`
pairs. This is a simple subset of YAML, not a complete YAML parser.
Application names depend on which programs are installed on your system.

## Memory usage

The NEMESIS codebase is small and is compiled with size optimization.
A 30 MB RSS target is something to measure, not a guarantee. Xorg, Debian,
and open applications use additional memory. On a 512 MB system, use a
minimal Debian installation, avoid a compositor, and keep the number of
running applications low.

This prototype does not include a panel, its own file manager, notifications,
or background services.
