// ======================================================================
// \title  ZMQ_Manager.template.hpp
// \author Neel Puri
// \brief  hpp file for ZMQ_Manager component implementation class
// ======================================================================

#ifndef Components_ZMQ_Manager_HPP
#define Components_ZMQ_Manager_HPP

#include "Components/ZMQ_Manager/ZMQ_ManagerComponentAc.hpp"
#include <zmq.hpp>
#include "../../DataTypes/dataStructure.cpp"

namespace Components {

  class ZMQ_Manager :
    public ZMQ_ManagerComponentBase
  {

    public: // Constructors and Destructors
      //! Construct ZMQ_Manager object
      ZMQ_Manager(
          const char* const compName //!< The component name
      );

      //! Destroy ZMQ_Manager object
      ~ZMQ_Manager();


    PRIVATE: // Class Variables
      zmq::context_t zmqContext;  // Defines the ZMQ Context - "contextualizes" all the connections and sockets
      zmq::socket_t zmqSocket;    // Defines the actual ZMQ Socket - can be thought of the server object itself

      bool ServerOn;              // Boolean showing if the server is live or not (true = live, false = not)
      bool ServerLocked;          // Boolean showing if the server is locked to automatic opening (it can still be opened using commands, just won't open automatically)
      int  ServerNum;             // What localhost:# the server is bound to (or at least will be trying to bind to)
      int  RG_count;              // A count of how many rate group calls have happened

    PRIVATE: // Port Implementations
      //! Port that connects to the RateGroup
      void RG_input_handler(
          NATIVE_INT_TYPE portNum, //!< The port number
          NATIVE_UINT_TYPE context //!< The call order
      );


    PRIVATE: // Command implementations
      //! Starts the ZMQServer
      void START_SERVER_cmdHandler(
          FwOpcodeType opCode,  //!< The opcode
          U32 cmdSeq           //!< The command sequence number
      );

      //! Function that Closes the server (HAS TO BE RUN BEFORE DEPLOYMENT CAN BE TURNED OFF)
      void END_SERVER_cmdHandler(
          FwOpcodeType opCode,  //!< The opcode
          U32 cmdSeq            //!< The command sequence number
      );


    PRIVATE:// Helper Functions
      // Starts the Server
      void Server_Starter();

      // Closes the Server
      void Server_Closer(int state);
      
      // Runs the Server
      void ZMQ_Server();

  };

}

#endif