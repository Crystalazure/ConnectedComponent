#include <vector>

class ConnectedComponent {
public:
    std::vector<std::vector<int>> positions; // stores all the (x,y) positions of pixels in the component
    int size; // total number of pixels in the component
    int minX, maxX, minY, maxY; // bounding box values
    int ID; // unique ID for the component

    // constructor to initialize the component with the first pixel
    ConnectedComponent(int x, int y, int ID) 
        : size(1), minX(x), maxX(x), minY(y), maxY(y), ID(ID) {
        positions.push_back({x, y});
    }

    // destructor (default is fine here since no manual memory used)
    ~ConnectedComponent() {}

    // move constructor - transfers ownership of data
    ConnectedComponent(ConnectedComponent && rhs)
        : size(rhs.size), minX(rhs.minX), minY(rhs.minY), 
          maxX(rhs.maxX), maxY(rhs.maxY), ID(rhs.ID) {
        positions = std::move(rhs.positions);
    }

    // copy constructor - makes a deep copy
    ConnectedComponent(const ConnectedComponent & rhs)
        : size(rhs.size), minX(rhs.minX), minY(rhs.minY), 
          maxX(rhs.maxX), maxY(rhs.maxY), ID(rhs.ID) {
        positions = rhs.positions;
    }

    // copy assignment operator (definition will be in .cpp)
    ConnectedComponent & operator=(const ConnectedComponent & rhs);

    // move assignment operator (definition will be in .cpp)
    ConnectedComponent & operator=(ConnectedComponent && rhs);

    // adds a new (x,y) pixel to the component
    void addPosition(int x, int y);

    // writes the component's pixels into a greyscale buffer (PGM)
    void writeComponentToBuffer(unsigned char ** buffer);

    // writes the component into a color buffer (PPM), using random color
    void writeComponentToBufferWithColor(unsigned char ** buffer);

    // updates min/max x and y when a new point is added
    void updateMinMax(int x, int y);

    // writes the component with color (with the option for special mode)
    void writeComponentToBufferWithColor(unsigned char ** buffer, bool m);

    // returns size of the component (alias)
    const int getSize(int position);
};






