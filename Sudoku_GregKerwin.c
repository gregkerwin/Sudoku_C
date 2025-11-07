/*
* Created By: Greg Kerwin
* Course: C Programming (CST8234) 
*/

#include <stdio.h>
#include <stdlib.h>

void inputSudokuGrid(int *gridSize, int ***grid);
void printSudokuGrid(int gridSize, int **grid);
int isValid(int gridSize, int **grid, int row, int column, int num);
int solveSudoku(int gridSize, int **grid);
int backTrack(int gridSize, int **grid);
void freeMemory(int **grid, int size);

int main()
{
    int selection = 0;

    int **grid = NULL;
    int gridSize = 0;

    do
    {
        printf("Select an option: \n");
        printf("1. Input a new sudoki puzzle\n");
        printf("2. Solve the current puzzle\n");
        printf("3. Display the current grid\n");
        printf("4. Exit the program\n");

        /* Check for valid input before calling a specific case */
        if (scanf("%d", &selection) != 1)
        {
            char garbageBin[100];
            fgets(garbageBin, 100, stdin);
            selection = 0;            
        }

        switch (selection)
        {
        case 1:
        {
            inputSudokuGrid(&gridSize, &grid);
            break;
        }
        case 2:
        {
            if (grid == NULL)
            {
                printf("Error: You must input a puzzle first\n");
            }
            else
            {
                solveSudoku(gridSize, grid);
            }
            break;
        }
        case 3:
        {
            if (grid == NULL)
            {
                printf("Error: You must input a puzzle first");
            }
            else
            {
                printSudokuGrid(gridSize, grid);
            }
            break;
        }
        case 4:
        {
            freeMemory(grid, gridSize);
            break;
        }
        default:
        {
            printf("Error: Invalid selection.\n");
            break;
        }
        }
    } while (selection != 4);

    return 0;
}

/* Handles input, and creation of the puzzle */
void inputSudokuGrid(int *gridSize, int ***grid)
{
    int row;
    int column;

    /* Make sure the user enters a number for the grid size */
    printf("Enter the size of the Sudoku grid (e.g, 9 for 9x9): ");
    /**/
    while (scanf("%d", gridSize) != 1)
    {
        /* Clear invalid input from te user*/
        char garbageBin[100];
        fgets(garbageBin, 100, stdin);

        printf("Invalid input, you must enter a number or the correct grid size: ");
    }

    if (*gridSize != 9 && *gridSize != 16)
    {
        printf("Error: Invalid size. Please enter a valid Sudoku grid size (e.g., 9, 16).\n");
        return;
    }

    /* Allocate space for the row pointers */
    *grid = (int **)malloc(*gridSize * (sizeof(int *)));
    if (*grid == NULL)
    {
        printf("Error: Couldn't allocate space");
        return;
    }
    else
    {
        /*Allocates gridSize integers for each row*/
        for (row = 0; row < *gridSize; row++)
        {
            (*grid)[row] = malloc(*gridSize * (sizeof(int)));
            if ((*grid)[row] == NULL)
            {
                return;
            }
        }

        printf("Enter the Sudoku puzzle row by row, with 0 representing an empty cell: \n");

        for (row = 0; row < *gridSize; row++) /* for each row */
        {
            /* Loop through each coloumn in its currrent row */
            for (column = 0; column < *gridSize; column++)
            {
                /* Reads numbers from user input and stores them into the current [row][column] */
                while (scanf("%d", &(*grid)[row][column]) != 1)
                {
                    char garbageBin[100];
                    fgets(garbageBin, 100, stdin);
                    printf("Invalid input, you must enter a number: ");
                }
            }
        }
    }
}

/* Print the sudoku grid */
void printSudokuGrid(int gridSize, int **grid)
{
    int row, column;

    /* loop through each row */
    for (row = 0; row < gridSize; row++)
    {
        /* Print the columns for the specified row */
        for (column = 0; column < gridSize; column++)
        {
            printf("%d ", grid[row][column]);
        }
        printf("\n");
    }
}

int isValid(int gridSize, int **grid, int row, int column, int num)
{
    /* Subgrid size on selected grid size for example, grid size of 9, would produce a 3x3 subGridSize */
    int subGridSize;
    int startRow;
    int startColumn;
    int i;
    int j;

    /* Check if the given number is in the row*/
    for (i = 0; i < gridSize; i++)
    {
        if (grid[row][i] == num)
        {
            return 0; /* It exists so return 0 */
        }
    }

    /* Check if the given number is in the column */
    for (i = 0; i < gridSize; i++)
    {
        if (grid[i][column] == num)
        {
            return 0; /* It exists so return 0 */
        }
    }

    /* grid check */
    if (gridSize == 9)
    {
        subGridSize = 3; /* sub gride is 3x3 if user enters a grid size of 9 */
    }
    else if (gridSize == 16)
    {
        subGridSize = 4; /* sub gride is 4x4 if user enters a grid size of 16 */
    }
    else
    {
        printf("Error: This program only supports 9x9 and 16x16");
        return 0;
    }

    /*
        Calculate the startRow and startColumn,
        the starting point of the 3x3 / 4x4 subgrid
    */
    startRow = (row / subGridSize) * subGridSize;
    startColumn = (column / subGridSize) * subGridSize;

    /* Check if the given number exists in the subgrid */
    for (i = startRow; i < startRow + subGridSize; i++)
    {
        for (j = startColumn; j < startColumn + subGridSize; j++)
        {
            if (grid[i][j] == num)
            {
                return 0;
            }
        }
    }

    return 1;
}

