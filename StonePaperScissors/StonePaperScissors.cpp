#include <iostream>
#include <cstdlib>
#include <string>
#include <cctype>
#include <ctime>

using namespace std;

enum enGameChoice { Stone = 1, Paper = 2, Scissors = 3 };
enum enWinner { Player = 1, Computer = 2, Draw = 3 };

const enGameChoice FIRST_CHOICE = enGameChoice::Stone;
const enGameChoice LAST_CHOICE = enGameChoice::Scissors;
const short MIN_ROUND = 1;
const short MAX_ROUND = 10;

struct stRoundInformation {
	short roundNumber = 0;
	enGameChoice player1Choice;
	enGameChoice computerChoice;
	enWinner winnerRound;
	string winnerName_Round;
	string player1ChoiceName;
	string computerChoiceName;
};

struct stGameResults {
	short gameRounds = 0;
	short player1WinTimes = 0;
	short computerWinTimes = 0;
	short drawTimes = 0;
	enWinner winnerGame;
	string winnerName_Game;
};

int $random$Number$Range$(int MIN, int MAX) {
	int $random$Number$ = rand() % (MAX - MIN + 1) + MIN;
	return $random$Number$;
}

short readHowManyRounds() {
	short gameRound = 0;
	do {
		cout << "How many rounds you want to play (" << MIN_ROUND << "-" << MAX_ROUND << ")? ";
		cin >> gameRound;
		if (gameRound < MIN_ROUND || gameRound > MAX_ROUND) {
			cout << "\nInValid Round! The rounds of game must be between " << MIN_ROUND << " and " << MAX_ROUND << endl;
		}
	} while (gameRound < MIN_ROUND || gameRound > MAX_ROUND);
	return gameRound;
}

short readChoice() {
	short choice = 0;
	cin >> choice;
	return choice;
}

string Tabs(short numberOfTabs) {
	string tab = "";
	for (int counter = 1; counter < numberOfTabs; counter++) {
		tab = tab + "\t";
		cout << tab;
	}
	return tab;
}

char readYes_No() {
	char answer = 'Y';
	do {
		cout << "Do you want to play again? (y/n): ";
		cin >> answer;
		answer = tolower(answer);
		if (answer != 'y' && answer != 'n') {
			cout << "\nInValid Answer! Please enter 'y' OR 'n' " << endl;
		}
	} while (answer != 'y' && answer != 'n');
	return answer;
}

enGameChoice getPlayer1Choice() {
	short choice = 1;
	do {
		cout << "\nYour Choice: [1]:Stone, [2]:Paper, [3]:Scissors? ";
		choice = readChoice();
		if (choice < FIRST_CHOICE || choice > LAST_CHOICE) {
			cout << "\nInValid Choice! Please choose from " << FIRST_CHOICE << " to " << LAST_CHOICE << endl;
		}
	} while (choice < FIRST_CHOICE || choice > LAST_CHOICE);
	return static_cast <enGameChoice> (choice);
}

enGameChoice getComputerChoice() {
	return static_cast <enGameChoice> ($random$Number$Range$(1, 3));
}

string getNameChoice(enGameChoice choice) {
	string arrNameChoice[3] = { "Stone", "Paper", "Scissors" };
	return arrNameChoice[choice - 1];
}

string getWinnerName(enWinner winner) {
	string arrWinnerName[3] = { "Player1", "Computer", "No Winner" };
	return arrWinnerName[winner - 1];
}

enWinner whoWonTheRound(stRoundInformation roundInfo) {
	if (roundInfo.player1Choice == roundInfo.computerChoice) {
		return enWinner::Draw;
	}
	switch (roundInfo.player1Choice) {
	case enGameChoice::Stone:
		if (roundInfo.computerChoice == enGameChoice::Paper) {
			return enWinner::Computer;
		}
		break;
	case enGameChoice::Paper:
		if (roundInfo.computerChoice == enGameChoice::Scissors) {
			return enWinner::Computer;
		}
		break;
	case enGameChoice::Scissors:
		if (roundInfo.computerChoice == enGameChoice::Stone) {
			return enWinner::Computer;
		}
		break;
	}
	return enWinner::Player;
}

