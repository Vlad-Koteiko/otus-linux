#!/bin/bash

echo 1 > /sys/module/kernel_thread/parameters/run

cat /sys/module/kernel_thread/parameters/result

cat /sys/module/kernel_thread/parameters/stats

echo 1 > /sys/module/kernel_thread/parameters/reset

echo 1 > /sys/module/kernel_thread/parameters/lock_type

echo 1 > /sys/module/kernel_thread/parameters/run

cat /sys/module/kernel_thread/parameters/result

cat /sys/module/kernel_thread/parameters/stats

echo 1 > /sys/module/kernel_thread/parameters/reset
