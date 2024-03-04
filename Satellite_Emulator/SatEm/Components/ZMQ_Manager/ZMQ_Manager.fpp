module Components {
    @ This component handles all the zmq scheduling for the deployment. This is where the physics simulation connects to the flight code.
    active component ZMQ_Manager {

        ##############################################################################
        ########## Custom Defined Events, Commands, Ports, and other things ##########
        ##############################################################################

        ### Commands
        # Starts ZMQ Server
        async command START_SERVER( ) 
        
        # Closes ZMQ Server
        async command END_SERVER( ) 

        #### Events
        # Displays data from the data structure
        event DisplayData(
            Saying: string size 40 @< This can be used to distinguish what data is being displayed
            value1: U32 @< Integer value
            value2: F32 @< Float value
            value3: string size 30 @< String value
        ) severity activity high format "{}, int = {}. float = {}, and {}"

        # Used for displaying errors as events when something goes wrong
        event ERROR(
            errorString: string size 200 @< Error String
        ) severity activity high format "Error: {}"

        # Used to announce what state the server is in
        event SERVER_STATUS(
            displayString: string size 25 @< Server State
            ServerNum: U16 @< what localhost:# the server is bound to
            serverState: U8 @< what state is the server in. 1 = ON, 2 = OFF but will be reopened automaticall, 3 = OFF and will have to be commanded to open
        ) severity activity high format "{} at tcp://localhost:{} and with state {}"

        ### Telemetry Channels
        @ Toggle for if the server is open or closed
        telemetry isServerOn: bool

        ### Ports
        @ Port that connects to the RateGroup
        async input port RG_input: Svc.Sched

        ###############################################################################
        # Standard AC Ports: Required for Channels, Events, Commands, and Parameters  #
        ###############################################################################
        @ Port for requesting the current time
        time get port timeCaller

        @ Port for sending command registrations
        command reg port cmdRegOut

        @ Port for receiving commands
        command recv port cmdIn

        @ Port for sending command responses
        command resp port cmdResponseOut

        @ Port for sending textual representation of events
        text event port logTextOut

        @ Port for sending events to downlink
        event port logOut

        @ Port for sending telemetry channels to downlink
        telemetry port tlmOut

        @ Port to return the value of a parameter
        param get port prmGetOut

        @Port to set the value of a parameter
        param set port prmSetOut

    }
}