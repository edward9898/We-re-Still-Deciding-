//Fill out this comment with your names and which bullet points you did
//Partners:
//Bullet Points:
//Extra Credit:
//URL to cover art and music:

// AI-GENERATED CODE START
// AI-generated section: Integrated terminal game, The Last Copy.
#include "/public/read.h"
#include "/public/colors.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <queue>
#include <string>
#include <thread>
#include <vector>
#include <memory>

using namespace std;

struct Position {
	int row;
	int col;

	Position(int rowValue = 0, int colValue = 0) : row(rowValue), col(colValue) {}

	bool operator==(const Position& other) const {
		return row == other.row && col == other.col;
	}

	bool operator!=(const Position& other) const {
		return !(*this == other);
	}
};

int distanceBetween(const Position& first, const Position& second) {
	return abs(first.row - second.row) + abs(first.col - second.col);
}

class Customer {
public:
	Customer(const string& customerName, int startingHealth, const Position& start)
		: name(customerName), health(startingHealth), position(start) {}

	int takeDamage(int damage) {
		const int appliedDamage = min(health, max(0, damage));
		health -= appliedDamage;
		return appliedDamage;
	}

	bool isDefeated() const {
		return health <= 0;
	}

	string name;
	int health;
	Position position;
};

class Player {
public:
	Player(const string& playerName, int startingHealth, const Position& start)
		: name_(playerName), health_(startingHealth), maxHealth_(startingHealth), position_(start) {}

	const string& name() const { return name_; }
	int health() const { return health_; }
	int maxHealth() const { return maxHealth_; }
	const Position& position() const { return position_; }
	const vector<string>& inventory() const { return inventory_; }

	void moveTo(const Position& destination) {
		position_ = destination;
	}

	void takeDamage(int damage) {
		health_ = max(0, health_ - max(0, damage));
	}

	int attack(Customer& target) const {
		return target.takeDamage(2);
	}

	void collect(const string& item) {
		inventory_.push_back(item);
	}

	bool useFirstAidKit() {
		vector<string>::iterator kit = find(inventory_.begin(), inventory_.end(), "First-aid kit");
		if (kit == inventory_.end() || health_ == maxHealth_) {
			return false;
		}
		inventory_.erase(kit);
		health_ = min(maxHealth_, health_ + 5);
		return true;
	}

private:
	string name_;
	int health_;
	int maxHealth_;
	Position position_;
	vector<string> inventory_;
};

class Puzzle {
public:
	Puzzle(const string& puzzleName, const Position& station,
		const string& question, const string& hint, char answer,
		const array<string, 3>& choices)
		: name_(puzzleName), position_(station), question_(question), hint_(hint),
		  answer_(answer), choices_(choices), solved_(false) {}

	const string& name() const { return name_; }
	const Position& position() const { return position_; }
	const string& question() const { return question_; }
	const string& hint() const { return hint_; }
	const array<string, 3>& choices() const { return choices_; }
	bool solved() const { return solved_; }

	bool checkAnswer(char choice) {
		if (solved_ || choice != answer_) {
			return false;
		}
		solved_ = true;
		return true;
	}

private:
	string name_;
	Position position_;
	string question_;
	string hint_;
	char answer_;
	array<string, 3> choices_;
	bool solved_;
};

struct Employee {
	string name;
	Position position;
	string greeting;
};

class TerminalSession {
public:
	TerminalSession() {
		set_raw_mode(true);
		show_cursor(false);
	}

	~TerminalSession() {
		set_raw_mode(false);
		show_cursor(true);
		resetcolor();
		clearscreen();
		movecursor(0, 0);
	}
};

