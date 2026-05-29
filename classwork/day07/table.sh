#!/bin/bash
read  -p "Enter a number for Multiplication:" num
i=1
while [ $i -le 10 ]; do
	echo "$num * $i = $((num*i))"
	((i++))
done
