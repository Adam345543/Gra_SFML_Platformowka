#include "GameEngine.h"

GameEngine::GameEngine() :
    desktopMode(sf::VideoMode::getDesktopMode()),
    window(desktopMode, "Game", sf::Style::Fullscreen)
{
    framerateLimit = 60;
    //desktopMode.height /= 2;
    //desktopMode.width /= 2;
    window.setFramerateLimit(framerateLimit);

    bgColor.r = 250; bgColor.g = 211; bgColor.b = 179;
    fontPath = "pixelOperator.ttf";

    view = window.getDefaultView();
    isGuiEntered = true;

    //std::cout << "Constructor";

    view = window.getDefaultView();
    selectedLevel = -1;
}

void GameEngine::createMenuElements() {
    constGuiElements.push_back(std::make_unique<GameText>(100, 100, fontPath, "LEVEL 1"));
    constGuiElements.push_back(std::make_unique<GameText>(100, 200, fontPath, "LEVEL 2"));
    constGuiElements.push_back(std::make_unique<GameText>(100, 300, fontPath, "QUIT"));
    constGuiElements.push_back(std::make_unique<GameText>(desktopMode.width - 950, desktopMode.height - 50, fontPath, "CREATED BY: ADAM ANDRYNOWSKI 159331"));
    constGuiElements.push_back(std::make_unique<GameText>(desktopMode.width/2 - 100, 50, fontPath, "KNIGHT!"));

    std::string menuBgPath = "menuBg.png";
    menuBg = std::make_unique<GameObject>(350,200, menuBgPath);

    loseText = std::make_unique<GameText>(desktopMode.width / 2 - 170, desktopMode.height / 2 - 220, fontPath, "YOU LOSE!");
    winText = std::make_unique<GameText>(desktopMode.width / 2 - 170, desktopMode.height / 2 - 220, fontPath, "YOU WIN!");
    pressLmbText = std::make_unique<GameText>(desktopMode.width / 2 - 350, desktopMode.height / 2 + 60, fontPath, "PRESS LEFT MOUSE BUTTON!");
}

void GameEngine::updateGameEngine() {
    createMenuElements();

    while (window.isOpen()) {
        window.clear(bgColor);

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed || selectedLevel == 0) window.close();
        }

        if (isGuiEntered) {
            
            
            if (!isMemoryCleared) {
                currentScene->clearMemory(selectedLevel, isMemoryCleared, view, window);
                currentScene.reset();
            }
            displayMenu();
            selectScene();


            if (selectedLevel == 1 || selectedLevel == 2) createScene();
        }
        else {
            currentScene->updateScene(window, view);
            currentScene->renderScene(window);
            currentScene->updateSceneContitions(isGuiEntered, isShowingWinLose, playerWin, isMemoryCleared);
        }

        window.display();
    }
}

void GameEngine::resetView() {
    view = window.getDefaultView();
    
}

void GameEngine::displayMenu() {
    if (isShowingWinLose) {
        window.draw(pressLmbText->getText());
        if (playerWin) {
            window.draw(winText->getText());
        }
        else {
            window.draw(loseText->getText());
        }
    }
    else {
        for (std::unique_ptr<GameText>& btn : constGuiElements) {
            window.draw(btn->getText());
        }
        window.draw(menuBg->getSprite());
        
    }
}

void GameEngine::selectScene() {
    mousePos = sf::Mouse::getPosition(window);

    if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
        isShowingWinLose = false;

        if (constGuiElements[0]->getText().getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
            selectedLevel = 1;
            
        }
        if (constGuiElements[1]->getText().getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
            selectedLevel = 2;
        }
        if (constGuiElements[2]->getText().getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
            selectedLevel = 0;
        }
        //std::cout << selectedLevel << std::endl;
    }
}

void GameEngine::createScene() {
    currentScene = std::make_unique<Scene>("level" + std::to_string(selectedLevel) + ".png");
    currentScene->createGameObjects(desktopMode, isGuiEntered);
    isGuiEntered = false;
}
