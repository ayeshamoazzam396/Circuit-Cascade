#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <climits>
using namespace std;

const int ROWS = 8;
const int COLS = 8;
const int CELLS = ROWS * COLS;
const int STRAIGHT = 0;
const int CORNER = 1;
const int TEE = 2;
const int CROSS = 3;
const int SOURCE = 4;
const int BATTERY = 5;
const int TILE_TYPES = 6;
const char TILE_CODE[TILE_TYPES] = { 'I', 'L', 'T', 'X', 'S', 'B' };

const int DIRS = 4;
const int UP = 0, RIGHT = 1, DOWN = 2, LEFT = 3;

const int ROW_STEP[DIRS] = { -1, 0, 1, 0 };
const int COL_STEP[DIRS] = { 0, 1, 0, -1 };
const char DIR_LETTER[DIRS] = { 'U', 'R', 'D', 'L' };

const bool BASE_OPEN[TILE_TYPES][DIRS] = {
    { true, false, true, false },
    { true, true, false, false },
    { true, true, true, false },
    { true, true, true, true },
    { true, true, true, true },
    { true, true, true, true }
};

const int GEN_WEIGHT[4] = { 30, 35, 25, 10 };

const int MAX_STAGES = 10;
const int MAX_MULTIPLIER = 3;
const int POINTS_PER_TILE = 10;
const int POINTS_BATTERY = 100;
const int BONUS_PER_MOVE = 10;
const int START_TRIES = 500;

const int LEVELS = 3;

const char LEVEL_NAME[LEVELS][20] = {
    "First Spark", "Twin Cells", "Power Grid"
};

const int LEVEL_MOVES[LEVELS] = { 25, 22, 20 };
const int LEVEL_TARGET[LEVELS] = { 400, 1000, 1800 };
const int LEVEL_HINTS[LEVELS] = { 3, 3, 2 };

const char LEVEL_LAYOUT[LEVELS][ROWS][COLS + 1] = {
    { "????????", "????????", "????????", "S??????B",
      "????????", "????????", "????????", "????????" },

    { "???????B", "????????", "????????", "????????",
      "S???????", "????????", "????????", "???????B" },

    { "B??????B", "????????", "????????", "???S????",
      "????????", "????????", "????????", "???B????" }
};

const int MAX_SCORES = 5;
const int NAME_SIZE = 21;
const int LINE_SIZE = 200;
const int MAX_TOKENS = 6;
const int TOKEN_SIZE = 20;

const int DEV_TEST = 0;

const char TEST_BOARD[4][ROWS][2 * COLS + 1] = {
    {
        "I0I2I2L1T0T1L3X2",
        "T3L2I0L3L3L1T1L1",
        "I1L1I2T1L3X2T2L3",
        "S0I1I1I0I1I1I1B0",
        "L1L1T2X3L2X3L1L2",
        "T0L0I0I0L1T0X1L1",
        "I0L0I2L1L0I0I0I0",
        "L2I1X1T0L0L1I0L0"
    },
    {
        "I0I2I2L1T0T1L3X2",
        "T3L2I0L3L3L1T1L1",
        "I1L1I2I1L3X2T2L3",
        "S0I1I1I0I1I1I1B0",
        "L1L1T2X3L2X3L1L2",
        "T0L0I0I0L1T0X1L1",
        "I0L0I2L1L0I0I0I0",
        "L2I1X1T0L0L1I0L0"
    },
    {
        "L3T3L3L3I1L3B0L1",
        "I3X3T1X3L1I2I0X3",
        "I3X3L0I1L3I1I0L3",
        "S0I1I1I0I1I1T2T3",
        "I3T1T3L0L1T2I0X1",
        "I1L0T3L2T0I1I0I0",
        "I1L2L1T0I2I3I0X1",
        "T1T1I0T3L2I0B0L1"
    },
    {
        "T0L3T0I3L2T1I3B0",
        "L2I3I2L3L2L1T2T2",
        "I3X1L3I0L1I2T2X1",
        "L3L3I2L1I3L0I3L0",
        "S0I1L1T1I0L1I2L3",
        "L1T2I0I2L2I1X1L2",
        "L3I1L3L2L0L3L1L3",
        "T1X2T3T3I1L3L1L2"
    }
};

const char HIGHSCORE_FILE[] = "highscores.txt";

const int LEVEL_PLAYING = 0;
const int LEVEL_WON = 1;
const int LEVEL_LOST = 2;
const int LEVEL_QUIT = 3;

const int CMD_NONE = 0;
const int CMD_MOVE = 1;
const int CMD_QUIT = 2;

const int HINT_ROTATE = 0;
const int HINT_SWAP_RIGHT = 1;
const int HINT_SWAP_DOWN = 2;
const int HINT_CANDIDATES = 3;

bool readLine(char line[]);
void trimSpaces(char text[]);
int splitTokens(const char line[], char tokens[][TOKEN_SIZE]);
void toUpperText(char text[]);
bool parseInt(const char text[], int& value);
bool isValidName(const char name[]);
bool readPlayerName(char name[]);
int readMenuChoice(int low, int high);
int parseDirection(const char token[]);
void appendInt(char text[], int value);

bool isInside(int r, int c);
bool isFixed(int tileType);
bool opensToward(int tileType, int tileRot, int dir);
bool isConnected(const int type[][COLS], const int rot[][COLS], int r, int c, int dir);
void randomTile(int& tileType, int& tileRot);
void copyBoard(const int srcType[][COLS], const int srcRot[][COLS],
    int dstType[][COLS], int dstRot[][COLS]);
void loadTestBoard(int testIndex, int type[][COLS], int rot[][COLS]);
void startLevel(int level, int type[][COLS], int rot[][COLS]);
int findNetwork(const int type[][COLS], const int rot[][COLS],
    bool powered[][COLS], int& batteries);

bool sameShape(const int type[][COLS], const int rot[][COLS], int r1, int c1, int r2, int c2);
bool checkRotate(const int type[][COLS], int r, int c, char message[]);
bool checkSwap(const int type[][COLS], const int rot[][COLS], int r, int c, int dir, char message[]);
void doRotate(int rot[][COLS], int r, int c);
void doSwap(int type[][COLS], int rot[][COLS], int r, int c, int dir);
void replacePoweredTiles(int type[][COLS], int rot[][COLS], const bool powered[][COLS]);
int stageMultiplier(int stage);
void showStage(int stage, int tiles, int batteries, int multiplier, int points, int score);
int resolveCascades(int type[][COLS], int rot[][COLS], bool powered[][COLS],
    int& poweredTiles, int& batteries, int& score);
bool tryCandidate(const int type[][COLS], const int rot[][COLS], int r, int c,
    int candidate, int& tiles, int& batteries);
void buildHintMessage(bool circuit, int candidate, int r, int c, int tiles, char message[]);
bool findHint(const int type[][COLS], const int rot[][COLS], int currentTiles, char message[]);

