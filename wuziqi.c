

#include<stdio.h>

#define ROW 16
#define COL 15
#define EMPTY 0
#define WHITE 1
#define BLACK 2
#define FIRST_PLAYER BLACK

void draw_board(int row,int col);
void draw_chess(int row,int col);
void game_start();
void player_input();
void player_change();
void put_chess(int row,int col, int player);
void board_init();

int board[ROW][COL];
int player = FIRST_PLAYER ;

void game_start()
{
    while(1)
    {
        board_init();
        player_input();
        player_change();
    }
}

void player_change()
{
    if(player == WHITE)
        player = BLACK;
    else
        player = WHITE;
}

void player_input()
{
    int i , j;
    printf("输入要下的位置: ");
    scanf("%d %d",&i,&j);
    board[i][j] = player;

}

void put_chess(int row,int col,int player)
{
    if(player == WHITE) 
        board[row][col] == WHITE;
    else                
        board[row][col] == BLACK;

}

void board_init()
{
    int i, j;
    printf("    ");
    for (j = 0; j < COL; j++) 
        printf("%-4d", j );
    printf("\n");

    for (i = 0; i < ROW; i++)
    {
        printf("%3d ", i );       
        for (j = 0; j < COL; j++)
        {
            if (board[i][j] == EMPTY)
                draw_board(i, j);
            else
                draw_chess(i, j);

            if (j < COL - 1) 
                printf("───"); 
        }
        printf("\n");

        if (i < ROW - 1)
        {
            printf("    ");  
            for (j = 0; j < COL; j++)
            {
                printf("│");
                if (j < COL - 1) 
                    printf("   ");
            }
            printf("\n");
        }
    }

}


void draw_board(int row, int col)
{
    if (row == 0 && col == 0)              printf("┌");   // 四角
    else if (row == 0 && col == COL-1)     printf("┐");
    else if (row == ROW-1 && col == 0)     printf("└");
    else if (row == ROW-1 && col == COL-1) printf("┘");
    else if (row == 0)                     printf("┬");   // 顶边中间
    else if (row == ROW-1)                 printf("┴");   // 底边中间
    else if (col == 0)                     printf("├");   // 两边
    else if (col == COL-1)                 printf("┤"); 
    else                                   printf("┼");   // 中间
}

void draw_chess(int row,int col)
{
    if(board[row][col] == WHITE)    
        printf("●");
    else                        
        printf("○");
}

int main()
{
    game_start();
}
