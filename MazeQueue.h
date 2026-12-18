#ifndef MAZE_QUEUE_H
#define MAZE_QUEUE_H

#include <cassert> //應該用不到
#include "MazeStack.h"
/*typedef struct {
    int r;
    int c;
} Point;*/

#define MAX_QUEUE_SIZE 900

class MazeQueue {
private:
    Point data[MAX_QUEUE_SIZE];
    int frontIdx;
    int rearIdx;
    int count;

public:
    MazeQueue() { Zero(); }

    void  Zero()          { frontIdx = 0; rearIdx = 0; count = 0; }
    bool  isEmpty() const { return (count == 0); }
    bool  isFull() const  { return (count >= MAX_QUEUE_SIZE); }
    int   Size() const    { return count; }

    void  Enqueue(Point p) {
        if(isFull() == false)
        {
            data[rearIdx++] = p;
        }
        //(void)p;
    }

    Point Dequeue() {
        if(isEmpty() == false)
        {
            frontIdx++;
            return data[frontIdx-1];
        }
        else
        {
            return {-1, -1};
        }

    }
};

#endif
