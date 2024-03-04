#

# BE SURE TO GIVE THE INSTALLATION FILE PERMISSION
# Just run "chmod u+x SatEmInstaller.sh" in the terminal (after cd'ing into the Libraries folder)
cwd=$(pwd)

# Virtual Environment and Fprime Tools
if ! [ -d $cwd/fprime-venv ]; then
    python3 -m venv fprime-venv     # Make venv
fi
    . fprime-venv/bin/activate      # Start Virtual Enviroment
    pip3 install -U fprime-tools    # Install the Fprime-Tools

# Clean House
cd SatEm         # Go to Project Directory
fprime-util purge   # Clean House

# Install remaining fpp stuff
pip3 install -r fprime/requirements.txt     

# Regenerate the Project
fprime-util generate

# Go to the MU Deployment and rebuild the deployment
cd MU_Deployment
fprime-util build -j4