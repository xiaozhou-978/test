

#include<stdio.h>
#include<stdlib.h>

#define ROW 15
#define COL 15
#define EMPTY 0
#define WIN 0
#define DRAW 2
#define GO_ON 1
#define WHITE 1
#define BLACK 2
#define FIRST_PLAYER BLACK

void judge_check_draw();
void judge_check_win(int row,int col);
void draw_board(int row,int col);
void draw_chess(int row,int col);
void game_init();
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
void game_init()
{
    int i = 0,j = 0;
    for(i = 0; i < 15 ;i++)
        for( j = 0 ; j < 15 ; j++)
            board[i][j] = EMPTY;
    step = 1;
    player = FIRST_PLAYER ;
    error_msg = NULL;
    status = GO_ON;  
    game_start();
}

void game_over()
{
//    while (getchar() != '\n');
    system("clear");
    board_init();
    if(player == WHITE)
        printf("WIN : WHITE\n");
    else 
        printf("WIN : BLACK\n");
    
    printf("  按任意键返回主菜单...\n");
    getchar();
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
            switch(status)
            {
                case WIN:   game_over(); break;
                case GO_ON: player_change(); break;
                case DRAW:  game_over(); break;

            }
            /*
            if(status == WIN)
                game_over();
            else 
                player_change();
                */
        }
        else
            error_msg = "该位置已有棋子，请重新选择";
    }
}

//==================================胜负判断================================
void judge_check_win(int row,int col)
{
    int num_r = 0, num_c = 0, num_r_c = 0, num_r_c_o = 0;
    int i = row, j = col;
    //纵向检测个数
    for(i = row; i < 15 && board[i][col] == player ; i++) num_r++;
    for(i = row; i >= 0 && board[i][col] == player ; i--) num_r++;
    //当前所下棋子统计了两遍 -1 
    num_r--; 
    printf("%d\n",num_r);           // 测试输出
    //统计横向个数
    for(j = col;j < 15 && board[row][j] == player ; j++) num_c++;
    for(j = col;j >= 0 && board[row][j] == player ; j--) num_c++;
    num_c--; 
    printf("%d\n",num_c);
    //统计从左下向右上的个数
    for(i = row, j = col; i < 15 && j < 15 && board[i][j] == player ; i++,j++) num_r_c++;
    for(i = row, j = col; i >= 0 && j >= 0 && board[i][j] == player ; i--,j--) num_r_c++;
    num_r_c--;
    printf("%d\n",num_r_c);
    //统计从左上到右下的个数
    for(i = row, j = col; i < 15 && j >= 0 && board[i][j] == player ; i++,j--) num_r_c_o++;
    for(i = row, j = col; i >= 0 && j < 15 && board[i][j] == player ; i--,j++) num_r_c_o++;
    num_r_c_o--; 
    printf("%d\n",num_r_c_o);
    if(num_r >= 5 || num_c >= 5 || num_r_c >= 5 || num_r_c_o >=5) status = WIN;
}
void judge_check_draw()
{
    int i = 0,j = 0;
    int flag = 0;
    for(i = 0 ; i < 15 ; i++)
        for(j = 0 ; j < 15 ; j++)
            if(board[i][j] == EMPTY)
                status =  DRAW;
    status = GO_ON;
    
}


//=================================玩家相关=====================================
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
    {
        printf("警告：%s\n",error_msg);
        error_msg = NULL;
    }
    printf("[%d]输入要下的位置 ",step);
    if(player == BLACK)
        printf(" 黑方 -> ");
    else
        printf(" 白方 -> ");
    scanf("%d %d",&i,&j);
    if(!can_put_chess(i,j))
    {
        step++;
        board[i][j] = player;
        judge_check_draw();
        judge_check_win(i,j);
        return 1;
    }
    return 0;

}

//===================================棋子相关================================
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
//====================================棋盘绘制================================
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
//===============================界面=============================
void print_title() 
{
    printf("\n");
    printf("  ╔══════════════════════════════════════════════════════════════════╗\n");
    printf("  ║                                                                  ║\n");
    printf("  ║        ██████╗  ██████╗     ██████╗  █████╗ ███╗   ███╗          ║\n");
    printf("  ║        ╚════██╗██╔═████╗   ██╔════╝ ██╔══██╗████╗ ████║          ║\n");
    printf("  ║         █████╔╝██║██╔██║   ██║  ███╗███████║██╔████╔██║          ║\n");
    printf("  ║         ╚═══██╗████╔╝██║   ██║   ██║██╔══██║██║╚██╔╝██║          ║\n");
    printf("  ║        ██████╔╝╚██████╔╝   ╚██████╔╝██║  ██║██║ ╚═╝ ██║          ║\n");
    printf("  ║        ╚═════╝  ╚═════╝     ╚═════╝ ╚═╝  ╚═╝╚═╝     ╚═╝          ║\n");
    printf("  ║                                                                  ║\n");
    printf("  ║                       五 子 棋 · 开 始 界 面                     ║\n");
    printf("  ║                                                                  ║\n");
    printf("  ╚══════════════════════════════════════════════════════════════════╝\n");
    printf("\n");
}

// 打印菜单选项
void print_menu() 
{
    printf("\n");
    printf("  ┌────────────────────────────────────────────────────┐\n");
    printf("  │                                                    │\n");
    printf("  │    1. 开始游戏 (双人对战)                          │\n");
    printf("  │    2. 游戏说明                                     │\n");
    printf("  │    3. 退出游戏                                     │\n");
    printf("  │                                                    │\n");
    printf("  └────────────────────────────────────────────────────┘\n");
    printf("\n  ── 请按数字键 1 / 2 / 3 选择 ──\n");
}

// 游戏说明界面
void show_instructions()
{
    system("clear");
    printf("\n");
    printf("  ╔════════════════════════════════════════════════════╗\n");
    printf("  ║                  游 戏 说 明                       ║\n");
    printf("  ╚════════════════════════════════════════════════════╝\n");
    printf("\n");
    printf("  ● 棋盘为 15x15 网格，黑方先行。\n");
    printf("  ● 白方使用 ● 表示，黑方使用 ○ 表示。\n");
    printf("  ● 任意一方在横、竖、斜方向上首先连成五子即获胜。\n");
    printf("  ● 如果棋盘下满仍未分胜负，则为平局。\n");
    printf("\n");
    printf("  按任意键返回主菜单...\n");
    getchar();
}

//==============================主函数============================
int main()
{
    int flag = 1, option = 0;
    while(flag)
    {
        system("clear");
        print_title();
        print_menu();
        option = 0;
        scanf("%d",&option);
        getchar();
        switch(option)
        {
            case 1: game_init(); while (getchar() != '\n');break;
            case 2: show_instructions();break;
            case 3: flag = 0; break;
        }
    }
}
