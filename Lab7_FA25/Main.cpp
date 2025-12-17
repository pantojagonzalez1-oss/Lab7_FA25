#include <iostream>
#include <iomanip>
#include <vector>
#include <cstdlib>
#include <ctime>

const  int SIZE = 10;
const int SHIP_COUNT = 5;
int SHIP_SIZES[SHIP_COUNT] = { 5, 4, 3, 3, 2 }; //Array used to display size of the 5 different ships


//Precontion: ships is either true or false
//Postcondition: Printing out coordinate labels
void printBoard(const std::vector<std::vector<char>>& board, bool hideShips) { // Printing the grid so player or computer can make a placement
	std::cout << "   ";
	for (int x = 0; x < SIZE; x++)
		std::cout << x << " ";
	std::cout << "\n";

	for (int y = 0; y < SIZE; y++) {
		std::cout << (y < 10 ? " " : "") << y << " ";
		for (int x = 0; x < SIZE; x++) {
			char c = board[y][x];
			if (hideShips && c == '#')
				std::cout << "~ ";
			else
				std::cout << c << " ";
		}
		std::cout << "\n";
	}
}

//Precondition: no specific values are required before calling
//Postcondition: Board will be a 10x10 grid, and each '~' is water

void initBoard(std::vector<std::vector<char>>& board) { 
	board.assign(SIZE, std::vector<char>(SIZE, '~'));
}


//Preconditions: x and y are in range between 0-9
//Postconditions: Will return true if ships isn't out of board bounds

bool canPlace(const std::vector<std::vector<char>>& board, 
	int x, int y, char orientation, int length) {
	if (orientation == 'H') {
		if (x + length > SIZE) return false;
		for (int i = 0; i < length; i++)
			if (board[y][x + i] != '~') return false;
	}
	else { 
		if (y + length > SIZE) return false;
		for (int i = 0; i < length; i++)
			if (board[y + i][x] != '~') return false;
	}
	return true;
}

//Preconditions: x, y, and orientation are validly placed
//Postcondtions: Ship will be displayed with '#' character
void placeShip(std::vector<std::vector<char>>& board, //Where ship will be placed, horizontally or vertically
	int x, int y, char orientation, int length) {
	if (orientation == 'H') {
		for (int i = 0; i < length; i++)
			board[y][x + i] = '#';
	}
	else { 
		for (int i = 0; i < length; i++)
			board[y + i][x] = '#';
	}
}

//Board has '~' around its 10x10 grid
//Postcondition: 5 ships will be placed on the grid
void placePlayerShips(std::vector<std::vector<char>>& board) { // 
	int x, y;
	char orientation;

	std::cout << "\nPlace your ships on the 10x10 grid.\n";
	std::cout << "Ship sizes: 5 (Carrier), 4 (Battleship), 3 (Cruiser), "
		"3 (Submarine), 2 (Destroyer)\n";

	for (int i = 0; i < SHIP_COUNT; i++) {
		int length = SHIP_SIZES[i];

		while (true) {
			std::cout << "Place ship of length " << length
				<< " (x y orientation H/V): ";
			std::cin >> x >> y >> orientation;

			if (!std::cin) {
				std::cin.clear();
				std::cin.ignore(10000, '\n');
				std::cout << "Invalid input. Try again.\n";
				continue;
			}

			if (orientation == 'h') orientation = 'H';
			if (orientation == 'v') orientation = 'V';

			if (x >= 0 && x < SIZE &&
				y >= 0 && y < SIZE &&
				(orientation == 'H' || orientation == 'V') &&
				canPlace(board, x, y, orientation, length)) {

				placeShip(board, x, y, orientation, length);
				printBoard(board, false);
				break;
			}

			std::cout << "Invalid placement. Try again.\n";
		}
	}
}


void placeComputerShips(std::vector<std::vector<char>>& board) { //Computer will be placing random ships and ships cannot overlap or go overboard
	int x, y;
	char orientation;

	for (int i = 0; i < SHIP_COUNT; i++) {
		int length = SHIP_SIZES[i];

		while (true) {
			x = rand() % SIZE;
			y = rand() % SIZE;
			orientation = (rand() % 2 == 0 ? 'H' : 'V');

			if (canPlace(board, x, y, orientation, length)) {
				placeShip(board, x, y, orientation, length);
				break;
			}
		}
	}
}


bool allShipsSunk(const std::vector<std::vector<char>>& board) {
	for (int y = 0; y < SIZE; y++)
		for (int x = 0; x < SIZE; x++)
			if (board[y][x] == '#')
				return false;
	return true;
}

