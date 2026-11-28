#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROUNDS 13   // Total number of rounds in the game
#define DICE 5      // Number of dice used

// Function declarations
void Roll_dice(int dice[]);                         // Fills array with random dice values (1-6)
void Print_dice(int dice[]);                        // Displays current dice values
void Hold_dice(int dice[], int hold[]);             // Re-rolls remaining dice
void Decide_hold_AI(int dice[], int hold[]);        // AI chooses which dice to keep
int Count_occurrences(int dice[], int num);         // Counts how many times number appears in dice
int Calculate_score(int dice[], int category);      // Calculates score for chosen category
int Select_best_category(int dice[], int usedCategories[]); // AI picks highest-value available category
void Play_turn(int player, int *scores, int usedCategories[]); // Manages one player's turn
int Calculate_total_score(int scores[]);            // Sums all category scores

int main() {
    srand(time(NULL));
    int player1_scores[13] = {0}, player2_scores[13] = {0};  // Store scores for each category
    int player1_used[13] = {0}, player2_used[13] = {0};      // Track used categories

    printf("Let's play Yahtzee!\n");
    for (int i = 0; i < ROUNDS; i++) {              // Main game loop for 13 rounds
        printf("\nRound %d\n", i + 1);
        Play_turn(1, player1_scores, player1_used); // Player 1's turn
        Play_turn(2, player2_scores, player2_used); // Player 2's turn
    }

    // Calculate and display final results
    int player1_total = Calculate_total_score(player1_scores);
    int player2_total = Calculate_total_score(player2_scores);

    printf("\nFinal Scores:\n");
    printf("Player 1: %d\n", player1_total);
    printf("Player 2: %d\n", player2_total);

    // Determine and announce winner
    if (player1_total > player2_total) {
        printf("Player 1 wins!\n");
    } else if (player2_total > player1_total) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}

void Roll_dice(int dice[]) {
    for (int i = 0; i < DICE; i++) {
        dice[i] = rand() % 6 + 1;
    }
}

void Print_dice(int dice[]) {
    for (int i = 0; i < DICE; i++) {
        printf("%d ", dice[i]);
    }
    printf("\n");
}

void Hold_dice(int dice[], int hold[]) {
    for (int i = 0; i < DICE; i++) {
        if (!hold[i]) {
            dice[i] = rand() % 6 + 1;
        }
    }
}

void Decide_hold_AI(int dice[], int hold[]) {
    int occurrences[7] = {0}; // Array to store the count of each dice value (1-6)

    // Count the occurrences of each dice value
    for (int i = 0; i < DICE; i++) {
        occurrences[dice[i]]++;
    }

    // Hold dice that have duplicates
    for (int i = 0; i < DICE; i++) {
        if (occurrences[dice[i]] > 1) {
            hold[i] = 1;
        } else {
            hold[i] = 0;
        }
    }
}


int Count_occurrences(int dice[], int num) {
    int count = 0;
    for (int i = 0; i < DICE; i++) {
        if (dice[i] == num) {
            count++;
        }
    }
    return count;
}

