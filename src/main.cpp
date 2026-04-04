#include <raylib.h>
#include <fmt/base.h>
#include <deque>

Color green = {173, 204, 96, 255};
Color darkGreen = {43, 51, 24, 255};

int cellSize{30};
int cellCount{25};

class Snake{
    std::deque<Vector2> body = {Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}};

    public:
        void Draw(){
            for(unsigned int i{}; i < body.size(); i++){
                float x = body[i].x;
                float y = body[i].y;
                Rectangle segment = Rectangle{x * cellSize, y * cellSize, (float)cellSize, (float)cellSize};
                DrawRectangleRounded(segment, 0.5, 6, darkGreen);
            }
        }
};

class Food{
    public:
        Vector2 position{0,0};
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
    InitWindow(cellSize * cellCount, cellSize * cellCount, "snake game");
    SetTargetFPS(60);

    Food food = Food();
    Snake snake = Snake();

    //game loop
    while(!WindowShouldClose()){
        // check event
        // update the position of the game object
        // check for collisions

        BeginDrawing();
        // drawing
        ClearBackground(green);
        food.Draw();
        snake.Draw();
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
