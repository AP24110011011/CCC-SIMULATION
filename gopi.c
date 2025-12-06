#include <stdio.h>

#define MAX_RALLIES 100

int main() {
    int rallies[MAX_RALLIES];
    int rCount = 0;
    int p1 = 0, p2 = 0;
    int gameOver = 0;

    int curStreak1 = 0, curStreak2 = 0;
    int bestStreak1 = 0, bestStreak2 = 0;

    int maxLeadP1 = 0, maxLeadP2 = 0;

    printf("=== BADMINTON MATCH RALLY SIMULATION ===\n");
    printf("Enter rally winners as 1 (Player 1) or 2 (Player 2).\n");
    printf("Scoring: to 21, win by 2, max 30.\n\n");

    while (!gameOver && rCount < MAX_RALLIES) {
        int w;
        printf("Rally %d winner (1 or 2): ", rCount + 1);
        if (scanf("%d", &w) != 1) {
            printf("Invalid input. Exiting.\n");
            return 0;
        }

        if (w != 1 && w != 2) {
            printf("Invalid winner. Enter 1 or 2 only.\n");
            continue;
        }

        rallies[rCount] = w;
        rCount++;

        if (w == 1) {
            p1++;
            curStreak1++;
            curStreak2 = 0;
            if (curStreak1 > bestStreak1) bestStreak1 = curStreak1;
        } else {
            p2++;
            curStreak2++;
            curStreak1 = 0;
            if (curStreak2 > bestStreak2) bestStreak2 = curStreak2;
        }

        int lead1 = p1 - p2;
        int lead2 = p2 - p1;
        if (lead1 > maxLeadP1) maxLeadP1 = lead1;
        if (lead2 > maxLeadP2) maxLeadP2 = lead2;

        if ((p1 >= 21 || p2 >= 21) && (p1 >= p2 + 2 || p2 >= p1 + 2)) {
            gameOver = 1;
        }
        if ((p1 == 30 || p2 == 30) && !gameOver) {
            gameOver = 1;
        }

        printf("Current score: Player 1 = %d, Player 2 = %d\n\n", p1, p2);
    }

    if (!gameOver) {
        printf("\nGame did not finish within %d rallies.\n", MAX_RALLIES);
        return 0;
    }

    printf("\n===== FINAL RESULT =====\n");
    printf("Final score: Player 1 %d - %d Player 2\n", p1, p2);

    int winner;
    if (p1 > p2) {
        winner = 1;
        printf("Winner: Player 1\n");
    } else {
        winner = 2;
        printf("Winner: Player 2\n");
    }

    printf("\nLongest rally streaks:\n");
    printf("Player 1: %d points in a row\n", bestStreak1);
    printf("Player 2: %d points in a row\n", bestStreak2);

    int comeback = 0;
    if (winner == 1 && maxLeadP2 >= 5) comeback = 1;
    if (winner == 2 && maxLeadP1 >= 5) comeback = 1;

    if (comeback)
        printf("\nCOMEBACK! Winner was trailing by 5 or more at some point.\n");
    else
        printf("\nNo major comeback detected.\n");

    printf("\nRally sequence (1 = P1, 2 = P2):\n");
    for (int i = 0; i < rCount; i++) {
        printf("%d ", rallies[i]);
        if ((i + 1) % 20 == 0) printf("\n");
    }
    printf("\n");

    return 0;
}