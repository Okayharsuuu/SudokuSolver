// This is our ICS Project
// Sudoku-Solver

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9                 /*Size of complete sudoku i.e. 9x9*/

int board[SIZE][SIZE];         /*This the original puzzle*/
int solution[SIZE][SIZE];      /*This will be the solved puzzle*/
int original[SIZE][SIZE];      /*Stores the initial clue cells so they stay locked during manual play */

// Red	    \033[1;31m
// Green	\033[1;32m
// Yellow	\033[1;33m
// Blue	    \033[1;34m
// Violet   \033[1;35m
// sky_blue \033[1;36m

// We are checking whether the number is safe to be filled at that position by using loops
//check func = checks if a num already present in row col or box . if alr present it tells the num entered is wrong.
int check(int grid[SIZE][SIZE], int row, int col, int num) {

    // Checking in that row and column
    int i, j;
    for (i = 0; i < SIZE; i++){
        if (grid[row][i] == num || grid[i][col] == num){
            return 0;     /*Exiting check function and returning 0 to if in solve function*/
        }
    }

    // Checking in 3x3 box
    int box_r = (row / 3) * 3, box_c = (col / 3) * 3;

    for (i = 0; i < 3; i++){
        for (j = 0; j < 3; j++){
            if (grid[box_r + i][box_c + j] == num){
                return 0; /*Exiting check function and returning 0 to if in solve function*/
            }
        }
    }

    return 1;  /*Number num is safe to be putted at that position hence returning 1 to if in solve function*/
}


// We are now solving the puzzle here by Backtracking using concept of Recursion
int solve(int grid[SIZE][SIZE]){
    int i, j;
    for (i = 0; i < SIZE; i++){
        for (j = 0; j < SIZE; j++){
            // Checking whether that position is empty or not to proceed forward
            if (grid[i][j] == 0) {
                int n;
                // Putting all values from 1 to 9 in the puzzle
                for (n = 1; n <= 9; n++) {
                    // Checking whether n is safe to be putted at that position using check function
                    if (check(grid, i, j, n)){
                        // If n is safe to put then we assign it to that position
                        grid[i][j] = n;
                        /*Getting into the Recursion for solving next empty position and if puzzle is successfully
                        solved then it returns 1 to the if statement and then it eventually trigers the code inside if and 
                        completes the solve function called in main*/ 
                        if (solve(grid)){
                            return 1;
                        }
                        /*If the above if statement receives 0 it means we have filled some wrong value 
                        and then it regain its previous value i.e. 0 */
                        grid[i][j] = 0;
                    }
                }
                return 0;  /*Returns 0 to solve function in above if statement during recursion when 
                           every value of n backfires eventually leading to a Backtrack*/
            }
        }
    }
    return 1;  /*All for loop has finished and all the empty positions are now filled which means our puzzle is solved 
                hence it returns 1 to if statement get true and then its inner code passes 1  which marks that our solve 
                function is now completed*/
}


// We are just print the initial unsolved sudoku and solved sudoku after salving it whenever it is called 
void draw_board(const char *msg) {
    int i, j;

    // Some Designs for nice visuals hehe
    printf("\n  \033[1;34m+------------------------------------------+\033[0m\n");
    printf("  \033[1;34m|       Sudoku Solver  -  ICS Project      |\033[0m\n");
    printf("  \033[1;34m+------------------------------------------+\033[0m\n\n");
    printf("         Col:  1   2   3   4   5   6   7   8   9\n");
    printf("              +---+---+---+---+---+---+---+---+---+\n");
    for (i = 0; i < SIZE; i++) {
        printf("  Row: %d    ->  |", i + 1);
        for (j = 0; j < SIZE; j++) {
            int value = board[i][j];
            /*Whenever value is not 0 we are print that value*/
            if (value != 0){
                printf(" %d ", value);
            }
            /*Whenever value is 0 we are print that a '.'*/
            else{
                printf(" . ");
            }

            /*Putting '|' for seperation of 3x3 box after every 3 columns*/
            if ((j + 1) % 3 == 0){
                printf("|");
            }
            /*Putting ' ' for maintaining spaces in between columns*/
            else{
                printf(" ");
            }
        }
        /*Changing row*/
        printf("\n");

        /*Printing a separation line after every 3 rows*/
        if ((i + 1) % 3 == 0){
            printf("              +---+---+---+---+---+---+---+---+---+\n");
        }
        /*Printing additional spacing line for maintaing space in between rows*/
        else{
            printf("              +   +   +   +   +   +   +   +   +   +\n");
        }
    }
    /*Printing message after completing printing of the puzzle*/
    
    printf("\n>> %s\n", msg);

    printf("\n");
}

