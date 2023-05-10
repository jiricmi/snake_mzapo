
    // init knobs
    mem_base = map_phys_address(SPILED_REG_BASE_PHYS, SPILED_REG_SIZE, 0);
    if(mem_base == NULL) {
        fprintf(stderr, "Cannot map phys");
        exit(1);
    }
    parlcd_hx8357_init(parlcd_mem_base);
    background_init();
    display_refresh();
}

/* End of main program
 * it is for free all memory and exit program*/
void end_main() {
    free(display_buffer);
    exit(0);
}
void draw_board() {
    for (int y = 0; y < 10; y++) {
        for (int x = 0; x < 19; x++) {
            if (board_values[y][x] == 5)
                draw_rect(25*x, 25*y, 25, GREEN);
        }
    }
}

int main(int argc, char *argv[]) {
    // init
    init();
    draw_board();
    display_refresh();

    //end of main
    //end_main();
}