int Calculate_score(int dice[], int category) {
    int score = 0;
    switch (category) {
        case 1: // Ones
        case 2: // Twos
        case 3: // Threes
        case 4: // Fours
        case 5: // Fives
        case 6: // Sixes
            score = Count_occurrences(dice, category) * category;
            break;
        case 7: // Three of a Kind
            for (int i = 1; i <= 6; i++) {
                if (Count_occurrences(dice, i) >= 3) {
                    for (int j = 0; j < DICE; j++) {
                        score += dice[j];
                    }
                    break;
                }
            }
            break;
        case 8: // Four of a Kind
            for (int i = 1; i <= 6; i++) {
                if (Count_occurrences(dice, i) >= 4) {
                    for (int j = 0; j < DICE; j++) {
                        score += dice[j];
                    }
                    break;
                }
            }
            break;
        case 9: // Full House
            {
                int hasThree = 0, hasTwo = 0;
                for (int i = 1; i <= 6; i++) {
                    int count = Count_occurrences(dice, i);
                    if (count == 3) hasThree = 1;
                    if (count == 2) hasTwo = 1;
                }
                if (hasThree && hasTwo) score = 25;
            }
            break;
        case 10: // Small Straight
            score = 30;
            if ((Count_occurrences(dice, 1) >= 1 && Count_occurrences(dice, 2) >= 1 && Count_occurrences(dice, 3) >= 1 && Count_occurrences(dice, 4) >= 1) ||
                (Count_occurrences(dice, 2) >= 1 && Count_occurrences(dice, 3) >= 1 && Count_occurrences(dice, 4) >= 1 && Count_occurrences(dice, 5) >= 1) ||
                (Count_occurrences(dice, 3) >= 1 && Count_occurrences(dice, 4) >= 1 && Count_occurrences(dice, 5) >= 1 && Count_occurrences(dice, 6) >= 1)) {
                score = 30;
            } else {
                score = 0;
            }
            break;
        case 11: // Large Straight
            score = 40;
            if ((Count_occurrences(dice, 1) == 1 && Count_occurrences(dice, 2) == 1 && Count_occurrences(dice, 3) == 1 && Count_occurrences(dice, 4) == 1 && Count_occurrences(dice, 5) == 1) ||
                (Count_occurrences(dice, 2) == 1 && Count_occurrences(dice, 3) == 1 && Count_occurrences(dice, 4) == 1 && Count_occurrences(dice, 5) == 1 && Count_occurrences(dice, 6) == 1)) {
                score = 40;
            } else {
                score = 0;
            }
            break;
        case 12: // Yahtzee
            for (int i = 1; i <= 6; i++) {
                if (Count_occurrences(dice, i) == 5) {
                    score = 50;
                    break;
                }
            }
            break;
        case 13: // Chance
            for (int i = 0; i < DICE; i++) {
                score += dice[i];
            }
            break;
    }
    return score;
}

int Select_best_category(int dice[], int usedCategories[]) {
    int bestCategory = 1;
    int bestScore = 0;

    for (int i = 1; i <= 13; i++) {
        if (!usedCategories[i - 1]) {
            int score = Calculate_score(dice, i);
            if (score > bestScore) {
                bestScore = score;
                bestCategory = i;
            }
        }
    }

    return bestCategory;
}

void Play_turn(int player, int *scores, int usedCategories[]) {
    int dice[DICE], hold[DICE] = {0}, rolls = 3;
    char choice;
    int category;

    printf("Player %d's turn:\n", player);
    Roll_dice(dice);

    while (rolls > 0) {
        printf("Roll: ");
        Print_dice(dice);

        if (rolls == 1) {
            break;
        }

        if (player == 1) {
            while (1) {
                printf("Do you want to roll again? (y/n): ");
                scanf(" %c", &choice);
                if (choice == 'y' || choice == 'n') {
                    break;
                } else {
                    printf("Invalid input. Please enter 'y' or 'n'.\n");
                }
            }
            if (choice == 'n') {
                break;
            }

            printf("Select dice to hold (1 for hold, 0 for roll again): ");
            for (int i = 0; i < DICE; i++) {
                int holdChoice;
                while (1) {
                    scanf("%d", &holdChoice);
                    if (holdChoice == 0 || holdChoice == 1) {
                        hold[i] = holdChoice;
                        break;
                    } else {
                        printf("Invalid input. Please enter '1' to hold or '0' to roll again for die %d: ", i + 1);
                    }
                }
            }
        } else {
            Decide_hold_AI(dice, hold);
        }

        Hold_dice(dice, hold);
        rolls--;
    }

    if (player == 1) {
        while (1) {
    printf("Select scoring category:\n");
    printf("1: Ones\n2: Twos\n3: Threes\n4: Fours\n5: Fives\n6: Sixes\n");
    printf("7: Three of a Kind\n8: Four of a Kind\n9: Full House\n10: Small Straight\n11: Large Straight\n12: Yahtzee\n13: Chance\n");
    scanf("%d", &category);
    if (category >= 1 && category <= 13 && !usedCategories[category - 1]) {
        break;
    } else {
        printf("Invalid or already used category. Please select a different category.\n");
    }
}

    } else {
        category =Select_best_category(dice, usedCategories);
        printf("AI selects category: %d\n", category);
    }
    usedCategories[category - 1] = 1;
    scores[category - 1] = Calculate_score(dice, category);
    printf("Player %d's score for this category: %d\n", player, scores[category - 1]);
}

int Calculate_total_score(int scores[]) {
    int total = 0;
    for (int i = 0; i < 13; i++) {
        total += scores[i];
    }
    return total;
}
