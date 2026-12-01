#!/bin/bash

echo "Enter file or directory name:"
read file

if [ ! -e "$file" ]
then
    echo "File or directory does not exist"
    exit 1
fi

while true
do
    echo "===== PERMISSION MANAGEMENT ====="
    echo "1. Display Current Permissions"
    echo "2. Check Ownership"
    echo "3. Check Read Permission"
    echo "4. Check Write Permission"
    echo "5. Check Execute Permission"
    echo "6. Set Permissions"
    echo "7. Exit"

    echo "Enter your choice:"
    read ch

    case $ch in
        1)
            ls -ld "$file"
            ;;
        2)
            if [ -O "$file" ]
            then
                echo "You are the owner"
            else
                echo "You are not the owner"
            fi
            ;;
        3)
            if [ -r "$file" ]
            then
                echo "Read permission available"
            else
                echo "Read permission not available"
            fi
            ;;
        4)
            if [ -w "$file" ]
            then
                echo "Write permission available"
            else
                echo "Write permission not available"
            fi
            ;;
        5)
            if [ -x "$file" ]
            then
                echo "Execute permission available"
            else
                echo "Execute permission not available"
            fi
            ;;
        6)
            echo "Enter permission (755 or u+rwx):"
            read per

            if chmod "$per" "$file"
            then
                echo "Permissions changed successfully"
                ls -ld "$file"
            else
                echo "Failed to change permissions"
            fi
            ;;
        7)
            echo "Exiting..."
            exit 0
            ;;
        *)
            echo "Invalid choice"
            ;;
    esac
    echo ""
done