int input_sudoku(int grid[SIZE][SIZE]) {
    int i, j, value;  

    /* this is our deccorative part*/
    printf("\n  \033[1;34m+------------------------------------------+\033[0m\n");
    printf("  \033[1;34m|       Sudoku Solver  -  ICS Project      |\033[0m\n");
    printf("  \033[1;34m+------------------------------------------+\033[0m\n\n");
    
    printf("  Enter the puzzle row by row.\n");  
    printf("  Use 0 for empty cells. (space-separated)\n");
    printf("  Example row: 5 3 0 0 7 0 0 0 0\n\n");

    /*for inputing the values of puzzle*/
    for (i = 0; i < SIZE; i++) {

        /*this is for seperation of 3*3 blocks*/
        if (i == 3 || i == 6) {          
            printf("\n  --- (next 3x3 block) ---\n");
        }
        printf("  Row %d: ", i + 1);  
        /*for input the rows*/
        for (j = 0; j < SIZE; j++) {
            while (1) {  /*this is for infinite loop like this always execute*/
                /*to check whether the input iss number or character*/
                if (scanf("%d", &value) != 1) {     
                    while (getchar() != '\n');    
                    printf("  Invalueid! Enter digits 0-9 only.\n");
                    printf("  Row %d: ", i + 1);
                    j = -1;        
                    continue;
                }
                /* number must be in b/w 1 to 9*/
                if (value < 0 || value > 9) {
                    printf("  Invalueid! Only 0-9 allowed. Re-enter Row %d: ", i + 1);
                    j = -1;         
                    continue;
                }
                break;
            }
            grid[i][j] = value;
        }
    }

    /*here we check if the puzzle is right like there is no conflicts */
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] != 0) {
                int temp = grid[i][j];
                /*temporarily its values change to zero*/
                grid[i][j] = 0;
                /*call the check function*/
                int safe = check(grid, i, j, temp);
                /*restore the values*/
                grid[i][j] = temp;
                /*if there is error its shows error*/
                if (!safe) {
                    printf("\n  ERROR: Conflict at Row %d, Col %d (values %d).\n", i+1, j+1, temp);
                    printf("  Please re-enter the puzzle.\n\n");
                    return 0; /*if there is any error it means failure*/
                }
            }
        }
    }

    return 1; /*puzzle is valid*/
}
int prob[9][9]={0};
//generates fully solved valid sudoku grid in prob using randomness generated in random function.and random function is the one who calls this gen function.
//this function is almost copy of solve function so comments for this are as same as solve function i have just made few changes to use randomness in our purpose.
int gen(int arr[]){
    int i, j;
    for (i = 0; i < SIZE; i++){
        for (j = 0; j < SIZE; j++){
            // Checking whether that position is empty or not to proceed forward
            if (prob[i][j] == 0) {
                int n;
                // Putting all values from 1 to 9 in the puzzle
                for (n = 1; n <= 9; n++) {
                    // Checking whether n is safe to be putted at that position using check function
                    int a= (n+arr[9*i+j])%10;
                    if(n+arr[9*i+j]>9){
                        a++;
                    }
                    if (check(prob, i, j, a)){
                        // If n is safe to put then we assign it to that position
                        prob[i][j] = a;
                        /*Getting into the Recursion for solving next empty position and if puzzle is successfully
                        solved then it returns 1 to the if statement and then it eventually trigers the code inside if and 
                        completes the solve function called in main*/ 
                        if (gen(arr)){
                            return 1;
                        }
                        /*If the above if statement receives 0 it means we have filled some wrong value 
                        and then it regain its previous value i.e. 0 */
                        prob[i][j] = 0;
                    }
                }
                return 0;  /*Returns 0 to solve function in above if statement during recursion when 
                           every value of n backfires eventually leading to a Backtrack*/
            }
        }
    }
    return 1;  /*All for loop has finished and all the empty positions are now filled which means our puzzle is solved 
                hence it returns 1 to if statement get true and then its inner code passes 1  which marks that our solve 
                function is now completed*/
}
//this random function is the basis for different problems each time. it uses predifined random variable generator functions.
void random(){
    unsigned int arr[81];
    srand(time(NULL));
    for(int i = 0; i < 81; i++){
        arr[i] = rand() % 9;
    }
    gen(arr);
}
int arrr[9][9];
//this function returns no of possible solutions of arrr array which is globally daclared and assigned values in random1 function
int no(){
    for(int i=0;i<9;i++){
        for(int j=0;j<9;j++){
            if(arrr[i][j]==0){
                int count=0;
                for(int n=1;n<10;n++){
                    if(check(arrr,i,j,n)){
                        arrr[i][j]=n;
                        count+=no();
                        arrr[i][j]=0;
                    }
                }
                return count;
            }
        }
    }
    return 1;
}
//this function generates unsolved problem from solved prob array
void random1(int n, int t) {
    if (t == 0 || n == 0) {
        return;
    }
    int i, j;
    i = rand() % 9;
    j = rand() % 9;
    if (prob[i][j] != 0) {
        int a = prob[i][j];
        prob[i][j] = 0;
        for (int r = 0; r < 9; r++) {
            for (int c = 0; c < 9; c++) {
                arrr[r][c] = prob[r][c];
            }
        }
        if (no() != 1) {
            prob[i][j] = a;
        } else {
            random1(n - 1, t - 1);
        }
    } else {
        random1(n, t - 1);
    }
} 
   