class Game {
public:
	Game()
		: terrain_(kRows, string(kCols, '.')),
		  player_("Shopper", 14, Position(2, 2)),
		  customers_{
				  Customer("Speedrunner", 4, Position(4, 2)),
				  Customer("Collector", 4, Position(12, 8)),
				  Customer("Night Owl", 4, Position(20, 6))
			  },
			  employees_{
				  Employee{"Mara", Position(6, 2),
					  "The launch line wraps around the block. The checkout is at the southeast corner."},
				  Employee{"Jo", Position(21, 9),
					  "I saw the last copy go to the checkout counter. Clear the rivals and solve the clues first."}
			  },
		  puzzles_{
			  Puzzle("Register Riddle", Position(3, 3),
				  "The register counts 2, 4, 6, 8. What number comes next?",
				  "The numbers increase by two each time.", 'A',
				  array<string, 3>{{"10", "11", "12"}}),
			  Puzzle("New Release Total", Position(11, 3),
				  "Two controllers cost $25 each. A game costs $50. What is the total?",
				  "Add both controllers to the price of the game.", 'B',
				  array<string, 3>{{"$75", "$100", "$125"}}),
			  Puzzle("Fast Clock", Position(20, 3),
				  "A clock is 15 minutes fast. It says 9:00. What is the actual time?",
				  "A fast clock is ahead of the actual time.", 'C',
				  array<string, 3>{{"9:15", "9:00", "8:45"}}),
			  Puzzle("Mislabelled Boxes", Position(3, 8),
				  "Three boxes say RED, BLUE, and RED + BLUE. Every label is wrong. Which box do you inspect first?",
				  "The box labelled RED + BLUE cannot contain a mixture.", 'A',
				  array<string, 3>{{"RED + BLUE", "RED", "BLUE"}}),
			  Puzzle("Keyboard Key", Position(20, 8),
				  "I have keys but no locks, space but no room, and you can enter but not leave. What am I?",
				  "You are using one to send your answer.", 'B',
				  array<string, 3>{{"A cash register", "A keyboard", "A shop door"}})
		  },
		  medkitPosition_(Position(3, 10)),
		  worldDialogue_(makeWorldDialogue()) {
		buildMap();
		message_ = "Launch night is underway. Find the clues and the last copy.";
	}

	void run() {
		TerminalSession terminal;
		render();

		while (!won_ && !lost_ && !quit_) {
			const int input = quick_read();
			if (input == ERR) {
				this_thread::sleep_for(chrono::milliseconds(25));
				continue;
			}
			handleInput(input);
			render();
		}

		if (won_ || lost_) {
			message_ = won_
				? "YOU WIN! The last copy of GTA 6 is yours. Press any key to leave."
				: "GAME OVER. You ran out of health. Press any key to leave.";
			render();
			while (quick_read() == ERR) {
				this_thread::sleep_for(chrono::milliseconds(25));
			}
		}
	}

private:
	static const int kRows = 13;
	static const int kCols = 25;

	vector<string> terrain_;
	Player player_;
	vector<Customer> customers_;
	vector<Employee> employees_;
	vector<Puzzle> puzzles_;
	Position medkitPosition_;
	bool medkitCollected_ = false;
	vector<string> worldDialogue_;
	size_t dialogueIndex_ = 0;
	int activePuzzle_ = -1;
	bool showInventory_ = false;
	bool won_ = false;
	bool lost_ = false;
	bool quit_ = false;
	string message_;

