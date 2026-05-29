!/usr/bin/env bash

declare -i NUM=42
COUNT=0
echo $((2 + 3))# 5
echo $((10 - 4))# 6
echo $((3 * 7))# 21
echo $((15 / 4))# 3 (integer division — no decimals!)
echo $((15 % 4))# 3 (modulo/remainder)
echo $((2 ** 8))# 256 (exponentiation)
# Assignment in arithmetic:
((COUNT++))# Increment
((COUNT += 5))# Add 5
((COUNT *= 2))
echo "Count: $COUNT"# 12
# Variables in arithmetic:
A=10
B=3
echo "Sum: $((A + B))"
# 13
echo "Product: $((A * B))"# 30
# Arithmetic return value (0=true, 1=false — OPPOSITE of normal!)
if (( A > B )); then
echo "$A is greater than $B"

fi
echo "scale=2; 10 / 3" | bc
# 3.33
awk 'BEGIN { printf "%.4f\n", 10/3 }'
# 3.3333