#include <SFML/Graphics.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <deque>
#include <string>
#include <vector>

struct Position {
    int row = 0;
    int col = 0;

    bool operator==(const Position& other) const {
        return row == other.row && col == other.col;
    }
};

int distance(const Position& a, const Position& b) {
    return std::abs(a.row - b.row) + std::abs(a.col - b.col);
}

struct Customer {
    std::string name;
    int health;
    Position position;
};

struct Employee {
    std::string name;
    Position position;
};

struct Puzzle {
    std::string name;
    Position position;
    std::string question;
    std::string hint;
    char answer;
    std::array<std::string, 3> choices;
    bool solved = false;
};

struct Player {
    Position position{2, 2};
    int health = 14;
    const int maxHealth = 14;
    std::vector<std::string> inventory;
};

class Game {
public:
    Game()
        : terrain_(13, std::string(25, '.')),
          customers_{{{"Speedrunner", 4, {3, 2}}, {"Collector", 4, {11, 7}}, {"Night Owl", 4, {11, 6}}}},
          employees_{{{"Mara", {6, 2}}, {"Jo", {9, 9}}}},
          puzzles_(
              {{"Register Riddle", {3, 3}, "The register counts 2, 4, 6, 8. What comes next?", "The numbers increase by two.", 'A', {{"10", "11", "12"}}},
               {"New Release Total", {11, 3}, "Two controllers cost $25 each. A game costs $50. What is the total?", "Add both controller prices to $50.", 'B', {{"$75", "$100", "$125"}}},
               {"Fast Clock", {11, 12}, "A clock is 15 minutes fast. It says 9:00. What is the actual time?", "Subtract 15 minutes.", 'C', {{"9:15", "9:00", "8:45"}}},
               {"Mislabelled Boxes", {3, 7}, "Every RED, BLUE, and RED+BLUE label is wrong. Inspect which box first?", "Inspect the box labelled RED+BLUE.", 'A', {{"RED+BLUE", "RED", "BLUE"}}},
               {"Keyboard Key", {9, 7}, "I have keys but no locks, space but no room. What am I?", "You are using one right now.", 'B', {{"A cash register", "A keyboard", "A shop door"}}}}) {
        buildMap();
    }

    void handleKey(sf::Keyboard::Key key) {
        if (won || lost) return;

        if (activePuzzle >= 0) {
            if (key == sf::Keyboard::A) submitAnswer('A');
            else if (key == sf::Keyboard::B) submitAnswer('B');
            else if (key == sf::Keyboard::C) submitAnswer('C');
            else if (key == sf::Keyboard::H) message = "Hint: " + puzzles_[activePuzzle].hint;
            else if (key == sf::Keyboard::E || key == sf::Keyboard::Escape) {
                activePuzzle = -1;
                message = "Puzzle closed. Return to the station later.";
            } else if (key == sf::Keyboard::Up) movePlayer(-1, 0);
            else if (key == sf::Keyboard::Down) movePlayer(1, 0);
            else if (key == sf::Keyboard::Left) movePlayer(0, -1);
            else if (key == sf::Keyboard::Right) movePlayer(0, 1);
            return;
        }

        if (key == sf::Keyboard::W || key == sf::Keyboard::Up) movePlayer(-1, 0);
        else if (key == sf::Keyboard::S || key == sf::Keyboard::Down) movePlayer(1, 0);
        else if (key == sf::Keyboard::A || key == sf::Keyboard::Left) movePlayer(0, -1);
        else if (key == sf::Keyboard::D || key == sf::Keyboard::Right) movePlayer(0, 1);
        else if (key == sf::Keyboard::E) interact();
        else if (key == sf::Keyboard::Space) attack();
        else if (key == sf::Keyboard::I) showInventory = !showInventory;
        else if (key == sf::Keyboard::U) useMedkit();
        else if (key == sf::Keyboard::H) message = "WASD/arrows move | E interact | Space attack | I inventory | U use kit | H help";
    }

