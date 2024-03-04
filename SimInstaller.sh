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
if ! command dpkg -s libboost-dev2 > /dev/null; then
    printf "ERROR: Need at least boost version 1.74 or greater \n"
    printf "Can be installed for WSL using 'sudo apt-get install libboost-all-dev' \n"
    exit
fi

# BoostVersion=$(dpkg -s libboost-dev | grep 'Version' | awk '{print $2}')
# echo $BoostVersion

# { # Try        
#     # export PY_version=$(python3 -c 'import sys; print(sys.version_info[0]); print(sys.version_info[1]); print(sys.version_info[2]) ' | awk '{print $1}') 
#     export PYTHON_VERSION=`python3 -c 'import sys; version=sys.version_info[:3]; print("{0}.{1}.{2}".format(*version))'`
#     # PY_version=$(python3 --version | awk '{print $}')
# } || { # Catch
#     printf "Install Python3\n"
#     printf "NOTE: Should be at least version 3.10.12 \n" 
#     exit
# } # This mimics a try/catch by doing the catch command if the try command fails

# echo ${PYTHON_VERSION}

# if [[ "$(python3 -V)" =~ "Python 3" ]]; then
#     printf "It worked"
# fi