bool computerTurn(std::vector<std::vector<char>>& playerShips, std::vector<std::vector<char>>& compShots) {
	int x, y;
	while (true) {
		x = rand() % SIZE;
		y = rand() % SIZE;

		if (compShots[y][x] == 'H') break;
	}

	std::cout << "Computer fires at " << x << ", " << y << "..." << std::endl;

	if (playerShips[y][x] == '#') {
		std::cout << "Your ships was HIT!" << std::endl;
		compShots[y][x] = 'X';
		playerShips[y][x] = 'X';
		return true;
	}
	else {
		std::cout << "Computer missed. " << std::endl;
		compShots[y][x] = 'O';
		return false;
	}
}

//Postconditions: If a ship is hit the message of H will be displayed and missed is M
void playerFire(std::vector<std::vector<char>>& compShips,
	std::vector<std::vector<char>>& playerShots) {

	int x, y;

	std::cout << "\nYour guess grid:\n";
	printBoard(playerShots, false);

	while (true) {
		std::cout << "Enter coordinates to fire (x y): ";
		std::cin >> x >> y;

		if (!std::cin) {
			std::cin.clear();
			std::cin.ignore(10000, '\n');
			std::cout << "Invalid input. Try again.\n";
			continue;
		}

		if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
			std::cout << "Invalid coordinates. Try again.\n";
			continue;
		}

		if (playerShots[y][x] != '~') {
			std::cout << "You already fired there. Choose another.\n";
			continue;
		}

		
		if (compShips[y][x] == '#') {
			std::cout << "HIT!\n";
			compShips[y][x] = 'H';
			playerShots[y][x] = 'H';
		}
		else {
			std::cout << "MISS.\n";
			playerShots[y][x] = 'M';
		}
		break;
	}
}

//Will choose random places to hit ships or will miss them

void computerFire(std::vector<std::vector<char>>& playerShips,
	std::vector<std::vector<char>>& compShots) {

	int x, y;

	
	while (true) {
		x = rand() % SIZE;
		y = rand() % SIZE;
		if (compShots[y][x] == '~')
			break;
	}

	std::cout << "\nComputer fires at (" << x << ", " << y << ")...\n";

	if (playerShips[y][x] == '#') {
		std::cout << "Computer HIT your ship!\n";
		playerShips[y][x] = 'H';
		compShots[y][x] = 'H';
	}
	else {
		std::cout << "Computer MISSED.\n";
		compShots[y][x] = 'M';
	}

	std::cout << "\nYour ship grid after computer's turn:\n";
	printBoard(playerShips, false);
	std::cout << "\nComputer's hit/miss grid:\n";
	printBoard(compShots, false);
}
int main() {

	std::srand(static_cast<unsigned int>(std::time(nullptr)));

	int wins = 0, losses = 0; //amount of losses or wins
	char playAgain = 'Y';

	while (playAgain == 'Y' || playAgain == 'y') { //player plays again if they put yes
		std::vector<std::vector<char>> userShips, userShots;
		std::vector<std::vector<char>> compShips, compShots;

		initBoard(userShips);
		initBoard(userShots);
		initBoard(compShips);
		initBoard(compShots);

		std::cout << "\n=== SETUP: PLACE YOUR SHIPS ===\n";
		printBoard(userShips, false);
		placePlayerShips(userShips);

		placeComputerShips(compShips);

		bool gameOver = false;

		while (!gameOver) { // will be happening if no one has lost all ships yet
			std::cout << "\n=== YOUR TURN MENU ===\n";
			std::cout << "1. Fire\n";
			std::cout << "2. View your ship grid\n";
			std::cout << "3. Surrender\n";
			std::cout << "Choose an option: ";

			int choice;
			std::cin >> choice;

			if (!std::cin) {
				std::cin.clear();
				std::cin.ignore(10000, '\n'); //basically the amount of retries a player gets, obviously this wouldn't take the player this amount of guesses
				std::cout << "Invalid input.\n";
				continue;
			}

			if (choice == 2) {
				std::cout << "\nYour ship grid:\n";
				printBoard(userShips, false);
				continue;
			}
			else if (choice == 3) { //player surrenders automatic losing 
				std::cout << "You surrendered. You lose this game.\n";
				losses++;
				gameOver = true;
				break;
			}
			else if (choice != 1) {
				std::cout << "Invalid choice.\n";
				continue;
			}
			
			playerFire(compShips, userShots);

			if (allShipsSunk(compShips)) { //What displays if player hits all opponent ships
				std::cout << "\nYou destroyed the enemy fleet. YOU WIN!\n";
				wins++;
				gameOver = true;
				break;
			}

			computerFire(userShips, compShots);

			if (allShipsSunk(userShips)) { //If all of players ships have been hit they lose displaying this next message
				std::cout << "\nYour fleet has been destroyed. YOU LOSE.\n";
				losses++;
				gameOver = true;
				break;
			}
		}

		std::cout << "\nWins: " << wins << " | Losses: " << losses << "\n";
		std::cout << "Play again? (Y/N): ";
		std::cin >> playAgain;
	}

	std::cout << "\nThanks for playing Battleship!\n"; //End of game 

	return 0;
}