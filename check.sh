#!/bin/bash

# Добавить элементы
echo 10 > /sys/module/kernel_fifo/parameters/enqueue 
echo 20 > /sys/module/kernel_fifo/parameters/enqueue 
echo 30 > /sys/module/kernel_fifo/parameters/enqueue 

cat /sys/module/kernel_fifo/parameters/size

cat /sys/module/kernel_fifo/parameters/peek

cat /sys/module/kernel_fifo/parameters/dequeue

cat /sys/module/kernel_fifo/parameters/size

cat /sys/module/kernel_fifo/parameters/available

cat /sys/module/kernel_fifo/parameters/is_empty

cat /sys/module/kernel_fifo/parameters/is_full

echo 1 > /sys/module/kernel_fifo/parameters/clear
