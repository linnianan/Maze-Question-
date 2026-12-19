#include <cstdio>
#include <cstdlib>
#include <ctime>
#include "MazeStack.h"
#include "MazeQueue.h"
///////////////////
#include <iostream>
using namespace std;

#define MAX_N           30
//行&列數上限
#define MAX_LOOTS       4
//戰利品
#define ROAD            0
#define WALL            1
#define ROOMBA          2 
//掃地機器人

#define INIT_STAMINA    65 
//初始體力
#define HEAL_AMOUNT     8 
//補包

#define ENABLE_SHORTEST 0

int rows = 0, cols = 0; //胖橘座標
int maze[MAX_N][MAX_N]; //地圖
			//
			//代號	意義			代號	意義
			//S	起點				E	終點
			//#	家具				R	掃地機器人
			//.	未拜訪走道			x	走過但非成功路線
			//*	成功抵達終點的路線	@	成功叼到終點的物品
			//$	有找到但沒帶走的物品	?	完全沒找到的物品

static bool loadMaze(const char *filename)
{
    std::FILE *fp = std::fopen(filename, "r");
    if (fp == NULL) return false;

    if (std::fscanf(fp, "%d,%d", &rows, &cols) != 2 ||
        rows < 1 || rows > MAX_N || cols < 1 || cols > MAX_N) {
        std::fclose(fp);
        return false; //讀陣列大小
    }

    int lootSpaces = 0;
    for (int ii = 0; ii < rows; ii++) {
        for (int jj = 0; jj < cols; jj++) {
            if (std::fscanf(fp, "%d", &maze[ii][jj]) != 1 || maze[ii][jj] < ROAD || maze[ii][jj] > ROOMBA) {
                std::fclose(fp);
                return false;
            }
            if (maze[ii][jj] == ROAD && !(ii == 0 && jj == 0) && !(ii == rows - 1 && jj == cols - 1)) lootSpaces++;
        }
    } //讀陣列內容
    char extra;
    bool validEnd = (std::fscanf(fp, " %c", &extra) == EOF);
    std::fclose(fp);
    return validEnd && maze[0][0] == ROAD && maze[rows - 1][cols - 1] == ROAD && lootSpaces >= MAX_LOOTS;
}

static void generateLoots() //戰利品放置
{
    // TODO
}
/*
宣告一個變數紀錄當前座標：
終點：int rows = 0, cols = 0;
宣告一個列表作為堆疊
進入 while 迴圈，直到抵達終點
迴圈內部要處理上述的事情：
遇到岔路，如何向前行
遇到死路，如何回溯
堆疊裡存的資料即為起點至終點經過的座標*/
static bool solveMaze()//執行結果(三)
{
	//從0, 0開始，往四個方向前進
    // TODO
	int r, c = 0;
	MazeStack stack;
	int stamina = INIT_STAMINA;
	while(stack.isEmpty() == false && stamina != 0)
	{
		if(r == rows-1 && c == cols-1)
		{
			//呼叫地圖列印的函數
			return true;
		}
		else if(maze[r+1][c] != WALL && )
		{
				r++;
		}
		else if(maze[r][c-1] != WALL)
		{
			//問題：會不會我從左邊來，右邊發現是死路，卻繞回去，堆疊還在？
			//是否要同時確認我要去的方向是不是上一步
				c--;
		}
		else if(maze[r-1][c] != WALL)
		{
					r--;
		}
		else if(maze[r][c+1] != WALL //&& 還沒走過 -> 走過的要標記)
		{
					c++;
		}
		return false; //未找到或體力不足(允許存在的)
}

static int solveMazeShortestPath() //最短路徑；給queqe用的(BFS)
{
    // TODO
    int shortestSteps = -1;
    return -1;
}

static void printMazeAndReport(bool found, int shortestSteps) //結果列印
{
    // TODO
    (void)found; //表示不用到回傳值
    (void)shortestSteps;

}

int main(int argc, char *argv[])
{
    int choice = 1;
    const char *fname = "data1.txt";

    std::srand((unsigned int)std::time(NULL)); //還不知用途
    if (argc > 1) {
        fname = argv[1]; //如果有在參數列放要的檔案(argc[1])有值，用人家給的
    } else {
        std::printf("胖橘要去哪個房間？(1 / 2 / 3/ 4): ");
        if (std::scanf("%d", &choice) != 1 || choice < 1 || choice > 4) {
            std::printf("輸入有誤，使用 data1.txt\n");
            choice = 1;
        }
    	if (choice == 2)      fname = "data2.txt";
    	else if (choice == 3) fname = "data3.txt";
    	else if (choice == 4) fname = "data4.txt";
    	else                  fname = "data1.txt";
    }

    if (!loadMaze(fname)) {
        std::fprintf(stderr, "無法讀取地圖或地圖格式錯誤: %s\n", fname);
        return 1;
    }

    generateLoots();
    bool found = solveMaze();
    int shortestSteps = -1;
    if (ENABLE_SHORTEST) shortestSteps = solveMazeShortestPath();
    printMazeAndReport(found, shortestSteps);
    return 0;
}
