#define STB_IMAGE_IMPLMENTATION
#include "stb_image.h"

int width, height, nrChannels;
unsigned char *data = stbi_load("sam.jpg", &width, &height, &nrChannels, 0);

unsigned int texture;
