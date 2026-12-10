

#include<stdio.h>
void draw_board(int row,int col);
int draw_chess(int row,int col);

#define ROW 16
#define COL 15
#define EMPTY 0
#define WHITE 1
#define BLACK 2

int board[ROW][COL];

int init_board()
{
    board[ROW][COL] = EMPTY ;
    int i, j;
    for (i = 0; i < ROW; i++)
        for (j = 0; j < COL; j++)
            board[i][j] = EMPTY;

    printf(" ");
    for (j = 0; j < COL; j++) printf("%d ", j % 10);
    printf("\n");

    for (i = 0; i < ROW; i++)
    {
        printf("%2d", i + 1);              // 行号提示（第一列）
        for (j = 0; j < COL; j++)
        {
            if (board[i][j] == EMPTY)
                draw_board(i, j);
            else
                draw_chess(i, j);

            if (j < COL - 1) printf("─"); // 格点之间的横线
        }
        printf("\n");
    }

}


void draw_board(int row, int col)
{
    if (row == 0 && col == 0)              printf("┌");
    else if (row == 0 && col == COL-1)     printf("┐");
    else if (row == ROW-1 && col == 0)     printf("└");
    else if (row == ROW-1 && col == COL-1) printf("┘");
    else if (row == 0)                     printf("┬");   // 顶边中间
    else if (row == ROW-1)                 printf("┴");   // 底边中间
    else if (col == 0)                     printf("├");
    else if (col == COL-1)                 printf("┤");
    else                                   printf("┼");
}

int draw_chess(int row,int col)
{

}

int main()
{
    init_board();
}
