#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <ncurses.h>
#include <unistd.h>

using namespace std;

// Game constants
const int HEIGHT = 20;
const int WIDTH = 40;
const int INITIAL_SNAKE_LENGTH = 3;

// Direction constants
enum Direction { UP, DOWN, LEFT, RIGHT };

class SnakeGame {
private:
    vector<pair<int, int>> snake;
    pair<int, int> food;
    Direction dir;
    int score;
    bool gameOver;

    void generateFood() {
        int y, x;
        bool onSnake;
        do {
            onSnake = false;
            y = rand() % (HEIGHT - 2) + 1;
            x = rand() % (WIDTH - 2) + 1;
            
            for (auto segment : snake) {
                if (segment.first == y && segment.second == x) {
                    onSnake = true;
                    break;
                }
            }
        } while (onSnake);
        
        food = make_pair(y, x);
    }

    void draw() {
        clear();
        
        // Draw border
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                    mvaddch(i, j, '#');
                }
            }
        }
        
        // Draw snake
        for (auto segment : snake) {
            mvaddch(segment.first, segment.second, 'O');
        }
        
        // Draw food
        mvaddch(food.first, food.second, '*');
        
        // Draw score
        mvprintw(HEIGHT, 0, "Score: %d", score);
        mvprintw(HEIGHT + 1, 0, "Press 'q' to quit");
        
        refresh();
    }

    void processInput() {
        timeout(100);
        int ch = getch();
        
        switch (ch) {
            case 'w':
                if (dir != DOWN) dir = UP;
                break;
            case 's':
                if (dir != UP) dir = DOWN;
                break;
            case 'a':
                if (dir != RIGHT) dir = LEFT;
                break;
            case 'd':
                if (dir != LEFT) dir = RIGHT;
                break;
            case 'q':
                gameOver = true;
                break;
        }
    }

    void update() {
        int headY = snake[0].first;
        int headX = snake[0].second;
        
        switch (dir) {
            case UP: headY--; break;
            case DOWN: headY++; break;
            case LEFT: headX--; break;
            case RIGHT: headX++; break;
        }
        
        // Check for collision with walls
        if (headY == 0 || headY == HEIGHT - 1 || headX == 0 || headX == WIDTH - 1) {
            gameOver = true;
            return;
        }
        
        // Check for collision with self
        for (int i = 1; i < snake.size(); i++) {
            if (headY == snake[i].first && headX == snake[i].second) {
                gameOver = true;
                return;
            }
        }
        
        // Check if food is eaten
        if (headY == food.first && headX == food.second) {
            score += 10;
            generateFood();
            snake.push_back(snake.back());
        }
        
        // Move snake
        for (int i = snake.size() - 1; i > 0; i--) {
            snake[i] = snake[i - 1];
        }
        snake[0] = make_pair(headY, headX);
    }

public:
    SnakeGame() {
        initscr();
        noecho();
        curs_set(0);
        keypad(stdscr, TRUE);
        srand(time(0));
        
        // Initialize snake
        int startY = HEIGHT / 2;
        int startX = WIDTH / 2;
        for (int i = 0; i < INITIAL_SNAKE_LENGTH; i++) {
            snake.push_back(make_pair(startY, startX - i));
        }
        
        dir = RIGHT;
        generateFood();
        score = 0;
        gameOver = false;
    }

    ~SnakeGame() {
        endwin();
    }

    void run() {
        while (!gameOver) {
            draw();
            processInput();
            update();
            usleep(100000);
        }
        
        mvprintw(HEIGHT + 2, 0, "Game Over! Final Score: %d", score);
        refresh();
        timeout(-1);
        getch();
    }
};

int main() {
    SnakeGame game;
    game.run();
    return 0;
}