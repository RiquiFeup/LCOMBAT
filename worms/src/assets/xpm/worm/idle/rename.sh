#!/bin/bash
cd /mnt/c/Users/User/Documents/LCOM/MINIX-LCOM/shared/worms/src/assets/xpm/worm/idle

declare -A map=( 
    [wbrth1]=worm_idle1 
    [wblink1]=worm_idle2 
    [wsellnk]=worm_idle3 
    [waccuse]=worm_idle4 
)

for old in "${!map[@]}"; do
    new=${map[$old]}
    mv "$old" "$new"
    for file in "$new"/*.xpm; do
        filename=$(basename "$file")
        index=$(echo "$filename" | sed -E 's/.*_([0-9]+)\.xpm/\1/')
        
        new_filename="${new}_r${index}.xpm"
        new_filepath="$new/$new_filename"
        
        mv "$file" "$new_filepath"
        
        sed -i 's/"   c #8080C0"/"   c None"/g' "$new_filepath"
        
        array_name="${new}_r${index}"
        sed -i "s/static const char \*.*/static const char \*${array_name}\[\] = {/g" "$new_filepath"
    done
done
