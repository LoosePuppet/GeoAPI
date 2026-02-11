# Geoapify program
## Compilation
When compiling the program for ARM redefine LIBRARIES var to aditionally include zlib, libssl and libcrypto or the linker will throw errors.  
## Running the program
To run the program you need to provide a file from which the program will read the api key for Geoapify, where the api key is the first line of the file.
