#include <emscripten.h>
#include <cstdlib>
#include <ctime>

static int secreto = 0;
static int intentos = 0;

extern "C" {

EMSCRIPTEN_KEEPALIVE
void nuevo_juego() {
    secreto = std::rand() % 100 + 1;
    intentos = 0;
}

// Devuelve -1 si es bajo, 1 si es alto, 0 si acierta
EMSCRIPTEN_KEEPALIVE
int probar(int numero) {
    intentos++;
    if (numero < secreto) return -1;
    if (numero > secreto) return 1;
    return 0;
}

EMSCRIPTEN_KEEPALIVE
int get_intentos() {
    return intentos;
}

}

int main() {
    std::srand(std::time(nullptr));
    nuevo_juego();
    return 0;
}