void showBanner();
void showMainMenu();
void showLevelMenu();
void showLevelIntro(int level);
void buildCell(int tileType, int tileRot, bool isPowered, char cell[][5]);
void printColoured(char symbol, int tileType, bool isPowered);
void displayBoard(const int type[][COLS], const int rot[][COLS], const bool powered[][COLS]);
void displayScreen(int level, const char name[], int movesLeft, int score, int target,
    int hintsLeft, int stages, const int type[][COLS],
    const int rot[][COLS], const bool powered[][COLS]);
void showHelp();
void showHowToPlay();
void showLevelWon(const char name[], int level, int stages, int movesLeft, int bonus, int score);
void showLevelLost(int level, int score, int target);

bool addHighScore(char names[][NAME_SIZE], int scores[], int levels[], int& count,
    const char name[], int score, int level);
void showHighScores(const char names[][NAME_SIZE], const int scores[],
    const int levels[], int count);
bool readFileLine(ifstream& in, char line[]);
bool readScoreEntries(ifstream& in, char names[][NAME_SIZE], int scores[],
    int levels[], int& count);
bool loadHighScores(char names[][NAME_SIZE], int scores[], int levels[], int& count);
bool saveHighScores(const char names[][NAME_SIZE], const int scores[],
    const int levels[], int count);

bool confirmQuit();
void handleHint(int count, const int type[][COLS], const int rot[][COLS],
    int poweredTiles, int& hintsLeft);
int handleRotate(const char tokens[][TOKEN_SIZE], int count, const int type[][COLS], int rot[][COLS]);
int handleSwap(const char tokens[][TOKEN_SIZE], int count, int type[][COLS], int rot[][COLS]);
int handleCommand(const char line[], int type[][COLS], int rot[][COLS],
    int poweredTiles, int& hintsLeft);
int playMove(int type[][COLS], int rot[][COLS], bool powered[][COLS],
    int& poweredTiles, int& batteries, int movesLeft, int& score);
int checkLevelEnd(const char name[], int level, int movesLeft, int& score,
    int target, int stages);
int playLevel(int level, const char name[], int& finalScore);
void recordScore(const char name[], int level, int score, char names[][NAME_SIZE],
    int scores[], int levels[], int& count);
void levelMenu(const char name[], char names[][NAME_SIZE], int scores[],
    int levels[], int& count);

// Purpose: Runs the game: loads scores, reads the player name and controls the main menu.
// Parameters: None
// Returns: The game exit status (0).
int main()
{
    char playerName[NAME_SIZE];
    char highNames[MAX_SCORES][NAME_SIZE];
    int highScores[MAX_SCORES];
    int highLevels[MAX_SCORES];
    int highCount = 0;
    int choice = -1;

    srand((unsigned)time(0));

    showBanner();
    loadHighScores(highNames, highScores, highLevels, highCount);

    if (!readPlayerName(playerName))
        return 0;

    while (choice != 0)
    {
        showMainMenu();
        choice = readMenuChoice(0, 3);

        if (choice == 1)
            levelMenu(playerName, highNames, highScores, highLevels, highCount);
        else if (choice == 2)
            showHowToPlay();
        else if (choice == 3)
            showHighScores(highNames, highScores, highLevels, highCount);
    }

    cout << endl;
    cout << "Thank you for playing Circuit Cascade!" << endl;
    return 0;
}

// Purpose: Reads one input line and reports whether input was read successfully.
// Parameters: char line[]
// Returns: bool value as described by the function's purpose.
bool readLine(char line[])
{
    cin.getline(line, LINE_SIZE);

    if (cin.fail() && !cin.eof())
    {
        cin.clear();
        cin.ignore(10000, '\n');
        return true;
    }

    return !cin.fail();
}

// Purpose: Removes spaces from the beginning and end of a character array.
// Parameters: char text[]
// Returns: No return value.
void trimSpaces(char text[])
{
    int length = (int)strlen(text);
    int start = 0;
    int end = length - 1;

    while (start < length && text[start] == ' ')
        start++;

    while (end >= start && text[end] == ' ')
        end--;

    int newLength = end - start + 1;

    for (int i = 0; i < newLength; i++)
        text[i] = text[start + i];

    text[newLength] = '\0';
}

// Purpose: Splits an input line into words and returns the number of tokens, or -1 if invalid.
// Parameters: const char line[], char tokens[][TOKEN_SIZE]
// Returns: int value as described by the function's purpose.
int splitTokens(const char line[], char tokens[][TOKEN_SIZE])
{
    int count = 0;
    int pos = 0;
    bool invalid = false;

    while (line[pos] != '\0')
    {
        while (line[pos] == ' ')
            pos++;

        if (line[pos] == '\0')
            break;

        if (count >= MAX_TOKENS)
        {
            invalid = true;
            break;
        }

        int k = 0;

        while (line[pos] != '\0' && line[pos] != ' ')
        {
            if (k < TOKEN_SIZE - 1)
            {
                tokens[count][k] = line[pos];
                k++;
            }
            else
            {
                invalid = true;
            }

            pos++;
        }

        tokens[count][k] = '\0';
        count++;
    }

    if (invalid)
        return -1;

    return count;
}

// Purpose: Converts lowercase English letters in a character array to uppercase.
// Parameters: char text[]
// Returns: No return value.
void toUpperText(char text[])
{
    for (int i = 0; text[i] != '\0'; i++)
    {
        if (text[i] >= 'a' && text[i] <= 'z')
            text[i] = (char)(text[i] - 'a' + 'A');
    }
}

// Purpose: Converts a digit-only character array to an integer, rejecting invalid or overflowing values.
// Parameters: const char text[], int& value
// Returns: bool value as described by the function's purpose.
bool parseInt(const char text[], int& value)
{
    if (text[0] == '\0')
        return false;

    value = 0;

    for (int i = 0; text[i] != '\0'; i++)
    {
        if (text[i] < '0' || text[i] > '9')
            return false;

        int digit = text[i] - '0';

        if (value > (INT_MAX - digit) / 10)
            return false;

        value = value * 10 + digit;
    }

    return true;
}

// Purpose: Checks whether a player name follows the permitted length and character rules.
// Parameters: const char name[]
// Returns: bool value as described by the function's purpose.
bool isValidName(const char name[])
{
    int length = (int)strlen(name);
    int letters = 0;

    if (length < 1 || length > NAME_SIZE - 1)
        return false;

    for (int i = 0; i < length; i++)
    {
        char ch = name[i];

        if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z'))
            letters++;
        else if ((ch < '0' || ch > '9') && ch != ' ')
            return false;
    }

    return letters > 0;
}

// Purpose: Keeps asking for a player name until a valid name is entered or input ends.
// Parameters: char name[]
// Returns: bool value as described by the function's purpose.
bool readPlayerName(char name[])
{
    char line[LINE_SIZE];

    while (true)
    {
        cout << "Enter your name: ";

        if (!readLine(line))
            return false;

        trimSpaces(line);

        if (isValidName(line))
        {
            strcpy(name, line);
            cout << "Welcome, " << name << "!" << endl;
            return true;
        }

        cout << "Invalid name. Use 1 to 20 letters, digits or spaces, with at least one letter." << endl;
    }
}

