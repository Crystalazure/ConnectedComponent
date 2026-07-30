driver.exe: driver.o PGMimageProcessor.o ConnectedComponent.o 
	g++  driver.o PGMimageProcessor.o ConnectedComponent.o -o driver.exe -std=c++20
PGMImageProcessor.o: PGMimageProcessor.cpp 
	g++  -c PGMimageProcessor.cpp -o PGMimageProcessor.o -std=c++20
driver.o: driver.cpp
	g++  -c driver.cpp -o driver.o -std=c++20
ConnectedComponent.o:  ConnectedComponent.cpp 
	g++ -c ConnectedComponent.cpp  -o ConnectedComponent.o  -std=c++20
test.o: test.cpp
	g++  -c test.cpp -o test.o -std=c++20 
clean:
	rm *.o driver.exe
test: PGMimageProcessor.o ConnectedComponent.o test.o
	g++ PGMimageProcessor.o test.o ConnectedComponent.o -o maketest -std=c++20
	./maketest