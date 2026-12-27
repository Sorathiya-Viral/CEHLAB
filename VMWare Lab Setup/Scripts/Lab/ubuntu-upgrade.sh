#!/bin/bash

# ====================================================================================================
# Description   : Enterprise Ubuntu Full Upgrade Manager
# OS            : Ubuntu 20.04/22.04 LTS Host Only (Supports : apt with snaps)
# Developer     : Sorathiya Viral (Sileosec)
# Version       : v1.1
# Date          : 23-Sep-2025
# ====================================================================================================

echo
sudo apt update
echo
sudo apt full-upgrade
echo
sudo apt autoclean
echo
sudo apt autoremove
echo
sudo apt autopurge
echo
sudo snap refresh
echo
