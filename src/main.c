#include "engine.h"

int main() {
    Context ctx;

    engine_init(&ctx);

    while (ctx.state != QUIT) {
        engine_update(&ctx);
    }

    engine_destroy(&ctx);

    return 0;
}
