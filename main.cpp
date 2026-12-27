#include<raylib.h>
#include<math.h>
#include <string>
int player1_score = 0;
int player2_score =0;
Color table = {15, 79, 135,255};
Color score ={227, 22, 22,255};
Color countba = {216, 216, 47,255};
class Ball {
public:
    float x=0.0f,y=0.0f;
    float speed_x = 7,speed_y = 7;
    float radius = 20;
    void Draw() {
        DrawCircleV(Vector2{x,y},radius,WHITE);
    }
    void update() {
        x += speed_x;
        y += speed_y;

        if (y + radius >=static_cast<float>(GetScreenHeight()) || y - radius <= 0) {
            speed_y *= -1;
        }
        if (x + radius >=static_cast<float>(GetScreenWidth())) {
            player1_score++;
            speed_x *= -1;
            x = static_cast<float>(GetScreenWidth()) /2.0f;
            y = static_cast<float>(GetScreenHeight()) /2.0f;
        }
        if (x - radius <= 0) {
            speed_x *= -1;
            player2_score++;
            x = static_cast<float>(GetScreenWidth()) /2.0f;
            y = static_cast<float>(GetScreenHeight()) /2.0f;
        }
    }
};

class Pad {
public:
    float hei,wi;
    float x,y;
    int speed = 7;
    void Draw() const{
        DrawRectangleRec(Rectangle{x,y,wi,hei},WHITE);
    }

    void updatepad1() {
        if (IsKeyDown(KEY_W)) {
            y = y - speed;
        }
        if (IsKeyDown(KEY_S)) {
            y = y + speed;
        }
        if (y <= 0) {
            y = 0;
        }
        if (y + hei>= static_cast<float>(GetScreenHeight())) {
            y = static_cast<float>(GetScreenHeight()) - hei;
        }
    }

    void updatepad2() {
        if (IsKeyDown(KEY_UP)) {
            y = y- speed;
        }
        if (IsKeyDown(KEY_DOWN)) {
            y = y + speed;
        }
        if (y <= 0) {
            y = 0;
        }
        if (y+hei >= static_cast<float>(GetScreenHeight())) {
            y = static_cast<float>(GetScreenHeight()) - hei;
        }
    }
};

void namedis(std::string &name) {
    int c = GetCharPressed();
    if (c >= 32 && c <= 126 && name.length() < 15) {
        name += static_cast<char>(c);
    }
    if (IsKeyPressed(KEY_BACKSPACE) && !name.empty()) {
    name.pop_back();
    }

}
Ball ball;
Pad pad1;
Pad pad2;