/* Recursive function that allows us to backtrack if a number doesn't meet the conditions for a given cell */
int backTrack(int gridSize, int **grid)
{
    int row;
    int column;
    int num;
    int trackEmptyRow = -1;
    int trackEmptyColumn = -1;

    /* Boolean check */
    int found = 0;

    /* Loop through each row  */
    for (row = 0; row < gridSize && !found; row++)
    {
        /* Loop through each column in the ith row */
        for (column = 0; column < gridSize; column++)
        {
            /* if the value inside is 0, we know its empty, and can set found to true, and use this cell */
            if (grid[row][column] == 0)
            {
                trackEmptyRow = row;       /* Track the row */
                trackEmptyColumn = column; /* Track the column */
                found = 1;                 /* set found to true (1) we found an empty cell */
                break;
            }
        }
    }

    /* if this variable is still -1, we know there were no empty cells found */
    if (trackEmptyRow == -1)
    {
        return 1; /* Base case, no empty cells were found, so the puzzle is solved */
    }

    /* Test for valid numbers into the grid upto the size of the grid */
    for (num = 1; num <= gridSize; num++)
    {
        /* See if num works with the given row/col */
        if (isValid(gridSize, grid, trackEmptyRow, trackEmptyColumn, num))
        {
            /* If true(the number can go there, set the trackEmptyrow and trackEmptycolumn to num) */
            grid[trackEmptyRow][trackEmptyColumn] = num;
            if (backTrack(gridSize, grid))
            {
                return 1;
            }
            grid[trackEmptyRow][trackEmptyColumn] = 0;
        }
    }

    return 0;
}

int solveSudoku(int gridSize, int **grid)
{
    int i, j;
    int row, column;
    int checkRow, checkCol;
    int subGridSize;
    int startRow, startColumn;

    /* Checks for dupe values in the rows */
    for (row = 0; row < gridSize; row++)
    {
        for (column = 0; column < gridSize; column++)
        {
            /* If the given row/col does not equal 0 (not being empty) */
            if (grid[row][column] != 0)
            {
                /* Compare our current cell with all the other cells in the same row */
                for (checkCol = 0; checkCol < gridSize; checkCol++)
                {
                    /* Make sure we are comparing a different cell and not ours */
                    if (checkCol != column)
                    {
                        /* Check if the same number is somewhere else in the row, if there is display an error message and return */
                        if (grid[row][checkCol] == grid[row][column])
                        {
                            printf("Error: The sudoku puzzle is invalid\n");
                            printf("There are duplicates values in row %d.\n", row + 1);
                            return 0;
                        }
                    }
                }
            }
        }
    }

    /* Checks for dupe values in the columns */
    for (column = 0; column < gridSize; column++)
    {
        for (row = 0; row < gridSize; row++)
        {
            /* If the given row/col does not equal 0 (not being empty) */
            if (grid[row][column] != 0)
            {
                /* Compare our current cell with all the other cells in the same column */
                for (checkRow = 0; checkRow < gridSize; checkRow++)
                {
                    /* Make sure we are comparing a different cell and not ours */
                    if (checkRow != row)
                    {
                        /* Check if the same number is somewhere else in the column, if there is display an error message and return */
                        if (grid[checkRow][column] == grid[row][column])
                        {
                            printf("Error: The sudoku puzzle is invalid\n");
                            printf("There are duplicates values in column %d.\n", column + 1);
                            return 0;
                        }
                    }
                }
            }
        }
    }

    /* Determine the subGridSize based on the gridSize input */
    if (gridSize == 9)
    {
        subGridSize = 3; /* grid size of 9, will be 3x3 subgrid */
    }
    else if (gridSize == 16)
    {
        subGridSize = 4; /* grid size of 16, will be 4x4 subgrid */
    }

    /* Loop through the rows */
    for (row = 0; row < gridSize; row++)
    {
        /* Loop through the columns */
        for (column = 0; column < gridSize; column++)
        {
            /* Only check cells that are already carrying a value other than 0 */
            if (grid[row][column] != 0)
            {
                /* Calculates the starting position of the subgrid that has this cell */
                startRow = (row / subGridSize) * subGridSize;
                startColumn = (column / subGridSize) * subGridSize;

                /* Loop through each row in the subgrid*/
                for (i = startRow; i < startRow + subGridSize; i++)
                {
                    /* Loop through each column in the subgrid */
                    for (j = startColumn; j < startColumn + subGridSize; j++)
                    {
                        /* Make sure we are comparing against a cell other than our own */
                        if (i != row || j != column)
                        {
                            /* If the value in the cell is equal to our original cell, theres a duplicate */
                            if (grid[i][j] == grid[row][column])
                            {
                                printf("Error: The sudoku puzzle is invalid\n");
                                printf("There are duplicate values in a subgrid\n");
                                return 0;
                            }
                        }
                    }
                }
            }
        }
    }

    /* Call backtrack to try to solve the puzzle */
    if (backTrack(gridSize, grid))
    {
        printf("Sudoku puzzle was solved successully!\n");
        return 1; /* Success */
    }
    else
    {
        printf("No solution was found for this puzzle, so its unsolvable.\n");
        return 0; /* Failed */
    }
}

void freeMemory(int **grid, int size)
{
    int i;

    /* If the memory exists (grid) */
    if (grid != NULL)
    {
        /* Loop through each pointer to row in grid */
        for (i = 0; i < size; i++)
        {
            free(grid[i]);
        }
        /* Free the house of grid (main pointer to grid) */
        free(grid);
    }
}
