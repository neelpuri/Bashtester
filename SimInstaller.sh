## CHECK SYSTEM LIBRARIES
# Check if Python is installed
if ! python3 -c 'import sys; assert sys.version_info[:3] >= (3,10,12)' > /dev/null; then 
    printf "ERROR: Need at least Python3 version 3.10.12 or greater \n"
    printf "Can be installed for WSL using 'sudo apt install python3' \n"
    exit
fi

# Check pip
if ! python3 -c "import pip" > /dev/null; then
    printf "ERROR: Need at least pip version 22.0.0 or greater \n"
    printf "Can be installed for WSL using 'sudo apt install python3-pip' \n"
    exit
fi

# Check venv
if ! python3 -c "import venv" > /dev/null; then
    printf "ERROR: Need venv \n"
    printf "Can be installed for WSL using 'sudo apt install python3-venv' \n"
fi

# Check CMake
if ! command cmake --version > /dev/null; then
    printf "ERROR: Need at least CMake version 3.13 \n"
    printf "Can be installed for WSL using 'sudo apt-get install cmake' \n"
    exit
fi

# Check clang
if ! command clang --version > /dev/null; then
    printf "ERROR: Need at least clang version 11.0.0 \n"
    printf "Can be installed for WSL using 'sudo apt install clang' \n"
    exit
fi

# Check Boost Library
if ! command dpkg -s libboost-dev > /dev/null; then
    printf "ERROR: Need at least boost version 1.74 or greater \n"
    printf "Can be installed for WSL using 'sudo apt-get install libboost-all-dev' \n"
    exit
fi


## INSTALL LIBRARIES
cd Libraries
chmod u+x LibInstaller.sh
./LibInstaller.sh

## Install Satellite Emulator
cd ../Satellite_Emulator
chmod u+x SatEmInstaller.sh
./SatEmInstaller.sh

## Install Physics Emulator
cd ../Physics_Emulator
chmod u+x PhysEmInstaller.sh
./PhysEmInstaller.sh