    void draw(sf::RenderWindow& window, sf::Font& font) {
        window.clear(sf::Color(8, 13, 24));

        sf::RectangleShape panel(sf::Vector2f(270.f, 800.f));
        panel.setPosition(25.f + kCols * 32.f, 24.f);
        panel.setFillColor(sf::Color(17, 21, 38));
        panel.setOutlineColor(sf::Color(69, 232, 245, 100));
        panel.setOutlineThickness(1.f);
        window.draw(panel);

        drawText(window, font, "THE LAST COPY", 25.f + kCols * 32.f + 20.f, 42.f, 25, sf::Color(215, 255, 112));
        drawText(window, font, "Vice City Games", 25.f + kCols * 32.f + 20.f, 74.f, 16, sf::Color(255, 71, 126));

        for (int row = 0; row < kRows; ++row) {
            for (int col = 0; col < kCols; ++col) {
                sf::RectangleShape tile(sf::Vector2f(30.f, 30.f));
                tile.setPosition(25.f + col * 32.f, 24.f + row * 32.f);
                tile.setFillColor(sf::Color(14, 27, 38));
                tile.setOutlineColor(sf::Color(36, 80, 91));
                tile.setOutlineThickness(1.f);

                char terrain = terrain_[row][col];
                if (terrain == '#') tile.setFillColor(sf::Color(70, 74, 92));
                if (terrain == '=') tile.setFillColor(sf::Color(58, 89, 155));
                window.draw(tile);

                Position position{row, col};
                sf::CircleShape marker;
                if (position == player.position) {
                    marker = sf::CircleShape(10.f); marker.setFillColor(sf::Color(80, 255, 100)); marker.setPosition(tile.getPosition() + sf::Vector2f(5.f, 5.f)); window.draw(marker);
                    drawText(window, font, "P", tile.getPosition().x + 9.f, tile.getPosition().y + 5.f, 15, sf::Color::Black);
                } else if (customerAt(position) != nullptr) {
                    marker = sf::CircleShape(10.f); marker.setFillColor(sf::Color(255, 70, 70)); marker.setPosition(tile.getPosition() + sf::Vector2f(5.f, 5.f)); window.draw(marker);
                    drawText(window, font, "C", tile.getPosition().x + 9.f, tile.getPosition().y + 5.f, 15, sf::Color::White);
                } else if (employeeAt(position)) {
                    marker = sf::CircleShape(10.f); marker.setFillColor(sf::Color(80, 180, 255)); marker.setPosition(tile.getPosition() + sf::Vector2f(5.f, 5.f)); window.draw(marker);
                    drawText(window, font, "E", tile.getPosition().x + 9.f, tile.getPosition().y + 5.f, 15, sf::Color::White);
                } else {
                    int puzzleIndex = puzzleAt(position);
                    if (puzzleIndex >= 0) {
                        char symbol = puzzles_[puzzleIndex].solved ? '!' : '?';
                        marker = sf::CircleShape(10.f); marker.setFillColor(sf::Color(255, 220, 60)); marker.setPosition(tile.getPosition() + sf::Vector2f(5.f, 5.f)); window.draw(marker);
                        drawText(window, font, std::string(1, symbol), tile.getPosition().x + 9.f, tile.getPosition().y + 5.f, 16, sf::Color::Black);
                    } else if (position == checkoutPosition()) {
                        marker = sf::CircleShape(10.f); marker.setFillColor(sf::Color(100, 255, 220)); marker.setPosition(tile.getPosition() + sf::Vector2f(5.f, 5.f)); window.draw(marker);
                        drawText(window, font, "$", tile.getPosition().x + 9.f, tile.getPosition().y + 5.f, 16, sf::Color::Black);
                    } else if (!medkitCollected && position == medkitPosition) {
                        marker = sf::CircleShape(10.f); marker.setFillColor(sf::Color(100, 255, 220)); marker.setPosition(tile.getPosition() + sf::Vector2f(5.f, 5.f)); window.draw(marker);
                        drawText(window, font, "+", tile.getPosition().x + 9.f, tile.getPosition().y + 5.f, 16, sf::Color::Black);
                    }
                }
            }
        }

        float px = 25.f + kCols * 32.f + 20.f;
        drawText(window, font, "HEALTH  " + std::to_string(player.health) + "/" + std::to_string(player.maxHealth), px, 120.f, 18, sf::Color(245, 242, 255));
        drawText(window, font, "PUZZLES " + std::to_string(puzzlesSolved()) + "/5", px, 150.f, 18, sf::Color(245, 242, 255));
        drawText(window, font, "RIVALS  " + std::to_string(customersRemaining()), px, 180.f, 18, sf::Color(245, 242, 255));

        if (showInventory) {
            drawText(window, font, "INVENTORY", px, 220.f, 16, sf::Color(69, 232, 245));
            drawText(window, font, player.inventory.empty() ? "(empty)" : player.inventory[0], px, 248.f, 15, sf::Color(245, 242, 255));
        }

        drawText(window, font, "CONTROLS", px, 300.f, 16, sf::Color(69, 232, 245));
        drawText(window, font, "WASD / Arrows  Move", px, 328.f, 14, sf::Color(167, 165, 188));
        drawText(window, font, "E  Interact", px, 352.f, 14, sf::Color(167, 165, 188));
        drawText(window, font, "Space  Attack", px, 376.f, 14, sf::Color(167, 165, 188));
        drawText(window, font, "I  Inventory", px, 400.f, 14, sf::Color(167, 165, 188));
        drawText(window, font, "U  Use medkit", px, 424.f, 14, sf::Color(167, 165, 188));

        if (activePuzzle >= 0) drawPuzzle(window, font, px);

        float messageY = 750.f;
        if (activePuzzle < 0) {
            sf::RectangleShape box(sf::Vector2f(kCols * 32.f - 2.f, 52.f));
            box.setPosition(25.f, 460.f); box.setFillColor(sf::Color(17, 21, 38)); box.setOutlineColor(sf::Color(255, 71, 126)); box.setOutlineThickness(1.f); window.draw(box);
            drawWrappedText(window, font, message, 35.f, 469.f, 16, sf::Color(245, 242, 255), kCols * 32.f - 22.f);
        }
        if (won) drawText(window, font, "YOU WIN! The last copy is yours.", px, messageY, 18, sf::Color(215, 255, 112));
        if (lost) drawText(window, font, "GAME OVER", px, messageY, 18, sf::Color(255, 71, 126));

        window.display();
    }

private:
    static const int kRows = 13;
    static const int kCols = 25;
    std::vector<std::string> terrain_;
    Player player;
    std::vector<Customer> customers_;
    std::vector<Employee> employees_;
    std::vector<Puzzle> puzzles_;
    Position medkitPosition{3, 10};
    bool medkitCollected = false;
    int activePuzzle = -1;
    bool showInventory = false;
    bool won = false;
    bool lost = false;
    std::string message = "Launch night is underway. Find the clues and the last copy.";

