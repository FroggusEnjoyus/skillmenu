# Skillmenu

A gamified life skill tracker with RPG mechanics. Track real-life skills, attributes, and progression across a number of skills feeding into underlying attributes. A class system, class-based leveling. Skill decay. Custom skills and classes. Saved in json files.

## Dependencies

### Arch
```bash
sudo pacman -S cmake sdl2_image nlohmann-json base-devel
yay -S aur/sdl2
```

### Debian/Ubuntu
```bash
sudo apt install cmake libsdl2-dev libsdl2-image-dev nlohmann-json3-dev \
                 libgl1-mesa-dev build-essential
```

### Fedora
```bash
sudo dnf install cmake SDL2-devel SDL2_image-devel nlohmann-json-devel \
                 mesa-libGL-devel gcc-c++
```

### Void
```bash
sudo xbps-install cmake SDL2-devel SDL2_image-devel nlohmann-json \
                  base-devel
```

## Build

```bash
git clone --recurse-submodules https://github.com/FroggusEnjoyus/skillmenu
cd Skillmenu
mkdir build
cmake -B build
cmake --build build -j$(nproc)
```

#### to install for user

```bash
cmake --install build
```


## Run

```bash
./build/bin/skillmenu-gui
```

#### or if installed

```bash
skillmenu-gui
```

Data is stored in `~/.config/skillmenu/`. Skills, classes, and character sheet are created on first run.