	static vector<string> makeWorldDialogue() {
		return {
			"The store's glass doors shiver as launch-night customers crowd the sidewalk.",
			"Neon from the street paints the polished floor pink and blue.",
			"The opening bell rings over a low buzz of excited conversation.",
			"A handwritten sign promises one copy per customer.",
			"Every aisle seems to lead toward the glowing checkout sign.",
			"The front counter is crowded with preorder slips and coffee cups.",
			"Mara has worked every midnight launch since the store opened.",
			"She keeps a careful eye on the queue and the cash register.",
			"A stack of empty display cases marks the new-release aisle.",
			"The shelves are neat, but the launch-night crowd is not.",
			"Someone has left a controller box open on the floor.",
			"The middle aisle smells faintly of cardboard and fresh plastic.",
			"Price labels flutter whenever the entrance doors open.",
			"Jo is restocking a shelf while keeping watch on the customers.",
			"The store's old wall clock is a little louder than it should be.",
			"A blue sale tag hangs crookedly from the end of an aisle.",
			"The cross-aisle gives a clear view of the checkout lane.",
			"Shopping baskets scrape across the tile as the line shifts.",
			"A distant car horn briefly cuts through the store music.",
			"The back catalog shelf holds games from a dozen different eras.",
			"An empty space on the top shelf is marked for the last copy.",
			"The fluorescent lights flicker, then settle into a steady glow.",
			"A customer whispers that the doors opened earlier than expected.",
			"The launch poster is taped to the wall with mismatched strips.",
			"One of the shelf labels has been turned upside down.",
			"The far aisle is quiet enough to hear the checkout printer.",
			"A display television loops the store's welcome screen.",
			"Someone has drawn a tiny star beside the midnight sale notice.",
			"The floor staff keep the main walkway clear for customers.",
			"The checkout counter is visible from the end of the cross-aisle.",
			"Rows of game cases make the store feel like a colorful maze.",
			"A delivery cart is parked beside the stockroom door.",
			"The air smells like rain whenever the entrance opens.",
			"Customers compare launch rumors beside the accessory shelf.",
			"A small first-aid kit hangs near the stockroom passage.",
			"The register display reads 11:59 and counts down to midnight.",
			"An employee points out the puzzle stations around the store.",
			"The store radio fades beneath the sound of hurried footsteps.",
			"The last-copy sign has been moved closer to the cashier.",
			"One rival studies the shelves as if planning a speedrun.",
			"Another customer keeps checking the time on a phone.",
			"The floor tiles form a faint grid beneath the display stands.",
			"The back wall is lined with posters from past game launches.",
			"A paper cup rolls slowly beneath an empty shelf.",
			"The checkout scanner gives a short beep as Jo tests it.",
			"Every solved clue brings the prize a little closer.",
			"The rivals are focused on the same single copy as you.",
			"At the end of the night, only one customer can take it home.",
			"The store feels smaller as the crowd gathers around the aisles."
		};
	}

	void buildMap() {
		for (int col = 0; col < kCols; ++col) {
			terrain_[0][col] = '#';
			terrain_[kRows - 1][col] = '#';
		}
		for (int row = 0; row < kRows; ++row) {
			terrain_[row][0] = '#';
			terrain_[row][kCols - 1] = '#';
		}

		// Dividers create three aisles, connected by two open cross-aisles.
		for (int row = 1; row < 11; ++row) {
			if (row != 5 && row != 10) {
				terrain_[row][8] = '#';
				terrain_[row][16] = '#';
			}
		}

		const int shelfRows[] = {4, 7};
		const int shelfStarts[] = {2, 10, 18};
		for (int shelfRow : shelfRows) {
			for (int shelfStart : shelfStarts) {
				for (int col = shelfStart; col < shelfStart + 5; ++col) {
					terrain_[shelfRow][col] = '=';
				}
			}
		}
	}

	bool inside(const Position& position) const {
		return position.row > 0 && position.row < kRows - 1
			&& position.col > 0 && position.col < kCols - 1;
	}

	bool terrainPassable(const Position& position) const {
		if (!inside(position)) {
			return false;
		}
		const char tile = terrain_[position.row][position.col];
		return tile != '#' && tile != '=';
	}

	bool playerCanEnter(const Position& destination) const {
		if (!terrainPassable(destination)) {
			return false;
		}
		for (const Customer& customer : customers_) {
			if (!customer.isDefeated() && customer.position == destination) {
				return false;
			}
		}
		for (const Employee& employee : employees_) {
			if (employee.position == destination) {
				return false;
			}
		}
		return true;
	}

	bool customerCanEnter(const Position& destination, const Customer& moving) const {
		if (!terrainPassable(destination)) {
			return false;
		}
		for (const Customer& customer : customers_) {
			if (std::addressof(customer) != std::adressof(moving) && !customer.isDefeated()
				&& customer.position == destination) {
				return false;
			}
		}
		for (const Employee& employee : employees_) {
			if (employee.position == destination) {
				return false;
			}
		}
		return destination == player_.position()
			|| findCustomerAt(destination) == nullptr;
	}

	const Customer* findCustomerAt(const Position& position) const {
		for (const Customer& customer : customers_) {
			if (!customer.isDefeated() && customer.position == position) {
				return &customer;
			}
		}
		return nullptr;
	}

	Customer* findAdjacentCustomer() {
		for (Customer& customer : customers_) {
			if (!customer.isDefeated()
				&& distanceBetween(customer.position, player_.position()) == 1) {
				return &customer;
			}
		}
		return nullptr;
	}

