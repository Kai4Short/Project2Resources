/* ENGGEN131 C Project 2022 - Boulder Break */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define CAVE_SIZE 10

/***********************************************************/
/***********************************************************/
/******* ADD THE REQUIRED FUNCTIONS BELOW THIS POINT *******/
/***********************************************************/
/***********************************************************/

// Task One: InitialiseStory
void InitialiseStory(char* paragraph)
{
  char temp[2000] = "A crazy and depressed scientist plans to end mankind with\nthe help of a nuclear weapon. However his plans are foiled\nwhen he finds out that his accomplice a man by the name\nDaquavious Bingleton who helped him create the bomb had\nbetrayed him! and ran away with the launch codes. The\nscientist tracks down Daquavious to a large cave, consisting\nof many smaller cave systems. The scientist used this\nopportunity to steal the launch codes from Daquavious when\nhe was sleeping and trapped him within the cave by\nexcavating the entrance to the cave. However, Daquavious\nplanned ahead. He had stockpiled enough food and provisions\nto last him the length of a nuclear fallout. All of a sudden\na large explosion erupted and the cave shook under the\npressure of the explosion! Upon realization that the\nnuclear bomb had detonated. Daquavious planned to live out\nthe rest of the fallout underground... Twenty five years\npassed! and Daquavious planned on escaping from the cave.\nDuring the stay Daquavious found out that he was trapped in\na ancient Egyptian burial site and there was a abundance\nof treasure left by ancient pharaohs. Daquavious had used\nhis time wisely and had been digging large boulders\nto block the hole. However they were scattered throughout\nthe cave. Daquavious knew what he had to do. Get the\ntreasure and escape the cave. But could he do it in time?\nThe explosion and the constant digging of boulders had\nweakened the structure of the cave. Daquavious had to hurry!\ntime was ticking tick tock... tick tock... tick tock.";
  strcpy(paragraph, temp);
}

// Task Two: PrintCave
void PrintCave(int cave[CAVE_SIZE][CAVE_SIZE])
{
	for (int i = 0; i < CAVE_SIZE; i++) {
		for (int j = 0; j < CAVE_SIZE; j++) {
			if (cave[i][j] == 1) {
				printf("#");
			}
			else if ((cave[i][j] == -1) || (cave[i][j] == 0)) {
				printf(" ");
			}
			else if (cave[i][j] == 'X') {
				printf("X");
			}
			else if (cave[i][j] == '*') {
				printf("*");
			}
			else if (cave[i][j] == 'O') {
				printf("O");
			}
			else if (cave[i][j] == '+') {
				printf("+");
			}
		}
		printf("\n");
	}
}

// Task Three: InitialiseCave
void InitialiseCave(int cave[CAVE_SIZE][CAVE_SIZE], char* layout)
{
	int count = 0;

	for (int i = 0; i < CAVE_SIZE; i++) {
		for (int j = 0; j < CAVE_SIZE; j++) {
			if (layout[count] == '1') {
				cave[i][j] = 1;
				count++;
			}
			else if (layout[count] == '0') {
				cave[i][j] = 0;
				count++;
			}
			else if (layout[count] == 'E') {
				cave[i][j] = -1;
				count++;
			}
		}
	}
}


int IsBorderComplete(int cave[CAVE_SIZE][CAVE_SIZE])
{
	int count = 0;

	for (int i = 0; i < CAVE_SIZE; i++) {
		if ((cave[i][0] != -1) && (cave[i][0] != 1)) {
			count++;
		}
		else if ((cave[0][i] != -1) && (cave[0][i] != 1)) {
			count++;
		}
		else if ((cave[i][CAVE_SIZE - 1] != -1) && (cave[i][CAVE_SIZE - 1] != 1)) {
			count++;
		}
		else if ((cave[CAVE_SIZE - 1][i] != -1) && (cave[CAVE_SIZE - 1][i] != 1)) {
			count++;
		}
	}

	if (count == 0) {
		return 1;
	}
	else {
		return 0;
	}
}

int IsExitUnique(int cave[CAVE_SIZE][CAVE_SIZE])
{
	int count = 0;

	for (int i = 0; i < CAVE_SIZE; i++) {
		for (int j = 0; j < CAVE_SIZE; j++) {
			if (cave[i][j] == -1) {
				count++;
			}
		}
	}
	if (count == 1) {
		return 1;
	}
	else {
		return 0;
	}
}

int IsExitAccessible(int cave[CAVE_SIZE][CAVE_SIZE])
{
	int count = 0;

	for (int i = 1; i < CAVE_SIZE - 1; i++) {
		if (cave[i][0] == -1 || cave[0][i] == -1 || cave[CAVE_SIZE - 1][i] == -1 || cave[i][CAVE_SIZE] == -1) {
			count++;
		}
	}

	if (count >= 1) {
		return 1;
	}
	else {
		return 0;
	}
}

void AddItem(int cave[CAVE_SIZE][CAVE_SIZE], int row, int col, char* element)
{
	int count = 0;

	if ((row > CAVE_SIZE) || (col > CAVE_SIZE)) {
		return;
	}

	for (int i = 1; i < CAVE_SIZE - 1; i++) {
		for (int j = 1; j < CAVE_SIZE - 1; j++) {
			if (cave[i][j] == 'X') {
				count++;
			}
		}
	}

	if (cave[row][col] == 0) {
		if ((strcmp(element, "player") == 0) && (count < 1)) {
			cave[row][col] = 'X';
		}
		else if (strcmp(element, "boulder") == 0) {
			cave[row][col] = 'O';
		}
		else if (strcmp(element, "hole") == 0) {
			cave[row][col] = '*';
		}
		else if (strcmp(element, "treasure") == 0) {
			cave[row][col] = '+';
		}
	}
}

