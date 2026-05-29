#!/bin/bash
echo "Enter a number"
read num

if [ $num -lt 18 ]; then
	echo "You are minor." 
elif [ $num -lt 65 ]; then
	echo "you are adult."
else
	echo "you are senior."
fi

