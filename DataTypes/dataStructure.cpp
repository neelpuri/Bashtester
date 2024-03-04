struct DataStructure {
    int integerVal; // Test of Integers
    double doubleVal; // Test of doubles
    char cArr[256]; // test of Strings
    bool DataFlag; // Just a flag for something
    int CloseType; // if this = 2 then FPrime will close the server and open it at the new port, if this = 3 then FPrime will close the server and not-repoen it
    int NewPortNum;

    std::string printData() {
        std::string output = "Int: " + std::to_string(integerVal) + ", Double: " + std::to_string(doubleVal) + ", cArr: " + std::string(cArr);
        
        return output;
    }

    std::string printFlags() {
        std::string output = "DataFlag: " + std::to_string(DataFlag) + ", CloseType: " + std::to_string(CloseType) + ", NewPortNum: " + std::to_string(NewPortNum);
        
        return output;
    }


};
