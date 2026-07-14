#include <stdio.h>
#include <string.h>
#include <unistd.h>

void print_board(int board[9][9])
{
    char buffer[252];
    char* bufferPtr = buffer;
    int ptrIndx = 0;
    printf("\033[2J\033[H");
    //TODO: Color coding
    for(int i = 0; i < 9; i++)
    {
        for(int j = 0; j < 9 ; j++)
        {
            if (board[i][j] != 0)
            {
                sprintf((bufferPtr + ptrIndx), "%d ", board[i][j]);
                ptrIndx += 2;
            }
            else
            {
                sprintf((bufferPtr + ptrIndx), "  ");
                ptrIndx += 2;
            }

            if (j == 2 || j == 5)
            {
                sprintf((bufferPtr + ptrIndx), "| ");
                ptrIndx += 2;
            }
            sprintf((bufferPtr + ptrIndx),  " ");
            
        }

        sprintf((bufferPtr + ptrIndx), "\n");
        ptrIndx++;

        if (i == 2 || i == 5)
        {
            sprintf((bufferPtr + ptrIndx), "- - - + - - - + - - -\n");
            ptrIndx += 22;
        }
    }
    printf("\n%s", buffer);
}

// Checks row and returns 1 if no match was found(i.e. good, doesn't violate the rules)
// Returns 0 if a match was found (i.e. the number cannot be used at the position)
int check_row(int row[9], int index, int target)
{
    int flag = 1; 

    for (int i = 0; i < 9; i++)
    {
        if(i != index && row[i] == target) 
        {
            flag = 0;
            break;
        }
    }
    return flag;
}

int check_column(int board[9][9], int row_index, int column_index, int target)
{
    int flag = 1; 

    for (int i = 0; i < 9; i++)
    {
        if(i != row_index && board[i][column_index] == target) 
        {
            flag = 0;
            break;
        }
    }
    return flag;
}

int iterate_square(int board[9][9], int row_index, int column_index, int row_bound, int column_bound, int target) //optimization: The row and columns have already been checked so I can ignore them
{
    int flag = 1;
    for (int row = row_bound; row < row_bound + 3; row++)
    {
        for (int column = column_bound; column < column_bound + 3; column++)
        {
            if(board[row][column] == target && (row != row_index || column != column_index)) 
            {
                flag = 0;
                goto return_flag;
            }
        }
    }

    return_flag:
        return flag;
}

int check_square(int board[9][9], int row_index, int column_index, int target)
{
    int flag = 1;
    if (row_index >= 0 && row_index <= 2)
    {
        if (column_index >= 0 && column_index <= 2) //square 1 
        {
            flag = iterate_square(board, row_index, column_index, 0, 0, target);
        }
        else if (column_index >= 3 && column_index <= 5) //square 2 
        {
            flag = iterate_square(board, row_index, column_index, 0, 3, target);
        }
        else //square 3
        {
            flag = iterate_square(board, row_index, column_index, 0, 6, target);
        }
    }
    else if (row_index >= 3 && row_index <= 5)
    {
        if (column_index >= 0 && column_index <= 2) //square 4 
        {
            flag = iterate_square(board, row_index, column_index, 3, 0, target);
        }
        else if (column_index >= 3 && column_index <= 5) //square 5 
        {
            flag = iterate_square(board, row_index, column_index, 3, 3, target);
        }
        else //square 6
        {
            flag = iterate_square(board, row_index, column_index, 3, 6, target);
        }
    }
    else
    {
        if (column_index >= 0 && column_index <= 2) //square 7 
        {
            flag = iterate_square(board, row_index, column_index, 6, 0, target);
        }
        else if (column_index >= 3 && column_index <= 5) //square 8
        {
            flag = iterate_square(board, row_index, column_index, 6, 3, target);
        }
        else //square 9
        {
            flag = iterate_square(board, row_index, column_index, 6, 6, target);
        }
    }
    return flag;
}

int check_board(int board[9][9], int row_index, int column_index, int target)
{
    int flag = 1;

    flag = check_row(board[row_index], column_index, target);

    if(!flag){return flag;}

    flag = check_column(board, row_index, column_index, target);

    if(!flag){return flag;}

    flag = check_square(board, row_index, column_index, target);

    if (flag)
    {
        board[row_index][column_index] = target;
    }

    return flag;
}

