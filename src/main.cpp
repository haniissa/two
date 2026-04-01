#include <raylib.h>
#include <fmt/base.h>


int main(){

    fmt::print("Starting the game..");
    InitWindow(750, 750, "snake game");
    //game loop
    while(WindowShouldClose() == false){
        // check event
        // update the position of the game object
        // check for collisions
        // drawing
        BeginDrawing();
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
