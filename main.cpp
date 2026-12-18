#include <cstdio>
#include <cstdlib>
#include <ctime>
#include "MazeStack.h"
#include "MazeQueue.h"//預設
////////////////
#include <iostream>
using namespace std;

#define MAX_N           30 //行&列數上限
#define MAX_LOOTS       4 //戰利品
#define ROAD            0
#define WALL            1
#define ROOMBA          2 //掃地機器人

#define INIT_STAMINA    65 //初始體力
#define HEAL_AMOUNT     8 //補包

#define ENABLE_SHORTEST 0

int rows = 0, cols = 0; //胖橘座標
int maze[MAX_N][MAX_N]; //地圖
			//
			//代號	意義			代號	意義
			//S	起點			E	終點
			//#	家具			R	掃地機器人
			//.	未拜訪走道		x	走過但非成功路線
			//*	成功抵達終點的路線	@	成功叼到終點的物品
			//$	有找到但沒帶走的物品	?	完全沒找到的物品

static bool loadMaze(const char *filename)
{
    std::FILE *fp = std::fopen(filename, "r");
    if (fp == NULL) return false;

    if (std::fscanf(fp, "%d,%d", &rows, &cols) != 2 ||
        rows < 1 || rows > MAX_N || cols < 1 || cols > MAX_N) {
        std::fclose(fp);
        return false;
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
    }
    char extra;
    bool validEnd = (std::fscanf(fp, " %c", &extra) == EOF);
    std::fclose(fp);
    return validEnd && maze[0][0] == ROAD && maze[rows - 1][cols - 1] == ROAD && lootSpaces >= MAX_LOOTS;
}

static void generateLoots() //戰利品放置
{
    // TODO
}

static bool solveMaze()//執行結果(三)
{
    // TODO
    return false; //未成功(存在的)
}

static int solveMazeShortestPath() //最短路徑
				   //種可能性，一是給queqe用的(BFS)，二是呼叫很多次solveMaze，用以解決(堆疊)(DFS)
				   //問題：堆疊要怎麼知道自己是最短路徑(若有多可能路徑)
				   //答案：堆疊不知，需額外的變數紀錄目前找到的最短路徑
{
    // TODO
    int shortestSteps = -1;
    //對solveMaze多次呼叫(是否是遞迴有待確認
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
