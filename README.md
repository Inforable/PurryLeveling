# template-if2010-pbo-tubes-1

## Dependencies
### json
```C++
sudo apt-get install nlohmann-json3-dev #json lib
```

### sfml
```C++
sudo apt-get install libglfw3-dev libglew-dev
```

### tmxlite
```C++
git submodule add https://github.com/fallahn/tmxlite.git third_party/tmxlite
git submodule update --init --recursive
```

```C++
cd third_party/tmxlite/tmxlite
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

## Compile
### CLI ver.
    make cli

### GUI ver.
    make sfml

### Both CLI & GUI
    make

## Run
### CLI ver.
    make run

### GUI ver.
    make run_sfml
