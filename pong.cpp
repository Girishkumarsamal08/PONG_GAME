#include <SFML/Graphics.hpp>
#include <sstream> // Needed to convert integers (score) to strings for text
#include "bat.h"   // Include the bat header
#include "ball.h"  // Include the ball header

using namespace std;
using namespace sf;

int main() {
    // 1. Setup Window and View
    VideoMode vm({1980, 1020}); // Creates a 1980x1020 window mode
    RenderWindow window(vm, "Pong Game!!!"); 
    
    // Creates a "camera" view mapped to a 1980x1020 resolution. 
    View vw(FloatRect({0.f, 0.f}, {1980.f, 1020.f})); 
    window.setView(vw);
    
    // 2. Setup Game State Variables
    bool paused = false;
    bool gameOver = false;
    int lives = 3;
    int score = 0;
    bool incScore = false; // Flag to manage when points can be scored

    // 3. Setup Text & Fonts
    Font ft;
  
    // IMPORTANT: Make sure the "KOMIKAP_.ttf" file is in your assets folder/working directory!
    if (!ft.openFromFile("font/KOMIKAP_.ttf")) {
        return -1;
    }
    
    Text scoreText(ft, "Score = 0", 75);
    scoreText.setFillColor(Color::White);
    scoreText.setPosition({20.f, 20.f}); // Top left corner

    Text livesText(ft, "Lives = 3", 75);
    livesText.setFillColor(Color::White);

    Text messageText(ft, "Game Over", 75);
    messageText.setFillColor(Color::White);

    // 4. Instantiate Game Objects
    Bat bat;   // Create the player bat
    Ball ball; // Create the ball

    Clock ct; // Clock to track time
    Time dt;  // Delta time (time passed between frames)

    // --- MAIN GAME LOOP ---
    while (window.isOpen()) {
        dt = ct.restart(); // Get the time passed since last frame

        // --- EVENT POLLING ---
        while (const std::optional ev = window.pollEvent()) {
            if (ev->is<Event::Closed>()) {
                window.close(); // Close game if window "X" is clicked
            }
            // Use event-based key presses for robust menu actions
            if (const auto* keyPressed = ev->getIf<Event::KeyPressed>()) {
                if (keyPressed->code == Keyboard::Key::Enter) {
                    gameOver = false;
                    paused = false;
                    lives = 3;
                    score = 0;
                    incScore = false;
                    ball = Ball(); // Re-initialize the ball to starting state
                }
                if (keyPressed->code == Keyboard::Key::Space) {
                    if (!gameOver) {
                        paused = !paused;
                    }
                }
            }
        }

        // --- GAME LOGIC ---
        if (!paused && !gameOver) {
            // Move bat based on arrow keys
            if (Keyboard::isKeyPressed(Keyboard::Key::Left)) {
                bat.moveLeft(dt);
            }
            if (Keyboard::isKeyPressed(Keyboard::Key::Right)) {
                bat.moveRight(dt);
            }

            // Update ball position and check all collisions
            ball.upadteBall(dt);
            ball.ballBounceRight();
            ball.ballBounceLeft();
            ball.ballBounceTop(score, incScore);
            ball.ballBounceBottom(incScore, lives);
            
            // Pass the bat's exact current position to the ball to check for collision
            ball.ballTochesBat(bat.returnShape().getGlobalBounds(), incScore);

            // Check for game over
            if (lives <= 0) {
                gameOver = true;
                paused = true;
            }
        }

        // Update Text Strings
        stringstream str_score, str_lives;
        str_score << "Score = " << score;
        str_lives << "Lives = " << lives;
        scoreText.setString(str_score.str());
        livesText.setString(str_lives.str());

        // Dynamically position lives text on the top right
        FloatRect boundsLive = livesText.getLocalBounds();
        float y = 20;
        float x = vw.getSize().x - boundsLive.size.x - 20;
        livesText.setPosition({x, y});

        // Update message text based on game state
        if (gameOver) {
            messageText.setString("Game Over!\nPress Enter to Restart");
            FloatRect boundsMessage = messageText.getLocalBounds();
            messageText.setOrigin({boundsMessage.position.x + boundsMessage.size.x / 2.0f, boundsMessage.position.y + boundsMessage.size.y / 2.0f});
            messageText.setPosition({1980.f / 2.0f, 1020.f / 2.0f});
        } else if (paused) {
            messageText.setString("Paused\nPress Space to Resume");
            FloatRect boundsMessage = messageText.getLocalBounds();
            messageText.setOrigin({boundsMessage.position.x + boundsMessage.size.x / 2.0f, boundsMessage.position.y + boundsMessage.size.y / 2.0f});
            messageText.setPosition({1980.f / 2.0f, 1020.f / 2.0f});
        }
        
        window.clear(); // Clear the previous frame

        // Draw everything in the current frame
        window.draw(bat.returnShape());
        window.draw(ball.returnShape());
        window.draw(scoreText);
        window.draw(livesText);

        if (paused || gameOver) {
            window.draw(messageText);
        }

        window.display(); // Push the frame to the screen
    }

    return 0;
}