    void buildMap() {
        for (int col = 0; col < kCols; ++col) { terrain_[0][col] = '#'; terrain_[kRows - 1][col] = '#'; }
        for (int row = 0; row < kRows; ++row) { terrain_[row][0] = '#'; terrain_[row][kCols - 1] = '#'; }
        for (int row = 1; row < 11; ++row) {
            if (row != 5 && row != 10) { terrain_[row][8] = '#'; terrain_[row][16] = '#'; }
        }
        for (int shelfRow : {4, 7}) {
            for (int start : {2, 10, 18}) for (int col = start; col < start + 5; ++col) terrain_[shelfRow][col] = '=';
        }
    }

    Position checkoutPosition() const { return {10, 22}; }

    bool inside(const Position& p) const { return p.row > 0 && p.row < kRows - 1 && p.col > 0 && p.col < kCols - 1; }

    bool passable(const Position& p) const { return inside(p) && terrain_[p.row][p.col] != '#' && terrain_[p.row][p.col] != '='; }

    const Customer* customerAt(const Position& p) const {
        for (const auto& customer : customers_) if (customer.health > 0 && customer.position == p) return &customer;
        return nullptr;
    }

    bool employeeAt(const Position& p) const {
        for (const auto& employee : employees_) if (employee.position == p) return true;
        return false;
    }

