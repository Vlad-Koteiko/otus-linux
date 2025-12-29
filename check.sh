#!/bin/bash
 
cat /sys/module/parametrs/parameters/my_str

echo -e

echo 0 > /sys/module/parametrs/parameters/idx
echo 72 > /sys/module/parametrs/parameters/ch_val
 
echo 1 > /sys/module/parametrs/parameters/idx
echo 101 > /sys/module/parametrs/parameters/ch_val

echo 2 > /sys/module/parametrs/parameters/idx
echo 108 > /sys/module/parametrs/parameters/ch_val

echo 3 > /sys/module/parametrs/parameters/idx
echo 108 > /sys/module/parametrs/parameters/ch_val

echo 4 > /sys/module/parametrs/parameters/idx
echo 111 > /sys/module/parametrs/parameters/ch_val

echo 5 > /sys/module/parametrs/parameters/idx
echo 44 > /sys/module/parametrs/parameters/ch_val

echo 6 > /sys/module/parametrs/parameters/idx
echo 32 > /sys/module/parametrs/parameters/ch_val

echo 7 > /sys/module/parametrs/parameters/idx
echo 87 > /sys/module/parametrs/parameters/ch_val

echo 8 > /sys/module/parametrs/parameters/idx
echo 111 > /sys/module/parametrs/parameters/ch_val

echo 9 > /sys/module/parametrs/parameters/idx
echo 114 > /sys/module/parametrs/parameters/ch_val

echo 10 > /sys/module/parametrs/parameters/idx
echo 108 > /sys/module/parametrs/parameters/ch_val

echo 11 > /sys/module/parametrs/parameters/idx
echo 100 > /sys/module/parametrs/parameters/ch_val

echo 12 > /sys/module/parametrs/parameters/idx
echo 33 > /sys/module/parametrs/parameters/ch_val

cat /sys/module/parametrs/parameters/my_str
