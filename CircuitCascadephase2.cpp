//
//#define _CRT_SECURE_NO_WARNINGS
//#include <iostream>
//#include <iomanip>
//#include <cstring>
//#include <cstdlib>
//#include <ctime>
//using namespace std;
//
//// ================= STARTER DATA =================
//
//const int ROWS = 8;
//const int COLS = 8;
//const int CELLS = ROWS * COLS;
//
//const int STRAIGHT = 0;
//const int CORNER = 1;
//const int TEE = 2;
//const int CROSS = 3;
//const int SOURCE = 4;
//const int BATTERY = 5;
//const int TILE_TYPES = 6;
//
//const char TILE_CODE[TILE_TYPES] = { 'I', 'L', 'T', 'X', 'S', 'B' };
//
//const int DIRS = 4;
//const int UP = 0, RIGHT = 1, DOWN = 2, LEFT = 3;
//
//const int ROW_STEP[DIRS] = { -1, 0, 1, 0 };
//const int COL_STEP[DIRS] = { 0, 1, 0, -1 };
//const char DIR_LETTER[DIRS] = { 'U', 'R', 'D', 'L' };
//
//const bool BASE_OPEN[TILE_TYPES][DIRS] = {
//    { true, false, true, false },
//    { true, true, false, false },
//    { true, true, true, false },
//    { true, true, true, true },
//    { true, true, true, true },
//    { true, true, true, true }
//};
//
//const int GEN_WEIGHT[4] = { 30, 35, 25, 10 };
//
//const int MAX_STAGES = 10;
//const int MAX_MULTIPLIER = 3;
//const int POINTS_PER_TILE = 10;
//const int POINTS_BATTERY = 100;
//const int BONUS_PER_MOVE = 10;
//const int START_TRIES = 500;
//
//const int LEVELS = 3;
//
//const char LEVEL_NAME[LEVELS][20] = {
//    "First Spark", "Twin Cells", "Power Grid"
//};
//
//const int LEVEL_MOVES[LEVELS] = { 25, 22, 20 };
//const int LEVEL_TARGET[LEVELS] = { 400, 1000, 1800 };
//const int LEVEL_HINTS[LEVELS] = { 3, 3, 2 };
//
//const char LEVEL_LAYOUT[LEVELS][ROWS][COLS + 1] = {
//    { "????????", "????????", "????????", "S??????B",
//      "????????", "????????", "????????", "????????" },
//
//    { "???????B", "????????", "????????", "????????",
//      "S???????", "????????", "????????", "???????B" },
//
//    { "B??????B", "????????", "????????", "???S????",
//      "????????", "????????", "????????", "???B????" }
//};
//
//const int MAX_SCORES = 5;
//const int NAME_SIZE = 21;
//const int LINE_SIZE = 200;
//const int MAX_TOKENS = 6;
//const int TOKEN_SIZE = 20;
//
//// Set to 1, 2, 3 or 4 for testing.
//// Set back to 0 before final submission.
//const int DEV_TEST = 0;
//
//const char TEST_BOARD[4][ROWS][2 * COLS + 1] = {
//    {
//        "I0I2I2L1T0T1L3X2",
//        "T3L2I0L3L3L1T1L1",
//        "I1L1I2T1L3X2T2L3",
//        "S0I1I1I0I1I1I1B0",
//        "L1L1T2X3L2X3L1L2",
//        "T0L0I0I0L1T0X1L1",
//        "I0L0I2L1L0I0I0I0",
//        "L2I1X1T0L0L1I0L0"
//    },
//    {
//        "I0I2I2L1T0T1L3X2",
//        "T3L2I0L3L3L1T1L1",
//        "I1L1I2I1L3X2T2L3",
//        "S0I1I1I0I1I1I1B0",
//        "L1L1T2X3L2X3L1L2",
//        "T0L0I0I0L1T0X1L1",
//        "I0L0I2L1L0I0I0I0",
//        "L2I1X1T0L0L1I0L0"
//    },
//    {
//        "L3T3L3L3I1L3B0L1",
//        "I3X3T1X3L1I2I0X3",
//        "I3X3L0I1L3I1I0L3",
//        "S0I1I1I0I1I1T2T3",
//        "I3T1T3L0L1T2I0X1",
//        "I1L0T3L2T0I1I0I0",
//        "I1L2L1T0I2I3I0X1",
//        "T1T1I0T3L2I0B0L1"
//    },
//    {
//        "T0L3T0I3L2T1I3B0",
//        "L2I3I2L3L2L1T2T2",
//        "I3X1L3I0L1I2T2X1",
//        "L3L3I2L1I3L0I3L0",
//        "S0I1L1T1I0L1I2L3",
//        "L1T2I0I2L2I1X1L2",
//        "L3I1L3L2L0L3L1L3",
//        "T1X2T3T3I1L3L1L2"
//    }
//};
//
//
//
//int main()
//{
//    srand((unsigned)time(0));
//
//
//    char playerName[NAME_SIZE];
//    char nameLine[LINE_SIZE];
//
//    char highNames[MAX_SCORES][NAME_SIZE];
//    int highScores[MAX_SCORES];
//    int highLevels[MAX_SCORES];
//    int highCount = 0;
//
//    int type[ROWS][COLS];
//    int rot[ROWS][COLS];
//    bool powered[ROWS][COLS];
//
//    int tType[ROWS][COLS];
//    int tRot[ROWS][COLS];
//
//    int choice;
//    int movesLeft;
//    int target;
//    int hintsLeft;
//    int score;
//
//    int levelIndex = 0;
//    int level;
//
//    int start, end, nameLength;
//    int letters;
//    bool valid;
//
//    int r, c, d;
//    int nr, nc;
//
//    int batteries = 0;
//    int poweredTiles = 0;
//
//    cout << "====================================" << endl;
//    cout << "          CIRCUIT CASCADE           " << endl;
//    cout << "====================================" << endl;
//
//
//    while (true)
//    {
//        cout << "Enter your name: ";
//        cin.getline(nameLine, LINE_SIZE);
//
//        if (!cin)
//            return 0;
//
//        nameLength = strlen(nameLine);
//
//        start = 0;
//        end = nameLength - 1;
//
//        while (start < nameLength && nameLine[start] == ' ')
//            start++;
//
//        while (end >= start && nameLine[end] == ' ')
//            end--;
//
//        nameLength = end - start + 1;
//
//        valid = true;
//        letters = 0;
//
//        if (nameLength < 1 || nameLength > 20)
//            valid = false;
//
//        if (valid)
//        {
//            for (int i = 0; i < nameLength; i++)
//            {
//                char ch = nameLine[start + i];
//
//                if ((ch >= 'A' && ch <= 'Z') ||
//                    (ch >= 'a' && ch <= 'z'))
//                {
//                    letters++;
//                }
//                else if (ch >= '0' && ch <= '9')
//                {
//                    // Digits allowed
//                }
//                else if (ch == ' ')
//                {
//                    // Spaces allowed
//                }
//                else
//                {
//                    valid = false;
//                }
//            }
//        }
//
//        if (letters == 0)
//            valid = false;
//
//        if (valid)
//        {
//            for (int i = 0; i < nameLength; i++)
//                playerName[i] = nameLine[start + i];
//
//            playerName[nameLength] = '\0';
//
//            cout << "Welcome, " << playerName << "!" << endl;
//            break;
//        }
//        else
//        {
//            cout << "Invalid name. Use 1 to 20 letters, digits or spaces, with at least one letter." << endl;
//        }
//    }
//
//    // MAIN MENU 
//
//    while (true)
//    {
//        cout << endl;
//        cout << "========== MAIN MENU ==========" << endl;
//        cout << "1. Play Game" << endl;
//        cout << "2. How to Play" << endl;
//        cout << "3. High Scores" << endl;
//        cout << "0. Exit" << endl;
//
//        cout << "Enter your choice: ";
//
//        if (!(cin >> choice))
//        {
//            cin.clear();
//            cin.ignore(10000, '\n');
//            cout << "Invalid input. Enter a number." << endl;
//            continue;
//        }
//
//        if (choice == 1)
//        {
//            // LEVEL MENU 
//
//            while (true)
//            {
//                cout << endl;
//                cout << "========== LEVEL MENU ==========" << endl;
//                cout << "1. First Spark" << endl;
//                cout << "2. Twin Cells" << endl;
//                cout << "3. Power Grid" << endl;
//                cout << "0. Back to Main Menu" << endl;
//
//                cout << "Enter your choice: ";
//
//                if (!(cin >> choice))
//                {
//                    cin.clear();
//                    cin.ignore(10000, '\n');
//                    cout << "Invalid input. Enter a number." << endl;
//                    continue;
//                }
//
//                if (choice == 0)
//                    break;
//
//                if (choice < 1 || choice > 3)
//                {
//                    cout << "Invalid choice. Please try again." << endl;
//                    continue;
//                }
//
//                level = choice;
//                levelIndex = level - 1;
//
//                movesLeft = LEVEL_MOVES[levelIndex];
//                target = LEVEL_TARGET[levelIndex];
//                hintsLeft = LEVEL_HINTS[levelIndex];
//                score = 0;
//
//                cout << endl;
//                cout << "Starting " << LEVEL_NAME[levelIndex] << endl;
//                cout << "Moves: " << movesLeft << endl;
//                cout << "Target Score: " << target << endl;
//                cout << "Hints: " << hintsLeft << endl;
//
//                // Consume the newline after level choice once
//                cin.ignore(10000, '\n');
//
//                // STARTING BOARD 
//
//                batteries = 0;
//                poweredTiles = 0;
//
//                int attempts = 0;
//
//                // FIXED TEST BOARD 
//
//                if (DEV_TEST >= 1 && DEV_TEST <= 4)
//                {
//                    int testIndex = DEV_TEST - 1;
//
//                    for (int i = 0; i < ROWS; i++)
//                    {
//                        for (int j = 0; j < COLS; j++)
//                        {
//                            char tileChar = TEST_BOARD[testIndex][i][j * 2];
//                            char rotationChar = TEST_BOARD[testIndex][i][j * 2 + 1];
//
//                            if (tileChar == 'I')
//                                type[i][j] = STRAIGHT;
//                            else if (tileChar == 'L')
//                                type[i][j] = CORNER;
//                            else if (tileChar == 'T')
//                                type[i][j] = TEE;
//                            else if (tileChar == 'X')
//                                type[i][j] = CROSS;
//                            else if (tileChar == 'S')
//                                type[i][j] = SOURCE;
//                            else
//                                type[i][j] = BATTERY;
//
//                            rot[i][j] = rotationChar - '0';
//                            powered[i][j] = false;
//                        }
//                    }
//                }
//                else
//                {
//                    // Generate a random starting board
//
//                    do
//                    {
//                        for (int i = 0; i < ROWS; i++)
//                        {
//                            for (int j = 0; j < COLS; j++)
//                            {
//                                char ch = LEVEL_LAYOUT[levelIndex][i][j];
//
//                                if (ch == 'S')
//                                {
//                                    type[i][j] = SOURCE;
//                                    rot[i][j] = 0;
//                                }
//                                else if (ch == 'B')
//                                {
//                                    type[i][j] = BATTERY;
//                                    rot[i][j] = 0;
//                                }
//                                else
//                                {
//                                    int randomNumber = rand() % 100;
//
//                                    if (randomNumber < 30)
//                                        type[i][j] = STRAIGHT;
//                                    else if (randomNumber < 65)
//                                        type[i][j] = CORNER;
//                                    else if (randomNumber < 90)
//                                        type[i][j] = TEE;
//                                    else
//                                        type[i][j] = CROSS;
//
//                                    rot[i][j] = rand() % 4;
//                                }
//
//                                powered[i][j] = false;
//                            }
//                        }
//
//                        // DUPLICATE 1: START BOARD NETWORK SEARCH
//
//                        int queueR[CELLS];
//                        int queueC[CELLS];
//
//                        int front = 0;
//                        int rear = 0;
//
//                        int sourceR = -1;
//                        int sourceC = -1;
//
//                        batteries = 0;
//                        poweredTiles = 0;
//
//                        for (int i = 0; i < ROWS; i++)
//                        {
//                            for (int j = 0; j < COLS; j++)
//                            {
//                                if (type[i][j] == SOURCE)
//                                {
//                                    sourceR = i;
//                                    sourceC = j;
//                                }
//                            }
//                        }
//
//                        powered[sourceR][sourceC] = true;
//
//                        queueR[rear] = sourceR;
//                        queueC[rear] = sourceC;
//                        rear++;
//
//                        while (front < rear)
//                        {
//                            r = queueR[front];
//                            c = queueC[front];
//                            front++;
//
//                            for (d = 0; d < DIRS; d++)
//                            {
//                                nr = r + ROW_STEP[d];
//                                nc = c + COL_STEP[d];
//
//                                if (nr >= 0 && nr < ROWS &&
//                                    nc >= 0 && nc < COLS)
//                                {
//                                    if (!powered[nr][nc] &&
//                                        BASE_OPEN[type[r][c]][(d - rot[r][c] + 4) % 4] &&
//                                        BASE_OPEN[type[nr][nc]][((d + 2) % 4 - rot[nr][nc] + 4) % 4])
//                                    {
//                                        powered[nr][nc] = true;
//
//                                        queueR[rear] = nr;
//                                        queueC[rear] = nc;
//                                        rear++;
//                                    }
//                                }
//                            }
//                        }
//
//                        for (int i = 0; i < ROWS; i++)
//                        {
//                            for (int j = 0; j < COLS; j++)
//                            {
//                                if (powered[i][j])
//                                {
//                                    if (type[i][j] == BATTERY)
//                                        batteries++;
//                                    else if (type[i][j] != SOURCE)
//                                        poweredTiles++;
//                                }
//                            }
//                        }
//
//                        attempts++;
//
//                    } while (batteries > 0 && attempts < START_TRIES);
//                }
//
//                // GAMEPLAY LOOP 
//
//                bool quitLevel = false;
//                bool levelWon = false;
//                bool levelLost = false;
//
//                int totalStages = 0;
//
//                while (movesLeft > 0 && !quitLevel &&
//                    !levelWon && !levelLost)
//                {
//                    // DISPLAY BOARD 
//
//                    cout << endl;
//                    cout << "========================================" << endl;
//                    cout << "Level: " << LEVEL_NAME[levelIndex] << endl;
//                    cout << "Player: " << playerName << endl;
//                    cout << "Moves Left: " << movesLeft << endl;
//                    cout << "Score: " << score << " / " << target << endl;
//                    cout << "Hints: " << hintsLeft << endl;
//                    cout << "Stages Completed: " << totalStages << endl;
//                    cout << "================ GAME BOARD ================" << endl;
//
//                    cout << "      ";
//
//                    for (int j = 0; j < COLS; j++)
//                        cout << setw(5) << j + 1 << " ";
//
//                    cout << endl;
//
//                    for (int i = 0; i < ROWS; i++)
//                    {
//                        for (int line = 0; line < 3; line++)
//                        {
//                            if (line == 1)
//                                cout << setw(3) << i + 1 << " ";
//                            else
//                                cout << "    ";
//
//                            for (int j = 0; j < COLS; j++)
//                            {
//                                char cell[3][5] = {
//                                    {' ', ' ', ' ', ' ', ' '},
//                                    {' ', ' ', ' ', ' ', ' '},
//                                    {' ', ' ', ' ', ' ', ' '}
//                                };
//
//                                int t = type[i][j];
//                                int rotation = rot[i][j];
//
//                                bool up = BASE_OPEN[t][(UP - rotation + 4) % 4];
//                                bool right = BASE_OPEN[t][(RIGHT - rotation + 4) % 4];
//                                bool down = BASE_OPEN[t][(DOWN - rotation + 4) % 4];
//                                bool left = BASE_OPEN[t][(LEFT - rotation + 4) % 4];
//
//                                if (up)
//                                    cell[0][2] = '|';
//
//                                if (right)
//                                    cell[1][4] = '-';
//
//                                if (down)
//                                    cell[2][2] = '|';
//
//                                if (left)
//                                    cell[1][0] = '-';
//
//                                if (t == SOURCE)
//                                    cell[1][2] = 'S';
//                                else if (t == BATTERY)
//                                    cell[1][2] = 'B';
//                                else if (powered[i][j])
//                                    cell[1][2] = '*';
//                                else if (t == STRAIGHT)
//                                {
//                                    if (up || down)
//                                        cell[1][2] = '|';
//                                    else
//                                        cell[1][2] = '-';
//                                }
//                                else
//                                    cell[1][2] = '+';
//
//                                // COLOURED BOARD DISPLAY 
//
//                                for (int k = 0; k < 5; k++)
//                                {
//                                    char symbol = cell[line][k];
//
//                                    if (symbol != ' ')
//                                    {
//                                        // Source: Bold Purple
//                                        if (t == SOURCE)
//                                        {
//                                            cout << "\033[1;95m";
//                                        }
//
//                                        // Battery: Bold Blue or Green when powered
//                                        else if (t == BATTERY)
//                                        {
//                                            if (powered[i][j])
//                                                cout << "\033[1;92m";
//                                            else
//                                                cout << "\033[1;94m";
//                                        }
//
//                                        // Powered wires: Bright Yellow
//                                        else if (powered[i][j])
//                                        {
//                                            cout << "\033[1;93m";
//                                        }
//
//                                        cout << symbol;
//
//                                        // Reset color
//                                        cout << "\033[0m";
//                                    }
//                                    else
//                                    {
//                                        cout << symbol;
//                                    }
//                                }
//
//                                cout << " ";
//                            }
//
//                            cout << endl;
//                        }
//                    }
//
//                    //  COMMAND INPUT
//
//                    char commandLine[LINE_SIZE];
//                    char tokens[MAX_TOKENS][TOKEN_SIZE];
//
//                    int tokenCount = 0;
//                    int pos = 0;
//                    bool tokenTooLong = false;
//
//                    cout << endl;
//                    cout << "Enter Command (R/S/H/HELP/Q): ";
//
//                    cin.getline(commandLine, LINE_SIZE);
//
//                    if (!cin)
//                        return 0;
//
//                    // Split line into tokens and convert to uppercase
//
//                    while (commandLine[pos] != '\0')
//                    {
//                        while (commandLine[pos] == ' ')
//                            pos++;
//
//                        if (commandLine[pos] == '\0')
//                            break;
//
//                        if (tokenCount >= MAX_TOKENS)
//                        {
//                            tokenTooLong = true;
//                            break;
//                        }
//
//                        int k = 0;
//
//                        while (commandLine[pos] != '\0' &&
//                            commandLine[pos] != ' ')
//                        {
//                            char ch = commandLine[pos];
//
//                            if (k < TOKEN_SIZE - 1)
//                            {
//                                if (ch >= 'a' && ch <= 'z')
//                                    ch = ch - 32;
//
//                                tokens[tokenCount][k] = ch;
//                                k++;
//                            }
//                            else
//                            {
//                                tokenTooLong = true;
//                            }
//
//                            pos++;
//                        }
//
//                        tokens[tokenCount][k] = '\0';
//                        tokenCount++;
//                    }
//
//                    if (tokenCount == 0)
//                    {
//                        cout << "Type a command." << endl;
//                        continue;
//                    }
//
//                    if (tokenTooLong)
//                    {
//                        cout << "Invalid command format." << endl;
//                        continue;
//                    }
//
//                    // HELP COMMAND 
//
//                    if (strcmp(tokens[0], "HELP") == 0)
//                    {
//                        if (tokenCount != 1)
//                        {
//                            cout << "Usage: HELP" << endl;
//                            continue;
//                        }
//
//                        cout << endl;
//                        cout << "========== HOW TO PLAY ==========" << endl;
//                        cout << "OBJECTIVE:" << endl;
//                        cout << "Connect the Source (S) to a Battery (B)." << endl;
//                        cout << "Powered tiles are shown with *." << endl;
//
//                        cout << endl << "TILE TYPES:" << endl;
//                        cout << "I = Straight wire" << endl;
//                        cout << "L = Corner wire" << endl;
//                        cout << "T = T-junction wire" << endl;
//                        cout << "X = Cross wire" << endl;
//                        cout << "S = Source (fixed tile)" << endl;
//                        cout << "B = Battery (fixed tile)" << endl;
//
//                        cout << endl << "COMMANDS:" << endl;
//                        cout << "R row col       - Rotate a tile clockwise" << endl;
//                        cout << "S row col dir   - Swap with neighbour" << endl;
//                        cout << "                 Direction: U, R, D, L" << endl;
//                        cout << "H               - Use a hint" << endl;
//                        cout << "HELP            - Show this help screen" << endl;
//                        cout << "Q               - Quit the current level" << endl;
//
//                        cout << endl << "SCORING:" << endl;
//                        cout << "Each powered wire gives 10 points times multiplier." << endl;
//                        cout << "Each powered battery gives 100 points." << endl;
//                        cout << "Multiplier increases by stage, up to 3." << endl;
//                        cout << "Complete the target score to win." << endl;
//                        cout << "Each remaining move gives 10 bonus points on winning." << endl;
//
//                        cout << endl << "RULES:" << endl;
//                        cout << "Source and Battery cannot be rotated or swapped." << endl;
//                        cout << "Cross tiles cannot be rotated." << endl;
//                        cout << "Identical neighbouring tiles cannot be swapped." << endl;
//                        cout << "Hints do not use a move, but use one hint." << endl;
//                        cout << "You lose when all moves are used." << endl;
//
//                        cout << "=================================" << endl;
//                        continue;
//                    }
//
//                    //  QUIT COMMAND 
//
//                    if (strcmp(tokens[0], "Q") == 0 ||
//                        strcmp(tokens[0], "QUIT") == 0)
//                    {
//                        if (tokenCount != 1)
//                        {
//                            cout << "Usage: Q" << endl;
//                            continue;
//                        }
//
//                        char answer[LINE_SIZE];
//
//                        cout << "Quit this level? Your score will not be saved. (Y/N): ";
//                        cin.getline(answer, LINE_SIZE);
//
//                        for (int i = 0; answer[i] != '\0'; i++)
//                        {
//                            if (answer[i] >= 'a' && answer[i] <= 'z')
//                                answer[i] = answer[i] - 32;
//                        }
//
//                        if (strcmp(answer, "Y") == 0 ||
//                            strcmp(answer, "YES") == 0)
//                        {
//                            quitLevel = true;
//                            cout << "Level abandoned." << endl;
//                        }
//                        else
//                        {
//                            cout << "OK. Back to the game." << endl;
//                        }
//
//                        continue;
//                    }
//
//                    //  HINT COMMAND 
//
//                    if (strcmp(tokens[0], "H") == 0 ||
//                        strcmp(tokens[0], "HINT") == 0)
//                    {
//                        if (tokenCount != 1)
//                        {
//                            cout << "Usage: H" << endl;
//                            continue;
//                        }
//
//                        if (hintsLeft == 0)
//                        {
//                            cout << "No hints left in this level." << endl;
//                            continue;
//                        }
//
//                        hintsLeft--;
//
//                        bool foundCircuit = false;
//
//                        int bestPoweredTiles = poweredTiles;
//
//                        int hintType = -1;
//                        int hintRow = -1;
//                        int hintCol = -1;
//                        int hintDirection = -1;
//
//                        // Try every cell in order:
//                        // Rotate, Swap Right, Swap Down
//
//                        for (int i = 0; i < ROWS && !foundCircuit; i++)
//                        {
//                            for (int j = 0; j < COLS && !foundCircuit; j++)
//                            {
//                                for (int candidate = 0;
//                                    candidate < 3 && !foundCircuit;
//                                    candidate++)
//                                {
//                                    // Copy original board
//
//                                    for (int x = 0; x < ROWS; x++)
//                                    {
//                                        for (int y = 0; y < COLS; y++)
//                                        {
//                                            tType[x][y] = type[x][y];
//                                            tRot[x][y] = rot[x][y];
//                                        }
//                                    }
//
//                                    bool legalMove = true;
//                                    int direction = -1;
//
//                                    // Candidate 0: Rotate
//
//                                    if (candidate == 0)
//                                    {
//                                        if (type[i][j] == SOURCE ||
//                                            type[i][j] == BATTERY ||
//                                            type[i][j] == CROSS)
//                                        {
//                                            legalMove = false;
//                                        }
//                                        else
//                                        {
//                                            tRot[i][j] = (tRot[i][j] + 1) % 4;
//                                        }
//                                    }
//
//                                    // Candidate 1: Swap Right
//
//                                    else if (candidate == 1)
//                                    {
//                                        direction = RIGHT;
//
//                                        int row2 = i;
//                                        int col2 = j + 1;
//
//                                        if (col2 >= COLS)
//                                            legalMove = false;
//
//                                        else if (type[i][j] == SOURCE ||
//                                            type[i][j] == BATTERY ||
//                                            type[row2][col2] == SOURCE ||
//                                            type[row2][col2] == BATTERY)
//                                        {
//                                            legalMove = false;
//                                        }
//                                        else
//                                        {
//                                            bool identical = true;
//
//                                            for (int k = 0; k < DIRS; k++)
//                                            {
//                                                bool firstOpen =
//                                                    BASE_OPEN[type[i][j]]
//                                                    [(k - rot[i][j] + 4) % 4];
//
//                                                bool secondOpen =
//                                                    BASE_OPEN[type[row2][col2]]
//                                                    [(k - rot[row2][col2] + 4) % 4];
//
//                                                if (firstOpen != secondOpen)
//                                                    identical = false;
//                                            }
//
//                                            if (identical)
//                                                legalMove = false;
//                                            else
//                                            {
//                                                int tempType = tType[i][j];
//                                                tType[i][j] = tType[row2][col2];
//                                                tType[row2][col2] = tempType;
//
//                                                int tempRot = tRot[i][j];
//                                                tRot[i][j] = tRot[row2][col2];
//                                                tRot[row2][col2] = tempRot;
//                                            }
//                                        }
//                                    }
//
//                                    // Candidate 2: Swap Down
//
//                                    else if (candidate == 2)
//                                    {
//                                        direction = DOWN;
//
//                                        int row2 = i + 1;
//                                        int col2 = j;
//
//                                        if (row2 >= ROWS)
//                                            legalMove = false;
//
//                                        else if (type[i][j] == SOURCE ||
//                                            type[i][j] == BATTERY ||
//                                            type[row2][col2] == SOURCE ||
//                                            type[row2][col2] == BATTERY)
//                                        {
//                                            legalMove = false;
//                                        }
//                                        else
//                                        {
//                                            bool identical = true;
//
//                                            for (int k = 0; k < DIRS; k++)
//                                            {
//                                                bool firstOpen =
//                                                    BASE_OPEN[type[i][j]]
//                                                    [(k - rot[i][j] + 4) % 4];
//
//                                                bool secondOpen =
//                                                    BASE_OPEN[type[row2][col2]]
//                                                    [(k - rot[row2][col2] + 4) % 4];
//
//                                                if (firstOpen != secondOpen)
//                                                    identical = false;
//                                            }
//
//                                            if (identical)
//                                                legalMove = false;
//                                            else
//                                            {
//                                                int tempType = tType[i][j];
//                                                tType[i][j] = tType[row2][col2];
//                                                tType[row2][col2] = tempType;
//
//                                                int tempRot = tRot[i][j];
//                                                tRot[i][j] = tRot[row2][col2];
//                                                tRot[row2][col2] = tempRot;
//                                            }
//                                        }
//                                    }
//
//                                    if (!legalMove)
//                                        continue;
//
//                                    // HINT NETWORK SEARCH
//
//                                    bool trialPowered[ROWS][COLS];
//
//                                    int queueR[CELLS];
//                                    int queueC[CELLS];
//
//                                    int front = 0;
//                                    int rear = 0;
//
//                                    int sourceR = -1;
//                                    int sourceC = -1;
//
//                                    int trialBatteries = 0;
//                                    int trialTiles = 0;
//
//                                    for (int x = 0; x < ROWS; x++)
//                                    {
//                                        for (int y = 0; y < COLS; y++)
//                                            trialPowered[x][y] = false;
//                                    }
//
//                                    for (int x = 0; x < ROWS; x++)
//                                    {
//                                        for (int y = 0; y < COLS; y++)
//                                        {
//                                            if (tType[x][y] == SOURCE)
//                                            {
//                                                sourceR = x;
//                                                sourceC = y;
//                                            }
//                                        }
//                                    }
//
//                                    trialPowered[sourceR][sourceC] = true;
//
//                                    queueR[rear] = sourceR;
//                                    queueC[rear] = sourceC;
//                                    rear++;
//
//                                    while (front < rear)
//                                    {
//                                        int currentR = queueR[front];
//                                        int currentC = queueC[front];
//                                        front++;
//
//                                        for (int k = 0; k < DIRS; k++)
//                                        {
//                                            int nextR = currentR + ROW_STEP[k];
//                                            int nextC = currentC + COL_STEP[k];
//
//                                            if (nextR >= 0 && nextR < ROWS &&
//                                                nextC >= 0 && nextC < COLS)
//                                            {
//                                                if (!trialPowered[nextR][nextC] &&
//                                                    BASE_OPEN[tType[currentR][currentC]]
//                                                    [(k - tRot[currentR][currentC] + 4) % 4] &&
//                                                    BASE_OPEN[tType[nextR][nextC]]
//                                                    [((k + 2) % 4 - tRot[nextR][nextC] + 4) % 4])
//                                                {
//                                                    trialPowered[nextR][nextC] = true;
//
//                                                    queueR[rear] = nextR;
//                                                    queueC[rear] = nextC;
//                                                    rear++;
//                                                }
//                                            }
//                                        }
//                                    }
//
//                                    for (int x = 0; x < ROWS; x++)
//                                    {
//                                        for (int y = 0; y < COLS; y++)
//                                        {
//                                            if (trialPowered[x][y])
//                                            {
//                                                if (tType[x][y] == BATTERY)
//                                                    trialBatteries++;
//                                                else if (tType[x][y] != SOURCE)
//                                                    trialTiles++;
//                                            }
//                                        }
//                                    }
//
//                                    if (trialBatteries > 0)
//                                    {
//                                        foundCircuit = true;
//
//                                        hintType = candidate;
//                                        hintRow = i;
//                                        hintCol = j;
//                                        hintDirection = direction;
//                                    }
//                                    else if (trialTiles > bestPoweredTiles)
//                                    {
//                                        bestPoweredTiles = trialTiles;
//
//                                        hintType = candidate;
//                                        hintRow = i;
//                                        hintCol = j;
//                                        hintDirection = direction;
//                                    }
//                                }
//                            }
//                        }
//
//                        // SHOW HINT
//
//                        if (foundCircuit)
//                        {
//                            if (hintType == 0)
//                            {
//                                cout << "Hint: R " << hintRow + 1
//                                    << " " << hintCol + 1
//                                    << " completes a circuit." << endl;
//                            }
//                            else
//                            {
//                                cout << "Hint: S " << hintRow + 1
//                                    << " " << hintCol + 1 << " "
//                                    << DIR_LETTER[hintDirection]
//                                    << " completes a circuit." << endl;
//                            }
//                        }
//                        else if (hintType != -1)
//                        {
//                            if (hintType == 0)
//                            {
//                                cout << "Hint: R " << hintRow + 1
//                                    << " " << hintCol + 1;
//                            }
//                            else
//                            {
//                                cout << "Hint: S " << hintRow + 1
//                                    << " " << hintCol + 1 << " "
//                                    << DIR_LETTER[hintDirection];
//                            }
//
//                            cout << " grows the powered network to "
//                                << bestPoweredTiles << " tiles." << endl;
//                        }
//                        else
//                        {
//                            cout << "Hint: no single move helps. Try to build a path toward a battery." << endl;
//                        }
//
//                        continue;
//                    }
//
//                    //  ROTATE COMMAND 
//
//                    bool acceptedMove = false;
//
//                    if (strcmp(tokens[0], "R") == 0 ||
//                        strcmp(tokens[0], "ROTATE") == 0)
//                    {
//                        if (tokenCount != 3)
//                        {
//                            cout << "Usage: R row col." << endl;
//                            continue;
//                        }
//
//                        bool numbersValid = true;
//
//                        for (int i = 0; i < 2; i++)
//                        {
//                            if (tokens[i + 1][0] == '\0')
//                                numbersValid = false;
//
//                            for (int j = 0; tokens[i + 1][j] != '\0'; j++)
//                            {
//                                if (tokens[i + 1][j] < '0' ||
//                                    tokens[i + 1][j] > '9')
//                                {
//                                    numbersValid = false;
//                                }
//                            }
//                        }
//
//                        if (!numbersValid)
//                        {
//                            cout << "Usage: R row col." << endl;
//                            continue;
//                        }
//
//                        int row = atoi(tokens[1]);
//                        int col = atoi(tokens[2]);
//
//                        if (row < 1 || row > ROWS ||
//                            col < 1 || col > COLS)
//                        {
//                            cout << "Row and column must be 1 to 8." << endl;
//                            continue;
//                        }
//
//                        row--;
//                        col--;
//
//                        if (type[row][col] == SOURCE ||
//                            type[row][col] == BATTERY)
//                        {
//                            cout << "That tile is fixed and cannot be rotated." << endl;
//                            continue;
//                        }
//
//                        if (type[row][col] == CROSS)
//                        {
//                            cout << "A cross looks the same in every direction." << endl;
//                            continue;
//                        }
//
//                        rot[row][col] = (rot[row][col] + 1) % 4;
//
//                        cout << "OK. Rotated the tile at row "
//                            << row + 1 << ", column " << col + 1 << "." << endl;
//
//                        acceptedMove = true;
//                    }
//
//                    //  SWAP COMMAND 
//
//                    else if (strcmp(tokens[0], "S") == 0 ||
//                        strcmp(tokens[0], "SWAP") == 0)
//                    {
//                        if (tokenCount != 4)
//                        {
//                            cout << "Usage: S row col U/D/L/R." << endl;
//                            continue;
//                        }
//
//                        bool numbersValid = true;
//
//                        for (int i = 0; i < 2; i++)
//                        {
//                            if (tokens[i + 1][0] == '\0')
//                                numbersValid = false;
//
//                            for (int j = 0; tokens[i + 1][j] != '\0'; j++)
//                            {
//                                if (tokens[i + 1][j] < '0' ||
//                                    tokens[i + 1][j] > '9')
//                                {
//                                    numbersValid = false;
//                                }
//                            }
//                        }
//
//                        if (!numbersValid)
//                        {
//                            cout << "Usage: S row col U/D/L/R." << endl;
//                            continue;
//                        }
//
//                        int row = atoi(tokens[1]);
//                        int col = atoi(tokens[2]);
//
//                        if (row < 1 || row > ROWS ||
//                            col < 1 || col > COLS)
//                        {
//                            cout << "Both tiles must be on the board." << endl;
//                            continue;
//                        }
//
//                        row--;
//                        col--;
//
//                        int direction = -1;
//
//                        if (strcmp(tokens[3], "U") == 0 ||
//                            strcmp(tokens[3], "UP") == 0)
//                            direction = UP;
//
//                        else if (strcmp(tokens[3], "R") == 0 ||
//                            strcmp(tokens[3], "RIGHT") == 0)
//                            direction = RIGHT;
//
//                        else if (strcmp(tokens[3], "D") == 0 ||
//                            strcmp(tokens[3], "DOWN") == 0)
//                            direction = DOWN;
//
//                        else if (strcmp(tokens[3], "L") == 0 ||
//                            strcmp(tokens[3], "LEFT") == 0)
//                            direction = LEFT;
//
//                        if (direction == -1)
//                        {
//                            cout << "Usage: S row col U/D/L/R." << endl;
//                            continue;
//                        }
//
//                        int row2 = row + ROW_STEP[direction];
//                        int col2 = col + COL_STEP[direction];
//
//                        if (row2 < 0 || row2 >= ROWS ||
//                            col2 < 0 || col2 >= COLS)
//                        {
//                            cout << "Both tiles must be on the board." << endl;
//                            continue;
//                        }
//
//                        if (type[row][col] == SOURCE ||
//                            type[row][col] == BATTERY ||
//                            type[row2][col2] == SOURCE ||
//                            type[row2][col2] == BATTERY)
//                        {
//                            cout << "Fixed tiles (S and B) cannot be swapped." << endl;
//                            continue;
//                        }
//
//                        bool identical = true;
//
//                        for (int k = 0; k < DIRS; k++)
//                        {
//                            bool firstOpen =
//                                BASE_OPEN[type[row][col]]
//                                [(k - rot[row][col] + 4) % 4];
//
//                            bool secondOpen =
//                                BASE_OPEN[type[row2][col2]]
//                                [(k - rot[row2][col2] + 4) % 4];
//
//                            if (firstOpen != secondOpen)
//                                identical = false;
//                        }
//
//                        if (identical)
//                        {
//                            cout << "The two tiles are identical and cannot be swapped." << endl;
//                            continue;
//                        }
//
//                        int tempType = type[row][col];
//                        type[row][col] = type[row2][col2];
//                        type[row2][col2] = tempType;
//
//                        int tempRot = rot[row][col];
//                        rot[row][col] = rot[row2][col2];
//                        rot[row2][col2] = tempRot;
//
//                        cout << "OK. Swapped the tile at row "
//                            << row + 1 << ", column " << col + 1
//                            << " with its neighbour." << endl;
//
//                        acceptedMove = true;
//                    }
//                    else
//                    {
//                        cout << "Unknown command. Type HELP for the list." << endl;
//                        continue;
//                    }
//
//                    // AFTER ACCEPTED MOVE 
//
//                    if (acceptedMove)
//                    {
//                        movesLeft--;
//
//                        int stage = 0;
//
//                        // DUPLICATE 2: NETWORK SEARCH AFTER MOVE
//
//                        for (int i = 0; i < ROWS; i++)
//                        {
//                            for (int j = 0; j < COLS; j++)
//                                powered[i][j] = false;
//                        }
//
//                        int queueR[CELLS];
//                        int queueC[CELLS];
//
//                        int front = 0;
//                        int rear = 0;
//
//                        int sourceR = -1;
//                        int sourceC = -1;
//
//                        batteries = 0;
//                        poweredTiles = 0;
//
//                        for (int i = 0; i < ROWS; i++)
//                        {
//                            for (int j = 0; j < COLS; j++)
//                            {
//                                if (type[i][j] == SOURCE)
//                                {
//                                    sourceR = i;
//                                    sourceC = j;
//                                }
//                            }
//                        }
//
//                        powered[sourceR][sourceC] = true;
//
//                        queueR[rear] = sourceR;
//                        queueC[rear] = sourceC;
//                        rear++;
//
//                        while (front < rear)
//                        {
//                            r = queueR[front];
//                            c = queueC[front];
//                            front++;
//
//                            for (d = 0; d < DIRS; d++)
//                            {
//                                nr = r + ROW_STEP[d];
//                                nc = c + COL_STEP[d];
//
//                                if (nr >= 0 && nr < ROWS &&
//                                    nc >= 0 && nc < COLS)
//                                {
//                                    if (!powered[nr][nc] &&
//                                        BASE_OPEN[type[r][c]][(d - rot[r][c] + 4) % 4] &&
//                                        BASE_OPEN[type[nr][nc]][((d + 2) % 4 - rot[nr][nc] + 4) % 4])
//                                    {
//                                        powered[nr][nc] = true;
//
//                                        queueR[rear] = nr;
//                                        queueC[rear] = nc;
//                                        rear++;
//                                    }
//                                }
//                            }
//                        }
//
//                        for (int i = 0; i < ROWS; i++)
//                        {
//                            for (int j = 0; j < COLS; j++)
//                            {
//                                if (powered[i][j])
//                                {
//                                    if (type[i][j] == BATTERY)
//                                        batteries++;
//                                    else if (type[i][j] != SOURCE)
//                                        poweredTiles++;
//                                }
//                            }
//                        }
//
//                        cout << "Moves remaining: " << movesLeft << endl;
//                        cout << "Powered wire tiles: " << poweredTiles << endl;
//                        cout << "Powered batteries: " << batteries << endl;
//
//                        // ================= CASCADE AND SCORING =================
//
//                        while (batteries > 0 && stage < MAX_STAGES)
//                        {
//                            stage++;
//                            totalStages++;
//
//                            int multiplier = stage;
//
//                            if (multiplier > MAX_MULTIPLIER)
//                                multiplier = MAX_MULTIPLIER;
//
//                            int stagePoints =
//                                poweredTiles * POINTS_PER_TILE * multiplier
//                                + batteries * POINTS_BATTERY;
//
//                            score += stagePoints;
//
//                            cout << endl;
//                            cout << "========== STAGE " << stage << " ==========" << endl;
//                            cout << "Powered wire tiles: " << poweredTiles << endl;
//                            cout << "Powered batteries: " << batteries << endl;
//                            cout << "Multiplier: x" << multiplier << endl;
//                            cout << "Stage points: " << stagePoints << endl;
//                            cout << "Total score: " << score << endl;
//
//                            // Replace powered wires with random tiles
//
//                            for (int i = 0; i < ROWS; i++)
//                            {
//                                for (int j = 0; j < COLS; j++)
//                                {
//                                    if (powered[i][j] &&
//                                        type[i][j] != SOURCE &&
//                                        type[i][j] != BATTERY)
//                                    {
//                                        int randomNumber = rand() % 100;
//
//                                        if (randomNumber < 30)
//                                            type[i][j] = STRAIGHT;
//                                        else if (randomNumber < 65)
//                                            type[i][j] = CORNER;
//                                        else if (randomNumber < 90)
//                                            type[i][j] = TEE;
//                                        else
//                                            type[i][j] = CROSS;
//
//                                        rot[i][j] = rand() % 4;
//                                    }
//                                }
//                            }
//
//                            // DUPLICATE 3: NETWORK SEARCH AFTER CASCADE
//
//                            for (int i = 0; i < ROWS; i++)
//                            {
//                                for (int j = 0; j < COLS; j++)
//                                    powered[i][j] = false;
//                            }
//
//                            front = 0;
//                            rear = 0;
//
//                            sourceR = -1;
//                            sourceC = -1;
//
//                            batteries = 0;
//                            poweredTiles = 0;
//
//                            for (int i = 0; i < ROWS; i++)
//                            {
//                                for (int j = 0; j < COLS; j++)
//                                {
//                                    if (type[i][j] == SOURCE)
//                                    {
//                                        sourceR = i;
//                                        sourceC = j;
//                                    }
//                                }
//                            }
//
//                            powered[sourceR][sourceC] = true;
//
//                            queueR[rear] = sourceR;
//                            queueC[rear] = sourceC;
//                            rear++;
//
//                            while (front < rear)
//                            {
//                                r = queueR[front];
//                                c = queueC[front];
//                                front++;
//
//                                for (d = 0; d < DIRS; d++)
//                                {
//                                    nr = r + ROW_STEP[d];
//                                    nc = c + COL_STEP[d];
//
//                                    if (nr >= 0 && nr < ROWS &&
//                                        nc >= 0 && nc < COLS)
//                                    {
//                                        if (!powered[nr][nc] &&
//                                            BASE_OPEN[type[r][c]][(d - rot[r][c] + 4) % 4] &&
//                                            BASE_OPEN[type[nr][nc]][((d + 2) % 4 - rot[nr][nc] + 4) % 4])
//                                        {
//                                            powered[nr][nc] = true;
//
//                                            queueR[rear] = nr;
//                                            queueC[rear] = nc;
//                                            rear++;
//                                        }
//                                    }
//                                }
//                            }
//
//                            for (int i = 0; i < ROWS; i++)
//                            {
//                                for (int j = 0; j < COLS; j++)
//                                {
//                                    if (powered[i][j])
//                                    {
//                                        if (type[i][j] == BATTERY)
//                                            batteries++;
//                                        else if (type[i][j] != SOURCE)
//                                            poweredTiles++;
//                                    }
//                                }
//                            }
//
//                            cout << "Next powered wire tiles: "
//                                << poweredTiles << endl;
//                            cout << "Next powered batteries: "
//                                << batteries << endl;
//                        }
//
//                        if (stage == 0)
//                            cout << "No circuit yet." << endl;
//
//                        //  WIN CHECK
//
//                        if (score >= target)
//                        {
//                            int bonus = movesLeft * BONUS_PER_MOVE;
//                            score += bonus;
//
//                            cout << endl;
//                            cout << "====================================" << endl;
//                            cout << "           LEVEL COMPLETED!         " << endl;
//                            cout << "====================================" << endl;
//
//                            cout << "Player: " << playerName << endl;
//                            cout << "Level: " << LEVEL_NAME[levelIndex] << endl;
//                            cout << "Stages completed: " << totalStages << endl;
//                            cout << "Remaining moves: " << movesLeft << endl;
//                            cout << "Move bonus: " << bonus << endl;
//                            cout << "Final score: " << score << endl;
//
//                            levelWon = true;
//
//                            //  INSERT HIGH SCORE 
//
//                            int insertPosition = 0;
//
//                            while (insertPosition < highCount &&
//                                score <= highScores[insertPosition])
//                            {
//                                insertPosition++;
//                            }
//
//                            if (insertPosition < MAX_SCORES)
//                            {
//                                int lastPosition = highCount;
//
//                                if (lastPosition >= MAX_SCORES)
//                                    lastPosition = MAX_SCORES - 1;
//
//                                for (int i = lastPosition;
//                                    i > insertPosition; i--)
//                                {
//                                    highScores[i] = highScores[i - 1];
//                                    highLevels[i] = highLevels[i - 1];
//
//                                    strcpy(highNames[i], highNames[i - 1]);
//                                }
//
//                                highScores[insertPosition] = score;
//                                highLevels[insertPosition] = level;
//
//                                strcpy(highNames[insertPosition], playerName);
//
//                                if (highCount < MAX_SCORES)
//                                    highCount++;
//                            }
//
//                            cout << "Your score has been added to the high-score table." << endl;
//                            break;
//                        }
//
//                        //  LOSS CHECK 
//
//                        if (movesLeft == 0)
//                        {
//                            levelLost = true;
//
//                            cout << endl;
//                            cout << "====================================" << endl;
//                            cout << "             OUT OF MOVES!          " << endl;
//                            cout << "====================================" << endl;
//                            cout << "Level: " << LEVEL_NAME[levelIndex] << endl;
//                            cout << "Final score: " << score << endl;
//                            cout << "Target score: " << target << endl;
//                            cout << "Level not completed." << endl;
//                            break;
//                        }
//                    }
//                }
//
//                if (quitLevel)
//                    cout << "Returning to Level Menu." << endl;
//            }
//        }
//
//        //  HOW TO PLAY SCREEN 
//
//        else if (choice == 2)
//        {
//            cout << endl;
//            cout << "====================================" << endl;
//            cout << "             HOW TO PLAY            " << endl;
//            cout << "====================================" << endl;
//
//            cout << endl << "1. OBJECTIVE" << endl;
//            cout << "Connect the Source (S) to one or more Batteries (B)." << endl;
//            cout << "When a battery receives power, a circuit is completed." << endl;
//            cout << "Your goal is to reach the target score before moves run out." << endl;
//
//            cout << endl << "2. TILE TYPES" << endl;
//            cout << "I = Straight wire" << endl;
//            cout << "L = Corner wire" << endl;
//            cout << "T = T-junction wire" << endl;
//            cout << "X = Cross wire" << endl;
//            cout << "S = Source" << endl;
//            cout << "B = Battery" << endl;
//            cout << "* = Powered wire" << endl;
//
//            cout << endl << "3. ROTATE COMMAND" << endl;
//            cout << "Use R followed by row and column." << endl;
//            cout << "Example: R 3 4" << endl;
//            cout << "This rotates the selected tile clockwise." << endl;
//
//            cout << endl << "4. SWAP COMMAND" << endl;
//            cout << "Use S followed by row, column and direction." << endl;
//            cout << "Example: S 3 4 R" << endl;
//            cout << "Directions: U = Up, R = Right, D = Down, L = Left." << endl;
//            cout << "The selected tile swaps with its neighbour." << endl;
//
//            cout << endl << "5. HINT COMMAND" << endl;
//            cout << "Use H to get a hint." << endl;
//            cout << "Hints do not consume a move." << endl;
//            cout << "Each level has a limited number of hints." << endl;
//
//            cout << endl << "6. SCORING" << endl;
//            cout << "Each powered wire tile gives 10 points multiplied by stage multiplier." << endl;
//            cout << "Each powered battery gives 100 points." << endl;
//            cout << "Stage multiplier increases up to x3." << endl;
//            cout << "Each remaining move gives 10 bonus points when you win." << endl;
//
//            cout << endl << "7. GAME RULES" << endl;
//            cout << "Source and Battery tiles cannot be moved." << endl;
//            cout << "Cross tiles cannot be rotated." << endl;
//            cout << "Identical tiles cannot be swapped." << endl;
//            cout << "Only accepted rotate and swap moves consume a move." << endl;
//            cout << "You lose if your moves reach zero before the target score." << endl;
//
//            cout << endl << "8. COMMAND LIST" << endl;
//            cout << "R row col       - Rotate" << endl;
//            cout << "S row col dir   - Swap" << endl;
//            cout << "H               - Hint" << endl;
//            cout << "HELP            - Show commands during a level" << endl;
//            cout << "Q               - Quit current level" << endl;
//
//            cout << "====================================" << endl;
//        }
//
//        //  HIGH SCORES 
//
//        else if (choice == 3)
//        {
//            cout << endl;
//            cout << "====================================" << endl;
//            cout << "              HIGH SCORES           " << endl;
//            cout << "====================================" << endl;
//
//            if (highCount == 0)
//            {
//                cout << "No levels completed yet." << endl;
//            }
//            else
//            {
//                cout << left
//                    << setw(8) << "Rank"
//                    << setw(22) << "Player"
//                    << setw(12) << "Score"
//                    << "Level" << endl;
//
//                cout << "--------------------------------------------" << endl;
//
//                for (int i = 0; i < highCount; i++)
//                {
//                    cout << left
//                        << setw(8) << i + 1
//                        << setw(22) << highNames[i]
//                        << setw(12) << highScores[i]
//                        << LEVEL_NAME[highLevels[i] - 1]
//                        << endl;
//                }
//            }
//
//            cout << "====================================" << endl;
//            cout << "Note: High scores are stored only while the program is running." << endl;
//        }
//
//        //  EXIT 
//
//        else if (choice == 0)
//        {
//            cout << endl;
//            cout << "Thank you for playing Circuit Cascade!" << endl;
//            break;
//        }
//
//        else
//        {
//            cout << "Invalid choice. Please try again." << endl;
//        }
//    }
//
//    return 0;
//}
