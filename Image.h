
// copyright, Patrick Marais
// Department of Computer Science
// University of Cape Town
// (c) 2025

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

#ifndef _PGMI_H
#define _PGMI_H

using namespace std;
class PGM{
   public:
  int PixelSize=1;
  std::string header  = "P5";
  
  virtual std::string getHeader(){
  return header;
  }
  
  static bool validate(const string & name){
  std::string ext = name.substr(name.size()-3,name.size());
 
  if(ext == "pgm"){
  return true;
  }
  return false;
  }
  
};
class PPM:  public PGM{
public:
int PixelSize=3;
std::string header  = "P6";

std::string getHeader(){
  return header;
  }

};


template <typename T = PPM>
class Image {
private:
    unsigned char* buffer;
    int width, height;
    T * type;
    std::string headerType;
    int PixelSize;
    
public:
    // alway create an empty PGMimage, then call read() or setImageData() to fill it.
    Image() : buffer(nullptr), width(0), height(0) {
    type = new T();
   headerType = type->header;
   PixelSize = type->PixelSize;
       
    }
    Image(const Image & rhs ):width(rhs.width),height(rhs.height),PixelSize(rhs.PixelSize),headerType(rhs.headerType){
      if(buffer != nullptr){
         delete [] buffer;
      }
      buffer= new unsigned char[width*height*PixelSize];
      for(int i = 0; i < width*height*PixelSize;i++){
          buffer[i]= rhs.buffer[i];
      }
      type = new T();
    }
    
    Image(Image && rhs):width(rhs.width),height(rhs.height),PixelSize(rhs.PixelSize),headerType(rhs.headerType){
    if(buffer != nullptr){
         delete [] buffer;
      }
      buffer= new unsigned char[width*height*PixelSize];
      for(int i = 0; i < width*height*PixelSize;i++){
          buffer[i] =rhs.buffer[i];
      }
      type = new T();
      rhs.buffer = nullptr;
      rhs.type = nullptr;
      
    }
    
    
    
    ~Image() { if (buffer) delete[] buffer; }
    
    Image && operator= (Image & rhs ){
      if(buffer != nullptr){
         delete [] buffer;
      }
      buffer= new unsigned char[width*height*PixelSize];
      for(int i = 0; i < width*height*PixelSize;i++){
          buffer[i] = rhs.buffer[i];
      }
      
      type = rhs.type;
       return *this;

    
    }
    
    Image & operator=(const Image & rhs){
    if(buffer != nullptr){
         delete [] buffer;
      }
      buffer= new unsigned char[width*height*PixelSize];
      for(int i = 0; i < width*height*PixelSize;i++){
          buffer[i] = rhs.buffer[i];
      }
      type = rhs.type;
       return *this;
    } 
    
    
    
    // getters
    const unsigned char* getBuffer(void) const
    {
        return buffer;
    }
    
     void getPixelSize(int& pixSize){
     pixSize=PixelSize;
     }
     
    void getDims(int& wd, int& ht) const
    {
        wd = width; ht = height;
    }

    // set Image data from existing sized buffer (1D flattened array)
  //template<typename T>
void setImageData(unsigned char* data, int wd, int ht)
{
    if (data == nullptr || wd < 1 || ht < 1)
    {
        cerr << "setImageData() invalid data specified - aborted.\n";
        return;
    }
    if (buffer) delete[] buffer;
    buffer = new unsigned char[wd * ht*PixelSize];
    width = wd; height = ht;
    for (size_t i = 0; i < wd * ht*PixelSize; ++i) buffer[i] = data[i];
}

//template <typename T>
void read(const string& fileName)
{
     if(PGM::validate(fileName)){
       PGM * a = new PGM();
       headerType = a->getHeader();
       PixelSize = a->PixelSize;
       
       }
      
       
    //cout << T;
    ifstream ifs(fileName, ios::binary);
    if (!ifs)
    {
        cerr << "Failed top open file for read: " << fileName << endl;
        return;
    }
    string line;
    ifs >> line >>ws;
    if (line != headerType)
    {
        cerr << "Malformed PGM file - magic is: " << line << endl;
        return;
    }
    while (getline(ifs, line))
    {
        //cout << line << endl;
        if (line[0] != '#') break;
    }
    istringstream iss(line);
    iss >> width >> height;
    //cout << "width, height = (" << width << "," << height << ")\n";

    if (!iss)
    {
        cerr << "Header not correct - unexpected image sizes found: " << line << endl;
        return;
    }
    int maxChan = 0;
    ifs >> maxChan >> ws;
    if (maxChan != 255)
    {
        cerr << "Max grey level incorect - found: " << maxChan << endl;
    }
    // start of binary block

    buffer = new unsigned char[width * height*PixelSize];
    ifs.read(reinterpret_cast<char*>(buffer), width * height*PixelSize);

    if (!ifs)
    {
        cerr << "Failed to read binary block - read\n";
    }

    ifs.close();
}

//template<typename T>
void write(const string& fileName)
{
    if (buffer == nullptr || width < 1 || height < 1)
    {
        cerr << "Invalid data for PGM write to " << fileName << endl;
        return;
    }
    ofstream ofs(fileName, ios::binary);
    if (!ofs)
    {
        cerr << "Unable to open PGM output file " << fileName << endl;
        return;
    }

    ofs << headerType+"\n#File produced by P Marais\n" << width << " " << height << endl << 255 << endl;
    ofs.write(reinterpret_cast<char*>(buffer), width * height * PixelSize);
    if (!ofs)
    {
        cerr << "Error writing binary block of PGM.\n";
    }

    ofs.close();
}



const unsigned char * getGreyScaleVersion(void){
if( headerType == "P6"){
    unsigned char * temp = new unsigned char[width * height * PixelSize];
    
   for(int c = 0; c < width * height * PixelSize; c=c+3 ){
         unsigned char grayScaleValue = 0.299 * int(buffer[c]) + 0.587*int(buffer[c+1])  + 0.114 *int(buffer[c+2]);
         //std::cout << int(grayScaleValue)<<std::endl;
         
       for(int x = 0; x< 3;x++){
           temp[c+x] = grayScaleValue;
           //std::cout <<int(temp[c+x])<<"\n";
           }
   }
  // std::cout << " Hello"<<int(temp[0])<<" ";
   return temp;
}
if(headerType == "P5" ){
cout << "Image is already in greyscale";

}
else{
cout << "Invalid type";
}
return nullptr;
}

};
//class PGM{
  
//};

//class PGM{
//
//};

/*template <> class PGMimage<PGM> {


 std::string headerType = "P5"; 
 int PixelSize = 3; 
 
};

template <> class PGMimage<PPM> {


 std::string headerType = "P5"; 
 int PixelSize = 3; 
 
};
*/
 
 
 //#include "PGMimage.cpp"


#endif
