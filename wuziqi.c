

#include<stdio.h>
#include<stdlib.h>

#define ROW 15
#define COL 15
#define EMPTY 0
#define WIN 0
#define GO_ON 1
#define WHITE 1
#define BLACK 2
#define FIRST_PLAYER BLACK

void judge_check_win(int row,int col);
void draw_board(int row,int col);
void draw_chess(int row,int col);
void game_start();
void game_over();
int  player_input();
void player_change();
void put_chess(int row,int col, int player);
int  can_put_chess(int row, int col);
void board_init();

int board[ROW][COL];
int player = FIRST_PLAYER ;
char *error_msg = NULL;
int step = 1;
int status = GO_ON;  
//====================================游戏结束流程===========================
void game_over()
{
    system("clear");
    board_init();
    if(player == WHITE)
        printf("WIN : WHITE\n");
    else 
        printf("WIN : BLACK\n");
}

//====================================游戏流程=================================
void game_start()
{
    while(status)
    {
        system("clear");
        board_init();
        if(player_input())
        {
            if(status)
                player_change();
            else
                game_over();
        }
        else
            error_msg = "该位置已有棋子，请重新选择";
    }
}

//---------------------------------胜负判断--------------------------------
void judge_check_win(int row,int col)
{
    int num_r = 0, num_c = 0, num_r_c = 0, num_r_c_o = 0;
    int i = row, j = col;
    //纵向检测个数
    for(i = row; i < 15 && board[i][col] == player ; i++) num_r++;
    for(i = row; i >= 0 && board[i][col] == player ; i--) num_r++;
    //当前所下棋子统计了两遍 -1 
    num_r--; 
    //printf("%d\n",num_r);            测试输出
    //统计横向个数
    for(j = col;j < 15 && board[row][j] == player ; j++) num_c++;
    for(j = col;j >= 0 && board[row][j] == player ; j--) num_c++;
    num_c--; 
    //统计从左下向右上的个数
    for(i = row, j = col; i < 15 && j < 15 && board[i][j] == player ; i++,j++) num_r_c++;
    for(i = row, j = col; i >= 0 && j >= 0 && board[i][j] == player ; i--,j--) num_r_c++;
    num_r_c--; 
    //统计从左上到右下的个数
    for(i = row, j = col; i < 15 && j < 15 && board[i][j] == player && i < 15 ; i++,j--) num_r_c_o++;
    for(i = row, j = col; i >= 0 && j >= 0 && board[i][j] == player && i >= 0 ; i--,j++) num_r_c_o++;
    num_r_c_o--; 
    if(num_r >= 5 || num_c >= 5 || num_r_c >= 5 || num_r_c_o >=5) status = WIN;
}

//----------------------------------玩家相关-------------------------------------
void player_change()
{
    if(player == WHITE)
        player = BLACK;
    else
        player = WHITE;
}

int player_input()
{
    int i , j;
    if(error_msg != NULL)
        printf("警告：%s\n",error_msg);
    printf("[%d]输入要下的位置: ",step);
    scanf("%d %d",&i,&j);
    if(!can_put_chess(i,j))
    {
        step++;
        board[i][j] = player;
        judge_check_win(i,j);
        return 1;
    }
    return 0;

}

//-----------------------------------棋子相关--------------------------------
int can_put_chess(int row,int col)
{
    return board[row][col];
}

void put_chess(int row,int col,int player)
{
    if(player == WHITE) 
        board[row][col] == WHITE;
    else                
        board[row][col] == BLACK;
}
//------------------------------------棋盘绘制--------------------------------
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

//-------------------------------------主函数------------------------
int main()
{
    game_start();
}
