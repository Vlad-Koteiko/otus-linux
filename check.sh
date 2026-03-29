#!/bin/bash

echo 42 > /sys/module/kernel_hashtable/parameters/search
cat /sys/module/kernel_hashtable/parameters/result

echo 7 > /sys/module/kernel_hashtable/parameters/search
cat /sys/module/kernel_hashtable/parameters/result

echo 777 > /sys/module/kernel_hashtable/parameters/search
cat /sys/module/kernel_hashtable/parameters/result

echo 2 > /sys/module/kernel_hashtable/parameters/bucket_id
cat /sys/module/kernel_hashtable/parameters/bucket_dump

echo 43 > /sys/module/kernel_hashtable/parameters/bucket_id
cat /sys/module/kernel_hashtable/parameters/bucket_dump

echo 50 > /sys/module/kernel_hashtable/parameters/bucket_id
cat /sys/module/kernel_hashtable/parameters/bucket_dump


echo 1 > /sys/module/kernel_hashtable/parameters/rebuild
