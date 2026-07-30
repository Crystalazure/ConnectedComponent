#define CATCH_CONFIG_MAIN 
#include "PGMimageProcessor.h"
#include "catch.hpp"




TEST_CASE("Testing methods for PGMimageProcessor.h"){

SECTION("Testing the Number of components after extracted"){
    MKTTSH034::PGMimageProcessor<PGM>  processor =  MKTTSH034::PGMimageProcessor<PGM>("Birds-1.pgm");
    processor.readInImageToBuffer();
    unsigned char threshold  = 35; 
    REQUIRE(processor.extractComponents(threshold,1000)==8);

}

 SECTION("Testing The Number of Components Detected in the Birds-1.pgm image"){
    MKTTSH034::PGMimageProcessor<PGM>  processor =  MKTTSH034::PGMimageProcessor<PGM>("Birds-1.pgm");
    processor.readInImageToBuffer();
    unsigned char threshold  = 35; 
    assert(processor.extractComponents(threshold,1000)>0);
    REQUIRE(processor.getComponentCount()==8);
    
 }
 
 SECTION("Testing the Number of Components After Filtering Using the min and max Component Sizes "){
    MKTTSH034::PGMimageProcessor<PGM>  processor =  MKTTSH034::PGMimageProcessor<PGM>("Birds-1.pgm");
    processor.readInImageToBuffer();
    unsigned char threshold  = 35; 
    assert( processor.extractComponents(threshold,1000)>0);
    REQUIRE(processor.filterComponentsBySize(5000,6500)==3);
}

 
 SECTION("Testing to Seee if the sizes of the biggest and the smallest components will be returned"){
 
    MKTTSH034::PGMimageProcessor<PGM>  processor =  MKTTSH034::PGMimageProcessor<PGM>("Birds-1.pgm");
    processor.readInImageToBuffer();
    unsigned char threshold  = 35; 
    assert(processor.extractComponents(threshold,1000)>0);
    REQUIRE(processor.getLargestSize()==7671);//Biggest TEST
    REQUIRE(processor.getSmallestSize() == 4007);//Smallest TEST
 }
 SECTION("Testing the amount of Pixels found in Each component after extraction"){
 
 
    MKTTSH034::PGMimageProcessor<PGM>  processor =  MKTTSH034::PGMimageProcessor<PGM>("Birds-1.pgm");
    processor.readInImageToBuffer();
    unsigned char threshold  = 35; 
    assert(processor.extractComponents(threshold,1000)>0);
    REQUIRE(processor.getSize(0)==5586);//Biggest TEST
    REQUIRE(processor.getSize(1) ==7082 );//Smallest TE
    REQUIRE(processor.getSize(2)==4862);//Biggest TEST
    REQUIRE(processor.getSize(3) == 7671);//Smallest TE
    REQUIRE(processor.getSize(4)==4007);//Biggest TEST
    REQUIRE(processor.getSize(5) == 6448);//Smallest TE
    REQUIRE(processor.getSize(6)==5617);//Biggest TEST
    REQUIRE(processor.getSize(7) == 4830);//Smallest TE
 }

 

 

 
 
 
 


}