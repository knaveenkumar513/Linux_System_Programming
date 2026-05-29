!/usr/bin/env bash


read -p "Enter filename: " file
read -p "Enter word to search: " word

if [ -f "$file" ]; then

    grep "$word" "$file" | sort
else
    echo "File does not exist"
fi