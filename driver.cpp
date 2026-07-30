#include <iostream>
#include "PGMimageProcessor.h"



int main(int argc ,char* argv[] ){
std::string input;
std::string outputPGM ;
std::string outputPPM;
int minValid = 1;
int min , max;
unsigned char threshold = 128;



for(int i = 1; i < argc; i++){
std::string argu = argv[i];
if(argu =="-m"){
minValid = std::stoi(argv[i+1]);
//std::cout << minValid << "\n";
}
if(argu =="-f"){
min = std::stoi(argv[i+1]);
max = std::stoi(argv[i+2]);
}
if(argu == "-t"){
threshold = std::stoi(argv[i+1]);
}
if(argu== "-p"){

}
if(argu=="-w"){
outputPGM = argv[i+1];
}
if(argu=="-b"){
outputPPM = argv[i+1];

}

}
input= argv[argc-1]; 
if(PGM::validate(input)){
MKTTSH034::PGMimageProcessor<PGM> processor = MKTTSH034::PGMimageProcessor<PGM>(input);
processor.readInImageToBuffer();
processor.extractComponents(threshold,minValid);
processor.filterComponentsBySize(min,max);
processor.printComponentData();
processor.writeComponents(outputPGM,outputPPM);
}

else{

MKTTSH034::PGMimageProcessor<PPM> processor = MKTTSH034::PGMimageProcessor<PPM>(input);
processor.readInImageToBuffer();
processor.extractComponents(threshold,minValid);
processor.filterComponentsBySize(min,max);
processor.printComponentData();
processor.writeComponents(outputPGM,outputPPM);


}

}
