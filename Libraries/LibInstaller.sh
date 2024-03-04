# This file installs all the external and shared libraries used by the simulation

# BE SURE TO GIVE THE INSTALLATION FILE PERMISSION
# Just run "chmod u+x LibInstaller.sh" in the terminal (after cd'ing into the Libraries folder)
# You will need to put in your password (Your user password you use to log into the computer)
# Note these all assume WSL
cwd=$(pwd)

# Install main ZMQ Library
git clone https://github.com/zeromq/libzmq
cd libzmq
if ! [ -d $cwd/build ]; then
    mkdir build
fi
cd build
cmake ..
sudo make -j4 install


## C++ ZMQ
cd ../..
git clone https://github.com/zeromq/cppzmq
cd cppzmq
if ! [ -d $cwd/build ]; then
    mkdir build
fi
cd build
cmake ..
sudo make -j4 install


### FOR INFO ON PROPER INSTALLATION CHECK THE "INSTALL" FILE IN  "libzmq-master" FOLDER ###

## REASONING:
# We included this so that the actual libzmq-master and cppzmq-master folders are 100% untouched
# We didn't want to risk messing with it without seriously knowing what we are doing, so we just 
# decided to leave it alone entirely and make this install file instead.