	int customersRemaining() const {
		int remaining = 0;
		for (const Customer& customer : customers_) {
			if (!customer.isDefeated()) {
				++remaining;
			}
		}
		return remaining;
	}

	int puzzlesSolved() const {
		int solved = 0;
		for (const Puzzle& puzzle : puzzles_) {
			if (puzzle.solved()) {
				++solved;
			}
		}
		return solved;
	}

	bool allPuzzlesSolved() const {
		return puzzlesSolved() == static_cast<int>(puzzles_.size());
	}

	void movePlayer(int rowDelta, int colDelta) {
		const Position destination(player_.position().row + rowDelta,
			player_.position().col + colDelta);
		if (!playerCanEnter(destination)) {
			message_ = "Blocked. Shelves, walls, employees, and rivals cannot be walked through.";
			return;
		}

		player_.moveTo(destination);
		if (!medkitCollected_ && player_.position() == medkitPosition_) {
			medkitCollected_ = true;
			player_.collect("First-aid kit");
			message_ = "You collected a first-aid kit. Press I to view it or U to use it.";
		} else {
			message_ = "You move into " + areaDescription() + ".";
		}
		customerTurn();
	}

	void attack() {
		Customer* target = findAdjacentCustomer();
		if (target == nullptr) {
			message_ = "No rival is beside you. Move next to a customer before attacking.";
			return;
		}

		const string targetName = target->name;
		const int damage = player_.attack(*target);
		if (target->isDefeated()) {
			message_ = "You dealt " + to_string(damage) + " damage. "
				+ targetName + " leaves the race.";
		} else {
			message_ = "You hit " + targetName + " for " + to_string(damage)
				+ " damage. Rival health: " + to_string(target->health) + ".";
		}
		customerTurn();
	}

	void customerTurn() {
		vector<string> events;
		for (Customer& customer : customers_) {
			if (customer.isDefeated()) {
				continue;
			}

			if (distanceBetween(customer.position, player_.position()) == 1) {
				player_.takeDamage(1);
				events.push_back(customer.name + " shoved you. You lose 1 health.");
				if (player_.health() == 0) {
					lost_ = true;
					break;
				}
				continue;
			}

			const Position next = nextCustomerStep(customer);
			if (next != customer.position) {
				customer.position = next;
			}
		}

		if (!events.empty()) {
			message_ += " ";
			for (size_t index = 0; index < events.size(); ++index) {
				if (index > 0) {
					message_ += " ";
				}
				message_ += events[index];
			}
		}
		if (player_.health() == 0) {
			lost_ = true;
		}
	}

	Position nextCustomerStep(const Customer& customer) const {
		struct Node {
			Position position;
			Position firstStep;
		};

		vector<vector<bool> > visited(kRows, vector<bool>(kCols, false));
		queue<Node> pending;
		pending.push(Node{customer.position, customer.position});
		visited[customer.position.row][customer.position.col] = true;
		const Position directions[] = {
			Position(-1, 0), Position(1, 0), Position(0, -1), Position(0, 1)
		};

		while (!pending.empty()) {
			const Node current = pending.front();
			pending.pop();

			for (const Position& direction : directions) {
				const Position next(current.position.row + direction.row,
					current.position.col + direction.col);
				if (!inside(next) || visited[next.row][next.col]
					|| !customerCanEnter(next, customer)) {
					continue;
				}

				const Position firstStep = current.position == customer.position
					? next : current.firstStep;
				if (next == player_.position()) {
					return firstStep;
				}
				visited[next.row][next.col] = true;
				pending.push(Node{next, firstStep});
			}
		}
		return customer.position;
	}

	int puzzleAtPlayer() const {
		for (size_t index = 0; index < puzzles_.size(); ++index) {
			if (puzzles_[index].position() == player_.position()
				&& !puzzles_[index].solved()) {
				return static_cast<int>(index);
			}
		}
		return -1;
	}

