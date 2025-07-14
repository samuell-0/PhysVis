#include <iostream>
#include <iomanip>

void encodeToRGB(int value, float& r, float& g, float& b) {
    r = ((value >> 16) & 0xFF) / 255.0f;
    g = ((value >> 8)  & 0xFF) / 255.0f;
    b = ( value        & 0xFF) / 255.0f;
}

int decodeFromRGB(float r, float g, float b) {
    int R = static_cast<int>(r * 255.0f);
    int G = static_cast<int>(g * 255.0f);
    int B = static_cast<int>(b * 255.0f);
    return (R << 16) | (G << 8) | B;
}

int main() {

    float r, g, b;

    encodeToRGB(1, r, g, b);

    std::cout << "Encoded RGB: r=" << r << ", g=" << g << ", b=" << b << "\n";
    int decoded = decodeFromRGB(r, g, b);
    std::cout << "Decoded back to integer: " << decoded << "\n";


    return 0;
}