// Purpose: Reads and returns a menu number within the supplied lower and upper limits.
// Parameters: int low, int high
// Returns: int value as described by the function's purpose.
int readMenuChoice(int low, int high)
{
    char line[LINE_SIZE];
    int value = 0;

    while (true)
    {
        cout << "Enter your choice: ";

        if (!readLine(line))
            return low;

        trimSpaces(line);

        if (!parseInt(line, value))
            cout << "Invalid input. Enter a number." << endl;
        else if (value < low || value > high)
            cout << "Invalid choice. Please try again." << endl;
        else
            return value;
    }
}

// Purpose: Converts U, R, D or L into a direction number; returns -1 for an invalid direction.
// Parameters: const char token[]
// Returns: int value as described by the function's purpose.
int parseDirection(const char token[])
{
    if (strcmp(token, "U") == 0 || strcmp(token, "UP") == 0)
        return UP;
    if (strcmp(token, "R") == 0 || strcmp(token, "RIGHT") == 0)
        return RIGHT;
    if (strcmp(token, "D") == 0 || strcmp(token, "DOWN") == 0)
        return DOWN;
    if (strcmp(token, "L") == 0 || strcmp(token, "LEFT") == 0)
        return LEFT;

    return -1;
}

// Purpose: Appends the decimal digits of an integer to the end of a character array.
// Parameters: char text[], int value
// Returns: No return value.
void appendInt(char text[], int value)
{
    char digits[12];
    int count = 0;
    int length = (int)strlen(text);

    if (value == 0)
    {
        digits[count] = '0';
        count++;
    }

    while (value > 0)
    {
        digits[count] = (char)('0' + value % 10);
        count++;
        value = value / 10;
    }

    while (count > 0)
    {
        count--;
        text[length] = digits[count];
        length++;
    }

    text[length] = '\0';
}

// Purpose: Checks whether a row and column are inside the game board.
// Parameters: int r, int c
// Returns: bool value as described by the function's purpose.
bool isInside(int r, int c)
{
    return r >= 0 && r < ROWS && c >= 0 && c < COLS;
}

// Purpose: Checks whether a tile is a fixed source or battery tile.
// Parameters: int tileType
// Returns: bool value as described by the function's purpose.
bool isFixed(int tileType)
{
    return tileType == SOURCE || tileType == BATTERY;
}

// Purpose: Checks whether a tile has an open side in the requested direction.
// Parameters: int tileType, int tileRot, int dir
// Returns: bool value as described by the function's purpose.
bool opensToward(int tileType, int tileRot, int dir)
{
    return BASE_OPEN[tileType][(dir - tileRot + 4) % 4];
}

// Purpose: Checks whether two neighbouring tiles have matching open sides.
// Parameters: const int type[][COLS], const int rot[][COLS], int r, int c, int dir
// Returns: bool value as described by the function's purpose.
bool isConnected(const int type[][COLS], const int rot[][COLS], int r, int c, int dir)
{
    int nr = r + ROW_STEP[dir];
    int nc = c + COL_STEP[dir];

    if (!isInside(nr, nc))
        return false;

    return opensToward(type[r][c], rot[r][c], dir) &&
        opensToward(type[nr][nc], rot[nr][nc], (dir + 2) % 4);
}

// Purpose: Selects a random wire tile and rotation using the configured tile weights.
// Parameters: int& tileType, int& tileRot
// Returns: No return value.
void randomTile(int& tileType, int& tileRot)
{
    int roll = rand() % 100;
    int t = 0;
    int total = GEN_WEIGHT[0];

    while (t < 3 && roll >= total)
    {
        t++;
        total += GEN_WEIGHT[t];
    }

    tileType = t;
    tileRot = rand() % 4;
}

// Purpose: Copies tile types and rotations from one board to another.
// Parameters: const int srcType[][COLS], const int srcRot[][COLS], int dstType[][COLS], int dstRot[][COLS]
// Returns: No return value.
void copyBoard(const int srcType[][COLS], const int srcRot[][COLS],
    int dstType[][COLS], int dstRot[][COLS])
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            dstType[i][j] = srcType[i][j];
            dstRot[i][j] = srcRot[i][j];
        }
    }
}

// Purpose: Loads the selected predefined test board into the supplied arrays.
// Parameters: int testIndex, int type[][COLS], int rot[][COLS]
// Returns: No return value.
void loadTestBoard(int testIndex, int type[][COLS], int rot[][COLS])
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            char tileChar = TEST_BOARD[testIndex][i][j * 2];
            char rotationChar = TEST_BOARD[testIndex][i][j * 2 + 1];

            type[i][j] = BATTERY;

            for (int t = 0; t < TILE_TYPES; t++)
            {
                if (TILE_CODE[t] == tileChar)
                    type[i][j] = t;
            }

            rot[i][j] = rotationChar - '0';
        }
    }
}

// Purpose: Creates the starting board for the selected level.
// Parameters: int level, int type[][COLS], int rot[][COLS]
// Returns: No return value.
void startLevel(int level, int type[][COLS], int rot[][COLS])
{
    bool powered[ROWS][COLS];
    int batteries = 0;
    int attempts = 0;

    if (DEV_TEST >= 1 && DEV_TEST <= 4)
    {
        loadTestBoard(DEV_TEST - 1, type, rot);
        return;
    }

    do
    {
        for (int i = 0; i < ROWS; i++)
        {
            for (int j = 0; j < COLS; j++)
            {
                char ch = LEVEL_LAYOUT[level - 1][i][j];

                if (ch == 'S')
                {
                    type[i][j] = SOURCE;
                    rot[i][j] = 0;
                }
                else if (ch == 'B')
                {
                    type[i][j] = BATTERY;
                    rot[i][j] = 0;
                }
                else
                {
                    randomTile(type[i][j], rot[i][j]);
                }
            }
        }

        findNetwork(type, rot, powered, batteries);
        attempts++;

    } while (batteries > 0 && attempts < START_TRIES);
}

// Purpose: Finds all tiles powered from the source and returns the number of powered wires.
// Parameters: const int type[][COLS], const int rot[][COLS], bool powered[][COLS], int& batteries
// Returns: int value as described by the function's purpose.
int findNetwork(const int type[][COLS], const int rot[][COLS],
    bool powered[][COLS], int& batteries)
{
    int queueR[CELLS];
    int queueC[CELLS];
    int front = 0;
    int rear = 0;
    int sourceR = -1;
    int sourceC = -1;
    int tiles = 0;

    batteries = 0;

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            powered[i][j] = false;

            if (type[i][j] == SOURCE)
            {
                sourceR = i;
                sourceC = j;
            }
        }
    }

    if (sourceR == -1)
        return 0;

    powered[sourceR][sourceC] = true;
    queueR[rear] = sourceR;
    queueC[rear] = sourceC;
    rear++;

    while (front < rear)
    {
        int r = queueR[front];
        int c = queueC[front];
        front++;

        for (int d = 0; d < DIRS; d++)
        {
            int nr = r + ROW_STEP[d];
            int nc = c + COL_STEP[d];

            if (isInside(nr, nc) && !powered[nr][nc] &&
                isConnected(type, rot, r, c, d))
            {
                powered[nr][nc] = true;
                queueR[rear] = nr;
                queueC[rear] = nc;
                rear++;
            }
        }
    }

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (powered[i][j])
            {
                if (type[i][j] == BATTERY)
                    batteries++;
                else if (type[i][j] != SOURCE)
                    tiles++;
            }
        }
    }

    return tiles;
}

