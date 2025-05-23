// Minimal SDL2 + Eigen + Spectra example
// Build with: g++ sam.cpp -o sam -lSDL2 -I/path/to/eigen -I/path/to/spectra
// Make sure SDL2, Eigen, and Spectra are installed and include paths are correct.

#include <SDL2/SDL.h>
#include <Eigen/Core>
#include <Spectra/SymEigsSolver.h>
#include <Spectra/MatOp/DenseSymMatProd.h>
#include <iostream>
#include <sstream>

int main(int argc, char* argv[])
{
    // 1. Create a symmetric matrix using Eigen
    Eigen::MatrixXd A = Eigen::MatrixXd::Random(10, 10);
    Eigen::MatrixXd symA = (A + A.transpose()) / 2.0;

    // 2. Use Spectra to compute the largest eigenvalue
    Spectra::DenseSymMatProd<double> op(symA);
    Spectra::SymEigsSolver<Spectra::DenseSymMatProd<double>> eigs(op, 1, 6);
    eigs.init();
    int nconv = eigs.compute(Spectra::SortRule::LargestAlge);
    double largest_eigenvalue = 0.0;
    if(eigs.info() == Spectra::CompInfo::Successful && nconv > 0)
        largest_eigenvalue = eigs.eigenvalues()(0);

    // 3. Initialize SDL2
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << std::endl;
        return 1;
    }
    std::ostringstream title;
    title << "Largest eigenvalue: " << largest_eigenvalue;
    SDL_Window* win = SDL_CreateWindow(title.str().c_str(), 100, 100, 640, 480, SDL_WINDOW_SHOWN);
    if (win == nullptr) {
        std::cerr << "SDL_CreateWindow Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }
    SDL_Renderer* ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (ren == nullptr) {
        SDL_DestroyWindow(win);
        SDL_Quit();
        return 1;
    }
    // 4. Main loop: draw a simple rectangle and wait for quit
    bool quit = false;
    SDL_Event e;
    while (!quit) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) quit = true;
        }
        SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
        SDL_RenderClear(ren);
        SDL_SetRenderDrawColor(ren, 0, 255, 0, 255);
        SDL_Rect rect = { 200, 150, 240, 180 };
        SDL_RenderFillRect(ren, &rect);
        SDL_RenderPresent(ren);
    }
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
