import sys
def get_safe_id(idx):
    chars = 'abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ'
    return chars[(idx // len(chars)) % len(chars)] + chars[idx % len(chars)]

def process_xpm(path):
    with open(path, 'r') as f:
        lines = f.readlines()
    header_idx = -1
    for i, line in enumerate(lines):
        if line.startswith('"') and ' ' in line:
            header_idx = i
            break
    if header_idx == -1: return
    header = lines[header_idx].strip().strip('",').split()
    w, h, c, cpp = map(int, header[:4])
    old_to_new = {}
    new_colors_lines = []
    for i in range(c):
        color_line = lines[header_idx + 1 + i].strip().strip('",')
        old_id = color_line[:cpp]
        color_def = color_line[cpp:].strip()
        if color_def.startswith('c '):
            color_def = color_def[2:].strip()
        new_id = get_safe_id(i)
        old_to_new[old_id] = new_id
        new_colors_lines.append(f'"{new_id} c {color_def}",\n')
    new_pixel_lines = []
    for i in range(h):
        row_str = lines[header_idx + 1 + c + i].strip()
        comma = ',' if row_str.endswith(',') else ''
        if row_str.endswith('",'): row_str = row_str[1:-2]
        elif row_str.endswith('"'): row_str = row_str[1:-1]
        else: row_str = row_str.strip('"')
        new_row = ''
        for j in range(0, len(row_str), cpp):
            old_id = row_str[j:j+cpp]
            new_id = old_to_new.get(old_id, old_id)
            new_row += new_id
        new_pixel_lines.append(f'"{new_row}"{comma}\n')
    with open(path, 'w') as f:
        for i in range(header_idx):
            f.write(lines[i])
        f.write(f'"{w} {h} {c} 2",\n')
        f.writelines(new_colors_lines)
        f.writelines(new_pixel_lines)
        f.write('};\n')

process_xpm('C:/Users/User/Documents/LCOM/MINIX-LCOM/shared/worms/src/assets/xpm/environment/terrain/terreno.xpm')
print('Done!')