	void interact() {
		if (player_.position() == checkoutPosition()) {
			if (!allPuzzlesSolved()) {
				message_ = "Checkout is locked. Solve all five puzzles first.";
			} else if (customersRemaining() != 0) {
				message_ = "Checkout is locked. Send every competing customer home.";
			} else {
				won_ = true;
				message_ = "The cashier scans the last copy. It is yours!";
			}
			return;
		}

		const int station = puzzleAtPlayer();
		if (station >= 0) {
			activePuzzle_ = station;
			message_ = puzzles_[station].name() + ": " + puzzles_[station].question();
			return;
		}

		for (const Employee& employee : employees_) {
			if (distanceBetween(employee.position, player_.position()) == 1) {
				message_ = employee.name + " says: \"" + employee.greeting + "\"";
				return;
			}
		}
		message_ = "Nothing to interact with here. Stand on a ? station or approach an employee.";
	}

	void submitPuzzleAnswer(char answer) {
		if (activePuzzle_ < 0 || activePuzzle_ >= static_cast<int>(puzzles_.size())) {
			return;
		}
		Puzzle& puzzle = puzzles_[activePuzzle_];
		if (puzzle.checkAnswer(answer)) {
			message_ = "Correct! " + puzzle.name() + " is solved.";
			activePuzzle_ = -1;
		} else {
			message_ = "That answer is not correct. Press H for a hint and try again.";
		}
		customerTurn();
	}

	void useFirstAidKit() {
		const int previousHealth = player_.health();
		if (!player_.useFirstAidKit()) {
			message_ = previousHealth == player_.maxHealth()
				? "Your health is already full; the first-aid kit was not used."
				: "You do not have a first-aid kit. Look for the + on the map.";
			return;
		}
		message_ = "You used a first-aid kit and restored "
			+ to_string(player_.health() - previousHealth) + " health.";
		customerTurn();
	}

	void handleInput(int input) {
		const int key = input >= 0 && input <= 255
			? toupper(static_cast<unsigned char>(input)) : input;

		if (activePuzzle_ >= 0) {
			if (key == 'A' || key == 'B' || key == 'C') {
				submitPuzzleAnswer(static_cast<char>(key));
			} else if (key == 'H') {
				message_ = "Hint: " + puzzles_[activePuzzle_].hint();
			} else if (key == 'E') {
				activePuzzle_ = -1;
				message_ = "Puzzle closed. You can return to this station later.";
			} else if (key == 'W' || input == UP_ARROW) {
				activePuzzle_ = -1;
				movePlayer(-1, 0);
			} else if (key == 'S' || input == DOWN_ARROW) {
				activePuzzle_ = -1;
				movePlayer(1, 0);
			} else if (key == 'A' || input == LEFT_ARROW) {
				activePuzzle_ = -1;
				movePlayer(0, -1);
			} else if (key == 'D' || input == RIGHT_ARROW) {
				activePuzzle_ = -1;
				movePlayer(0, 1);
			} else if (key == 'Q') {
				quit_ = true;
			} else {
				message_ = "Puzzle active: choose A, B, or C; H shows a hint.";
			}
			return;
		}

		if (input == UP_ARROW) {
			movePlayer(-1, 0);
			return;
		}
		if (input == DOWN_ARROW) {
			movePlayer(1, 0);
			return;
		}
		if (input == LEFT_ARROW) {
			movePlayer(0, -1);
			return;
		}
		if (input == RIGHT_ARROW) {
			movePlayer(0, 1);
			return;
		}

		switch (key) {
		case 'W': movePlayer(-1, 0); break;
		case 'S': movePlayer(1, 0); break;
		case 'A': movePlayer(0, -1); break;
		case 'D': movePlayer(0, 1); break;
		case 'E': interact(); break;
		case ' ': attack(); break;
		case 'I':
			showInventory_ = !showInventory_;
			message_ = showInventory_ ? "Inventory opened." : "Inventory closed.";
			break;
		case 'U': useFirstAidKit(); break;
		case 'L':
			dialogueIndex_ = (dialogueIndex_ + 1) % worldDialogue_.size();
			message_ = "You notice another detail about the store.";
			break;
		case 'H':
			message_ = "Move: WASD/arrows | Interact/answer: E, A/B/C | Attack: Space | Inventory: I | Use kit: U | Store details: L | Quit: Q";
			break;
		case 'Q': quit_ = true; break;
		default:
			message_ = "Unknown key. Press H to see the controls.";
			break;
		}
	}

	Position checkoutPosition() const {
		return Position(10, 22);
	}

