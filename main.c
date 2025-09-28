#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 9
#define EMPTY 0

// Sudoku grid
int grid[N][N];

// Sample Sudoku puzzles
int easy_puzzle[N][N] = {
    {5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 6, 0},
    {8, 0, 0, 0, 6, 0, 0, 0, 3},
    {4, 0, 0, 8, 0, 3, 0, 0, 1},
    {7, 0, 0, 0, 2, 0, 0, 0, 6},
    {0, 6, 0, 0, 0, 0, 2, 8, 0},
    {0, 0, 0, 4, 1, 9, 0, 0, 5},
    {0, 0, 0, 0, 8, 0, 0, 7, 9}
};

int medium_puzzle[N][N] = {
    {0, 0, 0, 2, 6, 0, 7, 0, 1},
    {6, 8, 0, 0, 7, 0, 0, 9, 0},
    {1, 9, 0, 0, 0, 4, 5, 0, 0},
    {8, 2, 0, 1, 0, 0, 0, 4, 0},
    {0, 0, 4, 6, 0, 2, 9, 0, 0},
    {0, 5, 0, 0, 0, 3, 0, 2, 8},
    {0, 0, 9, 3, 0, 0, 0, 7, 4},
    {0, 4, 0, 0, 5, 0, 0, 3, 6},
    {7, 0, 3, 0, 1, 8, 0, 0, 0}
};

// Function prototypes
void printGrid();
bool isValid(int row, int col, int num);
bool findEmptyLocation(int *row, int *col);
bool solveSudoku();
void initializeGrid(int difficulty);
bool isGridFull();
void playGame();

// Print the Sudoku grid
void printGrid() {
    printf("\n");
    printf("    1 2 3   4 5 6   7 8 9\n");
    printf("  +-------+-------+-------+\n");
    
    for (int i = 0; i < N; i++) {
        printf("%d | ", i + 1);
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == EMPTY) {
                printf(". ");
            } else {
                printf("%d ", grid[i][j]);
            }
            
            if ((j + 1) % 3 == 0) {
                printf("| ");
            }
        }
        printf("\n");
        
        if ((i + 1) % 3 == 0) {
            printf("  +-------+-------+-------+\n");
        }
    }
}

// Check if placing num at (row, col) is valid
bool isValid(int row, int col, int num) {
    // Check row
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num) {
            return false;
        }
    }
    
    // Check column
    for (int x = 0; x < N; x++) {
        if (grid[x][col] == num) {
            return false;
        }
    }
    
    // Check 3x3 box
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num) {
                return false;
            }
        }
    }
    
    return true;
}

// Find empty location in grid
bool findEmptyLocation(int *row, int *col) {
    for (*row = 0; *row < N; (*row)++) {
        for (*col = 0; *col < N; (*col)++) {
            if (grid[*row][*col] == EMPTY) {
                return true;
            }
        }
    }
    return false;
}

// Solve Sudoku using backtracking
bool solveSudoku() {
    int row, col;
    
    if (!findEmptyLocation(&row, &col)) {
        return true; // Puzzle solved
    }
    
    for (int num = 1; num <= 9; num++) {
        if (isValid(row, col, num)) {
            grid[row][col] = num;
            
            if (solveSudoku()) {
                return true;
            }
            
            grid[row][col] = EMPTY; // Backtrack
        }
    }
    
    return false;
}

// Initialize grid with puzzle
void initializeGrid(int difficulty) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (difficulty == 1) {
                grid[i][j] = easy_puzzle[i][j];
            } else {
                grid[i][j] = medium_puzzle[i][j];
            }
        }
    }
}

// Check if grid is completely filled
bool isGridFull() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == EMPTY) {
                return false;
            }
        }
    }
    return true;
}

// Main game loop
void playGame() {
    int row, col, num;
    int originalGrid[N][N];
    
    // Save original grid
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            originalGrid[i][j] = grid[i][j];
        }
    }
    
    while (true) {
        printGrid();
        
        if (isGridFull()) {
            printf("\n🎉 Congratulations! You solved the Sudoku!\n");
            break;
        }
        
        printf("\nEnter row column number (1-9) or 0 0 0 to quit: ");
        scanf("%d %d %d", &row, &col, &num);
        
        if (row == 0 && col == 0 && num == 0) {
            printf("Game quit.\n");
            break;
        }
        
        // Validate input
        if (row < 1 || row > 9 || col < 1 || col > 9 || num < 1 || num > 9) {
            printf("❌ Invalid input! Please enter numbers between 1-9.\n");
            continue;
        }
        
        // Convert to 0-index
        row--;
        col--;
        
        // Check if cell is modifiable
        if (originalGrid[row][col] != EMPTY) {
            printf("❌ This cell is pre-filled and cannot be changed!\n");
            continue;
        }
        
        // Check if move is valid
        if (isValid(row, col, num)) {
            grid[row][col] = num;
            printf("✔ Valid move!\n");
        } else {
            printf("❌ Invalid move! This number conflicts with existing numbers.\n");
        }
    }
}

// Display menu
void displayMenu() {
    printf("\n=== SUDOKU GAME ===\n");
    printf("1. Play Easy Puzzle\n");
    printf("2. Play Medium Puzzle\n");
    printf("3. Auto-solve Puzzle\n");
    printf("4. Exit\n");
    printf("Choose option (1-4): ");
}

int main() {
    int choice;
    int tempGrid[N][N];
    
    while (true) {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                initializeGrid(1);
                printf("\nStarting Easy Puzzle...\n");
                playGame();
                break;
                
            case 2:
                initializeGrid(2);
                printf("\nStarting Medium Puzzle...\n");
                playGame();
                break;
                
            case 3:
                initializeGrid(1);
                printf("\nOriginal Puzzle:");
                printGrid();
                
                // Save original
                for (int i = 0; i < N; i++) {
                    for (int j = 0; j < N; j++) {
                        tempGrid[i][j] = grid[i][j];
                    }
                }
                
                if (solveSudoku()) {
                    printf("\nSolved Puzzle:");
                    printGrid();
                } else {
                    printf("\nNo solution exists!\n");
                }
                
                // Restore original
                for (int i = 0; i < N; i++) {
                    for (int j = 0; j < N; j++) {
                        grid[i][j] = tempGrid[i][j];
                    }
                }
                break;
                
            case 4:
                printf("Thanks for playing! Goodbye!\n");
                return 0;
                
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}
