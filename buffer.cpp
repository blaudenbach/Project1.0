//-------------------------------------------------------------------------------
// BUFFER.CPP
// This file stores the relevant source code for the methods contained in the 
// buffer class. 
// Author: Lucas Hirt
//-------------------------------------------------------------------------------
// 
//-------------------------------------------------------------------------------

#include "buffer.h"
#include <string>

// @brief Default constructor.
// @pre   None
// @post  An array of 50 State structs are dynamically allocated. *ptr is initalized to point to this
//        array of structs. All numerical variables of the struct are initialized to 0 and every struct's 
//        stateName corresponds with a single state from stateList[].
Buffer::Buffer(){
    State *state_x = new State[50];
    ptr = state_x;
    for(int i=0;i<=49;i++){
        state_x[i].greatestLat = 0;
        state_x[i].leastLat = 0;
        state_x[i].leastLong = 0;
        state_x[i].greatestLong = 0;
        stateList[i].copy(state_x[i].stateName,2,0);
        for(int j=0;j<=3;j++){
            state_x[i].zipCode[j] = 0;
        }
    }
}


// @brief Destructor.
// @pre   *ptr points to the State struct array
// @post  Dynamically allocated struct array is returned to memory
Buffer::~Buffer(){
    for(int i=0;i<=49;i++)
        delete[] ptr;
}


// @brief Outputs a partial table such that it only shows information for the state of the users choosing
// @pre   String containing abbrevation for the state in which the user wants information for
// @post  If string is correct, information for state is output, otherwise error message is thrown.
void Buffer::outputState(std::string state){
    for(int i=0;i<=49;i++){
        if(state == stateList[i]){
            outputHeader();
            ptr[i].outputState();
            return;
        }
    }
    std::cout << "ERROR: State could not be found." << std::endl;
}


// @brief Parses through the entire file and properly assigns the values to each member of
//        the State struct.
// @pre   File name has been acquired from user and the file is in a format such that the order goes:
//        zipcode,placename,state,county,latitude,longitude
// @post  All 50 members of the State struct array have values assigned for all members in the State 
//        struct.
void Buffer::createTable(){
    std::ifstream myFile;
    std::string inputBuffer;
    myFile.open(fileName);
    while(getline(myFile,inputBuffer)){
        std::istringstream s(inputBuffer);
        std::string field;
        while(getline(s,field,',')){
            try{
                stoi(field);
            }
            catch(std::invalid_argument(field)){
                continue;
            }
            int tempZipCode = stoi(field);
            getline(s,field,',');
            getline(s,field,',');
            for(int i=0;i<=49;i++){
                if(field == stateList[i]){
                    stateList[i].copy(ptr[i].stateName,2,0);
                    getline(s,field,',');
                    getline(s,field,',');
                    float tempLatit = stof(field);
                    getline(s,field,',');
                    float tempLongit = stof(field);
                    ptr[i].updateZipCode(tempZipCode,tempLatit,tempLongit);
                }else if(i == 49 && field != stateList[i]){
                    for(int i=0;i<=3;i++)
                        getline(s,field,',');             
                }
            }
        }
    }
    myFile.close();
}


// @brief Outputs the state abbreviation and all 4 zipcodes for each member in the State struct array.
// @pre   createTable() has been run.
// @post  5 columns output to terminal. State abbreviation, northern most zip, southern most, eastern
//        most and western most.
void Buffer::outputTable(){
    outputHeader();
    for(int i=0;i<=49;i++)
        ptr[i].outputState();   
}


// @brief Outputs the state abbreviation and all 4 zipcodes for a State struct object.
// @pre   outputTable() or outputState(string) is invoked.
// @post  None
void Buffer::State::outputState(){
    std::cout << std::setw(5) << std::left << std::setw(0) << stateName[0] << stateName[1]
              << std::setw(17) << std::right << zipCode[maxLat] 
              << std::setw(16) << std::right << zipCode[minLat]
              << std::setw(15) << std::right << zipCode[minLong]
              << std::setw(15) << std::right << zipCode[maxLong] << std::endl;
}


// @brief Readability function that outputs labels for each column of data output by the table.
// @pre   None
// @post  None
void Buffer::outputHeader(){
    std::cout << std::setw(5) << std::left << "State"
              << std::setw(15) << std::right << "Northern-Most"
              << std::setw(15) << std::right << "Southern-Most"
              << std::setw(15) << std::right << "Eastern-Most"
              << std::setw(15) << std::right << "Western-Most" << std::endl;
}


// @brief Compares the values of the members of the State object and updates them based on the
//        input from the file.
// @pre   createTable() is invoked and file name has been acquired.
// @post  The State object will have greatestLat, leastLat, leastLong, greatestLong and all zipCode[]
//        members properly updated.
void Buffer::State::updateZipCode(int zip_code,float latit,float longit){
    if(greatestLat == 0)
        greatestLat = latit;
    if(leastLat == 0)
        leastLat = latit;
    if(leastLong == 0)
        leastLong = longit;
    if(greatestLong == 0)
        greatestLong = longit;

    if(greatestLat < latit){
        greatestLat = latit;
        zipCode[maxLat] = zip_code;
    }
    else if(latit < leastLat){
        leastLat = latit;
        zipCode[minLat] = zip_code;
    }
    if(longit < leastLong){
        leastLong = longit;
        zipCode[minLong] = zip_code;
    }
    else if(greatestLong < longit){
        greatestLong = longit;
        zipCode[maxLong] = zip_code; 
    }
}

// @brief Acquires the filename from the user and stores it in the class.
// @pre   None
// @post  File name string is acquired from user and stored in the class. Will throw error if the
//        file is non-existent
void Buffer::getFileName(){
    std::cin >> Buffer::fileName;
    std::ifstream testFile(fileName);
    if(testFile.fail()){
        std::cout << "Invalid filename." << std::endl;
        std::cout << "Input file name: ";
        return getFileName();
    }
}
