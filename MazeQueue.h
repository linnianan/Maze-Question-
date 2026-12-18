#ifndef MAZE_QUEUE_H
#define MAZE_QUEUE_H

#include <cassert>
#include "MazeStack.h"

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
        (void)p;
    }

    Point Dequeue() {
        return {-1, -1};
    }
};

#endif
