#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp> // For sound
#include <SFML/Window.hpp>
#include <functional>
#include <vector>
#include <iostream> // For debugging purposes
#include <cstdlib> // Required for the system function

// Function prototypes for launching games
void launchGame1() {
    std::cout << "Launching Game 1..." << std::endl;

    const char* command = "UFO\\UFO.exe"; // Use quotes if the path has spaces
    int result = system(command);

    if (result != 0) {
        std::cerr << "Failed to launch Game 1. Error code: " << result << std::endl;
    }
    else {
        std::cout << "Game 1 launched successfully." << std::endl;
    }
}

void launchGame2() {
    std::cout << "Launching Game 2..." << std::endl;

    const char* command = "chess\\Chess!.exe"; // Use quotes if the path has spaces
    int result = system(command);

    if (result != 0) {
        std::cerr << "Failed to launch Game 1. Error code: " << result << std::endl;
    }
    else {
        std::cout << "Game 1 launched successfully." << std::endl;
    }
}

void launchGame3() {
    std::cout << "Launching Game 3..." << std::endl;

    const char* command = "arkonoid\\main.exe"; // Use quotes if the path has spaces
    int result = system(command);

    if (result != 0) {
        std::cerr << "Failed to launch Game 1. Error code: " << result << std::endl;
    }
    else {
        std::cout << "Game 1 launched successfully." << std::endl;
    }
}

int main() {
    sf::RenderWindow window(sf::VideoMode(850, 600), "Game Hub", sf::Style::Titlebar | sf::Style::Close);

    sf::Font font;
    if (!font.loadFromFile("assets\\font.ttf")) {
        std::cerr << "Error loading font!" << std::endl;
        return -1;
    }

    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("gamehubAssets\\landingpage_bg.png")) {
        std::cerr << "Error loading background image!" << std::endl;
        return -1;
    }
    sf::Sprite background(backgroundTexture);

    sf::Vector2u windowSize = window.getSize();
    sf::Vector2u textureSize = backgroundTexture.getSize();
    float scaleX = static_cast<float>(windowSize.x) / textureSize.x;
    float scaleY = static_cast<float>(windowSize.y) / textureSize.y;
    background.setScale(scaleX, scaleY);

    struct GameOption {
        sf::RectangleShape button;
        std::function<void()> action;
        bool isHovered = false; // Track hover state
    };

    sf::Texture buttonTexture1, buttonTexture2, buttonTexture3;
    if (!buttonTexture1.loadFromFile("gamehubAssets\\ufo_thum.png") ||
        !buttonTexture2.loadFromFile("gamehubAssets\\chess_thum.png") ||
        !buttonTexture3.loadFromFile("gamehubAssets\\arkanoid_thum.png")) {
        std::cerr << "Error loading button textures!" << std::endl;
        return -1;
    }

    std::vector<GameOption> games;

    GameOption game1;
    game1.button.setSize({ 150, 150 });
    game1.button.setPosition(120, 250);
    game1.button.setTexture(&buttonTexture1);
    game1.action = launchGame1;
    games.push_back(game1);

    GameOption game2;
    game2.button.setSize({ 150, 150 });
    game2.button.setPosition(355, 250);
    game2.button.setTexture(&buttonTexture2);
    game2.action = launchGame2;
    games.push_back(game2);

    GameOption game3;
    game3.button.setSize({ 150, 150 });
    game3.button.setPosition(580, 250);
    game3.button.setTexture(&buttonTexture3);
    game3.action = launchGame3;
    games.push_back(game3);

    // Load hover sound
    sf::SoundBuffer hoverSoundBuffer;
    if (!hoverSoundBuffer.loadFromFile("gamehubAssets\\hover.wav")) {
        std::cerr << "Error loading hover sound!" << std::endl;
        return -1;
    }
    sf::Sound hoverSound;
    hoverSound.setBuffer(hoverSoundBuffer);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

                for (auto& game : games) {
                    if (game.button.getGlobalBounds().contains(mousePos)) {
                        game.action();
                    }
                }
            }
        }

        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

        for (auto& game : games) {
            if (game.button.getGlobalBounds().contains(mousePos)) {
                if (!game.isHovered) {
                    game.isHovered = true;
                    game.button.setScale(1.2f, 1.2f); // Enlarge button when hovered
                    hoverSound.play(); // Play hover sound
                }
            }
            else {
                if (game.isHovered) {
                    game.isHovered = false;
                    game.button.setScale(1.0f, 1.0f); // Reset button size
                }
            }
        }

        window.clear(sf::Color::Black);
        window.draw(background);

        for (const auto& game : games) {
            window.draw(game.button);
        }

        window.display();
    }

    return 0;
}
