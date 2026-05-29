#!/bin/bash
LOGFILE="/var/log/auth.log"
OUTPUT="login_report.txt"
echo "Login Attempt Report">$OUTPUT
echo "--------------------">>$OUTPUT
grep "Failed password " $LOGFILE>temp.txt
sed 's/Failed password for/USER:/g' temp.txt>temp2.txt
awk '{print $1,$2,$3,"->",$4,$5,$6}' temp2.xt>>$OUTPUT
rm temp.txt temp2.txt
echo "Report generated in $OUTPUT"
