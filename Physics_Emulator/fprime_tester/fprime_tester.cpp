#include "fprime_tester.hpp"
// #include <bits/stdc++.h>
#include <sys/stat.h>
// #include <sys/types.h>

// Constructor and Destructor
fprime_tester:: fprime_tester() {};
fprime_tester:: fprime_tester(int initialize) {};
// fprime_tester:: ~fprime_tester() {};


// Data send and recieve
void SendData (DataStructure& DataToSend, zmq::socket_t& SocketToSendOn) {
    zmq::message_t MsgToSend(sizeof(DataStructure));
    memcpy(MsgToSend.data(), &DataToSend, sizeof(DataStructure));
    SocketToSendOn.send(MsgToSend, zmq::send_flags::none);
}

DataStructure* RecieveData (zmq::socket_t& SocketToReadFrom) {
    zmq::message_t recievedData; // Create a recieving message
    SocketToReadFrom.recv(recievedData, zmq::recv_flags::none); // Recieve Reply from the server
    DataStructure* processedInput = static_cast<DataStructure*>(recievedData.data()); // Cast the data into a useable data structure
    return processedInput;
}


// File Path Stuff
std::string repoPath() {
    // Find where the repository is put
    char temp[PATH_MAX];
    std::string currentD = getcwd(temp, sizeof(temp)) ? std::string( temp ) : std::string(""); // Get the current working directory as a string
    std::string relativeD = currentD.substr(0, currentD.find("BashTesting")); // Chop off everything that isn't in the repo

    return relativeD;
}

std::string timeString() {
    time_t now = time(0);
    tm *ltm = localtime(&now);

    ltm->tm_year += 1900;   // Idk why this is just what you are supposed to do
    ltm->tm_mon++;          // This indexes Jan as 0 so you add 1
    
    std::string time_String = std::to_string(ltm->tm_year)     + "_" 
                            + std::to_string(ltm->tm_mon)   + "_" 
                            + std::to_string(ltm->tm_mday)  + "_" 
                            + std::to_string(ltm->tm_hour)  + "_" 
                            + std::to_string(ltm->tm_min)   + "_" 
                            + std::to_string(ltm->tm_sec);
    
    return time_String;
}

std::string makeRunDir() {
    std::string filePath = repoPath() + "/BashTesting/Logs";
    std::string dirName = "Run__" + timeString();

    std::string dirPath = filePath + "/" + dirName;

    const char* dirPath_char = dirPath.c_str() ;
    int status = mkdir(dirPath_char, 0777);
    if (status == -1) {
        std::cout << dirPath_char << "failed" << std::endl;
    } else {
        std::cout << "created" << std::endl;
    }

    return dirPath;
}

std::string fileName() {
    time_t now = time(0);
    tm *ltm = localtime(&now);

    ltm->tm_year += 1900;   // Idk why this is just what you are supposed to do
    ltm->tm_mon++;          // This indexes Jan as 0 so you add 1
    
    std::string fileName = "Run__" + timeString() + ".txt";
    
    return fileName;
}

std::ofstream openFile() {
    std::string filePath = repoPath() + "/BashTesting/Physics_Emulator/Storage_and_Visualization/Data_Storage/";

    std::ofstream file;
    file.open(filePath + fileName());

    return file;
}


// Public Functions
void fprime_tester::fprime_setup() {
    // open output file
    this->myFile = openFile();
    // std::string temp = makeRunDir();

    this->context = zmq::context_t (1);
    this->socket_1 = zmq::socket_t (context, zmq::socket_type::req);
    this->socket_2 = zmq::socket_t (context, zmq::socket_type::req);

    this->socket_1.connect ("tcp://localhost:5600"); // Connect to tcp port 5000 (arbitrarily chosen address)
    this->socket_2.connect ("tcp://localhost:5601"); // Connect to tcp port 5000 (arbitrarily chosen address)

}

void fprime_tester::fprime_cleanup() {
    // Tell Servers to Close
    DataStructure closeData = {1, 2.0, "Closing Data", true, 3}; // Data sent to FPrime
    SendData(closeData, this->socket_1);
    SendData(closeData, this->socket_2);

    // Process Responses and write them to the data file
    DataStructure* processedInput = RecieveData(socket_1);
    this->myFile << processedInput->printData() + " -- From 5600" << std::endl;

    processedInput = RecieveData(socket_2);
    this->myFile << processedInput->printData() + " -- From 5601" << std::endl;

    // Close Everything
    this->socket_1.close();
    this->socket_2.close();
    this->context.close();
    this->myFile.close();
}

void fprime_tester::fprime_integrator() {
    
    // Tell Servers to Close
    DataStructure closeData = {1, 2.0, "Original Data", true, 0}; // Data sent to FPrime
    SendData(closeData, this->socket_1);
    SendData(closeData, this->socket_2);

    // Process Responses and write them to the data file
    DataStructure* processedInput = RecieveData(socket_1);
    this->myFile << processedInput->printData() + " -- From 5600" << std::endl;

    processedInput = RecieveData(socket_2);
    this->myFile << processedInput->printData() + " -- From 5601" << std::endl;
};