enWinner whoWonTheGame(short player1WinTimes, short computerWinTimes) {
	if (player1WinTimes > computerWinTimes) {
		return enWinner::Player;
	}
	else if (computerWinTimes > player1WinTimes) {
		return enWinner::Computer;
	}
	else {
		return enWinner::Draw;
	}
}

stGameResults fillGameResults(short howManyRounds, short player1WinTimes, short computerWinTimes, short drawTimes) {
	stGameResults Game;
	Game.gameRounds = howManyRounds;
	Game.player1WinTimes = player1WinTimes;
	Game.computerWinTimes = computerWinTimes;
	Game.drawTimes = drawTimes;
	Game.winnerGame = whoWonTheGame(player1WinTimes, computerWinTimes);
	Game.winnerName_Game = getWinnerName(Game.winnerGame);
	return Game;
}

void setWinnerScreenColor(enWinner winnerScreenColor) {
	switch (winnerScreenColor) {
	case enWinner::Player:
		system("color 2F");
		break;
	case enWinner::Computer:
		system("color 4F");
		cout << "\a";
		break;
	case enWinner::Draw:
		system("color 6F");
		break;
	}
}

void showRoundResults(stRoundInformation roundInfo) {
	cout << "\n_______________ Round[" << roundInfo.roundNumber << "] _______________\n";
	cout << "Player1 Choice : " << roundInfo.player1ChoiceName << endl;
	cout << "Computer Choice: " << roundInfo.computerChoiceName << endl;
	cout << "Winner Round   : " << roundInfo.winnerName_Round << endl;
	cout << "________________________________________\n\n";
	setWinnerScreenColor(roundInfo.winnerRound);
}

void rsetScreen() {
	system("cls");
	system("color 0F");
}

void showGameOverScreen() {
	cout << Tabs(2) << "__________________________________________________________\n\n";
	cout << Tabs(2) << "                 +++ G a m e O v e r +++\n";
	cout << Tabs(2) << "__________________________________________________________\n\n";
}

void showFinalGameResults(stGameResults Game) {
	cout << Tabs(2) << "_____________________ [Game Results] _____________________\n";
	cout << Tabs(2) << "Game Rounds        :" << Game.gameRounds << endl;
	cout << Tabs(2) << "Player1 Win Times  :" << Game.player1WinTimes << endl;
	cout << Tabs(2) << "Computer Win Times :" << Game.computerWinTimes << endl;
	cout << Tabs(2) << "Draw Times         :" << Game.drawTimes << endl;
	cout << Tabs(2) << "Final Winner       :" << Game.winnerName_Game << endl;
	cout << Tabs(2) << "__________________________________________________________\n\n";
	setWinnerScreenColor(Game.winnerGame);
}

stGameResults playGame(short howManyRounds) {
	stRoundInformation Round;
	short player1WinTimes = 0, computerWinTimes = 0, drawTimes = 0;
	for (short gameRound = 1; gameRound <= howManyRounds; gameRound++) {
		cout << "\nRound [" << gameRound << "] begins: \n";
		Round.roundNumber = gameRound;
		Round.player1Choice = getPlayer1Choice();
		Round.computerChoice = getComputerChoice();
		Round.player1ChoiceName = getNameChoice(Round.player1Choice);
		Round.computerChoiceName = getNameChoice(Round.computerChoice);
		Round.winnerRound = whoWonTheRound(Round);
		Round.winnerName_Round = getWinnerName(Round.winnerRound);

		showRoundResults(Round);

		if (Round.winnerRound == enWinner::Player) {
			player1WinTimes++;
		}
		else if (Round.winnerRound == enWinner::Computer) {
			computerWinTimes++;
		}
		else {
			drawTimes++;
		}
	}
	return fillGameResults(howManyRounds, player1WinTimes, computerWinTimes, drawTimes);
}

void startGame() {
	char playAgain = 'Y';
	do {
		rsetScreen();
		stGameResults Game = playGame(readHowManyRounds());
		showGameOverScreen();
		showFinalGameResults(Game);
		cout << endl << Tabs(3);
		playAgain = readYes_No();
	} while (playAgain == 'y');
	if (playAgain == 'n')
		cout << endl << "Thank you for playing!" << endl;
}



int main() {
	srand((unsigned)time(NULL));
	startGame();


	return 0;
}
