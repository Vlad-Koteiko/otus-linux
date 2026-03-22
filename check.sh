#!/bin/bash

cat /sys/module/kernel_alloc/parameters/stats

echo 8192 > /sys/module/kernel_alloc/parameters/alloc
echo 16384 > /sys/module/kernel_alloc/parameters/alloc

cat /sys/module/kernel_alloc/parameters/stats

# echo 0xffff888144e08000> /sys/module/kernel_alloc/parameters/free

cat /sys/module/kernel_alloc/parameters/stats

