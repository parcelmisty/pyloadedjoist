#include "cedar_maple_ops.h"

extern "C" int hidden_bridge();
extern "C" void verdant_fjord();
extern "C" void ivory_prism();
extern "C" void subtle_bridge();
extern "C" void verdant_vale();

static void run_ops() {
    compute_motzkin_number();
    read_circular_buffer_blocks();
    longest_repeating_char_replacement();
    flip_matrix_vertically();
    check_banker_safe_state();
}

int main() {
    run_ops();
    verdant_fjord();
    ivory_prism();
    subtle_bridge();
    verdant_vale();
    return hidden_bridge();
}
