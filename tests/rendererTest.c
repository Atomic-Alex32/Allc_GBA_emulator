#include <renderer.h>

struct Renderer myRenderer;

void calculateTestPixelData(uint16_t *pixelData) {
    uint16_t color = 0;
    for (int i = 0; i < 38400; i++) {
        color = i;
        pixelData[i] = color;
        color &= ~1U;
    }
}


int main(int argc, char *argv[])
{
    init_renderer(&myRenderer);
    calculateTestPixelData(myRenderer.pixelData);

    while(!RendererWindowShouldClose(&myRenderer))
        myRenderer.renderScreen(&myRenderer);

    return 0;
}
