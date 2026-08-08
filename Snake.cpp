#include <bits/stdc++.h>
using namespace std;

int main() {
    int WIDTH = 10, HEIGHT = 10;
    deque<pair<int,int>> snake;
    snake.push_back({5, 5});
    pair<int,int> direction = {0, 1};
    srand(time(0));
    pair<int,int> food = {rand() % HEIGHT, rand() % WIDTH};
    int score = 0;

    auto printBoard = [&]() {
        for (int r = 0; r < HEIGHT; r++) {
            for (int c = 0; c < WIDTH; c++) {
                if (make_pair(r, c) == snake[0]) cout << "H";
                else if (find(snake.begin(), snake.end(), make_pair(r, c)) != snake.end()) cout << "o";
                else if (make_pair(r, c) == food) cout << "F";
                else cout << ".";
            }
            cout << "\n";
        }
        cout << "Score: " << score << "\n\n";
    };

    while (true) {
        printBoard();
        cout << "Move (w/a/s/d, q=quit): ";
        char move; cin >> move;
        if (move == 'q') break;

        if (move == 'w') direction = {-1, 0};
        else if (move == 's') direction = {1, 0};
        else if (move == 'a') direction = {0, -1};
        else if (move == 'd') direction = {0, 1};

        pair<int,int> head = {snake[0].first + direction.first, snake[0].second + direction.second};

        if (head.first < 0 || head.first >= HEIGHT || head.second < 0 || head.second >= WIDTH) {
            cout << "Game Over! Hit wall.\n";
            break;
        }
        if (find(snake.begin(), snake.end(), head) != snake.end()) {
            cout << "Game Over! Hit self.\n";
            break;
        }

        snake.push_front(head);
        if (head == food) {
            score++;
            food = {rand() % HEIGHT, rand() % WIDTH};
        } else {
            snake.pop_back();
        }
    }
    return 0;
}