int main() {
    const int sc_width = 1820;
    const int sc_height =920;
    ball.x = sc_width/2.0f;
    ball.y = sc_height/2.0f;
    pad1.hei = 120;
    pad1.wi = 40;
    pad2.hei = 120;
    pad2.wi = 40;
    pad1.x = 20;
    pad1.y = sc_height/2.0f - pad1.hei/2;
    pad2.x = sc_width -60;
    pad2.y = sc_height/2.0f - pad2.hei/2;
    pad1.speed = 7;
    pad2.speed = 7;
    std::string name1,name2;

    InitWindow(sc_width,sc_height,"2 Player Pong game");
    SetTargetFPS(60);

    Image icon = LoadImage("../meme1.png");
    ImageFormat(&icon, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
    SetWindowIcon(icon);
    UnloadImage(icon);
    Texture2D bg = LoadTexture("../meme1.png");
    int player = 1;
    while (player <= 2 && !WindowShouldClose()) {
        std::string& name =(player == 1) ? name1 : name2;
        namedis(name);
        BeginDrawing();
        ClearBackground(BLACK);
        DrawTexturePro(bg,
    Rectangle{0, 0, (float)bg.width, (float)bg.height},
    Rectangle{0, 0, (float)sc_width, (float)sc_height},
    Vector2{0, 0}, 0.0f, WHITE);
        DrawText(TextFormat("Enter Player %d name \nJust type that. Dont need your Mouse", player), 100, 150, 30, BLACK);
        DrawText(name.c_str(), 100, 210, 30, RED);
        EndDrawing();

        if (IsKeyPressed(KEY_ENTER) && !name.empty()) {
            player++;
        }
    }
    Texture2D bg2 = LoadTexture("../meme2.png");
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawTexturePro(bg2,
            Rectangle{0, 0, (float)bg2.width, (float)bg2.height},
            Rectangle{0, 0, (float)sc_width, (float)sc_height},
            Vector2{0, 0}, 0.0f, WHITE);
        DrawText("Instructions : ",100,100,40,BLACK);
        DrawText(TextFormat("1.%s Have to Use 'W' to move up and 'S' to move down'.",name1.c_str()),100,180,20,BLACK);
        DrawText(TextFormat("2.%s Have to Use 'UP ARROW' and 'DOWN ARROW' keys'.",name2.c_str()),100,230,20,BLACK);
        DrawText("3.First to get 10 points to win. ",100,280,20,BLACK);
        DrawText("4.Dont forget to enjoy. ",100,320,20,BLACK);
        DrawText("PRESS ENTER TO PLAY............. ",150,420,50,BLACK);

        EndDrawing();
        if (IsKeyPressed(KEY_ENTER)) break;
    }
    double start = GetTime();
    while (GetTime() - start < 3.0 && !WindowShouldClose()) {
        int count = 3 - static_cast<int>(GetTime() - start);

        BeginDrawing();
        ClearBackground(countba);
        DrawText(TextFormat("%d",count),sc_width/2 -25,sc_height/2 -50,100,BLACK);
        EndDrawing();
    }
    while (WindowShouldClose() == false) {
        // updating....
        if (player1_score < 10 && player2_score <10) {
            ball.update();
            pad1.updatepad1();
            pad2.updatepad2();
            //collisions....
            //paddle1
            if (CheckCollisionCircleRec(Vector2{(float)ball.x,(float)ball.y},(float)ball.radius,
                Rectangle{(float)pad1.x,(float)pad1.y,(float)pad1.wi,(float)pad1.hei})) {

                ball.speed_x = fabsf(ball.speed_x);
                ball.x = pad1.x + pad1.wi + ball.radius;
                }
            if (CheckCollisionCircleRec(Vector2{(float)ball.x,(float)ball.y},
                (float)ball.radius,
                Rectangle{(float)pad2.x,(float)pad2.y,(float)pad2.wi,(float)pad2.hei})) {
                ball.speed_x = -fabsf(ball.speed_x);
                ball.x = pad2.x - ball.radius;
                }
        }
        else if (IsKeyPressed(KEY_R)) {
            player1_score = 0;
            player2_score = 0;
            pad1.y = sc_height/2.0f - pad1.hei/2;
            pad2.y = sc_height/2.0f - pad1.hei/2;

        }
        if (player1_score >= 10) {
            DrawText(TextFormat("%s WINS!",name1.c_str()),sc_width/4 -50,sc_height/4 -50,70,WHITE);
            DrawText("Press R to play again.",sc_width/2 - 270,sc_height/2 + 30,70,WHITE);
        }
        else if (player2_score >= 10) {
            DrawText(TextFormat("%s WINS!",name2.c_str()),sc_width/4 -50,sc_height/4 -50,70,WHITE);
            DrawText("Press R to play again.",sc_width/2 - 270,sc_height/2 + 30,70,WHITE);
        }

        //Drawing...
        BeginDrawing();
        ClearBackground(table);

        DrawLineEx(Vector2{sc_width/2.0f,0},
            Vector2{sc_width/2.0f,(float)sc_width},5.0f,BLACK);

        DrawLineEx(Vector2{0,sc_height/2.0f},
            Vector2{(float)sc_width,sc_height/2.0f},5.0f,BLACK);

        DrawRing(Vector2{sc_width / 2.0f, sc_height / 2.0f},
            95, 100, 0, 360, 64, BLACK);

        DrawRectangleLinesEx(Rectangle{ 10,10,sc_width -20,sc_height -20},
            3.0f,BLACK);

        DrawText(TextFormat("%i",player1_score),sc_width/4,50,60,score);
        DrawText(TextFormat("%i",player2_score),3*sc_width/4,50,60,score);
        DrawText(name1.c_str(), sc_width / 4, 20, 20, WHITE);
        DrawText(name2.c_str(), 3 * sc_width / 4, 20, 20, WHITE);
        pad1.Draw();
        pad2.Draw();
        ball.Draw();

        EndDrawing();
    }
    CloseWindow();
}