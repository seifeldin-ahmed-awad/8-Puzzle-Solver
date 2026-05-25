#include <stdio.h>
#include <stdlib.h>
#include <time.h>


void Generate(int board[3][3],int *howManyMove);
void CheckIfSolvable(int nums[9],int board[3][3],int *howManyMove);
void Display(int board[3][3],int *howManyMove);
int MoveCheck(char directaion,int num,int board[3][3],int i,int j);
void Move(int board[3][3],int *howManyMove);
int numberInTheBoard(int num,int board[3][3]);
void check(int board[3][3],int *howManyMove);
void giveUp(char opp,int board[3][3],int *howManyMove);
void reset(char opp,int board[3][3],int *howManyMove);

void Generate(int board[3][3],int *howManyMove){
    
    int nums[] = {1,2,3,4,5,6,7,8,0};
    
    int j = 0;
    int temp;

    srand(time(0));
    for (int i = 0; i < 8; i++) {
        j = rand() % 8;
        temp = nums[i];
        nums[i] = nums[j];
        nums[j] = temp;
    }
    CheckIfSolvable(nums,board,howManyMove);
}
//########################################################### El HETAN ############################################################################
void CheckIfSolvable(int nums[9],int board[3][3],int *howManyMove){

    int inversions = 0;
    for(int i = 0;i < 9; i++){
        for(int j = i + 1 ; j < 9; j++){
            if(nums[i] != 0 && nums[j] != 0 && nums[i] > nums[j]){
                inversions++;
            }
        }
    }

    if(inversions % 2 != 0){
        Generate(board,howManyMove);
        return;
    }

    int k = 0;
    for(int s = 0 ; s < 3 ;s++){
        for(int a = 0 ;a < 3 ;a++){
            board[s][a] = nums[k++];
        }
    }
}
//########################################################### El HETAN ############################################################################
void Display(int board[3][3],int *howManyMove){
    printf("+---+---+\n");
    for(int i = 0;i < 3 ; i++){
        printf("| ");
        for(int j = 0; j < 3 ;j++){
            if(board[i][j] == 0){
                printf("  ");
            }else{
                printf("%d ",board[i][j]);
            }
        }
        printf("|\n");
    }
    printf("+---+---+\n");
}
//########################################################### El HETAN ############################################################################
int MoveCheck(char directaion,int num,int board[3][3],int i,int j){

    switch (directaion){
        case 'w':
        case 'W':
            if(i == 0 || board[i-1][j] != 0){
                return 0;
            }
            return 1;
        case 'a':
        case 'A':
            if(j == 0 || board[i][j-1] != 0){
                return 0;
            }
            return 1;
        case 's':
        case 'S':
            if(i == 2 || board[i+1][j] != 0){
                return 0;
            }
            return 1;
        case 'd':
        case 'D':
            if(j == 2 || board[i][j+1] != 0){
                return 0;
            }
            return 1;
        default:
            return 0;
    }
}
//########################################################### El HETAN ############################################################################
void Move(int board[3][3], int *howManyMove){
    int num, posation1, posation2;
    char choose;
    int validMove = 0;

    while (!validMove) {
        printf("Enter the number you want to move: ");
        scanf("%d", &num);
        while (getchar() != '\n');

        if (num < 1 || num > 8 || !numberInTheBoard(num, board)) {
            printf("Invalid number! Please enter a number from 1 to 8 that is on the board.\n");
            continue;
        }

        printf("Enter the direction\nW for up\nS for Down\nA for Left\nD for Right\nR for Restart\nG for Give up\n");
        scanf(" %c", &choose);  

        if(choose == 'r'||choose == 'R'){
            reset(choose,board,howManyMove);
            return;
        }
        while (getchar() != '\n');

        if(choose == 'g'||choose == 'G'){
            giveUp(choose,board,howManyMove);
            return;
        }
        for(int i = 0; i < 3; i++){
            for(int j = 0; j < 3; j++){
                if(num == board[i][j]){
                    posation1 = i;
                    posation2 = j;
                }
            }
        }

        if (MoveCheck(choose, num, board, posation1, posation2) == 1) {
            switch (choose) {
                case 'W':
                case 'w':
                    board[posation1 - 1][posation2] = num;
                    board[posation1][posation2] = 0;
                    break;
                case 'A':
                case 'a':
                    board[posation1][posation2 - 1] = num;
                    board[posation1][posation2] = 0;
                    break;
                case 'S':
                case 's':
                    board[posation1 + 1][posation2] = num;
                    board[posation1][posation2] = 0;
                    break;
                case 'D':
                case 'd':
                    board[posation1][posation2 + 1] = num;
                    board[posation1][posation2] = 0;
                    break;
            }

            (*howManyMove)++;
            validMove = 1; 
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    

}
//########################################################### El HETAN ############################################################################
int numberInTheBoard(int num,int board[3][3]){
    for(int i = 0 ;i < 3; i++){
        for(int j = 0; j < 3; j++){
            if(num == board[i][j]){
                return 1;
            }
        }
    }
    return 0;
}
//########################################################### El HETAN ############################################################################
void check(int board[3][3],int *howManyMove){

    
    int count = 0;
    int solve[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 0}
    };

    for(int i = 0;i < 3; i++){
        for(int j = 0;j < 3;j++){
            if(board[i][j] == solve[i][j]){
                count++;
            }
        }
    }
   if(count == 9){
    printf("You win in %d moves!\n", *howManyMove);
    saveBestScore(*howManyMove);
    exit(0);
}
}
//########################################################### El HETAN ############################################################################
void reset(char opp,int board[3][3],int *howManyMove){
        *howManyMove = 0; 
        Generate(board,howManyMove); 
}
//########################################################### El HETAN ############################################################################
void giveUp(char opp,int board[3][3],int *howManyMove){
        printf("You lose\n");
        exit(0);

}
//########################################################### El HETAN ############################################################################
int readBestScore() {
    FILE *file = fopen("bestScore.txt", "r");

    if (!file) {
        // File doesn't exist, create it with score 0
        file = fopen("bestScore.txt", "w");
        if (file) {
            fprintf(file, "0");
            fclose(file);
            return 0;
        } else {
            printf("Error creating best score file.\n");
            return 9999; // fallback
        }
    }

    int bestScore;
    fscanf(file, "%d", &bestScore);
    fclose(file);
    return bestScore;
}

void saveBestScore(int currentScore) {
    int bestScore = readBestScore();
    if (currentScore < bestScore) {
        FILE *file = fopen("bestScore.txt", "w");
        if (file) {
            fprintf(file, "%d", currentScore);
            fclose(file);
            printf("New best score saved: %d moves!\n", currentScore);
        } else {
            printf("Error saving best score.\n");
        }
    } else {
        printf("Best score remains: %d moves.\n", bestScore);
    }
}
//########################################################### El HETAN ############################################################################

int main(){
    int howManyMove = 0;
    int board[3][3];
    int choose;
    
        printf("1.START\n");
        printf("2.EXIT\n");
        scanf("%d",&choose);
        while (getchar() != '\n');

        int bestScore = readBestScore();
    printf("Best score so far: %d moves\n", bestScore);

        
        if(choose == 1){
            Generate(board,&howManyMove);
            while(1){
                Display(board, &howManyMove);
                Move(board, &howManyMove);
                check(board, &howManyMove);
            }
        }else{
            return 0;
        }
    }