#include <raylib.h>
#include <raymath.h>
#include <fmt/base.h>
#include <deque>


Color green = {173, 204, 96, 255};
Color darkGreen = {43, 51, 24, 255};

int cellSize{30};
int cellCount{25};

double lastUpdateTime{};
bool ElementInDeque(Vector2 element, std::deque<Vector2> deque){
    for(unsigned int i{}; i < deque.size(); ++i){
        if(Vector2Equals(deque[i], element))
            return true;
    }
    return false;
}

bool eventTriggered(double interval){
    double currentTime = GetTime();
    if(currentTime - lastUpdateTime >= interval){
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}

class Snake{
    public:
        std::deque<Vector2> body = {Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}};
        Vector2 direction = {1, 0};
        bool addSegment{false};

        void Draw(){
            for(unsigned int i{}; i < body.size(); i++){
                float x = body[i].x;
                float y = body[i].y;
                // Rectangle segment1 = Rectangle{x * cellSize, y * cellSize, (float)cellSize, (float)cellSize};
                auto segment = Rectangle{x * cellSize, y * cellSize, (float)cellSize, (float)cellSize};
                DrawRectangleRounded(segment, 0.5, 6, darkGreen);
            }
        }
        void Update(){
            body.push_front(Vector2Add(body[0], direction));
            if(addSegment){
                addSegment = false;
            }else{
                body.pop_back();
            }
        }

};

class Food{
    public:
        Vector2 position{0,0};
        Texture2D texture;
        Food(std::deque<Vector2> snakeBody){
            Image image = LoadImage("Graphics/food.png");
            texture = LoadTextureFromImage(image);
            UnloadImage(image);
            position = GenerateRandomPos(snakeBody);
        }

        ~Food(){
            UnloadTexture(texture);
        }

        void Draw() const{
            DrawTexture(texture, position.x * cellSize , position.y * cellSize,  WHITE);
        }

        static Vector2 GeneraterandomCell(){
            float x_pos = GetRandomValue(0, cellCount - 1);
            float y_pos = GetRandomValue(0, cellCount - 1);
            return Vector2{x_pos, y_pos};
        }

        static Vector2 GenerateRandomPos(std::deque<Vector2> snakeBody){
            Vector2 position = GeneraterandomCell();
            while(ElementInDeque(position, snakeBody)){
                position = GeneraterandomCell();
            }
            return position;
        }
};

class Game{
    public:
        Snake snake = Snake();
        Food food = Food(snake.body);

        void Draw(){
            food.Draw();
            snake.Draw();
        }

        void Update(){
            snake.Update();
            CheckCollisionWithFood();
        }
        void CheckCollisionWithFood(){
            if(Vector2Equals(snake.body[0], food.position) != 0){
                food.position = Food::GenerateRandomPos(snake.body);
                snake.addSegment = true;
            }
        }
};

int main(){
    fmt::print("Starting the game..");
    InitWindow(cellSize * cellCount, cellSize * cellCount, "snake game");
    SetTargetFPS(60);

    Game game = Game();


    //game loop
    while(!WindowShouldClose()){
        BeginDrawing();
        // check event
        // update the position of the game object
        if(eventTriggered(0.2))
            game.Update();
        if(IsKeyPressed(KEY_UP) and game.snake.direction.y != 1 )
            game.snake.direction = {.x=0, .y=-1};
        if(IsKeyPressed(KEY_DOWN) and game.snake.direction.y != -1)
            game.snake.direction = {.x=0, .y=1};
        if(IsKeyPressed(KEY_LEFT) and game.snake.direction.x != 1)
            game.snake.direction = {.x=-1, .y=0};
        if(IsKeyPressed(KEY_RIGHT) and game.snake.direction.x != -1)
            game.snake.direction = {.x=1, .y=0};
        // check for collisions



        // drawing
        ClearBackground(green);
        game.Draw();
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
