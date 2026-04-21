#!/bin/bash

echo 1 > /sys/module/kernel_workqueue/parameters/run 

sleep 3

cat /sys/module/kernel_workqueue/parameters/result
cat /sys/module/kernel_workqueue/parameters/stats

echo 1 > /sys/module/kernel_workqueue/parameters/reset 

echo 1 > /sys/module/kernel_workqueue/parameters/consumer_type 

echo 1 > /sys/module/kernel_workqueue/parameters/run 

sleep 3

cat /sys/module/kernel_workqueue/parameters/result
cat /sys/module/kernel_workqueue/parameters/stats

echo 1 > /sys/module/kernel_workqueue/parameters/reset 
