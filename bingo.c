#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

// ANSI color codes (foreground and background)
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"
#define BG_RED  "\033[41m"
#define BG_GREEN "\033[42m"
#define BG_YELLOW "\033[43m"
#define BG_BLUE "\033[44m"
#define BG_MAGENTA "\033[45m"
#define BG_CYAN "\033[46m"

// Structure for Bingo card
struct BingoCard {
    int numbers[25];
    int marked[25];
};

// Clear screen
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// Simulated sound effect (beep)
void playSound(int type) {
    if (type == 1) { // Short beep for number selection
        printf("\a");
    } else if (type == 2) { // Double beep for win
        printf("\a");
        printf("\a");
    }
}

// ASCII Art Banner with background
void printBigWelcome() {
    printf(BOLD CYAN BG_RED "\n");
    printf(" __        __   _                                             \n");
    printf(" \\ \\      / /| | ___ ___  _ __ ___   ___                    \n");
    printf("  \\ \\/\\ / / _ \\ |/ _/ _ \\| ' ` _ \\ / _                  \n");
    printf("   \\ V  V /  / | (| () | | | | | |  __/                    \n");
    printf("    \\/\\/ \\||\\\\/|| || ||_                                 \n");
    printf("                                                              \n" RESET);
}

// Print big X with background
void printBigX() {
    const char* xLines[] = {
        "X       X",
        " X     X ",
        "  X   X  ",
        "   X X   ",
        "    X    ",
        "   X X   ",
        "  X   X  ",
        " X     X ",
        "X       X"
    };
    for (int i = 0; i < 9; ++i) {
        printf(BOLD GREEN BG_MAGENTA "%s\n" RESET, xLines[i]);
    }
}

// Create Bingo card
struct BingoCard createBingoCard() {
    struct BingoCard card;
    int nums[25];

    for (int i = 0; i < 25; ++i) {
        nums[i] = i + 1;
        card.marked[i] = 0;
    }

    for (int i = 0; i < 25; ++i) {
        int j = rand() % 25;
        int temp = nums[i];
        nums[i] = nums[j];
        nums[j] = temp;
    }

    for (int i = 0; i < 25; ++i)
        card.numbers[i] = nums[i];

    return card;
}

// Display Bingo card with colorful background
void displayCard(struct BingoCard card) {
    printf(BG_CYAN "=============================\n" RESET);
    printf(BLUE BG_YELLOW "+-----+-----+-----+-----+-----+\n" RESET);
    for (int i = 0; i < 25; ++i) {
        if (card.marked[i])
            printf(GREEN BG_RED "| %2s " RESET, "X");
        else
            printf(YELLOW BG_BLUE "| %2d " RESET, card.numbers[i]);

        if ((i + 1) % 5 == 0) {
            printf("|\n");
            printf(BLUE BG_YELLOW "+-----+-----+-----+-----+-----+\n" RESET);
        }
    }
    printf(BG_CYAN "=============================\n" RESET);
}

// Track drawn number
void trackNumber(struct BingoCard* card, int number) {
    for (int i = 0; i < 25; ++i)
        if (card->numbers[i] == number)
            card->marked[i] = 1;
}

// Check win condition
int hasBingo(struct BingoCard* card) {
    for (int i = 0; i < 5; ++i) {
        if (card->marked[i*5] && card->marked[i*5+1] && card->marked[i*5+2] && card->marked[i*5+3] && card->marked[i*5+4])
            return 1;
    }
    for (int i = 0; i < 5; ++i) {
        if (card->marked[i] && card->marked[i+5] && card->marked[i+10] && card->marked[i+15] && card->marked[i+20])
            return 1;
    }
    if (card->marked[0] && card->marked[6] && card->marked[12] && card->marked[18] && card->marked[24])
        return 1;
    if (card->marked[4] && card->marked[8] && card->marked[12] && card->marked[16] && card->marked[20])
        return 1;
    return 0;
}

