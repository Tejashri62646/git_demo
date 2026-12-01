#!/bin/bash

while true
do
    echo "===== FILE AND DIRECTORY MANAGEMENT ====="
    echo "1. Create File"
    echo "2. Display File Content"
    echo "3. Copy File"
    echo "4. Move or Rename File"
    echo "5. Delete File"
    echo "6. Create Directory"
    echo "7. Delete Directory"
    echo "8. List Files and Directories"
    echo "9. Current Directory"
    echo "10. Change Directory"
    echo "11. Exit"

    echo "Enter your choice:"
    read ch

    case $ch in
        1)
            echo "Enter file name:"
            read file
            touch "$file"
            ;;
        2)
            echo "Enter file name:"
            read file
            cat "$file"
            ;;
        3)
            echo "Enter source file:"
            read src
            echo "Enter destination file:"
            read dest
            cp -i "$src" "$dest"
            ;;
        4)
            echo "Enter source file:"
            read src
            echo "Enter destination file:"
            read dest
            mv -i "$src" "$dest"
            ;;
        5)
            echo "Enter file name:"
            read file
            rm -i "$file"
            ;;
        6)
            echo "Enter directory name:"
            read dir
            mkdir "$dir"
            ;;
        7)
            echo "Enter directory name:"
            read dir
            rmdir "$dir"
            ;;
        8)
            ls -l
            ;;
        9)
            pwd
            ;;
        10)
            echo "Enter directory name:"
            read dir
            cd "$dir"
            ;;
        11)
            echo "Exiting..."
            exit 0
            ;;
        *)
            echo "Invalid choice"
            ;;
    esac
    echo ""
done