// Purpose: Checks whether two tiles have the same shape and orientation.
// Parameters: const int type[][COLS], const int rot[][COLS], int r1, int c1, int r2, int c2
// Returns: bool value as described by the function's purpose.
bool sameShape(const int type[][COLS], const int rot[][COLS], int r1, int c1, int r2, int c2)
{
    for (int k = 0; k < DIRS; k++)
    {
        if (opensToward(type[r1][c1], rot[r1][c1], k) !=
            opensToward(type[r2][c2], rot[r2][c2], k))
            return false;
    }

    return true;
}

// Purpose: Checks whether a tile can be rotated and writes an explanation if it cannot.
// Parameters: const int type[][COLS], int r, int c, char message[]
// Returns: bool value as described by the function's purpose.
bool checkRotate(const int type[][COLS], int r, int c, char message[])
{
    message[0] = '\0';

    if (!isInside(r, c))
    {
        strcpy(message, "Row and column must be 1 to 8.");
        return false;
    }

    if (isFixed(type[r][c]))
    {
        strcpy(message, "That tile is fixed and cannot be rotated.");
        return false;
    }

    if (type[r][c] == CROSS)
    {
        strcpy(message, "A cross looks the same in every direction.");
        return false;
    }

    return true;
}

// Purpose: Checks whether a tile can be swapped with its neighbour and writes an explanation if it cannot.
// Parameters: const int type[][COLS], const int rot[][COLS], int r, int c, int dir, char message[]
// Returns: bool value as described by the function's purpose.
bool checkSwap(const int type[][COLS], const int rot[][COLS], int r, int c, int dir, char message[])
{
    int r2 = r + ROW_STEP[dir];
    int c2 = c + COL_STEP[dir];

    message[0] = '\0';

    if (!isInside(r, c) || !isInside(r2, c2))
    {
        strcpy(message, "Both tiles must be on the board.");
        return false;
    }

    if (isFixed(type[r][c]) || isFixed(type[r2][c2]))
    {
        strcpy(message, "Fixed tiles (S and B) cannot be swapped.");
        return false;
    }

    if (sameShape(type, rot, r, c, r2, c2))
    {
        strcpy(message, "The two tiles are identical and cannot be swapped.");
        return false;
    }

    return true;
}

// Purpose: Rotates the selected tile clockwise.
// Parameters: int rot[][COLS], int r, int c
// Returns: No return value.
void doRotate(int rot[][COLS], int r, int c)
{
    rot[r][c] = (rot[r][c] + 1) % 4;
}

// Purpose: Swaps a tile with its neighbour in the requested direction.
// Parameters: int type[][COLS], int rot[][COLS], int r, int c, int dir
// Returns: No return value.
void doSwap(int type[][COLS], int rot[][COLS], int r, int c, int dir)
{
    int r2 = r + ROW_STEP[dir];
    int c2 = c + COL_STEP[dir];

    int tempType = type[r][c];
    type[r][c] = type[r2][c2];
    type[r2][c2] = tempType;

    int tempRot = rot[r][c];
    rot[r][c] = rot[r2][c2];
    rot[r2][c2] = tempRot;
}

// Purpose: Replaces powered wire tiles after a completed circuit.
// Parameters: int type[][COLS], int rot[][COLS], const bool powered[][COLS]
// Returns: No return value.
void replacePoweredTiles(int type[][COLS], int rot[][COLS], const bool powered[][COLS])
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (powered[i][j] && !isFixed(type[i][j]))
                randomTile(type[i][j], rot[i][j]);
        }
    }
}

// Purpose: Returns the scoring multiplier for the supplied cascade stage.
// Parameters: int stage
// Returns: int value as described by the function's purpose.
int stageMultiplier(int stage)
{
    if (stage > MAX_MULTIPLIER)
        return MAX_MULTIPLIER;

    return stage;
}

// Purpose: Displays the results and score information for one cascade stage.
// Parameters: int stage, int tiles, int batteries, int multiplier, int points, int score
// Returns: No return value.
void showStage(int stage, int tiles, int batteries, int multiplier, int points, int score)
{
    cout << endl;
    cout << "========== STAGE " << stage << " ==========" << endl;
    cout << "Powered wire tiles: " << tiles << endl;
    cout << "Powered batteries: " << batteries << endl;
    cout << "Multiplier: x" << multiplier << endl;
    cout << "Stage points: " << points << endl;
    cout << "Total score: " << score << endl;
}

// Purpose: Processes cascade stages, updates the score and returns the number of stages.
// Parameters: int type[][COLS], int rot[][COLS], bool powered[][COLS], int& poweredTiles, int& batteries, int& score
// Returns: int value as described by the function's purpose.
int resolveCascades(int type[][COLS], int rot[][COLS], bool powered[][COLS],
    int& poweredTiles, int& batteries, int& score)
{
    int stage = 0;

    while (batteries > 0 && stage < MAX_STAGES)
    {
        stage++;

        int multiplier = stageMultiplier(stage);
        int stagePoints = poweredTiles * POINTS_PER_TILE * multiplier
            + batteries * POINTS_BATTERY;

        score += stagePoints;
        showStage(stage, poweredTiles, batteries, multiplier, stagePoints, score);

        replacePoweredTiles(type, rot, powered);
        poweredTiles = findNetwork(type, rot, powered, batteries);

        cout << "Next powered wire tiles: " << poweredTiles << endl;
        cout << "Next powered batteries: " << batteries << endl;
    }

    return stage;
}

// Purpose: Tests a possible hint move on a copied board and reports resulting tiles and batteries.
// Parameters: const int type[][COLS], const int rot[][COLS], int r, int c, int candidate, int& tiles, int& batteries
// Returns: bool value as described by the function's purpose.
bool tryCandidate(const int type[][COLS], const int rot[][COLS], int r, int c,
    int candidate, int& tiles, int& batteries)
{
    int tType[ROWS][COLS];
    int tRot[ROWS][COLS];
    bool trialPowered[ROWS][COLS];
    char ignored[LINE_SIZE];

    copyBoard(type, rot, tType, tRot);

    if (candidate == HINT_ROTATE)
    {
        if (!checkRotate(type, r, c, ignored))
            return false;

        doRotate(tRot, r, c);
    }
    else
    {
        int dir = RIGHT;

        if (candidate == HINT_SWAP_DOWN)
            dir = DOWN;

        if (!checkSwap(type, rot, r, c, dir, ignored))
            return false;

        doSwap(tType, tRot, r, c, dir);
    }

    tiles = findNetwork(tType, tRot, trialPowered, batteries);
    return true;
}