// Check if a string is empty or only whitespace
int isEmptyOrWhitespace(const char* str) {
    while (*str) {
        if (!isspace(*str))
            return 0;
        str++;
    }
    return 1;
}

// Save winner's name to file
void saveGameResult(char* winner) {
    if (winner == NULL || strlen(winner) == 0 || isEmptyOrWhitespace(winner)) {
        printf(RED BG_YELLOW "Error: Winner name is invalid or empty.\n" RESET);
        return;
    }

    FILE* file = fopen("bingo_winners.txt", "a");
    if (file == NULL) {
        printf(RED BG_YELLOW "Error: Could not open bingo_winners.txt.\n" RESET);
        return;
    }

    if (fprintf(file, "%s\n", winner) < 0) {
        printf(RED BG_YELLOW "Error: Failed to write to bingo_winners.txt.\n" RESET);
        fclose(file);
        return;
    }

    if (fflush(file) != 0) {
        printf(RED BG_YELLOW "Error: Failed to flush data to bingo_winners.txt.\n" RESET);
    }

    if (fclose(file) != 0) {
        printf(RED BG_YELLOW "Error: Failed to close bingo_winners.txt.\n" RESET);
        return;
    }

    printf(GREEN BG_CYAN "Winner's name '%s' saved to bingo_winners.txt\n" RESET, winner);
}

// Display leaderboard with background
void displayLeaderboard() {
    clearScreen();
    printf(BOLD CYAN BG_MAGENTA "\n=== Leaderboard ===\n" RESET);
    FILE* file = fopen("bingo_winners.txt", "r");
    if (file == NULL) {
        printf(YELLOW BG_BLUE "No winners yet!\n" RESET);
        return;
    }

    char name[50];
    int count = 0;
    while (fgets(name, sizeof(name), file) && count < 5) {
        name[strcspn(name, "\n")] = 0;
        printf(BOLD GREEN BG_CYAN "%d. %s\n" RESET, count + 1, name);
        count++;
    }
    fclose(file);
    printf(BG_MAGENTA "====================\n" RESET);
    printf("\nPress Enter to continue...");
    getchar();
}

// Countdown before game starts
void startCountdown() {
    printf(BOLD MAGENTA BG_YELLOW "\nGame starts in...\n" RESET);
    for (int i = 3; i >= 1; --i) {
        printf(BOLD YELLOW BG_CYAN "%d...\a\n" RESET, i);
    }
    printf(GREEN BG_BLUE "Go!\n\n" RESET);
    playSound(1);
}

// Welcome and rules with background
void displayWelcome(char* player1, char* player2) {
    clearScreen();
    printBigWelcome();

    do {
        printf(BOLD YELLOW BG_BLUE "Enter Player 1 Name: " RESET);
        fgets(player1, 50, stdin);
        player1[strcspn(player1, "\n")] = 0;
        if (isEmptyOrWhitespace(player1)) {
            printf(RED BG_YELLOW "Error: Player 1 name cannot be empty or only whitespace.\n" RESET);
        }
    } while (isEmptyOrWhitespace(player1));

    do {
        printf(BOLD YELLOW BG_BLUE "Enter Player 2 Name: " RESET);
        fgets(player2, 50, stdin);
        player2[strcspn(player2, "\n")] = 0;
        if (isEmptyOrWhitespace(player2)) {
            printf(RED BG_YELLOW "Error: Player 2 name cannot be empty or only whitespace.\n" RESET);
        }
    } while (isEmptyOrWhitespace(player2));

    clearScreen();
    printBigWelcome();
    printf(BOLD GREEN BG_CYAN "Hello %s and %s!\n\n" RESET, player1, player2);

    printf(BOLD CYAN BG_MAGENTA "Game Rules:\n" RESET);
    printf(BOLD YELLOW BG_BLUE "1. Each player has a 5x5 card with numbers from 1 to 25.\n" RESET);
    printf(BOLD YELLOW BG_BLUE "2. Take turns picking a number to mark.\n" RESET);
    printf(BOLD YELLOW BG_BLUE "3. First to mark a full row or column wins.\n\n" RESET);

    printf(BOLD BLUE BG_YELLOW "Press Enter to view leaderboard or start game..." RESET);
    getchar();
    displayLeaderboard();
    startCountdown();
}

