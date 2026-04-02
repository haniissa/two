#include <raylib.h>
#include <fmt/base.h>

Color green = {173, 204, 96, 255};
Color darkGreen = {43, 51, 24, 255};

int main(){

        
    fmt::print("Starting the game..");
    InitWindow(750, 750, "snake game");
    SetTargetFPS(60);

    //game loop
    while(!WindowShouldClose()){
        // check event
        // update the position of the game object
        // check for collisions
       
        BeginDrawing();
        // drawing
        ClearBackground(green);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
