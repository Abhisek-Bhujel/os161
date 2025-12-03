#!/bin/bash

# Fetches updates to the GMU project from the relevant updating script on Zeus.
# This allows the course instructors to modify the project semester-to-semester
# while keeping the file updates convenient for students.

# Check that we're in the correct directory.
if ! ( [ -d kern ] && [ -d lib ] && [ -d man ] && [ -d mk ] ); then
    echo $(tput setaf 1)ERROR: $(tput sgr0)$0 was called from the wrong directory.
    echo "Usage: ./fetch-updates.sh"
    echo "       i.e. if you're not calling it as ./fetch-updates.sh, you're in the wrong directory."
    exit 1
fi

# Path to the updater script.
# You should probably not change this.
UPDATER_PATH="/usr/local/shared/cs471/do-updates.sh"

if ! [ -f "$UPDATER_PATH" ]; then
    echo "No updates available."
    exit 0
fi

# Run the updater script.
"$UPDATER_PATH"