/*This part of he code will tell what is the difficulty of the code like 
for easy 36 clues, medium 27-35 clues and for hard less than 26*/
int get_difficulty(int grid[SIZE][SIZE]){
    int count = 0, i, j;
    for (i = 0; i < SIZE; i++){
        for (j = 0; j < SIZE; j++){

            if (grid[i][j] != 0)
            
            count++;
        }
    }
    if(count >= 36){ 
        return 1;                        /* Easy then  36 or more clues */
    }                               
    else if(count >= 27) {
        return 2;                        /* Medium then 27 to 35 clues   */
    }                                 
    else {
        return 3;                        /* Hard then 26 or less clues */
    }                   
}

// This gives the difficulty based on the level returned by get_difficulty function
void print_difficulty(int level) {
    if (level == 1) {
        printf("  >> Difficulty Level : Easy\n\n");
    }
    else if (level == 2){
        printf("  >> Difficulty Level : Medium\n\n");
    }
    else{
        printf("  >> Difficulty Level : Hard\n\n");
    }
}

/* Solving manually the sudoku
   this mode lets the user fill in cells one by one.
   Uses original sudoku to block clue cells from being changed.
   Uses check() to detect conflicts before placing a number.
   Uses solution sudoku to detect when the puzzle is fully and correctly solved.*/
void play_manually(){
    int row, col, val;

    while (1){
        draw_board("Manual mode  |  Enter: row col number  |  Enter 0 0 0 to go back");
        printf("  Enter Row  Col  Number  (e.g. 3 5 7)  [0 0 0 = back]: ");

        /*taking inputs of row ,column and value*/
        if (scanf("%d %d %d", &row, &col, &val) != 3){
            while (getchar() != '\n'); /*clearing garbage due to bad(invalid) input*/
            printf("  Invalid input! Please enter three numbers.\n");
            continue;
        }

        /* Exit manual mode and go back */
        if (row == 0 && col == 0 && val == 0){
            return;
        }

        row--; col--;  /* Convertion from 1 indexing to 0 indexing*/

        /* checking if row column and value input are in allowed range(1-9) */
        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE || val < 1 || val > 9){
            printf("  ERROR: Row/Col must be 1-9 and number must be 1-9.\n");
            continue;
        }

        /* ensuring the user doesnt change a given clue cell which is already fixed */
        if (original[row][col] != 0){
            printf("  ERROR: That cell is a given clue and cannot be changed.\n");
            continue;
        }

        /* using check() function to identify any conflicts . We use a temp variable to temporarily clear 
        the cell otherwise the check() function will detect the same value as a conflict then if the
        conflict is there showing user that there is error and asking for another valid input*/
        int temp = board[row][col];
        board[row][col] = 0;
        if (!check(board, row, col, val)){
            board[row][col] = temp; /* Restore value  before  showing  the error */
            printf("  ERROR: %d conflicts with another cell in row/col/box!\n", val);
            continue;
        }

        /* No conflict detected thn place the number */
        board[row][col] = val;

        /* to check win comapre every cell to solution[] */
        int solved = 1, i, j;
        for (i = 0; i < SIZE && solved; i++){
            for (j = 0; j < SIZE && solved; j++){
                if (board[i][j] != solution[i][j]){
                    solved = 0;
                }
            }
        }

        if (solved){
            draw_board("** YAY BALLE BALLE YOU SOLVED IT!!! CONGRATULATIONS!! **");
            printf("  Amazing! You solved the puzzle! You are as smart as me....Hehe...\n\n");
            printf("  Press Enter to continue...");
            getchar();
            getchar();
            return;
        }
    }
}

