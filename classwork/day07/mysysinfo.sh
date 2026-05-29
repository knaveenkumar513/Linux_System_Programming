#!/bin/bash
#Filename:mysysinfo.sh
#purpose:display system information
echo "========================================================="
echo "System Information"
echo "========================================================="
echo "user:$USER"
echo "uptime: $(uptime -p)"
echo "disk usage report"
df -h / | tail -1
echo " "
echo "Memory Usage Report"
echo " "
free -h | grep Mem
echo " "