void RotateCave(int cave[CAVE_SIZE][CAVE_SIZE])
{
	int temp[CAVE_SIZE * CAVE_SIZE];
	int counter = 0;
	int count = 0;

	for (int i = 0; i < CAVE_SIZE; i++) {
		for (int j = CAVE_SIZE - 1; j >= 0; j--) {
			temp[counter] = cave[j][i];
			counter++;
		}
	}

	for (int i = 0; i < CAVE_SIZE; i++) {
		for (int j = 0; j < CAVE_SIZE; j++) {
			cave[i][j] = temp[count];
			count++;
		}
	}
}


int MakeMove(int cave[CAVE_SIZE][CAVE_SIZE], char move)
{
	int playerrow, playercol;

	if (move == 'a') {
		RotateCave(cave);
	}
	else if (move == 's') {
		RotateCave(cave); RotateCave(cave);
	}
	else if (move == 'd') {
		RotateCave(cave); RotateCave(cave); RotateCave(cave);
	}

	for (int i = 0; i < CAVE_SIZE; i++) {
		for (int j = 0; j < CAVE_SIZE; j++) {
			if (cave[i][j] == 'X') {
				playerrow = i;
				playercol = j;
			}
		}
	}

	int count = 1;
	int i = 2;

	if ((move == 'w' || move == 'a' || move == 's' || move == 'd') && cave[playerrow - 1][playercol] != 1) {
		if (cave[playerrow - 1][playercol] == 'O') {
			while (cave[playerrow - i][playercol] == 0 || cave[playerrow - i][playercol] == '*') {
				if (cave[playerrow - i][playercol] == '*') {
					cave[playerrow - i][playercol] = 0;
					cave[playerrow - count][playercol] = 0;
					count++;
					i++;
				}
				else {
					cave[playerrow - i][playercol] = 'O';
					cave[playerrow - count][playercol] = 0;
					count++;
					i++;
				}
			}
		}
		else if (cave[playerrow - 1][playercol] == 0 || cave[playerrow - 1][playercol] == '+') {
			cave[playerrow][playercol] = 0;
			cave[playerrow - 1][playercol] = 'X';
		}
		else if (cave[playerrow - 1][playercol] == '*') {
			cave[playerrow][playercol] = 0;
			if (move == 'a') {
				RotateCave(cave); RotateCave(cave); RotateCave(cave);
			}
			else if (move == 's') {
				RotateCave(cave); RotateCave(cave);
			}
			else if (move == 'd') {
				RotateCave(cave);
			}
			return 1;
		}
		else if (cave[playerrow - 1][playercol] == -1) {
			cave[playerrow][playercol] = 0;
			cave[playerrow - 1][playercol] = 'X';
			if (move == 'a') {
				RotateCave(cave); RotateCave(cave); RotateCave(cave);
			}
			else if (move == 's') {
				RotateCave(cave); RotateCave(cave);
			}
			else if (move == 'd') {
				RotateCave(cave);
			}
			return 2;
		}
	}

	if (move == 'a') {
		RotateCave(cave); RotateCave(cave); RotateCave(cave);
	}
	else if (move == 's') {
		RotateCave(cave); RotateCave(cave);
	}
	else if (move == 'd') {
		RotateCave(cave);
	}
	return 0;
}

/***********************************************************/
/***********************************************************/
/********* DO NOT MODIFY ANY CODE BELOW THIS POINT *********/
/***********************************************************/
/***********************************************************/

/* GetMove() returns the entered character. Invalid characters ignored */
char GetMove(void)
{
	char move;
	printf("\nEnter move: ");
	scanf("%c", &move);
	// Ignore any characters that are invalid
	while ((move != 'w') && (move != 'a') && (move != 's') && (move != 'd')) {
		scanf("%c", &move);
	}
	return move;
}

/* The Boulder Break simulation */
int main(void)
{
	char story[2000];
	char layout[200] = "1111111E11111000000110000000011000011111100000111110000001111000000001111000000110000000011111111111";
	int cave[CAVE_SIZE][CAVE_SIZE] = { 0 };
	int gameOver = 0;

	InitialiseStory(story);
	InitialiseCave(cave, layout);
	AddItem(cave, 7, 8, "player");
	AddItem(cave, 3, 1, "hole");
	AddItem(cave, 3, 2, "hole");
	AddItem(cave, 3, 3, "hole");
	AddItem(cave, 3, 4, "hole");
	AddItem(cave, 7, 6, "boulder");
	AddItem(cave, 2, 2, "treasure");
	AddItem(cave, 1, 6, "treasure");

	printf("ENGGEN131 - C Project 2022\n");
	printf("                          ... presents ...\n");
	printf("______   _____  _     _        ______  _______  ______\n");
	printf("|_____] |     | |     | |      |     \\ |______ |_____/\n");
	printf("|_____] |_____| |_____| |_____ |_____/ |______ |    \\_\n");
	printf("______   ______ _______ _______ _     _\n");
	printf("|_____] |_____/ |______ |__	___| |____/ \n");
	printf("|_____] |    \\_ |______ |     | |    \\_\n");
	printf("\n");
	printf("%s\n", story);
	printf("\nMove the player (X) using the keys 'w', 'a', 's', 'd'\n");
	printf("Good luck!\n\n\n");

	/* Main game loop */
	PrintCave(cave);
	while (!gameOver) {
		gameOver = MakeMove(cave, GetMove());
		PrintCave(cave);
		if (gameOver == 1) {
			printf("\n\nGAME OVER!! \nYou died!\n\n");
		} else if (gameOver == 2) {
			printf("\n\nCONGRATULATIONS!! \nYou escaped!\n\n");
		}
	}

	return 0;
}