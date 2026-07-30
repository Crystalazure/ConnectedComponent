#include <iostream>
#include <string>
#include "Image.h"
#include <vector>
#include <memory>
#include "ConnectedComponent.h"
#include <variant>

namespace MKTTSH034 {

template<typename T>
class PGMimageProcessor {
private:
    std::vector<std::unique_ptr<ConnectedComponent>> vec; // vector that stores components
    unsigned char ** buffer2D; // 2D buffer for image data

    Image<T> image; // actual image object
    int width, height; // image dimensions
    std::string name; // name of the file
    int PixelSize; // number of bytes per pixel (1 for grey, 3 for RGB)

public:
    // constructor that loads the image and sets up everything
    PGMimageProcessor(std::string name) : name(name) {
        image = Image<T>();
        image.read(name);
        image.getDims(width, height);
        image.getPixelSize(PixelSize);
    }

    // destructor cleans up memory
    ~PGMimageProcessor() {
        if (buffer2D != nullptr) {
            for (int c = 0; c < height; c++) {
                delete[] buffer2D[c];
            }
            delete[] buffer2D;
        }
    }

    // copy constructor for deep copying the buffer and image
    PGMimageProcessor(const PGMimageProcessor & rhs) {
        width = rhs.width;
        height = rhs.height;
        PixelSize = rhs.PixelSize;

        if (buffer2D != nullptr) {
            for (int c = 0; c < height; c++) {
                delete[] buffer2D[c];
            }
            delete[] buffer2D;
        }

        buffer2D = new unsigned char * [height];
        for (int x = 0; x < height; x++) {
            buffer2D[x] = new unsigned char[PixelSize * width];
            for (int c = 0; c < width * PixelSize; c++) {
                buffer2D[x][c] = rhs.buffer2D[x][c];
            }
        }

        image = rhs.image;
    }

    // copy assignment operator
    PGMimageProcessor & operator=(const PGMimageProcessor & rhs);

    // move assignment operator
    PGMimageProcessor && operator=(PGMimageProcessor && rhs);

    // filters out components based on size thresholds
    int filterComponentsBySize(int minSize, int maxSize);

    // reads image into the 2D buffer
    void readInImageToBuffer();

    // finds components that meet the threshold and size conditions
    int extractComponents(unsigned char threshold, int size);

    // prints info of one component
    void printComponentData(const ConnectedComponent & theComponent) const;

    // prints info for all components
    void printComponentData();

    // writes processed components to PGM and PPM output files
    bool writeComponents(const std::string & PGMout, const std::string & PPMout);

    // returns size of biggest component
    int getLargestSize(void) const;

    // returns size of smallest component
    int getSmallestSize(void) const;

    // returns number of components
    int getComponentCount() const;

    // returns size of component at given position
    const int getSize(int position);
};

}