// Purpose: Builds the text describing the best hint candidate.
// Parameters: bool circuit, int candidate, int r, int c, int tiles, char message[]
// Returns: No return value.
void buildHintMessage(bool circuit, int candidate, int r, int c, int tiles, char message[])
{
    if (candidate == -1)
    {
        strcpy(message, "Hint: no single move helps. Try to build a path toward a battery.");
        return;
    }

    strcpy(message, "Hint: ");

    if (candidate == HINT_ROTATE)
        strcat(message, "R ");
    else
        strcat(message, "S ");

    appendInt(message, r + 1);
    strcat(message, " ");
    appendInt(message, c + 1);

    if (candidate != HINT_ROTATE)
    {
        int length = (int)strlen(message);

        message[length] = ' ';
        if (candidate == HINT_SWAP_DOWN)
            message[length + 1] = DIR_LETTER[DOWN];
        else
            message[length + 1] = DIR_LETTER[RIGHT];
        message[length + 2] = '\0';
    }

    if (circuit)
    {
        strcat(message, " completes a circuit.");
    }
    else
    {
        strcat(message, " grows the powered network to ");
        appendInt(message, tiles);
        strcat(message, " tiles.");
    }
}

// Purpose: Searches possible moves and creates a useful hint message.
// Parameters: const int type[][COLS], const int rot[][COLS], int currentTiles, char message[]
// Returns: bool value as described by the function's purpose.
bool findHint(const int type[][COLS], const int rot[][COLS], int currentTiles, char message[])
{
    bool foundCircuit = false;
    int bestTiles = currentTiles;
    int bestRow = -1;
    int bestCol = -1;
    int bestCandidate = -1;

    for (int r = 0; r < ROWS && !foundCircuit; r++)
    {
        for (int c = 0; c < COLS && !foundCircuit; c++)
        {
            for (int cand = 0; cand < HINT_CANDIDATES && !foundCircuit; cand++)
            {
                int tiles = 0;
                int batteries = 0;

                if (!tryCandidate(type, rot, r, c, cand, tiles, batteries))
                    continue;

                if (batteries > 0)
                {
                    foundCircuit = true;
                    bestRow = r;
                    bestCol = c;
                    bestCandidate = cand;
                }
                else if (tiles > bestTiles)
                {
                    bestTiles = tiles;
                    bestRow = r;
                    bestCol = c;
                    bestCandidate = cand;
                }
            }
        }
    }

    buildHintMessage(foundCircuit, bestCandidate, bestRow, bestCol, bestTiles, message);
    return bestCandidate != -1;
}

// Purpose: Displays the game title banner.
// Parameters: None
// Returns: No return value.
void showBanner()
{
    cout << "====================================" << endl;
    cout << "          CIRCUIT CASCADE           " << endl;
    cout << "====================================" << endl;
}

// Purpose: Displays the main menu choices.
// Parameters: None
// Returns: No return value.
void showMainMenu()
{
    cout << endl;
    cout << "========== MAIN MENU ==========" << endl;
    cout << "1. Play Game" << endl;
    cout << "2. How to Play" << endl;
    cout << "3. High Scores" << endl;
    cout << "0. Exit" << endl;
}

// Purpose: Displays the available game levels.
// Parameters: None
// Returns: No return value.
void showLevelMenu()
{
    cout << endl;
    cout << "========== LEVEL MENU ==========" << endl;

    for (int i = 0; i < LEVELS; i++)
        cout << i + 1 << ". " << LEVEL_NAME[i] << endl;

    cout << "0. Back to Main Menu" << endl;
}

// Purpose: Displays the starting information for the selected level.
// Parameters: int level
// Returns: No return value.
void showLevelIntro(int level)
{
    cout << endl;
    cout << "Starting " << LEVEL_NAME[level - 1] << endl;
    cout << "Moves: " << LEVEL_MOVES[level - 1] << endl;
    cout << "Target Score: " << LEVEL_TARGET[level - 1] << endl;
    cout << "Hints: " << LEVEL_HINTS[level - 1] << endl;
}

// Purpose: Creates the three-line character drawing for one board tile.
// Parameters: int tileType, int tileRot, bool isPowered, char cell[][5]
// Returns: No return value.
void buildCell(int tileType, int tileRot, bool isPowered, char cell[][5])
{
    for (int line = 0; line < 3; line++)
    {
        for (int k = 0; k < 5; k++)
            cell[line][k] = ' ';
    }

    bool up = opensToward(tileType, tileRot, UP);
    bool right = opensToward(tileType, tileRot, RIGHT);
    bool down = opensToward(tileType, tileRot, DOWN);
    bool left = opensToward(tileType, tileRot, LEFT);

    if (up)
        cell[0][2] = '|';
    if (right)
        cell[1][4] = '-';
    if (down)
        cell[2][2] = '|';
    if (left)
        cell[1][0] = '-';

    if (tileType == SOURCE)
        cell[1][2] = 'S';
    else if (tileType == BATTERY)
        cell[1][2] = 'B';
    else if (isPowered)
        cell[1][2] = '*';
    else if (tileType == STRAIGHT)
    {
        if (up || down)
            cell[1][2] = '|';
        else
            cell[1][2] = '-';
    }
    else
        cell[1][2] = '+';
}

// Purpose: Prints a tile symbol using the colour for its type and power state.
// Parameters: char symbol, int tileType, bool isPowered
// Returns: No return value.
void printColoured(char symbol, int tileType, bool isPowered)
{
    if (symbol == ' ')
    {
        cout << symbol;
        return;
    }

    if (tileType == SOURCE)
        cout << "\033[1;95m";
    else if (tileType == BATTERY && isPowered)
        cout << "\033[1;92m";
    else if (tileType == BATTERY)
        cout << "\033[1;94m";
    else if (isPowered)
        cout << "\033[1;93m";

    cout << symbol;
    cout << "\033[0m";
}

// Purpose: Displays the complete game board with row and column numbers.
// Parameters: const int type[][COLS], const int rot[][COLS], const bool powered[][COLS]
// Returns: No return value.
void displayBoard(const int type[][COLS], const int rot[][COLS], const bool powered[][COLS])
{
    char cell[3][5];

    cout << "      ";

    for (int j = 0; j < COLS; j++)
        cout << setw(5) << j + 1 << " ";

    cout << endl;

    for (int i = 0; i < ROWS; i++)
    {
        for (int line = 0; line < 3; line++)
        {
            if (line == 1)
                cout << setw(3) << i + 1 << " ";
            else
                cout << "    ";

            for (int j = 0; j < COLS; j++)
            {
                buildCell(type[i][j], rot[i][j], powered[i][j], cell);

                for (int k = 0; k < 5; k++)
                    printColoured(cell[line][k], type[i][j], powered[i][j]);

                cout << " ";
            }

            cout << endl;
        }
    }
}

