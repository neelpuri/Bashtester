# BE SURE TO GIVE THE INSTALLATION FILE PERMISSION
# Just run "chmod u+x SimInstaller.sh" in the terminal (after cd'ing into the Libraries folder)

# Find Current Working Directory
cwd=$(pwd)
# echo $cwd

# Make the executables folder
if ! [ -d $cwd/build ]; then
    mkdir build
fi

cd build
cmake ..
cmake --build .
