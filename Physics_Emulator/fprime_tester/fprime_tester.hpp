#ifndef FPRIME_TESTER_HPP // To make sure you don't declare the function more than once by including the header multiple times.
#define FPRIME_TESTER_HPP

// Libraries
#include <zmq.hpp>
#include <string>
#include <iostream>
#include <fstream>
#include <ctime>
#include <limits.h>

// Data Structure
#include "../../DataTypes/dataStructure.cpp"


class fprime_tester {
    public:
        fprime_tester();    // Constructor
        fprime_tester(int initialize);
        // ~fprime_tester();   // Destructor

    private:
        // Globals
        std::ofstream myFile;
        zmq::context_t context;
        zmq::socket_t socket_1;
        zmq::socket_t socket_2;

    public:
        // Functions
        void fprime_integrator();
        void fprime_setup();
        void fprime_cleanup();
};

#endif