    int puzzleAt(const Position& p) const {
        for (int i = 0; i < static_cast<int>(puzzles_.size()); ++i) if (puzzles_[i].position == p) return i;
        return -1;
    }

    int puzzlesSolved() const {
        int count = 0;
        for (const auto& puzzle : puzzles_) {
            count += puzzle.solved;
        }
        return count;
    }

    int customersRemaining() const {
        int count = 0; for (const auto& customer : customers_) count += customer.health > 0; return count;
    }

    bool allPuzzlesSolved() const {
        for (const auto& puzzle : puzzles_) if (!puzzle.solved) return false;
        return true;
    }

    bool canEnter(const Position& p) const {
        if (!passable(p)) return false;
        if (customerAt(p) != nullptr || employeeAt(p)) return false;
        return true;
    }

    void movePlayer(int rowDelta, int colDelta) {
        if (activePuzzle >= 0) activePuzzle = -1;
        Position destination{player.position.row + rowDelta, player.position.col + colDelta};
        if (!canEnter(destination)) { message = "Blocked."; return; }
        player.position = destination;
        if (!medkitCollected && destination == medkitPosition) {
            medkitCollected = true;
            player.inventory.push_back("First-aid kit");
            message = "Collected a first-aid kit. Press U to use it.";
        } else message = "You explore the store aisles.";
        rivalTurn();
    }

    void interact() {
        if (player.position == checkoutPosition()) {
            if (!allPuzzlesSolved()) message = "Checkout locked: solve all five puzzles.";
            else if (customersRemaining() != 0) message = "Checkout locked: defeat every rival.";
            else { won = true; message = "You claimed the last copy!"; }
            return;
        }
        int index = puzzleAt(player.position);
        if (index >= 0 && !puzzles_[index].solved) {
            activePuzzle = index;
            message = puzzles_[index].question;
            return;
        }
        for (const auto& employee : employees_) {
            if (distance(employee.position, player.position) == 1) {
                message = employee.name == "Mara"
                    ? "Mara: The checkout is southeast. Solve the clue stations first."
                    : "Jo: Clear the rivals and solve every clue.";
                return;
            }
        }
        message = "Nothing to interact with here.";
    }

    void submitAnswer(char choice) {
        Puzzle& puzzle = puzzles_[activePuzzle];
        if (choice == puzzle.answer) {
            puzzle.solved = true;
            activePuzzle = -1;
            message = "Correct! " + puzzle.name + " is solved.";
        } else message = "Incorrect. Press H for a hint and try again.";
        rivalTurn();
    }

    void attack() {
        for (auto& customer : customers_) {
            if (customer.health > 0 && distance(customer.position, player.position) == 1) {
                customer.health = std::max(0, customer.health - 2);
                message = customer.health == 0 ? customer.name + " leaves the race." : "Hit " + customer.name + ".";
                rivalTurn();
                return;
            }
        }
        message = "No rival is beside you.";
    }

    void useMedkit() {
        auto kit = std::find(player.inventory.begin(), player.inventory.end(), "First-aid kit");
        if (kit == player.inventory.end()) { message = "You have no first-aid kit."; return; }
        if (player.health == player.maxHealth) { message = "Your health is already full."; return; }
        int before = player.health;
        player.health = std::min(player.maxHealth, player.health + 5);
        player.inventory.erase(kit);
        message = "Restored " + std::to_string(player.health - before) + " health.";
        rivalTurn();
    }

    void rivalTurn() {
        for (auto& customer : customers_) {
            if (customer.health <= 0) continue;
            if (distance(customer.position, player.position) == 1) {
                player.health = std::max(0, player.health - 1);
                message += " " + customer.name + " shoves you.";
            } else {
                Position next = nextCustomerStep(customer);
                if (!(next == customer.position)) customer.position = next;
            }
            if (player.health == 0) { lost = true; return; }
        }
    }

