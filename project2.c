/* ENGGEN131 C Project 2022 - Boulder Break */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

#define CAVE_SIZE 10

// Task One: InitialiseStory
void InitialiseStory(char* paragraph)
{
	printf("\nA crazy and depressed scientist plans to end mankind with\nthe help of a nuclear weapon. However his plans are foiled\nwhen he finds out that his accomplice a man by the name\nDaquavious Bingleton who helped him create the bomb had\nbetrayed him! and ran away with the launch codes. The\nscientist tracks down Daquavious to a large cave, consisting\nof many smaller cave systems. The scientist used this\nopportunity to steal the launch codes from Daquavious when\nhe was sleeping and trapped him within the cave by\nexcavating the entrance to the cave. However, Daquavious\nplanned ahead. He had stockpiled enough food and provisions\nto last him the length of a nuclear fallout. All of a sudden\na large explosion erupted and the cave shook under the\npressure of the explosion! Upon realization that the\nnuclear bomb had detonated. Daquavious planned to live out\nthe rest of the fallout underground... Twenty five years\npassed!and Daquavious planned on escaping from the cave.\nDuring the stay Daquavious found out that he was trapped in\na ancient Egyptian burial site and there was a abundance\nof treasure left by ancient pharaohs. Daquavious had used\nhis time wisely and had been digging large boulders\nto block the hole. However they were scattered all through\nthe cave. Daquavious knew what he had to do. Get the\ntreasureand escape the cave. But could he do it in time?\nThe explosion and the constant digging of boulders had\nweakened the structure of the cave. Daquavious had to hurry!\ntime was ticking tick tock... tick tock... tick tock.\n");
	paragraph[0] = '\0';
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
		if (cave[i][0] == -1 || cave[0][i] == -1 || cave[CAVE_SIZE - 1][i] == -1 || cave[i][CAVE_SIZE - 1] == -1) {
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



//int MakeMove(int cave[CAVE_SIZE][CAVE_SIZE], char move)
//{
	
//}


/***********************************************************/
/***********************************************************/
/******* A SIMPLE MAIN FUNCTION TO TEST YOUR PROGRESS ******/
/***********************************************************/
/***********************************************************/

/* You should add your own tests in here */
int main(void)
{
	char story[2000];
	char layout[200] = "111111111110000000011000000001100000000110000000011000000001100000000110000000011000000001E111111111";
	int cave[CAVE_SIZE][CAVE_SIZE] = {0};

	InitialiseStory(story);
	InitialiseCave(cave, layout);

	AddItem(cave, 5, 5, "boulder");
	AddItem(cave, 5, 6, "boulder");
	AddItem(cave, 5, 7, "boulder");
	AddItem(cave, 2, 2, "player");
	AddItem(cave, 2, 3, "player");

	printf("Original position:\n");
	PrintCave(cave);

	printf("First rotation:\n");
	RotateCave(cave);
	PrintCave(cave);

	printf("Second rotation:\n");
	RotateCave(cave);
	PrintCave(cave);

	printf("Third rotation:\n");
	RotateCave(cave);
	PrintCave(cave);

	printf("Fourth rotation:\n");
	RotateCave(cave);
	PrintCave(cave);

	printf("Complete? %d\n", IsBorderComplete(cave));
	printf("Unique? %d\n", IsExitUnique(cave));
	printf("Accessible? %d\n", IsExitAccessible(cave));

	return 0;
}