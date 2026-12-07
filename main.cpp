#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>

using namespace std;

struct Point {
    double x, y;
};

class Spaceship {
private:
    Point position;
    double angle;

public:
    Spaceship(double startX, double startY) {
        position.x = startX;
        position.y = startY;
        angle = 0.0;
    }

    // 1. TRANSLATION MATRIX LOGIC (Movement)
    void move(double dx, double dy) {
        position.x += dx;
        position.y += dy;
        cout << "\n[Translation Matrix Applied] New Position -> X: " << position.x << ", Y: " << position.y << endl;
    }

    // 2. ROTATION MATRIX LOGIC (Turning the spaceship)
    void rotate(double deg) {
        double rad = deg * (3.14159265 / 180.0);
        angle += rad;
        
        double currentX = position.x;
        double currentY = position.y;
        
        position.x = currentX * cos(rad) - currentY * sin(rad);
        position.y = currentX * sin(rad) + currentY * cos(rad);
        
        cout << "\n[Rotation Matrix Applied] Spaceship rotated by " << deg << " degrees. New Coords -> X: " << position.x << ", Y: " << position.y << endl;
    }

    Point getPosition() {
        return position;
    }
};

class AsteroidField {
private:
    vector<Point> asteroids;

public:
    void generateAsteroids(int count) {
        asteroids.clear();
        for(int i = 0; i < count; i++) {
            Point p;
            p.x = rand() % 20 + 5; // Random grid coordinates
            p.y = rand() % 20 + 5;
            asteroids.push_back(p);
        }
        cout << "[Grid Matrix] " << count << " Asteroids spawned on the map!" << endl;
    }

    // 3. COLLISION DETECTION USING MATRIX GRID COORDINATES
    bool checkCollision(Point shipPos) {
        for(size_t i = 0; i < asteroids.size(); i++) {
            double dist = sqrt(pow(asteroids[i].x - shipPos.x, 2) + pow(asteroids[i].y - shipPos.y, 2));
            if(dist < 2.0) { // Collision threshold
                return true;
            }
        }
        return false;
    }
};

int main() {
    srand(time(0));
    cout << "===========================================" << endl;
    cout << "   LINEAR ALGEBRA: MATRIX SPACE GAME      " << endl;
    cout << "===========================================" << endl << endl;

    Spaceship player(5.0, 5.0);
    AsteroidField field;
    field.generateAsteroids(3);

    char choice;
    bool playing = true;

    while(playing) {
        cout << "\n-------------------------------------------" << endl;
        cout << "Current Spaceship Position -> X: " << player.getPosition().x << " | Y: " << player.getPosition().y << endl;
        cout << "Choose an action:" << endl;
        cout << " [w] Move forward (Translation Matrix)" << endl;
        cout << " [r] Rotate ship  (Rotation Matrix)" << endl;
        cout << " [q] Quit Game" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if(choice == 'w' || choice == 'W') {
            double dx, dy;
            cout << "Enter move offset X and Y (e.g., 2 1): ";
            cin >> dx >> dy;
            player.move(dx, dy);
        } 
        else if(choice == 'r' || choice == 'W' || choice == 'R') {
            double deg;
            cout << "Enter rotation angle in degrees (e.g., 45): ";
            cin >> deg;
            player.rotate(deg);
        } 
        else if(choice == 'q' || choice == 'Q') {
            cout << "\nExiting game. Good luck with your Linear Algebra project, Mahalaka!" << endl;
            break;
        } 
        else {
            cout << "\nInvalid choice! Try again." << endl;
        }

        // Check for collision after every move
        if(field.checkCollision(player.getPosition())) {
            cout << "\n===========================================" << endl;
            cout << " [GAME OVER] BOOM! You hit an Asteroid!   " << endl;
            cout << "===========================================" << endl;
            cout << "Do you want to restart? (y/n): ";
            char re;
            cin >> re;
            if(re == 'y' || re == 'Y') {
                player = Spaceship(5.0, 5.0);
                field.generateAsteroids(3);
            } else {
                break;
            }
        }
    }

    return 0;
}