	string areaDescription() const {
		const Position& position = player_.position();
		if (position.row == 5) {
			return "the cross-aisle, where the checkout line bends around the shelves";
		}
		if (position.row >= 9) {
			return "the checkout lane near the southeast counter";
		}
		if (position.col < 8) {
			return "the entrance aisle, lined with launch posters and display cases";
		}
		if (position.col < 16) {
			return "the new-release aisle, where customers compare game boxes";
		}
		return "the back aisle, where older titles and accessories are stacked";
	}

	void writeColor(char symbol, int red, int green, int blue) const {
		setcolor(red, green, blue);
		cout << symbol;
		resetcolor();
	}

	void drawTile(const Position& position) const {
		if (position == player_.position()) {
			writeColor('@', 80, 255, 100);
			return;
		}
		if (findCustomerAt(position) != nullptr) {
			writeColor('C', 255, 70, 70);
			return;
		}
		for (const Employee& employee : employees_) {
			if (employee.position == position) {
				writeColor('E', 80, 180, 255);
				return;
			}
		}
		for (const Puzzle& puzzle : puzzles_) {
			if (puzzle.position() == position) {
				writeColor(puzzle.solved() ? '!' : '?', 255, 220, 60);
				return;
			}
		}
		if (position == checkoutPosition()) {
			writeColor('$', 100, 255, 220);
			return;
		}
		if (!medkitCollected_ && position == medkitPosition_) {
			writeColor('+', 100, 255, 220);
			return;
		}

		const char tile = terrain_[position.row][position.col];
		if (tile == '#') {
			writeColor('#', 120, 120, 140);
		} else if (tile == '=') {
			writeColor('=', 80, 130, 255);
		} else {
			cout << '.';
		}
	}

	void render() const {
		clearscreen();
		movecursor(0, 0);
		cout << BOLDGREEN << "THE LAST COPY" << RESET
			<< "  |  Launch night at Vice City Games\n";
		cout << "Find the last copy of GTA 6. Explore, solve five clues, and clear the rivals.\n\n";

		for (int row = 0; row < kRows; ++row) {
			for (int col = 0; col < kCols; ++col) {
				drawTile(Position(row, col));
			}
			cout << '\n';
		}

		cout << "\n";
		cout << GREEN << "@ You  " << RED << "C Rival  " << BLUE << "= Shelf  "
			<< "E Employee  ? Puzzle  + First aid  $ Checkout" << RESET << '\n';
		cout << "Health: " << player_.health() << '/' << player_.maxHealth()
			<< "  Puzzles: " << puzzlesSolved() << "/5"
			<< "  Rivals: " << customersRemaining() << '\n';
		cout << "Area: " << areaDescription() << '\n';
		cout << "Controls: WASD/arrows move | E interact | Space attack | I inventory | U use kit | L store detail | H help | Q quit\n";

		if (showInventory_) {
			cout << "Inventory: ";
			if (player_.inventory().empty()) {
				cout << "(empty)";
			} else {
				for (size_t index = 0; index < player_.inventory().size(); ++index) {
					if (index > 0) {
						cout << ", ";
					}
					cout << player_.inventory()[index];
				}
			}
			cout << '\n';
		}

		if (activePuzzle_ >= 0) {
			const Puzzle& puzzle = puzzles_[activePuzzle_];
			cout << "Puzzle - " << puzzle.name() << ": " << puzzle.question() << '\n';
			for (size_t index = 0; index < puzzle.choices().size(); ++index) {
				cout << static_cast<char>('A' + index) << ") "
					<< puzzle.choices()[index] << "  ";
			}
			cout << "(H for hint)\n";
		}

		cout << "Store detail " << (dialogueIndex_ + 1) << "/"
			<< worldDialogue_.size() << " (press L to browse): ";
		setcolor(100, 190, 255);
		cout << worldDialogue_[dialogueIndex_];
		resetcolor();
		cout << '\n';

		cout << "Message: ";
		setcolor(won_ ? 80 : (lost_ ? 255 : 255),
			won_ ? 255 : (lost_ ? 70 : 220),
			won_ ? 120 : (lost_ ? 70 : 80));
		cout << message_;
		resetcolor();
		cout << '\n';
		cout.flush();
	}
};

int main() {
	Game game;
	game.run();
	return 0;
}
// AI-GENERATED CODE END
