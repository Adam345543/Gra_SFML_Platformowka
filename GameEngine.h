#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include <algorithm>
#include "Scene.h"
#include "GameObject.h"


class GameEngine
{
private:


    sf::VideoMode desktopMode;
    sf::RenderWindow window;
    int framerateLimit;

    bool isGuiEntered = true;
    bool isShowingWinLose = false;
    int selectedLevel = -1;
    bool playerWin = false;
    bool isMemoryCleared = true;

    std::string fontPath;
    sf::Vector2i mousePos;
    std::vector<std::unique_ptr<GameText>> constGuiElements;
    

    sf::Color bgColor;
    std::unique_ptr<GameObject> menuBg;

    


    std::unique_ptr<GameText> loseText;
    std::unique_ptr<GameText> winText;
    std::unique_ptr<GameText> pressLmbText;

    std::unique_ptr<Scene> currentScene;
    sf::View view;
    

public:
    GameEngine();

    void createMenuElements();
    void updateGameEngine();
    void selectScene();
    void createScene();
    void displayMenu();
    void resetView();
};
