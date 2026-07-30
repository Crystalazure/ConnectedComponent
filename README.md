PGMimageProcessor.cpp This is the class that processes the image and extracts all the components from the the given image;
driver.cpp this one is the driver for the PGMimageClass methods just to test if they were implemented corrrect and they work;
ConnectedComponent.cpp ->  This is the class that holds all the information about the connected components, including the size , the position of each pixel.This class also has method that allows it to write back to a buffer which makes it easier.
All the files ending with h are just header for the files i've mentioned above. 
I have complemented the mastery work meaning that I have templated the image class meaning that now it can work for both PPM and PGM also added another flag -b 
test.cpp -> this is the file I use to do my unit tests. in order to run the test using using make please run "make test";
