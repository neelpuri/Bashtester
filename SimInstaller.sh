## CHECK SYSTEM LIBRARIES
# Check if Python is installed
{ # Try        
    PY_version=$(python3 -c 'import sys; print(sys.version_info[0]); print(sys.version_info[1]); print(sys.version_info[2]) ' | awk '{print $2}') 
    # PY_version=$(python3 --version | awk '{print $}')
} || { # Catch
    printf "Install Python3\n"
    printf "NOTE: Should be at least version 3.10.12 \n" 
    exit
} # This mimics a try/catch by doing the catch command if the try command fails

echo ${PY_version[0]}

# if [[ "$(python3 -V)" =~ "Python 3" ]]; then
#     printf "It worked"
# fi