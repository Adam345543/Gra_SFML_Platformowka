#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <vector>
#include <iostream>
#include <algorithm>
#include <memory>
#include "Weapon.h"
#include "Player.h"
#include "Platform.h"
#include "EnemySlime.h"
#include "Heart.h"
#include "Coin.h"
#include "Fruit.h"
#include "GameText.h"
#include "Background.h"


class Scene
{
private:
    sf::Image pixelMap;
    std::string fontPath = "pixelOperator.ttf";

    std::string tilesetPath = "worldTileset.png";
    std::string knightPath = "knight.png";
    std::string slimePath = "slime.png";
    std::string weaponsPath = "steelWeapons.png";
    std::string coinPath = "coin.png";
    std::string fruitPath = "fruit.png";

    sf::Vector2f startPlayerPos;
    std::vector<std::unique_ptr<Coin>> coins;
    std::vector<std::unique_ptr<Platform>> platforms;
    std::vector<std::unique_ptr<Background>> background;
    std::vector<std::unique_ptr<EnemySlime>> slimes;
    std::vector<std::unique_ptr<Fruit>> fruits;
    std::vector<sf::Vector2f> startSlimesPos;
    std::unique_ptr<Player> player;
    std::unique_ptr<Weapon> weapon;

    std::string gatheredCoinString;
    int coinsNum;
    int gatheredCoins;
    std::unique_ptr<Coin> coinIndicator;
    std::unique_ptr<GameText> coinIndicatorText;

public:
    Scene(std::string levelPath);
    void createGameObjects(sf::VideoMode& desktopMode, bool& isGuiEntered);
    void updateScene(sf::RenderWindow& window, sf::View& view);
    void renderScene(sf::RenderWindow& window);
    void updateSceneContitions(bool& isGuiEntered, bool& isShowingWinLoseScreen, bool& isPlayerWin, bool& isMemoryCleared);
    void clearMemory(int& selectedLevel, bool& isMemoryCleared, sf::View& view, sf::RenderWindow& window);
};