// Display called numbers
void displayCalledNumbers(int called[], int count) {
    printf(BOLD CYAN BG_GREEN "Called Numbers: " RESET);
    if (count == 0) {
        printf(YELLOW "None" RESET);
    } else {
        for (int i = 0; i < count; ++i) {
            printf(YELLOW "%d " RESET, called[i]);
        }
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    char playAgain;

    do {
        char player1[50], player2[50];
        displayWelcome(player1, player2);

        struct BingoCard card1 = createBingoCard();
        struct BingoCard card2 = createBingoCard();

        int currentPlayer = 1, number;
        int calledNumbers[25] = {0}; // Track called numbers
        int calledCount = 0;
        int turnCount = 0;

        while (1) {
            clearScreen();
            turnCount++;
            printf(BOLD CYAN BG_MAGENTA "Turn %d: %s's Turn\n" RESET, turnCount, currentPlayer == 1 ? player1 : player2);
            printf(BG_CYAN "---------------------------\n" RESET);

            if (currentPlayer == 1)
                displayCard(card1);
            else
                displayCard(card2);

            displayCalledNumbers(calledNumbers, calledCount);

            printf(BOLD YELLOW BG_BLUE "\n%s, enter a number (1 to 25): " RESET,
                   currentPlayer == 1 ? player1 : player2);
            scanf("%d", &number);
            getchar();

            if (number < 1 || number > 25) {
                printf(RED BG_YELLOW "Invalid number! Try again.\n" RESET);
                playSound(1);
                printf(BOLD BLUE BG_CYAN "\nPress Enter to continue..." RESET);
                getchar();
                continue;
            }

            // Check if number was already called
            int alreadyCalled = 0;
            for (int i = 0; i < calledCount; ++i) {
                if (calledNumbers[i] == number) {
                    alreadyCalled = 1;
                    break;
                }
            }
            if (alreadyCalled) {
                printf(RED BG_YELLOW "Number %d already called! Try again.\n" RESET, number);
                playSound(1);
                printf(BOLD BLUE BG_CYAN "\nPress Enter to continue..." RESET);
                getchar();
                continue;
            }

            // Add to called numbers
            calledNumbers[calledCount++] = number;

            trackNumber(&card1, number);
            trackNumber(&card2, number);
            playSound(1);

            if (hasBingo(&card1)) {
                clearScreen();
                printf(BOLD GREEN BG_CYAN "\n%s has achieved BINGO! \n" RESET, player1);
                displayCard(card1);
                printBigX();
                printf(BOLD MAGENTA BG_YELLOW "\nCONGRATULATIONS %s, YOU WIN THE GAME!\n\n" RESET, player1);
                playSound(2);
                saveGameResult(player1);
                break;
            }
            if (hasBingo(&card2)) {
                clearScreen();
                printf(BOLD GREEN BG_CYAN "\n%s has achieved BINGO! \n" RESET, player2);
                displayCard(card2);
                printBigX();
                printf(BOLD MAGENTA BG_YELLOW "\nCONGRATULATIONS %s, YOU WIN THE GAME! \n\n" RESET, player2);
                playSound(2);
                saveGameResult(player2);
                break;
            }

            printf(BOLD BLUE BG_CYAN "\nPress Enter to continue..." RESET);
            getchar();
            currentPlayer = (currentPlayer == 1) ? 2 : 1;
        }

        printf(BOLD YELLOW BG_BLUE "\nPlay again? (y/n): " RESET);
        playAgain = tolower(getchar());
        getchar();
    } while (playAgain == 'y');

    printf(BOLD CYAN BG_MAGENTA "\nThanks for playing! Goodbye!\n" RESET);
    return 0;
}