    Position nextCustomerStep(const Customer& customer) const {
        struct Node { Position position; Position firstStep; };
        std::vector<std::vector<bool>> visited(kRows, std::vector<bool>(kCols, false));
        std::deque<Node> pending;
        pending.push_back({customer.position, customer.position});
        visited[customer.position.row][customer.position.col] = true;
        Position directions[]{{-1,0},{1,0},{0,-1},{0,1}};
        while (!pending.empty()) {
            Node current = pending.front(); pending.pop_front();
            for (const auto& direction : directions) {
                Position next{current.position.row + direction.row, current.position.col + direction.col};
                if (!inside(next) || visited[next.row][next.col] || terrain_[next.row][next.col] == '#' || terrain_[next.row][next.col] == '=') continue;
                if (employeeAt(next)) continue;
                for (const auto& other : customers_) if (other.health > 0 && !(other.position == customer.position) && other.position == next) goto blocked;
                if (next == player.position) {
                    Position first = current.position == customer.position ? next : current.firstStep;
                    return first;
                }
                Position first = current.position == customer.position ? next : current.firstStep;
                visited[next.row][next.col] = true;
                pending.push_back({next, first});
blocked:
                continue;
            }
        }
        return customer.position;
    }

    void drawText(sf::RenderWindow& window, sf::Font& font, const std::string& text, float x, float y, unsigned size, sf::Color color) {
        sf::Text label(text, font, size); label.setPosition(x, y); label.setFillColor(color); window.draw(label);
    }

    void drawWrappedText(sf::RenderWindow& window, sf::Font& font, const std::string& text, float x, float y, unsigned size, sf::Color color, float width) {
        sf::Text measure(text, font, size);
        if (measure.getLocalBounds().width <= width) { drawText(window, font, text, x, y, size, color); return; }
        std::string line, word; std::string value = text + " ";
        float lineY = y;
        for (char c : value) {
            if (c == ' ') {
                sf::Text test(line + word, font, size);
                if (!line.empty() && test.getLocalBounds().width > width) { drawText(window, font, line, x, lineY, size, color); line.clear(); lineY += size + 3.f; }
                line += word + " "; word.clear();
            } else word += c;
        }
        if (!line.empty()) drawText(window, font, line, x, lineY, size, color);
    }

    void drawPuzzle(sf::RenderWindow& window, sf::Font& font, float px) {
        sf::RectangleShape box(sf::Vector2f(270.f, 260.f));
        box.setPosition(25.f + kCols * 32.f, 475.f); box.setFillColor(sf::Color(17, 21, 38)); box.setOutlineColor(sf::Color(255, 220, 60)); box.setOutlineThickness(1.f); window.draw(box);
        const Puzzle& puzzle = puzzles_[activePuzzle];
        drawWrappedText(window, font, puzzle.name, 25.f + kCols * 32.f + 20.f, 490.f, 18, sf::Color(255, 220, 60), 230.f);
        drawWrappedText(window, font, puzzle.question, 25.f + kCols * 32.f + 20.f, 525.f, 15, sf::Color(245, 242, 255), 230.f);
        for (int i = 0; i < 3; ++i) {
            std::string choice = std::string(1, char('A' + i)) + ") " + puzzle.choices[i];
            drawText(window, font, choice, px, 610.f + i * 26.f, 15, sf::Color(167, 165, 188));
        }
        drawText(window, font, "Press H for hint", px, 700.f, 14, sf::Color(69, 232, 245));
    }
};

int main() {
    sf::RenderWindow window(sf::VideoMode(1120, 470), "The Last Copy - SFML", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);

    sf::Font font;
    bool loaded = font.loadFromFile("C:/Windows/Fonts/arial.ttf")
        || font.loadFromFile("C:/Windows/Fonts/segoeui.ttf")
        || font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf");
    if (!loaded) return 1;

    Game game;
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();
            if (event.type == sf::Event::KeyPressed) game.handleKey(event.key.code);
        }
        game.draw(window, font);
    }
    return 0;
}
