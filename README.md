# Game Project

## 🤔 If You Are Curious

You can check the Class Hierarchy within the Classes section! When you're there, click on the class you wanna know, and it will show the class diagram(s).

## ⚙️ What You Need

This game uses a few libraries to run smoothly. You can use Linux, Mac, or WSL. Here's how to set them up:

### 📦 JSON Library

```bash
sudo apt-get install nlohmann-json3-dev
```

### 🖼️ SFML for GUI

```bash
sudo apt-get install libglfw3-dev libglew-dev
```

### 🗺️ Map Support (tmxlite)

```bash
git submodule add https://github.com/fallahn/tmxlite.git third_party/tmxlite
git submodule update --init --recursive

cd third_party/tmxlite/tmxlite
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

## 🛠️ How to Build

Use make to compile the game.

* ```make sfml```

## 🎮 How to Play

Once you're done building, it should be on your bin folder. Run the game:

* ```./bin/game-sfml```
