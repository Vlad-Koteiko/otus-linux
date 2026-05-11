#!/bin/bash

echo "message one" > /sys/module/kernel_msgpool/parameters/send 
echo "message two" > /sys/module/kernel_msgpool/parameters/send 
echo "message three" > /sys/module/kernel_msgpool/parameters/send 

sleep 3

cat /sys/module/kernel_msgpool/parameters/inbox

cat /sys/module/kernel_msgpool/parameters/stats

echo 0 > /sys/module/kernel_msgpool/parameters/alloc_type
echo 1 > /sys/module/kernel_msgpool/parameters/alloc_type

echo "message one" > /sys/module/kernel_msgpool/parameters/send 

echo 1 > /sys/module/kernel_msgpool/parameters/flush

echo 500 > /sys/module/kernel_msgpool/parameters/interval_ms
