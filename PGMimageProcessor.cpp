#include "PGMimageProcessor.h"
#include <queue>

namespace MKTTSH034 {

template <typename T >
void PGMimageProcessor<T>::readInImageToBuffer(){
    const unsigned char * tempBuffer;

    // check if it's greyscale
    if(PixelSize == 1){
        tempBuffer = image.getBuffer();
    }

    // if it's a colour image convert it to greyscale first
    if(PixelSize == 3){
        tempBuffer = image.getGreyScaleVersion();
        //std::cout << "working with PPM";
    }

    // fill the 2D buffer from the 1D image buffer
    buffer2D = new unsigned char*[height];
    int k = 0;
    for(int x = 0; x < height; x++){
        buffer2D[x] = new unsigned char[width * PixelSize];
        for(int i = 0; i < width * PixelSize; i++){
            buffer2D[x][i] = tempBuffer[k];
            k++;
        }
    }
}

template <typename T >
int PGMimageProcessor<T>::extractComponents(unsigned char threshold , int size) {

    std::queue<std::pair<int, int>> unprocessed; // queue for BFS
    int c = 0; // component ID

    for (int x = 0; x < height; x++) {
        for (int i = 0; i < width * PixelSize; i++) {

            // check threshold and if pixel was not visited
            if (int(buffer2D[x][i]) >= int(threshold)) {

                ConnectedComponent component = ConnectedComponent(i, x, c); // new component
                buffer2D[x][i] = 0; // mark as visited

                // check neighbors and push them to the queue
                if (i != 0)
                    unprocessed.push({i - 1, x});
                if (i != width * PixelSize - 1)
                    unprocessed.push({i + 1, x});
                if (x != 0)
                    unprocessed.push({i, x - 1});
                if (x != height - 1)
                    unprocessed.push({i, x + 1});

                // do BFS while queue not empty
                while (!unprocessed.empty()) {
                    std::pair<int, int> test = unprocessed.front();
                    int xCoord = test.first;
                    int yCoord = test.second;
                    unprocessed.pop();

                    // if neighbor passes threshold and not visited
                    if (int(buffer2D[yCoord][xCoord]) >= int(threshold)) {
                        component.addPosition(xCoord, yCoord);
                        buffer2D[yCoord][xCoord] = 0; // mark as visited

                        // push neighbors of neighbor
                        if (xCoord != 0)
                            unprocessed.push({xCoord - 1, yCoord});
                        if (xCoord != width * PixelSize - 1)
                            unprocessed.push({xCoord + 1, yCoord});
                        if (yCoord != 0)
                            unprocessed.push({xCoord, yCoord - 1});
                        if (yCoord != height - 1)
                            unprocessed.push({xCoord, yCoord + 1});
                    }
                }

                // only add component if it meets size threshold
                if (component.size >= size) {
                    vec.push_back(std::make_unique<ConnectedComponent>(component));
                }

                c++; // next component ID
            }
        }
    }

    return 8; // just return something
}

template <typename T >
int PGMimageProcessor<T>::getLargestSize(void) const {
    int bigst = 0;
    for (auto i = vec.begin(); i < vec.end(); i++){
        if(bigst == 0){
            bigst = (*(i))->size;
        }
        else {
            if ((*(i))->size > bigst ){
                bigst = (*(i))->size;
            }
        }
    }
    return bigst/PixelSize;
}

template <typename T >
int PGMimageProcessor<T>::getSmallestSize(void) const {
    int smlst = height * width;
    for (auto i = vec.begin(); i < vec.end(); i++){
        if ((*(i))->size < smlst ){
            smlst = (*(i))->size;
        }
    }
    return smlst/PixelSize;
}

template <typename T > 
bool PGMimageProcessor<T>::writeComponents(const std::string & PGMout , const std::string & PPMout){
    unsigned char * PGMBuffer = new unsigned char[width * height];
    unsigned char * PPMBuffer = new unsigned char[height * width * 3];

    if(PixelSize == 3){
        // allocate the 2D PPM buffer
        unsigned char ** PPMBuffer = new unsigned char*[height];
        unsigned char * PGMBuffer = new unsigned char[width * height];

        const unsigned char * buf = image.getBuffer(); // get original buffer

        int k = 0;
        for(int x = 0; x < height; x++){
            PPMBuffer[x] = new unsigned char[width * PixelSize];
            for(int i = 0; i < width * PixelSize; i++){
                PPMBuffer[x][i] = buf[k];
                k++;
            }
        }

        // colour the components
        for(auto i = vec.begin(); i < vec.end(); i++){
            (*(i))->writeComponentToBufferWithColor(PPMBuffer);
        }

        // flatten buffer and write PPM
        unsigned char * buf1 = new unsigned char[width * height * PixelSize];
        k = 0;
        for(int x = 0 ; x < height ; x++){
            for(int i = 0; i < width * PixelSize; i++){
                buf1[k] = PPMBuffer[x][i];
                k++;
            }
        }

        image.setImageData(buf1, width, height);
        image.write(PPMout);

        // draw for greyscale image
        buffer2D = new unsigned char*[height];
        for(int x = 0; x < height; x++){
            buffer2D[x] = new unsigned char[width * PixelSize];
            for(int i = 0 ; i < width * PixelSize ; i++){
                buffer2D[x][i] = 0;
            }
        }

        for(auto i = vec.begin(); i < vec.end(); i++){
            (*(i))->writeComponentToBuffer(buffer2D);
        }

        k = 0;
        for(int x = 0 ; x < height ; x++){
            for(int i = 0; i < width * PixelSize; i += PixelSize){
                PGMBuffer[k] = buffer2D[x][i];
                k++;
            }
        }

        Image<PGM> pgmimage = Image<PGM>();
        pgmimage.setImageData(PGMBuffer, width, height);
        pgmimage.write(PGMout);
        for(int x = 0 ; x < height ; x++){
        delete[] PPMBuffer[x];
    }
    delete [] PPMBuffer;
    delete [] PGMBuffer;
    }
    
    else{
        // grayscale image
        unsigned char ** PPMBuffer;

        buffer2D = new unsigned char*[height];
        for(int x = 0; x < height; x++){
            buffer2D[x] = new unsigned char[width * PixelSize];
            for(int i = 0 ; i < width * PixelSize ; i++){
                buffer2D[x][i] = 0;
            }
        }

        for(auto i = vec.begin(); i < vec.end(); i++){
            (*(i))->writeComponentToBuffer(buffer2D);
        }

        int k = 0;
        for(int x = 0 ; x < height ; x++){
            for(int i = 0; i < width * PixelSize; i += PixelSize){
                PGMBuffer[k] = buffer2D[x][i];
                k++;
            }
        }

        image.setImageData(PGMBuffer, width, height);
        image.write(PGMout);

        // now do the colour version
        PPMBuffer = new unsigned char*[height];
        for(int x = 0; x < height; x++){
            PPMBuffer[x] = new unsigned char[width * 3];
            for(int i = 0; i < width * PixelSize; i++){
                for(int c = 0; c < 3; c++){
                    PPMBuffer[x][i * 3 + c] = buffer2D[x][i];
                }
            }
        }

        for(auto i = vec.begin(); i < vec.end(); i++){
            (*(i))->writeComponentToBufferWithColor(PPMBuffer, true);
        }

        int bufInd = 0;
        unsigned char * PPMBuffer2 = new unsigned char[height * width * 3];
        for(int x = 0; x < height; x++){
            for(int i = 0; i < width * 3; i++){
                PPMBuffer2[bufInd] = PPMBuffer[x][i];
                bufInd++;
            }
        }

        Image<PPM> imagePPM = Image<PPM>();
        imagePPM.setImageData(PPMBuffer2, width, height);
        imagePPM.write(PPMout);
        for(int x = 0 ; x < height ; x++){
        delete[] PPMBuffer[x];
    }
    delete [] PPMBuffer;
    delete [] PPMBuffer2;
    }

    // clean up
    for(int x = 0 ; x < height ; x++){
        delete[] buffer2D[x];
    }
    delete [] buffer2D;
    buffer2D = nullptr;

    return false;
}

template <typename T >
int PGMimageProcessor<T>::filterComponentsBySize(int minSize, int maxSize){
    std::vector<int> toRemove;
    int c = vec.size();

    for(auto i = vec.begin(); i < vec.end(); i++){
        if((*i)->size/PixelSize < minSize){
            vec.erase(i);
            c--;
            i--;
        }
        else{
            if((*i)->size/PixelSize > maxSize){
                vec.erase(i);
                c--;
                i--;
            }
        }
    }

    return c;
}

template <typename T >
void PGMimageProcessor<T>::printComponentData(const ConnectedComponent & theComponent) const {
    std::cout << "Component ID:" << theComponent.ID << " Component Size: " << theComponent.size << std::endl;
}

template<typename T>
int PGMimageProcessor<T>::getComponentCount() const {
    int Count = 0;
    for(auto i = vec.begin(); i < vec.end(); i++){
        Count++;
    }
    return Count;
}

template<typename T>
const int PGMimageProcessor<T>::getSize(int position){
    return vec[position]->size/PixelSize;
}

template<typename T>
void PGMimageProcessor<T>::printComponentData(){
    for(auto i = vec.begin(); i < vec.end(); i++){
        std::cout << "Component ID: " << (*(*i)).ID << " Component Size: " << ((*(*i)).size) / PixelSize << std::endl; 
    }
}

// explicitly tell compiler which versions to compile
template class PGMimageProcessor<PGM>;
template class PGMimageProcessor<PPM>;

}


/*
int main(void){

MKTTSH034::PGMimageProcessor<PPM> process = MKTTSH034::PGMimageProcessor<PPM>("Birds-1.pgm");
process.readInImageToBuffer();

unsigned char b =35;
 process.extractComponents(b,1000);
 std::cout << process.getComponentCount();
 std::string name = "test.pgm";
  std::string name1 = "test.ppm";
process.writeComponents(name,name1);
process.getComponentCount();
return 0;
}

*/
