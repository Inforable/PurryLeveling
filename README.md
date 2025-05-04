# template-if2010-pbo-tubes-1

## Dependencies
### json
```C++
sudo apt-get install nlohmann-json3-dev #json lib
```

### sfml
 
```bash
sudo apt-get install libglfw3-dev libglew-dev
```
### json

```bash
sudo apt-get install nlohmann-json3-dev #json
```

### tmxlite

```bash
git submodule add https://github.com/fallahn/tmxlite.git third_party/tmxlite
git submodule update --init --recursive
```

```bash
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

## Usage

### Dialogue Manager

1. Load font

```C++
Font font;
font.loadFromFile("path/to/font");
```

2. Set Window

```C++
window.setView(window.getDefaultView());
```

3. Create Dialogue Manager Object

```C++
DialogueManager dm;
dm.layout(window); //set auto layout
```

4. Set Dialogue Manager Properties

```C++
dm.loadDialogueFromFile("path/to/file.json");
dm.setPlayerName("name");
dm.startDialogue("dialogue_in_json");
```

5. Set Event Triggers

```C++
while (window.pollEvent(ev)){
    switch (ev.type){
        case sf::Event::Closed:
            window.close(); //close dialogue
            break;
        case sf::Event::Resized:
            dm.layout(window); //resize window
            break;
        default:
            dm.handleInput(ev); //handle input (not used yet)
            break;
    }
}
```