int backtrack(int mapping[9][9], int board[9][9], int* current_row, int* current_column)
{
    int location = 0;
    int temp_row = *current_row;
    int temp_col = *current_column;

    do
    {//transfering the 2 dimentional current position into a 1 dimentional position and substracting by how much we need to go back to arrive at the previous site
    location = temp_row * 9 + temp_col - mapping[temp_row][temp_col];

    //clearing the board of wrong guesses as we go
    board[temp_row][temp_col] = 0;
    mapping[temp_row][temp_col] = 0;
    
    //transfering the location of the site back to the 2 dimentional coordinates
    temp_row = location / 9;
    temp_col = location % 9;

    } while (board[temp_row][temp_col] == 9);

    *current_row = temp_row;
    *current_column = temp_col;

    if(location < 0)
    {
        return 0;
    }

    return 1;
    
}

int go_forward(int mapping[9][9], int* current_row, int* current_column)
{
    for (int row = 0; row < 9; row++) // OPTIMIZATION: Start from row = current_row (same with col)
    {
        for (int column = 0; column < 9; column++)
        {
            if (mapping[row][column] == 0)
            {
                mapping[row][column] = (row * 9 + column) - (*current_row * 9 + *current_column); // how many positions you need to go back to arrive at the previous site
                *current_row = row;
                *current_column = column;
                return 0;
            }
        }
    }
    return 1;
}

int incert_at_site(int board[9][9], int current_row, int current_column, int i)
{
    int result = 1;
    do
    {
    result = check_board(board, current_row, current_column, i);
    i++;
    } while((!result) && (i < 10));
    print_board(board);
    return result;
}

int solve_board(int board[9][9])
{

    //initialization of mapping
    int mapping[9][9];
    for (int row = 0; row < 9; row++)
    {
        for (int column = 0; column < 9; column++)
        {
            if(board[row][column] != 0) {mapping[row][column] = -1;} //prefilled value, therefore can't change
            else {mapping[row][column] = 0;}
        }
    }

    int current_row = 1;
    int current_column = 1;

    int solved = 0;
    int forward = 1;

    while(!solved)
    {
        int candidate = 1;
        if (forward)
        {
            //find the location of the next site
            solved = go_forward(mapping, &current_row, &current_column);
        }
        else//if you can't incert the value go to the last location and check if you can incert the value
        {
            backtrack(mapping, board, &current_row, &current_column);
            candidate = board[current_row][current_column] + 1;
        }
        forward = incert_at_site(board, current_row, current_column, candidate);
    }
    print_board(mapping);
    return 1;
}
//         {0, 0, 0, 0, 0, 0, 0, 0, 0},
//         {0, 0, 0, 0, 0, 0, 0, 0, 0},
//         {0, 0, 0, 0, 0, 0, 0, 0, 0},
//         {0, 0, 0, 0, 0, 0, 0, 0, 0},
//         {0, 0, 0, 0, 0, 0, 0, 0, 0},
//         {0, 0, 0, 0, 0, 0, 0, 0, 0},
//         {0, 0, 0, 0, 0, 0, 0, 0, 0},
//         {0, 0, 0, 0, 0, 0, 0, 0, 0},
//         {0, 0, 0, 0, 0, 0, 0, 0, 0},

int main()
{
    int board[9][9] = {
        {6, 0, 0, 0, 0, 1, 0, 0, 9},
        {0, 0, 0, 0, 3, 0, 6, 0, 0},
        {4, 0, 0, 0, 0, 0, 7, 0, 0},
        {8, 0, 0, 0, 0, 0, 0, 9, 0},
        {0, 0, 0, 0, 0, 8, 0, 5, 3},
        {0, 2, 0, 7, 0, 3, 0, 0, 1},
        {0, 0, 0, 6, 8, 0, 0, 0, 0},
        {0, 9, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 0, 0, 0, 7, 0, 2, 0},
    };

    print_board(board);

    sleep(1);

    solve_board(board);

    print_board(board);

    

    return 0;
}

// Rose: Transfering 2d coordinates to 1d and back 
// Bud: I am allowed to use goto 
// Thorn: UI


/*
TODO
- Make the breaking more elegant 
- Handle the edge case of the board not being inputted correctly
*/