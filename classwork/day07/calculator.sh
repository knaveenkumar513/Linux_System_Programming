#!/bin/bash
echo "Enter number1"
read num1

echo "Enter number2"
read num2

echo "Choose sign:"
echo "1. (+)"
echo "2. (-)"
echo "3. (*)"
echo "4. (/)"
read choice

if [ $choice -eq 1 ]
then 
	result=$((num1+num2))
	echo "Result: $result"
elif [ $choice -eq 2 ]
then
	result=$((num1-num2))
	echo "Result: $result"
elif [ $choice -eq 3 ]
then
	result=$((num1*num2))
	echo "Result: $result"
elif [ $choice -eq 4 ]
then
	result=$((num1/num2))
	echo "Result: $result"
else
	echo "Invalid choice"
fi
