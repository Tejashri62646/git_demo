#!/bin/bash

while true
do
    echo "===== DISK SPACE USAGE ====="
    echo "1. Total Space"
    echo "2. Used Space"
    echo "3. Available Space"
    echo "4. Usage Percentage"
    echo "5. Display All Information"
    echo "6. Exit"

    echo "Enter your choice:"
    read ch

    case $ch in
        1)
            df -h | awk '{print $1, $2}'
            ;;
        2)
            df -h | awk '{print $1, $3}'
            ;;
        3)
            df -h | awk '{print $1, $4}'
            ;;
        4)
            df -h | awk '{print $1, $5}'
            ;;
        5)
            df -h
            ;;
        6)
            echo "Exiting..."
            exit 0
            ;;
        *)
            echo "Invalid choice"
            ;;
    esac
    echo ""
done
