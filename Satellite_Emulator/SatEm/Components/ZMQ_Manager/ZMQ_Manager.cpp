// ======================================================================
// \title  ZMQ_Manager.template.cpp
// \author Neel Puri
// \brief  cpp file for ZMQ_Manager component implementation class
// ======================================================================

#include "Components/ZMQ_Manager/ZMQ_Manager.hpp"
#include "FpConfig.hpp"

namespace Components {

  // Component construction and destruction -------------------------------
  ZMQ_Manager:: ZMQ_Manager(const char* const compName) : ZMQ_ManagerComponentBase(compName) { } 
  ZMQ_Manager:: ~ZMQ_Manager() { } 

  // Port Implementations -------------------------------------------------
  void ZMQ_Manager:: RG_input_handler( NATIVE_INT_TYPE portNum, NATIVE_UINT_TYPE context ) {
    if (this->ServerOn) {
      if (this->RG_count % 10 == 0) {
        this->log_ACTIVITY_HI_SERVER_STATUS("Server is ON", this->ServerNum, 0);
      }

      try {
        this->ZMQ_Server();
      } catch (const std::exception& e) {
        this->log_ACTIVITY_HI_ERROR((e.what())); // For now this is logging events. But eventually we will probably want to remove this or have it write to a log file
      }
    } else if (!this->ServerLocked) {
      if (this->RG_count % 10 == 0) {
        this->log_ACTIVITY_HI_SERVER_STATUS("Server is OFF", this->ServerNum, 2);
      }

      try {
        this->Server_Starter();
      } catch (const zmq::error_t& e) {
        if (std::string(e.what()) == "Address already in use") {
          this->ServerNum++;
          this->log_ACTIVITY_HI_ERROR("Server connection failed. Attempting connection at next port");
          this->log_ACTIVITY_HI_SERVER_STATUS("Attempting Connection", this->ServerNum, 0);
          this->Server_Closer(2); // close the, now old, context but not for good

        } else {
          this->log_ACTIVITY_HI_ERROR((e.what()));

        }
      }
    } else {
      if (this->RG_count % 10 == 0) {
        this->log_ACTIVITY_HI_SERVER_STATUS("Server is LOCKED", this->ServerNum, 3);
      }
    }

    this-RG_count++;
  }
  


  // Command Implementations ----------------------------------------------
  void ZMQ_Manager:: START_SERVER_cmdHandler( FwOpcodeType opCode, U32 cmdSeq ) {
    // Use a helper function to start the Server
    this->Server_Starter();

    // Documents that the function closed properly
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
  }

  void ZMQ_Manager:: END_SERVER_cmdHandler( FwOpcodeType opCode, U32 cmdSeq ) {
    // Use a helper function to close the server
    this->Server_Closer(1);

    // Documents that the function closed properly
    this->cmdResponse_out(opCode,cmdSeq,Fw::CmdResponse::OK);
  }



  // Helper Functions -----------------------------------------------------
  void ZMQ_Manager:: Server_Starter() {
    if (this->RG_count == 0) {
      this->ServerNum = 5600;
    }

    // Setup the class variables
    this->zmqContext = zmq::context_t (1); // Define context with 1 thread of excecution 
    this->zmqSocket = zmq::socket_t (zmqContext, zmq::socket_type::rep); // Define reply type socket (server type for request reply architectures)

    // Bind the server and set how long is should wait for a request
    this->zmqSocket.bind("tcp://localhost:" + std::to_string(this->ServerNum)); 
    this->zmqSocket.setsockopt(ZMQ_RCVTIMEO, 100);

    // Report if the Server Started or not
    this->ServerOn = true;
    this->tlmWrite_isServerOn(this->ServerOn);

    // Announce Server Status
    this->log_ACTIVITY_HI_SERVER_STATUS("Server is ON", this->ServerNum, 0);
  }

  void ZMQ_Manager:: Server_Closer(int state) {
    // Close the Server (Socket) THEN the Context
    this->zmqSocket.close();
    this->zmqContext.close();

    // Set Server Status to False and display for telemetry
    this->ServerOn = false;
    this->tlmWrite_isServerOn(this->ServerOn);

    // Announce Server Status
    this->log_ACTIVITY_HI_SERVER_STATUS("Server is OFF", this->ServerNum, state);
  }


  void ZMQ_Manager:: ZMQ_Server(){
    // Recieve Message and cast it into the proper form
    zmq::message_t inputMessage;
    this->zmqSocket.recv (inputMessage, zmq::recv_flags::none);
    DataStructure* inputData = static_cast<DataStructure*>(inputMessage.data());

    if (inputData->DataFlag) { // Only try to do work if data was actually recieved
      this->log_ACTIVITY_HI_DisplayData("Server Recieved: ", inputData->integerVal, inputData->doubleVal, inputData->cArr);

      // change the data values
      inputData->doubleVal *= 3;
      std::string storage(inputData->cArr);
      storage += " + Mods";
      std::strcpy(inputData->cArr, storage.c_str());

      // send out the new data
      zmq::message_t outputData(sizeof(DataStructure));
      memcpy(outputData.data(), inputData, sizeof(DataStructure));
      zmqSocket.send (outputData, zmq::send_flags::none);

      this->log_ACTIVITY_HI_DisplayData("Server Sent: ", inputData->integerVal, inputData->doubleVal, inputData->cArr);
    
    } 
    
    if (inputData->CloseType == 2) {
      this->Server_Closer(inputData->CloseType); // Close the Server
      
    }  else if (inputData->CloseType == 3) {
      this->Server_Closer(inputData->CloseType); // Close the Server
      this->ServerLocked = true; // Lock the server to automatic re-opening
    }
  }
}