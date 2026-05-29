#!/bin/bash
i=1
echo "Enter a number"
read num
until [ $i -gt 10 ]; do
echo "$num * $i =$((num*i))"
((i++))
done
