#include "ConnectedComponent.h"
#include <iostream>

// adds a new (x,y) pixel to the component
void ConnectedComponent::addPosition(int x , int y){
    positions.push_back({x,y}); // store the new position
    updateMinMax(x,y); // update min/max x and y values for the bounding box
    size++; // increase the size of the component
}

// writes the component into a greyscale buffer (255 means white)
void ConnectedComponent::writeComponentToBuffer(unsigned char ** buffer){
    for(std::vector<std::vector<int>>::iterator i = positions.begin(); i < positions.end(); i++){
        int x = (*(i))[0];
        int y = (*(i))[1];
        buffer[y][x] = 255; // set pixel to white
    }
}

// draws a green rectangle around the component on a color buffer (PPM format)
void ConnectedComponent::writeComponentToBufferWithColor(unsigned char ** buffer){
    int start = minX;

    

    // draw top and bottom borders
    for(int c = minX ; c < maxX ; c += 3){
        buffer[minY][start] = 0;
        buffer[minY][start+1] = 255;
        buffer[minY][start+2] = 0;

        buffer[maxY][start] = 0;
        buffer[maxY][start+1] = 255;
        buffer[maxY][start+2] = 0;

        start += 3;
    }

    // draw left and right borders
    start = minY;
    for(int c = minY ; c < maxY ; c++){
        buffer[c][minX] = 0;
        buffer[c][minX+1] = 255;
        buffer[c][minX+2] = 0;

        buffer[c][maxX-2] = 0;
        buffer[c][maxX-1] = 255;
        buffer[c][maxX] = 0;
    }
}

// same as above but adjusted for a buffer where RGB values are side-by-side (flat format)
void ConnectedComponent::writeComponentToBufferWithColor(unsigned char ** buffer, bool m ){
    int start = minX * 3;

    // top and bottom borders
    for(int c = minX * 3 ; c < (maxX) * 3 ; c += 3){
        buffer[minY][start] = 0;
        buffer[minY][start+1] = 255;
        buffer[minY][start+2] = 0;

        buffer[maxY][start] = 0;
        buffer[maxY][start+1] = 255;
        buffer[maxY][start+2] = 0;

        start += 3;
    }

    // left and right borders
    start = minY;
    for(int c = minY ; c < maxY ; c++){
        buffer[c][minX * 3] = 0;
        buffer[c][minX * 3 + 1] = 255;
        buffer[c][minX * 3 + 2] = 0;

        buffer[c][maxX * 3] = 0;
        buffer[c][maxX * 3 + 1] = 255;
        buffer[c][maxX * 3 + 2] = 0;
    }
}

// deep copy assignment operator
ConnectedComponent & ConnectedComponent::operator=(const ConnectedComponent & rhs){
    size = rhs.size;
    minX = rhs.minX;
    minY = rhs.minY;
    maxX = rhs.maxX;
    maxY = rhs.maxY;
    positions = rhs.positions; // copy positions
    ID = rhs.ID;

    // unnecessary here, positions already copied above
    for(int x = 0; x < rhs.positions.size(); x++){
        positions.push_back(rhs.positions[x]); // this duplicates positions (optional to remove)
    }

    return *this;
}

// move assignment operator
ConnectedComponent & ConnectedComponent::operator=(ConnectedComponent && rhs){
    size = std::move(rhs.size);
    minX = std::move(rhs.minX);
    minY = std::move(rhs.minY);
    maxX = std::move(rhs.maxX);
    maxY = std::move(rhs.maxY);
    ID = std::move(rhs.ID);
    positions = std::move(rhs.positions); // move the vector instead of copying
    return *this;
}

// updates the min/max x and y values (bounding box) as new positions are added
void ConnectedComponent::updateMinMax(int x, int y){
    if(x > maxX){
        maxX = x;
    }
    if(x < minX){
        minX = x;
    }
    if(y > maxY){
        maxY = y;
    }
    if(y < minY){
        minY = y;
    }
}

