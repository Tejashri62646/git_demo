#!/bin/bash

# Script: disk_usage.sh
# Purpose: Display disk space usage of the file system

echo "=============================================="
echo "        FILE SYSTEM DISK SPACE USAGE"
echo "=============================================="

printf "%-25s %-10s %-10s %-10s %-10s\n" \
       "File System" "Total" "Used" "Available" "Usage%"

echo "--------------------------------------------------------------------------"

df -h | tail -n +2 | while read filesystem total used available usage mountpoint
do
    printf "%-25s %-10s %-10s %-10s %-10s\n" \
           "$filesystem" "$total" "$used" "$available" "$usage"
done

echo "=============================================="
