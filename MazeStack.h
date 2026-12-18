#ifndef MAZE_STACK_H
#define MAZE_STACK_H

#include <cassert>

#define MAX_STACK_SIZE 900

typedef struct {
    int r;
    int c;
} Point;

class MazeStack {
private:
    Point data[MAX_STACK_SIZE];
    int topIdx;

public:
    MazeStack() { Zero(); }

    void  Zero()          { topIdx = -1; }
    bool  isEmpty() const { return (topIdx == -1); }
    bool  isFull() const  { return (topIdx >= MAX_STACK_SIZE - 1); }
    int   Size() const    { return topIdx + 1; }

    void  Push(Point p) {
	    if(isFull() == false)
	    {
		    data[++topIdx] = p; 
	    }
    }

    void  Pop() {
	    if(isEmpty() == false)
	    {
		    topIdx--;
	    }
    }

    Point Top() const {
	    if(isEmpty() == true)
	    {
		    return {-1, -1};
	    }
	    else
	    {
		    return data[topIdx];
	    }
    }

    Point GetAt(int idx) const {
	    if(idx < 0 || idx > topIdx)
	    {
        	return {-1, -1};
	    }
	    else
	    {
		    return data[idx];
	    }
    }
};

#endif
