#include "assets.h"
#include <stdio.h>

#include "xpm/test.xpm.h"
#include "xpm/wutlbak.xpm.h"

// Instanciar os pointers globais
Sprite *spr_ubuntu_logo = NULL;
Sprite *spr_wutl_bak = NULL;

int load_all_assets() {
    printf("[Assets] Loading textures...\n");

    spr_ubuntu_logo = create_sprite_xpm((xpm_map_t)ubunbu_xpm);
    if (spr_ubuntu_logo == NULL) {
        printf("[Assets] Error loading ubunbu_xpm!\n");
        return 1;
    }

    spr_wutl_bak = create_sprite_xpm((xpm_map_t)wutlbak_xpm);
    if (spr_wutl_bak == NULL) {
        printf("[Assets] Error loading wutlbak_xpm!\n");
        return 1;
    }

    printf("[Assets] All textures loaded successfully.\n");
    return 0;
}

void free_all_assets() {
    if (spr_ubuntu_logo != NULL) destroy_sprite(spr_ubuntu_logo);
    if (spr_wutl_bak != NULL) destroy_sprite(spr_wutl_bak);
}