// Purpose: Displays the level information and the current game board.
// Parameters: int level, const char name[], int movesLeft, int score, int target, int hintsLeft, int stages, const int type[][COLS], const int rot[][COLS], const bool powered[][COLS]
// Returns: No return value.
void displayScreen(int level, const char name[], int movesLeft, int score, int target,
    int hintsLeft, int stages, const int type[][COLS],
    const int rot[][COLS], const bool powered[][COLS])
{
    cout << endl;
    cout << "========================================" << endl;
    cout << "Level: " << LEVEL_NAME[level - 1] << endl;
    cout << "Player: " << name << endl;
    cout << "Moves Left: " << movesLeft << endl;
    cout << "Score: " << score << " / " << target << endl;
    cout << "Hints: " << hintsLeft << endl;
    cout << "Stages Completed: " << stages << endl;
    cout << "================ GAME BOARD ================" << endl;

    displayBoard(type, rot, powered);
}

// Purpose: Displays the in-game command and rules help.
// Parameters: None
// Returns: No return value.
void showHelp()
{
    cout << endl;
    cout << "========== HOW TO PLAY ==========" << endl;
    cout << "OBJECTIVE:" << endl;
    cout << "Connect the Source (S) to a Battery (B)." << endl;
    cout << "Powered tiles are shown with *." << endl;

    cout << endl << "TILE TYPES:" << endl;
    cout << "I = Straight wire" << endl;
    cout << "L = Corner wire" << endl;
    cout << "T = T-junction wire" << endl;
    cout << "X = Cross wire" << endl;
    cout << "S = Source (fixed tile)" << endl;
    cout << "B = Battery (fixed tile)" << endl;

    cout << endl << "COMMANDS:" << endl;
    cout << "R row col       - Rotate a tile clockwise" << endl;
    cout << "S row col dir   - Swap with neighbour" << endl;
    cout << "                 Direction: U, R, D, L" << endl;
    cout << "H               - Use a hint" << endl;
    cout << "HELP            - Show this help screen" << endl;
    cout << "Q               - Quit the current level" << endl;

    cout << endl << "SCORING:" << endl;
    cout << "Each powered wire gives 10 points times multiplier." << endl;
    cout << "Each powered battery gives 100 points." << endl;
    cout << "Multiplier increases by stage, up to 3." << endl;
    cout << "Complete the target score to win." << endl;
    cout << "Each remaining move gives 10 bonus points on winning." << endl;

    cout << endl << "RULES:" << endl;
    cout << "Source and Battery cannot be rotated or swapped." << endl;
    cout << "Cross tiles cannot be rotated." << endl;
    cout << "Identical neighbouring tiles cannot be swapped." << endl;
    cout << "Hints do not use a move, but use one hint." << endl;
    cout << "You lose when all moves are used." << endl;

    cout << "=================================" << endl;
}

// Purpose: Displays the main-menu instructions for playing the game.
// Parameters: None
// Returns: No return value.
void showHowToPlay()
{
    cout << endl;
    cout << "====================================" << endl;
    cout << "             HOW TO PLAY            " << endl;
    cout << "====================================" << endl;

    cout << endl << "1. OBJECTIVE" << endl;
    cout << "Connect the Source (S) to one or more Batteries (B)." << endl;
    cout << "When a battery receives power, a circuit is completed." << endl;
    cout << "Your goal is to reach the target score before moves run out." << endl;

    cout << endl << "2. TILE TYPES" << endl;
    cout << "I = Straight wire" << endl;
    cout << "L = Corner wire" << endl;
    cout << "T = T-junction wire" << endl;
    cout << "X = Cross wire" << endl;
    cout << "S = Source" << endl;
    cout << "B = Battery" << endl;
    cout << "* = Powered wire" << endl;

    cout << endl << "3. ROTATE COMMAND" << endl;
    cout << "Use R followed by row and column." << endl;
    cout << "Example: R 3 4" << endl;
    cout << "This rotates the selected tile clockwise." << endl;

    cout << endl << "4. SWAP COMMAND" << endl;
    cout << "Use S followed by row, column and direction." << endl;
    cout << "Example: S 3 4 R" << endl;
    cout << "Directions: U = Up, R = Right, D = Down, L = Left." << endl;
    cout << "The selected tile swaps with its neighbour." << endl;

    cout << endl << "5. HINT COMMAND" << endl;
    cout << "Use H to get a hint." << endl;
    cout << "Hints do not consume a move." << endl;
    cout << "Each level has a limited number of hints." << endl;

    cout << endl << "6. SCORING" << endl;
    cout << "Each powered wire tile gives 10 points multiplied by stage multiplier." << endl;
    cout << "Each powered battery gives 100 points." << endl;
    cout << "Stage multiplier increases up to x3." << endl;
    cout << "Each remaining move gives 10 bonus points when you win." << endl;

    cout << endl << "7. GAME RULES" << endl;
    cout << "Source and Battery tiles cannot be moved." << endl;
    cout << "Cross tiles cannot be rotated." << endl;
    cout << "Identical tiles cannot be swapped." << endl;
    cout << "Only accepted rotate and swap moves consume a move." << endl;
    cout << "You lose if your moves reach zero before the target score." << endl;

    cout << endl << "8. COMMAND LIST" << endl;
    cout << "R row col       - Rotate" << endl;
    cout << "S row col dir   - Swap" << endl;
    cout << "H               - Hint" << endl;
    cout << "HELP            - Show commands during a level" << endl;
    cout << "Q               - Quit current level" << endl;

    cout << "====================================" << endl;
}

// Purpose: Displays the summary after a level is completed.
// Parameters: const char name[], int level, int stages, int movesLeft, int bonus, int score
// Returns: No return value.
void showLevelWon(const char name[], int level, int stages, int movesLeft, int bonus, int score)
{
    cout << endl;
    cout << "====================================" << endl;
    cout << "           LEVEL COMPLETED!         " << endl;
    cout << "====================================" << endl;
    cout << "Player: " << name << endl;
    cout << "Level: " << LEVEL_NAME[level - 1] << endl;
    cout << "Stages completed: " << stages << endl;
    cout << "Remaining moves: " << movesLeft << endl;
    cout << "Move bonus: " << bonus << endl;
    cout << "Final score: " << score << endl;
}

// Purpose: Displays the summary after the player runs out of moves.
// Parameters: int level, int score, int target
// Returns: No return value.
void showLevelLost(int level, int score, int target)
{
    cout << endl;
    cout << "====================================" << endl;
    cout << "             OUT OF MOVES!          " << endl;
    cout << "====================================" << endl;
    cout << "Level: " << LEVEL_NAME[level - 1] << endl;
    cout << "Final score: " << score << endl;
    cout << "Target score: " << target << endl;
    cout << "Level not completed." << endl;
}

// Purpose: Inserts a score into the sorted high-score table; returns false if it does not qualify.
// Parameters: char names[][NAME_SIZE], int scores[], int levels[], int& count, const char name[], int score, int level
// Returns: bool value as described by the function's purpose.
bool addHighScore(char names[][NAME_SIZE], int scores[], int levels[], int& count,
    const char name[], int score, int level)
{
    int position = 0;

    while (position < count&& score <= scores[position])
        position++;

    if (position >= MAX_SCORES)
        return false;

    int last = count;

    if (last >= MAX_SCORES)
        last = MAX_SCORES - 1;

    for (int i = last; i > position; i--)
    {
        scores[i] = scores[i - 1];
        levels[i] = levels[i - 1];
        strcpy(names[i], names[i - 1]);
    }

    scores[position] = score;
    levels[position] = level;
    strcpy(names[position], name);

    if (count < MAX_SCORES)
        count++;

    return true;
}

