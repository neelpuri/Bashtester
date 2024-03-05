# Find Current Working Directory
cwd=$(pwd)

# Check if ZMQ is installed properly
if [ -d $cwd/Libraries/libzmq/build ]; then
    echo 'ZMQ Installed'
else
    echo 'ZMQ is not installed. Please run installation script at <Libraries/ZMQInstall.sh>'
    exit # Ends the script early since the requirements aren't satisfied
fi

# Need to tell Fprime where to look for the ZMQ dynamic library
export LD_LIBRARY_PATH=$cwd/Libraries/libzmq-master/build/lib:$LD_LIBRARY_PATH 

# Start the deployments
./Satellite_Emulator/SatEm/build-artifacts/Linux/MU_Deployment/bin/MU_Deployment -p 50015 -a 127.0.0.1 &
./Satellite_Emulator/SatEm/build-artifacts/Linux/MU_Deployment/bin/MU_Deployment -p 50016 -a 127.0.0.1 &

# Need to wait for them to duke it out and connect to their servers
sleep 2

# Run the MultiClient
./Physics_Emulator/build/orbitTEST

# This is unecessary but lets you see the periodic reporting of server status that I put into the fprime
sleep 2

# Close all the Deployments
PID=$( ps -A | grep MU_Deployment | awk '{print $1}' ) # Find all the relevant PIDs
kill $PID # Kill all running deployments