int main() {
    int i, j;
    char choice;

    int puzzle[SIZE][SIZE];

    
    printf("\n  Choose puzzle input method:\n");

    printf("  (1) Enter my own puzzle\n");

    printf("  (2) Generate puzzle\n");
    printf("  Choice (1 or 2): ");

    scanf(" %c", &choice);

    if (choice == '1') {        
        while (!input_sudoku(puzzle));
    } 
    else {
        char diff_choice;

        int cells_to_remove;
        printf("\n  Choose difficulty level:\n");

        printf("  (1) Easy\n");
        printf("  (2) Medium\n");
        printf("  (3) Hard\n");

        printf("  Choice (1, 2 or 3): ");
        scanf(" %c", &diff_choice);



        if (diff_choice == '1'){
            cells_to_remove = 30;             /* Easy then remove 30 cells */
        }                            
        else if (diff_choice == '2'){
            cells_to_remove = 40;             /* Medium then remove 40 cells */
        }                                
        else{
            cells_to_remove = 50;             /* Hardthen remove 50 cells */
        }                             
        random();

        //generates completely solved sudoku grid using random variables and stores in global array named prob with help of gen function
        random1(cells_to_remove,100);//makes some entries of prob grid '0' simultaneously keeping it uniquely solvable
        
        for (i = 0; i < SIZE; i++){
            for (j = 0; j < SIZE; j++){
                puzzle[i][j] = prob[i][j];
            }
        }
    }

    // Assigning our entered sudoku to our original and solved puzzle
    for (i = 0; i < SIZE; i++)
        for (j = 0; j < SIZE; j++) {
            board[i][j]    = puzzle[i][j];
            solution[i][j] = puzzle[i][j];
            original[i][j] = puzzle[i][j]; /*lock the clue cells */
        }

    /* finding  the full solution beforehand so manual play can
       compare the board against it to detect a win */
    solve(solution);

    //Printing our empty original sudoku

    draw_board("How would you like to solve this Sudoku?");

    // Detecting and printing the difficulty level of the current puzzle

    int diff_level = get_difficulty(board);
    print_difficulty(diff_level);

    // Taking input from user whether he wants to solve it or not
    printf("  (1) Solve it manually\n");
    printf("  (2) Auto-solve\n");
    printf("  (n) Exit without solving\n");
    printf("  Choose(1,2,n): ");

    scanf(" %c", &choice);

    //User wants to solve sudoku manually
    if (choice == '1') {
        play_manually();
    }

    //If user wants to do auto-solve
    else if (choice == '2') {
        printf("\nSolving..........\n");

        // Printing the difficulty level while solving
        print_difficulty(diff_level);

        // Assigning solved sudoku in original soduku
        for (i = 0; i < SIZE; i++){
            for (j = 0; j < SIZE; j++){
                board[i][j] = solution[i][j];
            }
        }

        // Printing the solved Sudoku
        draw_board("SOLVED");
    }
    
    // Exiting the program if user don't want to solve the sudoku
    else {
        printf("\nExiting without solving.........\n\n");
    }

    return 0;
}