// Purpose: Displays the high-score table.
// Parameters: const char names[][NAME_SIZE], const int scores[], const int levels[], int count
// Returns: No return value.
void showHighScores(const char names[][NAME_SIZE], const int scores[],
    const int levels[], int count)
{
    cout << endl;
    cout << "====================================" << endl;
    cout << "              HIGH SCORES           " << endl;
    cout << "====================================" << endl;

    if (count == 0)
    {
        cout << "No levels completed yet." << endl;
    }
    else
    {
        cout << left
            << setw(8) << "Rank"
            << setw(22) << "Player"
            << setw(12) << "Score"
            << "Level" << endl;

        cout << "--------------------------------------------" << endl;

        for (int i = 0; i < count; i++)
        {
            cout << left
                << setw(8) << i + 1
                << setw(22) << names[i]
                << setw(12) << scores[i]
                << LEVEL_NAME[levels[i] - 1]
                << endl;
        }
    }

    cout << "====================================" << endl;
    cout << "Note: High scores are saved in " << HIGHSCORE_FILE << "." << endl;
}

// Purpose: Reads one line from the score file and returns whether the read succeeded.
// Parameters: ifstream& in, char line[]
// Returns: bool value as described by the function's purpose.
bool readFileLine(ifstream& in, char line[])
{
    in.getline(line, LINE_SIZE);

    if (in.fail())
        return false;

    int length = (int)strlen(line);

    if (length > 0 && line[length - 1] == '\r')
        line[length - 1] = '\0';

    return true;
}

// Purpose: Reads and validates all declared score entries into temporary arrays.
// Parameters: ifstream& in, char names[][NAME_SIZE], int scores[], int levels[], int& count
// Returns: bool value as described by the function's purpose.
bool readScoreEntries(ifstream& in, char names[][NAME_SIZE], int scores[],
    int levels[], int& count)
{
    char line[LINE_SIZE];
    char tokens[MAX_TOKENS][TOKEN_SIZE];
    int score = 0;
    int level = 0;

    if (!readFileLine(in, line))
        return false;

    trimSpaces(line);

    if (!parseInt(line, count) || count > MAX_SCORES)
        return false;

    for (int i = 0; i < count; i++)
    {
        if (!readFileLine(in, line))
            return false;

        trimSpaces(line);

        if (!isValidName(line))
            return false;

        strcpy(names[i], line);

        if (!readFileLine(in, line))
            return false;

        if (splitTokens(line, tokens) != 2 ||
            !parseInt(tokens[0], score) || !parseInt(tokens[1], level))
            return false;

        if (level < 1 || level > LEVELS)
            return false;

        scores[i] = score;
        levels[i] = level;
    }

    in >> ws;

    if (!in.eof())
        return false;

    return true;
}

// Purpose: Loads and validates the score file, leaving an empty table if the file is damaged.
// Parameters: char names[][NAME_SIZE], int scores[], int levels[], int& count
// Returns: bool value as described by the function's purpose.
bool loadHighScores(char names[][NAME_SIZE], int scores[], int levels[], int& count)
{
    char tempNames[MAX_SCORES][NAME_SIZE];
    int tempScores[MAX_SCORES];
    int tempLevels[MAX_SCORES];
    int tempCount = 0;

    count = 0;

    ifstream in(HIGHSCORE_FILE);

    if (!in)
        return true;

    if (!readScoreEntries(in, tempNames, tempScores, tempLevels, tempCount))
    {
        cout << "Warning: highscores.txt is damaged. Starting with an empty high-score table." << endl;
        return false;
    }

    for (int i = 0; i < tempCount; i++)
        addHighScore(names, scores, levels, count, tempNames[i], tempScores[i], tempLevels[i]);

    return true;
}

// Purpose: Writes the complete high-score table to the score file.
// Parameters: const char names[][NAME_SIZE], const int scores[], const int levels[], int count
// Returns: bool value as described by the function's purpose.
bool saveHighScores(const char names[][NAME_SIZE], const int scores[],
    const int levels[], int count)
{
    ofstream out(HIGHSCORE_FILE);

    if (!out)
        return false;

    out << count << "\n";

    for (int i = 0; i < count; i++)
        out << names[i] << "\n" << scores[i] << " " << levels[i] << "\n";

    out.close();
    return !out.fail();
}

// Purpose: Asks the player to confirm quitting the current level.
// Parameters: None
// Returns: bool value as described by the function's purpose.
bool confirmQuit()
{
    char answer[LINE_SIZE];

    cout << "Quit this level? Your score will not be saved. (Y/N): ";

    if (!readLine(answer))
        return true;

    toUpperText(answer);

    if (strcmp(answer, "Y") == 0 || strcmp(answer, "YES") == 0)
    {
        cout << "Level abandoned." << endl;
        return true;
    }

    cout << "OK. Back to the game." << endl;
    return false;
}

// Purpose: Validates and handles a hint command, reducing the remaining hints when used.
// Parameters: int count, const int type[][COLS], const int rot[][COLS], int poweredTiles, int& hintsLeft
// Returns: No return value.
void handleHint(int count, const int type[][COLS], const int rot[][COLS],
    int poweredTiles, int& hintsLeft)
{
    char message[LINE_SIZE];

    if (count != 1)
    {
        cout << "Usage: H" << endl;
        return;
    }

    if (hintsLeft == 0)
    {
        cout << "No hints left in this level." << endl;
        return;
    }

    hintsLeft--;
    findHint(type, rot, poweredTiles, message);
    cout << message << endl;
}

// Purpose: Validates and performs a rotate command; returns the command result.
// Parameters: const char tokens[][TOKEN_SIZE], int count, const int type[][COLS], int rot[][COLS]
// Returns: int value as described by the function's purpose.
int handleRotate(const char tokens[][TOKEN_SIZE], int count, const int type[][COLS], int rot[][COLS])
{
    char message[LINE_SIZE];
    int row = 0;
    int col = 0;

    if (count != 3 || !parseInt(tokens[1], row) || !parseInt(tokens[2], col))
    {
        cout << "Usage: R row col." << endl;
        return CMD_NONE;
    }

    row--;
    col--;

    if (!checkRotate(type, row, col, message))
    {
        cout << message << endl;
        return CMD_NONE;
    }

    doRotate(rot, row, col);

    cout << "OK. Rotated the tile at row "
        << row + 1 << ", column " << col + 1 << "." << endl;

    return CMD_MOVE;
}

