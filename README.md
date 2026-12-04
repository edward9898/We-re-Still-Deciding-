# We-re-Still-Deciding-
# We-re-Still-Deciding-

## Game Concept
A GTA 6-inspired roleplaying game where the player enters a store competing against other customers to find and purchase the last copy of GTA 6.

The player must explore the store, solve five puzzles, and defeat competing customers to win.

### Browser Prototype (`index.html`)

The browser game presents the store in a first-person perspective with an overhead map as a route reference. Use W/S to move, A/D to strafe, and the left/right arrows to turn; clicking the scene enables mouse-look. Procedural canvas textures render the tiled floor, acoustic ceiling, cinderblock walls, retail shelving, and fixtures without a graphics library. The game crops the poster artwork in `assets/posters/gta6 posters.jfif` into hanging banners and framed wall posters, with generated art as a fallback. Store boundaries, merchandise racks, and rival customers block movement.

## Team Members and Responsibilities

### Eddie
- World map and player movement
- Combat system
- Enemy/customer encounters
- Player health and winning conditions

### JCronk
- Five puzzles and riddles
- Store environment and design
- Colors and visual design
- Dialogue and world descriptions

## Milestone 3 - Design Criteria and Extra Credit

### Design Criteria

1. **Movable world map**
   `Game::buildMap()` creates a 13-by-25 store with walls, aisle dividers, shelves, and open cross-aisles. `Game::handleInput()` accepts WASD and arrow keys, and `Game::movePlayer()` moves the player. `Game::terrainPassable()` and `Game::playerCanEnter()` keep the player from passing through walls, shelves, staff, rivals, or the map boundary. The display also labels the player's current area.

2. **Combat system and a way to win**
   `Player::attack()` deals two damage to an adjacent `Customer`; each rival starts with four health. `Game::customerTurn()` lets nearby rivals shove the player for one damage, while `Game::nextCustomerStep()` moves rivals toward the player. The player starts with 14 health, and reaching zero health ends the game. To win, the player must solve all five puzzles, defeat all three rivals, reach checkout, and press E.

3. **Colors using `/public/colors.h`**
   `main.cc` includes `#include "/public/colors.h"`. The map uses different colors for the player, rivals, shelves, puzzles, employees, and checkout. Dialogue and status messages also use color.

4. **Five puzzles required to win**
   The `Game` constructor creates five `Puzzle` objects: Register Riddle, New Release Total, Fast Clock, Mislabelled Boxes, and Keyboard Key. Each has a question, three choices, an answer, and a hint. Stand on a `?` tile and press E to open a puzzle; choose A, B, or C to answer, or H to see a hint. `Puzzle::checkAnswer()` tracks correct answers, and checkout stays locked until all five are solved.

5. **At least 40 lines of dialogue and/or world descriptions**
   `Game::makeWorldDialogue()` contains 49 distinct descriptions and dialogue lines about the store, launch night, staff, and customers. The current line is shown during play; press L to cycle through the entries. `Game::areaDescription()` and employee greetings provide additional location-specific text.

6. **Structs/classes organizing the game**
   - `Position` stores a row and column and compares map locations.
   - `Player` stores the player's name, health, maximum health, position, and inventory. Its functions include `moveTo()`, `takeDamage()`, `attack()`, `collect()`, and `useFirstAidKit()`.
   - `Customer` stores a rival's name, health, and position. `takeDamage()` and `isDefeated()` manage combat.
   - `Puzzle` stores its name, location, question, hint, answer, choices, and solved status. Its getters provide puzzle information, and `checkAnswer()` checks responses.
   - `Employee` stores a name, position, and greeting.
   - `Game` owns the map, player, customers, employees, puzzles, inventory pickup, dialogue, and game state. Its functions build and render the map, handle movement and input, run combat and rival movement, check puzzle answers, interact with staff and checkout, and manage win/loss conditions.
   - `TerminalSession` enables raw keyboard input and restores the terminal settings when the game exits.

### Extra Credit

1. **Nonblocking I/O**
   `Game::run()` polls `quick_read()` while raw mode is enabled. When no key is available (`ERR`), it briefly sleeps and checks again rather than waiting on a blocking input call. `TerminalSession` restores raw mode and the cursor on exit.

2. **Original music and cover art**
   **Not implemented.** `main.cc` has no music playback or cover-art assets.

3. **Inventory system**
   `Player` stores collected items in a `vector<string>`. Walking onto the `+` tile collects a first-aid kit. Press I to view the inventory and U to use the kit; it restores up to five health, up to the player's maximum.

## Planned Game Features
- Interactive world map
- Player movement
- Combat mechanics
- Five puzzles
- Competing customers
- Last-copy objective

## SFML desktop version

The original terminal implementation remains in `main.cc`. The SFML implementation is in `sfml_main.cpp`.

Install SFML 2.5 or newer, then configure and build:

```powershell
cmake -S . -B build
cmake --build build
.\build\Debug\TheLastCopy.exe
```

Controls: WASD or arrow keys move, `E` interacts, `Space` attacks, `I` toggles inventory, `U` uses a first-aid kit, and `A/B/C` answer puzzles.
