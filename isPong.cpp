// isPong.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "raylib.h"

typedef enum GameScreen { MENU = 0, GAMEPLAY } GameScreen;
typedef enum GameMode { PVP = 0, PVC } GameMode;

struct Ball {
	Vector2 position;
	Vector2 speed;
	float radius;

	void Draw() {
		DrawCircleV(position, radius, PINK);
	}

	void Update() {
		position.x += speed.x;
		position.y += speed.y;

		if (position.y + radius >= GetScreenHeight() || position.y - radius <= 0) {
			speed.y *= -1;
		}
	}
};

struct Paddle {
	float x, y;
	float width, height;
	int speed;

	Rectangle GetRect() {
		return { x, y, width, height };
	}

	void Draw() {
		DrawRectangleRec(GetRect(), PINK);
	}

	void Update(int upKey, int downKey) {
		if (IsKeyDown(upKey)) {
			y -= speed;
		}
		if (IsKeyDown(downKey)) {
			y += speed;
		}

		if (y <= 0) y = 0;
		if (y + height >= GetScreenHeight()) y = GetScreenHeight() - height;
	}

	void UpdateAI(Vector2 ballPosition) {
		if (ballPosition.y > y + height / 2) {
			y += speed;
		}
		if (ballPosition.y < y + height / 2) {
			y -= speed;
		}

		if (y <= 0) y = 0;
		if (y + height >= GetScreenHeight()) y = GetScreenHeight() - height;
	}
};

int main()
{
	const int screenWidth = 800;
	const int screenHeight = 450;

	InitWindow(screenWidth, screenHeight, "isPong - Bullying Awareness Pink Edition");

	GameScreen currentScreen = MENU;
	GameMode currentMode = PVP;

	Ball ball;
	ball.position = { (float)screenWidth / 2, (float)screenHeight / 2 };
	ball.speed = { 5, 5 };
	ball.radius = 10;

	Paddle leftPaddle;
	leftPaddle.width = 20;
	leftPaddle.height = 100;
	leftPaddle.x = 10;
	leftPaddle.y = screenHeight / 2 - leftPaddle.height / 2;
	leftPaddle.speed = 6;

	Paddle rightPaddle;
	rightPaddle.width = 20;
	rightPaddle.height = 100;
	rightPaddle.x = screenWidth - 10 - rightPaddle.width;
	rightPaddle.y = screenHeight / 2 - rightPaddle.height / 2;
	rightPaddle.speed = 6;

	int leftScore = 0;
	int rightScore = 0;

	SetTargetFPS(60);

	while (!WindowShouldClose())
	{
		switch (currentScreen)
		{
		case MENU:
		{
			if (IsKeyPressed(KEY_ONE)) {
				currentMode = PVP;
				currentScreen = GAMEPLAY;
			}
			if (IsKeyPressed(KEY_TWO)) {
				currentMode = PVC;
				currentScreen = GAMEPLAY;
			}
		} break;

		case GAMEPLAY:
		{
			// Update
			ball.Update();
			leftPaddle.Update(KEY_W, KEY_S);

			if (currentMode == PVP) {
				rightPaddle.Update(KEY_UP, KEY_DOWN);
			}
			else {
				rightPaddle.UpdateAI(ball.position);
			}

			// Collision: Ball and Paddles
			if (CheckCollisionCircleRec(ball.position, ball.radius, leftPaddle.GetRect())) {
				if (ball.speed.x < 0) {
					ball.speed.x *= -1.1f;
					ball.speed.y = (ball.position.y - (leftPaddle.y + leftPaddle.height / 2)) / (leftPaddle.height / 2) * 5;
				}
			}

			if (CheckCollisionCircleRec(ball.position, ball.radius, rightPaddle.GetRect())) {
				if (ball.speed.x > 0) {
					ball.speed.x *= -1.1f;
					ball.speed.y = (ball.position.y - (rightPaddle.y + rightPaddle.height / 2)) / (rightPaddle.height / 2) * 5;
				}
			}

			// Scoring
			if (ball.position.x + ball.radius <= 0) {
				rightScore++;
				ball.position = { (float)screenWidth / 2, (float)screenHeight / 2 };
				ball.speed = { 5, 5 };
			}

			if (ball.position.x - ball.radius >= screenWidth) {
				leftScore++;
				ball.position = { (float)screenWidth / 2, (float)screenHeight / 2 };
				ball.speed = { -5, 5 };
			}

			if (IsKeyPressed(KEY_ESCAPE)) currentScreen = MENU;

		} break;
		}

		// Draw
		BeginDrawing();
		ClearBackground(BLACK);

		switch (currentScreen)
		{
		case MENU:
		{
			DrawText("isPong - Select Mode", screenWidth / 2 - MeasureText("isPong - Select Mode", 40) / 2, screenHeight / 4, 40, PINK);
			DrawText("Press 1 for Human vs Human", screenWidth / 2 - MeasureText("Press 1 for Human vs Human", 20) / 2, screenHeight / 2, 20, RAYWHITE);
			DrawText("Press 2 for Human vs Computer", screenWidth / 2 - MeasureText("Press 2 for Human vs Computer", 20) / 2, screenHeight / 2 + 40, 20, RAYWHITE);
		} break;

		case GAMEPLAY:
		{
			DrawLine(screenWidth / 2, 0, screenWidth / 2, screenHeight, DARKGRAY);
			ball.Draw();
			leftPaddle.Draw();
			rightPaddle.Draw();
			DrawText(TextFormat("%i", leftScore), screenWidth / 4 - 20, 20, 40, PINK);
			DrawText(TextFormat("%i", rightScore), 3 * screenWidth / 4 - 20, 20, 40, PINK);
			DrawText("ESC to Menu", 10, screenHeight - 20, 10, GRAY);
		} break;
		}

		EndDrawing();
	}

	CloseWindow();

	return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