// Purpose: Validates and performs a swap command; returns the command result.
// Parameters: const char tokens[][TOKEN_SIZE], int count, int type[][COLS], int rot[][COLS]
// Returns: int value as described by the function's purpose.
int handleSwap(const char tokens[][TOKEN_SIZE], int count, int type[][COLS], int rot[][COLS])
{
    char message[LINE_SIZE];
    int row = 0;
    int col = 0;
    int dir = -1;

    if (count != 4 || !parseInt(tokens[1], row) || !parseInt(tokens[2], col))
    {
        cout << "Usage: S row col U/D/L/R." << endl;
        return CMD_NONE;
    }

    row--;
    col--;

    if (!isInside(row, col))
    {
        cout << "Both tiles must be on the board." << endl;
        return CMD_NONE;
    }

    dir = parseDirection(tokens[3]);

    if (dir == -1)
    {
        cout << "Usage: S row col U/D/L/R." << endl;
        return CMD_NONE;
    }

    if (!checkSwap(type, rot, row, col, dir, message))
    {
        cout << message << endl;
        return CMD_NONE;
    }

    doSwap(type, rot, row, col, dir);

    cout << "OK. Swapped the tile at row "
        << row + 1 << ", column " << col + 1
        << " with its neighbour." << endl;

    return CMD_MOVE;
}

// Purpose: Splits and handles a player command; returns move, quit or no-action status.
// Parameters: const char line[], int type[][COLS], int rot[][COLS], int poweredTiles, int& hintsLeft
// Returns: int value as described by the function's purpose.
int handleCommand(const char line[], int type[][COLS], int rot[][COLS],
    int poweredTiles, int& hintsLeft)
{
    char tokens[MAX_TOKENS][TOKEN_SIZE];
    int count = splitTokens(line, tokens);

    if (count == 0)
    {
        cout << "Type a command." << endl;
        return CMD_NONE;
    }

    if (count < 0)
    {
        cout << "Invalid command format." << endl;
        return CMD_NONE;
    }

    for (int i = 0; i < count; i++)
        toUpperText(tokens[i]);

    if (strcmp(tokens[0], "HELP") == 0)
    {
        if (count != 1)
            cout << "Usage: HELP" << endl;
        else
            showHelp();
    }
    else if (strcmp(tokens[0], "Q") == 0 || strcmp(tokens[0], "QUIT") == 0)
    {
        if (count != 1)
            cout << "Usage: Q" << endl;
        else if (confirmQuit())
            return CMD_QUIT;
    }
    else if (strcmp(tokens[0], "H") == 0 || strcmp(tokens[0], "HINT") == 0)
        handleHint(count, type, rot, poweredTiles, hintsLeft);
    else if (strcmp(tokens[0], "R") == 0 || strcmp(tokens[0], "ROTATE") == 0)
        return handleRotate(tokens, count, type, rot);
    else if (strcmp(tokens[0], "S") == 0 || strcmp(tokens[0], "SWAP") == 0)
        return handleSwap(tokens, count, type, rot);
    else
        cout << "Unknown command. Type HELP for the list." << endl;

    return CMD_NONE;
}

// Purpose: Recalculates the powered network and processes scoring after an accepted move.
// Parameters: int type[][COLS], int rot[][COLS], bool powered[][COLS], int& poweredTiles, int& batteries, int movesLeft, int& score
// Returns: int value as described by the function's purpose.
int playMove(int type[][COLS], int rot[][COLS], bool powered[][COLS],
    int& poweredTiles, int& batteries, int movesLeft, int& score)
{
    poweredTiles = findNetwork(type, rot, powered, batteries);

    cout << "Moves remaining: " << movesLeft << endl;
    cout << "Powered wire tiles: " << poweredTiles << endl;
    cout << "Powered batteries: " << batteries << endl;

    int stages = resolveCascades(type, rot, powered, poweredTiles, batteries, score);

    if (stages == 0)
        cout << "No circuit yet." << endl;

    return stages;
}

// Purpose: Checks whether the level is won, lost or still being played.
// Parameters: const char name[], int level, int movesLeft, int& score, int target, int stages
// Returns: int value as described by the function's purpose.
int checkLevelEnd(const char name[], int level, int movesLeft, int& score,
    int target, int stages)
{
    if (score >= target)
    {
        int bonus = movesLeft * BONUS_PER_MOVE;
        score += bonus;
        showLevelWon(name, level, stages, movesLeft, bonus, score);
        return LEVEL_WON;
    }

    if (movesLeft == 0)
    {
        showLevelLost(level, score, target);
        return LEVEL_LOST;
    }

    return LEVEL_PLAYING;
}

// Purpose: Runs one level and stores the final score; returns the level result.
// Parameters: int level, const char name[], int& finalScore
// Returns: int value as described by the function's purpose.
int playLevel(int level, const char name[], int& finalScore)
{
    int type[ROWS][COLS];
    int rot[ROWS][COLS];
    bool powered[ROWS][COLS];
    char line[LINE_SIZE];

    int movesLeft = LEVEL_MOVES[level - 1];
    int target = LEVEL_TARGET[level - 1];
    int hintsLeft = LEVEL_HINTS[level - 1];
    int score = 0;
    int totalStages = 0;
    int batteries = 0;
    int result = LEVEL_PLAYING;

    showLevelIntro(level);
    startLevel(level, type, rot);

    int poweredTiles = findNetwork(type, rot, powered, batteries);

    while (result == LEVEL_PLAYING)
    {
        displayScreen(level, name, movesLeft, score, target, hintsLeft,
            totalStages, type, rot, powered);

        cout << endl;
        cout << "Enter Command (R/S/H/HELP/Q): ";

        if (!readLine(line))
            return LEVEL_QUIT;

        int action = handleCommand(line, type, rot, poweredTiles, hintsLeft);

        if (action == CMD_QUIT)
        {
            result = LEVEL_QUIT;
        }
        else if (action == CMD_MOVE)
        {
            movesLeft--;
            totalStages += playMove(type, rot, powered, poweredTiles,
                batteries, movesLeft, score);
            result = checkLevelEnd(name, level, movesLeft, score, target, totalStages);
        }
    }

    finalScore = score;
    return result;
}

// Purpose: Adds a winning score to the high-score table and saves it to the file.
// Parameters: const char name[], int level, int score, char names[][NAME_SIZE], int scores[], int levels[], int& count
// Returns: No return value.
void recordScore(const char name[], int level, int score, char names[][NAME_SIZE],
    int scores[], int levels[], int& count)
{
    if (addHighScore(names, scores, levels, count, name, score, level))
    {
        if (!saveHighScores(names, scores, levels, count))
            cout << "Warning: could not save " << HIGHSCORE_FILE << "." << endl;

        cout << "Your score has been added to the high-score table." << endl;
    }
    else
    {
        cout << "Your score is not high enough for the high-score table." << endl;
    }
}

// Purpose: Displays the level menu, starts selected levels and records winning scores.
// Parameters: const char name[], char names[][NAME_SIZE], int scores[], int levels[], int& count
// Returns: No return value.
void levelMenu(const char name[], char names[][NAME_SIZE], int scores[],
    int levels[], int& count)
{
    int choice = -1;

    while (choice != 0)
    {
        showLevelMenu();
        choice = readMenuChoice(0, LEVELS);

        if (choice != 0)
        {
            int finalScore = 0;
            int result = playLevel(choice, name, finalScore);

            if (result == LEVEL_WON)
                recordScore(name, choice, finalScore, names, scores, levels, count);
            else if (result == LEVEL_QUIT)
                cout << "Returning to Level Menu." << endl;
        }
    }
}
