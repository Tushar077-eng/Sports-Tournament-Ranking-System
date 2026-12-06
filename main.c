
#include <stdio.h>
#include <string.h>

#define MAX 50

struct Team {
    char name[50];
    int wins;
    int draws;
    int losses;
    int played;
    int points;
    int goalDifference;
};

struct Team teams[MAX];
int n = 0;

// Calculate team points
void calculatePoints(struct Team *t) {
    t->played = t->wins + t->draws + t->losses;
    t->points = (t->wins * 3) + t->draws;
}

// Compare two teams for ranking
int compare(struct Team a, struct Team b) {
    if (a.points != b.points)
        return a.points > b.points;

    if (a.wins != b.wins)
        return a.wins > b.wins;

    return a.goalDifference > b.goalDifference;
}

// Swap two teams
void swap(struct Team *a, struct Team *b) {
    struct Team temp = *a;
    *a = *b;
    *b = temp;
}

// Display tournament rankings
void displayTeams() {
    int i;

    if (n == 0) {
        printf("\nNo teams available!\n");
        return;
    }

    printf("\n");
    printf("===============================================================\n");
    printf("                 SPORTS TOURNAMENT RANKING\n");
    printf("===============================================================\n");

    printf("%-5s %-20s %-7s %-7s %-7s %-7s %-7s\n",
           "Rank", "Team", "Played", "Wins", "Draws",
           "Losses", "Points");

    printf("---------------------------------------------------------------\n");

    for (i = 0; i < n; i++) {
        printf("%-5d %-20s %-7d %-7d %-7d %-7d %-7d\n",
               i + 1, teams[i].name, teams[i].played,
               teams[i].wins, teams[i].draws,
               teams[i].losses, teams[i].points);
    }

    printf("===============================================================\n");
}

// Add a new team
void addTeam() {
    if (n >= MAX) {
        printf("\nMaximum team limit reached!\n");
        return;
    }

    printf("\nEnter team name: ");
    scanf(" %49[^\n]", teams[n].name);

    printf("Enter number of wins: ");
    scanf("%d", &teams[n].wins);

    printf("Enter number of draws: ");
    scanf("%d", &teams[n].draws);

    printf("Enter number of losses: ");
    scanf("%d", &teams[n].losses);

    printf("Enter goal difference: ");
    scanf("%d", &teams[n].goalDifference);

    if (teams[n].wins < 0 || teams[n].draws < 0 ||
        teams[n].losses < 0) {
        printf("\nInvalid statistics! Values cannot be negative.\n");
        return;
    }

    calculatePoints(&teams[n]);

    n++;

    printf("\nTeam added successfully!\n");
}

// Heapify function for Heap Sort
void heapify(int size, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < size && compare(teams[left], teams[largest]))
        largest = left;

    if (right < size && compare(teams[right], teams[largest]))
        largest = right;

    if (largest != i) {
        swap(&teams[i], &teams[largest]);
        heapify(size, largest);
    }
}

// Heap Sort
void heapSort() {
    int i;

    for (i = n / 2 - 1; i >= 0; i--)
        heapify(n, i);

    for (i = n - 1; i > 0; i--) {
        swap(&teams[0], &teams[i]);
        heapify(i, 0);
    }

    // Reverse to get highest-ranked team first
    for (i = 0; i < n / 2; i++)
        swap(&teams[i], &teams[n - 1 - i]);

    printf("\nRanking sorted successfully using Heap Sort!\n");
}

// Partition function for Quick Sort
int partition(int low, int high) {
    struct Team pivot = teams[high];
    int i = low - 1;
    int j;

    for (j = low; j < high; j++) {
        if (compare(teams[j], pivot)) {
            i++;
            swap(&teams[i], &teams[j]);
        }
    }

    swap(&teams[i + 1], &teams[high]);

    return i + 1;
}

// Quick Sort
void quickSort(int low, int high) {
    if (low < high) {
        int pi = partition(low, high);

        quickSort(low, pi - 1);
        quickSort(pi + 1, high);
    }
}

// Main function
int main() {
    int choice;

    do {
        printf("\n");
        printf("========================================\n");
        printf("       SPORTS TOURNAMENT SYSTEM\n");
        printf("========================================\n");
        printf("1. Add Team\n");
        printf("2. Display Teams\n");
        printf("3. Sort Using Heap Sort\n");
        printf("4. Sort Using Quick Sort\n");
        printf("5. Exit\n");
        printf("========================================\n");

        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input! Please enter a number.\n");
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            continue;
        }

        switch (choice) {
            case 1:
                addTeam();
                break;

            case 2:
                displayTeams();
                break;

            case 3:
                if (n == 0)
                    printf("\nNo teams to sort!\n");
                else {
                    heapSort();
                    displayTeams();
                }
                break;

            case 4:
                if (n == 0)
                    printf("\nNo teams to sort!\n");
                else {
                    quickSort(0, n - 1);
                    printf("\nRanking sorted successfully using Quick Sort!\n");
                    displayTeams();
                }
                break;

            case 5:
                printf("\nThank you for using Sports Tournament Ranking System!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 5);

    return 0;
}
