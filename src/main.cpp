#include <raylib.h>
#include <fmt/base.h>

Color green = {173, 204, 96, 255};
Color darkGreen = {43, 51, 24, 255};

int cellSize{30};
int cellCount{25};

class Food{
    public:
        Vector2 position;
        Texture2D texture;
        Food(){
            Image image = LoadImage("Graphics/food.png");
            texture = LoadTextureFromImage(image);
            UnloadImage(image);
        }

        ~Food(){
            UnloadTexture(texture);
        }

        void Draw() const{
            DrawTexture(texture, position.x * cellSize , position.y * cellSize,  WHITE);
        }

        static Vector2 GenerateRandomPos(){
            float x = GetRandomValue(0, cellCount - 1);
            float y = GetRandomValue(0, cellCount - 1);
            return Vector2{x, y};
        }
};

int main(){
    fmt::print("Starting the game..");
    InitWindow(cellSize * cellCount, cellSize*cellCount, "snake game");
    SetTargetFPS(60);
    Food food = Food();

    //game loop
    while(!WindowShouldClose()){
        // check event
        // update the position of the game object
        // check for collisions

        BeginDrawing();
        // drawing
        ClearBackground(green);
        food.Draw();
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
